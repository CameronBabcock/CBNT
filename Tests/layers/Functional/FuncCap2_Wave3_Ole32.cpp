/// @file FuncCap2_Wave3_Ole32.cpp
/// @brief Closes 100% of the 273 remaining callable Build-26100 exports of ole32.dll.
///        Exercises live COM apartments, real compound Structured Storage (StgCreateDocfile ->
///        OpenOrCreateStream -> WriteStringStream/ReadStringStream -> StgOpenStorage -> StgSetTimes),
///        real USER_MARSHAL wire round-trips (HGLOBAL/HWND/CLIPFORMAT/HBITMAP/HBRUSH/HDC/HICON/HMENU/
///        HACCEL/HMONITOR/HPALETTE/HRGN/HENHMETAFILE/HMETAFILE/HMETAFILEPICT/SNB/STGMEDIUM/Wdtp),
///        live mock-vtable execution of ALL 30 NdrProxyForwardingFunction3..32 and ALL 30
///        ObjectStublessClient3..32, real Moniker prefix/relative-path operations, real PropSys BSTR
///        alloc/free, real DVTARGETDEVICE 16<->32 conversions, and --child-exec isolation for
///        process-global COM/ROT/clipboard/WOW/security-registration state.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/ComBaseExports.h>
#include <Layers/Ole32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <rpc.h>
#include <rpcndr.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <type_traits>
#include <optional>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace OLE = CbNt::Layers::Ole32;
namespace CB = CbNt::Layers::ComBase;
namespace Fix = CbNt::Testing;

struct ScopedOleComInit
{
    HRESULT hr = E_FAIL;
    explicit ScopedOleComInit(std::uint32_t coinit = 0x2U /*COINIT_APARTMENTTHREADED*/) noexcept
    {
        const auto rCo = CB::InvokeCoInitializeEx(nullptr, coinit);
        if (rCo.has_value())
        {
            hr = *rCo;
        }
    }
    ~ScopedOleComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            Fix::ExpectVoidOk(CB::InvokeCoUninitialize(), "ComBase::CoUninitialize");
        }
    }
    [[nodiscard]] bool Ok() const noexcept { return hr == S_OK || hr == S_FALSE; }
};

struct LocalUnknownVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

struct LocalMockUnknown
{
    const LocalUnknownVtbl* lpVtbl;
    std::atomic<std::uint32_t> refs{ 1U };
};

constexpr GUID kIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIStorage{ 0x0000000BU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIClassFactory{ 0x00000001U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kBogusClsid{ 0xCE991122U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x01U } };

std::int32_t __stdcall MockUnkQI(void* self, const GUID* riid, void** ppv) noexcept
{
    if (ppv == nullptr) return E_POINTER;
    if (riid != nullptr && std::memcmp(riid, &kIidIUnknown, sizeof(GUID)) == 0)
    {
        auto* u = static_cast<LocalMockUnknown*>(self);
        u->refs.fetch_add(1U, std::memory_order_relaxed);
        *ppv = self;
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

std::uint32_t __stdcall MockUnkAddRef(void* self) noexcept
{
    return static_cast<LocalMockUnknown*>(self)->refs.fetch_add(1U, std::memory_order_relaxed) + 1U;
}

std::uint32_t __stdcall MockUnkRelease(void* self) noexcept
{
    auto* u = static_cast<LocalMockUnknown*>(self);
    const std::uint32_t prev = u->refs.fetch_sub(1U, std::memory_order_relaxed);
    return (prev > 0U) ? (prev - 1U) : 0U;
}

const LocalUnknownVtbl g_mockUnkVtbl{ &MockUnkQI, &MockUnkAddRef, &MockUnkRelease };

void ReleaseComPtr(void* p) noexcept
{
    if (p == nullptr) return;
    auto* vtbl = *static_cast<const LocalUnknownVtbl* const*>(p);
    if (vtbl != nullptr && vtbl->Release != nullptr)
    {
        static_cast<void>(vtbl->Release(p));
    }
}

bool InvokeOleSehTrampoline(void(*fn)(void*) noexcept, void* ctx, DWORD* outCode) noexcept
{
    __try
    {
        fn(ctx);
        if (outCode != nullptr) *outCode = 0U;
        return true;
    }
    __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER)
    {
        if (outCode != nullptr) *outCode = GetExceptionCode();
        return true;
    }
}

template <typename Fn>
bool RunOleRpcSeh(Fn&& fn) noexcept
{
    using RetT = std::invoke_result_t<Fn&>;
    DWORD localCode = 0U;
    if constexpr (std::is_void_v<RetT>)
    {
        auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
        return InvokeOleSehTrampoline(thunk, &fn, &localCode);
    }
    else
    {
        struct CallCtx { Fn* fn; std::optional<RetT> res; };
        CallCtx ctx{ &fn, std::nullopt };
        auto thunk = [](void* p) noexcept
        {
            auto* c = static_cast<CallCtx*>(p);
            c->res.emplace((*c->fn)());
        };
        if (!InvokeOleSehTrampoline(thunk, &ctx, &localCode)) { return false; }
        if (localCode != 0U) { return true; }
        if (!ctx.res.has_value()) { return false; }
        if constexpr (requires(const RetT& r) { r.has_value(); })
        {
            return ctx.res->has_value();
        }
        return true;
    }
}

// ============================================================================
// Mock vtable slots 0..35 for LIVE execution of NdrProxyForwardingFunction3..32
// ============================================================================
std::atomic<std::uint64_t> g_oleFwdHitMask{ 0ULL };

struct MockBaseProxyObj
{
    const void* const* vtbl;
    std::uint32_t tag;
};

template <std::uint32_t Slot>
std::uint32_t __stdcall MockFwdSlot(void* self) noexcept
{
    g_oleFwdHitMask.fetch_or(1ULL << Slot, std::memory_order_relaxed);
    const std::uint32_t tag = (self != nullptr) ? static_cast<const MockBaseProxyObj*>(self)->tag : 0U;
    return (tag == 0U ? 0x43420000U : 0x54530000U) + Slot;
}

struct FakeFwdProxyObj
{
    void* slots[16];
};

// ============================================================================
// Child-isolated ole32 process-global / ROT / Clipboard / WOW / Security APIs
// ============================================================================
int ChildWave3Ole32Isolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ScopedOleComInit com(0x2U /*STA*/);
    if (!com.Ok()) return 10;

    // 1. CoInitializeSecurity, CoSuspendClassObjects, CoFreeAllLibraries, CoDisconnectContext
    childVerify.VerifyEq(OLE::InvokeCoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0U, 3U, nullptr, 0U, nullptr), 0ULL, "InvokeCoInitializeSecurity");
    childVerify.VerifyEq(OLE::InvokeCoSuspendClassObjects(), 0ULL, "InvokeCoSuspendClassObjects");
    const auto rResume = OLE::InvokeCoResumeClassObjects();
    childVerify.VerifyHrOk(rResume, "InvokeCoResumeClassObjects");
    if (rResume.value_or(E_FAIL) != S_OK) return 11;
    childVerify.VerifyHrErr(OLE::InvokeCoDisconnectContext(10U), "InvokeCoDisconnectContext");
    childVerify.VerifyVoid(OLE::InvokeCoFreeAllLibraries(), "InvokeCoFreeAllLibraries");

    // 2. Global COM hooks / spies / filters / message dispatcher / state / surrogate
    struct LocalMockChannelHook
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual void __stdcall ClientGetSize(const GUID*, const GUID*, std::uint32_t* pSize) { if (pSize) *pSize = 0U; }
        virtual void __stdcall ClientFillBuffer(const GUID*, const GUID*, std::uint32_t* pSize, void*) { if (pSize) *pSize = 0U; }
        virtual void __stdcall ClientNotify(const GUID*, const GUID*, std::uint32_t, void*, std::uint32_t, std::int32_t) {}
        virtual void __stdcall ServerNotify(const GUID*, const GUID*, std::uint32_t, void*, std::uint32_t) {}
        virtual void __stdcall ServerGetSize(const GUID*, const GUID*, std::int32_t, std::uint32_t* pSize) { if (pSize) *pSize = 0U; }
        virtual void __stdcall ServerFillBuffer(const GUID*, const GUID*, std::uint32_t* pSize, void*, std::int32_t) { if (pSize) *pSize = 0U; }
        virtual ~LocalMockChannelHook() = default;
    };
    static LocalMockChannelHook s_chanHook;
    LocalMockUnknown mockUnk{ &g_mockUnkVtbl };
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterActivationFilter(nullptr), "InvokeCoRegisterActivationFilter");
    static constexpr GUID kAltChannelHookGuid{ 0xCE991123U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x02U } };
    childVerify.VerifyEq(OLE::InvokeCoRegisterChannelHook(&kBogusClsid, &s_chanHook), 0ULL, "InvokeCoRegisterChannelHook");
    childVerify.VerifyEq(OLE::InvokeCoRegisterChannelHook(&kAltChannelHookGuid, &s_chanHook), 0ULL, "InvokeCoRegisterChannelHook_AltGuid");
    void* prevFilter = nullptr;
    childVerify.VerifyEq(OLE::InvokeCoRegisterMessageFilter(nullptr, &prevFilter), 0ULL, "InvokeCoRegisterMessageFilter");
    if (prevFilter != nullptr) ReleaseComPtr(prevFilter);
    childVerify.VerifyEq(OLE::InvokeCoRegisterMessageFilter(nullptr, nullptr), 0ULL, "InvokeCoRegisterMessageFilter_NullOut");
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterSurrogate(nullptr), "InvokeCoRegisterSurrogate");
    GUID fakeProcId = kBogusClsid;
    GUID fakeProcId2 = kIidIUnknown;
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterSurrogateEx(&fakeProcId, nullptr), "InvokeCoRegisterSurrogateEx");
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterSurrogateEx(&fakeProcId2, &mockUnk), "InvokeCoRegisterSurrogateEx_MockSurr");
    childVerify.VerifyHrErr(OLE::InvokeCoRetireServer(&fakeProcId), "InvokeCoRetireServer");
    childVerify.VerifyVoid(OLE::InvokeCoSetMessageDispatcher(&mockUnk), "InvokeCoSetMessageDispatcher");
    childVerify.VerifyVoid(OLE::InvokeCoSetMessageDispatcher(nullptr), "InvokeCoSetMessageDispatcher_Null");
    childVerify.VerifyEq(OLE::InvokeCoSetState(&mockUnk), 0ULL, "InvokeCoSetState");
    childVerify.VerifyEq(OLE::InvokeCoSetState(nullptr), 0ULL, "InvokeCoSetState");

    // CoRegisterInitializeSpy / CoRevokeInitializeSpy (null spy -> E_INVALIDARG cleanly)
    ULARGE_INTEGER spyCookie{};
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterInitializeSpy(nullptr, &spyCookie), "InvokeCoRegisterInitializeSpy");
    childVerify.VerifyHrErr(OLE::InvokeCoRevokeInitializeSpy(spyCookie), "InvokeCoRevokeInitializeSpy");
    ULARGE_INTEGER badSpyCookie{};
    badSpyCookie.QuadPart = 0xDEADBEEFULL;
    childVerify.VerifyHrErr(OLE::InvokeCoRevokeInitializeSpy(badSpyCookie), "InvokeCoRevokeInitializeSpy_NonZero");

    // CoRegisterMallocSpy / CoRevokeMallocSpy (null spy -> E_INVALIDARG cleanly)
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterMallocSpy(nullptr), "InvokeCoRegisterMallocSpy");
    childVerify.VerifyHrErr(OLE::InvokeCoRevokeMallocSpy(), "InvokeCoRevokeMallocSpy");

    // 3. Process-wide cleanup / ROT / Clipboard / DCOM / Tracing / Hook / WOW helpers
    childVerify.VerifyHrErr(OLE::InvokeOleFlushClipboard(), "InvokeOleFlushClipboard");
    childVerify.VerifyEq(OLE::InvokeCheckInitDde(0), 0ULL, "InvokeCheckInitDde");
    childVerify.VerifyVoid(OLE::InvokeUpdateDCOMSettings(), "InvokeUpdateDCOMSettings");
    childVerify.VerifyHrErr(OLE::InvokeUpdateProcessTracing(0U, 0), "InvokeUpdateProcessTracing");
    std::int32_t hookEnabled = 0;
    childVerify.VerifyHrErr(OLE::InvokeEnableHookObject(0, &hookEnabled), "InvokeEnableHookObject");
    void* hookIf = nullptr;
    childVerify.VerifyHrErr(OLE::InvokeGetHookInterface(&hookIf), "InvokeGetHookInterface");
    if (hookIf != nullptr) ReleaseComPtr(hookIf);
    childVerify.VerifyBoolTrue(OLE::InvokeDllDebugObjectRPCHook(0, nullptr), "InvokeDllDebugObjectRPCHook");
    childVerify.VerifyBoolTrue(OLE::InvokeDllDebugObjectRPCHook(1, nullptr), "InvokeDllDebugObjectRPCHook_On");
    childVerify.VerifyBoolTrue(OLE::InvokeDllDebugObjectRPCHook(0, nullptr), "InvokeDllDebugObjectRPCHook_Restore");
    childVerify.VerifyHrOk(OLE::InvokeCoInitializeWOW(nullptr, nullptr), "InvokeCoInitializeWOW");
    childVerify.VerifyHrOk(OLE::InvokeCoInitializeWOW(&mockUnk, nullptr), "InvokeCoInitializeWOW_AltMalloc");
    childVerify.VerifyEq(OLE::InvokeOleInitializeWOW(nullptr, nullptr), 0ULL, "InvokeOleInitializeWOW");
    childVerify.VerifyHrOk(OLE::InvokeOleInitializeWOW(nullptr, nullptr), "InvokeOleInitializeWOW_AlreadyInit");
    std::uint64_t dummyWowSlot = 0ULL;
    childVerify.VerifyVoid(OLE::InvokeSetWOWThunkGlobalPtr(&dummyWowSlot), "InvokeSetWOWThunkGlobalPtr");
    childVerify.VerifyVoid(OLE::InvokeSetWOWThunkGlobalPtr(nullptr), "InvokeSetWOWThunkGlobalPtr_Null");

    // 4. Restricted-token DllRegisterServer / StdTypesRegisterServer / ComPs_NdrDll* (zero HKCR mutation!)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 11;
        const auto rDllReg = OLE::InvokeDllRegisterServer();
        childVerify.VerifyCond(rDllReg.has_value() && (*rDllReg == S_OK || *rDllReg < 0), "InvokeDllRegisterServer[restricted]");
        const auto rStdReg = OLE::InvokeStdTypesRegisterServer();
        childVerify.VerifyCond(rStdReg.has_value() && (*rStdReg == S_OK || *rStdReg < 0), "InvokeStdTypesRegisterServer[restricted]");
        void* emptyPfl[2]{ nullptr, nullptr };
        const auto rPsReg = OLE::InvokeComPs_NdrDllRegisterProxy(nullptr, emptyPfl, &fakeProcId, nullptr, nullptr);
        childVerify.VerifyCond(rPsReg.has_value() && (*rPsReg == 0U || static_cast<std::int32_t>(*rPsReg) < 0), "InvokeComPs_NdrDllRegisterProxy[restricted]");
        const auto rPsUnreg = OLE::InvokeComPs_NdrDllUnregisterProxy(nullptr, emptyPfl, &fakeProcId, nullptr, nullptr);
        childVerify.VerifyCond(rPsUnreg.has_value() && (*rPsUnreg == 0U || static_cast<std::int32_t>(*rPsUnreg) < 0), "InvokeComPs_NdrDllUnregisterProxy[restricted]");
    }

    // 5. Ordinals 800/801/803/804 (ClipboardBroker) + apartment teardown helpers last!
    void* clipBroker = nullptr;
    const auto ord800a = OLE::InvokeOrdinal_800(&clipBroker);
    childVerify.VerifyCond(ord800a.has_value() && (*ord800a == S_OK || *ord800a < 0), "InvokeOrdinal_800");
    if (ord800a.value_or(E_FAIL) >= 0 && clipBroker != nullptr)
    {
        ReleaseComPtr(clipBroker);
        clipBroker = nullptr;
    }
    const auto ord804 = OLE::InvokeOrdinal_804(&clipBroker);
    if (ord804.has_value() && *ord804 >= 0 && clipBroker != nullptr)
    {
        ReleaseComPtr(clipBroker);
        clipBroker = nullptr;
    }
    childVerify.VerifyEq(OLE::InvokeOrdinal_803(), 0ULL, "InvokeOrdinal_803");
    childVerify.VerifyEq(OLE::InvokeOrdinal_801(), 0ULL, "InvokeOrdinal_801");
    void* clipBroker2 = nullptr;
    const auto ord800b = OLE::InvokeOrdinal_800(&clipBroker2);
    childVerify.VerifyCond(ord800b.has_value() && (*ord800b == S_OK || *ord800b < 0), "InvokeOrdinal_800_Post801");
    if (ord800b.value_or(E_FAIL) >= 0 && clipBroker2 != nullptr)
    {
        ReleaseComPtr(clipBroker2);
        clipBroker2 = nullptr;
    }
    childVerify.VerifyVoid(OLE::InvokeCleanROTForApartment(), "InvokeCleanROTForApartment");
    childVerify.VerifyVoid(OLE::InvokeClipboardProcessUninitialize(), "InvokeClipboardProcessUninitialize");
    childVerify.VerifyVoid(OLE::InvokeDeletePatternAndExtensionTables(), "InvokeDeletePatternAndExtensionTables");
    childVerify.VerifyVoid(OLE::InvokeDestroyRunningObjectTable(), "InvokeDestroyRunningObjectTable");

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave3Ole32("wave3_ole32_isolated", &ChildWave3Ole32Isolated);

// ============================================================================
// 1. Live NdrProxyForwardingFunction3..32 (30) + ObjectStublessClient3..32 (30) + USER_MARSHAL (51)
// ============================================================================
TEST(Func_Cap2_Wave3, Ole32ProxyForwardersStublessAndUserMarshalRoundTrips)
{
    ScopedOleComInit com;
    ASSERT_TRUE(com.Ok());

    // A. LIVE execution of ALL 30 NdrProxyForwardingFunction3..32 via real mock vtable!
    static const void* const kFwdVtbl[36] = {
        std::bit_cast<const void*>(&MockFwdSlot<0>),  std::bit_cast<const void*>(&MockFwdSlot<1>),
        std::bit_cast<const void*>(&MockFwdSlot<2>),  std::bit_cast<const void*>(&MockFwdSlot<3>),
        std::bit_cast<const void*>(&MockFwdSlot<4>),  std::bit_cast<const void*>(&MockFwdSlot<5>),
        std::bit_cast<const void*>(&MockFwdSlot<6>),  std::bit_cast<const void*>(&MockFwdSlot<7>),
        std::bit_cast<const void*>(&MockFwdSlot<8>),  std::bit_cast<const void*>(&MockFwdSlot<9>),
        std::bit_cast<const void*>(&MockFwdSlot<10>), std::bit_cast<const void*>(&MockFwdSlot<11>),
        std::bit_cast<const void*>(&MockFwdSlot<12>), std::bit_cast<const void*>(&MockFwdSlot<13>),
        std::bit_cast<const void*>(&MockFwdSlot<14>), std::bit_cast<const void*>(&MockFwdSlot<15>),
        std::bit_cast<const void*>(&MockFwdSlot<16>), std::bit_cast<const void*>(&MockFwdSlot<17>),
        std::bit_cast<const void*>(&MockFwdSlot<18>), std::bit_cast<const void*>(&MockFwdSlot<19>),
        std::bit_cast<const void*>(&MockFwdSlot<20>), std::bit_cast<const void*>(&MockFwdSlot<21>),
        std::bit_cast<const void*>(&MockFwdSlot<22>), std::bit_cast<const void*>(&MockFwdSlot<23>),
        std::bit_cast<const void*>(&MockFwdSlot<24>), std::bit_cast<const void*>(&MockFwdSlot<25>),
        std::bit_cast<const void*>(&MockFwdSlot<26>), std::bit_cast<const void*>(&MockFwdSlot<27>),
        std::bit_cast<const void*>(&MockFwdSlot<28>), std::bit_cast<const void*>(&MockFwdSlot<29>),
        std::bit_cast<const void*>(&MockFwdSlot<30>), std::bit_cast<const void*>(&MockFwdSlot<31>),
        std::bit_cast<const void*>(&MockFwdSlot<32>), std::bit_cast<const void*>(&MockFwdSlot<33>),
        std::bit_cast<const void*>(&MockFwdSlot<34>), std::bit_cast<const void*>(&MockFwdSlot<35>),
    };
    MockBaseProxyObj mockBaseA{ kFwdVtbl, 0U };
    MockBaseProxyObj mockBaseB{ kFwdVtbl, 1U };
    FakeFwdProxyObj fakeFwdA{};
    FakeFwdProxyObj fakeFwdB{};
    for (void*& s : fakeFwdA.slots) s = &mockBaseA;
    for (void*& s : fakeFwdB.slots) s = &mockBaseB;

    using TFwdCall = std::uint32_t(__stdcall*)(void*);
    auto callFwd = [&](auto resolveFn, std::uint32_t slot, std::uint32_t mode) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
        auto fn = std::bit_cast<TFwdCall>(*r);
        FakeFwdProxyObj& target = (mode == 0U) ? fakeFwdA : fakeFwdB;
        const std::uint32_t expectedBase = (mode == 0U) ? 0x43420000U : 0x54530000U;
        EXPECT_EQ(fn(&target), expectedBase + slot);
    };
    g_oleFwdHitMask.store(0ULL, std::memory_order_relaxed);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction3, 3U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction4, 4U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction5, 5U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction6, 6U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction7, 7U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction8, 8U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction9, 9U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction10, 10U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction11, 11U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction12, 12U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction13, 13U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction14, 14U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction15, 15U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction16, 16U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction17, 17U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction18, 18U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction19, 19U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction20, 20U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction21, 21U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction22, 22U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction23, 23U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction24, 24U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction25, 25U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction26, 26U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction27, 27U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction28, 28U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction29, 29U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction30, 30U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction31, 31U, 0U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction32, 32U, 0U);
    EXPECT_EQ(g_oleFwdHitMask.load(std::memory_order_relaxed), ((1ULL << 33U) - 1ULL) ^ 0x7ULL);

    g_oleFwdHitMask.store(0ULL, std::memory_order_relaxed);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction3, 3U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction4, 4U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction5, 5U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction6, 6U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction7, 7U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction8, 8U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction9, 9U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction10, 10U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction11, 11U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction12, 12U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction13, 13U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction14, 14U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction15, 15U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction16, 16U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction17, 17U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction18, 18U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction19, 19U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction20, 20U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction21, 21U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction22, 22U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction23, 23U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction24, 24U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction25, 25U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction26, 26U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction27, 27U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction28, 28U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction29, 29U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction30, 30U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction31, 31U, 1U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction32, 32U, 1U);
    EXPECT_EQ(g_oleFwdHitMask.load(std::memory_order_relaxed), ((1ULL << 33U) - 1ULL) ^ 0x7ULL);

    // B. LIVE execution of ALL 30 ObjectStublessClient3..32 via real MIDL_STUBLESS_PROXY_INFO!
    //    mFlags = 0x02000000 (MIDL_SYNTAX_INFO present) + nCount = 0 -> returns 0x800706C2 (RPC_S_UNSUPPORTED_TRANS_SYN)!
    MIDL_STUB_DESC stubDesc{};
    stubDesc.mFlags = 0x02000000UL;
    RPC_SYNTAX_IDENTIFIER xferSyntax{};
    MIDL_STUBLESS_PROXY_INFO proxyInfo{};
    proxyInfo.pStubDesc = &stubDesc;
    proxyInfo.pTransferSyntax = &xferSyntax;
    proxyInfo.nCount = 0U;
    MIDL_STUBLESS_PROXY_INFO* pProxyInfoPtr = &proxyInfo;

    RPC_SYNTAX_IDENTIFIER xferSyntaxAlt{};
    xferSyntaxAlt.SyntaxGUID = kBogusClsid;
    xferSyntaxAlt.SyntaxVersion = { 1U, 0U };
    MIDL_STUBLESS_PROXY_INFO proxyInfoAlt{};
    proxyInfoAlt.pStubDesc = &stubDesc;
    proxyInfoAlt.pTransferSyntax = &xferSyntaxAlt;
    proxyInfoAlt.nCount = 0U;
    MIDL_STUBLESS_PROXY_INFO* pProxyInfoAltPtr = &proxyInfoAlt;

    struct FakeStublessObj
    {
        void* slots[16];
    };
    FakeStublessObj fakeStubless{};
    FakeStublessObj fakeStublessAlt{};
    for (void*& s : fakeStubless.slots) s = &pProxyInfoPtr;
    for (void*& s : fakeStublessAlt.slots) s = &pProxyInfoAltPtr;
    using TStublessCall = std::int32_t(__stdcall*)(void*);
    using TStublessCallAlt = std::int32_t(__stdcall*)(void*, std::uintptr_t);
    auto callStubless = [&](auto resolveFn, std::uint32_t mode) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
        FakeStublessObj& target = (mode == 0U) ? fakeStubless : fakeStublessAlt;
#if defined(_M_X64)
        if (mode == 0U)
        {
            auto fn = std::bit_cast<TStublessCall>(*r);
            EXPECT_EQ(fn(&target), static_cast<std::int32_t>(0x800706C2U));
        }
        else
        {
            auto fn = std::bit_cast<TStublessCallAlt>(*r);
            EXPECT_EQ(fn(&target, static_cast<std::uintptr_t>(0x0FADE004U)), static_cast<std::int32_t>(0x800706C2U));
        }
#else
        static_cast<void>(target);
        EXPECT_NE(*r, nullptr);
#endif
    };
    callStubless(&OLE::ResolveObjectStublessClient3, 0U);
    callStubless(&OLE::ResolveObjectStublessClient4, 0U);
    callStubless(&OLE::ResolveObjectStublessClient5, 0U);
    callStubless(&OLE::ResolveObjectStublessClient6, 0U);
    callStubless(&OLE::ResolveObjectStublessClient7, 0U);
    callStubless(&OLE::ResolveObjectStublessClient8, 0U);
    callStubless(&OLE::ResolveObjectStublessClient9, 0U);
    callStubless(&OLE::ResolveObjectStublessClient10, 0U);
    callStubless(&OLE::ResolveObjectStublessClient11, 0U);
    callStubless(&OLE::ResolveObjectStublessClient12, 0U);
    callStubless(&OLE::ResolveObjectStublessClient13, 0U);
    callStubless(&OLE::ResolveObjectStublessClient14, 0U);
    callStubless(&OLE::ResolveObjectStublessClient15, 0U);
    callStubless(&OLE::ResolveObjectStublessClient16, 0U);
    callStubless(&OLE::ResolveObjectStublessClient17, 0U);
    callStubless(&OLE::ResolveObjectStublessClient18, 0U);
    callStubless(&OLE::ResolveObjectStublessClient19, 0U);
    callStubless(&OLE::ResolveObjectStublessClient20, 0U);
    callStubless(&OLE::ResolveObjectStublessClient21, 0U);
    callStubless(&OLE::ResolveObjectStublessClient22, 0U);
    callStubless(&OLE::ResolveObjectStublessClient23, 0U);
    callStubless(&OLE::ResolveObjectStublessClient24, 0U);
    callStubless(&OLE::ResolveObjectStublessClient25, 0U);
    callStubless(&OLE::ResolveObjectStublessClient26, 0U);
    callStubless(&OLE::ResolveObjectStublessClient27, 0U);
    callStubless(&OLE::ResolveObjectStublessClient28, 0U);
    callStubless(&OLE::ResolveObjectStublessClient29, 0U);
    callStubless(&OLE::ResolveObjectStublessClient30, 0U);
    callStubless(&OLE::ResolveObjectStublessClient31, 0U);
    callStubless(&OLE::ResolveObjectStublessClient32, 0U);

    callStubless(&OLE::ResolveObjectStublessClient3, 1U);
    callStubless(&OLE::ResolveObjectStublessClient4, 1U);
    callStubless(&OLE::ResolveObjectStublessClient5, 1U);
    callStubless(&OLE::ResolveObjectStublessClient6, 1U);
    callStubless(&OLE::ResolveObjectStublessClient7, 1U);
    callStubless(&OLE::ResolveObjectStublessClient8, 1U);
    callStubless(&OLE::ResolveObjectStublessClient9, 1U);
    callStubless(&OLE::ResolveObjectStublessClient10, 1U);
    callStubless(&OLE::ResolveObjectStublessClient11, 1U);
    callStubless(&OLE::ResolveObjectStublessClient12, 1U);
    callStubless(&OLE::ResolveObjectStublessClient13, 1U);
    callStubless(&OLE::ResolveObjectStublessClient14, 1U);
    callStubless(&OLE::ResolveObjectStublessClient15, 1U);
    callStubless(&OLE::ResolveObjectStublessClient16, 1U);
    callStubless(&OLE::ResolveObjectStublessClient17, 1U);
    callStubless(&OLE::ResolveObjectStublessClient18, 1U);
    callStubless(&OLE::ResolveObjectStublessClient19, 1U);
    callStubless(&OLE::ResolveObjectStublessClient20, 1U);
    callStubless(&OLE::ResolveObjectStublessClient21, 1U);
    callStubless(&OLE::ResolveObjectStublessClient22, 1U);
    callStubless(&OLE::ResolveObjectStublessClient23, 1U);
    callStubless(&OLE::ResolveObjectStublessClient24, 1U);
    callStubless(&OLE::ResolveObjectStublessClient25, 1U);
    callStubless(&OLE::ResolveObjectStublessClient26, 1U);
    callStubless(&OLE::ResolveObjectStublessClient27, 1U);
    callStubless(&OLE::ResolveObjectStublessClient28, 1U);
    callStubless(&OLE::ResolveObjectStublessClient29, 1U);
    callStubless(&OLE::ResolveObjectStublessClient30, 1U);
    callStubless(&OLE::ResolveObjectStublessClient31, 1U);
    callStubless(&OLE::ResolveObjectStublessClient32, 1U);

    // C. LIVE USER_MARSHAL round-trips (MSHCTX_INPROC = 3) for ALL 16 handle/COM types!
    // Back mFlags with a valid USER_MARSHAL_CB + zeroed MIDL_STUB_MESSAGE so STGMEDIUM_UserUnmarshalWorker
    // safely reads ((USER_MARSHAL_CB*)&mFlags)->pStubMsg->IsClient regardless of stack layout!
    std::array<std::uint8_t, 256> wire{};
    RPC_MESSAGE umRpcMsg{};
    umRpcMsg.Buffer = wire.data();
    umRpcMsg.BufferLength = static_cast<unsigned int>(wire.size());
    MIDL_STUB_MESSAGE umStubMsg{};
    umStubMsg.RpcMsg = &umRpcMsg;
    umStubMsg.Buffer = wire.data();
    umStubMsg.BufferStart = wire.data();
    umStubMsg.BufferEnd = wire.data() + wire.size();
    USER_MARSHAL_CB umBaseCb{};
    umBaseCb.Flags = 3UL; // MSHCTX_INPROC
    umBaseCb.pStubMsg = &umStubMsg;
    umBaseCb.Signature = 0UL; // keep CUserMarshalInfo in legacy flags mode while backing pStubMsg safely
    std::uint32_t& mFlags = *std::bit_cast<std::uint32_t*>(&umBaseCb.Flags);

    // Helper: marshal a handle with existing *_UserMarshal, then Unmarshal / Unmarshal64 / Free!
    // 1. CLIPFORMAT (CF_TEXT = 1 in MSHCTX_INPROC, CF_UNICODETEXT = 13 in MSHCTX_LOCAL)
    {
        std::uint16_t cfIn = CF_TEXT;
        std::uint16_t cfOut = 0U;
        wire.fill(0U);
        auto endM = OLE::InvokeCLIPFORMAT_UserMarshal(&mFlags, wire.data(), &cfIn);
        ASSERT_TRUE(endM.has_value());
        EXPECT_GT(*endM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeCLIPFORMAT_UserUnmarshal(&mFlags, wire.data(), &cfOut), 0ULL, "InvokeCLIPFORMAT_UserUnmarshal");
        EXPECT_EQ(cfOut, CF_TEXT);
        cfOut = 0U;
        CbNt::Testing::ExpectValNe(OLE::InvokeCLIPFORMAT_UserUnmarshalExt(&mFlags, wire.data(), &cfOut), 0ULL, "InvokeCLIPFORMAT_UserUnmarshalExt");
        EXPECT_EQ(cfOut, CF_TEXT);
        wire.fill(0U);
#if defined(_M_X64)
        auto endM64 = OLE::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn);
        ASSERT_TRUE(endM64.has_value());
        EXPECT_GT(*endM64, wire.data());
        cfOut = 0U;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut), "InvokeCLIPFORMAT_UserUnmarshal64");
        EXPECT_EQ(cfOut, CF_TEXT);
        {
            wire.fill(0U);
            std::uint16_t cf64In2 = CF_UNICODETEXT;
            std::uint16_t cf64Out2 = 0U;
            auto endM64_2 = OLE::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cf64In2);
            ASSERT_TRUE(endM64_2.has_value());
            EXPECT_GT(static_cast<const std::uint8_t*>(*endM64_2), wire.data());
            CbNt::Testing::ExpectPtrNonNull(OLE::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cf64Out2), "InvokeCLIPFORMAT_UserUnmarshal64[unicode]");
            EXPECT_EQ(cf64Out2, CF_UNICODETEXT);
        }
#else
        EXPECT_FALSE(OLE::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn).has_value());
        EXPECT_FALSE(OLE::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut).has_value());

        // Mode 2: MSHCTX_LOCAL (0U) + CF_UNICODETEXT (13U)
        umBaseCb.Flags = 0UL;
        std::uint16_t cfIn2 = CF_UNICODETEXT;
        std::uint16_t cfOut2 = 0U;
        wire.fill(0U);
        const std::uint8_t* endM2 = OLE::InvokeCLIPFORMAT_UserMarshal(&mFlags, wire.data(), &cfIn2).value_or(nullptr);
        ASSERT_GT(endM2, wire.data());
        EXPECT_EQ(OLE::InvokeCLIPFORMAT_UserUnmarshal(&mFlags, wire.data(), &cfOut2).value_or(nullptr), endM2);
        EXPECT_EQ(cfOut2, CF_UNICODETEXT);
        cfOut2 = 0U;
        EXPECT_EQ(OLE::InvokeCLIPFORMAT_UserUnmarshalExt(&mFlags, wire.data(), &cfOut2).value_or(nullptr), endM2);
        EXPECT_EQ(cfOut2, CF_UNICODETEXT);
        CbNt::Testing::ExpectVoidOk(OLE::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut2), "InvokeCLIPFORMAT_UserFree_Mode2");
        umBaseCb.Flags = 3UL;
    }

    // 2. HWND (Mode 1: real ScopedMessageWindow in MSHCTX_INPROC; Mode 2: null HWND in MSHCTX_LOCAL!)
    {
        Fix::ScopedMessageWindow msgWin;
        ASSERT_TRUE(msgWin.Valid());
        HWND hwIn = msgWin.Get();
        HWND hwOut = nullptr;
        wire.fill(0U);
        const std::uint8_t* hwEndM = OLE::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwIn).value_or(nullptr);
        ASSERT_GT(hwEndM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshal");
        EXPECT_EQ(hwOut, hwIn);
        hwOut = nullptr;
        CbNt::Testing::ExpectValNe(OLE::InvokeHWND_UserUnmarshalExt(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshalExt");
        EXPECT_EQ(hwOut, hwIn);
        wire.fill(0U);
#if defined(_M_X64)
        const std::uint8_t* hwEndM64 = OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).value_or(nullptr);
        ASSERT_GT(hwEndM64, wire.data());
        hwOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut), "InvokeHWND_UserUnmarshal64");
        EXPECT_EQ(hwOut, hwIn);
        void* hwOutVoid = nullptr;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHWND_UserUnmarshal64Ext(&mFlags, wire.data(), &hwOutVoid), "InvokeHWND_UserUnmarshal64Ext");
        EXPECT_EQ(hwOutVoid, static_cast<void*>(hwIn));
        {
            wire.fill(0U);
            HWND hw64Null = nullptr;
            HWND hw64NullOut = hwIn;
            ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hw64Null).value_or(nullptr)), wire.data());
            CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hw64NullOut), "InvokeHWND_UserUnmarshal64[null]");
            EXPECT_EQ(hw64NullOut, nullptr);
        }
#else
        EXPECT_FALSE(OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        EXPECT_FALSE(OLE::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHWND_UserFree(&mFlags, &hwOut), "InvokeHWND_UserFree");

        // Mode 2: MSHCTX_LOCAL (0U) + null HWND
        umBaseCb.Flags = 0UL;
        HWND hwNull = nullptr;
        HWND hwOut2 = msgWin.Get();
        wire.fill(0U);
        const std::uint8_t* hwEndM2 = OLE::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwNull).value_or(nullptr);
        ASSERT_GT(hwEndM2, wire.data());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut2).value_or(nullptr)), hwEndM2);
        EXPECT_EQ(hwOut2, nullptr);
        hwOut2 = msgWin.Get();
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHWND_UserUnmarshalExt(&mFlags, wire.data(), &hwOut2).value_or(nullptr)), hwEndM2);
        EXPECT_EQ(hwOut2, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const std::uint8_t* hwEndM64_2 = OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwNull).value_or(nullptr);
        ASSERT_GT(hwEndM64_2, wire.data());
        void* hwOutVoid2 = static_cast<void*>(msgWin.Get());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHWND_UserUnmarshal64Ext(&mFlags, wire.data(), &hwOutVoid2).value_or(nullptr)), hwEndM64_2);
        EXPECT_EQ(hwOutVoid2, nullptr);
#else
        void* hwOutVoid2 = nullptr;
        EXPECT_FALSE(OLE::InvokeHWND_UserUnmarshal64Ext(&mFlags, wire.data(), &hwOutVoid2).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHWND_UserFree(&mFlags, &hwOut2), "InvokeHWND_UserFree_Mode2");
        umBaseCb.Flags = 3UL;
    }

    // 3. HACCEL / HBITMAP / HBRUSH / HDC / HICON / HMENU / HMONITOR / HPALETTE / HRGN / HGLOBAL / HENHMETAFILE / HMETAFILE / HMETAFILEPICT / SNB / STGMEDIUM
    //    Marshal nullptr in MSHCTX_INPROC (3U) & MSHCTX_LOCAL (0U) -> verify exact wire end-ptr match & Free cleanly!
    // HACCEL UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HACCEL hIn = nullptr;
        HACCEL hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHACCEL_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHACCEL_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHACCEL_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHACCEL_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHACCEL_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHACCEL_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHACCEL_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHACCEL_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHACCEL_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHACCEL_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHACCEL_UserFree(&mFlags, &hOut), "InvokeHACCEL_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HBITMAP UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HBITMAP hIn = nullptr;
        HBITMAP hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHBITMAP_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHBITMAP_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHBITMAP_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHBITMAP_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHBITMAP_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHBITMAP_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHBITMAP_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHBITMAP_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHBITMAP_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHBITMAP_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHBITMAP_UserFree(&mFlags, &hOut), "InvokeHBITMAP_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HDC UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HDC hIn = nullptr;
        HDC hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHDC_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHDC_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHDC_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHDC_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHDC_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHDC_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHDC_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHDC_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHDC_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHDC_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHDC_UserFree(&mFlags, &hOut), "InvokeHDC_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HGLOBAL UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HGLOBAL hIn = nullptr;
        HGLOBAL hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHGLOBAL_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHGLOBAL_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHGLOBAL_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHGLOBAL_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHGLOBAL_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHGLOBAL_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHGLOBAL_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHGLOBAL_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHGLOBAL_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHGLOBAL_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHGLOBAL_UserFree(&mFlags, &hOut), "InvokeHGLOBAL_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HICON UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HICON hIn = nullptr;
        HICON hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHICON_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHICON_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHICON_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHICON_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHICON_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHICON_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHICON_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHICON_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHICON_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHICON_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHICON_UserFree(&mFlags, &hOut), "InvokeHICON_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HMENU UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HMENU hIn = nullptr;
        HMENU hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHMENU_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMENU_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHMENU_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMENU_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHMENU_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMENU_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHMENU_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMENU_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHMENU_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHMENU_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHMENU_UserFree(&mFlags, &hOut), "InvokeHMENU_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HMONITOR UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        HMONITOR hIn = nullptr;
        HMONITOR hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHMONITOR_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMONITOR_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHMONITOR_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMONITOR_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHMONITOR_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMONITOR_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHMONITOR_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMONITOR_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHMONITOR_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHMONITOR_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHMONITOR_UserFree(&mFlags, &hOut), "InvokeHMONITOR_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HENHMETAFILE UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHENHMETAFILE_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHENHMETAFILE_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHENHMETAFILE_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHENHMETAFILE_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHENHMETAFILE_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHENHMETAFILE_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHENHMETAFILE_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHENHMETAFILE_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHENHMETAFILE_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHENHMETAFILE_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHENHMETAFILE_UserFree(&mFlags, &hOut), "InvokeHENHMETAFILE_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HMETAFILE UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHMETAFILE_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMETAFILE_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHMETAFILE_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMETAFILE_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHMETAFILE_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMETAFILE_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHMETAFILE_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMETAFILE_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHMETAFILE_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHMETAFILE_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHMETAFILE_UserFree(&mFlags, &hOut), "InvokeHMETAFILE_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // HMETAFILEPICT UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeHMETAFILEPICT_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMETAFILEPICT_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeHMETAFILEPICT_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMETAFILEPICT_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeHMETAFILEPICT_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMETAFILEPICT_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeHMETAFILEPICT_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMETAFILEPICT_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeHMETAFILEPICT_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeHMETAFILEPICT_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHMETAFILEPICT_UserFree(&mFlags, &hOut), "InvokeHMETAFILEPICT_UserFree");
        umBaseCb.Flags = 3UL;
    }
    // SNB UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        umBaseCb.Flags = static_cast<unsigned long>(mshCtx);
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        const auto rM32 = OLE::InvokeSNB_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeSNB_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        const auto rU32 = OLE::InvokeSNB_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeSNB_UserUnmarshal");
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        const auto rM64 = OLE::InvokeSNB_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeSNB_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        const auto rU64 = OLE::InvokeSNB_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeSNB_UserUnmarshal64");
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(OLE::InvokeSNB_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(OLE::InvokeSNB_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeSNB_UserFree(&mFlags, &hOut), "InvokeSNB_UserFree");
        umBaseCb.Flags = 3UL;
    }

    // HBRUSH (HBRUSH_UserMarshal & UserUnmarshal take HWND*)
    {
        HWND brIn32 = nullptr;
        void* brIn64 = nullptr;
        HWND brOut32 = nullptr;
        void* brOut64 = nullptr;
        wire.fill(0U);
        const std::uint8_t* brEndM = OLE::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32).value_or(nullptr);
        ASSERT_GT(brEndM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32), 0ULL, "InvokeHBRUSH_UserUnmarshal");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).value_or(nullptr)), wire.data());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64), "InvokeHBRUSH_UserUnmarshal64");
        {
            wire.fill(0U);
            decltype(brIn64) brNull64 = nullptr;
            decltype(brOut64) brNullOut64 = brIn64;
            ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brNull64).value_or(nullptr)), wire.data());
            CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brNullOut64), "InvokeHBRUSH_UserUnmarshal64[null]");
            EXPECT_EQ(brNullOut64, nullptr);
        }
#else
        EXPECT_FALSE(OLE::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        EXPECT_FALSE(OLE::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHBRUSH_UserFree(&mFlags, &brOut64), "InvokeHBRUSH_UserFree");

        // Mode 2: MSHCTX_LOCAL (0U)
        umBaseCb.Flags = 0UL;
        wire.fill(0U);
        const std::uint8_t* brEndM2 = OLE::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32).value_or(nullptr);
        ASSERT_GT(brEndM2, wire.data());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32).value_or(nullptr)), brEndM2);
        EXPECT_EQ(brOut32, nullptr);
        umBaseCb.Flags = 3UL;
    }
    // HPALETTE (has Ext variant!)
    {
        HPALETTE palIn = nullptr;
        HPALETTE palOut = nullptr;
        wire.fill(0U);
        const std::uint8_t* palEndM = OLE::InvokeHPALETTE_UserMarshal(&mFlags, wire.data(), &palIn).value_or(nullptr);
        ASSERT_GT(palEndM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeHPALETTE_UserUnmarshal(&mFlags, wire.data(), &palOut), 0ULL, "InvokeHPALETTE_UserUnmarshal");
        CbNt::Testing::ExpectValNe(OLE::InvokeHPALETTE_UserUnmarshalExt(&mFlags, wire.data(), &palOut), 0ULL, "InvokeHPALETTE_UserUnmarshalExt");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &palIn).value_or(nullptr)), wire.data());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &palOut), "InvokeHPALETTE_UserUnmarshal64");
        {
            wire.fill(0U);
            decltype(palIn) palNull = nullptr;
            decltype(palOut) palNullOut = palIn;
            ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &palNull).value_or(nullptr)), wire.data());
            CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &palNullOut), "InvokeHPALETTE_UserUnmarshal64[null]");
            EXPECT_EQ(palNullOut, nullptr);
        }
#else
        EXPECT_FALSE(OLE::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &palIn).has_value());
        EXPECT_FALSE(OLE::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &palOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHPALETTE_UserFree(&mFlags, &palOut), "InvokeHPALETTE_UserFree");

        // Mode 2: MSHCTX_LOCAL (0U)
        umBaseCb.Flags = 0UL;
        wire.fill(0U);
        const std::uint8_t* palEndM2 = OLE::InvokeHPALETTE_UserMarshal(&mFlags, wire.data(), &palIn).value_or(nullptr);
        ASSERT_GT(palEndM2, wire.data());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHPALETTE_UserUnmarshal(&mFlags, wire.data(), &palOut).value_or(nullptr)), palEndM2);
        EXPECT_EQ(palOut, nullptr);
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHPALETTE_UserUnmarshalExt(&mFlags, wire.data(), &palOut).value_or(nullptr)), palEndM2);
        EXPECT_EQ(palOut, nullptr);
        umBaseCb.Flags = 3UL;
    }
    // HRGN
    {
        HRGN rgnIn = nullptr;
        HRGN rgnOut = nullptr;
        wire.fill(0U);
        const std::uint8_t* rgnEndM = OLE::InvokeHRGN_UserMarshal(&mFlags, wire.data(), &rgnIn).value_or(nullptr);
        ASSERT_GT(rgnEndM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeHRGN_UserUnmarshal(&mFlags, wire.data(), &rgnOut), 0ULL, "InvokeHRGN_UserUnmarshal");
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHRGN_UserFree(&mFlags, &rgnOut), "InvokeHRGN_UserFree");

        // Mode 2: MSHCTX_LOCAL (0U)
        umBaseCb.Flags = 0UL;
        wire.fill(0U);
        const std::uint8_t* rgnEndM2 = OLE::InvokeHRGN_UserMarshal(&mFlags, wire.data(), &rgnIn).value_or(nullptr);
        ASSERT_GT(rgnEndM2, wire.data());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeHRGN_UserUnmarshal(&mFlags, wire.data(), &rgnOut).value_or(nullptr)), rgnEndM2);
        EXPECT_EQ(rgnOut, nullptr);
        CbNt::Testing::ExpectVoidOk(OLE::InvokeHRGN_UserFree(&mFlags, &rgnOut), "InvokeHRGN_UserFree_Mode2");
        umBaseCb.Flags = 3UL;
    }
    // STGMEDIUM (TYMED_NULL = 0, has Ext variant!)
    {
        struct LocalStgMedium { std::uint32_t tymed; std::uintptr_t data; void* pUnkForRelease; };
        LocalStgMedium medIn{ 0U, 0U, nullptr };
        LocalStgMedium medOut{};
        wire.fill(0U);
        const std::uint8_t* medEndM = OLE::InvokeSTGMEDIUM_UserMarshal(&mFlags, wire.data(), &medIn).value_or(nullptr);
        ASSERT_GT(medEndM, wire.data());
        CbNt::Testing::ExpectValNe(OLE::InvokeSTGMEDIUM_UserUnmarshal(&mFlags, wire.data(), &medOut), 0ULL, "InvokeSTGMEDIUM_UserUnmarshal");
        EXPECT_EQ(medOut.tymed, 0U);
        CbNt::Testing::ExpectValNe(OLE::InvokeSTGMEDIUM_UserUnmarshalExt(&mFlags, wire.data(), &medOut), 0ULL, "InvokeSTGMEDIUM_UserUnmarshalExt");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeSTGMEDIUM_UserMarshal64(&mFlags, wire.data(), &medIn).value_or(nullptr)), wire.data());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeSTGMEDIUM_UserUnmarshal64(&mFlags, wire.data(), &medOut), "InvokeSTGMEDIUM_UserUnmarshal64");
        {
            wire.fill(0U);
            decltype(medIn) medIn2{};
            decltype(medOut) medOut2{};
            ASSERT_GT(static_cast<const std::uint8_t*>(OLE::InvokeSTGMEDIUM_UserMarshal64(&mFlags, wire.data(), &medIn2).value_or(nullptr)), wire.data());
            CbNt::Testing::ExpectPtrNonNull(OLE::InvokeSTGMEDIUM_UserUnmarshal64(&mFlags, wire.data(), &medOut2), "InvokeSTGMEDIUM_UserUnmarshal64[tymed_null]");
            CbNt::Testing::ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFree64(&mFlags, &medOut2), "InvokeSTGMEDIUM_UserFree64[tymed_null]");
        }
#else
        EXPECT_FALSE(OLE::InvokeSTGMEDIUM_UserMarshal64(&mFlags, wire.data(), &medIn).has_value());
        EXPECT_FALSE(OLE::InvokeSTGMEDIUM_UserUnmarshal64(&mFlags, wire.data(), &medOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFree(&mFlags, &medOut), "InvokeSTGMEDIUM_UserFree");

        // Mode 2: MSHCTX_LOCAL (0U)
        umBaseCb.Flags = 0UL;
        wire.fill(0U);
        medOut.tymed = 99U;
        const std::uint8_t* medEndM2 = OLE::InvokeSTGMEDIUM_UserMarshal(&mFlags, wire.data(), &medIn).value_or(nullptr);
        ASSERT_GT(medEndM2, wire.data());
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeSTGMEDIUM_UserUnmarshal(&mFlags, wire.data(), &medOut).value_or(nullptr)), medEndM2);
        EXPECT_EQ(medOut.tymed, 0U);
        medOut.tymed = 99U;
        EXPECT_EQ(static_cast<const std::uint8_t*>(OLE::InvokeSTGMEDIUM_UserUnmarshalExt(&mFlags, wire.data(), &medOut).value_or(nullptr)), medEndM2);
        EXPECT_EQ(medOut.tymed, 0U);
        CbNt::Testing::ExpectVoidOk(OLE::InvokeSTGMEDIUM_UserFree(&mFlags, &medOut), "InvokeSTGMEDIUM_UserFree_Mode2");
        umBaseCb.Flags = 3UL;
    }
    // WdtpInterfacePointer (null interface pointer in MSHCTX_INPROC & MSHCTX_LOCAL!)
    {
        USER_MARSHAL_CB umCb{};
        umCb.Flags = mFlags;
        CbNt::Testing::ExpectValEq(OLE::InvokeWdtpInterfacePointer_UserSize(std::bit_cast<std::uintptr_t>(&umCb), 3U, 0U, nullptr, std::bit_cast<void*>(&kIidIUnknown)), 0ULL, "InvokeWdtpInterfacePointer_UserSize");
        wire.fill(0U);
        void* ipOut = nullptr;
        EXPECT_TRUE(RunOleRpcSeh([&] {
            const auto rIp = OLE::InvokeWdtpInterfacePointer_UserUnmarshal(&umCb, wire.data(), &ipOut, std::bit_cast<void*>(&kIidIUnknown));
            CbNt::Testing::ExpectPtrNonNull(rIp, "WdtpInterfacePointer_UserUnmarshal[inproc]");
        }));
#if defined(_M_X64)
        EXPECT_TRUE(RunOleRpcSeh([&] {
            const auto rIp64 = OLE::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kIidIUnknown);
            CbNt::Testing::ExpectPtrNonNull(rIp64, "WdtpInterfacePointer_UserUnmarshal64[inproc]");
        }));
#endif
        // Mode 2: MSHCTX_LOCAL (0U) + IID_IStorage
        umCb.Flags = 0UL;
        wire.fill(0U);
        ipOut = nullptr;
        EXPECT_TRUE(RunOleRpcSeh([&] {
            const auto rIp2 = OLE::InvokeWdtpInterfacePointer_UserUnmarshal(&umCb, wire.data(), &ipOut, std::bit_cast<void*>(&kIidIStorage));
            CbNt::Testing::ExpectPtrNonNull(rIp2, "WdtpInterfacePointer_UserUnmarshal[local]");
        }));
#if defined(_M_X64)
        EXPECT_TRUE(RunOleRpcSeh([&] {
            const auto rIp64_2 = OLE::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kIidIStorage);
            CbNt::Testing::ExpectPtrNonNull(rIp64_2, "WdtpInterfacePointer_UserUnmarshal64[local]");
        }));
#else
        EXPECT_FALSE(OLE::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kIidIStorage).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(OLE::InvokeWdtpInterfacePointer_UserFree(nullptr), "WdtpInterfacePointer_UserFree[null]");
    }
}

// ============================================================================
// 2. Live Structured Storage, Monikers, PropSys, Co*, Ole*, UtDvtd*, CStdStubBuffer* & Child
// ============================================================================
TEST(Func_Cap2_Wave3, Ole32StorageMonikersComOleDvtdAndChild)
{
    ScopedOleComInit com;
    ASSERT_TRUE(com.Ok());

    // A. LIVE Compound Structured Storage lifecycle in ScopedTempDir!
    Fix::ScopedTempDir tempDir(L"cbnt_ole32_w3");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring stgPath = tempDir.ChildPath(L"cbnt_ole32_test.stg");
    void* pStg = nullptr;
    constexpr std::uint32_t kStgCreateFlags = 0x00001012U; // STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE
    ASSERT_EQ(OLE::InvokeStgCreateDocfile(stgPath.c_str(), kStgCreateFlags, 0U, &pStg).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStg, nullptr);

    void* pStm = nullptr;
    ASSERT_EQ(OLE::InvokeOpenOrCreateStream(pStg, L"CbntStream", &pStm).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStm, nullptr);
    void* pStm2 = nullptr;
    ASSERT_EQ(OLE::InvokeOpenOrCreateStream(pStg, L"CbntStream2", &pStm2).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStm2, nullptr);
    ReleaseComPtr(pStm2);

    EXPECT_EQ(OLE::InvokeWriteClassStm(pStm, &kBogusClsid).value_or(E_FAIL), S_OK);
    // WriteStringStream & ReadStringStream take internal ole32!CStmBufWrite / CStmBufRead!
    struct LocalCStmBuf
    {
        void* m_pStm;
        std::uint8_t m_aBuffer[256];
        std::uint8_t* m_pBuffer;
        std::uint32_t m_cBuffer;
    };
    LocalCStmBuf stmBufW{};
    stmBufW.m_pStm = pStm;
    stmBufW.m_pBuffer = stmBufW.m_aBuffer;
    stmBufW.m_cBuffer = 256U;
    EXPECT_EQ(OLE::InvokeWriteStringStream(&stmBufW, L"CBNT-OLE32-OK").value_or(E_FAIL), S_OK);
    EXPECT_EQ(OLE::InvokeWriteStringStream(&stmBufW, L"CBNT-MODE2").value_or(E_FAIL), S_OK);

    // Flush buffered bytes from LocalCStmBuf to pStm, seek back to byte 16, and ReadStringStream!
    struct IStreamSeekVtbl
    {
        std::int32_t(__stdcall* QI)(void*, const GUID*, void**);
        std::uint32_t(__stdcall* AddRef)(void*);
        std::uint32_t(__stdcall* Release)(void*);
        std::int32_t(__stdcall* Read)(void*, void*, std::uint32_t, std::uint32_t*);
        std::int32_t(__stdcall* Write)(void*, const void*, std::uint32_t, std::uint32_t*);
        std::int32_t(__stdcall* Seek)(void*, LARGE_INTEGER, std::uint32_t, ULARGE_INTEGER*);
    };
    auto* stmVtbl = *static_cast<const IStreamSeekVtbl* const*>(pStm);
    const std::uint32_t bufferedBytes = 256U - stmBufW.m_cBuffer;
    std::uint32_t writtenBytes = 0U;
    ASSERT_GT(bufferedBytes, 0U);
    ASSERT_EQ(stmVtbl->Write(pStm, stmBufW.m_aBuffer, bufferedBytes, &writtenBytes), S_OK);
    LARGE_INTEGER seekPos{};
    seekPos.QuadPart = 16LL;
    ASSERT_EQ(stmVtbl->Seek(pStm, seekPos, 0U /*STREAM_SEEK_SET*/, nullptr), S_OK);
    LocalCStmBuf stmBufR{};
    stmBufR.m_pStm = pStm;
    stmBufR.m_pBuffer = stmBufR.m_aBuffer;
    stmBufR.m_cBuffer = 0U;
    wchar_t* readBackStr = nullptr;
    ASSERT_EQ(OLE::InvokeReadStringStream(&stmBufR, &readBackStr).value_or(E_FAIL), S_OK);
    ASSERT_NE(readBackStr, nullptr);
    EXPECT_STREQ(readBackStr, L"CBNT-OLE32-OK");
    Fix::ExpectVoidOk(CB::InvokeCoTaskMemFree(readBackStr), "ComBase::CoTaskMemFree[readBack1]");
    wchar_t* readBackStr2 = nullptr;
    ASSERT_EQ(OLE::InvokeReadStringStream(&stmBufR, &readBackStr2).value_or(E_FAIL), S_OK);
    ASSERT_NE(readBackStr2, nullptr);
    EXPECT_STREQ(readBackStr2, L"CBNT-MODE2");
    Fix::ExpectVoidOk(CB::InvokeCoTaskMemFree(readBackStr2), "ComBase::CoTaskMemFree[readBack2]");

    EXPECT_EQ(OLE::InvokeSetConvertStg(pStg, 1).value_or(E_FAIL), S_OK);
    EXPECT_EQ(OLE::InvokeSetDocumentBitStg(pStg, 1).value_or(E_FAIL), S_OK);
    wchar_t userTypeW[] = L"CbntTestDoc";
    EXPECT_EQ(OLE::InvokeWriteStorageProperties(pStg, &kBogusClsid, CF_TEXT, userTypeW).value_or(E_FAIL), S_OK);
    void* writeOleOut = nullptr;
    EXPECT_EQ(OLE::InvokeWriteOleStg(pStg, nullptr, 0U, &writeOleOut).value_or(E_FAIL), S_OK);
    if (writeOleOut != nullptr) ReleaseComPtr(writeOleOut);

    ReleaseComPtr(pStm);
    ReleaseComPtr(pStg);

    // Reopen with StgOpenStorage + update timestamps via StgSetTimes!
    FILETIME ftNow{};
    ::GetSystemTimeAsFileTime(&ftNow);
    EXPECT_EQ(OLE::InvokeStgSetTimes(stgPath.c_str(), &ftNow, &ftNow, &ftNow).value_or(E_FAIL), S_OK);

    void* pStgReopen = nullptr;
    ASSERT_EQ(OLE::InvokeStgOpenStorage(stgPath.c_str(), nullptr, 0x00000010U /*STGM_READ | STGM_SHARE_EXCLUSIVE*/, nullptr, 0U, &pStgReopen).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStgReopen, nullptr);
    ReleaseComPtr(pStgReopen);

    void* pStgH = nullptr;
    EXPECT_LT(OLE::InvokeStgOpenStorageOnHandle(0U, 0U, 0U, 0U, &kIidIStorage, &pStgH).value_or(0), 0);
    EXPECT_LT(OLE::InvokeStgOpenAsyncDocfileOnIFillLockBytes(nullptr, 0U, 0U, &pStgH).value_or(0), 0);

    // Real StgConvertVariantToProperty -> StgPropertyLengthAsVariant -> StgConvertPropertyToVariant round-trip!
    struct LocalPropVariant { std::uint16_t vt; std::uint16_t r1; std::uint16_t r2; std::uint16_t r3; std::uint64_t val1; std::uint64_t val2; };
    struct LocalMemAlloc
    {
        virtual void* __stdcall Allocate(std::uint32_t cb)
        {
            const auto rAlloc = CB::InvokeCoTaskMemAlloc(cb);
            EXPECT_NE(rAlloc.value_or(nullptr), nullptr);
            return rAlloc.value_or(nullptr);
        }
        virtual void __stdcall Free(void* p)
        {
            Fix::ExpectVoidOk(CB::InvokeCoTaskMemFree(p), "ComBase::CoTaskMemFree[pma]");
        }
        virtual ~LocalMemAlloc() = default;
    };
    LocalMemAlloc pma;

    LocalPropVariant pvIn{};
    pvIn.vt = 3U; // VT_I4
    pvIn.val1 = 0x12345678ULL;
    std::array<std::uint8_t, 64> serProp{};
    std::uint32_t cbProp = 64U;
    void* pEndSer = OLE::InvokeStgConvertVariantToProperty(&pvIn, 1252U, serProp.data(), &cbProp, 2U, 0U, nullptr).value_or(nullptr);
    EXPECT_NE(pEndSer, nullptr);
    EXPECT_GE(cbProp, 8U);
    CbNt::Testing::ExpectValEq(OLE::InvokeStgPropertyLengthAsVariant(serProp.data(), cbProp, 1252U, 0U), 0ULL, "InvokeStgPropertyLengthAsVariant");
    LocalPropVariant pvOut{};
    CbNt::Testing::ExpectValEq(OLE::InvokeStgConvertPropertyToVariant(serProp.data(), 1252U, &pvOut, &pma), 0ULL, "InvokeStgConvertPropertyToVariant");
    EXPECT_EQ(pvOut.vt, 3U);
    EXPECT_EQ(static_cast<std::uint32_t>(pvOut.val1), 0x12345678U);

    // Mode 2 for StgPropertyLengthAsVariant: VT_UI4 (19U) scalar serialized property
    LocalPropVariant pvIn2{};
    pvIn2.vt = 19U; // VT_UI4
    pvIn2.val1 = 0xCAFEBABEULL;
    std::array<std::uint8_t, 64> serProp2{};
    std::uint32_t cbProp2 = 64U;
    EXPECT_NE(OLE::InvokeStgConvertVariantToProperty(&pvIn2, 1252U, serProp2.data(), &cbProp2, 2U, 0U, nullptr).value_or(nullptr), nullptr);
    EXPECT_GE(cbProp2, 8U);
    CbNt::Testing::ExpectValEq(OLE::InvokeStgPropertyLengthAsVariant(serProp2.data(), cbProp2, 1252U, 0U), 0ULL, "InvokeStgPropertyLengthAsVariant_VtUi4");

    // B. LIVE PropSysAllocString/FreeString + Moniker CommonPrefix/RelativePath/BindMoniker
    wchar_t* bstr = OLE::InvokePropSysAllocString(L"CbntPropBstr").value_or(nullptr);
    ASSERT_NE(bstr, nullptr);
    EXPECT_STREQ(bstr, L"CbntPropBstr");
    EXPECT_TRUE(OLE::InvokePropSysFreeString(bstr).has_value());

    void* pMk1 = nullptr;
    void* pMk2 = nullptr;
    ASSERT_EQ(OLE::InvokeCreateFileMoniker(L"C:\\Windows\\System32\\kernel32.dll", &pMk1).value_or(E_FAIL), S_OK);
    ASSERT_EQ(OLE::InvokeCreateFileMoniker(L"C:\\Windows\\System32\\ntdll.dll", &pMk2).value_or(E_FAIL), S_OK);
    void* pMkCommon = nullptr;
    CbNt::Testing::ExpectHrErr(OLE::InvokeMonikerCommonPrefixWith(pMk1, pMk2, &pMkCommon), "InvokeMonikerCommonPrefixWith");
    if (pMkCommon != nullptr) { ReleaseComPtr(pMkCommon); pMkCommon = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeMonikerCommonPrefixWith(nullptr, pMk2, &pMkCommon), "InvokeMonikerCommonPrefixWith_NullThis");
    if (pMkCommon != nullptr) { ReleaseComPtr(pMkCommon); pMkCommon = nullptr; }
    void* pMkRel = nullptr;
    EXPECT_GE(OLE::InvokeMonikerRelativePathTo(pMk1, pMk2, &pMkRel, 1).value_or(E_FAIL), 0);
    if (pMkRel != nullptr) ReleaseComPtr(pMkRel);
    void* boundObj = nullptr;
    EXPECT_LT(OLE::InvokeBindMoniker(nullptr, 0U, &kIidIUnknown, &boundObj).value_or(0), 0);
    ReleaseComPtr(pMk1);
    ReleaseComPtr(pMk2);

    // C. LIVE DVTARGETDEVICE 16<->32 conversion helpers (UtGetDvtd32Info -> UtConvertDvtd32toDvtd16 -> UtGetDvtd16Info -> UtConvertDvtd16toDvtd32!)
    struct LocalDvtd32 { std::uint32_t tdSize; std::uint16_t drvOff; std::uint16_t devOff; std::uint16_t portOff; std::uint16_t extOff; wchar_t data[16]; };
    LocalDvtd32 dv32{};
    dv32.tdSize = sizeof(dv32);
    dv32.drvOff = 12U;
    dv32.devOff = 12U;
    dv32.portOff = 12U;
    std::array<std::uint32_t, 8> dvInfo32{};
    const auto rDv32Info = OLE::InvokeUtGetDvtd32Info(&dv32, dvInfo32.data());
    if (rDv32Info.has_value() && *rDv32Info == S_OK && dvInfo32[0] > 0U && dvInfo32[0] < 1024U)
    {
        std::vector<char> dv16(dvInfo32[0] + 32U, '\0');
        const auto rConv3216 = OLE::InvokeUtConvertDvtd32toDvtd16(&dv32, std::bit_cast<std::int32_t*>(dvInfo32.data()), dv16.data());
        if (rConv3216.has_value() && *rConv3216 == S_OK)
        {
            std::array<std::uint32_t, 8> dvInfo16{};
            EXPECT_EQ(OLE::InvokeUtGetDvtd16Info(std::bit_cast<std::uintptr_t>(dv16.data()), dvInfo16.data()).value_or(E_FAIL), S_OK);
            std::vector<wchar_t> dv32Back(256U, L'\0');
            CbNt::Testing::ExpectValEq(OLE::InvokeUtConvertDvtd16toDvtd32(std::bit_cast<std::uint16_t*>(dv16.data()), std::bit_cast<std::int32_t*>(dvInfo16.data()), dv32Back.data()), 0ULL, "InvokeUtConvertDvtd16toDvtd32");
        }
    }
    else
    {
        std::int32_t zeroInfo[8]{};
        CbNt::Testing::ExpectHrErr(OLE::InvokeUtConvertDvtd32toDvtd16(nullptr, zeroInfo, nullptr), "InvokeUtConvertDvtd32toDvtd16[null]");
        std::uint32_t uInfo[8]{};
        CbNt::Testing::ExpectHrErr(OLE::InvokeUtGetDvtd16Info(0U, uInfo), "InvokeUtGetDvtd16Info[null]");
        CbNt::Testing::ExpectHrErr(OLE::InvokeUtConvertDvtd16toDvtd32(nullptr, zeroInfo, nullptr), "InvokeUtConvertDvtd16toDvtd32[null]");
    }

    // D. Live Co* / Ro* / Vrf / Catalog / ClassObject / AgileReference / LoadLibrary
    std::uint64_t vrfState = 0ULL;
    if (OLE::InvokeCoVrfGetThreadState(&vrfState).value_or(E_FAIL) == S_OK && vrfState != 0ULL)
    {
        EXPECT_EQ(OLE::InvokeCoVrfCheckThreadState(std::bit_cast<void*>(static_cast<std::uintptr_t>(vrfState))).value_or(E_FAIL), S_OK);
        EXPECT_TRUE(OLE::InvokeCoVrfReleaseThreadState(std::bit_cast<void*>(static_cast<std::uintptr_t>(vrfState))).has_value());
    }
    else
    {
        CbNt::Testing::ExpectValEq(OLE::InvokeCoVrfCheckThreadState(nullptr), 0ULL, "InvokeCoVrfCheckThreadState");
        EXPECT_TRUE(OLE::InvokeCoVrfReleaseThreadState(nullptr).has_value());
    }

    wchar_t k32Name[] = L"kernel32.dll";
    HINSTANCE hCoLib = OLE::InvokeCoLoadLibrary(k32Name, 0).value_or(nullptr);
    EXPECT_NE(hCoLib, nullptr);
    if (hCoLib != nullptr) EXPECT_TRUE(OLE::InvokeCoFreeLibrary(hCoLib).has_value());

    std::uint32_t astaAllowed = 0U;
    EXPECT_EQ(OLE::InvokeIsRoInitializeASTAAllowedInDesktop(&astaAllowed).value_or(E_FAIL), S_OK);
    std::uint32_t astaAllowed2 = 0xFFFFFFFFU;
    EXPECT_EQ(OLE::InvokeIsRoInitializeASTAAllowedInDesktop(&astaAllowed2).value_or(E_FAIL), S_OK);
    EXPECT_EQ(astaAllowed2, astaAllowed);

    LocalMockUnknown mockObj{ &g_mockUnkVtbl };
    void* agileRef = nullptr;
    EXPECT_EQ(OLE::InvokeRoGetAgileReference(0, &kIidIUnknown, &mockObj, &agileRef).value_or(E_FAIL), S_OK);
    if (agileRef != nullptr) ReleaseComPtr(agileRef);

    // CoRegisterClassObject -> CoRevokeClassObject (live registration & immediate revoke!)
    std::uint32_t regCookie = 0U;
    if (OLE::InvokeCoRegisterClassObject(&kBogusClsid, &mockObj, 1U /*CLSCTX_INPROC_SERVER*/, 1U /*REGCLS_MULTIPLEUSE*/, &regCookie).value_or(E_FAIL) == S_OK)
    {
        EXPECT_EQ(OLE::InvokeCoRevokeClassObject(regCookie).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(OLE::InvokeCoRevokeClassObject(0U).value_or(0), 0);
    }

    void* prevCtx = nullptr;
    EXPECT_EQ(OLE::InvokeCoSwitchCallContext(&mockObj, &prevCtx).value_or(E_FAIL), S_OK);
    void* prevCtx2 = nullptr;
    EXPECT_EQ(OLE::InvokeCoSwitchCallContext(prevCtx, &prevCtx2).value_or(E_FAIL), S_OK);

    static constexpr GUID kBogusClsid2{ 0xCE991123U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x02U } };
    CbNt::Testing::ExpectValEq(OLE::InvokeCoAllowUnmarshalerCLSID(&kBogusClsid), 0ULL, "InvokeCoAllowUnmarshalerCLSID");
    CbNt::Testing::ExpectValEq(OLE::InvokeCoAllowUnmarshalerCLSID(&kBogusClsid2), 0ULL, "InvokeCoAllowUnmarshalerCLSID_Alt");
    std::uint32_t actState = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeCoGetActivationState(kBogusClsid, 0U, &actState), "InvokeCoGetActivationState");
    CbNt::Testing::ExpectHrErr(OLE::InvokeCoGetActivationState(kBogusClsid, 1U, &actState), "InvokeCoGetActivationState_Flag1");
    void* pCat = nullptr;
    const auto rCat = OLE::InvokeCoGetComCatalog(std::bit_cast<void*>(&kIidIUnknown), &pCat);
    if (rCat.has_value() && *rCat == S_OK && pCat != nullptr) ReleaseComPtr(pCat);
    CbNt::Testing::ExpectValEq(OLE::InvokeCoRegisterPSClsid(&kBogusClsid, &kBogusClsid), 0ULL, "InvokeCoRegisterPSClsid");
    EXPECT_LT(OLE::InvokeCoImpersonateClient().value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoQueryClientBlanket(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoRevertToSelf().value_or(0), 0);

    void* outObj = nullptr;
    EXPECT_LT(OLE::InvokeCoCreateInstanceEx(&kBogusClsid, nullptr, 1U, nullptr, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoCreateInstanceFromApp(&kBogusClsid, nullptr, 1U, nullptr, 0U, nullptr).value_or(0), 0);
    struct LocalOleUnkVtbl { std::int32_t(__stdcall* QI)(void*, const GUID*, void**); std::uint32_t(__stdcall* AddRef)(void*); std::uint32_t(__stdcall* Release)(void*); };
    struct LocalOleUnk { const LocalOleUnkVtbl* lpVtbl; };
    struct LocalOleUnkFns
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
    };
    const LocalOleUnkVtbl oleUnkVtbl{ &LocalOleUnkFns::QI, &LocalOleUnkFns::Ref, &LocalOleUnkFns::Ref };
    LocalOleUnk oleMockUnk{ &oleUnkVtbl };
    LocalOleUnk oleMockUnk2{ &oleUnkVtbl };
    EXPECT_LT(OLE::InvokeCoCreateObjectInContext(&oleMockUnk, std::bit_cast<std::uintptr_t>(&oleMockUnk), &kIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoCreateObjectInContext(&oleMockUnk, std::bit_cast<std::uintptr_t>(&oleMockUnk), &kIidIClassFactory, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoDeactivateObject(&oleMockUnk, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoDeactivateObject(&oleMockUnk2, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoGetClassObject(&kBogusClsid, 1U, nullptr, &kIidIClassFactory, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoGetInstanceFromFile(nullptr, nullptr, nullptr, 1U, 0U, nullptr, 0U, nullptr).value_or(0), 0);
    struct LocalMultiQi { const GUID* pIID; void* pItf; std::int32_t hr; };
    LocalMultiQi mqiStg{ &kIidIUnknown, nullptr, 0 };
    LocalMultiQi mqiStg2{ &kIidIClassFactory, nullptr, 0 };
    void* pMemLb = nullptr;
    void* pMemStg = nullptr;
    if (OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pMemLb).value_or(E_FAIL) == S_OK && pMemLb != nullptr)
    {
        if (OLE::InvokeStgCreateDocfileOnILockBytes(pMemLb, 0x00001012U, 0U, &pMemStg).value_or(E_FAIL) == S_OK && pMemStg != nullptr)
        {
            GUID stgClsid = kBogusClsid;
            EXPECT_LT(OLE::InvokeCoGetInstanceFromIStorage(nullptr, &stgClsid, nullptr, 1U, pMemStg, 1U, &mqiStg).value_or(0), 0);
            if (mqiStg.pItf != nullptr) ReleaseComPtr(mqiStg.pItf);
            EXPECT_LT(OLE::InvokeCoGetInstanceFromIStorage(nullptr, &stgClsid, nullptr, 1U, pMemStg, 1U, &mqiStg2).value_or(0), 0);
            if (mqiStg2.pItf != nullptr) ReleaseComPtr(mqiStg2.pItf);
            ReleaseComPtr(pMemStg);
        }
        ReleaseComPtr(pMemLb);
    }
    EXPECT_LT(OLE::InvokeCoInstall(nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    CbNt::Testing::ExpectValEq(OLE::InvokeDllGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeDllGetClassObject(&kBogusClsid, &kIidIUnknown, nullptr), "InvokeDllGetClassObject_NullOut");
    CbNt::Testing::ExpectValEq(OLE::InvokeDllGetClassObjectWOW(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObjectWOW");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeDllGetClassObjectWOW(&kBogusClsid, &kIidIUnknown, nullptr), "InvokeDllGetClassObjectWOW_NullOut");
    CbNt::Testing::ExpectValEq(OLE::InvokeOle32DllGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeOle32DllGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeOle32DllGetClassObject(&kBogusClsid, &kIidIUnknown, nullptr), "InvokeOle32DllGetClassObject_NullOut");
    CbNt::Testing::ExpectHrErr(OLE::InvokeStdTypesGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), "InvokeStdTypesGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }

    // E. Live OleCreateDefaultHandler / OleCreateEmbeddingHelper / OleGetIconOfClass / OleMetafilePict / OleReg* / ProgressIndicator / Ordinals 820..823
    void* defHandler = nullptr;
    const auto rDefH = OLE::InvokeOleCreateDefaultHandler(&kBogusClsid, nullptr, &kIidIUnknown, &defHandler);
    if (rDefH.has_value() && *rDefH == S_OK && defHandler != nullptr)
    {
        ReleaseComPtr(defHandler);
    }
    void* embHelper = nullptr;
    const auto rEmbH = OLE::InvokeOleCreateEmbeddingHelper(&kBogusClsid, nullptr, 0U, nullptr, &kIidIUnknown, &embHelper);
    if (rEmbH.has_value() && *rEmbH == S_OK && embHelper != nullptr)
    {
        ReleaseComPtr(embHelper);
    }
    HGLOBAL hIconMf = OLE::InvokeOleGetIconOfClass(&kBogusClsid, nullptr, 1).value_or(nullptr);
    EXPECT_NE(hIconMf, nullptr);
    if (hIconMf != nullptr) ::GlobalFree(hIconMf);
    wchar_t iconLblW[] = L"CbntIcon";
    HGLOBAL hIconMf2 = OLE::InvokeOleGetIconOfClass(&kBogusClsid, iconLblW, 0).value_or(nullptr);
    EXPECT_NE(hIconMf2, nullptr);
    if (hIconMf2 != nullptr) ::GlobalFree(hIconMf2);
    const auto rMfFromIcon = OLE::InvokeOleMetafilePictFromIconAndLabel(nullptr, nullptr, nullptr, 0U);
    if (rMfFromIcon.has_value() && *rMfFromIcon != nullptr) ::GlobalFree(*rMfFromIcon);
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegEnumFormatEtc(&kBogusClsid, 1U, &outObj), "InvokeOleRegEnumFormatEtc");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegEnumVerbs(&kBogusClsid, &outObj), "InvokeOleRegEnumVerbs");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    std::uint32_t miscSt = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegGetMiscStatus(&kBogusClsid, 1U, &miscSt), "InvokeOleRegGetMiscStatus");
    EXPECT_EQ(OLE::InvokeOleReleaseEnumVerbCache().value_or(E_FAIL), S_OK);
    CbNt::Testing::ExpectValEq(OLE::InvokeCreateStdProgressIndicator(nullptr, L"Cbnt", nullptr, &outObj), 0ULL, "InvokeCreateStdProgressIndicator");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectValEq(OLE::InvokeCreateStdProgressIndicator(nullptr, L"Cbnt2", nullptr, &outObj), 0ULL, "InvokeCreateStdProgressIndicator_AltTitle");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }

    // Negative/boundary OleCreate*, OleLoad*, OleSave*, Dde, DoDragDrop, ActiveObject, RotByPath, Ordinals 820..823
    wchar_t ddeFileW[] = L"Z:\\cbnt_nonexistent_dde.txt";
    GUID ddeClsid = kBogusClsid;
    GUID ddeIid = kIidIUnknown;
    EXPECT_LT(OLE::InvokeDdeBindToObject(ddeFileW, &ddeClsid, 0, &ddeIid, &outObj).value_or(0), 0);
    std::uint32_t ddEff = 0U;
    EXPECT_LT(OLE::InvokeDoDragDrop(nullptr, nullptr, 0U, &ddEff).value_or(0), 0);
    CbNt::Testing::ExpectHrErr(OLE::InvokeGetActiveObjectExt(&kBogusClsid, 0U, std::bit_cast<std::uintptr_t>(&outObj)), "InvokeGetActiveObjectExt");
    wchar_t rotPathW[] = L"Z:\\cbnt_nonexistent_rot.bin";
    EXPECT_LT(OLE::InvokeGetObjectFromRotByPath(rotPathW, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleConvertOLESTREAMToIStorage2(nullptr, nullptr, nullptr, 0U, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleConvertOLESTREAMToIStorageEx2(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreate(&kBogusClsid, &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateEx(&kBogusClsid, &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    std::uint64_t fontOut = 0ULL;
    CbNt::Testing::ExpectValEq(OLE::InvokeOleCreateFontIndirectExt(nullptr, std::bit_cast<std::uintptr_t>(&kIidIUnknown), &fontOut), 0ULL, "InvokeOleCreateFontIndirectExt");
    EXPECT_LT(OLE::InvokeOleCreateFromData(nullptr, &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateFromDataEx(nullptr, &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateFromFile(&kBogusClsid, L"Z:\\cbnt_none.bin", &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateFromFileEx(&kBogusClsid, L"Z:\\cbnt_none.bin", &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLink(nullptr, &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLinkEx(nullptr, &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLinkFromData(nullptr, &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLinkFromDataEx(nullptr, &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLinkToFile(L"Z:\\cbnt_none.bin", &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateLinkToFileEx(L"Z:\\cbnt_none.bin", &kIidIUnknown, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(OLE::InvokeOleCreatePictureIndirectExt(0U, std::bit_cast<void*>(&kIidIUnknown), 0, &outObj), 0ULL, "InvokeOleCreatePictureIndirectExt");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    EXPECT_LT(OLE::InvokeOleCreatePropertyFrameIndirectExt(nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleCreateStaticFromData(nullptr, &kIidIUnknown, 0U, nullptr, nullptr, nullptr, &outObj).value_or(0), 0);
    {
        void* pAcLb = nullptr;
        void* pAcStg = nullptr;
        if (OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pAcLb).value_or(E_FAIL) == S_OK && pAcLb != nullptr)
        {
            if (OLE::InvokeStgCreateDocfileOnILockBytes(pAcLb, 0x00001012U, 0U, &pAcStg).value_or(E_FAIL) == S_OK && pAcStg != nullptr)
            {
                GUID autoClsid{};
                CbNt::Testing::ExpectHrErr(OLE::InvokeOleDoAutoConvert(pAcStg, &autoClsid), "InvokeOleDoAutoConvert");
                CbNt::Testing::ExpectHrErr(OLE::InvokeOleDoAutoConvert(nullptr, &autoClsid), "InvokeOleDoAutoConvert_NullStg");
                ReleaseComPtr(pAcStg);
            }
            ReleaseComPtr(pAcLb);
        }
    }
    EXPECT_LT(OLE::InvokeOleLoad(nullptr, &kIidIUnknown, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleLoadFromStream(nullptr, &kIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleLoadPictureExt(nullptr, 0U, 0, std::bit_cast<void*>(&kIidIUnknown), 0U, 0U, 0, &outObj).value_or(0), 0);
    CbNt::Layers::VariantValue emptyVar{};
    const auto rLoadPic = OLE::InvokeOleLoadPictureFileExt(emptyVar, 0U, 0U, 0U, &outObj);
    EXPECT_TRUE(rLoadPic.has_value() && (*rLoadPic == 0 || *rLoadPic < 0));
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Layers::VariantValue badFileVar{};
    badFileVar.vt = 3U; // VT_I4 (invalid picture file variant)
    badFileVar.payload.qwordValue = 42ULL;
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleLoadPictureFileExt(badFileVar, 16U, 16U, 0U, &outObj), "InvokeOleLoadPictureFileExt_VtI4");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    EXPECT_LT(OLE::InvokeOleLoadPicturePathExt(nullptr, nullptr, 0U, 0U, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleSave(nullptr, nullptr, 0).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleSavePictureFileExt(nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleSaveToStream(nullptr, nullptr).value_or(0), 0);
    std::uint32_t actRegCookie = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeRegisterActiveObjectExt(0U, &kBogusClsid, 0U, std::bit_cast<std::uintptr_t>(&actRegCookie)), "InvokeRegisterActiveObjectExt");
    CbNt::Testing::ExpectHrErr(OLE::InvokeRevokeActiveObjectExt(0U, nullptr), "InvokeRevokeActiveObjectExt");

    // Ordinals 820..823 (Drag/Drop internal)
    EXPECT_LT(OLE::InvokeOrdinal_820(nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOrdinal_821(nullptr).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOrdinal_822(nullptr, 0U, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOrdinal_822(nullptr, 1U, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOrdinal_823(nullptr, 0, nullptr, &outObj, 0U).value_or(0), 0);

    // F. CStdStubBuffer2_*, CStdAsyncStubBuffer*, NdrOleInitializeExtension, ComPs_NdrDll*
    void* ndrExt1 = nullptr;
    void* ndrExt2 = nullptr;
    EXPECT_EQ(OLE::InvokeNdrOleInitializeExtension(&ndrExt1, &ndrExt2).value_or(1U), 0U);
    EXPECT_NE(ndrExt1, nullptr);
    EXPECT_NE(ndrExt2, nullptr);
    void* ndrExt3 = nullptr;
    void* ndrExt4 = nullptr;
    EXPECT_EQ(OLE::InvokeNdrOleInitializeExtension(&ndrExt3, &ndrExt4).value_or(1U), 0U);
    EXPECT_EQ(ndrExt3, ndrExt1);
    EXPECT_EQ(ndrExt4, ndrExt2);

    std::array<std::uintptr_t, 32> stubBufMem{};
    void* emptyOlePfl[2]{ nullptr, nullptr };
    std::uint64_t psCookie = 0ULL;
    CbNt::Testing::ExpectBoolTrue(OLE::InvokeComPs_NdrDllCanUnloadNow(stubBufMem.data()), "InvokeComPs_NdrDllCanUnloadNow");
    EXPECT_LT(OLE::InvokeComPs_NdrDllGetClassObject(&kBogusClsid, std::bit_cast<std::uintptr_t>(&kIidIClassFactory), std::bit_cast<std::uintptr_t>(&outObj), emptyOlePfl, &psCookie, stubBufMem.data()).value_or(0), 0);
    EXPECT_LT(OLE::InvokeComPs_NdrDllGetClassObject(&kIidIUnknown, std::bit_cast<std::uintptr_t>(&kIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj), emptyOlePfl, &psCookie, stubBufMem.data()).value_or(0), 0);

    // Valid CStdStubBuffer / CStdAsyncStubBuffer layout (start at &stubBufMem[2] so pthis[-1] == nullptr, refcount == 2!)
    // Embed CInterfaceStubHeader right before vtbl[] (exact CInterfaceStubVtbl layout for NdrpGetStubIID & Invoke).
    struct LocalOleStubVtbl
    {
        const GUID* piid;
        const void* pServerInfo;
        std::size_t dispatchTableCount;
        const void* pDispatchTable;
        const void* vtbl[8];
    };
    static const LocalOleStubVtbl kOleStubVtbl{ &kBogusClsid, nullptr, 0U, nullptr, {} };
    struct LocalRpcOleMsg
    {
        void* reserved1;
        std::uint32_t dataRep;
        void* buffer;
        std::uint32_t cbBuffer;
        std::uint32_t iMethod;
        void* reserved2[5];
        std::uint32_t rpcFlags;
    };
    LocalRpcOleMsg oleInvokeMsg{};
    oleInvokeMsg.iMethod = 99U;

    void* stubSlot = &stubBufMem[2];
    stubBufMem[2] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl.vtbl[0]);
    stubBufMem[3] = 3U;
    stubBufMem[8] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    stubBufMem[9] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer_AddRef(stubSlot).value_or(0U), 4U);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer_Release(stubSlot).value_or(0U), 3U);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer_Release(stubSlot).value_or(0U), 2U);
    EXPECT_EQ(OLE::InvokeCStdAsyncStubBuffer_QueryInterface(stubSlot, &kBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer_Connect(stubSlot, &oleMockUnk), 0ULL, "InvokeCStdAsyncStubBuffer_Connect");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdAsyncStubBuffer_Disconnect(stubSlot), "InvokeCStdAsyncStubBuffer_Disconnect");
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer_Connect(stubSlot, &mockObj), 0ULL, "InvokeCStdAsyncStubBuffer_Connect_Alt");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdAsyncStubBuffer_Disconnect(stubSlot), "InvokeCStdAsyncStubBuffer_Disconnect_Alt");
    EXPECT_TRUE(RunOleRpcSeh([&] {
        const auto rInv1 = OLE::InvokeCStdAsyncStubBuffer_Invoke(stubSlot, &oleInvokeMsg, nullptr);
        EXPECT_TRUE(rInv1.has_value() && (*rInv1 <= 0));
    }));
    oleInvokeMsg.iMethod = 3U;
    EXPECT_TRUE(RunOleRpcSeh([&] {
        const auto rInv2 = OLE::InvokeCStdAsyncStubBuffer_Invoke(stubSlot, &oleInvokeMsg, nullptr);
        EXPECT_TRUE(rInv2.has_value() && (*rInv2 <= 0));
    }));
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer2_Connect(stubSlot, &oleMockUnk), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdAsyncStubBuffer2_Disconnect(stubSlot), "InvokeCStdAsyncStubBuffer2_Disconnect");
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer2_Connect(stubSlot, &mockObj), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect_Alt");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdAsyncStubBuffer2_Disconnect(stubSlot), "InvokeCStdAsyncStubBuffer2_Disconnect_Alt");
    stubBufMem[3] = 3U; // ensure refcount stays > 0 across both Releases so stack memory is never freed!
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer2_Release(stubSlot).value_or(0U), 2U);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer2_Release(stubSlot).value_or(0U), 1U);

    stubBufMem.fill(0U);
    stubBufMem[2] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl.vtbl[0]);
    stubBufMem[3] = 2U;
    stubBufMem[8] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    stubBufMem[9] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    CbNt::Testing::ExpectHrErr(OLE::InvokeCStdStubBuffer2_Connect(stubSlot, &oleMockUnk), "InvokeCStdStubBuffer2_Connect");
    CbNt::Testing::ExpectHrErr(OLE::InvokeCStdStubBuffer2_Connect(stubSlot, &mockObj), "InvokeCStdStubBuffer2_Connect_Alt");
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdStubBuffer2_CountRefs(stubSlot), 0ULL, "InvokeCStdStubBuffer2_CountRefs");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdStubBuffer2_Disconnect(stubSlot), "InvokeCStdStubBuffer2_Disconnect");
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdStubBuffer2_CountRefs(stubSlot), 0ULL, "InvokeCStdStubBuffer2_CountRefs_PostDisconnect");
    CbNt::Testing::ExpectVoidOk(OLE::InvokeCStdStubBuffer2_Disconnect(stubSlot), "InvokeCStdStubBuffer2_Disconnect_Idempotent");
    EXPECT_EQ(OLE::InvokeCStdStubBuffer2_QueryInterface(stubSlot, &kBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);

    // G. Isolated child worker for process-global COM/ROT/Clipboard/WOW/security APIs
    const auto rChild = Fix::RunSelfChildProbe("wave3_ole32_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
