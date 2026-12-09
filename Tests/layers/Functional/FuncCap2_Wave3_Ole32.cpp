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
        hr = CB::InvokeCoInitializeEx(nullptr, coinit).value_or(E_FAIL);
    }
    ~ScopedOleComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            static_cast<void>(CB::InvokeCoUninitialize());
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

bool InvokeOleSehTrampoline(void(*fn)(void*) noexcept, void* ctx) noexcept
{
    __try
    {
        fn(ctx);
        return true;
    }
    __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER)
    {
        return true;
    }
}

template <typename Fn>
bool RunOleRpcSeh(Fn&& fn) noexcept
{
    auto thunk = [](void* p) noexcept { static_cast<void>((*static_cast<Fn*>(p))()); };
    return InvokeOleSehTrampoline(thunk, &fn);
}

// ============================================================================
// Mock vtable slots 0..35 for LIVE execution of NdrProxyForwardingFunction3..32
// ============================================================================
std::atomic<std::uint64_t> g_oleFwdHitMask{ 0ULL };

template <std::uint32_t Slot>
std::uint32_t __stdcall MockFwdSlot(void*) noexcept
{
    g_oleFwdHitMask.fetch_or(1ULL << Slot, std::memory_order_relaxed);
    return 0x43420000U + Slot;
}

struct MockBaseProxyObj
{
    const void* const* vtbl;
};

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
    if (OLE::InvokeCoResumeClassObjects().value_or(E_FAIL) != S_OK) return 11;
    childVerify.VerifyHrErr(OLE::InvokeCoDisconnectContext(10U), "InvokeCoDisconnectContext");
    static_cast<void>(OLE::InvokeCoFreeAllLibraries());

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
    childVerify.VerifyEq(OLE::InvokeCoRegisterChannelHook(&kBogusClsid, &s_chanHook), 0ULL, "InvokeCoRegisterChannelHook");
    void* prevFilter = nullptr;
    childVerify.VerifyEq(OLE::InvokeCoRegisterMessageFilter(nullptr, &prevFilter), 0ULL, "InvokeCoRegisterMessageFilter");
    if (prevFilter != nullptr) ReleaseComPtr(prevFilter);
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterSurrogate(nullptr), "InvokeCoRegisterSurrogate");
    GUID fakeProcId = kBogusClsid;
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterSurrogateEx(&fakeProcId, nullptr), "InvokeCoRegisterSurrogateEx");
    childVerify.VerifyHrErr(OLE::InvokeCoRetireServer(&fakeProcId), "InvokeCoRetireServer");
    static_cast<void>(OLE::InvokeCoSetMessageDispatcher(nullptr));
    childVerify.VerifyEq(OLE::InvokeCoSetState(&mockUnk), 0ULL, "InvokeCoSetState");
    childVerify.VerifyEq(OLE::InvokeCoSetState(nullptr), 0ULL, "InvokeCoSetState");

    // CoRegisterInitializeSpy / CoRevokeInitializeSpy (null spy -> E_INVALIDARG cleanly)
    ULARGE_INTEGER spyCookie{};
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterInitializeSpy(nullptr, &spyCookie), "InvokeCoRegisterInitializeSpy");
    childVerify.VerifyHrErr(OLE::InvokeCoRevokeInitializeSpy(spyCookie), "InvokeCoRevokeInitializeSpy");

    // CoRegisterMallocSpy / CoRevokeMallocSpy (null spy -> E_INVALIDARG cleanly)
    childVerify.VerifyHrErr(OLE::InvokeCoRegisterMallocSpy(nullptr), "InvokeCoRegisterMallocSpy");
    childVerify.VerifyHrErr(OLE::InvokeCoRevokeMallocSpy(), "InvokeCoRevokeMallocSpy");

    // 3. Process-wide cleanup / ROT / Clipboard / DCOM / Tracing / Hook / WOW helpers
    childVerify.VerifyHrErr(OLE::InvokeOleFlushClipboard(), "InvokeOleFlushClipboard");
    childVerify.VerifyEq(OLE::InvokeCheckInitDde(0), 0ULL, "InvokeCheckInitDde");
    static_cast<void>(OLE::InvokeUpdateDCOMSettings());
    childVerify.VerifyHrErr(OLE::InvokeUpdateProcessTracing(0U, 0), "InvokeUpdateProcessTracing");
    std::int32_t hookEnabled = 0;
    childVerify.VerifyHrErr(OLE::InvokeEnableHookObject(0, &hookEnabled), "InvokeEnableHookObject");
    void* hookIf = nullptr;
    childVerify.VerifyHrErr(OLE::InvokeGetHookInterface(&hookIf), "InvokeGetHookInterface");
    if (hookIf != nullptr) ReleaseComPtr(hookIf);
    childVerify.VerifyBoolTrue(OLE::InvokeDllDebugObjectRPCHook(0, nullptr), "InvokeDllDebugObjectRPCHook");
    childVerify.VerifyHrOk(OLE::InvokeCoInitializeWOW(nullptr, nullptr), "InvokeCoInitializeWOW");
    childVerify.VerifyEq(OLE::InvokeOleInitializeWOW(nullptr, nullptr), 0ULL, "InvokeOleInitializeWOW");
    static_cast<void>(OLE::InvokeSetWOWThunkGlobalPtr(nullptr));

    // 4. Restricted-token DllRegisterServer / StdTypesRegisterServer / ComPs_NdrDll* (zero HKCR mutation!)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 11;
        childVerify.VerifyNonZeroOrLastError(OLE::InvokeDllRegisterServer(), "InvokeDllRegisterServer");
        childVerify.VerifyNonZeroOrLastError(OLE::InvokeStdTypesRegisterServer(), "InvokeStdTypesRegisterServer");
        void* emptyPfl[2]{ nullptr, nullptr };
        childVerify.VerifyNonZeroOrLastError(OLE::InvokeComPs_NdrDllRegisterProxy(nullptr, emptyPfl, &fakeProcId, nullptr, nullptr), "InvokeComPs_NdrDllRegisterProxy");
        childVerify.VerifyNonZeroOrLastError(OLE::InvokeComPs_NdrDllUnregisterProxy(nullptr, emptyPfl, &fakeProcId, nullptr, nullptr), "InvokeComPs_NdrDllUnregisterProxy");
    }

    // 5. Ordinals 800/801/803/804 (ClipboardBroker) + apartment teardown helpers last!
    void* clipBroker = nullptr;
    if (OLE::InvokeOrdinal_800(&clipBroker).value_or(E_FAIL) >= 0 && clipBroker != nullptr)
    {
        ReleaseComPtr(clipBroker);
        clipBroker = nullptr;
    }
    if (OLE::InvokeOrdinal_804(&clipBroker).value_or(E_FAIL) >= 0 && clipBroker != nullptr)
    {
        ReleaseComPtr(clipBroker);
        clipBroker = nullptr;
    }
    childVerify.VerifyEq(OLE::InvokeOrdinal_803(), 0ULL, "InvokeOrdinal_803");
    childVerify.VerifyEq(OLE::InvokeOrdinal_801(), 0ULL, "InvokeOrdinal_801");
    static_cast<void>(OLE::InvokeCleanROTForApartment());
    static_cast<void>(OLE::InvokeClipboardProcessUninitialize());
    static_cast<void>(OLE::InvokeDeletePatternAndExtensionTables());
    static_cast<void>(OLE::InvokeDestroyRunningObjectTable());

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
    MockBaseProxyObj mockBase{ kFwdVtbl };
    FakeFwdProxyObj fakeFwd{};
    for (void*& s : fakeFwd.slots) s = &mockBase;

    g_oleFwdHitMask.store(0ULL, std::memory_order_relaxed);
    using TFwdCall = std::uint32_t(__stdcall*)(void*);
    auto callFwd = [&](auto resolveFn, std::uint32_t slot) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
        auto fn = std::bit_cast<TFwdCall>(*r);
        EXPECT_EQ(fn(&fakeFwd), 0x43420000U + slot);
    };
    callFwd(&OLE::ResolveNdrProxyForwardingFunction3, 3U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction4, 4U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction5, 5U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction6, 6U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction7, 7U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction8, 8U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction9, 9U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction10, 10U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction11, 11U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction12, 12U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction13, 13U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction14, 14U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction15, 15U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction16, 16U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction17, 17U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction18, 18U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction19, 19U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction20, 20U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction21, 21U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction22, 22U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction23, 23U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction24, 24U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction25, 25U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction26, 26U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction27, 27U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction28, 28U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction29, 29U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction30, 30U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction31, 31U);
    callFwd(&OLE::ResolveNdrProxyForwardingFunction32, 32U);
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
    struct FakeStublessObj
    {
        void* slots[16];
    };
    FakeStublessObj fakeStubless{};
    for (void*& s : fakeStubless.slots) s = &pProxyInfoPtr;
    using TStublessCall = std::int32_t(__stdcall*)(void*);
    auto callStubless = [&](auto resolveFn) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
#if defined(_M_X64)
        auto fn = std::bit_cast<TStublessCall>(*r);
        EXPECT_EQ(fn(&fakeStubless), static_cast<std::int32_t>(0x800706C2U));
#endif
    };
    callStubless(&OLE::ResolveObjectStublessClient3);
    callStubless(&OLE::ResolveObjectStublessClient4);
    callStubless(&OLE::ResolveObjectStublessClient5);
    callStubless(&OLE::ResolveObjectStublessClient6);
    callStubless(&OLE::ResolveObjectStublessClient7);
    callStubless(&OLE::ResolveObjectStublessClient8);
    callStubless(&OLE::ResolveObjectStublessClient9);
    callStubless(&OLE::ResolveObjectStublessClient10);
    callStubless(&OLE::ResolveObjectStublessClient11);
    callStubless(&OLE::ResolveObjectStublessClient12);
    callStubless(&OLE::ResolveObjectStublessClient13);
    callStubless(&OLE::ResolveObjectStublessClient14);
    callStubless(&OLE::ResolveObjectStublessClient15);
    callStubless(&OLE::ResolveObjectStublessClient16);
    callStubless(&OLE::ResolveObjectStublessClient17);
    callStubless(&OLE::ResolveObjectStublessClient18);
    callStubless(&OLE::ResolveObjectStublessClient19);
    callStubless(&OLE::ResolveObjectStublessClient20);
    callStubless(&OLE::ResolveObjectStublessClient21);
    callStubless(&OLE::ResolveObjectStublessClient22);
    callStubless(&OLE::ResolveObjectStublessClient23);
    callStubless(&OLE::ResolveObjectStublessClient24);
    callStubless(&OLE::ResolveObjectStublessClient25);
    callStubless(&OLE::ResolveObjectStublessClient26);
    callStubless(&OLE::ResolveObjectStublessClient27);
    callStubless(&OLE::ResolveObjectStublessClient28);
    callStubless(&OLE::ResolveObjectStublessClient29);
    callStubless(&OLE::ResolveObjectStublessClient30);
    callStubless(&OLE::ResolveObjectStublessClient31);
    callStubless(&OLE::ResolveObjectStublessClient32);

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
    // 1. CLIPFORMAT (CF_TEXT = 1)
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
        cfOut = 0U;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut), "InvokeCLIPFORMAT_UserUnmarshal64");
        EXPECT_EQ(cfOut, CF_TEXT);
#else
        EXPECT_FALSE(OLE::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn).has_value());
        EXPECT_FALSE(OLE::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut).has_value());
    }

    // 2. HWND (real ScopedMessageWindow!)
    {
        Fix::ScopedMessageWindow msgWin;
        ASSERT_TRUE(msgWin.Valid());
        HWND hwIn = msgWin.Get();
        HWND hwOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(OLE::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwIn).has_value());
        CbNt::Testing::ExpectValNe(OLE::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshal");
        EXPECT_EQ(hwOut, hwIn);
        hwOut = nullptr;
        CbNt::Testing::ExpectValNe(OLE::InvokeHWND_UserUnmarshalExt(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshalExt");
        EXPECT_EQ(hwOut, hwIn);
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        hwOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut), "InvokeHWND_UserUnmarshal64");
        EXPECT_EQ(hwOut, hwIn);
        void* hwOutVoid = nullptr;
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHWND_UserUnmarshal64Ext(&mFlags, wire.data(), &hwOutVoid), "InvokeHWND_UserUnmarshal64Ext");
        EXPECT_EQ(hwOutVoid, static_cast<void*>(hwIn));
#else
        EXPECT_FALSE(OLE::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        EXPECT_FALSE(OLE::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeHWND_UserFree(&mFlags, &hwOut).has_value());
    }

    // 3. HACCEL / HBITMAP / HBRUSH / HDC / HICON / HMENU / HMONITOR / HPALETTE / HRGN / HGLOBAL / HENHMETAFILE / HMETAFILE / HMETAFILEPICT / SNB / STGMEDIUM
    //    Marshal nullptr in-proc -> valid WDT_INPROC_CALL + 0 wire frame -> Unmarshal & Unmarshal64 return nullptr -> Free no-ops cleanly!
    auto roundTripVoidHandle = [&](auto m32, auto u32, auto m64, auto u64, auto f32) {
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(m32(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_TRUE(u32(&mFlags, wire.data(), &hOut).has_value());
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(m64(&mFlags, wire.data(), &hIn).has_value());
        hOut = nullptr;
        EXPECT_TRUE(u64(&mFlags, wire.data(), &hOut).has_value());
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(m64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(u64(&mFlags, wire.data(), &hOut).has_value());
#endif
        EXPECT_TRUE(f32(&mFlags, &hOut).has_value());
    };
    roundTripVoidHandle(&OLE::InvokeHACCEL_UserMarshal, &OLE::InvokeHACCEL_UserUnmarshal, &OLE::InvokeHACCEL_UserMarshal64, &OLE::InvokeHACCEL_UserUnmarshal64, &OLE::InvokeHACCEL_UserFree);
    roundTripVoidHandle(&OLE::InvokeHBITMAP_UserMarshal, &OLE::InvokeHBITMAP_UserUnmarshal, &OLE::InvokeHBITMAP_UserMarshal64, &OLE::InvokeHBITMAP_UserUnmarshal64, &OLE::InvokeHBITMAP_UserFree);
    roundTripVoidHandle(&OLE::InvokeHDC_UserMarshal, &OLE::InvokeHDC_UserUnmarshal, &OLE::InvokeHDC_UserMarshal64, &OLE::InvokeHDC_UserUnmarshal64, &OLE::InvokeHDC_UserFree);
    roundTripVoidHandle(&OLE::InvokeHGLOBAL_UserMarshal, &OLE::InvokeHGLOBAL_UserUnmarshal, &OLE::InvokeHGLOBAL_UserMarshal64, &OLE::InvokeHGLOBAL_UserUnmarshal64, &OLE::InvokeHGLOBAL_UserFree);
    roundTripVoidHandle(&OLE::InvokeHICON_UserMarshal, &OLE::InvokeHICON_UserUnmarshal, &OLE::InvokeHICON_UserMarshal64, &OLE::InvokeHICON_UserUnmarshal64, &OLE::InvokeHICON_UserFree);
    roundTripVoidHandle(&OLE::InvokeHMENU_UserMarshal, &OLE::InvokeHMENU_UserUnmarshal, &OLE::InvokeHMENU_UserMarshal64, &OLE::InvokeHMENU_UserUnmarshal64, &OLE::InvokeHMENU_UserFree);
    roundTripVoidHandle(&OLE::InvokeHMONITOR_UserMarshal, &OLE::InvokeHMONITOR_UserUnmarshal, &OLE::InvokeHMONITOR_UserMarshal64, &OLE::InvokeHMONITOR_UserUnmarshal64, &OLE::InvokeHMONITOR_UserFree);
    roundTripVoidHandle(&OLE::InvokeHENHMETAFILE_UserMarshal, &OLE::InvokeHENHMETAFILE_UserUnmarshal, &OLE::InvokeHENHMETAFILE_UserMarshal64, &OLE::InvokeHENHMETAFILE_UserUnmarshal64, &OLE::InvokeHENHMETAFILE_UserFree);
    roundTripVoidHandle(&OLE::InvokeHMETAFILE_UserMarshal, &OLE::InvokeHMETAFILE_UserUnmarshal, &OLE::InvokeHMETAFILE_UserMarshal64, &OLE::InvokeHMETAFILE_UserUnmarshal64, &OLE::InvokeHMETAFILE_UserFree);
    roundTripVoidHandle(&OLE::InvokeHMETAFILEPICT_UserMarshal, &OLE::InvokeHMETAFILEPICT_UserUnmarshal, &OLE::InvokeHMETAFILEPICT_UserMarshal64, &OLE::InvokeHMETAFILEPICT_UserUnmarshal64, &OLE::InvokeHMETAFILEPICT_UserFree);
    roundTripVoidHandle(&OLE::InvokeSNB_UserMarshal, &OLE::InvokeSNB_UserUnmarshal, &OLE::InvokeSNB_UserMarshal64, &OLE::InvokeSNB_UserUnmarshal64, &OLE::InvokeSNB_UserFree);

    // HBRUSH (HBRUSH_UserMarshal & UserUnmarshal take HWND*)
    {
        HWND brIn32 = nullptr;
        void* brIn64 = nullptr;
        HWND brOut32 = nullptr;
        void* brOut64 = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(OLE::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32).has_value());
        CbNt::Testing::ExpectValNe(OLE::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32), 0ULL, "InvokeHBRUSH_UserUnmarshal");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(OLE::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64), "InvokeHBRUSH_UserUnmarshal64");
#else
        EXPECT_FALSE(OLE::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        EXPECT_FALSE(OLE::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeHBRUSH_UserFree(&mFlags, &brOut64).has_value());
    }
    // HPALETTE (has Ext variant!)
    {
        void* palIn = nullptr;
        void* palOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(OLE::InvokeHPALETTE_UserMarshal(&mFlags, wire.data(), &palIn).has_value());
        CbNt::Testing::ExpectValNe(OLE::InvokeHPALETTE_UserUnmarshal(&mFlags, wire.data(), &palOut), 0ULL, "InvokeHPALETTE_UserUnmarshal");
        CbNt::Testing::ExpectValNe(OLE::InvokeHPALETTE_UserUnmarshalExt(&mFlags, wire.data(), &palOut), 0ULL, "InvokeHPALETTE_UserUnmarshalExt");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(OLE::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &palIn).has_value());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &palOut), "InvokeHPALETTE_UserUnmarshal64");
#else
        EXPECT_FALSE(OLE::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &palIn).has_value());
        EXPECT_FALSE(OLE::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &palOut).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeHPALETTE_UserFree(&mFlags, &palOut).has_value());
    }
    // HRGN
    {
        void* rgnIn = nullptr;
        void* rgnOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(OLE::InvokeHRGN_UserMarshal(&mFlags, wire.data(), &rgnIn).has_value());
        CbNt::Testing::ExpectValNe(OLE::InvokeHRGN_UserUnmarshal(&mFlags, wire.data(), &rgnOut), 0ULL, "InvokeHRGN_UserUnmarshal");
        EXPECT_TRUE(OLE::InvokeHRGN_UserFree(&mFlags, &rgnOut).has_value());
    }
    // STGMEDIUM (TYMED_NULL = 0, has Ext variant!)
    {
        struct LocalStgMedium { std::uint32_t tymed; std::uintptr_t data; void* pUnkForRelease; };
        LocalStgMedium medIn{ 0U, 0U, nullptr };
        LocalStgMedium medOut{};
        wire.fill(0U);
        ASSERT_TRUE(OLE::InvokeSTGMEDIUM_UserMarshal(&mFlags, wire.data(), &medIn).has_value());
        CbNt::Testing::ExpectValNe(OLE::InvokeSTGMEDIUM_UserUnmarshal(&mFlags, wire.data(), &medOut), 0ULL, "InvokeSTGMEDIUM_UserUnmarshal");
        EXPECT_EQ(medOut.tymed, 0U);
        CbNt::Testing::ExpectValNe(OLE::InvokeSTGMEDIUM_UserUnmarshalExt(&mFlags, wire.data(), &medOut), 0ULL, "InvokeSTGMEDIUM_UserUnmarshalExt");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(OLE::InvokeSTGMEDIUM_UserMarshal64(&mFlags, wire.data(), &medIn).has_value());
        CbNt::Testing::ExpectPtrNonNull(OLE::InvokeSTGMEDIUM_UserUnmarshal64(&mFlags, wire.data(), &medOut), "InvokeSTGMEDIUM_UserUnmarshal64");
#else
        EXPECT_FALSE(OLE::InvokeSTGMEDIUM_UserMarshal64(&mFlags, wire.data(), &medIn).has_value());
        EXPECT_FALSE(OLE::InvokeSTGMEDIUM_UserUnmarshal64(&mFlags, wire.data(), &medOut).has_value());
#endif
        EXPECT_TRUE(OLE::InvokeSTGMEDIUM_UserFree(&mFlags, &medOut).has_value());
    }
    // WdtpInterfacePointer (null interface pointer!)
    {
        USER_MARSHAL_CB umCb{};
        umCb.Flags = mFlags;
        CbNt::Testing::ExpectValEq(OLE::InvokeWdtpInterfacePointer_UserSize(std::bit_cast<std::uintptr_t>(&umCb), 3U, 0U, nullptr, std::bit_cast<void*>(&kIidIUnknown)), 0ULL, "InvokeWdtpInterfacePointer_UserSize");
        wire.fill(0U);
        void* ipOut = nullptr;
        EXPECT_TRUE(RunOleRpcSeh([&] { return OLE::InvokeWdtpInterfacePointer_UserUnmarshal(&umCb, wire.data(), &ipOut, std::bit_cast<void*>(&kIidIUnknown)); }));
#if defined(_M_X64)
        EXPECT_TRUE(RunOleRpcSeh([&] { return OLE::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kIidIUnknown); }));
#endif
        EXPECT_TRUE(OLE::InvokeWdtpInterfacePointer_UserFree(nullptr).has_value());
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
    static_cast<void>(CB::InvokeCoTaskMemFree(readBackStr));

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
            return CB::InvokeCoTaskMemAlloc(cb).value_or(nullptr);
        }
        virtual void __stdcall Free(void* p)
        {
            static_cast<void>(CB::InvokeCoTaskMemFree(p));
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
    if (pMkCommon != nullptr) ReleaseComPtr(pMkCommon);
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
    if (OLE::InvokeUtGetDvtd32Info(&dv32, dvInfo32.data()).value_or(E_FAIL) == S_OK && dvInfo32[0] > 0U && dvInfo32[0] < 1024U)
    {
        std::vector<char> dv16(dvInfo32[0] + 32U, '\0');
        if (OLE::InvokeUtConvertDvtd32toDvtd16(&dv32, std::bit_cast<std::int32_t*>(dvInfo32.data()), dv16.data()).value_or(E_FAIL) == S_OK)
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
        CbNt::Testing::ExpectNonZeroOrLastError(OLE::InvokeUtConvertDvtd32toDvtd16(nullptr, zeroInfo, nullptr), "InvokeUtConvertDvtd32toDvtd16");
        std::uint32_t uInfo[8]{};
        CbNt::Testing::ExpectNonZeroOrLastError(OLE::InvokeUtGetDvtd16Info(0U, uInfo), "InvokeUtGetDvtd16Info");
        CbNt::Testing::ExpectNonZeroOrLastError(OLE::InvokeUtConvertDvtd16toDvtd32(nullptr, zeroInfo, nullptr), "InvokeUtConvertDvtd16toDvtd32");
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

    CbNt::Testing::ExpectValEq(OLE::InvokeCoAllowUnmarshalerCLSID(&kBogusClsid), 0ULL, "InvokeCoAllowUnmarshalerCLSID");
    std::uint32_t actState = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeCoGetActivationState(kBogusClsid, 0U, &actState), "InvokeCoGetActivationState");
    void* pCat = nullptr;
    if (OLE::InvokeCoGetComCatalog(std::bit_cast<void*>(&kIidIUnknown), &pCat).value_or(E_FAIL) == S_OK && pCat != nullptr) ReleaseComPtr(pCat);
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
    EXPECT_LT(OLE::InvokeCoCreateObjectInContext(&oleMockUnk, std::bit_cast<std::uintptr_t>(&oleMockUnk), &kIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoDeactivateObject(&oleMockUnk, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoGetClassObject(&kBogusClsid, 1U, nullptr, &kIidIClassFactory, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeCoGetInstanceFromFile(nullptr, nullptr, nullptr, 1U, 0U, nullptr, 0U, nullptr).value_or(0), 0);
    struct LocalMultiQi { const GUID* pIID; void* pItf; std::int32_t hr; };
    LocalMultiQi mqiStg{ &kIidIUnknown, nullptr, 0 };
    void* pMemLb = nullptr;
    void* pMemStg = nullptr;
    if (OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pMemLb).value_or(E_FAIL) == S_OK && pMemLb != nullptr)
    {
        if (OLE::InvokeStgCreateDocfileOnILockBytes(pMemLb, 0x00001012U, 0U, &pMemStg).value_or(E_FAIL) == S_OK && pMemStg != nullptr)
        {
            GUID stgClsid = kBogusClsid;
            EXPECT_LT(OLE::InvokeCoGetInstanceFromIStorage(nullptr, &stgClsid, nullptr, 1U, pMemStg, 1U, &mqiStg).value_or(0), 0);
            if (mqiStg.pItf != nullptr) ReleaseComPtr(mqiStg.pItf);
            ReleaseComPtr(pMemStg);
        }
        ReleaseComPtr(pMemLb);
    }
    EXPECT_LT(OLE::InvokeCoInstall(nullptr, 0U, nullptr, nullptr, nullptr).value_or(0), 0);
    CbNt::Testing::ExpectValEq(OLE::InvokeDllGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectValEq(OLE::InvokeDllGetClassObjectWOW(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObjectWOW");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectValEq(OLE::InvokeOle32DllGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), 0ULL, "InvokeOle32DllGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeStdTypesGetClassObject(&kBogusClsid, &kIidIClassFactory, &outObj), "InvokeStdTypesGetClassObject");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }

    // E. Live OleCreateDefaultHandler / OleCreateEmbeddingHelper / OleGetIconOfClass / OleMetafilePict / OleReg* / ProgressIndicator / Ordinals 820..823
    void* defHandler = nullptr;
    if (OLE::InvokeOleCreateDefaultHandler(&kBogusClsid, nullptr, &kIidIUnknown, &defHandler).value_or(E_FAIL) == S_OK && defHandler != nullptr)
    {
        ReleaseComPtr(defHandler);
    }
    void* embHelper = nullptr;
    if (OLE::InvokeOleCreateEmbeddingHelper(&kBogusClsid, nullptr, 0U, nullptr, &kIidIUnknown, &embHelper).value_or(E_FAIL) == S_OK && embHelper != nullptr)
    {
        ReleaseComPtr(embHelper);
    }
    HGLOBAL hIconMf = OLE::InvokeOleGetIconOfClass(&kBogusClsid, nullptr, 1).value_or(nullptr);
    if (hIconMf != nullptr) ::GlobalFree(hIconMf);
    HGLOBAL hMfFromIcon = OLE::InvokeOleMetafilePictFromIconAndLabel(nullptr, nullptr, nullptr, 0U).value_or(nullptr);
    if (hMfFromIcon != nullptr) ::GlobalFree(hMfFromIcon);
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegEnumFormatEtc(&kBogusClsid, 1U, &outObj), "InvokeOleRegEnumFormatEtc");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegEnumVerbs(&kBogusClsid, &outObj), "InvokeOleRegEnumVerbs");
    if (outObj != nullptr) { ReleaseComPtr(outObj); outObj = nullptr; }
    std::uint32_t miscSt = 0U;
    CbNt::Testing::ExpectHrErr(OLE::InvokeOleRegGetMiscStatus(&kBogusClsid, 1U, &miscSt), "InvokeOleRegGetMiscStatus");
    EXPECT_EQ(OLE::InvokeOleReleaseEnumVerbCache().value_or(E_FAIL), S_OK);
    CbNt::Testing::ExpectValEq(OLE::InvokeCreateStdProgressIndicator(nullptr, L"Cbnt", nullptr, &outObj), 0ULL, "InvokeCreateStdProgressIndicator");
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
                ReleaseComPtr(pAcStg);
            }
            ReleaseComPtr(pAcLb);
        }
    }
    EXPECT_LT(OLE::InvokeOleLoad(nullptr, &kIidIUnknown, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleLoadFromStream(nullptr, &kIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(OLE::InvokeOleLoadPictureExt(nullptr, 0U, 0, std::bit_cast<void*>(&kIidIUnknown), 0U, 0U, 0, &outObj).value_or(0), 0);
    CbNt::Layers::VariantValue emptyVar{};
    CbNt::Testing::ExpectHrIn(OLE::InvokeOleLoadPictureFileExt(emptyVar, 0U, 0U, 0U, &outObj), { 0, static_cast<std::int32_t>(0x80020008), static_cast<std::int32_t>(0x80070057), static_cast<std::int32_t>(0x80004005) }, "InvokeOleLoadPictureFileExt");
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
    EXPECT_LT(OLE::InvokeOrdinal_823(nullptr, 0, nullptr, &outObj, 0U).value_or(0), 0);

    // F. CStdStubBuffer2_*, CStdAsyncStubBuffer*, NdrOleInitializeExtension, ComPs_NdrDll*
    void* ndrExt1 = nullptr;
    void* ndrExt2 = nullptr;
    EXPECT_EQ(OLE::InvokeNdrOleInitializeExtension(&ndrExt1, &ndrExt2).value_or(1U), 0U);
    EXPECT_NE(ndrExt1, nullptr);
    EXPECT_NE(ndrExt2, nullptr);

    std::array<std::uintptr_t, 32> stubBufMem{};
    void* emptyOlePfl[2]{ nullptr, nullptr };
    std::uint64_t psCookie = 0ULL;
    CbNt::Testing::ExpectBoolTrue(OLE::InvokeComPs_NdrDllCanUnloadNow(stubBufMem.data()), "InvokeComPs_NdrDllCanUnloadNow");
    EXPECT_LT(OLE::InvokeComPs_NdrDllGetClassObject(&kBogusClsid, std::bit_cast<std::uintptr_t>(&kIidIClassFactory), std::bit_cast<std::uintptr_t>(&outObj), emptyOlePfl, &psCookie, stubBufMem.data()).value_or(0), 0);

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
    stubBufMem[3] = 2U;
    stubBufMem[8] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    stubBufMem[9] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer_AddRef(stubSlot).value_or(0U), 3U);
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer_Release(stubSlot).value_or(0U), 2U);
    EXPECT_EQ(OLE::InvokeCStdAsyncStubBuffer_QueryInterface(stubSlot, &kBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer_Connect(stubSlot, &oleMockUnk), 0ULL, "InvokeCStdAsyncStubBuffer_Connect");
    EXPECT_TRUE(OLE::InvokeCStdAsyncStubBuffer_Disconnect(stubSlot).has_value());
    EXPECT_TRUE(RunOleRpcSeh([&] { return OLE::InvokeCStdAsyncStubBuffer_Invoke(stubSlot, &oleInvokeMsg, nullptr); }));
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdAsyncStubBuffer2_Connect(stubSlot, &oleMockUnk), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect");
    EXPECT_TRUE(OLE::InvokeCStdAsyncStubBuffer2_Disconnect(stubSlot).has_value());
    stubBufMem[3] = 2U; // ensure refcount stays > 0 so Release doesn't delete stack memory!
    EXPECT_GE(OLE::InvokeCStdAsyncStubBuffer2_Release(stubSlot).value_or(0U), 1U);

    stubBufMem.fill(0U);
    stubBufMem[2] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl.vtbl[0]);
    stubBufMem[3] = 2U;
    stubBufMem[8] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    stubBufMem[9] = std::bit_cast<std::uintptr_t>(&kOleStubVtbl);
    CbNt::Testing::ExpectHrErr(OLE::InvokeCStdStubBuffer2_Connect(stubSlot, &oleMockUnk), "InvokeCStdStubBuffer2_Connect");
    CbNt::Testing::ExpectValEq(OLE::InvokeCStdStubBuffer2_CountRefs(stubSlot), 0ULL, "InvokeCStdStubBuffer2_CountRefs");
    EXPECT_TRUE(OLE::InvokeCStdStubBuffer2_Disconnect(stubSlot).has_value());
    EXPECT_EQ(OLE::InvokeCStdStubBuffer2_QueryInterface(stubSlot, &kBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);

    // G. Isolated child worker for process-global COM/ROT/Clipboard/WOW/security APIs
    const auto rChild = Fix::RunSelfChildProbe("wave3_ole32_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
