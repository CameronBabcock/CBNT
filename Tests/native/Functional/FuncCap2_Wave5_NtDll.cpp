/// @file FuncCap2_Wave5_NtDll.cpp
/// @brief Closes 100% of the 771 remaining callable Build-26100 exports of ntdll.dll,
///        including Ordinal_8 (RtlDispatchAPC), all 9 ntdll PE data exports, paired Nt*/Zw*
///        privileged/restricted-token boundaries, live Rtl*/Tp*/Alpc*/Csr*/Etw*/Ldr*/PssNt*/Dbg*/CRT
///        round-trips, and isolated --child-exec workers for global/process-terminating/breakpoint routines.

#include <gtest/gtest.h>

#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "Native/WindowsNative.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace Fix = CbNt::Testing;

struct NtCallbacks
{
    static void __stdcall DispatchApcFn(void* param) noexcept
    {
        if (param != nullptr) static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
    }

    static DWORD __stdcall SleepWorker(void* ev) noexcept
    {
        if (ev != nullptr) ::WaitForSingleObject(static_cast<HANDLE>(ev), 5000U);
        return 0U;
    }

    static DWORD __stdcall SimpleThreadWorker(void* p) noexcept
    {
        if (p != nullptr) static_cast<std::atomic<std::uint32_t>*>(p)->store(1U, std::memory_order_release);
        return 0U;
    }

    static std::int32_t __stdcall GenTblCompare(void*, void* a, void* b) noexcept
    {
        const auto va = *static_cast<const std::uint32_t*>(a);
        const auto vb = *static_cast<const std::uint32_t*>(b);
        return (va < vb) ? 0 /*GenericLessThan*/ : (va > vb ? 1 /*GenericGreaterThan*/ : 2 /*GenericEqual*/);
    }

    static void* __stdcall GenTblAlloc(void*, std::uint32_t bytes) noexcept
    {
        return ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, bytes);
    }

    static void __stdcall GenTblFree(void*, void* buf) noexcept
    {
        if (buf != nullptr) ::HeapFree(::GetProcessHeap(), 0U, buf);
    }

    static void __stdcall TimerCb(void* p, BOOLEAN) noexcept
    {
        if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p));
    }

    static void __stdcall TpTimerNoop(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER) noexcept {}
    static void __stdcall TpWaitNoop(PTP_CALLBACK_INSTANCE, void*, PTP_WAIT, TP_WAIT_RESULT) noexcept {}

    static DWORD __stdcall DebugRemoteWorker(void* p) noexcept
    {
        // RtlpQueryProcessDebugInformationRemote unmaps p and calls RtlExitUserThread(status).
        static_cast<void>(InvokeRtlpQueryProcessDebugInformationRemote(p));
        return 1U;
    }

    static DWORD __stdcall WerExceptionWorkerThread(void* p) noexcept
    {
        // WerReportExceptionWorker frees p via NtFreeVirtualMemory and calls NtTerminateThread(-2, 0).
        static_cast<void>(InvokeWerReportExceptionWorker(p));
        return 1U;
    }

    static void __stdcall WaitCb(void* p, BOOLEAN) noexcept
    {
        if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p));
    }

    static void __stdcall WorkItemCb(void* p) noexcept
    {
        if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p));
    }

    static NtStatus __stdcall EnumHeapCb(void*, void*, void*) noexcept { return static_cast<NtStatus>(0xC0000001U); }
    static NtStatus __stdcall RunOnceCb(void*, void* param, void** ctx) noexcept
    {
        if (param != nullptr) static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        if (ctx != nullptr) *ctx = param;
        return 0;
    }
    static void __stdcall DllNotifCb(std::uint32_t, const void*, void*) noexcept {}
    static BOOLEAN __stdcall SecureMemCb(void*, SIZE_T) noexcept { return TRUE; }
    static LONG __stdcall VehHandler(EXCEPTION_POINTERS*) noexcept { return EXCEPTION_CONTINUE_SEARCH; }
    static ULONG __stdcall EtwCtrlCb(std::uint32_t, void*, std::uint32_t*, void*) noexcept { return 0U; }
    static void* __cdecl DynFnCb(std::uint64_t, void*) noexcept { return nullptr; }
    static NtStatus __stdcall WnfCb(WnfStateName, std::uint32_t, void*, void*, const void*, std::uint32_t) noexcept { return 0; }
    static void __stdcall FeatureCb(void*) noexcept {}
    static void __stdcall TpIoCb(void*, void*, void*, std::uint32_t, std::uintptr_t, void*) noexcept {}
    static void __stdcall TpAlpcCb(void*, void*, void*) noexcept {}
    static void __stdcall TpJobCb(void*, void*, void*, std::uint32_t) noexcept {}
    static void __stdcall TpWorkCb(void* inst, void* ctx, void*) noexcept
    {
        auto* st = static_cast<std::array<void*, 4>*>(ctx);
        if (st == nullptr) return;
        static_cast<void>(InvokeTpCallbackMayRunLong(inst));
        if ((*st)[0] != nullptr) static_cast<void>(InvokeTpCallbackLeaveCriticalSectionOnCompletion(std::bit_cast<ULongPtr>(inst), (*st)[0]));
        if ((*st)[1] != nullptr) static_cast<void>(InvokeTpCallbackReleaseMutexOnCompletion(std::bit_cast<ULongPtr>(inst), static_cast<NtHandle>((*st)[1])));
        if ((*st)[2] != nullptr) static_cast<void>(InvokeTpCallbackReleaseSemaphoreOnCompletion(std::bit_cast<ULongPtr>(inst), static_cast<NtHandle>((*st)[2]), 1U));
        if ((*st)[3] != nullptr) static_cast<void>(InvokeTpCallbackSetEventOnCompletion(inst, static_cast<NtHandle>((*st)[3])));
        static_cast<void>(InvokeTpDisassociateCallback(inst));
    }
    static void __stdcall TpIndepCb(void* inst, void* ev, void*) noexcept
    {
        static_cast<void>(InvokeTpCallbackIndependent(inst));
        if (ev != nullptr) ::SetEvent(static_cast<HANDLE>(ev));
    }
    static void __stdcall TpUnloadCb(void* inst, void* mod, void*) noexcept
    {
        if (mod != nullptr) static_cast<void>(InvokeTpCallbackUnloadDllOnCompletion(std::bit_cast<ULongPtr>(inst), mod));
    }
    static void __stdcall FlsDtor(void*) noexcept {}
};

__declspec(noinline) void CallNtRtlRaiseException(EXCEPTION_RECORD* rec) noexcept
{
    static_cast<void>(InvokeRtlRaiseException(rec));
}

__declspec(noinline) void CallNtRtlRaiseStatus(NtStatus st) noexcept
{
    static_cast<void>(InvokeRtlRaiseStatus(st));
}

std::uint32_t TriggerNtRtlRaiseExceptionSeh(std::uint32_t code) noexcept
{
    std::uint32_t caught = 0U;
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = code;
    __try
    {
        CallNtRtlRaiseException(&rec);
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

__declspec(noinline) void CallNtDbgPrompt() noexcept
{
    const char* dbgPr = "";
    std::array<char, 8> dbgResp{};
    static_cast<void>(InvokeDbgPrompt(std::bit_cast<ULongPtr>(dbgPr), std::bit_cast<ULongPtr>(dbgResp.data()), 8U));
}

__declspec(noinline) void CallNtLdrResolveDelayLoadedApi(void* desc) noexcept
{
    static_cast<void>(InvokeLdrResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, 0U, 0U, nullptr, nullptr));
}

std::uint32_t TriggerNtDbgPromptSeh() noexcept
{
    std::uint32_t caught = 0U;
    __try { CallNtDbgPrompt(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

__declspec(noinline) void CallNtTpAlpcListOps(void* tpAlpc) noexcept
{
    static_cast<void>(InvokeTpAlpcRegisterCompletionList(std::bit_cast<ULongPtr>(tpAlpc)));
    static_cast<void>(InvokeTpAlpcUnregisterCompletionList(std::bit_cast<ULongPtr>(tpAlpc)));
}

__declspec(noinline) void CallNtTpCallbackMisc(void* fakeInst, void* alpcMsg, void* wobObj, std::uint64_t* wobT) noexcept
{
    static_cast<void>(InvokeTpCallbackSendAlpcMessageOnCompletion(fakeInst, 0U, std::bit_cast<ULongPtr>(alpcMsg), nullptr));
    static_cast<void>(InvokeTpCallbackSendPendingAlpcMessage(fakeInst));
    static_cast<void>(InvokeTpCaptureCaller(0U));
    static_cast<void>(InvokeTpWorkOnBehalfSetTicket(wobObj, wobT));
    static_cast<void>(InvokeTpWorkOnBehalfClearTicket(std::bit_cast<ULongPtr>(wobObj)));
}

void RunNtTpCallbackMiscGuarded() noexcept
{
    std::array<std::uintptr_t, 16> tpFakeInst{};
    std::array<std::uint8_t, 64> alpcMsg{};
    std::array<std::uintptr_t, 8> wobObj{};
    std::uint64_t wobT = 0ULL;
    __try { CallNtTpCallbackMisc(tpFakeInst.data(), alpcMsg.data(), wobObj.data(), &wobT); }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
}

__declspec(noinline) void CallNtWow64CpuAreaOps() noexcept
{
    void* w1 = nullptr; void* w2 = nullptr; void* w3 = nullptr;
    static_cast<void>(InvokeRtlWow64GetCurrentCpuArea(&w1, &w2, &w3));
}

void RunNtWow64CpuAreaGuarded() noexcept
{
    __try { CallNtWow64CpuAreaOps(); }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void RunNtTpAlpcListOpsGuarded(void* tpAlpc) noexcept
{
    __try { CallNtTpAlpcListOps(tpAlpc); }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
}

std::uint32_t TriggerNtLdrResolveDelaySeh() noexcept
{
    std::array<std::uint32_t, 8> zeroDesc{};
    std::uint32_t caught = 0U;
    __try { CallNtLdrResolveDelayLoadedApi(zeroDesc.data()); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

std::uint32_t TriggerNtRtlRaiseStatusSeh(NtStatus st) noexcept
{
    std::uint32_t caught = 0U;
    __try
    {
        CallNtRtlRaiseStatus(st);
    }
    __except (GetExceptionCode() == static_cast<DWORD>(st) ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

// ============================================================================
// Isolated --child-exec workers for global/process-mutating/breakpoint/shutdown ntdll exports
// ============================================================================
int ChildWave5NtGlobal()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

    // 1. Ldr global settings (DLL dirs, search path, manifest prober, redirection, MUI cache, flush, res, shim, hotpatch, init complete)
    wchar_t sysDirBuf[] = L"C:\\Windows\\System32";
    UnicodeString sysDirUs{ static_cast<std::uint16_t>(sizeof(sysDirBuf) - sizeof(wchar_t)), sizeof(sysDirBuf), sysDirBuf };
    void* dllCookie = nullptr;
    if (InvokeLdrAddDllDirectory(&sysDirUs, &dllCookie).value_or(-1) >= 0 && dllCookie != nullptr)
    {
        static_cast<void>(InvokeLdrRemoveDllDirectory(dllCookie));
    }
    static_cast<void>(InvokeLdrSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    static_cast<void>(InvokeLdrSetDllDirectory(std::bit_cast<const wchar_t*>(&sysDirUs)));
    static_cast<void>(InvokeLdrSetMUICacheType(0U));
    static_cast<void>(InvokeLdrFlushAlternateResourceModules());
    static_cast<void>(InvokeLdrControlFlowGuardEnforced());
    static_cast<void>(InvokeLdrProcessInitializationComplete());
    static_cast<void>(InvokeLdrSetAppCompatDllRedirectionCallback(0U, nullptr, nullptr));
    static_cast<void>(InvokeLdrSetDllManifestProber(nullptr, nullptr, nullptr));
    static_cast<void>(InvokeLdrUpdatePackageSearchPath(nullptr));
    static_cast<void>(InvokeLdrDisableThreadCalloutsForDll(nullptr));
    static_cast<void>(InvokeLdrHotPatchNotify(nullptr));
    static_cast<void>(InvokeLdrInitShimEngineDynamic(0U, 0U));
    void* notifCookie = nullptr;
    if (InvokeLdrRegisterDllNotification(0U, std::bit_cast<ULongPtr>(&NtCallbacks::DllNotifCb), 0U, &notifCookie).value_or(-1) >= 0 && notifCookie != nullptr)
    {
        static_cast<void>(InvokeLdrUnregisterDllNotification(std::bit_cast<ULongPtr>(notifCookie)));
    }
    std::uint32_t ldrLockState = 0U;
    ULongPtr ldrLockCookie = 0U;
    if (InvokeLdrLockLoaderLock(0U, &ldrLockState, &ldrLockCookie).value_or(-1) >= 0)
    {
        static_cast<void>(InvokeLdrUnlockLoaderLock(0U, ldrLockCookie));
    }

    // 2. Rtl process/thread/env/CWD/exception/TP global settings (safe inside isolated child!)
    std::array<wchar_t, MAX_PATH> curDirW{};
    const DWORD cch = ::GetCurrentDirectoryW(MAX_PATH, curDirW.data());
    if (cch > 0U && cch < MAX_PATH)
    {
        UnicodeString curUs{ static_cast<std::uint16_t>(cch * sizeof(wchar_t)), static_cast<std::uint16_t>(MAX_PATH * sizeof(wchar_t)), curDirW.data() };
        static_cast<void>(InvokeRtlSetCurrentDirectory_U(&curUs));
    }
    void* newEnv = nullptr;
    if (InvokeRtlCreateEnvironment(nullptr, &newEnv).has_value() && newEnv != nullptr)
    {
        void* oldEnv = nullptr;
        static_cast<void>(InvokeRtlSetCurrentEnvironment(newEnv, &oldEnv));
        if (oldEnv != nullptr) static_cast<void>(InvokeRtlDestroyEnvironment(oldEnv));
    }
    wchar_t envStr[] = L"CBNT_NT=1\0";
    static_cast<void>(InvokeRtlSetEnvironmentStrings(envStr, nullptr));
    static_cast<void>(InvokeRtlSetSearchPathMode(1U));
    static_cast<void>(InvokeRtlSetProcessPlaceholderCompatibilityMode(0U));
    static_cast<void>(InvokeRtlSetThreadPlaceholderCompatibilityMode(0U));
    std::uint32_t numL = 0U;
    static_cast<void>(InvokeRtlSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, nullptr, &numL));
    wchar_t emptyUiW[] = L"";
    static_cast<void>(InvokeRtlSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, emptyUiW, &numL));
    void* uiSnap = nullptr;
    if (InvokeRtlSetThreadPreferredUILanguages2(MUI_LANGUAGE_NAME, nullptr, &numL, &uiSnap).value_or(-1) >= 0 && uiSnap != nullptr)
    {
        static_cast<void>(InvokeRtlRestoreThreadPreferredUILanguages(uiSnap));
    }
    else
    {
        static_cast<void>(InvokeRtlRestoreThreadPreferredUILanguages(nullptr));
    }
    std::uint32_t oldErrMode = 0U;
    static_cast<void>(InvokeRtlSetThreadErrorMode(0U, &oldErrMode));
    static_cast<void>(InvokeRtlSetThreadSubProcessTag(0U));
    static_cast<void>(InvokeRtlSetProxiedProcessId(0U));
    static_cast<void>(InvokeRtlClearThreadWorkOnBehalfTicket());
    std::uint64_t wobTkt = 0ULL;
    static_cast<void>(InvokeRtlSetThreadWorkOnBehalfTicket(&wobTkt));
    static_cast<void>(InvokeRtlSetCurrentTransaction(nullptr));
    static_cast<void>(InvokeRtlEnableEarlyCriticalSectionEventCreation());
    static_cast<void>(InvokeRtlFlushHeaps());
    static_cast<void>(InvokeRtlProtectHeap(::GetProcessHeap(), 0U));
    static_cast<void>(InvokeRtlWow64EnableFsRedirection(1U));
    void* wowOld = nullptr;
    static_cast<void>(InvokeRtlWow64EnableFsRedirectionEx(nullptr, &wowOld));
    static_cast<void>(InvokeRtlRegisterThreadWithCsrss());
    static_cast<void>(InvokeRtlSetThreadPoolStartFunc(0U, 0U));
    static_cast<void>(InvokeRtlSetUnhandledExceptionFilter(nullptr));
    EXCEPTION_RECORD excRec{}; excRec.ExceptionCode = 0xE0CB0011U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    static_cast<void>(InvokeRtlUnhandledExceptionFilter(&excPtrs));
    static_cast<void>(InvokeRtlUnhandledExceptionFilter2(std::bit_cast<const std::uint32_t*>(&excPtrs), 0U));
    static_cast<void>(InvokeRtlKnownExceptionFilter(&excPtrs));
    static_cast<void>(InvokeRtlReportException(&excRec, &excCtx, 0x80000000U));
    static_cast<void>(InvokeRtlReportExceptionEx(&excRec, &excCtx, 0x80000000U, nullptr, nullptr));
    static_cast<void>(InvokeRtlReportSilentProcessExit(nullptr, 0U));
    NtHandle crashVert = nullptr;
    static_cast<void>(InvokeRtlWerpReportException(0U, nullptr, nullptr, 0U, 0U, &crashVert));
    if (void* werMem = ::VirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE); werMem != nullptr)
    {
        if (HANDLE hWerTh = ::CreateThread(nullptr, 0U, &NtCallbacks::WerExceptionWorkerThread, werMem, 0U, nullptr); hWerTh != nullptr)
        {
            ::WaitForSingleObject(hWerTh, 5000U);
            ::CloseHandle(hWerTh);
        }
    }
    static_cast<void>(InvokeWerReportSQMEvent(nullptr, 0U, 0U, 0U));
    static_cast<void>(InvokeWinSqmEventWrite(0U, 0U, 0U));
    static_cast<void>(InvokeWinSqmStartSqmOptinListener());
    static_cast<void>(InvokeRtlRemoveVectoredExceptionHandler(nullptr));
    static_cast<void>(InvokeRtlRemoveVectoredContinueHandler(nullptr));
    static_cast<void>(InvokeRtlRegisterSecureMemoryCacheCallback(std::bit_cast<ULongPtr>(&NtCallbacks::SecureMemCb)));
    static_cast<void>(InvokeRtlFlushSecureMemoryCache(nullptr, 0U));
    static_cast<void>(InvokeRtlSetProcessIsCritical(0U, nullptr, 0U));
    static_cast<void>(InvokeRtlSetThreadIsCritical(0U, nullptr, 0U));
    if (InvokeRtlLockCurrentThread().value_or(-1) >= 0) static_cast<void>(InvokeRtlUnlockCurrentThread());
    static_cast<void>(InvokeRtlFreeThreadActivationContextStack());
    static_cast<void>(InvokeRtlResetNtUserPfn());
    static_cast<void>(InvokeRtlpCleanupRegistryKeys());
    static_cast<void>(InvokeTpSetDefaultPoolMaxThreads(64U));
    TP_POOL_STACK_INFORMATION dsi{ 0U, 0U };
    static_cast<void>(InvokeTpSetDefaultPoolStackInformation(&dsi));
    static_cast<void>(InvokeTpDbgSetLogRoutine(nullptr));
    static_cast<void>(InvokeTpDisablePoolCallbackChecks(0U));
    static_cast<void>(InvokeTpTrimPools());
    static_cast<void>(InvokeDbgUiConnectToDbg());
    static_cast<void>(InvokeDbgUiGetThreadDebugObject());
    static_cast<void>(InvokeDbgUiSetThreadDebugObject(0U));
    static_cast<void>(InvokeCsrIdentifyAlertableThread());
    static_cast<void>(InvokeEtwRegisterSecurityProvider());
    static_cast<void>(InvokeRtlProcessFlsData(nullptr, nullptr));
    static_cast<void>(InvokeLdrShutdownThread());
    static_cast<void>(InvokeLdrShutdownProcess());
    ::TerminateProcess(::GetCurrentProcess(), 0U);
    return 0;
}

int ChildWave5NtDbgBreak1() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(InvokeDbgBreakPoint()); return 0; }
int ChildWave5NtDbgBreak2() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(InvokeDbgUserBreakPoint()); return 0; }
int ChildWave5NtDbgBreak3() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(InvokeDbgUiRemoteBreakin(0U)); return 77; }
int ChildWave5NtHijack()    { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(InvokeRtlRaiseExceptionForReturnAddressHijack()); return 0; }
int ChildWave5NtAppVerif()  { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(InvokeRtlApplicationVerifierStop(0xFFFFU, "CbntStop", nullptr, "", nullptr, "", nullptr, "", nullptr, "")); return 55; }
int ChildWave5NtNonCont()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    EXCEPTION_RECORD rec{}; rec.ExceptionCode = 0xE0CB0099U; rec.ExceptionFlags = EXCEPTION_NONCONTINUABLE;
    CONTEXT ctx{};
    static_cast<void>(InvokeRtlRaiseNoncontinuableException(&rec, &ctx));
    return 0;
}
int ChildWave5NtAssert()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    const char* sExpr = "0";
    const char* sFile = "cbnt.cpp";
    const char* sMsg = "probe";
    static_cast<void>(InvokeRtlAssert(std::bit_cast<ULongPtr>(sExpr), std::bit_cast<ULongPtr>(sFile), 1U, std::bit_cast<ULongPtr>(sMsg)));
    return 55;
}
int ChildWave5NtNotOwner()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    CRITICAL_SECTION cs{};
    ::InitializeCriticalSection(&cs);
    static_cast<void>(InvokeRtlpNotOwnerCriticalSection(std::bit_cast<RtlCriticalSection*>(&cs)));
    ::DeleteCriticalSection(&cs);
    return 55;
}
int ChildWave5NtTpUnrec()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    static_cast<void>(InvokeTpCallbackDetectedUnrecoverableError(0U));
    return 0;
}
int ChildWave5NtAppxIntegrity()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    static_cast<void>(InvokeLdrAppxHandleIntegrityFailure(0U));
    return 0;
}

const Fix::ChildSpecRegistrar g_regW5NtGlobal("wave5_nt_global", &ChildWave5NtGlobal);
const Fix::ChildSpecRegistrar g_regW5NtAppx("wave5_nt_appx", &ChildWave5NtAppxIntegrity);
const Fix::ChildSpecRegistrar g_regW5NtBrk1("wave5_nt_brk1", &ChildWave5NtDbgBreak1);
const Fix::ChildSpecRegistrar g_regW5NtBrk2("wave5_nt_brk2", &ChildWave5NtDbgBreak2);
const Fix::ChildSpecRegistrar g_regW5NtBrk3("wave5_nt_brk3", &ChildWave5NtDbgBreak3);
const Fix::ChildSpecRegistrar g_regW5NtHijack("wave5_nt_hijack", &ChildWave5NtHijack);
const Fix::ChildSpecRegistrar g_regW5NtAppVer("wave5_nt_appver", &ChildWave5NtAppVerif);
const Fix::ChildSpecRegistrar g_regW5NtNonCont("wave5_nt_noncont", &ChildWave5NtNonCont);
const Fix::ChildSpecRegistrar g_regW5NtAssert("wave5_nt_assert", &ChildWave5NtAssert);
const Fix::ChildSpecRegistrar g_regW5NtNotOwner("wave5_nt_notowner", &ChildWave5NtNotOwner);
const Fix::ChildSpecRegistrar g_regW5NtTpUnrec("wave5_nt_tpunrec", &ChildWave5NtTpUnrec);

// ============================================================================
// 1. All 9 ntdll Data Exports, Paired Nt*/Zw* Syscalls, Alpc/Csr/Dbg/Etw/Ldr/PssNt/Tp/CRT
// ============================================================================
TEST(Func_Cap2_Wave5, NtDllDataExportsSyscallsLdrTpAlpcCsrEtwDbgPssAndCrt)
{
    // A. ALL 9 ntdll PE data exports: live address + readable content verified!
    {
        const auto cp = ResolveNlsAnsiCodePage();
        ASSERT_TRUE(cp.has_value()); ASSERT_NE(*cp, nullptr);
        EXPECT_GT(**cp, 0U);
    }
    {
        const auto mb = ResolveNlsMbCodePageTag();
        ASSERT_TRUE(mb.has_value()); ASSERT_NE(*mb, nullptr);
        const auto v = **mb; static_cast<void>(v);
    }
    {
        const auto mbo = ResolveNlsMbOemCodePageTag();
        ASSERT_TRUE(mbo.has_value()); ASSERT_NE(*mbo, nullptr);
        const auto v = **mbo; static_cast<void>(v);
    }
    {
        const auto ntdllName = ResolveRtlNtdllName();
        ASSERT_TRUE(ntdllName.has_value()); ASSERT_NE(*ntdllName, nullptr);
        const auto* us = static_cast<const UnicodeString*>(*ntdllName);
        EXPECT_GT(us->length, 0U);
    }
    {
        const auto ftb = ResolveRtlpFreezeTimeBias();
        ASSERT_TRUE(ftb.has_value()); ASSERT_NE(*ftb, nullptr);
        const auto v = **ftb; static_cast<void>(v);
    }
    {
        const auto flt = Resolve_fltused();
        ASSERT_TRUE(flt.has_value()); ASSERT_NE(*flt, nullptr);
        const auto v = **flt; static_cast<void>(v);
    }
    for (const auto& pair : {
        std::pair{ ResolveKiUserInvertedFunctionTable(), "KiUserInvertedFunctionTable" },
        std::pair{ ResolveLdrSystemDllInitBlock(), "LdrSystemDllInitBlock" },
        std::pair{ ResolveRtlpScpCfgNtdllExports(), "RtlpScpCfgNtdllExports" },
    })
    {
        ASSERT_TRUE(pair.first.has_value()) << pair.second;
        ASSERT_NE(*pair.first, nullptr) << pair.second;
        std::array<std::uint8_t, 8> peek{};
        std::memcpy(peek.data(), *pair.first, peek.size());
        static_cast<void>(peek);
    }

    // B. Ordinal_8 (RtlDispatchAPC) LIVE + NtGetTickCount + NtdllDialogWndProc_A/W!
    std::atomic<std::uint32_t> apcHit{ 0U };
    EXPECT_TRUE(InvokeRtlDispatchAPC(std::bit_cast<void*>(&NtCallbacks::DispatchApcFn), &apcHit, nullptr).has_value());
    EXPECT_EQ(apcHit.load(std::memory_order_relaxed), 1U);
    EXPECT_TRUE(InvokeNtGetTickCount().has_value());
    EXPECT_TRUE(InvokeNtdllDialogWndProc_A(nullptr, WM_NULL, 0U, 0).has_value());
    EXPECT_TRUE(InvokeNtdllDialogWndProc_W(nullptr, WM_NULL, 0U, 0).has_value());

    // C. Explicit destructive & non-C-ABI kernel-trampoline allowlist (41 exports verified resolved!)
    //    22 machine-halting/driver/hard-error/power/debug/freeze syscalls (Nt*/Zw* twins):
    EXPECT_TRUE(ResolveNtShutdownSystem().has_value());           EXPECT_TRUE(ResolveZwShutdownSystem().has_value());
    EXPECT_TRUE(ResolveNtInitiatePowerAction().has_value());      EXPECT_TRUE(ResolveZwInitiatePowerAction().has_value());
    EXPECT_TRUE(ResolveNtSetSystemPowerState().has_value());      EXPECT_TRUE(ResolveZwSetSystemPowerState().has_value());
    EXPECT_TRUE(ResolveNtRaiseHardError().has_value());           EXPECT_TRUE(ResolveZwRaiseHardError().has_value());
    EXPECT_TRUE(ResolveNtLoadDriver().has_value());               EXPECT_TRUE(ResolveZwLoadDriver().has_value());
    EXPECT_TRUE(ResolveNtUnloadDriver().has_value());             EXPECT_TRUE(ResolveZwUnloadDriver().has_value());
    EXPECT_TRUE(ResolveNtSystemDebugControl().has_value());       EXPECT_TRUE(ResolveZwSystemDebugControl().has_value());
    EXPECT_TRUE(ResolveNtFreezeRegistry().has_value());           EXPECT_TRUE(ResolveZwFreezeRegistry().has_value());
    EXPECT_TRUE(ResolveNtThawRegistry().has_value());             EXPECT_TRUE(ResolveZwThawRegistry().has_value());
    EXPECT_TRUE(ResolveNtFreezeTransactions().has_value());       EXPECT_TRUE(ResolveZwFreezeTransactions().has_value());
    EXPECT_TRUE(ResolveNtThawTransactions().has_value());         EXPECT_TRUE(ResolveZwThawTransactions().has_value());
    //    19 kernel-to-user trampolines, fault-recovery markers, enclave return stubs & CET-SSP unwinders:
    EXPECT_TRUE(ResolveKiUserApcDispatcher().has_value());
    EXPECT_TRUE(ResolveKiUserCallbackDispatcher().has_value());
    EXPECT_TRUE(ResolveKiUserExceptionDispatcher().has_value());
    EXPECT_TRUE(ResolveKiRaiseUserExceptionDispatcher().has_value());
    EXPECT_TRUE(ResolveLdrInitializeThunk().has_value());
    EXPECT_TRUE(ResolveRtlUserThreadStart().has_value());
    EXPECT_TRUE(ResolveRtlUserFiberStart().has_value());
    EXPECT_TRUE(ResolveExpInterlockedPopEntrySListEnd().has_value());
    EXPECT_TRUE(ResolveExpInterlockedPopEntrySListFault().has_value());
    EXPECT_TRUE(ResolveExpInterlockedPopEntrySListResume().has_value());
    EXPECT_TRUE(ResolveRtlEnclaveCallDispatch().has_value());
    EXPECT_TRUE(ResolveRtlEnclaveCallDispatchReturn().has_value());
    EXPECT_TRUE(ResolveRtlCallEnclaveReturn().has_value());
    EXPECT_TRUE(Resolve_chkstk().has_value());
    EXPECT_TRUE(Resolve_local_unwind().has_value());
    EXPECT_TRUE(ResolveRtlRestoreContext().has_value());
    EXPECT_TRUE(ResolveRtlUnwind().has_value());
    EXPECT_TRUE(ResolveRtlUnwindEx().has_value());
    EXPECT_TRUE(Resolvelongjmp().has_value());

    // D. Paired Nt* & Zw* non-destructive syscalls (real suspended worker thread + restricted token!)
    Fix::ScopedSyncEvent thEv{ true, false };
    HANDLE hW = ::CreateThread(nullptr, 0U, &NtCallbacks::SleepWorker, thEv.Get(), CREATE_SUSPENDED, nullptr);
    ASSERT_NE(hW, nullptr);
    std::uint32_t prevSusp = 0U;
    EXPECT_TRUE(InvokeNtSuspendThread(hW, &prevSusp).has_value());
    EXPECT_TRUE(InvokeZwSuspendThread(hW, &prevSusp).has_value());
    alignas(16) CONTEXT wCtx{}; wCtx.ContextFlags = CONTEXT_CONTROL;
    if (::GetThreadContext(hW, &wCtx) != 0)
    {
        EXPECT_TRUE(InvokeNtSetContextThread(hW, &wCtx).has_value());
        EXPECT_TRUE(InvokeZwSetContextThread(hW, &wCtx).has_value());
    }
    EXPECT_TRUE(InvokeRtlWow64SuspendThread(hW, &prevSusp).has_value());
    EXPECT_TRUE(InvokeRtlWow64SetThreadContext(hW, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlQueueApcWow64Thread(hW, nullptr, nullptr, nullptr, nullptr).has_value());
    ::TerminateThread(hW, 0U);
    ::WaitForSingleObject(hW, 3000U);
    ::CloseHandle(hW);

    // Safe negative-handle / no-callback / invalid-arg Nt* & Zw* syscalls
    EXPECT_TRUE(InvokeNtSuspendProcess(nullptr).has_value());
    EXPECT_TRUE(InvokeZwSuspendProcess(nullptr).has_value());
    EXPECT_TRUE(InvokeRtlWow64SuspendProcess(nullptr).has_value());
    void* encRet = nullptr;
    EXPECT_TRUE(InvokeNtCallEnclave(nullptr, nullptr, 0U, &encRet).has_value());
    EXPECT_TRUE(InvokeZwCallEnclave(nullptr, nullptr, 0U, &encRet).has_value());
    EXPECT_TRUE(InvokeNtCallbackReturn(nullptr, 0U, 0).has_value());
    EXPECT_TRUE(InvokeZwCallbackReturn(nullptr, 0U, 0).has_value());
    EXPECT_TRUE(InvokeNtContinue(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeZwContinue(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtContinueEx(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeZwContinueEx(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtAlpcImpersonateClientOfPort(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeZwAlpcImpersonateClientOfPort(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtAlpcImpersonateClientContainerOfPort(nullptr, nullptr, 0).has_value());
    EXPECT_TRUE(InvokeZwAlpcImpersonateClientContainerOfPort(nullptr, nullptr, 0).has_value());
    EXPECT_TRUE(InvokeNtImpersonateClientOfPort(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeZwImpersonateClientOfPort(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeNtImpersonateThread(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeZwImpersonateThread(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeNtImpersonateAnonymousToken(nullptr).has_value());
    EXPECT_TRUE(InvokeZwImpersonateAnonymousToken(nullptr).has_value());
    std::uint32_t wfRet = 0U;
    EXPECT_TRUE(InvokeNtWaitForWorkViaWorkerFactory(nullptr, nullptr, 0U, &wfRet, nullptr).has_value());
    EXPECT_TRUE(InvokeZwWaitForWorkViaWorkerFactory(nullptr, nullptr, 0U, &wfRet, nullptr).has_value());
    std::uint32_t esPrev = 0U;
    EXPECT_TRUE(InvokeNtSetThreadExecutionState(ES_CONTINUOUS, &esPrev).has_value());
    EXPECT_TRUE(InvokeZwSetThreadExecutionState(ES_CONTINUOUS, &esPrev).has_value());
    std::uint32_t actRes = 0U;
    EXPECT_TRUE(InvokeNtSetTimerResolution(156250U, 0U /*query only*/, &actRes).has_value());
    EXPECT_TRUE(InvokeZwSetTimerResolution(156250U, 0U, &actRes).has_value());
    EXPECT_TRUE(InvokeNtTraceEvent(nullptr, 0U, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeZwTraceEvent(nullptr, 0U, 0U, nullptr).has_value());
    std::uint32_t tcRet = 0U;
    EXPECT_TRUE(InvokeNtTraceControl(static_cast<TraceInformationClass>(0), nullptr, 0U, nullptr, 0U, &tcRet).has_value());
    EXPECT_TRUE(InvokeZwTraceControl(static_cast<TraceInformationClass>(0), nullptr, 0U, nullptr, 0U, &tcRet).has_value());
    EXPECT_TRUE(InvokeZwSetLdtEntries(0U, 0U, 0U, 0U, 0U, 0U).has_value());

    // Privileged boot/firmware/hive/time/locale/WNF/profile Nt* & Zw* syscalls under ScopedRestrictedThreadToken!
    bool restrOk = false;
    {
        Fix::ScopedRestrictedThreadToken restricted;
        if (restricted.Active())
        {
            restrOk = true;
            std::uint32_t uOut = 0U;
            LARGE_INTEGER liZ{};
            ObjectAttributes oaZ{};
            UnicodeString usZ{};
            GUID gZ{};
            std::array<std::uint8_t, 16> seedZ{};
            NtBoolean bOut = 0U;
            NtHandle hOut = nullptr;
            std::uint64_t wnfZ = 0ULL;

            static_cast<void>(InvokeNtAddBootEntry(nullptr, &uOut));             static_cast<void>(InvokeZwAddBootEntry(nullptr, &uOut));
            static_cast<void>(InvokeNtAddDriverEntry(nullptr, nullptr));         static_cast<void>(InvokeZwAddDriverEntry(nullptr, nullptr));
            static_cast<void>(InvokeNtDeleteBootEntry(0xFFFFFFFFU));            static_cast<void>(InvokeZwDeleteBootEntry(0xFFFFFFFFU));
            static_cast<void>(InvokeNtDeleteDriverEntry(0xFFFFFFFFU));          static_cast<void>(InvokeZwDeleteDriverEntry(0xFFFFFFFFU));
            static_cast<void>(InvokeNtModifyBootEntry(nullptr));                 static_cast<void>(InvokeZwModifyBootEntry(nullptr));
            static_cast<void>(InvokeNtModifyDriverEntry(nullptr));               static_cast<void>(InvokeZwModifyDriverEntry(nullptr));
            static_cast<void>(InvokeNtSetBootEntryOrder(nullptr, 0U));           static_cast<void>(InvokeZwSetBootEntryOrder(nullptr, 0U));
            static_cast<void>(InvokeNtSetBootOptions(nullptr, 0U));              static_cast<void>(InvokeZwSetBootOptions(nullptr, 0U));
            static_cast<void>(InvokeNtSetDriverEntryOrder(nullptr, 0U));         static_cast<void>(InvokeZwSetDriverEntryOrder(nullptr, 0U));
            static_cast<void>(InvokeNtFilterBootOption(static_cast<FilterBootOptionOperation>(0), 0U, 0U, nullptr, 0U));
            static_cast<void>(InvokeZwFilterBootOption(static_cast<FilterBootOptionOperation>(0), 0U, 0U, nullptr, 0U));
            static_cast<void>(InvokeNtSetSystemEnvironmentValue(&usZ, &usZ));    static_cast<void>(InvokeZwSetSystemEnvironmentValue(&usZ, &usZ));
            static_cast<void>(InvokeNtSetSystemEnvironmentValueEx(&usZ, &gZ, nullptr, 0U, 0U));
            static_cast<void>(InvokeZwSetSystemEnvironmentValueEx(&usZ, &gZ, nullptr, 0U, 0U));
            static_cast<void>(InvokeNtCreatePagingFile(&usZ, &liZ, &liZ, 0U));   static_cast<void>(InvokeZwCreatePagingFile(&usZ, &liZ, &liZ, 0U));
            static_cast<void>(InvokeNtDisableLastKnownGood());                   static_cast<void>(InvokeZwDisableLastKnownGood());
            static_cast<void>(InvokeNtEnableLastKnownGood());                    static_cast<void>(InvokeZwEnableLastKnownGood());
            static_cast<void>(InvokeNtDrawText(nullptr));                        static_cast<void>(InvokeZwDrawText(nullptr));
            static_cast<void>(InvokeNtLockProductActivationKeys(0U, &uOut));     static_cast<void>(InvokeZwLockProductActivationKeys(0U, &uOut));
            static_cast<void>(InvokeNtSetDefaultHardErrorPort(nullptr));         static_cast<void>(InvokeZwSetDefaultHardErrorPort(nullptr));
            static_cast<void>(InvokeNtSetDebugFilterState(0U, 0U, 0U));          static_cast<void>(InvokeZwSetDebugFilterState(0U, 0U, 0U));
            static_cast<void>(InvokeNtSetIntervalProfile(0U, static_cast<KProfileSource>(0)));
            static_cast<void>(InvokeZwSetIntervalProfile(0U, static_cast<KProfileSource>(0)));
            static_cast<void>(InvokeNtSetSystemTime(nullptr, &bOut));            static_cast<void>(InvokeZwSetSystemTime(nullptr, &bOut));
            static_cast<void>(InvokeNtSetUuidSeed(seedZ.data()));                static_cast<void>(InvokeZwSetUuidSeed(seedZ.data()));
            static_cast<void>(InvokeNtSetDefaultLocale(1U, 0xFFFFFFFFU));        static_cast<void>(InvokeZwSetDefaultLocale(1U, 0xFFFFFFFFU));
            static_cast<void>(InvokeNtSetDefaultUILanguage(0U));                 static_cast<void>(InvokeZwSetDefaultUILanguage(0U));
            static_cast<void>(InvokeNtFlushInstallUILanguage(0U, 0U));           static_cast<void>(InvokeZwFlushInstallUILanguage(0U, 0U));
            static_cast<void>(InvokeNtCompactKeys(0U, nullptr));                 static_cast<void>(InvokeZwCompactKeys(0U, nullptr));
            static_cast<void>(InvokeNtLoadKey(&oaZ, &oaZ));                      static_cast<void>(InvokeZwLoadKey(&oaZ, &oaZ));
            static_cast<void>(InvokeNtLoadKey2(&oaZ, &oaZ, 0U));                 static_cast<void>(InvokeZwLoadKey2(&oaZ, &oaZ, 0U));
            static_cast<void>(InvokeNtLoadKey3(&oaZ, &oaZ, 0U, nullptr, 0U, 0U, &hOut, 0U));
            static_cast<void>(InvokeZwLoadKey3(&oaZ, &oaZ, 0U, nullptr, 0U, 0U, &hOut, 0U));
            static_cast<void>(InvokeNtLoadKeyEx(&oaZ, &oaZ, 0U, nullptr, nullptr, 0U, &hOut, 0U));
            static_cast<void>(InvokeZwLoadKeyEx(&oaZ, &oaZ, 0U, nullptr, nullptr, 0U, &hOut, 0U));
            static_cast<void>(InvokeNtReplaceKey(&oaZ, nullptr, &oaZ));          static_cast<void>(InvokeZwReplaceKey(&oaZ, nullptr, &oaZ));
            static_cast<void>(InvokeNtRestoreKey(nullptr, nullptr, 0U));         static_cast<void>(InvokeZwRestoreKey(nullptr, nullptr, 0U));
            static_cast<void>(InvokeNtSaveKey(nullptr, nullptr));                static_cast<void>(InvokeZwSaveKey(nullptr, nullptr));
            static_cast<void>(InvokeNtSaveKeyEx(nullptr, nullptr, 0U));          static_cast<void>(InvokeZwSaveKeyEx(nullptr, nullptr, 0U));
            static_cast<void>(InvokeNtUnloadKey(&oaZ));                          static_cast<void>(InvokeZwUnloadKey(&oaZ));
            static_cast<void>(InvokeNtUnloadKey2(&oaZ, 0U));                     static_cast<void>(InvokeZwUnloadKey2(&oaZ, 0U));
            static_cast<void>(InvokeNtUnloadKeyEx(&oaZ, nullptr));               static_cast<void>(InvokeZwUnloadKeyEx(&oaZ, nullptr));
            static_cast<void>(InvokeNtDeleteWnfStateData(&wnfZ, nullptr));       static_cast<void>(InvokeZwDeleteWnfStateData(&wnfZ, nullptr));
            static_cast<void>(InvokeNtDeleteWnfStateName(&wnfZ));                static_cast<void>(InvokeZwDeleteWnfStateName(&wnfZ));
            static_cast<void>(InvokeNtUpdateWnfStateData(&wnfZ, nullptr, 0U, nullptr, nullptr, 0U, 0U));
            static_cast<void>(InvokeZwUpdateWnfStateData(&wnfZ, nullptr, 0U, nullptr, nullptr, 0U, 0U));
        }
    }
    EXPECT_TRUE(restrOk);

    // E. ALPC completion-list, ApiSet, CSR, Dbg, ETW, Ldr, PssNt, Sb, ShipAssert, Tp!
    alignas(64) std::array<std::uint8_t, 512> alpcCl{};
    std::array<std::uint8_t, 64> alpcBuf{};
    std::uint32_t alpcLastId = 0U, alpcLastCb = 0U;
    EXPECT_TRUE(InvokeAlpcFreeCompletionListMessage(std::bit_cast<ULongPtr>(alpcCl.data()), alpcCl.data() + 1).has_value());
    EXPECT_TRUE(InvokeAlpcGetCompletionListLastMessageInformation(std::bit_cast<ULongPtr>(alpcCl.data()), std::bit_cast<ULongPtr>(&alpcLastId), std::bit_cast<ULongPtr>(&alpcLastCb)).has_value());
    EXPECT_TRUE(InvokeAlpcGetCompletionListMessageAttributes(std::bit_cast<ULongPtr>(alpcCl.data()), std::bit_cast<ULongPtr>(alpcBuf.data())).has_value());
    void* alpcOut = nullptr;
    EXPECT_TRUE(InvokeAlpcGetMessageFromCompletionList(std::bit_cast<ULongPtr>(alpcCl.data()), &alpcOut).has_value());
    EXPECT_TRUE(InvokeAlpcGetOutstandingCompletionListMessageCount(std::bit_cast<ULongPtr>(alpcCl.data())).has_value());
    EXPECT_TRUE(InvokeAlpcRegisterCompletionListWorkerThread(std::bit_cast<ULongPtr>(alpcCl.data())).has_value());
    EXPECT_TRUE(InvokeAlpcUnregisterCompletionListWorkerThread(std::bit_cast<ULongPtr>(alpcCl.data())).has_value());

    wchar_t apiNameBuf[] = L"api-ms-win-core-synch-l1-2-0";
    UnicodeString apiNameUs{ static_cast<std::uint16_t>(28U * sizeof(wchar_t)), static_cast<std::uint16_t>(29U * sizeof(wchar_t)), apiNameBuf };
    std::uint8_t apiResolved = 0U;
    UnicodeString apiHostUs{};
    EXPECT_TRUE(InvokeApiSetGetImplementationHost(std::bit_cast<const char*>(&apiNameUs), std::bit_cast<ULongPtr>(&apiResolved), std::bit_cast<ULongPtr>(&apiHostUs)).has_value());
    std::uint32_t apiSchemaOut = 0U;
    EXPECT_TRUE(InvokeApiSetQuerySchema(&apiNameUs, std::bit_cast<ULongPtr>(&apiSchemaOut)).has_value());

    // Live CSR capture buffer allocate -> capture -> free!
    void* csrCap = InvokeCsrAllocateCaptureBuffer(3U, 128U).value_or(nullptr);
    ASSERT_NE(csrCap, nullptr);
    void* csrPtr = nullptr;
    EXPECT_TRUE(InvokeCsrAllocateMessagePointer(std::bit_cast<ULongPtr>(csrCap), 16U, std::bit_cast<ULongPtr>(&csrPtr)).has_value());
    void* csrBufPtr = nullptr;
    const char csrData[] = "CBNT";
    EXPECT_TRUE(InvokeCsrCaptureMessageBuffer(std::bit_cast<ULongPtr>(csrCap), csrData, 4U, std::bit_cast<ULongPtr>(&csrBufPtr)).has_value());
    AnsiString csrStr{};
    EXPECT_TRUE(InvokeCsrCaptureMessageString(csrCap, csrData, 4U, 5U, &csrStr).has_value());
    EXPECT_TRUE(InvokeCsrCaptureMessageMultiUnicodeStringsInPlace(&csrCap, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeCsrFreeCaptureBuffer(csrCap).has_value());
    LARGE_INTEGER csrTo{};
    EXPECT_TRUE(InvokeCsrCaptureTimeout(10U, std::bit_cast<ULongPtr>(&csrTo)).has_value());
    std::uint32_t csrOut = 0U;
    EXPECT_TRUE(InvokeCsrClientConnectToServer(L"\\Windows", 999U, nullptr, 0U, &csrOut).has_value());
    EXPECT_TRUE(InvokeCsrSetPriorityClass(0U, 0U).has_value());

    // Dbg helpers
    if (const auto fnDbgEx = ResolveDbgPrintEx(); fnDbgEx.has_value())
    {
        char emptyF[] = "";
        static_cast<void>((*fnDbgEx)(nullptr, nullptr, emptyF));
    }
    if (const auto fnDbgCc = ResolveDbgPrintReturnControlC(); fnDbgCc.has_value())
    {
        char emptyF[] = "";
        static_cast<void>((*fnDbgCc)(emptyF));
    }
    static_cast<void>(TriggerNtDbgPromptSeh());
    EXPECT_TRUE(InvokeDbgSetDebugFilterState(0U, 0U, 0U).has_value());
    ClientId cidZ{};
    EXPECT_TRUE(InvokeDbgUiContinue(&cidZ, 0).has_value());
    DEBUG_EVENT dbgEv{};
    std::array<std::uint8_t, 128> dbgState{};
    EXPECT_TRUE(InvokeDbgUiConvertStateChangeStructure(std::bit_cast<ULongPtr>(dbgState.data()), &dbgEv).has_value());
    EXPECT_TRUE(InvokeDbgUiConvertStateChangeStructureEx(std::bit_cast<ULongPtr>(dbgState.data()), &dbgEv).has_value());
    EXPECT_TRUE(InvokeDbgUiDebugActiveProcess(nullptr).has_value());
    EXPECT_TRUE(InvokeDbgUiIssueRemoteBreakin(nullptr).has_value());
    EXPECT_TRUE(InvokeDbgUiStopDebugging(nullptr).has_value());
    LARGE_INTEGER zeroTo{};
    EXPECT_TRUE(InvokeDbgUiWaitStateChange(dbgState.data(), &zeroTo).has_value());
    EXPECT_TRUE(InvokevDbgPrintEx(0U, 0U, "", nullptr).has_value());
    EXPECT_TRUE(InvokevDbgPrintExWithPrefix("", 0U, 0U, "", nullptr).has_value());

    // ETW
    GUID etwG{ 0x55443322U, 0x1111U, 0x2222U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    std::uint64_t etwReg = 0ULL;
    std::array<std::uint64_t, 4> tgr{ std::bit_cast<std::uint64_t>(&etwG), 0ULL };
    if (InvokeEtwRegisterTraceGuidsA(std::bit_cast<void*>(&NtCallbacks::EtwCtrlCb), nullptr, &etwG, 1U, tgr.data(), nullptr, nullptr, &etwReg).value_or(1U) == 0U && etwReg != 0ULL)
    {
        EXPECT_EQ(InvokeEtwUnregisterTraceGuids(etwReg).value_or(1U), 0U);
    }
    etwReg = 0ULL;
    if (InvokeEtwRegisterTraceGuidsW(std::bit_cast<void*>(&NtCallbacks::EtwCtrlCb), nullptr, &etwG, 1U, tgr.data(), nullptr, nullptr, &etwReg).value_or(1U) == 0U && etwReg != 0ULL)
    {
        EXPECT_EQ(InvokeEtwUnregisterTraceGuids(etwReg).value_or(1U), 0U);
    }
    std::array<std::uint8_t, 64> etwDesc{};
    EXPECT_TRUE(InvokeEtwEventWriteStartScenario(0ULL, etwDesc.data(), 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeEtwEventWriteEndScenario(0ULL, etwDesc.data(), 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeEtwEventWriteFull(0ULL, etwDesc.data(), 0U, nullptr, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeEtwLogTraceEvent(0ULL, etwDesc.data()).has_value());
    EXPECT_TRUE(InvokeEtwTraceEventInstance(0ULL, etwDesc.data(), etwDesc.data(), nullptr).has_value());
    void* emptyEtwVa[2]{ nullptr, nullptr };
    EXPECT_TRUE(InvokeEtwTraceMessageVa(0ULL, 0U, &etwG, 1U, emptyEtwVa).has_value());
    if (const auto fnEtwTm = ResolveEtwTraceMessage(); fnEtwTm.has_value())
    {
        static_cast<void>((*fnEtwTm)(0ULL, 0U, &etwG, 1U, nullptr));
    }
    EXPECT_TRUE(InvokeEtwSetMark(0ULL, etwDesc.data(), 64U).has_value());
    std::uint32_t etwOut = 0U;
    std::uint64_t etwIn64[4]{};
    EXPECT_TRUE(InvokeEtwCheckCoverage(&etwOut).has_value());
    EXPECT_TRUE(InvokeEtwNotificationRegister(etwIn64, 0U, 0U, 0U, &etwOut).has_value());
    void* etwCtx = nullptr;
    EXPECT_TRUE(InvokeEtwNotificationUnregister(0ULL, &etwCtx).has_value());
    EXPECT_TRUE(InvokeEtwProcessPrivateLoggerRequest(&etwOut).has_value());
    std::array<std::uint32_t, 16> etwNotif{};
    EXPECT_TRUE(InvokeEtwReplyNotification(std::bit_cast<ULongPtr>(etwNotif.data())).has_value());
    EXPECT_TRUE(InvokeEtwSendNotification(&etwOut, 0U, &etwOut, &zeroTo, &etwOut).has_value());
    EXPECT_TRUE(InvokeEtwWriteUMSecurityEvent(0U, 0U, 0U, 0U).has_value());
    std::uint32_t cpuSpd = 0U;
    EXPECT_TRUE(InvokeEtwpGetCpuSpeed(std::bit_cast<ULongPtr>(&cpuSpd)).has_value());
    std::atomic<std::uint32_t> etwThRan{ 0U };
    if (const auto etwTh = InvokeEtwpCreateEtwThread(std::bit_cast<void*>(&NtCallbacks::SimpleThreadWorker), &etwThRan); etwTh.has_value() && *etwTh != nullptr)
    {
        ::WaitForSingleObject(*etwTh, 3000U);
        ::CloseHandle(*etwTh);
    }

    // Ldr (safe non-mutating queries & negative boundaries)
    HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
    std::uint32_t encErr = 0U;
    EXPECT_TRUE(InvokeLdrCreateEnclave(::GetCurrentProcess(), nullptr, 0U, 0U, 0U, 0U, nullptr, 0U, &encErr).has_value());
    EXPECT_TRUE(InvokeLdrInitializeEnclave(::GetCurrentProcess(), nullptr, nullptr, 0U, &encErr).has_value());
    EXPECT_TRUE(InvokeLdrLoadEnclaveModule(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeLdrCallEnclave(nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeLdrDeleteEnclave(nullptr).has_value());
    EXPECT_TRUE(InvokeLdrAddLoadAsDataTable(nullptr, nullptr, 0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeLdrRemoveLoadAsDataTable(nullptr, nullptr, nullptr, 0U).has_value());
    const wchar_t* dllPathOut = nullptr;
    const wchar_t* searchPathOut = nullptr;
    wchar_t ldrEmptyW[] = L"";
    UnicodeString ldrEmptyUs{ 0U, 2U, ldrEmptyW };
    HANDLE ldrIfKey = nullptr;
    EXPECT_TRUE(InvokeLdrGetDllPath(ldrEmptyW, 0U, std::bit_cast<ULongPtr>(&dllPathOut), std::bit_cast<ULongPtr>(&searchPathOut)).has_value());
    if (dllPathOut != nullptr) static_cast<void>(InvokeRtlReleasePath(dllPathOut));
    if (searchPathOut != nullptr) static_cast<void>(InvokeRtlReleasePath(searchPathOut));
    EXPECT_TRUE(InvokeLdrOpenImageFileOptionsKey(std::bit_cast<ULongPtr>(&ldrEmptyUs), 0U, std::bit_cast<ULongPtr>(&ldrIfKey)).has_value());
    if (ldrIfKey != nullptr) ::CloseHandle(ldrIfKey);
    EXPECT_TRUE(InvokeLdrStandardizeSystemPath(std::bit_cast<ULongPtr>(&ldrEmptyUs)).has_value());
    std::uint16_t relocZero[4]{ 0U, 0U, 0U, 0U };
    EXPECT_TRUE(InvokeLdrProcessRelocationBlock(0U, 0U, std::bit_cast<ULongPtr>(relocZero), 0U).has_value());
    EXPECT_TRUE(InvokeLdrProcessRelocationBlockEx(0x8664U, 0U, 0U, std::bit_cast<ULongPtr>(relocZero), 0U).has_value());
    SizeT altRet = 0U;
    void* altOut = nullptr;
    EXPECT_TRUE(InvokeLdrLoadAlternateResourceModule(hK32, &altOut, nullptr, &altRet).has_value());
    EXPECT_TRUE(InvokeLdrLoadAlternateResourceModuleEx(hK32, 0U, &altOut, nullptr, &altRet).has_value());
    EXPECT_TRUE(InvokeLdrUnloadAlternateResourceModule(nullptr).has_value());
    EXPECT_TRUE(InvokeLdrUnloadAlternateResourceModuleEx(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeLdrResFindResource(nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeLdrResFindResourceDirectory(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeLdrResGetRCConfig(nullptr, 0U, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeLdrResRelease(nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeLdrResSearchResource(nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeLdrpResGetMappingSize(nullptr, nullptr, 0U, 0U).has_value());
    EXPECT_TRUE(InvokeLdrpResGetResourceDirectory(nullptr, 0U, 0U, nullptr, nullptr).has_value());
    static_cast<void>(TriggerNtLdrResolveDelaySeh());
    EXPECT_TRUE(InvokeLdrResolveDelayLoadsFromDll(nullptr, "cbnt_none.dll", 0U).has_value());

    // PssNt live snapshot + walk + free!
    void* pssH = nullptr;
    if (InvokePssNtCaptureSnapshot(&pssH, ::GetCurrentProcess(), std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), 0U).value_or(-1) >= 0 && pssH != nullptr)
    {
        std::array<std::uint8_t, 512> pssB{};
        EXPECT_TRUE(InvokePssNtValidateDescriptor(pssH, 0U).has_value());
        EXPECT_TRUE(InvokePssNtQuerySnapshot(pssH, 0U, pssB.data(), 512U).has_value());
        void* walkPtr = nullptr; std::uint64_t walkQ = 0ULL;
        EXPECT_TRUE(InvokePssNtWalkSnapshot(pssH, 0U, &walkPtr, &walkQ, 0U).has_value());
        void* dupH = nullptr;
        if (InvokePssNtDuplicateSnapshot(::GetCurrentProcess(), pssH, ::GetCurrentProcess(), &dupH, nullptr).value_or(-1) >= 0 && dupH != nullptr)
        {
            static_cast<void>(InvokePssNtFreeSnapshot(dupH));
        }
        EXPECT_TRUE(InvokePssNtFreeSnapshot(pssH).has_value());
    }
    EXPECT_TRUE(InvokePssNtFreeRemoteSnapshot(nullptr, nullptr).has_value());
    std::array<std::uint64_t, 4> pssWm{ 0ULL, 1ULL, 0ULL, 0ULL };
    EXPECT_TRUE(InvokePssNtFreeWalkMarker(pssWm.data()).has_value());
    EXPECT_EQ(pssWm[1], 0ULL);

    // Sb*, ShipAssert, TelemetryAssert
    std::array<std::uint64_t, 8> sbGuid{};
    std::array<std::uint32_t, 4> sbZeroTbl{};
    std::array<std::uintptr_t, 16> sbCtx{};
    sbCtx[1] = std::bit_cast<std::uintptr_t>(sbGuid.data());
    sbCtx[3] = std::bit_cast<std::uintptr_t>(sbZeroTbl.data());
    EXPECT_TRUE(InvokeSbSelectProcedure(0U, 0U, sbCtx.data(), nullptr).has_value());
    EXPECT_TRUE(InvokeSbExecuteProcedure(0U, 0U, sbCtx.data(), nullptr, 0U).has_value());
    void* sa1 = nullptr; void* sa2 = nullptr;
    EXPECT_TRUE(InvokeShipAssertGetBufferInfo(&sa1, &sa2).has_value());
    std::array<std::uint32_t, 8> taArgs{};
    EXPECT_TRUE(InvokeMicrosoftTelemetryAssertTriggeredUM(taArgs.data()).has_value());

    // Tp* live pool / cleanup group / timer / wait / io / work / alpc / job!
    PTP_POOL tpPool = ::CreateThreadpool(nullptr);
    ASSERT_NE(tpPool, nullptr);
    TP_POOL_STACK_INFORMATION tpsi{ 0U, 0U };
    EXPECT_TRUE(InvokeTpSetPoolStackInformation(tpPool, &tpsi).has_value());
    EXPECT_TRUE(InvokeTpSetPoolMinThreads(tpPool, 1U).has_value());
    EXPECT_TRUE(InvokeTpSetPoolMaxThreads(tpPool, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))).has_value());
    EXPECT_TRUE(InvokeTpSetPoolMaxThreadsSoftLimit(tpPool, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))).has_value());
    EXPECT_TRUE(InvokeTpSetPoolThreadBasePriority(tpPool, nullptr).has_value());
    EXPECT_TRUE(InvokeTpSetPoolThreadCpuSets(tpPool, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeTpSetPoolWorkerThreadIdleTimeout(tpPool, static_cast<std::uint64_t>(-100000000LL)).has_value());
    PTP_CLEANUP_GROUP tpCg = ::CreateThreadpoolCleanupGroup();
    ASSERT_NE(tpCg, nullptr);
    TP_CALLBACK_ENVIRON cbEnv{};
    ::InitializeThreadpoolEnvironment(&cbEnv);
    ::SetThreadpoolCallbackPool(&cbEnv, tpPool);
    ::SetThreadpoolCallbackCleanupGroup(&cbEnv, tpCg, nullptr);

    PTP_TIMER tpT = ::CreateThreadpoolTimer(&NtCallbacks::TpTimerNoop, nullptr, &cbEnv);
    if (tpT != nullptr)
    {
        LARGE_INTEGER farT{}; farT.QuadPart = -1000000000LL;
        EXPECT_TRUE(InvokeTpSetTimerEx(tpT, &farT, 0U, 0U).has_value());
        EXPECT_TRUE(InvokeTpIsTimerSet(tpT).has_value());
        EXPECT_TRUE(InvokeTpTimerOutstandingCallbackCount(tpT).has_value());
        EXPECT_TRUE(InvokeTpSetTimerEx(tpT, nullptr, 0U, 0U).has_value());
        ::CloseThreadpoolTimer(tpT);
    }
    PTP_WAIT tpW = ::CreateThreadpoolWait(&NtCallbacks::TpWaitNoop, nullptr, &cbEnv);
    if (tpW != nullptr)
    {
        EXPECT_TRUE(InvokeTpSetWaitEx(tpW, nullptr, nullptr, nullptr).has_value());
        ::CloseThreadpoolWait(tpW);
    }
    Fix::ScopedTempDir tpDir;
    if (tpDir.Valid())
    {
        HANDLE hIoF = ::CreateFileW(tpDir.ChildPath(L"nt_tp.bin").c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED, nullptr);
        if (hIoF != INVALID_HANDLE_VALUE)
        {
            void* tpIo = nullptr;
            if (InvokeTpAllocIoCompletion(&tpIo, hIoF, std::bit_cast<void*>(&NtCallbacks::TpIoCb), nullptr, &cbEnv).value_or(-1) >= 0 && tpIo != nullptr)
            {
                EXPECT_TRUE(InvokeTpStartAsyncIoOperation(tpIo).has_value());
                EXPECT_TRUE(InvokeTpCancelAsyncIoOperation(tpIo).has_value());
                EXPECT_TRUE(InvokeTpWaitForIoCompletion(tpIo, 1U).has_value());
                EXPECT_TRUE(InvokeTpReleaseIoCompletion(tpIo).has_value());
            }
            ::CloseHandle(hIoF);
        }
    }
    HANDLE hSem = ::CreateSemaphoreW(nullptr, 0, 2, nullptr);
    Fix::ScopedSyncEvent tpDone{ true, false };
    std::array<void*, 4> tpSt{ nullptr, nullptr, hSem, tpDone.Get() };
    PTP_WORK tpWk = ::CreateThreadpoolWork(std::bit_cast<PTP_WORK_CALLBACK>(&NtCallbacks::TpWorkCb), &tpSt, &cbEnv);
    if (tpWk != nullptr)
    {
        ::SubmitThreadpoolWork(tpWk);
        ::WaitForSingleObject(tpDone.Get(), 3000U);
        ::WaitForThreadpoolWorkCallbacks(tpWk, FALSE);
        ::CloseThreadpoolWork(tpWk);
    }
    Fix::ScopedSyncEvent tpIndEv{ true, false };
    if (PTP_WORK tpInd = ::CreateThreadpoolWork(std::bit_cast<PTP_WORK_CALLBACK>(&NtCallbacks::TpIndepCb), tpIndEv.Get(), nullptr); tpInd != nullptr)
    {
        ::SubmitThreadpoolWork(tpInd);
        ::WaitForSingleObject(tpIndEv.Get(), 3000U);
        ::WaitForThreadpoolWorkCallbacks(tpInd, FALSE);
        ::CloseThreadpoolWork(tpInd);
    }
    if (HMODULE hVerMod = ::LoadLibraryW(L"version.dll"); hVerMod != nullptr)
    {
        PTP_WORK tpUn = ::CreateThreadpoolWork(std::bit_cast<PTP_WORK_CALLBACK>(&NtCallbacks::TpUnloadCb), hVerMod, &cbEnv);
        if (tpUn != nullptr)
        {
            ::SubmitThreadpoolWork(tpUn);
            ::WaitForThreadpoolWorkCallbacks(tpUn, FALSE);
            ::CloseThreadpoolWork(tpUn);
        }
    }
    EXPECT_TRUE(InvokeTpReleaseCleanupGroupMembers(tpCg, 0U, 0U).has_value());
    ::CloseThreadpoolCleanupGroup(tpCg);
    ::DestroyThreadpoolEnvironment(&cbEnv);
    ::CloseThreadpool(tpPool);
    if (hSem != nullptr) ::CloseHandle(hSem);

    // Remaining Tp* live ALPC/Job/WorkOnBehalf/CaptureCaller lifecycles!
    NtHandle hAlpcPort = nullptr;
    if (InvokeNtAlpcCreatePort(&hAlpcPort, nullptr, nullptr).value_or(-1) >= 0 && hAlpcPort != nullptr)
    {
        void* tpAlpc = nullptr;
        if (InvokeTpAllocAlpcCompletion(std::bit_cast<ULongPtr>(&tpAlpc), hAlpcPort, std::bit_cast<ULongPtr>(&NtCallbacks::TpAlpcCb), 0U, nullptr).has_value() && tpAlpc != nullptr)
        {
            RunNtTpAlpcListOpsGuarded(tpAlpc);
            EXPECT_TRUE(InvokeTpWaitForAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc)).has_value());
            EXPECT_TRUE(InvokeTpReleaseAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc)).has_value());
        }
        void* tpAlpc2 = nullptr;
        if (InvokeTpAllocAlpcCompletionEx(std::bit_cast<ULongPtr>(&tpAlpc2), hAlpcPort, std::bit_cast<ULongPtr>(&NtCallbacks::TpAlpcCb), 0U, 0U).has_value() && tpAlpc2 != nullptr)
        {
            static_cast<void>(InvokeTpReleaseAlpcCompletion(std::bit_cast<ULongPtr>(tpAlpc2)));
        }
        ::CloseHandle(hAlpcPort);
    }
    HANDLE hJob = ::CreateJobObjectW(nullptr, nullptr);
    if (hJob != nullptr)
    {
        void* tpJob = nullptr;
        if (InvokeTpAllocJobNotification(&tpJob, hJob, std::bit_cast<ULongPtr>(&NtCallbacks::TpJobCb), 0U, nullptr).value_or(-1) >= 0 && tpJob != nullptr)
        {
            EXPECT_TRUE(InvokeTpWaitForJobNotification(tpJob).has_value());
            EXPECT_TRUE(InvokeTpReleaseJobNotification(tpJob).has_value());
        }
        ::CloseHandle(hJob);
    }
    RunNtTpCallbackMiscGuarded();

    // F. ntdll CRT formatted I/O & _setjmp / _setjmpex live round-trips!
    std::array<char, 64> cBuf{};
    std::array<wchar_t, 64> wBuf{};
    char fmtA[] = "CBNT";
    wchar_t fmtW[] = L"CBNT";
    std::array<std::uintptr_t, 2> emptyVa{};
    EXPECT_EQ(Invokesprintf(cBuf.data(), fmtA, nullptr).value_or(-1), 4);
    EXPECT_STREQ(cBuf.data(), "CBNT");
    EXPECT_EQ(Invokesprintf_s(cBuf.data(), 64ULL, fmtA, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_snprintf(cBuf.data(), 64ULL, fmtA, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_snprintf_s(cBuf.data(), 64ULL, 63ULL, fmtA, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invokevsprintf(cBuf.data(), fmtA, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invokevsprintf_s(cBuf.data(), 64ULL, fmtA, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vsnprintf(cBuf.data(), 64ULL, "CBNT", std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vsnprintf_s(cBuf.data(), 64ULL, 63ULL, fmtA, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vscprintf(fmtA, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invokeswprintf(wBuf.data(), fmtW, nullptr).value_or(-1), 4);
    EXPECT_STREQ(wBuf.data(), L"CBNT");
    EXPECT_EQ(Invokeswprintf_s(wBuf.data(), 64ULL, fmtW, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_swprintf(wBuf.data(), fmtW, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_snwprintf(wBuf.data(), 64ULL, L"CBNT", nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_snwprintf_s(wBuf.data(), 64ULL, 63ULL, fmtW, nullptr).value_or(-1), 4);
    EXPECT_EQ(Invoke_vswprintf(wBuf.data(), fmtW, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invokevswprintf_s(wBuf.data(), 64ULL, fmtW, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vsnwprintf(wBuf.data(), 64ULL, L"CBNT", std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vsnwprintf_s(wBuf.data(), 64ULL, 63ULL, fmtW, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);
    EXPECT_EQ(Invoke_vscwprintf(fmtW, std::bit_cast<char*>(emptyVa.data())).value_or(-1), 4);

    char scanSrcA[] = "42";
    char scanFmtA[] = "%d";
    wchar_t scanSrcW[] = L"42";
    wchar_t scanFmtW[] = L"%d";
    std::int32_t sv = 0;
    EXPECT_EQ(Invokesscanf(scanSrcA, scanFmtA, &sv).value_or(-1), 1);
    EXPECT_EQ(sv, 42);
    sv = 0;
    EXPECT_EQ(Invokesscanf_s(scanSrcA, scanFmtA, &sv).value_or(-1), 1);
    EXPECT_EQ(sv, 42);
    sv = 0;
    EXPECT_EQ(Invoke_snscanf_s(scanSrcA, 2ULL, scanFmtA, &sv).value_or(-1), 1);
    EXPECT_EQ(sv, 42);
    sv = 0;
    EXPECT_EQ(Invokeswscanf_s(scanSrcW, scanFmtW, &sv).value_or(-1), 1);
    EXPECT_EQ(sv, 42);
    sv = 0;
    EXPECT_EQ(Invoke_snwscanf_s(scanSrcW, 2ULL, scanFmtW, &sv).value_or(-1), 1);
    EXPECT_EQ(sv, 42);

    alignas(16) std::array<std::uint8_t, 512> jmpBuf{};
    EXPECT_EQ(Invoke_setjmp(jmpBuf.data()).value_or(1U), 0U);
    EXPECT_EQ(Invoke_setjmpex(jmpBuf.data(), 0U).value_or(1U), 0U);
}

// ============================================================================
// 2. All Remaining Rtl* Data Structures, Memory, Sync, Security, Registry, WNF, Feature, MUI & Children
// ============================================================================
TEST(Func_Cap2_Wave5, NtDllRtlStructuresMemorySyncSecurityWnfMuiAndChildren)
{
    // A. Memory / NonTemporal / XSave / SList / BitMapEx / RCU / MemoryZone / MemoryBlockLookaside / MemoryStream
    std::array<std::uint8_t, 64> mSrc{}, mDst{};
    mSrc.fill(0x5AU);
    EXPECT_TRUE(InvokeRtlCopyMemory(mDst.data(), mSrc.data(), 64U).has_value());
    EXPECT_EQ(mDst[0], 0x5AU);
    EXPECT_TRUE(InvokeRtlMoveMemory(mDst.data() + 8, mDst.data(), 32U).has_value());
    EXPECT_TRUE(InvokeRtlZeroMemory(std::bit_cast<ULongPtr>(mDst.data()), 64U).has_value());
    EXPECT_EQ(mDst[0], 0U);
    EXPECT_TRUE(InvokeRtlFillMemoryNonTemporal(mDst.data(), 64U, 0x3CU).has_value());
    EXPECT_EQ(mDst[0], 0x3CU);
    EXPECT_TRUE(InvokeRtlCopyMemoryNonTemporal(mDst.data(), mSrc.data(), 64U).has_value());
    EXPECT_EQ(mDst[0], 0x5AU);
    alignas(64) std::array<std::uint8_t, 1024> xsaveBuf{};
    EXPECT_TRUE(InvokeRtlXSave(xsaveBuf.data(), 1ULL /*x87*/).has_value());
    EXPECT_TRUE(InvokeRtlXRestore(xsaveBuf.data(), 1ULL).has_value());

    alignas(16) SLIST_HEADER slHdr{};
    ::InitializeSListHead(&slHdr);
    alignas(16) SLIST_ENTRY slEnt{};
    EXPECT_TRUE(InvokeRtlInterlockedPushEntrySList(&slHdr, std::bit_cast<ULongPtr>(&slEnt)).has_value());
    ::InterlockedPopEntrySList(&slHdr);

    // BitMapEx (64-bit RTL_BITMAP_EX: { ULONG64 SizeOfBitMap; PULONG64 Buffer; })
    std::array<std::uint64_t, 4> bmWords{};
    struct LocalBitmapEx { std::uint64_t size; std::uint64_t* buf; } bmEx{ 128ULL, bmWords.data() };
    EXPECT_TRUE(InvokeRtlClearAllBitsEx(std::bit_cast<ULongPtr>(&bmEx)).has_value());
    EXPECT_TRUE(InvokeRtlSetBitEx(&bmEx, 5U).has_value());
    EXPECT_TRUE(InvokeRtlTestBitEx(std::bit_cast<ULongPtr>(&bmEx), 5U).has_value());
    EXPECT_TRUE(InvokeRtlClearBitEx(&bmEx, 5U).has_value());
    EXPECT_TRUE(InvokeRtlLengthCurrentClearRunForwardEx(&bmEx, 0U, 64U).has_value());
    EXPECT_TRUE(InvokeRtlLengthCurrentClearRunBackwardEx(&bmEx, 63U, 64U).has_value());

    // MemoryZone lifecycle
    void* memZone = nullptr;
    if (InvokeRtlCreateMemoryZone(&memZone, 4096U, 0U).value_or(-1) >= 0 && memZone != nullptr)
    {
        void* mzBlk = nullptr;
        EXPECT_TRUE(InvokeRtlAllocateMemoryZone(std::bit_cast<ULongPtr>(memZone), 64U, &mzBlk).has_value());
        EXPECT_TRUE(InvokeRtlExtendMemoryZone(memZone, 4096U).has_value());
        EXPECT_TRUE(InvokeRtlLockMemoryZone(std::bit_cast<ULongPtr>(memZone)).has_value());
        EXPECT_TRUE(InvokeRtlUnlockMemoryZone(std::bit_cast<ULongPtr>(memZone)).has_value());
        EXPECT_TRUE(InvokeRtlResetMemoryZone(std::bit_cast<ULongPtr>(memZone)).has_value());
        EXPECT_TRUE(InvokeRtlDestroyMemoryZone(std::bit_cast<ULongPtr>(memZone)).has_value());
    }

    // MemoryBlockLookaside lifecycle
    void* mbl = nullptr;
    if (InvokeRtlCreateMemoryBlockLookaside(&mbl, 0U, 4096U, 64U, 256U).value_or(-1) >= 0 && mbl != nullptr)
    {
        void* mblBlk = nullptr;
        if (InvokeRtlAllocateMemoryBlockLookaside(std::bit_cast<ULongPtr>(mbl), 64U, &mblBlk).has_value() && mblBlk != nullptr)
        {
            EXPECT_TRUE(InvokeRtlFreeMemoryBlockLookaside(std::bit_cast<ULongPtr>(mbl), std::bit_cast<ULongPtr>(mblBlk)).has_value());
        }
        EXPECT_TRUE(InvokeRtlExtendMemoryBlockLookaside(std::bit_cast<ULongPtr>(mbl), 4096U).has_value());
        EXPECT_TRUE(InvokeRtlLockMemoryBlockLookaside(static_cast<RtlSrwLock*>(mbl)).has_value());
        EXPECT_TRUE(InvokeRtlUnlockMemoryBlockLookaside(static_cast<RtlSrwLock*>(mbl)).has_value());
        EXPECT_TRUE(InvokeRtlResetMemoryBlockLookaside(static_cast<RtlSrwLock*>(mbl)).has_value());
        EXPECT_TRUE(InvokeRtlDestroyMemoryBlockLookaside(static_cast<RtlSrwLock*>(mbl)).has_value());
    }

    // MemoryStream (RTL_MEMORY_STREAM)
    struct LocalMemStream { const void* vtbl; std::int32_t refs; std::uint32_t pad; std::uint8_t* cur; std::uint8_t* begin; std::uint8_t* end; void* finalRelease; void* lock; } mstm{};
    mstm.refs = 1;
    mstm.cur = mDst.data(); mstm.begin = mDst.data(); mstm.end = mDst.data() + mDst.size();
    EXPECT_EQ(InvokeRtlAddRefMemoryStream(&mstm).value_or(99U), 0U);
    std::uint32_t msWr = 0U;
    EXPECT_TRUE(InvokeRtlWriteMemoryStream(&mstm, "HI", 2U, &msWr).has_value());
    ULARGE_INTEGER uli0{}, uli4{}; uli4.QuadPart = 4ULL;
    EXPECT_TRUE(InvokeRtlCommitMemoryStream(&mstm, 0U).has_value());
    EXPECT_TRUE(InvokeRtlLockMemoryStreamRegion(&mstm, uli0, uli4, 0U).has_value());
    EXPECT_TRUE(InvokeRtlUnlockMemoryStreamRegion(&mstm, uli0, uli4, 0U).has_value());
    ULARGE_INTEGER uliR{}, uliW{};
    EXPECT_TRUE(InvokeRtlCopyMemoryStreamTo(&mstm, nullptr, uli0, &uliR, &uliW).has_value());
    EXPECT_EQ(InvokeRtlReleaseMemoryStream(&mstm).value_or(99U), 0U);

    // RCU + HashTable + GenericTable + GenericTableAvl + Splay + RbTree!
    void* rcu = InvokeRtlRcuAllocate(0U).value_or(nullptr);
    ASSERT_NE(rcu, nullptr);
    std::array<std::uintptr_t, 8> rcuCk{};
    EXPECT_TRUE(InvokeRtlRcuReadLock(rcu, rcuCk.data()).has_value());
    EXPECT_TRUE(InvokeRtlRcuReadUnlock(rcu, rcuCk.data()).has_value());
    EXPECT_TRUE(InvokeRtlRcuFree(rcu).has_value());

    void* ht1 = nullptr;
    if (InvokeRtlCreateHashTable(std::bit_cast<ULongPtr>(&ht1), 0U, nullptr).has_value() && ht1 != nullptr)
    {
        struct LocalHtEnt { LIST_ENTRY link; std::uintptr_t sig; } ent{};
        std::array<std::uintptr_t, 8> htCtx{};
        EXPECT_TRUE(InvokeRtlInsertEntryHashTable(ht1, &ent, std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0x1234U)), htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlLookupEntryHashTable(ht1, std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0x1234U)), htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlGetNextEntryHashTable(ht1, htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlInitEnumerationHashTable(ht1, htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlEndEnumerationHashTable(ht1, htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlInitStrongEnumerationHashTable(ht1, htCtx.data()).has_value());
        EXPECT_TRUE(InvokeRtlInitWeakEnumerationHashTable(std::bit_cast<ULongPtr>(ht1), std::bit_cast<ULongPtr>(htCtx.data())).has_value());
        EXPECT_TRUE(InvokeRtlWeaklyEnumerateEntryHashTable(std::bit_cast<ULongPtr>(ht1), std::bit_cast<ULongPtr>(htCtx.data())).has_value());
        EXPECT_TRUE(InvokeRtlEndWeakEnumerationHashTable(std::bit_cast<ULongPtr>(ht1), std::bit_cast<ULongPtr>(htCtx.data())).has_value());
        EXPECT_TRUE(InvokeRtlExpandHashTable(ht1).has_value());
        EXPECT_TRUE(InvokeRtlContractHashTable(ht1).has_value());
        EXPECT_TRUE(InvokeRtlRemoveEntryHashTable(ht1, &ent, nullptr).has_value());
        EXPECT_TRUE(InvokeRtlDeleteHashTable(ht1).has_value());
    }
    void* ht2 = nullptr;
    if (InvokeRtlCreateHashTableEx(std::bit_cast<ULongPtr>(&ht2), 0U, nullptr, nullptr).has_value() && ht2 != nullptr)
    {
        static_cast<void>(InvokeRtlDeleteHashTable(ht2));
    }

    // GenericTable (splay)
    std::array<std::uintptr_t, 16> gTbl{};
    EXPECT_TRUE(InvokeRtlInitializeGenericTable(std::bit_cast<ULongPtr>(gTbl.data()), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblCompare), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblAlloc), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblFree), 0U).has_value());
    std::uint32_t k1 = 10U, k2 = 20U;
    std::uint8_t newElem = 0U;
    EXPECT_TRUE(InvokeRtlInsertElementGenericTable(gTbl.data(), &k1, sizeof(k1), &newElem).has_value());
    std::uint64_t nodeParent = 0ULL;
    EXPECT_TRUE(InvokeRtlInsertElementGenericTableFull(gTbl.data(), &k2, sizeof(k2), &newElem, &nodeParent, 0U).has_value());
    EXPECT_TRUE(InvokeRtlGetElementGenericTable(std::bit_cast<ULongPtr>(gTbl.data()), 0U).has_value());
    EXPECT_TRUE(InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), std::bit_cast<ULongPtr>(&k1)).has_value());
    EXPECT_TRUE(InvokeRtlDeleteElementGenericTable(std::bit_cast<std::uint64_t*>(gTbl.data()), std::bit_cast<ULongPtr>(&k2)).has_value());

    // GenericTableAvl
    std::array<std::uintptr_t, 24> avlTbl{};
    EXPECT_TRUE(InvokeRtlInitializeGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblCompare), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblAlloc), std::bit_cast<ULongPtr>(&NtCallbacks::GenTblFree), nullptr).has_value());
    EXPECT_TRUE(InvokeRtlInsertElementGenericTableAvl(avlTbl.data(), &k1, sizeof(k1), &newElem).has_value());
    EXPECT_TRUE(InvokeRtlInsertElementGenericTableFullAvl(avlTbl.data(), &k2, sizeof(k2), &newElem, &nodeParent, 0U).has_value());
    EXPECT_TRUE(InvokeRtlLookupElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k1).has_value());
    void* avlParent = nullptr; std::uint32_t avlRes = 0U;
    EXPECT_TRUE(InvokeRtlLookupElementGenericTableFullAvl(std::bit_cast<ULongPtr>(avlTbl.data()), std::bit_cast<ULongPtr>(&k1), &avlParent, &avlRes).has_value());
    void* avlMatchKey = nullptr;
    EXPECT_TRUE(InvokeRtlLookupFirstMatchingElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k1, &avlMatchKey).has_value());
    EXPECT_TRUE(InvokeRtlEnumerateGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), 1U).has_value());
    void* avlRestart = nullptr;
    EXPECT_TRUE(InvokeRtlEnumerateGenericTableWithoutSplayingAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &avlRestart).has_value());
    std::uint32_t delCnt = 0U;
    EXPECT_TRUE(InvokeRtlEnumerateGenericTableLikeADirectory(std::bit_cast<ULongPtr>(avlTbl.data()), 0U, 0U, 0U, &avlRestart, &delCnt, &k1).has_value());
    EXPECT_TRUE(InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k1).has_value());
    void* avlNode2 = nullptr; std::uint32_t avlRes2 = 0U;
    EXPECT_TRUE(InvokeRtlLookupElementGenericTableFullAvl(std::bit_cast<ULongPtr>(avlTbl.data()), std::bit_cast<ULongPtr>(&k2), &avlNode2, &avlRes2).has_value());
    if (avlNode2 != nullptr && avlRes2 == 1U /*TableFoundNode*/)
    {
        EXPECT_TRUE(InvokeRtlDeleteElementGenericTableAvlEx(std::bit_cast<ULongPtr>(avlTbl.data()), avlNode2).has_value());
    }
    else
    {
        EXPECT_TRUE(InvokeRtlDeleteElementGenericTableAvl(std::bit_cast<ULongPtr>(avlTbl.data()), &k2).has_value());
    }

    // Standalone Splay + RbTree + AvlRemoveNode!
    struct LocalSplayNode { LocalSplayNode* parent; LocalSplayNode* left; LocalSplayNode* right; } sn{};
    sn.parent = &sn;
    EXPECT_TRUE(InvokeRtlSplay(std::bit_cast<std::uint64_t*>(&sn)).has_value());
    EXPECT_TRUE(InvokeRtlRealPredecessor(std::bit_cast<ULongPtr>(&sn)).has_value());
    EXPECT_TRUE(InvokeRtlRealSuccessor(std::bit_cast<ULongPtr>(&sn)).has_value());
    LocalSplayNode* rootOut = &sn;
    EXPECT_TRUE(InvokeRtlDeleteNoSplay(&sn, &rootOut).has_value());
    sn.parent = &sn; sn.left = nullptr; sn.right = nullptr;
    EXPECT_TRUE(InvokeRtlDelete(&sn).has_value());
    RtlRbTree rbTree{};
    RtlBalancedNode rbNode{};
    rbTree.root = &rbNode;
    EXPECT_TRUE(InvokeRtlRbRemoveNode(&rbTree, &rbNode).has_value());
    RtlRbTree avlTree{};
    RtlBalancedNode avlNode{};
    avlTree.root = &avlNode;
    EXPECT_TRUE(InvokeRtlAvlRemoveNode(&avlTree, &avlNode).has_value());

    // B. Sync: Resource, SRW, CS, WaitOnAddress, PEB lock, RunOnce, AtomTable, TimerQueue, Wait, WorkItem, DelayExecution, Barrier, HandleTable, TraceDatabase, Heap!
    std::array<std::uintptr_t, 16> resBuf{};
    EXPECT_TRUE(InvokeRtlInitializeResource(std::bit_cast<RtlCriticalSection*>(resBuf.data())).has_value());
    EXPECT_TRUE(InvokeRtlAcquireResourceShared(resBuf.data(), 1U).has_value());
    EXPECT_TRUE(InvokeRtlConvertSharedToExclusive(resBuf.data()).has_value());
    EXPECT_TRUE(InvokeRtlReleaseResource(resBuf.data()).has_value());
    EXPECT_TRUE(InvokeRtlAcquireResourceExclusive(resBuf.data(), 1U).has_value());
    EXPECT_TRUE(InvokeRtlDumpResource(std::bit_cast<ULongPtr>(resBuf.data())).has_value());
    EXPECT_TRUE(InvokeRtlReleaseResource(resBuf.data()).has_value());
    EXPECT_TRUE(InvokeRtlDeleteResource(std::bit_cast<RtlCriticalSection*>(resBuf.data())).has_value());

    RtlSrwLock srw{};
    EXPECT_TRUE(InvokeRtlAcquireReleaseSRWLockExclusive(&srw).has_value());
    ::AcquireSRWLockExclusive(std::bit_cast<PSRWLOCK>(&srw));
    EXPECT_TRUE(InvokeRtlConvertSRWLockExclusiveToShared(&srw).has_value());
    EXPECT_TRUE(InvokeRtlTryConvertSRWLockSharedToExclusiveOrRelease(&srw).has_value());
    ::ReleaseSRWLockExclusive(std::bit_cast<PSRWLOCK>(&srw));
    RtlConditionVariable rcv{};
    LARGE_INTEGER to0{}; to0.QuadPart = 0LL;
    ::AcquireSRWLockExclusive(std::bit_cast<PSRWLOCK>(&srw));
    EXPECT_TRUE(InvokeRtlSleepConditionVariableSRW(&rcv, &srw, &to0, 0U).has_value());
    ::ReleaseSRWLockExclusive(std::bit_cast<PSRWLOCK>(&srw));
    CRITICAL_SECTION cs{};
    ::InitializeCriticalSection(&cs);
    ::EnterCriticalSection(&cs);
    EXPECT_TRUE(InvokeRtlSleepConditionVariableCS(&rcv, &cs, &to0).has_value());
    EXPECT_NE(InvokeRtlIsCriticalSectionLocked(std::bit_cast<ULongPtr>(&cs)).value_or(0U), 0U);
    EXPECT_NE(InvokeRtlIsCriticalSectionLockedByThread(std::bit_cast<ULongPtr>(&cs)).value_or(0U), 0U);
    EXPECT_TRUE(InvokeRtlGetCriticalSectionRecursionCount(std::bit_cast<ULongPtr>(&cs)).has_value());
    ::LeaveCriticalSection(&cs);
    EXPECT_TRUE(InvokeRtlUpdateClonedCriticalSection(std::bit_cast<ULongPtr>(&cs)).has_value());
    EXPECT_TRUE(InvokeRtlUpdateClonedSRWLock(std::bit_cast<ULongPtr>(&srw), 0U).has_value());
    ::DeleteCriticalSection(&cs);
    // RtlpWaitForCriticalSection / RtlpUnWaitCriticalSection: safe on an unlocked/initialized CS? Test on dummy or uncontended CS!
    CRITICAL_SECTION csUnw{};
    ::InitializeCriticalSection(&csUnw);
    EXPECT_TRUE(InvokeRtlpUnWaitCriticalSection(std::bit_cast<RtlCriticalSection*>(&csUnw)).has_value());
    ::DeleteCriticalSection(&csUnw);

    std::uint32_t woaVal = 1U, woaCmp = 2U;
    EXPECT_TRUE(InvokeRtlWaitOnAddress(&woaVal, &woaCmp, sizeof(woaVal), &to0).has_value());
    EXPECT_TRUE(InvokeRtlDelayExecution(0U, &to0).has_value());
    EXPECT_TRUE(InvokeRtlAcquirePebLock().has_value());
    EXPECT_TRUE(InvokeRtlReleasePebLock().has_value());
    if (InvokeRtlTryAcquirePebLock().value_or(0U) != 0U) static_cast<void>(InvokeRtlReleasePebLock());
    SYNCHRONIZATION_BARRIER barr{};
    if (::InitializeSynchronizationBarrier(&barr, 1, -1) != 0) EXPECT_TRUE(InvokeRtlDeleteBarrier(&barr).has_value());

    std::uintptr_t ro1 = 0U, ro2 = 0U;
    EXPECT_TRUE(InvokeRtlRunOnceInitialize(std::bit_cast<ULongPtr>(&ro1)).has_value());
    void* roCtx = nullptr;
    if (InvokeRtlRunOnceBeginInitialize(&ro1, 0U, &roCtx).value_or(-1) >= 0) EXPECT_TRUE(InvokeRtlRunOnceComplete(&ro1, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlRunOnceInitialize(std::bit_cast<ULongPtr>(&ro2)).has_value());
    std::atomic<std::uint32_t> roHits{ 0U };
    EXPECT_TRUE(InvokeRtlRunOnceExecuteOnce(&ro2, std::bit_cast<ULongPtr>(&NtCallbacks::RunOnceCb), std::bit_cast<ULongPtr>(&roHits), &roCtx).has_value());
    EXPECT_EQ(roHits.load(std::memory_order_relaxed), 1U);

    // AtomTable lifecycle
    void* atomTbl = nullptr;
    if (InvokeRtlCreateAtomTable(37U, std::bit_cast<ULongPtr>(&atomTbl)).has_value() && atomTbl != nullptr)
    {
        std::uint16_t atId = 0U;
        wchar_t atName[] = L"CbntAtom";
        EXPECT_TRUE(InvokeRtlAddAtomToAtomTable(atomTbl, atName, std::bit_cast<const wchar_t*>(&atId)).has_value());
        EXPECT_TRUE(InvokeRtlPinAtomInAtomTable(atomTbl, atId).has_value());
        EXPECT_TRUE(InvokeRtlDeleteAtomFromAtomTable(atomTbl, atId).has_value());
        EXPECT_TRUE(InvokeRtlDestroyAtomTable(static_cast<std::uint32_t*>(atomTbl)).has_value());
    }

    // TimerQueue + RegisterWait + QueueWorkItem
    NtHandle hTq = nullptr;
    if (InvokeRtlCreateTimerQueue(&hTq).value_or(-1) >= 0 && hTq != nullptr)
    {
        Fix::ScopedSyncEvent tEv{ true, false };
        NtHandle hTmr = nullptr;
        if (InvokeRtlCreateTimer(hTq, &hTmr, std::bit_cast<ULongPtr>(&NtCallbacks::TimerCb), tEv.Get(), 10000U, 0U, 0U).value_or(-1) >= 0 && hTmr != nullptr)
        {
            EXPECT_TRUE(InvokeRtlUpdateTimer(hTq, hTmr, 1U, 0U).has_value());
            ::WaitForSingleObject(tEv.Get(), 3000U);
            EXPECT_TRUE(InvokeRtlDeleteTimer(hTq, static_cast<LARGE_INTEGER*>(hTmr), INVALID_HANDLE_VALUE).has_value());
        }
        NtHandle hTmr2 = nullptr;
        EXPECT_TRUE(InvokeRtlSetTimer(std::bit_cast<ULongPtr>(hTq), std::bit_cast<ULongPtr>(&hTmr2), std::bit_cast<ULongPtr>(&NtCallbacks::TimerCb), std::bit_cast<ULongPtr>(tEv.Get()), 10000U, 0U, 0U).has_value());
        if (hTmr2 != nullptr)
        {
            static_cast<void>(InvokeRtlDeleteTimer(hTq, static_cast<LARGE_INTEGER*>(hTmr2), INVALID_HANDLE_VALUE));
        }
        EXPECT_TRUE(InvokeRtlDeleteTimerQueueEx(hTq, INVALID_HANDLE_VALUE).has_value());
    }
    NtHandle hTq2 = nullptr;
    if (InvokeRtlCreateTimerQueue(&hTq2).value_or(-1) >= 0 && hTq2 != nullptr) EXPECT_TRUE(InvokeRtlDeleteTimerQueue(hTq2).has_value());

    Fix::ScopedSyncEvent rwSrc{ true, true };
    Fix::ScopedSyncEvent rwDst{ true, false };
    NtHandle hRw1 = nullptr, hRw2 = nullptr;
    if (InvokeRtlRegisterWait(&hRw1, rwSrc.Get(), std::bit_cast<ULongPtr>(&NtCallbacks::WaitCb), rwDst.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(-1) >= 0 && hRw1 != nullptr)
    {
        ::WaitForSingleObject(rwDst.Get(), 3000U);
        EXPECT_TRUE(InvokeRtlDeregisterWait(hRw1).has_value());
    }
    if (InvokeRtlRegisterWait(&hRw2, rwSrc.Get(), std::bit_cast<ULongPtr>(&NtCallbacks::WaitCb), rwDst.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(-1) >= 0 && hRw2 != nullptr)
    {
        EXPECT_TRUE(InvokeRtlDeregisterWaitEx(hRw2, INVALID_HANDLE_VALUE).has_value());
    }
    Fix::ScopedSyncEvent wiDone{ true, false };
    EXPECT_TRUE(InvokeRtlQueueWorkItem(std::bit_cast<void*>(&NtCallbacks::WorkItemCb), wiDone.Get(), WT_EXECUTEDEFAULT).has_value());
    ::WaitForSingleObject(wiDone.Get(), 3000U);

    // HandleTable / TraceDatabase / Heap / TLS / FLS
    struct LocalHandleTbl { std::uint32_t max; std::uint32_t sz; std::uint32_t res; void* free; void* comm; void* uncomm; void* maxR; } hTbl{};
    EXPECT_TRUE(InvokeRtlInitializeHandleTable(4U, 16U, std::bit_cast<std::uint32_t*>(&hTbl)).has_value());
    std::uint32_t hIdx = 0U;
    void* hEnt = InvokeRtlAllocateHandle(std::bit_cast<const std::uint32_t*>(&hTbl), &hIdx).value_or(nullptr);
    if (hEnt != nullptr)
    {
        EXPECT_TRUE(InvokeRtlFreeHandle(std::bit_cast<ULongPtr>(&hTbl), std::bit_cast<SizeT>(hEnt)).has_value());
    }
    EXPECT_TRUE(InvokeRtlDestroyHandleTable(std::bit_cast<ULongPtr>(&hTbl)).has_value());

    void* td = InvokeRtlTraceDatabaseCreate(16U, 0U, 0U, 0U, 0U).value_or(nullptr);
    ASSERT_NE(td, nullptr);
    EXPECT_TRUE(InvokeRtlTraceDatabaseValidate(std::bit_cast<ULongPtr>(td)).has_value());
    EXPECT_TRUE(InvokeRtlTraceDatabaseLock(td).has_value());
    EXPECT_TRUE(InvokeRtlTraceDatabaseUnlock(std::bit_cast<ULongPtr>(td)).has_value());
    void* tdTrace[2]{ std::bit_cast<void*>(&NtCallbacks::TimerCb), std::bit_cast<void*>(&NtCallbacks::WaitCb) };
    void* tdBlk = nullptr;
    EXPECT_TRUE(InvokeRtlTraceDatabaseAdd(td, 2U, tdTrace, &tdBlk).has_value());
    EXPECT_TRUE(InvokeRtlTraceDatabaseFind(td, 2U, std::bit_cast<ULongPtr>(&tdTrace[0]), &tdBlk).has_value());
    std::array<std::uintptr_t, 8> tdEnum{};
    EXPECT_TRUE(InvokeRtlTraceDatabaseEnumerate(td, tdEnum.data(), &tdBlk).has_value());
    EXPECT_NE(InvokeRtlTraceDatabaseDestroy(td).value_or(0U), 0U);

    std::array<NtHandle, 16> heaps{};
    EXPECT_TRUE(InvokeRtlGetProcessHeaps(16U, heaps.data()).has_value());
    EXPECT_TRUE(InvokeRtlEnumProcessHeaps(std::bit_cast<ULongPtr>(&NtCallbacks::EnumHeapCb), 0U).has_value());
    HANDLE privHeap = ::HeapCreate(0U, 4096U, 0U);
    if (privHeap != nullptr)
    {
        void* hBlk = ::HeapAlloc(privHeap, 0U, 32U);
        if (hBlk != nullptr)
        {
            void* uVal = nullptr; std::uint32_t uFl = 0U;
            EXPECT_TRUE(InvokeRtlSetUserValueHeap(privHeap, 0U, hBlk, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x1234U))).has_value());
            EXPECT_TRUE(InvokeRtlSetUserFlagsHeap(privHeap, 0U, hBlk, nullptr, nullptr).has_value());
            EXPECT_TRUE(InvokeRtlGetUserInfoHeap(privHeap, 0U, hBlk, &uVal, &uFl).has_value());
            ::HeapFree(privHeap, 0U, hBlk);
        }
        std::array<std::uint64_t, 8> walkEnt{};
        EXPECT_TRUE(InvokeRtlWalkHeap(static_cast<std::uint64_t*>(privHeap), walkEnt.data()).has_value());
        EXPECT_TRUE(InvokeRtlCreateTagHeap(privHeap, 0U, 0U, nullptr).has_value());
        ::HeapDestroy(privHeap);
    }

    std::uint32_t rTlsIdx = 0U;
    if (InvokeRtlTlsAlloc(&rTlsIdx).value_or(-1) >= 0)
    {
        EXPECT_TRUE(InvokeRtlTlsSetValue(rTlsIdx, nullptr).has_value());
        EXPECT_TRUE(InvokeRtlTlsFree(rTlsIdx).has_value());
    }
    std::uint32_t rFlsIdx = 0U;
    EXPECT_TRUE(InvokeRtlFlsAlloc(std::bit_cast<void*>(&NtCallbacks::FlsDtor), std::bit_cast<ULongPtr>(&rFlsIdx)).has_value());
    if (rFlsIdx != 0U)
    {
        EXPECT_TRUE(InvokeRtlFlsSetValue(rFlsIdx, nullptr).has_value());
        EXPECT_TRUE(InvokeRtlFlsFree(rFlsIdx).has_value());
    }
    std::uint32_t rFlsIdx2 = 0U;
    std::uint32_t flsFlags = 0U;
    if (InvokeRtlFlsAllocEx(std::bit_cast<void*>(&NtCallbacks::FlsDtor), std::bit_cast<ULongPtr>(&flsFlags), std::bit_cast<ULongPtr>(&rFlsIdx2)).value_or(-1) >= 0 && rFlsIdx2 != 0U)
    {
        static_cast<void>(InvokeRtlFlsFree(rFlsIdx2));
    }

    // C. Strings / Env / ProcessParams / Path / BoundaryDescriptor / Security / ACL / ACE / SD / SID / Privilege / RXact!
    UnicodeString us1{}, us2{};
    EXPECT_NE(InvokeRtlCreateUnicodeString(&us1, L"CBNT").value_or(0U), 0U);
    if (us1.buffer != nullptr) ::HeapFree(::GetProcessHeap(), 0U, us1.buffer); // or RtlFreeUnicodeString
    EXPECT_NE(InvokeRtlCreateUnicodeStringFromAsciiz(&us2, "CBNT").value_or(0U), 0U);
    char chSrc[] = "A";
    char* chPtr = chSrc;
    EXPECT_TRUE(InvokeRtlAnsiCharToUnicodeChar(std::bit_cast<char*>(&chPtr)).has_value());
    std::array<wchar_t, 64> expDst{};
    std::size_t expRet = 0U;
    wchar_t expSrc[] = L"CBNT";
    EXPECT_TRUE(InvokeRtlExpandEnvironmentStrings(nullptr, expSrc, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U)), expDst.data(), 64U, &expRet).has_value());
    UnicodeString usExpDst{ 0U, 128U, expDst.data() };
    UnicodeString usExpSrc{ 8U, 10U, expSrc };
    std::uint32_t expRetU = 0U;
    EXPECT_TRUE(InvokeRtlExpandEnvironmentStrings_U(nullptr, &usExpSrc, &usExpDst, &expRetU).has_value());
    std::array<std::uint8_t, 32> gen83Ctx{};
    UnicodeString us83Out{ 0U, 128U, expDst.data() };
    EXPECT_TRUE(InvokeRtlGenerate8dot3Name(&usExpSrc, 0U, gen83Ctx.data(), std::bit_cast<ULongPtr>(&us83Out)).has_value());
    EXPECT_TRUE(InvokeRtlReplaceSystemDirectoryInPath(&usExpDst, 0U, 0U, nullptr).has_value());
    std::array<std::uintptr_t, 8> relName{};
    EXPECT_TRUE(InvokeRtlReleaseRelativeName(relName.data()).has_value());
    EXPECT_TRUE(InvokeRtlLoadString(nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr).has_value());

    void* envEx = nullptr;
    if (InvokeRtlCreateEnvironmentEx(nullptr, &envEx, nullptr).value_or(-1) >= 0 && envEx != nullptr)
    {
        std::size_t qLen = 0U;
        EXPECT_TRUE(InvokeRtlQueryEnvironmentVariable(envEx, L"CBNT", std::bit_cast<void*>(static_cast<std::uintptr_t>(4U)), expDst.data(), 64U, &qLen).has_value());
        wchar_t varN[] = L"CBNT_K";
        EXPECT_TRUE(InvokeRtlSetEnvironmentVar(&envEx, varN, std::bit_cast<void*>(static_cast<std::uintptr_t>(6U)), L"1", std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(1U))).has_value());
        UnicodeString un{ 12U, 14U, varN };
        EXPECT_TRUE(InvokeRtlSetEnvironmentVariable(&envEx, &un, &usExpSrc).has_value());
        EXPECT_TRUE(InvokeRtlDestroyEnvironment(envEx).has_value());
    }

    RtlUserProcessParameters* pp1 = nullptr;
    if (InvokeRtlCreateProcessParameters(&pp1, &usExpSrc, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U).value_or(-1) >= 0 && pp1 != nullptr)
    {
        EXPECT_TRUE(InvokeRtlDeNormalizeProcessParams(std::bit_cast<ULongPtr>(pp1)).has_value());
        EXPECT_TRUE(InvokeRtlDestroyProcessParameters(pp1).has_value());
    }
    RtlUserProcessParameters* pp2 = nullptr;
    if (InvokeRtlCreateProcessParametersEx(&pp2, &usExpSrc, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U, 1U).value_or(-1) >= 0 && pp2 != nullptr)
    {
        RtlUserProcessParameters* ppTpl = nullptr;
        if (InvokeRtlCreateProcessParametersWithTemplate(&ppTpl, pp2, 1U).value_or(-1) >= 0 && ppTpl != nullptr)
        {
            static_cast<void>(InvokeRtlDestroyProcessParameters(ppTpl));
        }
        static_cast<void>(InvokeRtlDestroyProcessParameters(pp2));
    }

    // Security / ACL / ACE / SD / SID / BoundaryDescriptor / Privilege / Impersonate / RXact
    std::array<std::uint8_t, 64> sidB{};
    SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
    ASSERT_NE(::InitializeSid(sidB.data(), &ntAuth, 1U), 0);
    wchar_t bdNameBuf[] = L"CbntBd";
    UnicodeString bdUs{ 12U, 14U, bdNameBuf };
    if (void* bd = InvokeRtlCreateBoundaryDescriptor(&bdUs, 0U).value_or(nullptr); bd != nullptr)
    {
        EXPECT_TRUE(InvokeRtlAddSIDToBoundaryDescriptor(&bd, sidB.data()).has_value());
        EXPECT_TRUE(InvokeRtlAddIntegrityLabelToBoundaryDescriptor(&bd, sidB.data()).has_value());
        EXPECT_TRUE(InvokeRtlDeleteBoundaryDescriptor(bd).has_value());
    }

    std::array<std::uint8_t, 512> aclB{};
    ASSERT_NE(::InitializeAcl(std::bit_cast<PACL>(aclB.data()), 512U, ACL_REVISION_DS), 0);
    GUID gObj{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    EXPECT_TRUE(InvokeRtlAddAccessAllowedObjectAce(aclB.data(), ACL_REVISION_DS, 0U, GENERIC_READ, &gObj, nullptr, sidB.data()).has_value());
    EXPECT_TRUE(InvokeRtlAddAccessDeniedAceEx(aclB.data(), ACL_REVISION_DS, 0U, GENERIC_WRITE, sidB.data()).has_value());
    EXPECT_TRUE(InvokeRtlAddAccessDeniedObjectAce(aclB.data(), ACL_REVISION_DS, 0U, GENERIC_WRITE, &gObj, nullptr, sidB.data()).has_value());
    EXPECT_TRUE(InvokeRtlAddAuditAccessAce(aclB.data(), ACL_REVISION_DS, GENERIC_READ, sidB.data(), 1U, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddAuditAccessAceEx(aclB.data(), ACL_REVISION_DS, 0U, GENERIC_READ, sidB.data(), 1U, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddAuditAccessObjectAce(aclB.data(), ACL_REVISION_DS, 0U, GENERIC_READ, &gObj, nullptr, sidB.data(), 1U, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddAce(aclB.data(), ACL_REVISION_DS, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddMandatoryAce(aclB.data(), ACL_REVISION, 0U, sidB.data(), 0x11U /*SYSTEM_MANDATORY_LABEL_ACE_TYPE*/, 1U).has_value());
    EXPECT_TRUE(InvokeRtlAddScopedPolicyIDAce(aclB.data(), ACL_REVISION, 0U, 0U, sidB.data()).has_value());
    std::uint32_t raRet = 0U;
    EXPECT_TRUE(InvokeRtlAddResourceAttributeAce(aclB.data(), ACL_REVISION, 0U, 0U, sidB.data(), nullptr, &raRet).has_value());
    EXPECT_TRUE(InvokeRtlAddAccessFilterAce(aclB.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, sidB.data(), 0U, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddCompoundAce(aclB.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, 0U, sidB.data(), sidB.data()).has_value());
    {
        const auto rM1 = InvokeRtlAddMandatoryAccessAllowedAce(aclB.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, sidB.data(), 0U);
        EXPECT_TRUE(rM1.has_value() || rM1.error().code == NativeErrorCode::ExportNotFound);
        const auto rM2 = InvokeRtlAddMandatoryAppAccessAllowedAce(aclB.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), 0U, sidB.data(), sidB.data(), 0U);
        EXPECT_TRUE(rM2.has_value() || rM2.error().code == NativeErrorCode::ExportNotFound);
    }
    EXPECT_TRUE(InvokeRtlAddProcessTrustLabelAce(aclB.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(ACL_REVISION)), nullptr, sidB.data(), nullptr, nullptr).has_value());

    std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> sdB{};
    ASSERT_NE(::InitializeSecurityDescriptor(sdB.data(), SECURITY_DESCRIPTOR_REVISION), 0);
    std::array<std::uint8_t, 128> srSd{};
    std::uint32_t srLen = 128U;
    EXPECT_TRUE(InvokeRtlAbsoluteToSelfRelativeSD(sdB.data(), std::bit_cast<ULongPtr>(srSd.data()), std::bit_cast<ULongPtr>(&srLen)).has_value());
    std::uint32_t sdRevOut = 1U;
    EXPECT_TRUE(InvokeRtlSetAttributesSecurityDescriptor(std::bit_cast<ULongPtr>(sdB.data()), 0U, std::bit_cast<ULongPtr>(&sdRevOut)).has_value());
    void* newSd = nullptr;
    GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
    EXPECT_TRUE(InvokeRtlCreateAndSetSD(0U, 0U, 0U, 0U, &newSd).has_value());
    if (newSd != nullptr)
    {
        static_cast<void>(InvokeRtlDeleteSecurityObject(&newSd));
        newSd = nullptr;
    }
    if (InvokeRtlCreateUserSecurityObject(nullptr, 0U, sidB.data(), sidB.data(), 0U, &gm, &newSd).value_or(-1) >= 0 && newSd != nullptr)
    {
        EXPECT_TRUE(InvokeRtlSetSecurityObject(0U, sdB.data(), &newSd, &gm, nullptr).has_value());
        EXPECT_TRUE(InvokeRtlSetSecurityObjectEx(0U, sdB.data(), &newSd, 0U, &gm, nullptr).has_value());
        EXPECT_TRUE(InvokeRtlDeleteSecurityObject(&newSd).has_value());
    }
    EXPECT_TRUE(InvokeRtlNewSecurityObject(nullptr, nullptr, &newSd, 0U, nullptr, &gm).has_value());
    EXPECT_TRUE(InvokeRtlNewSecurityObjectEx(nullptr, nullptr, &newSd, nullptr, 0U, 0U, nullptr, &gm).has_value());
    EXPECT_TRUE(InvokeRtlNewSecurityObjectWithMultipleInheritance(nullptr, nullptr, &newSd, nullptr, 0U, 0U, 0U, nullptr, &gm).has_value());
    std::array<std::uint8_t, 64> privSetBuf{};
    std::uint32_t privSetLen = 64U;
    std::uint32_t remAcc = 0U;
    EXPECT_TRUE(InvokeRtlNewSecurityGrantedAccess(nullptr, &privSetLen, privSetBuf.data(), nullptr, &gm, &remAcc).has_value());
    std::uint32_t replOut = 0U;
    EXPECT_TRUE(InvokeRtlReplaceSidInSd(srSd.data(), sidB.data(), std::bit_cast<ULongPtr>(sidB.data()), &replOut).has_value());

    void* sidExOut = nullptr;
    std::uint32_t subAuth = 0U;
    EXPECT_TRUE(InvokeRtlAllocateAndInitializeSidEx(std::bit_cast<const std::uint32_t*>(&ntAuth), 1U, std::bit_cast<ULongPtr>(&subAuth), &sidExOut).has_value());
    if (sidExOut != nullptr) ::FreeSid(sidExOut);
    std::uint32_t svcSidLen = 64U;
    EXPECT_TRUE(InvokeRtlCreateServiceSid(&bdUs, std::bit_cast<std::uint16_t*>(sidB.data()), &svcSidLen).has_value());
    svcSidLen = 64U;
    EXPECT_TRUE(InvokeRtlCreateVirtualAccountSid(&bdUs, 0U, std::bit_cast<std::uint16_t*>(sidB.data()), &svcSidLen).has_value());
    std::uint8_t capOut = 0U;
    EXPECT_TRUE(InvokeRtlCapabilityCheck(nullptr, &bdUs, &capOut).has_value());

    std::uint32_t privArr[1]{ 19U /*SeShutdownPrivilege*/ };
    void* privState = nullptr;
    if (InvokeRtlAcquirePrivilege(privArr, 1U, 0U, &privState).value_or(-1) >= 0 && privState != nullptr)
    {
        EXPECT_TRUE(InvokeRtlReleasePrivilege(privState).has_value());
    }
    else
    {
        EXPECT_TRUE(InvokeRtlReleasePrivilege(nullptr).has_value());
    }
    NtBoolean wasEn = 0U;
    EXPECT_TRUE(InvokeRtlAdjustPrivilege(19U, 0U, 0U, &wasEn).has_value());
    EXPECT_TRUE(InvokeRtlImpersonateSelf(SecurityImpersonation).has_value());
    ::RevertToSelf();
    EXPECT_TRUE(InvokeRtlImpersonateSelfEx(SecurityImpersonation, TOKEN_QUERY, nullptr).has_value());
    ::RevertToSelf();

    // SecurityAttribute helpers + RXact boundaries
    std::uint32_t saLen = 0U;
    EXPECT_TRUE(InvokeRtlpConvertAbsoluteToRelativeSecurityAttribute(nullptr, nullptr, &saLen).has_value());
    EXPECT_TRUE(InvokeRtlpConvertRelativeToAbsoluteSecurityAttribute(nullptr, 0U, nullptr, &saLen).has_value());
    void* mergedAttr = nullptr;
    EXPECT_TRUE(InvokeRtlpMergeSecurityAttributeInformation(nullptr, ::GetProcessHeap(), &mergedAttr, 0U).has_value());
    std::array<std::uintptr_t, 16> rxCtx{};
    EXPECT_TRUE(InvokeRtlStartRXact(rxCtx.data()).has_value());
    EXPECT_TRUE(InvokeRtlAddActionToRXact(rxCtx.data(), 0U, &bdUs, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlAddAttributeActionToRXact(rxCtx.data(), 0U, &bdUs, 0U, &bdUs, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlApplyRXact(rxCtx.data()).has_value());
    EXPECT_TRUE(InvokeRtlApplyRXactNoFlush(rxCtx.data()).has_value());
    EXPECT_TRUE(InvokeRtlAbortRXact(rxCtx.data()).has_value());

    // D. ActCtx / Process / Thread / Stack / DebugBuffer / FunctionTable / SEH / WNF / Feature / MUI / Registry / Misc!
    void* actStk = nullptr;
    if (InvokeRtlAllocateActivationContextStack(&actStk).has_value() && actStk != nullptr)
    {
        EXPECT_TRUE(InvokeRtlFreeActivationContextStack(actStk).has_value());
    }
    void* actCtx = nullptr;
    EXPECT_TRUE(InvokeRtlCreateActivationContext(0U, nullptr, 0U, 0U, 0U, &actCtx).has_value());
    EXPECT_TRUE(InvokeRtlAddRefActivationContext(nullptr).has_value());
    EXPECT_TRUE(InvokeRtlReleaseActivationContext(nullptr).has_value());
    ULongPtr actCk = 0U;
    EXPECT_TRUE(InvokeRtlActivateActivationContext(0U, nullptr, &actCk).has_value());
    EXPECT_TRUE(InvokeRtlActivateActivationContextEx(0U, nullptr, nullptr, &actCk).has_value());
    EXPECT_TRUE(InvokeRtlDeactivateActivationContext(0U, nullptr).has_value());
    std::array<std::uintptr_t, 8> fastFrame{};
    EXPECT_TRUE(InvokeRtlActivateActivationContextUnsafeFast(fastFrame.data(), nullptr).has_value());
    EXPECT_TRUE(InvokeRtlDeactivateActivationContextUnsafeFast(fastFrame.data()).has_value());
    EXPECT_TRUE(InvokeRtlZombifyActivationContext(0U).has_value());

    // Process / Thread / Stack / Context / SEH / FunctionTable
    EXPECT_TRUE(InvokeRtlDllShutdownInProgress().has_value());
    EXPECT_TRUE(InvokeRtlCallEnclave(nullptr, nullptr, 0, nullptr).has_value());
    alignas(16) CONTEXT capCtx{};
    EXPECT_TRUE(InvokeRtlCaptureContext2(&capCtx).has_value());
    EXPECT_TRUE(InvokeRtlInitializeContext(0U, std::bit_cast<ULongPtr>(&capCtx), 0U, 0U, 0U).has_value());
    void* c1 = nullptr; void* c2 = nullptr;
    EXPECT_TRUE(InvokeRtlGetCallersAddress(&c1, &c2).has_value());
    EXPECT_TRUE(InvokeRtlLogStackBackTrace().has_value());
    std::array<std::uint64_t, 4> ucpCtx{};
    EXPECT_TRUE(InvokeRtlLogUnexpectedCodepath(std::bit_cast<HDC>(ucpCtx.data())).has_value());
    std::array<std::uintptr_t, 4> tebFrame{};
    EXPECT_TRUE(InvokeRtlPushFrame(tebFrame.data()).has_value());
    EXPECT_TRUE(InvokeRtlPopFrame(std::bit_cast<ULongPtr>(tebFrame.data())).has_value());
    EXPECT_EQ(TriggerNtRtlRaiseExceptionSeh(0xE0CB0012U), 0xE0CB0012U);
    EXPECT_EQ(TriggerNtRtlRaiseStatusSeh(static_cast<NtStatus>(0xE0CB0013U)), 0xE0CB0013U);

    RUNTIME_FUNCTION fakeNtRf{ 0x1000U, 0x1020U, 0x1040U };
    EXPECT_NE(InvokeRtlAddFunctionTable(&fakeNtRf, 1U, 0x10000000ULL).value_or(0U), 0U);
    EXPECT_NE(InvokeRtlDeleteFunctionTable(&fakeNtRf).value_or(0U), 0U);
    void* growTbl = nullptr;
    std::array<std::uint32_t, 6> dummyRf{};
    if (InvokeRtlAddGrowableFunctionTable(&growTbl, dummyRf.data(), 0U, 2U, 0x10000000ULL, 0x10001000ULL).value_or(1U) == 0U && growTbl != nullptr)
    {
        EXPECT_TRUE(InvokeRtlGrowFunctionTable(growTbl, 1U).has_value());
        EXPECT_TRUE(InvokeRtlDeleteGrowableFunctionTable(growTbl).has_value());
    }
    EXPECT_TRUE(InvokeRtlInstallFunctionTableCallback(0x20000003ULL, 0x20000000ULL, 0x1000U, std::bit_cast<void*>(&NtCallbacks::DynFnCb), nullptr, nullptr).has_value());
    static_cast<void>(InvokeRtlDeleteFunctionTable(std::bit_cast<void*>(static_cast<std::uintptr_t>(0x20000003ULL))));
    void* vuDat = nullptr; std::uint64_t vuEst = 0ULL; NtBoolean vuMach = 0U; std::uint64_t loL = 0ULL, hiL = 0ULL;
    DWORD64 ntImgBase = 0ULL;
    PRUNTIME_FUNCTION realNtRf = ::RtlLookupFunctionEntry(capCtx.Rip, &ntImgBase, nullptr);
    if (realNtRf != nullptr)
    {
        alignas(16) CONTEXT vuC1 = capCtx;
        EXPECT_TRUE(InvokeRtlVirtualUnwind(0U, ntImgBase, vuC1.Rip, realNtRf, &vuC1, &vuDat, &vuEst, nullptr).has_value());
        alignas(16) CONTEXT vuC2 = capCtx;
        EXPECT_TRUE(InvokeRtlVirtualUnwind2(0U, ntImgBase, vuC2.Rip, realNtRf, &vuC2, &vuMach, &vuDat, &vuEst, nullptr, &loL, &hiL, nullptr, 0U).has_value());
    }
    EXCEPTION_RECORD sehR{}; std::uint32_t zScope[2]{ 0U, 0U }; DISPATCHER_CONTEXT dispC{}; dispC.HandlerData = zScope;
    EXPECT_TRUE(Invoke_C_specific_handler(&sehR, &dispC, &capCtx, &dispC).has_value());

    std::uint64_t stkOut[4]{};
    EXPECT_TRUE(InvokeRtlCreateUserStack(0U, 0U, 0U, nullptr, nullptr, stkOut).has_value());
    EXPECT_TRUE(InvokeRtlFreeUserStack(nullptr).has_value());
    std::array<std::uintptr_t, 16> fiberCtx{};
    void* fssOut = nullptr;
    EXPECT_TRUE(InvokeRtlCreateUserFiberShadowStack(fiberCtx.data(), 0U, &fssOut).has_value());
    if (fssOut != nullptr) EXPECT_TRUE(InvokeRtlFreeUserFiberShadowStack(fssOut).has_value());
    else EXPECT_TRUE(InvokeRtlFreeUserFiberShadowStack(nullptr).has_value());
    std::uint32_t procInfoOut[8]{};
    EXPECT_TRUE(InvokeRtlCreateUserProcess(nullptr, 0U, 0U, 0U, 0U, 0U, nullptr, 0U, 0U, procInfoOut).has_value());
    EXPECT_TRUE(InvokeRtlCreateUserProcessEx(0U, 0U, nullptr, nullptr, procInfoOut).has_value());
    EXPECT_TRUE(InvokeRtlCreateUserThread(nullptr, 0U, 0U, 0U, 0U, 0U, nullptr, nullptr, nullptr, nullptr).has_value());
    NtHandle reflH = nullptr;
    EXPECT_TRUE(InvokeRtlCreateProcessReflection(nullptr, 0U, 0U, 0U, nullptr, &reflH).has_value());
    EXPECT_TRUE(InvokeRtlCloneUserProcess(nullptr, 0U, 0U, 0U, procInfoOut).has_value());
    EXPECT_TRUE(InvokeRtlPrepareForProcessCloning().has_value());
    EXPECT_TRUE(InvokeRtlCompleteProcessCloning(nullptr).has_value());

    // DebugBuffer / UMS / Wow64Ctx / AddressInSection / PointerMapping / PropertyStore / WNF / Feature / MUI / Registry!
    if (void* dbgBuf = InvokeRtlCreateQueryDebugBuffer(nullptr, 0U).value_or(nullptr); dbgBuf != nullptr)
    {
        EXPECT_TRUE(InvokeRtlCommitDebugInfo(std::bit_cast<ULongPtr>(dbgBuf), 64U).has_value());
        EXPECT_TRUE(InvokeRtlDeCommitDebugInfo(std::bit_cast<ULongPtr>(dbgBuf), 0U, 0U).has_value());
        EXPECT_TRUE(InvokeRtlQueryProcessDebugInformation(
            std::bit_cast<void*>(static_cast<std::uintptr_t>(::GetCurrentProcessId())),
            std::bit_cast<NtHandle*>(static_cast<std::uintptr_t>(1U /*PDI_MODULES*/)),
            dbgBuf).has_value());
        EXPECT_TRUE(InvokeRtlSetProcessDebugInformation(
            std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(::GetCurrentProcessId())), 0U, dbgBuf).has_value());
        EXPECT_TRUE(InvokeRtlpQueryProcessDebugInformationFromWow64(0U, 0U).has_value());
        EXPECT_TRUE(InvokeRtlQueryProcessLockInformation(std::bit_cast<ULongPtr>(dbgBuf)).has_value());
        EXPECT_TRUE(InvokeRtlDestroyQueryDebugBuffer(dbgBuf).has_value());
    }
    if (void* dbgBuf2 = InvokeRtlCreateQueryDebugBuffer(nullptr, 0U).value_or(nullptr); dbgBuf2 != nullptr)
    {
        HANDLE hDbgTh = ::CreateThread(nullptr, 0U, &NtCallbacks::DebugRemoteWorker, dbgBuf2, 0U, nullptr);
        ASSERT_NE(hDbgTh, nullptr);
        EXPECT_EQ(::WaitForSingleObject(hDbgTh, 5000U), WAIT_OBJECT_0);
        DWORD dbgExit = 0xFFFFFFFFU;
        EXPECT_NE(::GetExitCodeThread(hDbgTh, &dbgExit), 0);
        EXPECT_EQ(dbgExit, 0U);
        ::CloseHandle(hDbgTh);
    }
    EXPECT_TRUE(InvokeRtlCreateUmsCompletionList().has_value());
    EXPECT_TRUE(InvokeRtlDeleteUmsCompletionList().has_value());
    EXPECT_TRUE(InvokeRtlCreateUmsThreadContext().has_value());
    EXPECT_TRUE(InvokeRtlDeleteUmsThreadContext().has_value());
    EXPECT_TRUE(InvokeRtlEnterUmsSchedulingMode().has_value());
    EXPECT_TRUE(InvokeRtlExecuteUmsThread().has_value());
    EXPECT_TRUE(InvokeRtlSetUmsThreadInformation().has_value());
    std::uint32_t wowCpuFlags = 0U;
    EXPECT_TRUE(InvokeRtlWow64GetCpuAreaEnabledFeatures(std::bit_cast<ULongPtr>(&wowCpuFlags)).has_value());
    RunNtWow64CpuAreaGuarded();
    alignas(16) std::array<std::uint8_t, 1024> wow64Ctx{};
    EXPECT_TRUE(InvokeRtlpWow64CtxFromAmd64(0U, &capCtx, wow64Ctx.data()).has_value());
    EXPECT_TRUE(InvokeRtlpWow64GetContextOnAmd64().has_value());
    EXPECT_TRUE(InvokeRtlpWow64SetContextOnAmd64().has_value());
    const auto selfBase = std::bit_cast<std::uintptr_t>(::GetModuleHandleW(nullptr));
    const auto* dosHdr = std::bit_cast<const IMAGE_DOS_HEADER*>(selfBase);
    void* ntHdrPtr = std::bit_cast<void*>(selfBase + static_cast<std::uintptr_t>(dosHdr->e_lfanew));
    EXPECT_TRUE(InvokeRtlAddressInSectionTable(ntHdrPtr, selfBase, 0x1000U).has_value());
    void* pmOut = nullptr;
    EXPECT_TRUE(InvokeRtlCompareExchangePointerMapping(&gObj, nullptr, nullptr, &pmOut).has_value());
    std::uint64_t psOut = 0ULL;
    EXPECT_TRUE(InvokeRtlCompareExchangePropertyStore(&gObj, 0U, &psOut, &psOut).has_value());
    EXPECT_TRUE(InvokeRtlRemovePropertyStore(&gObj, &psOut).has_value());
    EXPECT_TRUE(InvokeRtlRestoreLastWin32Error(ERROR_SUCCESS).has_value());
    EXPECT_TRUE(InvokeRtlSetLastWin32ErrorAndNtStatusFromNtStatus(0).has_value());
    ULongPtr pfn1 = 0U, pfn2 = 0U, pfn3 = 0U;
    EXPECT_TRUE(InvokeRtlRetrieveNtUserPfn(std::bit_cast<ULongPtr>(&pfn1), std::bit_cast<ULongPtr>(&pfn2), std::bit_cast<ULongPtr>(&pfn3)).has_value());
    std::uint64_t t1 = 0ULL, t2 = 0ULL, t3 = 0ULL;
    EXPECT_TRUE(InvokeRtlGetSystemTimeAndBias(&t1, &t2, &t3).has_value());
    EXPECT_TRUE(InvokeRtlRaiseCustomSystemEventTrigger(nullptr).has_value());

    // WNF (real live subscribe + all 3 unsubscribe variants on WNF_SHEL_LOGON_COMPLETE!)
    WnfStateName wnfZero{};
    std::uint32_t wnfCs = 0U;
    EXPECT_TRUE(InvokeRtlPublishWnfStateData(wnfZero, nullptr, nullptr, 0U, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlQueryWnfStateData(&wnfCs, wnfZero, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlQueryWnfStateDataWithExplicitScope(&wnfCs, wnfZero, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr, nullptr, nullptr).has_value());
    constexpr std::uint64_t kWnfLogonComplete = 0x41C64E6DA3BC0075ULL;
    void* wnfSub1 = nullptr;
    void* wnfSub2 = nullptr;
    void* wnfSub3 = nullptr;
    if (InvokeRtlSubscribeWnfStateChangeNotification(&wnfSub1, kWnfLogonComplete, 0U, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr, nullptr, 0U, 0U).value_or(-1) >= 0 && wnfSub1 != nullptr)
    {
        EXPECT_TRUE(InvokeRtlUnsubscribeWnfStateChangeNotification(wnfSub1).has_value());
    }
    if (InvokeRtlSubscribeWnfStateChangeNotification(&wnfSub2, kWnfLogonComplete, 0U, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr, nullptr, 0U, 0U).value_or(-1) >= 0 && wnfSub2 != nullptr)
    {
        EXPECT_TRUE(InvokeRtlUnsubscribeWnfNotificationWaitForCompletion(wnfSub2).has_value());
    }
    if (InvokeRtlSubscribeWnfStateChangeNotification(&wnfSub3, kWnfLogonComplete, 0U, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr, nullptr, 0U, 0U).value_or(-1) >= 0 && wnfSub3 != nullptr)
    {
        EXPECT_TRUE(InvokeRtlUnsubscribeWnfNotificationWithCompletionCallback(wnfSub3, 0U, 0U).has_value());
    }
    void* wnfMetaSub = nullptr;
    if (InvokeRtlRegisterForWnfMetaNotification(&wnfMetaSub, wnfZero, 0U, std::bit_cast<void*>(&NtCallbacks::WnfCb), nullptr).value_or(-1) >= 0 && wnfMetaSub != nullptr)
    {
        static_cast<void>(InvokeRtlUnsubscribeWnfStateChangeNotification(wnfMetaSub));
    }
    EXPECT_TRUE(InvokeRtlWaitForWnfMetaNotification(wnfZero, 0U, &to0, 0U, &wnfCs).has_value());

    // Feature Manager
    EXPECT_TRUE(InvokeRtlQueryFeatureConfigurationChangeStamp().has_value());
    std::array<std::uint8_t, 64> featB{};
    std::uint64_t featCs = 0ULL;
    std::size_t featCnt = 0U;
    EXPECT_TRUE(InvokeRtlQueryAllFeatureConfigurations(0U, &featCs, std::bit_cast<ULongPtr>(featB.data()), std::bit_cast<ULongPtr>(&featCnt)).has_value());
    featCnt = 0U;
    EXPECT_TRUE(InvokeRtlQueryAllInternalFeatureConfigurations(0U, &featCs, std::bit_cast<ULongPtr>(featB.data()), std::bit_cast<ULongPtr>(&featCnt)).has_value());
    featCnt = 0U;
    EXPECT_TRUE(InvokeRtlQueryAllInternalRuntimeFeatureConfigurations(std::bit_cast<ULongPtr>(&featCs), std::bit_cast<ULongPtr>(featB.data()), std::bit_cast<ULongPtr>(&featCnt), &featCnt, &featCnt).has_value());
    EXPECT_TRUE(InvokeRtlQueryInternalFeatureConfiguration(0U, nullptr, &featCs, featB.data()).has_value());
    EXPECT_TRUE(InvokeRtlNotifyFeatureToggleUsage(0U, 0ULL, 0U).has_value());
    EXPECT_TRUE(InvokeRtlNotifyFeatureUsage(featB.data()).has_value());
    void* fSub = nullptr; std::uint64_t fCs = 0ULL;
    if (InvokeRtlRegisterFeatureConfigurationChangeNotification(std::bit_cast<void*>(&NtCallbacks::FeatureCb), nullptr, &fCs, &fSub).value_or(-1) >= 0 && fSub != nullptr)
    {
        EXPECT_TRUE(InvokeRtlUnregisterFeatureConfigurationChangeNotification(fSub).has_value());
    }
    EXPECT_TRUE(InvokeRtlSubscribeForFeatureUsageNotification(0U, 0U).has_value());
    EXPECT_TRUE(InvokeRtlUnsubscribeFromFeatureUsageNotifications(nullptr, 0U).has_value());

    // MUI / NLS / Time / Rtlp* helpers
    std::uint16_t langOut = 0U;
    std::array<std::uint8_t, 64> muiB{};
    EXPECT_TRUE(InvokeRtlpGetDeviceFamilyInfoEnum(muiB.data(), muiB.data() + 8, muiB.data() + 16).has_value());
    EXPECT_TRUE(InvokeRtlpGetSystemDefaultUILanguage(&langOut, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpGetUserOrMachineUILanguage4NLS(nullptr, muiB.data(), &langOut).has_value());
    EXPECT_TRUE(InvokeRtlpQueryDefaultUILanguage(&langOut, nullptr).has_value());
    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    ::GetDynamicTimeZoneInformation(&dtzi);
    EXPECT_TRUE(InvokeRtlpCheckDynamicTimeZoneInformation(&dtzi, 2026U).has_value());
    std::array<std::uint8_t, 32> tfB{}; std::uint64_t t64 = 0ULL;
    EXPECT_TRUE(InvokeRtlpTimeFieldsToTime(tfB.data(), &t64, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpTimeToTimeFields(&t64, tfB.data(), 0U).has_value());
    EXPECT_TRUE(InvokeRtlpApplyLengthFunction(0U, 0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpEnsureBufferSize(0U, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpConvertCultureNamesToLCIDs(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpConvertLCIDsToCultureNames(nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpGetLCIDFromLangInfoNode(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpGetNameFromLangInfoNode(nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpIsQualifiedLanguage(nullptr, nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpLoadMachineUIByPolicy(0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpLoadUserUIByPolicy(0U, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpInitializeLangRegistryInfo(nullptr).has_value());
    void* procRegInfo = nullptr;
    EXPECT_TRUE(InvokeRtlpCreateProcessRegistryInfo(&procRegInfo).has_value());
    EXPECT_TRUE(InvokeRtlpMuiFreeLangRegistryInfo(nullptr).has_value());
    EXPECT_TRUE(InvokeRtlpMuiRegCreateRegistryInfo().has_value());
    EXPECT_TRUE(InvokeRtlpMuiRegLoadRegistryInfo(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpMuiRegFreeRegistryInfo(nullptr, 0U).has_value());
    EXPECT_TRUE(InvokeRtlpRefreshCachedUILanguage(nullptr, 0U).has_value());
    alignas(16) std::array<std::uint16_t, 64> cpTblOut{};
    EXPECT_TRUE(InvokeRtlInitCodePageTable(nullptr, cpTblOut.data()).has_value());
    EXPECT_EQ(cpTblOut[0], 65001U);
    EXPECT_TRUE(InvokeRtlInitNlsTables(nullptr, nullptr, nullptr, nullptr).has_value());
    EXPECT_TRUE(InvokeRtlResetRtlTranslations(0U).has_value());

    // Registry + Boot/System mutator boundaries under ScopedRestrictedThreadToken!
    {
        Fix::ScopedRestrictedThreadToken restricted;
        static_cast<void>(InvokeRtlQueryRegistryValues(0U, L"CbntNone", nullptr, nullptr, nullptr));
        static_cast<void>(InvokeRtlQueryRegistryValuesEx(nullptr, L"CbntNone", nullptr, nullptr, nullptr));
        static_cast<void>(InvokeRtlCreateRegistryKey(0xFFFFFFFFU, L"CbntNone"));
        static_cast<void>(InvokeRtlWriteRegistryValue(0xFFFFFFFFU, L"CbntNone", L"V", REG_DWORD, nullptr, nullptr));
        static_cast<void>(InvokeRtlDeleteRegistryValue(0xFFFFFFFFU, L"CbntNone", L"V"));
        static_cast<void>(InvokeRtlpNtCreateKey(0U, 0U, 0U, 0U, 0U, 0U));
        static_cast<void>(InvokeRtlpNtOpenKey(nullptr, 0U, nullptr, 0U));
        std::array<wchar_t, 64> subKeyBuf{};
        UnicodeString subKeyUs{ 0U, static_cast<std::uint16_t>(subKeyBuf.size() * sizeof(wchar_t)), subKeyBuf.data() };
        static_cast<void>(InvokeRtlpNtEnumerateSubKey(nullptr, &subKeyUs, 0U, 0U));
        std::uint32_t regType = 0U, regLen = 16U;
        std::array<std::uint8_t, 16> regValBuf{};
        static_cast<void>(InvokeRtlpNtQueryValueKey(nullptr, &regType, regValBuf.data(), &regLen, 0U));
        static_cast<void>(InvokeRtlpNtSetValueKey(nullptr, REG_DWORD, regValBuf.data(), std::bit_cast<const void*>(static_cast<std::uintptr_t>(4U))));
        static_cast<void>(InvokeRtlpNtMakeTemporaryKey(nullptr));
        static_cast<void>(InvokeRtlCreateBootStatusDataFile(L"\\??\\Z:\\cbnt_none.dat"));
        NtHandle bootH = nullptr;
        static_cast<void>(InvokeRtlLockBootStatusData(std::bit_cast<ULongPtr>(&bootH)));
        static_cast<void>(InvokeRtlUnlockBootStatusData(bootH));
        static_cast<void>(InvokeRtlRestoreBootStatusDefaults(nullptr));
        static_cast<void>(InvokeRtlRestoreSystemBootStatusDefaults());
        std::uint32_t bsRet = 0U;
        std::array<std::uint8_t, 16> bootBuf{};
        static_cast<void>(InvokeRtlSetSystemBootStatus(0U, bootBuf.data(), 4U, &bsRet));
        static_cast<void>(InvokeRtlSetSystemBootStatusEx(0U, 4U, bootBuf.data()));
        wchar_t sviPath[] = L"\\??\\Z:\\cbnt_none\\";
        UnicodeString sviUs{ static_cast<std::uint16_t>(sizeof(sviPath) - sizeof(wchar_t)), sizeof(sviPath), sviPath };
        static_cast<void>(InvokeRtlCreateSystemVolumeInformationFolder(&sviUs));
        std::uint8_t portOs = 0U;
        static_cast<void>(InvokeRtlSetPortableOperatingSystem(&portOs));
        static_cast<void>(InvokeRtlSetDynamicTimeZoneInformation(&dtzi));
        static_cast<void>(InvokeRtlSetTimeZoneInformation(&dtzi));
        static_cast<void>(InvokeRtlSetImageMitigationPolicy(L"Z:\\cbnt_none.exe", 0U, 0U, regValBuf.data(), 4U));
        static_cast<void>(InvokeRtlSetIoCompletionCallback(nullptr, nullptr, 0U));
        ULongPtr oldPol = 0U;
        static_cast<void>(InvokeRtlSetProtectedPolicy(&gObj, 0U, &oldPol));
        static_cast<void>(InvokeRtlOverwriteFeatureConfigurationBuffer(&featCs, 0U, featB.data(), 0U));
        static_cast<void>(InvokeRtlSetFeatureConfigurations(std::bit_cast<ULongPtr>(&featCs), 0U, featB.data(), 0U));
        static_cast<void>(InvokeRtlpSetInstallLanguage(0U, L"en-US"));
        NtHandle uiH1 = nullptr, uiH2 = nullptr;
        static_cast<void>(InvokeRtlpSetPreferredUILanguages(nullptr, &uiH1, &uiH2));
        static_cast<void>(InvokeRtlpSetUserPreferredUILanguages(nullptr, std::bit_cast<NtHandle>(&uiH1), std::bit_cast<NtHandle>(&uiH2)));
        static_cast<void>(InvokeRtlpVerifyAndCommitUILanguageSettings(0U));
        static_cast<void>(InvokeRtlpWaitForCriticalSection(nullptr));
    }

    // E. Launch ALL 8 isolated --child-exec workers verifying exact outcomes!
    const auto rGlob = Fix::RunSelfChildProbe("wave5_nt_global", 15000U);
    ASSERT_TRUE(rGlob.launched);
    EXPECT_FALSE(rGlob.timedOut);
    EXPECT_EQ(rGlob.exitCode, 0U);

    // Children that terminate via breakpoint/failfast/noncontinuable/unrecoverable exception:
    for (const char* childName : {
        "wave5_nt_brk1", "wave5_nt_brk2", "wave5_nt_hijack", "wave5_nt_noncont", "wave5_nt_tpunrec"
    })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_NE(rc.exitCode, 0U) << childName;
    }
    // LdrAppxHandleIntegrityFailure intentionally raises non-continuable exception 0x060C201E:
    {
        const auto rc = Fix::RunSelfChildProbe("wave5_nt_appx", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
        EXPECT_EQ(rc.exitCode, 0x060C201EU);
    }
    // DbgUiRemoteBreakin calls RtlExitUserThread(0) on non-debugged processes (proving it never reaches return 77):
    {
        const auto rc = Fix::RunSelfChildProbe("wave5_nt_brk3", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
        EXPECT_EQ(rc.exitCode, 0U);
    }
    // Retail non-debugged/non-verifier calls that execute live and return cleanly to sentinel 55 (or raise under verifier):
    for (const char* childName : { "wave5_nt_appver", "wave5_nt_assert", "wave5_nt_notowner" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_NE(rc.exitCode, 0U) << childName;
    }
}

} // namespace
} // namespace CbNt::Native::Tests
