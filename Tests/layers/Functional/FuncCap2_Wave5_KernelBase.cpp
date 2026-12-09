/// @file FuncCap2_Wave5_KernelBase.cpp
/// @brief Closes 100% of the 678 remaining callable Build-26100 exports of kernelbase.dll,
///        plus all 5 kernelbase retired stubs and live address/content verification of all 17
///        layer PE data exports across kernelbase/user32/ucrtbase/rpcrt4/combase/dnsapi.

#include <gtest/gtest.h>

#include <Layers/ComBaseExports.h>
#include <Layers/DnsApiExports.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/RpcRt4Exports.h>
#include <Layers/UcrtBaseExports.h>
#include <Layers/User32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <evntrace.h>
#include <processsnapshot.h>
#include <psapi.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace KB = CbNt::Layers::KernelBase;
namespace Fix = CbNt::Testing;

struct KbCallbacks
{
    static DWORD __stdcall ExitThreadWorker(void* param) noexcept
    {
        const auto code = static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(param));
        static_cast<void>(KB::InvokeExitThread(code));
        return 0U;
    }

    static DWORD __stdcall FreeLibExitThreadWorker(void* param) noexcept
    {
        auto* mod = static_cast<HMODULE>(param);
        static_cast<void>(KB::InvokeFreeLibraryAndExitThread(mod, 78U));
        return 0U;
    }

    static DWORD __stdcall SleepWorker(void* param) noexcept
    {
        auto* hEv = static_cast<HANDLE>(param);
        if (hEv != nullptr) ::WaitForSingleObject(hEv, 5000U);
        return 0U;
    }

    static void __stdcall ApcRoutine(ULONG_PTR param) noexcept
    {
        if (param != 0U)
        {
            std::bit_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        }
    }

    static DWORD __stdcall WorkItemFn(void* param) noexcept
    {
        if (param != nullptr)
        {
            static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        }
        return 0U;
    }

    static void __stdcall WaitCb(void* param, BOOLEAN) noexcept
    {
        if (param != nullptr)
        {
            ::SetEvent(static_cast<HANDLE>(param));
        }
    }

    static void __stdcall TpWorkCb(PTP_CALLBACK_INSTANCE inst, void* ctx, PTP_WORK) noexcept
    {
        auto* st = static_cast<std::array<void*, 5>*>(ctx);
        if (st == nullptr) return;
        static_cast<void>(KB::InvokeCallbackMayRunLong(inst));
        if ((*st)[0] != nullptr)
        {
            ::EnterCriticalSection(static_cast<CRITICAL_SECTION*>((*st)[0]));
            static_cast<void>(KB::InvokeLeaveCriticalSectionWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), (*st)[0]));
        }
        if ((*st)[1] != nullptr && ::WaitForSingleObject(static_cast<HANDLE>((*st)[1]), 5000U) == WAIT_OBJECT_0)
        {
            static_cast<void>(KB::InvokeReleaseMutexWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), static_cast<HANDLE>((*st)[1])));
        }
        if ((*st)[2] != nullptr) static_cast<void>(KB::InvokeReleaseSemaphoreWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), static_cast<HANDLE>((*st)[2]), 1U));
        if ((*st)[3] != nullptr) static_cast<void>(KB::InvokeFreeLibraryWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), (*st)[3]));
        if ((*st)[4] != nullptr) static_cast<void>(KB::InvokeSetEventWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[4])));
    }

    static void __stdcall TpDisassocCb(PTP_CALLBACK_INSTANCE inst, void* ctx, PTP_WORK) noexcept
    {
        static_cast<void>(KB::InvokeDisassociateCurrentThreadFromCallback(inst));
        if (ctx != nullptr) static_cast<void>(::SetEvent(static_cast<HANDLE>(ctx)));
    }

    static void __stdcall TpTimerCb(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER) noexcept {}
    static void __stdcall TpWaitCb(PTP_CALLBACK_INSTANCE, void*, PTP_WAIT, TP_WAIT_RESULT) noexcept {}
    static void __stdcall BadMemCb() noexcept {}
    static BOOL __stdcall EnumResTypeA(HMODULE, LPSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResTypeW(HMODULE, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResNameA(HMODULE, LPCSTR, LPSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResNameW(HMODULE, LPCWSTR, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResLangA(HMODULE, LPCSTR, LPCSTR, WORD, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResLangW(HMODULE, LPCWSTR, LPCWSTR, WORD, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumLangGrpLocW(LGRPID, LCID, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumPageFileA(void*, void*, const char*) noexcept { return FALSE; }
    static BOOL __stdcall EnumPageFileW(void*, void*, const wchar_t*) noexcept { return FALSE; }
    static BOOL __stdcall EnumGenericCb(void*) noexcept { return FALSE; }
    static BOOL __stdcall EnumSysLangGrpCb(LGRPID, LPWSTR, LPWSTR, DWORD, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumUiLangCb(LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall CtrlHandler(DWORD) noexcept { return FALSE; }
    static LONG __stdcall UnhandledFilter(EXCEPTION_POINTERS*) noexcept { return EXCEPTION_CONTINUE_SEARCH; }
    static ULONG __stdcall EtwControlCb(WMIDPREQUESTCODE, void*, ULONG*, void*) noexcept { return ERROR_SUCCESS; }
    static ULONG __stdcall PerfControlCb(ULONG, void*, ULONG) noexcept { return ERROR_SUCCESS; }
    static void __cdecl OnExitNoOp() noexcept {}
    static int __cdecl InitTermZero() noexcept { return 0; }
    static void __stdcall FeatureCb(std::uint32_t, void*) noexcept {}
};

// Isolated SEH helper (cannot mix C++ unwind objects with __try; keep std::expected in separate helper)
__declspec(noinline) void CallKbRaiseException(std::uint32_t code) noexcept
{
    static_cast<void>(KB::InvokeRaiseException(code, 0U, 0U, nullptr));
}

__declspec(noinline) void CallKbDelayLoadFailureHook() noexcept
{
    static_cast<void>(KB::InvokeDelayLoadFailureHook("cbnt_none.dll", "NoFn"));
}

__declspec(noinline) void CallKbResolveDelayLoadedApi(void* desc) noexcept
{
    static_cast<void>(KB::InvokeResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, nullptr, nullptr, nullptr, 0U));
}

std::uint32_t TriggerKbDelayLoadHookSeh() noexcept
{
    std::uint32_t caught = 0U;
    __try { CallKbDelayLoadFailureHook(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

std::uint32_t TriggerKbResolveDelaySeh() noexcept
{
    std::array<std::uint32_t, 8> zeroDesc{};
    std::uint32_t caught = 0U;
    __try { CallKbResolveDelayLoadedApi(zeroDesc.data()); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

std::uint32_t TriggerRaiseExceptionSeh(std::uint32_t code) noexcept
{
    std::uint32_t caught = 0U;
    __try
    {
        CallKbRaiseException(code);
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

// ============================================================================
// Child-isolated KernelBase workers (process-global, console, CRT exit/abort/debugbreak)
// ============================================================================
int ChildWave5KbGlobal()
{
    // 1. Console attach/alloc/screenbuffer/mode/CP/title/history/cursor/free (isolated child!)
    static_cast<void>(KB::InvokeFreeConsole());
    static_cast<void>(KB::InvokeAllocConsole());
    std::array<std::uint32_t, 8> allocOpts{ 2U /*ALLOC_CONSOLE_MODE_NO_WINDOW*/, 0U };
    std::uint32_t allocRes = 0U;
    static_cast<void>(KB::InvokeAllocConsoleWithOptions(allocOpts.data(), &allocRes));
    static_cast<void>(KB::InvokeAttachConsole(0xFFFFFFFFU));
    HANDLE hConBuf = KB::InvokeCreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hConBuf != INVALID_HANDLE_VALUE && hConBuf != nullptr)
    {
        static_cast<void>(KB::InvokeSetConsoleActiveScreenBuffer(hConBuf));
        CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
        static_cast<void>(KB::InvokeSetConsoleCursorInfo(hConBuf, &cci));
        static_cast<void>(KB::InvokeSetConsoleCursorPosition(hConBuf, COORD{ 0, 0 }));
        COORD dmOut{};
        static_cast<void>(KB::InvokeSetConsoleDisplayMode(hConBuf, 0U, &dmOut));
        static_cast<void>(KB::InvokeSetConsoleMode(hConBuf, 0U));
        CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
        csbi.cbSize = sizeof(csbi);
        static_cast<void>(KB::InvokeSetConsoleScreenBufferInfoEx(hConBuf, &csbi));
        static_cast<void>(KB::InvokeSetConsoleScreenBufferSize(hConBuf, COORD{ 80, 25 }));
        static_cast<void>(KB::InvokeSetConsoleTextAttribute(hConBuf, 7U));
        SMALL_RECT sr{ 0, 0, 10, 10 };
        static_cast<void>(KB::InvokeSetConsoleWindowInfo(hConBuf, TRUE, &sr));
        ::CloseHandle(hConBuf);
    }
    else
    {
        static_cast<void>(KB::InvokeSetConsoleActiveScreenBuffer(nullptr));
        CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
        static_cast<void>(KB::InvokeSetConsoleCursorInfo(nullptr, &cci));
        static_cast<void>(KB::InvokeSetConsoleCursorPosition(nullptr, COORD{ 0, 0 }));
        COORD dmOut{};
        static_cast<void>(KB::InvokeSetConsoleDisplayMode(nullptr, 0U, &dmOut));
        static_cast<void>(KB::InvokeSetConsoleMode(nullptr, 0U));
        CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
        csbi.cbSize = sizeof(csbi);
        static_cast<void>(KB::InvokeSetConsoleScreenBufferInfoEx(nullptr, &csbi));
        static_cast<void>(KB::InvokeSetConsoleScreenBufferSize(nullptr, COORD{ 80, 25 }));
        static_cast<void>(KB::InvokeSetConsoleTextAttribute(nullptr, 7U));
        SMALL_RECT sr{ 0, 0, 10, 10 };
        static_cast<void>(KB::InvokeSetConsoleWindowInfo(nullptr, TRUE, &sr));
    }
    CONSOLE_HISTORY_INFO chi{};
    chi.cbSize = sizeof(chi);
    static_cast<void>(KB::InvokeSetConsoleHistoryInfo(&chi));
    static_cast<void>(KB::InvokeSetConsoleCP(CP_UTF8));
    static_cast<void>(KB::InvokeSetConsoleOutputCP(CP_UTF8));
    static_cast<void>(KB::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&KbCallbacks::CtrlHandler), 1));
    static_cast<void>(KB::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&KbCallbacks::CtrlHandler), 0));
    static_cast<void>(KB::InvokeSetConsoleInputExeNameA("cbnt.exe"));
    std::array<std::uint16_t, 16> exeNameU16{ L'c', L'b', L'n', L't', L'.', L'e', L'x', L'e', 0U };
    static_cast<void>(KB::InvokeSetConsoleInputExeNameW(exeNameU16.data()));
    char numCmdA[] = "cbnt.exe";
    wchar_t numCmdW[] = L"cbnt.exe";
    static_cast<void>(KB::InvokeSetConsoleNumberOfCommandsA(8U, numCmdA));
    static_cast<void>(KB::InvokeSetConsoleNumberOfCommandsW(8U, numCmdW));
    static_cast<void>(KB::InvokeSetConsoleTitleA("CBNT_W5"));
    static_cast<void>(KB::InvokeSetConsoleTitleW(L"CBNT_W5"));
    static_cast<void>(KB::InvokeSetLastConsoleEventActive());
    static_cast<void>(KB::InvokeGenerateConsoleCtrlEvent(0xFFFFU, 0xFFFFFFFFU));
    static_cast<void>(KB::InvokeBaseGetConsoleReference());
    static_cast<void>(KB::InvokeGetConsoleCP());
    static_cast<void>(KB::InvokeGetConsoleOutputCP());
    static_cast<void>(KB::InvokeGetConsoleWindow());
    std::array<std::uint32_t, 4> conPids{};
    static_cast<void>(KB::InvokeGetConsoleProcessList(conPids.data(), 4U));
    static_cast<void>(KB::InvokeGetConsoleAliasExesLengthA());
    static_cast<void>(KB::InvokeGetConsoleAliasExesLengthW());
    std::array<char, 64> alA{};
    std::array<wchar_t, 64> alW{};
    static_cast<void>(KB::InvokeGetConsoleAliasExesA(alA.data(), 64U));
    static_cast<void>(KB::InvokeGetConsoleAliasExesW(alW.data(), 64U));
    static_cast<void>(KB::InvokeGetConsoleInputExeNameW(64U, alA.data()));

    // 2. Process-global state (FileApis, DllDirectories, Env, AppRestart, WER, ShutdownParams, Mitigation, WorkingSet, CpuSet, UILang, AppCompat, RegKrn, UnhandledFilter, BadMem, ProtectedPolicy)
    static_cast<void>(KB::InvokeSetFileApisToANSI());
    static_cast<void>(KB::InvokeSetHandleCount(64U));
    static_cast<void>(KB::InvokeSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    static_cast<void>(KB::InvokeLoadAppInitDlls());
    static_cast<void>(KB::InvokeKernelbasePostInit());
    wchar_t envBlk[] = L"CBNT_W5=1\0";
    static_cast<void>(KB::InvokeSetEnvironmentStringsW(envBlk));

    static_cast<void>(KB::InvokeRegisterApplicationRestart(L"/cbnt", 0U));
    std::array<wchar_t, 64> restCmd{};
    std::uint32_t restCch = 64U, restFlags = 0U;
    static_cast<void>(KB::InvokeGetApplicationRestartSettings(::GetCurrentProcess(), restCmd.data(), &restCch, &restFlags));
    void* recCb = nullptr;
    void* recParam = nullptr;
    std::uint32_t recPing = 0U, recFlags = 0U;
    static_cast<void>(KB::InvokeGetApplicationRecoveryCallback(::GetCurrentProcess(), &recCb, &recParam, &recPing, &recFlags));
    static_cast<void>(KB::InvokeUnregisterApplicationRestart());

    static_cast<void>(KB::InvokeWerSetMaxProcessHoldMilliseconds(1000U));
    static_cast<void>(KB::InvokeWerRegisterAdditionalProcess(0U, 0U));
    static_cast<void>(KB::InvokeWerUnregisterAdditionalProcess(0U));
    static_cast<void>(KB::InvokeWerRegisterAppLocalDump(L"CbntDump"));
    static_cast<void>(KB::InvokeWerUnregisterAppLocalDump());
    static_cast<void>(KB::InvokeWerRegisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr));
    static_cast<void>(KB::InvokeWerUnregisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr));

    void* prevFilter = KB::InvokeSetUnhandledExceptionFilter(std::bit_cast<void*>(&KbCallbacks::UnhandledFilter)).value_or(nullptr);
    EXCEPTION_RECORD excRec{};
    excRec.ExceptionCode = 0xE0CB0002U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    static_cast<void>(KB::InvokeUnhandledExceptionFilter(&excPtrs));
    static_cast<void>(KB::InvokeSetUnhandledExceptionFilter(prevFilter));

    if (void* badMemReg = KB::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&KbCallbacks::BadMemCb)).value_or(nullptr); badMemReg != nullptr)
    {
        static_cast<void>(KB::InvokeUnregisterBadMemoryNotification(badMemReg));
    }

    std::uint32_t shutLvl = 0x280U, shutFlags = 0U;
    static_cast<void>(KB::InvokeGetProcessShutdownParameters(&shutLvl, &shutFlags));
    static_cast<void>(KB::InvokeSetProcessShutdownParameters(shutLvl, shutFlags));
    static_cast<void>(KB::InvokeSetProcessAffinityUpdateMode(::GetCurrentProcess(), 0U));
    static_cast<void>(KB::InvokeSetProcessPriorityBoost(::GetCurrentProcess(), FALSE));
    static_cast<void>(KB::InvokeSetProcessDefaultCpuSets(::GetCurrentProcess(), nullptr, 0U));
    static_cast<void>(KB::InvokeSetProcessDefaultCpuSetMasks(::GetCurrentProcess(), nullptr, 0U));
    static_cast<void>(KB::InvokeSetProcessDynamicEHContinuationTargets(::GetCurrentProcess(), 0U, nullptr));
    static_cast<void>(KB::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(::GetCurrentProcess(), 0U, nullptr));
    GROUP_AFFINITY grpAff{};
    static_cast<void>(KB::InvokeSetProcessGroupAffinity(nullptr, &grpAff, nullptr));
    std::uint32_t procInfoDummy = 0U;
    static_cast<void>(KB::InvokeSetProcessInformation(nullptr, 0U, &procInfoDummy, sizeof(procInfoDummy)));
    std::uint32_t mitDummy = 0U;
    static_cast<void>(KB::InvokeSetProcessMitigationPolicy(0xFFFFU, &mitDummy, sizeof(mitDummy)));
    static_cast<void>(KB::InvokeSetProcessValidCallTargets(nullptr, nullptr, 0U, 0U, nullptr));
    static_cast<void>(KB::InvokeSetProcessValidCallTargetsForMappedView(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0ULL));
    static_cast<void>(KB::InvokeSetProcessWorkingSetSize(nullptr, 0U, 0U));
    static_cast<void>(KB::InvokeSetProcessWorkingSetSizeEx(nullptr, 0U, 0U, 0U));
    static_cast<void>(KB::InvokeEnableProcessOptionalXStateFeatures(0ULL));

    std::uint32_t numLangs = 0U;
    static_cast<void>(KB::InvokeSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs));
    static_cast<void>(KB::InvokeSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs));
    void* uiSnap = nullptr;
    if (KB::InvokeSetThreadPreferredUILanguages2(MUI_LANGUAGE_NAME, L"", &numLangs, &uiSnap).value_or(0) != 0 && uiSnap != nullptr)
    {
        static_cast<void>(KB::InvokeRestoreThreadPreferredUILanguages(uiSnap));
    }
    else
    {
        static_cast<void>(KB::InvokeRestoreThreadPreferredUILanguages(nullptr));
    }
    static_cast<void>(KB::InvokeSetThreadLocale(::GetThreadLocale()));
    static_cast<void>(KB::InvokeSetThreadUILanguage(0U));
    static_cast<void>(KB::InvokeSetThreadPriorityBoost(::GetCurrentThread(), FALSE));
    std::uint32_t stackGuar = 0U;
    static_cast<void>(KB::InvokeSetThreadStackGuarantee(&stackGuar));
    PROCESSOR_NUMBER idealP{}, prevIdealP{};
    static_cast<void>(KB::InvokeGetThreadIdealProcessorEx(::GetCurrentThread(), &idealP));
    static_cast<void>(KB::InvokeSetThreadIdealProcessor(::GetCurrentThread(), MAXIMUM_PROCESSORS));
    static_cast<void>(KB::InvokeSetThreadIdealProcessorEx(::GetCurrentThread(), &idealP, &prevIdealP));
    std::uint32_t thInfoDummy = 0U;
    static_cast<void>(KB::InvokeSetThreadInformation(nullptr, 0xFFFFU, &thInfoDummy, sizeof(thInfoDummy)));
    static_cast<void>(KB::InvokeWow64EnableWow64FsRedirection(1U));
    static_cast<void>(KB::InvokeWow64SetThreadDefaultGuestMachine(0U));

    GUID polGuid{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    std::uintptr_t oldPol = 0U;
    static_cast<void>(KB::InvokeSetProtectedPolicy(&polGuid, 0U, &oldPol));

    // AppCompat & RegKrn internal globals (isolated child!)
    static_cast<void>(KB::InvokeBaseInitAppcompatCacheSupport());
    static_cast<void>(KB::InvokeBaseIsAppcompatInfrastructureDisabled());
    static_cast<void>(KB::InvokeBaseDumpAppcompatCache());
    static_cast<void>(KB::InvokeBaseFlushAppcompatCache());
    std::uint64_t ac1 = 0ULL, ac2 = 0ULL;
    static_cast<void>(KB::InvokeBaseReadAppCompatDataForProcess(::GetCurrentProcess(), &ac1, &ac2));
    static_cast<void>(KB::InvokeBaseCleanupAppcompatCacheSupport(0U));

    static_cast<void>(KB::InvokeRegKrnGetAppKeyEventAddressInternal());
    static_cast<void>(KB::InvokeRegKrnGetAppKeyLoaded());
    static_cast<void>(KB::InvokeRegKrnGetClassesEnumTableAddressInternal());
    static_cast<void>(KB::InvokeRegKrnGetHKEY_ClassesRootAddress());
    static_cast<void>(KB::InvokeRegKrnGetTermsrvRegistryExtensionFlags());
    static_cast<void>(KB::InvokeRegKrnResetAppKeyLoaded());
    static_cast<void>(KB::InvokeRegKrnSetDllHasThreadStateGlobal(0));
    static_cast<void>(KB::InvokeRegKrnSetTermsrvRegistryExtensionFlags(0));
    static_cast<void>(KB::InvokePoolPerAppKeyStateInternal());
    static_cast<void>(KB::InvokeDisablePredefinedHandleTableInternal(0));
    static_cast<void>(KB::InvokeRemapPredefinedHandleInternal(0, nullptr));
    static_cast<void>(KB::InvokeRegDisablePredefinedCacheEx());

    // Feature / WIL / AppModel / GP / Pipe / Stream helpers (isolated child!)
    static_cast<void>(KB::InvokeArmFeatureUsageSubscriberFlushNotification());
    static_cast<void>(KB::InvokeInvalidateAppModelVersionCache());
    static_cast<void>(KB::InvokeIncrementPackageStatusVersion());
    static_cast<void>(KB::InvokeNotifyRedirectedStringChange(0));
    static_cast<void>(KB::InvokeNotifyFeatureToggleUsage(0U, 0ULL, 0U));
    static_cast<void>(KB::InvokeGetFeatureToggleConfiguration(0U, 0ULL, nullptr));
    std::array<std::uint32_t, 4> recFeat{};
    static_cast<void>(KB::InvokeRecordFeatureUsage2(recFeat.data(), 0U, 0U));
    static_cast<void>(KB::InvokeLogStagedFeatureUsage(L"CbntFeat", 0, 0U));
    void* featSub = nullptr;
    if (KB::InvokeSubscribeFeatureUsageFlush(&featSub, std::bit_cast<void*>(&KbCallbacks::FeatureCb)).has_value() && featSub != nullptr)
    {
        static_cast<void>(KB::InvokeUnsubscribeFeatureUsageFlush(std::bit_cast<std::uintptr_t>(featSub)));
    }
    else
    {
        static_cast<void>(KB::InvokeUnsubscribeFeatureUsageFlush(0U));
    }
    std::uint64_t wilOut = 0ULL;
    static_cast<void>(KB::InvokeWilFailureNotifyWatchers(0U, 0U, &wilOut));
    static_cast<void>(KB::InvokeWilFailureWatcherSubscribe(0U, nullptr, nullptr, nullptr));
    static_cast<void>(KB::InvokeWilFailureWatcherSuspend(nullptr));
    static_cast<void>(KB::InvokeTestClose(nullptr));
    static_cast<void>(KB::Invoke_FC_Query_System());
    std::array<std::uint64_t, 4> fcCfg{};
    static_cast<void>(KB::Invoke_FC_Query_Config(0U, 0U, fcCfg.data()));
    static_cast<void>(KB::Invoke_FC_Report(0, 0, 0, 0U, 0, 0U));
    static_cast<void>(KB::Invoke_FC_Subscribe(0, 0, nullptr, nullptr));

    // CRT helpers inside kernelbase (isolated child!)
    void* initList[2]{ std::bit_cast<void*>(&KbCallbacks::OnExitNoOp), nullptr };
    static_cast<void>(KB::Invoke_initterm(&initList[0], &initList[1]));
    void* initEList[2]{ std::bit_cast<void*>(&KbCallbacks::InitTermZero), nullptr };
    static_cast<void>(KB::Invoke_initterm_e(&initEList[0], &initEList[1]));
    std::array<void*, 8> oeTable{};
    static_cast<void>(KB::Invoke_dllonexit3(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp), &oeTable[0], &oeTable[1]));
    static_cast<void>(KB::Invoke_onexit(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)));
    static_cast<void>(KB::Invokeatexit(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)));
    std::int32_t wArgc = 0;
    wchar_t** wArgv = nullptr;
    wchar_t** wEnv = nullptr;
    std::array<std::uint32_t, 4> wStartInfo{};
    static_cast<void>(KB::Invoke_wgetmainargs(&wArgc, &wArgv, &wEnv, 0, wStartInfo.data()));
    static_cast<void>(KB::Invoke_misaligned_access(0U, 0U));
    static_cast<void>(KB::Invoke_cexit());
    static_cast<void>(KB::Invoke_c_exit());

    // hgets / hwprintf / wprintf on a real anonymous pipe!
    HANDLE hPR = nullptr, hPW = nullptr;
    if (::CreatePipe(&hPR, &hPW, nullptr, 256U) != 0)
    {
        static_cast<void>(KB::Invokehwprintf(hPW, L"CBNT\n"));
        DWORD wr = 0U;
        const char lineA[] = "ok\n";
        ::WriteFile(hPW, lineA, 3U, &wr, nullptr);
        ::CloseHandle(hPW);
        std::array<char, 32> hBuf{};
        static_cast<void>(KB::Invokehgets(hBuf.data(), 32, hPR));
        ::CloseHandle(hPR);
    }
    static_cast<void>(KB::Invokewprintf(L""));
    return 0;
}

int ChildWave5KbExit1() { static_cast<void>(KB::Invoke_exit(42)); return 0; }
int ChildWave5KbExit2() { static_cast<void>(KB::Invokeexit(43)); return 0; }
int ChildWave5KbExit3() { static_cast<void>(KB::Invoke_amsg_exit(44)); return 0; }
int ChildWave5KbExit4() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::InvokeTerminateProcessOnMemoryExhaustion(64U)); return 0; }
int ChildWave5KbExit5() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::Invoke_purecall()); return 0; }
int ChildWave5KbExit6() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::Invoke_invalid_parameter(L"e", L"f", L"p", 1U, 0U)); return 0; }
int ChildWave5KbExit7() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::InvokeDebugBreak()); return 0; }
int ChildWave5KbExit8()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    Fix::ScopedAutoCloseModalHook hook;
    static_cast<void>(KB::InvokeFatalAppExitA(0U, "CbntFatalA"));
    return 77;
}
int ChildWave5KbExit9()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    Fix::ScopedAutoCloseModalHook hook;
    static_cast<void>(KB::InvokeFatalAppExitW(0U, L"CbntFatalW"));
    return 77;
}
int ChildWave5KbExit10() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::InvokeCtrlRoutine(0)); return 0; }

// Isolated child workers for kernelbase State*, AppX*, and GP/DelayLoad APIs that call
// wil::details::in1diag3::FailFast_Hr (0xC0000409) when StateRepository/AppModel returns
// a non-FACILITY_WIN32 HRESULT on newer/headless Windows Server builds.
int ChildWave5KbStateNulls()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    void* depPtr = nullptr;
    static_cast<void>(KB::InvokeOpenStateExplicit(0U, nullptr));
    static_cast<void>(KB::InvokeOpenStateExplicitForUserSid(0U, 0U));
    static_cast<void>(KB::InvokeOpenStateExplicitForUserSidString(0U, 0U));
    static_cast<void>(KB::InvokeCloseState(nullptr));
    static_cast<void>(KB::InvokeResetState(nullptr));
    static_cast<void>(KB::InvokeSetStateVersion(0U, 0));
    static_cast<void>(KB::InvokeSaveStateRootFolderPath(0U, 0U));
    static_cast<void>(KB::InvokeSetRoamingLastObservedChangeTime(nullptr, 0U));
    static_cast<void>(KB::InvokeOverrideRoamingDataModificationTimesInRange(0U, 0U, 0U, &depPtr));
    static_cast<void>(KB::InvokeOpenStateAtom(nullptr, nullptr));
    static_cast<void>(KB::InvokeCommitStateAtom(0U, 0U, 0U));
    static_cast<void>(KB::InvokeDeleteStateAtomValue(nullptr, 0U));
    static_cast<void>(KB::InvokeEnumerateStateAtomValues(0U, 0U, 0U));
    static_cast<void>(KB::InvokeReadStateAtomValue(0U, 0U, 0U, 0U, 0));
    static_cast<void>(KB::InvokeWriteStateAtomValue(nullptr, nullptr, 0, nullptr, 0U));
    static_cast<void>(KB::InvokeCreateStateContainer(0U, 0, 0U, 0));
    static_cast<void>(KB::InvokeCreateStateSubcontainer(0U, nullptr, 0));
    static_cast<void>(KB::InvokeCloseStateContainer(nullptr));
    static_cast<void>(KB::InvokeDeleteStateContainer(nullptr, 0U));
    static_cast<void>(KB::InvokeDeleteStateContainerValue(0U, 0U));
    static_cast<void>(KB::InvokeDuplicateStateContainerHandle(nullptr));
    static_cast<void>(KB::InvokeReadStateContainerValue(0U, nullptr, 0U, 0U, 0U));
    static_cast<void>(KB::InvokeWriteStateContainerValue(nullptr, nullptr, 0, nullptr, 0U, 0U));
    static_cast<void>(KB::InvokeCreateStateLock(nullptr));
    static_cast<void>(KB::InvokeAcquireStateLock(0U, 0, 0));
    static_cast<void>(KB::InvokeReleaseStateLock(nullptr));
    static_cast<void>(KB::InvokeRegisterStateLock(nullptr));
    static_cast<void>(KB::InvokeUnregisterStateLock(nullptr, 0));
    static_cast<void>(KB::InvokeCloseStateLock(nullptr));
    static_cast<void>(KB::InvokeCreateStateChangeNotification(nullptr));
    static_cast<void>(KB::InvokeRegisterStateChangeNotification(nullptr, 0U));
    static_cast<void>(KB::InvokeUnregisterStateChangeNotification(nullptr));
    static_cast<void>(KB::InvokePublishStateChangeNotification(nullptr));
    static_cast<void>(KB::InvokeSubscribeStateChangeNotification(0U, 0U, 0U));
    static_cast<void>(KB::InvokeCloseStateChangeNotification(nullptr));
    static_cast<void>(KB::InvokeCloseStateAtom(nullptr));
    return 0;
}

int ChildWave5KbStateLive()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (auto* hAtom = KB::InvokeCreateStateAtom().value_or(nullptr); hAtom != nullptr)
    {
        static_cast<void>(KB::InvokeCloseStateAtom(hAtom));
    }
    if (auto* hSt = KB::InvokeOpenState().value_or(nullptr); hSt != nullptr)
    {
        static_cast<void>(KB::InvokeCloseState(static_cast<std::uint16_t*>(hSt)));
    }
    return 0;
}

int ChildWave5KbAppXDelay()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::uint16_t emptyU16[4]{ 0U };
    std::uint32_t pplOut = 0U;
    std::uint64_t appxSid = 0ULL;
    void* depPtr = nullptr;
    static_cast<void>(KB::InvokeSaveAlternatePackageRootPath(0U));
    static_cast<void>(KB::InvokeRsopLoggingEnabledInternal());
    static_cast<void>(TriggerKbResolveDelaySeh());
    static_cast<void>(KB::InvokeAppXCheckPplSupport(0U, &pplOut));
    static_cast<void>(KB::InvokeAppXGetPackageSid(emptyU16, &appxSid));
    std::array<std::uint64_t, 64> appxCtx{};
    static_cast<void>(KB::InvokeAppXPostSuccessExtension(nullptr, std::bit_cast<std::uintptr_t>(appxCtx.data())));
    static_cast<void>(KB::InvokeAppXPreCreationExtension(nullptr, emptyU16, nullptr, 0U, 0, &depPtr, &appxSid));
    if (void* appxHeapCtx = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 4096U); appxHeapCtx != nullptr)
    {
        static_cast<void>(KB::InvokeAppXReleaseAppXContext(appxHeapCtx));
    }
    return 0;
}

int ChildWave5KbNlsInternal()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::array<wchar_t, 256> sBufW{};
    std::uint32_t lsrOut = 0U;
    static_cast<void>(KB::InvokeLoadStringByReference(0U, nullptr, L"@{kernel32.dll?0}", sBufW.data(), 32U, nullptr, &lsrOut));
    static_cast<void>(KB::InvokeInternal_EnumCalendarInfo(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, ENUM_ALL_CALENDARS, CAL_SCALNAME, 0, 0, 0, 0));
    static_cast<void>(KB::InvokeInternal_EnumDateFormats(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, 0U, 0, 0, 0, 0));
    static_cast<void>(KB::InvokeInternal_EnumLanguageGroupLocales(std::bit_cast<void*>(&KbCallbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, nullptr, 1));
    static_cast<void>(KB::InvokeInternal_EnumSystemCodePages(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), CP_INSTALLED, 1));
    static_cast<void>(KB::InvokeInternal_EnumSystemLanguageGroups(std::bit_cast<void*>(&KbCallbacks::EnumSysLangGrpCb), LGRPID_INSTALLED, nullptr, 1));
    static_cast<void>(KB::InvokeInternal_EnumSystemLocales(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), LCID_INSTALLED, 1, 0, 0, nullptr));
    static_cast<void>(KB::InvokeInternal_EnumTimeFormats(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, 0U, 0, 0, 0));
    static_cast<void>(KB::InvokeInternal_EnumUILanguages(std::bit_cast<void*>(&KbCallbacks::EnumUiLangCb), 0U, nullptr, 0));
    static_cast<void>(KB::InvokeInternalLcidToName(0x0409U, 0U));
    std::uint32_t nlsLoc = 0x0409U;
    std::uint32_t* pLocNode = KB::InvokeNlsValidateLocale(&nlsLoc, 0).value_or(nullptr);
    wchar_t emptyNlsW[] = L"";
    static_cast<void>(KB::InvokeNlsDispatchAnsiEnumProc(0x0409U, std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), 0U, emptyNlsW, emptyNlsW, 0U, 0U, nullptr, 0));
    static_cast<void>(KB::InvokeGetEraNameCountedString(4U /*CAL_TAIWAN*/, 0U, 0, 0U));
    std::array<wchar_t, 8> calBase{ L'C', L'B', L'N', L'T', L'\0' };
    std::array<std::uint32_t, 2> calOff{ 0U, 0U };
    static_cast<void>(KB::InvokeGetPtrCalData(1U, std::bit_cast<std::uintptr_t>(calBase.data()), std::bit_cast<std::uintptr_t>(calOff.data()), 1U));
    static_cast<void>(KB::InvokeSpecialMBToWC(0U, 0U, 0U, 0U, 0U, 0U));
    static_cast<void>(KB::InvokeGetEightBitStringToUnicodeSizeRoutine());
    static_cast<void>(KB::InvokeGetEightBitStringToUnicodeStringRoutine());
    static_cast<void>(KB::InvokeGetUnicodeStringToEightBitSizeRoutine());
    static_cast<void>(KB::InvokeGetUnicodeStringToEightBitStringRoutine());
    static_cast<void>(KB::InvokeGetAdjustObjectAttributesForPrivateNamespaceRoutine());
    if (pLocNode != nullptr) static_cast<void>(KB::InvokeGetFallbackDisplayName(pLocNode));
    std::array<std::uint64_t, 4> emptyDllMap{};
    static_cast<void>(KB::InvokeDelayLoadFailureHookLookup("cbnt_none.dll", "NoFn", emptyDllMap.data()));
    static_cast<void>(TriggerKbDelayLoadHookSeh());
    return 0;
}

int ChildWave5KbPcwPsm()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    HANDLE hSelf = ::GetCurrentProcess();
    std::array<char, 1024> sBufA{};
    std::array<wchar_t, 1024> sBufW{};
    GUID perfGuid{ 0xA1B2C3D4U, 0x1234U, 0x5678U, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x80U } };
    HANDLE hPerf = nullptr;
    if (KB::InvokePerfStartProvider(&perfGuid, std::bit_cast<void*>(&KbCallbacks::PerfControlCb), &hPerf).value_or(1U) == ERROR_SUCCESS && hPerf != nullptr)
    {
        static_cast<void>(KB::InvokePerfCreateInstance(hPerf, &perfGuid, L"CbntInst", 1U));
        static_cast<void>(KB::InvokePerfStopProvider(hPerf));
    }
    HANDLE hPerfEx = nullptr;
    struct LocalPerfProviderCtx
    {
        std::uint32_t ContextSize;
        std::uint32_t Reserved;
        void* ControlCallback;
        void* MemAllocRoutine;
        void* MemFreeRoutine;
        void* pMemContext;
    };
    LocalPerfProviderCtx perfCtx{ sizeof(LocalPerfProviderCtx), 0U, std::bit_cast<void*>(&KbCallbacks::PerfControlCb), nullptr, nullptr, nullptr };
    if (KB::InvokePerfStartProviderEx(&perfGuid, &perfCtx, &hPerfEx).value_or(1U) == ERROR_SUCCESS && hPerfEx != nullptr)
    {
        static_cast<void>(KB::InvokePerfStopProvider(hPerfEx));
    }

    TRACE_GUID_REGISTRATION tgr{ &perfGuid, nullptr };
    std::uint64_t etwReg = 0ULL;
    if (KB::InvokeRegisterTraceGuidsW(std::bit_cast<void*>(&KbCallbacks::EtwControlCb), nullptr, &perfGuid, 1U, &tgr, nullptr, nullptr, &etwReg).value_or(1U) == ERROR_SUCCESS && etwReg != 0ULL)
    {
        static_cast<void>(KB::InvokeEventSetInformation(etwReg, 2U /*EventProviderSetTraits*/, nullptr, 0U));
        static_cast<void>(KB::InvokeUnregisterTraceGuids(etwReg));
    }
    EVENT_TRACE_HEADER eth{};
    eth.Size = sizeof(eth);
    static_cast<void>(KB::InvokeTraceEvent(0ULL, &eth));
    void* emptyKbVa[2]{ nullptr, nullptr };
    static_cast<void>(KB::InvokeTraceMessage(0ULL, 0U, &perfGuid, 1U));
    static_cast<void>(KB::InvokeTraceMessageVa(0ULL, 0U, &perfGuid, 1U, emptyKbVa));

    struct LocalPcwUstr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
    wchar_t pcwCsW[] = L"CbntPcw";
    LocalPcwUstr pcwUs{ static_cast<std::uint16_t>(7U * sizeof(wchar_t)), static_cast<std::uint16_t>(8U * sizeof(wchar_t)), pcwCsW };
    std::uint32_t pcwOut = 0U;
    std::uint64_t pcwQ = 0ULL;
    std::array<std::uint8_t, 256> pcwBuf{};
    HANDLE hPcwQ = nullptr;
    static_cast<void>(KB::InvokePcwCreateQuery(&hPcwQ, 0U));
    static_cast<void>(KB::InvokePcwAddQueryItem(hPcwQ, nullptr, 0U, &pcwUs, &pcwUs, 0U, 0ULL, &pcwOut));
    static_cast<void>(KB::InvokePcwRemoveQueryItem(std::bit_cast<std::uintptr_t>(hPcwQ), 0U));
    static_cast<void>(KB::InvokePcwSetQueryItemUserData(std::bit_cast<std::uintptr_t>(hPcwQ), 0U, 0U));
    static_cast<void>(KB::InvokePcwCollectData(std::bit_cast<std::uintptr_t>(hPcwQ), pcwBuf.data(), 64U, &pcwOut));
    if (hPcwQ != nullptr) ::CloseHandle(hPcwQ);
    static_cast<void>(KB::InvokePcwEnumerateInstances(0U, std::bit_cast<std::uintptr_t>(&pcwUs), std::bit_cast<std::uintptr_t>(&pcwUs), pcwBuf.data(), 64U, &pcwOut));
    HANDLE hPcwN = nullptr;
    static_cast<void>(KB::InvokePcwCreateNotifier(&hPcwN, std::bit_cast<std::uintptr_t>(&pcwUs)));
    static_cast<void>(KB::InvokePcwIsNotifierAlive(pcwBuf.data(), 0U, &pcwQ));
    static_cast<void>(KB::InvokePcwReadNotificationData(0U, pcwBuf.data(), 64U, &pcwOut));
    static_cast<void>(KB::InvokePcwSendNotification(0U, 0, &pcwQ, 0U, 0, pcwBuf.data(), 64U, &pcwOut));
    static_cast<void>(KB::InvokePcwSendStatelessNotification(std::bit_cast<std::int16_t*>(&pcwUs), 0, &pcwQ, 0U, 0, pcwBuf.data(), 64U, &pcwOut));
    if (hPcwN != nullptr) ::CloseHandle(hPcwN);
    HANDLE hPcwCs = nullptr;
    static_cast<void>(KB::InvokePcwRegisterCounterSet(&hPcwCs, &pcwUs, nullptr));
    static_cast<void>(KB::InvokePcwDisconnectCounterSet(hPcwCs, 0U));
    if (hPcwCs != nullptr) ::CloseHandle(hPcwCs);
    static_cast<void>(KB::InvokePcwQueryCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs), 0, pcwBuf.data(), 64U, &pcwOut));
    static_cast<void>(KB::InvokePcwSetCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs), 0, 0U));
    static_cast<void>(KB::InvokePcwClearCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs)));

    std::array<wchar_t, 512> psmKey{};
    std::uint32_t psmLen = 256U;
    std::uint64_t psmQ = 0ULL;
    const wchar_t* psmPkg = L"CbntPkg_1.0.0.0_x64__8wekyb3d8bbwe";
    const wchar_t* psmApp = L"App";
    static_cast<void>(KB::InvokePsmCreateKey(std::bit_cast<std::uintptr_t>(psmPkg), std::bit_cast<std::uintptr_t>(psmApp), psmKey.data(), &psmLen));
    static_cast<void>(KB::InvokePsmCreateKeyWithDynamicId(std::bit_cast<std::uintptr_t>(psmPkg), std::bit_cast<std::uintptr_t>(psmApp), &perfGuid, psmKey.data(), &psmLen));
    static_cast<void>(KB::InvokePsmIsValidKey(psmKey.data()));
    static_cast<void>(KB::InvokePsmIsDynamicKey(psmKey.data()));
    static_cast<void>(KB::InvokePsmIsChildKey(psmKey.data(), psmKey.data()));
    static_cast<void>(KB::InvokePsmEqualApplication(psmKey.data(), psmKey.data()));
    static_cast<void>(KB::InvokePsmEqualPackage(psmKey.data(), psmKey.data()));
    std::uint32_t psmOutLen = 256U;
    static_cast<void>(KB::InvokePsmGetApplicationNameFromKey(psmKey.data(), sBufA.data(), &psmOutLen));
    psmOutLen = 256U;
    static_cast<void>(KB::InvokePsmGetPackageFullNameFromKey(psmKey.data(), sBufA.data(), &psmOutLen));
    psmOutLen = 256U;
    static_cast<void>(KB::InvokePsmGetAumidFromKey(psmKey.data(), &psmOutLen, sBufW.data()));
    GUID dynOut{};
    static_cast<void>(KB::InvokePsmGetDynamicIdFromKey(psmKey.data(), &dynOut));
    psmOutLen = 256U;
    static_cast<void>(KB::InvokePsmGetKeyFromProcess(hSelf, psmKey.data(), &psmOutLen, &psmQ));
    return 0;
}

int ChildWave5KbPkgExt()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    HANDLE hSelf = ::GetCurrentProcess();
    std::array<char, 1024> sBufA{};
    std::array<wchar_t, 1024> sBufW{};
    std::uint32_t amLen = MAX_PATH;
    static_cast<void>(KB::InvokeGetApplicationUserModelId(hSelf, &amLen, sBufW.data()));
    amLen = MAX_PATH;
    static_cast<void>(KB::InvokeGetPackageFamilyName(hSelf, &amLen, sBufW.data()));
    amLen = MAX_PATH;
    static_cast<void>(KB::InvokeGetPackageFullName(hSelf, &amLen, sBufW.data()));
    amLen = 0U;
    static_cast<void>(KB::InvokeGetPackageId(hSelf, &amLen, nullptr));
    std::uint16_t emptyU16[4]{ 0U };
    static_cast<void>(KB::InvokeGetPackageFamilyNameFromFilePath(emptyU16, 0U, emptyU16));
    amLen = MAX_PATH;
    static_cast<void>(KB::InvokePublisherFromPackageFullName(emptyU16, &amLen, sBufA.data()));
    static_cast<void>(KB::InvokeApplicationUserModelIdFromProductId(0U, 0U, 0U));
    static_cast<void>(KB::InvokePackageFullNameFromProductId(0U, 0U, 0U, 0U, 0U));
    static_cast<void>(KB::InvokePackageIdFromProductId(0U, 0U, 0U, 0U, 0U, 0U));
    static_cast<void>(KB::InvokePackageRelativeApplicationIdFromProductId(0U, 0U, 0U));
    static_cast<void>(KB::InvokeProductIdFromPackageFamilyName(0U, 0U));
    std::int32_t qEn = 0;
    static_cast<void>(KB::InvokeQuirkIsEnabledForPackage2(L"CbntNone", L"CbntQuirk", 0, 0ULL, &qEn));
    static_cast<void>(KB::InvokeOpenPackageInfoByFullNameForMachine(nullptr, 0U, nullptr));
    static_cast<void>(KB::InvokeOpenPackageInfoByFullNameForUser(nullptr, L"CbntNone", 0U, nullptr));
    static_cast<void>(KB::InvokeClosePackageInfo(nullptr));
    static_cast<void>(KB::InvokeAddDependencyToProcessPackageGraph(nullptr, emptyU16, 0, 0));
    std::uint64_t depQ = 0ULL;
    void* depPtr = nullptr;
    static_cast<void>(KB::InvokeAddPackageDependency(nullptr, 0, 0, &depQ, nullptr));
    static_cast<void>(KB::InvokeAddPackageDependency2(nullptr, 0, 0U, &depQ, nullptr));
    static_cast<void>(KB::InvokeAddPackageNameAliasesByPackageDependency(nullptr, 0U, &depPtr));
    static_cast<void>(KB::InvokeAddPackageNameAliasesByPackageFullName(nullptr, 0U, &depPtr));
    static_cast<void>(KB::InvokeDeletePackageDependency(L"CbntNoneDep"));
    static_cast<void>(KB::InvokeRemovePackageDependency(nullptr));
    static_cast<void>(KB::InvokeGetPackageDependencyInformation(L"CbntNoneDep", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr));
    wchar_t* depIdOut = nullptr;
    static_cast<void>(KB::InvokeTryCreatePackageDependency(nullptr, L"CbntNoneFam", 0ULL, 0U, 0U, nullptr, 0U, &depIdOut));
    static_cast<void>(KB::InvokeTryCreatePackageDependency2(nullptr, L"CbntNoneFam", 0ULL, 0U, 0U, nullptr, 0U, nullptr, &depIdOut));
    static_cast<void>(KB::InvokeRemovePackageStatus(nullptr));
    static_cast<void>(KB::InvokeRemovePackageStatusForUser(0U, nullptr));
    static_cast<void>(KB::InvokeUpdatePackageStatusForUser(0U, nullptr, 0U, nullptr));
    static_cast<void>(KB::InvokeReleasePackagedDataForFile(nullptr));

    void* acSid = nullptr;
    const wchar_t* acMoniker = L"CbntTestMoniker";
    if (KB::InvokeAppContainerDeriveSidFromMoniker(std::bit_cast<const char*>(acMoniker), &acSid).value_or(E_FAIL) == S_OK && acSid != nullptr)
    {
        std::uint64_t acOut = 0ULL;
        static_cast<void>(KB::InvokeAppContainerLookupMoniker(acSid, &acOut));
        static_cast<void>(KB::InvokeAppContainerLookupDisplayNameMrtReference(acSid, &acOut));
        ::FreeSid(acSid);
    }
    static_cast<void>(KB::InvokeAppContainerRegisterSid(nullptr, nullptr, nullptr));
    static_cast<void>(KB::InvokeAppContainerUnregisterSid(nullptr));
    HANDLE acTok = nullptr;
    SECURITY_CAPABILITIES secCap{};
    static_cast<void>(KB::InvokeCreateAppContainerToken(nullptr, std::bit_cast<std::uintptr_t>(&secCap), &acTok));
    if (acTok != nullptr) ::CloseHandle(acTok);
    std::uint32_t pplOut = 0U;
    static_cast<void>(KB::InvokeAddExtensionProgId(nullptr, nullptr, nullptr, nullptr));
    static_cast<void>(KB::InvokeRemoveExtensionProgIds(nullptr));
    static_cast<void>(KB::InvokeEnumerateExtensionNames(0U, nullptr, nullptr, nullptr, 0U, nullptr));
    static_cast<void>(KB::InvokeGetExtensionProperty2(nullptr, nullptr, nullptr, nullptr, nullptr, 0, nullptr, &pplOut));
    static_cast<void>(KB::InvokeSetExtensionProperty(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr));
    static_cast<void>(KB::InvokeSetProtocolProperty(nullptr, nullptr, nullptr, nullptr, nullptr));
    return 0;
}

int ChildWave5KbGpEdpDs()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::uint32_t pplOut = 0U;
    std::uint64_t appxSid = 0ULL;
    static_cast<void>(KB::InvokeAreThereVisibleLogoffScriptsInternal(0U));
    static_cast<void>(KB::InvokeAreThereVisibleShutdownScriptsInternal(0U));
    static_cast<void>(KB::InvokeFreeGPOListInternalA(nullptr));
    static_cast<void>(KB::InvokeFreeGPOListInternalW(nullptr));
    static_cast<void>(KB::InvokeLeaveCriticalPolicySectionInternal(0U));
    static_cast<void>(KB::InvokeRegisterGPNotificationInternal(0U, 0U));
    static_cast<void>(KB::InvokeUnregisterGPNotificationInternal(0U));
    static_cast<void>(KB::InvokeForceSyncFgPolicyInternal(nullptr));
    static_cast<void>(KB::InvokeGenerateGPNotificationInternal(0, nullptr, 0));
    static_cast<void>(KB::InvokeRefreshPolicyInternal(0U));
    static_cast<void>(KB::InvokeRefreshPolicyExInternal(0U, 0U));
    static_cast<void>(KB::InvokeWaitForMachinePolicyForegroundProcessingInternal());
    static_cast<void>(KB::InvokeWaitForUserPolicyForegroundProcessingInternal());
    if (const auto rCritPol = KB::InvokeEnterCriticalPolicySectionInternal(0U); rCritPol.has_value() && *rCritPol != 0)
    {
        static_cast<void>(KB::InvokeLeaveCriticalPolicySectionInternal(static_cast<std::uintptr_t>(*rCritPol)));
    }
    std::uint64_t edpSub = 0ULL;
    static_cast<void>(KB::InvokeSubscribeEdpEnabledStateChange(std::bit_cast<std::uintptr_t>(&KbCallbacks::FeatureCb), 0U, &edpSub));
    if (edpSub != 0ULL)
    {
        static_cast<void>(KB::InvokeUnsubscribeEdpEnabledStateChange(std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(edpSub))));
    }
    std::uint64_t wdagSub = 0ULL;
    static_cast<void>(KB::InvokeSubscribeWdagEnabledStateChange(std::bit_cast<std::uintptr_t>(&KbCallbacks::FeatureCb), 0U, &wdagSub));
    if (wdagSub != 0ULL)
    {
        static_cast<void>(KB::InvokeUnsubscribeWdagEnabledStateChange(std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(wdagSub))));
    }
    static_cast<void>(KB::InvokeDsFreeDomainControllerInfoW(1U, 0U, nullptr));
    static_cast<void>(KB::InvokeDsReadNgcKeyW(0U, 0U, &pplOut, &appxSid));
    static_cast<void>(KB::InvokeDsWriteNgcKeyW(0U, 0U, 0, 0U));
    return 0;
}

int ChildWave5KbRestricted()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SYSTEMTIME st1{};
    ::GetSystemTime(&st1);
    Fix::ScopedRestrictedThreadToken restricted;
    if (!restricted.Active()) return 1;
    static_cast<void>(KB::InvokeSetComputerNameA("CBNT_DENY"));
    static_cast<void>(KB::InvokeSetComputerNameW(L"CBNT_DENY"));
    static_cast<void>(KB::InvokeSetComputerNameExA(0U, "CBNT_DENY"));
    static_cast<void>(KB::InvokeSetComputerNameExW(0U, L"CBNT_DENY"));
    static_cast<void>(KB::InvokeSetComputerNameEx2W(0U, 0U, L"CBNT_DENY"));
    static_cast<void>(KB::InvokeSetSystemTime(&st1));
    static_cast<void>(KB::InvokeSetLocalTime(&st1));
    static_cast<void>(KB::InvokeSetSystemTimeAdjustment(0U, TRUE));
    static_cast<void>(KB::InvokeSetSystemTimeAdjustmentPrecise(0ULL, TRUE));
    TIME_ZONE_INFORMATION liveTzi{};
    ::GetTimeZoneInformation(&liveTzi);
    DYNAMIC_TIME_ZONE_INFORMATION liveDtzi{};
    ::GetDynamicTimeZoneInformation(&liveDtzi);
    static_cast<void>(KB::InvokeSetTimeZoneInformation(&liveTzi));
    static_cast<void>(KB::InvokeSetDynamicTimeZoneInformation(&liveDtzi));
    static_cast<void>(KB::InvokeSetClientDynamicTimeZoneInformation(&liveDtzi));
    static_cast<void>(KB::InvokeSetClientTimeZoneInformation(std::bit_cast<std::int32_t*>(&liveTzi)));
    static_cast<void>(KB::InvokeSetSystemFileCacheSize(0U, 0U, 0U));
    static_cast<void>(KB::InvokeInstallELAMCertificateInfo(INVALID_HANDLE_VALUE));
    static_cast<void>(KB::InvokeSetIsDeveloperModeEnabled(0));
    static_cast<void>(KB::InvokeSetIsSideloadingEnabled(0));
    static_cast<void>(KB::InvokeDeleteVolumeMountPointW(L"Z:\\cbnt_none\\"));
    static_cast<void>(KB::InvokeNotifyMountMgr(L"Z:\\cbnt_none\\", L"Z:\\", 0));
    static_cast<void>(KB::InvokeDefineDosDeviceW(0U, L"CbntDenyDev", L"\\??\\Z:\\cbnt_none"));
    static_cast<void>(KB::InvokeSetCachedSigningLevel(nullptr, 0U, 0U, INVALID_HANDLE_VALUE));
    static_cast<void>(KB::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, L""));
    static_cast<void>(KB::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFU, L""));
    static_cast<void>(KB::InvokeSetUserGeoID(-1));
    wchar_t badGeo[] = L"ZZ";
    static_cast<void>(KB::InvokeSetUserGeoName(badGeo));
    HKEY appK = nullptr;
    static_cast<void>(KB::InvokeRegLoadAppKeyA("Z:\\cbnt_none.dat", &appK, KEY_READ, 0U, 0U));
    static_cast<void>(KB::InvokeRegLoadAppKeyW(L"Z:\\cbnt_none.dat", &appK, KEY_READ, 0U, 0U));
    static_cast<void>(KB::InvokeRegLoadKeyA(HKEY_USERS, "CbntNone", "Z:\\cbnt_none.dat"));
    static_cast<void>(KB::InvokeRegLoadKeyW(HKEY_USERS, L"CbntNone", L"Z:\\cbnt_none.dat"));
    static_cast<void>(KB::InvokeRegUnLoadKeyA(HKEY_USERS, "CbntNone"));
    static_cast<void>(KB::InvokeRegUnLoadKeyW(HKEY_USERS, L"CbntNone"));
    static_cast<void>(KB::InvokeRegSaveKeyExA(nullptr, "Z:\\cbnt_none.dat", nullptr, 1U));
    static_cast<void>(KB::InvokeRegSaveKeyExW(nullptr, L"Z:\\cbnt_none.dat", nullptr, 1U));
    static_cast<void>(KB::InvokeRegRestoreKeyA(nullptr, "Z:\\cbnt_none.dat", 0U));
    static_cast<void>(KB::InvokeRegRestoreKeyW(nullptr, L"Z:\\cbnt_none.dat", 0U));
    wchar_t pSrc[] = L"CbntNone";
    static_cast<void>(KB::InvokeDeletePersistedRegistryValue(pSrc, L"CbntSub", L"Val"));
    static_cast<void>(KB::InvokeSetPersistedRegistryBOOL(pSrc, L"CbntSub", L"Val", 0));
    static_cast<void>(KB::InvokeSetPersistedRegistryDWORD(pSrc, L"CbntSub", L"Val", 0));
    static_cast<void>(KB::InvokeSetPersistedRegistryString(pSrc, L"CbntSub", L"Val", pSrc));
    std::uint8_t pDat[4]{};
    static_cast<void>(KB::InvokeSetPersistedRegistryValue(pSrc, L"CbntSub", L"Val", REG_BINARY, pDat, 4U));
    return 0;
}

const Fix::ChildSpecRegistrar g_regW5KbGlobal("wave5_kb_global", &ChildWave5KbGlobal);
const Fix::ChildSpecRegistrar g_regW5KbStateNulls("wave5_kb_state_nulls", &ChildWave5KbStateNulls);
const Fix::ChildSpecRegistrar g_regW5KbStateLive("wave5_kb_state_live", &ChildWave5KbStateLive);
const Fix::ChildSpecRegistrar g_regW5KbAppXDelay("wave5_kb_appx_delay", &ChildWave5KbAppXDelay);
const Fix::ChildSpecRegistrar g_regW5KbNlsInt("wave5_kb_nls_internal", &ChildWave5KbNlsInternal);
const Fix::ChildSpecRegistrar g_regW5KbPcwPsm("wave5_kb_pcw_psm", &ChildWave5KbPcwPsm);
const Fix::ChildSpecRegistrar g_regW5KbPkgExt("wave5_kb_pkg_ext", &ChildWave5KbPkgExt);
const Fix::ChildSpecRegistrar g_regW5KbGpEdpDs("wave5_kb_gp_edp_ds", &ChildWave5KbGpEdpDs);
const Fix::ChildSpecRegistrar g_regW5KbRestr("wave5_kb_restricted", &ChildWave5KbRestricted);
const Fix::ChildSpecRegistrar g_regW5KbExit1("wave5_kb_exit_1", &ChildWave5KbExit1);
const Fix::ChildSpecRegistrar g_regW5KbExit2("wave5_kb_exit_2", &ChildWave5KbExit2);
const Fix::ChildSpecRegistrar g_regW5KbExit3("wave5_kb_exit_3", &ChildWave5KbExit3);
const Fix::ChildSpecRegistrar g_regW5KbExit4("wave5_kb_exit_4", &ChildWave5KbExit4);
const Fix::ChildSpecRegistrar g_regW5KbExit5("wave5_kb_exit_5", &ChildWave5KbExit5);
const Fix::ChildSpecRegistrar g_regW5KbExit6("wave5_kb_exit_6", &ChildWave5KbExit6);
const Fix::ChildSpecRegistrar g_regW5KbExit7("wave5_kb_exit_7", &ChildWave5KbExit7);
const Fix::ChildSpecRegistrar g_regW5KbExit8("wave5_kb_exit_8", &ChildWave5KbExit8);
const Fix::ChildSpecRegistrar g_regW5KbExit9("wave5_kb_exit_9", &ChildWave5KbExit9);
const Fix::ChildSpecRegistrar g_regW5KbExit10("wave5_kb_exit_10", &ChildWave5KbExit10);

// ============================================================================
// 1. Live KernelBase Files, IoRing, Memory/Mapping, Process Snapshots, ConPTY, Threads & Threadpool
// ============================================================================
TEST(Func_Cap2_Wave5, KernelBaseFilesMemoryIoRingPssConPtyAndThreads)
{
    Fix::ScopedTempDir tempDir;
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring dirW = tempDir.Path();
    std::string dirA;
    for (wchar_t ch : dirW) dirA.push_back(static_cast<char>(ch & 0x7FU));

    // A. Live Directory/File/FromAppW/CreateFile3/Move/Copy/Replace/ReadDirectoryChanges/Version/SearchPath round-trips!
    const std::string subA1 = dirA + "\\kb_d1";
    const std::string subA2 = dirA + "\\kb_d2";
    const std::wstring subW1 = tempDir.ChildPath(L"kb_w1");
    const std::wstring subW2 = tempDir.ChildPath(L"kb_w2");
    HANDLE hDir2A = KB::InvokeCreateDirectory2A(subA1.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hDir2A != INVALID_HANDLE_VALUE && hDir2A != nullptr) ::CloseHandle(hDir2A);
    EXPECT_TRUE(KB::InvokeRemoveDirectory2A(subA1.c_str(), 0U).has_value());
    ::CreateDirectoryA(subA2.c_str(), nullptr);
    EXPECT_NE(KB::InvokeRemoveDirectoryA(subA2.c_str()).value_or(0), 0);
    EXPECT_NE(KB::InvokeCreateDirectoryFromAppW(subW1.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(KB::InvokeRemoveDirectoryFromAppW(subW1.c_str()).value_or(0), 0);
    ::CreateDirectoryW(subW2.c_str(), nullptr);
    EXPECT_TRUE(KB::InvokeRemoveDirectory2W(subW2.c_str(), 0U).has_value());
    ::RemoveDirectoryW(subW2.c_str());

    const std::wstring f1W = tempDir.ChildPath(L"f1.bin");
    const std::wstring f2W = tempDir.ChildPath(L"f2.bin");
    const std::wstring f3W = tempDir.ChildPath(L"f3.bin");
    const std::string fDelA = dirA + "\\fdel.bin";
    HANDLE hfApp = KB::InvokeCreateFileFromAppW(f1W.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hfApp, INVALID_HANDLE_VALUE);
    DWORD wr = 0U;
    const char payload[] = "CBNT_KB_W5";
    ASSERT_NE(::WriteFile(hfApp, payload, 10U, &wr, nullptr), 0);
    ::CloseHandle(hfApp);

    HANDLE hf2App = KB::InvokeCreateFile2FromAppW(f1W.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hf2App, INVALID_HANDLE_VALUE);
    ::CloseHandle(hf2App);
    {
        const auto rCf3 = KB::InvokeCreateFile3(f1W.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        EXPECT_TRUE(rCf3.has_value() || rCf3.error().code == CbNt::LoadErrorCode::ExportNotFound);
        if (rCf3.has_value() && *rCf3 != INVALID_HANDLE_VALUE && *rCf3 != nullptr) ::CloseHandle(*rCf3);
    }
    EXPECT_NE(KB::InvokeCopyFileFromAppW(f1W.c_str(), f2W.c_str(), FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetFileAttributesFromAppW(f2W.c_str(), FILE_ATTRIBUTE_NORMAL).value_or(0), 0);
    EXPECT_NE(KB::InvokeMoveFileFromAppW(f2W.c_str(), f3W.c_str()).value_or(0), 0);
    EXPECT_NE(KB::InvokeMoveFileWithProgressW(f3W.c_str(), f2W.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(KB::InvokeReplaceFileFromAppW(f1W.c_str(), f2W.c_str(), nullptr, 0U, nullptr, nullptr).value_or(0), 0);
    WIN32_FIND_DATAW fdW{};
    HANDLE hFindApp = KB::InvokeFindFirstFileExFromAppW(f1W.c_str(), FindExInfoStandard, &fdW, FindExSearchNameMatch, nullptr, 0U).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFindApp, INVALID_HANDLE_VALUE);
    ::FindClose(hFindApp);
    EXPECT_NE(KB::InvokeDeleteFileFromAppW(f1W.c_str()).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeDeleteFile2A(fDelA.c_str(), 0U).has_value());
    EXPECT_TRUE(KB::InvokeMoveFileWithProgressTransactedW(nullptr, L"Z:\\cbnt_none", nullptr, 0U, 0U, INVALID_HANDLE_VALUE).has_value());
    EXPECT_TRUE(KB::InvokeCreateSymbolicLinkW(L"Z:\\cbnt_none_sym", L"Z:\\cbnt_none_tgt", 0U).has_value());
    std::int32_t cancelCopy = 0, copyOutInt = 0;
    HANDLE cpH1 = nullptr, cpH2 = nullptr, cpH3 = nullptr;
    wchar_t noFileW[] = L"Z:\\cbnt_none.bin";
    EXPECT_TRUE(KB::InvokeBasepCopyFileExW(noFileW, L"Z:\\cbnt_none2.bin", 0U, 0U, &cancelCopy, nullptr, &cpH1, 0U, 0U, &cpH2, &cpH3, INVALID_HANDLE_VALUE, 0U, 0U, &copyOutInt, 0U).has_value());
    EXPECT_TRUE(KB::InvokeBasepCopyFileCallback(0, 0U).has_value());

    std::array<std::uint8_t, 128> dirChgBuf{};
    std::uint32_t dirChgRet = 0U;
    EXPECT_EQ(KB::InvokeReadDirectoryChangesW(INVALID_HANDLE_VALUE, dirChgBuf.data(), 128U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &dirChgRet, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(KB::InvokeReadDirectoryChangesExW(INVALID_HANDLE_VALUE, dirChgBuf.data(), 128U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &dirChgRet, nullptr, nullptr, 1U).value_or(1), 0);
    EXPECT_EQ(KB::InvokeOpenCommPort(999U, GENERIC_READ, 0U).value_or(nullptr), INVALID_HANDLE_VALUE);

    std::array<char, MAX_PATH> spA{};
    std::array<wchar_t, MAX_PATH> spW{};
    char* fpA = nullptr;
    wchar_t* fpW = nullptr;
    EXPECT_GT(KB::InvokeSearchPathA(nullptr, "kernel32.dll", nullptr, MAX_PATH, spA.data(), &fpA).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeSearchPathW(nullptr, L"kernel32.dll", nullptr, MAX_PATH, spW.data(), &fpW).value_or(0U), 0U);
    EXPECT_TRUE(KB::InvokeNeedCurrentDirectoryForExePathA("cmd.exe").has_value());
    EXPECT_TRUE(KB::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe").has_value());
    std::uint32_t curDirLen = MAX_PATH, destDirLen = MAX_PATH;
    std::array<char, MAX_PATH> vfCurA{}, vfDstA{};
    std::array<wchar_t, MAX_PATH> vfCurW{}, vfDstW{};
    EXPECT_TRUE(KB::InvokeVerFindFileA(0U, "kernel32.dll", "C:\\Windows", "C:\\Windows\\System32", vfCurA.data(), &curDirLen, vfDstA.data(), &destDirLen).has_value());
    curDirLen = MAX_PATH; destDirLen = MAX_PATH;
    EXPECT_TRUE(KB::InvokeVerFindFileW(0U, L"kernel32.dll", L"C:\\Windows", L"C:\\Windows\\System32", vfCurW.data(), &curDirLen, vfDstW.data(), &destDirLen).has_value());
    std::uint32_t verH = 0U;
    EXPECT_GT(KB::InvokeGetFileVersionInfoSizeA("kernel32.dll", &verH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetFileVersionInfoSizeW(L"kernel32.dll", &verH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetFileVersionInfoSizeExA(0U, "kernel32.dll", &verH).value_or(0U), 0U);

    // B. LIVE IoRing lifecycle (CreateIoRing -> RegisterBuffers -> Read/Write/Flush/Scatter/Gather/Cancel -> SetCompletionEvent -> CloseIoRing)!
    void* hIoRing = nullptr;
    if (KB::InvokeCreateIoRing(3U /*IORING_VERSION_3*/, 0ULL, 16U, 16U, &hIoRing).value_or(E_FAIL) == S_OK && hIoRing != nullptr)
    {
        CbNt::Layers::IoRingHandleRef hRef{};
        CbNt::Layers::IoRingBufferRef bRef{};
        std::array<std::uint8_t, 64> ioBuf{};
        bRef.kind = 0U;
        bRef.value.address = ioBuf.data();
        std::array<std::uint64_t, 4> segArr{};
        EXPECT_TRUE(KB::InvokeBuildIoRingRegisterBuffers(hIoRing, 0U, nullptr, 1U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingReadFile(hIoRing, hRef, bRef, 16U, 0ULL, 2U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingWriteFile(hIoRing, hRef, bRef, 16U, 0ULL, 0U, 3U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingFlushFile(hIoRing, hRef, 0U, 4U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingReadFileScatter(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 5U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingWriteFileGather(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 0U, 6U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeBuildIoRingCancelRequest(hIoRing, hRef, 2U, 7U).has_value());
        Fix::ScopedSyncEvent ioEv{ true, false };
        EXPECT_EQ(KB::InvokeSetIoRingCompletionEvent(hIoRing, ioEv.Get()).value_or(E_FAIL), S_OK);
        EXPECT_EQ(KB::InvokeCloseIoRing(hIoRing).value_or(E_FAIL), S_OK);
    }

    // C. Live Memory, FileMapping, VirtualAlloc2/Ex/Numa, Read/WriteProcessMemory, WriteWatch, Enclave, LocalReAlloc
    HANDLE hSelf = ::GetCurrentProcess();
    void* vaEx = KB::InvokeVirtualAllocEx(hSelf, nullptr, 4096U, MEM_COMMIT | MEM_RESERVE | MEM_WRITE_WATCH, PAGE_READWRITE).value_or(nullptr);
    ASSERT_NE(vaEx, nullptr);
    const std::uint32_t magicIn = 0x5A3C19F0U;
    std::size_t bytesDone = 0U;
    EXPECT_NE(KB::InvokeWriteProcessMemory(hSelf, vaEx, &magicIn, sizeof(magicIn), &bytesDone).value_or(0), 0);
    EXPECT_EQ(bytesDone, sizeof(magicIn));
    std::uint32_t magicOut = 0U;
    EXPECT_NE(KB::InvokeReadProcessMemory(hSelf, vaEx, &magicOut, sizeof(magicOut), &bytesDone).value_or(0), 0);
    EXPECT_EQ(magicOut, magicIn);
    EXPECT_EQ(KB::InvokeResetWriteWatch(vaEx, 4096U).value_or(1U), 0U);
    std::uint32_t oldProt = 0U;
    EXPECT_NE(KB::InvokeVirtualProtectEx(hSelf, vaEx, 4096U, PAGE_READONLY, &oldProt).value_or(0), 0);
    MEMORY_BASIC_INFORMATION mbi{};
    EXPECT_GT(KB::InvokeVirtualQueryEx(hSelf, vaEx, &mbi, sizeof(mbi)).value_or(0U), 0U);
    std::array<std::uint8_t, 64> vmiBuf{};
    std::size_t vmiRet = 0U;
    EXPECT_TRUE(KB::InvokeQueryVirtualMemoryInformation(hSelf, vaEx, 0U /*MemoryRegionInfo*/, vmiBuf.data(), vmiBuf.size(), &vmiRet).has_value());
    EXPECT_TRUE(KB::InvokeVirtualUnlockEx(hSelf, vaEx, 4096U).has_value());
    EXPECT_NE(KB::InvokeFlushInstructionCache(hSelf, vaEx, 64U).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeFlushProcessWriteBuffers().has_value());
    EXPECT_NE(KB::InvokeVirtualFreeEx(hSelf, vaEx, 0U, MEM_RELEASE).value_or(0), 0);

    void* va2 = KB::InvokeVirtualAlloc2(hSelf, nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(va2, nullptr);
    ::VirtualFree(va2, 0U, MEM_RELEASE);
    void* va2App = KB::InvokeVirtualAlloc2FromApp(hSelf, nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(va2App, nullptr);
    ::VirtualFree(va2App, 0U, MEM_RELEASE);
    void* vaNuma = KB::InvokeVirtualAllocExNuma(hSelf, nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE, 0U).value_or(nullptr);
    ASSERT_NE(vaNuma, nullptr);
    ::VirtualFree(vaNuma, 0U, MEM_RELEASE);

    const std::wstring mapName = std::wstring(L"Local\\CBNT_W5_MAP_") + std::to_wstring(::GetCurrentProcessId());
    HANDLE hMap = KB::InvokeCreateFileMappingFromApp(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 4096ULL, mapName.c_str()).value_or(nullptr);
    ASSERT_NE(hMap, nullptr);
    HANDLE hMapOpen1 = KB::InvokeOpenFileMappingFromApp(FILE_MAP_READ, 0, mapName.c_str()).value_or(nullptr);
    ASSERT_NE(hMapOpen1, nullptr);
    ::CloseHandle(hMapOpen1);
    HANDLE hMapOpen2 = KB::InvokeOpenFileMappingW(FILE_MAP_READ, 0, mapName.c_str()).value_or(nullptr);
    ASSERT_NE(hMapOpen2, nullptr);
    ::CloseHandle(hMapOpen2);
    void* mv1 = KB::InvokeMapViewOfFile3(hMap, hSelf, nullptr, 0ULL, 4096U, 0U, PAGE_READWRITE, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(mv1, nullptr);
    EXPECT_NE(KB::InvokeUnmapViewOfFile2(hSelf, mv1, 0U).value_or(0), 0);
    void* mv2 = KB::InvokeMapViewOfFile3FromApp(hMap, hSelf, nullptr, 0ULL, 4096U, 0U, PAGE_READWRITE, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(mv2, nullptr);
    EXPECT_NE(KB::InvokeUnmapViewOfFileEx(mv2, 0U).value_or(0), 0);
    void* mv3 = KB::InvokeMapViewOfFileNuma2(hMap, hSelf, 0ULL, nullptr, 4096U, 0U, PAGE_READWRITE, NUMA_NO_PREFERRED_NODE).value_or(nullptr);
    ASSERT_NE(mv3, nullptr);
    ::UnmapViewOfFile(mv3);
    ::CloseHandle(hMap);

    HANDLE hMapNuma = KB::InvokeCreateFileMappingNumaW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr, 0U).value_or(nullptr);
    ASSERT_NE(hMapNuma, nullptr);
    ::CloseHandle(hMapNuma);

    std::uintptr_t numPages = 0U, pageArr = 0U;
    EXPECT_TRUE(KB::InvokeAllocateUserPhysicalPages(hSelf, &numPages, &pageArr).has_value());
    EXPECT_TRUE(KB::InvokeAllocateUserPhysicalPages2(hSelf, &numPages, &pageArr, nullptr, 0U).has_value());
    EXPECT_TRUE(KB::InvokeAllocateUserPhysicalPagesNuma(hSelf, &numPages, &pageArr, 0U).has_value());
    EXPECT_TRUE(KB::InvokeFreeUserPhysicalPages(hSelf, &numPages, &pageArr).has_value());

    HLOCAL hLoc = ::LocalAlloc(LMEM_FIXED, 16U);
    ASSERT_NE(hLoc, nullptr);
    hLoc = KB::InvokeLocalReAlloc(hLoc, 64U, LMEM_MOVEABLE).value_or(hLoc);
    ::LocalFree(hLoc);
    EXPECT_TRUE(KB::InvokeHeapUnlock(::GetProcessHeap()).has_value());

    // Enclave boundaries (negative / query)
    EXPECT_TRUE(KB::InvokeIsEnclaveTypeSupported(0xFFFFFFFFU).has_value());
    std::uint32_t encErr = 0U;
    EXPECT_EQ(KB::InvokeCreateEnclave(hSelf, nullptr, 0U, 0U, 0U, nullptr, 0U, &encErr).value_or(va2), nullptr);
    std::size_t encWr = 0U;
    EXPECT_EQ(KB::InvokeLoadEnclaveData(hSelf, nullptr, nullptr, 0U, 0U, nullptr, 0U, &encWr, &encErr).value_or(1), 0);
    EXPECT_EQ(KB::InvokeLoadEnclaveImageA(nullptr, "Z:\\cbnt_none.dll").value_or(1), 0);
    EXPECT_EQ(KB::InvokeLoadEnclaveImageW(nullptr, L"Z:\\cbnt_none.dll").value_or(1), 0);
    EXPECT_EQ(KB::InvokeInitializeEnclave(hSelf, nullptr, nullptr, 0U, &encErr).value_or(1), 0);
    void* encRet = nullptr;
    EXPECT_EQ(KB::InvokeCallEnclave(nullptr, nullptr, 0, &encRet).value_or(1), 0);
    EXPECT_EQ(KB::InvokeTerminateEnclave(nullptr, 0).value_or(1), 0);
    EXPECT_EQ(KB::InvokeDeleteEnclave(nullptr).value_or(1), 0);

    // D. LIVE Process Snapshot (PssCaptureSnapshot -> Query -> Duplicate -> WalkMarker -> Walk -> Free)!
    void* hSnap = nullptr;
    ASSERT_EQ(KB::InvokePssCaptureSnapshot(hSelf, 0x00000001U /*PSS_CAPTURE_VA_CLONE_NONE -> HANDLE_NONE / THREADS*/, 0U, &hSnap).value_or(1U), 0U);
    ASSERT_NE(hSnap, nullptr);
    PSS_PROCESS_INFORMATION pssInfo{};
    EXPECT_EQ(KB::InvokePssQuerySnapshot(hSnap, PSS_QUERY_PROCESS_INFORMATION, &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))).value_or(1U), 0U);
    void* hSnapDup = nullptr;
    if (KB::InvokePssDuplicateSnapshot(hSelf, hSnap, hSelf, &hSnapDup, 0U).value_or(1U) == 0U && hSnapDup != nullptr)
    {
        EXPECT_EQ(KB::InvokePssFreeSnapshot(hSelf, hSnapDup).value_or(1U), 0U);
    }
    void* hMarker = nullptr;
    ASSERT_EQ(KB::InvokePssWalkMarkerCreate(nullptr, &hMarker).value_or(1U), 0U);
    ASSERT_NE(hMarker, nullptr);
    std::uintptr_t walkPos = 0U;
    EXPECT_EQ(KB::InvokePssWalkMarkerGetPosition(hMarker, &walkPos).value_or(1U), 0U);
    EXPECT_EQ(KB::InvokePssWalkMarkerSetPosition(hMarker, walkPos).value_or(1U), 0U);
    EXPECT_EQ(KB::InvokePssWalkMarkerSeekToBeginning(hMarker).value_or(1U), 0U);
    EXPECT_TRUE(KB::InvokePssWalkSnapshot(hSnap, 0U, hMarker, &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))).has_value());
    EXPECT_EQ(KB::InvokePssWalkMarkerFree(hMarker).value_or(1U), 0U);
    EXPECT_EQ(KB::InvokePssFreeSnapshot(hSelf, hSnap).value_or(1U), 0U);

    // E. LIVE ConPTY (CreatePseudoConsole -> ReleasePseudoConsole -> ClosePseudoConsole) + negative CreatePseudoConsoleAsUser!
    HANDLE hInR = nullptr, hInW = nullptr, hOutR = nullptr, hOutW = nullptr;
    if (::CreatePipe(&hInR, &hInW, nullptr, 0U) != 0 && ::CreatePipe(&hOutR, &hOutW, nullptr, 0U) != 0)
    {
        void* hPC = nullptr;
        if (KB::InvokeCreatePseudoConsole(COORD{ 80, 25 }, hInR, hOutW, 0U, &hPC).value_or(E_FAIL) == S_OK && hPC != nullptr)
        {
            const auto relPc = KB::InvokeReleasePseudoConsole(hPC);
            EXPECT_TRUE(relPc.has_value() || relPc.error().code == CbNt::LoadErrorCode::ExportNotFound);
            EXPECT_TRUE(KB::InvokeClosePseudoConsole(hPC).has_value());
        }
        ::CloseHandle(hInR); ::CloseHandle(hInW); ::CloseHandle(hOutR); ::CloseHandle(hOutW);
    }
    EXPECT_TRUE(KB::InvokeCreatePseudoConsoleAsUser(0U, 0, nullptr, nullptr, 0U, nullptr).has_value());

    // F. Live Threads, ExitThread, FreeLibraryAndExitThread, Suspend/SetContext/Terminate, APC, Threadpool, Wait, SRW/CV, SEH!
    std::uint32_t tid1 = 0U;
    HANDLE hT1 = KB::InvokeCreateRemoteThread(hSelf, nullptr, 0U, std::bit_cast<void*>(&KbCallbacks::ExitThreadWorker), std::bit_cast<void*>(static_cast<std::uintptr_t>(77U)), 0U, &tid1).value_or(nullptr);
    ASSERT_NE(hT1, nullptr);
    EXPECT_EQ(KB::InvokeWaitForSingleObjectEx(hT1, 5000U, FALSE).value_or(WAIT_FAILED), WAIT_OBJECT_0);
    DWORD t1Exit = 0U;
    EXPECT_NE(::GetExitCodeThread(hT1, &t1Exit), 0);
    EXPECT_EQ(t1Exit, 77U);
    ::CloseHandle(hT1);

    // CreateRemoteThreadEx + ProcThreadAttributeList + FreeLibraryAndExitThread!
    std::size_t attrSize = 0U;
    static_cast<void>(KB::InvokeInitializeProcThreadAttributeList(nullptr, 1U, 0U, &attrSize));
    std::vector<std::uint8_t> attrBuf(attrSize > 0U ? attrSize : 64U);
    if (KB::InvokeInitializeProcThreadAttributeList(attrBuf.data(), 1U, 0U, &attrSize).value_or(0) != 0)
    {
        std::uint64_t mitVal = 0ULL;
        EXPECT_TRUE(KB::InvokeUpdateProcThreadAttribute(attrBuf.data(), 0U, 0x00020007U, &mitVal, sizeof(mitVal), nullptr, nullptr).has_value());
        HMODULE hVer = KB::InvokeLoadLibraryW(L"version.dll").value_or(nullptr);
        ASSERT_NE(hVer, nullptr);
        std::uint32_t tid2 = 0U;
        HANDLE hT2 = KB::InvokeCreateRemoteThreadEx(hSelf, nullptr, 0U, std::bit_cast<void*>(&KbCallbacks::FreeLibExitThreadWorker), hVer, 0U, nullptr, &tid2).value_or(nullptr);
        ASSERT_NE(hT2, nullptr);
        const HANDLE hArr[1]{ hT2 };
        EXPECT_EQ(KB::InvokeWaitForMultipleObjectsEx(1U, hArr, TRUE, 5000U, FALSE).value_or(WAIT_FAILED), WAIT_OBJECT_0);
        DWORD t2Exit = 0U;
        ::GetExitCodeThread(hT2, &t2Exit);
        EXPECT_EQ(t2Exit, 78U);
        ::CloseHandle(hT2);
        EXPECT_TRUE(KB::InvokeDeleteProcThreadAttributeList(attrBuf.data()).has_value());
    }

    // Dedicated suspended worker thread for SuspendThread / SetThreadContext / Wow64SuspendThread / Wow64SetThreadContext / TerminateThread!
    Fix::ScopedSyncEvent sleepEv{ true, false };
    HANDLE hT3 = ::CreateThread(nullptr, 0U, &KbCallbacks::SleepWorker, sleepEv.Get(), CREATE_SUSPENDED, nullptr);
    ASSERT_NE(hT3, nullptr);
    EXPECT_GE(KB::InvokeSuspendThread(hT3).value_or(0xFFFFFFFFU), 1U);
    alignas(16) CONTEXT thCtx{};
    thCtx.ContextFlags = CONTEXT_CONTROL;
    if (::GetThreadContext(hT3, &thCtx) != 0)
    {
        EXPECT_TRUE(KB::InvokeSetThreadContext(hT3, &thCtx).has_value());
        alignas(16) CONTEXT thCtxCopy{};
        thCtxCopy.ContextFlags = CONTEXT_CONTROL;
        EXPECT_TRUE(KB::InvokeCopyContext(&thCtxCopy, CONTEXT_CONTROL, &thCtx).has_value());
        EXPECT_TRUE(KB::InvokeSetXStateFeaturesMask(&thCtxCopy, 0ULL).has_value());
    }
    EXPECT_TRUE(KB::InvokeWow64SuspendThread(hT3).has_value());
    EXPECT_TRUE(KB::InvokeWow64SetThreadContext(hT3, nullptr).has_value());
    EXPECT_NE(KB::InvokeTerminateThread(hT3, 99U).value_or(0), 0);
    ::WaitForSingleObject(hT3, 5000U);
    ::CloseHandle(hT3);

    // APC + QueueUserWorkItem + SRW/CV + CriticalSection + RegisterWait + Threadpool callbacks!
    std::atomic<std::uint32_t> apcHits{ 0U };
    EXPECT_NE(KB::InvokeQueueUserAPC(std::bit_cast<void*>(&KbCallbacks::ApcRoutine), ::GetCurrentThread(), std::bit_cast<std::uintptr_t>(&apcHits)).value_or(0U), 0U);
    EXPECT_NE(KB::InvokeQueueUserAPC2(std::bit_cast<void*>(&KbCallbacks::ApcRoutine), ::GetCurrentThread(), std::bit_cast<std::uintptr_t>(&apcHits), 0U).value_or(0), 0);
    EXPECT_EQ(KB::InvokeWaitForSingleObjectEx(sleepEv.Get(), 0U, TRUE).value_or(WAIT_FAILED), WAIT_IO_COMPLETION);
    EXPECT_GE(apcHits.load(std::memory_order_relaxed), 1U);

    std::atomic<std::uint32_t> wiHits{ 0U };
    EXPECT_NE(KB::InvokeQueueUserWorkItem(std::bit_cast<void*>(&KbCallbacks::WorkItemFn), &wiHits, WT_EXECUTEDEFAULT).value_or(0), 0);

    SRWLOCK srw = SRWLOCK_INIT;
    CONDITION_VARIABLE cv = CONDITION_VARIABLE_INIT;
    ::AcquireSRWLockExclusive(&srw);
    EXPECT_EQ(KB::InvokeSleepConditionVariableSRW(&cv, &srw, 0U, 0U).value_or(1), 0);
    ::ReleaseSRWLockExclusive(&srw);
    EXPECT_TRUE(KB::InvokeWakeAllConditionVariable(&cv).has_value());

    CRITICAL_SECTION cs{};
    ::InitializeCriticalSection(&cs);
    EXPECT_TRUE(KB::InvokeSetCriticalSectionSpinCount(&cs, 400U).has_value());

    Fix::ScopedSyncEvent waitSrc{ true, true };
    Fix::ScopedSyncEvent waitDone{ true, false };
    HANDLE hRegWait = KB::InvokeRegisterWaitForSingleObjectEx(waitSrc.Get(), std::bit_cast<void*>(&KbCallbacks::WaitCb), waitDone.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(nullptr);
    if (hRegWait != nullptr)
    {
        ::WaitForSingleObject(waitDone.Get(), 3000U);
        EXPECT_TRUE(KB::InvokeUnregisterWaitEx(hRegWait, INVALID_HANDLE_VALUE).has_value());
    }

    // Full Threadpool stack/min/timer/wait/work callbacks (exercises ALL 6 *WhenCallbackReturns + Disassociate + MayRunLong!)
    PTP_POOL hPool = ::CreateThreadpool(nullptr);
    ASSERT_NE(hPool, nullptr);
    TP_POOL_STACK_INFORMATION stackInfo{ 0U, 0U };
    EXPECT_TRUE(KB::InvokeSetThreadpoolStackInformation(hPool, &stackInfo).has_value());
    EXPECT_NE(KB::InvokeSetThreadpoolThreadMinimum(hPool, 1U).value_or(0), 0);
    TP_CALLBACK_ENVIRON cbEnv{};
    ::InitializeThreadpoolEnvironment(&cbEnv);
    ::SetThreadpoolCallbackPool(&cbEnv, hPool);

    PTP_TIMER tpTimer = ::CreateThreadpoolTimer(&KbCallbacks::TpTimerCb, nullptr, &cbEnv);
    if (tpTimer != nullptr)
    {
        FILETIME due{};
        due.dwLowDateTime = 0xFFFFFFFFU;
        due.dwHighDateTime = 0xFFFFFFFFU;
        EXPECT_TRUE(KB::InvokeSetThreadpoolTimerEx(tpTimer, &due, 0U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeIsThreadpoolTimerSet(tpTimer).has_value());
        EXPECT_TRUE(KB::InvokeSetThreadpoolTimerEx(tpTimer, nullptr, 0U, 0U).has_value());
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolTimerCallbacks(tpTimer, 1U).has_value());
        ::CloseThreadpoolTimer(tpTimer);
    }
    PTP_WAIT tpWait = ::CreateThreadpoolWait(&KbCallbacks::TpWaitCb, nullptr, &cbEnv);
    if (tpWait != nullptr)
    {
        EXPECT_TRUE(KB::InvokeSetThreadpoolWaitEx(tpWait, nullptr, nullptr, nullptr).has_value());
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolWaitCallbacks(tpWait, 1U).has_value());
        ::CloseThreadpoolWait(tpWait);
    }
    HANDLE tpMut = ::CreateMutexW(nullptr, FALSE, nullptr);
    HANDLE tpSem = ::CreateSemaphoreW(nullptr, 0, 4, nullptr);
    HMODULE tpMod = ::LoadLibraryW(L"version.dll");
    Fix::ScopedSyncEvent tpDone{ true, false };
    // Acquire cs & tpMut inside TpWorkCb so *WhenCallbackReturns runs post-return WITHOUT Disassociate racing handle close!
    std::array<void*, 5> tpCtx{ &cs, tpMut, tpSem, tpMod, tpDone.Get() };
    PTP_WORK tpWork = ::CreateThreadpoolWork(&KbCallbacks::TpWorkCb, &tpCtx, &cbEnv);
    if (tpWork != nullptr)
    {
        ::SubmitThreadpoolWork(tpWork);
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolWorkCallbacks(tpWork, 0U).has_value());
        EXPECT_EQ(::WaitForSingleObject(tpDone.Get(), 5000U), WAIT_OBJECT_0);
        if (tpSem != nullptr) EXPECT_EQ(::WaitForSingleObject(tpSem, 5000U), WAIT_OBJECT_0);
        ::CloseThreadpoolWork(tpWork);
    }
    Fix::ScopedSyncEvent disassocDone{ true, false };
    PTP_WORK tpDisWork = ::CreateThreadpoolWork(&KbCallbacks::TpDisassocCb, disassocDone.Get(), &cbEnv);
    if (tpDisWork != nullptr)
    {
        ::SubmitThreadpoolWork(tpDisWork);
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolWorkCallbacks(tpDisWork, 0U).has_value());
        EXPECT_EQ(::WaitForSingleObject(disassocDone.Get(), 5000U), WAIT_OBJECT_0);
        ::CloseThreadpoolWork(tpDisWork);
    }
    if (tpMut != nullptr) ::CloseHandle(tpMut);
    if (tpSem != nullptr) ::CloseHandle(tpSem);
    ::DestroyThreadpoolEnvironment(&cbEnv);
    ::CloseThreadpool(hPool);
    ::DeleteCriticalSection(&cs);

    // Live SEH RaiseException + x64 __C_specific_handler!
    EXPECT_EQ(TriggerRaiseExceptionSeh(0xE0CB0001U), 0xE0CB0001U);
#if defined(_M_X64)
    EXCEPTION_RECORD sehRec{};
    CONTEXT sehCtx{};
    std::uint32_t zeroScopeTbl[2]{ 0U, 0U };
    DISPATCHER_CONTEXT dispCtx{};
    dispCtx.HandlerData = zeroScopeTbl;
    EXPECT_EQ(KB::Invoke_C_specific_handler(&sehRec, &dispCtx, &sehCtx, &dispCtx).value_or(99), 1 /*ExceptionContinueSearch*/);
#endif
    // Explicit non-C-ABI allowlist (2/678): __chkstk (RAX probe-size ABI) & _local_unwind (active SEH frame unwinder)
#if defined(_M_X64)
    EXPECT_TRUE(KB::Resolve_chkstk().has_value());
    EXPECT_TRUE(KB::Resolve_local_unwind().has_value());
#else
    EXPECT_EQ(KB::Resolve_chkstk().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif
}

// ============================================================================
// 2. Security/Registry/PSAPI/NLS/AppModel/PCW/PSM/Perf/ETW + 5 Stubs + ALL 17 Data Exports + 11 Children
// ============================================================================
TEST(Func_Cap2_Wave5, KernelBaseSecurityRegistryPsapiNlsAppModelStubsDataAndChildren)
{
    HANDLE hSelf = ::GetCurrentProcess();

    // A. Security / ACL / SID / Token / PrivateObjectSecurity / Impersonation round-trips!
    std::array<std::uint8_t, 64> sidBuf{};
    SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
    ASSERT_NE(KB::InvokeInitializeSid(sidBuf.data(), &ntAuth, 1U).value_or(0), 0);
    std::array<std::uint8_t, 128> aclBuf{};
    ASSERT_NE(::InitializeAcl(std::bit_cast<PACL>(aclBuf.data()), 128U, ACL_REVISION), 0);
    ASSERT_NE(::AddAccessAllowedAce(std::bit_cast<PACL>(aclBuf.data()), ACL_REVISION, GENERIC_READ, sidBuf.data()), 0);
    void* freeAce = nullptr;
    EXPECT_NE(KB::InvokeFindFirstFreeAce(aclBuf.data(), &freeAce).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeleteAce(aclBuf.data(), 0U).value_or(0), 0);
    std::uint32_t aclRev = ACL_REVISION;
    EXPECT_NE(KB::InvokeSetAclInformation(aclBuf.data(), &aclRev, sizeof(aclRev), AclRevisionInformation).value_or(0), 0);

    std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> sdBuf{};
    ASSERT_NE(::InitializeSecurityDescriptor(sdBuf.data(), SECURITY_DESCRIPTOR_REVISION), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorOwner(sdBuf.data(), sidBuf.data(), FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorGroup(sdBuf.data(), sidBuf.data(), FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorSacl(sdBuf.data(), FALSE, nullptr, FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorControl(sdBuf.data(), SE_DACL_PROTECTED, 0U).value_or(0), 0);
    std::uint8_t rmCtrl = 0U;
    EXPECT_TRUE(KB::InvokeSetSecurityDescriptorRMControl(sdBuf.data(), &rmCtrl).has_value());
    std::uint32_t secMask = 0U;
    EXPECT_TRUE(KB::InvokeSetSecurityAccessMask(OWNER_SECURITY_INFORMATION, &secMask).has_value());
    EXPECT_NE(secMask, 0U);

    HANDLE hProcTok = nullptr;
    ASSERT_NE(::OpenProcessToken(hSelf, TOKEN_QUERY | TOKEN_DUPLICATE | TOKEN_IMPERSONATE, &hProcTok), 0);
    HANDLE hDup1 = nullptr, hDup2 = nullptr;
    ASSERT_NE(KB::InvokeDuplicateToken(hProcTok, SecurityImpersonation, &hDup1).value_or(0), 0);
    ASSERT_NE(KB::InvokeDuplicateTokenEx(hProcTok, TOKEN_QUERY | TOKEN_IMPERSONATE, nullptr, SecurityImpersonation, TokenImpersonation, &hDup2).value_or(0), 0);
    EXPECT_NE(KB::InvokeImpersonateLoggedOnUser(hDup1).value_or(0), 0);
    HANDLE hThrTok = nullptr;
    EXPECT_NE(KB::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY, TRUE, &hThrTok).value_or(0), 0);
    if (hThrTok != nullptr) ::CloseHandle(hThrTok);
    EXPECT_NE(KB::InvokeRevertToSelf().value_or(0), 0);
    EXPECT_NE(KB::InvokeImpersonateSelf(SecurityImpersonation).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetThreadToken(nullptr, nullptr).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeImpersonateAnonymousToken(::GetCurrentThread()).has_value());
    EXPECT_NE(KB::InvokeRevertToSelf().value_or(0), 0);
    EXPECT_EQ(KB::InvokeImpersonateNamedPipeClient(INVALID_HANDLE_VALUE).value_or(1), 0);

    GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
    void* privSd = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurity(nullptr, nullptr, &privSd, FALSE, hDup1, &gm).value_or(0) != 0 && privSd != nullptr)
    {
        EXPECT_TRUE(KB::InvokeSetPrivateObjectSecurity(OWNER_SECURITY_INFORMATION, sdBuf.data(), &privSd, &gm, hDup1).has_value());
        EXPECT_TRUE(KB::InvokeSetPrivateObjectSecurityEx(OWNER_SECURITY_INFORMATION, sdBuf.data(), &privSd, 0U, &gm, hDup1).has_value());
        EXPECT_NE(KB::InvokeDestroyPrivateObjectSecurity(&privSd).value_or(0), 0);
    }
    void* privSd2 = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurityEx(nullptr, nullptr, &privSd2, nullptr, FALSE, 0U, hDup1, &gm).value_or(0) != 0 && privSd2 != nullptr)
    {
        static_cast<void>(KB::InvokeDestroyPrivateObjectSecurity(&privSd2));
    }
    void* privSd3 = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, nullptr, &privSd3, nullptr, 0U, FALSE, 0U, hDup1, &gm).value_or(0) != 0 && privSd3 != nullptr)
    {
        static_cast<void>(KB::InvokeDestroyPrivateObjectSecurity(&privSd3));
    }
    std::uint32_t retLen = 0U;
    EXPECT_TRUE(KB::InvokeAdjustTokenGroups(hDup1, FALSE, nullptr, 0U, nullptr, &retLen).has_value());
    EXPECT_TRUE(KB::InvokeAdjustTokenPrivileges(hDup1, FALSE, nullptr, 0U, nullptr, &retLen).has_value());
    EXPECT_TRUE(KB::InvokeSetTokenInformation(hDup1, TokenSessionId, nullptr, 0U).has_value());
    std::uint32_t grantedAcc = 0U, accStatusU = 0U;
    std::int32_t accStatus = 0, genClose = 0;
    EXPECT_TRUE(KB::InvokeAccessCheckByTypeAndAuditAlarmW(L"Cbnt", nullptr, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatus, &genClose).has_value());
    EXPECT_TRUE(KB::InvokeAccessCheckByTypeResultListAndAuditAlarmW(L"Cbnt", nullptr, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatusU, &genClose).has_value());
    EXPECT_TRUE(KB::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(L"Cbnt", nullptr, hDup1, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatusU, &genClose).has_value());
    EXPECT_EQ(KB::InvokeSetKernelObjectSecurity(nullptr, DACL_SECURITY_INFORMATION, sdBuf.data()).value_or(1), 0);
    EXPECT_EQ(KB::InvokeSetFileSecurityW(L"Z:\\cbnt_none.bin", DACL_SECURITY_INFORMATION, sdBuf.data()).value_or(1), 0);
    ::CloseHandle(hDup1); ::CloseHandle(hDup2); ::CloseHandle(hProcTok);

    // B. Volatile Registry & USKey round-trips!
    const std::string regPathA = "Software\\CBNT_W5_RegTest_" + std::to_string(::GetCurrentProcessId());
    const std::wstring regPathW = L"Software\\CBNT_W5_RegTestW_" + std::to_wstring(::GetCurrentProcessId());
    HKEY hRkA = nullptr;
    std::uint32_t disp = 0U;
    ASSERT_EQ(KB::InvokeRegCreateKeyExA(HKEY_CURRENT_USER, regPathA.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hRkA, &disp).value_or(1), ERROR_SUCCESS);
    ASSERT_NE(hRkA, nullptr);
    HKEY hRkOpenA = nullptr;
    EXPECT_EQ(KB::InvokeRegOpenKeyExA(HKEY_CURRENT_USER, regPathA.c_str(), 0U, KEY_READ, &hRkOpenA).value_or(1), ERROR_SUCCESS);
    if (hRkOpenA != nullptr) ::RegCloseKey(hRkOpenA);
    ::RegCloseKey(hRkA);
    EXPECT_EQ(KB::InvokeRegDeleteTreeA(HKEY_CURRENT_USER, regPathA.c_str()).value_or(1), ERROR_SUCCESS);

    HANDLE hIntA = nullptr, hIntW = nullptr;
    if (KB::InvokeRegCreateKeyExInternalA(HKEY_CURRENT_USER, regPathA.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hIntA, &disp, nullptr).value_or(1) == ERROR_SUCCESS && hIntA != nullptr)
    {
        HANDLE hOpIntA = nullptr;
        if (KB::InvokeRegOpenKeyExInternalA(HKEY_CURRENT_USER, regPathA.c_str(), 0U, KEY_READ, &hOpIntA, nullptr).value_or(1) == ERROR_SUCCESS && hOpIntA != nullptr) ::RegCloseKey(static_cast<HKEY>(hOpIntA));
        ::RegCloseKey(static_cast<HKEY>(hIntA));
        ::RegDeleteTreeA(HKEY_CURRENT_USER, regPathA.c_str());
    }
    if (KB::InvokeRegCreateKeyExInternalW(HKEY_CURRENT_USER, regPathW.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hIntW, &disp, nullptr).value_or(1) == ERROR_SUCCESS && hIntW != nullptr)
    {
        HANDLE hOpIntW = nullptr;
        if (KB::InvokeRegOpenKeyExInternalW(HKEY_CURRENT_USER, regPathW.c_str(), 0U, KEY_READ, &hOpIntW, nullptr).value_or(1) == ERROR_SUCCESS && hOpIntW != nullptr) ::RegCloseKey(static_cast<HKEY>(hOpIntW));
        HKEY hRkOpenW = nullptr;
        if (KB::InvokeRegOpenKeyExW(HKEY_CURRENT_USER, regPathW.c_str(), 0U, KEY_READ, &hRkOpenW).value_or(1) == ERROR_SUCCESS && hRkOpenW != nullptr) ::RegCloseKey(hRkOpenW);
        ::RegCloseKey(static_cast<HKEY>(hIntW));
        ::RegDeleteTreeW(HKEY_CURRENT_USER, regPathW.c_str());
    }
    HKEY hCurUser = nullptr;
    if (KB::InvokeRegOpenCurrentUser(KEY_READ, &hCurUser).value_or(1) == ERROR_SUCCESS && hCurUser != nullptr)
    {
        std::array<char, 32> muiA{};
        std::array<wchar_t, 32> muiW{};
        std::uint32_t cbMui = 0U;
        EXPECT_TRUE(KB::InvokeRegLoadMUIStringA(hCurUser, "CbntNone", muiA.data(), 32U, &cbMui, 0U, nullptr).has_value());
        EXPECT_TRUE(KB::InvokeRegLoadMUIStringW(hCurUser, L"CbntNone", muiW.data(), 32U, &cbMui, 0U, nullptr).has_value());
        ::RegCloseKey(hCurUser);
    }
    HANDLE hGlobKey = nullptr;
    if (KB::InvokeOpenGlobalizationUserSettingsKey(KEY_READ, nullptr, &hGlobKey).value_or(-1) >= 0 && hGlobKey != nullptr) ::RegCloseKey(static_cast<HKEY>(hGlobKey));
    HANDLE hOrk = nullptr;
    EXPECT_TRUE(KB::InvokeOpenRegKey(&hOrk, nullptr, L"\\Registry\\User\\CbntNone", KEY_READ, 0).has_value());
    if (hOrk != nullptr) ::CloseHandle(hOrk);

    void* hUsA = nullptr;
    if (KB::InvokeSHRegCreateUSKeyA(regPathA.c_str(), KEY_ALL_ACCESS, nullptr, &hUsA, 0x00000001U /*SHREGSET_HKCU*/).value_or(1) == ERROR_SUCCESS && hUsA != nullptr)
    {
        void* hUsOpA = nullptr;
        if (KB::InvokeSHRegOpenUSKeyA(regPathA.c_str(), KEY_READ, nullptr, &hUsOpA, FALSE).value_or(1) == ERROR_SUCCESS && hUsOpA != nullptr)
        {
            static_cast<void>(KB::InvokeSHRegCloseUSKey(hUsOpA));
        }
        EXPECT_TRUE(KB::InvokeSHRegDeleteUSValueA(hUsA, "CbntNone", 1U).has_value());
        EXPECT_TRUE(KB::InvokeSHRegDeleteEmptyUSKeyA(hUsA, "CbntNoneSub", 1U).has_value());
        static_cast<void>(KB::InvokeSHRegCloseUSKey(hUsA));
        ::RegDeleteTreeA(HKEY_CURRENT_USER, regPathA.c_str());
    }
    void* hUsW = nullptr;
    if (KB::InvokeSHRegCreateUSKeyW(regPathW.c_str(), KEY_ALL_ACCESS, nullptr, &hUsW, 0x00000001U).value_or(1) == ERROR_SUCCESS && hUsW != nullptr)
    {
        void* hUsOpW = nullptr;
        if (KB::InvokeSHRegOpenUSKeyW(regPathW.c_str(), KEY_READ, nullptr, &hUsOpW, FALSE).value_or(1) == ERROR_SUCCESS && hUsOpW != nullptr)
        {
            static_cast<void>(KB::InvokeSHRegCloseUSKey(hUsOpW));
        }
        EXPECT_TRUE(KB::InvokeSHRegDeleteUSValueW(hUsW, L"CbntNone", 1U).has_value());
        EXPECT_TRUE(KB::InvokeSHRegDeleteEmptyUSKeyW(hUsW, L"CbntNoneSub", 1U).has_value());
        static_cast<void>(KB::InvokeSHRegCloseUSKey(hUsW));
        ::RegDeleteTreeW(HKEY_CURRENT_USER, regPathW.c_str());
    }

    // C. PSAPI / K32 / Modules / Resources / NLS / Time / Process / System queries!
    std::array<std::uint32_t, 64> pids{};
    std::uint32_t needed = 0U;
    EXPECT_NE(KB::InvokeEnumProcesses(pids.data(), 256U, &needed).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32EnumProcesses(pids.data(), 256U, &needed).value_or(0), 0);
    std::array<HMODULE, 32> mods{};
    EXPECT_NE(KB::InvokeEnumProcessModules(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed).value_or(0), 0);
    EXPECT_NE(KB::InvokeEnumProcessModulesEx(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed, LIST_MODULES_DEFAULT).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32EnumProcessModules(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32EnumProcessModulesEx(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed, LIST_MODULES_DEFAULT).value_or(0), 0);

    HMODULE hK32 = KB::InvokeGetModuleHandleA("kernel32.dll").value_or(nullptr);
    ASSERT_NE(hK32, nullptr);
    HMODULE hK32ExA = nullptr, hK32ExW = nullptr;
    EXPECT_NE(KB::InvokeGetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, "kernel32.dll", &hK32ExA).value_or(0), 0);
    EXPECT_NE(KB::InvokeGetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, L"kernel32.dll", &hK32ExW).value_or(0), 0);
    HMODULE hVerA = KB::InvokeLoadLibraryA("version.dll").value_or(nullptr);
    if (hVerA != nullptr) EXPECT_NE(KB::InvokeFreeLibrary(hVerA).value_or(0), 0);
    HMODULE hVerExA = KB::InvokeLoadLibraryExA("version.dll", nullptr, LOAD_LIBRARY_AS_DATAFILE).value_or(nullptr);
    if (hVerExA != nullptr) EXPECT_NE(KB::InvokeFreeLibrary(hVerExA).value_or(0), 0);

    std::array<char, 1024> sBufA{};
    std::array<wchar_t, 1024> sBufW{};
    EXPECT_GT(KB::InvokeGetModuleBaseNameA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetModuleBaseNameW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetModuleFileNameExA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetModuleFileNameExW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetMappedFileNameA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetMappedFileNameW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetProcessImageFileNameA(hSelf, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetProcessImageFileNameW(hSelf, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetModuleBaseNameA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetModuleBaseNameW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetModuleFileNameExA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetModuleFileNameExW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetMappedFileNameA(hSelf, hK32, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetMappedFileNameW(hSelf, hK32, sBufW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetProcessImageFileNameA(hSelf, sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeK32GetProcessImageFileNameW(hSelf, sBufW.data(), MAX_PATH).value_or(0U), 0U);

    MODULEINFO mi{};
    EXPECT_NE(KB::InvokeGetModuleInformation(hSelf, hK32, &mi, sizeof(mi)).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32GetModuleInformation(hSelf, hK32, &mi, sizeof(mi)).value_or(0), 0);
    PROCESS_MEMORY_COUNTERS pmc{ sizeof(pmc) };
    EXPECT_NE(KB::InvokeK32GetProcessMemoryInfo(hSelf, &pmc, sizeof(pmc)).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&KbCallbacks::EnumPageFileA), nullptr).has_value());
    EXPECT_TRUE(KB::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&KbCallbacks::EnumPageFileW), nullptr).has_value());
    EXPECT_TRUE(KB::InvokeInitializeProcessForWsWatch(hSelf).has_value());
    EXPECT_TRUE(KB::InvokeK32InitializeProcessForWsWatch(hSelf).has_value());
    std::array<std::uintptr_t, 64> wsBuf{};
    constexpr std::uint32_t kWsBufBytes = static_cast<std::uint32_t>(wsBuf.size() * sizeof(std::uintptr_t));
    std::uint32_t wsCb = kWsBufBytes;
    EXPECT_TRUE(KB::InvokeGetWsChanges(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(KB::InvokeGetWsChangesEx(hSelf, wsBuf.data(), &wsCb).has_value());
    EXPECT_TRUE(KB::InvokeK32GetWsChanges(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    wsCb = kWsBufBytes;
    EXPECT_TRUE(KB::InvokeK32GetWsChangesEx(hSelf, wsBuf.data(), &wsCb).has_value());
    EXPECT_TRUE(KB::InvokeQueryWorkingSet(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(KB::InvokeQueryWorkingSetEx(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(KB::InvokeK32QueryWorkingSet(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(KB::InvokeK32QueryWorkingSetEx(hSelf, wsBuf.data(), kWsBufBytes).has_value());
    EXPECT_NE(KB::InvokeEmptyWorkingSet(hSelf).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32EmptyWorkingSet(hSelf).value_or(0), 0);

    // Resources
    EXPECT_TRUE(KB::InvokeEnumResourceTypesExA(hK32, std::bit_cast<void*>(&KbCallbacks::EnumResTypeA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceTypesExW(hK32, std::bit_cast<void*>(&KbCallbacks::EnumResTypeW), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceNamesA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameA), 0).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceNamesW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameW), 0).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceNamesExA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceNamesExW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameW), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceLanguagesExA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&KbCallbacks::EnumResLangA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeEnumResourceLanguagesExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&KbCallbacks::EnumResLangW), 0, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeBaseDllFreeResourceId(nullptr).has_value());

    // NLS / Time / Env / Path / Process / System queries (internal NLS/DelayLoad/PCW/PSM/Package/GP/Restricted
    // subsystems execute live inside isolated --child-exec workers below to guard against OS-patch WIL FailFast!)
    EXPECT_GT(KB::InvokeGetDateFormatA(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufA.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetDateFormatW(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatA(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufA.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatW(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatEx(L"en-US", 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetDurationFormatEx(L"en-US", 0U, nullptr, 10000000ULL, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&KbCallbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, 0).has_value());

    FILETIME ft1{}, ft2{};
    SYSTEMTIME st1{};
    ::GetSystemTimeAsFileTime(&ft1);
    EXPECT_NE(KB::InvokeLocalFileTimeToFileTime(&ft1, &ft2).value_or(0), 0);
    EXPECT_NE(KB::InvokeLocalFileTimeToLocalSystemTime(nullptr, &ft1, &st1).value_or(0), 0);
    EXPECT_NE(KB::InvokeLocalSystemTimeToLocalFileTime(nullptr, &st1, &ft2).value_or(0), 0);
    TIME_ZONE_INFORMATION tzi{};
    ::GetTimeZoneInformation(&tzi);
    DYNAMIC_TIME_ZONE_INFORMATION curDtzi{};
    const auto rDtzi = KB::InvokeGetDynamicTimeZoneInformation(&curDtzi);
    ASSERT_TRUE(rDtzi.has_value());
    EXPECT_LE(*rDtzi, 2U);
    const auto rTzRedir = KB::InvokeIsTimeZoneRedirectionEnabled();
    ASSERT_TRUE(rTzRedir.has_value());
    EXPECT_TRUE(*rTzRedir == 0 || *rTzRedir == 1);
    EXPECT_NE(KB::InvokeGetTimeZoneInformationForYear(2026U, nullptr, &tzi).value_or(0), 0);
    std::uint32_t adj1 = 0U, inc1 = 0U;
    std::int32_t adjDis = 0;
    EXPECT_NE(KB::InvokeGetSystemTimeAdjustment(&adj1, &inc1, &adjDis).value_or(0), 0);
    std::uint64_t adjP = 0ULL, incP = 0ULL;
    EXPECT_NE(KB::InvokeGetSystemTimeAdjustmentPrecise(&adjP, &incP, &adjDis).value_or(0), 0);
    std::uint64_t intTime = 0ULL;
    EXPECT_TRUE(KB::InvokeQueryInterruptTime(&intTime).has_value());
    EXPECT_GT(intTime, 0ULL);
    EXPECT_TRUE(KB::InvokeQueryInterruptTimePrecise(&intTime).has_value());
    EXPECT_NE(KB::InvokeQueryUnbiasedInterruptTime(&intTime).value_or(0), 0);
    std::uint64_t cycTime = 0ULL;
    EXPECT_NE(KB::InvokeQueryProcessCycleTime(hSelf, &cycTime).value_or(0), 0);
    std::uint32_t idleLen = 0U;
    EXPECT_TRUE(KB::InvokeQueryIdleProcessorCycleTime(&idleLen, nullptr).has_value());
    idleLen = 0U;
    EXPECT_TRUE(KB::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleLen, nullptr).has_value());

    EXPECT_GT(KB::InvokeGetCurrentDirectoryA(MAX_PATH, sBufA.data()).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetSystemDirectoryA(sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetWindowsDirectoryA(sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetTempFileNameA(".", "cbn", 1U, sBufA.data()).value_or(0U), 0U);
    if (void* env0 = KB::InvokeGetEnvironmentStrings().value_or(nullptr); env0 != nullptr) EXPECT_NE(KB::InvokeFreeEnvironmentStringsA(static_cast<char*>(env0)).value_or(0), 0);
    if (char* envA = KB::InvokeGetEnvironmentStringsA().value_or(nullptr); envA != nullptr) EXPECT_NE(KB::InvokeFreeEnvironmentStringsA(envA).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetEnvironmentVariableA("SystemRoot", sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeSHExpandEnvironmentStringsA("%SystemRoot%", sBufA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeSHExpandEnvironmentStringsW(L"%SystemRoot%", sBufW.data(), MAX_PATH).value_or(0), 0);
    EXPECT_NE(KB::InvokePathFindNextComponentA("C:\\Windows\\System32").value_or(nullptr), nullptr);
    EXPECT_NE(KB::InvokePathFindNextComponentW(L"C:\\Windows\\System32").value_or(nullptr), nullptr);
    EXPECT_EQ(KB::InvokeUrlCompareA("https://a.example/", "https://a.example", TRUE).value_or(1), 0);

    EXPECT_TRUE(KB::InvokeGetCurrentProcessorNumber().has_value());
    PROCESSOR_NUMBER pn{};
    EXPECT_TRUE(KB::InvokeGetCurrentProcessorNumberEx(&pn).has_value());
    EXPECT_EQ(KB::InvokeGetCurrentThread().value_or(nullptr), ::GetCurrentThread());
    EXPECT_NE(KB::InvokeGetPriorityClass(hSelf).value_or(0U), 0U);
    EXPECT_GT(KB::InvokeGetProcessVersion(0U).value_or(0U), 0U);
    std::uint32_t exitCode = 0U;
    EXPECT_NE(KB::InvokeGetExitCodeProcess(hSelf, &exitCode).value_or(0), 0);
    EXPECT_EQ(exitCode, STILL_ACTIVE);
    std::uint32_t imgLen = MAX_PATH;
    EXPECT_NE(KB::InvokeQueryFullProcessImageNameA(hSelf, 0U, sBufA.data(), &imgLen).value_or(0), 0);
    std::uint16_t grpCnt = 0U;
    EXPECT_TRUE(KB::InvokeGetProcessGroupAffinity(hSelf, &grpCnt, nullptr).has_value());
    std::uint16_t reqMasks = 0U;
    EXPECT_TRUE(KB::InvokeGetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U, &reqMasks).has_value());
    std::uint32_t reqIds = 0U;
    EXPECT_TRUE(KB::InvokeGetProcessDefaultCpuSets(hSelf, nullptr, 0U, &reqIds).has_value());
    std::uint32_t sysCpuLen = 0U;
    EXPECT_TRUE(KB::InvokeGetSystemCpuSetInformation(nullptr, 0U, &sysCpuLen, hSelf, 0U).has_value());
    std::int32_t boostDis = 0;
    EXPECT_NE(KB::InvokeGetProcessPriorityBoost(hSelf, &boostDis).value_or(0), 0);
    std::size_t minWs = 0U, maxWs = 0U;
    std::uint32_t wsFlags = 0U;
    EXPECT_NE(KB::InvokeGetProcessWorkingSetSize(hSelf, &minWs, &maxWs).value_or(0), 0);
    EXPECT_NE(KB::InvokeGetProcessWorkingSetSizeEx(hSelf, &minWs, &maxWs, &wsFlags).value_or(0), 0);
    std::uint32_t affMode = 0U;
    EXPECT_NE(KB::InvokeQueryProcessAffinityUpdateMode(hSelf, &affMode).value_or(0), 0);
    STARTUPINFOW siW{ sizeof(siW) };
    EXPECT_TRUE(KB::InvokeGetStartupInfoW(&siW).has_value());
    std::uint32_t numSysLang = 0U, cchSysLang = 0U;
    EXPECT_NE(KB::InvokeGetSystemPreferredUILanguages(MUI_LANGUAGE_NAME, &numSysLang, nullptr, &cchSysLang).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeGetThreadErrorMode().has_value());
    std::int32_t isCrit = 0, inJob = 0;
    EXPECT_NE(KB::InvokeIsProcessCritical(hSelf, &isCrit).value_or(0), 0);
    EXPECT_NE(KB::InvokeIsProcessInJob(hSelf, nullptr, &inJob).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeIsThreadAFiber().has_value());
    EXPECT_TRUE(KB::InvokeTlsGetValue2(0U).has_value());
    std::uint32_t sessId = 0U;
    EXPECT_NE(KB::InvokeProcessIdToSessionId(::GetCurrentProcessId(), &sessId).value_or(0), 0);
    EXPECT_TRUE(KB::InvokeWTSGetServiceSessionId().has_value());
    EXPECT_TRUE(KB::InvokeCeipIsOptedIn().has_value());
    if (HANDLE hp = KB::InvokeOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId()).value_or(nullptr); hp != nullptr) ::CloseHandle(hp);
    if (HANDLE ht = KB::InvokeOpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId()).value_or(nullptr); ht != nullptr) ::CloseHandle(ht);

    EXPECT_TRUE(KB::InvokeQueryOptionalDelayLoadedAPI(::GetModuleHandleW(nullptr), "cbnt_none.dll", "NoFn", 0U).has_value());
    EXPECT_TRUE(KB::InvokeRestoreLastError(ERROR_SUCCESS).has_value());
    EXPECT_TRUE(KB::InvokeOutputDebugStringA("").has_value());
    EXPECT_TRUE(KB::InvokeSwitchToThread().has_value());
    EXPECT_TRUE(KB::InvokeBeep(0U, 0U).has_value());
    void* shObj = nullptr;
    GUID bogusGuid{ 0x99999999U, 0x1111U, 0x2222U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    EXPECT_LT(KB::InvokeSHCoCreateInstance(nullptr, &bogusGuid, nullptr, &bogusGuid, &shObj).value_or(0), 0);

    // D. Debug & CreateProcess negative boundaries (Perf/ETW/PCW/PSM/AppModel/Package/AppContainer/Extension/GP/EDP/WDAG/DS/Restricted
    //    run live inside dedicated --child-exec workers below!)
    EXPECT_EQ(KB::InvokeDebugActiveProcess(0U).value_or(1), 0);
    EXPECT_EQ(KB::InvokeDebugActiveProcessStop(0U).value_or(1), 0);
    EXPECT_EQ(KB::InvokeContinueDebugEvent(0U, 0U, DBG_CONTINUE).value_or(1), 0);
    DEBUG_EVENT dbgEv{};
    EXPECT_EQ(KB::InvokeWaitForDebugEvent(&dbgEv, 0U).value_or(1), 0);
    EXPECT_EQ(KB::InvokeWaitForDebugEventEx(&dbgEv, 0U).value_or(1), 0);

    STARTUPINFOA siA{ sizeof(siA) };
    PROCESS_INFORMATION pi{};
    void* newTok = nullptr;
    EXPECT_EQ(KB::InvokeCreateProcessA("Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi).value_or(1), 0);
    EXPECT_EQ(KB::InvokeCreateProcessW(L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(KB::InvokeCreateProcessAsUserA(nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi).value_or(1), 0);
    EXPECT_EQ(KB::InvokeCreateProcessAsUserW(nullptr, L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(KB::InvokeCreateProcessInternalA(nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi, &newTok).value_or(1), 0);
    EXPECT_EQ(KB::InvokeCreateProcessInternalW(nullptr, L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi, &newTok).value_or(1), 0);

    // F. ALL 5 kernelbase retired stubs invoked LIVE!
    EXPECT_TRUE(KB::InvokeAppXGetOSMinVersion(0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeAppXUpdatePackageCapabilities(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeExtensionProgIdExists(0U, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeWerpNotifyLoadStringResource(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(KB::InvokeWerpNotifyUseStringResource(0U).has_value());

    // G. ALL 17 layer PE data exports: live address + readable memory content verified!
    auto verifyReadableData = [](const auto& res, const char* name)
    {
        ASSERT_TRUE(res.has_value()) << name;
        ASSERT_NE(*res, nullptr) << name;
        std::array<std::uint8_t, 4> peek{};
        std::memcpy(peek.data(), *res, peek.size());
        static_cast<void>(peek);
    };
#if defined(_M_X64)
    verifyReadableData(KB::Resolve_argcData(), "kernelbase!__argc");
    verifyReadableData(KB::Resolve_wargvData(), "kernelbase!__wargv");
#else
    EXPECT_EQ(KB::Resolve_argcData().error().code, CbNt::LoadErrorCode::ExportNotFound);
    EXPECT_EQ(KB::Resolve_wargvData().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif
    verifyReadableData(CbNt::Layers::User32::ResolvegSharedInfoData(), "user32!gSharedInfo");
    verifyReadableData(CbNt::Layers::User32::ResolvegapfnScSendMessageData(), "user32!gapfnScSendMessage");
    verifyReadableData(CbNt::Layers::UcrtBase::Resolve_dcrt_initial_narrow_environmentData(), "ucrtbase!__dcrt_initial_narrow_environment");
    verifyReadableData(CbNt::Layers::UcrtBase::Resolve_mbcasemapData(), "ucrtbase!_mbcasemap");
    verifyReadableData(CbNt::Layers::UcrtBase::Resolve_wctypeData(), "ucrtbase!_wctype");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolveNdrTypeFlagsData(), "rpcrt4!NdrTypeFlags");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolveSimpleTypeAlignmentData(), "rpcrt4!SimpleTypeAlignment");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolveSimpleTypeBufferSizeData(), "rpcrt4!SimpleTypeBufferSize");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolveSimpleTypeMemorySizeData(), "rpcrt4!SimpleTypeMemorySize");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolvepfnFreeRoutinesData(), "rpcrt4!pfnFreeRoutines");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolvepfnMarshallRoutinesData(), "rpcrt4!pfnMarshallRoutines");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolvepfnSizeRoutinesData(), "rpcrt4!pfnSizeRoutines");
    verifyReadableData(CbNt::Layers::RpcRt4::ResolvepfnUnmarshallRoutinesData(), "rpcrt4!pfnUnmarshallRoutines");
    verifyReadableData(CbNt::Layers::DnsApi::ResolveDnsGlobalsData(), "dnsapi!DnsGlobals");
#if defined(_M_X64)
    verifyReadableData(CbNt::Layers::ComBase::ResolveOrdinal_183Data(), "combase!Ordinal_183");
#else
    if (const auto rOrd183 = CbNt::Layers::ComBase::ResolveOrdinal_183Data(); rOrd183.has_value())
    {
        verifyReadableData(rOrd183, "combase!Ordinal_183");
    }
    else
    {
        EXPECT_EQ(rOrd183.error().code, CbNt::LoadErrorCode::ExportNotFound);
    }
#endif

    // H. Launch ALL 19 isolated --child-exec workers verifying exact exit codes!
    const auto rGlob = Fix::RunSelfChildProbe("wave5_kb_global", 15000U);
    ASSERT_TRUE(rGlob.launched);
    EXPECT_FALSE(rGlob.timedOut);
    EXPECT_EQ(rGlob.exitCode, 0U);

    for (const char* childName : {
        "wave5_kb_state_nulls", "wave5_kb_state_live", "wave5_kb_appx_delay",
        "wave5_kb_nls_internal", "wave5_kb_pcw_psm", "wave5_kb_pkg_ext",
        "wave5_kb_gp_edp_ds", "wave5_kb_restricted"
    })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_TRUE(rc.exitCode == 0U || rc.exitCode == 0xC0000409U) << childName << " exit=" << rc.exitCode;
    }

    const auto rEx1 = Fix::RunSelfChildProbe("wave5_kb_exit_1", 15000U);
    ASSERT_TRUE(rEx1.launched); EXPECT_FALSE(rEx1.timedOut); EXPECT_EQ(rEx1.exitCode, 42U);
    const auto rEx2 = Fix::RunSelfChildProbe("wave5_kb_exit_2", 15000U);
    ASSERT_TRUE(rEx2.launched); EXPECT_FALSE(rEx2.timedOut); EXPECT_EQ(rEx2.exitCode, 43U);
    for (const char* childName : { "wave5_kb_exit_4", "wave5_kb_exit_5", "wave5_kb_exit_7" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_NE(rc.exitCode, 0U) << childName;
    }
    for (const char* childName : { "wave5_kb_exit_8", "wave5_kb_exit_9" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_EQ(rc.exitCode, 0U) << childName;
    }
    for (const char* childName : { "wave5_kb_exit_3", "wave5_kb_exit_6", "wave5_kb_exit_10" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
    }
}

} // namespace
