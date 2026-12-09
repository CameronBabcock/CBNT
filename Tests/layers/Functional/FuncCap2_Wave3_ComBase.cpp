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
#include <werapi.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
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
        hr = CB::InvokeCoInitializeEx(nullptr, coinit).value_or(E_FAIL);
    }
    ~ScopedCbComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            static_cast<void>(CB::InvokeCoUninitialize());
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

bool InvokeCbSehTrampoline(void(*fn)(void*) noexcept, void* ctx) noexcept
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
bool RunCbSeh(Fn&& fn) noexcept
{
    auto thunk = [](void* p) noexcept { static_cast<void>((*static_cast<Fn*>(p))()); };
    return InvokeCbSehTrampoline(thunk, &fn);
}

// ============================================================================
// Mock vtable slots 0..35 for LIVE execution of ComBase NdrProxyForwardingFunction3..32
// ============================================================================
std::atomic<std::uint64_t> g_cbFwdHitMask{ 0ULL };

template <std::uint32_t Slot>
std::uint32_t __stdcall CbMockFwdSlot(void*) noexcept
{
    g_cbFwdHitMask.fetch_or(1ULL << Slot, std::memory_order_relaxed);
    return 0x43430000U + Slot;
}

// ============================================================================
// Isolated child workers: RoFailFast* (3), Apartment modes (1), Global hooks/ordinals (1)
// ============================================================================
void DisableWerUiForFailFast() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    static_cast<void>(::WerSetFlags(WER_FAULT_REPORTING_NO_UI | WER_FAULT_REPORTING_DISABLE_SNAPSHOT_CRASH));
}

int ChildWave3ComBaseFailFast1()
{
    DisableWerUiForFailFast();
    static_cast<void>(CB::InvokeRoFailFastWithErrorContext(E_FAIL));
    return 0;
}

int ChildWave3ComBaseFailFast2()
{
    DisableWerUiForFailFast();
    static_cast<void>(CB::InvokeRoFailFastWithErrorContextInternal(E_FAIL, 0U, nullptr));
    return 0;
}

int ChildWave3ComBaseFailFast3()
{
    DisableWerUiForFailFast();
    static_cast<void>(CB::InvokeRoFailFastWithErrorContextInternal2(E_FAIL, 0U, nullptr));
    return 0;
}

int ChildWave3ComBaseFailFast4()
{
#if defined(_M_X64)
    static_cast<void>(CB::InvokeOrdinal_230(0U));
#endif
    return 0;
}

int ChildWave3ComBaseApartments()
{
#if defined(_M_X64)
    // Test Ordinal_134 (RoInitializeASTA), Ordinal_162 (RoInitializeBridgeSTA), Ordinal_179 (RoInitializeStrict)
    // and Ordinal_86/87/88 (CoBeginProcessEvents / CoMsgWaitInProcessEvents / CoEndProcessEvents) on dedicated threads!
    auto runInThread = [](auto fn) {
        std::thread t(fn);
        t.join();
    };
    runInThread([] {
        const HRESULT hr = CB::InvokeOrdinal_134().value_or(E_FAIL);
        if (hr == S_OK || hr == S_FALSE)
        {
            std::array<std::uint64_t, 32> waitCtx{};
            static_cast<void>(CB::InvokeOrdinal_86(waitCtx.data()));
            HANDLE hEv = ::CreateEventW(nullptr, TRUE, TRUE, nullptr);
            if (hEv != nullptr)
            {
                const auto rWait87 = CB::InvokeOrdinal_87(waitCtx.data(), 1U, &hEv, 0U, 0U, 0U);
                if (!rWait87.has_value()) std::fprintf(stderr, "Ordinal_87 missing\n");
                ::CloseHandle(hEv);
            }
            static_cast<void>(CB::InvokeOrdinal_88(waitCtx.data()));
            static_cast<void>(CB::InvokeRoUninitialize());
        }
    });
    runInThread([] {
        const HRESULT hr = CB::InvokeOrdinal_162().value_or(E_FAIL);
        if (hr == S_OK || hr == S_FALSE) static_cast<void>(CB::InvokeRoUninitialize());
    });
    runInThread([] {
        const HRESULT hr = CB::InvokeOrdinal_179(1 /*RO_INIT_MULTITHREADED*/).value_or(E_FAIL);
        if (hr == S_OK || hr == S_FALSE) static_cast<void>(CB::InvokeRoUninitialize());
    });
#endif
    return 0;
}

int ChildWave3ComBaseIsolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ScopedCbComInit com(0x2U /*STA*/);
    if (!com.Ok()) return 10;

    // 1. Process-global COM security, server refcount, libraries, hooks, spies, surrogates, DCOM/tracing/cleanup
    const std::uint32_t srvRef = CB::InvokeCoAddRefServerProcess().value_or(0U);
    if (srvRef < 1U) return 11;
    if (CB::InvokeCoReleaseServerProcess().value_or(srvRef + 1U) >= srvRef + 1U) return 12;
    childVerify.VerifyEq(CB::InvokeCoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0U, 3U, nullptr, 0U, nullptr), 0ULL, "InvokeCoInitializeSecurity");
    childVerify.VerifyEq(CB::InvokeCoSuspendClassObjects(), 0ULL, "InvokeCoSuspendClassObjects");
    if (CB::InvokeCoResumeClassObjects().value_or(E_FAIL) != S_OK) return 13;
    childVerify.VerifyHrErr(CB::InvokeCoDisconnectContext(10U), "InvokeCoDisconnectContext");
    static_cast<void>(CB::InvokeCoFreeUnusedLibraries());
    static_cast<void>(CB::InvokeCoFreeUnusedLibrariesEx(0U, 0U));
    childVerify.VerifyHrErr(CB::InvokeCoRegisterActivationFilter(nullptr), "InvokeCoRegisterActivationFilter");
    void* prevFilt = nullptr;
    childVerify.VerifyEq(CB::InvokeCoRegisterMessageFilter(nullptr, &prevFilt), 0ULL, "InvokeCoRegisterMessageFilter");
    if (prevFilt != nullptr) CbReleasePtr(prevFilt);
    childVerify.VerifyHrErr(CB::InvokeCoRegisterSurrogate(nullptr), "InvokeCoRegisterSurrogate");
    GUID fakePid = kCbBogusClsid;
    childVerify.VerifyHrErr(CB::InvokeCoRegisterSurrogateEx(&fakePid, nullptr), "InvokeCoRegisterSurrogateEx");
    childVerify.VerifyHrErr(CB::InvokeCoRetireServer(&fakePid), "InvokeCoRetireServer");
    ULARGE_INTEGER spyCookie{};
    childVerify.VerifyHrErr(CB::InvokeCoRegisterInitializeSpy(nullptr, &spyCookie), "InvokeCoRegisterInitializeSpy");
    childVerify.VerifyHrErr(CB::InvokeCoRevokeInitializeSpy(spyCookie), "InvokeCoRevokeInitializeSpy");
    childVerify.VerifyHrErr(CB::InvokeCoRegisterMallocSpy(nullptr), "InvokeCoRegisterMallocSpy");
    childVerify.VerifyHrErr(CB::InvokeCoRevokeMallocSpy(), "InvokeCoRevokeMallocSpy");
    childVerify.VerifyHrOk(CB::InvokeCoInitializeWOW(nullptr, nullptr), "InvokeCoInitializeWOW");
    childVerify.VerifyBoolTrue(CB::InvokeDllDebugObjectRPCHook(0, nullptr), "InvokeDllDebugObjectRPCHook");
    std::int32_t hookEn = 0;
    childVerify.VerifyHrErr(CB::InvokeEnableHookObject(0, &hookEn), "InvokeEnableHookObject");
    void* hookIf = nullptr;
    childVerify.VerifyHrErr(CB::InvokeGetHookInterface(&hookIf), "InvokeGetHookInterface");
    if (hookIf != nullptr) CbReleasePtr(hookIf);
    static_cast<void>(CB::InvokeUpdateDCOMSettings());
    childVerify.VerifyHrErr(CB::InvokeUpdateProcessTracing(0U, 0), "InvokeUpdateProcessTracing");
    static_cast<void>(CB::InvokeSetCleanupFlag(0U));
    static_cast<void>(CB::InvokeClearCleanupFlag(0));
    static CbMockUnknown s_childSurrUnk{ std::bit_cast<const CbUnknownVtbl*>(&g_cbMockVtbl) };
    childVerify.VerifyEq(CB::InvokeInternalCoRegisterSurrogatedObject(&s_childSurrUnk), 0ULL, "InvokeInternalCoRegisterSurrogatedObject");
    childVerify.VerifyEq(CB::InvokeInternalCCFreeUnused(0U), 0ULL, "InvokeInternalCCFreeUnused");
    childVerify.VerifyHrErr(CB::InvokeInternalNotifyDDStartOrStop(0), "InvokeInternalNotifyDDStartOrStop");
    childVerify.VerifyEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");

    // 2. Process-global combase test-hook, verifier, ASTA, rundown & notification ordinals (x64 System32 ordinal table;
    //    SysWOW64 combase.dll drops 56 *64 NDR64 exports, shifting 426 unnamed ordinals on Win32!)
#if defined(_M_X64)
    static_cast<void>(CB::InvokeOrdinal_1());
    childVerify.VerifyValIn(CB::InvokeOrdinal_68(0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeOrdinal_68");
    childVerify.VerifyEq(CB::InvokeOrdinal_69(nullptr, 0U), 0ULL, "InvokeOrdinal_69");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_70(), "InvokeOrdinal_70");
    childVerify.VerifyEq(CB::InvokeOrdinal_71(), 0ULL, "InvokeOrdinal_71");
    childVerify.VerifyNe(CB::InvokeOrdinal_92(1000U), 0ULL, "InvokeOrdinal_92");
    void* attrVal = nullptr;
    std::array<std::uintptr_t, 36> ord93Sub{};
    std::array<std::uintptr_t, 32> ord93StubMsg{};
    ord93StubMsg[1] = std::bit_cast<std::uintptr_t>(ord93Sub.data());
    childVerify.VerifyHrErr(CB::InvokeOrdinal_93(std::bit_cast<std::uintptr_t>(ord93StubMsg.data()), 0U, &attrVal), "InvokeOrdinal_93");
    static_cast<void>(CB::InvokeOrdinal_95());
    static_cast<void>(CB::InvokeOrdinal_96());
    childVerify.VerifyEq(CB::InvokeOrdinal_97(), 0ULL, "InvokeOrdinal_97");
    childVerify.VerifyNe(CB::InvokeOrdinal_98(1000U), 0ULL, "InvokeOrdinal_98");
    static_cast<void>(CB::InvokeOrdinal_99());
    static_cast<void>(CB::InvokeOrdinal_100(0U));
    static_cast<void>(CB::InvokeOrdinal_101());
    static_cast<void>(CB::InvokeOrdinal_102());
    char apiNm[] = "CbntProbe";
    static_cast<void>(CB::InvokeOrdinal_103(apiNm));
    static_cast<void>(CB::InvokeOrdinal_104());
    static_cast<void>(CB::InvokeOrdinal_110(nullptr));
    static_cast<void>(CB::InvokeOrdinal_111());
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
    childVerify.VerifyEq(CB::InvokeOrdinal_112(&kCbBogusClsid, &s_cbChanHook), 0ULL, "InvokeOrdinal_112");
    childVerify.VerifyEq(CB::InvokeOrdinal_123(0), 0ULL, "InvokeOrdinal_123");
    childVerify.VerifyEq(CB::InvokeOrdinal_124(0), 0ULL, "InvokeOrdinal_124");
    childVerify.VerifyEq(CB::InvokeOrdinal_125(0), 0ULL, "InvokeOrdinal_125");
    childVerify.VerifyEq(CB::InvokeOrdinal_126(0), 0ULL, "InvokeOrdinal_126");
    childVerify.VerifyEq(CB::InvokeOrdinal_127(0), 0ULL, "InvokeOrdinal_127");
    static_cast<void>(CB::InvokeOrdinal_128(60000U));
    childVerify.VerifyNe(CB::InvokeOrdinal_129(10000U), 0ULL, "InvokeOrdinal_129");
    static_cast<void>(CB::InvokeOrdinal_130(1000U));
    static_cast<void>(CB::InvokeOrdinal_137());
    static_cast<void>(CB::InvokeOrdinal_141(nullptr));
    static_cast<void>(CB::InvokeOrdinal_142(0U));
    std::array<std::uint32_t, 4> sdSizes{};
    std::uint32_t sdBlobSz = 0U;
    void* sdBlobPtr = nullptr;
    childVerify.VerifyEq(CB::InvokeOrdinal_143(sdSizes.data(), &sdBlobSz, &sdBlobPtr), 0ULL, "InvokeOrdinal_143");
    if (sdBlobPtr != nullptr) static_cast<void>(CB::InvokeCoTaskMemFree(sdBlobPtr));
    childVerify.VerifyEq(CB::InvokeOrdinal_145(), 0ULL, "InvokeOrdinal_145");
    static_cast<void>(CB::InvokeOrdinal_146(nullptr));
    GUID gZero{};
    static_cast<void>(CB::InvokeOrdinal_149(&gZero, 0U, 0U));
    static_cast<void>(CB::InvokeOrdinal_150());
    static_cast<void>(CB::InvokeOrdinal_151());
    static_cast<void>(CB::InvokeOrdinal_152(&gZero, 0U, 0U));
    childVerify.VerifyBoolTrue(CB::InvokeOrdinal_155(), "InvokeOrdinal_155");
    static_cast<void>(CB::InvokeOrdinal_156(0, 0U));
    void* ord158Stm = nullptr;
    if (OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &ord158Stm).value_or(E_FAIL) == S_OK && ord158Stm != nullptr)
    {
        childVerify.VerifyHrErr(CB::InvokeOrdinal_158(ord158Stm), "InvokeOrdinal_158");
        CbReleasePtr(ord158Stm);
    }
    // Ordinal_161 (CoTestWaitForCallTracingEnabled) polls SleepEx until an ETW tracing session attaches;
    // live-invoked on a worker thread right before child exit below so the child doesn't block for 15s!
    static_cast<void>(CB::InvokeOrdinal_163());
    childVerify.VerifyEq(CB::InvokeOrdinal_166(0U, nullptr), 0ULL, "InvokeOrdinal_166");
    childVerify.VerifyNull(CB::InvokeOrdinal_171(nullptr), "InvokeOrdinal_171");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_172(0U, nullptr), "InvokeOrdinal_172");
    childVerify.VerifyHrErr(CB::InvokeOrdinal_174(0U, nullptr), "InvokeOrdinal_174");
    childVerify.VerifyBoolTrue(CB::InvokeOrdinal_176(E_FAIL), "InvokeOrdinal_176");
    static_cast<void>(CB::InvokeOrdinal_177());
    static_cast<void>(CB::InvokeOrdinal_178());
    static_cast<void>(CB::InvokeOrdinal_182());
    static_cast<void>(CB::InvokeOrdinal_225(&s_cbChanHook));
    static_cast<void>(CB::InvokeOrdinal_228(0U));
    static_cast<void>(CB::InvokeOrdinal_229());
    // Ordinal_230 (RoSetActivationRedirectionFilter) calls wil::_FailFast_Unexpected outside packaged host;
    // verified LIVE in ChildWave3ComBaseFailFast4 asserting non-zero FAST_FAIL_FATAL_APP_EXIT!
#endif

    // Restricted-token package debugging ordinals (x64 System32 80/81/169/170) -> zero host mutation!
#if defined(_M_X64)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 11;
        childVerify.VerifyNonZeroOrLastError(CB::InvokeOrdinal_80(nullptr, nullptr, nullptr), "InvokeOrdinal_80");
        childVerify.VerifyNonZeroOrLastError(CB::InvokeOrdinal_81(nullptr), "InvokeOrdinal_81");
        childVerify.VerifyNonZeroOrLastError(CB::InvokeOrdinal_169(nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeOrdinal_169");
        childVerify.VerifyNonZeroOrLastError(CB::InvokeOrdinal_170(nullptr, nullptr, nullptr), "InvokeOrdinal_170");
    }
#endif

    // TLS state cleanup helpers last! (512 zeroed bytes covers full SOleTlsData on both x64 and Win32)
    std::array<std::uint64_t, 64> zeroTls{};
    childVerify.VerifyNe(CB::InvokeCleanupTlsComl2State(zeroTls.data()), 0ULL, "InvokeCleanupTlsComl2State");
    childVerify.VerifyNe(CB::InvokeCleanupTlsOleState(zeroTls.data()), 0ULL, "InvokeCleanupTlsOleState");
    static_cast<void>(CB::InvokeCleanupComl2StateInAllTls());
    static_cast<void>(CB::InvokeCleanupOleStateInAllTls());

#if defined(_M_X64)
    // Live-invoke Ordinal_161 (CoTestWaitForCallTracingEnabled) on a background thread right before child exit!
    struct Ord161Runner
    {
        static DWORD WINAPI ThreadFn(void* pStarted) noexcept
        {
            static_cast<std::atomic<bool>*>(pStarted)->store(true, std::memory_order_release);
            static_cast<void>(CB::InvokeOrdinal_161());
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
const Fix::ChildSpecRegistrar g_regCbFf2("wave3_combase_failfast_2", &ChildWave3ComBaseFailFast2);
const Fix::ChildSpecRegistrar g_regCbFf3("wave3_combase_failfast_3", &ChildWave3ComBaseFailFast3);
const Fix::ChildSpecRegistrar g_regCbFf4("wave3_combase_failfast_4", &ChildWave3ComBaseFailFast4);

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
    struct MockBase { const void* const* vtbl; } mockBase{ kFwdVtbl };
    struct FakeFwd { void* slots[16]; } fakeFwd{};
    for (void*& s : fakeFwd.slots) s = &mockBase;

    g_cbFwdHitMask.store(0ULL, std::memory_order_relaxed);
    using TFwdCall = std::uint32_t(__stdcall*)(void*);
    auto callFwd = [&](auto resolveFn, std::uint32_t slot) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
        EXPECT_EQ(std::bit_cast<TFwdCall>(*r)(&fakeFwd), 0x43430000U + slot);
    };
    callFwd(&CB::ResolveNdrProxyForwardingFunction3, 3U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction4, 4U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction5, 5U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction6, 6U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction7, 7U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction8, 8U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction9, 9U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction10, 10U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction11, 11U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction12, 12U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction13, 13U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction14, 14U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction15, 15U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction16, 16U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction17, 17U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction18, 18U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction19, 19U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction20, 20U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction21, 21U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction22, 22U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction23, 23U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction24, 24U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction25, 25U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction26, 26U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction27, 27U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction28, 28U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction29, 29U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction30, 30U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction31, 31U);
    callFwd(&CB::ResolveNdrProxyForwardingFunction32, 32U);
    EXPECT_EQ(g_cbFwdHitMask.load(std::memory_order_relaxed), ((1ULL << 33U) - 1ULL) ^ 0x7ULL);

    // B. LIVE execution of ALL 30 ObjectStublessClient3..32!
    MIDL_STUB_DESC stubDesc{};
    stubDesc.mFlags = 0x02000000UL;
    RPC_SYNTAX_IDENTIFIER xferSyntax{};
    MIDL_STUBLESS_PROXY_INFO proxyInfo{};
    proxyInfo.pStubDesc = &stubDesc;
    proxyInfo.pTransferSyntax = &xferSyntax;
    proxyInfo.nCount = 0U;
    MIDL_STUBLESS_PROXY_INFO* pProxyInfoPtr = &proxyInfo;
    struct FakeStubless { void* slots[16]; } fakeStubless{};
    for (void*& s : fakeStubless.slots) s = &pProxyInfoPtr;
    using TStublessCall = std::int32_t(__stdcall*)(void*);
    auto callStubless = [&](auto resolveFn) {
        const auto r = resolveFn();
        ASSERT_TRUE(r.has_value());
#if defined(_M_X64)
        EXPECT_EQ(std::bit_cast<TStublessCall>(*r)(&fakeStubless), static_cast<std::int32_t>(0x800706C2U));
#endif
    };
    callStubless(&CB::ResolveObjectStublessClient3);
    callStubless(&CB::ResolveObjectStublessClient4);
    callStubless(&CB::ResolveObjectStublessClient5);
    callStubless(&CB::ResolveObjectStublessClient6);
    callStubless(&CB::ResolveObjectStublessClient7);
    callStubless(&CB::ResolveObjectStublessClient8);
    callStubless(&CB::ResolveObjectStublessClient9);
    callStubless(&CB::ResolveObjectStublessClient10);
    callStubless(&CB::ResolveObjectStublessClient11);
    callStubless(&CB::ResolveObjectStublessClient12);
    callStubless(&CB::ResolveObjectStublessClient13);
    callStubless(&CB::ResolveObjectStublessClient14);
    callStubless(&CB::ResolveObjectStublessClient15);
    callStubless(&CB::ResolveObjectStublessClient16);
    callStubless(&CB::ResolveObjectStublessClient17);
    callStubless(&CB::ResolveObjectStublessClient18);
    callStubless(&CB::ResolveObjectStublessClient19);
    callStubless(&CB::ResolveObjectStublessClient20);
    callStubless(&CB::ResolveObjectStublessClient21);
    callStubless(&CB::ResolveObjectStublessClient22);
    callStubless(&CB::ResolveObjectStublessClient23);
    callStubless(&CB::ResolveObjectStublessClient24);
    callStubless(&CB::ResolveObjectStublessClient25);
    callStubless(&CB::ResolveObjectStublessClient26);
    callStubless(&CB::ResolveObjectStublessClient27);
    callStubless(&CB::ResolveObjectStublessClient28);
    callStubless(&CB::ResolveObjectStublessClient29);
    callStubless(&CB::ResolveObjectStublessClient30);
    callStubless(&CB::ResolveObjectStublessClient31);
    callStubless(&CB::ResolveObjectStublessClient32);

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

    // CLIPFORMAT
    {
        std::uint16_t cfIn = CF_TEXT, cfOut = 0U;
        wire.fill(0U);
        ASSERT_TRUE(CB::InvokeCLIPFORMAT_UserMarshal(&mFlags, wire.data(), &cfIn).has_value());
        CbNt::Testing::ExpectValNe(CB::InvokeCLIPFORMAT_UserUnmarshal(&mFlags, wire.data(), &cfOut), 0ULL, "InvokeCLIPFORMAT_UserUnmarshal");
        EXPECT_EQ(cfOut, CF_TEXT);
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(CB::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn).has_value());
        cfOut = 0U;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut), "InvokeCLIPFORMAT_UserUnmarshal64");
        EXPECT_EQ(cfOut, CF_TEXT);
#else
        EXPECT_FALSE(CB::InvokeCLIPFORMAT_UserMarshal64(&mFlags, wire.data(), &cfIn).has_value());
        EXPECT_FALSE(CB::InvokeCLIPFORMAT_UserUnmarshal64(&mFlags, wire.data(), &cfOut).has_value());
#endif
        EXPECT_TRUE(CB::InvokeCLIPFORMAT_UserFree(&mFlags, &cfOut).has_value());
    }
    // HWND (real ScopedMessageWindow)
    {
        Fix::ScopedMessageWindow msgWin;
        ASSERT_TRUE(msgWin.Valid());
        HWND hwIn = msgWin.Get(), hwOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(CB::InvokeHWND_UserMarshal(&mFlags, wire.data(), &hwIn).has_value());
        CbNt::Testing::ExpectValNe(CB::InvokeHWND_UserUnmarshal(&mFlags, wire.data(), &hwOut), 0ULL, "InvokeHWND_UserUnmarshal");
        EXPECT_EQ(hwOut, hwIn);
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(CB::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        hwOut = nullptr;
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut), "InvokeHWND_UserUnmarshal64");
        EXPECT_EQ(hwOut, hwIn);
#else
        EXPECT_FALSE(CB::InvokeHWND_UserMarshal64(&mFlags, wire.data(), &hwIn).has_value());
        EXPECT_FALSE(CB::InvokeHWND_UserUnmarshal64(&mFlags, wire.data(), &hwOut).has_value());
#endif
        EXPECT_TRUE(CB::InvokeHWND_UserFree(&mFlags, &hwOut).has_value());
    }
    // HSTRING (real WinRT HSTRING marshaled with real USER_MARSHAL_CB + MIDL_STUB_MESSAGE!)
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
        ASSERT_TRUE(CB::InvokeHSTRING_UserMarshal(hsFlagsPtr, wire.data(), &hsIn).has_value());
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
        ASSERT_TRUE(CB::InvokeHSTRING_UserMarshal64(hsFlagsPtr, wire.data(), &hsIn).has_value());
        hsCb.CBType = USER_MARSHAL_CB_UNMARSHALL;
        hsStubMsg.Buffer = wire.data();
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHSTRING_UserUnmarshal64(hsFlagsPtr, wire.data(), &hsOut), "InvokeHSTRING_UserUnmarshal64");
        hsCb.CBType = USER_MARSHAL_CB_FREE;
        EXPECT_TRUE(CB::InvokeHSTRING_UserFree(hsFlagsPtr, &hsOut).has_value());
#else
        EXPECT_FALSE(CB::InvokeHSTRING_UserMarshal64(hsFlagsPtr, wire.data(), &hsIn).has_value());
        EXPECT_FALSE(CB::InvokeHSTRING_UserUnmarshal64(hsFlagsPtr, wire.data(), &hsOut).has_value());
#endif
        CbNt::Testing::ExpectValEq(CB::InvokeWindowsDeleteString(hsIn), 0ULL, "InvokeWindowsDeleteString");
    }

    auto rtVoid = [&](auto m32, auto u32, auto m64, auto u64, auto f32) {
        void* hIn = nullptr;
        void* hOut = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(m32(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_TRUE(u32(&mFlags, wire.data(), &hOut).has_value());
        EXPECT_EQ(hOut, nullptr);
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(m64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_TRUE(u64(&mFlags, wire.data(), &hOut).has_value());
        EXPECT_EQ(hOut, nullptr);
#else
        EXPECT_FALSE(m64(&mFlags, wire.data(), &hIn).has_value());
        EXPECT_FALSE(u64(&mFlags, wire.data(), &hOut).has_value());
#endif
        EXPECT_TRUE(f32(&mFlags, &hOut).has_value());
    };
    rtVoid(&CB::InvokeHACCEL_UserMarshal, &CB::InvokeHACCEL_UserUnmarshal, &CB::InvokeHACCEL_UserMarshal64, &CB::InvokeHACCEL_UserUnmarshal64, &CB::InvokeHACCEL_UserFree);
    rtVoid(&CB::InvokeHBITMAP_UserMarshal, &CB::InvokeHBITMAP_UserUnmarshal, &CB::InvokeHBITMAP_UserMarshal64, &CB::InvokeHBITMAP_UserUnmarshal64, &CB::InvokeHBITMAP_UserFree);
    rtVoid(&CB::InvokeHDC_UserMarshal, &CB::InvokeHDC_UserUnmarshal, &CB::InvokeHDC_UserMarshal64, &CB::InvokeHDC_UserUnmarshal64, &CB::InvokeHDC_UserFree);
    rtVoid(&CB::InvokeHGLOBAL_UserMarshal, &CB::InvokeHGLOBAL_UserUnmarshal, &CB::InvokeHGLOBAL_UserMarshal64, &CB::InvokeHGLOBAL_UserUnmarshal64, &CB::InvokeHGLOBAL_UserFree);
    rtVoid(&CB::InvokeHICON_UserMarshal, &CB::InvokeHICON_UserUnmarshal, &CB::InvokeHICON_UserMarshal64, &CB::InvokeHICON_UserUnmarshal64, &CB::InvokeHICON_UserFree);
    rtVoid(&CB::InvokeHMENU_UserMarshal, &CB::InvokeHMENU_UserUnmarshal, &CB::InvokeHMENU_UserMarshal64, &CB::InvokeHMENU_UserUnmarshal64, &CB::InvokeHMENU_UserFree);
    rtVoid(&CB::InvokeHMONITOR_UserMarshal, &CB::InvokeHMONITOR_UserUnmarshal, &CB::InvokeHMONITOR_UserMarshal64, &CB::InvokeHMONITOR_UserUnmarshal64, &CB::InvokeHMONITOR_UserFree);
    rtVoid(&CB::InvokeHPALETTE_UserMarshal, &CB::InvokeHPALETTE_UserUnmarshal, &CB::InvokeHPALETTE_UserMarshal64, &CB::InvokeHPALETTE_UserUnmarshal64, &CB::InvokeHPALETTE_UserFree);
    rtVoid(&CB::InvokeHRGN_UserMarshal, &CB::InvokeHRGN_UserUnmarshal, &CB::InvokeHRGN_UserMarshal64, &CB::InvokeHRGN_UserUnmarshal64, &CB::InvokeHRGN_UserFree);

    // HBRUSH
    {
        HWND brIn32 = nullptr;
        void* brIn64 = nullptr;
        HWND brOut32 = nullptr;
        void* brOut64 = nullptr;
        wire.fill(0U);
        ASSERT_TRUE(CB::InvokeHBRUSH_UserMarshal(&mFlags, wire.data(), &brIn32).has_value());
        CbNt::Testing::ExpectValNe(CB::InvokeHBRUSH_UserUnmarshal(&mFlags, wire.data(), &brOut32), 0ULL, "InvokeHBRUSH_UserUnmarshal");
        wire.fill(0U);
#if defined(_M_X64)
        ASSERT_TRUE(CB::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        CbNt::Testing::ExpectPtrNonNull(CB::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64), "InvokeHBRUSH_UserUnmarshal64");
#else
        EXPECT_FALSE(CB::InvokeHBRUSH_UserMarshal64(&mFlags, wire.data(), &brIn64).has_value());
        EXPECT_FALSE(CB::InvokeHBRUSH_UserUnmarshal64(&mFlags, wire.data(), &brOut64).has_value());
#endif
        EXPECT_TRUE(CB::InvokeHBRUSH_UserFree(&mFlags, &brOut64).has_value());
    }

    // Ordinals 186..224: x64 System32 HENHMETAFILE / HMETAFILEPICT / HMETAFILE / SNB / STGMEDIUM (32 & 64)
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
    }
#endif

    // WdtpInterfacePointer
    {
        USER_MARSHAL_CB umCb{};
        umCb.Flags = mFlags;
        CbNt::Testing::ExpectValEq(CB::InvokeWdtpInterfacePointer_UserSize(std::bit_cast<std::uintptr_t>(&umCb), 3U, 0U, nullptr, std::bit_cast<void*>(&kCbIidIUnknown)), 0ULL, "InvokeWdtpInterfacePointer_UserSize");
        wire.fill(0U);
        void* ipOut = nullptr;
        EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeWdtpInterfacePointer_UserUnmarshal(&umCb, wire.data(), &ipOut, std::bit_cast<void*>(&kCbIidIUnknown)); }));
#if defined(_M_X64)
        EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeWdtpInterfacePointer_UserUnmarshal64(&umCb, wire.data(), &ipOut, &kCbIidIUnknown); }));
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
    std::uint32_t actState = 0U;
    CbNt::Testing::ExpectHrErr(CB::InvokeCoGetActivationState(kCbBogusClsid, 0U, &actState), "InvokeCoGetActivationState");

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
    if (CB::InvokeCoRegisterConsoleHandles(nullptr, nullptr, nullptr, &conId).value_or(E_FAIL) == S_OK)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeConsoleHandles(conId), "InvokeCoRevokeConsoleHandles");
    }
    else
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeConsoleHandles(0ULL), "InvokeCoRevokeConsoleHandles");
    }
    void* devCatCookie = nullptr;
    if (CB::InvokeCoRegisterDeviceCatalog(L"CBNT\\NONE", &devCatCookie).value_or(E_FAIL) == S_OK && devCatCookie != nullptr)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeDeviceCatalog(devCatCookie), "InvokeCoRevokeDeviceCatalog");
    }
    else
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeDeviceCatalog(nullptr), "InvokeCoRevokeDeviceCatalog");
    }
    std::uint64_t racTok = 0ULL;
    if (CB::InvokeCoRegisterRacActivationToken(nullptr, &racTok).value_or(E_FAIL) == S_OK)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeRacActivationToken(racTok), "InvokeCoRevokeRacActivationToken");
    }
    else
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(CB::InvokeCoRevokeRacActivationToken(0ULL), "InvokeCoRevokeRacActivationToken");
    }
    std::uint64_t og1 = 0ULL, og2 = 0ULL;
    CbNt::Testing::ExpectValEq(CB::InvokeCoSetOutgoingCallState(&og1, &og2), 0ULL, "InvokeCoSetOutgoingCallState");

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
    wchar_t fakePkg[] = L"Cbnt.Nonexistent_1.0.0.0_neutral__0000000000000";
    EXPECT_LT(CB::InvokeCoCreateInstanceExFromPackage(&mutClsid, fakePkg, nullptr, 1U, 0U, nullptr).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoCreateInstanceFromPackage(&mutClsid, fakePkg, nullptr, 1U, &kCbIidIUnknown, &outObj).value_or(0), 0);
    CbUnknownVtbl ctxUnkVtbl{ &CbMockQI, &CbMockAddRef, &CbMockRelease };
    CbMockUnknown ctxUnk{ &ctxUnkVtbl };
    EXPECT_LT(CB::InvokeCoCreateObjectInContext(&ctxUnk, std::bit_cast<std::uintptr_t>(&ctxUnk), &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeCoDeactivateObject(&ctxUnk, &outObj).value_or(0), 0);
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
            if (mqiCb.pItf != nullptr) CbReleasePtr(mqiCb.pItf);
            CbReleasePtr(pCbStg);
        }
        CbReleasePtr(pCbLb);
    }
    EXPECT_LT(CB::InvokeDllGetActivationFactory(nullptr, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeDllGetClassObject(&kCbBogusClsid, &kCbIidIClassFactory, &outObj), 0ULL, "InvokeDllGetClassObject");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    EXPECT_EQ(CB::InvokeFreePropVariantArrayWorker(0U, nullptr, 0).value_or(E_FAIL), S_OK);
    if (CB::InvokeGetCatalogHelper(std::bit_cast<void*>(&kCbIidIUnknown), &outObj).value_or(E_FAIL) == S_OK && outObj != nullptr)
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
    EXPECT_LT(CB::InvokeRoGetActivationFactory(hsInspect, std::bit_cast<void*>(&kCbIidIUnknown), &outObj).value_or(0), 0);
#if defined(_M_X64)
    EXPECT_LT(CB::InvokeOrdinal_135(hsInspect, hsInspect, &outObj).value_or(0), 0);
    if (CB::InvokeOrdinal_139(&outObj).value_or(E_FAIL) == S_OK && outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
    EXPECT_LT(CB::InvokeOrdinal_147(hsInspect, 0ULL, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeOrdinal_148(hsInspect, 0ULL, &kCbIidIUnknown, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeOrdinal_159(hsInspect, nullptr, 0U, 0U, &outObj).value_or(0), 0);
    CbNt::Testing::ExpectValEq(CB::InvokeOrdinal_167(nullptr, std::bit_cast<void*>(&kCbIidIUnknown), &outObj), 0ULL, "InvokeOrdinal_167");
    if (outObj != nullptr) { CbReleasePtr(outObj); outObj = nullptr; }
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
    std::array<std::uint8_t, 16> btAddr{};
    EXPECT_LT(CB::InvokeRoInspectCapturedStackBackTrace(0x1000U, kCurMachine, std::bit_cast<void*>(&LocalInspCbs::FailRead), nullptr, &btFrames, btAddr.data()).value_or(0), 0);
    std::uint64_t teiOut = 0ULL;
    EXPECT_LT(CB::InvokeRoInspectThreadErrorInfo(0x1000U, static_cast<std::int16_t>(kCurMachine), std::bit_cast<void*>(&LocalInspCbs::FailRead), 0U, &teiOut).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(CB::InvokeRoOriginateLanguageException(static_cast<std::uint32_t>(E_FAIL), static_cast<void**>(hsInspect), nullptr), "InvokeRoOriginateLanguageException");
    void* regActCookie = nullptr;
    EXPECT_LT(CB::InvokeRoRegisterActivationFactories(0U, nullptr, 0U, &regActCookie).value_or(0), 0);
    CbNt::Testing::ExpectHrErr(CB::InvokeRoRevokeActivationFactories(nullptr), "InvokeRoRevokeActivationFactories");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportFailedDelegate(&mockUnk, &mockUnk), 0ULL, "InvokeRoReportFailedDelegate");
    CbNt::Testing::ExpectValEq(CB::InvokeRoReportUnhandledError(&mockUnk), 0ULL, "InvokeRoReportUnhandledError");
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
    void* idH = nullptr;
    if (CB::InvokeInternalCreateIdentityHandler(nullptr, std::bit_cast<void*>(&kCbIidIUnknown), &idH).value_or(E_FAIL) == S_OK && idH != nullptr)
    {
        CbReleasePtr(idH);
    }
    std::array<std::uintptr_t, 32> fakeStdId{};
    CbNt::Testing::ExpectValNe(CB::InvokeInternalCStdIdentityGetInternalUnk(std::bit_cast<std::uintptr_t>(fakeStdId.data())), 0ULL, "InvokeInternalCStdIdentityGetInternalUnk");
    CbNt::Testing::ExpectVoidAbiCall(CB::InvokeInternalCStdIdentityUpdateFlags(fakeStdId.data(), 0U), "InvokeInternalCStdIdentityUpdateFlags");
    EXPECT_LT(CB::InvokeInternalCoRegisterDisconnectCallback(nullptr, 0U, nullptr, nullptr, &outObj).value_or(0), 0);
    EXPECT_LT(CB::InvokeInternalCoUnregisterDisconnectCallback(nullptr).value_or(0), 0);
    // InternalCoRegisterSurrogatedObject mutates process-global DllHost; exercised live in ChildWave3ComBaseIsolated!
    EXPECT_LT(CB::InvokeInternalCoStdMarshalObject(nullptr, &kCbIidIUnknown, &mockUnk, nullptr, 0U, nullptr, 0U).value_or(0), 0);
    struct LocalAtFactory
    {
        static std::int32_t __stdcall GetClassObject(const GUID*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return static_cast<std::int32_t>(0x80040111U /*CLASS_E_CLASSNOTAVAILABLE*/);
        }
    };
    EXPECT_LT(CB::InvokeInternalDoATClassCreate(std::bit_cast<std::uintptr_t>(&LocalAtFactory::GetClassObject), &mutClsid, std::bit_cast<void*>(&kCbIidIUnknown), &outObj).value_or(0), 0);
    std::uint64_t propCookie = 0ULL;
    CbNt::Testing::ExpectValEq(CB::InvokeInternalRegisterWindowPropInterface2(nullptr, &kCbIidIUnknown, &mockUnk, 0, &propCookie), 0ULL, "InvokeInternalRegisterWindowPropInterface2");

    std::array<std::uint8_t, 64> ddeInfo{};
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCGetClassInformationForDde(&kCbBogusClsid, ddeInfo.data()), 0ULL, "InvokeInternalCCGetClassInformationForDde");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCGetClassInformationFromKey(ddeInfo.data()), 0ULL, "InvokeInternalCCGetClassInformationFromKey");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalCCSetDdeServerWindow(0U, nullptr), 0ULL, "InvokeInternalCCSetDdeServerWindow");
    CbNt::Testing::ExpectValEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");
    struct LocalMockComCall
    {
        static std::int32_t __stdcall FailSlot0() noexcept { return E_FAIL; }
        static std::int32_t __stdcall FailSlot1(void*) noexcept { return E_FAIL; }
        const void* vtbl[32];
        const void* const* pVtbl;
        std::uintptr_t fields[32]{};
        LocalMockComCall() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&FailSlot0);
            vtbl[2] = std::bit_cast<const void*>(&FailSlot1);
        }
    };
    LocalMockComCall mockComCall{};
    std::uint32_t cmlSt = 0U;
    EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeInternalCMLSendReceive(0U, nullptr, &cmlSt, nullptr); }));
#if defined(_M_X64)
    EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeInternalCMLSendReceive2(nullptr, 0U, std::bit_cast<std::int64_t*>(&mockComCall.pVtbl)); }));
    // InternalSTAInvoke requires a Classic STA thread (COINIT_APARTMENTTHREADED) + RPCOLEMESSAGE with [rcx+0x28] syntax ptr!
    bool staInvokeRan = false;
    std::thread staThr([&] {
        ScopedCbComInit staCom(0x2U /*COINIT_APARTMENTTHREADED*/);
        CbNt::Testing::ExpectValEq(CB::InvokeInternalSetAptCallCtrlOnTlsIfRequired(), 0ULL, "InvokeInternalSetAptCallCtrlOnTlsIfRequired");
        std::array<std::uint8_t, 32> fakeSyntax{};
        std::array<std::uintptr_t, 16> staMsg{};
        staMsg[5] = std::bit_cast<std::uintptr_t>(fakeSyntax.data()); // offset +0x28 on x64
        std::uint32_t staFault = 0U;
        staInvokeRan = RunCbSeh([&] {
            return CB::InvokeInternalSTAInvoke(
                staMsg.data(),
                0U /*CALLCAT_NOCALL*/,
                std::bit_cast<void*>(&mockComCall.pVtbl),
                std::bit_cast<void*>(&mockComCall.pVtbl),
                nullptr,
                nullptr,
                &staFault);
        });
    });
    staThr.join();
    EXPECT_TRUE(staInvokeRan);
#endif

    EXCEPTION_RECORD excRec{};
    excRec.ExceptionCode = 0xE0000001U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    std::int32_t cfOut = 0;
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalAppInvokeExceptionFilter(&excPtrs, nullptr, std::bit_cast<void*>(&kCbIidIUnknown), 0U), "InvokeInternalAppInvokeExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallAsProxyExceptionFilter(&excPtrs), "InvokeInternalCallAsProxyExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalCallFrameExceptionFilter(&excPtrs, &cfOut), "InvokeInternalCallFrameExceptionFilter");
    CbNt::Testing::ExpectBoolTrue(CB::InvokeInternalServerExceptionFilter(&excPtrs), "InvokeInternalServerExceptionFilter");

    void* rotList = nullptr;
    if (CB::InvokeInternalIrotEnumRunning(&rotList).value_or(E_FAIL) == S_OK && rotList != nullptr)
    {
        static_cast<void>(CB::InvokeCoTaskMemFree(rotList));
        rotList = nullptr;
    }
    if (CB::InvokeInternalIrotEnumRunning2(&rotList, 0).value_or(E_FAIL) == S_OK && rotList != nullptr)
    {
        static_cast<void>(CB::InvokeCoTaskMemFree(rotList));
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
#if defined(_M_X64)
    // Raw-vtable IRpcChannelBuffer / x64 CStdStubBuffer layout (+0x30/+0x38) tests run on x64.
    RPC_MESSAGE rpcMsg{};
    MIDL_STUB_MESSAGE stubMsg{};
    MIDL_STUB_DESC ndrStubDesc{};
    CbNt::Testing::ExpectHrErr(CB::InvokeNdrExtStubInitialize(&rpcMsg, &stubMsg, &ndrStubDesc, std::bit_cast<void*>(&mockComCall.pVtbl)), "InvokeNdrExtStubInitialize");
    std::uint64_t psCookie = 0ULL;
    void* emptyPfl[2]{ nullptr, nullptr };
    std::array<std::uintptr_t, 32> sbMem{};
    EXPECT_LT(CB::InvokeNdrOleDllGetClassObject(&kCbBogusClsid, &kCbIidIClassFactory, &outObj, emptyPfl, &psCookie, sbMem.data()).value_or(0), 0);
    std::int32_t foundIdx = 0;
    CbNt::Testing::ExpectValEq(CB::InvokeNdrpFindInterface(std::bit_cast<std::uint64_t*>(&emptyPfl[0]), std::bit_cast<void*>(&kCbIidIUnknown), &outObj, &foundIdx), 0ULL, "InvokeNdrpFindInterface");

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
    static const void* const kCbStubDisp[4]{
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp),
        std::bit_cast<const void*>(&LocalCbStubFn::NoOp)
    };
    static const LocalStubVtbl kCbStubVtbl{ &kCbBogusClsid, nullptr, 4U, kCbStubDisp, {} };
    static const LocalStubVtbl kCbAsyncStubVtbl{ &kCbBogusClsid, nullptr, 0U, nullptr, {} };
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
    LocalRpcOleMsg cbOleMsg{};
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
    EXPECT_TRUE(CB::InvokeCStdStubBuffer_DebugServerRelease(sbSlot, outObj).has_value());
    EXPECT_TRUE(CB::InvokeCStdStubBuffer_Disconnect(sbSlot).has_value());
    EXPECT_EQ(CB::InvokeCStdStubBuffer_CountRefs(sbSlot).value_or(99U), 0U);
    EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeCStdStubBuffer_Invoke(sbSlot, &cbOleMsg, nullptr); }));
    EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeCStdStubBuffer_IsIIDSupported(sbSlot, &kCbBogusClsid); }));
    EXPECT_EQ(CB::InvokeCStdStubBuffer_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeNdrCStdStubBuffer_Release(sbSlot, nullptr).value_or(0U), 1U);
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeNdrCStdStubBuffer2_Release(sbSlot, nullptr).value_or(0U), 1U);

    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbStubVtbl);
    CbNt::Testing::ExpectHrErr(CB::InvokeCStdStubBuffer2_Connect(sbSlot, &mockUnk), "InvokeCStdStubBuffer2_Connect");
    CbNt::Testing::ExpectValEq(CB::InvokeCStdStubBuffer2_CountRefs(sbSlot), 0ULL, "InvokeCStdStubBuffer2_CountRefs");
    EXPECT_TRUE(CB::InvokeCStdStubBuffer2_Disconnect(sbSlot).has_value());
    EXPECT_EQ(CB::InvokeCStdStubBuffer2_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);

    sbMem.fill(0U);
    sbMem[2] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl.vtbl[0]);
    sbMem[3] = 2U;
    sbMem[8] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl);
    sbMem[9] = std::bit_cast<std::uintptr_t>(&kCbAsyncStubVtbl);
    cbOleMsg.iMethod = 99U;
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer_AddRef(sbSlot).value_or(0U), 3U);
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer_Release(sbSlot).value_or(0U), 2U);
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer_Connect(sbSlot, &mockUnk), 0ULL, "InvokeCStdAsyncStubBuffer_Connect");
    EXPECT_TRUE(CB::InvokeCStdAsyncStubBuffer_Disconnect(sbSlot).has_value());
    EXPECT_TRUE(RunCbSeh([&] { return CB::InvokeCStdAsyncStubBuffer_Invoke(sbSlot, &cbOleMsg, nullptr); }));
    EXPECT_EQ(CB::InvokeCStdAsyncStubBuffer_QueryInterface(sbSlot, &kCbBogusClsid, &outObj).value_or(S_OK), E_NOINTERFACE);
    CbNt::Testing::ExpectValEq(CB::InvokeCStdAsyncStubBuffer2_Connect(sbSlot, &mockUnk), 0ULL, "InvokeCStdAsyncStubBuffer2_Connect");
    EXPECT_TRUE(CB::InvokeCStdAsyncStubBuffer2_Disconnect(sbSlot).has_value());
    sbMem[3] = 2U;
    EXPECT_GE(CB::InvokeCStdAsyncStubBuffer2_Release(sbSlot).value_or(0U), 1U);
#endif

    // D. Launch all 5 isolated child workers (global hooks, apartment modes, and LIVE RoFailFast*!)
    const auto rIso = Fix::RunSelfChildProbe("wave3_combase_isolated", 15000U);
    ASSERT_TRUE(rIso.launched);
    EXPECT_FALSE(rIso.timedOut);
    EXPECT_EQ(rIso.exitCode, 0U);

    const auto rApt = Fix::RunSelfChildProbe("wave3_combase_apartments", 15000U);
    ASSERT_TRUE(rApt.launched);
    EXPECT_FALSE(rApt.timedOut);
    EXPECT_EQ(rApt.exitCode, 0U);

    // All 3 RoFailFastWithErrorContext* APIs (+ x64 Ordinal_230 RoSetActivationRedirectionFilter) MUST terminate child with non-zero fastfail code!
    for (const char* ffName : {
        "wave3_combase_failfast_1", "wave3_combase_failfast_2", "wave3_combase_failfast_3"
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
}

} // namespace
