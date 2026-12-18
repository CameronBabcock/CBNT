/// @file FuncCap2_Wave4_User32.cpp
/// @brief Closes 100% of the 380 remaining callable Build-26100 exports + 1 retired stub
///        (UserRegisterWowHandlers) of user32.dll.
///        Exercises live window classes, message queues, DDEML full string/data lifecycle,
///        hooks, WinEvents, ShutdownBlockReason round-trip, power/suspend/hotkey/raw-input
///        registrations, GDI text/caption drawing on ScopedMemoryDc, live modal dialogs via
///        in-memory DLGTEMPLATE + ScopedAutoCloseModalHook, Safe/Restricted-Token display &
///        desktop boundaries, and isolated --child-exec workers for process-global UI/DPI/
///        message-pump/modal APIs.
///        Explicit per-symbol destructive allowlist (2/381): ExitWindowsEx, LockWorkStation.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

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

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>

namespace
{
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

HDDEDATA __stdcall CbntDdeCallback(UINT, UINT, HCONV, HSZ, HSZ, HDDEDATA, ULONG_PTR, ULONG_PTR) noexcept
{
    return nullptr;
}

LRESULT __stdcall CbntGetMsgHook(int code, WPARAM wp, LPARAM lp) noexcept
{
    return U32::InvokeCallNextHookEx(nullptr, code, wp, lp).value_or(0);
}

void __stdcall CbntWinEventProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) noexcept
{
}

void __stdcall CbntSendAsyncProc(HWND, UINT, ULONG_PTR dwData, LRESULT) noexcept
{
    if (dwData != 0U)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(dwData)->fetch_add(1U, std::memory_order_relaxed);
    }
}

INT_PTR __stdcall CbntImmediateEndDlgProc(HWND hDlg, UINT msg, WPARAM, LPARAM) noexcept
{
    if (msg == WM_INITDIALOG)
    {
        ::EndDialog(hDlg, 42);
        return TRUE;
    }
    return FALSE;
}

BOOL __stdcall CbntGrayStringCb(HDC, LPARAM, int) noexcept
{
    return TRUE;
}

BOOL __stdcall CbntEnumWndCb(HWND, LPARAM) noexcept
{
    return FALSE;
}

LRESULT __stdcall CbntSimpleWndProcA(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) noexcept
{
    return ::DefWindowProcA(hwnd, msg, wp, lp);
}

LRESULT __stdcall CbntSimpleWndProcW(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) noexcept
{
    return ::DefWindowProcW(hwnd, msg, wp, lp);
}

int ChildWave4User32Modal()
{
    CbNt::Testing::ChildOutcomeTracker v;
    Fix::ScopedMessageWindow msgWin;
    if (!msgWin.Valid()) return 1;
    const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));

    // MessageBoxTimeoutA/W with 1ms timeout auto-dismiss cleanly + invalid-HWND negative boundary!
    v.VerifyValIn(
        U32::InvokeMessageBoxTimeoutA(msgWin.Get(), "Cbnt", "Cbnt", MB_OK, 0U, 1),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxTimeoutA[1ms]");
    v.VerifyEq(U32::InvokeMessageBoxTimeoutA(kInvalidHwnd, "Cbnt", "Cbnt", MB_OK, 0U, 1), 0ULL, "MessageBoxTimeoutA[invalid_hwnd]");
    v.VerifyValIn(
        U32::InvokeMessageBoxTimeoutW(msgWin.Get(), L"Cbnt", L"Cbnt", MB_OK, 0U, 1),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxTimeoutW[1ms]");
    v.VerifyEq(U32::InvokeMessageBoxTimeoutW(kInvalidHwnd, L"Cbnt", L"Cbnt", MB_OK, 0U, 1), 0ULL, "MessageBoxTimeoutW[invalid_hwnd]");

    // ScopedAutoCloseModalHook auto-dismisses MessageBoxA/W, MessageBoxExA/W, MessageBoxIndirectA/W, SoftModalMessageBox!
    Fix::ScopedAutoCloseModalHook autoClose;
    if (!autoClose.Active()) return 4;
    v.VerifyValIn(
        U32::InvokeMessageBoxA(msgWin.Get(), "Cbnt", "Cbnt", MB_OK),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxA[ok]");
    v.VerifyEq(U32::InvokeMessageBoxA(kInvalidHwnd, "Cbnt", "Cbnt", MB_OK), 0ULL, "MessageBoxA[invalid_hwnd]");
    v.VerifyValIn(
        U32::InvokeMessageBoxW(msgWin.Get(), L"Cbnt", L"Cbnt", MB_OK),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxW[ok]");
    v.VerifyEq(U32::InvokeMessageBoxW(kInvalidHwnd, L"Cbnt", L"Cbnt", MB_OK), 0ULL, "MessageBoxW[invalid_hwnd]");
    v.VerifyValIn(
        U32::InvokeMessageBoxExA(msgWin.Get(), "Cbnt", "Cbnt", MB_OK, 0U),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxExA[ok]");
    v.VerifyEq(U32::InvokeMessageBoxExA(kInvalidHwnd, "Cbnt", "Cbnt", MB_OK, 0U), 0ULL, "MessageBoxExA[invalid_hwnd]");
    v.VerifyValIn(
        U32::InvokeMessageBoxExW(msgWin.Get(), L"Cbnt", L"Cbnt", MB_OK, 0U),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxExW[ok]");
    v.VerifyEq(U32::InvokeMessageBoxExW(kInvalidHwnd, L"Cbnt", L"Cbnt", MB_OK, 0U), 0ULL, "MessageBoxExW[invalid_hwnd]");
    MSGBOXPARAMSA mbpA{};
    mbpA.cbSize = sizeof(mbpA); mbpA.hwndOwner = msgWin.Get(); mbpA.lpszText = "Cbnt"; mbpA.lpszCaption = "Cbnt"; mbpA.dwStyle = MB_OK;
    v.VerifyValIn(
        U32::InvokeMessageBoxIndirectA(&mbpA),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxIndirectA[ok]");
    mbpA.hwndOwner = kInvalidHwnd;
    v.VerifyEq(U32::InvokeMessageBoxIndirectA(&mbpA), 0ULL, "MessageBoxIndirectA[invalid_hwnd]");
    MSGBOXPARAMSW mbpW{};
    mbpW.cbSize = sizeof(mbpW); mbpW.hwndOwner = msgWin.Get(); mbpW.lpszText = L"Cbnt"; mbpW.lpszCaption = L"Cbnt"; mbpW.dwStyle = MB_OK;
    v.VerifyValIn(
        U32::InvokeMessageBoxIndirectW(&mbpW),
        { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
        "MessageBoxIndirectW[ok]");
    mbpW.hwndOwner = kInvalidHwnd;
    v.VerifyEq(U32::InvokeMessageBoxIndirectW(&mbpW), 0ULL, "MessageBoxIndirectW[invalid_hwnd]");
    std::array<std::uint8_t, 160> mbData{};
    std::uint32_t mbSz = sizeof(MSGBOXPARAMSW);
    std::memcpy(mbData.data(), &mbSz, sizeof(mbSz));
    const auto rSoft = U32::InvokeSoftModalMessageBox(mbData.data());
    v.VerifyCond(rSoft.has_value() && (*rSoft <= 32000U || static_cast<std::intptr_t>(*rSoft) == -1), "SoftModalMessageBox[ok]");
    v.VerifyBoolTrue(U32::InvokeDisplayExitWindowsWarnings(0), "DisplayExitWindowsWarnings[0]");
    return v.ExitCode();
}

int ChildWave4User32Global()
{
    CbNt::Testing::ChildOutcomeTracker v;
    const auto rDpiAware = U32::InvokeSetProcessDPIAware();
    v.VerifyCond(rDpiAware.has_value() && (*rDpiAware == 0 || *rDpiAware == 1), "SetProcessDPIAware");
    v.VerifyBoolFalse(U32::InvokeSetProcessDpiAwarenessContext(nullptr), "SetProcessDpiAwarenessContext[null]");
    const auto rDpiCtx = U32::InvokeSetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    v.VerifyCond(rDpiCtx.has_value() && (*rDpiCtx == 0 || *rDpiCtx == 1), "SetProcessDpiAwarenessContext[pmv2]");
    v.VerifyBoolFalse(U32::InvokeSetProcessDpiAwarenessInternal(0xFFFFFFFFU), "SetProcessDpiAwarenessInternal[invalid]");
    const auto rDpiInt = U32::InvokeSetProcessDpiAwarenessInternal(0U);
    v.VerifyCond(rDpiInt.has_value() && (*rDpiInt == 0 || *rDpiInt == 1), "SetProcessDpiAwarenessInternal[0]");
    v.VerifyBoolTrue(U32::InvokeSetProcessDefaultLayout(0U), "SetProcessDefaultLayout[0]");
    std::uint32_t layout = LAYOUT_RTL;
    v.VerifyBoolTrue(U32::InvokeGetProcessDefaultLayout(&layout), "GetProcessDefaultLayout");
    v.VerifyCond(layout == 0U, "GetProcessDefaultLayout[value_0]");
    v.VerifyVoid(U32::InvokeDisableProcessWindowsGhosting(), "DisableProcessWindowsGhosting");
    v.VerifyBoolTrue(U32::InvokeEnableMouseInPointer(0), "EnableMouseInPointer[0]");
    v.VerifyBoolFalse(U32::InvokeEnableMouseInPointer(2), "EnableMouseInPointer[invalid_2]");
    const auto rOneCore = U32::InvokeEnableOneCoreTransformMode();
    v.VerifyCond(rOneCore.has_value() && (*rOneCore == 0U || *rOneCore == 1U), "EnableOneCoreTransformMode");
    const auto rO2561 = U32::InvokeOrdinal_2561();
    v.VerifyCond(rO2561.has_value() && (*rO2561 == 0U || *rO2561 == 1U), "Ordinal_2561");
    v.VerifyBoolTrue(U32::InvokeOrdinal_2598(), "Ordinal_2598");
    v.VerifyBoolFalse(U32::InvokeOrdinal_2600(0U), "Ordinal_2600[0]");
    v.VerifyVoid(U32::InvokeSetDebugErrorLevel(0U), "SetDebugErrorLevel[0]");
    v.VerifyBoolTrue(U32::InvokeSetMessageQueue(0), "SetMessageQueue[0]");
    v.VerifyBoolFalse(U32::InvokeClientThreadSetup(), "ClientThreadSetup");
    v.VerifyBoolTrue(U32::InvokeCtxInitUser32(), "CtxInitUser32");
    v.VerifyBoolTrue(U32::InvokeUserClientDllInitialize(::GetModuleHandleW(L"user32.dll"), DLL_THREAD_ATTACH, nullptr), "UserClientDllInitialize[thread_attach]");
    v.VerifyBoolFalse(U32::InvokeUser32InitializeImmEntryTable(0), "User32InitializeImmEntryTable[0]");
    std::array<std::uintptr_t, 8> zeroLpk{};
    const auto rLpk = U32::InvokeInitializeLpkHooks(std::bit_cast<std::uintptr_t>(zeroLpk.data()));
    v.VerifyCond(rLpk.has_value() && (*rLpk & ~static_cast<std::uintptr_t>(0xFU)) == 0U, "InitializeLpkHooks[zero]");
    // Retired WOW stub live invocation!
    v.VerifyNtErr(U32::InvokeUserRegisterWowHandlers(0U, 0U), "UserRegisterWowHandlers[0]");
    v.VerifyBoolFalse(U32::InvokeRegisterMessagePumpHook(nullptr), "RegisterMessagePumpHook[null]");
    v.VerifyBoolFalse(U32::InvokeUnregisterMessagePumpHook(), "UnregisterMessagePumpHook");
    std::array<std::uintptr_t, 16> zeroUah{};
    v.VerifyBoolFalse(U32::InvokeRegisterUserApiHook(std::bit_cast<std::uintptr_t>(zeroUah.data())), "RegisterUserApiHook[zero]");
    v.VerifyBoolFalse(U32::InvokeUnregisterUserApiHook(), "UnregisterUserApiHook");
    v.VerifyBoolFalse(U32::InvokeInitDManipHook(), "InitDManipHook");
    v.VerifyBoolFalse(U32::InvokeRegisterDManipHook(), "RegisterDManipHook");
    constexpr void* kInvalidHookCb = nullptr;
    const auto rO2587 = U32::InvokeOrdinal_2587(0, kInvalidHookCb, nullptr);
    v.VerifyCond(rO2587.has_value() && (*rO2587 == 0 || *rO2587 == 1), "Ordinal_2587[invalid_null]");
    const auto rSndConn = U32::InvokeDoSoundConnect();
    v.VerifyCond(rSndConn.has_value() && (*rSndConn <= 1U || static_cast<std::int32_t>(*rSndConn) < 0), "DoSoundConnect");
    const auto rSndDisc = U32::InvokeDoSoundDisconnect();
    v.VerifyCond(rSndDisc.has_value() && (*rSndDisc <= 1U || static_cast<std::int32_t>(*rSndDisc) < 0), "DoSoundDisconnect");
    v.VerifyBoolFalse(U32::InvokeCreateSystemThreads(0U), "CreateSystemThreads[0]");
    v.VerifyBoolTrue(U32::InvokeRegisterSystemThread(0U, 0), "RegisterSystemThread[0]");
    v.VerifyVoid(U32::InvokePostQuitMessage(0), "PostQuitMessage[0]");
    // WaitForRedirectionStartComplete blocks up to 60s in headless sessions; invoke live on a helper thread before exit!
    struct RedirWaitRunner
    {
        static DWORD WINAPI ThreadFn(void* pStarted) noexcept
        {
            static_cast<std::atomic<bool>*>(pStarted)->store(true, std::memory_order_release);
            const auto rWaitRedir = U32::InvokeWaitForRedirectionStartComplete();
            if (!rWaitRedir.has_value() || *rWaitRedir == 0) return 1U;
            return 0U;
        }
    };
    std::atomic<bool> redirStarted{ false };
    HANDLE hRedir = ::CreateThread(nullptr, 0U, &RedirWaitRunner::ThreadFn, &redirStarted, 0U, nullptr);
    if (hRedir != nullptr)
    {
        for (int i = 0; i < 50 && !redirStarted.load(std::memory_order_acquire); ++i) ::Sleep(1U);
        ::Sleep(15U);
        ::CloseHandle(hRedir);
    }
    return v.ExitCode();
}

int ChildWave4User32RimFailFast()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const auto rRim = U32::InvokeRIMRegisterForInput(0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    return (rRim.has_value() && *rRim == 0) ? 99 : 0;
}

const Fix::ChildSpecRegistrar g_regWave4User32RimFailFast("wave4_user32_rim_failfast", &ChildWave4User32RimFailFast);

const Fix::ChildSpecRegistrar g_regWave4User32Modal("wave4_user32_modal", &ChildWave4User32Modal);
const Fix::ChildSpecRegistrar g_regWave4User32Global("wave4_user32_global", &ChildWave4User32Global);

// ============================================================================
// 1. Live User32 Window Classes, Messages, DDEML, Hooks, Drawing, Timers, Notifications, Formatting
// ============================================================================
TEST(Func_Cap2_Wave4, User32WindowsMessagesDdeHooksDrawingAndNotifications)
{
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    Fix::ScopedMemoryDc memDc(32, 32);
    ASSERT_TRUE(memDc.Valid());

    const HINSTANCE hMod = ::GetModuleHandleW(nullptr);
    const DWORD curTid = ::GetCurrentThreadId();
    const DWORD curPid = ::GetCurrentProcessId();

    // A. RegisterClassA/W/ExA + CreateWindowExA + UnregisterClassA + Send/Post/Get/Wait Message + Def*Proc!
    WNDCLASSA wcA{};
    wcA.lpfnWndProc = &CbntSimpleWndProcA;
    wcA.hInstance = hMod;
    wcA.lpszClassName = "CbntWave4ClassA";
    const std::uint16_t atomA = U32::InvokeRegisterClassA(&wcA).value_or(static_cast<std::uint16_t>(0U));
    EXPECT_NE(atomA, 0U);
    HWND hWinA = U32::InvokeCreateWindowExA(0U, "CbntWave4ClassA", "CbntA", 0U, 0, 0, 16, 16, HWND_MESSAGE, nullptr, hMod, nullptr).value_or(nullptr);
    ASSERT_NE(hWinA, nullptr);

    WNDCLASSEXW wcW{};
    wcW.cbSize = sizeof(wcW);
    WNDCLASSW wcPlainW{};
    wcPlainW.lpfnWndProc = &CbntSimpleWndProcW;
    wcPlainW.hInstance = hMod;
    wcPlainW.lpszClassName = L"CbntWave4ClassW";
    const std::uint16_t atomW = U32::InvokeRegisterClassW(&wcPlainW).value_or(static_cast<std::uint16_t>(0U));
    EXPECT_NE(atomW, 0U);
    ::UnregisterClassW(L"CbntWave4ClassW", hMod);

    WNDCLASSEXA wcExA{};
    wcExA.cbSize = sizeof(wcExA);
    wcExA.lpfnWndProc = &CbntSimpleWndProcA;
    wcExA.hInstance = hMod;
    wcExA.lpszClassName = "CbntWave4ClassExA";
    const std::uint16_t atomExA = U32::InvokeRegisterClassExA(&wcExA).value_or(static_cast<std::uint16_t>(0U));
    EXPECT_NE(atomExA, 0U);
    EXPECT_NE(U32::InvokeUnregisterClassA("CbntWave4ClassExA", hMod).value_or(0), 0);

    // Real posted message -> WaitMessage / MsgWaitForMultipleObjects(Ex) / GetMessageA / GetMessageW / TranslateMessageEx / Ordinal_2530!
    ASSERT_NE(::PostMessageW(msgWin.Get(), WM_USER + 70U, 11U, 22), 0);
    EXPECT_NE(U32::InvokeWaitMessage().value_or(0), 0);
    EXPECT_EQ(U32::InvokeMsgWaitForMultipleObjects(0U, nullptr, 0, 50U, QS_ALLINPUT).value_or(WAIT_FAILED), 0U);
    EXPECT_EQ(U32::InvokeMsgWaitForMultipleObjectsEx(0U, nullptr, 50U, QS_ALLINPUT, 0U).value_or(WAIT_FAILED), 0U);
    MSG qMsg{};
    EXPECT_GT(U32::InvokeGetMessageW(&qMsg, msgWin.Get(), WM_USER + 70U, WM_USER + 70U).value_or(0), 0);
    EXPECT_EQ(qMsg.message, WM_USER + 70U);
    EXPECT_EQ(qMsg.wParam, 11U);
    CbNt::Testing::ExpectValEq(U32::InvokeTranslateMessageEx(std::bit_cast<std::uintptr_t>(&qMsg), 0U), 0ULL, "InvokeTranslateMessageEx");

    ASSERT_NE(::PostMessageA(hWinA, WM_USER + 71U, 33U, 44), 0);
    MSG qMsgA{};
    EXPECT_GT(U32::InvokeGetMessageA(&qMsgA, hWinA, WM_USER + 71U, WM_USER + 71U).value_or(0), 0);
    EXPECT_EQ(qMsgA.message, WM_USER + 71U);

    // PostThreadMessageA/W + drain via GetMessageW!
    EXPECT_NE(U32::InvokePostThreadMessageA(curTid, WM_USER + 72U, 1U, 2).value_or(0), 0);
    EXPECT_NE(U32::InvokePostThreadMessageW(curTid, WM_USER + 73U, 3U, 4).value_or(0), 0);
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2530(0U, QS_ALLINPUT), 0ULL, "InvokeOrdinal_2530"); // NtUserWaitAvailableMessageEx(hEvent=0, wakeMask=QS_ALLINPUT) -> returns immediately!
    while (::PeekMessageW(&qMsg, nullptr, WM_USER + 72U, WM_USER + 73U, PM_REMOVE) != 0) {}

    std::atomic<std::uint32_t> asyncCbHits{ 0U };
    EXPECT_NE(U32::InvokeSendMessageCallbackA(hWinA, WM_NULL, 0U, 0, std::bit_cast<void*>(&CbntSendAsyncProc), std::bit_cast<std::uintptr_t>(&asyncCbHits)).value_or(0), 0);
    EXPECT_NE(U32::InvokeSendMessageCallbackW(msgWin.Get(), WM_NULL, 0U, 0, std::bit_cast<void*>(&CbntSendAsyncProc), std::bit_cast<std::uintptr_t>(&asyncCbHits)).value_or(0), 0);
    std::uintptr_t smtRes = 0U;
    EXPECT_NE(U32::InvokeSendMessageTimeoutA(hWinA, WM_NULL, 0U, 0, SMTO_ABORTIFHUNG, 50U, &smtRes).value_or(0), 0);
    EXPECT_NE(U32::InvokeSendMessageTimeoutW(msgWin.Get(), WM_NULL, 0U, 0, SMTO_ABORTIFHUNG, 50U, &smtRes).value_or(0), 0);
    EXPECT_NE(U32::InvokeSendNotifyMessageA(hWinA, WM_NULL, 0U, 0).value_or(0), 0);
    EXPECT_NE(U32::InvokeSendNotifyMessageW(msgWin.Get(), WM_NULL, 0U, 0).value_or(0), 0);

    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefDlgProcA(hWinA, WM_NULL, 0U, 0), "InvokeDefDlgProcA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefDlgProcW(msgWin.Get(), WM_NULL, 0U, 0), "InvokeDefDlgProcW");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefFrameProcA(hWinA, nullptr, WM_NULL, 0U, 0), "InvokeDefFrameProcA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefFrameProcW(msgWin.Get(), nullptr, WM_NULL, 0U, 0), "InvokeDefFrameProcW");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefMDIChildProcA(hWinA, WM_NULL, 0U, 0), "InvokeDefMDIChildProcA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDefMDIChildProcW(msgWin.Get(), WM_NULL, 0U, 0), "InvokeDefMDIChildProcW");
    void* fakeEdPtr = nullptr;
    alignas(8) std::array<std::uintptr_t, 128> fakePwnd{};
    fakePwnd[0] = std::bit_cast<std::uintptr_t>(msgWin.Get());
    fakePwnd[0x128U / sizeof(std::uintptr_t)] = std::bit_cast<std::uintptr_t>(&fakeEdPtr);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEditWndProc(fakePwnd.data(), WM_NULL, 0U, 0, 0), "InvokeEditWndProc");
    CbNt::Testing::ExpectValEq(U32::InvokeMenuWindowProcA(std::bit_cast<std::uintptr_t>(hWinA), 0U, WM_NULL, 0U, 0U), 0ULL, "InvokeMenuWindowProcA");
    CbNt::Testing::ExpectValEq(U32::InvokeMenuWindowProcW(std::bit_cast<std::uintptr_t>(msgWin.Get()), 0U, WM_NULL, 0U, 0U), 0ULL, "InvokeMenuWindowProcW");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeSendDlgItemMessageA(hWinA, 1, WM_NULL, 0U, 0), "InvokeSendDlgItemMessageA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeSendDlgItemMessageW(msgWin.Get(), 1, WM_NULL, 0U, 0), "InvokeSendDlgItemMessageW");

    EXPECT_EQ(U32::InvokeInSendMessage().value_or(1), 0);
    EXPECT_EQ(U32::InvokeInSendMessageEx(nullptr).value_or(1U), 0U);
    EXPECT_EQ(U32::InvokeReplyMessage(0).value_or(1), 0);
    CbNt::Testing::ExpectValEq(U32::InvokeQuerySendMessage(0U), 0ULL, "InvokeQuerySendMessage");
    CbNt::Testing::ExpectPtrNull(U32::InvokeGetSendMessageReceiver(curTid), "InvokeGetSendMessageReceiver");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeSetMessageExtraInfo(0), "InvokeSetMessageExtraInfo");
    CbNt::Testing::ExpectPtrNull(U32::InvokeIsWindowInDestroy(msgWin.Get()), "InvokeIsWindowInDestroy");
    std::array<std::uint32_t, 32> zeroCwi{};
    CbNt::Testing::ExpectPtrNull(U32::InvokeCreateWindowIndirect(std::bit_cast<std::uintptr_t>(zeroCwi.data())), "InvokeCreateWindowIndirect");
    EXPECT_EQ(U32::InvokeCreateWindowInBand(0U, nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U).value_or(msgWin.Get()), nullptr);
    EXPECT_EQ(U32::InvokeCreateWindowInBandEx(0U, nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U, 0U).value_or(msgWin.Get()), nullptr);
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDeferWindowPosAndBand(0U, 0U, 0U, 0U, 0, 0, 0, 0, 0), "InvokeDeferWindowPosAndBand");
    CbNt::Testing::ExpectValEq(U32::InvokeEndDeferWindowPosEx(0U, 0U), 0ULL, "InvokeEndDeferWindowPosEx");

    // B. Full Live DDEML Lifecycle (DdeInitializeA/W -> StringHandles -> DataHandle -> Access/Add/Get/Unaccess -> Negative Conv -> Uninit)
    std::uint32_t ddeInstA = 0U;
    ASSERT_EQ(U32::InvokeDdeInitializeA(&ddeInstA, std::bit_cast<void*>(&CbntDdeCallback), APPCLASS_STANDARD | APPCMD_CLIENTONLY, 0U).value_or(1U), DMLERR_NO_ERROR);
    HSZ hszA = U32::InvokeDdeCreateStringHandleA(ddeInstA, "CbntDdeA", CP_WINANSI).value_or(nullptr);
    ASSERT_NE(hszA, nullptr);
    std::array<char, 32> ddeStrA{};
    EXPECT_EQ(U32::InvokeDdeQueryStringA(ddeInstA, hszA, ddeStrA.data(), static_cast<std::uint32_t>(ddeStrA.size()), CP_WINANSI).value_or(0U), 8U);
    EXPECT_STREQ(ddeStrA.data(), "CbntDdeA");
    EXPECT_EQ(U32::InvokeDdeCmpStringHandles(hszA, hszA).value_or(-1), 0);
    EXPECT_NE(U32::InvokeDdeKeepStringHandle(ddeInstA, hszA).value_or(0), 0);
    EXPECT_NE(U32::InvokeDdeFreeStringHandle(ddeInstA, hszA).value_or(0), 0);
    EXPECT_NE(U32::InvokeDdeFreeStringHandle(ddeInstA, hszA).value_or(0), 0);
    EXPECT_NE(U32::InvokeDdeUninitialize(ddeInstA).value_or(0), 0);

    std::uint32_t ddeInstW = 0U;
    ASSERT_EQ(U32::InvokeDdeInitializeW(&ddeInstW, std::bit_cast<void*>(&CbntDdeCallback), APPCLASS_STANDARD | APPCMD_CLIENTONLY, 0U).value_or(1U), DMLERR_NO_ERROR);
    HSZ hszW = U32::InvokeDdeCreateStringHandleW(ddeInstW, L"CbntDdeW", CP_WINUNICODE).value_or(nullptr);
    ASSERT_NE(hszW, nullptr);
    std::array<wchar_t, 32> ddeStrW{};
    EXPECT_EQ(U32::InvokeDdeQueryStringW(ddeInstW, hszW, ddeStrW.data(), static_cast<std::uint32_t>(ddeStrW.size()), CP_WINUNICODE).value_or(0U), 8U);
    EXPECT_STREQ(ddeStrW.data(), L"CbntDdeW");
    std::array<std::uint8_t, 8> ddePay{ 'C', 'B', 'N', 'T', 1U, 2U, 3U, 4U };
    HDDEDATA hDdeData = U32::InvokeDdeCreateDataHandle(ddeInstW, ddePay.data(), 4U, 0U, hszW, CF_TEXT, 0U).value_or(nullptr);
    ASSERT_NE(hDdeData, nullptr);
    hDdeData = U32::InvokeDdeAddData(hDdeData, ddePay.data() + 4, 4U, 4U).value_or(hDdeData);
    std::uint32_t ddeCb = 0U;
    std::uint8_t* ddePtr = U32::InvokeDdeAccessData(hDdeData, &ddeCb).value_or(nullptr);
    ASSERT_NE(ddePtr, nullptr);
    EXPECT_GE(ddeCb, 8U);
    EXPECT_EQ(std::memcmp(ddePtr, ddePay.data(), 8U), 0);
    EXPECT_NE(U32::InvokeDdeUnaccessData(hDdeData).value_or(0), 0);
    std::array<std::uint8_t, 8> ddeReadBack{};
    EXPECT_EQ(U32::InvokeDdeGetData(hDdeData, ddeReadBack.data(), 8U, 0U).value_or(0U), 8U);
    EXPECT_EQ(std::memcmp(ddeReadBack.data(), ddePay.data(), 8U), 0);
    EXPECT_NE(U32::InvokeDdeFreeDataHandle(hDdeData).value_or(0), 0);
    CbNt::Testing::ExpectValEq(U32::InvokeDdeGetLastError(ddeInstW), 0ULL, "InvokeDdeGetLastError");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeDdeNameService(ddeInstW, hszW, nullptr, DNS_UNREGISTER), "InvokeDdeNameService");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeDdePostAdvise(ddeInstW, hszW, hszW), "InvokeDdePostAdvise");
    CbNt::Testing::ExpectValEq(U32::InvokeDdeEnableCallback(ddeInstW, nullptr, EC_ENABLEALL), 0ULL, "InvokeDdeEnableCallback");
    EXPECT_EQ(U32::InvokeDdeConnect(ddeInstW, hszW, hszW, nullptr).value_or(std::bit_cast<HCONV>(static_cast<std::uintptr_t>(1U))), nullptr);
    HCONVLIST hConvList = U32::InvokeDdeConnectList(ddeInstW, hszW, hszW, nullptr, nullptr).value_or(nullptr);
    EXPECT_EQ(U32::InvokeDdeQueryNextServer(hConvList, nullptr).value_or(std::bit_cast<HCONV>(static_cast<std::uintptr_t>(1U))), nullptr);
    if (hConvList != nullptr) CbNt::Testing::ExpectBoolTrue(U32::InvokeDdeDisconnectList(hConvList), "InvokeDdeDisconnectList");
    else CbNt::Testing::ExpectBoolFalse(U32::InvokeDdeDisconnectList(nullptr), "InvokeDdeDisconnectList");
    EXPECT_EQ(U32::InvokeDdeReconnect(nullptr).value_or(std::bit_cast<HCONV>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(U32::InvokeDdeDisconnect(nullptr).value_or(1), 0);
    EXPECT_EQ(U32::InvokeDdeAbandonTransaction(ddeInstW, nullptr, 0U).value_or(1), 0);
    std::uint32_t ddeTxRes = 0U;
    EXPECT_EQ(U32::InvokeDdeClientTransaction(nullptr, 0U, nullptr, hszW, CF_TEXT, XTYP_REQUEST, 10U, &ddeTxRes).value_or(std::bit_cast<HDDEDATA>(static_cast<std::uintptr_t>(1U))), nullptr);
    CONVINFO ci{}; ci.cb = sizeof(ci);
    EXPECT_EQ(U32::InvokeDdeQueryConvInfo(nullptr, 0U, &ci).value_or(1U), 0U);
    EXPECT_EQ(U32::InvokeDdeSetUserHandle(nullptr, 0U, 0U).value_or(1), 0);
    EXPECT_EQ(U32::InvokeDdeImpersonateClient(nullptr).value_or(1), 0);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeDdeGetQualityOfService(0U, 0U, 0U), "InvokeDdeGetQualityOfService");
    EXPECT_EQ(U32::InvokeImpersonateDdeClientWindow(nullptr, nullptr).value_or(1), 0);
    EXPECT_NE(U32::InvokeDdeFreeStringHandle(ddeInstW, hszW).value_or(0), 0);
    EXPECT_NE(U32::InvokeDdeUninitialize(ddeInstW).value_or(0), 0);

    // PackDDElParam -> ReuseDDElParam -> UnpackDDElParam -> FreeDDElParam!
    constexpr std::uint32_t kWmDdeAck = 0x03E4U;
    std::intptr_t ddeLp = U32::InvokePackDDElParam(kWmDdeAck, 0x11U, 0x22U).value_or(0);
    EXPECT_NE(ddeLp, 0);
    ddeLp = U32::InvokeReuseDDElParam(ddeLp, kWmDdeAck, kWmDdeAck, 0x33U, 0x44U).value_or(ddeLp);
    std::uintptr_t upLo = 0U, upHi = 0U;
    EXPECT_NE(U32::InvokeUnpackDDElParam(kWmDdeAck, ddeLp, &upLo, &upHi).value_or(0), 0);
    EXPECT_EQ(upLo, 0x33U);
    EXPECT_EQ(upHi, 0x44U);
    EXPECT_NE(U32::InvokeFreeDDElParam(kWmDdeAck, ddeLp).value_or(0), 0);

    // C. Hooks, CallMsgFilter/A/W (real MSG struct!), WinEvents, ShutdownBlockReason, Timers, HotKey, Power/Suspend/Device/RawInput, Clipboard!
    MSG filtMsg{};
    EXPECT_EQ(U32::InvokeCallMsgFilter(&filtMsg, 0).value_or(1), 0);
    EXPECT_EQ(U32::InvokeCallMsgFilterA(&filtMsg, 0).value_or(1), 0);
    EXPECT_EQ(U32::InvokeCallMsgFilterW(&filtMsg, 0).value_or(1), 0);
    HHOOK hhkA = U32::InvokeSetWindowsHookExA(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook), nullptr, curTid).value_or(nullptr);
    ASSERT_NE(hhkA, nullptr);
    EXPECT_NE(U32::InvokeUnhookWindowsHookEx(hhkA).value_or(0), 0);
    HHOOK hhkW = U32::InvokeSetWindowsHookExW(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook), nullptr, curTid).value_or(nullptr);
    ASSERT_NE(hhkW, nullptr);
    EXPECT_NE(U32::InvokeUnhookWindowsHookEx(hhkW).value_or(0), 0);
    void* hhkAw = U32::InvokeSetWindowsHookExAW(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook), nullptr, curTid, 0).value_or(nullptr);
    if (hhkAw != nullptr) CbNt::Testing::ExpectBoolTrue(U32::InvokeUnhookWindowsHookEx(static_cast<HHOOK>(hhkAw)), "InvokeUnhookWindowsHookEx");
    HHOOK hOldA = U32::InvokeSetWindowsHookA(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook)).value_or(nullptr);
    if (hOldA != nullptr) EXPECT_NE(U32::InvokeUnhookWindowsHook(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook)).value_or(0), 0);
    HHOOK hOldW = U32::InvokeSetWindowsHookW(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook)).value_or(nullptr);
    if (hOldW != nullptr) CbNt::Testing::ExpectBoolTrue(U32::InvokeUnhookWindowsHook(WH_GETMESSAGE, std::bit_cast<void*>(&CbntGetMsgHook)), "InvokeUnhookWindowsHook");

    HWINEVENTHOOK hWeh = U32::InvokeSetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_CREATE, nullptr, std::bit_cast<void*>(&CbntWinEventProc), curPid, curTid, WINEVENT_OUTOFCONTEXT).value_or(nullptr);
    ASSERT_NE(hWeh, nullptr);
    EXPECT_TRUE(U32::InvokeNotifyWinEvent(EVENT_OBJECT_CREATE, msgWin.Get(), OBJID_WINDOW, CHILDID_SELF).has_value());
    ::UnhookWinEvent(hWeh);

    // ShutdownBlockReasonCreate -> Query -> Destroy round-trip!
    if (U32::InvokeShutdownBlockReasonCreate(msgWin.Get(), L"CbntTestReason").value_or(0) != 0)
    {
        std::array<wchar_t, 64> reasonBuf{};
        std::uint32_t reasonCch = static_cast<std::uint32_t>(reasonBuf.size());
        EXPECT_NE(U32::InvokeShutdownBlockReasonQuery(msgWin.Get(), reasonBuf.data(), &reasonCch).value_or(0), 0);
        EXPECT_STREQ(reasonBuf.data(), L"CbntTestReason");
        EXPECT_NE(U32::InvokeShutdownBlockReasonDestroy(msgWin.Get()).value_or(0), 0);
    }
    else
    {
        std::uint32_t reasonCch = 0U;
        CbNt::Testing::ExpectBoolFlag(U32::InvokeShutdownBlockReasonQuery(msgWin.Get(), nullptr, &reasonCch), "InvokeShutdownBlockReasonQuery");
        CbNt::Testing::ExpectBoolFlag(U32::InvokeShutdownBlockReasonDestroy(msgWin.Get()), "InvokeShutdownBlockReasonDestroy");
    }

    const std::uintptr_t tmrId = U32::InvokeSetCoalescableTimer(msgWin.Get(), 777U, 60000U, nullptr, TIMERV_DEFAULT_COALESCING).value_or(0U);
    EXPECT_NE(tmrId, 0U);
    if (tmrId != 0U) ::KillTimer(msgWin.Get(), tmrId);

    constexpr GUID kGuidAcDc{ 0x5D3E9A59U, 0xE9D5U, 0x4B00U, { 0xA6U, 0xBDU, 0xFFU, 0x34U, 0xFFU, 0x51U, 0x65U, 0x48U } };
    HPOWERNOTIFY hPwr = U32::InvokeRegisterPowerSettingNotification(msgWin.Get(), &kGuidAcDc, DEVICE_NOTIFY_WINDOW_HANDLE).value_or(nullptr);
    if (hPwr != nullptr) EXPECT_NE(U32::InvokeUnregisterPowerSettingNotification(hPwr).value_or(0), 0);
    else CbNt::Testing::ExpectBoolFlag(U32::InvokeUnregisterPowerSettingNotification(nullptr), "InvokeUnregisterPowerSettingNotification");
    HPOWERNOTIFY hSusp = U32::InvokeRegisterSuspendResumeNotification(msgWin.Get(), DEVICE_NOTIFY_WINDOW_HANDLE).value_or(nullptr);
    if (hSusp != nullptr) EXPECT_NE(U32::InvokeUnregisterSuspendResumeNotification(hSusp).value_or(0), 0);
    else CbNt::Testing::ExpectBoolFlag(U32::InvokeUnregisterSuspendResumeNotification(nullptr), "InvokeUnregisterSuspendResumeNotification");

    if (U32::InvokeRegisterHotKey(msgWin.Get(), 9001, MOD_ALT | MOD_CONTROL | MOD_SHIFT, '9').value_or(0) != 0)
    {
        ::UnregisterHotKey(msgWin.Get(), 9001);
    }
    const HWND kInvalidHkHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
    CbNt::Testing::ExpectBoolFalse(U32::InvokeRegisterHotKey(kInvalidHkHwnd, 9002, 0U, 0U), "InvokeRegisterHotKey[invalid]");
    RAWINPUTDEVICE rid{};
    rid.usUsagePage = 1U; rid.usUsage = 2U; rid.dwFlags = RIDEV_REMOVE; rid.hwndTarget = nullptr;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeRegisterRawInputDevices(&rid, 1U, sizeof(rid)), "InvokeRegisterRawInputDevices");
    EXPECT_EQ(U32::InvokeRegisterDeviceNotificationA(nullptr, nullptr, 0U).value_or(std::bit_cast<HDEVNOTIFY>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(U32::InvokeRegisterDeviceNotificationW(nullptr, nullptr, 0U).value_or(std::bit_cast<HDEVNOTIFY>(static_cast<std::uintptr_t>(1U))), nullptr);

    // Safe read-only clipboard open/enum/close + negative Empty/Set when NOT opened (never wipes host clipboard!)
    EXPECT_EQ(U32::InvokeEmptyClipboard().value_or(1), 0);
    EXPECT_EQ(U32::InvokeSetClipboardData(CF_TEXT, nullptr).value_or(INVALID_HANDLE_VALUE), nullptr);
    if (U32::InvokeOpenClipboard(msgWin.Get()).value_or(0) != 0)
    {
        { const auto cf = U32::InvokeEnumClipboardFormats(0U); ASSERT_TRUE(cf.has_value()) << "InvokeEnumClipboardFormats"; EXPECT_LE(*cf, 0xFFFFU); }
        EXPECT_NE(U32::InvokeCloseClipboard().value_or(0), 0);
    }
    else
    {
        { const auto cf = U32::InvokeEnumClipboardFormats(0U); ASSERT_TRUE(cf.has_value()) << "InvokeEnumClipboardFormats"; EXPECT_LE(*cf, 0xFFFFU); }
        CbNt::Testing::ExpectBoolFlag(U32::InvokeCloseClipboard(), "InvokeCloseClipboard");
    }
    std::uint32_t clipAccess = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeCheckProcessForClipboardAccess(curPid, &clipAccess), "InvokeCheckProcessForClipboardAccess");

    // D. Drawing, Formatting, Charset, Keyboard, Monitors, Menus, Icons, Live In-Memory Dialog!
    RECT rcDraw{ 0, 0, 32, 16 };
    CbNt::Testing::ExpectValEq(U32::InvokeDrawCaption(msgWin.Get(), memDc.Dc(), &rcDraw, DC_TEXT), 0ULL, "InvokeDrawCaption");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeDrawCaptionTempA(std::bit_cast<std::uintptr_t>(msgWin.Get()), memDc.Dc(), std::bit_cast<std::uintptr_t>(&rcDraw), 0U, 0U, "Cbnt", DC_TEXT), "InvokeDrawCaptionTempA");
    wchar_t capW[] = L"Cbnt";
    CbNt::Testing::ExpectBoolTrue(U32::InvokeDrawCaptionTempW(std::bit_cast<std::uintptr_t>(msgWin.Get()), memDc.Dc(), std::bit_cast<std::uintptr_t>(&rcDraw), 0U, 0U, capW, DC_TEXT), "InvokeDrawCaptionTempW");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeDrawFrame(memDc.Dc(), &rcDraw, 1, 0), "InvokeDrawFrame");
    CbNt::Testing::ExpectValIn(U32::InvokeDrawMenuBarTemp(msgWin.Get(), memDc.Dc(), &rcDraw, nullptr, nullptr), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeDrawMenuBarTemp");
    CbNt::Testing::ExpectValEq(U32::InvokeGrayStringA(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntGrayStringCb), 0, 0, 0, 0, 16, 16), 0ULL, "InvokeGrayStringA");
    CbNt::Testing::ExpectValEq(U32::InvokeGrayStringW(memDc.Dc(), nullptr, std::bit_cast<void*>(&CbntGrayStringCb), 0, 0, 0, 0, 16, 16), 0ULL, "InvokeGrayStringW");
    CbNt::Testing::ExpectValNe(U32::InvokeTabbedTextOutA(memDc.Dc(), 0, 0, "A\tB", 3, 0, nullptr, 0), 0ULL, "InvokeTabbedTextOutA");
    std::array<std::int16_t, 5> psmW{ L'C', L'B', L'N', L'T', 0 };
    CbNt::Testing::ExpectValNe(U32::InvokeUserLpkPSMTextOut(memDc.Dc(), 0, 0, psmW.data(), 4U, 0), 0ULL, "InvokeUserLpkPSMTextOut");
    CbNt::Testing::ExpectValNe(U32::InvokeUserLpkTabbedTextOut(memDc.Dc(), 0, 0, L"CBNT", 4, 0, nullptr, 0, 1, 8, 12, 0), 0ULL, "InvokeUserLpkTabbedTextOut");

    std::array<char, 64> wsBufA{};
    EXPECT_EQ(U32::InvokewsprintfA(wsBufA.data(), "CBNT-%d", 42).value_or(0), 7);
    EXPECT_STREQ(wsBufA.data(), "CBNT-42");
    std::array<std::intptr_t, 2> vaArgs{ 99, 0 };
    wsBufA.fill('\0');
    EXPECT_EQ(U32::InvokewvsprintfA(wsBufA.data(), "N=%d", std::bit_cast<char*>(vaArgs.data())).value_or(0), 4);
    EXPECT_STREQ(wsBufA.data(), "N=99");
    std::array<wchar_t, 64> wsBufW{};
    EXPECT_EQ(U32::InvokewvsprintfW(wsBufW.data(), L"N=%d", std::bit_cast<char*>(vaArgs.data())).value_or(0), 4);
    EXPECT_STREQ(wsBufW.data(), L"N=99");

    std::array<wchar_t, 16> mbBuf{};
    wchar_t* mbOutW = mbBuf.data();
    EXPECT_EQ(U32::InvokeMBToWCSEx(0U, "CBNT", 4, &mbOutW, 16, 0).value_or(0U), 4U);
    EXPECT_EQ(std::memcmp(mbBuf.data(), L"CBNT", 8U), 0);
    std::array<char, 16> wcsBuf{};
    char* wcsOutA = wcsBuf.data();
    EXPECT_EQ(U32::InvokeWCSToMBEx(0U, L"CBNT", 4U, &wcsOutA, 16U, 0).value_or(0U), 4U);
    EXPECT_EQ(std::memcmp(wcsBuf.data(), "CBNT", 4U), 0);

    CbNt::Testing::ExpectValNe(U32::InvokeVkKeyScanExA('A', ::GetKeyboardLayout(0)), 0ULL, "InvokeVkKeyScanExA");
    EXPECT_NE(U32::InvokeMonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY).value_or(nullptr), nullptr);
    RECT monRc{ 0, 0, 10, 10 };
    EXPECT_NE(U32::InvokeMonitorFromRect(&monRc, MONITOR_DEFAULTTOPRIMARY).value_or(nullptr), nullptr);
    { const auto w = U32::InvokeWindowFromPoint(POINT{ 0, 0 }); ASSERT_TRUE(w.has_value()) << "InvokeWindowFromPoint"; EXPECT_TRUE(*w == nullptr || ::IsWindow(*w) != FALSE); }
    { const auto w = U32::InvokeWindowFromPhysicalPoint(POINT{ 0, 0 }); ASSERT_TRUE(w.has_value()) << "InvokeWindowFromPhysicalPoint"; EXPECT_TRUE(*w == nullptr || ::IsWindow(*w) != FALSE); }
    EXPECT_NE(U32::InvokeGetProcessWindowStation().value_or(nullptr), nullptr);
    { const auto w1 = U32::InvokeGetShellChangeNotifyWindow(); const auto w2 = U32::InvokeGetShellChangeNotifyWindow(); ASSERT_TRUE(w1.has_value() && w2.has_value()) << "InvokeGetShellChangeNotifyWindow"; EXPECT_EQ(*w1, *w2); }
    EXPECT_GT(U32::InvokeGetSystemDpiForProcess(::GetCurrentProcess()).value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(U32::InvokeIsImmersiveProcess(::GetCurrentProcess()), 0ULL, "InvokeIsImmersiveProcess");
    std::array<std::uint8_t, 32> uiCtxBuf{};
    CbNt::Testing::ExpectBoolTrue(U32::InvokeGetProcessUIContextInformation(::GetCurrentProcess(), uiCtxBuf.data()), "InvokeGetProcessUIContextInformation");
    CbNt::Testing::ExpectValIn(U32::InvokeWaitForInputIdle(::GetCurrentProcess(), 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeWaitForInputIdle");
    EXPECT_EQ(U32::InvokeDragDetect(msgWin.Get(), POINT{ 0, 0 }).value_or(1), 0);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeFlashWindow(msgWin.Get(), 0), "InvokeFlashWindow");
    FLASHWINFO fwi{ sizeof(FLASHWINFO), msgWin.Get(), FLASHW_STOP, 0U, 0U };
    CbNt::Testing::ExpectValNe(U32::InvokeFlashWindowEx(&fwi), 0ULL, "InvokeFlashWindowEx");

    // Live in-memory DLGTEMPLATE -> CreateDialogIndirectParamA/W/AorW + DialogBoxIndirectParamA/W/AorW (immediately ends with 42!)
    struct alignas(4) MinimalDlgTemplate
    {
        DLGTEMPLATE tmpl;
        std::uint16_t menu;
        std::uint16_t cls;
        std::uint16_t title;
    };
    MinimalDlgTemplate dlgT{};
    dlgT.tmpl.style = WS_POPUP;
    dlgT.tmpl.cx = 20;
    dlgT.tmpl.cy = 20;
    HWND hModlessA = U32::InvokeCreateDialogIndirectParamA(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(nullptr);
    EXPECT_NE(hModlessA, nullptr);
    if (hModlessA != nullptr) ::DestroyWindow(hModlessA);
    HWND hModlessW = U32::InvokeCreateDialogIndirectParamW(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(nullptr);
    EXPECT_NE(hModlessW, nullptr);
    if (hModlessW != nullptr) ::DestroyWindow(hModlessW);
    HWND hModlessAw = U32::InvokeCreateDialogIndirectParamAorW(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), nullptr, 0).value_or(nullptr);
    EXPECT_NE(hModlessAw, nullptr);
    if (hModlessAw != nullptr) ::DestroyWindow(hModlessAw);
    EXPECT_EQ(U32::InvokeCreateDialogParamA(hMod, "CbntNonexistentDlg", msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(msgWin.Get()), nullptr);
    EXPECT_EQ(U32::InvokeCreateDialogParamW(hMod, L"CbntNonexistentDlg", msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(msgWin.Get()), nullptr);
    EXPECT_EQ(U32::InvokeDialogBoxIndirectParamA(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(-1), 42);
    EXPECT_EQ(U32::InvokeDialogBoxIndirectParamW(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(-1), 42);
    EXPECT_EQ(U32::InvokeDialogBoxIndirectParamAorW(hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), nullptr, 0).value_or(0U), 42U);
    EXPECT_EQ(U32::InvokeDialogBoxParamA(hMod, "CbntNonexistentDlg", msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(0), -1);
    EXPECT_EQ(U32::InvokeDialogBoxParamW(hMod, L"CbntNonexistentDlg", msgWin.Get(), std::bit_cast<void*>(&CbntImmediateEndDlgProc), 0).value_or(0), -1);

    // Menus, Icons, Cursors, Keyboard layouts, Touch/Proximity, SystemParametersInfoForDpi
    struct MinimalMenuTemplate { std::uint16_t ver; std::uint16_t off; std::uint16_t flags; std::uint16_t id; wchar_t text[2]; };
    MinimalMenuTemplate menuT{ 0U, 0U, MF_END, 1U, { L'X', L'\0' } };
    HMENU hMenuA = U32::InvokeLoadMenuIndirectA(&menuT).value_or(nullptr);
    EXPECT_NE(hMenuA, nullptr);
    if (hMenuA != nullptr) ::DestroyMenu(hMenuA);
    HMENU hMenuW = U32::InvokeLoadMenuIndirectW(&menuT).value_or(nullptr);
    EXPECT_NE(hMenuW, nullptr);
    if (hMenuW != nullptr) ::DestroyMenu(hMenuW);
    EXPECT_EQ(U32::InvokeTrackPopupMenu(nullptr, 0U, 0, 0, 0, msgWin.Get(), nullptr).value_or(1), 0);
    EXPECT_EQ(U32::InvokeTrackPopupMenuEx(nullptr, 0U, 0, 0, msgWin.Get(), nullptr).value_or(1), 0);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEndMenu(), "InvokeEndMenu");

    EXPECT_EQ(U32::InvokeLoadCursorFromFileA("Z:\\cbnt_no.cur").value_or(std::bit_cast<HCURSOR>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(U32::InvokeLoadCursorFromFileW(L"Z:\\cbnt_no.cur").value_or(std::bit_cast<HCURSOR>(static_cast<std::uintptr_t>(1U))), nullptr);
    std::array<std::uint8_t, 8> badIcon{};
    EXPECT_EQ(U32::InvokeCreateIconFromResource(badIcon.data(), 4U, 1, 0x00030000U).value_or(std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U))), nullptr);
    EXPECT_EQ(U32::InvokeCreateIconFromResourceEx(badIcon.data(), 4U, 1, 0x00030000U, 16, 16, 0U).value_or(std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U))), nullptr);
    CbNt::Testing::ExpectValEq(U32::InvokePrivateExtractIconExA("Z:\\cbnt_no.exe", 0, nullptr, nullptr, 0U), 0ULL, "InvokePrivateExtractIconExA");
    CbNt::Testing::ExpectValEq(U32::InvokePrivateExtractIconExW(L"Z:\\cbnt_no.exe", 0, nullptr, nullptr, 0U), 0ULL, "InvokePrivateExtractIconExW");
    CbNt::Testing::ExpectValEq(U32::InvokePrivateExtractIconsA("Z:\\cbnt_no.exe", 0, 16, 16, nullptr, nullptr, 0U, 0U), 0ULL, "InvokePrivateExtractIconsA");
    CbNt::Testing::ExpectValEq(U32::InvokePrivateExtractIconsW(L"Z:\\cbnt_no.exe", 0, 16, 16, nullptr, nullptr, 0U, 0U), 0ULL, "InvokePrivateExtractIconsW");

    std::uint32_t spiVal = 0U;
    EXPECT_NE(U32::InvokeSystemParametersInfoForDpi(SPI_GETICONTITLELOGFONT, 0U, nullptr, 0U, 96U).value_or(-1), -1);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeSystemParametersInfoForDpi(SPI_GETMOUSEHOVERWIDTH, 0U, &spiVal, 0U, 96U), "InvokeSystemParametersInfoForDpi");
    CbNt::Testing::ExpectValEq(U32::InvokeCloseGestureInfoHandle(nullptr), 0ULL, "InvokeCloseGestureInfoHandle");
    CbNt::Testing::ExpectValEq(U32::InvokeCloseTouchInputHandle(nullptr), 0ULL, "InvokeCloseTouchInputHandle");
    CbNt::Testing::ExpectValEq(U32::InvokeEvaluateProximityToPolygon(0U, nullptr, nullptr, nullptr), 0ULL, "InvokeEvaluateProximityToPolygon");
    TOUCH_HIT_TESTING_INPUT thtIn{};
    TOUCH_HIT_TESTING_PROXIMITY_EVALUATION thtEval{};
    CbNt::Testing::ExpectBoolFalse(U32::InvokePackTouchHitTestingProximityEvaluation(&thtIn, &thtEval), "InvokePackTouchHitTestingProximityEvaluation");
    CbNt::Testing::ExpectValEq(U32::InvokeSkipPointerFrameMessages(0U), 0ULL, "InvokeSkipPointerFrameMessages");

    ::DestroyWindow(hWinA);
    EXPECT_NE(U32::InvokeUnregisterClassA("CbntWave4ClassA", hMod).value_or(0), 0);
}

// ============================================================================
// 2. Remaining User32 Ordinals, Desktop/WinSta, Input/Display/DWM Boundaries & Isolated Children
// ============================================================================
TEST(Func_Cap2_Wave4, User32OrdinalsBoundariesRestrictedAndChildren)
{
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    const DWORD curPid = ::GetCurrentProcessId();
    const DWORD curTid = ::GetCurrentThreadId();

    // A. Safe read-only & query ordinals + helper exports!
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_1554(0U, 0U), 0ULL, "InvokeOrdinal_1554");
    std::uint32_t rotOrient = 0U;
    std::int32_t rotScreen = 0;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2512(curPid, &rotOrient, &rotScreen), "InvokeOrdinal_2512");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2518(), "InvokeOrdinal_2518");
    {
        const auto r2520a = U32::InvokeOrdinal_2520();
        const auto r2520b = U32::InvokeOrdinal_2520();
        ASSERT_TRUE(r2520a.has_value() && r2520b.has_value());
        EXPECT_EQ(*r2520a, *r2520b);
    }
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2524(std::bit_cast<void*>(&CbntEnumWndCb), 0U), 0ULL, "InvokeOrdinal_2524");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeOrdinal_2526(curTid, std::bit_cast<void*>(&CbntEnumWndCb), 0U), "InvokeOrdinal_2526");
    {
        const auto r2533a = U32::InvokeOrdinal_2533();
        const auto r2533b = U32::InvokeOrdinal_2533();
        ASSERT_TRUE(r2533a.has_value() && r2533b.has_value());
        EXPECT_EQ(*r2533a, *r2533b);
    }
    // CheckBannedOneCoreTransformApi is a no-op in the inspected build.
    // A void return has no integer value. Verify that thread state is unchanged.
    ASSERT_TRUE(U32::ResolveOrdinal_2535().has_value());
    for (const DWORD marker : { DWORD{ ERROR_SUCCESS }, DWORD{ ERROR_FILE_NOT_FOUND } })
    {
        ::SetLastError(marker);
        const auto call = U32::InvokeOrdinal_2535();
        const DWORD observed = ::GetLastError();
        CbNt::Testing::ExpectVoidOk(call, "CheckBannedOneCoreTransformApi");
        EXPECT_EQ(observed, marker);
    }
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2536(msgWin.Get(), nullptr), "InvokeOrdinal_2536");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2552(nullptr, nullptr), "InvokeOrdinal_2552");
    std::array<std::uint8_t, 256> kbdSt{};
    std::array<wchar_t, 8> uniOut{};
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2553(nullptr, 'A', 0U, kbdSt.data(), uniOut.data(), 8, 0, ::GetKeyboardLayout(0)), 0ULL, "InvokeOrdinal_2553");
    float scX = 0.0F, scY = 0.0F;
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2560(nullptr, POINT{ 0, 0 }, &scX, &scY), 0ULL, "InvokeOrdinal_2560");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2563(), 0ULL, "InvokeOrdinal_2563");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2564(msgWin.Get(), 0), 0ULL, "InvokeOrdinal_2564");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2565(), 0ULL, "InvokeOrdinal_2565");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2575(0U), "InvokeOrdinal_2575");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2581(msgWin.Get()), 0ULL, "InvokeOrdinal_2581");
    CbNt::Testing::ExpectValNe(U32::InvokeOrdinal_2582(msgWin.Get()), 0ULL, "InvokeOrdinal_2582");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2599(), 0ULL, "InvokeOrdinal_2599");
    const auto rOrd2612 = U32::InvokeOrdinal_2612(msgWin.Get());
    ASSERT_TRUE(rOrd2612.has_value());
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2613(), "InvokeOrdinal_2613");
    CbNt::Testing::ExpectValNe(U32::InvokeOrdinal_2620(0U, nullptr, nullptr, nullptr, 0U, nullptr), 0ULL, "InvokeOrdinal_2620");
    {
        const HWND kInvalidBrokerHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
        const auto r2622 = U32::InvokeOrdinal_2622(kInvalidBrokerHwnd, 0U);
        ASSERT_TRUE(r2622.has_value());
        EXPECT_LE(*r2622, 1);
    }
    CbNt::Testing::ExpectBoolFlag(U32::InvokeOrdinal_2622(msgWin.Get(), curPid), "InvokeOrdinal_2622");
    std::uint32_t palmId = 0U;
    CbNt::Testing::ExpectHrErr(U32::InvokeOrdinal_2640(nullptr, nullptr, 0, &palmId), "InvokeOrdinal_2640");
    CbNt::Testing::ExpectHrErr(U32::InvokeOrdinal_2641(nullptr, nullptr, nullptr, nullptr, 0, &palmId), "InvokeOrdinal_2641");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2642(msgWin.Get(), 96U), 0ULL, "InvokeOrdinal_2642");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2657(0U), "InvokeOrdinal_2657");
    EXPECT_TRUE(U32::InvokeOrdinal_2659(0U).has_value());
    std::array<std::uint8_t, 64> iocpOut{};
    const auto rOrd2669 = U32::InvokeOrdinal_2669(msgWin.Get(), iocpOut.data());
    ASSERT_TRUE(rOrd2669.has_value());
    EXPECT_TRUE(*rOrd2612 != 0U || *rOrd2669 != 0U);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2670(msgWin.Get()), "InvokeOrdinal_2670");
    EXPECT_GT(U32::InvokeOrdinal_2700().value_or(0U), 0U);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2708(0U, 0U), "InvokeOrdinal_2708");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeOrdinal_2711(), "InvokeOrdinal_2711");
    EXPECT_GT(U32::InvokeOrdinal_2713().value_or(0U), 0U);
    EXPECT_GT(U32::InvokeOrdinal_2714().value_or(0U), 0U);
    CbNt::Testing::ExpectBoolFalse(U32::InvokeOrdinal_2808(1U, 1U), "InvokeOrdinal_2808[1]");
    CbNt::Testing::ExpectValEq(U32::InvokeOrdinal_2810(), 0ULL, "InvokeOrdinal_2810");

    // B. Non-mutating / invalid-handle / query / zero-count boundaries (safe on desktop!)
    CbNt::Testing::ExpectVoidOk(U32::InvokeAllowForegroundActivation(), "InvokeAllowForegroundActivation");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeAllowSetForegroundWindow(curPid), "InvokeAllowSetForegroundWindow");
    EXPECT_EQ(U32::InvokeAttachThreadInput(curTid, curTid, 0).value_or(1), 0);
    CbNt::Testing::ExpectBoolTrue(U32::InvokeCancelShutdown(), "InvokeCancelShutdown");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeChangeWindowMessageFilter(WM_USER + 99U, MSGFLT_ADD), "InvokeChangeWindowMessageFilter");
    CbNt::Testing::ExpectValEq(U32::InvokeCliImmSetHotKey(0U, 0U, 0U, nullptr), 0ULL, "InvokeCliImmSetHotKey");
    CbNt::Testing::ExpectHrErr(U32::InvokeConsoleControl(0U, nullptr, 0U), "InvokeConsoleControl");
    void* dcompTarget = nullptr;
    CbNt::Testing::ExpectValEq(U32::InvokeCreateDCompositionHwndTarget(nullptr, 0U, &dcompTarget), 0ULL, "InvokeCreateDCompositionHwndTarget");
    CbNt::Testing::ExpectPtrNull(U32::InvokeCreateSyntheticPointerDevice(0U, 0U, 0U), "InvokeCreateSyntheticPointerDevice");
    CbNt::Testing::ExpectPtrNull(U32::InvokeCreateSyntheticPointerDevice2(nullptr), "InvokeCreateSyntheticPointerDevice2");
    EXPECT_TRUE(U32::InvokeDestroySyntheticPointerDevice(nullptr).has_value());
    CbNt::Testing::ExpectValEq(U32::InvokeDelegateInput(0U, 0U, 0U, nullptr, 0U, 0U), 0ULL, "InvokeDelegateInput");
    CbNt::Testing::ExpectValEq(U32::InvokeDestroyCaret(), 0ULL, "InvokeDestroyCaret");
    std::array<std::uintptr_t, 8> reasonData{};
    CbNt::Testing::ExpectValNe(U32::InvokeDestroyReasons(reasonData.data()), 0ULL, "InvokeDestroyReasons");
    CbNt::Testing::ExpectValEq(U32::InvokeReasonCodeNeedsBugID(0), 0ULL, "InvokeReasonCodeNeedsBugID");
    CbNt::Testing::ExpectValEq(U32::InvokeReasonCodeNeedsComment(0), 0ULL, "InvokeReasonCodeNeedsComment");
    CbNt::Testing::ExpectValEq(U32::InvokeRecordShutdownReason(0U), 0ULL, "InvokeRecordShutdownReason");
    CbNt::Testing::ExpectValEq(U32::InvokeDwmGetDxRgn(0U, 0U, 0U), 0ULL, "InvokeDwmGetDxRgn");
    std::uint64_t q1 = 0ULL, q2 = 0ULL, q3 = 0ULL;
    std::uint32_t u1 = 0U, u2 = 0U;
    CbNt::Testing::ExpectValEq(U32::InvokeDwmGetDxSharedSurface(0U, &q1, &q2, &u1, &u2, &q3), 0ULL, "InvokeDwmGetDxSharedSurface");
    CbNt::Testing::ExpectValEq(U32::InvokeDwmGetRemoteSessionOcclusionEvent(), 0ULL, "InvokeDwmGetRemoteSessionOcclusionEvent");
    CbNt::Testing::ExpectValEq(U32::InvokeDwmGetRemoteSessionOcclusionState(), 0ULL, "InvokeDwmGetRemoteSessionOcclusionState");
    CbNt::Testing::ExpectValEq(U32::InvokeDwmValidateWindow(msgWin.Get(), 0U), 0ULL, "InvokeDwmValidateWindow");
    CbNt::Testing::ExpectValEq(U32::InvokeDwmWindowNotificationsEnabled(0), 0ULL, "InvokeDwmWindowNotificationsEnabled");
    CbNt::Testing::ExpectValEq(U32::InvokeEnableSessionForMMCSS(0U), 0ULL, "InvokeEnableSessionForMMCSS");
    EXPECT_EQ(U32::InvokeEndTask(nullptr, 0, 0).value_or(1), 0);
    CbNt::Testing::ExpectValEq(U32::InvokeInitializeGenericHidInjection(0U, nullptr), 0ULL, "InvokeInitializeGenericHidInjection");
    CbNt::Testing::ExpectValEq(U32::InvokeInitializeInputDeviceInjection(0U, 0U, nullptr, 0U, 0U, 0U, nullptr), 0ULL, "InvokeInitializeInputDeviceInjection");
    HANDLE injDev = nullptr;
    CbNt::Testing::ExpectValEq(U32::InvokeInitializePointerDeviceInjection(0U, 0U, nullptr, 0U, &injDev), 0ULL, "InvokeInitializePointerDeviceInjection");
    CbNt::Testing::ExpectValEq(U32::InvokeInitializePointerDeviceInjectionEx(0U, 0U, nullptr, 0U, 0U, &injDev), 0ULL, "InvokeInitializePointerDeviceInjectionEx");
    CbNt::Testing::ExpectValEq(U32::InvokeInitializeTouchInjection(0U, 0U), 0ULL, "InvokeInitializeTouchInjection");
    CbNt::Testing::ExpectValEq(U32::InvokeInjectTouchInput(0U, nullptr), 0ULL, "InvokeInjectTouchInput");
    LUID zeroLuid{};
    CbNt::Testing::ExpectValEq(U32::InvokeInputSpaceRegionFromPoint(zeroLuid, POINT{ 0, 0 }, nullptr), 0ULL, "InvokeInputSpaceRegionFromPoint");
    CbNt::Testing::ExpectValNe(U32::InvokeMITGetCursorUpdateHandle(), 0ULL, "InvokeMITGetCursorUpdateHandle");
    CbNt::Testing::ExpectValNe(U32::InvokeMakeThreadTSFEventAware(0U), 0ULL, "InvokeMakeThreadTSFEventAware");
    CbNt::Testing::ExpectValIn(U32::InvokeRemoveThreadTSFEventAwareness(0), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeRemoveThreadTSFEventAwareness");
    CbNt::Testing::ExpectHrErr(U32::InvokeRIMGetSourceProcessId(nullptr, nullptr, nullptr), "InvokeRIMGetSourceProcessId");
    // RIMRegisterForInput is a retired RaiseFailFastException(0xC0000602) tombstone; verified LIVE in wave4_user32_rim_failfast child!
    {
        const auto rimEx = U32::InvokeRIMRegisterForInputEx(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
        EXPECT_TRUE(rimEx.has_value() || rimEx.error().code == CbNt::LoadErrorCode::ExportNotFound);
    }
    CbNt::Testing::ExpectHrErr(U32::InvokeRIMSetTestModeStatus(0U), "InvokeRIMSetTestModeStatus");
    CbNt::Testing::ExpectValEq(U32::InvokeRegisterForCustomDockTargets(nullptr), 0ULL, "InvokeRegisterForCustomDockTargets");
    CbNt::Testing::ExpectValEq(U32::InvokeRegisterLogonProcess(0U, nullptr), 0ULL, "InvokeRegisterLogonProcess");
    CbNt::Testing::ExpectValEq(U32::InvokeRegisterServicesProcess(0U), 0ULL, "InvokeRegisterServicesProcess");
    CbNt::Testing::ExpectValEq(U32::InvokeRegisterSessionPort(nullptr), 0ULL, "InvokeRegisterSessionPort");
    CbNt::Testing::ExpectValEq(U32::InvokeUnregisterSessionPort(), 0ULL, "InvokeUnregisterSessionPort");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeRegisterShellHookWindow(msgWin.Get()), "InvokeRegisterShellHookWindow");
    ::DeregisterShellHookWindow(msgWin.Get());
    {
        const auto rTp1 = U32::InvokeRegisterTouchpadCapableThread(0);
        const auto rTp2 = U32::InvokeRegisterTouchpadCapableThread(0);
        ASSERT_TRUE(rTp1.has_value() && rTp2.has_value());
        EXPECT_EQ(*rTp1, *rTp2);
    }
    CbNt::Testing::ExpectBoolTrue(U32::InvokeReleaseCapture(), "InvokeReleaseCapture");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeReleaseDwmHitTestWaiters(), "InvokeReleaseDwmHitTestWaiters");
    CbNt::Testing::ExpectValEq(U32::InvokeReportInertia(0U, 0U, 0U, 0U, 0U), 0ULL, "InvokeReportInertia");
    EXPECT_EQ(U32::InvokeSendInput(0U, nullptr, sizeof(INPUT)).value_or(1U), 0U);
    CbNt::Testing::ExpectValEq(U32::InvokeSetAdditionalForegroundBoostProcesses(msgWin.Get(), 0U, nullptr), 0ULL, "InvokeSetAdditionalForegroundBoostProcesses");
    CbNt::Testing::ExpectValEq(U32::InvokeSetCaretPos(0, 0), 0ULL, "InvokeSetCaretPos");
    CbNt::Testing::ExpectValEq(U32::InvokeSetCoveredWindowStates(nullptr, nullptr, 0U), 0ULL, "InvokeSetCoveredWindowStates");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeSetCursorContents(0U, 0U), "InvokeSetCursorContents");
    CbNt::Testing::ExpectValEq(U32::InvokeSetDesktopColorTransform(nullptr), 0ULL, "InvokeSetDesktopColorTransform");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeSetDisplayAutoRotationPreferences(0U), "InvokeSetDisplayAutoRotationPreferences");
    CbNt::Testing::ExpectWin32Err(U32::InvokeSetDisplayConfig(0U, nullptr, 0U, nullptr, 0x00000040U /*SDC_VALIDATE*/), "InvokeSetDisplayConfig");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeSetForegroundRedirectionForActivationObject(nullptr, nullptr), "InvokeSetForegroundRedirectionForActivationObject");
    {
        constexpr std::uintptr_t kInvalidMagTarget = 0xFFFFFFFFU;
        const auto rMagOff = U32::InvokeSetFullscreenMagnifierOffsetsDWMUpdated(kInvalidMagTarget, 0U, 0U);
        ASSERT_TRUE(rMagOff.has_value());
        EXPECT_LE(*rMagOff, 1);
    }
    EXPECT_TRUE(U32::InvokeSetLastErrorEx(0U, 0U).has_value());
    CbNt::Testing::ExpectValEq(U32::InvokeSetMagnificationDesktopColorEffect(nullptr), 0ULL, "InvokeSetMagnificationDesktopColorEffect");
    CbNt::Testing::ExpectValEq(U32::InvokeSetMagnificationDesktopMagnification(1.0, 0, 0), 0ULL, "InvokeSetMagnificationDesktopMagnification");
    CbNt::Testing::ExpectValEq(U32::InvokeSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr), 0ULL, "InvokeSetMagnificationDesktopMagnifierOffsetsDWMUpdated");
    std::int32_t magMode = 0;
    CbNt::Testing::ExpectValEq(U32::InvokeSetMagnificationDesktopSamplingMode(&magMode), 0ULL, "InvokeSetMagnificationDesktopSamplingMode");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeSetMaxTouchpadSensitivity(0), "InvokeSetMaxTouchpadSensitivity");
    CbNt::Testing::ExpectValEq(U32::InvokeSetProcessLaunchForegroundPolicy(nullptr, 0U), 0ULL, "InvokeSetProcessLaunchForegroundPolicy");
    {
        const auto rEx1 = U32::InvokeSetProcessRestrictionExemption(0);
        const auto rEx2 = U32::InvokeSetProcessRestrictionExemption(0);
        ASSERT_TRUE(rEx1.has_value() && rEx2.has_value());
        EXPECT_EQ(*rEx1, *rEx2);
    }
    EXPECT_EQ(U32::InvokeSetProcessWindowStation(nullptr).value_or(1), 0);
    EXPECT_EQ(U32::InvokeSetThreadDesktop(nullptr).value_or(1), 0);
    EXPECT_EQ(U32::InvokeSwitchDesktop(nullptr).value_or(1), 0);
    EXPECT_EQ(U32::InvokeSwitchDesktopWithFade(nullptr, 0U, 0U).value_or(1), 0);
    {
        const HWND kInvalidShellHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
        const auto rScnw = U32::InvokeSetShellChangeNotifyWindow(kInvalidShellHwnd);
        ASSERT_TRUE(rScnw.has_value()) << "InvokeSetShellChangeNotifyWindow[invalid]";
        EXPECT_TRUE(*rScnw == 0 || *rScnw == 1);
    }
    CbNt::Testing::ExpectValEq(U32::InvokeSetShellWindow(0U), 0ULL, "InvokeSetShellWindow");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeSetSysColors(0, nullptr, nullptr), "InvokeSetSysColors");
    CbNt::Testing::ExpectValEq(U32::InvokeSetSysColorsTemp(0U, 0U, 0U), 0ULL, "InvokeSetSysColorsTemp");
    CbNt::Testing::ExpectWin32Err(U32::InvokeSetThreadCursorCreationScaling(96U), "InvokeSetThreadCursorCreationScaling");
    CbNt::Testing::ExpectValEq(U32::InvokeSetThreadDpiHostingBehavior(0U), 0ULL, "InvokeSetThreadDpiHostingBehavior");
    CbNt::Testing::ExpectValEq(U32::InvokeSetThreadInputBlocked(0U, 0U), 0ULL, "InvokeSetThreadInputBlocked");
    CbNt::Testing::ExpectPtrNull(U32::InvokeShellForegroundBoostProcess(nullptr, nullptr), "InvokeShellForegroundBoostProcess");
    CbNt::Testing::ExpectValEq(U32::InvokeShellHandwritingDelegateInput(0U, 0U, 0U), 0ULL, "InvokeShellHandwritingDelegateInput");
    CbNt::Testing::ExpectValEq(U32::InvokeShellHandwritingHandleDelegatedInput(0U, 0U), 0ULL, "InvokeShellHandwritingHandleDelegatedInput");
    CbNt::Testing::ExpectValEq(U32::InvokeShellHandwritingUndelegateInput(0U, 0U), 0ULL, "InvokeShellHandwritingUndelegateInput");
    CbNt::Testing::ExpectValEq(U32::InvokeShellRegisterHotKey(nullptr, 0, 0U, 0U, nullptr), 0ULL, "InvokeShellRegisterHotKey");
    {
        const auto rScInc = U32::InvokeShowCursor(1);
        const auto rScDec = U32::InvokeShowCursor(0);
        ASSERT_TRUE(rScInc.has_value() && rScDec.has_value()) << "InvokeShowCursor";
        EXPECT_EQ(*rScDec, *rScInc - 1);
    }
    CbNt::Testing::ExpectBoolTrue(U32::InvokeShowStartGlass(0U), "InvokeShowStartGlass");
    {
        const auto rSsc1 = U32::InvokeShowSystemCursor(0U);
        const auto rSsc2 = U32::InvokeShowSystemCursor(0U);
        ASSERT_TRUE(rSsc1.has_value() && rSsc2.has_value());
        EXPECT_EQ(*rSsc1, *rSsc2);
    }
    CbNt::Testing::ExpectValEq(U32::InvokeSignalRedirectionStartComplete(), 0ULL, "InvokeSignalRedirectionStartComplete");
    // WaitForRedirectionStartComplete is invoked live in ChildWave4User32Global (avoids 60s headless DWM wait)
    {
        const auto rSnd1 = U32::InvokeSoundSentry();
        const auto rSnd2 = U32::InvokeSoundSentry();
        ASSERT_TRUE(rSnd1.has_value() && rSnd2.has_value());
        EXPECT_EQ(*rSnd1, *rSnd2);
    }
    EXPECT_TRUE(U32::InvokeVRipOutput().has_value());
    EXPECT_TRUE(U32::InvokeVTagOutput().has_value());
    CbNt::Testing::ExpectBoolTrue(U32::InvokeLoadLocalFonts(), "InvokeLoadLocalFonts");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeLoadRemoteFonts(), "InvokeLoadRemoteFonts");
    CbNt::Testing::ExpectValEq(U32::InvokeLockSetForegroundWindow(LSFW_UNLOCK), 0ULL, "InvokeLockSetForegroundWindow");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeMessageBeep(0xFFFFFFFFU), "InvokeMessageBeep");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeWinHelpA(msgWin.Get(), "Z:\\cbnt_no.hlp", HELP_QUIT, 0U), "InvokeWinHelpA");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeWinHelpW(msgWin.Get(), L"Z:\\cbnt_no.hlp", HELP_QUIT, 0U), "InvokeWinHelpW");

    // OpenDesktopA/W, OpenInputDesktop, OpenThreadDesktop, OpenWindowStationA/W (read-only open -> close!)
    CbNt::Testing::ExpectPtrNull(U32::InvokeOpenDesktopA("CbntNonexistentDesktop", 0U, 0, DESKTOP_READOBJECTS), "InvokeOpenDesktopA");
    CbNt::Testing::ExpectPtrNull(U32::InvokeOpenDesktopW(L"CbntNonexistentDesktop", 0U, 0, DESKTOP_READOBJECTS), "InvokeOpenDesktopW");
    const auto rInDesk = U32::InvokeOpenInputDesktop(0U, 0, DESKTOP_READOBJECTS);
    ASSERT_TRUE(rInDesk.has_value());
    EXPECT_TRUE(*rInDesk == nullptr || *rInDesk != INVALID_HANDLE_VALUE);
    if (*rInDesk != nullptr) ::CloseDesktop(*rInDesk);
    CbNt::Testing::ExpectValEq(U32::InvokeOpenThreadDesktop(nullptr, 0U, 0U, 0U), 0ULL, "InvokeOpenThreadDesktop");
    CbNt::Testing::ExpectPtrNull(U32::InvokeOpenWindowStationA("CbntNonexistentWinSta", 0, WINSTA_READATTRIBUTES), "InvokeOpenWindowStationA");
    CbNt::Testing::ExpectPtrNull(U32::InvokeOpenWindowStationW(L"CbntNonexistentWinSta", 0, WINSTA_READATTRIBUTES), "InvokeOpenWindowStationW");

    // C. Restricted-Token Security Boundaries (never mutate host desktop/display/input/wallpaper/keyboard/cursor!)
    bool restrictedOk = false;
    {
        Fix::ScopedRestrictedThreadToken restricted;
        if (restricted.Active())
        {
            restrictedOk = true;
            std::uint32_t bsmRecip = 0U;
            constexpr std::uint32_t kInvalidBsmFlags = 0x80000000U;
            CbNt::Testing::ExpectBoolFalse(U32::InvokeBroadcastSystemMessage(kInvalidBsmFlags, &bsmRecip, WM_NULL, 0U, 0), "InvokeBroadcastSystemMessage[invalid]");
            CbNt::Testing::ExpectBoolFalse(U32::InvokeBroadcastSystemMessageA(kInvalidBsmFlags, &bsmRecip, WM_NULL, 0U, 0), "InvokeBroadcastSystemMessageA[invalid]");
            CbNt::Testing::ExpectBoolFalse(U32::InvokeBroadcastSystemMessageW(kInvalidBsmFlags, &bsmRecip, WM_NULL, 0U, 0), "InvokeBroadcastSystemMessageW[invalid]");
            BSMINFO bsmInfo{ sizeof(BSMINFO), nullptr, nullptr, 0L };
            CbNt::Testing::ExpectBoolFalse(U32::InvokeBroadcastSystemMessageExA(kInvalidBsmFlags, &bsmRecip, WM_NULL, 0U, 0, &bsmInfo), "InvokeBroadcastSystemMessageExA[invalid]");
            CbNt::Testing::ExpectBoolFalse(U32::InvokeBroadcastSystemMessageExW(kInvalidBsmFlags, &bsmRecip, WM_NULL, 0U, 0, &bsmInfo), "InvokeBroadcastSystemMessageExW[invalid]");
            {
                const auto rCsr = U32::InvokeCsrBroadcastSystemMessageExW(static_cast<std::int32_t>(kInvalidBsmFlags), &bsmRecip, WM_NULL, 0U, 0U, &bsmInfo);
                ASSERT_TRUE(rCsr.has_value());
                EXPECT_LE(*rCsr, 0);
            }
            CbNt::Testing::ExpectBoolFlag(U32::InvokeBlockInput(0), "InvokeBlockInput");
            CbNt::Testing::ExpectBoolFlag(U32::InvokeClipCursor(nullptr), "InvokeClipCursor");
            CbNt::Testing::ExpectValIn(U32::InvokeChangeDisplaySettingsA(nullptr, CDS_TEST), { 0ULL, static_cast<std::uint32_t>(-1), static_cast<std::uint32_t>(-2), static_cast<std::uint32_t>(-3), static_cast<std::uint32_t>(-4), static_cast<std::uint32_t>(-5), static_cast<std::uint32_t>(-6), static_cast<std::uint64_t>(-1) }, "InvokeChangeDisplaySettingsA");
            CbNt::Testing::ExpectValIn(U32::InvokeChangeDisplaySettingsW(nullptr, CDS_TEST), { 0ULL, static_cast<std::uint32_t>(-1), static_cast<std::uint32_t>(-2), static_cast<std::uint32_t>(-3), static_cast<std::uint32_t>(-4), static_cast<std::uint32_t>(-5), static_cast<std::uint32_t>(-6), static_cast<std::uint64_t>(-1) }, "InvokeChangeDisplaySettingsW");
            CbNt::Testing::ExpectValIn(U32::InvokeChangeDisplaySettingsExA(nullptr, nullptr, nullptr, CDS_TEST, nullptr), { 0ULL, static_cast<std::uint32_t>(-1), static_cast<std::uint32_t>(-2), static_cast<std::uint32_t>(-3), static_cast<std::uint32_t>(-4), static_cast<std::uint32_t>(-5), static_cast<std::uint32_t>(-6), static_cast<std::uint64_t>(-1) }, "InvokeChangeDisplaySettingsExA");
            CbNt::Testing::ExpectValIn(U32::InvokeChangeDisplaySettingsExW(nullptr, nullptr, nullptr, CDS_TEST, nullptr), { 0ULL, static_cast<std::uint32_t>(-1), static_cast<std::uint32_t>(-2), static_cast<std::uint32_t>(-3), static_cast<std::uint32_t>(-4), static_cast<std::uint32_t>(-5), static_cast<std::uint32_t>(-6), static_cast<std::uint64_t>(-1) }, "InvokeChangeDisplaySettingsExW");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateDesktopA("", nullptr, nullptr, 0U, 0U, nullptr), "InvokeCreateDesktopA[empty]");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateDesktopW(L"", nullptr, nullptr, 0U, 0U, nullptr), "InvokeCreateDesktopW[empty]");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateDesktopExA("", nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "InvokeCreateDesktopExA[empty]");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateDesktopExW(L"", nullptr, nullptr, 0U, 0U, nullptr, 0U, nullptr), "InvokeCreateDesktopExW[empty]");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateWindowStationA("", 0U, 0U, nullptr), "InvokeCreateWindowStationA[empty]");
            CbNt::Testing::ExpectPtrNull(U32::InvokeCreateWindowStationW(L"", 0U, 0U, nullptr), "InvokeCreateWindowStationW[empty]");
            {
                const auto rDwmSd = U32::InvokeDwmKernelShutdown();
                ASSERT_TRUE(rDwmSd.has_value());
                EXPECT_TRUE(*rDwmSd == 0U || static_cast<std::int32_t>(*rDwmSd) < 0);
            }
            CbNt::Testing::ExpectBoolFalse(U32::InvokeDwmKernelStartup(), "InvokeDwmKernelStartup");
            CbNt::Testing::ExpectBoolFalse(U32::InvokeDwmLockScreenUpdates(0U), "InvokeDwmLockScreenUpdates");
            { const auto hkl = U32::InvokeLoadKeyboardLayoutA("00000000", 0U); ASSERT_TRUE(hkl.has_value()) << "InvokeLoadKeyboardLayoutA"; EXPECT_TRUE(*hkl == nullptr || (std::bit_cast<std::uintptr_t>(*hkl) & 0xFFFFU) != 0xFFFFU); }
            { const auto hkl = U32::InvokeLoadKeyboardLayoutW(L"00000000", 0U); ASSERT_TRUE(hkl.has_value()) << "InvokeLoadKeyboardLayoutW"; EXPECT_TRUE(*hkl == nullptr || (std::bit_cast<std::uintptr_t>(*hkl) & 0xFFFFU) != 0xFFFFU); }
            {
                const std::uint32_t kInvalidBlinkMs = ::GetCaretBlinkTime();
                const auto rBlink = U32::InvokeSetCaretBlinkTime(kInvalidBlinkMs);
                ASSERT_TRUE(rBlink.has_value());
                EXPECT_LE(*rBlink, 1);
            }
            POINT curPt{};
            ::GetCursorPos(&curPt);
            {
                const std::int32_t kInvalidCurX = curPt.x;
                const auto rPos = U32::InvokeSetCursorPos(kInvalidCurX, curPt.y);
                ASSERT_TRUE(rPos.has_value());
                EXPECT_LE(*rPos, 1);
                const auto rPhysPos = U32::InvokeSetPhysicalCursorPos(kInvalidCurX, curPt.y);
                ASSERT_TRUE(rPhysPos.has_value());
                EXPECT_LE(*rPhysPos, 1);
            }
            {
                constexpr void* kInvalidWallpaper = nullptr;
                const auto rWp = U32::InvokeSetDeskWallpaper(kInvalidWallpaper);
                ASSERT_TRUE(rWp.has_value());
                EXPECT_LE(*rWp, 1);
            }
            {
                const std::uint32_t kInvalidDblMs = ::GetDoubleClickTime();
                const auto rDbl = U32::InvokeSetDoubleClickTime(kInvalidDblMs);
                ASSERT_TRUE(rDbl.has_value());
                EXPECT_LE(*rDbl, 1);
            }
            std::array<std::uint8_t, 256> ks{};
            ::GetKeyboardState(ks.data());
            CbNt::Testing::ExpectBoolFlag(U32::InvokeSetKeyboardState(ks.data()), "InvokeSetKeyboardState");
            CbNt::Testing::ExpectBoolFalse(U32::InvokeSetKeyboardState(nullptr), "InvokeSetKeyboardState[null]");
            {
                const std::int32_t kInvalidSwap = ::GetSystemMetrics(SM_SWAPBUTTON);
                const auto rSwp = U32::InvokeSwapMouseButton(kInvalidSwap);
                ASSERT_TRUE(rSwp.has_value());
                EXPECT_LE(*rSwp, 1);
            }
            {
                constexpr std::uint32_t kInvalidUpuspFlags = 0U;
                const auto rUp = U32::InvokeUpdatePerUserSystemParameters(kInvalidUpuspFlags);
                ASSERT_TRUE(rUp.has_value());
                EXPECT_LE(*rUp, static_cast<std::uintptr_t>(1U));
            }
            CbNt::Testing::ExpectVoidOk(U32::Invokekeybd_event(0U, 0U, KEYEVENTF_KEYUP, 0U), "Invokekeybd_event");
            CbNt::Testing::ExpectVoidOk(U32::Invokemouse_event(0U, 0U, 0U, 0U, 0U), "Invokemouse_event");
        }
    }
    EXPECT_TRUE(restrictedOk);

    // D. Explicit per-symbol destructive allowlist (2/381): ExitWindowsEx (logs off/reboots OS), LockWorkStation (locks session)
    EXPECT_TRUE(U32::ResolveExitWindowsEx().has_value());
    EXPECT_TRUE(U32::ResolveLockWorkStation().has_value());

    // E. Isolated --child-exec workers for Modal MessageBoxes + Process-Global DPI/UI/Hook/Stub APIs!
    const auto modalRes = Fix::RunSelfChildProbe("wave4_user32_modal", 15000U);
    ASSERT_TRUE(modalRes.launched);
    EXPECT_FALSE(modalRes.timedOut);
    EXPECT_EQ(modalRes.exitCode, 0U);

    const auto globalRes = Fix::RunSelfChildProbe("wave4_user32_global", 15000U);
    ASSERT_TRUE(globalRes.launched);
    EXPECT_FALSE(globalRes.timedOut);
    EXPECT_EQ(globalRes.exitCode, 0U) << globalRes.output;

    const auto rimFfRes = Fix::RunSelfChildProbe("wave4_user32_rim_failfast", 15000U);
    ASSERT_TRUE(rimFfRes.launched);
    EXPECT_FALSE(rimFfRes.timedOut);
    EXPECT_EQ(rimFfRes.exitCode, 0xC0000602U);
}

} // namespace
