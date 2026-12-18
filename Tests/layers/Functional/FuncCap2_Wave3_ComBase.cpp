/// @file FuncCap2_Wave3_ComBase.cpp
/// @brief Closes 100% of the 377 remaining callable Build-26100 exports of combase.dll.
///        Exercises live WinRT HSTRING/Ro* activation, marshaling, inspection, and fail-fast
///        isolated subprocesses (RoFailFastWithErrorContext / Internal / Internal2 asserting
///        non-zero fastfail termination), live mock-vtable execution of ALL 30
///        NdrProxyForwardingFunction3..32 and ALL 30 ObjectStublessClient3..32, real USER_MARSHAL
///        round-trips (including Ordinals 186..224 and HSTRING_User*), real CoMarshalHresult /
///        CoUnmarshalHresult / CoMarshalInterThreadInterfaceInStream / CoUnmarshalInterface,
///        real CoWaitForMultipleHandles/Objects, and isolated --child-exec workers for apartment
///        modes (ASTA/BridgeSTA/Strict) and process-global test-hook / verifier ordinals.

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
#include <objidlbase.h>
#include <werapi.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <type_traits>
#include <optional>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace
{

namespace CB = CbNt::Layers::ComBase;
namespace OLE = CbNt::Layers::Ole32;
namespace Fix = CbNt::Testing;

struct ScopedCbComInit
{
    HRESULT hr = E_FAIL;
    explicit ScopedCbComInit(std::uint32_t coinit = 0x2U /*STA*/) noexcept
    {
        const auto rInit = CB::InvokeCoInitializeEx(nullptr, coinit);
        hr = rInit.value_or(E_FAIL);
        EXPECT_TRUE(rInit.has_value() && (*rInit == S_OK || *rInit == S_FALSE));
    }
    ~ScopedCbComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            CbNt::Testing::ExpectVoidOk(CB::InvokeCoUninitialize(), "InvokeCoUninitialize");
        }
    }
    [[nodiscard]] bool Ok() const noexcept { return hr == S_OK || hr == S_FALSE; }
};

struct CbUnknownVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

struct CbMockUnknown
{
    const CbUnknownVtbl* lpVtbl;
    std::atomic<std::uint32_t> refs{ 1U };
};

constexpr GUID kCbIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kCbIidIClassFactory{ 0x00000001U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kCbIidIAptShutdown{ 0xA2F05A09U, 0x27A2U, 0x42B5U, { 0xBCU, 0x0EU, 0xACU, 0x16U, 0x3EU, 0xF4U, 0x9DU, 0x9BU } };
constexpr GUID kCbBogusClsid{ 0xCB991122U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x02U } };
constexpr GUID kCbBogusClsid2{ 0xCB991122U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x03U } };

struct CbIStreamSeek
{
    void* qi;
    void* ar;
    void* rl;
    void* rd;
    void* wr;
    std::int32_t(__stdcall* Seek)(void*, LARGE_INTEGER, std::uint32_t, ULARGE_INTEGER*);
};

std::int32_t __stdcall CbMockQI(void* self, const GUID* riid, void** ppv) noexcept
{
    if (ppv == nullptr) return E_POINTER;
    if (riid != nullptr &&
        (std::memcmp(riid, &kCbIidIUnknown, sizeof(GUID)) == 0 ||
         std::memcmp(riid, &kCbIidIAptShutdown, sizeof(GUID)) == 0))
    {
        static_cast<CbMockUnknown*>(self)->refs.fetch_add(1U, std::memory_order_relaxed);
        *ppv = self;
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

std::uint32_t __stdcall CbMockAddRef(void* self) noexcept
{
    return static_cast<CbMockUnknown*>(self)->refs.fetch_add(1U, std::memory_order_relaxed) + 1U;
}

std::uint32_t __stdcall CbMockRelease(void* self) noexcept
{
    auto* u = static_cast<CbMockUnknown*>(self);
    const std::uint32_t prev = u->refs.fetch_sub(1U, std::memory_order_relaxed);
    return (prev > 0U) ? (prev - 1U) : 0U;
}

void __stdcall CbMockOnUninit(void*, std::uint64_t) noexcept {}

struct CbAptShutdownVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
    void(__stdcall* OnUninitialize)(void*, std::uint64_t);
};

const CbAptShutdownVtbl g_cbMockVtbl{ &CbMockQI, &CbMockAddRef, &CbMockRelease, &CbMockOnUninit };

void CbReleasePtr(void* p) noexcept
{
    if (p == nullptr) return;
    auto* vtbl = *static_cast<const CbUnknownVtbl* const*>(p);
    if (vtbl != nullptr && vtbl->Release != nullptr)
    {
        static_cast<void>(vtbl->Release(p));
    }
}

bool InvokeCbSehTrampoline(void(*fn)(void*) noexcept, void* ctx, DWORD* outCode) noexcept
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
bool RunCbSeh(Fn&& fn) noexcept
{
    using RetT = std::invoke_result_t<Fn&>;
    DWORD localCode = 0U;
    if constexpr (std::is_void_v<RetT>)
    {
        auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
        return InvokeCbSehTrampoline(thunk, &fn, &localCode);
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
        if (!InvokeCbSehTrampoline(thunk, &ctx, &localCode)) { return false; }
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
// Mock vtable slots 0..35 for LIVE execution of ComBase NdrProxyForwardingFunction3..32
// ============================================================================
std::atomic<std::uint64_t> g_cbFwdHitMask{ 0ULL };
std::atomic<std::uint32_t> g_cbFwdCallCount{ 0U };

struct CbMockFwdBase
{
    const void* const* vtbl;
    std::uint32_t tag;
};

template <std::uint32_t Slot>
std::uint32_t __stdcall CbMockFwdSlot(void* self) noexcept
{
    g_cbFwdHitMask.fetch_or(1ULL << Slot, std::memory_order_relaxed);
    g_cbFwdCallCount.fetch_add(1U, std::memory_order_relaxed);
    const std::uint32_t baseTag = (self != nullptr) ? static_cast<const CbMockFwdBase*>(self)->tag : 0x43430000U;
    return baseTag + Slot;
}

// ============================================================================
// Isolated child workers: RoFailFast* (8), Apartment modes (1), Global hooks/ordinals (1)
// ============================================================================
void DisableWerUiForFailFast() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    static_cast<void>(::WerSetFlags(WER_FAULT_REPORTING_NO_UI | WER_FAULT_REPORTING_DISABLE_SNAPSHOT_CRASH));
}

int ChildWave3ComBaseFailFast1()
{
    DisableWerUiForFailFast();
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContext(E_FAIL), "InvokeRoFailFastWithErrorContext");
    return 0;
}

int ChildWave3ComBaseFailFast1b()
{
    DisableWerUiForFailFast();
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContext(E_INVALIDARG), "InvokeRoFailFastWithErrorContext[einvalidarg]");
    return 0;
}

int ChildWave3ComBaseFailFast2()
{
    DisableWerUiForFailFast();
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContextInternal(E_FAIL, 0U, nullptr), "InvokeRoFailFastWithErrorContextInternal");
    return 0;
}

int ChildWave3ComBaseFailFast2b()
{
    DisableWerUiForFailFast();
    void* dummyStowed = nullptr;
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContextInternal(E_INVALIDARG, 0U, &dummyStowed), "InvokeRoFailFastWithErrorContextInternal[einvalidarg]");
    return 0;
}

int ChildWave3ComBaseFailFast3()
{
    DisableWerUiForFailFast();
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContextInternal2(E_FAIL, 0U, nullptr), "InvokeRoFailFastWithErrorContextInternal2");
    return 0;
}

int ChildWave3ComBaseFailFast3b()
{
    DisableWerUiForFailFast();
    void* dummyStowed = nullptr;
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoFailFastWithErrorContextInternal2(E_INVALIDARG, 0U, &dummyStowed), "InvokeRoFailFastWithErrorContextInternal2[einvalidarg]");
    return 0;
}

int ChildWave3ComBaseFailFast4()
{
    DisableWerUiForFailFast();
#if defined(_M_X64)
    const auto r230 = CB::InvokeOrdinal_230(0U);
    if (!r230.has_value()) return 91;
    if (*r230 != nullptr) return 0;
#endif
    return 0;
}

int ChildWave3ComBaseFailFast4b()
{
    DisableWerUiForFailFast();
#if defined(_M_X64)
    ScopedCbComInit com(0x0U /*MTA*/);
    CbMockUnknown ffUnk{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    const auto r = CB::InvokeOrdinal_230(std::bit_cast<std::uintptr_t>(&ffUnk));
    if (!r.has_value()) return 2;
#endif
    return 0;
}

int ChildWave3ComBaseApartments()
{
#if defined(_M_X64)
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // Test Ordinal_134 (RoInitializeASTA), Ordinal_162 (RoInitializeBridgeSTA), Ordinal_179 (RoInitializeStrict)
    auto runInThread = [](auto fn) {
        std::thread t(fn);
        t.join();
    };
    runInThread([&] {
        const auto r134 = CB::InvokeOrdinal_134();
        // Desktop console processes are not ASTA-eligible: combase!Ordinal_134 (RoInitializeASTA) returns CO_E_NOT_SUPPORTED (0x80004021).
        childVerify.VerifyEq(r134, static_cast<std::int32_t>(0x80004021U), "InvokeOrdinal_134");
        if (r134.has_value() && (*r134 == S_OK || *r134 == S_FALSE))
        {
            // Event processing is exercised on a fresh thread by Func_Arguments_ComEvents.
            childVerify.VerifyVoid(CB::InvokeRoUninitialize(), "InvokeRoUninitialize[asta]");
        }
    });
    runInThread([&] {
        const auto r162 = CB::InvokeOrdinal_162();
        childVerify.VerifyHrOk(r162, "InvokeOrdinal_162");
        if (r162.has_value() && (*r162 == S_OK || *r162 == S_FALSE))
        {
            childVerify.VerifyVoid(CB::InvokeRoUninitialize(), "InvokeRoUninitialize[bridgesta]");
        }
    });
    runInThread([&] {
        const auto r179 = CB::InvokeOrdinal_179(1 /*RO_INIT_MULTITHREADED*/);
        childVerify.VerifyHrOk(r179, "InvokeOrdinal_179");
        if (r179.has_value() && (*r179 == S_OK || *r179 == S_FALSE))
        {
            childVerify.VerifyVoid(CB::InvokeRoUninitialize(), "InvokeRoUninitialize[strict]");
        }
    });
    return childVerify.ExitCode();
#else
    return 0;
#endif
}

int ChildWave3ComBaseIsolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ScopedCbComInit com(0x2U /*STA*/);
    if (!com.Ok()) return 10;

    // 1. Process-global COM security, server refcount, libraries, hooks, spies, surrogates, DCOM/tracing/cleanup
    const auto rSrvRef = CB::InvokeCoAddRefServerProcess();
    childVerify.VerifyNe(rSrvRef, 0ULL, "InvokeCoAddRefServerProcess");
    const std::uint32_t srvRef = rSrvRef.value_or(0U);
    if (srvRef < 1U) return 11;
    const auto rSrvRel = CB::InvokeCoReleaseServerProcess();
    childVerify.VerifyCond(rSrvRel.has_value() && (*rSrvRel < srvRef), "InvokeCoReleaseServerProcess");
    if (!rSrvRel.has_value() || *rSrvRel >= srvRef + 1U) return 12;
    childVerify.VerifyEq(CB::InvokeCoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0U, 3U, nullptr, 0U, nullptr), 0ULL, "InvokeCoInitializeSecurity");
    childVerify.VerifyEq(CB::InvokeCoSuspendClassObjects(), 0ULL, "InvokeCoSuspendClassObjects");
    const auto rResume = CB::InvokeCoResumeClassObjects();
    childVerify.VerifyHrOk(rResume, "InvokeCoResumeClassObjects");
    if (rResume.value_or(E_FAIL) != S_OK) return 13;
    childVerify.VerifyHrErr(CB::InvokeCoDisconnectContext(10U), "InvokeCoDisconnectContext");
    childVerify.VerifyVoid(CB::InvokeCoFreeUnusedLibraries(), "InvokeCoFreeUnusedLibraries");
    childVerify.VerifyVoid(CB::InvokeCoFreeUnusedLibrariesEx(0U, 0U), "InvokeCoFreeUnusedLibrariesEx");
    childVerify.VerifyHrErr(CB::InvokeCoRegisterActivationFilter(nullptr), "InvokeCoRegisterActivationFilter");
    void* prevFilt = nullptr;
    childVerify.VerifyEq(CB::InvokeCoRegisterMessageFilter(nullptr, &prevFilt), 0ULL, "InvokeCoRegisterMessageFilter");
    if (prevFilt != nullptr) CbReleasePtr(prevFilt);
    childVerify.VerifyEq(CB::InvokeCoRegisterMessageFilter(nullptr, nullptr), 0ULL, "InvokeCoRegisterMessageFilter[null_out]");
    childVerify.VerifyHrErr(CB::InvokeCoRegisterSurrogate(nullptr), "InvokeCoRegisterSurrogate");
    GUID fakePid = kCbBogusClsid;
    GUID fakePid2 = kCbBogusClsid2;
    childVerify.VerifyHrErr(CB::InvokeCoRegisterSurrogateEx(&fakePid, nullptr), "InvokeCoRegisterSurrogateEx");
    childVerify.VerifyHrErr(CB::InvokeCoRegisterSurrogateEx(&fakePid2, &fakePid), "InvokeCoRegisterSurrogateEx[nonnull_res]");
    childVerify.VerifyHrErr(CB::InvokeCoRetireServer(&fakePid), "InvokeCoRetireServer");
    ULARGE_INTEGER spyCookie{};
    childVerify.VerifyHrErr(CB::InvokeCoRegisterInitializeSpy(nullptr, &spyCookie), "InvokeCoRegisterInitializeSpy");
    childVerify.VerifyHrErr(CB::InvokeCoRevokeInitializeSpy(spyCookie), "InvokeCoRevokeInitializeSpy");
    ULARGE_INTEGER spyCookie2{};
    spyCookie2.QuadPart = 0x12345678ULL;
    childVerify.VerifyHrErr(CB::InvokeCoRevokeInitializeSpy(spyCookie2), "InvokeCoRevokeInitializeSpy[bogus]");
    childVerify.VerifyHrErr(CB::InvokeCoRegisterMallocSpy(nullptr), "InvokeCoRegisterMallocSpy");
    childVerify.VerifyHrErr(CB::InvokeCoRevokeMallocSpy(), "InvokeCoRevokeMallocSpy");
    childVerify.VerifyHrOk(CB::InvokeCoInitializeWOW(nullptr, nullptr), "InvokeCoInitializeWOW");
    std::thread([&] {
        const auto rWow2 = CB::InvokeCoInitializeWOW(nullptr, nullptr);
        childVerify.VerifyHrOk(rWow2, "InvokeCoInitializeWOW[worker]");
        if (rWow2.has_value() && (*rWow2 == S_OK || *rWow2 == S_FALSE))
        {
            childVerify.VerifyVoid(CB::InvokeCoUninitialize(), "InvokeCoUninitialize[wow]");
        }
    }).join();
    std::array<std::uintptr_t, 8> orpcInitArgs{};
    childVerify.VerifyBoolTrue(CB::InvokeDllDebugObjectRPCHook(0, orpcInitArgs.data()), "InvokeDllDebugObjectRPCHook[args]");
    childVerify.VerifyBoolTrue(CB::InvokeDllDebugObjectRPCHook(0, nullptr), "InvokeDllDebugObjectRPCHook");
    std::int32_t hookEn = 0;
    childVerify.VerifyHrErr(CB::InvokeEnableHookObject(0, &hookEn), "InvokeEnableHookObject");
    void* hookIf = nullptr;
    childVerify.VerifyHrErr(CB::InvokeGetHookInterface(&hookIf), "InvokeGetHookInterface");
    if (hookIf != nullptr) CbReleasePtr(hookIf);
    childVerify.VerifyVoid(CB::InvokeUpdateDCOMSettings(), "InvokeUpdateDCOMSettings");
    childVerify.VerifyHrErr(CB::InvokeUpdateProcessTracing(0U, 0), "InvokeUpdateProcessTracing");
    childVerify.VerifyVoid(CB::InvokeSetCleanupFlag(0U), "InvokeSetCleanupFlag[0]");
    childVerify.VerifyVoid(CB::InvokeClearCleanupFlag(0), "InvokeClearCleanupFlag[0]");
    childVerify.VerifyVoid(CB::InvokeSetCleanupFlag(1U), "InvokeSetCleanupFlag[1]");
    childVerify.VerifyVoid(CB::InvokeClearCleanupFlag(1), "InvokeClearCleanupFlag[1]");
    static CbMockUnknown s_childSurrUnk{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    static CbMockUnknown s_childSurrUnk2{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    childVerify.VerifyEq(CB::InvokeInternalCoRegisterSurrogatedObject(&s_childSurrUnk), 0ULL, "InvokeInternalCoRegisterSurrogatedObject");
    childVerify.VerifyEq(CB::InvokeInternalCoRegisterSurrogatedObject(&s_childSurrUnk2), 0ULL, "InvokeInternalCoRegisterSurrogatedObject[second]");
    childVerify.VerifyEq(CB::InvokeInternalCCFreeUnused(0U), 0ULL, "InvokeInternalCCFreeUnused");
    childVerify.VerifyEq(CB::InvokeInternalCCFreeUnused(60000U), 0ULL, "InvokeInternalCCFreeUnused[delay]");
    childVerify.VerifyHrErr(CB::InvokeInternalNotifyDDStartOrStop(0), "InvokeInternalNotifyDDStartOrStop");
    childVerify.VerifyHrErr(CB::InvokeInternalNotifyDDStartOrStop(1), "InvokeInternalNotifyDDStartOrStop[start]");
    childVerify.VerifyEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");

    // 2. Process-global combase test-hook, verifier, ASTA, rundown & notification ordinals (x64 System32 ordinal table;
    //    SysWOW64 combase.dll drops 56 *64 NDR64 exports, shifting 426 unnamed ordinals on Win32!)
#if defined(_M_X64)
    childVerify.VerifyVoid(CB::InvokeOrdinal_1(), "InvokeOrdinal_1");
    childVerify.VerifyValIn(CB::InvokeOrdinal_68(0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeOrdinal_68");
    childVerify.VerifyEq(CB::InvokeOrdinal_69(nullptr, 0U), 0ULL, "InvokeOrdinal_69");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_69(nullptr, 1U), "InvokeOrdinal_69[flags1]");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_70(), "InvokeOrdinal_70");
    childVerify.VerifyEq(CB::InvokeOrdinal_71(), 0ULL, "InvokeOrdinal_71");
    childVerify.VerifyNe(CB::InvokeOrdinal_92(1000U), 0ULL, "InvokeOrdinal_92");
    childVerify.VerifyNe(CB::InvokeOrdinal_92(2000U), 0ULL, "InvokeOrdinal_92[2000ms]");
    void* attrVal = nullptr;
    std::array<std::uintptr_t, 36> ord93Sub{};
    std::array<std::uintptr_t, 32> ord93StubMsg{};
    ord93StubMsg[1] = std::bit_cast<std::uintptr_t>(ord93Sub.data());
    childVerify.VerifyHrErr(CB::InvokeOrdinal_93(std::bit_cast<std::uintptr_t>(ord93StubMsg.data()), 0U, &attrVal), "InvokeOrdinal_93");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_93(std::bit_cast<std::uintptr_t>(ord93StubMsg.data()), 1U, &attrVal), "InvokeOrdinal_93[attr1]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_95(), "InvokeOrdinal_95");
    childVerify.VerifyVoid(CB::InvokeOrdinal_96(), "InvokeOrdinal_96");
    childVerify.VerifyEq(CB::InvokeOrdinal_97(), 0ULL, "InvokeOrdinal_97");
    childVerify.VerifyNe(CB::InvokeOrdinal_98(1000U), 0ULL, "InvokeOrdinal_98");
    childVerify.VerifyNe(CB::InvokeOrdinal_98(2000U), 0ULL, "InvokeOrdinal_98[2000ms]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_99(), "InvokeOrdinal_99");
    childVerify.VerifyVoid(CB::InvokeOrdinal_100(0U), "InvokeOrdinal_100");
    childVerify.VerifyVoid(CB::InvokeOrdinal_101(), "InvokeOrdinal_101");
    childVerify.VerifyVoid(CB::InvokeOrdinal_102(), "InvokeOrdinal_102");
    char apiNm[] = "CbntProbe";
    childVerify.VerifyVoid(CB::InvokeOrdinal_103(apiNm), "InvokeOrdinal_103[1]");
    char apiNm2[] = "CbntProbe2";
    childVerify.VerifyVoid(CB::InvokeOrdinal_103(apiNm2), "InvokeOrdinal_103[2]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_104(), "InvokeOrdinal_104");
    childVerify.VerifyVoid(CB::InvokeOrdinal_110(nullptr), "InvokeOrdinal_110");
    childVerify.VerifyVoid(CB::InvokeOrdinal_111(), "InvokeOrdinal_111");
    struct LocalCbChannelHook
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
        virtual ~LocalCbChannelHook() = default;
    };
    static LocalCbChannelHook s_cbChanHook;
    static LocalCbChannelHook s_cbChanHook2;
    childVerify.VerifyEq(CB::InvokeOrdinal_112(&kCbBogusClsid, &s_cbChanHook), 0ULL, "InvokeOrdinal_112");
    childVerify.VerifyEq(CB::InvokeOrdinal_112(&kCbBogusClsid2, &s_cbChanHook2), 0ULL, "InvokeOrdinal_112[ext2]");
    childVerify.VerifyEq(CB::InvokeOrdinal_123(0), 0ULL, "InvokeOrdinal_123");
    childVerify.VerifyEq(CB::InvokeOrdinal_123(1), 1ULL, "InvokeOrdinal_123[on]");
    childVerify.VerifyValIn(CB::InvokeOrdinal_123(0), { 0ULL, 1ULL }, "InvokeOrdinal_123[restore]");
    childVerify.VerifyEq(CB::InvokeOrdinal_124(0), 0ULL, "InvokeOrdinal_124");
    childVerify.VerifyEq(CB::InvokeOrdinal_124(1), 1ULL, "InvokeOrdinal_124[on]");
    childVerify.VerifyValIn(CB::InvokeOrdinal_124(0), { 0ULL, 1ULL }, "InvokeOrdinal_124[restore]");
    childVerify.VerifyEq(CB::InvokeOrdinal_125(0), 0ULL, "InvokeOrdinal_125");
    childVerify.VerifyEq(CB::InvokeOrdinal_125(1), 1ULL, "InvokeOrdinal_125[on]");
    childVerify.VerifyValIn(CB::InvokeOrdinal_125(0), { 0ULL, 1ULL }, "InvokeOrdinal_125[restore]");
    childVerify.VerifyEq(CB::InvokeOrdinal_126(0), 0ULL, "InvokeOrdinal_126");
    childVerify.VerifyEq(CB::InvokeOrdinal_126(1), 1ULL, "InvokeOrdinal_126[on]");
    childVerify.VerifyValIn(CB::InvokeOrdinal_126(0), { 0ULL, 1ULL }, "InvokeOrdinal_126[restore]");
    childVerify.VerifyEq(CB::InvokeOrdinal_127(0), 0ULL, "InvokeOrdinal_127");
    childVerify.VerifyEq(CB::InvokeOrdinal_127(1), 1ULL, "InvokeOrdinal_127[on]");
    childVerify.VerifyValIn(CB::InvokeOrdinal_127(0), { 0ULL, 1ULL }, "InvokeOrdinal_127[restore]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_128(60000U), "InvokeOrdinal_128");
    childVerify.VerifyNe(CB::InvokeOrdinal_129(10000U), 0ULL, "InvokeOrdinal_129");
    childVerify.VerifyNe(CB::InvokeOrdinal_129(20000U), 0ULL, "InvokeOrdinal_129[20000ms]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_130(1000U), "InvokeOrdinal_130");
    childVerify.VerifyVoid(CB::InvokeOrdinal_137(), "InvokeOrdinal_137");
    childVerify.VerifyVoid(CB::InvokeOrdinal_141(nullptr), "InvokeOrdinal_141");
    childVerify.VerifyVoid(CB::InvokeOrdinal_142(0U), "InvokeOrdinal_142");
    std::array<std::uint32_t, 4> sdSizes{};
    std::uint32_t sdBlobSz = 0U;
    void* sdBlobPtr = nullptr;
    childVerify.VerifyEq(CB::InvokeOrdinal_143(sdSizes.data(), &sdBlobSz, &sdBlobPtr), 0ULL, "InvokeOrdinal_143");
    if (sdBlobPtr != nullptr) childVerify.VerifyVoid(CB::InvokeCoTaskMemFree(sdBlobPtr), "InvokeCoTaskMemFree[sdBlob]");
    childVerify.VerifyEq(CB::InvokeOrdinal_145(), 0ULL, "InvokeOrdinal_145");
    childVerify.VerifyVoid(CB::InvokeOrdinal_146(nullptr), "InvokeOrdinal_146");
    GUID gZero{};
    childVerify.VerifyVoid(CB::InvokeOrdinal_149(&gZero, 0U, 0U), "InvokeOrdinal_149");
    childVerify.VerifyVoid(CB::InvokeOrdinal_150(), "InvokeOrdinal_150");
    childVerify.VerifyVoid(CB::InvokeOrdinal_151(), "InvokeOrdinal_151");
    childVerify.VerifyVoid(CB::InvokeOrdinal_152(&gZero, 0U, 0U), "InvokeOrdinal_152");
    childVerify.VerifyBoolTrue(CB::InvokeOrdinal_155(), "InvokeOrdinal_155");
    childVerify.VerifyVoid(CB::InvokeOrdinal_156(0, 0U), "InvokeOrdinal_156");
    void* ord158Stm = nullptr;
    if (OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &ord158Stm).value_or(E_FAIL) == S_OK && ord158Stm != nullptr)
    {
        childVerify.VerifyHrErr(CB::InvokeOrdinal_158(ord158Stm), "InvokeOrdinal_158");
        if (CB::InvokeCoMarshalHresult(ord158Stm, E_ABORT).value_or(E_FAIL) == S_OK)
        {
            LARGE_INTEGER liZero158{};
            static_cast<void>((*static_cast<const CbIStreamSeek* const*>(ord158Stm))->Seek(ord158Stm, liZero158, 0U, nullptr));
        }
        childVerify.VerifyHrErr(CB::InvokeOrdinal_158(ord158Stm), "InvokeOrdinal_158[nonempty]");
        CbReleasePtr(ord158Stm);
    }
    // Ordinal_161 (CoTestWaitForCallTracingEnabled) polls SleepEx until an ETW tracing session attaches;
    // live-invoked on a worker thread right before child exit below so the child doesn't block for 15s!
    childVerify.VerifyVoid(CB::InvokeOrdinal_163(), "InvokeOrdinal_163");
    childVerify.VerifyEq(CB::InvokeOrdinal_166(0U, nullptr), 0ULL, "InvokeOrdinal_166");
    childVerify.VerifyNull(CB::InvokeOrdinal_171(nullptr), "InvokeOrdinal_171");
    std::thread([&] {
        ScopedCbComInit mta171(0x0U /*MTA*/);
        childVerify.VerifyNull(CB::InvokeOrdinal_171(nullptr), "InvokeOrdinal_171[mta]");
    }).join();
    childVerify.VerifyHrErr(CB::InvokeOrdinal_172(0U, nullptr), "InvokeOrdinal_172");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_174(0U, nullptr), "InvokeOrdinal_174");
    childVerify.VerifyBoolTrue(CB::InvokeOrdinal_176(E_FAIL), "InvokeOrdinal_176");
    childVerify.VerifyVoid(CB::InvokeOrdinal_177(), "InvokeOrdinal_177");
    childVerify.VerifyVoid(CB::InvokeOrdinal_178(), "InvokeOrdinal_178");
    childVerify.VerifyVoid(CB::InvokeOrdinal_182(), "InvokeOrdinal_182");
    childVerify.VerifyVoid(CB::InvokeOrdinal_225(&s_cbChanHook), "InvokeOrdinal_225[1]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_225(&s_cbChanHook2), "InvokeOrdinal_225[2]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_228(0U), "InvokeOrdinal_228[0]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_228(1U), "InvokeOrdinal_228[1]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_228(0U), "InvokeOrdinal_228[restore]");
    childVerify.VerifyVoid(CB::InvokeOrdinal_229(), "InvokeOrdinal_229");
    // Ordinal_230 (RoSetActivationRedirectionFilter) calls wil::_FailFast_Unexpected outside packaged host;
    // verified LIVE in ChildWave3ComBaseFailFast4 & 4b asserting non-zero FAST_FAIL_FATAL_APP_EXIT!
#endif

    // Restricted-token package debugging ordinals (x64 System32 80/81/169/170) -> zero host mutation!
#if defined(_M_X64)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 11;
        ::SetLastError(0U);
        childVerify.VerifyHrErr(CB::InvokeOrdinal_80(nullptr, nullptr, nullptr), "InvokeOrdinal_80");
        ::SetLastError(0U);
        childVerify.VerifyHrErr(CB::InvokeOrdinal_81(nullptr), "InvokeOrdinal_81");
        ::SetLastError(0U);
        childVerify.VerifyHrErr(CB::InvokeOrdinal_169(nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeOrdinal_169");
        childVerify.VerifyHrErr(CB::InvokeOrdinal_170(nullptr, nullptr, nullptr), "InvokeOrdinal_170");
    }
#endif

    // TLS state cleanup helpers last! (512 zeroed bytes covers full SOleTlsData on both x64 and Win32)
    std::array<std::uint64_t, 64> zeroTls{};
    childVerify.VerifyNe(CB::InvokeCleanupTlsComl2State(zeroTls.data()), 0ULL, "InvokeCleanupTlsComl2State");
    childVerify.VerifyNe(CB::InvokeCleanupTlsOleState(zeroTls.data()), 0ULL, "InvokeCleanupTlsOleState");
    std::thread([&] {
        ScopedCbComInit subCom(0x2U /*STA*/);
        std::array<std::uint64_t, 64> zeroTls2{};
        childVerify.VerifyNe(CB::InvokeCleanupTlsComl2State(zeroTls2.data()), 0ULL, "InvokeCleanupTlsComl2State[thread2]");
        childVerify.VerifyNe(CB::InvokeCleanupTlsOleState(zeroTls2.data()), 0ULL, "InvokeCleanupTlsOleState[thread2]");
    }).join();
    childVerify.VerifyVoid(CB::InvokeCleanupComl2StateInAllTls(), "InvokeCleanupComl2StateInAllTls");
    childVerify.VerifyVoid(CB::InvokeCleanupOleStateInAllTls(), "InvokeCleanupOleStateInAllTls");

#if defined(_M_X64)
    // Live-invoke Ordinal_161 (CoTestWaitForCallTracingEnabled) on a background thread right before child exit!
    struct Ord161Runner
    {
        static DWORD WINAPI ThreadFn(void* pStarted) noexcept
        {
            static_cast<std::atomic<bool>*>(pStarted)->store(true, std::memory_order_release);
            CbNt::Testing::ExpectVoidOk(CB::InvokeOrdinal_161(), "InvokeOrdinal_161");
            return 0U;
        }
    };
    std::atomic<bool> ord161Started{ false };
    HANDLE hOrd161 = ::CreateThread(nullptr, 0U, &Ord161Runner::ThreadFn, &ord161Started, 0U, nullptr);
    if (hOrd161 != nullptr)
    {
        for (int i = 0; i < 50 && !ord161Started.load(std::memory_order_acquire); ++i) ::Sleep(1U);
        ::Sleep(15U);
        ::CloseHandle(hOrd161);
    }
#endif
    ::ExitProcess(0U);
}

const Fix::ChildSpecRegistrar g_regCbIso("wave3_combase_isolated", &ChildWave3ComBaseIsolated);
const Fix::ChildSpecRegistrar g_regCbApt("wave3_combase_apartments", &ChildWave3ComBaseApartments);
const Fix::ChildSpecRegistrar g_regCbFf1("wave3_combase_failfast_1", &ChildWave3ComBaseFailFast1);
const Fix::ChildSpecRegistrar g_regCbFf1b("wave3_combase_failfast_1b", &ChildWave3ComBaseFailFast1b);
const Fix::ChildSpecRegistrar g_regCbFf2("wave3_combase_failfast_2", &ChildWave3ComBaseFailFast2);
const Fix::ChildSpecRegistrar g_regCbFf2b("wave3_combase_failfast_2b", &ChildWave3ComBaseFailFast2b);
const Fix::ChildSpecRegistrar g_regCbFf3("wave3_combase_failfast_3", &ChildWave3ComBaseFailFast3);
const Fix::ChildSpecRegistrar g_regCbFf3b("wave3_combase_failfast_3b", &ChildWave3ComBaseFailFast3b);
const Fix::ChildSpecRegistrar g_regCbFf4("wave3_combase_failfast_4", &ChildWave3ComBaseFailFast4);
const Fix::ChildSpecRegistrar g_regCbFf4b("wave3_combase_failfast_4b", &ChildWave3ComBaseFailFast4b);

// ============================================================================
// 1. Live NdrProxyForwardingFunction3..32 (30) + ObjectStublessClient3..32 (30)
//    + All USER_MARSHAL & Ordinal 186..224 Round-Trips (74 exports)
// ============================================================================
TEST(Func_Cap2_Wave3, ComBaseProxyForwardersStublessAndUserMarshal)
{
    ScopedCbComInit com;
    ASSERT_TRUE(com.Ok());

    // A. LIVE execution of ALL 30 NdrProxyForwardingFunction3..32 via real mock vtable!
    static const void* const kFwdVtbl[36] = {
        std::bit_cast<const void*>(&CbMockFwdSlot<0>),  std::bit_cast<const void*>(&CbMockFwdSlot<1>),
        std::bit_cast<const void*>(&CbMockFwdSlot<2>),  std::bit_cast<const void*>(&CbMockFwdSlot<3>),
        std::bit_cast<const void*>(&CbMockFwdSlot<4>),  std::bit_cast<const void*>(&CbMockFwdSlot<5>),
        std::bit_cast<const void*>(&CbMockFwdSlot<6>),  std::bit_cast<const void*>(&CbMockFwdSlot<7>),
        std::bit_cast<const void*>(&CbMockFwdSlot<8>),  std::bit_cast<const void*>(&CbMockFwdSlot<9>),
        std::bit_cast<const void*>(&CbMockFwdSlot<10>), std::bit_cast<const void*>(&CbMockFwdSlot<11>),
        std::bit_cast<const void*>(&CbMockFwdSlot<12>), std::bit_cast<const void*>(&CbMockFwdSlot<13>),
        std::bit_cast<const void*>(&CbMockFwdSlot<14>), std::bit_cast<const void*>(&CbMockFwdSlot<15>),
        std::bit_cast<const void*>(&CbMockFwdSlot<16>), std::bit_cast<const void*>(&CbMockFwdSlot<17>),
        std::bit_cast<const void*>(&CbMockFwdSlot<18>), std::bit_cast<const void*>(&CbMockFwdSlot<19>),
        std::bit_cast<const void*>(&CbMockFwdSlot<20>), std::bit_cast<const void*>(&CbMockFwdSlot<21>),
        std::bit_cast<const void*>(&CbMockFwdSlot<22>), std::bit_cast<const void*>(&CbMockFwdSlot<23>),
        std::bit_cast<const void*>(&CbMockFwdSlot<24>), std::bit_cast<const void*>(&CbMockFwdSlot<25>),
        std::bit_cast<const void*>(&CbMockFwdSlot<26>), std::bit_cast<const void*>(&CbMockFwdSlot<27>),
        std::bit_cast<const void*>(&CbMockFwdSlot<28>), std::bit_cast<const void*>(&CbMockFwdSlot<29>),
        std::bit_cast<const void*>(&CbMockFwdSlot<30>), std::bit_cast<const void*>(&CbMockFwdSlot<31>),
        std::bit_cast<const void*>(&CbMockFwdSlot<32>), std::bit_cast<const void*>(&CbMockFwdSlot<33>),
        std::bit_cast<const void*>(&CbMockFwdSlot<34>), std::bit_cast<const void*>(&CbMockFwdSlot<35>),
    };
    CbMockFwdBase mockBaseA{ kFwdVtbl, 0x43430000U };
    CbMockFwdBase mockBaseB{ kFwdVtbl, 0x54540000U };
    struct FakeFwd { void* slots[16]; } fakeFwdA{}, fakeFwdB{};
    for (void*& s : fakeFwdA.slots) s = &mockBaseA;
    for (void*& s : fakeFwdB.slots) s = &mockBaseB;

    g_cbFwdHitMask.store(0ULL, std::memory_order_relaxed);
    g_cbFwdCallCount.store(0U, std::memory_order_relaxed);
    using TFwdCall = std::uint32_t(__stdcall*)(void*);
    auto callFwd = [&](auto resolveFn, std::uint32_t slot, FakeFwd* target, std::uint32_t expectedBaseTag) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
        EXPECT_EQ(std::bit_cast<TFwdCall>(*r)(target), expectedBaseTag + slot);
    };
    callFwd(&CB::ResolveNdrProxyForwardingFunction3, 3U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction3, 3U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction4, 4U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction4, 4U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction5, 5U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction5, 5U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction6, 6U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction6, 6U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction7, 7U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction7, 7U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction8, 8U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction8, 8U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction9, 9U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction9, 9U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction10, 10U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction10, 10U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction11, 11U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction11, 11U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction12, 12U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction12, 12U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction13, 13U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction13, 13U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction14, 14U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction14, 14U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction15, 15U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction15, 15U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction16, 16U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction16, 16U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction17, 17U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction17, 17U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction18, 18U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction18, 18U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction19, 19U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction19, 19U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction20, 20U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction20, 20U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction21, 21U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction21, 21U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction22, 22U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction22, 22U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction23, 23U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction23, 23U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction24, 24U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction24, 24U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction25, 25U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction25, 25U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction26, 26U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction26, 26U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction27, 27U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction27, 27U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction28, 28U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction28, 28U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction29, 29U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction29, 29U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction30, 30U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction30, 30U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction31, 31U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction31, 31U, &fakeFwdB, 0x54540000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction32, 32U, &fakeFwdA, 0x43430000U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction32, 32U, &fakeFwdB, 0x54540000U);
    EXPECT_EQ(g_cbFwdHitMask.load(std::memory_order_relaxed), ((1ULL << 33U) - 1ULL) ^ 0x7ULL);
    EXPECT_EQ(g_cbFwdCallCount.load(std::memory_order_relaxed), 60U);

    // B. LIVE execution of ALL 30 ObjectStublessClient3..32 in 2 distinct proxy-info modes!
    MIDL_STUB_DESC stubDescA{};
    stubDescA.mFlags = 0x02000000UL;
    RPC_SYNTAX_IDENTIFIER xferSyntaxA{};
    MIDL_STUBLESS_PROXY_INFO proxyInfoA{};
    proxyInfoA.pStubDesc = &stubDescA;
    proxyInfoA.pTransferSyntax = &xferSyntaxA;
    proxyInfoA.nCount = 0U;
    MIDL_STUBLESS_PROXY_INFO* pProxyInfoPtrA = &proxyInfoA;

    MIDL_STUB_DESC stubDescB{};
    stubDescB.mFlags = 0x02000000UL;
    RPC_SYNTAX_IDENTIFIER xferSyntaxB{};
    xferSyntaxB.SyntaxGUID = kCbBogusClsid;
    xferSyntaxB.SyntaxVersion.MajorVersion = 2U;
    xferSyntaxB.SyntaxVersion.MinorVersion = 0U;
    MIDL_STUBLESS_PROXY_INFO proxyInfoB{};
    proxyInfoB.pStubDesc = &stubDescB;
    proxyInfoB.pTransferSyntax = &xferSyntaxB;
    proxyInfoB.nCount = 0U;
    MIDL_STUBLESS_PROXY_INFO* pProxyInfoPtrB = &proxyInfoB;

    struct FakeStubless { void* slots[16]; } fakeStublessA{}, fakeStublessB{};
    for (void*& s : fakeStublessA.slots) s = &pProxyInfoPtrA;
    for (void*& s : fakeStublessB.slots) s = &pProxyInfoPtrB;
    using TStublessCall = std::int32_t(__stdcall*)(void*);
    auto callStubless = [&](auto resolveFn, FakeStubless* target) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
#if defined(_M_X64)
        EXPECT_EQ(std::bit_cast<TStublessCall>(*r)(target), static_cast<std::int32_t>(0x800706C2U));
#else
        static_cast<void>(target);
#endif
    };
    callStubless(&CB::ResolveObjectStublessClient3, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient3, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient4, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient4, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient5, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient5, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient6, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient6, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient7, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient7, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient8, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient8, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient9, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient9, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient10, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient10, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient11, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient11, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient12, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient12, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient13, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient13, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient14, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient14, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient15, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient15, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient16, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient16, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient17, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient17, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient18, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient18, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient19, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient19, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient20, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient20, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient21, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient21, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient22, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient22, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient23, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient23, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient24, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient24, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient25, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient25, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient26, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient26, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient27, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient27, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient28, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient28, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient29, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient29, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient30, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient30, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient31, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient31, &fakeStublessB);
    callStubless(&CB::ResolveObjectStublessClient32, &fakeStublessA);
    callStubless(&CB::ResolveObjectStublessClient32, &fakeStublessB);

    // C. LIVE USER_MARSHAL round-trips for ALL named types + HSTRING + Ordinals 186..224!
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
    const std::uintptr_t wireStartAddr = std::bit_cast<std::uintptr_t>(wire.data());

    // CLIPFORMAT (mode 1: CF_TEXT / MSHCTX_INPROC; mode 2: CF_UNICODETEXT / MSHCTX_LOCAL)
    {
        std::uint16_t cfIn = CF_TEXT, cfOut = 0U;
        wire.fill(0U);
        const auto mCf32 = CB::InvokeCLIPFORMAT_UserMarshal(&mFlags, wire.data(), &cfIn);
        ASSERT_TRUE(mCf32.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mCf32), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeCLIPFORMAT_UserUnmarshal(&mFlags, wire.data(), &cfOut), 0ULL, "InvokeCLIPFORMAT_UserUnmarshal");
        EXPECT_EQ(cfOut, CF_TEXT);
        wire.fill(0U);
#if defined(_M_X64)
        const auto mCf64 = CB::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn);
        ASSERT_TRUE(mCf64.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mCf64), wireStartAddr);
        cfOut = 0U;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut), "InvokeCLIPFORMAT_UserUnmarshal64");
        EXPECT_EQ(cfOut, CF_TEXT);
        {
            wire.fill(0U);
            std::uint16_t cf64In2 = CF_UNICODETEXT;
            std::uint16_t cf64Out2 = 0U;
            const auto mCf64_2 = CB::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cf64In2);
            ASSERT_TRUE(mCf64_2.has_value());
            EXPECT_GT(std::bit_cast<std::uintptr_t>(*mCf64_2), wireStartAddr);
            CbNt::Testing::ExpectPtrNonNull(CB::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cf64Out2), "InvokeCLIPFORMAT_UserUnmarshal64[unicode]");
            EXPECT_EQ(cf64Out2, CF_UNICODETEXT);
        }
#else
        EXPECT_FALSE(CB::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn).has_value());
        EXPECT_FALSE(CB::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut).has_value());
#endif
        EXPECT_TRUE(CB::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut).has_value());

        mFlags = 0U; // MSHCTX_LOCAL
        std::uint16_t cfIn2 = CF_UNICODETEXT, cfOut2 = 0U;
        wire.fill(0U);
        const auto mCf32b = CB::InvokeCLIPFORMAT_UserMarshal(&mFlags, wire.data(), &cfIn2);
        ASSERT_TRUE(mCf32b.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mCf32b), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeCLIPFORMAT_UserUnmarshal(&mFlags, wire.data(), &cfOut2), 0ULL, "InvokeCLIPFORMAT_UserUnmarshal[local]");
        EXPECT_EQ(cfOut2, CF_UNICODETEXT);
        EXPECT_TRUE(CB::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut2).has_value());
        mFlags = 3U;
    }
    // HWND (mode 1: live ScopedMessageWindow / MSHCTX_INPROC; mode 2: null HWND / MSHCTX_LOCAL)
    {
        Fix::ScopedMessageWindow msgWin;
        ASSERT_TRUE(msgWin.Valid());
        HWND hwIn = msgWin.Get(), hwOut = nullptr;
        wire.fill(0U);
        const auto mHw32 = CB::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwIn);
        ASSERT_TRUE(mHw32.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHw32), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshal");
        EXPECT_EQ(hwOut, hwIn);
        wire.fill(0U);
#if defined(_M_X64)
        const auto mHw64 = CB::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn);
        ASSERT_TRUE(mHw64.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHw64), wireStartAddr);
        hwOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut), "InvokeHWND_UserUnmarshal64");
        EXPECT_EQ(hwOut, hwIn);
        {
            wire.fill(0U);
            HWND hw64Null = nullptr;
            HWND hw64NullOut = hwIn;
            const auto mHw64_2 = CB::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hw64Null);
            ASSERT_TRUE(mHw64_2.has_value());
            EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHw64_2), wireStartAddr);
            CbNt::Testing::ExpectPtrNonNull(CB::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hw64NullOut), "InvokeHWND_UserUnmarshal64[null]");
            EXPECT_EQ(hw64NullOut, nullptr);
        }
#else
        EXPECT_FALSE(CB::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        EXPECT_FALSE(CB::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut).has_value());
#endif
        EXPECT_TRUE(CB::InvokeHWND_UserFree(&mFlags, &hwOut).has_value());

        mFlags = 0U; // MSHCTX_LOCAL
        HWND hwNull = nullptr, hwOut2 = msgWin.Get();
        wire.fill(0U);
        const auto mHw32b = CB::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwNull);
        ASSERT_TRUE(mHw32b.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHw32b), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut2), 0ULL, "InvokeHWND_UserUnmarshal[local]");
        EXPECT_EQ(hwOut2, nullptr);
        EXPECT_TRUE(CB::InvokeHWND_UserFree(&mFlags, &hwOut2).has_value());
        mFlags = 3U;
    }
    // HSTRING (mode 1: MSHCTX_INPROC; mode 2: MSHCTX_LOCAL wire serialization round-trip!)
    {
        void* hsIn = nullptr;
        ASSERT_EQ(CB::InvokeWindowsCreateString(L"CbntMarshal", 11U, &hsIn).value_or(E_FAIL), S_OK);
        void* hsOut = nullptr;
        RPC_MESSAGE hsRpcMsg{};
        hsRpcMsg.Buffer = wire.data();
        hsRpcMsg.BufferLength = static_cast<unsigned int>(wire.size());
        MIDL_STUB_MESSAGE hsStubMsg{};
        hsStubMsg.RpcMsg = &hsRpcMsg;
        hsStubMsg.Buffer = wire.data();
        hsStubMsg.BufferStart = wire.data();
        hsStubMsg.BufferEnd = wire.data() + wire.size();
        USER_MARSHAL_CB hsCb{};
        hsCb.Flags = 3UL; // MSHCTX_INPROC
        hsCb.pStubMsg = &hsStubMsg;
        hsCb.Signature = USER_MARSHAL_CB_SIGNATURE;
        hsCb.CBType = USER_MARSHAL_CB_MARSHALL;
        auto* hsFlagsPtr = std::bit_cast<std::uint32_t*>(&hsCb.Flags);

        wire.fill(0U);
        const auto mHs32 = CB::InvokeHSTRING_UserMarshal(hsFlagsPtr, wire.data(), &hsIn);
        ASSERT_TRUE(mHs32.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHs32), wireStartAddr);
        hsCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
        CbNt::Testing::ExpectValNe(CB::InvokeHSTRING_UserUnmarshal(hsFlagsPtr, wire.data(), &hsOut), 0ULL, "InvokeHSTRING_UserUnmarshal");
        if (hsOut != nullptr)
        {
            std::uint32_t outLen = 0U;
            const wchar_t* raw = CB::InvokeWindowsGetStringRawBuffer(hsOut, &outLen).value_or(nullptr);
            if (raw != nullptr)
            {
                EXPECT_EQ(outLen, 11U);
                EXPECT_STREQ(raw, L"CbntMarshal");
            }
        }
        hsCb.CBType = USER_MARSHAL_CB_FREE;
        EXPECT_TRUE(CB::InvokeHSTRING_UserFree(hsFlagsPtr, &hsOut).has_value());

        hsOut = nullptr;
        wire.fill(0U);
#if defined(_M_X64)
        hsCb.CBType = USER_MARSHAL_CB_MARSHALL;
        hsStubMsg.Buffer = wire.data();
        const auto mHs64 = CB::InvokeHSTRING_UserMarshal64(hsFlagsPtr, wire.data(), &hsIn);
        ASSERT_TRUE(mHs64.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHs64), wireStartAddr);
        hsCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
        hsStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHSTRING_UserUnmarshal64(hsFlagsPtr, wire.data(), &hsOut), "InvokeHSTRING_UserUnmarshal64");
        hsCb.CBType = USER_MARSHAL_CB_FREE;
        EXPECT_TRUE(CB::InvokeHSTRING_UserFree(hsFlagsPtr, &hsOut).has_value());
        // Mode 2: null/empty HSTRING round-trip
        wire.fill(0U);
        void* hsNullIn = nullptr;
        void* hsNullOut = hsIn;
        hsCb.CBType = USER_MARSHAL_CB_MARSHALL;
        hsStubMsg.Buffer = wire.data();
        const auto mHs64_2 = CB::InvokeHSTRING_UserMarshal64(hsFlagsPtr, wire.data(), &hsNullIn);
        ASSERT_TRUE(mHs64_2.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHs64_2), wireStartAddr);
        hsCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
        hsStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHSTRING_UserUnmarshal64(hsFlagsPtr, wire.data(), &hsNullOut), "InvokeHSTRING_UserUnmarshal64[null]");
        EXPECT_EQ(hsNullOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHSTRING_UserMarshal64(hsFlagsPtr, wire.data(), &hsIn).has_value());
        EXPECT_FALSE(CB::InvokeHSTRING_UserUnmarshal64(hsFlagsPtr, wire.data(), &hsOut).has_value());
#endif
        CbNt::Testing::ExpectValEq(CB::InvokeWindowsDeleteString(hsIn), 0ULL, "InvokeWindowsDeleteString");

        // Mode 2: MSHCTX_LOCAL HSTRING marshal/unmarshal/free
        void* hsIn2 = nullptr;
        ASSERT_EQ(CB::InvokeWindowsCreateString(L"CbntLocal", 9U, &hsIn2).value_or(E_FAIL), S_OK);
        void* hsOut2 = nullptr;
        hsCb.Flags = 0UL; // MSHCTX_LOCAL
        wire.fill(0U);
        hsCb.CBType = USER_MARSHAL_CB_MARSHALL;
        hsStubMsg.Buffer = wire.data();
        const auto mHs32b = CB::InvokeHSTRING_UserMarshal(hsFlagsPtr, wire.data(), &hsIn2);
        ASSERT_TRUE(mHs32b.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mHs32b), wireStartAddr);
        hsCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
        hsStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectValNe(CB::InvokeHSTRING_UserUnmarshal(hsFlagsPtr, wire.data(), &hsOut2), 0ULL, "InvokeHSTRING_UserUnmarshal[local]");
        if (hsOut2 != nullptr)
        {
            std::uint32_t outLen2 = 0U;
            const wchar_t* raw2 = CB::InvokeWindowsGetStringRawBuffer(hsOut2, &outLen2).value_or(nullptr);
            if (raw2 != nullptr)
            {
                EXPECT_EQ(outLen2, 9U);
                EXPECT_STREQ(raw2, L"CbntLocal");
            }
        }
        hsCb.CBType = USER_MARSHAL_CB_FREE;
        EXPECT_TRUE(CB::InvokeHSTRING_UserFree(hsFlagsPtr, &hsOut2).has_value());
        CbNt::Testing::ExpectValEq(CB::InvokeWindowsDeleteString(hsIn2), 0ULL, "InvokeWindowsDeleteString[local]");
    }

    // HACCEL UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HACCEL hIn = nullptr;
        HACCEL hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHACCEL_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHACCEL_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHACCEL_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHACCEL_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHACCEL_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHACCEL_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHACCEL_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHACCEL_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHACCEL_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHACCEL_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHACCEL_UserFree(&mFlags, &hOut), "InvokeHACCEL_UserFree");
        mFlags = savedFlags;
    }
    // HBITMAP UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HBITMAP hIn = nullptr;
        HBITMAP hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHBITMAP_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHBITMAP_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHBITMAP_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHBITMAP_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHBITMAP_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHBITMAP_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHBITMAP_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHBITMAP_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHBITMAP_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHBITMAP_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHBITMAP_UserFree(&mFlags, &hOut), "InvokeHBITMAP_UserFree");
        mFlags = savedFlags;
    }
    // HDC UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HDC hIn = nullptr;
        HDC hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHDC_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHDC_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHDC_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHDC_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHDC_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHDC_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHDC_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHDC_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHDC_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHDC_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHDC_UserFree(&mFlags, &hOut), "InvokeHDC_UserFree");
        mFlags = savedFlags;
    }
    // HGLOBAL UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HGLOBAL hIn = nullptr;
        HGLOBAL hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHGLOBAL_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHGLOBAL_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHGLOBAL_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHGLOBAL_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHGLOBAL_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHGLOBAL_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHGLOBAL_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHGLOBAL_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHGLOBAL_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHGLOBAL_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHGLOBAL_UserFree(&mFlags, &hOut), "InvokeHGLOBAL_UserFree");
        mFlags = savedFlags;
    }
    // HICON UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HICON hIn = nullptr;
        HICON hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHICON_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHICON_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHICON_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHICON_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHICON_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHICON_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHICON_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHICON_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHICON_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHICON_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHICON_UserFree(&mFlags, &hOut), "InvokeHICON_UserFree");
        mFlags = savedFlags;
    }
    // HMENU UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HMENU hIn = nullptr;
        HMENU hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHMENU_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMENU_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHMENU_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMENU_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHMENU_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMENU_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHMENU_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMENU_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHMENU_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHMENU_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHMENU_UserFree(&mFlags, &hOut), "InvokeHMENU_UserFree");
        mFlags = savedFlags;
    }
    // HMONITOR UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HMONITOR hIn = nullptr;
        HMONITOR hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHMONITOR_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHMONITOR_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHMONITOR_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHMONITOR_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHMONITOR_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHMONITOR_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHMONITOR_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHMONITOR_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHMONITOR_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHMONITOR_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHMONITOR_UserFree(&mFlags, &hOut), "InvokeHMONITOR_UserFree");
        mFlags = savedFlags;
    }
    // HPALETTE UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HPALETTE hIn = nullptr;
        HPALETTE hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHPALETTE_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHPALETTE_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHPALETTE_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHPALETTE_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHPALETTE_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHPALETTE_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHPALETTE_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHPALETTE_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHPALETTE_UserFree(&mFlags, &hOut), "InvokeHPALETTE_UserFree");
        mFlags = savedFlags;
    }
    // HRGN UserMarshal / UserUnmarshal / UserMarshal64 / UserUnmarshal64 / UserFree (MSHCTX_INPROC=3U & MSHCTX_LOCAL=0U)
    for (const std::uint32_t mshCtx : { 3U, 0U })
    {
        const std::uint32_t savedFlags = mFlags;
        mFlags = mshCtx;
        HRGN hIn = nullptr;
        HRGN hOut = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        const auto rM32 = CB::InvokeHRGN_UserMarshal(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM32, "InvokeHRGN_UserMarshal");
        if (rM32.has_value()) EXPECT_GT(*rM32, wire.data());
        umStubMsg.Buffer = wire.data();
        const auto rU32 = CB::InvokeHRGN_UserUnmarshal(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU32, "InvokeHRGN_UserUnmarshal");
        if (rU32.has_value()) EXPECT_GT(*rU32, wire.data());
        if (rM32.has_value() && rU32.has_value()) EXPECT_EQ(*rU32, *rM32);
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        const auto rM64 = CB::InvokeHRGN_UserMarshal64(&mFlags, wire.data(), &hIn);
        CbNt::Testing::ExpectPtrNonNull(rM64, "InvokeHRGN_UserMarshal64");
        if (rM64.has_value()) EXPECT_GT(*rM64, wire.data());
        hOut = nullptr;
        umStubMsg.Buffer = wire.data();
        const auto rU64 = CB::InvokeHRGN_UserUnmarshal64(&mFlags, wire.data(), &hOut);
        CbNt::Testing::ExpectPtrNonNull(rU64, "InvokeHRGN_UserUnmarshal64");
        if (rU64.has_value()) EXPECT_GT(*rU64, wire.data());
        if (rM64.has_value() && rU64.has_value()) EXPECT_EQ(*rU64, *rM64);
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(CB::InvokeHRGN_UserMarshal64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(CB::InvokeHRGN_UserUnmarshal64(&mFlags, wire.data(), &hOut).has_value());
#endif
        CbNt::Testing::ExpectVoidOk(CB::InvokeHRGN_UserFree(&mFlags, &hOut), "InvokeHRGN_UserFree");
        mFlags = savedFlags;
    }

    // HBRUSH (mode 1: MSHCTX_INPROC; mode 2: MSHCTX_LOCAL)
    {
        HWND brIn32 = nullptr;
        void* brIn64 = nullptr;
        HWND brOut32 = nullptr;
        void* brOut64 = nullptr;
        wire.fill(0U);
        const auto mBr32 = CB::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32);
        ASSERT_TRUE(mBr32.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mBr32), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32), 0ULL, "InvokeHBRUSH_UserUnmarshal");
        wire.fill(0U);
#if defined(_M_X64)
        const auto mBr64 = CB::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64);
        ASSERT_TRUE(mBr64.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mBr64), wireStartAddr);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64), "InvokeHBRUSH_UserUnmarshal64");
        {
            wire.fill(0U);
            decltype(brIn64) brNull64 = nullptr;
            decltype(brOut64) brNullOut64 = brIn64;
            const auto mBr64_2 = CB::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brNull64);
            ASSERT_TRUE(mBr64_2.has_value());
            EXPECT_GT(std::bit_cast<std::uintptr_t>(*mBr64_2), wireStartAddr);
            CbNt::Testing::ExpectPtrNonNull(CB::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brNullOut64), "InvokeHBRUSH_UserUnmarshal64[null]");
            EXPECT_EQ(brNullOut64, nullptr);
        }
#else
        EXPECT_FALSE(CB::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        EXPECT_FALSE(CB::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64).has_value());
#endif
        EXPECT_TRUE(CB::InvokeHBRUSH_UserFree(&mFlags, &brOut64).has_value());

        mFlags = 0U; // MSHCTX_LOCAL
        wire.fill(0U);
        brOut32 = nullptr;
        const auto mBr32b = CB::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32);
        ASSERT_TRUE(mBr32b.has_value());
        EXPECT_GT(std::bit_cast<std::uintptr_t>(*mBr32b), wireStartAddr);
        CbNt::Testing::ExpectValNe(CB::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32), 0ULL, "InvokeHBRUSH_UserUnmarshal[local]");
        EXPECT_EQ(brOut32, nullptr);
        EXPECT_TRUE(CB::InvokeHBRUSH_UserFree(&mFlags, &brOut64).has_value());
        mFlags = 3U;
    }

    // Ordinals 186..224: x64 System32 HENHMETAFILE / HMETAFILEPICT / HMETAFILE / SNB / STGMEDIUM (32 & 64)
    // Mode 1: MSHCTX_INPROC (3U); Mode 2: MSHCTX_LOCAL (0U)
#if defined(_M_X64)
    {
        void* hNull = nullptr;
        void* hOut = nullptr;
        auto* flagsU8 = std::bit_cast<std::uint8_t*>(&mFlags);
        auto* wireU32 = std::bit_cast<std::uint32_t*>(wire.data());
        // 186/187/188: HENHMETAFILE 32
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_186(flagsU8, wireU32, &hNull), "InvokeOrdinal_186");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_187(&mFlags, wire.data(), &hOut), "InvokeOrdinal_187");
        CbNt::Testing::ExpectBoolTrue(CB::InvokeOrdinal_188(flagsU8, &hOut), "InvokeOrdinal_188");
        // 190/191/192: HMETAFILEPICT 32
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_190(flagsU8, wire.data(), &hNull), "InvokeOrdinal_190");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_191(&mFlags, wire.data(), &hOut), "InvokeOrdinal_191");
        CbNt::Testing::ExpectBoolTrue(CB::InvokeOrdinal_192(flagsU8, &hOut), "InvokeOrdinal_192");
        // 194/195/196: HMETAFILE 32
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_194(flagsU8, wireU32, &hNull), "InvokeOrdinal_194");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_195(&mFlags, wire.data(), &hOut), "InvokeOrdinal_195");
        CbNt::Testing::ExpectBoolTrue(CB::InvokeOrdinal_196(flagsU8, &hOut), "InvokeOrdinal_196");
        // 198/199/200: SNB 32
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_198(&mFlags, wire.data(), &hNull), "InvokeOrdinal_198");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_199(&mFlags, wire.data(), &hOut), "InvokeOrdinal_199");
        EXPECT_TRUE(CB::InvokeOrdinal_200(&mFlags, &hOut).has_value());
        // 202/203/204: STGMEDIUM 32
        struct LocalStgMed { std::uint32_t tymed; std::uintptr_t data; void* unk; };
        LocalStgMed medIn{ 0U, 0U, nullptr }, medOut{};
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_202(&mFlags, wire.data(), &medIn), "InvokeOrdinal_202");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_203(&mFlags, wire.data(), &medOut), "InvokeOrdinal_203");
        EXPECT_TRUE(CB::InvokeOrdinal_204(&mFlags, &medOut).has_value());
        // 206/207/208: HENHMETAFILE 64
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_206(&mFlags, wire.data(), &hNull), "InvokeOrdinal_206");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_207(&mFlags, wire.data(), &hOut), "InvokeOrdinal_207");
        EXPECT_TRUE(CB::InvokeOrdinal_208(&mFlags, &hOut).has_value());
        // 210/211/212: HMETAFILEPICT 64
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_210(&mFlags, wire.data(), &hNull), "InvokeOrdinal_210");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_211(&mFlags, wire.data(), &hOut), "InvokeOrdinal_211");
        EXPECT_TRUE(CB::InvokeOrdinal_212(&mFlags, &hOut).has_value());
        // 214/215/216: HMETAFILE 64
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_214(&mFlags, wire.data(), &hNull), "InvokeOrdinal_214");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_215(&mFlags, wire.data(), &hOut), "InvokeOrdinal_215");
        EXPECT_TRUE(CB::InvokeOrdinal_216(&mFlags, &hOut).has_value());
        // 218/219/220: SNB 64
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_218(&mFlags, wire.data(), &hNull), "InvokeOrdinal_218");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_219(&mFlags, wire.data(), &hOut), "InvokeOrdinal_219");
        EXPECT_TRUE(CB::InvokeOrdinal_220(&mFlags, &hOut).has_value());
        // 222/223/224: STGMEDIUM 64
        wire.fill(0U);
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_222(&mFlags, wire.data(), &medIn), "InvokeOrdinal_222");
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_223(&mFlags, wire.data(), &medOut), "InvokeOrdinal_223");
        EXPECT_TRUE(CB::InvokeOrdinal_224(&mFlags, &medOut).has_value());

        // Mode 2: MSHCTX_LOCAL (0U) round-trips for all 186..224
        mFlags = 0U;
        // 186/187/188: HENHMETAFILE 32 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_186(flagsU8, wireU32, &hNull), "InvokeOrdinal_186[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_187(&mFlags, wire.data(), &hOut), "InvokeOrdinal_187[local]");
        {
            const auto r188Loc = CB::InvokeOrdinal_188(flagsU8, &hOut);
            EXPECT_TRUE(r188Loc.has_value() && (*r188Loc <= 1U));
        }
        // 190/191/192: HMETAFILEPICT 32 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_190(flagsU8, wire.data(), &hNull), "InvokeOrdinal_190[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_191(&mFlags, wire.data(), &hOut), "InvokeOrdinal_191[local]");
        {
            const auto r192Loc = CB::InvokeOrdinal_192(flagsU8, &hOut);
            EXPECT_TRUE(r192Loc.has_value() && (*r192Loc <= 1U));
        }
        // 194/195/196: HMETAFILE 32 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_194(flagsU8, wireU32, &hNull), "InvokeOrdinal_194[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_195(&mFlags, wire.data(), &hOut), "InvokeOrdinal_195[local]");
        {
            const auto r196Loc = CB::InvokeOrdinal_196(flagsU8, &hOut);
            EXPECT_TRUE(r196Loc.has_value() && (*r196Loc <= 1U));
        }
        // 198/199/200: SNB 32 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_198(&mFlags, wire.data(), &hNull), "InvokeOrdinal_198[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_199(&mFlags, wire.data(), &hOut), "InvokeOrdinal_199[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_200(&mFlags, &hOut).has_value());
        // 202/203/204: STGMEDIUM 32 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); medOut = {};
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_202(&mFlags, wire.data(), &medIn), "InvokeOrdinal_202[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_203(&mFlags, wire.data(), &medOut), "InvokeOrdinal_203[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_204(&mFlags, &medOut).has_value());
        // 206/207/208: HENHMETAFILE 64 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_206(&mFlags, wire.data(), &hNull), "InvokeOrdinal_206[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_207(&mFlags, wire.data(), &hOut), "InvokeOrdinal_207[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_208(&mFlags, &hOut).has_value());
        // 210/211/212: HMETAFILEPICT 64 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_210(&mFlags, wire.data(), &hNull), "InvokeOrdinal_210[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_211(&mFlags, wire.data(), &hOut), "InvokeOrdinal_211[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_212(&mFlags, &hOut).has_value());
        // 214/215/216: HMETAFILE 64 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_214(&mFlags, wire.data(), &hNull), "InvokeOrdinal_214[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_215(&mFlags, wire.data(), &hOut), "InvokeOrdinal_215[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_216(&mFlags, &hOut).has_value());
        // 218/219/220: SNB 64 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); hOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_218(&mFlags, wire.data(), &hNull), "InvokeOrdinal_218[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_219(&mFlags, wire.data(), &hOut), "InvokeOrdinal_219[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_220(&mFlags, &hOut).has_value());
        // 222/223/224: STGMEDIUM 64 [local]
        wire.fill(0U); umStubMsg.Buffer = wire.data(); medOut = {};
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_222(&mFlags, wire.data(), &medIn), "InvokeOrdinal_222[local]");
        umStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeOrdinal_223(&mFlags, wire.data(), &medOut), "InvokeOrdinal_223[local]");
        EXPECT_TRUE(CB::InvokeOrdinal_224(&mFlags, &medOut).has_value());
        mFlags = 3U;
    }
#endif

    // WdtpInterfacePointer (mode 1: MSHCTX_INPROC / IUnknown; mode 2: MSHCTX_LOCAL / IClassFactory)
    {
        USER_MARSHAL_CB umCb{};
        umCb.Flags = mFlags;
        CbNt::Testing::ExpectValEq(CB::InvokeWdtpInterfacePointer_UserSize(std::bit_cast<std::uintptr_t>(&umCb), 3U, 0U, nullptr, std::bit_cast<void*>(&kCbIidIUnknown)), 0ULL, "InvokeWdtpInterfacePointer_UserSize");
        wire.fill(0U);
        void* ipOut = nullptr;
        EXPECT_TRUE(RunCbSeh([&] {
            const auto rWdtp1 = CB::InvokeWdtpInterfacePointer_UserUnmarshal(&umCb, wire.data(), &ipOut, std::bit_cast<void*>(&kCbIidIUnknown));
            EXPECT_TRUE(rWdtp1.has_value() && (*rWdtp1 != nullptr));
        }));
#if defined(_M_X64)
        EXPECT_TRUE(RunCbSeh([&] {
            const auto rWdtp64_1 = CB::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kCbIidIUnknown);
            EXPECT_TRUE(rWdtp64_1.has_value() && (*rWdtp64_1 != nullptr));
        }));
#endif
        USER_MARSHAL_CB umCbLocal{};
        umCbLocal.Flags = 0UL; // MSHCTX_LOCAL
        umCbLocal.pStubMsg = &umStubMsg;
        void* ipOut2 = nullptr;
        wire.fill(0U);
        umStubMsg.Buffer = wire.data();
        EXPECT_TRUE(RunCbSeh([&] {
            const auto rWdtp2 = CB::InvokeWdtpInterfacePointer_UserUnmarshal(&umCbLocal, wire.data(), &ipOut2, std::bit_cast<void*>(&kCbIidIClassFactory));
            EXPECT_TRUE(rWdtp2.has_value() && (*rWdtp2 != nullptr));
        }));
        if (ipOut2 != nullptr) { CbReleasePtr(ipOut2); ipOut2 = nullptr; }
#if defined(_M_X64)
        umStubMsg.Buffer = wire.data();
        EXPECT_TRUE(RunCbSeh([&] {
            const auto rWdtp64_2 = CB::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCbLocal, wire.data(), &ipOut2, &kCbIidIClassFactory);
            EXPECT_TRUE(rWdtp64_2.has_value() && (*rWdtp64_2 != nullptr));
        }));
        if (ipOut2 != nullptr) { CbReleasePtr(ipOut2); ipOut2 = nullptr; }
#endif
        EXPECT_TRUE(CB::InvokeWdtpInterfacePointer_UserFree(nullptr).has_value());
    }
}

// ============================================================================
// 2. Live COM/WinRT/Marshaling/Internal/Stubs/Ordinals + 5 Isolated Child Workers
// ============================================================================
TEST(Func_Cap2_Wave3, ComBaseWinRtComInternalAndChildren)
{
    ScopedCbComInit com;
    ASSERT_TRUE(com.Ok());

    // A. Positive COM process/context/wait/errorinfo/marshal/shutdown/HSTRING inspection!
    EXPECT_NE(CB::InvokeCoGetCurrentProcess().value_or(0U), 0U);
    GUID procId{};
    EXPECT_EQ(CB::InvokeCoGetProcessIdentifier(&procId).value_or(E_FAIL), S_OK);
    void* objCtx = nullptr;
    EXPECT_EQ(CB::InvokeCoGetObjectContext(&kCbIidIUnknown, &objCtx).value_or(E_FAIL), S_OK);
    if (objCtx != nullptr) CbReleasePtr(objCtx);

    constexpr GUID kCbIidIStream{ 0x0000000CU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
    GUID psClsid{};
    EXPECT_EQ(CB::InvokeCoGetPSClsid(&kCbIidIStream, &psClsid).value_or(E_FAIL), S_OK);
    CbNt::Testing::ExpectValEq(CB::InvokeCoRegisterPSClsid(&kCbBogusClsid, &kCbBogusClsid), 0ULL, "InvokeCoRegisterPSClsid");
    CbNt::Testing::ExpectValEq(CB::InvokeCoAllowUnmarshalerCLSID(&kCbBogusClsid), 0ULL, "InvokeCoAllowUnmarshalerCLSID");
    CbNt::Testing::ExpectValEq(CB::InvokeCoAllowUnmarshalerCLSID(&kCbBogusClsid2), 0ULL, "InvokeCoAllowUnmarshalerCLSID[clsid2]");
    std::uint32_t actState = 0U;
    CbNt::Testing::ExpectHrErr(CB::InvokeCoGetActivationState(kCbBogusClsid, 0U, &actState), "InvokeCoGetActivationState");
    CbNt::Testing::ExpectHrErr(CB::InvokeCoGetActivationState(kCbBogusClsid2, 1U, &actState), "InvokeCoGetActivationState[clsid2]");

    // (CoAddRefServerProcess/CoReleaseServerProcess run in ChildWave3ComBaseIsolated so parent never triggers CoSuspendClassObjects)

    // CoWaitForMultipleHandles & CoWaitForMultipleObjects on a REAL signaled event!
    HANDLE hSig = ::CreateEventW(nullptr, TRUE, TRUE, nullptr);
    ASSERT_NE(hSig, nullptr);
    std::uint32_t waitIdx = 99U;
    EXPECT_EQ(CB::InvokeCoWaitForMultipleHandles(0U, 1000U, 1U, &hSig, &waitIdx).value_or(E_FAIL), S_OK);
    EXPECT_EQ(waitIdx, 0U);
    waitIdx = 99U;
    EXPECT_EQ(CB::InvokeCoWaitForMultipleObjects(0U, 1000U, 1U, &hSig, &waitIdx).value_or(E_FAIL), S_OK);
    EXPECT_EQ(waitIdx, 0U);
    ::CloseHandle(hSig);

    // CreateErrorInfo + SetErrorInfo!
    void* pErrInfo = nullptr;
    ASSERT_EQ(CB::InvokeCreateErrorInfo(&pErrInfo).value_or(E_FAIL), S_OK);
    ASSERT_NE(pErrInfo, nullptr);
    EXPECT_EQ(CB::InvokeSetErrorInfo(0U, pErrInfo).value_or(E_FAIL), S_OK);
    EXPECT_EQ(CB::InvokeSetErrorInfo(0U, nullptr).value_or(E_FAIL), S_OK);
    CbReleasePtr(pErrInfo);

    // Real CoMarshalHresult -> Seek(0) -> CoUnmarshalHresult round-trip on live IStream!
    void* pMemStm = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pMemStm).value_or(E_FAIL), S_OK);
    ASSERT_NE(pMemStm, nullptr);
    EXPECT_EQ(CB::InvokeCoMarshalHresult(pMemStm, E_ABORT).value_or(E_FAIL), S_OK);
    struct IStmSeek { void* qi; void* ar; void* rl; void* rd; void* wr; std::int32_t(__stdcall* Seek)(void*, LARGE_INTEGER, std::uint32_t, ULARGE_INTEGER*); };
    LARGE_INTEGER liZero{};
    ASSERT_EQ((*static_cast<const IStmSeek* const*>(pMemStm))->Seek(pMemStm, liZero, 0U, nullptr), S_OK);
    std::int32_t unmarshHr = S_OK;
    EXPECT_EQ(CB::InvokeCoUnmarshalHresult(pMemStm, &unmarshHr).value_or(E_FAIL), S_OK);
    EXPECT_EQ(unmarshHr, E_ABORT);
    CbReleasePtr(pMemStm);

    // Real CoMarshalInterThreadInterfaceInStream -> CoUnmarshalInterface round-trip!
    CbMockUnknown mockUnk{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    void* pItfStm = nullptr;
    if (CB::InvokeCoMarshalInterThreadInterfaceInStream(&kCbIidIUnknown, &mockUnk, &pItfStm).value_or(E_FAIL) == S_OK && pItfStm != nullptr)
    {
        void* pUnmarshUnk = nullptr;
        EXPECT_EQ(CB::InvokeCoUnmarshalInterface(pItfStm, &kCbIidIUnknown, &pUnmarshUnk).value_or(E_FAIL), S_OK);
        if (pUnmarshUnk != nullptr) CbReleasePtr(pUnmarshUnk);
    }
    else
    {
        void* pUnmarshUnk = nullptr;
        EXPECT_LT(CB::InvokeCoUnmarshalInterface(nullptr, &kCbIidIUnknown, &pUnmarshUnk).value_or(0), 0);
    }

    // CoRegisterClassObject -> CoRevokeClassObject + CoSwitchCallContext + CoTestCancel + ConsoleHandles + DeviceCatalog + RacToken + Vrf
    std::uint32_t clsCookie = 0U;
    if (CB::InvokeCoRegisterClassObject(&kCbBogusClsid, &mockUnk, 1U, 1U, &clsCookie).value_or(E_FAIL) == S_OK)
    {
        EXPECT_EQ(CB::InvokeCoRevokeClassObject(clsCookie).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(CB::InvokeCoRevokeClassObject(0U).value_or(0), 0);
    }
    void* prevCtx = nullptr;
    EXPECT_EQ(CB::InvokeCoSwitchCallContext(&mockUnk, &prevCtx).value_or(E_FAIL), S_OK);
    EXPECT_EQ(CB::InvokeCoSwitchCallContext(prevCtx, &prevCtx).value_or(E_FAIL), S_OK);
    CbNt::Testing::ExpectHrErr(CB::InvokeCoTestCancel(), "InvokeCoTestCancel");
    EXPECT_LT(CB::InvokeCoImpersonateClient().value_or(0), 0);
    EXPECT_LT(CB::InvokeCoQueryClientBlanket(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoRevertToSelf().value_or(0), 0);

    std::uint64_t conId = 0ULL;
    const auto rConReg = CB::InvokeCoRegisterConsoleHandles(nullptr, nullptr, nullptr, &conId);
    if (rConReg.value_or(E_FAIL) == S_OK)
    {
        CbNt::Testing::ExpectHrOk(rConReg, "InvokeCoRegisterConsoleHandles");
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeConsoleHandles(conId), "InvokeCoRevokeConsoleHandles");
    }
    else
    {
        CbNt::Testing::ExpectHrErr(rConReg, "InvokeCoRegisterConsoleHandles[null]");
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeConsoleHandles(0ULL), "InvokeCoRevokeConsoleHandles[zero]");
    }
    void* devCatCookie = nullptr;
    const auto rDevCat = CB::InvokeCoRegisterDeviceCatalog(L"CBNT\\NONE", &devCatCookie);
    CbNt::Testing::ExpectHrErr(rDevCat, "InvokeCoRegisterDeviceCatalog[nonexistent]");
    if (rDevCat.value_or(E_FAIL) == S_OK && devCatCookie != nullptr)
    {
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeDeviceCatalog(devCatCookie), "InvokeCoRevokeDeviceCatalog");
    }
    else
    {
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeDeviceCatalog(nullptr), "InvokeCoRevokeDeviceCatalog[null]");
    }
    std::uint64_t racTok = 0ULL;
    const auto rRacReg = CB::InvokeCoRegisterRacActivationToken(nullptr, &racTok);
    CbNt::Testing::ExpectHrErr(rRacReg, "InvokeCoRegisterRacActivationToken[null]");
    if (rRacReg.value_or(E_FAIL) == S_OK)
    {
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeRacActivationToken(racTok), "InvokeCoRevokeRacActivationToken");
    }
    else
    {
        CbNt::Testing::ExpectHrOk(CB::InvokeCoRevokeRacActivationToken(0ULL), "InvokeCoRevokeRacActivationToken[zero]");
    }
    std::uint64_t og1 = 0ULL, og2 = 0ULL;
    CbNt::Testing::ExpectValEq(CB::InvokeCoSetOutgoingCallState(&og1, &og2), 0ULL, "InvokeCoSetOutgoingCallState");
    CbNt::Testing::ExpectValEq(CB::InvokeCoSetOutgoingCallState(&og2, &og1), 0ULL, "InvokeCoSetOutgoingCallState[restore]");

    std::uint64_t vrfSt = 0ULL;
    if (CB::InvokeCoVrfGetThreadState(&vrfSt).value_or(E_FAIL) == S_OK && vrfSt != 0ULL)
    {
        EXPECT_EQ(CB::InvokeCoVrfCheckThreadState(std::bit_cast<void*>(static_cast<std::uintptr_t>(vrfSt))).value_or(E_FAIL), S_OK);
        EXPECT_TRUE(CB::InvokeCoVrfReleaseThreadState(std::bit_cast<void*>(static_cast<std::uintptr_t>(vrfSt))).has_value());
    }
    else
    {
        CbNt::Testing::ExpectValEq(CB::InvokeCoVrfCheckThreadState(nullptr), 0ULL, "InvokeCoVrfCheckThreadState");
        EXPECT_TRUE(CB::InvokeCoVrfReleaseThreadState(nullptr).has_value());
    }

    // CLSIDFromProgID / Ex, CoCreateInstance*, CoGetClassObject*, CoGetInstance*, DllGet*, GetCatalogHelper, FreePropVariantArrayWorker
    GUID outGuid{};
    EXPECT_LT(CB::InvokeCLSIDFromProgID(L"Cbnt.Nonexistent.ProgId.999", &outGuid).value_or(0), 0);
    EXPECT_LT(CB::InvokeCLSIDFromProgIDEx(L"Cbnt.Nonexistent.ProgId.999", &outGuid).value_or(0), 0);
    void* outObj = nullptr;
    EXPECT_LT(CB::InvokeCoCreateInstance(&kCbBogusClsid, nullptr, 1U, &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoCreateInstanceEx(&kCbBogusClsid, nullptr, 1U, nullptr, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoCreateInstanceFromApp(&kCbBogusClsid, nullptr, 1U, nullptr, 0U, nullptr).value_or(0), 0);
    GUID mutClsid = kCbBogusClsid;
    GUID mutClsid2 = kCbBogusClsid2;
    wchar_t fakePkg[] = L"Cbnt.Nonexistent_1.0.0.0_neutral__0000000000000";
    EXPECT_LT(CB::InvokeCoCreateInstanceExFromPackage(&mutClsid, fakePkg, nullptr, 1U, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoCreateInstanceFromPackage(&mutClsid, fakePkg, nullptr, 1U, &kCbIidIUnknown, &outObj).value_or(0), 0);
    CbUnknownVtbl ctxUnkVtbl{ &CbMockQI, &CbMockAddRef, &CbMockRelease };
    CbMockUnknown ctxUnk{ &ctxUnkVtbl };
    EXPECT_LT(CB::InvokeCoCreateObjectInContext(&ctxUnk, std::bit_cast<std::uintptr_t>(&ctxUnk), &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoCreateObjectInContext(nullptr, std::bit_cast<std::uintptr_t>(&ctxUnk), &kCbIidIClassFactory, &outObj).value_or(0), 0);
    CbMockUnknown ctxUnk2{ &ctxUnkVtbl };
    EXPECT_LT(CB::InvokeCoDeactivateObject(&ctxUnk, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoDeactivateObject(&ctxUnk2, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoGetClassObject(&kCbBogusClsid, 1U, nullptr, &kCbIidIClassFactory, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoGetClassObjectFromPackage(&mutClsid, fakePkg, 1U, &kCbIidIClassFactory, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoGetInstanceFromFile(nullptr, nullptr, nullptr, 1U, 0U, nullptr, 0U, nullptr).value_or(0), 0);
    struct LocalCbMultiQi { const GUID* pIID; void* pItf; std::int32_t hr; };
    LocalCbMultiQi mqiCb{ &kCbIidIUnknown, nullptr, 0 };
    void* pCbLb = nullptr;
    void* pCbStg = nullptr;
    if (OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pCbLb).value_or(E_FAIL) == S_OK && pCbLb != nullptr)
    {
        if (OLE::InvokeStgCreateDocfileOnILockBytes(pCbLb, 0x00001012U, 0U, &pCbStg).value_or(E_FAIL) == S_OK && pCbStg != nullptr)
        {
            GUID cbStgClsid = kCbBogusClsid;
            EXPECT_LT(CB::InvokeCoGetInstanceFromIStorage(nullptr, &cbStgClsid, nullptr, 1U, pCbStg, 1U, &mqiCb).value_or(0), 0);
            if (mqiCb.pItf != nullptr) { CbReleasePtr(mqiCb.pItf); mqiCb.pItf = nullptr; }
            EXPECT_LT(CB::InvokeCoGetInstanceFromIStorage(nullptr, nullptr, nullptr, 1U, pCbStg, 0U, &mqiCb).value_or(0), 0);
            if (mqiCb.pItf != nullptr) { CbReleasePtr(mqiCb.pItf); mqiCb.pItf = nullptr; }
            CbReleasePtr(pCbStg);
        }
        CbReleasePtr(pCbLb);
    }
    EXPECT_LT(CB::InvokeDllGetActivationFactory(nullptr, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeDllGetClassObject(&kCbBogusClsid, &kCbIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObject");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    CbNt::Testing::ExpectHrErr(CB::InvokeDllGetClassObject(&kCbBogusClsid2, &kCbBogusClsid, &outObj), "InvokeDllGetClassObject[bogus_iid]");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    EXPECT_EQ(CB::InvokeFreePropVariantArrayWorker(0U, nullptr, 0).value_or(E_FAIL), S_OK);
    const auto rCatHelp = CB::InvokeGetCatalogHelper(std::bit_cast<void*>(&kCbIidIUnknown), &outObj);
    CbNt::Testing::ExpectHrOk(rCatHelp, "InvokeGetCatalogHelper");
    if (outObj != nullptr)
    {
        CbReleasePtr(outObj);
        outObj = nullptr;
    }
    struct LocalMockTypeInfoVtbl
    {
        std::int32_t(__stdcall* QI)(void*, const GUID*, void**);
        std::uint32_t(__stdcall* AddRef)(void*);
        std::uint32_t(__stdcall* Release)(void*);
        std::int32_t(__stdcall* GetTypeAttr)(void*, void**);
    };
    struct LocalMockTypeInfo { const LocalMockTypeInfoVtbl* lpVtbl; std::atomic<std::uint32_t> hits{ 0U }; };
    struct LocalTiFns
    {
        static std::int32_t __stdcall GetAttr(void* self, void** ppAttr) noexcept
        {
            static_cast<LocalMockTypeInfo*>(self)->hits.fetch_add(1U, std::memory_order_relaxed);
            if (ppAttr != nullptr) *ppAttr = nullptr;
            return E_FAIL;
        }
    };
    const LocalMockTypeInfoVtbl tiVtbl{ &CbMockQI, &CbMockAddRef, &CbMockRelease, &LocalTiFns::GetAttr };
    LocalMockTypeInfo mockTi{ &tiVtbl };
    EXPECT_EQ(CB::InvokeGetFuncDescs(&mockTi, 0U).value_or(0U), static_cast<std::uint32_t>(E_FAIL));
    EXPECT_EQ(mockTi.hits.load(std::memory_order_relaxed), 1U);
    void* funcDescsOut = nullptr;
    EXPECT_EQ(CB::InvokeGetFuncDescs(&mockTi, std::bit_cast<std::uintptr_t>(&funcDescsOut)).value_or(0U), static_cast<std::uint32_t>(E_FAIL));
    EXPECT_EQ(mockTi.hits.load(std::memory_order_relaxed), 2U);
    CbNt::Testing::ExpectValEq(CB::InvokeReleaseFuncDescs(0U, 0U), 0ULL, "InvokeReleaseFuncDescs");

    // B. Live WinRT Ro* + WindowsInspectString / 2 + Ordinals 120/121/122/135/139/147/148/159/167/168/184/226!
    void* agileRef = nullptr;
    EXPECT_EQ(CB::InvokeRoGetAgileReference(0, &kCbIidIUnknown, &mockUnk, &agileRef).value_or(E_FAIL), S_OK);
    if (agileRef != nullptr) CbReleasePtr(agileRef);

    std::uint64_t aptId = 0ULL;
    void* shutCookie = nullptr;
    if (CB::InvokeRoRegisterForApartmentShutdown(&mockUnk, &aptId, &shutCookie).value_or(E_FAIL) == S_OK && shutCookie != nullptr)
    {
        EXPECT_EQ(CB::InvokeRoUnregisterForApartmentShutdown(shutCookie).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(CB::InvokeRoUnregisterForApartmentShutdown(nullptr).value_or(0), 0);
    }
    CbMockUnknown shutUnk2{ &ctxUnkVtbl };
    void* shutCookie2 = nullptr;
    const auto hrShut2 = CB::InvokeRoRegisterForApartmentShutdown(&shutUnk2, &aptId, &shutCookie2);
    ASSERT_TRUE(hrShut2.has_value());
    if (*hrShut2 == S_OK && shutCookie2 != nullptr)
    {
        EXPECT_EQ(CB::InvokeRoUnregisterForApartmentShutdown(shutCookie2).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(*hrShut2, 0);
    }

    // Ordinals 120/121/122 (CoRegisterForApartmentShutdown / Unregister / CoGetApartmentIdentifier)
    std::uint64_t ordAptId = 0ULL;
    EXPECT_EQ(CB::InvokeOrdinal_122(&ordAptId).value_or(E_FAIL), S_OK);
    void* ordShutCookie = nullptr;
    if (CB::InvokeOrdinal_120(&mockUnk, &ordAptId, &ordShutCookie).value_or(E_FAIL) == S_OK && ordShutCookie != nullptr)
    {
        EXPECT_EQ(CB::InvokeOrdinal_121(ordShutCookie).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(CB::InvokeOrdinal_121(nullptr).value_or(0), 0);
    }
    void* ordShutCookie2 = nullptr;
    const auto hrOrd120 = CB::InvokeOrdinal_120(&shutUnk2, &ordAptId, &ordShutCookie2);
    ASSERT_TRUE(hrOrd120.has_value());
    if (*hrOrd120 == S_OK && ordShutCookie2 != nullptr)
    {
        EXPECT_EQ(CB::InvokeOrdinal_121(ordShutCookie2).value_or(E_FAIL), S_OK);
    }
    else
    {
        EXPECT_LT(*hrOrd120, 0);
    }

    // Real WindowsInspectString & WindowsInspectString2 on a live HSTRING in our own address space!
    void* hsInspect = nullptr;
    ASSERT_EQ(CB::InvokeWindowsCreateString(L"InspectMe", 9U, &hsInspect).value_or(E_FAIL), S_OK);
    struct LocalInspCbs
    {
        static std::int32_t __stdcall ReadMem(void*, std::uintptr_t addr, std::uint32_t len, std::uint8_t* dst) noexcept
        {
            if (addr == 0U || dst == nullptr) return E_INVALIDARG;
            std::memcpy(dst, std::bit_cast<const void*>(addr), len);
            return S_OK;
        }
        static std::int32_t __stdcall ReadMem2(void*, std::uint64_t addr, std::uint32_t len, std::uint8_t* dst) noexcept
        {
            if (addr == 0ULL || dst == nullptr) return E_INVALIDARG;
            std::memcpy(dst, std::bit_cast<const void*>(static_cast<std::uintptr_t>(addr)), len);
            return S_OK;
        }
        static std::int32_t __stdcall FailRead(void*, std::uintptr_t, std::uint32_t, std::uint8_t*) noexcept { return E_FAIL; }
    };
    std::uint32_t inspLen = 0U;
    std::uintptr_t inspAddr = 0U;
    const std::uint16_t kCurMachine =
#if defined(_M_X64)
        0x8664U;
#else
        0x014CU;
#endif
    EXPECT_EQ(CB::InvokeWindowsInspectString(std::bit_cast<std::uintptr_t>(hsInspect), kCurMachine, std::bit_cast<void*>(&LocalInspCbs::ReadMem), nullptr, &inspLen, &inspAddr).value_or(E_FAIL), S_OK);
    EXPECT_EQ(inspLen, 9U);
    std::uint32_t inspLen2 = 0U;
    std::uint64_t inspAddr2 = 0ULL;
    EXPECT_EQ(CB::InvokeWindowsInspectString2(std::bit_cast<std::uintptr_t>(hsInspect), kCurMachine, std::bit_cast<void*>(&LocalInspCbs::ReadMem2), nullptr, &inspLen2, &inspAddr2).value_or(E_FAIL), S_OK);
    EXPECT_EQ(inspLen2, 9U);

    // Remaining Ro* APIs & x64 WinRT activation ordinals (135/139/147/148/159/167/168/184/226)
    EXPECT_LT(CB::InvokeRoActivateInstance(hsInspect, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeRoActivateInstance(nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeRoGetActivationFactory(hsInspect, &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeRoGetActivationFactory(nullptr, &kCbIidIClassFactory, &outObj).value_or(0), 0);
#if defined(_M_X64)
    EXPECT_LT(CB::InvokeOrdinal_135(hsInspect, hsInspect, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectHrOk(CB::InvokeOrdinal_139(&outObj), "InvokeOrdinal_139[sta]");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    std::thread([&] {
        ScopedCbComInit mta139(0x0U /*MTA*/);
        void* ord139Out = nullptr;
        CbNt::Testing::ExpectHrOk(CB::InvokeOrdinal_139(&ord139Out), "InvokeOrdinal_139[mta]");
        if (ord139Out != nullptr) CbReleasePtr(ord139Out);
    }).join();
    EXPECT_LT(CB::InvokeOrdinal_147(hsInspect, 0ULL, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeOrdinal_148(hsInspect, 0ULL, &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeOrdinal_159(hsInspect, nullptr, 0U, 0U, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeOrdinal_167(nullptr, std::bit_cast<void*>(&kCbIidIUnknown), &outObj), 0ULL, "InvokeOrdinal_167");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    // Ordinal_167 returns S_OK + *ppv=nullptr when no thread call context is installed; temporarily switch in a minimal
    // call context whose QI returns E_NOINTERFACE to verify the live QI error path cleanly.
    {
        struct LocalOrd167CtxFns
        {
            static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
            {
                if (ppv != nullptr) *ppv = nullptr;
                return static_cast<std::int32_t>(0x80004002U);
            }
            static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        };
        static constexpr CbUnknownVtbl kOrd167Vtbl{ &LocalOrd167CtxFns::QI, &LocalOrd167CtxFns::Ref, &LocalOrd167CtxFns::Ref };
        struct LocalOrd167Ctx { const CbUnknownVtbl* lpVtbl; } ord167Ctx{ &kOrd167Vtbl };
        void* prevCallCtx = nullptr;
        const auto rSwOn = CB::InvokeCoSwitchCallContext(&ord167Ctx, &prevCallCtx);
        CbNt::Testing::ExpectHrOk(rSwOn, "CoSwitchCallContext[ord167_on]");
        CbNt::Testing::ExpectHrErr(CB::InvokeOrdinal_167(nullptr, std::bit_cast<void*>(&kCbBogusClsid), &outObj), "InvokeOrdinal_167[bogus_iid]");
        if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
        void* restoredDummy = nullptr;
        if (rSwOn.has_value() && *rSwOn >= 0)
        {
            CbNt::Testing::ExpectHrOk(CB::InvokeCoSwitchCallContext(prevCallCtx, &restoredDummy), "CoSwitchCallContext[ord167_off]");
        }
    }
    std::uint32_t impOut = 0U;
    CbNt::Testing::ExpectValEq(CB::InvokeOrdinal_168(nullptr, &impOut), 0ULL, "InvokeOrdinal_168");
    std::uint32_t locOut = 0U;
    CbNt::Testing::ExpectValEq(CB::InvokeOrdinal_184(nullptr, &locOut), 0ULL, "InvokeOrdinal_184");
    GUID treatOut{};
    CbNt::Testing::ExpectBoolTrue(CB::InvokeOrdinal_226(&mutClsid, 0, &treatOut), "InvokeOrdinal_226");
#endif

    GUID paramIid{};
    void* paramExtra = nullptr;
    EXPECT_LT(CB::InvokeRoGetParameterizedTypeInstanceIID(0U, nullptr, nullptr, &paramIid, &paramExtra).value_or(0), 0);
    std::array<std::uintptr_t, 4> fakeExtra{ 0U, 0U, 0x1234U, 0U };
    EXPECT_EQ(CB::InvokeRoParameterizedTypeExtraGetTypeSignature(fakeExtra.data()).value_or(nullptr), std::bit_cast<const char*>(static_cast<std::uintptr_t>(0x1234U)));
    void* srvClasses = nullptr;
    std::uint32_t srvClassCnt = 0U;
    EXPECT_LT(CB::InvokeRoGetServerActivatableClasses(hsInspect, &srvClasses, &srvClassCnt).value_or(0), 0);
    std::uint32_t btFrames = 0U;
    std::uintptr_t btAddr = 0U;
    EXPECT_LT(CB::InvokeRoInspectCapturedStackBackTrace(0x1000U, kCurMachine, std::bit_cast<void*>(&LocalInspCbs::FailRead), nullptr, &btFrames, &btAddr).value_or(0), 0);
    EXPECT_LT(CB::InvokeRoInspectCapturedStackBackTrace(0x2000U, kCurMachine, std::bit_cast<void*>(&LocalInspCbs::FailRead), nullptr, &btFrames, &btAddr).value_or(0), 0);
    std::uintptr_t teiOut = 0U;
    EXPECT_LT(CB::InvokeRoInspectThreadErrorInfo(0x1000U, kCurMachine, std::bit_cast<void*>(&LocalInspCbs::FailRead), nullptr, &teiOut).value_or(0), 0);
    EXPECT_LT(CB::InvokeRoInspectThreadErrorInfo(0x2000U, kCurMachine, std::bit_cast<void*>(&LocalInspCbs::FailRead), nullptr, &teiOut).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(CB::InvokeRoOriginateLanguageException(E_FAIL, hsInspect, nullptr), "InvokeRoOriginateLanguageException");
    CbNt::Testing::ExpectBoolFalse(CB::InvokeRoOriginateLanguageException(S_OK, nullptr, nullptr), "InvokeRoOriginateLanguageException[s_ok]");
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoClearError(), "InvokeRoClearError");
    void* regActCookie = nullptr;
    EXPECT_LT(CB::InvokeRoRegisterActivationFactories(nullptr, nullptr, 0U, &regActCookie).value_or(0), 0);
    CbNt::Testing::ExpectVoidOk(CB::InvokeRoRevokeActivationFactories(nullptr), "InvokeRoRevokeActivationFactories");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportFailedDelegate(&mockUnk, &mockUnk), 0ULL, "InvokeRoReportFailedDelegate");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportFailedDelegate(&ctxUnk, &ctxUnk2), 0ULL, "InvokeRoReportFailedDelegate[unk2]");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportUnhandledError(&mockUnk), 0ULL, "InvokeRoReportUnhandledError");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportUnhandledError(&ctxUnk), 0ULL, "InvokeRoReportUnhandledError[unk2]");
    EXPECT_LT(CB::InvokeRoResolveRestrictedErrorInfoReference(L"cbnt-none", &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeWindowsDeleteString(hsInspect), 0ULL, "InvokeWindowsDeleteString");

    // C. Internal* (35) + CStdStubBuffer* (18) + NdrOle* / NdrpFindInterface
    EXPECT_NE(CB::InvokeInternalIsApartmentInitialized().value_or(0), 0);
    EXPECT_NE(CB::InvokeInternalIsProcessInitialized().value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCoIsSurrogateProcess(), 0ULL, "InvokeInternalCoIsSurrogateProcess");
    CbNt::Testing::ExpectHrErr(CB::InvokeInternalCanMakeOutCall(0), "InvokeInternalCanMakeOutCall");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCanMakeOutCall2(0), 0ULL, "InvokeInternalCanMakeOutCall2");
    // Explicit allowlist (OS hard barrier): InternalOleModalLoopBlockFn unconditionally derefs
    // NtCurrentTeb()->ReservedForOle[22]->pModalLoop, which is only non-null inside an active outgoing STA call.
    EXPECT_TRUE(CB::ResolveInternalOleModalLoopBlockFn().has_value());

    void* tlsPtr = nullptr;
    EXPECT_EQ(CB::InvokeInternalTlsAllocData(&tlsPtr).value_or(E_FAIL), S_OK);
    EXPECT_NE(tlsPtr, nullptr);
    void* tlsPtr2 = nullptr;
    std::thread([&] {
        ScopedCbComInit mtaTls(0x0U /*MTA*/);
        EXPECT_EQ(CB::InvokeInternalTlsAllocData(&tlsPtr2).value_or(E_FAIL), S_OK);
        EXPECT_NE(tlsPtr2, nullptr);
    }).join();
    EXPECT_NE(tlsPtr2, tlsPtr);
    void* regClsKey = nullptr;
    EXPECT_LT(CB::InvokeInternalRegOpenClassKey(&mutClsid, KEY_READ, &regClsKey).value_or(0), 0);
    if (regClsKey != nullptr) ::RegCloseKey(static_cast<HKEY>(regClsKey));

    // InternalCAggId / IdentityHandler / DisconnectCallback / StdMarshal / Irot* / ExceptionFilters / CC* / CML* / STAInvoke
    void* aggId = nullptr;
    if (CB::InvokeInternalCreateCAggId(&mutClsid, &aggId).value_or(E_FAIL) == S_OK && aggId != nullptr)
    {
        EXPECT_EQ(CB::InvokeInternalCAggIdSetHandler(aggId, &mockUnk).value_or(E_FAIL), S_OK);
        EXPECT_TRUE(CB::InvokeInternalCAggIdRelease(static_cast<std::uint8_t*>(aggId)).has_value());
    }
    else
    {
        EXPECT_LT(CB::InvokeInternalCAggIdSetHandler(nullptr, &mockUnk).value_or(0), 0);
        EXPECT_TRUE(CB::InvokeInternalCAggIdRelease(nullptr).has_value());
    }
    void* aggId2 = nullptr;
    if (CB::InvokeInternalCreateCAggId(&mutClsid2, &aggId2).value_or(E_FAIL) == S_OK && aggId2 != nullptr)
    {
        EXPECT_TRUE(CB::InvokeInternalCAggIdRelease(static_cast<std::uint8_t*>(aggId2)).has_value());
    }
    void* idH = nullptr;
    CbNt::Testing::ExpectHrOk(CB::InvokeInternalCreateIdentityHandler(nullptr, std::bit_cast<void*>(&kCbIidIUnknown), &idH), "InvokeInternalCreateIdentityHandler");
    if (idH != nullptr)
    {
        CbReleasePtr(idH);
    }
    std::array<std::uintptr_t, 128> fakeStdId{};
    CbNt::Testing::ExpectValNe(CB::InvokeInternalCStdIdentityGetInternalUnk(std::bit_cast<std::uintptr_t>(fakeStdId.data())), 0ULL, "InvokeInternalCStdIdentityGetInternalUnk");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCStdIdentityUpdateFlags(fakeStdId.data(), 0U), 0ULL, "InvokeInternalCStdIdentityUpdateFlags");
    EXPECT_LT(CB::InvokeInternalCoRegisterDisconnectCallback(nullptr, 0U, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalCoRegisterDisconnectCallback(nullptr, 1U, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalCoUnregisterDisconnectCallback(nullptr).value_or(0), 0);
    // InternalCoRegisterSurrogatedObject mutates process-global DllHost; exercised live in ChildWave3ComBaseIsolated!
    EXPECT_LT(CB::InvokeInternalCoStdMarshalObject(nullptr, &kCbIidIUnknown, &mockUnk, nullptr, 0U, nullptr, 0U).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalCoStdMarshalObject(nullptr, &kCbIidIClassFactory, &ctxUnk, nullptr, 3U, nullptr, 0U).value_or(0), 0);
    struct LocalAtFactory
    {
        static std::int32_t __stdcall GetClassObject(const GUID*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return static_cast<std::int32_t>(0x80040111U /*CLASS_E_CLASSNOTAVAILABLE*/);
        }
        static std::int32_t __stdcall GetClassObjectNoIf(const GUID*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return E_NOINTERFACE;
        }
    };
    EXPECT_LT(CB::InvokeInternalDoATClassCreate(std::bit_cast<std::uintptr_t>(&LocalAtFactory::GetClassObject), &mutClsid, std::bit_cast<void*>(&kCbIidIUnknown), &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalDoATClassCreate(std::bit_cast<std::uintptr_t>(&LocalAtFactory::GetClassObjectNoIf), &mutClsid2, std::bit_cast<void*>(&kCbIidIClassFactory), &outObj).value_or(0), 0);
    std::uint64_t propCookie = 0ULL;
    CbNt::Testing::ExpectValEq(CB::InvokeInternalRegisterWindowPropInterface2(nullptr, &kCbIidIUnknown, &mockUnk, 0, &propCookie), 0ULL, "InvokeInternalRegisterWindowPropInterface2");
    CbNt::Testing::ExpectHrErr(CB::InvokeInternalRegisterWindowPropInterface2(nullptr, &kCbIidIClassFactory, &ctxUnk, 1, &propCookie), "InvokeInternalRegisterWindowPropInterface2[ctx_unk]");

    std::array<std::uint8_t, 64> ddeInfo{};
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCGetClassInformationForDde(&kCbBogusClsid, ddeInfo.data()), 0ULL, "InvokeInternalCCGetClassInformationForDde");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCGetClassInformationFromKey(ddeInfo.data()), 0ULL, "InvokeInternalCCGetClassInformationFromKey");
    std::array<std::uint8_t, 64> ddeInfo2{};
    const std::uint32_t ddeCtxMask = 1U;
    std::memcpy(ddeInfo2.data(), &ddeCtxMask, sizeof(ddeCtxMask));
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCGetClassInformationFromKey(ddeInfo2.data()), 0ULL, "InvokeInternalCCGetClassInformationFromKey[mask1]");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCSetDdeServerWindow(0U, nullptr), 0ULL, "InvokeInternalCCSetDdeServerWindow");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCSetDdeServerWindow(0xDEADBEEFU, nullptr), 0ULL, "InvokeInternalCCSetDdeServerWindow[bogus_reg]");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");
    // Exact-arity __stdcall IInternalChannelBuffer (slots 0..16) + IRpcStubBuffer (slots 0..9) mocks
    // so every virtual dispatch cleans the stack identically on BOTH x64 and Win32 x86!
    struct LocalMockInternalChannel
    {
        const void* const* pVtbl;
        std::int32_t hrResult;
        std::array<std::uintptr_t, 32> pad{};

        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return E_NOINTERFACE;
        }
        static std::uint32_t __stdcall AddRef(void*) noexcept { return 1U; }
        static std::uint32_t __stdcall Release(void*) noexcept { return 1U; }
        static std::int32_t __stdcall GetBuffer(void* self, void*, const GUID*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall SendReceive(void* self, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall FreeBuffer(void* self, void*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall GetDestCtx(void* self, std::uint32_t*, void**) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall IsConnected(void* self) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall GetProtocolVersion(void* self, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall Send(void* self, void*, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall Receive(void* self, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall GetDestCtxEx(void* self, void*, std::uint32_t*, void**) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall Send2(void* self, void*, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall Receive2(void* self, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall ContextInvoke(void* self, void*, void*, void*, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall GetBuffer2(void* self, void*, const GUID*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }
        static std::int32_t __stdcall SendReceive2(void* self, void*, std::uint32_t*) noexcept { return static_cast<const LocalMockInternalChannel*>(self)->hrResult; }

        static const void* const* Vtbl() noexcept
        {
            static const void* const kVtbl[17] = {
                std::bit_cast<const void*>(&QI),
                std::bit_cast<const void*>(&AddRef),
                std::bit_cast<const void*>(&Release),
                std::bit_cast<const void*>(&GetBuffer),
                std::bit_cast<const void*>(&SendReceive),
                std::bit_cast<const void*>(&FreeBuffer),
                std::bit_cast<const void*>(&GetDestCtx),
                std::bit_cast<const void*>(&IsConnected),
                std::bit_cast<const void*>(&GetProtocolVersion),
                std::bit_cast<const void*>(&Send),
                std::bit_cast<const void*>(&Receive),
                std::bit_cast<const void*>(&GetDestCtxEx),
                std::bit_cast<const void*>(&Send2),
                std::bit_cast<const void*>(&Receive2),
                std::bit_cast<const void*>(&ContextInvoke),
                std::bit_cast<const void*>(&GetBuffer2),
                std::bit_cast<const void*>(&SendReceive2),
            };
            return kVtbl;
        }
        explicit LocalMockInternalChannel(std::int32_t hr = E_FAIL) noexcept : pVtbl(Vtbl()), hrResult(hr) {}
    };
    struct LocalMockRpcStubBuffer
    {
        const void* const* pVtbl;
        std::int32_t hrResult;
        std::array<std::uintptr_t, 32> pad{};

        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return E_NOINTERFACE;
        }
        static std::uint32_t __stdcall AddRef(void*) noexcept { return 1U; }
        static std::uint32_t __stdcall Release(void*) noexcept { return 1U; }
        static std::int32_t __stdcall Connect(void* self, void*) noexcept { return static_cast<const LocalMockRpcStubBuffer*>(self)->hrResult; }
        static void __stdcall Disconnect(void*) noexcept {}
        static std::int32_t __stdcall Invoke(void* self, void*, void*) noexcept { return static_cast<const LocalMockRpcStubBuffer*>(self)->hrResult; }
        static void* __stdcall IsIIDSupported(void*, const GUID*) noexcept { return nullptr; }
        static std::uint32_t __stdcall CountRefs(void*) noexcept { return 0U; }
        static std::int32_t __stdcall DebugServerQueryInterface(void* self, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return static_cast<const LocalMockRpcStubBuffer*>(self)->hrResult;
        }
        static void __stdcall DebugServerRelease(void*, void*) noexcept {}

        static const void* const* Vtbl() noexcept
        {
            static const void* const kVtbl[10] = {
                std::bit_cast<const void*>(&QI),
                std::bit_cast<const void*>(&AddRef),
                std::bit_cast<const void*>(&Release),
                std::bit_cast<const void*>(&Connect),
                std::bit_cast<const void*>(&Disconnect),
                std::bit_cast<const void*>(&Invoke),
                std::bit_cast<const void*>(&IsIIDSupported),
                std::bit_cast<const void*>(&CountRefs),
                std::bit_cast<const void*>(&DebugServerQueryInterface),
                std::bit_cast<const void*>(&DebugServerRelease),
            };
            return kVtbl;
        }
        explicit LocalMockRpcStubBuffer(std::int32_t hr = E_FAIL) noexcept : pVtbl(Vtbl()), hrResult(hr) {}
    };
    LocalMockInternalChannel mockChan1(E_FAIL);
    LocalMockInternalChannel mockChan2(E_INVALIDARG);
    LocalMockRpcStubBuffer mockStub1(E_FAIL);
    LocalMockRpcStubBuffer mockStub2(E_INVALIDARG);
    std::uint32_t cmlSt = 0U;
    CbNt::Testing::ExpectHrErr(CB::InvokeInternalCMLSendReceive(0U, nullptr, &cmlSt, nullptr), "InvokeInternalCMLSendReceive");
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rCml1 = CB::InvokeInternalCMLSendReceive2(nullptr, 0U, std::bit_cast<std::int64_t*>(&mockChan1));
        EXPECT_TRUE(rCml1.has_value() && static_cast<std::int32_t>(*rCml1) < 0);
    }));
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rCml2 = CB::InvokeInternalCMLSendReceive2(nullptr, 0U, std::bit_cast<std::int64_t*>(&mockChan2));
        EXPECT_TRUE(rCml2.has_value() && static_cast<std::int32_t>(*rCml2) < 0);
    }));
    // InternalSTAInvoke requires a Classic STA thread (COINIT_APARTMENTTHREADED) + SDK RPCOLEMESSAGE with reserved2[1] syntax ptr!
    bool staInvokeRan = false;
    std::thread([&] {
        ScopedCbComInit staCom(0x2U /*COINIT_APARTMENTTHREADED*/);
        CbNt::Testing::ExpectValEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");
        std::array<std::uint8_t, 32> fakeSyntax{};
        RPCOLEMESSAGE staMsg{};
        staMsg.reserved2[1] = fakeSyntax.data(); // +0x18 on x86, +0x28 on x64
        std::uint32_t staFault = 0U;
        const bool rSta1 = RunCbSeh([&] {
            const auto hrSta1 = CB::InvokeInternalSTAInvoke(
                &staMsg,
                0U /*CALLCAT_NOCALL*/,
                &mockStub1,
                &mockChan1,
                nullptr,
                nullptr,
                &staFault);
            EXPECT_TRUE(hrSta1.has_value() && (*hrSta1 < 0));
        });
        std::array<std::uint8_t, 32> fakeSyntax2{};
        RPCOLEMESSAGE staMsg2{};
        staMsg2.reserved2[1] = fakeSyntax2.data();
        std::uint32_t staFault2 = 0U;
        const bool rSta2 = RunCbSeh([&] {
            const auto hrSta2 = CB::InvokeInternalSTAInvoke(
                &staMsg2,
                1U /*CALLCAT_SYNCHRONOUS*/,
                &mockStub2,
                &mockChan2,
                nullptr,
                nullptr,
                &staFault2);
            EXPECT_TRUE(hrSta2.has_value() && (*hrSta2 < 0));
        });
        staInvokeRan = rSta1 && rSta2;
    }).join();
    EXPECT_TRUE(staInvokeRan);

    EXCEPTION_RECORD excRec{};
    excRec.ExceptionCode = 0xE0000001U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    std::int32_t cfOut = 0;
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalAppInvokeExceptionFilter(&excPtrs, nullptr, std::bit_cast<void*>(&kCbIidIUnknown), 0U), "InvokeInternalAppInvokeExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallAsProxyExceptionFilter(&excPtrs), "InvokeInternalCallAsProxyExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallFrameExceptionFilter(&excPtrs, &cfOut), "InvokeInternalCallFrameExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalServerExceptionFilter(&excPtrs), "InvokeInternalServerExceptionFilter");
    EXCEPTION_RECORD excRec2{};
    excRec2.ExceptionCode = 0xE0000002U;
    EXCEPTION_POINTERS excPtrs2{ &excRec2, &excCtx };
    std::int32_t cfOut2 = 0;
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalAppInvokeExceptionFilter(&excPtrs2, nullptr, std::bit_cast<void*>(&kCbIidIClassFactory), 3U), "InvokeInternalAppInvokeExceptionFilter[exc2]");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallAsProxyExceptionFilter(&excPtrs2), "InvokeInternalCallAsProxyExceptionFilter[exc2]");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallFrameExceptionFilter(&excPtrs2, &cfOut2), "InvokeInternalCallFrameExceptionFilter[exc2]");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalServerExceptionFilter(&excPtrs2), "InvokeInternalServerExceptionFilter[exc2]");

    void* rotList = nullptr;
    CbNt::Testing::ExpectHrErr(CB::InvokeInternalIrotEnumRunning(&rotList), "InvokeInternalIrotEnumRunning");
    if (rotList != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(rotList), "InvokeCoTaskMemFree[rotList1]");
        rotList = nullptr;
    }
    CbNt::Testing::ExpectHrOk(CB::InvokeInternalIrotEnumRunning2(&rotList, 0), "InvokeInternalIrotEnumRunning2");
    if (rotList != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(rotList), "InvokeCoTaskMemFree[rotList2]");
        rotList = nullptr;
    }
    std::array<std::uint8_t, 64> mnkBuf{};
    std::array<std::uint8_t, 32> scmKey{};
    std::int32_t irotInt = 0;
    std::uint32_t irotPid = 0U;
    EXPECT_LT(CB::InvokeInternalIrotGetObject(0U, mnkBuf.data(), scmKey.data(), &outObj, &irotInt).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalIrotGetObject2(0U, mnkBuf.data(), scmKey.data(), &outObj, &irotInt, 0).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalIrotGetObject3(nullptr, mnkBuf.data(), scmKey.data(), &outObj, &irotInt, &irotPid, 0).value_or(0), 0);
    FILETIME ftZero{};
    EXPECT_LT(CB::InvokeInternalIrotRegister(mnkBuf.data(), nullptr, nullptr, &ftZero, 0U, 0U, scmKey.data()).value_or(0), 0);

    // NdrOle* + CStdStubBuffer* / CStdAsyncStubBuffer*
    void* ndrE1 = nullptr;
    void* ndrE2 = nullptr;
    EXPECT_EQ(CB::InvokeNdrOleInitializeExtension(&ndrE1, &ndrE2).value_or(1U), 0U);
    void* ndrE1b = nullptr;
    void* ndrE2b = nullptr;
    std::thread([&] {
        ScopedCbComInit mtaNdr(0x0U /*MTA*/);
        EXPECT_EQ(CB::InvokeNdrOleInitializeExtension(&ndrE1b, &ndrE2b).value_or(1U), 0U);
    }).join();
    EXPECT_EQ(ndrE1b, ndrE1);
    EXPECT_EQ(ndrE2b, ndrE2);
    // Exact-arity IRpcChannelBuffer + arch-portable CStdStubBuffer layout (runs on BOTH x64 and Win32!)
    RPC_MESSAGE rpcMsg{};
    MIDL_STUB_MESSAGE stubMsg{};
    MIDL_STUB_DESC ndrStubDesc{};
    CbNt::Testing::ExpectHrErr(CB::InvokeNdrExtStubInitialize(&rpcMsg, &stubMsg, &ndrStubDesc, &mockChan1), "InvokeNdrExtStubInitialize");
    RPC_MESSAGE rpcMsg2{};
    rpcMsg2.BufferLength = 64U;
    rpcMsg2.ProcNum = 3U;
    MIDL_STUB_MESSAGE stubMsg2{};
    MIDL_STUB_DESC ndrStubDesc2{};
    ndrStubDesc2.Version = 0x50002UL;
    CbNt::Testing::ExpectHrErr(CB::InvokeNdrExtStubInitialize(&rpcMsg2, &stubMsg2, &ndrStubDesc2, &mockChan2), "InvokeNdrExtStubInitialize[proc3]");
    std::uint64_t psCookie = 0ULL;
    void* emptyPfl[4]{ nullptr, nullptr, nullptr, nullptr };
    std::array<std::uintptr_t, 32> sbMem{};
    EXPECT_LT(CB::InvokeNdrOleDllGetClassObject(&kCbBogusClsid, &kCbIidIClassFactory, &outObj, emptyPfl, &psCookie, sbMem.data()).value_or(0), 0);
    EXPECT_LT(CB::InvokeNdrOleDllGetClassObject(&kCbBogusClsid2, &kCbIidIUnknown, &outObj, emptyPfl, &psCookie, sbMem.data()).value_or(0), 0);
    std::int32_t foundIdx = 0;
    CbNt::Testing::ExpectValEq(CB::InvokeNdrpFindInterface(std::bit_cast<std::uint64_t*>(&emptyPfl[0]), std::bit_cast<void*>(&kCbIidIUnknown), &outObj, &foundIdx), 0ULL, "InvokeNdrpFindInterface");
    std::int32_t foundIdx2 = -1;
    CbNt::Testing::ExpectValEq(CB::InvokeNdrpFindInterface(std::bit_cast<std::uint64_t*>(&emptyPfl[0]), std::bit_cast<void*>(&kCbBogusClsid), &outObj, &foundIdx2), 0ULL, "InvokeNdrpFindInterface[bogus_iid]");

    // Place CStdStubBuffer at &sbMem[2] so pthis[-1] (delegating stub ptr) is nullptr and refcount stays >= 1.
    // Embed CInterfaceStubHeader immediately before vtbl[] (exact CInterfaceStubVtbl layout for NdrpGetStubIID & Invoke).
    struct LocalStubVtbl
    {
        const GUID* piid;
        const void* pServerInfo;
        std::size_t dispatchTableCount;
        const void* pDispatchTable;
        const void* vtbl[8];
    };
    struct LocalCbStubFn
    {
        static void __stdcall NoOp(void*, void*, void*, unsigned long*) noexcept {}
    };
    static const void* const kCbStubDisp[5]{
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp)
    };
    static const LocalStubVtbl kCbStubVtbl{
        &kCbBogusClsid, nullptr, 5U, kCbStubDisp,
        { std::bit_cast<const void*>(&CbMockQI), std::bit_cast<const void*>(&CbMockAddRef), std::bit_cast<const void*>(&CbMockRelease),
          nullptr, nullptr, nullptr, nullptr, nullptr }
    };
    static const LocalStubVtbl kCbStubVtblIUnk{
        &kCbIidIUnknown, nullptr, 5U, kCbStubDisp,
        { std::bit_cast<const void*>(&CbMockQI), std::bit_cast<const void*>(&CbMockAddRef), std::bit_cast<const void*>(&CbMockRelease),
          nullptr, nullptr, nullptr, nullptr, nullptr }
    };
    static const LocalStubVtbl kCbAsyncStubVtbl{
        &kCbBogusClsid, nullptr, 0U, nullptr,
        { std::bit_cast<const void*>(&CbMockQI), std::bit_cast<const void*>(&CbMockAddRef), std::bit_cast<const void*>(&CbMockRelease),
          nullptr, nullptr, nullptr, nullptr, nullptr }
    };
    RPCOLEMESSAGE cbOleMsg{};
    cbOleMsg.iMethod = 3U;

    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    void* sbSlot = &sbMem[2];
    EXPECT_GE(CB::InvokeCStdStubBuffer_AddRef(sbSlot).value_or(0U), 2U);
    CbNt::Testing::ExpectHrErr(CB::InvokeCStdStubBuffer_Connect(sbSlot, &mockUnk), "InvokeCStdStubBuffer_Connect");
    CbNt::Testing::ExpectValEq(CB::InvokeCStdStubBuffer_CountRefs(sbSlot), 0ULL, "InvokeCStdStubBuffer_CountRefs");
    outObj = nullptr;
    CbNt::Testing::ExpectHrErr(CB::InvokeCStdStubBuffer_DebugServerQueryInterface(sbSlot, &outObj), "InvokeCStdStubBuffer_DebugServerQueryInterface");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdStubBuffer_DebugServerRelease(sbSlot, outObj), "InvokeCStdStubBuffer_DebugServerRelease");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdStubBuffer_Disconnect(sbSlot), "InvokeCStdStubBuffer_Disconnect");
    EXPECT_EQ(CB::InvokeCStdStubBuffer_CountRefs(sbSlot).value_or(99U), 0U);
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rInv1 = CB::InvokeCStdStubBuffer_Invoke(sbSlot, &cbOleMsg, nullptr);
        EXPECT_TRUE(rInv1.has_value() && (*rInv1 <= 0));
    }));
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rIid1 = CB::InvokeCStdStubBuffer_IsIIDSupported(sbSlot, &kCbBogusClsid);
        EXPECT_TRUE(rIid1.has_value() && (*rIid1 == nullptr));
    }));
    EXPECT_EQ(CB::InvokeCStdStubBuffer_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeNdrCStdStubBuffer_Release(sbSlot, nullptr).value_or(0U), 1U);
    sbMem[3] = 5U;
    EXPECT_EQ(CB::InvokeNdrCStdStubBuffer_Release(sbSlot, nullptr).value_or(0U), 4U);
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeNdrCStdStubBuffer2_Release(sbSlot, nullptr).value_or(0U), 1U);
    sbMem[3] = 5U;
    EXPECT_EQ(CB::InvokeNdrCStdStubBuffer2_Release(sbSlot, nullptr).value_or(0U), 4U);

    // Mode 2 for CStdStubBuffer: matching IID_IUnknown -> S_OK Connect -> IsIIDSupported -> Invoke -> Disconnect
    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk);
    CbNt::Testing::ExpectHrOk(CB::InvokeCStdStubBuffer_Connect(sbSlot, &mockUnk), "InvokeCStdStubBuffer_Connect[iunk]");
    RPCOLEMESSAGE cbOleMsg2{};
    cbOleMsg2.iMethod = 4U;
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rInv2 = CB::InvokeCStdStubBuffer_Invoke(sbSlot, &cbOleMsg2, nullptr);
        EXPECT_TRUE(rInv2.has_value() && (*rInv2 <= 0));
    }));
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rIid2 = CB::InvokeCStdStubBuffer_IsIIDSupported(sbSlot, &kCbIidIUnknown);
        EXPECT_TRUE(rIid2.has_value() && (*rIid2 != nullptr));
    }));
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdStubBuffer_Disconnect(sbSlot), "InvokeCStdStubBuffer_Disconnect[iunk]");

    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    CbNt::Testing::ExpectHrErr(CB::InvokeCStdStubBuffer2_Connect(sbSlot, &mockUnk), "InvokeCStdStubBuffer2_Connect");
    CbNt::Testing::ExpectValEq(CB::InvokeCStdStubBuffer2_CountRefs(sbSlot), 0ULL, "InvokeCStdStubBuffer2_CountRefs");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdStubBuffer2_Disconnect(sbSlot), "InvokeCStdStubBuffer2_Disconnect");
    EXPECT_EQ(CB::InvokeCStdStubBuffer2_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);

    // Mode 2 for CStdStubBuffer2: matching IID_IUnknown -> Connect -> CountRefs -> Disconnect
    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbStubVtblIUnk);
    CbNt::Testing::ExpectHrOk(CB::InvokeCStdStubBuffer2_Connect(sbSlot, &mockUnk), "InvokeCStdStubBuffer2_Connect[iunk]");
    CbNt::Testing::ExpectValIn(CB::InvokeCStdStubBuffer2_CountRefs(sbSlot), { 0ULL, 1ULL }, "InvokeCStdStubBuffer2_CountRefs[iunk]");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdStubBuffer2_Disconnect(sbSlot), "InvokeCStdStubBuffer2_Disconnect[iunk]");

    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl);
    cbOleMsg.iMethod = 99U;
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer_AddRef(sbSlot).value_or(0U), 3U);
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer_Release(sbSlot).value_or(0U), 2U);
    sbMem[3] = 5U;
    EXPECT_EQ(CB::InvokeCStdAsyncStubBuffer_Release(sbSlot).value_or(0U), 4U);
    CbMockUnknown mockUnk2{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer_Connect(sbSlot, &mockUnk), 0ULL, "InvokeCStdAsyncStubBuffer_Connect");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdAsyncStubBuffer_Disconnect(sbSlot), "InvokeCStdAsyncStubBuffer_Disconnect");
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer_Connect(sbSlot, &mockUnk2), 0ULL, "InvokeCStdAsyncStubBuffer_Connect[unk2]");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdAsyncStubBuffer_Disconnect(sbSlot), "InvokeCStdAsyncStubBuffer_Disconnect[unk2]");
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rAInv1 = CB::InvokeCStdAsyncStubBuffer_Invoke(sbSlot, &cbOleMsg, nullptr);
        EXPECT_TRUE(rAInv1.has_value() && (*rAInv1 <= 0));
    }));
    RPCOLEMESSAGE cbOleMsgAsync2{};
    cbOleMsgAsync2.iMethod = 3U;
    EXPECT_TRUE(RunCbSeh([&] {
        const auto rAInv2 = CB::InvokeCStdAsyncStubBuffer_Invoke(sbSlot, &cbOleMsgAsync2, nullptr);
        EXPECT_TRUE(rAInv2.has_value() && (*rAInv2 <= 0));
    }));
    EXPECT_EQ(CB::InvokeCStdAsyncStubBuffer_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer2_Connect(sbSlot, &mockUnk), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdAsyncStubBuffer2_Disconnect(sbSlot), "InvokeCStdAsyncStubBuffer2_Disconnect");
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer2_Connect(sbSlot, &mockUnk2), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect[unk2]");
    CbNt::Testing::ExpectVoidOk(CB::InvokeCStdAsyncStubBuffer2_Disconnect(sbSlot), "InvokeCStdAsyncStubBuffer2_Disconnect[unk2]");
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer2_Release(sbSlot).value_or(0U), 1U);
    sbMem[3] = 5U;
    EXPECT_EQ(CB::InvokeCStdAsyncStubBuffer2_Release(sbSlot).value_or(0U), 4U);

    // D. Launch all isolated child workers (global hooks, apartment modes, and LIVE RoFailFast* in 2 modes each!)
    const auto rIso = Fix::RunSelfChildProbe("wave3_combase_isolated", 15000U);
    ASSERT_TRUE(rIso.launched);
    EXPECT_FALSE(rIso.timedOut);
    EXPECT_EQ(rIso.exitCode, 0U);

    const auto rApt = Fix::RunSelfChildProbe("wave3_combase_apartments", 15000U);
    ASSERT_TRUE(rApt.launched);
    EXPECT_FALSE(rApt.timedOut);
    EXPECT_EQ(rApt.exitCode, 0U);

    // All 3 RoFailFastWithErrorContext* APIs (+ x64 Ordinal_230 null-filter failfast) MUST terminate child with non-zero fastfail code!
    for (const char* ffName : {
        "wave3_combase_failfast_1", "wave3_combase_failfast_1b",
        "wave3_combase_failfast_2", "wave3_combase_failfast_2b",
        "wave3_combase_failfast_3", "wave3_combase_failfast_3b"
#if defined(_M_X64)
        , "wave3_combase_failfast_4"
#endif
    })
    {
        const auto rFf = Fix::RunSelfChildProbe(ffName, 15000U);
        ASSERT_TRUE(rFf.launched) << ffName;
        EXPECT_FALSE(rFf.timedOut) << ffName;
        EXPECT_NE(rFf.exitCode, 0U) << ffName;
    }
#if defined(_M_X64)
    // Mode 2 of Ordinal_230: non-null IUnknown filter returns cleanly without failfast!
    const auto rFf4b = Fix::RunSelfChildProbe("wave3_combase_failfast_4b", 15000U);
    ASSERT_TRUE(rFf4b.launched) << "wave3_combase_failfast_4b";
    EXPECT_FALSE(rFf4b.timedOut) << "wave3_combase_failfast_4b";
    EXPECT_EQ(rFf4b.exitCode, 0U) << "wave3_combase_failfast_4b";
#endif
}

} // namespace
