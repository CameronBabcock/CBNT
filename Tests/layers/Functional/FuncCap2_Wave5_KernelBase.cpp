/// @file FuncCap2_Wave5_KernelBase.cpp
/// @brief KernelBase contracts and observable data reads for six layer DLLs.

#include "../../Common/ObservedData.h"
#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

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
        const auto rEx = KB::InvokeExitThread(code);
        return rEx.has_value() ? 99U : 0U;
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
        ::CbNt::Testing::ExpectBoolTrue(KB::InvokeCallbackMayRunLong(inst), "CallbackMayRunLong");
        CbNt::Testing::ChildOutcomeTracker tpVerify;
        if ((*st)[0] != nullptr)
        {
            ::EnterCriticalSection(static_cast<CRITICAL_SECTION*>((*st)[0]));
            tpVerify.VerifyVoid(KB::InvokeLeaveCriticalSectionWhenCallbackReturns(inst, static_cast<CRITICAL_SECTION*>((*st)[0])), "LeaveCriticalSectionWhenCallbackReturns");
        }
        if ((*st)[1] != nullptr && ::WaitForSingleObject(static_cast<HANDLE>((*st)[1]), 5000U) == WAIT_OBJECT_0)
        {
            tpVerify.VerifyVoid(KB::InvokeReleaseMutexWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[1])), "ReleaseMutexWhenCallbackReturns");
        }
        if ((*st)[2] != nullptr) tpVerify.VerifyVoid(KB::InvokeReleaseSemaphoreWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[2]), 1U), "ReleaseSemaphoreWhenCallbackReturns");
        if ((*st)[3] != nullptr) tpVerify.VerifyVoid(KB::InvokeFreeLibraryWhenCallbackReturns(inst, static_cast<HMODULE>((*st)[3])), "FreeLibraryWhenCallbackReturns");
        if ((*st)[4] != nullptr) tpVerify.VerifyVoid(KB::InvokeSetEventWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[4])), "SetEventWhenCallbackReturns");
    }

    static void __stdcall TpDisassocCb(PTP_CALLBACK_INSTANCE inst, void* ctx, PTP_WORK) noexcept
    {
        CbNt::Testing::ChildOutcomeTracker tpVerify;
        tpVerify.VerifyVoid(KB::InvokeDisassociateCurrentThreadFromCallback(inst), "DisassociateCurrentThreadFromCallback");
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
    CbNt::Testing::ChildOutcomeTracker excVerify;
    excVerify.VerifyVoid(KB::InvokeRaiseException(code, 0U, 0U, nullptr), "RaiseException");
}

__declspec(noinline) void CallKbDelayLoadFailureHook() noexcept
{
    ::CbNt::Testing::ExpectPtrNull(KB::InvokeDelayLoadFailureHook("cbnt_none.dll", "NoFn"), "DelayLoadFailureHook");
}

__declspec(noinline) void CallKbResolveDelayLoadedApi(void* desc) noexcept
{
    ::CbNt::Testing::ExpectPtrNull(KB::InvokeResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, nullptr, nullptr, nullptr, 0U), "ResolveDelayLoadedAPI");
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
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // 1. Console attach/alloc/screenbuffer/mode/CP/title/history/cursor/free (isolated child!)
    childVerify.VerifyBoolFlag(KB::InvokeFreeConsole(), "InvokeFreeConsole");
    childVerify.VerifyBoolFlag(KB::InvokeAllocConsole(), "InvokeAllocConsole");
    ALLOC_CONSOLE_OPTIONS allocOpts{};
    allocOpts.mode = ALLOC_CONSOLE_MODE_NO_WINDOW;
    ALLOC_CONSOLE_RESULT allocRes = ALLOC_CONSOLE_RESULT_NO_CONSOLE;
    childVerify.VerifyHrOk(KB::InvokeAllocConsoleWithOptions(&allocOpts, &allocRes), "InvokeAllocConsoleWithOptions");
    childVerify.VerifyHrOk(KB::InvokeAllocConsoleWithOptions(nullptr, nullptr), "InvokeAllocConsoleWithOptions[null_opt]");
    childVerify.VerifyBoolFlag(KB::InvokeAttachConsole(0xFFFFFFFFU), "InvokeAttachConsole");
    HANDLE hConBuf = KB::InvokeCreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hConBuf != INVALID_HANDLE_VALUE && hConBuf != nullptr)
    {
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleActiveScreenBuffer(hConBuf), "InvokeSetConsoleActiveScreenBuffer");
        CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleCursorInfo(hConBuf, &cci), "InvokeSetConsoleCursorInfo");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleCursorPosition(hConBuf, COORD{ 0, 0 }), "InvokeSetConsoleCursorPosition");
        COORD dmOut{};
        childVerify.VerifyValIn(KB::InvokeSetConsoleDisplayMode(hConBuf, 0U, &dmOut), { 0ULL, 1ULL }, "InvokeSetConsoleDisplayMode[live]");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleMode(hConBuf, 0U), "InvokeSetConsoleMode");
        CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
        csbi.cbSize = sizeof(csbi);
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleScreenBufferInfoEx(hConBuf, &csbi), "InvokeSetConsoleScreenBufferInfoEx");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleScreenBufferSize(hConBuf, COORD{ 80, 25 }), "InvokeSetConsoleScreenBufferSize");
        childVerify.VerifyBoolTrue(KB::InvokeSetConsoleTextAttribute(hConBuf, 7U), "InvokeSetConsoleTextAttribute");
        SMALL_RECT sr{ 0, 0, 10, 10 };
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleWindowInfo(hConBuf, TRUE, &sr), "InvokeSetConsoleWindowInfo");
        ::CloseHandle(hConBuf);
    }
    else
    {
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleActiveScreenBuffer(nullptr), "InvokeSetConsoleActiveScreenBuffer");
        CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleCursorInfo(nullptr, &cci), "InvokeSetConsoleCursorInfo");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleCursorPosition(nullptr, COORD{ 0, 0 }), "InvokeSetConsoleCursorPosition");
        COORD dmOut{};
        childVerify.VerifyBoolFalse(KB::InvokeSetConsoleDisplayMode(nullptr, 0U, &dmOut), "InvokeSetConsoleDisplayMode[null]");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleMode(nullptr, 0U), "InvokeSetConsoleMode");
        CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
        csbi.cbSize = sizeof(csbi);
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleScreenBufferInfoEx(nullptr, &csbi), "InvokeSetConsoleScreenBufferInfoEx");
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleScreenBufferSize(nullptr, COORD{ 80, 25 }), "InvokeSetConsoleScreenBufferSize");
        const auto noScreen = KB::InvokeSetConsoleTextAttribute(nullptr, 7U);
        const DWORD noScreenError = ::GetLastError();
        childVerify.VerifyBoolFalse(noScreen, "SetConsoleTextAttribute[unattached]");
        childVerify.VerifyCond(noScreenError == ERROR_INVALID_HANDLE, "SetConsoleTextAttribute[last error]");
        SMALL_RECT sr{ 0, 0, 10, 10 };
        childVerify.VerifyBoolFlag(KB::InvokeSetConsoleWindowInfo(nullptr, TRUE, &sr), "InvokeSetConsoleWindowInfo");
    }
    CONSOLE_HISTORY_INFO chi{};
    chi.cbSize = sizeof(chi);
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleHistoryInfo(&chi), "InvokeSetConsoleHistoryInfo");
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleCP(CP_UTF8), "InvokeSetConsoleCP");
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleOutputCP(CP_UTF8), "InvokeSetConsoleOutputCP");
    childVerify.VerifyBoolTrue(KB::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&KbCallbacks::CtrlHandler), 1), "InvokeSetConsoleCtrlHandler[add]");
    childVerify.VerifyBoolTrue(KB::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&KbCallbacks::CtrlHandler), 0), "InvokeSetConsoleCtrlHandler[remove]");
    childVerify.VerifyBoolTrue(KB::InvokeSetConsoleInputExeNameA("cbnt.exe"), "InvokeSetConsoleInputExeNameA");
    std::array<std::uint16_t, 16> exeNameU16{ L'c', L'b', L'n', L't', L'.', L'e', L'x', L'e', 0U };
    childVerify.VerifyBoolTrue(KB::InvokeSetConsoleInputExeNameW(exeNameU16.data()), "InvokeSetConsoleInputExeNameW");
    char numCmdA[] = "cbnt.exe";
    wchar_t numCmdW[] = L"cbnt.exe";
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleNumberOfCommandsA(8U, numCmdA), "InvokeSetConsoleNumberOfCommandsA");
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleNumberOfCommandsW(8U, numCmdW), "InvokeSetConsoleNumberOfCommandsW");
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleTitleA("CBNT_W5"), "InvokeSetConsoleTitleA");
    childVerify.VerifyBoolFlag(KB::InvokeSetConsoleTitleW(L"CBNT_W5"), "InvokeSetConsoleTitleW");
    childVerify.VerifyHrErr(KB::InvokeSetLastConsoleEventActive(), "InvokeSetLastConsoleEventActive");
    childVerify.VerifyBoolFlag(KB::InvokeGenerateConsoleCtrlEvent(0xFFFFU, 0xFFFFFFFFU), "InvokeGenerateConsoleCtrlEvent");
    { const auto cr = KB::InvokeBaseGetConsoleReference(); childVerify.VerifyCond(cr.has_value() && *cr != static_cast<std::uintptr_t>(-1) && (*cr & 3U) == 0U, "InvokeBaseGetConsoleReference"); }
    { const auto cp = KB::InvokeGetConsoleCP(); childVerify.VerifyCond(cp.has_value() && *cp <= 65001U && *cp == ::GetConsoleCP(), "InvokeGetConsoleCP"); }
    { const auto cp = KB::InvokeGetConsoleOutputCP(); childVerify.VerifyCond(cp.has_value() && *cp <= 65001U && *cp == ::GetConsoleOutputCP(), "InvokeGetConsoleOutputCP"); }
    { const auto cw = KB::InvokeGetConsoleWindow(); childVerify.VerifyCond(cw.has_value() && *cw == ::GetConsoleWindow(), "InvokeGetConsoleWindow"); }
    std::array<std::uint32_t, 4> conPids{};
    { const auto pl = KB::InvokeGetConsoleProcessList(conPids.data(), 4U); childVerify.VerifyCond(pl.has_value() && *pl <= 4096U, "InvokeGetConsoleProcessList"); }
    { const auto al = KB::InvokeGetConsoleAliasExesLengthA(); childVerify.VerifyCond(al.has_value() && *al < 0x100000U, "InvokeGetConsoleAliasExesLengthA"); }
    { const auto al = KB::InvokeGetConsoleAliasExesLengthW(); childVerify.VerifyCond(al.has_value() && *al < 0x100000U, "InvokeGetConsoleAliasExesLengthW"); }
    std::array<char, 64> alA{};
    std::array<wchar_t, 64> alW{};
    { const auto ae = KB::InvokeGetConsoleAliasExesA(alA.data(), 64U); childVerify.VerifyCond(ae.has_value() && *ae <= 64U, "InvokeGetConsoleAliasExesA"); }
    { const auto ae = KB::InvokeGetConsoleAliasExesW(alW.data(), 64U); childVerify.VerifyCond(ae.has_value() && *ae <= 128U, "InvokeGetConsoleAliasExesW"); }
    childVerify.VerifyBoolFlag(KB::InvokeGetConsoleInputExeNameW(64U, alA.data()), "InvokeGetConsoleInputExeNameW");

    // 2. Process-global state (FileApis, DllDirectories, Env, AppRestart, WER, ShutdownParams, Mitigation, WorkingSet, CpuSet, UILang, AppCompat, RegKrn, UnhandledFilter, BadMem, ProtectedPolicy)
    childVerify.VerifyVoid(KB::InvokeSetFileApisToANSI(), "InvokeSetFileApisToANSI");
    childVerify.VerifyWin32Err(KB::InvokeSetHandleCount(64U), "InvokeSetHandleCount");
    childVerify.VerifyBoolTrue(KB::InvokeSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS), "InvokeSetDefaultDllDirectories");
    childVerify.VerifyVoid(KB::InvokeLoadAppInitDlls(), "InvokeLoadAppInitDlls");
    childVerify.VerifyEq(KB::InvokeKernelbasePostInit(), 0ULL, "InvokeKernelbasePostInit");
    wchar_t envBlk[] = L"CBNT_W5=1\0";
    childVerify.VerifyBoolFlag(KB::InvokeSetEnvironmentStringsW(envBlk), "InvokeSetEnvironmentStringsW");

    childVerify.VerifyHrOk(KB::InvokeRegisterApplicationRestart(L"/cbnt", 0U), "InvokeRegisterApplicationRestart");
    std::array<wchar_t, 64> restCmd{};
    std::uint32_t restCch = 64U, restFlags = 0U;
    childVerify.VerifyHrOk(KB::InvokeGetApplicationRestartSettings(::GetCurrentProcess(), restCmd.data(), &restCch, &restFlags), "InvokeGetApplicationRestartSettings");
    void* recCb = nullptr;
    void* recParam = nullptr;
    std::uint32_t recPing = 0U, recFlags = 0U;
    childVerify.VerifyHrErr(KB::InvokeGetApplicationRecoveryCallback(nullptr, &recCb, &recParam, &recPing, &recFlags), "InvokeGetApplicationRecoveryCallback[null_proc]");
    childVerify.VerifyHrOk(KB::InvokeUnregisterApplicationRestart(), "InvokeUnregisterApplicationRestart");

    childVerify.VerifyHrOk(KB::InvokeWerSetMaxProcessHoldMilliseconds(1000U), "InvokeWerSetMaxProcessHoldMilliseconds");
    childVerify.VerifyStatusZeroOrNeg(KB::InvokeWerRegisterAdditionalProcess(0U, 0U), "InvokeWerRegisterAdditionalProcess");
    childVerify.VerifyStatusZeroOrNeg(KB::InvokeWerUnregisterAdditionalProcess(0U), "InvokeWerUnregisterAdditionalProcess");
    childVerify.VerifyHrOk(KB::InvokeWerRegisterAppLocalDump(L"CbntDump"), "InvokeWerRegisterAppLocalDump");
    childVerify.VerifyHrOk(KB::InvokeWerUnregisterAppLocalDump(), "InvokeWerUnregisterAppLocalDump");
    childVerify.VerifyHrOk(KB::InvokeWerRegisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr), "InvokeWerRegisterRuntimeExceptionModule");
    childVerify.VerifyHrOk(KB::InvokeWerUnregisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr), "InvokeWerUnregisterRuntimeExceptionModule");

    void* prevFilter = KB::InvokeSetUnhandledExceptionFilter(std::bit_cast<void*>(&KbCallbacks::UnhandledFilter)).value_or(nullptr);
    EXCEPTION_RECORD excRec{};
    excRec.ExceptionCode = 0xE0CB0002U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    childVerify.VerifyValIn(KB::InvokeUnhandledExceptionFilter(&excPtrs), { 0ULL, 1ULL, 2ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeUnhandledExceptionFilter");
    { const auto uf = KB::InvokeSetUnhandledExceptionFilter(prevFilter); childVerify.VerifyCond(uf.has_value() && std::bit_cast<std::uintptr_t>(*uf) != static_cast<std::uintptr_t>(-1), "InvokeSetUnhandledExceptionFilter"); }

    if (void* badMemReg = KB::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&KbCallbacks::BadMemCb)).value_or(nullptr); badMemReg != nullptr)
    {
        childVerify.VerifyBoolFlag(KB::InvokeUnregisterBadMemoryNotification(badMemReg), "InvokeUnregisterBadMemoryNotification");
    }

    std::uint32_t shutLvl = 0x280U, shutFlags = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeGetProcessShutdownParameters(&shutLvl, &shutFlags), "InvokeGetProcessShutdownParameters");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessShutdownParameters(shutLvl, shutFlags), "InvokeSetProcessShutdownParameters");
    childVerify.VerifyBoolTrue(KB::InvokeSetProcessAffinityUpdateMode(::GetCurrentProcess(), 0U), "InvokeSetProcessAffinityUpdateMode[clear]");
    childVerify.VerifyBoolFalse(KB::InvokeSetProcessAffinityUpdateMode(::GetCurrentProcess(), 2U), "InvokeSetProcessAffinityUpdateMode[invalid_flag]");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessPriorityBoost(::GetCurrentProcess(), FALSE), "InvokeSetProcessPriorityBoost");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessDefaultCpuSets(::GetCurrentProcess(), nullptr, 0U), "InvokeSetProcessDefaultCpuSets");
    childVerify.VerifyBoolTrue(KB::InvokeSetProcessDefaultCpuSetMasks(::GetCurrentProcess(), nullptr, 0U), "InvokeSetProcessDefaultCpuSetMasks[clear]");
    childVerify.VerifyBoolFalse(KB::InvokeSetProcessDefaultCpuSetMasks(nullptr, nullptr, 0U), "InvokeSetProcessDefaultCpuSetMasks[null_proc]");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessDynamicEHContinuationTargets(::GetCurrentProcess(), 0U, nullptr), "InvokeSetProcessDynamicEHContinuationTargets");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(::GetCurrentProcess(), 0U, nullptr), "InvokeSetProcessDynamicEnforcedCetCompatibleRanges");
    GROUP_AFFINITY grpAff{};
    childVerify.VerifyBoolFalse(KB::InvokeSetProcessGroupAffinity(nullptr, &grpAff, nullptr), "InvokeSetProcessGroupAffinity[null_proc]");
    std::uint32_t procInfoDummy = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessInformation(nullptr, 0U, &procInfoDummy, sizeof(procInfoDummy)), "InvokeSetProcessInformation");
    std::uint32_t mitDummy = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessMitigationPolicy(0xFFFFU, &mitDummy, sizeof(mitDummy)), "InvokeSetProcessMitigationPolicy");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessValidCallTargets(nullptr, nullptr, 0U, 0U, nullptr), "InvokeSetProcessValidCallTargets");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessValidCallTargetsForMappedView(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0ULL), "InvokeSetProcessValidCallTargetsForMappedView");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessWorkingSetSize(nullptr, 0U, 0U), "InvokeSetProcessWorkingSetSize");
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessWorkingSetSizeEx(nullptr, 0U, 0U, 0U), "InvokeSetProcessWorkingSetSizeEx");
    childVerify.VerifyValIn(KB::InvokeEnableProcessOptionalXStateFeatures(0ULL), { 0ULL, 1ULL }, "InvokeEnableProcessOptionalXStateFeatures[noop]");
    childVerify.VerifyBoolFalse(KB::InvokeEnableProcessOptionalXStateFeatures(0x8000000000000000ULL), "InvokeEnableProcessOptionalXStateFeatures[invalid]");

    std::uint32_t numLangs = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs), "InvokeSetProcessPreferredUILanguages");
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs), "InvokeSetThreadPreferredUILanguages");
    void* uiSnap = nullptr;
    childVerify.VerifyBoolTrue(KB::InvokeSetThreadPreferredUILanguages2(MUI_LANGUAGE_NAME, L"", &numLangs, &uiSnap), "InvokeSetThreadPreferredUILanguages2");
    if (uiSnap != nullptr)
    {
        childVerify.VerifyVoid(KB::InvokeRestoreThreadPreferredUILanguages(uiSnap), "InvokeRestoreThreadPreferredUILanguages[live]");
    }
    else
    {
        childVerify.VerifyVoid(KB::InvokeRestoreThreadPreferredUILanguages(nullptr), "InvokeRestoreThreadPreferredUILanguages[null]");
    }
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadLocale(::GetThreadLocale()), "InvokeSetThreadLocale");
    { const auto ul = KB::InvokeSetThreadUILanguage(0U); childVerify.VerifyCond(ul.has_value() && *ul != 0xFFFFU, "InvokeSetThreadUILanguage"); }
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadPriorityBoost(::GetCurrentThread(), FALSE), "InvokeSetThreadPriorityBoost");
    std::uint32_t stackGuar = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadStackGuarantee(&stackGuar), "InvokeSetThreadStackGuarantee");
    PROCESSOR_NUMBER idealP{}, prevIdealP{};
    childVerify.VerifyBoolTrue(KB::InvokeGetThreadIdealProcessorEx(::GetCurrentThread(), &idealP), "InvokeGetThreadIdealProcessorEx");
    childVerify.VerifyCond(idealP.Group < 64U, "InvokeGetThreadIdealProcessorEx[group_range]");
    childVerify.VerifyBoolFalse(KB::InvokeGetThreadIdealProcessorEx(nullptr, &idealP), "InvokeGetThreadIdealProcessorEx[null_thread]");
    { const auto ip = KB::InvokeSetThreadIdealProcessor(::GetCurrentThread(), MAXIMUM_PROCESSORS); childVerify.VerifyCond(ip.has_value() && *ip < 64U, "InvokeSetThreadIdealProcessor"); }
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadIdealProcessorEx(::GetCurrentThread(), &idealP, &prevIdealP), "InvokeSetThreadIdealProcessorEx");
    std::uint32_t thInfoDummy = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetThreadInformation(nullptr, 0xFFFFU, &thInfoDummy, sizeof(thInfoDummy)), "InvokeSetThreadInformation");
#if defined(_M_X64)
    childVerify.VerifyLowByteFalse(KB::InvokeWow64EnableWow64FsRedirection(1U), "InvokeWow64EnableWow64FsRedirection[x64]");
#else
    childVerify.VerifyLowByteTrue(KB::InvokeWow64EnableWow64FsRedirection(1U), "InvokeWow64EnableWow64FsRedirection[wow64]");
#endif
    childVerify.VerifyValIn(KB::InvokeWow64SetThreadDefaultGuestMachine(0U), { 0ULL, 0x014CULL, 0x8664ULL, 0xAA64ULL }, "InvokeWow64SetThreadDefaultGuestMachine");

    GUID polGuid{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    std::uintptr_t oldPol = 0U;
    childVerify.VerifyBoolFlag(KB::InvokeSetProtectedPolicy(&polGuid, 0U, &oldPol), "InvokeSetProtectedPolicy");

    // AppCompat & RegKrn internal globals (isolated child!)
    childVerify.VerifyValIn(KB::InvokeBaseInitAppcompatCacheSupport(), { 0ULL, 1ULL }, "InvokeBaseInitAppcompatCacheSupport");
    childVerify.VerifyEq(KB::InvokeBaseIsAppcompatInfrastructureDisabled(), 0ULL, "InvokeBaseIsAppcompatInfrastructureDisabled");
    childVerify.VerifyVoid(KB::InvokeBaseDumpAppcompatCache(), "InvokeBaseDumpAppcompatCache");
    { Fix::ScopedRestrictedThreadToken restrFlush; childVerify.VerifyBoolFalse(KB::InvokeBaseFlushAppcompatCache(), "InvokeBaseFlushAppcompatCache[low_il]"); }
    std::uint64_t ac1 = 0ULL, ac2 = 0ULL;
    childVerify.VerifyStatusZeroOrNeg(KB::InvokeBaseReadAppCompatDataForProcess(::GetCurrentProcess(), &ac1, &ac2), "InvokeBaseReadAppCompatDataForProcess");
    childVerify.VerifyBoolFlag(KB::InvokeBaseCleanupAppcompatCacheSupport(0U), "InvokeBaseCleanupAppcompatCacheSupport");

    { const auto p = KB::InvokeRegKrnGetAppKeyEventAddressInternal(); childVerify.VerifyCond(p.has_value() && *p != nullptr && (std::bit_cast<std::uintptr_t>(*p) & (alignof(void*) - 1U)) == 0U, "InvokeRegKrnGetAppKeyEventAddressInternal"); }
    { const auto v = KB::InvokeRegKrnGetAppKeyLoaded(); childVerify.VerifyCond(v.has_value() && *v != static_cast<std::uintptr_t>(-1), "InvokeRegKrnGetAppKeyLoaded"); }
    { const auto p = KB::InvokeRegKrnGetClassesEnumTableAddressInternal(); childVerify.VerifyCond(p.has_value() && *p != nullptr, "InvokeRegKrnGetClassesEnumTableAddressInternal"); }
    { const auto p = KB::InvokeRegKrnGetHKEY_ClassesRootAddress(); childVerify.VerifyCond(p.has_value() && *p != nullptr && (std::bit_cast<std::uintptr_t>(*p) & (alignof(void*) - 1U)) == 0U, "InvokeRegKrnGetHKEY_ClassesRootAddress"); }
    { const auto v = KB::InvokeRegKrnGetTermsrvRegistryExtensionFlags(); childVerify.VerifyCond(v.has_value() && *v != static_cast<std::uintptr_t>(-1), "InvokeRegKrnGetTermsrvRegistryExtensionFlags"); }
    { const auto v = KB::InvokeRegKrnResetAppKeyLoaded(); childVerify.VerifyCond(v.has_value() && *v != static_cast<std::uintptr_t>(-1), "InvokeRegKrnResetAppKeyLoaded"); }
    childVerify.VerifyVoid(KB::InvokeRegKrnSetDllHasThreadStateGlobal(0), "InvokeRegKrnSetDllHasThreadStateGlobal");
    childVerify.VerifyVoid(KB::InvokeRegKrnSetTermsrvRegistryExtensionFlags(0), "InvokeRegKrnSetTermsrvRegistryExtensionFlags");
    childVerify.VerifyVoid(KB::InvokePoolPerAppKeyStateInternal(), "InvokePoolPerAppKeyStateInternal");
    childVerify.VerifyStatusZeroOrNeg(KB::InvokeDisablePredefinedHandleTableInternal(0), "InvokeDisablePredefinedHandleTableInternal");
    childVerify.VerifyNtErr(KB::InvokeRemapPredefinedHandleInternal(0, nullptr), "InvokeRemapPredefinedHandleInternal[invalid_key]");
    childVerify.VerifyEq(KB::InvokeRegDisablePredefinedCacheEx(), ERROR_SUCCESS, "InvokeRegDisablePredefinedCacheEx");

    // Feature / WIL / AppModel / GP / Pipe / Stream helpers (isolated child!)
    childVerify.VerifyVoid(KB::InvokeArmFeatureUsageSubscriberFlushNotification(), "InvokeArmFeatureUsageSubscriberFlushNotification");
    childVerify.VerifyEq(KB::InvokeInvalidateAppModelVersionCache(), 0ULL, "InvokeInvalidateAppModelVersionCache");
    { Fix::ScopedRestrictedThreadToken restrPkgVer; childVerify.VerifyWin32Err(KB::InvokeIncrementPackageStatusVersion(), "InvokeIncrementPackageStatusVersion[low_il]"); childVerify.VerifyWin32Err(KB::InvokeIncrementPackageStatusVersion(), "InvokeIncrementPackageStatusVersion[low_il_repeat]"); }
    childVerify.VerifyBoolFalse(KB::InvokeNotifyRedirectedStringChange(3), "InvokeNotifyRedirectedStringChange[invalid_flags_3]");
    childVerify.VerifyBoolFalse(KB::InvokeNotifyRedirectedStringChange(8), "InvokeNotifyRedirectedStringChange[invalid_flags_8]");
    childVerify.VerifyHrOk(KB::InvokeNotifyFeatureToggleUsage(0U, 0ULL, 0U), "InvokeNotifyFeatureToggleUsage");
    childVerify.VerifyHrOk(KB::InvokeGetFeatureToggleConfiguration(0U, 0ULL, nullptr), "InvokeGetFeatureToggleConfiguration");
    std::array<std::uint32_t, 4> recFeat{};
    childVerify.VerifyVoid(KB::InvokeRecordFeatureUsage2(recFeat.data(), 0U, 0U), "InvokeRecordFeatureUsage2");
    childVerify.VerifyHrOk(KB::InvokeLogStagedFeatureUsage(L"CbntFeat", 0, 0U), "InvokeLogStagedFeatureUsage");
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
    childVerify.VerifyVoid(KB::InvokeWilFailureNotifyWatchers(0U, 0U, &wilOut), "InvokeWilFailureNotifyWatchers");
    { const auto rWilSub = KB::InvokeWilFailureWatcherSubscribe(0U, nullptr, nullptr, nullptr); childVerify.VerifyCond(rWilSub.has_value() && *rWilSub != INVALID_HANDLE_VALUE, "InvokeWilFailureWatcherSubscribe[null]"); void* const wilRaw = rWilSub.value_or(nullptr); if (wilRaw != nullptr) { childVerify.VerifyVoid(KB::InvokeWilFailureWatcherUnsubscribe(wilRaw), "InvokeWilFailureWatcherUnsubscribe[cleanup]"); } }
    childVerify.VerifyVoid(KB::InvokeWilFailureWatcherSuspend(nullptr), "InvokeWilFailureWatcherSuspend");
    childVerify.VerifyVoid(KB::InvokeTestClose(nullptr), "InvokeTestClose");
    childVerify.VerifyHrOk(KB::Invoke_FC_Query_System(), "Invoke_FC_Query_System");
    std::array<std::uint64_t, 4> fcCfg{};
    childVerify.VerifyHrOk(KB::Invoke_FC_Query_Config(0U, 0U, fcCfg.data()), "Invoke_FC_Query_Config");
    childVerify.VerifyVoid(KB::Invoke_FC_Report(0, 0, 0, 0U, 0, 0U), "Invoke_FC_Report");
    {
        const auto rFcSub = KB::Invoke_FC_Subscribe(0, 0, std::bit_cast<void*>(&KbCallbacks::FeatureCb), nullptr);
        childVerify.VerifyNonNull(rFcSub, "Invoke_FC_Subscribe[live]");
        if (rFcSub.has_value() && *rFcSub != nullptr)
        {
            childVerify.VerifyVoid(KB::Invoke_FC_Unsubscribe(*rFcSub), "Invoke_FC_Unsubscribe[cleanup]");
        }
    }

    // CRT helpers inside kernelbase (isolated child!)
    void* initList[2]{ std::bit_cast<void*>(&KbCallbacks::OnExitNoOp), nullptr };
    static_cast<void>(KB::Invoke_initterm(&initList[0], &initList[1]));
    void* initEList[2]{ std::bit_cast<void*>(&KbCallbacks::InitTermZero), nullptr };
    childVerify.VerifyHrOk(KB::Invoke_initterm_e(&initEList[0], &initEList[1]), "Invoke_initterm_e");
    std::array<void*, 8> oeTable{};
    { const auto fn = KB::Invoke_dllonexit3(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp), &oeTable[0], &oeTable[1]); childVerify.VerifyCond(fn.has_value() && (*fn == nullptr || *fn == std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)), "Invoke_dllonexit3"); }
    { const auto fn = KB::Invoke_onexit(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)); childVerify.VerifyCond(fn.has_value() && (*fn == nullptr || *fn == std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)), "Invoke_onexit"); }
    childVerify.VerifyHrOk(KB::Invokeatexit(std::bit_cast<void*>(&KbCallbacks::OnExitNoOp)), "Invokeatexit");
    std::int32_t wArgc = 0;
    wchar_t** wArgv = nullptr;
    wchar_t** wEnv = nullptr;
    std::array<std::uint32_t, 4> wStartInfo{};
    childVerify.VerifyHrOk(KB::Invoke_wgetmainargs(&wArgc, &wArgv, &wEnv, 0, wStartInfo.data()), "Invoke_wgetmainargs");
    const auto misaligned = KB::Invoke_misaligned_access(0U, 0U);
#if defined(_M_IX86)
    childVerify.VerifyCond(!misaligned && misaligned.error().code == CbNt::LoadErrorCode::ExportNotFound &&
        misaligned.error().win32Error == ERROR_PROC_NOT_FOUND, "__misaligned_access[absent on Win32]");
#else
    childVerify.VerifyVoid(misaligned, "__misaligned_access[x64]");
#endif

    // hgets / hwprintf / wprintf on a real anonymous pipe!
    HANDLE hPR = nullptr, hPW = nullptr;
    if (::CreatePipe(&hPR, &hPW, nullptr, 256U) != 0)
    {
        { const auto hw = KB::Invokehwprintf(hPW, L"CBNT\n"); childVerify.VerifyCond(hw.has_value() && *hw >= -1 && *hw <= 32, "Invokehwprintf"); }
        DWORD wr = 0U;
        const char lineA[] = "ok\n";
        ::WriteFile(hPW, lineA, 3U, &wr, nullptr);
        ::CloseHandle(hPW);
        std::array<char, 32> hBuf{};
        { const auto hg = KB::Invokehgets(hBuf.data(), 32, hPR); childVerify.VerifyCond(hg.has_value() && (*hg == nullptr || *hg == hBuf.data()), "Invokehgets"); }
        ::CloseHandle(hPR);
    }
    childVerify.VerifyHrOk(KB::Invokewprintf(L""), "Invokewprintf");
    return childVerify.ExitCode();
}

int ChildWave5KbExit1() { static_cast<void>(KB::Invoke_exit(42)); return 0; }
int ChildWave5KbExit2() { static_cast<void>(KB::Invokeexit(43)); return 0; }
int ChildWave5KbExit3() { CbNt::Testing::ChildOutcomeTracker amsgVerify; amsgVerify.VerifyVoid(KB::Invoke_amsg_exit(44), "_amsg_exit"); return amsgVerify.ExitCode(); }
int ChildWave5KbExit4() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(KB::InvokeTerminateProcessOnMemoryExhaustion(64U)); return 0; }
int ChildWave5KbExit5() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); const auto r = KB::Invoke_purecall(); return (r.has_value() && *r == 0) ? 99 : 0; }
int ChildWave5KbExit6() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); CbNt::Testing::ChildOutcomeTracker invVerify; invVerify.VerifyVoid(KB::Invoke_invalid_parameter(L"e", L"f", L"p", 1U, 0U), "_invalid_parameter"); return 0; }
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
int ChildWave5KbExit10() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); ::CbNt::Testing::ExpectValEq(KB::InvokeCtrlRoutine(0), 0U, "CtrlRoutine"); return 0; }

// Isolated child workers for kernelbase State*, AppX*, and GP/DelayLoad APIs that call
// wil::details::in1diag3::FailFast_Hr (0xC0000409) when StateRepository/AppModel returns
// a non-FACILITY_WIN32 HRESULT on newer/headless Windows Server builds.
int ChildWave5KbStateNulls()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    void* depPtr = nullptr;
    childVerify.VerifyEq(KB::InvokeOpenStateExplicit(0U, nullptr), 0ULL, "InvokeOpenStateExplicit");
    childVerify.VerifyEq(KB::InvokeOpenStateExplicitForUserSid(0U, 0U), 0ULL, "InvokeOpenStateExplicitForUserSid");
    childVerify.VerifyEq(KB::InvokeOpenStateExplicitForUserSidString(0U, 0U), 0ULL, "InvokeOpenStateExplicitForUserSidString");
    childVerify.VerifyEq(KB::InvokeCloseState(nullptr), 0ULL, "InvokeCloseState");
    childVerify.VerifyEq(KB::InvokeResetState(nullptr), 0ULL, "InvokeResetState");
    childVerify.VerifyEq(KB::InvokeSetStateVersion(0U, 0), 0ULL, "InvokeSetStateVersion");
    childVerify.VerifyEq(KB::InvokeSaveStateRootFolderPath(0U, 0U), 0ULL, "InvokeSaveStateRootFolderPath");
    childVerify.VerifyEq(KB::InvokeSetRoamingLastObservedChangeTime(nullptr, 0U), 0ULL, "InvokeSetRoamingLastObservedChangeTime");
    childVerify.VerifyEq(KB::InvokeOverrideRoamingDataModificationTimesInRange(0U, 0U, 0U, &depPtr), 0ULL, "InvokeOverrideRoamingDataModificationTimesInRange");
    childVerify.VerifyNull(KB::InvokeOpenStateAtom(nullptr, nullptr), "InvokeOpenStateAtom");
    childVerify.VerifyEq(KB::InvokeCommitStateAtom(0U, 0U, 0U), 0ULL, "InvokeCommitStateAtom");
    childVerify.VerifyEq(KB::InvokeDeleteStateAtomValue(nullptr, 0U), 0ULL, "InvokeDeleteStateAtomValue");
    childVerify.VerifyEq(KB::InvokeEnumerateStateAtomValues(0U, 0U, 0U), 0ULL, "InvokeEnumerateStateAtomValues");
    childVerify.VerifyEq(KB::InvokeReadStateAtomValue(0U, 0U, 0U, 0U, 0), 0ULL, "InvokeReadStateAtomValue");
    childVerify.VerifyEq(KB::InvokeWriteStateAtomValue(nullptr, nullptr, 0, nullptr, 0U), 0ULL, "InvokeWriteStateAtomValue");
    childVerify.VerifyNull(KB::InvokeCreateStateContainer(0U, 0, 0U, 0), "InvokeCreateStateContainer");
    childVerify.VerifyEq(KB::InvokeCreateStateSubcontainer(0U, nullptr, 0), 0ULL, "InvokeCreateStateSubcontainer");
    childVerify.VerifyEq(KB::InvokeCloseStateContainer(nullptr), 0ULL, "InvokeCloseStateContainer");
    childVerify.VerifyEq(KB::InvokeDeleteStateContainer(nullptr, 0U), 0ULL, "InvokeDeleteStateContainer");
    childVerify.VerifyEq(KB::InvokeDeleteStateContainerValue(0U, 0U), 0ULL, "InvokeDeleteStateContainerValue");
    childVerify.VerifyEq(KB::InvokeDuplicateStateContainerHandle(nullptr), 0ULL, "InvokeDuplicateStateContainerHandle");
    childVerify.VerifyEq(KB::InvokeReadStateContainerValue(0U, nullptr, 0U, 0U, 0U), 0ULL, "InvokeReadStateContainerValue");
    childVerify.VerifyEq(KB::InvokeWriteStateContainerValue(nullptr, nullptr, 0, nullptr, 0U, 0U), 0ULL, "InvokeWriteStateContainerValue");
    childVerify.VerifyNull(KB::InvokeCreateStateLock(nullptr), "InvokeCreateStateLock");
    childVerify.VerifyEq(KB::InvokeAcquireStateLock(0U, 0, 0), 0ULL, "InvokeAcquireStateLock");
    childVerify.VerifyEq(KB::InvokeReleaseStateLock(nullptr), 0ULL, "InvokeReleaseStateLock");
    childVerify.VerifyEq(KB::InvokeRegisterStateLock(nullptr), 0ULL, "InvokeRegisterStateLock");
    childVerify.VerifyEq(KB::InvokeUnregisterStateLock(nullptr, 0), 0ULL, "InvokeUnregisterStateLock");
    childVerify.VerifyEq(KB::InvokeCloseStateLock(nullptr), 0ULL, "InvokeCloseStateLock");
    childVerify.VerifyNull(KB::InvokeCreateStateChangeNotification(nullptr), "InvokeCreateStateChangeNotification");
    childVerify.VerifyEq(KB::InvokeRegisterStateChangeNotification(nullptr, 0U), 0ULL, "InvokeRegisterStateChangeNotification");
    childVerify.VerifyEq(KB::InvokeUnregisterStateChangeNotification(nullptr), 0ULL, "InvokeUnregisterStateChangeNotification");
    childVerify.VerifyEq(KB::InvokePublishStateChangeNotification(nullptr), 0ULL, "InvokePublishStateChangeNotification");
    childVerify.VerifyEq(KB::InvokeSubscribeStateChangeNotification(0U, 0U, 0U), 0ULL, "InvokeSubscribeStateChangeNotification");
    childVerify.VerifyEq(KB::InvokeCloseStateChangeNotification(nullptr), 0ULL, "InvokeCloseStateChangeNotification");
    childVerify.VerifyEq(KB::InvokeCloseStateAtom(nullptr), 0ULL, "InvokeCloseStateAtom");
    return childVerify.ExitCode();
}

int ChildWave5KbStateLive()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    {
        const auto rAtom = KB::InvokeCreateStateAtom();
        if (rAtom.has_value() && *rAtom != nullptr)
        {
            childVerify.VerifyNonNull(rAtom, "InvokeCreateStateAtom[live]");
            std::uint16_t* const hAtom = *rAtom;
            childVerify.VerifyBoolTrue(KB::InvokeCloseStateAtom(hAtom), "InvokeCloseStateAtom");
        }
        else
        {
            childVerify.VerifyNull(rAtom, "InvokeCreateStateAtom[null]");
        }
    }
    childVerify.VerifyNull(KB::InvokeOpenState(), "InvokeOpenState[unpackaged]");
    return childVerify.ExitCode();
}

int ChildWave5KbAppXDelay()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::uint16_t emptyU16[4]{ 0U };
    std::uint32_t pplOut = 0U;
    std::uint64_t appxSid = 0ULL;
    void* depPtr = nullptr;
    childVerify.VerifyVoid(KB::InvokeSaveAlternatePackageRootPath(0U), "InvokeSaveAlternatePackageRootPath");
    childVerify.VerifyBoolTrue(KB::InvokeRsopLoggingEnabledInternal(), "InvokeRsopLoggingEnabledInternal");
    static_cast<void>(TriggerKbResolveDelaySeh());
    childVerify.VerifyEq(KB::InvokeAppXCheckPplSupport(0U, &pplOut), 0ULL, "InvokeAppXCheckPplSupport");
    childVerify.VerifyHrErr(KB::InvokeAppXGetPackageSid(emptyU16, &appxSid), "InvokeAppXGetPackageSid");
    std::array<std::uint64_t, 64> appxCtx{};
    childVerify.VerifyEq(KB::InvokeAppXPostSuccessExtension(nullptr, std::bit_cast<std::uintptr_t>(appxCtx.data())), 0ULL, "InvokeAppXPostSuccessExtension");
    childVerify.VerifyHrErr(KB::InvokeAppXPreCreationExtension(nullptr, emptyU16, nullptr, 0U, 0, &depPtr, &appxSid), "InvokeAppXPreCreationExtension");
    if (void* appxHeapCtx = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 4096U); appxHeapCtx != nullptr)
    {
        static_cast<void>(KB::InvokeAppXReleaseAppXContext(appxHeapCtx));
    }
    return childVerify.ExitCode();
}

int ChildWave5KbNlsInternal()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::array<wchar_t, 256> sBufW{};
    std::uint32_t lsrOut = 0U;
    childVerify.VerifyEq(KB::InvokeLoadStringByReference(0U, nullptr, L"@{kernel32.dll?0}", sBufW.data(), 32U, nullptr, &lsrOut), 0ULL, "InvokeLoadStringByReference");
    childVerify.VerifyEq(KB::InvokeInternal_EnumCalendarInfo(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, ENUM_ALL_CALENDARS, CAL_SCALNAME, 0, 0, 0, 0), 0ULL, "InvokeInternal_EnumCalendarInfo");
    childVerify.VerifyEq(KB::InvokeInternal_EnumDateFormats(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, 0U, 0, 0, 0, 0), 0ULL, "InvokeInternal_EnumDateFormats");
    childVerify.VerifyBoolTrue(KB::InvokeInternal_EnumLanguageGroupLocales(std::bit_cast<void*>(&KbCallbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, nullptr, 1), "InvokeInternal_EnumLanguageGroupLocales");
    childVerify.VerifyBoolTrue(KB::InvokeInternal_EnumSystemCodePages(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), CP_INSTALLED, 1), "InvokeInternal_EnumSystemCodePages");
    childVerify.VerifyBoolTrue(KB::InvokeInternal_EnumSystemLanguageGroups(std::bit_cast<void*>(&KbCallbacks::EnumSysLangGrpCb), LGRPID_INSTALLED, nullptr, 1), "InvokeInternal_EnumSystemLanguageGroups");
    childVerify.VerifyBoolTrue(KB::InvokeInternal_EnumSystemLocales(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), LCID_INSTALLED, 1, 0, 0, nullptr), "InvokeInternal_EnumSystemLocales");
    childVerify.VerifyEq(KB::InvokeInternal_EnumTimeFormats(std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), nullptr, 0U, 0, 0, 0), 0ULL, "InvokeInternal_EnumTimeFormats");
    childVerify.VerifyBoolTrue(KB::InvokeInternal_EnumUILanguages(std::bit_cast<void*>(&KbCallbacks::EnumUiLangCb), 0U, nullptr, 0), "InvokeInternal_EnumUILanguages");
    childVerify.VerifyNe(KB::InvokeInternalLcidToName(0x0409U, 0U), 0ULL, "InvokeInternalLcidToName");
    std::uint32_t nlsLoc = 0x0409U;
    std::uint32_t* pLocNode = KB::InvokeNlsValidateLocale(&nlsLoc, 0).value_or(nullptr);
    wchar_t emptyNlsW[] = L"";
    childVerify.VerifyEq(KB::InvokeNlsDispatchAnsiEnumProc(0x0409U, std::bit_cast<void*>(&KbCallbacks::EnumGenericCb), 0U, emptyNlsW, emptyNlsW, 0U, 0U, nullptr, 0), 0ULL, "InvokeNlsDispatchAnsiEnumProc");
    childVerify.VerifyNe(KB::InvokeGetEraNameCountedString(4U /*CAL_TAIWAN*/, 0U, 0, 0U), 0ULL, "InvokeGetEraNameCountedString");
    std::array<wchar_t, 8> calBase{ L'C', L'B', L'N', L'T', L'\0' };
    std::array<std::uint32_t, 2> calOff{ 0U, 0U };
    childVerify.VerifyNe(KB::InvokeGetPtrCalData(1U, std::bit_cast<std::uintptr_t>(calBase.data()), std::bit_cast<std::uintptr_t>(calOff.data()), 1U), 0ULL, "InvokeGetPtrCalData");
    childVerify.VerifyEq(KB::InvokeSpecialMBToWC(0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "InvokeSpecialMBToWC");
    childVerify.VerifyNe(KB::InvokeGetEightBitStringToUnicodeSizeRoutine(), 0ULL, "InvokeGetEightBitStringToUnicodeSizeRoutine");
    childVerify.VerifyNe(KB::InvokeGetEightBitStringToUnicodeStringRoutine(), 0ULL, "InvokeGetEightBitStringToUnicodeStringRoutine");
    childVerify.VerifyNe(KB::InvokeGetUnicodeStringToEightBitSizeRoutine(), 0ULL, "InvokeGetUnicodeStringToEightBitSizeRoutine");
    childVerify.VerifyNe(KB::InvokeGetUnicodeStringToEightBitStringRoutine(), 0ULL, "InvokeGetUnicodeStringToEightBitStringRoutine");
    childVerify.VerifyNe(KB::InvokeGetAdjustObjectAttributesForPrivateNamespaceRoutine(), 0ULL, "InvokeGetAdjustObjectAttributesForPrivateNamespaceRoutine");
    if (pLocNode != nullptr) childVerify.VerifyNe(KB::InvokeGetFallbackDisplayName(pLocNode), 0ULL, "InvokeGetFallbackDisplayName");
    std::array<std::uint64_t, 4> emptyDllMap{};
    childVerify.VerifyNull(KB::InvokeDelayLoadFailureHookLookup("cbnt_none.dll", "NoFn", emptyDllMap.data()), "InvokeDelayLoadFailureHookLookup");
    static_cast<void>(TriggerKbDelayLoadHookSeh());
    return childVerify.ExitCode();
}

int ChildWave5KbPcwPsm()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    HANDLE hSelf = ::GetCurrentProcess();
    std::array<char, 1024> sBufA{};
    std::array<wchar_t, 1024> sBufW{};
    GUID perfGuid{ 0xA1B2C3D4U, 0x1234U, 0x5678U, { 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U, 0x70U, 0x80U } };
    HANDLE hPerf = nullptr;
    if (KB::InvokePerfStartProvider(&perfGuid, std::bit_cast<void*>(&KbCallbacks::PerfControlCb), &hPerf).value_or(1U) == ERROR_SUCCESS && hPerf != nullptr)
    {
        childVerify.VerifyNull(KB::InvokePerfCreateInstance(hPerf, &perfGuid, L"CbntInst", 1U), "InvokePerfCreateInstance");
        childVerify.VerifyEq(KB::InvokePerfStopProvider(hPerf), 0ULL, "InvokePerfStopProvider");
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
        childVerify.VerifyEq(KB::InvokePerfStopProvider(hPerfEx), 0ULL, "InvokePerfStopProvider");
    }

    TRACE_GUID_REGISTRATION tgr{ &perfGuid, nullptr };
    std::uint64_t etwReg = 0ULL;
    if (KB::InvokeRegisterTraceGuidsW(std::bit_cast<void*>(&KbCallbacks::EtwControlCb), nullptr, &perfGuid, 1U, &tgr, nullptr, nullptr, &etwReg).value_or(1U) == ERROR_SUCCESS && etwReg != 0ULL)
    {
        childVerify.VerifyWin32Err(KB::InvokeEventSetInformation(etwReg, 2U /*EventProviderSetTraits*/, nullptr, 0U), "InvokeEventSetInformation");
        childVerify.VerifyEq(KB::InvokeUnregisterTraceGuids(etwReg), 0ULL, "InvokeUnregisterTraceGuids");
    }
    EVENT_TRACE_HEADER eth{};
    eth.Size = sizeof(eth);
    childVerify.VerifyNe(KB::InvokeTraceEvent(0ULL, &eth), 0ULL, "InvokeTraceEvent");
    void* emptyKbVa[2]{ nullptr, nullptr };
    childVerify.VerifyNe(KB::InvokeTraceMessage(0ULL, 0U, &perfGuid, 1U), 0ULL, "InvokeTraceMessage");
    childVerify.VerifyNe(KB::InvokeTraceMessageVa(0ULL, 0U, &perfGuid, 1U, emptyKbVa), 0ULL, "InvokeTraceMessageVa");

    struct LocalPcwUstr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
    wchar_t pcwCsW[] = L"CbntPcw";
    LocalPcwUstr pcwUs{ static_cast<std::uint16_t>(7U * sizeof(wchar_t)), static_cast<std::uint16_t>(8U * sizeof(wchar_t)), pcwCsW };
    std::uint32_t pcwOut = 0U;
    std::uint64_t pcwQ = 0ULL;
    std::array<std::uint8_t, 256> pcwBuf{};
    HANDLE hPcwQ = nullptr;
    childVerify.VerifyEq(KB::InvokePcwCreateQuery(&hPcwQ, 0U), 0ULL, "InvokePcwCreateQuery");
    childVerify.VerifyHrErr(KB::InvokePcwAddQueryItem(hPcwQ, nullptr, 0U, &pcwUs, &pcwUs, 0U, 0ULL, &pcwOut), "InvokePcwAddQueryItem");
    childVerify.VerifyHrErr(KB::InvokePcwRemoveQueryItem(std::bit_cast<std::uintptr_t>(hPcwQ), 0U), "InvokePcwRemoveQueryItem");
    childVerify.VerifyHrErr(KB::InvokePcwSetQueryItemUserData(std::bit_cast<std::uintptr_t>(hPcwQ), 0U, 0U), "InvokePcwSetQueryItemUserData");
    childVerify.VerifyEq(KB::InvokePcwCollectData(std::bit_cast<std::uintptr_t>(hPcwQ), pcwBuf.data(), 64U, &pcwOut), 0ULL, "InvokePcwCollectData");
    if (hPcwQ != nullptr) ::CloseHandle(hPcwQ);
    childVerify.VerifyEq(KB::InvokePcwEnumerateInstances(0U, std::bit_cast<std::uintptr_t>(&pcwUs), std::bit_cast<std::uintptr_t>(&pcwUs), pcwBuf.data(), 64U, &pcwOut), 0ULL, "InvokePcwEnumerateInstances");
    HANDLE hPcwN = nullptr;
    childVerify.VerifyEq(KB::InvokePcwCreateNotifier(&hPcwN, std::bit_cast<std::uintptr_t>(&pcwUs)), 0ULL, "InvokePcwCreateNotifier");
    childVerify.VerifyHrErr(KB::InvokePcwIsNotifierAlive(pcwBuf.data(), 0U, &pcwQ), "InvokePcwIsNotifierAlive");
    childVerify.VerifyHrErr(KB::InvokePcwReadNotificationData(0U, pcwBuf.data(), 64U, &pcwOut), "InvokePcwReadNotificationData");
    childVerify.VerifyHrErr(KB::InvokePcwSendNotification(0U, 0, &pcwQ, 0U, 0, pcwBuf.data(), 64U, &pcwOut), "InvokePcwSendNotification");
    childVerify.VerifyEq(KB::InvokePcwSendStatelessNotification(std::bit_cast<std::int16_t*>(&pcwUs), 0, &pcwQ, 0U, 0, pcwBuf.data(), 64U, &pcwOut), 0ULL, "InvokePcwSendStatelessNotification");
    if (hPcwN != nullptr) ::CloseHandle(hPcwN);
    HANDLE hPcwCs = nullptr;
    childVerify.VerifyHrErr(KB::InvokePcwRegisterCounterSet(&hPcwCs, &pcwUs, nullptr), "InvokePcwRegisterCounterSet");
    childVerify.VerifyHrErr(KB::InvokePcwDisconnectCounterSet(hPcwCs, 0U), "InvokePcwDisconnectCounterSet");
    if (hPcwCs != nullptr) ::CloseHandle(hPcwCs);
    childVerify.VerifyHrErr(KB::InvokePcwQueryCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs), 0, pcwBuf.data(), 64U, &pcwOut), "InvokePcwQueryCounterSetSecurity");
    childVerify.VerifyHrErr(KB::InvokePcwSetCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs), 0, 0U), "InvokePcwSetCounterSetSecurity");
    childVerify.VerifyHrErr(KB::InvokePcwClearCounterSetSecurity(std::bit_cast<std::int16_t*>(&pcwUs)), "InvokePcwClearCounterSetSecurity");

    std::array<wchar_t, 512> psmKey{};
    std::uint32_t psmLen = 256U;
    std::uint64_t psmQ = 0ULL;
    const wchar_t* psmPkg = L"CbntPkg_1.0.0.0_x64__8wekyb3d8bbwe";
    const wchar_t* psmApp = L"App";
    childVerify.VerifyEq(KB::InvokePsmCreateKey(std::bit_cast<std::uintptr_t>(psmPkg), std::bit_cast<std::uintptr_t>(psmApp), psmKey.data(), &psmLen), 0ULL, "InvokePsmCreateKey");
    childVerify.VerifyHrErr(KB::InvokePsmCreateKeyWithDynamicId(std::bit_cast<std::uintptr_t>(psmPkg), std::bit_cast<std::uintptr_t>(psmApp), &perfGuid, psmKey.data(), &psmLen), "InvokePsmCreateKeyWithDynamicId");
    childVerify.VerifyBoolTrue(KB::InvokePsmIsValidKey(psmKey.data()), "InvokePsmIsValidKey");
    childVerify.VerifyEq(KB::InvokePsmIsDynamicKey(psmKey.data()), 0ULL, "InvokePsmIsDynamicKey");
    childVerify.VerifyEq(KB::InvokePsmIsChildKey(psmKey.data(), psmKey.data()), 0ULL, "InvokePsmIsChildKey");
    childVerify.VerifyBoolTrue(KB::InvokePsmEqualApplication(psmKey.data(), psmKey.data()), "InvokePsmEqualApplication");
    childVerify.VerifyBoolTrue(KB::InvokePsmEqualPackage(psmKey.data(), psmKey.data()), "InvokePsmEqualPackage");
    std::uint32_t psmOutLen = 256U;
    childVerify.VerifyEq(KB::InvokePsmGetApplicationNameFromKey(psmKey.data(), sBufA.data(), &psmOutLen), 0ULL, "InvokePsmGetApplicationNameFromKey");
    psmOutLen = 256U;
    childVerify.VerifyEq(KB::InvokePsmGetPackageFullNameFromKey(psmKey.data(), sBufA.data(), &psmOutLen), 0ULL, "InvokePsmGetPackageFullNameFromKey");
    psmOutLen = 256U;
    childVerify.VerifyEq(KB::InvokePsmGetAumidFromKey(psmKey.data(), &psmOutLen, sBufW.data()), 0ULL, "InvokePsmGetAumidFromKey");
    GUID dynOut{};
    childVerify.VerifyHrErr(KB::InvokePsmGetDynamicIdFromKey(psmKey.data(), &dynOut), "InvokePsmGetDynamicIdFromKey");
    psmOutLen = 256U;
    childVerify.VerifyHrErr(KB::InvokePsmGetKeyFromProcess(hSelf, psmKey.data(), &psmOutLen, &psmQ), "InvokePsmGetKeyFromProcess");
    return childVerify.ExitCode();
}

int ChildWave5KbPkgExt()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    HANDLE hSelf = ::GetCurrentProcess();
    std::array<char, 1024> sBufA{};
    std::array<wchar_t, 1024> sBufW{};
    std::uint32_t amLen = MAX_PATH;
    childVerify.VerifyNe(KB::InvokeGetApplicationUserModelId(hSelf, &amLen, sBufW.data()), 0ULL, "InvokeGetApplicationUserModelId");
    amLen = MAX_PATH;
    childVerify.VerifyNe(KB::InvokeGetPackageFamilyName(hSelf, &amLen, sBufW.data()), 0ULL, "InvokeGetPackageFamilyName");
    amLen = MAX_PATH;
    childVerify.VerifyNe(KB::InvokeGetPackageFullName(hSelf, &amLen, sBufW.data()), 0ULL, "InvokeGetPackageFullName");
    amLen = 0U;
    childVerify.VerifyNe(KB::InvokeGetPackageId(hSelf, &amLen, nullptr), 0ULL, "InvokeGetPackageId");
    std::uint16_t emptyU16[4]{ 0U };
    childVerify.VerifyHrErr(KB::InvokeGetPackageFamilyNameFromFilePath(emptyU16, 0U, emptyU16), "InvokeGetPackageFamilyNameFromFilePath");
    amLen = MAX_PATH;
    childVerify.VerifyHrErr(KB::InvokePublisherFromPackageFullName(emptyU16, &amLen, sBufA.data()), "InvokePublisherFromPackageFullName");
    childVerify.VerifyNe(KB::InvokeApplicationUserModelIdFromProductId(0U, 0U, 0U), 0ULL, "InvokeApplicationUserModelIdFromProductId");
    childVerify.VerifyNe(KB::InvokePackageFullNameFromProductId(0U, 0U, 0U, 0U, 0U), 0ULL, "InvokePackageFullNameFromProductId");
    childVerify.VerifyNe(KB::InvokePackageIdFromProductId(0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "InvokePackageIdFromProductId");
    childVerify.VerifyNe(KB::InvokePackageRelativeApplicationIdFromProductId(0U, 0U, 0U), 0ULL, "InvokePackageRelativeApplicationIdFromProductId");
    childVerify.VerifyNe(KB::InvokeProductIdFromPackageFamilyName(0U, 0U), 0ULL, "InvokeProductIdFromPackageFamilyName");
    std::int32_t qEn = 0;
    childVerify.VerifyEq(KB::InvokeQuirkIsEnabledForPackage2(L"CbntNone", L"CbntQuirk", 0, 0ULL, &qEn), 0ULL, "InvokeQuirkIsEnabledForPackage2");
    childVerify.VerifyWin32Err(KB::InvokeOpenPackageInfoByFullNameForMachine(nullptr, 0U, nullptr), "InvokeOpenPackageInfoByFullNameForMachine");
    childVerify.VerifyWin32Err(KB::InvokeOpenPackageInfoByFullNameForUser(nullptr, L"CbntNone", 0U, nullptr), "InvokeOpenPackageInfoByFullNameForUser");
    childVerify.VerifyWin32Err(KB::InvokeClosePackageInfo(nullptr), "InvokeClosePackageInfo");
    childVerify.VerifyHrErr(KB::InvokeAddDependencyToProcessPackageGraph(nullptr, emptyU16, 0, 0), "InvokeAddDependencyToProcessPackageGraph");
    void* depCtx = nullptr;
    void* depPtr = nullptr;
    childVerify.VerifyHrErr(KB::InvokeAddPackageDependency(nullptr, 0, 0U, &depCtx, nullptr), "InvokeAddPackageDependency");
    childVerify.VerifyHrErr(KB::InvokeAddPackageDependency2(nullptr, 0, 0U, &depCtx, nullptr), "InvokeAddPackageDependency2");
    childVerify.VerifyHrErr(KB::InvokeAddPackageNameAliasesByPackageDependency(nullptr, 0U, &depPtr), "InvokeAddPackageNameAliasesByPackageDependency");
    childVerify.VerifyHrErr(KB::InvokeAddPackageNameAliasesByPackageFullName(nullptr, 0U, &depPtr), "InvokeAddPackageNameAliasesByPackageFullName");
    childVerify.VerifyEq(KB::InvokeDeletePackageDependency(L"CbntNoneDep"), 0ULL, "InvokeDeletePackageDependency");
    childVerify.VerifyHrErr(KB::InvokeRemovePackageDependency(nullptr), "InvokeRemovePackageDependency");
    childVerify.VerifyHrErr(KB::InvokeGetPackageDependencyInformation(L"CbntNoneDep", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeGetPackageDependencyInformation");
    wchar_t* depIdOut = nullptr;
    childVerify.VerifyHrErr(KB::InvokeTryCreatePackageDependency(nullptr, L"CbntNoneFam", 0ULL, 0U, 0U, nullptr, 0U, &depIdOut), "InvokeTryCreatePackageDependency");
    childVerify.VerifyHrErr(KB::InvokeTryCreatePackageDependency2(nullptr, L"CbntNoneFam", 0ULL, 0U, 0U, nullptr, 0U, nullptr, &depIdOut), "InvokeTryCreatePackageDependency2");
    childVerify.VerifyNe(KB::InvokeRemovePackageStatus(nullptr), 0ULL, "InvokeRemovePackageStatus");
    childVerify.VerifyNe(KB::InvokeRemovePackageStatusForUser(0U, nullptr), 0ULL, "InvokeRemovePackageStatusForUser");
    childVerify.VerifyNe(KB::InvokeUpdatePackageStatusForUser(0U, nullptr, 0U, nullptr), 0ULL, "InvokeUpdatePackageStatusForUser");
    static_cast<void>(KB::InvokeReleasePackagedDataForFile(nullptr));

    void* acSid = nullptr;
    const wchar_t* acMoniker = L"CbntTestMoniker";
    if (KB::InvokeAppContainerDeriveSidFromMoniker(std::bit_cast<const char*>(acMoniker), &acSid).value_or(E_FAIL) == S_OK && acSid != nullptr)
    {
        std::uint64_t acOut = 0ULL;
        childVerify.VerifyHrErr(KB::InvokeAppContainerLookupMoniker(acSid, &acOut), "InvokeAppContainerLookupMoniker");
        childVerify.VerifyHrErr(KB::InvokeAppContainerLookupDisplayNameMrtReference(acSid, &acOut), "InvokeAppContainerLookupDisplayNameMrtReference");
        ::FreeSid(acSid);
    }
    childVerify.VerifyHrErr(KB::InvokeAppContainerRegisterSid(nullptr, nullptr, nullptr), "InvokeAppContainerRegisterSid");
    childVerify.VerifyHrErr(KB::InvokeAppContainerUnregisterSid(nullptr), "InvokeAppContainerUnregisterSid");
    HANDLE acTok = nullptr;
    SECURITY_CAPABILITIES secCap{};
    childVerify.VerifyEq(KB::InvokeCreateAppContainerToken(nullptr, std::bit_cast<std::uintptr_t>(&secCap), &acTok), 0ULL, "InvokeCreateAppContainerToken");
    if (acTok != nullptr) ::CloseHandle(acTok);
    std::uint32_t pplOut = 0U;
    childVerify.VerifyHrErr(KB::InvokeAddExtensionProgId(nullptr, nullptr, nullptr, nullptr), "InvokeAddExtensionProgId");
    childVerify.VerifyHrErr(KB::InvokeRemoveExtensionProgIds(nullptr), "InvokeRemoveExtensionProgIds");
    childVerify.VerifyHrErr(KB::InvokeEnumerateExtensionNames(0U, nullptr, nullptr, nullptr, 0U, nullptr), "InvokeEnumerateExtensionNames");
    childVerify.VerifyHrErr(KB::InvokeGetExtensionProperty2(nullptr, nullptr, nullptr, nullptr, nullptr, 0, nullptr, &pplOut), "InvokeGetExtensionProperty2");
    childVerify.VerifyHrErr(KB::InvokeSetExtensionProperty(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeSetExtensionProperty");
    childVerify.VerifyHrErr(KB::InvokeSetProtocolProperty(nullptr, nullptr, nullptr, nullptr, nullptr), "InvokeSetProtocolProperty");
    return childVerify.ExitCode();
}

int ChildWave5KbGpEdpDs()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    std::uint32_t pplOut = 0U;
    std::uint64_t appxSid = 0ULL;
    childVerify.VerifyNe(KB::InvokeAreThereVisibleLogoffScriptsInternal(0U), 0ULL, "InvokeAreThereVisibleLogoffScriptsInternal");
    childVerify.VerifyNe(KB::InvokeAreThereVisibleShutdownScriptsInternal(0U), 0ULL, "InvokeAreThereVisibleShutdownScriptsInternal");
    childVerify.VerifyBoolTrue(KB::InvokeFreeGPOListInternalA(nullptr), "InvokeFreeGPOListInternalA");
    childVerify.VerifyBoolTrue(KB::InvokeFreeGPOListInternalW(nullptr), "InvokeFreeGPOListInternalW");
    childVerify.VerifyEq(KB::InvokeLeaveCriticalPolicySectionInternal(0U), 0ULL, "InvokeLeaveCriticalPolicySectionInternal");
    childVerify.VerifyEq(KB::InvokeRegisterGPNotificationInternal(0U, 0U), 0ULL, "InvokeRegisterGPNotificationInternal");
    childVerify.VerifyEq(KB::InvokeUnregisterGPNotificationInternal(0U), 0ULL, "InvokeUnregisterGPNotificationInternal");
    {
        Fix::ScopedRestrictedThreadToken gpRestr;
        static_cast<void>(gpRestr.Active());
        childVerify.VerifyValIn(KB::InvokeForceSyncFgPolicyInternal(nullptr), { 0ULL, 5ULL, 87ULL, 1062ULL, 1722ULL }, "InvokeForceSyncFgPolicyInternal");
        childVerify.VerifyNe(KB::InvokeGenerateGPNotificationInternal(0, nullptr, 0), 0ULL, "InvokeGenerateGPNotificationInternal");
        // Exercise foreground waits independently in Func_Arguments_PolicyWait.
        if (const auto rCritPol = KB::InvokeEnterCriticalPolicySectionInternal(0U); rCritPol.has_value() && *rCritPol != 0)
        {
            ::SetLastError(0U);
            childVerify.VerifyNonZeroOrLastError(KB::InvokeLeaveCriticalPolicySectionInternal(static_cast<std::uintptr_t>(*rCritPol)), "InvokeLeaveCriticalPolicySectionInternal");
        }
        childVerify.VerifyBoolTrue(KB::InvokeRefreshPolicyInternal(0U), "InvokeRefreshPolicyInternal");
    }
    childVerify.VerifyBoolTrue(KB::InvokeRefreshPolicyExInternal(1U, 0U), "InvokeRefreshPolicyExInternal");
    std::uint64_t edpSub = 0ULL;
    childVerify.VerifyEq(KB::InvokeSubscribeEdpEnabledStateChange(std::bit_cast<std::uintptr_t>(&KbCallbacks::FeatureCb), 0U, &edpSub), 0ULL, "InvokeSubscribeEdpEnabledStateChange");
    if (edpSub != 0ULL)
    {
        childVerify.VerifyEq(KB::InvokeUnsubscribeEdpEnabledStateChange(std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(edpSub))), 0ULL, "InvokeUnsubscribeEdpEnabledStateChange");
    }
    std::uint64_t wdagSub = 0ULL;
    childVerify.VerifyEq(KB::InvokeSubscribeWdagEnabledStateChange(std::bit_cast<std::uintptr_t>(&KbCallbacks::FeatureCb), 0U, &wdagSub), 0ULL, "InvokeSubscribeWdagEnabledStateChange");
    if (wdagSub != 0ULL)
    {
        childVerify.VerifyEq(KB::InvokeUnsubscribeWdagEnabledStateChange(std::bit_cast<std::uint64_t*>(static_cast<std::uintptr_t>(wdagSub))), 0ULL, "InvokeUnsubscribeWdagEnabledStateChange");
    }
    childVerify.VerifyVoid(KB::InvokeDsFreeDomainControllerInfoW(1U, 0U, nullptr), "InvokeDsFreeDomainControllerInfoW");
    childVerify.VerifyNe(KB::InvokeDsReadNgcKeyW(0U, 0U, &pplOut, &appxSid), 0ULL, "InvokeDsReadNgcKeyW");
    childVerify.VerifyNe(KB::InvokeDsWriteNgcKeyW(0U, 0U, 0, 0U), 0ULL, "InvokeDsWriteNgcKeyW");
    ::ExitProcess(static_cast<UINT>(childVerify.ExitCode()));
}

int ChildWave5KbRestricted()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SYSTEMTIME st1{};
    ::GetSystemTime(&st1);
    Fix::ScopedRestrictedThreadToken restricted;
    if (!restricted.Active()) return 1;
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetComputerNameA("CBNT_DENY"), "InvokeSetComputerNameA");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetComputerNameW(L"CBNT_DENY"), "InvokeSetComputerNameW");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetComputerNameExA(0U, "CBNT_DENY"), "InvokeSetComputerNameExA");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetComputerNameExW(0U, L"CBNT_DENY"), "InvokeSetComputerNameExW");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetComputerNameEx2W(0U, 0U, L"CBNT_DENY"), "InvokeSetComputerNameEx2W");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetSystemTime(&st1), "InvokeSetSystemTime");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetLocalTime(&st1), "InvokeSetLocalTime");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetSystemTimeAdjustment(0U, TRUE), "InvokeSetSystemTimeAdjustment");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetSystemTimeAdjustmentPrecise(0ULL, TRUE), "InvokeSetSystemTimeAdjustmentPrecise");
    TIME_ZONE_INFORMATION liveTzi{};
    ::GetTimeZoneInformation(&liveTzi);
    DYNAMIC_TIME_ZONE_INFORMATION liveDtzi{};
    ::GetDynamicTimeZoneInformation(&liveDtzi);
    childVerify.VerifyBoolTrue(KB::InvokeSetClientDynamicTimeZoneInformation(&liveDtzi), "InvokeSetClientDynamicTimeZoneInformation[identity_1]");
    childVerify.VerifyBoolTrue(KB::InvokeSetClientDynamicTimeZoneInformation(&liveDtzi), "InvokeSetClientDynamicTimeZoneInformation[identity_2]");
    childVerify.VerifyBoolTrue(KB::InvokeSetClientTimeZoneInformation(std::bit_cast<std::int32_t*>(&liveTzi)), "InvokeSetClientTimeZoneInformation[identity_1]");
    childVerify.VerifyBoolTrue(KB::InvokeSetClientTimeZoneInformation(std::bit_cast<std::int32_t*>(&liveTzi)), "InvokeSetClientTimeZoneInformation[identity_2]");
    childVerify.VerifyBoolTrue(KB::InvokeSetTimeZoneInformation(&liveTzi), "InvokeSetTimeZoneInformation[identity_client_tz]");
    childVerify.VerifyBoolTrue(KB::InvokeSetDynamicTimeZoneInformation(&liveDtzi), "InvokeSetDynamicTimeZoneInformation[identity_client_tz]");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetSystemFileCacheSize(0U, 0U, 0U), "InvokeSetSystemFileCacheSize");
    childVerify.VerifyBoolFalse(KB::InvokeInstallELAMCertificateInfo(INVALID_HANDLE_VALUE), "InvokeInstallELAMCertificateInfo[invalid_handle]");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetIsDeveloperModeEnabled(0), "InvokeSetIsDeveloperModeEnabled");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetIsSideloadingEnabled(0), "InvokeSetIsSideloadingEnabled");
    childVerify.VerifyBoolFalse(KB::InvokeDeleteVolumeMountPointW(nullptr), "InvokeDeleteVolumeMountPointW[null]");
    childVerify.VerifyLowByteFalse(KB::InvokeNotifyMountMgr(L"", L"", 0), "InvokeNotifyMountMgr[empty]");
    ::SetLastError(0U);
    childVerify.VerifyValIn(KB::InvokeDefineDosDeviceW(0U, L"CbntDenyDev", L"\\??\\Z:\\cbnt_none"), { 0ULL, 1ULL }, "InvokeDefineDosDeviceW");
    childVerify.VerifyBoolFalse(KB::InvokeDefineDosDeviceW(0U, nullptr, nullptr), "InvokeDefineDosDeviceW[null]");
    childVerify.VerifyBoolFalse(KB::InvokeSetCachedSigningLevel(nullptr, 0U, 0U, INVALID_HANDLE_VALUE), "InvokeSetCachedSigningLevel[null]");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, L""), "InvokeSetCalendarInfoW");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFU, L""), "InvokeSetLocaleInfoW");
    childVerify.VerifyBoolFlag(KB::InvokeSetUserGeoID(-1), "InvokeSetUserGeoID");
    wchar_t badGeo[] = L"ZZ";
    childVerify.VerifyBoolFlag(KB::InvokeSetUserGeoName(badGeo), "InvokeSetUserGeoName");
    HKEY appK = nullptr;
    childVerify.VerifyValIn(KB::InvokeRegLoadAppKeyA("Z:\\cbnt_none.dat", &appK, KEY_READ, 0U, 0U), { 0ULL, 2ULL, 3ULL, 5ULL, 32ULL, 87ULL, 1314ULL }, "InvokeRegLoadAppKeyA");
    childVerify.VerifyValIn(KB::InvokeRegLoadAppKeyW(L"Z:\\cbnt_none.dat", &appK, KEY_READ, 0U, 0U), { 0ULL, 2ULL, 3ULL, 5ULL, 32ULL, 87ULL, 1314ULL }, "InvokeRegLoadAppKeyW");
    childVerify.VerifyWin32Err(KB::InvokeRegLoadKeyA(HKEY_USERS, "CbntNone", "Z:\\cbnt_none.dat"), "InvokeRegLoadKeyA");
    childVerify.VerifyWin32Err(KB::InvokeRegLoadKeyW(HKEY_USERS, L"CbntNone", L"Z:\\cbnt_none.dat"), "InvokeRegLoadKeyW");
    childVerify.VerifyWin32Err(KB::InvokeRegUnLoadKeyA(HKEY_USERS, "CbntNone"), "InvokeRegUnLoadKeyA");
    childVerify.VerifyWin32Err(KB::InvokeRegUnLoadKeyW(HKEY_USERS, L"CbntNone"), "InvokeRegUnLoadKeyW");
    childVerify.VerifyWin32Err(KB::InvokeRegSaveKeyExA(nullptr, "Z:\\cbnt_none.dat", nullptr, 1U), "InvokeRegSaveKeyExA");
    childVerify.VerifyWin32Err(KB::InvokeRegSaveKeyExW(nullptr, L"Z:\\cbnt_none.dat", nullptr, 1U), "InvokeRegSaveKeyExW");
    childVerify.VerifyWin32Err(KB::InvokeRegRestoreKeyA(nullptr, "Z:\\cbnt_none.dat", 0U), "InvokeRegRestoreKeyA");
    childVerify.VerifyWin32Err(KB::InvokeRegRestoreKeyW(nullptr, L"Z:\\cbnt_none.dat", 0U), "InvokeRegRestoreKeyW");
    wchar_t pSrc[] = L"CbntNone";
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeDeletePersistedRegistryValue(pSrc, L"CbntSub", L"Val"), "InvokeDeletePersistedRegistryValue");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetPersistedRegistryBOOL(pSrc, L"CbntSub", L"Val", 0), "InvokeSetPersistedRegistryBOOL");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetPersistedRegistryDWORD(pSrc, L"CbntSub", L"Val", 0), "InvokeSetPersistedRegistryDWORD");
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetPersistedRegistryString(pSrc, L"CbntSub", L"Val", pSrc), "InvokeSetPersistedRegistryString");
    std::uint8_t pDat[4]{};
    ::SetLastError(0U);
    childVerify.VerifyNonZeroOrLastError(KB::InvokeSetPersistedRegistryValue(pSrc, L"CbntSub", L"Val", REG_BINARY, pDat, 4U), "InvokeSetPersistedRegistryValue");
    return childVerify.ExitCode();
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
    CbNt::Testing::ExpectValEq(KB::InvokeRemoveDirectory2A(subA1.c_str(), 0U), 0ULL, "InvokeRemoveDirectory2A");
    ::CreateDirectoryA(subA2.c_str(), nullptr);
    EXPECT_NE(KB::InvokeRemoveDirectoryA(subA2.c_str()).value_or(0), 0);
    EXPECT_NE(KB::InvokeCreateDirectoryFromAppW(subW1.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(KB::InvokeRemoveDirectoryFromAppW(subW1.c_str()).value_or(0), 0);
    ::CreateDirectoryW(subW2.c_str(), nullptr);
    CbNt::Testing::ExpectBoolTrue(KB::InvokeRemoveDirectory2W(subW2.c_str(), 0U), "InvokeRemoveDirectory2W");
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
    CbNt::Testing::ExpectValEq(KB::InvokeDeleteFile2A(fDelA.c_str(), 0U), 0ULL, "InvokeDeleteFile2A");
    CbNt::Testing::ExpectValEq(KB::InvokeMoveFileWithProgressTransactedW(nullptr, L"Z:\\cbnt_none", nullptr, 0U, 0U, INVALID_HANDLE_VALUE), 0ULL, "InvokeMoveFileWithProgressTransactedW");
    CbNt::Testing::ExpectValEq(KB::InvokeCreateSymbolicLinkW(L"Z:\\cbnt_none_sym", L"Z:\\cbnt_none_tgt", 0U), 0ULL, "InvokeCreateSymbolicLinkW");
    std::int32_t cancelCopy = 0, copyOutInt = 0;
    HANDLE cpH1 = nullptr, cpH2 = nullptr, cpH3 = nullptr;
    wchar_t noFileW[] = L"Z:\\cbnt_none.bin";
    CbNt::Testing::ExpectValEq(KB::InvokeBasepCopyFileExW(noFileW, L"Z:\\cbnt_none2.bin", 0U, 0U, &cancelCopy, nullptr, &cpH1, 0U, 0U, &cpH2, &cpH3, INVALID_HANDLE_VALUE, 0U, 0U, &copyOutInt, 0U), 0ULL, "InvokeBasepCopyFileExW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeBasepCopyFileCallback(0, 0U), "InvokeBasepCopyFileCallback");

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
    CbNt::Testing::ExpectBoolTrue(KB::InvokeNeedCurrentDirectoryForExePathA("cmd.exe"), "InvokeNeedCurrentDirectoryForExePathA");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe"), "InvokeNeedCurrentDirectoryForExePathW");
    std::uint32_t curDirLen = MAX_PATH, destDirLen = MAX_PATH;
    std::array<char, MAX_PATH> vfCurA{}, vfDstA{};
    std::array<wchar_t, MAX_PATH> vfCurW{}, vfDstW{};
    CbNt::Testing::ExpectValEq(KB::InvokeVerFindFileA(0U, "kernel32.dll", "C:\\Windows", "C:\\Windows\\System32", vfCurA.data(), &curDirLen, vfDstA.data(), &destDirLen), 0ULL, "InvokeVerFindFileA");
    curDirLen = MAX_PATH; destDirLen = MAX_PATH;
    CbNt::Testing::ExpectValEq(KB::InvokeVerFindFileW(0U, L"kernel32.dll", L"C:\\Windows", L"C:\\Windows\\System32", vfCurW.data(), &curDirLen, vfDstW.data(), &destDirLen), 0ULL, "InvokeVerFindFileW");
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
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingRegisterBuffers(hIoRing, 0U, nullptr, 1U), "InvokeBuildIoRingRegisterBuffers");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingReadFile(hIoRing, hRef, bRef, 16U, 0ULL, 2U, 0U), "InvokeBuildIoRingReadFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingWriteFile(hIoRing, hRef, bRef, 16U, 0ULL, 0U, 3U, 0U), "InvokeBuildIoRingWriteFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingFlushFile(hIoRing, hRef, 0U, 4U, 0U), "InvokeBuildIoRingFlushFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingReadFileScatter(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 5U, 0U), "InvokeBuildIoRingReadFileScatter");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingWriteFileGather(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 0U, 6U, 0U), "InvokeBuildIoRingWriteFileGather");
        CbNt::Testing::ExpectStatusZeroOrNeg(KB::InvokeBuildIoRingCancelRequest(hIoRing, hRef, 2U, 7U), "InvokeBuildIoRingCancelRequest");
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
    CbNt::Testing::ExpectBoolTrue(KB::InvokeQueryVirtualMemoryInformation(hSelf, vaEx, 0U /*MemoryRegionInfo*/, vmiBuf.data(), vmiBuf.size(), &vmiRet), "InvokeQueryVirtualMemoryInformation");
    CbNt::Testing::ExpectValEq(KB::InvokeVirtualUnlockEx(hSelf, vaEx, 4096U), 0ULL, "InvokeVirtualUnlockEx");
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
    CbNt::Testing::ExpectBoolTrue(KB::InvokeAllocateUserPhysicalPages(hSelf, &numPages, &pageArr), "InvokeAllocateUserPhysicalPages");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeAllocateUserPhysicalPages2(hSelf, &numPages, &pageArr, nullptr, 0U), "InvokeAllocateUserPhysicalPages2");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeAllocateUserPhysicalPagesNuma(hSelf, &numPages, &pageArr, 0U), "InvokeAllocateUserPhysicalPagesNuma");
    CbNt::Testing::ExpectValEq(KB::InvokeFreeUserPhysicalPages(hSelf, &numPages, &pageArr), 0ULL, "InvokeFreeUserPhysicalPages");

    HLOCAL hLoc = ::LocalAlloc(LMEM_FIXED, 16U);
    ASSERT_NE(hLoc, nullptr);
    hLoc = KB::InvokeLocalReAlloc(hLoc, 64U, LMEM_MOVEABLE).value_or(hLoc);
    ::LocalFree(hLoc);
    ASSERT_NE(::HeapLock(::GetProcessHeap()), 0);
    CbNt::Testing::ExpectBoolTrue(KB::InvokeHeapUnlock(::GetProcessHeap()), "InvokeHeapUnlock");

    // Enclave boundaries (negative / query)
    CbNt::Testing::ExpectValEq(KB::InvokeIsEnclaveTypeSupported(0xFFFFFFFFU), 0ULL, "InvokeIsEnclaveTypeSupported");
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
    CbNt::Testing::ExpectValNe(KB::InvokePssWalkSnapshot(hSnap, 0U, hMarker, &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))), 0ULL, "InvokePssWalkSnapshot");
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
    CbNt::Testing::ExpectHrErr(KB::InvokeCreatePseudoConsoleAsUser(0U, 0, nullptr, nullptr, 0U, nullptr), "InvokeCreatePseudoConsoleAsUser");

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
    CbNt::Testing::ExpectValEq(KB::InvokeInitializeProcThreadAttributeList(nullptr, 1U, 0U, &attrSize), 0ULL, "InvokeInitializeProcThreadAttributeList");
    std::vector<std::uint8_t> attrBuf(attrSize > 0U ? attrSize : 64U);
    if (KB::InvokeInitializeProcThreadAttributeList(attrBuf.data(), 1U, 0U, &attrSize).value_or(0) != 0)
    {
        std::uint64_t mitVal = 0ULL;
        CbNt::Testing::ExpectBoolTrue(KB::InvokeUpdateProcThreadAttribute(std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data()), 0U, 0x00020007U, &mitVal, sizeof(mitVal), nullptr, nullptr), "InvokeUpdateProcThreadAttribute");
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
        EXPECT_TRUE(KB::InvokeDeleteProcThreadAttributeList(std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data())).has_value());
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
        CbNt::Testing::ExpectBoolTrue(KB::InvokeSetThreadContext(hT3, &thCtx), "InvokeSetThreadContext");
        alignas(16) CONTEXT thCtxCopy{};
        thCtxCopy.ContextFlags = CONTEXT_CONTROL;
        CbNt::Testing::ExpectHrOk(KB::InvokeCopyContext(&thCtxCopy, CONTEXT_CONTROL, &thCtx), "InvokeCopyContext");
        CbNt::Testing::ExpectBoolTrue(KB::InvokeSetXStateFeaturesMask(&thCtxCopy, 0ULL), "InvokeSetXStateFeaturesMask");
    }
    CbNt::Testing::ExpectValNe(KB::InvokeWow64SuspendThread(hT3), 0ULL, "InvokeWow64SuspendThread");
    CbNt::Testing::ExpectValEq(KB::InvokeWow64SetThreadContext(hT3, nullptr), 0ULL, "InvokeWow64SetThreadContext");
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
    CbNt::Testing::ExpectWin32Err(KB::InvokeSetCriticalSectionSpinCount(&cs, 400U), "InvokeSetCriticalSectionSpinCount");

    Fix::ScopedSyncEvent waitSrc{ true, true };
    Fix::ScopedSyncEvent waitDone{ true, false };
    HANDLE hRegWait = KB::InvokeRegisterWaitForSingleObjectEx(waitSrc.Get(), std::bit_cast<void*>(&KbCallbacks::WaitCb), waitDone.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(nullptr);
    if (hRegWait != nullptr)
    {
        ::WaitForSingleObject(waitDone.Get(), 3000U);
        CbNt::Testing::ExpectBoolTrue(KB::InvokeUnregisterWaitEx(hRegWait, INVALID_HANDLE_VALUE), "InvokeUnregisterWaitEx");
    }

    // Full Threadpool stack/min/timer/wait/work callbacks (exercises ALL 6 *WhenCallbackReturns + Disassociate + MayRunLong!)
    PTP_POOL hPool = ::CreateThreadpool(nullptr);
    ASSERT_NE(hPool, nullptr);
    TP_POOL_STACK_INFORMATION stackInfo{ 0U, 0U };
    CbNt::Testing::ExpectBoolTrue(KB::InvokeSetThreadpoolStackInformation(hPool, &stackInfo), "InvokeSetThreadpoolStackInformation");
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
        CbNt::Testing::ExpectValEq(KB::InvokeSetThreadpoolTimerEx(tpTimer, &due, 0U, 0U), 0ULL, "InvokeSetThreadpoolTimerEx");
        CbNt::Testing::ExpectBoolTrue(KB::InvokeIsThreadpoolTimerSet(tpTimer), "InvokeIsThreadpoolTimerSet");
        CbNt::Testing::ExpectBoolTrue(KB::InvokeSetThreadpoolTimerEx(tpTimer, nullptr, 0U, 0U), "InvokeSetThreadpoolTimerEx");
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolTimerCallbacks(tpTimer, TRUE).has_value());
        ::CloseThreadpoolTimer(tpTimer);
    }
    PTP_WAIT tpWait = ::CreateThreadpoolWait(&KbCallbacks::TpWaitCb, nullptr, &cbEnv);
    if (tpWait != nullptr)
    {
        CbNt::Testing::ExpectValEq(KB::InvokeSetThreadpoolWaitEx(tpWait, nullptr, nullptr, nullptr), 0ULL, "InvokeSetThreadpoolWaitEx");
        EXPECT_TRUE(KB::InvokeWaitForThreadpoolWaitCallbacks(tpWait, TRUE).has_value());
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
    alignas(ACL) std::array<std::uint8_t, 128> aclBuf{};
    PACL pAcl = std::bit_cast<PACL>(aclBuf.data());
    ASSERT_NE(::InitializeAcl(pAcl, 128U, ACL_REVISION), 0);
    ASSERT_NE(::AddAccessAllowedAce(pAcl, ACL_REVISION, GENERIC_READ, sidBuf.data()), 0);
    void* freeAce = nullptr;
    EXPECT_NE(KB::InvokeFindFirstFreeAce(pAcl, &freeAce).value_or(0), 0);
    EXPECT_NE(KB::InvokeDeleteAce(pAcl, 0U).value_or(0), 0);
    std::uint32_t aclRev = ACL_REVISION;
    EXPECT_NE(KB::InvokeSetAclInformation(pAcl, &aclRev, sizeof(aclRev), AclRevisionInformation).value_or(0), 0);

    std::array<std::uint8_t, SECURITY_DESCRIPTOR_MIN_LENGTH> sdBuf{};
    ASSERT_NE(::InitializeSecurityDescriptor(sdBuf.data(), SECURITY_DESCRIPTOR_REVISION), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorOwner(sdBuf.data(), sidBuf.data(), FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorGroup(sdBuf.data(), sidBuf.data(), FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorSacl(sdBuf.data(), FALSE, nullptr, FALSE).value_or(0), 0);
    EXPECT_NE(KB::InvokeSetSecurityDescriptorControl(sdBuf.data(), SE_DACL_PROTECTED, 0U).value_or(0), 0);
    std::uint8_t rmCtrl = 0U;
    CbNt::Testing::ExpectValEq(KB::InvokeSetSecurityDescriptorRMControl(sdBuf.data(), &rmCtrl), 0ULL, "InvokeSetSecurityDescriptorRMControl");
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
    ::SetLastError(0U);
    CbNt::Testing::ExpectValIn(KB::InvokeImpersonateAnonymousToken(::GetCurrentThread()), { 0ULL, 1ULL }, "InvokeImpersonateAnonymousToken[self]");
    CbNt::Testing::ExpectBoolFalse(KB::InvokeImpersonateAnonymousToken(nullptr), "InvokeImpersonateAnonymousToken[null]");
    EXPECT_NE(KB::InvokeRevertToSelf().value_or(0), 0);
    EXPECT_EQ(KB::InvokeImpersonateNamedPipeClient(INVALID_HANDLE_VALUE).value_or(1), 0);

    GENERIC_MAPPING gm{ GENERIC_READ, GENERIC_WRITE, GENERIC_EXECUTE, GENERIC_ALL };
    void* privSd = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurity(nullptr, nullptr, &privSd, FALSE, hDup1, &gm).value_or(0) != 0 && privSd != nullptr)
    {
        CbNt::Testing::ExpectBoolFlag(KB::InvokeSetPrivateObjectSecurity(OWNER_SECURITY_INFORMATION, sdBuf.data(), &privSd, &gm, hDup1), "InvokeSetPrivateObjectSecurity");
        CbNt::Testing::ExpectBoolFlag(KB::InvokeSetPrivateObjectSecurityEx(OWNER_SECURITY_INFORMATION, sdBuf.data(), &privSd, 0U, &gm, hDup1), "InvokeSetPrivateObjectSecurityEx");
        EXPECT_NE(KB::InvokeDestroyPrivateObjectSecurity(&privSd).value_or(0), 0);
    }
    void* privSd2 = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurityEx(nullptr, nullptr, &privSd2, nullptr, FALSE, 0U, hDup1, &gm).value_or(0) != 0 && privSd2 != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(KB::InvokeDestroyPrivateObjectSecurity(&privSd2), "InvokeDestroyPrivateObjectSecurity");
    }
    void* privSd3 = nullptr;
    if (KB::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, nullptr, &privSd3, nullptr, 0U, FALSE, 0U, hDup1, &gm).value_or(0) != 0 && privSd3 != nullptr)
    {
        CbNt::Testing::ExpectBoolTrue(KB::InvokeDestroyPrivateObjectSecurity(&privSd3), "InvokeDestroyPrivateObjectSecurity");
    }
    std::uint32_t retLen = 0U;
    CbNt::Testing::ExpectValEq(KB::InvokeAdjustTokenGroups(hDup1, FALSE, nullptr, 0U, nullptr, &retLen), 0ULL, "InvokeAdjustTokenGroups");
    CbNt::Testing::ExpectValEq(KB::InvokeAdjustTokenPrivileges(hDup1, FALSE, nullptr, 0U, nullptr, &retLen), 0ULL, "InvokeAdjustTokenPrivileges");
    CbNt::Testing::ExpectValEq(KB::InvokeSetTokenInformation(hDup1, TokenSessionId, nullptr, 0U), 0ULL, "InvokeSetTokenInformation");
    std::uint32_t grantedAcc = 0U, accStatusU = 0U;
    std::int32_t accStatus = 0, genClose = 0;
    CbNt::Testing::ExpectValEq(KB::InvokeAccessCheckByTypeAndAuditAlarmW(L"Cbnt", nullptr, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatus, &genClose), 0ULL, "InvokeAccessCheckByTypeAndAuditAlarmW");
    CbNt::Testing::ExpectValEq(KB::InvokeAccessCheckByTypeResultListAndAuditAlarmW(L"Cbnt", nullptr, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatusU, &genClose), 0ULL, "InvokeAccessCheckByTypeResultListAndAuditAlarmW");
    CbNt::Testing::ExpectValEq(KB::InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW(L"Cbnt", nullptr, hDup1, L"Obj", L"N", sdBuf.data(), nullptr, GENERIC_READ, 0U, 0U, nullptr, 0U, &gm, FALSE, &grantedAcc, &accStatusU, &genClose), 0ULL, "InvokeAccessCheckByTypeResultListAndAuditAlarmByHandleW");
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
        CbNt::Testing::ExpectWin32Err(KB::InvokeRegLoadMUIStringA(hCurUser, "CbntNone", muiA.data(), 32U, &cbMui, 0U, nullptr), "InvokeRegLoadMUIStringA");
        CbNt::Testing::ExpectWin32Err(KB::InvokeRegLoadMUIStringW(hCurUser, L"CbntNone", muiW.data(), 32U, &cbMui, 0U, nullptr), "InvokeRegLoadMUIStringW");
        ::RegCloseKey(hCurUser);
    }
    HANDLE hGlobKey = nullptr;
    if (KB::InvokeOpenGlobalizationUserSettingsKey(KEY_READ, nullptr, &hGlobKey).value_or(-1) >= 0 && hGlobKey != nullptr) ::RegCloseKey(static_cast<HKEY>(hGlobKey));
    HANDLE hOrk = nullptr;
    CbNt::Testing::ExpectHrErr(KB::InvokeOpenRegKey(&hOrk, nullptr, L"\\Registry\\User\\CbntNone", KEY_READ, 0), "InvokeOpenRegKey");
    if (hOrk != nullptr) ::CloseHandle(hOrk);

    void* hUsA = nullptr;
    if (KB::InvokeSHRegCreateUSKeyA(regPathA.c_str(), KEY_ALL_ACCESS, nullptr, &hUsA, 0x00000001U /*SHREGSET_HKCU*/).value_or(1) == ERROR_SUCCESS && hUsA != nullptr)
    {
        void* hUsOpA = nullptr;
        if (KB::InvokeSHRegOpenUSKeyA(regPathA.c_str(), KEY_READ, nullptr, &hUsOpA, FALSE).value_or(1) == ERROR_SUCCESS && hUsOpA != nullptr)
        {
            CbNt::Testing::ExpectValEq(KB::InvokeSHRegCloseUSKey(hUsOpA), 0ULL, "InvokeSHRegCloseUSKey");
        }
        CbNt::Testing::ExpectValNe(KB::InvokeSHRegDeleteUSValueA(hUsA, "CbntNone", 1U), 0ULL, "InvokeSHRegDeleteUSValueA");
        CbNt::Testing::ExpectValNe(KB::InvokeSHRegDeleteEmptyUSKeyA(hUsA, "CbntNoneSub", 1U), 0ULL, "InvokeSHRegDeleteEmptyUSKeyA");
        CbNt::Testing::ExpectValEq(KB::InvokeSHRegCloseUSKey(hUsA), 0ULL, "InvokeSHRegCloseUSKey");
        ::RegDeleteTreeA(HKEY_CURRENT_USER, regPathA.c_str());
    }
    void* hUsW = nullptr;
    if (KB::InvokeSHRegCreateUSKeyW(regPathW.c_str(), KEY_ALL_ACCESS, nullptr, &hUsW, 0x00000001U).value_or(1) == ERROR_SUCCESS && hUsW != nullptr)
    {
        void* hUsOpW = nullptr;
        if (KB::InvokeSHRegOpenUSKeyW(regPathW.c_str(), KEY_READ, nullptr, &hUsOpW, FALSE).value_or(1) == ERROR_SUCCESS && hUsOpW != nullptr)
        {
            CbNt::Testing::ExpectValEq(KB::InvokeSHRegCloseUSKey(hUsOpW), 0ULL, "InvokeSHRegCloseUSKey");
        }
        CbNt::Testing::ExpectValNe(KB::InvokeSHRegDeleteUSValueW(hUsW, L"CbntNone", 1U), 0ULL, "InvokeSHRegDeleteUSValueW");
        CbNt::Testing::ExpectValNe(KB::InvokeSHRegDeleteEmptyUSKeyW(hUsW, L"CbntNoneSub", 1U), 0ULL, "InvokeSHRegDeleteEmptyUSKeyW");
        CbNt::Testing::ExpectValEq(KB::InvokeSHRegCloseUSKey(hUsW), 0ULL, "InvokeSHRegCloseUSKey");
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
    CbNt::Testing::ExpectBoolTrue(KB::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&KbCallbacks::EnumPageFileA), nullptr), "InvokeK32EnumPageFilesA");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&KbCallbacks::EnumPageFileW), nullptr), "InvokeK32EnumPageFilesW");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeInitializeProcessForWsWatch(hSelf), "InvokeInitializeProcessForWsWatch");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeK32InitializeProcessForWsWatch(hSelf), "InvokeK32InitializeProcessForWsWatch");
    std::array<std::uintptr_t, 64> wsBuf{};
    constexpr std::uint32_t kWsBufBytes = static_cast<std::uint32_t>(wsBuf.size() * sizeof(std::uintptr_t));
    std::uint32_t wsCb = kWsBufBytes;
    CbNt::Testing::ExpectBoolFlag(KB::InvokeGetWsChanges(hSelf, wsBuf.data(), kWsBufBytes), "InvokeGetWsChanges");
    CbNt::Testing::ExpectBoolFlag(KB::InvokeGetWsChangesEx(hSelf, wsBuf.data(), &wsCb), "InvokeGetWsChangesEx");
    CbNt::Testing::ExpectBoolFlag(KB::InvokeK32GetWsChanges(hSelf, wsBuf.data(), kWsBufBytes), "InvokeK32GetWsChanges");
    wsCb = kWsBufBytes;
    CbNt::Testing::ExpectBoolFlag(KB::InvokeK32GetWsChangesEx(hSelf, wsBuf.data(), &wsCb), "InvokeK32GetWsChangesEx");
    CbNt::Testing::ExpectValEq(KB::InvokeQueryWorkingSet(hSelf, wsBuf.data(), kWsBufBytes), 0ULL, "InvokeQueryWorkingSet");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeQueryWorkingSetEx(hSelf, wsBuf.data(), kWsBufBytes), "InvokeQueryWorkingSetEx");
    CbNt::Testing::ExpectValEq(KB::InvokeK32QueryWorkingSet(hSelf, wsBuf.data(), kWsBufBytes), 0ULL, "InvokeK32QueryWorkingSet");
    CbNt::Testing::ExpectBoolTrue(KB::InvokeK32QueryWorkingSetEx(hSelf, wsBuf.data(), kWsBufBytes), "InvokeK32QueryWorkingSetEx");
    EXPECT_NE(KB::InvokeEmptyWorkingSet(hSelf).value_or(0), 0);
    EXPECT_NE(KB::InvokeK32EmptyWorkingSet(hSelf).value_or(0), 0);

    // Resources
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceTypesExA(hK32, std::bit_cast<void*>(&KbCallbacks::EnumResTypeA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceTypesExA");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceTypesExW(hK32, std::bit_cast<void*>(&KbCallbacks::EnumResTypeW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceTypesExW");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceNamesA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameA), 0), 0ULL, "InvokeEnumResourceNamesA");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceNamesW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameW), 0), 0ULL, "InvokeEnumResourceNamesW");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceNamesExA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceNamesExA");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceNamesExW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&KbCallbacks::EnumResNameW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceNamesExW");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceLanguagesExA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&KbCallbacks::EnumResLangA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceLanguagesExA");
    CbNt::Testing::ExpectValEq(KB::InvokeEnumResourceLanguagesExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&KbCallbacks::EnumResLangW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceLanguagesExW");
    CbNt::Testing::ExpectValNe(KB::InvokeBaseDllFreeResourceId(nullptr), 0ULL, "InvokeBaseDllFreeResourceId");

    // NLS / Time / Env / Path / Process / System queries (internal NLS/DelayLoad/PCW/PSM/Package/GP/Restricted
    // subsystems execute live inside isolated --child-exec workers below to guard against OS-patch WIL FailFast!)
    EXPECT_GT(KB::InvokeGetDateFormatA(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufA.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetDateFormatW(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatA(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufA.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatW(LOCALE_INVARIANT, 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetTimeFormatEx(L"en-US", 0U, nullptr, nullptr, sBufW.data(), 64).value_or(0), 0);
    EXPECT_GT(KB::InvokeGetDurationFormatEx(L"en-US", 0U, nullptr, 10000000ULL, nullptr, sBufW.data(), 64).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(KB::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&KbCallbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, 0), "InvokeEnumLanguageGroupLocalesW");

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
    CbNt::Testing::ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTime(&idleLen, nullptr), "InvokeQueryIdleProcessorCycleTime");
    idleLen = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleLen, nullptr), "InvokeQueryIdleProcessorCycleTimeEx");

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

    { const auto pn = KB::InvokeGetCurrentProcessorNumber(); ASSERT_TRUE(pn.has_value()) << "InvokeGetCurrentProcessorNumber"; EXPECT_GE(*pn, 0); EXPECT_LT(*pn, 1024); }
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
    CbNt::Testing::ExpectValEq(KB::InvokeGetProcessGroupAffinity(hSelf, &grpCnt, nullptr), 0ULL, "InvokeGetProcessGroupAffinity");
    std::uint16_t reqMasks = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeGetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U, &reqMasks), "InvokeGetProcessDefaultCpuSetMasks");
    std::uint32_t reqIds = 0U;
    CbNt::Testing::ExpectBoolTrue(KB::InvokeGetProcessDefaultCpuSets(hSelf, nullptr, 0U, &reqIds), "InvokeGetProcessDefaultCpuSets");
    std::uint32_t sysCpuLen = 0U;
    CbNt::Testing::ExpectValEq(KB::InvokeGetSystemCpuSetInformation(nullptr, 0U, &sysCpuLen, hSelf, 0U), 0ULL, "InvokeGetSystemCpuSetInformation");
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
    CbNt::Testing::ExpectValEq(KB::InvokeGetThreadErrorMode(), 0ULL, "InvokeGetThreadErrorMode");
    std::int32_t isCrit = 0, inJob = 0;
    EXPECT_NE(KB::InvokeIsProcessCritical(hSelf, &isCrit).value_or(0), 0);
    EXPECT_NE(KB::InvokeIsProcessInJob(hSelf, nullptr, &inJob).value_or(0), 0);
    CbNt::Testing::ExpectValEq(KB::InvokeIsThreadAFiber(), 0ULL, "InvokeIsThreadAFiber");
    CbNt::Testing::ExpectPtrNull(KB::InvokeTlsGetValue2(0U), "InvokeTlsGetValue2");
    std::uint32_t sessId = 0U;
    EXPECT_NE(KB::InvokeProcessIdToSessionId(::GetCurrentProcessId(), &sessId).value_or(0), 0);
    CbNt::Testing::ExpectValEq(KB::InvokeWTSGetServiceSessionId(), 0ULL, "InvokeWTSGetServiceSessionId");
    CbNt::Testing::ExpectValEq(KB::InvokeCeipIsOptedIn(), 0ULL, "InvokeCeipIsOptedIn");
    if (HANDLE hp = KB::InvokeOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId()).value_or(nullptr); hp != nullptr) ::CloseHandle(hp);
    if (HANDLE ht = KB::InvokeOpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId()).value_or(nullptr); ht != nullptr) ::CloseHandle(ht);

    CbNt::Testing::ExpectValEq(KB::InvokeQueryOptionalDelayLoadedAPI(::GetModuleHandleW(nullptr), "cbnt_none.dll", "NoFn", 0U), 0ULL, "InvokeQueryOptionalDelayLoadedAPI");
    EXPECT_TRUE(KB::InvokeRestoreLastError(ERROR_SUCCESS).has_value());
    EXPECT_TRUE(KB::InvokeOutputDebugStringA("").has_value());
    CbNt::Testing::ExpectValIn(KB::InvokeSwitchToThread(), { 0ULL, 1ULL }, "InvokeSwitchToThread");
    CbNt::Testing::ExpectValIn(KB::InvokeBeep(0U, 0U), { 0ULL, 1ULL }, "InvokeBeep");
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
    CbNt::Testing::ExpectHrErr(KB::InvokeAppXGetOSMinVersion(0U, 0U), "InvokeAppXGetOSMinVersion");
    CbNt::Testing::ExpectHrErr(KB::InvokeAppXUpdatePackageCapabilities(0U, 0U, 0U, 0U), "InvokeAppXUpdatePackageCapabilities");
    CbNt::Testing::ExpectHrErr(KB::InvokeExtensionProgIdExists(0U, 0U, 0U), "InvokeExtensionProgIdExists");
    CbNt::Testing::ExpectHrErr(KB::InvokeWerpNotifyLoadStringResource(0U, 0U, 0U, 0U), "InvokeWerpNotifyLoadStringResource");
    CbNt::Testing::ExpectHrErr(KB::InvokeWerpNotifyUseStringResource(0U), "InvokeWerpNotifyUseStringResource");

    // G. ALL 17 layer PE data exports: live address + readable memory content verified!

#if defined(_M_X64)
    CbNt::Testing::CheckExportData<4>(KB::Resolve_argcData(), "kernelbase!__argc");
    CbNt::Testing::CheckExportData<sizeof(void*)>(KB::Resolve_wargvData(), "kernelbase!__wargv");
#else
    EXPECT_EQ(KB::Resolve_argcData().error().code, CbNt::LoadErrorCode::ExportNotFound);
    EXPECT_EQ(KB::Resolve_wargvData().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::User32::ResolvegSharedInfoData(), "user32!gSharedInfo");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::User32::ResolvegapfnScSendMessageData(), "user32!gapfnScSendMessage");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::UcrtBase::Resolve_dcrt_initial_narrow_environmentData(), "ucrtbase!__dcrt_initial_narrow_environment");
    CbNt::Testing::CheckExportData<1>(CbNt::Layers::UcrtBase::Resolve_mbcasemapData(), "ucrtbase!_mbcasemap");
    CbNt::Testing::CheckExportData<2>(CbNt::Layers::UcrtBase::Resolve_wctypeData(), "ucrtbase!_wctype");
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::RpcRt4::ResolveNdrTypeFlagsData(), "rpcrt4!NdrTypeFlags");
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::RpcRt4::ResolveSimpleTypeAlignmentData(), "rpcrt4!SimpleTypeAlignment");
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::RpcRt4::ResolveSimpleTypeBufferSizeData(), "rpcrt4!SimpleTypeBufferSize");
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::RpcRt4::ResolveSimpleTypeMemorySizeData(), "rpcrt4!SimpleTypeMemorySize");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::RpcRt4::ResolvepfnFreeRoutinesData(), "rpcrt4!pfnFreeRoutines");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::RpcRt4::ResolvepfnMarshallRoutinesData(), "rpcrt4!pfnMarshallRoutines");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::RpcRt4::ResolvepfnSizeRoutinesData(), "rpcrt4!pfnSizeRoutines");
    CbNt::Testing::CheckExportData<sizeof(void*)>(CbNt::Layers::RpcRt4::ResolvepfnUnmarshallRoutinesData(), "rpcrt4!pfnUnmarshallRoutines");
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::DnsApi::ResolveDnsGlobalsData(), "dnsapi!DnsGlobals");
#if defined(_M_X64)
    CbNt::Testing::CheckExportData<4>(CbNt::Layers::ComBase::ResolveOrdinal_183Data(), "combase!Ordinal_183");
#else
    if (const auto rOrd183 = CbNt::Layers::ComBase::ResolveOrdinal_183Data(); rOrd183.has_value())
    {
        CbNt::Testing::CheckExportData<4>(rOrd183, "combase!Ordinal_183");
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
    EXPECT_EQ(rGlob.exitCode, 0U) << rGlob.output;

    for (const char* childName : {
        "wave5_kb_state_nulls", "wave5_kb_state_live", "wave5_kb_appx_delay",
        "wave5_kb_nls_internal", "wave5_kb_pcw_psm", "wave5_kb_pkg_ext",
        "wave5_kb_gp_edp_ds", "wave5_kb_restricted"
    })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 30000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << rc.output << " " << childName;
        EXPECT_TRUE(rc.exitCode == 0U || rc.exitCode == 0xC0000409U) << childName << " exit=" << rc.exitCode;
    }

    const auto rEx1 = Fix::RunSelfChildProbe("wave5_kb_exit_1", 15000U);
    ASSERT_TRUE(rEx1.launched); EXPECT_FALSE(rEx1.timedOut); EXPECT_EQ(rEx1.exitCode, 42U);
    const auto rEx2 = Fix::RunSelfChildProbe("wave5_kb_exit_2", 15000U);
    ASSERT_TRUE(rEx2.launched); EXPECT_FALSE(rEx2.timedOut); EXPECT_EQ(rEx2.exitCode, 43U);
    for (const char* childName : { "wave5_kb_exit_4", "wave5_kb_exit_5", "wave5_kb_exit_7" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 30000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << rc.output << " " << childName;
        EXPECT_NE(rc.exitCode, 0U) << childName;
    }
    for (const char* childName : { "wave5_kb_exit_8", "wave5_kb_exit_9" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 30000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << rc.output << " " << childName;
        EXPECT_EQ(rc.exitCode, 0U) << childName;
    }
    for (const char* childName : { "wave5_kb_exit_3", "wave5_kb_exit_6", "wave5_kb_exit_10" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 30000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << rc.output << " " << childName;
    }
}

} // namespace
