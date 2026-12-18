/// @file FuncCap2_Wave5_Kernel32.cpp
/// @brief Closes 100% of the 673 remaining callable Build-26100 exports of kernel32.dll,
///        plus both kernel32 retired stubs (WerpNotifyLoadStringResourceWorker, WerpNotifyUseStringResourceWorker).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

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
        CbNt::Testing::ChildOutcomeTracker flVerify;
        flVerify.VerifyVoid(K32::InvokeFreeLibraryAndExitThread(static_cast<HMODULE>(param), 82U), "FreeLibraryAndExitThread");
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
        ::CbNt::Testing::ExpectBoolTrue(K32::InvokeCallbackMayRunLong(inst), "CallbackMayRunLong");
        if ((*st)[0] != nullptr)
        {
            ::EnterCriticalSection(static_cast<CRITICAL_SECTION*>((*st)[0]));
            static_cast<void>(K32::InvokeLeaveCriticalSectionWhenCallbackReturns(inst, static_cast<CRITICAL_SECTION*>((*st)[0])));
        }
        CbNt::Testing::ChildOutcomeTracker tpVerify;
        if ((*st)[1] != nullptr && ::WaitForSingleObject(static_cast<HANDLE>((*st)[1]), 5000U) == WAIT_OBJECT_0)
        {
            tpVerify.VerifyVoid(K32::InvokeReleaseMutexWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[1])), "ReleaseMutexWhenCallbackReturns");
        }
        if ((*st)[2] != nullptr) tpVerify.VerifyVoid(K32::InvokeReleaseSemaphoreWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[2]), 1U), "ReleaseSemaphoreWhenCallbackReturns");
        if ((*st)[3] != nullptr) tpVerify.VerifyVoid(K32::InvokeSetEventWhenCallbackReturns(inst, static_cast<HANDLE>((*st)[3])), "SetEventWhenCallbackReturns");
    }
    static void __stdcall TpDisassocCb(PTP_CALLBACK_INSTANCE inst, void* ctx) noexcept
    {
        static_cast<void>(K32::InvokeDisassociateCurrentThreadFromCallback(inst));
        if (ctx != nullptr) static_cast<void>(::SetEvent(static_cast<HANDLE>(ctx)));
    }
    static void __stdcall TpFreeLibCb(PTP_CALLBACK_INSTANCE inst, void* mod) noexcept
    {
        if (mod != nullptr) static_cast<void>(K32::InvokeFreeLibraryWhenCallbackReturns(inst, static_cast<HMODULE>(mod)));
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
    CbNt::Testing::ChildOutcomeTracker excVerify;
    excVerify.VerifyVoid(K32::InvokeRtlRaiseException(rec), "RtlRaiseException");
}

__declspec(noinline) void CallK32DelayLoadFailureHook() noexcept
{
    ::CbNt::Testing::ExpectPtrNull(K32::InvokeDelayLoadFailureHook("cbnt_none.dll", "NoFn"), "DelayLoadFailureHook");
}

__declspec(noinline) void CallK32ResolveDelayLoadedApi(void* desc) noexcept
{
    ::CbNt::Testing::ExpectValEq(K32::InvokeResolveDelayLoadedAPI(::GetModuleHandleW(nullptr), desc, 0U, 0U, nullptr, nullptr), 0ULL, "ResolveDelayLoadedAPI");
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
    ::CbNt::Testing::ExpectBoolFlag(K32::InvokeBasepGetAppCompatData(L"Z:\\cbnt_none.exe", nullptr, &acU32, nullptr, nullptr, nullptr, nullptr, 0, nullptr, 0, &acOutP, &acOutSz, &acFus, &acLay, nullptr), "BasepGetAppCompatData");
}
__declspec(noinline) void CallK32Basep2() noexcept
{
    std::int32_t elF = 0; std::uint32_t acU32 = 0U; std::int64_t acI64 = 0LL; void* acOutP = nullptr;
    ::CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBasepQueryAppCompat(nullptr, 0, 0, 0U, nullptr, nullptr, 0U, 0U, &acOutP, &elF, &acOutP, &acU32, &acU32, &acI64, &acU32, nullptr, &acI64, &acU32), "BasepQueryAppCompat");
}
__declspec(noinline) void CallK32Basep3() noexcept
{
    void* acOutP = nullptr;
    ::CbNt::Testing::ExpectHrOk(K32::InvokeBasepGetPackagedAppInfoForFile(nullptr, nullptr, 0, &acOutP), "BasepGetPackagedAppInfoForFile");
    EXPECT_EQ(acOutP, nullptr);
}
__declspec(noinline) void CallK32Basep4() noexcept
{
    std::array<std::uint64_t, 8> sxsUtil{};
    ::CbNt::Testing::ExpectNtErr(K32::InvokeBasepConstructSxsCreateProcessMessage(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, sxsUtil.data()), "BasepConstructSxsCreateProcessMessage[null]");
    ::CbNt::Testing::ExpectNtOk(K32::InvokeBasepReleaseSxsCreateProcessUtilityStruct(sxsUtil.data()), "BasepReleaseSxsCreateProcessUtilityStruct");
}
__declspec(noinline) void CallK32Basep5() noexcept
{
    std::int32_t elF = 0; std::uint32_t acU32 = 0U; std::uint64_t acFus = 0ULL;
    ::CbNt::Testing::ExpectBoolFalse(K32::InvokeBasepProcessInvalidImage(0, nullptr, nullptr, nullptr, nullptr, nullptr, &elF, &acU32, nullptr, nullptr, nullptr, 0U, nullptr, &elF, nullptr, nullptr, nullptr, &acU32, &elF, &acU32, &acFus), "BasepProcessInvalidImage");
}
__declspec(noinline) void CallK32Basep6() noexcept
{
    void* envOut = nullptr;
    ::CbNt::Testing::ExpectNtIn(K32::InvokeBasepAppContainerEnvironmentExtension(nullptr, nullptr, &envOut), { static_cast<std::int32_t>(0xC0000001U) }, "BasepAppContainerEnvironmentExtension");
    ::CbNt::Testing::ExpectNtIn(K32::InvokeBasepAllocateActivationContextActivationBlock(0, 0U, 0U, 0U), { static_cast<std::int32_t>(0xC00000F2U) }, "BasepAllocateActivationContextActivationBlock");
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
    CbNt::Testing::ChildOutcomeTracker childVerify;
    // 1. Console global operations (isolated child!)
    childVerify.VerifyBoolFlag(K32::InvokeFreeConsole(), "InvokeFreeConsole");
    childVerify.VerifyBoolFlag(K32::InvokeAllocConsole(), "InvokeAllocConsole");
    ALLOC_CONSOLE_OPTIONS allocOpts{};
    allocOpts.mode = ALLOC_CONSOLE_MODE_NO_WINDOW;
    ALLOC_CONSOLE_RESULT allocRes = ALLOC_CONSOLE_RESULT_NO_CONSOLE;
    childVerify.VerifyBoolFlag(K32::InvokeAllocConsoleWithOptions(&allocOpts, &allocRes), "InvokeAllocConsoleWithOptions");
    childVerify.VerifyBoolFlag(K32::InvokeAttachConsole(0xFFFFFFFFU), "InvokeAttachConsole");
    HANDLE hCon = K32::InvokeCreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr).value_or(INVALID_HANDLE_VALUE);
    HANDLE hConUse = (hCon != INVALID_HANDLE_VALUE && hCon != nullptr) ? hCon : nullptr;
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleActiveScreenBuffer(hConUse), "InvokeSetConsoleActiveScreenBuffer");
    CONSOLE_CURSOR_INFO cci{ 10U, FALSE };
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleCursorInfo(hConUse, &cci), "InvokeSetConsoleCursorInfo");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleCursorPosition(hConUse, COORD{ 0, 0 }), "InvokeSetConsoleCursorPosition");
    COORD dmOut{};
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleDisplayMode(hConUse, 0U, &dmOut), "InvokeSetConsoleDisplayMode");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleMode(hConUse, 0U), "InvokeSetConsoleMode");
    CONSOLE_SCREEN_BUFFER_INFOEX csbi{};
    csbi.cbSize = sizeof(csbi);
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleScreenBufferInfoEx(hConUse, &csbi), "InvokeSetConsoleScreenBufferInfoEx");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleScreenBufferSize(hConUse, COORD{ 80, 25 }), "InvokeSetConsoleScreenBufferSize");
    const auto colored = K32::InvokeSetConsoleTextAttribute(hConUse, 7U);
    const DWORD colorError = ::GetLastError();
    if (hConUse != nullptr)
    {
        childVerify.VerifyBoolTrue(colored, "SetConsoleTextAttribute[screen]");
    }
    else
    {
        childVerify.VerifyBoolFalse(colored, "SetConsoleTextAttribute[unattached]");
        childVerify.VerifyCond(colorError == ERROR_INVALID_HANDLE, "SetConsoleTextAttribute[last error]");
    }
    SMALL_RECT sr{ 0, 0, 10, 10 };
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleWindowInfo(hConUse, TRUE, &sr), "InvokeSetConsoleWindowInfo");
    if (hConUse != nullptr) ::CloseHandle(hConUse);

    CONSOLE_HISTORY_INFO chi{ sizeof(chi), 0U, 0U, 0U };
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleHistoryInfo(&chi), "InvokeSetConsoleHistoryInfo");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleCP(CP_UTF8), "InvokeSetConsoleCP");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleOutputCP(CP_UTF8), "InvokeSetConsoleOutputCP");
    childVerify.VerifyBoolTrue(K32::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&K32Callbacks::CtrlHandler), 1), "InvokeSetConsoleCtrlHandler[add]");
    childVerify.VerifyBoolTrue(K32::InvokeSetConsoleCtrlHandler(std::bit_cast<void*>(&K32Callbacks::CtrlHandler), 0), "InvokeSetConsoleCtrlHandler[remove]");
    childVerify.VerifyBoolTrue(K32::InvokeSetConsoleInputExeNameA("cbnt.exe"), "InvokeSetConsoleInputExeNameA");
    std::array<std::uint16_t, 16> exeU16{ L'c', L'b', L'n', L't', L'.', L'e', L'x', L'e', 0U };
    childVerify.VerifyBoolTrue(K32::InvokeSetConsoleInputExeNameW(exeU16.data()), "InvokeSetConsoleInputExeNameW");
    char numCmdA[] = "cbnt.exe";
    wchar_t numCmdW[] = L"cbnt.exe";
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleNumberOfCommandsA(8U, numCmdA), "InvokeSetConsoleNumberOfCommandsA");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleNumberOfCommandsW(8U, numCmdW), "InvokeSetConsoleNumberOfCommandsW");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleTitleA("CBNT_K32"), "InvokeSetConsoleTitleA");
    childVerify.VerifyBoolFlag(K32::InvokeSetConsoleTitleW(L"CBNT_K32"), "InvokeSetConsoleTitleW");
    childVerify.VerifyHrErr(K32::InvokeSetLastConsoleEventActive(), "InvokeSetLastConsoleEventActive");
    childVerify.VerifyBoolFlag(K32::InvokeGenerateConsoleCtrlEvent(0xFFFFU, 0xFFFFFFFFU), "InvokeGenerateConsoleCtrlEvent");
    { const auto cp = K32::InvokeGetConsoleCP(); childVerify.VerifyCond(cp.has_value() && *cp <= 65001U && *cp == ::GetConsoleCP(), "InvokeGetConsoleCP"); }
    { const auto cp = K32::InvokeGetConsoleOutputCP(); childVerify.VerifyCond(cp.has_value() && *cp <= 65001U && *cp == ::GetConsoleOutputCP(), "InvokeGetConsoleOutputCP"); }
    { const auto cw = K32::InvokeGetConsoleWindow(); childVerify.VerifyCond(cw.has_value() && *cw == ::GetConsoleWindow(), "InvokeGetConsoleWindow"); }
    { const auto ch = K32::InvokeGetConsoleInputWaitHandle(); childVerify.VerifyCond(ch.has_value() && *ch != INVALID_HANDLE_VALUE && (std::bit_cast<std::uintptr_t>(*ch) & 3U) == 0U, "InvokeGetConsoleInputWaitHandle"); }
    std::array<std::uint32_t, 4> conPids{};
    { const auto pl = K32::InvokeGetConsoleProcessList(conPids.data(), 4U); childVerify.VerifyCond(pl.has_value() && *pl <= 4096U, "InvokeGetConsoleProcessList"); }
    { const auto al = K32::InvokeGetConsoleAliasExesLengthA(); childVerify.VerifyCond(al.has_value() && *al < 0x100000U, "InvokeGetConsoleAliasExesLengthA"); }
    { const auto al = K32::InvokeGetConsoleAliasExesLengthW(); childVerify.VerifyCond(al.has_value() && *al < 0x100000U, "InvokeGetConsoleAliasExesLengthW"); }
    std::array<char, 512> alA{};
    std::array<wchar_t, 256> alW{};
    { const auto ae = K32::InvokeGetConsoleAliasExesA(alA.data(), 64U); childVerify.VerifyCond(ae.has_value() && *ae <= 64U, "InvokeGetConsoleAliasExesA"); }
    { const auto ae = K32::InvokeGetConsoleAliasExesW(alW.data(), 64U); childVerify.VerifyCond(ae.has_value() && *ae <= 128U, "InvokeGetConsoleAliasExesW"); }
    childVerify.VerifyBoolFlag(K32::InvokeGetConsoleInputExeNameW(64U, alA.data()), "InvokeGetConsoleInputExeNameW");
    childVerify.VerifyBoolFalse(K32::InvokeConsoleMenuControl(0U, 0U, 0U), "InvokeConsoleMenuControl[null]");
    std::uint64_t dibOut = 0ULL;
    childVerify.VerifyBoolFalse(K32::InvokeInvalidateConsoleDIBits(0U, &dibOut), "InvokeInvalidateConsoleDIBits[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleCursor(0U, 0U), "InvokeSetConsoleCursor[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleCursorMode(0U, 0, 0), "InvokeSetConsoleCursorMode[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleFont(0U, 0), "InvokeSetConsoleFont[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleHardwareState(0U, 0, 0), "InvokeSetConsoleHardwareState[null]");
    childVerify.VerifyValIn(K32::InvokeSetConsoleIcon(0U), { 0ULL, 1ULL }, "InvokeSetConsoleIcon");
    childVerify.VerifyValIn(K32::InvokeSetConsoleKeyShortcuts(0, 0, 0U, 0), { 0ULL, 1ULL }, "InvokeSetConsoleKeyShortcuts");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleLocalEUDC(0U, 0, 0, 0U), "InvokeSetConsoleLocalEUDC[null]");
    childVerify.VerifyValIn(K32::InvokeSetConsoleMaximumWindowSize(0U, 0U), { 0ULL, 1ULL }, "InvokeSetConsoleMaximumWindowSize");
    childVerify.VerifyValIn(K32::InvokeSetConsoleMenuClose(0), { 0ULL, 1ULL }, "InvokeSetConsoleMenuClose");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsoleNlsMode(0U, 0), "InvokeSetConsoleNlsMode[null]");
    childVerify.VerifyValIn(K32::InvokeSetConsoleOS2OemFormat(0), { 0ULL, 1ULL }, "InvokeSetConsoleOS2OemFormat");
    childVerify.VerifyBoolFalse(K32::InvokeSetConsolePalette(0U, 0U, 0), "InvokeSetConsolePalette[null]");
    { const auto rShow = K32::InvokeShowConsoleCursor(0U, 0); childVerify.VerifyCond(rShow.has_value() && (*rShow <= 2ULL || *rShow == 0xFFFFFFFFULL || *rShow == 0xFFFFFFFFFFFFFFFFULL), "InvokeShowConsoleCursor[null]"); }
    childVerify.VerifyBoolFalse(K32::InvokeRegisterConsoleOS2(0), "InvokeRegisterConsoleOS2[zero]");
    childVerify.VerifyBoolFalse(K32::InvokeUnregisterConsoleIME(), "InvokeUnregisterConsoleIME[unsupported]");
    std::uint32_t vdmOut = 0U;
    std::uint64_t vdmQ1 = 0ULL, vdmQ2 = 0ULL;
    childVerify.VerifyBoolFalse(K32::InvokeRegisterConsoleVDM(0, 0U, 0U, 0U, 0, &vdmOut, &vdmQ1, 0, &vdmQ2), "InvokeRegisterConsoleVDM[zero]");
    childVerify.VerifyBoolFlag(K32::InvokeWriteConsoleInputVDMA(0U, 0U, 0, &vdmOut), "InvokeWriteConsoleInputVDMA");
    childVerify.VerifyBoolFlag(K32::InvokeWriteConsoleInputVDMW(0U, 0U, 0, &vdmOut), "InvokeWriteConsoleInputVDMW");
    HANDLE hOpenCon = K32::InvokeOpenConsoleW(L"CONOUT$", GENERIC_READ, 0, FILE_SHARE_READ | FILE_SHARE_WRITE).value_or(INVALID_HANDLE_VALUE);
    if (hOpenCon != INVALID_HANDLE_VALUE && hOpenCon != nullptr) ::CloseHandle(hOpenCon);
    childVerify.VerifyEq(K32::InvokeOpenConsoleW(L"\\\\.\\CBNT_NONEXISTENT_CONSOLE", GENERIC_READ, 0, FILE_SHARE_READ), INVALID_HANDLE_VALUE, "InvokeOpenConsoleW[invalid]");
    HANDLE hOpenConStub = K32::InvokeOpenConsoleWStub(L"CONOUT$", GENERIC_READ, 0, FILE_SHARE_READ | FILE_SHARE_WRITE).value_or(INVALID_HANDLE_VALUE);
    if (hOpenConStub != INVALID_HANDLE_VALUE && hOpenConStub != nullptr) ::CloseHandle(hOpenConStub);
    childVerify.VerifyEq(K32::InvokeOpenConsoleWStub(L"\\\\.\\CBNT_NONEXISTENT_CONSOLE", GENERIC_READ, 0, FILE_SHARE_READ), INVALID_HANDLE_VALUE, "InvokeOpenConsoleWStub[invalid]");

    // 2. Process-global settings (DLL dirs, Env, FileApis, DEP, SearchPath, AppRestart/Recovery, WER, Thread/Proc, PowerReq, ExecutionState, AppCompat, VDM, WOW)
    if (void* dllCookie = K32::InvokeAddDllDirectory(L"C:\\Windows\\System32").value_or(nullptr); dllCookie != nullptr)
    {
        childVerify.VerifyBoolTrue(K32::InvokeRemoveDllDirectory(dllCookie), "InvokeRemoveDllDirectory");
    }
    childVerify.VerifyBoolTrue(K32::InvokeSetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS), "InvokeSetDefaultDllDirectories");
    childVerify.VerifyBoolTrue(K32::InvokeSetDllDirectoryA(""), "InvokeSetDllDirectoryA");
    childVerify.VerifyBoolTrue(K32::InvokeSetSearchPathMode(BASE_SEARCH_PATH_ENABLE_SAFE_SEARCHMODE), "InvokeSetSearchPathMode");
    childVerify.VerifyVoid(K32::InvokeSetFileApisToOEM(), "InvokeSetFileApisToOEM");
    childVerify.VerifyWin32Err(K32::InvokeSetHandleCount(64U), "InvokeSetHandleCount");
    childVerify.VerifyVoid(K32::InvokeLoadAppInitDlls(), "InvokeLoadAppInitDlls");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessDEPPolicy(0U), "InvokeSetProcessDEPPolicy");
    char envA[] = "CBNT_K32A=1\0";
    wchar_t envW[] = L"CBNT_K32W=1\0";
    childVerify.VerifyValIn(K32::InvokeSetEnvironmentStringsA(envA), { 0ULL, 1ULL }, "InvokeSetEnvironmentStringsA");
    childVerify.VerifyBoolFlag(K32::InvokeSetEnvironmentStringsW(envW), "InvokeSetEnvironmentStringsW");
    childVerify.VerifyEq(K32::InvokeRegDisablePredefinedCacheEx(), ERROR_SUCCESS, "InvokeRegDisablePredefinedCacheEx");

    childVerify.VerifyHrOk(K32::InvokeRegisterApplicationRestart(L"/cbnt", 0U), "InvokeRegisterApplicationRestart");
    childVerify.VerifyHrOk(K32::InvokeRegisterApplicationRecoveryCallback(std::bit_cast<void*>(&K32Callbacks::AppRecoveryCb), nullptr, 5000U, 0U), "InvokeRegisterApplicationRecoveryCallback");
    childVerify.VerifyVoid(K32::InvokeApplicationRecoveryFinished(TRUE), "InvokeApplicationRecoveryFinished");
    std::array<wchar_t, 64> restCmd{};
    std::uint32_t restCch = 64U, restFl = 0U;
    childVerify.VerifyHrOk(K32::InvokeGetApplicationRestartSettings(::GetCurrentProcess(), restCmd.data(), &restCch, &restFl), "InvokeGetApplicationRestartSettings");
    restCch = 64U;
    childVerify.VerifyHrOk(K32::InvokeGetApplicationRestartSettingsWorker(::GetCurrentProcess(), restCmd.data(), &restCch, &restFl), "InvokeGetApplicationRestartSettingsWorker");
    void* recCb = nullptr; void* recP = nullptr;
    std::uint32_t recPing = 0U, recFl = 0U;
    std::uint64_t recQ = 0ULL;
    childVerify.VerifyHrOk(K32::InvokeGetApplicationRecoveryCallback(::GetCurrentProcess(), &recCb, &recP, &recPing, &recFl), "InvokeGetApplicationRecoveryCallback[live]");
    childVerify.VerifyHrErr(K32::InvokeGetApplicationRecoveryCallback(nullptr, &recCb, &recP, &recPing, &recFl), "InvokeGetApplicationRecoveryCallback[null]");
    childVerify.VerifyHrOk(K32::InvokeGetApplicationRecoveryCallbackWorker(::GetCurrentProcess(), &recCb, &recQ, &recPing, &recFl), "InvokeGetApplicationRecoveryCallbackWorker");
    childVerify.VerifyHrOk(K32::InvokeUnregisterApplicationRecoveryCallback(), "InvokeUnregisterApplicationRecoveryCallback");
    childVerify.VerifyHrOk(K32::InvokeUnregisterApplicationRestart(), "InvokeUnregisterApplicationRestart");

    std::uint32_t werFl = 0U;
    childVerify.VerifyHrOk(K32::InvokeWerGetFlagsWorker(::GetCurrentProcess(), &werFl), "InvokeWerGetFlagsWorker");
    childVerify.VerifyHrOk(K32::InvokeWerSetFlagsWorker(werFl), "InvokeWerSetFlagsWorker");
    childVerify.VerifyHrErr(K32::InvokeWerRegisterAdditionalProcess(0U, 0U), "InvokeWerRegisterAdditionalProcess[zero_pid]");
    childVerify.VerifyHrErr(K32::InvokeWerUnregisterAdditionalProcess(0U), "InvokeWerUnregisterAdditionalProcess[zero_pid]");
    childVerify.VerifyHrOk(K32::InvokeWerRegisterAppLocalDump(L"CbntK32Dump"), "InvokeWerRegisterAppLocalDump");
    childVerify.VerifyHrOk(K32::InvokeWerUnregisterAppLocalDump(), "InvokeWerUnregisterAppLocalDump");
    std::array<std::uint8_t, 16> werBlock{};
    childVerify.VerifyHrOk(K32::InvokeWerRegisterMemoryBlockWorker(std::bit_cast<std::uintptr_t>(werBlock.data()), 16U), "InvokeWerRegisterMemoryBlockWorker");
    childVerify.VerifyHrOk(K32::InvokeWerUnregisterMemoryBlockWorker(std::bit_cast<std::uintptr_t>(werBlock.data())), "InvokeWerUnregisterMemoryBlockWorker");
    childVerify.VerifyHrOk(K32::InvokeWerRegisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr), "InvokeWerRegisterRuntimeExceptionModule");
    childVerify.VerifyHrOk(K32::InvokeWerUnregisterRuntimeExceptionModule(L"Z:\\cbnt_none.dll", nullptr), "InvokeWerUnregisterRuntimeExceptionModule");
    childVerify.VerifyStatusZeroOrNeg(K32::InvokeWerUnregisterRuntimeExceptionModuleWorker(0U, 0U), "InvokeWerUnregisterRuntimeExceptionModuleWorker");
    std::array<std::int32_t, 1024> werDbg{};
    childVerify.VerifyStatusZeroOrNeg(K32::InvokeWerpGetDebugger(::GetCurrentProcess(), werDbg.data()), "InvokeWerpGetDebugger");
    childVerify.VerifyHrOk(K32::InvokeRegisterApplicationRecoveryCallback(std::bit_cast<void*>(&K32Callbacks::RecoveryCb), nullptr, 0U, 0U), "InvokeRegisterApplicationRecoveryCallback");
    childVerify.VerifyHrOk(K32::InvokeWerpInitiateRemoteRecovery(nullptr), "InvokeWerpInitiateRemoteRecovery");
    childVerify.VerifyHrOk(K32::InvokeUnregisterApplicationRecoveryCallback(), "InvokeUnregisterApplicationRecoveryCallback");
    childVerify.VerifyHrErr(K32::InvokeWerpLaunchAeDebug(nullptr, nullptr, 0U, nullptr, 0U), "InvokeWerpLaunchAeDebug[null]");

    if (void* badMem = K32::InvokeRegisterBadMemoryNotification(std::bit_cast<void*>(&K32Callbacks::BadMemCb)).value_or(nullptr); badMem != nullptr)
    {
        childVerify.VerifyBoolFlag(K32::InvokeUnregisterBadMemoryNotification(badMem), "InvokeUnregisterBadMemoryNotification");
    }
    if (K32::InvokeAddSecureMemoryCacheCallback(std::bit_cast<void*>(&K32Callbacks::SecureMemCb)).value_or(0) != 0)
    {
        childVerify.VerifyBoolFlag(K32::InvokeRemoveSecureMemoryCacheCallback(std::bit_cast<void*>(&K32Callbacks::SecureMemCb)), "InvokeRemoveSecureMemoryCacheCallback");
    }
    const auto vehCookie = K32::InvokeAddVectoredExceptionHandler(0U, std::bit_cast<void*>(&K32Callbacks::VehHandler));
    childVerify.VerifyNonNull(vehCookie, "InvokeAddVectoredExceptionHandler");
    if (vehCookie.has_value() && *vehCookie != nullptr)
    {
        childVerify.VerifyCond(::RemoveVectoredExceptionHandler(*vehCookie) != 0U, "RemoveVectoredExceptionHandler[cleanup]");
    }
    const auto vchCookie = K32::InvokeAddVectoredContinueHandler(0U, std::bit_cast<void*>(&K32Callbacks::VehHandler));
    childVerify.VerifyNonNull(vchCookie, "InvokeAddVectoredContinueHandler");
    if (vchCookie.has_value() && *vchCookie != nullptr)
    {
        childVerify.VerifyCond(::RemoveVectoredContinueHandler(*vchCookie) != 0U, "RemoveVectoredContinueHandler[cleanup]");
    }
    void* prevUef = K32::InvokeSetUnhandledExceptionFilter(std::bit_cast<void*>(&K32Callbacks::UnhandledFilter)).value_or(nullptr);
    EXCEPTION_RECORD excRec{}; excRec.ExceptionCode = 0xE0CB0004U;
    CONTEXT excCtx{};
    EXCEPTION_POINTERS excPtrs{ &excRec, &excCtx };
    childVerify.VerifyValIn(K32::InvokeUnhandledExceptionFilter(&excPtrs), { 0ULL, 1ULL, 2ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeUnhandledExceptionFilter");
    { const auto uf = K32::InvokeSetUnhandledExceptionFilter(prevUef); childVerify.VerifyCond(uf.has_value() && std::bit_cast<std::uintptr_t>(*uf) != static_cast<std::uintptr_t>(-1), "InvokeSetUnhandledExceptionFilter"); }

    HANDLE hSelf = ::GetCurrentProcess();
    std::uintptr_t pAff = 0U, sAff = 0U;
    if (K32::InvokeGetProcessAffinityMask(hSelf, &pAff, &sAff).value_or(0) != 0 && pAff != 0U)
    {
        childVerify.VerifyBoolFlag(K32::InvokeSetProcessAffinityMask(hSelf, pAff), "InvokeSetProcessAffinityMask");
        { const auto am = K32::InvokeSetThreadAffinityMask(::GetCurrentThread(), pAff); childVerify.VerifyCond(am.has_value() && *am != 0U, "InvokeSetThreadAffinityMask"); }
    }
    childVerify.VerifyBoolTrue(K32::InvokeSetProcessAffinityUpdateMode(hSelf, 0U), "InvokeSetProcessAffinityUpdateMode[live]");
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessAffinityUpdateMode(hSelf, 2U), "InvokeSetProcessAffinityUpdateMode[invalid]");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessPriorityBoost(hSelf, FALSE), "InvokeSetProcessPriorityBoost");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessDefaultCpuSets(hSelf, nullptr, 0U), "InvokeSetProcessDefaultCpuSets");
    childVerify.VerifyBoolTrue(K32::InvokeSetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U), "InvokeSetProcessDefaultCpuSetMasks[live]");
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessDefaultCpuSetMasks(nullptr, nullptr, 0U), "InvokeSetProcessDefaultCpuSetMasks[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessDynamicEHContinuationTargets(nullptr, 0U, nullptr), "InvokeSetProcessDynamicEHContinuationTargets[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessDynamicEnforcedCetCompatibleRanges(nullptr, 0U, nullptr), "InvokeSetProcessDynamicEnforcedCetCompatibleRanges[null]");
    std::uint32_t piDummy = 0U;
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessInformation(nullptr, 0U, &piDummy, sizeof(piDummy)), "InvokeSetProcessInformation[null]");
    childVerify.VerifyBoolFalse(K32::InvokeSetProcessMitigationPolicy(0xFFFFU, &piDummy, sizeof(piDummy)), "InvokeSetProcessMitigationPolicy[invalid]");
    std::uint32_t sLvl = 0x280U, sFl = 0U;
    childVerify.VerifyBoolFlag(K32::InvokeGetProcessShutdownParameters(&sLvl, &sFl), "InvokeGetProcessShutdownParameters");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessShutdownParameters(sLvl, sFl), "InvokeSetProcessShutdownParameters");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessWorkingSetSize(nullptr, 0U, 0U), "InvokeSetProcessWorkingSetSize");
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessWorkingSetSizeEx(nullptr, 0U, 0U, 0U), "InvokeSetProcessWorkingSetSizeEx");
    childVerify.VerifyBoolFlag(K32::InvokeEnableProcessOptionalXStateFeatures(0ULL), "InvokeEnableProcessOptionalXStateFeatures");
    std::uint32_t numLangs = 0U;
    childVerify.VerifyBoolFlag(K32::InvokeSetProcessPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs), "InvokeSetProcessPreferredUILanguages");
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, L"", &numLangs), "InvokeSetThreadPreferredUILanguages");
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadLocale(::GetThreadLocale()), "InvokeSetThreadLocale");
    { const auto ul = K32::InvokeSetThreadUILanguage(0U); childVerify.VerifyCond(ul.has_value() && *ul != 0xFFFFU, "InvokeSetThreadUILanguage"); }
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadPriority(::GetCurrentThread(), ::GetThreadPriority(::GetCurrentThread())), "InvokeSetThreadPriority");
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadPriorityBoost(::GetCurrentThread(), FALSE), "InvokeSetThreadPriorityBoost");
    std::uint32_t stGuar = 0U;
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadStackGuarantee(&stGuar), "InvokeSetThreadStackGuarantee");
    PROCESSOR_NUMBER pn{}, prevPn{};
    childVerify.VerifyBoolTrue(K32::InvokeGetThreadIdealProcessorEx(::GetCurrentThread(), &pn), "InvokeGetThreadIdealProcessorEx[live]");
    childVerify.VerifyCond(pn.Group < 64U, "InvokeGetThreadIdealProcessorEx[group]");
    { const auto ip = K32::InvokeSetThreadIdealProcessor(::GetCurrentThread(), MAXIMUM_PROCESSORS); childVerify.VerifyCond(ip.has_value() && *ip < 64U, "InvokeSetThreadIdealProcessor"); }
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadIdealProcessorEx(::GetCurrentThread(), &pn, &prevPn), "InvokeSetThreadIdealProcessorEx");
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadInformation(nullptr, 0xFFFFU, &piDummy, sizeof(piDummy)), "InvokeSetThreadInformation");
    childVerify.VerifyBoolFlag(K32::InvokeSetThreadToken(nullptr, nullptr), "InvokeSetThreadToken");
    { const auto es = K32::InvokeSetThreadExecutionState(ES_CONTINUOUS); childVerify.VerifyCond(es.has_value() && (*es & ES_CONTINUOUS) != 0U, "InvokeSetThreadExecutionState"); }
    childVerify.VerifyBoolFalse(K32::InvokeRequestWakeupLatency(LT_DONT_CARE), "InvokeRequestWakeupLatency[unsupported]");
    REASON_CONTEXT pwrCtx{ POWER_REQUEST_CONTEXT_VERSION, POWER_REQUEST_CONTEXT_SIMPLE_STRING, {} };
    wchar_t pwrStr[] = L"CBNT";
    pwrCtx.Reason.SimpleReasonString = pwrStr;
    if (HANDLE hPwr = K32::InvokePowerCreateRequest(&pwrCtx).value_or(INVALID_HANDLE_VALUE); hPwr != INVALID_HANDLE_VALUE && hPwr != nullptr)
    {
        ::CloseHandle(hPwr);
    }
#if defined(_M_X64)
    childVerify.VerifyLowByteFalse(K32::InvokeWow64EnableWow64FsRedirection(1U), "InvokeWow64EnableWow64FsRedirection[x64]");
#else
    childVerify.VerifyLowByteTrue(K32::InvokeWow64EnableWow64FsRedirection(1U), "InvokeWow64EnableWow64FsRedirection[wow64]");
#endif
    childVerify.VerifyBoolFalse(K32::InvokeDebugSetProcessKillOnExit(TRUE), "InvokeDebugSetProcessKillOnExit[no_debug_obj]");
    GUID polG{ 0x11111111U, 0x2222U, 0x3333U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
    std::uintptr_t oldPol = 0U;
    ::SetLastError(0U);
    const auto rPol1 = K32::InvokeSetProtectedPolicy(&polG, 0x1234U, &oldPol);
    childVerify.VerifyNonZeroOrLastError(rPol1, "InvokeSetProtectedPolicy[set]");
    if (rPol1.has_value() && *rPol1 != 0)
    {
        std::uintptr_t oldPol2 = 0U;
        childVerify.VerifyBoolTrue(K32::InvokeSetProtectedPolicy(&polG, 0U, &oldPol2), "InvokeSetProtectedPolicy[restore]");
        childVerify.VerifyCond(oldPol2 == 0x1234U, "InvokeSetProtectedPolicy[roundtrip]");
    }
    void* oobeWait = nullptr;
    if (K32::InvokeRegisterWaitUntilOOBECompleted(std::bit_cast<void*>(&K32Callbacks::OobeCb), nullptr, &oobeWait).value_or(0) != 0 && oobeWait != nullptr)
    {
        childVerify.VerifyBoolTrue(K32::InvokeUnregisterWaitUntilOOBECompleted(oobeWait), "InvokeUnregisterWaitUntilOOBECompleted[live]");
    }
    else
    {
        childVerify.VerifyBoolFalse(K32::InvokeUnregisterWaitUntilOOBECompleted(nullptr), "InvokeUnregisterWaitUntilOOBECompleted[null]");
    }

    // AppCompat, VDM, WOW, Termsrv, ProfileMapping, Legacy helpers (isolated child!)
    childVerify.VerifyValIn(K32::InvokeBaseInitAppcompatCacheSupport(), { 0ULL, 1ULL }, "InvokeBaseInitAppcompatCacheSupport");
    childVerify.VerifyValIn(K32::InvokeBaseInitAppcompatCacheSupportWorker(), { 0ULL, 1ULL }, "InvokeBaseInitAppcompatCacheSupportWorker");
    childVerify.VerifyEq(K32::InvokeBaseIsAppcompatInfrastructureDisabled(), 0ULL, "InvokeBaseIsAppcompatInfrastructureDisabled");
    childVerify.VerifyEq(K32::InvokeBaseIsAppcompatInfrastructureDisabledWorker(), 0ULL, "InvokeBaseIsAppcompatInfrastructureDisabledWorker");
    childVerify.VerifyVoid(K32::InvokeBaseDumpAppcompatCache(), "InvokeBaseDumpAppcompatCache");
    childVerify.VerifyVoid(K32::InvokeBaseDumpAppcompatCacheWorker(), "InvokeBaseDumpAppcompatCacheWorker");
    {
        Fix::ScopedRestrictedThreadToken restrFlush;
        childVerify.VerifyBoolFalse(K32::InvokeBaseFlushAppcompatCache(), "InvokeBaseFlushAppcompatCache[low_il]");
        childVerify.VerifyBoolFalse(K32::InvokeBaseFlushAppcompatCacheWorker(), "InvokeBaseFlushAppcompatCacheWorker[low_il]");
    }
    childVerify.VerifyBoolFalse(K32::InvokeBaseCheckAppcompatCache(0U, 0U, 0U, 0U), "InvokeBaseCheckAppcompatCache[zero]");
    childVerify.VerifyBoolFalse(K32::InvokeBaseCheckAppcompatCacheWorker(0U, 0U, 0U, 0U), "InvokeBaseCheckAppcompatCacheWorker[zero]");
    childVerify.VerifyBoolFalse(K32::InvokeBaseCheckAppcompatCacheExWorker(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeBaseCheckAppcompatCacheExWorker[zero]");
    std::uint64_t acQ1 = 0ULL, acQ2 = 0ULL;
    childVerify.VerifyEq(K32::InvokeBaseReadAppCompatDataForProcessWorker(nullptr, &acQ1, &acQ2), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "InvokeBaseReadAppCompatDataForProcessWorker[null]");
    childVerify.VerifyVoid(K32::InvokeBaseFreeAppCompatDataForProcessWorker(nullptr), "InvokeBaseFreeAppCompatDataForProcessWorker");
    childVerify.VerifyBoolFlag(K32::InvokeBaseCleanupAppcompatCacheSupport(0U), "InvokeBaseCleanupAppcompatCacheSupport");
    childVerify.VerifyBoolTrue(K32::InvokeBaseCleanupAppcompatCacheSupportWorker(0U), "InvokeBaseCleanupAppcompatCacheSupportWorker");
    childVerify.VerifyHrOk(K32::InvokeBaseGenerateAppCompatData(0U, 0U, 0U, 0U, 0U, 0U), "InvokeBaseGenerateAppCompatData");
    childVerify.VerifyHrOk(K32::InvokeBaseQueryModuleData(0U, 0U, 0U, 0U, 0U, 0U, 0U), "InvokeBaseQueryModuleData");
    childVerify.VerifyHrOk(K32::InvokeBaseElevationPostProcessing(0, 0, nullptr), "InvokeBaseElevationPostProcessing");
    std::int32_t elF = 0, elRl = 0, elRe = 0;
    std::uint32_t elUf = 0U;
    std::array<std::uint32_t, 16> elBuf{};
    childVerify.VerifyHrOk(K32::InvokeBaseCheckElevation(nullptr, nullptr, L"Z:\\cbnt_none.exe", &elF, elBuf.data(), L"", elBuf.data(), 0U, nullptr, &elRl, &elRe, &elUf), "InvokeBaseCheckElevation");
    childVerify.VerifyHrOk(K32::InvokeBasepInitAppCompatData(0U, 0U, 0), "InvokeBasepInitAppCompatData");
    childVerify.VerifyVoid(K32::InvokeBasepFreeAppCompatData(nullptr, nullptr, nullptr), "InvokeBasepFreeAppCompatData");
    std::int64_t acI64 = 0LL;
    std::uint32_t acU32 = 0U;
    childVerify.VerifyNtOk(K32::InvokeBasepCheckAppCompat(nullptr, L"Z:\\cbnt_none.exe", &acI64, &acU32), "InvokeBasepCheckAppCompat[probe]");
    childVerify.VerifyNtOk(K32::InvokeBasepCheckAppCompat(nullptr, nullptr, &acI64, &acU32), "InvokeBasepCheckAppCompat[null]");
    RunK32UndocAppCompatAndSxsGuarded();
    std::array<std::uint64_t, 16> appxCtx{};
    childVerify.VerifyHrOk(K32::InvokeBasepPostSuccessAppXExtension(nullptr, std::bit_cast<std::uintptr_t>(appxCtx.data())), "InvokeBasepPostSuccessAppXExtension");
    if (void* appxHeapCtx = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 256U); appxHeapCtx != nullptr)
    {
        static_cast<void>(K32::InvokeBasepReleaseAppXContext(appxHeapCtx));
    }
    childVerify.VerifyVoid(K32::InvokeBasepFreeActivationContextActivationBlock(nullptr), "InvokeBasepFreeActivationContextActivationBlock");
    std::array<std::uintptr_t, 4> atiZero{};
    childVerify.VerifyHrOk(K32::InvokeBasepFreeActivationTokenInfo(std::bit_cast<std::uintptr_t>(atiZero.data())), "InvokeBasepFreeActivationTokenInfo");
    std::uint32_t sxsU = 0U;
    childVerify.VerifyValIn(K32::InvokeCreateActCtxWWorker(&sxsU), { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeCreateActCtxWWorker");
    std::uintptr_t actCookie = 0U;
    childVerify.VerifyBoolFlag(K32::InvokeActivateActCtxWorker(nullptr, &actCookie), "InvokeActivateActCtxWorker");
    childVerify.VerifyBoolFlag(K32::InvokeDeactivateActCtxWorker(0, 0U), "InvokeDeactivateActCtxWorker");
    childVerify.VerifyVoid(K32::InvokeReleaseActCtxWorker(nullptr), "InvokeReleaseActCtxWorker");
    childVerify.VerifyBoolFalse(K32::InvokeZombifyActCtx(nullptr), "InvokeZombifyActCtx[null]");
    std::array<std::uintptr_t, 4> vdmA{};
    std::array<std::uintptr_t, 4> vdmW{};
    childVerify.VerifyBoolFlag(K32::InvokeBaseDestroyVDMEnvironment(vdmA.data(), std::bit_cast<std::uintptr_t>(vdmW.data())), "InvokeBaseDestroyVDMEnvironment");
    childVerify.VerifyBoolFalse(K32::InvokeBaseUpdateVDMEntry(0, &acI64, 0, 0), "InvokeBaseUpdateVDMEntry[zero]");
    childVerify.VerifyStatusZeroOrNeg(K32::InvokeExitVDM(0, 0), "InvokeExitVDM");
    childVerify.VerifyBoolFalse(K32::InvokeVDMConsoleOperation(0, &acI64), "InvokeVDMConsoleOperation[zero]");
    childVerify.VerifyBoolFalse(K32::InvokeVDMOperationStarted(0), "InvokeVDMOperationStarted[zero]");
    childVerify.VerifyValIn(K32::InvokeSetVDMCurrentDirectories(0U, nullptr), { 0ULL, 1ULL }, "InvokeSetVDMCurrentDirectories");
    wchar_t vdmCmdW[] = L"";
    childVerify.VerifyBoolFalse(K32::InvokeNtVdm64CreateProcessInternalW(0U, L"Z:\\cbnt16.exe", vdmCmdW, 0U, 0U, 0, 0, 0U, 0U, 0U, 0U, 0U), "InvokeNtVdm64CreateProcessInternalW[missing]");
    {
        Fix::ScopedAutoCloseModalHook vdmModal;
        struct VdmUstr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
        wchar_t exe16W[] = L"cbnt16.exe";
        VdmUstr exe16Us{ static_cast<std::uint16_t>(sizeof(exe16W) - sizeof(wchar_t)), static_cast<std::uint16_t>(sizeof(exe16W)), exe16W };
        childVerify.VerifyVoid(K32::InvokeRaiseInvalid16BitExeError(std::bit_cast<std::uint16_t*>(&exe16Us)), "InvokeRaiseInvalid16BitExeError");
    }
    { const auto rCmd = K32::InvokeCmdBatNotification(0); childVerify.VerifyCond(rCmd.has_value() && *rCmd >= 0, "InvokeCmdBatNotification"); }
    static_cast<void>(K32::InvokeRegisterWaitForInputIdle(nullptr));
    childVerify.VerifyVoid(K32::InvokeRegisterWowBaseHandlers(nullptr), "InvokeRegisterWowBaseHandlers");
    childVerify.VerifyNtErr(K32::InvokeRegisterWowExec(0U), "InvokeRegisterWowExec[zero]");
    void* utThunk = nullptr;
    childVerify.VerifyBoolFalse(K32::InvokeUTRegister(nullptr, nullptr, nullptr, nullptr, &utThunk, nullptr, nullptr), "InvokeUTRegister[null]");
    childVerify.VerifyVoid(K32::InvokeUTUnRegister(0U), "InvokeUTUnRegister");
    childVerify.VerifyBoolTrue(K32::InvokeOpenProfileUserMapping(), "InvokeOpenProfileUserMapping");
    childVerify.VerifyBoolTrue(K32::InvokeCloseProfileUserMapping(), "InvokeCloseProfileUserMapping");
    childVerify.VerifyValIn(K32::InvokeTermsrvAppInstallMode(), { 0ULL, 1ULL }, "InvokeTermsrvAppInstallMode");
    childVerify.VerifyValIn(K32::InvokeSetTermsrvAppInstallMode(0), { 0ULL, 1ULL }, "InvokeSetTermsrvAppInstallMode");
    const auto misaligned = K32::Invoke_misaligned_access(0U, 0U);
#if defined(_M_IX86)
    childVerify.VerifyCond(!misaligned && misaligned.error().code == CbNt::LoadErrorCode::ExportNotFound &&
        misaligned.error().win32Error == ERROR_PROC_NOT_FOUND, "__misaligned_access[absent on Win32]");
#else
    childVerify.VerifyVoid(misaligned, "__misaligned_access[x64]");
#endif
    return childVerify.ExitCode();
}

int ChildWave5K32DebugBreak() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeDebugBreak()); return 0; }
int ChildWave5K32FatalA() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); Fix::ScopedAutoCloseModalHook hook; static_cast<void>(K32::InvokeFatalAppExitA(0U, "CbntK32A")); return 77; }
int ChildWave5K32FatalW() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); Fix::ScopedAutoCloseModalHook hook; static_cast<void>(K32::InvokeFatalAppExitW(0U, L"CbntK32W")); return 77; }
int ChildWave5K32Ctrl() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); ::CbNt::Testing::ExpectValEq(K32::InvokeCtrlRoutine(0), 0U, "CtrlRoutine"); return 0; }
int ChildWave5K32DeactPv() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeDeactivatePackageVirtualizationContext(0U)); return 0; }
int ChildWave5K32RelPv() { ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX); static_cast<void>(K32::InvokeReleasePackageVirtualizationContext(nullptr)); return 0; }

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
    CbNt::Testing::ExpectValEq(K32::InvokeRemoveDirectory2A(dA.c_str(), 0U), 0ULL, "InvokeRemoveDirectory2A");
    HANDLE hD2W = K32::InvokeCreateDirectory2W(dW.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE, 0U, nullptr).value_or(INVALID_HANDLE_VALUE);
    if (hD2W != INVALID_HANDLE_VALUE && hD2W != nullptr) ::CloseHandle(hD2W);
    CbNt::Testing::ExpectValEq(K32::InvokeRemoveDirectory2W(dW.c_str(), 0U), 0ULL, "InvokeRemoveDirectory2W");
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
    CbNt::Testing::ExpectBoolTrue(K32::InvokeLZStart(), "InvokeLZStart");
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
        CbNt::Testing::ExpectValIn(K32::InvokeLZInit(hLzA), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeLZInit");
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
    CbNt::Testing::ExpectValIn(K32::InvokeLZCopy(-1, -1), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeLZCopy");
    CbNt::Testing::ExpectValIn(K32::InvokeCopyLZFile(-1, -1), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeCopyLZFile");
    EXPECT_TRUE(K32::InvokeLZDone().has_value());

    // BackupReadEx / BackupWriteEx negative-handle boundaries + Move/Delete + PrivateProfile INI
    std::uint32_t bkDone = 0U;
    void* bkCtx = nullptr;
    std::array<std::uint8_t, 32> bkBuf{};
    CbNt::Testing::ExpectBoolTrue(K32::InvokeBackupReadEx(INVALID_HANDLE_VALUE, 1, bkBuf.data(), 32U, &bkDone, &bkCtx), "InvokeBackupReadEx");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeBackupWriteEx(INVALID_HANDLE_VALUE, 1, bkBuf.data(), 32U, &bkDone, &bkCtx), "InvokeBackupWriteEx");
    EXPECT_NE(K32::InvokeMoveFileWithProgressA(f1A.c_str(), f2A.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeMoveFileWithProgressW(f2W.c_str(), f1W.c_str(), nullptr, nullptr, MOVEFILE_REPLACE_EXISTING).value_or(0), 0);
    EXPECT_NE(K32::InvokeDeleteFileW(f1W.c_str()).value_or(0), 0);
    CbNt::Testing::ExpectValEq(K32::InvokeDeleteFile2A(f2A.c_str(), 0U), 0ULL, "InvokeDeleteFile2A");
    CbNt::Testing::ExpectValEq(K32::InvokeDeleteFile2W(f2W.c_str(), 0U), 0ULL, "InvokeDeleteFile2W");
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
    CbNt::Testing::ExpectValEq(K32::InvokeCreateSymbolicLinkA("Z:\\cbnt_sym", "Z:\\cbnt_tgt", 0U), 0ULL, "InvokeCreateSymbolicLinkA");
    CbNt::Testing::ExpectValEq(K32::InvokeCreateSymbolicLinkW(L"Z:\\cbnt_sym", L"Z:\\cbnt_tgt", 0U), 0ULL, "InvokeCreateSymbolicLinkW");
    CbNt::Testing::ExpectValEq(K32::InvokeCreateSymbolicLinkTransactedA("Z:\\cbnt_sym", "Z:\\cbnt_tgt", 0U, INVALID_HANDLE_VALUE), 0ULL, "InvokeCreateSymbolicLinkTransactedA");
    CbNt::Testing::ExpectValEq(K32::InvokeCreateSymbolicLinkTransactedW(L"Z:\\cbnt_sym", L"Z:\\cbnt_tgt", 0U, INVALID_HANDLE_VALUE), 0ULL, "InvokeCreateSymbolicLinkTransactedW");
    CbNt::Testing::ExpectValNe(K32::InvokeDuplicateEncryptionInfoFileExt(0U, 0U, 0U, 0U, 0U), 0ULL, "InvokeDuplicateEncryptionInfoFileExt");
    EXPECT_EQ(K32::InvokeReadDirectoryChangesW(INVALID_HANDLE_VALUE, bkBuf.data(), 32U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &bkDone, nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeReadDirectoryChangesExW(INVALID_HANDLE_VALUE, bkBuf.data(), 32U, 0, FILE_NOTIFY_CHANGE_FILE_NAME, &bkDone, nullptr, nullptr, 1U).value_or(1), 0);

    std::array<char, MAX_PATH> volA{};
    std::array<wchar_t, MAX_PATH> volW{};
    EXPECT_NE(K32::InvokeGetVolumeNameForVolumeMountPointA("C:\\", volA.data(), MAX_PATH).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetVolumeNameForVolumeMountPointW(L"C:\\", volW.data(), MAX_PATH).value_or(0), 0);
    HANDLE hVmpA = K32::InvokeFindFirstVolumeMountPointA(volA.data(), volA.data(), MAX_PATH).value_or(INVALID_HANDLE_VALUE);
    if (hVmpA != INVALID_HANDLE_VALUE)
    {
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeFindNextVolumeMountPointA(hVmpA, volA.data(), MAX_PATH), "InvokeFindNextVolumeMountPointA");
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
        ::SetLastError(0U);
        CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeFindNextVolumeMountPointW(hVmpW, volW.data(), MAX_PATH), "InvokeFindNextVolumeMountPointW");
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
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingRegisterBuffers(hIoRing, 0U, nullptr, 1U), "InvokeBuildIoRingRegisterBuffers");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingRegisterFileHandles(hIoRing, 0U, nullptr, 2U), "InvokeBuildIoRingRegisterFileHandles");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingReadFile(hIoRing, hRef, bRef, 16U, 0ULL, 3U, 0U), "InvokeBuildIoRingReadFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingWriteFile(hIoRing, hRef, bRef, 16U, 0ULL, 0U, 4U, 0U), "InvokeBuildIoRingWriteFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingFlushFile(hIoRing, hRef, 0U, 5U, 0U), "InvokeBuildIoRingFlushFile");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingReadFileScatter(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 6U, 0U), "InvokeBuildIoRingReadFileScatter");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingWriteFileGather(hIoRing, hRef, 0U, segArr.data(), 0U, 0ULL, 0U, 7U, 0U), "InvokeBuildIoRingWriteFileGather");
        CbNt::Testing::ExpectStatusZeroOrNeg(K32::InvokeBuildIoRingCancelRequest(hIoRing, hRef, 3U, 8U), "InvokeBuildIoRingCancelRequest");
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
    { const auto gc = K32::InvokeGlobalCompact(0U); ASSERT_TRUE(gc.has_value()) << "InvokeGlobalCompact"; EXPECT_NE(*gc, static_cast<std::size_t>(-1)); EXPECT_EQ(*gc & 7U, 0U); }
    { const auto lc = K32::InvokeLocalCompact(0U); ASSERT_TRUE(lc.has_value()) << "InvokeLocalCompact"; EXPECT_NE(*lc, static_cast<std::size_t>(-1)); EXPECT_EQ(*lc & 7U, 0U); }
    HLOCAL hLoc = K32::InvokeLocalAlloc(LMEM_FIXED, 32U).value_or(nullptr);
    ASSERT_NE(hLoc, nullptr);
    { const auto ls = K32::InvokeLocalShrink(hLoc, 16U); ASSERT_TRUE(ls.has_value()) << "InvokeLocalShrink"; EXPECT_NE(*ls, static_cast<std::size_t>(-1)); EXPECT_EQ(*ls & 7U, 0U); }
    ::LocalFree(hLoc);
    if (K32::InvokeHeapLock(::GetProcessHeap()).value_or(0) != 0) ::HeapUnlock(::GetProcessHeap());
    std::uintptr_t nP = 0U, pA = 0U;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeAllocateUserPhysicalPages(hSelf, &nP, &pA), "InvokeAllocateUserPhysicalPages");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeAllocateUserPhysicalPagesNuma(hSelf, &nP, &pA, 0U), "InvokeAllocateUserPhysicalPagesNuma");
    CbNt::Testing::ExpectValEq(K32::InvokeFreeUserPhysicalPages(hSelf, &nP, &pA), 0ULL, "InvokeFreeUserPhysicalPages");

    HANDLE hSnapTh = K32::InvokeCreateToolhelp32Snapshot(TH32CS_SNAPHEAPLIST, ::GetCurrentProcessId()).value_or(INVALID_HANDLE_VALUE);
    if (hSnapTh != INVALID_HANDLE_VALUE)
    {
        HEAPLIST32 hl{ sizeof(hl) };
        if (::Heap32ListFirst(hSnapTh, &hl) != 0)
        {
            HEAPENTRY32 he{ sizeof(he) };
            CbNt::Testing::ExpectBoolTrue(K32::InvokeHeap32First(&he, hl.th32ProcessID, hl.th32HeapID), "InvokeHeap32First");
        }
        ::CloseHandle(hSnapTh);
    }

    CbNt::Testing::ExpectValEq(K32::InvokeIsEnclaveTypeSupported(0xFFFFFFFFU), 0ULL, "InvokeIsEnclaveTypeSupported");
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
        CbNt::Testing::ExpectValEq(K32::InvokePssFreeSnapshot(hSelf, hPssDup), 0ULL, "InvokePssFreeSnapshot");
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
    CbNt::Testing::ExpectValNe(K32::InvokePssWalkSnapshot(hPss, 0U, hM, pssBuf.data(), static_cast<std::uint32_t>(pssBuf.size())), 0ULL, "InvokePssWalkSnapshot");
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
    CbNt::Testing::ExpectValEq(K32::InvokeInitializeProcThreadAttributeList(nullptr, 1U, 0U, &ptSz), 0ULL, "InvokeInitializeProcThreadAttributeList");
    std::vector<std::uint8_t> ptBuf(ptSz > 0U ? ptSz : 64U);
    if (K32::InvokeInitializeProcThreadAttributeList(ptBuf.data(), 1U, 0U, &ptSz).value_or(0) != 0)
    {
        std::uint64_t mitVal = 0ULL;
        CbNt::Testing::ExpectBoolTrue(K32::InvokeUpdateProcThreadAttribute(std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(ptBuf.data()), 0U, 0x00020007U, &mitVal, sizeof(mitVal), nullptr, nullptr), "InvokeUpdateProcThreadAttribute");
        std::atomic<std::uint32_t> r2Ran{ 0U };
        HANDLE hT2b = K32::InvokeCreateRemoteThreadEx(hSelf, nullptr, 0U, std::bit_cast<void*>(&K32Callbacks::SimpleReturn41), &r2Ran, 0U, nullptr, &tid2).value_or(nullptr);
        ASSERT_NE(hT2b, nullptr);
        ::WaitForSingleObject(hT2b, 5000U);
        ::CloseHandle(hT2b);
        EXPECT_TRUE(K32::InvokeDeleteProcThreadAttributeList(std::bit_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(ptBuf.data())).has_value());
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
        CbNt::Testing::ExpectBoolTrue(K32::InvokeSetThreadContext(hT3, &thCtx), "InvokeSetThreadContext");
        alignas(16) CONTEXT thCopy{};
        thCopy.ContextFlags = CONTEXT_CONTROL;
        CbNt::Testing::ExpectHrOk(K32::InvokeCopyContext(&thCopy, CONTEXT_CONTROL, &thCtx), "InvokeCopyContext");
        CbNt::Testing::ExpectBoolTrue(K32::InvokeSetXStateFeaturesMask(&thCopy, 0ULL), "InvokeSetXStateFeaturesMask");
    }
    CbNt::Testing::ExpectValNe(K32::InvokeWow64SuspendThread(hT3), 0ULL, "InvokeWow64SuspendThread");
    CbNt::Testing::ExpectValEq(K32::InvokeWow64SetThreadContext(hT3, nullptr), 0ULL, "InvokeWow64SetThreadContext");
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
        ::SetLastError(0U);
        const auto rUrw = K32::InvokeUnregisterWait(hRw1);
        ASSERT_TRUE(rUrw.has_value());
        const DWORD urwGle = ::GetLastError();
        EXPECT_TRUE(*rUrw != 0 || urwGle == static_cast<DWORD>(ERROR_IO_PENDING)) << "InvokeUnregisterWait gle=" << urwGle;
        if (*rUrw == 0) ::Sleep(25U);
    }
    HANDLE hRw2 = K32::InvokeRegisterWaitForSingleObjectEx(rwSrc.Get(), std::bit_cast<void*>(&K32Callbacks::WaitCb), rwDone.Get(), 1000U, WT_EXECUTEONLYONCE).value_or(nullptr);
    if (hRw2 != nullptr) CbNt::Testing::ExpectBoolTrue(K32::InvokeUnregisterWaitEx(hRw2, INVALID_HANDLE_VALUE), "InvokeUnregisterWaitEx");

    SRWLOCK srw{};
    EXPECT_TRUE(K32::InvokeInitializeSRWLock(&srw).has_value());
    EXPECT_NE(K32::InvokeTryAcquireSRWLockExclusive(&srw).value_or(std::uint8_t{ 0U }), 0U);
    ::ReleaseSRWLockExclusive(&srw);
    EXPECT_TRUE(K32::InvokeAcquireSRWLockExclusive(&srw).has_value());
    ::ReleaseSRWLockExclusive(&srw);

    CRITICAL_SECTION cs1{}, cs2{};
    CbNt::Testing::ExpectVoidOk(K32::InvokeInitializeCriticalSection(&cs1), "InvokeInitializeCriticalSection");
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
    CbNt::Testing::ExpectValIn(K32::InvokeSwitchToThread(), { 0ULL, 1ULL }, "InvokeSwitchToThread");

    const std::uint32_t tlsIdx = K32::InvokeTlsAlloc().value_or(TLS_OUT_OF_INDEXES);
    ASSERT_NE(tlsIdx, TLS_OUT_OF_INDEXES);
    EXPECT_NE(K32::InvokeTlsSetValue(tlsIdx, &apcCnt).value_or(0), 0);
    EXPECT_EQ(K32::InvokeTlsGetValue2(tlsIdx).value_or(nullptr), &apcCnt);
    ::TlsFree(tlsIdx);

    const std::uint32_t flsIdx = K32::InvokeFlsAlloc(std::bit_cast<void*>(&K32Callbacks::FlsDtor)).value_or(FLS_OUT_OF_INDEXES);
    ASSERT_NE(flsIdx, FLS_OUT_OF_INDEXES);
    EXPECT_NE(K32::InvokeFlsSetValue(flsIdx, &apcCnt).value_or(0), 0);
    CbNt::Testing::ExpectValNe(K32::InvokeFlsGetValue2(flsIdx), 0ULL, "InvokeFlsGetValue2");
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
    CbNt::Testing::ExpectValEq(K32::InvokeCreateJobSet(0U, nullptr, 0U), 0ULL, "InvokeCreateJobSet");
    EXPECT_TRUE(K32::InvokeFreeMemoryJobObject(nullptr).has_value());

    // Threadpool full lifecycle (Pool, CleanupGroup, Timer, Wait, Io, TrySubmit, *WhenCallbackReturns!)
    PTP_POOL hPool = K32::InvokeCreateThreadpool(nullptr).value_or(nullptr);
    ASSERT_NE(hPool, nullptr);
    TP_POOL_STACK_INFORMATION tpsi{ 0U, 0U };
    CbNt::Testing::ExpectBoolTrue(K32::InvokeSetThreadpoolStackInformation(hPool, &tpsi), "InvokeSetThreadpoolStackInformation");
    EXPECT_TRUE(K32::InvokeSetThreadpoolThreadMaximum(hPool, 4U).has_value());
    PTP_CLEANUP_GROUP hCg = K32::InvokeCreateThreadpoolCleanupGroup().value_or(nullptr);
    ASSERT_NE(hCg, nullptr);
    TP_CALLBACK_ENVIRON cbEnv{};
    ::InitializeThreadpoolEnvironment(&cbEnv);
    ::SetThreadpoolCallbackPool(&cbEnv, static_cast<PTP_POOL>(hPool));
    ::SetThreadpoolCallbackCleanupGroup(&cbEnv, static_cast<PTP_CLEANUP_GROUP>(hCg), nullptr);

    PTP_TIMER tpT = K32::InvokeCreateThreadpoolTimer(std::bit_cast<void*>(&K32Callbacks::TpTimerCb), nullptr, &cbEnv).value_or(nullptr);
    if (tpT != nullptr)
    {
        FILETIME ftFar{ 0xFFFFFFFFU, 0xFFFFFFFFU };
        EXPECT_TRUE(K32::InvokeSetThreadpoolTimer(tpT, &ftFar, 0U, 0U).has_value());
        CbNt::Testing::ExpectBoolTrue(K32::InvokeIsThreadpoolTimerSet(tpT), "InvokeIsThreadpoolTimerSet");
        CbNt::Testing::ExpectBoolTrue(K32::InvokeSetThreadpoolTimerEx(tpT, nullptr, 0U, 0U), "InvokeSetThreadpoolTimerEx");
        EXPECT_TRUE(K32::InvokeCloseThreadpoolTimer(tpT).has_value());
    }
    PTP_WAIT tpW = K32::InvokeCreateThreadpoolWait(std::bit_cast<void*>(&K32Callbacks::TpWaitCb), nullptr, &cbEnv).value_or(nullptr);
    if (tpW != nullptr)
    {
        EXPECT_TRUE(K32::InvokeSetThreadpoolWait(tpW, nullptr, nullptr).has_value());
        CbNt::Testing::ExpectValEq(K32::InvokeSetThreadpoolWaitEx(tpW, nullptr, nullptr, nullptr), 0ULL, "InvokeSetThreadpoolWaitEx");
        EXPECT_TRUE(K32::InvokeCloseThreadpoolWait(tpW).has_value());
    }
    HANDLE hIoFile = ::CreateFileW(tempDir.ChildPath(L"tp_io.bin").c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_FLAG_OVERLAPPED, nullptr);
    if (hIoFile != INVALID_HANDLE_VALUE)
    {
        PTP_IO tpIo = K32::InvokeCreateThreadpoolIo(hIoFile, std::bit_cast<void*>(&K32Callbacks::TpIoCb), nullptr, &cbEnv).value_or(nullptr);
        if (tpIo != nullptr)
        {
            EXPECT_TRUE(K32::InvokeStartThreadpoolIo(tpIo).has_value());
            EXPECT_TRUE(K32::InvokeCancelThreadpoolIo(tpIo).has_value());
            EXPECT_TRUE(K32::InvokeWaitForThreadpoolIoCallbacks(tpIo, TRUE).has_value());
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
    EXPECT_TRUE(K32::InvokeCloseThreadpoolCleanupGroupMembers(hCg, FALSE, nullptr).has_value());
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
    CbNt::Testing::ExpectValEq(K32::InvokeCreateUmsCompletionList(&umsList), 0ULL, "InvokeCreateUmsCompletionList");
    CbNt::Testing::ExpectValEq(K32::InvokeDeleteUmsCompletionList(umsList), 0ULL, "InvokeDeleteUmsCompletionList");
    void* umsCtx = nullptr;
    CbNt::Testing::ExpectValEq(K32::InvokeCreateUmsThreadContext(&umsCtx), 0ULL, "InvokeCreateUmsThreadContext");
    CbNt::Testing::ExpectValEq(K32::InvokeDeleteUmsThreadContext(umsCtx), 0ULL, "InvokeDeleteUmsThreadContext");
    void* umsItem = nullptr;
    CbNt::Testing::ExpectValEq(K32::InvokeDequeueUmsCompletionListItems(nullptr, 0U, &umsItem), 0ULL, "InvokeDequeueUmsCompletionListItems");
    HANDLE umsEv = nullptr;
    CbNt::Testing::ExpectValEq(K32::InvokeGetUmsCompletionListEvent(nullptr, &umsEv), 0ULL, "InvokeGetUmsCompletionListEvent");
    CbNt::Testing::ExpectPtrNull(K32::InvokeGetCurrentUmsThread(), "InvokeGetCurrentUmsThread");
    CbNt::Testing::ExpectPtrNull(K32::InvokeGetNextUmsListItem(nullptr), "InvokeGetNextUmsListItem");
    std::array<std::uint8_t, 32> umsInfo{};
    std::uint32_t umsRet = 0U;
    CbNt::Testing::ExpectValEq(K32::InvokeGetUmsSystemThreadInformation(::GetCurrentThread(), umsInfo.data()), 0ULL, "InvokeGetUmsSystemThreadInformation");
    CbNt::Testing::ExpectValEq(K32::InvokeQueryUmsThreadInformation(nullptr, 0U, umsInfo.data(), 32U, &umsRet), 0ULL, "InvokeQueryUmsThreadInformation");
    CbNt::Testing::ExpectValEq(K32::InvokeSetUmsThreadInformation(nullptr, 0U, umsInfo.data(), 32U), 0ULL, "InvokeSetUmsThreadInformation");
    CbNt::Testing::ExpectValEq(K32::InvokeEnterUmsSchedulingMode(nullptr), 0ULL, "InvokeEnterUmsSchedulingMode");
    CbNt::Testing::ExpectValEq(K32::InvokeExecuteUmsThread(nullptr), 0ULL, "InvokeExecuteUmsThread");
    CbNt::Testing::ExpectValEq(K32::InvokeUmsThreadYield(nullptr), 0ULL, "InvokeUmsThreadYield");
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
        CbNt::Testing::ExpectPtrNull(K32::InvokeRtlVirtualUnwind(0U, imgBase, vuCtx1.Rip, realRf, &vuCtx1, &hDat, &estF, nullptr), "InvokeRtlVirtualUnwind");
        alignas(16) CONTEXT vuCtx2 = vuCtx;
        std::uint8_t machUnw = 0U;
        std::uint64_t loL = 0ULL, hiL = 0ULL;
        CbNt::Testing::ExpectValEq(K32::InvokeRtlVirtualUnwind2(0U, imgBase, vuCtx2.Rip, realRf, &vuCtx2, &machUnw, &hDat, &estF, nullptr, &loL, &hiL, nullptr, 0U), 0ULL, "InvokeRtlVirtualUnwind2");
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
        CbNt::Testing::ExpectWin32Err(K32::InvokeRegLoadMUIStringA(hCurU, "CbntNone", sA.data(), 32U, &cb, 0U, nullptr), "InvokeRegLoadMUIStringA");
        CbNt::Testing::ExpectWin32Err(K32::InvokeRegLoadMUIStringW(hCurU, L"CbntNone", sW.data(), 32U, &cb, 0U, nullptr), "InvokeRegLoadMUIStringW");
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
    CbNt::Testing::ExpectBoolTrue(K32::InvokeK32EnumPageFilesA(std::bit_cast<void*>(&K32Callbacks::EnumPageFileA), nullptr), "InvokeK32EnumPageFilesA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeK32EnumPageFilesW(std::bit_cast<void*>(&K32Callbacks::EnumPageFileW), nullptr), "InvokeK32EnumPageFilesW");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeK32InitializeProcessForWsWatch(hSelf), "InvokeK32InitializeProcessForWsWatch");
    std::array<std::uintptr_t, 64> wsB{};
    constexpr std::uint32_t kWsBufBytes = static_cast<std::uint32_t>(wsB.size() * sizeof(std::uintptr_t));
    std::uint32_t wsCb = kWsBufBytes;
    CbNt::Testing::ExpectBoolFlag(K32::InvokeK32GetWsChanges(hSelf, wsB.data(), kWsBufBytes), "InvokeK32GetWsChanges");
    CbNt::Testing::ExpectBoolFlag(K32::InvokeK32GetWsChangesEx(hSelf, wsB.data(), &wsCb), "InvokeK32GetWsChangesEx");
    CbNt::Testing::ExpectValEq(K32::InvokeK32QueryWorkingSet(hSelf, wsB.data(), kWsBufBytes), 0ULL, "InvokeK32QueryWorkingSet");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeK32QueryWorkingSetEx(hSelf, wsB.data(), kWsBufBytes), "InvokeK32QueryWorkingSetEx");
    EXPECT_NE(K32::InvokeK32EmptyWorkingSet(hSelf).value_or(0), 0);

    // Resources
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceTypesA(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeA), 0), 0ULL, "InvokeEnumResourceTypesA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceTypesW(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeW), 0), 0ULL, "InvokeEnumResourceTypesW");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceTypesExA(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceTypesExA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceTypesExW(hK32, std::bit_cast<void*>(&K32Callbacks::EnumResTypeW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceTypesExW");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceNamesA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameA), 0), 0ULL, "InvokeEnumResourceNamesA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceNamesW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameW), 0), 0ULL, "InvokeEnumResourceNamesW");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceNamesExA(hK32, MAKEINTRESOURCEA(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceNamesExA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceNamesExW(hK32, MAKEINTRESOURCEW(16), std::bit_cast<void*>(&K32Callbacks::EnumResNameW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceNamesExW");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceLanguagesA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangA), 0), 0ULL, "InvokeEnumResourceLanguagesA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceLanguagesW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangW), 0), 0ULL, "InvokeEnumResourceLanguagesW");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceLanguagesExA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangA), 0, 0U, 0U), 0ULL, "InvokeEnumResourceLanguagesExA");
    CbNt::Testing::ExpectValEq(K32::InvokeEnumResourceLanguagesExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), std::bit_cast<void*>(&K32Callbacks::EnumResLangW), 0, 0U, 0U), 0ULL, "InvokeEnumResourceLanguagesExW");
    EXCEPTION_RECORD roRec{};
    roRec.ExceptionCode = STATUS_ACCESS_VIOLATION;
    roRec.NumberParameters = 2U;
    std::uint32_t roDummy = 0U;
    roRec.ExceptionInformation[0] = 1U;
    roRec.ExceptionInformation[1] = std::bit_cast<ULONG_PTR>(&roDummy);
    EXCEPTION_POINTERS roPtrs{ &roRec, nullptr };
    CbNt::Testing::ExpectValEq(K32::InvokeCheckForReadOnlyResource(std::bit_cast<std::uint64_t*>(&roPtrs), 0), 0ULL, "InvokeCheckForReadOnlyResource");

    // Process / Thread / System / NUMA / Time / Comm / Atoms / NLS / Env / Path queries
    EXPECT_NE(K32::InvokeGetCommandLineA().value_or(nullptr), nullptr);
    EXPECT_NE(K32::InvokeGetCommandLineW().value_or(nullptr), nullptr);
    std::uint32_t cnSz = MAX_PATH;
    EXPECT_NE(K32::InvokeGetComputerNameA(sA.data(), &cnSz).value_or(0), 0);
    cnSz = MAX_PATH;
    CbNt::Testing::ExpectValEq(K32::InvokeEnumerateLocalComputerNamesA(0U, 0, sA.data(), &cnSz), 0ULL, "InvokeEnumerateLocalComputerNamesA");
    cnSz = MAX_PATH;
    CbNt::Testing::ExpectValEq(K32::InvokeEnumerateLocalComputerNamesW(0U, 0, sW.data(), &cnSz), 0ULL, "InvokeEnumerateLocalComputerNamesW");
    EXPECT_GT(K32::InvokeGetCurrentDirectoryA(MAX_PATH, sA.data()).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetSystemDirectoryA(sA.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetSystemDirectoryW(sW.data(), MAX_PATH).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetWindowsDirectoryA(sA.data(), MAX_PATH).value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(K32::InvokeTermsrvGetWindowsDirectoryA(sA.data(), MAX_PATH), 0ULL, "InvokeTermsrvGetWindowsDirectoryA");
    CbNt::Testing::ExpectValEq(K32::InvokeTermsrvGetWindowsDirectoryW(sW.data(), MAX_PATH), 0ULL, "InvokeTermsrvGetWindowsDirectoryW");
    if (void* e0 = K32::InvokeGetEnvironmentStrings().value_or(nullptr); e0 != nullptr) EXPECT_NE(K32::InvokeFreeEnvironmentStringsA(static_cast<char*>(e0)).value_or(0), 0);
    if (char* eA = K32::InvokeGetEnvironmentStringsA().value_or(nullptr); eA != nullptr) EXPECT_NE(K32::InvokeFreeEnvironmentStringsA(eA).value_or(0), 0);
    EXPECT_GT(K32::InvokeGetEnvironmentVariableA("SystemRoot", sA.data(), MAX_PATH).value_or(0U), 0U);
    CbNt::Testing::ExpectBoolTrue(K32::InvokeNeedCurrentDirectoryForExePathA("cmd.exe"), "InvokeNeedCurrentDirectoryForExePathA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeNeedCurrentDirectoryForExePathW(L"cmd.exe"), "InvokeNeedCurrentDirectoryForExePathW");
    { const auto pn = K32::InvokeGetCurrentProcessorNumber(); ASSERT_TRUE(pn.has_value()) << "InvokeGetCurrentProcessorNumber"; EXPECT_GE(*pn, 0); EXPECT_LT(*pn, 1024); }
    PROCESSOR_NUMBER pn{};
    EXPECT_TRUE(K32::InvokeGetCurrentProcessorNumberEx(&pn).has_value());
    EXPECT_GT(K32::InvokeGetMaximumProcessorCount(0U).value_or(0U), 0U);
    EXPECT_GT(K32::InvokeGetMaximumProcessorGroupCount().value_or(std::uint16_t{ 0U }), 0U);
    EXPECT_EQ(K32::InvokeGetCurrentThread().value_or(nullptr), ::GetCurrentThread());
    EXPECT_EQ(K32::InvokeGetCurrentThreadId().value_or(0U), ::GetCurrentThreadId());
    std::uintptr_t stkLo = 0U, stkHi = 0U;
    EXPECT_TRUE(K32::InvokeGetCurrentThreadStackLimits(&stkLo, &stkHi).has_value());
    EXPECT_LT(stkLo, stkHi);
    CbNt::Testing::ExpectValNe(K32::InvokeGetStdHandle(STD_OUTPUT_HANDLE), 0ULL, "InvokeGetStdHandle");
    CbNt::Testing::ExpectValNe(K32::InvokeGetTickCount(), 0ULL, "InvokeGetTickCount");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetComPlusPackageInstallStatus(), "InvokeGetComPlusPackageInstallStatus");
    CbNt::Testing::ExpectValEq(K32::InvokeCeipIsOptedIn(), 0ULL, "InvokeCeipIsOptedIn");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeWTSGetActiveConsoleSessionId(), "InvokeWTSGetActiveConsoleSessionId");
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
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetProcessDEPPolicy(hSelf, &depFl, &depPerm), "InvokeGetProcessDEPPolicy");
    PROCESS_MITIGATION_DEP_POLICY depPol{};
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetProcessMitigationPolicy(hSelf, ProcessDEPPolicy, &depPol, sizeof(depPol)), "InvokeGetProcessMitigationPolicy");
    EXPECT_NE(K32::InvokeGetProcessWorkingSetSize(hSelf, &minWs, &maxWs).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetProcessWorkingSetSizeEx(hSelf, &minWs, &maxWs, &wsFl).value_or(0), 0);
    EXPECT_NE(K32::InvokeQueryProcessAffinityUpdateMode(hSelf, &affMode).value_or(0), 0);
    EXPECT_NE(K32::InvokeQueryFullProcessImageNameW(hSelf, 0U, sW.data(), &imgCch).value_or(0), 0);
    CbNt::Testing::ExpectValEq(K32::InvokeGetProcessGroupAffinity(hSelf, &grpCnt, nullptr), 0ULL, "InvokeGetProcessGroupAffinity");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetProcessDefaultCpuSets(hSelf, nullptr, 0U, &reqIds), "InvokeGetProcessDefaultCpuSets");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeGetProcessDefaultCpuSetMasks(hSelf, nullptr, 0U, &reqMasks), "InvokeGetProcessDefaultCpuSetMasks");
    CbNt::Testing::ExpectValEq(K32::InvokeGetSystemCpuSetInformation(nullptr, 0U, &sysCpuLen, hSelf, 0U), 0ULL, "InvokeGetSystemCpuSetInformation");
    STARTUPINFOA siA{ sizeof(siA) }; STARTUPINFOW siW{ sizeof(siW) };
    EXPECT_TRUE(K32::InvokeGetStartupInfoA(&siA).has_value());
    EXPECT_TRUE(K32::InvokeGetStartupInfoW(&siW).has_value());
    CbNt::Testing::ExpectValEq(K32::InvokeGetThreadErrorMode(), 0ULL, "InvokeGetThreadErrorMode");
    std::uint64_t numaMask = 0ULL;
    std::uint8_t numaNode = 0U;
    std::uint16_t numaNode16 = 0U, numaReq = 0U;
    EXPECT_NE(K32::InvokeGetNumaNodeProcessorMask(0U, &numaMask).value_or(0), 0);
    CbNt::Testing::ExpectValEq(K32::InvokeGetNumaNodeProcessorMask2(0U, nullptr, 0U, &numaReq), 0ULL, "InvokeGetNumaNodeProcessorMask2");
    EXPECT_NE(K32::InvokeGetNumaProcessorNode(0U, &numaNode).value_or(0), 0);
    EXPECT_NE(K32::InvokeGetNumaProcessorNodeEx(&pn, &numaNode16).value_or(0), 0);
    LARGE_INTEGER qpc{};
    EXPECT_NE(K32::InvokeQueryPerformanceCounter(&qpc).value_or(0), 0);
    std::uint64_t cyc = 0ULL;
    EXPECT_NE(K32::InvokeQueryProcessCycleTime(hSelf, &cyc).value_or(0), 0);
    std::uint32_t idleL = 0U;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeQueryIdleProcessorCycleTime(&idleL, nullptr), "InvokeQueryIdleProcessorCycleTime");
    idleL = 0U;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleL, nullptr), "InvokeQueryIdleProcessorCycleTimeEx");

    SYSTEMTIME sysT{};
    EXPECT_TRUE(K32::InvokeGetSystemTime(&sysT).has_value());
    EXPECT_TRUE(K32::InvokeGetSystemTimeAsFileTime(&ftC).has_value());
    TIME_ZONE_INFORMATION tzi{};
    CbNt::Testing::ExpectValIn(K32::InvokeGetTimeZoneInformation(&tzi), { 0ULL, 1ULL, 2ULL }, "InvokeGetTimeZoneInformation");
    EXPECT_NE(K32::InvokeGetTimeZoneInformationForYear(2026U, nullptr, &tzi).value_or(0), 0);
    EXPECT_NE(K32::InvokeLocalFileTimeToLocalSystemTime(nullptr, &ftC, &sysT).value_or(0), 0);
    EXPECT_NE(K32::InvokeLocalSystemTimeToLocalFileTime(nullptr, &sysT, &ftC).value_or(0), 0);
    std::uint32_t ta1 = 0U, ti1 = 0U; std::int32_t td1 = 0;
    EXPECT_NE(K32::InvokeGetSystemTimeAdjustment(&ta1, &ti1, &td1).value_or(0), 0);
    std::uint64_t bftOut = 0ULL;
    CbNt::Testing::ExpectValNe(K32::InvokeBaseFormatTimeOut(&bftOut, 100U), 0ULL, "InvokeBaseFormatTimeOut");
    std::array<std::uint8_t, 64> calDt{};
    CbNt::Testing::ExpectHrOk(K32::InvokeConvertSystemTimeToCalDateTime(std::bit_cast<std::uintptr_t>(&sysT), 1U, std::bit_cast<std::uintptr_t>(calDt.data())), "InvokeConvertSystemTimeToCalDateTime");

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
    CbNt::Testing::ExpectValEq(K32::InvokeGetDefaultCommConfigA("COM99", &cc, &ccSz), 0ULL, "InvokeGetDefaultCommConfigA");
    CbNt::Testing::ExpectValEq(K32::InvokeGetDefaultCommConfigW(L"COM99", &cc, &ccSz), 0ULL, "InvokeGetDefaultCommConfigW");
    EXPECT_EQ(K32::InvokeCommConfigDialogA("COM99", nullptr, nullptr).value_or(1), 0);
    EXPECT_EQ(K32::InvokeCommConfigDialogW(L"COM99", nullptr, nullptr).value_or(1), 0);

    EXPECT_NE(K32::InvokeGetUserDefaultLCID().value_or(0U), 0U);
    std::uint32_t nSysL = 0U, cchSysL = 0U;
    EXPECT_NE(K32::InvokeGetSystemPreferredUILanguages(MUI_LANGUAGE_NAME, &nSysL, nullptr, &cchSysL).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumLanguageGroupLocalesA(std::bit_cast<void*>(&K32Callbacks::EnumLangGrpLocA), LGRPID_WESTERN_EUROPE, 0U, 0), "InvokeEnumLanguageGroupLocalesA");
    CbNt::Testing::ExpectBoolTrue(K32::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&K32Callbacks::EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, 0), "InvokeEnumLanguageGroupLocalesW");
    std::uint32_t k32Loc = 0x0409U;
    std::uint32_t* k32LocNode = CbNt::Layers::KernelBase::InvokeNlsValidateLocale(&k32Loc, 0).value_or(nullptr);
    EXPECT_NE(K32::InvokeGetEraNameCountedString(4U /*CAL_TAIWAN*/, 0U, 0, 0U).value_or(nullptr), nullptr);
    CbNt::Testing::ExpectValEq(K32::InvokeGetDateFormatAWorker(k32LocNode, LOCALE_INVARIANT, 0U, nullptr, nullptr, sA.data(), 32), 0ULL, "InvokeGetDateFormatAWorker");
    CbNt::Testing::ExpectValNe(K32::InvokeGetDateFormatWWorker(k32LocNode, 0, nullptr, nullptr, sW.data(), 32, 0U), 0ULL, "InvokeGetDateFormatWWorker");
    CbNt::Testing::ExpectValEq(K32::InvokeGetTimeFormatAWorker(k32LocNode, LOCALE_INVARIANT, 0U, nullptr, nullptr, sA.data(), 32), 0ULL, "InvokeGetTimeFormatAWorker");
    CbNt::Testing::ExpectValNe(K32::InvokeGetTimeFormatWWorker(k32LocNode, 0, nullptr, nullptr, sW.data(), 32), 0ULL, "InvokeGetTimeFormatWWorker");
    std::uint32_t uiStat = 0U;
    CbNt::Testing::ExpectValEq(K32::InvokeNotifyUILanguageChange(0U, nullptr, nullptr, 0U, &uiStat), 0ULL, "InvokeNotifyUILanguageChange");
    CbNt::Testing::ExpectVoidOk(K32::InvokeSortCloseHandle(nullptr), "InvokeSortCloseHandle");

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
    CbNt::Testing::ExpectValNe(K32::InvokeGetApplicationUserModelId(hSelf, &amL, sW.data()), 0ULL, "InvokeGetApplicationUserModelId");
    amL = MAX_PATH;
    CbNt::Testing::ExpectValNe(K32::InvokeGetPackageFamilyName(hSelf, &amL, sW.data()), 0ULL, "InvokeGetPackageFamilyName");
    amL = MAX_PATH;
    CbNt::Testing::ExpectValNe(K32::InvokeGetPackageFullName(hSelf, &amL, sW.data()), 0ULL, "InvokeGetPackageFullName");
    amL = 0U;
    CbNt::Testing::ExpectValNe(K32::InvokeGetPackageId(hSelf, &amL, nullptr), 0ULL, "InvokeGetPackageId");
    CbNt::Testing::ExpectWin32Err(K32::InvokeClosePackageInfo(nullptr), "InvokeClosePackageInfo");
    CbNt::Testing::ExpectPtrNull(K32::InvokeOpenState(), "InvokeOpenState");
    CbNt::Testing::ExpectValEq(K32::InvokeOpenStateExplicit(0U, nullptr), 0ULL, "InvokeOpenStateExplicit");
    CbNt::Testing::ExpectValEq(K32::InvokeCloseState(nullptr), 0ULL, "InvokeCloseState");
    HANDLE pvCtx = nullptr;
    CbNt::Testing::ExpectHrErr(K32::InvokeCreatePackageVirtualizationContext(L"CbntNone", &pvCtx), "InvokeCreatePackageVirtualizationContext");
    std::uintptr_t pvCookie = 0U;
    CbNt::Testing::ExpectHrErr(K32::InvokeActivatePackageVirtualizationContext(nullptr, &pvCookie), "InvokeActivatePackageVirtualizationContext");
    CbNt::Testing::ExpectHrErr(K32::InvokeDuplicatePackageVirtualizationContext(nullptr, &pvCtx), "InvokeDuplicatePackageVirtualizationContext");
    std::uint32_t pvCnt = 0U;
    HANDLE* pvProcs = nullptr;
    CbNt::Testing::ExpectValEq(K32::InvokeGetProcessesInVirtualizationContext(L"CbntNone", &pvCnt, &pvProcs), 0ULL, "InvokeGetProcessesInVirtualizationContext");

    std::int32_t qEn = 0;
    CbNt::Testing::ExpectBoolTrue(K32::InvokeQuirkIsEnabledWorker(0), "InvokeQuirkIsEnabledWorker");
    CbNt::Testing::ExpectValEq(K32::InvokeQuirkIsEnabled2Worker(0U, hSelf, &qEn), 0ULL, "InvokeQuirkIsEnabled2Worker");
    CbNt::Testing::ExpectValEq(K32::InvokeQuirkIsEnabledForProcessWorker(hSelf, 0, &qEn), 0ULL, "InvokeQuirkIsEnabledForProcessWorker");
    CbNt::Testing::ExpectValEq(K32::InvokeQuirkIsEnabledForPackage2Worker(L"CbntNone", L"CbntQ", 0, 0ULL, &qEn), 0ULL, "InvokeQuirkIsEnabledForPackage2Worker");
    std::array<std::uintptr_t, 8> objAttr{};
    void* fmtObjAttrOut = nullptr;
    CbNt::Testing::ExpectValEq(K32::InvokeBaseFormatObjectAttributes(std::bit_cast<std::uintptr_t>(objAttr.data()), nullptr, nullptr, &fmtObjAttrOut), 0ULL, "InvokeBaseFormatObjectAttributes");
    struct LocalK32Ustr { std::uint16_t len; std::uint16_t maxLen; wchar_t* buf; };
    wchar_t ntPathW[] = L"\\Device\\Cbnt";
    LocalK32Ustr ntPathUs{ static_cast<std::uint16_t>(12U * sizeof(wchar_t)), static_cast<std::uint16_t>(13U * sizeof(wchar_t)), ntPathW };
    std::uint32_t cnOut = MAX_PATH;
    CbNt::Testing::ExpectValNe(K32::InvokeBasepGetComputerNameFromNtPath(&ntPathUs, nullptr, sW.data(), &cnOut), 0ULL, "InvokeBasepGetComputerNameFromNtPath");
    char* sessOutA = nullptr; wchar_t* sessOutW = nullptr;
    if (K32::InvokeDosPathToSessionPathA(0, "C:\\", &sessOutA).value_or(0) != 0 && sessOutA != nullptr) ::LocalFree(sessOutA);
    if (K32::InvokeDosPathToSessionPathW(0, L"C:\\", &sessOutW).value_or(0) != 0 && sessOutW != nullptr) ::LocalFree(sessOutW);

    EXPECT_EQ(TriggerK32DelayLoadHookSeh(), 0x505U);
    static_cast<void>(TriggerK32ResolveDelaySeh());
    EXPECT_TRUE(K32::InvokeRestoreLastError(ERROR_SUCCESS).has_value());
    EXPECT_TRUE(K32::InvokeOutputDebugStringA("").has_value());
    CbNt::Testing::ExpectValIn(K32::InvokeBeep(0U, 0U), { 0ULL, 1ULL }, "InvokeBeep");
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
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetComputerNameA("CBNT_DENY"), "InvokeSetComputerNameA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetComputerNameW(L"CBNT_DENY"), "InvokeSetComputerNameW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetComputerNameExA(0U, "CBNT_DENY"), "InvokeSetComputerNameExA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetComputerNameExW(0U, L"CBNT_DENY"), "InvokeSetComputerNameExW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetComputerNameEx2W(0U, 0U, L"CBNT_DENY"), "InvokeSetComputerNameEx2W");
            wchar_t compW[] = L"CBNT_DENY";
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetLocalPrimaryComputerNameA("CBNT_DENY", 0), "InvokeSetLocalPrimaryComputerNameA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetLocalPrimaryComputerNameW(compW, 0), "InvokeSetLocalPrimaryComputerNameW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeRemoveLocalAlternateComputerNameA("CBNT_DENY", 0), "InvokeRemoveLocalAlternateComputerNameA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeRemoveLocalAlternateComputerNameW(L"CBNT_DENY", 0), "InvokeRemoveLocalAlternateComputerNameW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetSystemTime(&sysT), "InvokeSetSystemTime");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetLocalTime(&sysT), "InvokeSetLocalTime");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetSystemTimeAdjustment(0U, TRUE), "InvokeSetSystemTimeAdjustment");
            TIME_ZONE_INFORMATION liveTzi{};
            ::GetTimeZoneInformation(&liveTzi);
            DYNAMIC_TIME_ZONE_INFORMATION liveDtzi{};
            ::GetDynamicTimeZoneInformation(&liveDtzi);
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetTimeZoneInformation(&liveTzi), "InvokeSetTimeZoneInformation");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetDynamicTimeZoneInformation(&liveDtzi), "InvokeSetDynamicTimeZoneInformation");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetSystemFileCacheSize(0U, 0U, 0U), "InvokeSetSystemFileCacheSize");
            CbNt::Testing::ExpectBoolFalse(K32::InvokeInstallELAMCertificateInfo(INVALID_HANDLE_VALUE), "InvokeInstallELAMCertificateInfo[invalid]");
            CbNt::Testing::ExpectBoolFalse(K32::InvokeSetCachedSigningLevel(nullptr, 0U, 0U, INVALID_HANDLE_VALUE), "InvokeSetCachedSigningLevel[invalid]");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeSetComPlusPackageInstallStatus(0), "InvokeSetComPlusPackageInstallStatus");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetFirmwareEnvironmentVariableA("CbntNone", "{00000000-0000-0000-0000-000000000000}", nullptr, 0U), "InvokeSetFirmwareEnvironmentVariableA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetFirmwareEnvironmentVariableW(L"CbntNone", L"{00000000-0000-0000-0000-000000000000}", nullptr, 0U), "InvokeSetFirmwareEnvironmentVariableW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetFirmwareEnvironmentVariableExA("CbntNone", "{00000000-0000-0000-0000-000000000000}", nullptr, 0U, 0U), "InvokeSetFirmwareEnvironmentVariableExA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetFirmwareEnvironmentVariableExW(L"CbntNone", L"{00000000-0000-0000-0000-000000000000}", nullptr, 0U, 0U), "InvokeSetFirmwareEnvironmentVariableExW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetVolumeLabelA("Z:\\", "CBNT"), "InvokeSetVolumeLabelA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetVolumeLabelW(L"Z:\\", L"CBNT"), "InvokeSetVolumeLabelW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetVolumeMountPointA("Z:\\cbnt\\", "\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"), "InvokeSetVolumeMountPointA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetVolumeMountPointW(L"Z:\\cbnt\\", L"\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"), "InvokeSetVolumeMountPointW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetVolumeMountPointWStub(L"Z:\\cbnt\\", L"\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\"), "InvokeSetVolumeMountPointWStub");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeDeleteVolumeMountPointA("Z:\\cbnt\\"), "InvokeDeleteVolumeMountPointA");
            CbNt::Testing::ExpectBoolFalse(K32::InvokeDeleteVolumeMountPointW(nullptr), "InvokeDeleteVolumeMountPointW[null]");
            CbNt::Testing::ExpectLowByteFalse(K32::InvokeNotifyMountMgr(L"", L"", 0), "InvokeNotifyMountMgr[empty]");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeDefineDosDeviceA(0U, "CbntDenyA", "\\??\\Z:\\cbnt"), "InvokeDefineDosDeviceA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeDefineDosDeviceW(0U, L"CbntDenyW", L"\\??\\Z:\\cbnt"), "InvokeDefineDosDeviceW");
            wchar_t partW[] = L"Z:\\cbnt";
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeReplacePartitionUnit(partW, partW, 0U), "InvokeReplacePartitionUnit");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetDefaultCommConfigA("COM99", &cc, sizeof(cc)), "InvokeSetDefaultCommConfigA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetDefaultCommConfigW(L"COM99", &cc, sizeof(cc)), "InvokeSetDefaultCommConfigW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetCalendarInfoA(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, ""), "InvokeSetCalendarInfoA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetCalendarInfoW(LOCALE_USER_DEFAULT, 1U, 0xFFFFU, L""), "InvokeSetCalendarInfoW");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetLocaleInfoA(LOCALE_USER_DEFAULT, 0xFFFFU, ""), "InvokeSetLocaleInfoA");
            ::SetLastError(0U);
            CbNt::Testing::ExpectNonZeroOrLastError(K32::InvokeSetLocaleInfoW(LOCALE_USER_DEFAULT, 0xFFFFU, L""), "InvokeSetLocaleInfoW");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeSetUserGeoID(-1), "InvokeSetUserGeoID");
            wchar_t badGeo[] = L"ZZ";
            CbNt::Testing::ExpectBoolFlag(K32::InvokeSetUserGeoName(badGeo), "InvokeSetUserGeoName");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegLoadKeyA(HKEY_USERS, "CbntNone", "Z:\\cbnt_none.dat"), "InvokeRegLoadKeyA");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegLoadKeyW(HKEY_USERS, L"CbntNone", L"Z:\\cbnt_none.dat"), "InvokeRegLoadKeyW");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegUnLoadKeyA(HKEY_USERS, "CbntNone"), "InvokeRegUnLoadKeyA");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegUnLoadKeyW(HKEY_USERS, L"CbntNone"), "InvokeRegUnLoadKeyW");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegSaveKeyExA(nullptr, "Z:\\cbnt_none.dat", nullptr, 1U), "InvokeRegSaveKeyExA");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegSaveKeyExW(nullptr, L"Z:\\cbnt_none.dat", nullptr, 1U), "InvokeRegSaveKeyExW");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegRestoreKeyA(nullptr, "Z:\\cbnt_none.dat", 0U), "InvokeRegRestoreKeyA");
            CbNt::Testing::ExpectWin32Err(K32::InvokeRegRestoreKeyW(nullptr, L"Z:\\cbnt_none.dat", 0U), "InvokeRegRestoreKeyW");
            CbNt::Testing::ExpectNtIn(K32::InvokeTermsrvRestoreKey(nullptr, nullptr, 0U), { 0, static_cast<std::int32_t>(0xC0000008), static_cast<std::int32_t>(0xC000000D), static_cast<std::int32_t>(0xC0000022), static_cast<std::int32_t>(0xC0000061) }, "InvokeTermsrvRestoreKey");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeWriteProfileSectionA("CbntDeny", nullptr), "InvokeWriteProfileSectionA");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeWriteProfileSectionW(L"CbntDeny", nullptr), "InvokeWriteProfileSectionW");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeWriteProfileStringA("CbntDeny", "K", nullptr), "InvokeWriteProfileStringA");
            CbNt::Testing::ExpectBoolFlag(K32::InvokeWriteProfileStringW(L"CbntDeny", L"K", nullptr), "InvokeWriteProfileStringW");
        }
    }
    EXPECT_TRUE(restrOk);

    // D. BOTH kernel32 retired stubs invoked LIVE!
    CbNt::Testing::ExpectHrErr(K32::InvokeWerpNotifyLoadStringResourceWorker(0U, 0U, 0U, 0U), "InvokeWerpNotifyLoadStringResourceWorker");
    CbNt::Testing::ExpectHrErr(K32::InvokeWerpNotifyUseStringResourceWorker(0U), "InvokeWerpNotifyUseStringResourceWorker");

    // E. Launch all 5 isolated child workers!
    const auto rGlob = Fix::RunSelfChildProbe("wave5_k32_global", 15000U);
    ASSERT_TRUE(rGlob.launched);
    EXPECT_FALSE(rGlob.timedOut);
    EXPECT_EQ(rGlob.exitCode, 0U) << rGlob.output;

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
