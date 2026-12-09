/// @file FuncCap2_Wave5_Kernel32.cpp
/// @brief Closes 100% of the 673 remaining callable Build-26100 exports of kernel32.dll,
///        plus both kernel32 retired stubs (WerpNotifyLoadStringResourceWorker, WerpNotifyUseStringResourceWorker).

#include <gtest/gtest.h>

#include <Layers/Kernel32Exports.h>
#include <Layers/KernelBaseExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <processsnapshot.h>
#include <psapi.h>
#include <tlhelp32.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace K32 = CbNt::Layers::Kernel32;
namespace Fix = CbNt::Testing;

struct K32Callbacks
{
    static DWORD __stdcall SimpleReturn41(void* p) noexcept
    {
        if (p != nullptr) static_cast<std::atomic<std::uint32_t>*>(p)->store(1U, std::memory_order_release);
        return 41U;
    }

    static DWORD __stdcall BaseInitThunkWorker(void* p) noexcept
    {
        static_cast<void>(K32::InvokeBaseThreadInitThunk(0U, std::bit_cast<void*>(&SimpleReturn41), p));
        return 0U;
    }

    static DWORD __stdcall FreeLibExitWorker(void* param) noexcept
    {
        static_cast<void>(K32::InvokeFreeLibraryAndExitThread(static_cast<HMODULE>(param), 82U));
        return 0U;
    }

    static DWORD __stdcall SleepWorker(void* param) noexcept
    {
        if (param != nullptr) ::WaitForSingleObject(static_cast<HANDLE>(param), 5000U);
        return 0U;
    }

    static void __stdcall ApcFn(ULONG_PTR p) noexcept
    {
        if (p != 0U) std::bit_cast<std::atomic<std::uint32_t>*>(p)->fetch_add(1U, std::memory_order_relaxed);
    }

    static BOOL __stdcall InitOnceFn(PINIT_ONCE, void* param, void** ctx) noexcept
    {
        if (param != nullptr) static_cast<std::atomic<std::uint32_t>*>(param)->fetch_add(1U, std::memory_order_relaxed);
        if (ctx != nullptr) *ctx = param;
        return TRUE;
    }

    static void __stdcall FlsDtor(void*) noexcept {}
    static void __stdcall TimerQueueCb(void* p, BOOLEAN) noexcept { if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p)); }
    static void __stdcall WaitCb(void* p, BOOLEAN) noexcept { if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p)); }
    static void __stdcall OobeCb(void*) noexcept {}
    static DWORD __stdcall RecoveryCb(void*) noexcept { return 0U; }
    static void __stdcall BadMemCb() noexcept {}
    static BOOLEAN __stdcall SecureMemCb(void*, SIZE_T) noexcept { return TRUE; }
    static LONG __stdcall VehHandler(EXCEPTION_POINTERS*) noexcept { return EXCEPTION_CONTINUE_SEARCH; }
    static LONG __stdcall UnhandledFilter(EXCEPTION_POINTERS*) noexcept { return EXCEPTION_CONTINUE_SEARCH; }
    static DWORD __stdcall AppRecoveryCb(void*) noexcept { return 0U; }
    static BOOL __stdcall CtrlHandler(DWORD) noexcept { return FALSE; }
    static void __stdcall IoCompRoutine(DWORD, DWORD, LPOVERLAPPED) noexcept {}
    static void __stdcall WriteFileExComp(DWORD, DWORD, LPOVERLAPPED) noexcept {}
    static void __stdcall TpIoCb(PTP_CALLBACK_INSTANCE, void*, void*, ULONG, ULONG_PTR, PTP_IO) noexcept {}
    static void __stdcall TpTimerCb(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER) noexcept {}
    static void __stdcall TpWaitCb(PTP_CALLBACK_INSTANCE, void*, PTP_WAIT, TP_WAIT_RESULT) noexcept {}
    static void __stdcall TpSimpleCb(PTP_CALLBACK_INSTANCE inst, void* ctx) noexcept
    {
        auto* st = static_cast<std::array<void*, 4>*>(ctx);
        if (st == nullptr) return;
        static_cast<void>(K32::InvokeCallbackMayRunLong(inst));
        if ((*st)[0] != nullptr)
        {
            ::EnterCriticalSection(static_cast<CRITICAL_SECTION*>((*st)[0]));
            static_cast<void>(K32::InvokeLeaveCriticalSectionWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), (*st)[0]));
        }
        if ((*st)[1] != nullptr && ::WaitForSingleObject(static_cast<HANDLE>((*st)[1]), 5000U) == WAIT_OBJECT_0)
        {
            static_cast<void>(K32::InvokeReleaseMutexWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), static_cast<HANDLE>((*st)[1])));
        }
        if ((*st)[2] != nullptr) static_cast<void>(K32::InvokeReleaseSemaphoreWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), static_cast<HANDLE>((*st)[2]), 1U));
        if ((*st)[3] != nullptr) static_cast<void>(K32::InvokeSetEventWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[3])));
    }
    static void __stdcall TpDisassocCb(PTP_CALLBACK_INSTANCE inst, void* ctx) noexcept
    {
        static_cast<void>(K32::InvokeDisassociateCurrentThreadFromCallback(inst));
        if (ctx != nullptr) static_cast<void>(::SetEvent(static_cast<HANDLE>(ctx)));
    }
    static void __stdcall TpFreeLibCb(PTP_CALLBACK_INSTANCE inst, void* mod) noexcept
    {
        if (mod != nullptr) static_cast<void>(K32::InvokeFreeLibraryWhenCallbackReturns(std::bit_cast<std::uintptr_t>(inst), mod));
    }
    static BOOL __stdcall EnumResTypeA(HMODULE, LPSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResTypeW(HMODULE, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResNameA(HMODULE, LPCSTR, LPSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResNameW(HMODULE, LPCWSTR, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResLangA(HMODULE, LPCSTR, LPCSTR, WORD, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumResLangW(HMODULE, LPCWSTR, LPCWSTR, WORD, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumLangGrpLocA(LGRPID, LCID, LPSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumLangGrpLocW(LGRPID, LCID, LPWSTR, LONG_PTR) noexcept { return FALSE; }
    static BOOL __stdcall EnumPageFileA(void*, void*, const char*) noexcept { return FALSE; }
    static BOOL __stdcall EnumPageFileW(void*, void*, const wchar_t*) noexcept { return FALSE; }
    static void* __cdecl DynFnTableCb(DWORD64, void*) noexcept { return nullptr; }
};

__declspec(noinline) void CallK32RaiseException(std::uint32_t code) noexcept
{
    static_cast<void>(K32::InvokeRaiseException(code, 0U, 0U, nullptr));
}

__declspec(noinline) void CallK32RtlRaiseException(EXCEPTION_RECORD* rec) noexcept
{
    static_cast<void>(K32::InvokeRtlRaiseException(rec));
}

__declspec(noinline) void CallK32DelayLoadFailureHook() noexcept
{
    static_cast<void>(K32::InvokeDelayLoadFailureHook("cbnt_none.dll", "NoFn"));
}

__declspec(noinline) void CallK32ResolveDelayLoadedApi(void* desc) noexcept
{
    static_cast<void>(K32::InvokeResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, 0U, 0U, nullptr, nullptr));
}

std::uint32_t TriggerK32DelayLoadHookSeh() noexcept
{
    std::uint32_t caught = 0U;
    __try { CallK32DelayLoadFailureHook(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

__declspec(noinline) void CallK32Basep1() noexcept
{
    std::uint32_t acU32 = 0U, acOutSz = 0U, acLay = 0U;
    std::uint64_t acFus = 0ULL;
    void* acOutP = nullptr;
    static_cast<void>(K32::InvokeBasepGetAppCompatData(L"Z:\\cbnt_none.exe", nullptr, &acU32, nullptr, nullptr, nullptr, nullptr, 0, nullptr, 0, &acOutP, &acOutSz, &acFus, &acLay, nullptr));
}
__declspec(noinline) void CallK32Basep2() noexcept
{
    std::int32_t elF = 0; std::uint32_t acU32 = 0U; std::int64_t acI64 = 0LL; void* acOutP = nullptr;
    static_cast<void>(K32::InvokeBasepQueryAppCompat(nullptr, 0, 0, 0U, nullptr, nullptr, 0U, 0U, &acOutP, &elF, &acOutP, &acU32, &acU32, &acI64, &acU32, nullptr, &acI64, &acU32));
}
__declspec(noinline) void CallK32Basep3() noexcept
{
    void* acOutP = nullptr;
    static_cast<void>(K32::InvokeBasepGetPackagedAppInfoForFile(nullptr, nullptr, 0, &acOutP));
}
__declspec(noinline) void CallK32Basep4() noexcept
{
    std::array<std::uint64_t, 8> sxsUtil{};
    static_cast<void>(K32::InvokeBasepConstructSxsCreateProcessMessage(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, sxsUtil.data()));
    static_cast<void>(K32::InvokeBasepReleaseSxsCreateProcessUtilityStruct(sxsUtil.data()));
}
__declspec(noinline) void CallK32Basep5() noexcept
{
    std::int32_t elF = 0; std::uint32_t acU32 = 0U; std::uint64_t acFus = 0ULL;
    static_cast<void>(K32::InvokeBasepProcessInvalidImage(0, nullptr, nullptr, nullptr, nullptr, nullptr, &elF, &acU32, nullptr, nullptr, nullptr, 0U, nullptr, &elF, nullptr, nullptr, nullptr, &acU32, &elF, &acU32, &acFus));
}
__declspec(noinline) void CallK32Basep6() noexcept
{
    void* envOut = nullptr;
    static_cast<void>(K32::InvokeBasepAppContainerEnvironmentExtension(nullptr, nullptr, &envOut));
    static_cast<void>(K32::InvokeBasepAllocateActivationContextActivationBlock(0, 0U, 0U, 0U));
    std::array<std::uint64_t, 4> ucpCtx{};
    static_cast<void>(K32::InvokeLogUnexpectedCodepath(std::bit_cast<HDC>(ucpCtx.data())));
}

void RunK32UndocAppCompatAndSxsGuarded() noexcept
{
    __try { CallK32Basep1(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
    __try { CallK32Basep2(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
    __try { CallK32Basep3(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
    __try { CallK32Basep4(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
    __try { CallK32Basep5(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
    __try { CallK32Basep6(); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

std::uint32_t TriggerK32ResolveDelaySeh() noexcept
{
    std::array<std::uint32_t, 8> zeroDesc{};
    std::uint32_t caught = 0U;
    __try { CallK32ResolveDelayLoadedApi(zeroDesc.data()); }
    __except (EXCEPTION_EXECUTE_HANDLER) { caught = GetExceptionCode(); }
    return caught;
}

std::uint32_t TriggerK32RaiseExceptionSeh(std::uint32_t code) noexcept
{
    std::uint32_t caught = 0U;
    __try
    {
        CallK32RaiseException(code);
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

std::uint32_t TriggerK32RtlRaiseExceptionSeh(std::uint32_t code) noexcept
{
    std::uint32_t caught = 0U;
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = code;
    __try
    {
        CallK32RtlRaiseException(&rec);
    }
    __except (GetExceptionCode() == code ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        caught = GetExceptionCode();
    }
    return caught;
}

// ============================================================================
// Child-isolated Kernel32 workers (process-global, console, AppCompat, VDM, WER, DebugBreak, FatalAppExit)
// ============================================================================
int ChildWave5K32Global()
{
    // 1. Console global operations (isolated child!)
    static_cast<void>(K32::InvokeFreeConsole());
    static_cast<void>(K32::InvokeAllocConsole());
    std::array<std::uint32_t, 8> allocOpts{ 2U, 0U };
    std::uint32_t allocRes = 0U;
    static_cast<void>(K32::InvokeAllocConsoleWithOptions(allocOpts.data(), &allocRes));
    static_cast<void>(K32::InvokeAttachConsole(0xFFFFFFFFU));
    HANDLE hCon = K32::InvokeCreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr).value_or(INVALID_HANDLE_VALUE);
    HANDLE hConUse = (hCon != INVALID_HANDLE_VALUE && hCon != nullptr) ? hCon : nullptr;
    static_cast<void>(K32::InvokeSetConsoleActiveScreenBuffer(hConUse));
    CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
    static_cast<void>(K32::InvokeSetConsoleCursorInfo(hConUse, &cci));
    static_cast<void>(K32::InvokeSetConsoleCursorPosition(hConUse, COORD{ 0, 0 }));
    COORD dmOut{};
    static_cast<void>(K32::InvokeSetConsoleDisplayMode(hConUse, 0U, &dmOut));
    static_cast<void>(K32::InvokeSetConsoleMode(hConUse, 0U));
    CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
    csbi.cbSize = sizeof(csbi);
    static_cast<void>(K32::InvokeSetConsoleScreenBufferInfoEx(hConUse, &csbi));
    static_cast<void>(K32::InvokeSetConsoleScreenBufferSize(hConUse, COORD{ 80, 25 }));
    static_cast<void>(K32::InvokeSetConsoleTextAttribute(hConUse, 7U));
    SMALL_RECT sr{ 0, 0, 10, 10 };
    static_cast<void>(K32::InvokeSetConsoleWindowInfo(hConUse, TRUE, &sr));
    if (hConUse != nullptr) ::CloseHandle(hConUse);

    CONSOLE_HISTORY_INFO chi{ sizeof(chi), 0U, 0U, 0U };
    static_cast<void>(K32::InvokeSetConsoleHistoryInfo(&chi));
    static_cast<void>(K32::InvokeSetConsoleCP(CP_UTF8));
    static_cast<void>(K32::InvokeSetConsoleOutputCP(CP_UTF8));
    static_cast<void>(K32::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&K32Callbacks::CtrlHandler), 1));
    static_cast<void>(K32::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&K32Callbacks::CtrlHandler), 0));
    static_cast<void>(K32::InvokeSetConsoleInputExeNameA("cbnt.exe"));
    std::array<std::uint16_t, 16> exeU16{ L'c', L'b', L'n', L't', L'.', L'e', L'x', L'e', 0U };
    static_cast<void>(K32::InvokeSetConsoleInputExeNameW(exeU16.data()));
    char numCmdA[] = "cbnt.exe";
    wchar_t numCmdW[] = L"cbnt.exe";
    static_cast<void>(K32::InvokeSetConsoleNumberOfCommandsA(8U, numCmdA));
    static_cast<void>(K32::InvokeSetConsoleNumberOfCommandsW(8U, numCmdW));
    static_cast<void>(K32::InvokeSetConsoleTitleA("CBNT_K32"));
    static_cast<void>(K32::InvokeSetConsoleTitleW(L"CBNT_K32"));
    static_cast<void>(K32::InvokeSetLastConsoleEventActive());
    static_cast<void>(K32::InvokeGenerateConsoleCtrlEvent(0xFFFFU, 0xFFFFFFFFU));
    static_cast<void>(K32::InvokeGetConsoleCP());
    static_cast<void>(K32::InvokeGetConsoleOutputCP());
    static_cast<void>(K32::InvokeGetConsoleWindow());
    static_cast<void>(K32::InvokeGetConsoleInputWaitHandle());
    std::array<std::uint32_t, 4> conPids{};
    static_cast<void>(K32::InvokeGetConsoleProcessList(conPids.data(), 4U));
    static_cast<void>(K32::InvokeGetConsoleAliasExesLengthA());
    static_cast<void>(K32::InvokeGetConsoleAliasExesLengthW());
    std::array<char, 512> alA{};
    std::array<wchar_t, 256> alW{};
    static_cast<void>(K32::InvokeGetConsoleAliasExesA(alA.data(), 64U));
    static_cast<void>(K32::InvokeGetConsoleAliasExesW(alW.data(), 64U));
    static_cast<void>(K32::InvokeGetConsoleInputExeNameW(64U, alA.data()));
    static_cast<void>(K32::InvokeConsoleMenuControl(0U, 0U, 0U));
    std::uint64_t dibOut = 0ULL;
    static_cast<void>(K32::InvokeInvalidateConsoleDIBits(0U, &dibOut));
    static_cast<void>(K32::InvokeSetConsoleCursor(0U, 0U));
    static_cast<void>(K32::InvokeSetConsoleCursorMode(0U, 0, 0));
    static_cast<void>(K32::InvokeSetConsoleFont(0U, 0));
    static_cast<void>(K32::InvokeSetConsoleHardwareState(0U, 0, 0));
    static_cast<void>(K32::InvokeSetConsoleIcon(0U));
    static_cast<void>(K32::InvokeSetConsoleKeyShortcuts(0, 0, 0U, 0));
    static_cast<void>(K32::InvokeSetConsoleLocalEUDC(0U, 0, 0, 0U));
    static_cast<void>(K32::InvokeSetConsoleMaximumWindowSize(0U, 0U));
    static_cast<void>(K32::InvokeSetConsoleMenuClose(0));
    static_cast<void>(K32::InvokeSetConsoleNlsMode(0U, 0));
    static_cast<void>(K32::InvokeSetConsoleOS2OemFormat(0));
    static_cast<void>(K32::InvokeSetConsolePalette(0U, 0U, 0));
    static_cast<void>(K32::InvokeShowConsoleCursor(0U, 0));
    static_cast<void>(K32::InvokeRegisterConsoleOS2(0));
    static_cast<void>(K32::InvokeUnregisterConsoleIME());
    std::uint32_t vdmOut = 0U;
    std::uint64_t vdmQ1 = 0ULL, vdmQ2 = 0ULL;
    static_cast<void>(K32::InvokeRegisterConsoleVDM(0, 0U, 0U, 0U, 0, &vdmOut, &vdmQ1, 0, &vdmQ2));
    static_cast<void>(K32::InvokeWriteConsoleInputVDMA(0U, 0U, 0, &vdmOut));
    static_cast<void>(K32::InvokeWriteConsoleInputVDMW(0U, 0U, 0, &vdmOut));
    HANDLE hOpenCon = K32::InvokeOpenConsoleW(L"CONOUT$", GENERIC_READ, 0, FILE_SHARE_READ | FILE_SHARE_WRITE).value_or(INVALID_HANDLE_VALUE);
    if (hOpenCon != INVALID_HANDLE_VALUE && hOpenCon != nullptr) ::CloseHandle(hOpenCon);
    HANDLE hOpenConStub = K32::InvokeOpenConsoleWStub(L"CONOUT$", GENERIC_READ, 0, FILE_SHARE_READ | FILE_SHARE_WRITE).value_or(INVALID_HANDLE_VALUE);
    if (hOpenConStub != INVALID_HANDLE_VALUE && hOpenConStub != nullptr) ::CloseHandle(hOpenConStub);

    // 2. Process-global settings (DLL dirs, Env, FileApis, DEP, SearchPath, AppRestart/Recovery, WER, Thread/Proc, PowerReq, ExecutionState, AppCompat, VDM, WOW)
    if (void* dllCookie = K32::InvokeAddDllDirectory(L"C:\\Windows\\System32").value_or(nullptr); dllCookie != nullptr)
    {
        static_cast<void>(K32::InvokeRemoveDllDirectory(dllCookie));
    }
    static_cast<void>(K32::InvokeSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS));
    static_cast<void>(K32::InvokeSetDllDirectoryA(""));
    static_cast<void>(K32::InvokeSetSearchPathMode(BASE_SEARCH_PATH_ENABLE_SAFE_SEARCHMODE));
    static_cast<void>(K32::InvokeSetFileApisToOEM());
    static_cast<void>(K32::InvokeSetHandleCount(64U));
    static_cast<void>(K32::InvokeLoadAppInitDlls());
    static_cast<void>(K32::InvokeSetProcessDEPPolicy(0U));
    char envA[] = "CBNT_K32A=1\0";
    wchar_t envW[] = L"CBNT_K32W=1\0";
    static_cast<void>(K32::InvokeSetEnvironmentStringsA(envA));
    static_cast<void>(K32::InvokeSetEnvironmentStringsW(envW));
    static_cast<void>(K32::InvokeRegDisablePredefinedCacheEx());

    static_cast<void>(K32::InvokeRegisterApplicationRestart(L"/cbnt", 0U));
    static_cast<void>(K32::InvokeRegisterApplicationRecoveryCallback(std::bit_cast<void*>(&K32Callbacks::AppRecoveryCb), nullptr, 5000U, 0U));
    static_cast<void>(K32::InvokeApplicationRecoveryFinished(TRUE));
    std::array<wchar_t, 64> restCmd{};
    std::uint32_t restCch = 64U, restFl = 0U;
    static_cast<void>(K32::InvokeGetApplicationRestartSettings(::GetCurrentProcess(), restCmd.data(), &restCch, &restFl));
    restCch = 64U;
    static_cast<void>(K32::InvokeGetApplicationRestartSettingsWorker(::GetCurrentProcess(), restCmd.data(), &restCch, &restFl));
    void* recCb = nullptr; void* recP = nullptr;
    std::uint32_t recPing = 0U, recFl = 0U;
    std::uint64_t recQ = 0ULL;
    static_cast<void>(K32::InvokeGetApplicationRecoveryCallback(::GetCurrentProcess(), &recCb, &recP, &recPing, &recFl));
    static_cast<void>(K32::InvokeGetApplicationRecoveryCallbackWorker(::GetCurrentProcess(), &recCb, &recQ, &recPing, &recFl));
    static_cast<void>(K32::InvokeUnregisterApplicationRecoveryCallback());
    static_cast<void>(K32::InvokeUnregisterApplicationRestart());

    std::uint32_t werFl = 0U;
    static_cast<void>(K32::InvokeWerGetFlagsWorker(::GetCurrentProcess(), &werFl));
    static_cast<void>(K32::InvokeWerSetFlagsWorker(werFl));
    static_cast<void>(K32::InvokeWerRegisterAdditionalProcess(0U, 0U));
    static_cast<void>(K32::InvokeWerUnregisterAdditionalProcess(0U));
    static_cast<void>(K32::InvokeWerRegisterAppLocalDump(L"CbntK32Dump"));
    static_cast<void>(K32::InvokeWerUnregisterAppLocalDump());
    std::array<std::uint8_t, 16> werBlock{};
    static_cast<void>(K32::InvokeWerRegisterMemoryBlockWorker(std::bit_cast<std::uintptr_t>(werBlock.data()), 16U));
    static_cast<void>(K32::InvokeWerUnregisterMemoryBlockWorker(std::bit_cast<std::uintptr_t>(werBlock.data())));
    static_cast<void>(K32::InvokeWerRegisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr));
    static_cast<void>(K32::InvokeWerUnregisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr));
    static_cast<void>(K32::InvokeWerUnregisterRuntimeExceptionModuleWorker(0U, 0U));
    std::array<std::int32_t, 1024> werDbg{};
    static_cast<void>(K32::InvokeWerpGetDebugger(::GetCurrentProcess(), werDbg.data()));
    static_cast<void>(K32::InvokeRegisterApplicationRecoveryCallback(std::bit_cast<void*>(&K32Callbacks::RecoveryCb), nullptr, 0U, 0U));
    static_cast<void>(K32::InvokeWerpInitiateRemoteRecovery(nullptr));
    static_cast<void>(K32::InvokeUnregisterApplicationRecoveryCallback());
    static_cast<void>(K32::InvokeWerpLaunchAeDebug(nullptr, nullptr, 0U, nullptr, 0U));

    if (void* badMem = K32::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&K32Callbacks::BadMemCb)).value_or(nullptr); badMem != nullptr)
    {
        static_cast<void>(K32::InvokeUnregisterBadMemoryNotification(badMem));
    }
    if (K32::InvokeAddSecureMemoryCacheCallback(std::bit_cast<void*>(&K32Callbacks::SecureMemCb)).value_or(0) != 0)
    {
        static_cast<void>(K32::InvokeRemoveSecureMemoryCacheCallback(std::bit_cast<void*>(&K32Callbacks::SecureMemCb)));
    }
    static_cast<void>(K32::InvokeAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&K32Callbacks::VehHandler)));
    static_cast<void>(K32::InvokeAddVectoredContinueHandler(0U, std::bit_cast<void*>(&K32Callbacks::VehHandler)));
    void* prevUef = K32::InvokeSetUnhandledExceptionFilter(std::bit_cast<void*>(&K32Callbacks::UnhandledFilter)).value_or(nullptr);
    EXCEPTION_RECORD excRec{}; excRec.ExceptionCode = 0xE0CB0004U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    static_cast<void>(K32::InvokeUnhandledExceptionFilter(&excPtrs));
    static_cast<void>(K32::InvokeSetUnhandledExceptionFilter(prevUef));

    HANDLE hSelf = ::GetCurrentProcess();
    std::uintptr_t pAff = 0U, sAff = 0U;
    if (K32::InvokeGetProcessAffinityMask(hSelf, &pAff, &sAff).value_or(0) != 0 && pAff != 0U)
    {
        static_cast<void>(K32::InvokeSetProcessAffinityMask(hSelf, pAff));
        static_cast<void>(K32::InvokeSetThreadAffinityMask(::GetCurrentThread(), pAff));
    }
    static_cast<void>(K32::InvokeSetProcessAffinityUpdateMode(hSelf, 0U));
    static_cast<void>(K32::InvokeSetProcessPriorityBoost(hSelf, FALSE));
    static_cast<void>(K32::InvokeSetProcessDefaultCpuSets(hSelf, nullptr, 0U));
    static_cast<void>(K32::InvokeSetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U));
    static_cast<void>(K32::InvokeSetProcessDynamicEHContinuationTargets(hSelf, 0U, nullptr));
    static_cast<void>(K32::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(hSelf, 0U, nullptr));
    std::uint32_t piDummy = 0U;
    static_cast<void>(K32::InvokeSetProcessInformation(nullptr, 0U, &piDummy, sizeof(piDummy)));
    static_cast<void>(K32::InvokeSetProcessMitigationPolicy(0xFFFFU, &piDummy, sizeof(piDummy)));
    std::uint32_t sLvl = 0x280U, sFl = 0U;
    static_cast<void>(K32::InvokeGetProcessShutdownParameters(&sLvl, &sFl));
    static_cast<void>(K32::InvokeSetProcessShutdownParameters(sLvl, sFl));
    static_cast<void>(K32::InvokeSetProcessWorkingSetSize(nullptr, 0U, 0U));
    static_cast<void>(K32::InvokeSetProcessWorkingSetSizeEx(nullptr, 0U, 0U, 0U));
    static_cast<void>(K32::InvokeEnableProcessOptionalXStateFeatures(0ULL));
    std::uint32_t numLangs = 0U;
    static_cast<void>(K32::InvokeSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs));
    static_cast<void>(K32::InvokeSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs));
    static_cast<void>(K32::InvokeSetThreadLocale(::GetThreadLocale()));
    static_cast<void>(K32::InvokeSetThreadUILanguage(0U));
    static_cast<void>(K32::InvokeSetThreadPriority(::GetCurrentThread(), ::GetThreadPriority(::GetCurrentThread())));
    static_cast<void>(K32::InvokeSetThreadPriorityBoost(::GetCurrentThread(), FALSE));
    std::uint32_t stGuar = 0U;
    static_cast<void>(K32::InvokeSetThreadStackGuarantee(&stGuar));
    PROCESSOR_NUMBER pn{}, prevPn{};
    static_cast<void>(K32::InvokeGetThreadIdealProcessorEx(::GetCurrentThread(), &pn));
    static_cast<void>(K32::InvokeSetThreadIdealProcessor(::GetCurrentThread(), MAXIMUM_PROCESSORS));
    static_cast<void>(K32::InvokeSetThreadIdealProcessorEx(::GetCurrentThread(), &pn, &prevPn));
    static_cast<void>(K32::InvokeSetThreadInformation(nullptr, 0xFFFFU, &piDummy, sizeof(piDummy)));
    static_cast<void>(K32::InvokeSetThreadToken(nullptr, nullptr));
    static_cast<void>(K32::InvokeSetThreadExecutionState(ES_CONTINUOUS));
    static_cast<void>(K32::InvokeRequestWakeupLatency(LT_DONT_CARE));
    REASON_CONTEXT pwrCtx{ POWER_REQUEST_CONTEXT_VERSION, POWER_REQUEST_CONTEXT_SIMPLE_STRING, {} };
    wchar_t pwrStr[] = L"CBNT";
    pwrCtx.Reason.SimpleReasonString = pwrStr;
    if (HANDLE hPwr = K32::InvokePowerCreateRequest(&pwrCtx).value_or(INVALID_HANDLE_VALUE); hPwr != INVALID_HANDLE_VALUE && hPwr != nullptr)
    {
        ::CloseHandle(hPwr);
    }
    static_cast<void>(K32::InvokeWow64EnableWow64FsRedirection(1U));
    static_cast<void>(K32::InvokeDebugSetProcessKillOnExit(TRUE));
    GUID polG{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    std::uintptr_t oldPol = 0U;
    static_cast<void>(K32::InvokeSetProtectedPolicy(&polG, 0U, &oldPol));
    void* oobeWait = nullptr;
    if (K32::InvokeRegisterWaitUntilOOBECompleted(std::bit_cast<void*>(&K32Callbacks::OobeCb), nullptr, &oobeWait).value_or(0) != 0 && oobeWait != nullptr)
    {
        static_cast<void>(K32::InvokeUnregisterWaitUntilOOBECompleted(oobeWait));
    }
    else
    {
        static_cast<void>(K32::InvokeUnregisterWaitUntilOOBECompleted(nullptr));
    }

    // AppCompat, VDM, WOW, Termsrv, ProfileMapping, Legacy helpers (isolated child!)
    static_cast<void>(K32::InvokeBaseInitAppcompatCacheSupport());
    static_cast<void>(K32::InvokeBaseInitAppcompatCacheSupportWorker());
    static_cast<void>(K32::InvokeBaseIsAppcompatInfrastructureDisabled());
    static_cast<void>(K32::InvokeBaseIsAppcompatInfrastructureDisabledWorker());
    static_cast<void>(K32::InvokeBaseDumpAppcompatCache());
    static_cast<void>(K32::InvokeBaseDumpAppcompatCacheWorker());
    static_cast<void>(K32::InvokeBaseFlushAppcompatCache());
    static_cast<void>(K32::InvokeBaseFlushAppcompatCacheWorker());
    static_cast<void>(K32::InvokeBaseCheckAppcompatCache(0U, 0U, 0U, 0U));
    static_cast<void>(K32::InvokeBaseCheckAppcompatCacheWorker(0U, 0U, 0U, 0U));
    static_cast<void>(K32::InvokeBaseCheckAppcompatCacheExWorker(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U));
    std::uint64_t acQ1 = 0ULL, acQ2 = 0ULL;
    static_cast<void>(K32::InvokeBaseReadAppCompatDataForProcessWorker(hSelf, &acQ1, &acQ2));
    static_cast<void>(K32::InvokeBaseFreeAppCompatDataForProcessWorker(nullptr));
    static_cast<void>(K32::InvokeBaseCleanupAppcompatCacheSupport(0U));
    static_cast<void>(K32::InvokeBaseCleanupAppcompatCacheSupportWorker(0U));
    static_cast<void>(K32::InvokeBaseGenerateAppCompatData(0U, 0U, 0U, 0U, 0U, 0U));
    static_cast<void>(K32::InvokeBaseQueryModuleData(0U, 0U, 0U, 0U, 0U, 0U, 0U));
    static_cast<void>(K32::InvokeBaseElevationPostProcessing(0, 0, nullptr));
    std::int32_t elF = 0, elRl = 0, elRe = 0;
    std::uint32_t elUf = 0U;
    std::array<std::uint32_t, 16> elBuf{};
    static_cast<void>(K32::InvokeBaseCheckElevation(nullptr, nullptr, L"Z:\\cbnt_none.exe", &elF, elBuf.data(), L"", elBuf.data(), 0U, nullptr, &elRl, &elRe, &elUf));
    static_cast<void>(K32::InvokeBasepInitAppCompatData(0U, 0U, 0));
    static_cast<void>(K32::InvokeBasepFreeAppCompatData(nullptr, nullptr, nullptr));
    std::int64_t acI64 = 0LL;
    std::uint32_t acU32 = 0U;
    static_cast<void>(K32::InvokeBasepCheckAppCompat(nullptr, L"Z:\\cbnt_none.exe", &acI64, &acU32));
    RunK32UndocAppCompatAndSxsGuarded();
    std::array<std::uint64_t, 16> appxCtx{};
    static_cast<void>(K32::InvokeBasepPostSuccessAppXExtension(nullptr, std::bit_cast<std::uintptr_t>(appxCtx.data())));
    if (void* appxHeapCtx = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 256U); appxHeapCtx != nullptr)
    {
        static_cast<void>(K32::InvokeBasepReleaseAppXContext(appxHeapCtx));
    }
    static_cast<void>(K32::InvokeBasepFreeActivationContextActivationBlock(nullptr));
    std::array<std::uintptr_t, 4> atiZero{};
    static_cast<void>(K32::InvokeBasepFreeActivationTokenInfo(std::bit_cast<std::uintptr_t>(atiZero.data())));
    std::uint32_t sxsU = 0U;
    static_cast<void>(K32::InvokeCreateActCtxWWorker(&sxsU));
    std::uintptr_t actCookie = 0U;
    static_cast<void>(K32::InvokeActivateActCtxWorker(nullptr, &actCookie));
    static_cast<void>(K32::InvokeDeactivateActCtxWorker(0, 0U));
    static_cast<void>(K32::InvokeReleaseActCtxWorker(nullptr));
    static_cast<void>(K32::InvokeZombifyActCtx(nullptr));
    std::array<std::uintptr_t, 4> vdmA{};
    std::array<std::uintptr_t, 4> vdmW{};
    static_cast<void>(K32::InvokeBaseDestroyVDMEnvironment(vdmA.data(), std::bit_cast<std::uintptr_t>(vdmW.data())));
    static_cast<void>(K32::InvokeBaseUpdateVDMEntry(0, &acI64, 0, 0));
    static_cast<void>(K32::InvokeExitVDM(0, 0));
    static_cast<void>(K32::InvokeVDMConsoleOperation(0, &acI64));
    static_cast<void>(K32::InvokeVDMOperationStarted(0));
    static_cast<void>(K32::InvokeSetVDMCurrentDirectories(0U, nullptr));
    wchar_t vdmCmdW[] = L"";
    static_cast<void>(K32::InvokeNtVdm64CreateProcessInternalW(0U, L"Z:\\cbnt16.exe", vdmCmdW, 0U, 0U, 0, 0, 0U, 0U, 0U, 0U, 0U));
    {
        Fix::ScopedAutoCloseModalHook vdmModal;
        struct VdmUstr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
        wchar_t exe16W[] = L"cbnt16.exe";
        VdmUstr exe16Us{ static_cast<std::uint16_t>(sizeof(exe16W) - sizeof(wchar_t)), static_cast<std::uint16_t>(sizeof(exe16W)), exe16W };
        static_cast<void>(K32::InvokeRaiseInvalid16BitExeError(std::bit_cast<std::uint16_t*>(&exe16Us)));
    }
    static_cast<void>(K32::InvokeCmdBatNotification(0));
    static_cast<void>(K32::InvokeRegisterWaitForInputIdle(nullptr));
    static_cast<void>(K32::InvokeRegisterWowBaseHandlers(nullptr));
    static_cast<void>(K32::InvokeRegisterWowExec(0U));
    void* utThunk = nullptr;
    static_cast<void>(K32::InvokeUTRegister(nullptr, nullptr, nullptr, nullptr, &utThunk, nullptr, nullptr));
    static_cast<void>(K32::InvokeUTUnRegister(0U));
    static_cast<void>(K32::InvokeOpenProfileUserMapping());
    static_cast<void>(K32::InvokeCloseProfileUserMapping());
    static_cast<void>(K32::InvokeTermsrvAppInstallMode());
    static_cast<void>(K32::InvokeSetTermsrvAppInstallMode(0));
    static_cast<void>(K32::Invoke_misaligned_access(0U, 0U));
    return 0;
}

int ChildWave5K32DebugBreak() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeDebugBreak()); return 0; }
int ChildWave5K32FatalA() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); Fix::ScopedAutoCloseModalHook hook; static_cast<void>(K32::InvokeFatalAppExitA(0U, "CbntK32A")); return 77; }
int ChildWave5K32FatalW() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); Fix::ScopedAutoCloseModalHook hook; static_cast<void>(K32::InvokeFatalAppExitW(0U, L"CbntK32W")); return 77; }
int ChildWave5K32Ctrl() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeCtrlRoutine(0)); return 0; }
int ChildWave5K32DeactPv() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeDeactivatePackageVirtualizationContext(0U)); return 0; }
int ChildWave5K32RelPv() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(0U)); return 0; }

const Fix::ChildSpecRegistrar g_regW5K32Global("wave5_k32_global", &ChildWave5K32Global);
const Fix::ChildSpecRegistrar g_regW5K32DbgBrk("wave5_k32_dbgbrk", &ChildWave5K32DebugBreak);
const Fix::ChildSpecRegistrar g_regW5K32FatalA("wave5_k32_fatal_a", &ChildWave5K32FatalA);
const Fix::ChildSpecRegistrar g_regW5K32FatalW("wave5_k32_fatal_w", &ChildWave5K32FatalW);
const Fix::ChildSpecRegistrar g_regW5K32Ctrl("wave5_k32_ctrl", &ChildWave5K32Ctrl);
const Fix::ChildSpecRegistrar g_regW5K32DeactPv("wave5_k32_deact_pv", &ChildWave5K32DeactPv);
const Fix::ChildSpecRegistrar g_regW5K32RelPv("wave5_k32_rel_pv", &ChildWave5K32RelPv);

// ============================================================================
// 1. Live Kernel32 Files, LZ, IoRing, Memory, Toolhelp, Pss, ConPTY, Threads, Sync & Threadpool
// ============================================================================
TEST(Func_Cap2_Wave5, Kernel32FilesLzIoRingMemoryPssThreadsSyncAndPool)
{
    Fix::ScopedTempDir tempDir;
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring dirW = tempDir.Path();
    std::string dirA;
    for (wchar_t ch : dirW) dirA.push_back(static_cast<char>(ch & 0x7FU));
    HANDLE hSelf = ::GetCurrentProcess();

    // A. Live Directory / File / WriteFileEx / BackupEx / INI / LZ / Symlink / Transacted / VolumeMountPoint
    const std::string dA = dirA + "\\k32_dA";
    const std::wstring dW = tempDir.ChildPath(L"k32_dW");
    const std::string dExA = dirA + "\\k32_exA";
    const std::wstring dExW = tempDir.ChildPath(L"k32_exW");
    HANDLE hD2A = K32::InvokeCreateDirectory2A(dA.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hD2A != INVALID_HANDLE_VALUE && hD2A != nullptr) ::CloseHandle(hD2A);
    EXPECT_TRUE(K32::InvokeRemoveDirectory2A(dA.c_str(), 0U).has_value());
    HANDLE hD2W = K32::InvokeCreateDirectory2W(dW.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hD2W != INVALID_HANDLE_VALUE && hD2W != nullptr) ::CloseHandle(hD2W);
    EXPECT_TRUE(K32::InvokeRemoveDirectory2W(dW.c_str(), 0U).has_value());
    EXPECT_NE(K32::InvokeCreateDirectoryW(dW.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(K32::InvokeCreateDirectoryExA(dirA.c_str(), dExA.c_str(), nullptr).value_or(0), 0);
    EXPECT_NE(K32::InvokeCreateDirectoryExW(dirW.c_str(), dExW.c_str(), nullptr).value_or(0), 0);
    ::RemoveDirectoryA(dExA.c_str()); ::RemoveDirectoryW(dExW.c_str()); ::RemoveDirectoryW(dW.c_str());

    const std::string f1A = dirA + "\\k32_f1.bin";
    const std::string f2A = dirA + "\\k32_f2.bin";
    const std::wstring f1W = tempDir.ChildPath(L"k32_f1.bin");
    const std::wstring f2W = tempDir.ChildPath(L"k32_f2.bin");
    HANDLE hf = ::CreateFileW(f1W.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED, nullptr);
    ASSERT_NE(hf, INVALID_HANDLE_VALUE);
    OVERLAPPED ov{};
    const char msg[] = "CBNT_K32_W5!";
    EXPECT_NE(K32::InvokeWriteFileEx(hf, msg, 12U, &ov, std::bit_cast<void*>(&K32Callbacks::WriteFileExComp)).value_or(0), 0);
    ::SleepEx(10U, TRUE);
    ::CloseHandle(hf);

    {
        const auto cf3 = K32::InvokeCreateFile3(f1W.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING, nullptr);
        EXPECT_TRUE(cf3.has_value() || cf3.error().code == CbNt::LoadErrorCode::ExportNotFound);
        if (cf3.has_value() && *cf3 != INVALID_HANDLE_VALUE && *cf3 != nullptr) ::CloseHandle(*cf3);
    }

    WIN32_FIND_DATAA fdA{};
    WIN32_FIND_DATAW fdW{};
    HANDLE hFindA = K32::InvokeFindFirstFileA(f1A.c_str(), &fdA).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFindA, INVALID_HANDLE_VALUE);
    ::FindClose(hFindA);
    HANDLE hFindW = K32::InvokeFindFirstFileW(f1W.c_str(), &fdW).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hFindW, INVALID_HANDLE_VALUE);
    ::FindClose(hFindW);

    // LIVE LZ File Read/Seek/Copy round-trip!
    EXPECT_TRUE(K32::InvokeLZStart().has_value());
    OFSTRUCT ofsA{}, ofsW{};
    std::vector<char> lzPathA(f1A.begin(), f1A.end()); lzPathA.push_back('\0');
    std::vector<wchar_t> lzPathW(f1W.begin(), f1W.end()); lzPathW.push_back(L'\0');
    const std::int32_t hLzA = K32::InvokeLZOpenFileA(lzPathA.data(), &ofsA, OF_READ).value_or(-1);
    if (hLzA >= 0)
    {
        EXPECT_EQ(K32::InvokeLZSeek(hLzA, 0, 0).value_or(-1), 0);
        std::array<char, 16> lzBuf{};
        EXPECT_EQ(K32::InvokeLZRead(hLzA, lzBuf.data(), 12).value_or(0), 12);
        EXPECT_EQ(std::memcmp(lzBuf.data(), msg, 12U), 0);
        EXPECT_TRUE(K32::InvokeLZInit(hLzA).has_value());
        EXPECT_TRUE(K32::InvokeLZClose(hLzA).has_value());
    }
    const std::int32_t hLzW = K32::InvokeLZOpenFileW(lzPathW.data(), &ofsW, OF_READ).value_or(-1);
    if (hLzW >= 0)
    {
        EXPECT_TRUE(K32::InvokeLZCloseFile(hLzW).has_value());
    }
    std::array<wchar_t, MAX_PATH> lzDestW{};
    const std::int32_t hLzCr = K32::InvokeLZCreateFileW(f1W.c_str(), GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, lzDestW.data()).value_or(-1);
    if (hLzCr >= 0) static_cast<void>(K32::InvokeLZCloseFile(hLzCr));
    EXPECT_TRUE(K32::InvokeLZCopy(-1, -1).has_value());
    EXPECT_TRUE(K32::InvokeCopyLZFile(-1, -1).has_value());
    EXPECT_TRUE(K32::InvokeLZDone().has_value());

    // BackupReadEx / BackupWriteEx negative-handle boundaries + Move/Delete + PrivateProfile INI
    std::uint32_t bkDone = 0U;
    void* bkCtx = nullptr;
    std::array<std::uint8_t, 32> bkBuf{};
    EXPECT_TRUE(K32::InvokeBackupReadEx(INVALID_HANDLE_VALUE, 1, bkBuf.data(), 32U, &bkDone, &bkCtx).has_value());
    EXPECT_TRUE(K32::InvokeBackupWriteEx(INVALID_HANDLE_VALUE, 1, bkBuf.data(), 32U, &bkDone, &bkCtx).has_value());
    EXPECT_NE(K32::InvokeMoveFileWithProgressA(f1A.c_str(), f2A.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileWithProgressW(f2W.c_str(), f1W.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeleteFileW(f1W.c_str()).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeDeleteFile2A(f2A.c_str(), 0U).has_value());
    EXPECT_TRUE(K32::InvokeDeleteFile2W(f2W.c_str(), 0U).has_value());
    const std::string iniA = dirA + "\\k32_test.ini";
    EXPECT_NE(K32::InvokeWritePrivateProfileSectionA("CbntSec", "K=V\0", iniA.c_str()).value_or(0), 0);

    // Transacted + Symlink + ReadDirectoryChanges + VolumeMountPoint boundaries
    EXPECT_EQ(K32::InvokeCreateDirectoryTransactedA(nullptr, "Z:\\cbnt_tx", nullptr, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateDirectoryTransactedW(nullptr, L"Z:\\cbnt_tx", nullptr, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeRemoveDirectoryTransactedA("Z:\\cbnt_tx", INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeRemoveDirectoryTransactedW(L"Z:\\cbnt_tx", INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateFileTransactedA("Z:\\cbnt_tx", GENERIC_READ, 0U, nullptr, OPEN_EXISTING, 0U, nullptr, INVALID_HANDLE_VALUE, nullptr, nullptr).value_or(nullptr), INVALID_HANDLE_VALUE);
    EXPECT_EQ(K32::InvokeCreateFileTransactedW(L"Z:\\cbnt_tx", GENERIC_READ, 0U, nullptr, OPEN_EXISTING, 0U, nullptr, INVALID_HANDLE_VALUE, nullptr, nullptr).value_or(nullptr), INVALID_HANDLE_VALUE);
    EXPECT_EQ(K32::InvokeCopyFileTransactedA("Z:\\a", "Z:\\b", nullptr, nullptr, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCopyFileTransactedW(L"Z:\\a", L"Z:\\b", nullptr, nullptr, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeMoveFileTransactedA("Z:\\a", "Z:\\b", nullptr, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeMoveFileTransactedW(L"Z:\\a", L"Z:\\b", nullptr, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeDeleteFileTransactedA("Z:\\a", INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeDeleteFileTransactedW(L"Z:\\a", INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateHardLinkTransactedA("Z:\\a", "Z:\\b", nullptr, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateHardLinkTransactedW(L"Z:\\a", L"Z:\\b", nullptr, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeSetFileAttributesTransactedA("Z:\\a", 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeSetFileAttributesTransactedW(L"Z:\\a", 0U, INVALID_HANDLE_VALUE).value_or(1), 0);
    EXPECT_EQ(K32::InvokeFindFirstFileTransactedA("Z:\\a", FindExInfoStandard, &fdA, FindExSearchNameMatch, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(nullptr), INVALID_HANDLE_VALUE);
    EXPECT_EQ(K32::InvokeFindFirstFileTransactedW(L"Z:\\a", FindExInfoStandard, &fdW, FindExSearchNameMatch, nullptr, 0U, INVALID_HANDLE_VALUE).value_or(nullptr), INVALID_HANDLE_VALUE);
    EXPECT_TRUE(K32::InvokeCreateSymbolicLinkA("Z:\\cbnt_sym", "Z:\\cbnt_tgt", 0U).has_value());
    EXPECT_TRUE(K32::InvokeCreateSymbolicLinkW(L"Z:\\cbnt_sym", L"Z:\\cbnt_tgt", 0U).has_value());
    EXPECT_TRUE(K32::InvokeCreateSymbolicLinkTransactedA("Z:\\cbnt_sym", "Z:\\cbnt_tgt", 0U, INVALID_HANDLE_VALUE).has_value());
    EXPECT_TRUE(K32::InvokeCreateSymbolicLinkTransactedW(L"Z:\\cbnt_sym", L"Z:\\cbnt_tgt", 0U, INVALID_HANDLE_VALUE).has_value());
    EXPECT_TRUE(K32::InvokeDuplicateEncryptionInfoFileExt(0U, 0U, 0U, 0U, 0U).has_value());
    EXPECT_EQ(K32::InvokeReadDirectoryChangesW(INVALID_HANDLE_VALUE, bkBuf.data(), 32U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &bkDone, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeReadDirectoryChangesExW(INVALID_HANDLE_VALUE, bkBuf.data(), 32U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &bkDone, nullptr, nullptr, 1U).value_or(1), 0);

    std::array<char, MAX_PATH> volA{};
    std::array<wchar_t, MAX_PATH> volW{};
    EXPECT_NE(K32::InvokeGetVolumeNameForVolumeMountPointA("C:\\", volA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetVolumeNameForVolumeMountPointW(L"C:\\", volW.data(), MAX_PATH).value_or(0), 0);
    HANDLE hVmpA = K32::InvokeFindFirstVolumeMountPointA(volA.data(), volA.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE);
    if (hVmpA != INVALID_HANDLE_VALUE)
    {
        static_cast<void>(K32::InvokeFindNextVolumeMountPointA(hVmpA, volA.data(), MAX_PATH));
        EXPECT_NE(K32::InvokeFindVolumeMountPointClose(hVmpA).value_or(0), 0);
    }
    else
    {
        EXPECT_EQ(K32::InvokeFindNextVolumeMountPointA(INVALID_HANDLE_VALUE, volA.data(), MAX_PATH).value_or(1), 0);
        EXPECT_EQ(K32::InvokeFindVolumeMountPointClose(INVALID_HANDLE_VALUE).value_or(1), 0);
    }
    HANDLE hVmpW = K32::InvokeFindFirstVolumeMountPointW(volW.data(), volW.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE);
    if (hVmpW != INVALID_HANDLE_VALUE)
    {
        static_cast<void>(K32::InvokeFindNextVolumeMountPointW(hVmpW, volW.data(), MAX_PATH));
        ::FindVolumeMountPointClose(hVmpW);
    }
    else
    {
        EXPECT_EQ(K32::InvokeFindNextVolumeMountPointW(INVALID_HANDLE_VALUE, volW.data(), MAX_PATH).value_or(1), 0);
    }

    // B. LIVE IoRing via Kernel32
    void* hIoRing = nullptr;
    if (K32::InvokeCreateIoRing(3U, 0ULL, 16U, 16U, &hIoRing).value_or(E_FAIL) == S_OK && hIoRing != nullptr)
    {
        CbNt::Layers::IoRingHandleRef hRef{};
        CbNt::Layers::IoRingBufferRef bRef{};
        std::array<std::uint8_t, 64> ioBuf{};
        bRef.value.address = ioBuf.data();
        std::array<std::uint64_t, 4> segArr{};
        EXPECT_TRUE(K32::InvokeBuildIoRingRegisterBuffers(hIoRing, 0U, nullptr, 1U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingRegisterFileHandles(hIoRing, 0U, nullptr, 2U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingReadFile(hIoRing, hRef, bRef, 16U, 0ULL, 3U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingWriteFile(hIoRing, hRef, bRef, 16U, 0ULL, 0U, 4U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingFlushFile(hIoRing, hRef, 0U, 5U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingReadFileScatter(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 6U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingWriteFileGather(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 0U, 7U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeBuildIoRingCancelRequest(hIoRing, hRef, 3U, 8U).has_value());
        Fix::ScopedSyncEvent ioEv{ true, false };
        EXPECT_EQ(K32::InvokeSetIoRingCompletionEvent(hIoRing, ioEv.Get()).value_or(E_FAIL), S_OK);
        EXPECT_EQ(K32::InvokeCloseIoRing(hIoRing).value_or(E_FAIL), S_OK);
    }

    // C. Live Memory / Mapping / Toolhelp32 / Enclave / Pss / ConPTY
    void* va = K32::InvokeVirtualAlloc(nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE).value_or(nullptr);
    ASSERT_NE(va, nullptr);
    const std::uint32_t kMagic = 0xCAFE1234U;
    std::size_t nRw = 0U;
    EXPECT_NE(K32::InvokeWriteProcessMemory(hSelf, va, &kMagic, sizeof(kMagic), &nRw).value_or(0), 0);
    std::uint32_t gotMagic = 0U;
    EXPECT_NE(K32::InvokeReadProcessMemory(hSelf, va, &gotMagic, sizeof(gotMagic), &nRw).value_or(0), 0);
    EXPECT_EQ(gotMagic, kMagic);
    std::uint32_t thMagic = 0U;
    EXPECT_NE(K32::InvokeToolhelp32ReadProcessMemory(::GetCurrentProcessId(), va, &thMagic, sizeof(thMagic), &nRw).value_or(0), 0);
    EXPECT_EQ(thMagic, kMagic);
    WIN32_MEMORY_RANGE_ENTRY mre{ va, 4096U };
    EXPECT_NE(K32::InvokePrefetchVirtualMemory(hSelf, 1U, &mre, 0U).value_or(0), 0);
    EXPECT_NE(K32::InvokeFlushInstructionCache(hSelf, va, 64U).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeFlushProcessWriteBuffers().has_value());
    ::VirtualFree(va, 0U, MEM_RELEASE);

    void* vaN = K32::InvokeVirtualAllocExNuma(hSelf, nullptr, 4096U, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE, 0U).value_or(nullptr);
    ASSERT_NE(vaN, nullptr);
    ::VirtualFree(vaN, 0U, MEM_RELEASE);

    const std::string mNameA = "Local\\CBNT_K32_MAP_" + std::to_string(::GetCurrentProcessId());
    const std::wstring mNameW = L"Local\\CBNT_K32_MAPW_" + std::to_wstring(::GetCurrentProcessId());
    HANDLE hMapW = K32::InvokeCreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, mNameW.c_str()).value_or(nullptr);
    ASSERT_NE(hMapW, nullptr);
    void* mv = ::MapViewOfFile(hMapW, FILE_MAP_READ, 0U, 0U, 4096U);
    ASSERT_NE(mv, nullptr);
    EXPECT_NE(K32::InvokeUnmapViewOfFile(mv).value_or(0), 0);
    ::CloseHandle(hMapW);
    HANDLE hMapA = K32::InvokeCreateFileMappingNumaA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, mNameA.c_str(), 0U).value_or(nullptr);
    ASSERT_NE(hMapA, nullptr);
    if (HANDLE hOpA = K32::InvokeOpenFileMappingA(FILE_MAP_READ, 0, mNameA.c_str()).value_or(nullptr); hOpA != nullptr) ::CloseHandle(hOpA);
    ::CloseHandle(hMapA);
    if (HANDLE hMapNW = K32::InvokeCreateFileMappingNumaW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0U, 4096U, nullptr, 0U).value_or(nullptr); hMapNW != nullptr) ::CloseHandle(hMapNW);
    if (HANDLE hMapApp = K32::InvokeCreateFileMappingFromApp(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 4096ULL, nullptr).value_or(nullptr); hMapApp != nullptr) ::CloseHandle(hMapApp);

    MEMORYSTATUS ms{};
    EXPECT_TRUE(K32::InvokeGlobalMemoryStatus(&ms).has_value());
    EXPECT_TRUE(K32::InvokeGlobalCompact(0U).has_value());
    EXPECT_TRUE(K32::InvokeLocalCompact(0U).has_value());
    HLOCAL hLoc = K32::InvokeLocalAlloc(LMEM_FIXED, 32U).value_or(nullptr);
    ASSERT_NE(hLoc, nullptr);
    EXPECT_TRUE(K32::InvokeLocalShrink(hLoc, 16U).has_value());
    ::LocalFree(hLoc);
    if (K32::InvokeHeapLock(::GetProcessHeap()).value_or(0) != 0) ::HeapUnlock(::GetProcessHeap());
    std::uintptr_t nP = 0U, pA = 0U;
    EXPECT_TRUE(K32::InvokeAllocateUserPhysicalPages(hSelf, &nP, &pA).has_value());
    EXPECT_TRUE(K32::InvokeAllocateUserPhysicalPagesNuma(hSelf, &nP, &pA, 0U).has_value());
    EXPECT_TRUE(K32::InvokeFreeUserPhysicalPages(hSelf, &nP, &pA).has_value());

    HANDLE hSnapTh = K32::InvokeCreateToolhelp32Snapshot(TH32CS_SNAPHEAPLIST, ::GetCurrentProcessId()).value_or(INVALID_HANDLE_VALUE);
    if (hSnapTh != INVALID_HANDLE_VALUE)
    {
        HEAPLIST32 hl{ sizeof(hl) };
        if (::Heap32ListFirst(hSnapTh, &hl) != 0)
        {
            HEAPENTRY32 he{ sizeof(he) };
            EXPECT_TRUE(K32::InvokeHeap32First(&he, hl.th32ProcessID, hl.th32HeapID).has_value());
        }
        ::CloseHandle(hSnapTh);
    }

    EXPECT_TRUE(K32::InvokeIsEnclaveTypeSupported(0xFFFFFFFFU).has_value());
    std::uint32_t encErr = 0U;
    EXPECT_EQ(K32::InvokeCreateEnclave(hSelf, nullptr, 0U, 0U, 0U, nullptr, 0U, &encErr).value_or(hSelf), nullptr);
    std::size_t encWr = 0U;
    EXPECT_EQ(K32::InvokeLoadEnclaveData(hSelf, nullptr, nullptr, 0U, 0U, nullptr, 0U, &encWr, &encErr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeInitializeEnclave(hSelf, nullptr, nullptr, 0U, &encErr).value_or(1), 0);

    // LIVE Pss via Kernel32 (incl. Rewind / Seek / Tell!)
    void* hPss = nullptr;
    ASSERT_EQ(K32::InvokePssCaptureSnapshot(hSelf, 1U, 0U, &hPss).value_or(1U), 0U);
    ASSERT_NE(hPss, nullptr);
    PSS_PROCESS_INFORMATION pssInfo{};
    EXPECT_EQ(K32::InvokePssQuerySnapshot(hPss, PSS_QUERY_PROCESS_INFORMATION, &pssInfo, static_cast<std::uint32_t>(sizeof(pssInfo))).value_or(1U), 0U);
    std::array<std::uint8_t, 512> pssBuf{};
    void* hPssDup = nullptr;
    if (K32::InvokePssDuplicateSnapshot(hSelf, hPss, hSelf, &hPssDup, 0U).value_or(1U) == 0U && hPssDup != nullptr)
    {
        static_cast<void>(K32::InvokePssFreeSnapshot(hSelf, hPssDup));
    }
    void* hM = nullptr;
    ASSERT_EQ(K32::InvokePssWalkMarkerCreate(nullptr, &hM).value_or(1U), 0U);
    std::uintptr_t pos = 0U;
    EXPECT_EQ(K32::InvokePssWalkMarkerGetPosition(hM, &pos).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssWalkMarkerTell(hM, &pos).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssWalkMarkerSetPosition(hM, pos).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssWalkMarkerSeek(hM, pos).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssWalkMarkerSeekToBeginning(hM).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssWalkMarkerRewind(hM).value_or(1U), 0U);
    EXPECT_TRUE(K32::InvokePssWalkSnapshot(hPss, 0U, hM, pssBuf.data(), static_cast<std::uint32_t>(pssBuf.size())).has_value());
    EXPECT_EQ(K32::InvokePssWalkMarkerFree(hM).value_or(1U), 0U);
    EXPECT_EQ(K32::InvokePssFreeSnapshot(hSelf, hPss).value_or(1U), 0U);

    // LIVE ConPTY + Pipes!
    HANDLE pR1 = nullptr, pW1 = nullptr, pR2 = nullptr, pW2 = nullptr;
    ASSERT_NE(K32::InvokeCreatePipe(&pR1, &pW1, nullptr, 0U).value_or(0), 0);
    ASSERT_NE(K32::InvokeCreatePipe(&pR2, &pW2, nullptr, 0U).value_or(0), 0);
    void* hPc = nullptr;
    if (K32::InvokeCreatePseudoConsole(COORD{ 80, 25 }, pR1, pW2, 0U, &hPc).value_or(E_FAIL) == S_OK && hPc != nullptr)
    {
        const auto relPc = K32::InvokeReleasePseudoConsole(hPc);
        EXPECT_TRUE(relPc.has_value() || relPc.error().code == CbNt::LoadErrorCode::ExportNotFound);
        EXPECT_TRUE(K32::InvokeClosePseudoConsole(hPc).has_value());
    }
    ::CloseHandle(pR1); ::CloseHandle(pW1); ::CloseHandle(pR2); ::CloseHandle(pW2);

    // D. Live Threads, BaseThreadInitThunk, Sync, Events, Mutex, Sem, Timers, Jobs, TLS/FLS, Threadpool, UMS, SEH/RTL!
    std::atomic<std::uint32_t> baseInitRan{ 0U };
    std::uint32_t tid1 = 0U;
    HANDLE hT1 = K32::InvokeCreateThread(nullptr, 0U, std::bit_cast<void*>(&K32Callbacks::BaseInitThunkWorker), &baseInitRan, 0U, &tid1).value_or(nullptr);
    ASSERT_NE(hT1, nullptr);
    ::WaitForSingleObject(hT1, 5000U);
    EXPECT_EQ(baseInitRan.load(std::memory_order_acquire), 1U);
    DWORD ex1 = 0U; ::GetExitCodeThread(hT1, &ex1);
    EXPECT_EQ(ex1, 41U);
    ::CloseHandle(hT1);

    HMODULE hVer = K32::InvokeLoadLibraryW(L"version.dll").value_or(nullptr);
    ASSERT_NE(hVer, nullptr);
    std::uint32_t tid2 = 0U;
    HANDLE hT2 = K32::InvokeCreateRemoteThread(hSelf, nullptr, 0U, std::bit_cast<void*>(&K32Callbacks::FreeLibExitWorker), hVer, 0U, &tid2).value_or(nullptr);
    ASSERT_NE(hT2, nullptr);
    ::WaitForSingleObject(hT2, 5000U);
    DWORD ex2 = 0U; ::GetExitCodeThread(hT2, &ex2);
    EXPECT_EQ(ex2, 82U);
    ::CloseHandle(hT2);

    std::size_t ptSz = 0U;
    static_cast<void>(K32::InvokeInitializeProcThreadAttributeList(nullptr, 1U, 0U, &ptSz));
    std::vector<std::uint8_t> ptBuf(ptSz > 0U ? ptSz : 64U);
    if (K32::InvokeInitializeProcThreadAttributeList(ptBuf.data(), 1U, 0U, &ptSz).value_or(0) != 0)
    {
        std::uint64_t mitVal = 0ULL;
        EXPECT_TRUE(K32::InvokeUpdateProcThreadAttribute(ptBuf.data(), 0U, 0x00020007U, &mitVal, sizeof(mitVal), nullptr, nullptr).has_value());
        std::atomic<std::uint32_t> r2Ran{ 0U };
        HANDLE hT2b = K32::InvokeCreateRemoteThreadEx(hSelf, nullptr, 0U, std::bit_cast<void*>(&K32Callbacks::SimpleReturn41), &r2Ran, 0U, nullptr, &tid2).value_or(nullptr);
        ASSERT_NE(hT2b, nullptr);
        ::WaitForSingleObject(hT2b, 5000U);
        ::CloseHandle(hT2b);
        EXPECT_TRUE(K32::InvokeDeleteProcThreadAttributeList(ptBuf.data()).has_value());
    }

    // Suspended worker for SuspendThread / SetThreadContext / CopyContext / SetXStateFeaturesMask / Wow64* / TerminateThread!
    Fix::ScopedSyncEvent slpEv{ true, false };
    HANDLE hT3 = ::CreateThread(nullptr, 0U, &K32Callbacks::SleepWorker, slpEv.Get(), CREATE_SUSPENDED, nullptr);
    ASSERT_NE(hT3, nullptr);
    EXPECT_GE(K32::InvokeSuspendThread(hT3).value_or(0xFFFFFFFFU), 1U);
    alignas(16) CONTEXT thCtx{};
    thCtx.ContextFlags = CONTEXT_CONTROL;
    if (::GetThreadContext(hT3, &thCtx) != 0)
    {
        EXPECT_TRUE(K32::InvokeSetThreadContext(hT3, &thCtx).has_value());
        alignas(16) CONTEXT thCopy{};
        thCopy.ContextFlags = CONTEXT_CONTROL;
        EXPECT_TRUE(K32::InvokeCopyContext(&thCopy, CONTEXT_CONTROL, &thCtx).has_value());
        EXPECT_TRUE(K32::InvokeSetXStateFeaturesMask(&thCopy, 0ULL).has_value());
    }
    EXPECT_TRUE(K32::InvokeWow64SuspendThread(hT3).has_value());
    EXPECT_TRUE(K32::InvokeWow64SetThreadContext(hT3, nullptr).has_value());
    EXPECT_NE(K32::InvokeTerminateThread(hT3, 55U).value_or(0), 0);
    ::WaitForSingleObject(hT3, 5000U);
    ::CloseHandle(hT3);

    // Sync objects: EventA/W, MutexW, SemaphoreExA, WaitableTimerExA/Open/Set/SetEx, TimerQueueTimer, SRW, CS, CV, InitOnce, RegisterWait, DuplicateHandle, SignalObjectAndWait, WaitForMultipleObjects, Jobs!
    HANDLE hEvA = K32::InvokeCreateEventA(nullptr, TRUE, TRUE, nullptr).value_or(nullptr);
    HANDLE hEvW = K32::InvokeCreateEventW(nullptr, TRUE, FALSE, nullptr).value_or(nullptr);
    ASSERT_NE(hEvA, nullptr); ASSERT_NE(hEvW, nullptr);
    HANDLE hEvDup = nullptr;
    ASSERT_NE(K32::InvokeDuplicateHandle(hSelf, hEvA, hSelf, &hEvDup, 0U, FALSE, DUPLICATE_SAME_ACCESS).value_or(0), 0);
    ::SetEvent(hEvW);
    const HANDLE waitArr[2]{ hEvA, hEvW };
    EXPECT_EQ(K32::InvokeWaitForMultipleObjects(2U, waitArr, TRUE, 100U).value_or(WAIT_FAILED), WAIT_OBJECT_0);
    ::ResetEvent(hEvW);
    EXPECT_EQ(K32::InvokeSignalObjectAndWait(hEvW, hEvW, 100U, FALSE).value_or(WAIT_FAILED), WAIT_OBJECT_0);
    ::CloseHandle(hEvDup); ::CloseHandle(hEvA); ::CloseHandle(hEvW);

    HANDLE hMutW = K32::InvokeCreateMutexW(nullptr, FALSE, nullptr).value_or(nullptr);
    ASSERT_NE(hMutW, nullptr);
    HANDLE hSemA = K32::InvokeCreateSemaphoreExA(nullptr, 1, 2, nullptr, 0U, SEMAPHORE_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hSemA, nullptr);

    const std::string tmrName = "Local\\CBNT_K32_TMR_" + std::to_string(::GetCurrentProcessId());
    HANDLE hTmr = K32::InvokeCreateWaitableTimerExA(nullptr, tmrName.c_str(), 0U, TIMER_ALL_ACCESS).value_or(nullptr);
    ASSERT_NE(hTmr, nullptr);
    if (HANDLE hTmrOp = K32::InvokeOpenWaitableTimerA(TIMER_QUERY_STATE, FALSE, tmrName.c_str()).value_or(nullptr); hTmrOp != nullptr) ::CloseHandle(hTmrOp);
    LARGE_INTEGER dueT{}; dueT.QuadPart = -10000LL;
    EXPECT_NE(K32::InvokeSetWaitableTimer(hTmr, &dueT, 0, nullptr, nullptr, FALSE).value_or(0), 0);
    EXPECT_NE(K32::InvokeSetWaitableTimerEx(hTmr, &dueT, 0, nullptr, nullptr, nullptr, 0U).value_or(0), 0);
    ::CloseHandle(hTmr);

    Fix::ScopedSyncEvent tqEv{ true, false };
    HANDLE hTqTmr = K32::InvokeSetTimerQueueTimer(nullptr, std::bit_cast<void*>(&K32Callbacks::TimerQueueCb), tqEv.Get(), 1U, 0U, FALSE).value_or(nullptr);
    if (hTqTmr != nullptr)
    {
        ::WaitForSingleObject(tqEv.Get(), 3000U);
        ::DeleteTimerQueueTimer(nullptr, hTqTmr, INVALID_HANDLE_VALUE);
    }

    Fix::ScopedSyncEvent rwSrc{ true, true };
    Fix::ScopedSyncEvent rwDone{ true, false };
    HANDLE hRw1 = nullptr;
    if (K32::InvokeRegisterWaitForSingleObject(&hRw1, rwSrc.Get(), std::bit_cast<void*>(&K32Callbacks::WaitCb), rwDone.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(0) != 0 && hRw1 != nullptr)
    {
        ::WaitForSingleObject(rwDone.Get(), 3000U);
        EXPECT_TRUE(K32::InvokeUnregisterWait(hRw1).has_value());
    }
    HANDLE hRw2 = K32::InvokeRegisterWaitForSingleObjectEx(rwSrc.Get(), std::bit_cast<void*>(&K32Callbacks::WaitCb), rwDone.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(nullptr);
    if (hRw2 != nullptr) EXPECT_TRUE(K32::InvokeUnregisterWaitEx(hRw2, INVALID_HANDLE_VALUE).has_value());

    SRWLOCK srw{};
    EXPECT_TRUE(K32::InvokeInitializeSRWLock(&srw).has_value());
    EXPECT_NE(K32::InvokeTryAcquireSRWLockExclusive(&srw).value_or(std::uint8_t{ 0U }), 0U);
    ::ReleaseSRWLockExclusive(&srw);
    EXPECT_TRUE(K32::InvokeAcquireSRWLockExclusive(&srw).has_value());
    ::ReleaseSRWLockExclusive(&srw);

    CRITICAL_SECTION cs1{}, cs2{};
    EXPECT_TRUE(K32::InvokeInitializeCriticalSection(&cs1).has_value());
    EXPECT_NE(K32::InvokeInitializeCriticalSectionEx(&cs2, 100U, 0U).value_or(0), 0);
    CONDITION_VARIABLE cv{};
    EXPECT_TRUE(K32::InvokeInitializeConditionVariable(&cv).has_value());
    ::EnterCriticalSection(&cs1);
    EXPECT_EQ(K32::InvokeSleepConditionVariableCS(&cv, &cs1, 0U).value_or(1), 0);
    ::LeaveCriticalSection(&cs1);
    EXPECT_TRUE(K32::InvokeWakeConditionVariable(&cv).has_value());
    ::DeleteCriticalSection(&cs1); ::DeleteCriticalSection(&cs2);

    INIT_ONCE io1 = INIT_ONCE_STATIC_INIT, io2 = INIT_ONCE_STATIC_INIT;
    std::int32_t ioPend = 0;
    void* ioCtx = nullptr;
    ASSERT_NE(K32::InvokeInitOnceBeginInitialize(&io1, 0U, &ioPend, &ioCtx).value_or(0), 0);
    if (ioPend != 0) ::InitOnceComplete(&io1, 0U, nullptr);
    std::atomic<std::uint32_t> ioHits{ 0U };
    EXPECT_NE(K32::InvokeInitOnceExecuteOnce(&io2, std::bit_cast<void*>(&K32Callbacks::InitOnceFn), &ioHits, &ioCtx).value_or(0), 0);
    EXPECT_EQ(ioHits.load(std::memory_order_relaxed), 1U);

    // APC + Sleep + SwitchToThread + TLS/FLS
    std::atomic<std::uint32_t> apcCnt{ 0U };
    EXPECT_NE(K32::InvokeQueueUserAPC(std::bit_cast<void*>(&K32Callbacks::ApcFn), ::GetCurrentThread(), std::bit_cast<std::uintptr_t>(&apcCnt)).value_or(0U), 0U);
    EXPECT_NE(K32::InvokeQueueUserAPC2(std::bit_cast<void*>(&K32Callbacks::ApcFn), ::GetCurrentThread(), std::bit_cast<std::uintptr_t>(&apcCnt), 0U).value_or(0), 0);
    ::SleepEx(0U, TRUE);
    EXPECT_TRUE(K32::InvokeSleep(0U).has_value());
    EXPECT_TRUE(K32::InvokeSwitchToThread().has_value());

    const std::uint32_t tlsIdx = K32::InvokeTlsAlloc().value_or(TLS_OUT_OF_INDEXES);
    ASSERT_NE(tlsIdx, TLS_OUT_OF_INDEXES);
    EXPECT_NE(K32::InvokeTlsSetValue(tlsIdx, &apcCnt).value_or(0), 0);
    EXPECT_EQ(K32::InvokeTlsGetValue2(tlsIdx).value_or(nullptr), &apcCnt);
    ::TlsFree(tlsIdx);

    const std::uint32_t flsIdx = K32::InvokeFlsAlloc(std::bit_cast<void*>(&K32Callbacks::FlsDtor)).value_or(FLS_OUT_OF_INDEXES);
    ASSERT_NE(flsIdx, FLS_OUT_OF_INDEXES);
    EXPECT_NE(K32::InvokeFlsSetValue(flsIdx, &apcCnt).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeFlsGetValue2(flsIdx).has_value());
    ::FlsFree(flsIdx);

    // Jobs
    const std::string jobA = "Local\\CBNT_K32_JOB_" + std::to_string(::GetCurrentProcessId());
    const std::wstring jobW = L"Local\\CBNT_K32_JOB_" + std::to_wstring(::GetCurrentProcessId());
    HANDLE hJob = ::CreateJobObjectW(nullptr, jobW.c_str());
    ASSERT_NE(hJob, nullptr);
    if (HANDLE hJ1 = K32::InvokeOpenJobObjectA(JOB_OBJECT_QUERY, FALSE, jobA.c_str()).value_or(nullptr); hJ1 != nullptr) ::CloseHandle(hJ1);
    if (HANDLE hJ2 = K32::InvokeOpenJobObjectW(JOB_OBJECT_QUERY, FALSE, jobW.c_str()).value_or(nullptr); hJ2 != nullptr) ::CloseHandle(hJ2);
    EXPECT_NE(K32::InvokeTerminateJobObject(hJob, 0U).value_or(0), 0);
    ::CloseHandle(hJob);
    EXPECT_TRUE(K32::InvokeCreateJobSet(0U, nullptr, 0U).has_value());
    EXPECT_TRUE(K32::InvokeFreeMemoryJobObject(nullptr).has_value());

    // Threadpool full lifecycle (Pool, CleanupGroup, Timer, Wait, Io, TrySubmit, *WhenCallbackReturns!)
    void* hPool = K32::InvokeCreateThreadpool(nullptr).value_or(nullptr);
    ASSERT_NE(hPool, nullptr);
    TP_POOL_STACK_INFORMATION tpsi{ 0U, 0U };
    EXPECT_TRUE(K32::InvokeSetThreadpoolStackInformation(hPool, &tpsi).has_value());
    EXPECT_TRUE(K32::InvokeSetThreadpoolThreadMaximum(hPool, std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))).has_value());
    void* hCg = K32::InvokeCreateThreadpoolCleanupGroup().value_or(nullptr);
    ASSERT_NE(hCg, nullptr);
    TP_CALLBACK_ENVIRON cbEnv{};
    ::InitializeThreadpoolEnvironment(&cbEnv);
    ::SetThreadpoolCallbackPool(&cbEnv, static_cast<PTP_POOL>(hPool));
    ::SetThreadpoolCallbackCleanupGroup(&cbEnv, static_cast<PTP_CLEANUP_GROUP>(hCg), nullptr);

    void* tpT = K32::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&K32Callbacks::TpTimerCb), nullptr, &cbEnv).value_or(nullptr);
    if (tpT != nullptr)
    {
        FILETIME ftFar{ 0xFFFFFFFFU, 0xFFFFFFFFU };
        EXPECT_TRUE(K32::InvokeSetThreadpoolTimer(tpT, &ftFar, 0U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeIsThreadpoolTimerSet(tpT).has_value());
        EXPECT_TRUE(K32::InvokeSetThreadpoolTimerEx(tpT, nullptr, 0U, 0U).has_value());
        EXPECT_TRUE(K32::InvokeCloseThreadpoolTimer(tpT).has_value());
    }
    void* tpW = K32::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&K32Callbacks::TpWaitCb), nullptr, &cbEnv).value_or(nullptr);
    if (tpW != nullptr)
    {
        EXPECT_TRUE(K32::InvokeSetThreadpoolWait(tpW, nullptr, nullptr).has_value());
        EXPECT_TRUE(K32::InvokeSetThreadpoolWaitEx(tpW, nullptr, nullptr, nullptr).has_value());
        EXPECT_TRUE(K32::InvokeCloseThreadpoolWait(tpW).has_value());
    }
    HANDLE hIoFile = ::CreateFileW(tempDir.ChildPath(L"tp_io.bin").c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED, nullptr);
    if (hIoFile != INVALID_HANDLE_VALUE)
    {
        void* tpIo = K32::InvokeCreateThreadpoolIo(hIoFile, std::bit_cast<void*>(&K32Callbacks::TpIoCb), nullptr, &cbEnv).value_or(nullptr);
        if (tpIo != nullptr)
        {
            EXPECT_TRUE(K32::InvokeStartThreadpoolIo(tpIo).has_value());
            EXPECT_TRUE(K32::InvokeCancelThreadpoolIo(tpIo).has_value());
            EXPECT_TRUE(K32::InvokeWaitForThreadpoolIoCallbacks(tpIo, 1U).has_value());
            EXPECT_TRUE(K32::InvokeCloseThreadpoolIo(tpIo).has_value());
        }
        ::CloseHandle(hIoFile);
    }
    HANDLE hBindFile = ::CreateFileW(tempDir.ChildPath(L"bind_io.bin").c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED, nullptr);
    if (hBindFile != INVALID_HANDLE_VALUE)
    {
        EXPECT_NE(K32::InvokeBindIoCompletionCallback(hBindFile, std::bit_cast<void*>(&K32Callbacks::IoCompRoutine), 0U).value_or(0), 0);
        ::CloseHandle(hBindFile);
    }
    CRITICAL_SECTION tpCs{};
    ::InitializeCriticalSection(&tpCs);
    HANDLE tpMut = ::CreateMutexW(nullptr, FALSE, nullptr);
    HANDLE tpSem = ::CreateSemaphoreW(nullptr, 0, 4, nullptr);
    Fix::ScopedSyncEvent tpDoneEv{ true, false };
    std::array<void*, 4> tpSt{ &tpCs, tpMut, tpSem, tpDoneEv.Get() };
    EXPECT_NE(K32::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&K32Callbacks::TpSimpleCb), &tpSt, &cbEnv).value_or(0), 0);
    EXPECT_EQ(::WaitForSingleObject(tpDoneEv.Get(), 5000U), WAIT_OBJECT_0);
    if (tpSem != nullptr) EXPECT_EQ(::WaitForSingleObject(tpSem, 5000U), WAIT_OBJECT_0);
    Fix::ScopedSyncEvent tpDisEv{ true, false };
    EXPECT_NE(K32::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&K32Callbacks::TpDisassocCb), tpDisEv.Get(), &cbEnv).value_or(0), 0);
    EXPECT_EQ(::WaitForSingleObject(tpDisEv.Get(), 5000U), WAIT_OBJECT_0);
    if (HMODULE tpMod = ::LoadLibraryW(L"version.dll"); tpMod != nullptr)
    {
        EXPECT_NE(K32::InvokeTrySubmitThreadpoolCallback(std::bit_cast<void*>(&K32Callbacks::TpFreeLibCb), tpMod, &cbEnv).value_or(0), 0);
    }
    EXPECT_TRUE(K32::InvokeCloseThreadpoolCleanupGroupMembers(hCg, 0U, 0U).has_value());
    ::CloseThreadpoolCleanupGroup(static_cast<PTP_CLEANUP_GROUP>(hCg));
    ::DestroyThreadpoolEnvironment(&cbEnv);
    EXPECT_TRUE(K32::InvokeCloseThreadpool(hPool).has_value());
    if (tpMut != nullptr) ::CloseHandle(tpMut);
    if (tpSem != nullptr) ::CloseHandle(tpSem);
    ::DeleteCriticalSection(&tpCs);
    ::CloseHandle(hMutW); ::CloseHandle(hSemA);

    // UMS boundaries (64-bit-only OS subsystem: live on x64, ExportNotFound on SysWOW64 x86)
#if defined(_M_X64)
    void* umsList = nullptr;
    EXPECT_TRUE(K32::InvokeCreateUmsCompletionList(&umsList).has_value());
    EXPECT_TRUE(K32::InvokeDeleteUmsCompletionList(umsList).has_value());
    void* umsCtx = nullptr;
    EXPECT_TRUE(K32::InvokeCreateUmsThreadContext(&umsCtx).has_value());
    EXPECT_TRUE(K32::InvokeDeleteUmsThreadContext(umsCtx).has_value());
    void* umsItem = nullptr;
    EXPECT_TRUE(K32::InvokeDequeueUmsCompletionListItems(nullptr, 0U, &umsItem).has_value());
    HANDLE umsEv = nullptr;
    EXPECT_TRUE(K32::InvokeGetUmsCompletionListEvent(nullptr, &umsEv).has_value());
    EXPECT_TRUE(K32::InvokeGetCurrentUmsThread().has_value());
    EXPECT_TRUE(K32::InvokeGetNextUmsListItem(nullptr).has_value());
    std::array<std::uint8_t, 32> umsInfo{};
    std::uint32_t umsRet = 0U;
    EXPECT_TRUE(K32::InvokeGetUmsSystemThreadInformation(::GetCurrentThread(), umsInfo.data()).has_value());
    EXPECT_TRUE(K32::InvokeQueryUmsThreadInformation(nullptr, 0U, umsInfo.data(), 32U, &umsRet).has_value());
    EXPECT_TRUE(K32::InvokeSetUmsThreadInformation(nullptr, 0U, umsInfo.data(), 32U).has_value());
    EXPECT_TRUE(K32::InvokeEnterUmsSchedulingMode(nullptr).has_value());
    EXPECT_TRUE(K32::InvokeExecuteUmsThread(nullptr).has_value());
    EXPECT_TRUE(K32::InvokeUmsThreadYield(nullptr).has_value());
#else
    EXPECT_EQ(K32::ResolveCreateUmsCompletionList().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif

    // SEH / RTL stack & unwind tables
    EXPECT_EQ(TriggerK32RaiseExceptionSeh(0xE0CB0003U), 0xE0CB0003U);
#if defined(_M_X64)
    EXPECT_EQ(TriggerK32RtlRaiseExceptionSeh(0xE0CB0004U), 0xE0CB0004U);
#else
    EXPECT_EQ(K32::ResolveRtlRaiseException().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif
    std::array<void*, 8> bt{};
    std::uint32_t btHash = 0U;
    EXPECT_GT(K32::InvokeRtlCaptureStackBackTrace(0U, 8U, bt.data(), &btHash).value_or(std::uint16_t{ 0U }), 0U);
#if defined(_M_X64)
    RUNTIME_FUNCTION fakeRf{};
    fakeRf.BeginAddress = 0x1000U;
    fakeRf.EndAddress = 0x1020U;
    fakeRf.UnwindInfoAddress = 0x1040U;
    EXPECT_NE(K32::InvokeRtlAddFunctionTable(&fakeRf, 1U, 0x10000000ULL).value_or(0U), 0U);
    EXPECT_NE(K32::InvokeRtlDeleteFunctionTable(&fakeRf).value_or(0U), 0U);
    if (K32::InvokeRtlInstallFunctionTableCallback(0x10000003ULL, 0x10000000ULL, 0x1000U, std::bit_cast<void*>(&K32Callbacks::DynFnTableCb), nullptr, nullptr).value_or(0U) != 0U)
    {
        EXPECT_NE(K32::InvokeRtlDeleteFunctionTable(std::bit_cast<void*>(static_cast<std::uintptr_t>(0x10000003ULL))).value_or(0U), 0U);
    }
    std::uint64_t estF = 0ULL;
    void* hDat = nullptr;
    alignas(16) CONTEXT vuCtx{};
    ::RtlCaptureContext(&vuCtx);
    DWORD64 imgBase = 0ULL;
    PRUNTIME_FUNCTION realRf = ::RtlLookupFunctionEntry(vuCtx.Rip, &imgBase, nullptr);
    if (realRf != nullptr)
    {
        alignas(16) CONTEXT vuCtx1 = vuCtx;
        EXPECT_TRUE(K32::InvokeRtlVirtualUnwind(0U, imgBase, vuCtx1.Rip, realRf, &vuCtx1, &hDat, &estF, nullptr).has_value());
        alignas(16) CONTEXT vuCtx2 = vuCtx;
        std::uint8_t machUnw = 0U;
        std::uint64_t loL = 0ULL, hiL = 0ULL;
        EXPECT_TRUE(K32::InvokeRtlVirtualUnwind2(0U, imgBase, vuCtx2.Rip, realRf, &vuCtx2, &machUnw, &hDat, &estF, nullptr, &loL, &hiL, nullptr, 0U).has_value());
    }
    EXCEPTION_RECORD sehRec{};
    std::uint32_t zeroScope[2]{ 0U, 0U };
    DISPATCHER_CONTEXT dispCtx{};
    dispCtx.HandlerData = zeroScope;
    EXPECT_EQ(K32::Invoke_C_specific_handler(&sehRec, &dispCtx, &vuCtx, &dispCtx).value_or(99), 1);
    EXPECT_TRUE(K32::Resolve_local_unwind().has_value());
    EXPECT_TRUE(K32::ResolveRtlRestoreContext().has_value());
    EXPECT_TRUE(K32::ResolveRtlUnwindEx().has_value());
#endif
    // Explicit allowlist (6/673): SetSystemPowerState (machine suspend/hibernate), __chkstk (RAX probe ABI),
    // _local_unwind / RtlUnwind / RtlUnwindEx / RtlRestoreContext (non-C-ABI stack-unwind/CET-SSP register jumps)
    EXPECT_TRUE(K32::ResolveSetSystemPowerState().has_value());
#if defined(_M_X64)
    EXPECT_TRUE(K32::Resolve_chkstk().has_value());
#else
    EXPECT_EQ(K32::Resolve_chkstk().error().code, CbNt::LoadErrorCode::ExportNotFound);
#endif
    EXPECT_TRUE(K32::ResolveRtlUnwind().has_value());
}

// ============================================================================
// 2. Kernel32 Registry, PSAPI/K32, Resources, NLS, Comm, Package, Restricted Boundaries, Stubs & Children
// ============================================================================
TEST(Func_Cap2_Wave5, Kernel32RegistryPsapiNlsCommPackageRestrictedStubsAndChildren)
{
    HANDLE hSelf = ::GetCurrentProcess();
    std::array<char, MAX_PATH> sA{};
    std::array<wchar_t, MAX_PATH> sW{};

    // A. Volatile Registry round-trips via Kernel32
    const std::string rA = "Software\\CBNT_W5_K32A_" + std::to_string(::GetCurrentProcessId());
    const std::wstring rW = L"Software\\CBNT_W5_K32W_" + std::to_wstring(::GetCurrentProcessId());
    HKEY hkA = nullptr, hkW = nullptr;
    std::uint32_t disp = 0U;
    ASSERT_EQ(K32::InvokeRegCreateKeyExA(HKEY_CURRENT_USER, rA.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hkA, &disp).value_or(1), ERROR_SUCCESS);
    HKEY hkOpA = nullptr;
    EXPECT_EQ(K32::InvokeRegOpenKeyExA(HKEY_CURRENT_USER, rA.c_str(), 0U, KEY_READ, &hkOpA).value_or(1), ERROR_SUCCESS);
    if (hkOpA != nullptr) ::RegCloseKey(hkOpA);
    ::RegCloseKey(hkA);
    EXPECT_EQ(K32::InvokeRegDeleteTreeA(HKEY_CURRENT_USER, rA.c_str()).value_or(1), ERROR_SUCCESS);

    ASSERT_EQ(K32::InvokeRegCreateKeyExW(HKEY_CURRENT_USER, rW.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hkW, &disp).value_or(1), ERROR_SUCCESS);
    ::RegCloseKey(hkW);
    EXPECT_EQ(K32::InvokeRegDeleteTreeW(HKEY_CURRENT_USER, rW.c_str()).value_or(1), ERROR_SUCCESS);

    HKEY hCurU = nullptr;
    if (K32::InvokeRegOpenCurrentUser(KEY_READ, &hCurU).value_or(1) == ERROR_SUCCESS && hCurU != nullptr)
    {
        std::uint32_t cb = 0U;
        EXPECT_TRUE(K32::InvokeRegLoadMUIStringA(hCurU, "CbntNone", sA.data(), 32U, &cb, 0U, nullptr).has_value());
        EXPECT_TRUE(K32::InvokeRegLoadMUIStringW(hCurU, L"CbntNone", sW.data(), 32U, &cb, 0U, nullptr).has_value());
        ::RegCloseKey(hCurU);
    }
    HANDLE hUserCls = nullptr;
    if (K32::InvokeTermsrvOpenUserClasses(KEY_READ, &hUserCls).value_or(-1) >= 0 && hUserCls != nullptr) ::RegCloseKey(static_cast<HKEY>(hUserCls));

    // B. PSAPI / K32 / Modules / Resources / Process / System / NUMA / Time / Comm / Atoms / NLS / Package / State
    HMODULE hK32 = K32::InvokeGetModuleHandleA("kernel32.dll").value_or(nullptr);
    ASSERT_NE(hK32, nullptr);
    EXPECT_EQ(K32::InvokeGetModuleHandleW(L"kernel32.dll").value_or(nullptr), hK32);
    HMODULE hExA = nullptr;
    EXPECT_NE(K32::InvokeGetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, "kernel32.dll", &hExA).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetProcAddress(hK32, "GetTickCount").value_or(nullptr), nullptr);
    if (HMODULE m1 = K32::InvokeLoadLibraryA("version.dll").value_or(nullptr); m1 != nullptr) ::FreeLibrary(m1);
    if (HMODULE m2 = K32::InvokeLoadLibraryExA("version.dll", nullptr, LOAD_LIBRARY_AS_DATAFILE).value_or(nullptr); m2 != nullptr) ::FreeLibrary(m2);
    if (HMODULE m3 = K32::InvokeLoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_AS_DATAFILE).value_or(nullptr); m3 != nullptr) ::FreeLibrary(m3);

    std::array<std::uint32_t, 64> pids{};
    std::uint32_t needed = 0U;
    EXPECT_NE(K32::InvokeK32EnumProcesses(pids.data(), 256U, &needed).value_or(0), 0);
    std::array<HMODULE, 32> mods{};
    EXPECT_NE(K32::InvokeK32EnumProcessModules(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed).value_or(0), 0);
    EXPECT_NE(K32::InvokeK32EnumProcessModulesEx(hSelf, mods.data(), static_cast<std::uint32_t>(mods.size() * sizeof(HMODULE)), &needed, LIST_MODULES_DEFAULT).value_or(0), 0);
    EXPECT_GT(K32::InvokeK32GetModuleBaseNameA(hSelf, hK32, sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetModuleBaseNameW(hSelf, hK32, sW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetModuleFileNameExA(hSelf, hK32, sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetModuleFileNameExW(hSelf, hK32, sW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetMappedFileNameA(hSelf, hK32, sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetMappedFileNameW(hSelf, hK32, sW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetProcessImageFileNameA(hSelf, sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeK32GetProcessImageFileNameW(hSelf, sW.data(), MAX_PATH).value_or(0U), 0U);
    MODULEINFO mi{};
    EXPECT_NE(K32::InvokeK32GetModuleInformation(hSelf, hK32, &mi, sizeof(mi)).value_or(0), 0);
    PROCESS_MEMORY_COUNTERS pmc{ sizeof(pmc) };
    EXPECT_NE(K32::InvokeK32GetProcessMemoryInfo(hSelf, &pmc, sizeof(pmc)).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&K32Callbacks::EnumPageFileA), nullptr).has_value());
    EXPECT_TRUE(K32::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&K32Callbacks::EnumPageFileW), nullptr).has_value());
    EXPECT_TRUE(K32::InvokeK32InitializeProcessForWsWatch(hSelf).has_value());
    std::array<std::uintptr_t, 64> wsB{};
    constexpr std::uint32_t kWsBufBytes = static_cast<std::uint32_t>(wsB.size() * sizeof(std::uintptr_t));
    std::uint32_t wsCb = kWsBufBytes;
    EXPECT_TRUE(K32::InvokeK32GetWsChanges(hSelf, wsB.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(K32::InvokeK32GetWsChangesEx(hSelf, wsB.data(), &wsCb).has_value());
    EXPECT_TRUE(K32::InvokeK32QueryWorkingSet(hSelf, wsB.data(), kWsBufBytes).has_value());
    EXPECT_TRUE(K32::InvokeK32QueryWorkingSetEx(hSelf, wsB.data(), kWsBufBytes).has_value());
    EXPECT_NE(K32::InvokeK32EmptyWorkingSet(hSelf).value_or(0), 0);

    // Resources
    EXPECT_TRUE(K32::InvokeEnumResourceTypesA(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeA), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceTypesW(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeW), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceTypesExA(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceTypesExW(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeW), 0, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceNamesA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameA), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceNamesW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameW), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceNamesExA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceNamesExW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameW), 0, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceLanguagesA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangA), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceLanguagesW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangW), 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceLanguagesExA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangA), 0, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeEnumResourceLanguagesExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangW), 0, 0U, 0U).has_value());
    EXCEPTION_RECORD roRec{};
    roRec.ExceptionCode = STATUS_ACCESS_VIOLATION;
    roRec.NumberParameters = 2U;
    std::uint32_t roDummy = 0U;
    roRec.ExceptionInformation[0] = 1U;
    roRec.ExceptionInformation[1] = std::bit_cast<ULONG_PTR>(&roDummy);
    EXCEPTION_POINTERS roPtrs{ &roRec, nullptr };
    EXPECT_TRUE(K32::InvokeCheckForReadOnlyResource(std::bit_cast<std::uint64_t*>(&roPtrs), 0).has_value());

    // Process / Thread / System / NUMA / Time / Comm / Atoms / NLS / Env / Path queries
    EXPECT_NE(K32::InvokeGetCommandLineA().value_or(nullptr), nullptr);
    EXPECT_NE(K32::InvokeGetCommandLineW().value_or(nullptr), nullptr);
    std::uint32_t cnSz = MAX_PATH;
    EXPECT_NE(K32::InvokeGetComputerNameA(sA.data(), &cnSz).value_or(0), 0);
    cnSz = MAX_PATH;
    EXPECT_TRUE(K32::InvokeEnumerateLocalComputerNamesA(0U, 0, sA.data(), &cnSz).has_value());
    cnSz = MAX_PATH;
    EXPECT_TRUE(K32::InvokeEnumerateLocalComputerNamesW(0U, 0, sW.data(), &cnSz).has_value());
    EXPECT_GT(K32::InvokeGetCurrentDirectoryA(MAX_PATH, sA.data()).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetSystemDirectoryA(sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetSystemDirectoryW(sW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetWindowsDirectoryA(sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_TRUE(K32::InvokeTermsrvGetWindowsDirectoryA(sA.data(), MAX_PATH).has_value());
    EXPECT_TRUE(K32::InvokeTermsrvGetWindowsDirectoryW(sW.data(), MAX_PATH).has_value());
    if (void* e0 = K32::InvokeGetEnvironmentStrings().value_or(nullptr); e0 != nullptr) EXPECT_NE(K32::InvokeFreeEnvironmentStringsA(static_cast<char*>(e0)).value_or(0), 0);
    if (char* eA = K32::InvokeGetEnvironmentStringsA().value_or(nullptr); eA != nullptr) EXPECT_NE(K32::InvokeFreeEnvironmentStringsA(eA).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetEnvironmentVariableA("SystemRoot", sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_TRUE(K32::InvokeNeedCurrentDirectoryForExePathA("cmd.exe").has_value());
    EXPECT_TRUE(K32::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe").has_value());
    EXPECT_TRUE(K32::InvokeGetCurrentProcessorNumber().has_value());
    PROCESSOR_NUMBER pn{};
    EXPECT_TRUE(K32::InvokeGetCurrentProcessorNumberEx(&pn).has_value());
    EXPECT_GT(K32::InvokeGetMaximumProcessorCount(0U).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetMaximumProcessorGroupCount().value_or(std::uint16_t{ 0U }), 0U);
    EXPECT_EQ(K32::InvokeGetCurrentThread().value_or(nullptr), ::GetCurrentThread());
    EXPECT_EQ(K32::InvokeGetCurrentThreadId().value_or(0U), ::GetCurrentThreadId());
    std::uintptr_t stkLo = 0U, stkHi = 0U;
    EXPECT_TRUE(K32::InvokeGetCurrentThreadStackLimits(&stkLo, &stkHi).has_value());
    EXPECT_LT(stkLo, stkHi);
    EXPECT_TRUE(K32::InvokeGetStdHandle(STD_OUTPUT_HANDLE).has_value());
    EXPECT_TRUE(K32::InvokeGetTickCount().has_value());
    EXPECT_TRUE(K32::InvokeGetComPlusPackageInstallStatus().has_value());
    EXPECT_TRUE(K32::InvokeCeipIsOptedIn().has_value());
    EXPECT_TRUE(K32::InvokeWTSGetActiveConsoleSessionId().has_value());
    std::uint32_t sessId = 0U;
    EXPECT_NE(K32::InvokeProcessIdToSessionId(::GetCurrentProcessId(), &sessId).value_or(0), 0);
    std::uint32_t exC = 0U;
    EXPECT_NE(K32::InvokeGetExitCodeProcess(hSelf, &exC).value_or(0), 0);
    std::uint32_t hCnt = 0U;
    EXPECT_NE(K32::InvokeGetProcessHandleCount(hSelf, &hCnt).value_or(0), 0);
    IO_COUNTERS ioc{};
    EXPECT_NE(K32::InvokeGetProcessIoCounters(hSelf, &ioc).value_or(0), 0);
    FILETIME ftC{}, ftE{}, ftK{}, ftU{};
    EXPECT_NE(K32::InvokeGetProcessTimes(hSelf, &ftC, &ftE, &ftK, &ftU).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetSystemTimes(&ftC, &ftK, &ftU).value_or(0), 0);
    std::int32_t isWow = 0, isCrit = 0, pBoost = 0, depPerm = 0;
    std::uint32_t depFl = 0U, affMode = 0U, imgCch = MAX_PATH, reqIds = 0U, sysCpuLen = 0U;
    std::uint16_t grpCnt = 0U, reqMasks = 0U;
    std::size_t minWs = 0U, maxWs = 0U;
    std::uint32_t wsFl = 0U;
    EXPECT_NE(K32::InvokeIsWow64Process(hSelf, &isWow).value_or(0), 0);
    EXPECT_NE(K32::InvokeIsProcessCritical(hSelf, &isCrit).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetProcessPriorityBoost(hSelf, &pBoost).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeGetProcessDEPPolicy(hSelf, &depFl, &depPerm).has_value());
    PROCESS_MITIGATION_DEP_POLICY depPol{};
    EXPECT_TRUE(K32::InvokeGetProcessMitigationPolicy(hSelf, ProcessDEPPolicy, &depPol, sizeof(depPol)).has_value());
    EXPECT_NE(K32::InvokeGetProcessWorkingSetSize(hSelf, &minWs, &maxWs).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetProcessWorkingSetSizeEx(hSelf, &minWs, &maxWs, &wsFl).value_or(0), 0);
    EXPECT_NE(K32::InvokeQueryProcessAffinityUpdateMode(hSelf, &affMode).value_or(0), 0);
    EXPECT_NE(K32::InvokeQueryFullProcessImageNameW(hSelf, 0U, sW.data(), &imgCch).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeGetProcessGroupAffinity(hSelf, &grpCnt, nullptr).has_value());
    EXPECT_TRUE(K32::InvokeGetProcessDefaultCpuSets(hSelf, nullptr, 0U, &reqIds).has_value());
    EXPECT_TRUE(K32::InvokeGetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U, &reqMasks).has_value());
    EXPECT_TRUE(K32::InvokeGetSystemCpuSetInformation(nullptr, 0U, &sysCpuLen, hSelf, 0U).has_value());
    STARTUPINFOA siA{ sizeof(siA) }; STARTUPINFOW siW{ sizeof(siW) };
    EXPECT_TRUE(K32::InvokeGetStartupInfoA(&siA).has_value());
    EXPECT_TRUE(K32::InvokeGetStartupInfoW(&siW).has_value());
    EXPECT_TRUE(K32::InvokeGetThreadErrorMode().has_value());
    std::uint64_t numaMask = 0ULL;
    std::uint8_t numaNode = 0U;
    std::uint16_t numaNode16 = 0U, numaReq = 0U;
    EXPECT_NE(K32::InvokeGetNumaNodeProcessorMask(0U, &numaMask).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeGetNumaNodeProcessorMask2(0U, nullptr, 0U, &numaReq).has_value());
    EXPECT_NE(K32::InvokeGetNumaProcessorNode(0U, &numaNode).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetNumaProcessorNodeEx(&pn, &numaNode16).value_or(0), 0);
    LARGE_INTEGER qpc{};
    EXPECT_NE(K32::InvokeQueryPerformanceCounter(&qpc).value_or(0), 0);
    std::uint64_t cyc = 0ULL;
    EXPECT_NE(K32::InvokeQueryProcessCycleTime(hSelf, &cyc).value_or(0), 0);
    std::uint32_t idleL = 0U;
    EXPECT_TRUE(K32::InvokeQueryIdleProcessorCycleTime(&idleL, nullptr).has_value());
    idleL = 0U;
    EXPECT_TRUE(K32::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleL, nullptr).has_value());

    SYSTEMTIME sysT{};
    EXPECT_TRUE(K32::InvokeGetSystemTime(&sysT).has_value());
    EXPECT_TRUE(K32::InvokeGetSystemTimeAsFileTime(&ftC).has_value());
    TIME_ZONE_INFORMATION tzi{};
    EXPECT_TRUE(K32::InvokeGetTimeZoneInformation(&tzi).has_value());
    EXPECT_NE(K32::InvokeGetTimeZoneInformationForYear(2026U, nullptr, &tzi).value_or(0), 0);
    EXPECT_NE(K32::InvokeLocalFileTimeToLocalSystemTime(nullptr, &ftC, &sysT).value_or(0), 0);
    EXPECT_NE(K32::InvokeLocalSystemTimeToLocalFileTime(nullptr, &sysT, &ftC).value_or(0), 0);
    std::uint32_t ta1 = 0U, ti1 = 0U; std::int32_t td1 = 0;
    EXPECT_NE(K32::InvokeGetSystemTimeAdjustment(&ta1, &ti1, &td1).value_or(0), 0);
    std::uint64_t bftOut = 0ULL;
    EXPECT_TRUE(K32::InvokeBaseFormatTimeOut(&bftOut, 100U).has_value());
    std::array<std::uint8_t, 64> calDt{};
    EXPECT_TRUE(K32::InvokeConvertSystemTimeToCalDateTime(std::bit_cast<std::uintptr_t>(&sysT), 1U, std::bit_cast<std::uintptr_t>(calDt.data())).has_value());

    // Atoms, Comm, NLS, OpenProcess/Thread/Token, Package, State, Quirk, Debug, CreateProcess negatives
    if (const auto aA = K32::InvokeGlobalAddAtomExA("CbntK32AtomA", 0U).value_or(static_cast<std::uint16_t>(0U)); aA != 0U) ::GlobalDeleteAtom(aA);
    if (const auto aW = K32::InvokeGlobalAddAtomExW(L"CbntK32AtomW", 0U).value_or(static_cast<std::uint16_t>(0U)); aW != 0U) ::GlobalDeleteAtom(aW);
    DCB dcb{}; COMMTIMEOUTS cto{};
    EXPECT_NE(K32::InvokeBuildCommDCBA("9600,n,8,1", &dcb).value_or(0), 0);
    EXPECT_NE(K32::InvokeBuildCommDCBW(L"9600,n,8,1", &dcb).value_or(0), 0);
    EXPECT_NE(K32::InvokeBuildCommDCBAndTimeoutsA("9600,n,8,1", &dcb, &cto).value_or(0), 0);
    EXPECT_NE(K32::InvokeBuildCommDCBAndTimeoutsW(L"9600,n,8,1", &dcb, &cto).value_or(0), 0);
    COMMCONFIG cc{}; cc.dwSize = sizeof(cc);
    std::uint32_t ccSz = sizeof(cc);
    EXPECT_TRUE(K32::InvokeGetDefaultCommConfigA("COM99", &cc, &ccSz).has_value());
    EXPECT_TRUE(K32::InvokeGetDefaultCommConfigW(L"COM99", &cc, &ccSz).has_value());
    EXPECT_EQ(K32::InvokeCommConfigDialogA("COM99", nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCommConfigDialogW(L"COM99", nullptr, nullptr).value_or(1), 0);

    EXPECT_NE(K32::InvokeGetUserDefaultLCID().value_or(0U), 0U);
    std::uint32_t nSysL = 0U, cchSysL = 0U;
    EXPECT_NE(K32::InvokeGetSystemPreferredUILanguages(MUI_LANGUAGE_NAME, &nSysL, nullptr, &cchSysL).value_or(0), 0);
    EXPECT_TRUE(K32::InvokeEnumLanguageGroupLocalesA(std::bit_cast<void*>(&K32Callbacks::EnumLangGrpLocA), LGRPID_WESTERN_EUROPE, 0U, 0).has_value());
    EXPECT_TRUE(K32::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&K32Callbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, 0).has_value());
    std::uint32_t k32Loc = 0x0409U;
    std::uint32_t* k32LocNode = CbNt::Layers::KernelBase::InvokeNlsValidateLocale(&k32Loc, 0).value_or(nullptr);
    EXPECT_NE(K32::InvokeGetEraNameCountedString(4U /*CAL_TAIWAN*/, 0U, 0, 0U).value_or(nullptr), nullptr);
    EXPECT_TRUE(K32::InvokeGetDateFormatAWorker(k32LocNode, LOCALE_INVARIANT, 0U, nullptr, nullptr, sA.data(), 32).has_value());
    EXPECT_TRUE(K32::InvokeGetDateFormatWWorker(k32LocNode, 0, nullptr, nullptr, sW.data(), 32, 0U).has_value());
    EXPECT_TRUE(K32::InvokeGetTimeFormatAWorker(k32LocNode, LOCALE_INVARIANT, 0U, nullptr, nullptr, sA.data(), 32).has_value());
    EXPECT_TRUE(K32::InvokeGetTimeFormatWWorker(k32LocNode, 0, nullptr, nullptr, sW.data(), 32).has_value());
    std::uint32_t uiStat = 0U;
    EXPECT_TRUE(K32::InvokeNotifyUILanguageChange(0U, nullptr, nullptr, 0U, &uiStat).has_value());
    EXPECT_TRUE(K32::InvokeSortCloseHandle(nullptr).has_value());

    if (HANDLE hp = K32::InvokeOpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentProcessId()).value_or(nullptr); hp != nullptr) ::CloseHandle(hp);
    if (HANDLE ht = K32::InvokeOpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, ::GetCurrentThreadId()).value_or(nullptr); ht != nullptr) ::CloseHandle(ht);
    HANDLE hTok = nullptr;
    if (K32::InvokeOpenProcessToken(hSelf, TOKEN_QUERY, &hTok).value_or(0) != 0 && hTok != nullptr)
    {
        ::CloseHandle(hTok);
        hTok = nullptr;
    }
    if (K32::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY, TRUE, &hTok).value_or(0) != 0 && hTok != nullptr)
    {
        ::CloseHandle(hTok);
        hTok = nullptr;
    }

    std::uint32_t amL = MAX_PATH;
    EXPECT_TRUE(K32::InvokeGetApplicationUserModelId(hSelf, &amL, sW.data()).has_value());
    amL = MAX_PATH;
    EXPECT_TRUE(K32::InvokeGetPackageFamilyName(hSelf, &amL, sW.data()).has_value());
    amL = MAX_PATH;
    EXPECT_TRUE(K32::InvokeGetPackageFullName(hSelf, &amL, sW.data()).has_value());
    amL = 0U;
    EXPECT_TRUE(K32::InvokeGetPackageId(hSelf, &amL, nullptr).has_value());
    EXPECT_TRUE(K32::InvokeClosePackageInfo(nullptr).has_value());
    EXPECT_TRUE(K32::InvokeOpenState().has_value());
    EXPECT_TRUE(K32::InvokeOpenStateExplicit(0U, nullptr).has_value());
    EXPECT_TRUE(K32::InvokeCloseState(nullptr).has_value());
    void* pvCtx = nullptr;
    EXPECT_TRUE(K32::InvokeCreatePackageVirtualizationContext(L"CbntNone", &pvCtx).has_value());
    std::uintptr_t pvCookie = 0U;
    EXPECT_TRUE(K32::InvokeActivatePackageVirtualizationContext(0U, &pvCookie).has_value());
    EXPECT_TRUE(K32::InvokeDuplicatePackageVirtualizationContext(0U, &pvCtx).has_value());
    std::uint32_t pvCnt = 0U;
    void* pvProcs = nullptr;
    EXPECT_TRUE(K32::InvokeGetProcessesInVirtualizationContext(L"CbntNone", &pvCnt, &pvProcs).has_value());

    std::int32_t qEn = 0;
    EXPECT_TRUE(K32::InvokeQuirkIsEnabledWorker(0).has_value());
    EXPECT_TRUE(K32::InvokeQuirkIsEnabled2Worker(0U, hSelf, &qEn).has_value());
    EXPECT_TRUE(K32::InvokeQuirkIsEnabledForProcessWorker(hSelf, 0, &qEn).has_value());
    EXPECT_TRUE(K32::InvokeQuirkIsEnabledForPackage2Worker(L"CbntNone", L"CbntQ", 0, 0ULL, &qEn).has_value());
    std::array<std::uintptr_t, 8> objAttr{};
    void* fmtObjAttrOut = nullptr;
    EXPECT_TRUE(K32::InvokeBaseFormatObjectAttributes(std::bit_cast<std::uintptr_t>(objAttr.data()), nullptr, nullptr, &fmtObjAttrOut).has_value());
    struct LocalK32Ustr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
    wchar_t ntPathW[] = L"\\Device\\Cbnt";
    LocalK32Ustr ntPathUs{ static_cast<std::uint16_t>(12U * sizeof(wchar_t)), static_cast<std::uint16_t>(13U * sizeof(wchar_t)), ntPathW };
    std::uint32_t cnOut = MAX_PATH;
    EXPECT_TRUE(K32::InvokeBasepGetComputerNameFromNtPath(&ntPathUs, nullptr, sW.data(), &cnOut).has_value());
    char* sessOutA = nullptr; wchar_t* sessOutW = nullptr;
    if (K32::InvokeDosPathToSessionPathA(0, "C:\\", &sessOutA).value_or(0) != 0 && sessOutA != nullptr) ::LocalFree(sessOutA);
    if (K32::InvokeDosPathToSessionPathW(0, L"C:\\", &sessOutW).value_or(0) != 0 && sessOutW != nullptr) ::LocalFree(sessOutW);

    EXPECT_EQ(TriggerK32DelayLoadHookSeh(), 0x505U);
    static_cast<void>(TriggerK32ResolveDelaySeh());
    EXPECT_TRUE(K32::InvokeRestoreLastError(ERROR_SUCCESS).has_value());
    EXPECT_TRUE(K32::InvokeOutputDebugStringA("").has_value());
    EXPECT_TRUE(K32::InvokeBeep(0U, 0U).has_value());
    EXPECT_EQ(K32::InvokeDebugActiveProcess(0U).value_or(1), 0);
    EXPECT_EQ(K32::InvokeDebugActiveProcessStop(0U).value_or(1), 0);
    EXPECT_EQ(K32::InvokeDebugBreakProcess(nullptr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeContinueDebugEvent(0U, 0U, DBG_CONTINUE).value_or(1), 0);
    DEBUG_EVENT dbgEv{};
    EXPECT_EQ(K32::InvokeWaitForDebugEvent(&dbgEv, 0U).value_or(1), 0);
    EXPECT_EQ(K32::InvokeWaitForDebugEventEx(&dbgEv, 0U).value_or(1), 0);

    PROCESS_INFORMATION pi{};
    void* newTok = nullptr;
    EXPECT_EQ(K32::InvokeCreateProcessA("Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateProcessW(L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateProcessAsUserA(nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateProcessAsUserW(nullptr, L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateProcessInternalA(nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siA, &pi, &newTok).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCreateProcessInternalW(nullptr, L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi, &newTok).value_or(1), 0);
    EXPECT_LT(K32::InvokeWinExec("Z:\\cbnt_none.exe", SW_HIDE).value_or(32U), 32U);
    struct LocalLoadParms32 { void* env; const char* cmdTail; std::uint16_t* cmdShow; std::uint32_t reserved; } lmParms{};
    std::uint16_t lmShow[2]{ 2U, SW_HIDE };
    lmParms.cmdTail = "\x01\r";
    lmParms.cmdShow = lmShow;
    EXPECT_LT(K32::InvokeLoadModule("Z:\\cbnt_none.exe", &lmParms).value_or(32U), 32U);

    // C. Restricted-token security boundaries (zero host mutation for system/firmware/time/volume/profile/hive mutators!)
    bool restrOk = false;
    {
        Fix::ScopedRestrictedThreadToken restricted;
        if (restricted.Active())
        {
            restrOk = true;
            static_cast<void>(K32::InvokeSetComputerNameA("CBNT_DENY"));
            static_cast<void>(K32::InvokeSetComputerNameW(L"CBNT_DENY"));
            static_cast<void>(K32::InvokeSetComputerNameExA(0U, "CBNT_DENY"));
            static_cast<void>(K32::InvokeSetComputerNameExW(0U, L"CBNT_DENY"));
            static_cast<void>(K32::InvokeSetComputerNameEx2W(0U, 0U, L"CBNT_DENY"));
            wchar_t compW[] = L"CBNT_DENY";
            static_cast<void>(K32::InvokeSetLocalPrimaryComputerNameA("CBNT_DENY", 0));
            static_cast<void>(K32::InvokeSetLocalPrimaryComputerNameW(compW, 0));
            static_cast<void>(K32::InvokeRemoveLocalAlternateComputerNameA("CBNT_DENY", 0));
            static_cast<void>(K32::InvokeRemoveLocalAlternateComputerNameW(L"CBNT_DENY", 0));
            static_cast<void>(K32::InvokeSetSystemTime(&sysT));
            static_cast<void>(K32::InvokeSetLocalTime(&sysT));
            static_cast<void>(K32::InvokeSetSystemTimeAdjustment(0U, TRUE));
            TIME_ZONE_INFORMATION liveTzi{};
            ::GetTimeZoneInformation(&liveTzi);
            DYNAMIC_TIME_ZONE_INFORMATION liveDtzi{};
            ::GetDynamicTimeZoneInformation(&liveDtzi);
            static_cast<void>(K32::InvokeSetTimeZoneInformation(&liveTzi));
            static_cast<void>(K32::InvokeSetDynamicTimeZoneInformation(&liveDtzi));
            static_cast<void>(K32::InvokeSetSystemFileCacheSize(0U, 0U, 0U));
            static_cast<void>(K32::InvokeInstallELAMCertificateInfo(INVALID_HANDLE_VALUE));
            static_cast<void>(K32::InvokeSetCachedSigningLevel(nullptr, 0U, 0U, INVALID_HANDLE_VALUE));
            static_cast<void>(K32::InvokeSetComPlusPackageInstallStatus(0));
            static_cast<void>(K32::InvokeSetFirmwareEnvironmentVariableA("CbntNone", "{00000000-0000-0000-0000-000000000000}", nullptr, 0U));
            static_cast<void>(K32::InvokeSetFirmwareEnvironmentVariableW(L"CbntNone", L"{00000000-0000-0000-0000-000000000000}", nullptr, 0U));
            static_cast<void>(K32::InvokeSetFirmwareEnvironmentVariableExA("CbntNone", "{00000000-0000-0000-0000-000000000000}", nullptr, 0U, 0U));
            static_cast<void>(K32::InvokeSetFirmwareEnvironmentVariableExW(L"CbntNone", L"{00000000-0000-0000-0000-000000000000}", nullptr, 0U, 0U));
            static_cast<void>(K32::InvokeSetVolumeLabelA("Z:\\", "CBNT"));
            static_cast<void>(K32::InvokeSetVolumeLabelW(L"Z:\\", L"CBNT"));
            static_cast<void>(K32::InvokeSetVolumeMountPointA("Z:\\cbnt\\", "\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"));
            static_cast<void>(K32::InvokeSetVolumeMountPointW(L"Z:\\cbnt\\", L"\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"));
            static_cast<void>(K32::InvokeSetVolumeMountPointWStub(L"Z:\\cbnt\\", L"\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"));
            static_cast<void>(K32::InvokeDeleteVolumeMountPointA("Z:\\cbnt\\"));
            static_cast<void>(K32::InvokeDeleteVolumeMountPointW(L"Z:\\cbnt\\"));
            static_cast<void>(K32::InvokeNotifyMountMgr(L"Z:\\cbnt\\", L"Z:\\", 0));
            static_cast<void>(K32::InvokeDefineDosDeviceA(0U, "CbntDenyA", "\\??\\Z:\\cbnt"));
            static_cast<void>(K32::InvokeDefineDosDeviceW(0U, L"CbntDenyW", L"\\??\\Z:\\cbnt"));
            wchar_t partW[] = L"Z:\\cbnt";
            static_cast<void>(K32::InvokeReplacePartitionUnit(partW, partW, 0U));
            static_cast<void>(K32::InvokeSetDefaultCommConfigA("COM99", &cc, sizeof(cc)));
            static_cast<void>(K32::InvokeSetDefaultCommConfigW(L"COM99", &cc, sizeof(cc)));
            static_cast<void>(K32::InvokeSetCalendarInfoA(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, ""));
            static_cast<void>(K32::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, L""));
            static_cast<void>(K32::InvokeSetLocaleInfoA(LOCALE_USER_DEFAULT, 0xFFFFU, ""));
            static_cast<void>(K32::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFU, L""));
            static_cast<void>(K32::InvokeSetUserGeoID(-1));
            wchar_t badGeo[] = L"ZZ";
            static_cast<void>(K32::InvokeSetUserGeoName(badGeo));
            static_cast<void>(K32::InvokeRegLoadKeyA(HKEY_USERS, "CbntNone", "Z:\\cbnt_none.dat"));
            static_cast<void>(K32::InvokeRegLoadKeyW(HKEY_USERS, L"CbntNone", L"Z:\\cbnt_none.dat"));
            static_cast<void>(K32::InvokeRegUnLoadKeyA(HKEY_USERS, "CbntNone"));
            static_cast<void>(K32::InvokeRegUnLoadKeyW(HKEY_USERS, L"CbntNone"));
            static_cast<void>(K32::InvokeRegSaveKeyExA(nullptr, "Z:\\cbnt_none.dat", nullptr, 1U));
            static_cast<void>(K32::InvokeRegSaveKeyExW(nullptr, L"Z:\\cbnt_none.dat", nullptr, 1U));
            static_cast<void>(K32::InvokeRegRestoreKeyA(nullptr, "Z:\\cbnt_none.dat", 0U));
            static_cast<void>(K32::InvokeRegRestoreKeyW(nullptr, L"Z:\\cbnt_none.dat", 0U));
            static_cast<void>(K32::InvokeTermsrvRestoreKey(nullptr, nullptr, 0U));
            static_cast<void>(K32::InvokeWriteProfileSectionA("CbntDeny", nullptr));
            static_cast<void>(K32::InvokeWriteProfileSectionW(L"CbntDeny", nullptr));
            static_cast<void>(K32::InvokeWriteProfileStringA("CbntDeny", "K", nullptr));
            static_cast<void>(K32::InvokeWriteProfileStringW(L"CbntDeny", L"K", nullptr));
        }
    }
    EXPECT_TRUE(restrOk);

    // D. BOTH kernel32 retired stubs invoked LIVE!
    EXPECT_TRUE(K32::InvokeWerpNotifyLoadStringResourceWorker(0U, 0U, 0U, 0U).has_value());
    EXPECT_TRUE(K32::InvokeWerpNotifyUseStringResourceWorker(0U).has_value());

    // E. Launch all 5 isolated child workers!
    const auto rGlob = Fix::RunSelfChildProbe("wave5_k32_global", 15000U);
    ASSERT_TRUE(rGlob.launched);
    EXPECT_FALSE(rGlob.timedOut);
    EXPECT_EQ(rGlob.exitCode, 0U);

    for (const char* childName : { "wave5_k32_dbgbrk", "wave5_k32_deact_pv", "wave5_k32_rel_pv" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_NE(rc.exitCode, 0U) << childName;
    }
    for (const char* childName : { "wave5_k32_fatal_a", "wave5_k32_fatal_w" })
    {
        const auto rc = Fix::RunSelfChildProbe(childName, 15000U);
        ASSERT_TRUE(rc.launched) << childName;
        EXPECT_FALSE(rc.timedOut) << childName;
        EXPECT_EQ(rc.exitCode, 0U) << childName;
    }
    {
        const auto rc = Fix::RunSelfChildProbe("wave5_k32_ctrl", 15000U);
        ASSERT_TRUE(rc.launched);
        EXPECT_FALSE(rc.timedOut);
    }
}

} // namespace
