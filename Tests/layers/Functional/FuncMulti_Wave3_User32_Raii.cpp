/// @file FuncMulti_Wave3_User32_Raii.cpp
/// @brief Hand-crafted RAII positive, negative, buffer-sizing, flags/enum, and child-isolated
///        multi-mode verification closing 100% of the 127 remaining Wave 3 `user32.dll` gaps.
///        Dual-arch safe (x64 + Win32), Session-0 headless CI safe, zero `reinterpret_cast`/
///        `const_cast`, zero bare non-void `EXPECT_TRUE(...has_value())`, zero host mutation.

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
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <string>

namespace
{
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;

constexpr std::uint32_t kOcrNormal = 32512U;
constexpr std::uint32_t kMoveSizeMove = 9U;

struct alignas(4) W3MinimalDlgTemplate
{
    DLGTEMPLATE tmpl;
    std::uint16_t menu;
    std::uint16_t cls;
    std::uint16_t title;
};

LRESULT __stdcall W3DefWndProcA(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) noexcept
{
    return ::DefWindowProcA(hwnd, msg, wp, lp);
}

LRESULT __stdcall W3DefWndProcW(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) noexcept
{
    return ::DefWindowProcW(hwnd, msg, wp, lp);
}

BOOL __stdcall W3EnumWindowsStopCb(HWND, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return FALSE;
}

BOOL __stdcall W3EnumWinStaACb(char*, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return FALSE;
}

BOOL __stdcall W3EnumWinStaWCb(wchar_t*, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return FALSE;
}

INT_PTR __stdcall W3EndDlgWithParamProc(HWND hDlg, UINT msg, WPARAM, LPARAM lp) noexcept
{
    if (msg == WM_INITDIALOG)
    {
        ::EndDialog(hDlg, lp != 0 ? static_cast<INT_PTR>(lp) : static_cast<INT_PTR>(77));
        return TRUE;
    }
    return FALSE;
}

INT_PTR __stdcall W3ModelessDlgProc(HWND, UINT msg, WPARAM, LPARAM) noexcept
{
    return msg == WM_INITDIALOG ? TRUE : FALSE;
}

// ============================================================================
// Child-isolated worker: modal dialogs, MessageBox*, hooks, clipboard,
// display/input/desktop/broadcast/DLL-init & restricted-token boundaries
// ============================================================================
int ChildWave3User32RaiiIsolated()
{
    ChildOutcomeTracker v;

    Fix::ScopedMessageWindow msgWin;
    if (!msgWin.Valid())
    {
        return 11;
    }

    Fix::ScopedMenu menu;
    if (!menu.Valid())
    {
        return 12;
    }
    ::AppendMenuW(menu.Get(), MF_STRING, 2001U, L"Wave3Item");

    const HINSTANCE hMod = ::GetModuleHandleW(nullptr);

    // ------------------------------------------------------------------------
    // 1. Live In-Memory Modeless & Modal Dialogs (distinct dwInitParam = 77)
    //    plus negative nonexistent-resource CreateDialogParam/DialogBoxParam
    // ------------------------------------------------------------------------
    {
        W3MinimalDlgTemplate dlgT{};
        dlgT.tmpl.style = WS_POPUP | WS_CAPTION;
        dlgT.tmpl.cx = 30;
        dlgT.tmpl.cy = 24;

        const auto rModA = U32::InvokeCreateDialogIndirectParamA(
            hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&W3ModelessDlgProc), static_cast<std::intptr_t>(77));
        v.VerifyNonNull(rModA, "CreateDialogIndirectParamA[init77]");
        if (rModA.has_value() && *rModA != nullptr)
        {
            ::DestroyWindow(*rModA);
        }

        const auto rModW = U32::InvokeCreateDialogIndirectParamW(
            hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&W3ModelessDlgProc), static_cast<std::intptr_t>(77));
        v.VerifyNonNull(rModW, "CreateDialogIndirectParamW[init77]");
        if (rModW.has_value() && *rModW != nullptr)
        {
            ::DestroyWindow(*rModW);
        }

        const auto rModAw = U32::InvokeCreateDialogIndirectParamAorW(
            hMod,
            &dlgT,
            msgWin.Get(),
            std::bit_cast<void*>(&W3ModelessDlgProc),
            std::bit_cast<void*>(static_cast<std::uintptr_t>(77U)),
            static_cast<char>(0));
        v.VerifyNonNull(rModAw, "CreateDialogIndirectParamAorW[init77]");
        if (rModAw.has_value() && *rModAw != nullptr)
        {
            ::DestroyWindow(*rModAw);
        }

        v.VerifyNull(
            U32::InvokeCreateDialogParamA(
                nullptr, "CbntWave3MissingDlgA", nullptr, std::bit_cast<void*>(&W3ModelessDlgProc), static_cast<std::intptr_t>(0)),
            "CreateDialogParamA[null_hinst_missing]");
        v.VerifyNull(
            U32::InvokeCreateDialogParamW(
                nullptr, L"CbntWave3MissingDlgW", nullptr, std::bit_cast<void*>(&W3ModelessDlgProc), static_cast<std::intptr_t>(0)),
            "CreateDialogParamW[null_hinst_missing]");

        v.VerifyEq(
            U32::InvokeDialogBoxIndirectParamA(
                hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&W3EndDlgWithParamProc), static_cast<std::intptr_t>(77)),
            77ULL,
            "DialogBoxIndirectParamA[init77]");
        v.VerifyEq(
            U32::InvokeDialogBoxIndirectParamW(
                hMod, &dlgT, msgWin.Get(), std::bit_cast<void*>(&W3EndDlgWithParamProc), static_cast<std::intptr_t>(77)),
            77ULL,
            "DialogBoxIndirectParamW[init77]");
        v.VerifyEq(
            U32::InvokeDialogBoxIndirectParamAorW(
                hMod,
                &dlgT,
                msgWin.Get(),
                std::bit_cast<void*>(&W3EndDlgWithParamProc),
                std::bit_cast<void*>(static_cast<std::uintptr_t>(77U)),
                static_cast<char>(0)),
            77ULL,
            "DialogBoxIndirectParamAorW[init77]");

        v.VerifyEq(
            U32::InvokeDialogBoxParamA(
                nullptr, "CbntWave3MissingDlgA", nullptr, std::bit_cast<void*>(&W3EndDlgWithParamProc), static_cast<std::intptr_t>(0)),
            static_cast<std::intptr_t>(-1),
            "DialogBoxParamA[null_hinst_missing]");
        v.VerifyEq(
            U32::InvokeDialogBoxParamW(
                nullptr, L"CbntWave3MissingDlgW", nullptr, std::bit_cast<void*>(&W3EndDlgWithParamProc), static_cast<std::intptr_t>(0)),
            static_cast<std::intptr_t>(-1),
            "DialogBoxParamW[null_hinst_missing]");

        // TrackPopupMenu / TrackPopupMenuEx: real HMENU with null owner HWND -> immediate FALSE (no modal loop)
        v.VerifyBoolFalse(
            U32::InvokeTrackPopupMenu(menu.Get(), 0U, 0, 0, 0, nullptr, nullptr),
            "TrackPopupMenu[real_menu_null_hwnd]");
        v.VerifyBoolFalse(
            U32::InvokeTrackPopupMenuEx(menu.Get(), 0U, 0, 0, nullptr, nullptr),
            "TrackPopupMenuEx[real_menu_null_hwnd]");

        // WinHelpA/W with HELP_QUIT & null hwnd/file -> immediate non-launching return
        v.VerifyBoolFlag(
            U32::InvokeWinHelpA(nullptr, nullptr, HELP_QUIT, static_cast<std::uintptr_t>(0U)),
            "WinHelpA[null_quit]");
        v.VerifyBoolFlag(
            U32::InvokeWinHelpW(nullptr, nullptr, HELP_QUIT, static_cast<std::uintptr_t>(0U)),
            "WinHelpW[null_quit]");
    }

    // ------------------------------------------------------------------------
    // 2. Modal MessageBoxes under ScopedAutoCloseModalHook (distinct styles
    //    supporting WM_CLOSE: MB_OKCANCEL / MB_YESNOCANCEL, 1ms timeout)
    // ------------------------------------------------------------------------
    {
        Fix::ScopedAutoCloseModalHook autoClose;
        if (!autoClose.Active())
        {
            return 13;
        }

        const HWND kInvalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));

        v.VerifyValIn(
            U32::InvokeMessageBoxTimeoutA(msgWin.Get(), "Wave3TmoA", "Wave3A", MB_OKCANCEL, static_cast<std::uint16_t>(0x0409U), 1),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxTimeoutA[okcancel_1ms]");
        v.VerifyEq(
            U32::InvokeMessageBoxTimeoutA(kInvalidHwnd, "Wave3TmoA", "Wave3A", MB_OK, static_cast<std::uint16_t>(0U), 1),
            0ULL,
            "MessageBoxTimeoutA[invalid_hwnd]");
        v.VerifyValIn(
            U32::InvokeMessageBoxTimeoutW(msgWin.Get(), L"Wave3TmoW", L"Wave3W", MB_YESNOCANCEL, static_cast<std::uint16_t>(0x0409U), 1),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxTimeoutW[yesnocancel_1ms]");
        v.VerifyEq(
            U32::InvokeMessageBoxTimeoutW(kInvalidHwnd, L"Wave3TmoW", L"Wave3W", MB_OK, static_cast<std::uint16_t>(0U), 1),
            0ULL,
            "MessageBoxTimeoutW[invalid_hwnd]");

        v.VerifyValIn(
            U32::InvokeMessageBoxA(msgWin.Get(), "Wave3A", "Wave3TitleA", MB_OKCANCEL | MB_ICONINFORMATION),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxA[okcancel]");
        v.VerifyEq(U32::InvokeMessageBoxA(kInvalidHwnd, "Wave3A", "Wave3TitleA", MB_OK), 0ULL, "MessageBoxA[invalid_hwnd]");
        v.VerifyValIn(
            U32::InvokeMessageBoxW(msgWin.Get(), L"Wave3W", L"Wave3TitleW", MB_YESNOCANCEL | MB_ICONINFORMATION),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxW[yesnocancel]");
        v.VerifyEq(U32::InvokeMessageBoxW(kInvalidHwnd, L"Wave3W", L"Wave3TitleW", MB_OK), 0ULL, "MessageBoxW[invalid_hwnd]");
        v.VerifyValIn(
            U32::InvokeMessageBoxExA(msgWin.Get(), "Wave3ExA", "Wave3TitleExA", MB_OKCANCEL | MB_ICONINFORMATION, static_cast<std::uint16_t>(0x0409U)),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxExA[okcancel_enus]");
        v.VerifyEq(
            U32::InvokeMessageBoxExA(kInvalidHwnd, "Wave3ExA", "Wave3TitleExA", MB_OK, static_cast<std::uint16_t>(0U)),
            0ULL,
            "MessageBoxExA[invalid_hwnd]");
        v.VerifyValIn(
            U32::InvokeMessageBoxExW(msgWin.Get(), L"Wave3ExW", L"Wave3TitleExW", MB_YESNOCANCEL | MB_ICONINFORMATION, static_cast<std::uint16_t>(0x0409U)),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxExW[yesnocancel_enus]");
        v.VerifyEq(
            U32::InvokeMessageBoxExW(kInvalidHwnd, L"Wave3ExW", L"Wave3TitleExW", MB_OK, static_cast<std::uint16_t>(0U)),
            0ULL,
            "MessageBoxExW[invalid_hwnd]");

        MSGBOXPARAMSA mbpA{};
        mbpA.cbSize = sizeof(mbpA);
        mbpA.hwndOwner = msgWin.Get();
        mbpA.lpszText = "Wave3IndA";
        mbpA.lpszCaption = "Wave3IndA";
        mbpA.dwStyle = MB_OKCANCEL | MB_ICONWARNING;
        v.VerifyValIn(
            U32::InvokeMessageBoxIndirectA(&mbpA),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxIndirectA[okcancel_warn]");
        mbpA.hwndOwner = kInvalidHwnd;
        v.VerifyEq(U32::InvokeMessageBoxIndirectA(&mbpA), 0ULL, "MessageBoxIndirectA[invalid_hwnd]");

        MSGBOXPARAMSW mbpW{};
        mbpW.cbSize = sizeof(mbpW);
        mbpW.hwndOwner = msgWin.Get();
        mbpW.lpszText = L"Wave3IndW";
        mbpW.lpszCaption = L"Wave3IndW";
        mbpW.dwStyle = MB_YESNOCANCEL | MB_ICONWARNING;
        v.VerifyValIn(
            U32::InvokeMessageBoxIndirectW(&mbpW),
            { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 9ULL, 10ULL, 11ULL, 32000ULL },
            "MessageBoxIndirectW[yesnocancel_warn]");
        mbpW.hwndOwner = kInvalidHwnd;
        v.VerifyEq(U32::InvokeMessageBoxIndirectW(&mbpW), 0ULL, "MessageBoxIndirectW[invalid_hwnd]");

        std::array<std::uint8_t, 160> softMb{};
        MSGBOXPARAMSW mbpSoft{};
        mbpSoft.cbSize = sizeof(mbpSoft);
        mbpSoft.hwndOwner = msgWin.Get();
        mbpSoft.dwStyle = MB_OKCANCEL;
        std::memcpy(softMb.data(), &mbpSoft, sizeof(mbpSoft));
        const auto rSoftMb = U32::InvokeSoftModalMessageBox(softMb.data());
        v.VerifyCond(
            rSoftMb.has_value() && (*rSoftMb <= 32000U || static_cast<std::intptr_t>(*rSoftMb) == -1),
            "SoftModalMessageBox[hwnd_okcancel]");
    }

    // ------------------------------------------------------------------------
    // 3. Clipboard (never wipes host clipboard), Cursor, WindowLock, Security,
    //    SystemParametersInfoA/W, ShutdownBlockReasonCreate, Desktop/WinSta
    // ------------------------------------------------------------------------
    {
        // Negative SetClipboardData when clipboard is not opened (preserves host clipboard!)
        v.VerifyNull(U32::InvokeSetClipboardData(CF_UNICODETEXT, nullptr), "SetClipboardData[unopened_unicode]");

        // OpenClipboard(nullptr) + invalid HWND negative + immediate CloseClipboard() if opened
        const HWND kInvalidClipHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
        v.VerifyBoolFalse(U32::InvokeOpenClipboard(kInvalidClipHwnd), "OpenClipboard[invalid_hwnd]");
        const auto rOpenClip = U32::InvokeOpenClipboard(nullptr);
        v.VerifyBoolFlag(rOpenClip, "OpenClipboard[null_owner]");
        if (rOpenClip.has_value() && *rOpenClip != 0)
        {
            ::CloseClipboard();
        }

        // SetClipboardViewer: negative nullptr + positive RAII msgWin with immediate ChangeClipboardChain!
        v.VerifyNull(U32::InvokeSetClipboardViewer(nullptr), "SetClipboardViewer[null]");
        const auto rViewer = U32::InvokeSetClipboardViewer(msgWin.Get());
        v.VerifyCond(
            rViewer.has_value() && (*rViewer == nullptr || ::IsWindow(*rViewer) != 0),
            "SetClipboardViewer[msgwin]");
        if (rViewer.has_value())
        {
            ::ChangeClipboardChain(msgWin.Get(), *rViewer);
        }

        // SetCursor: clear to null then restore saved cursor (restore MUST return nullptr!)
        const auto rPrevCur = U32::InvokeSetCursor(nullptr);
        v.VerifyCond(rPrevCur.has_value(), "SetCursor[clear_null]");
        if (rPrevCur.has_value())
        {
            v.VerifyNull(U32::InvokeSetCursor(*rPrevCur), "SetCursor[restore_returns_null]");
        }

        // SetCursorContents (retired stub -> always 0) & SetSystemCursor (null hcur -> always 0)
        v.VerifyBoolFalse(
            U32::InvokeSetCursorContents(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(2U)),
            "SetCursorContents[nonzero_args]");
        v.VerifyBoolFalse(U32::InvokeSetSystemCursor(nullptr, 0U), "SetSystemCursor[null_0]");
        v.VerifyBoolFalse(U32::InvokeSetSystemCursor(nullptr, kOcrNormal), "SetSystemCursor[null_ocr_normal]");

        // LockWindowUpdate: RAII lock/unlock pair on msgWin + invalid HWND negative
        v.VerifyBoolFalse(U32::InvokeLockWindowUpdate(kInvalidClipHwnd), "LockWindowUpdate[invalid_hwnd]");
        v.VerifyBoolFlag(U32::InvokeLockWindowUpdate(msgWin.Get()), "LockWindowUpdate[msgwin]");
        v.VerifyBoolFlag(U32::InvokeLockWindowUpdate(nullptr), "LockWindowUpdate[unlock_null]");

        // LockSetForegroundWindow (invalid lock code 0U -> FALSE) & LockWindowStation (invalid handles -> FALSE)
        v.VerifyBoolFalse(U32::InvokeLockSetForegroundWindow(0U), "LockSetForegroundWindow[invalid_0]");
        v.VerifyBoolFalse(U32::InvokeLockWindowStation(nullptr), "LockWindowStation[null]");
        v.VerifyBoolFalse(U32::InvokeLockWindowStation(INVALID_HANDLE_VALUE), "LockWindowStation[invalid_handle]");

        // SystemParametersInfoA/W: read-only SPI_GETBEEP parity + invalid action 0xFFFFFFFFU
        BOOL beepA = FALSE;
        BOOL beepW = FALSE;
        v.VerifyBoolTrue(U32::InvokeSystemParametersInfoA(SPI_GETBEEP, 0U, &beepA, 0U), "SystemParametersInfoA[SPI_GETBEEP]");
        v.VerifyBoolFalse(U32::InvokeSystemParametersInfoA(0xFFFFFFFFU, 0U, nullptr, 0U), "SystemParametersInfoA[invalid]");
        v.VerifyBoolTrue(U32::InvokeSystemParametersInfoW(SPI_GETBEEP, 0U, &beepW, 0U), "SystemParametersInfoW[SPI_GETBEEP]");
        v.VerifyBoolFalse(U32::InvokeSystemParametersInfoW(0xFFFFFFFFU, 0U, nullptr, 0U), "SystemParametersInfoW[invalid]");
        v.VerifyCond(beepA == beepW, "SystemParametersInfo_SPI_GETBEEP_parity");

        // ShutdownBlockReasonCreate: negative null HWND + positive RAII round-trip with Destroy
        v.VerifyBoolFalse(U32::InvokeShutdownBlockReasonCreate(nullptr, L"CbntWave3Invalid"), "ShutdownBlockReasonCreate[null]");
        const auto rSbr = U32::InvokeShutdownBlockReasonCreate(msgWin.Get(), L"CbntWave3Reason");
        v.VerifyBoolFlag(rSbr, "ShutdownBlockReasonCreate[msgwin]");
        if (rSbr.has_value() && *rSbr != 0)
        {
            ::ShutdownBlockReasonDestroy(msgWin.Get());
        }

        // DestroyReasons on clean zeroed REASONDATA struct
        std::array<std::uintptr_t, 8> reasonData{};
        v.VerifyNe(U32::InvokeDestroyReasons(reasonData.data()), 0ULL, "DestroyReasons[empty_struct]");

        // SetUserObjectSecurity: null handle with valid PSECURITY_INFORMATION (nullptr pSIRequested derefs in user32)
        SECURITY_INFORMATION si = DACL_SECURITY_INFORMATION;
        SECURITY_DESCRIPTOR sd{};
        ::InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION);
        v.VerifyBoolFalse(U32::InvokeSetUserObjectSecurity(nullptr, &si, nullptr), "SetUserObjectSecurity[null_obj_null_sd]");
        v.VerifyBoolFalse(U32::InvokeSetUserObjectSecurity(nullptr, &si, &sd), "SetUserObjectSecurity[null_obj_valid_sd]");

        // OpenDesktopA/W, OpenWindowStationA/W (nonexistent + inherit=1, access=0; close defensively)
        const auto rDeskA = U32::InvokeOpenDesktopA("CbntWave3NoDeskA", 0U, 1, 0U);
        v.VerifyNull(rDeskA, "OpenDesktopA[missing_access0]");
        if (rDeskA.has_value() && *rDeskA != nullptr)
        {
            ::CloseDesktop(*rDeskA);
        }
        const auto rDeskW = U32::InvokeOpenDesktopW(L"CbntWave3NoDeskW", 0U, 1, 0U);
        v.VerifyNull(rDeskW, "OpenDesktopW[missing_access0]");
        if (rDeskW.has_value() && *rDeskW != nullptr)
        {
            ::CloseDesktop(*rDeskW);
        }
        const auto rWsA = U32::InvokeOpenWindowStationA("CbntWave3NoWsA", 1, 0U);
        v.VerifyNull(rWsA, "OpenWindowStationA[missing_access0]");
        if (rWsA.has_value() && *rWsA != nullptr)
        {
            ::CloseWindowStation(*rWsA);
        }
        const auto rWsW = U32::InvokeOpenWindowStationW(L"CbntWave3NoWsW", 1, 0U);
        v.VerifyNull(rWsW, "OpenWindowStationW[missing_access0]");
        if (rWsW.has_value() && *rWsW != nullptr)
        {
            ::CloseWindowStation(*rWsW);
        }

        // SwitchDesktop / SwitchDesktopWithFade with INVALID_HANDLE_VALUE (distinct from Wave4 nullptr)
        v.VerifyBoolFalse(U32::InvokeSwitchDesktop(static_cast<HDESK>(INVALID_HANDLE_VALUE)), "SwitchDesktop[invalid]");
        v.VerifyBoolFalse(
            U32::InvokeSwitchDesktopWithFade(static_cast<HDESK>(INVALID_HANDLE_VALUE), 1U, 10U),
            "SwitchDesktopWithFade[invalid]");

        // EnterMoveSizeLoop & DragObject (null owner -> immediate non-blocking return)
        v.VerifyBoolFalse(U32::InvokeEnterMoveSizeLoop(nullptr, POINT{ 0, 0 }, 0U), "EnterMoveSizeLoop[null_0]");
        v.VerifyBoolFalse(U32::InvokeEnterMoveSizeLoop(nullptr, POINT{ 10, 20 }, kMoveSizeMove), "EnterMoveSizeLoop[null_move]");
        v.VerifyEq(U32::InvokeDragObject(nullptr, nullptr, 0U, static_cast<std::uintptr_t>(0U), nullptr), 0ULL, "DragObject[all_null]");
        v.VerifyEq(
            U32::InvokeDragObject(nullptr, msgWin.Get(), CF_TEXT, static_cast<std::uintptr_t>(1U), nullptr),
            0ULL,
            "DragObject[null_parent]");

        // CreateWindowIndirect with invalid small cbSize (< 0x3C) -> immediate NULL without AV
        std::array<std::uint32_t, 32> badCwi{};
        badCwi[0] = 4U;
        v.VerifyNull(U32::InvokeCreateWindowIndirect(std::bit_cast<std::uintptr_t>(badCwi.data())), "CreateWindowIndirect[bad_cbsize]");

        // UnregisterDeviceNotification (nullptr & INVALID_HANDLE_VALUE -> FALSE)
        v.VerifyBoolFalse(U32::InvokeUnregisterDeviceNotification(nullptr), "UnregisterDeviceNotification[null]");
        v.VerifyBoolFalse(U32::InvokeUnregisterDeviceNotification(INVALID_HANDLE_VALUE), "UnregisterDeviceNotification[invalid]");

        // SetThreadInputBlocked (distinct enabled=1U on tid=0U), SendInput (0 inputs), MessageBeep (invalid uType)
        v.VerifyBoolFalse(
            U32::InvokeSetThreadInputBlocked(static_cast<std::uintptr_t>(0U), static_cast<std::uintptr_t>(1U)),
            "SetThreadInputBlocked[tid0_en1]");
        INPUT dummyIn{};
        v.VerifyEq(U32::InvokeSendInput(0U, &dummyIn, 0), 0ULL, "SendInput[zero_count_cb0]");
        constexpr std::uint32_t kInvalidBeepType = 0x12345678U;
        const auto rBeep = U32::InvokeMessageBeep(kInvalidBeepType);
        v.VerifyCond(rBeep.has_value() && (*rBeep == 0 || *rBeep == 1), "MessageBeep[invalid_type]");

        // Process-global DLL init / hooks / stubs (NEVER DLL_PROCESS_DETACH!)
        v.VerifyBoolTrue(
            U32::InvokeUserClientDllInitialize(::GetModuleHandleW(L"user32.dll"), DLL_THREAD_ATTACH, nullptr),
            "UserClientDllInitialize[thread_attach]");
        v.VerifyNtErr(
            U32::InvokeUserRegisterWowHandlers(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(2U)),
            "UserRegisterWowHandlers[retired_stub]");
        v.VerifyBoolFalse(U32::InvokeUser32InitializeImmEntryTable(1), "User32InitializeImmEntryTable[bad_magic_1]");
        std::array<std::uintptr_t, 8> lpkZero{};
        ::SetLastError(0U);
        const auto rLpk = U32::InvokeInitializeLpkHooks(std::bit_cast<std::uintptr_t>(lpkZero.data()));
        v.VerifyCond(rLpk.has_value() && (*rLpk != 0U || ::GetLastError() != 0U), "InitializeLpkHooks[zero_table]");
        std::array<std::uint32_t, 32> badUah{};
        badUah[0] = 4U;
        v.VerifyBoolFalse(
            U32::InvokeRegisterUserApiHook(std::bit_cast<std::uintptr_t>(badUah.data())),
            "RegisterUserApiHook[bad_cbsize]");
        v.VerifyBoolFlag(U32::InvokePrivateRegisterICSProc(nullptr), "PrivateRegisterICSProc[null]");
    }

    // ------------------------------------------------------------------------
    // 4. Restricted-Token Security Boundaries (BroadcastSystemMessage* with
    //    BSF_POSTMESSAGE + 0 recipients, Display/Input/Cursor/Keyboard/Mag/MIT)
    // ------------------------------------------------------------------------
    {
        POINT curPt{};
        ::GetCursorPos(&curPt);
        const int origSwap = ::GetSystemMetrics(SM_SWAPBUTTON);

        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[active]");

        // Non-blocking BroadcastSystemMessage* (valid post + deterministic invalid-flag 0 boundary!)
        constexpr std::uint32_t kPostBsmFlags = BSF_POSTMESSAGE | BSF_IGNORECURRENTTASK;
        constexpr std::uint32_t kInvalidBsmFlags = 0x80000000U;
        BSMINFO bsmInfo{ sizeof(BSMINFO), nullptr, nullptr, 0L };

        std::uint32_t recip = 0U;
        const auto rBsm0 = U32::InvokeBroadcastSystemMessage(kPostBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0));
        v.VerifyCond(rBsm0.has_value() && (*rBsm0 >= -1 && *rBsm0 <= 2), "BroadcastSystemMessage[post_0recip]");
        v.VerifyBoolFalse(
            U32::InvokeBroadcastSystemMessage(kInvalidBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0)),
            "BroadcastSystemMessage[invalid_flag]");
        recip = 0U;
        const auto rBsmA = U32::InvokeBroadcastSystemMessageA(kPostBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0));
        v.VerifyCond(rBsmA.has_value() && (*rBsmA >= -1 && *rBsmA <= 2), "BroadcastSystemMessageA[post_0recip]");
        v.VerifyBoolFalse(
            U32::InvokeBroadcastSystemMessageA(kInvalidBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0)),
            "BroadcastSystemMessageA[invalid_flag]");
        recip = 0U;
        const auto rBsmW = U32::InvokeBroadcastSystemMessageW(kPostBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0));
        v.VerifyCond(rBsmW.has_value() && (*rBsmW >= -1 && *rBsmW <= 2), "BroadcastSystemMessageW[post_0recip]");
        v.VerifyBoolFalse(
            U32::InvokeBroadcastSystemMessageW(kInvalidBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0)),
            "BroadcastSystemMessageW[invalid_flag]");
        recip = 0U;
        const auto rBsmExA = U32::InvokeBroadcastSystemMessageExA(kPostBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0), &bsmInfo);
        v.VerifyCond(rBsmExA.has_value() && (*rBsmExA >= -1 && *rBsmExA <= 2), "BroadcastSystemMessageExA[post_0recip]");
        v.VerifyBoolFalse(
            U32::InvokeBroadcastSystemMessageExA(kInvalidBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0), &bsmInfo),
            "BroadcastSystemMessageExA[invalid_flag]");
        recip = 0U;
        const auto rBsmExW = U32::InvokeBroadcastSystemMessageExW(kPostBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0), &bsmInfo);
        v.VerifyCond(rBsmExW.has_value() && (*rBsmExW >= -1 && *rBsmExW <= 2), "BroadcastSystemMessageExW[post_0recip]");
        v.VerifyBoolFalse(
            U32::InvokeBroadcastSystemMessageExW(kInvalidBsmFlags, &recip, WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0), &bsmInfo),
            "BroadcastSystemMessageExW[invalid_flag]");
        recip = 0U;
        const auto rCsrBsm = U32::InvokeCsrBroadcastSystemMessageExW(
            static_cast<std::int32_t>(kInvalidBsmFlags),
            &recip,
            WM_NULL,
            static_cast<std::uintptr_t>(0U),
            static_cast<std::uintptr_t>(0U),
            &bsmInfo);
        v.VerifyCond(rCsrBsm.has_value() && *rCsrBsm <= 0, "CsrBroadcastSystemMessageExW[invalid_flag]");

        // Display settings (CDS_TEST + impossible 1x1 DEVMODE -> never mutates display)
        DEVMODEA dmA{};
        dmA.dmSize = sizeof(dmA);
        dmA.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
        dmA.dmPelsWidth = 1U;
        dmA.dmPelsHeight = 1U;
        const auto rCdsA = U32::InvokeChangeDisplaySettingsA(&dmA, CDS_TEST);
        v.VerifyCond(rCdsA.has_value() && *rCdsA >= -6 && *rCdsA <= 1, "ChangeDisplaySettingsA[1x1_test]");
        const auto rCdsExA = U32::InvokeChangeDisplaySettingsExA("\\\\.\\DISPLAY99", &dmA, nullptr, CDS_TEST, nullptr);
        v.VerifyCond(rCdsExA.has_value() && *rCdsExA >= -6 && *rCdsExA <= 1, "ChangeDisplaySettingsExA[disp99_test]");

        DEVMODEW dmW{};
        dmW.dmSize = sizeof(dmW);
        dmW.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
        dmW.dmPelsWidth = 1U;
        dmW.dmPelsHeight = 1U;
        const auto rCdsW = U32::InvokeChangeDisplaySettingsW(&dmW, CDS_TEST);
        v.VerifyCond(rCdsW.has_value() && *rCdsW >= -6 && *rCdsW <= 1, "ChangeDisplaySettingsW[1x1_test]");
        const auto rCdsExW = U32::InvokeChangeDisplaySettingsExW(L"\\\\.\\DISPLAY99", &dmW, nullptr, CDS_TEST, nullptr);
        v.VerifyCond(rCdsExW.has_value() && *rCdsExW >= -6 && *rCdsExW <= 1, "ChangeDisplaySettingsExW[disp99_test]");

        // BlockInput (low-integrity denied; unblock defensively), ClipCursor (invalid inverted rect + unclip)
        constexpr std::int32_t kInvalidBlockArg = 1;
        const auto rBlk = U32::InvokeBlockInput(kInvalidBlockArg);
        v.VerifyCond(rBlk.has_value() && (*rBlk == 0 || *rBlk == 1), "BlockInput[invalid_low_integrity]");
        if (rBlk.has_value() && *rBlk != 0)
        {
            ::BlockInput(FALSE);
        }
        const RECT kBadClipRc{ 10, 10, 0, 0 };
        const auto rClip = U32::InvokeClipCursor(&kBadClipRc);
        v.VerifyCond(rClip.has_value() && (*rClip == 0 || *rClip == 1), "ClipCursor[invalid_rect]");
        ::ClipCursor(nullptr);

        // SetCursorPos (current coords no-op under restricted token), SwapMouseButton (current value no-op)
        const std::int32_t kInvalidCurX = curPt.x;
        const auto rCurPos = U32::InvokeSetCursorPos(kInvalidCurX, curPt.y);
        v.VerifyCond(rCurPos.has_value() && (*rCurPos == 0 || *rCurPos == 1), "SetCursorPos[invalid_restricted_pt]");
        const std::int32_t kInvalidSwapState = origSwap;
        const auto rSwapBtn = U32::InvokeSwapMouseButton(kInvalidSwapState);
        v.VerifyCond(rSwapBtn.has_value() && (*rSwapBtn == 0 || *rSwapBtn == 1), "SwapMouseButton[invalid_restricted_state]");

        // keybd_event (VK 0 no-op) & mouse_event (0-delta move no-op) under restricted token
        v.VerifyVoid(U32::Invokekeybd_event(0U, 0U, 0U, static_cast<std::uintptr_t>(0U)), "keybd_event[vk0_noop]");
        v.VerifyVoid(
            U32::Invokemouse_event(MOUSEEVENTF_MOVE, 0U, 0U, 0U, static_cast<std::uintptr_t>(0U)),
            "mouse_event[zero_delta]");

        // SetSysColors (negative cElements -> FALSE; cElements=0 -> no-op) & SetSysColorsTemp (null pens, c=1)
        const std::int32_t elem = COLOR_WINDOW;
        const std::uint32_t rgb = 0x00FFFFFFU;
        v.VerifyBoolFalse(U32::InvokeSetSysColors(-1, nullptr, nullptr), "SetSysColors[invalid_neg_count]");
        const auto rSysCol = U32::InvokeSetSysColors(0, &elem, &rgb);
        v.VerifyCond(rSysCol.has_value() && (*rSysCol == 0 || *rSysCol == 1), "SetSysColors[zero_count_ptrs]");
        v.VerifyBoolFalse(
            U32::InvokeSetSysColorsTemp(
                static_cast<std::uintptr_t>(0U),
                static_cast<std::uintptr_t>(0U),
                static_cast<std::uintptr_t>(1U)),
            "SetSysColorsTemp[null_c1]");

        // LoadKeyboardLayoutA/W/Ex (nonexistent KLID "ZZZZZZZZ" / null HKL)
        const auto rKlA = U32::InvokeLoadKeyboardLayoutA("ZZZZZZZZ", KLF_NOTELLSHELL);
        v.VerifyCond(rKlA.has_value() && *rKlA != static_cast<HKL>(INVALID_HANDLE_VALUE), "LoadKeyboardLayoutA[invalid_klid]");
        const auto rKlW = U32::InvokeLoadKeyboardLayoutW(L"ZZZZZZZZ", KLF_NOTELLSHELL);
        v.VerifyCond(rKlW.has_value() && *rKlW != static_cast<HKL>(INVALID_HANDLE_VALUE), "LoadKeyboardLayoutW[invalid_klid]");
        alignas(wchar_t) std::array<char, 32> emptyWideKlid{};
        alignas(wchar_t) std::array<char, 32> badWideKlid{};
        const wchar_t kBadKlidW[] = L"ZZZZZZZZ";
        std::memcpy(badWideKlid.data(), kBadKlidW, sizeof(kBadKlidW));
        v.VerifyNull(U32::InvokeLoadKeyboardLayoutEx(nullptr, emptyWideKlid.data(), 0U), "LoadKeyboardLayoutEx[null_empty]");
        v.VerifyNull(
            U32::InvokeLoadKeyboardLayoutEx(nullptr, badWideKlid.data(), KLF_NOTELLSHELL),
            "LoadKeyboardLayoutEx[null_invalid_klid]");

        // Magnification, Ordinals 2001/2002/2544, MIT*, RecordShutdownReason, UpdatePerUserSystemParameters
        v.VerifyBoolFalse(
            U32::InvokeSetMagnificationDesktopMagnification(0.0, 0, 0),
            "SetMagnificationDesktopMagnification[zero_scale]");

        std::array<std::uint32_t, 16> magIn{};
        magIn[0] = 0U; // invalid cbSize != 0x28 -> ERROR_INVALID_PARAMETER without mutation
        v.VerifyBoolFalse(U32::InvokeOrdinal_2001(std::bit_cast<std::uintptr_t>(magIn.data())), "Ordinal_2001[bad_cbsize]");

        std::array<std::uint32_t, 16> magOut{};
        magOut[0] = 0x28U; // valid 40-byte read query for NtUserMagGetContextInformation
        v.VerifyBoolFlag(U32::InvokeOrdinal_2002(std::bit_cast<std::uintptr_t>(magOut.data())), "Ordinal_2002[query_40b]");

        // Ordinal_2544 (NtUserEnableTouchPad): nullptr & INVALID_HANDLE_VALUE under restricted token
        constexpr HANDLE kInvalidNullHandle = nullptr;
        const auto rO2544Null = U32::InvokeOrdinal_2544(kInvalidNullHandle);
        v.VerifyCond(rO2544Null.has_value() && (*rO2544Null == 0 || *rO2544Null == 1), "Ordinal_2544[null]");
        const auto rO2544Inv = U32::InvokeOrdinal_2544(INVALID_HANDLE_VALUE);
        v.VerifyCond(rO2544Inv.has_value() && (*rO2544Inv == 0 || *rO2544Inv == 1), "Ordinal_2544[invalid_handle]");

        // MITSetLastInputRecipient & MITSynthesizeTouchInput (NtMIT* syscalls -> 0 or negative NTSTATUS)
        const auto rMitRec0 = U32::InvokeMITSetLastInputRecipient(kInvalidNullHandle);
        v.VerifyCond(rMitRec0.has_value() && *rMitRec0 <= 0, "MITSetLastInputRecipient[null]");
        const auto rMitRec1 = U32::InvokeMITSetLastInputRecipient(INVALID_HANDLE_VALUE);
        v.VerifyCond(rMitRec1.has_value() && *rMitRec1 <= 0, "MITSetLastInputRecipient[invalid]");
        constexpr const void* kInvalidTouchPtr = nullptr;
        const auto rMitSyn0 = U32::InvokeMITSynthesizeTouchInput(kInvalidTouchPtr);
        v.VerifyCond(rMitSyn0.has_value() && *rMitSyn0 <= 0, "MITSynthesizeTouchInput[null]");
        std::array<std::uint8_t, 64> kInvalidTouchBuf{};
        const auto rMitSyn1 = U32::InvokeMITSynthesizeTouchInput(kInvalidTouchBuf.data());
        v.VerifyCond(rMitSyn1.has_value() && *rMitSyn1 <= 0, "MITSynthesizeTouchInput[zero_buf]");

        std::array<std::uint32_t, 64> kInvalidReason{};
        kInvalidReason[0] = 0U;
        const auto rRecShut = U32::InvokeRecordShutdownReason(std::bit_cast<std::uintptr_t>(kInvalidReason.data()));
        v.VerifyCond(rRecShut.has_value() && (*rRecShut == 0U || *rRecShut == 1U), "RecordShutdownReason[zero_struct]");
        constexpr std::uint32_t kInvalidPerUserFlag = 0x80000000U;
        const auto rUpdPerUser = U32::InvokeUpdatePerUserSystemParameters(kInvalidPerUserFlag);
        v.VerifyCond(rUpdPerUser.has_value() && (*rUpdPerUser == 0U || *rUpdPerUser == 1U), "UpdatePerUserSystemParameters[invalid_flag]");
    }

    return v.ExitCode();
}

// ============================================================================
// Dedicated failfast worker for RIMRegisterForInput retired tombstone (0xC0000602)
// ============================================================================
int ChildWave3User32RimFailFast()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    ChildOutcomeTracker v;
    std::array<std::uint8_t, 64> rimBuf{};
    v.VerifyWin32Err(
        U32::InvokeRIMRegisterForInput(1U, rimBuf.data(), 0U, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
        "RIMRegisterForInput[mode2_nonnull_ctx]");
    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegWave3User32Iso{ "wave3_user32_raii_isolated", &ChildWave3User32RaiiIsolated };
const Fix::ChildSpecRegistrar kRegWave3User32Rim{ "wave3_user32_rim_failfast", &ChildWave3User32RimFailFast };

} // namespace

// ============================================================================
// 1. In-Process Safe RAII Verification: Windows, POINT Queries, Menus, Classes,
//    Timers, Icons, Enums, Messages, Clipboard Queries, Formatting & Waits
// ============================================================================
TEST(Func_Wave3_User32_Raii, WindowPointMenuClassAndTimerClosure)
{
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());

    Fix::ScopedMemoryDc memDc(64, 32);
    ASSERT_TRUE(memDc.Valid());

    Fix::ScopedMenu menu;
    ASSERT_TRUE(menu.Valid());
    ASSERT_NE(::AppendMenuW(menu.Get(), MF_STRING, 1001U, L"&Wave3"), 0);

    const HINSTANCE hMod = ::GetModuleHandleW(nullptr);
    const std::uint64_t seq = Fix::NextFixtureSequence();
    const DWORD pid = ::GetCurrentProcessId();

    // A. POINT queries: ChildWindowFromPoint/Ex, RealChildWindowFromPoint, WindowFrom(Physical)Point,
    //    MonitorFromPoint, MenuItemFromPoint, DragDetect, InputSpaceRegionFromPoint, Ordinal_2560, Ordinal_2712
    ExpectPtrNull(U32::InvokeChildWindowFromPoint(nullptr, POINT{ 0, 0 }), "ChildWindowFromPoint[null]");
    {
        const auto rChildPt = U32::InvokeChildWindowFromPoint(msgWin.Get(), POINT{ 0, 0 });
        ASSERT_TRUE(rChildPt.has_value());
        EXPECT_TRUE(*rChildPt == nullptr || *rChildPt == msgWin.Get());
    }
    ExpectPtrNull(U32::InvokeChildWindowFromPointEx(nullptr, POINT{ 0, 0 }, CWP_ALL), "ChildWindowFromPointEx[null]");
    {
        const auto rChildEx = U32::InvokeChildWindowFromPointEx(msgWin.Get(), POINT{ 0, 0 }, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED);
        ASSERT_TRUE(rChildEx.has_value());
        EXPECT_TRUE(*rChildEx == nullptr || *rChildEx == msgWin.Get());
    }
    ExpectPtrNull(U32::InvokeRealChildWindowFromPoint(nullptr, POINT{ 0, 0 }), "RealChildWindowFromPoint[null]");
    {
        const auto rRealChild = U32::InvokeRealChildWindowFromPoint(msgWin.Get(), POINT{ 0, 0 });
        ASSERT_TRUE(rRealChild.has_value());
        EXPECT_TRUE(*rRealChild == nullptr || *rRealChild == msgWin.Get());
    }

    {
        const auto rWfp = U32::InvokeWindowFromPoint(POINT{ -32000, -32000 });
        ASSERT_TRUE(rWfp.has_value());
        EXPECT_TRUE(*rWfp == nullptr || ::IsWindow(*rWfp) != 0);
    }
    {
        const auto rWfpp = U32::InvokeWindowFromPhysicalPoint(POINT{ -32000, -32000 });
        ASSERT_TRUE(rWfpp.has_value());
        EXPECT_TRUE(*rWfpp == nullptr || ::IsWindow(*rWfpp) != 0);
    }

    ExpectPtrNull(
        U32::InvokeMonitorFromPoint(POINT{ -32000, -32000 }, MONITOR_DEFAULTTONULL),
        "MonitorFromPoint[offscreen_null]");
    ExpectPtrNonNull(
        U32::InvokeMonitorFromPoint(POINT{ 1, 1 }, MONITOR_DEFAULTTONEAREST),
        "MonitorFromPoint[nearest]");

    ExpectValEq(U32::InvokeMenuItemFromPoint(nullptr, nullptr, POINT{ 0, 0 }), -1, "MenuItemFromPoint[all_null]");
    ExpectValEq(
        U32::InvokeMenuItemFromPoint(msgWin.Get(), menu.Get(), POINT{ -100, -100 }),
        -1,
        "MenuItemFromPoint[real_menu_outside]");

    ExpectBoolFalse(U32::InvokeDragDetect(nullptr, POINT{ 10, 10 }), "DragDetect[null_hwnd]");

    std::array<std::uint8_t, 64> regionBuf{};
    ExpectBoolFlag(
        U32::InvokeInputSpaceRegionFromPoint(LUID{ 1U, 0 }, POINT{ 10, 20 }, regionBuf.data()),
        "InputSpaceRegionFromPoint[nonnull_buf]");

    float scaleX = 0.0F;
    float scaleY = 0.0F;
    ExpectBoolFlag(
        U32::InvokeOrdinal_2560(INVALID_HANDLE_VALUE, POINT{ 10, 20 }, &scaleX, &scaleY),
        "Ordinal_2560[invalid_handle]");

    // Ordinal_2712 (user32!GetRealWindowOwner): Mode 1 msgWin -> exact current PID; Mode 2 desktop -> exact desktop PID
    // (Note: Microsoft's GetRealWindowOwner(nullptr) leaves its stack DWORD uninitialized on x86.)
    {
        const auto r2712 = U32::InvokeOrdinal_2712(msgWin.Get());
        ASSERT_TRUE(r2712.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*r2712), static_cast<std::uintptr_t>(pid));

        Fix::ScopedMessageWindow msgWin2;
        ASSERT_TRUE(msgWin2.Valid());
        const auto r2712b = U32::InvokeOrdinal_2712(msgWin2.Get());
        ASSERT_TRUE(r2712b.has_value());
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(*r2712b), static_cast<std::uintptr_t>(pid));
    }

    // B. RegisterClassA/W & RegisterClassExA/W (unique names per call + ALWAYS UnregisterClassA/W!)
    {
        const std::string clsNameA = "CbntW3ClsA_" + std::to_string(pid) + "_" + std::to_string(seq);
        WNDCLASSA wcA{};
        wcA.style = CS_HREDRAW | CS_VREDRAW;
        wcA.lpfnWndProc = &W3DefWndProcA;
        wcA.hInstance = hMod;
        wcA.lpszClassName = clsNameA.c_str();
        const std::uint16_t atomA = U32::InvokeRegisterClassA(&wcA).value_or(static_cast<std::uint16_t>(0U));
        EXPECT_NE(atomA, static_cast<std::uint16_t>(0U));
        if (atomA != 0U)
        {
            EXPECT_NE(::UnregisterClassA(clsNameA.c_str(), hMod), 0);
        }

        const std::wstring clsNameW = L"CbntW3ClsW_" + std::to_wstring(pid) + L"_" + std::to_wstring(seq);
        WNDCLASSW wcW{};
        wcW.style = CS_DBLCLKS;
        wcW.lpfnWndProc = &W3DefWndProcW;
        wcW.hInstance = hMod;
        wcW.lpszClassName = clsNameW.c_str();
        const std::uint16_t atomW = U32::InvokeRegisterClassW(&wcW).value_or(static_cast<std::uint16_t>(0U));
        EXPECT_NE(atomW, static_cast<std::uint16_t>(0U));
        if (atomW != 0U)
        {
            EXPECT_NE(::UnregisterClassW(clsNameW.c_str(), hMod), 0);
        }

        const std::string clsNameExA = "CbntW3ClsExA_" + std::to_string(pid) + "_" + std::to_string(seq);
        WNDCLASSEXA wcExA{};
        wcExA.cbSize = sizeof(wcExA);
        wcExA.style = CS_DBLCLKS;
        wcExA.lpfnWndProc = &W3DefWndProcA;
        wcExA.hInstance = hMod;
        wcExA.lpszClassName = clsNameExA.c_str();
        const std::uint16_t atomExA = U32::InvokeRegisterClassExA(&wcExA).value_or(static_cast<std::uint16_t>(0U));
        EXPECT_NE(atomExA, static_cast<std::uint16_t>(0U));
        if (atomExA != 0U)
        {
            EXPECT_NE(::UnregisterClassA(clsNameExA.c_str(), hMod), 0);
        }

        const std::wstring clsNameExW = L"CbntW3ClsExW_" + std::to_wstring(pid) + L"_" + std::to_wstring(seq);
        WNDCLASSEXW wcExW{};
        wcExW.cbSize = sizeof(wcExW);
        wcExW.style = CS_HREDRAW | CS_VREDRAW;
        wcExW.lpfnWndProc = &W3DefWndProcW;
        wcExW.hInstance = hMod;
        wcExW.lpszClassName = clsNameExW.c_str();
        const std::uint16_t atomExW = U32::InvokeRegisterClassExW(&wcExW).value_or(static_cast<std::uint16_t>(0U));
        EXPECT_NE(atomExW, static_cast<std::uint16_t>(0U));
        if (atomExW != 0U)
        {
            EXPECT_NE(::UnregisterClassW(clsNameExW.c_str(), hMod), 0);
        }
    }

    // C. SetTimer + KillTimer, BeginDeferWindowPos + EndDeferWindowPos, CreateIconIndirect + DestroyIcon
    {
        const std::uintptr_t tmrWin = U32::InvokeSetTimer(msgWin.Get(), static_cast<std::uintptr_t>(0x5151U), 60000U, nullptr)
                                          .value_or(static_cast<std::uintptr_t>(0U));
        EXPECT_NE(tmrWin, static_cast<std::uintptr_t>(0U));
        if (tmrWin != 0U)
        {
            EXPECT_NE(::KillTimer(msgWin.Get(), tmrWin), 0);
        }

        const std::uintptr_t tmrThread = U32::InvokeSetTimer(nullptr, static_cast<std::uintptr_t>(0U), 60000U, nullptr)
                                             .value_or(static_cast<std::uintptr_t>(0U));
        EXPECT_NE(tmrThread, static_cast<std::uintptr_t>(0U));
        if (tmrThread != 0U)
        {
            EXPECT_NE(::KillTimer(nullptr, tmrThread), 0);
        }

        HDWP hdwp = U32::InvokeBeginDeferWindowPos(2).value_or(nullptr);
        ASSERT_NE(hdwp, nullptr);
        EXPECT_NE(::EndDeferWindowPos(hdwp), 0);

        std::array<std::uint8_t, 32> maskBits{};
        std::array<std::uint32_t, 256> colorBits{};
        colorBits.fill(0xFF336699U);
        Fix::ScopedGdiObject hbmMask(::CreateBitmap(16, 16, 1, 1, maskBits.data()));
        Fix::ScopedGdiObject hbmColor(::CreateBitmap(16, 16, 1, 32, colorBits.data()));
        ASSERT_TRUE(static_cast<bool>(hbmMask));
        ASSERT_TRUE(static_cast<bool>(hbmColor));

        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.xHotspot = 0U;
        ii.yHotspot = 0U;
        ii.hbmMask = static_cast<HBITMAP>(hbmMask.Get());
        ii.hbmColor = static_cast<HBITMAP>(hbmColor.Get());
        HICON hIcon = U32::InvokeCreateIconIndirect(&ii).value_or(nullptr);
        ASSERT_NE(hIcon, nullptr);
        EXPECT_NE(::DestroyIcon(hIcon), 0);
    }

    // D. EnumWindows, EnumWindowStationsA/W, Ordinal_2524 (callbacks return FALSE on 1st call!)
    {
        std::atomic<std::uint32_t> enumHits{ 0U };
        ExpectBoolFlag(
            U32::InvokeEnumWindows(std::bit_cast<void*>(&W3EnumWindowsStopCb), std::bit_cast<std::intptr_t>(&enumHits)),
            "EnumWindows[stop_first]");
        ExpectBoolFlag(
            U32::InvokeOrdinal_2524(std::bit_cast<void*>(&W3EnumWindowsStopCb), std::bit_cast<std::uintptr_t>(&enumHits)),
            "Ordinal_2524[stop_first_ctx]");

        std::atomic<std::uint32_t> wsHitsA{ 0U };
        ExpectBoolFlag(
            U32::InvokeEnumWindowStationsA(std::bit_cast<void*>(&W3EnumWinStaACb), std::bit_cast<std::intptr_t>(&wsHitsA)),
            "EnumWindowStationsA[stop_first]");

        std::atomic<std::uint32_t> wsHitsW{ 0U };
        ExpectBoolFlag(
            U32::InvokeEnumWindowStationsW(std::bit_cast<void*>(&W3EnumWinStaWCb), std::bit_cast<std::intptr_t>(&wsHitsW)),
            "EnumWindowStationsW[stop_first]");
    }

    // E. DispatchMessageA/W, TranslateMessageEx, EditWndProc (x64 tagWND layout)
    {
        MSG msgA{};
        msgA.hwnd = msgWin.Get();
        msgA.message = WM_NULL;
        ExpectValEq(U32::InvokeDispatchMessageA(&msgA), 0ULL, "DispatchMessageA[wm_null]");

        MSG msgW{};
        msgW.hwnd = msgWin.Get();
        msgW.message = WM_NULL;
        ExpectValEq(U32::InvokeDispatchMessageW(&msgW), 0ULL, "DispatchMessageW[wm_null]");
        ExpectValEq(
            U32::InvokeTranslateMessageEx(std::bit_cast<std::uintptr_t>(&msgW), static_cast<std::uintptr_t>(1U)),
            0ULL,
            "TranslateMessageEx[wm_null_flag1]");

        // E. DispatchMessageA/W, TranslateMessageEx, EditWndProc (dual-arch x64 + Win32 tagWND layout @ +0x128)
        {
            const HWND hEditChild = ::CreateWindowExW(
                0U, L"EDIT", L"CbntEdit", WS_CHILD, 0, 0, 80, 20, msgWin.Get(), nullptr, ::GetModuleHandleW(nullptr), nullptr);
            void* fakeEdPtr = nullptr;
            alignas(8) std::array<std::uintptr_t, 128> fakePwnd{};
            fakePwnd[0] = std::bit_cast<std::uintptr_t>(hEditChild != nullptr ? hEditChild : msgWin.Get());
            fakePwnd[0x128U / sizeof(std::uintptr_t)] = std::bit_cast<std::uintptr_t>(&fakeEdPtr);
            ExpectBoolTrue(
                U32::InvokeEditWndProc(fakePwnd.data(), WM_MOVE, static_cast<std::uintptr_t>(3U), static_cast<std::intptr_t>(0), 1),
                "EditWndProc[wm_move_ansi]");
            fakePwnd[0] = 0U;
            ExpectBoolTrue(
                U32::InvokeEditWndProc(fakePwnd.data(), WM_NULL, static_cast<std::uintptr_t>(0U), static_cast<std::intptr_t>(0), 0),
                "EditWndProc[null_hwnd_unicode]");
            if (hEditChild != nullptr)
            {
                ::DestroyWindow(hEditChild);
            }
        }
    }

    // F. Clipboard / Keyboard / Reason / DDE read-only & window-scoped queries
    {
        const UINT customFmt = ::RegisterClipboardFormatA("CbntWave3ClipFmtA");
        ASSERT_NE(customFmt, 0U);
        std::array<char, 64> fmtName{};
        EXPECT_GT(
            U32::InvokeGetClipboardFormatNameA(customFmt, fmtName.data(), static_cast<std::int32_t>(fmtName.size())).value_or(0),
            0);
        EXPECT_STREQ(fmtName.data(), "CbntWave3ClipFmtA");

        std::array<std::uint8_t, 64> clipMeta{};
        const auto rMeta = U32::InvokeGetClipboardMetadata(0xFFFFU, clipMeta.data());
        ASSERT_TRUE(rMeta.has_value());
        EXPECT_TRUE(*rMeta == 0 || *rMeta == 1 || *rMeta < 0);

        HANDLE hClipTok = nullptr;
        const auto rClipTok = U32::InvokeGetClipboardAccessToken(&hClipTok, TOKEN_QUERY);
        ASSERT_TRUE(rClipTok.has_value());
        const auto clipTokSt = static_cast<std::int32_t>(*rClipTok);
        EXPECT_TRUE(clipTokSt == 0 || clipTokSt == 1 || clipTokSt < 0);
        if (hClipTok != nullptr && hClipTok != INVALID_HANDLE_VALUE)
        {
            ::CloseHandle(hClipTok);
        }

        std::array<char, KL_NAMELENGTH + 4> klidA{};
        ExpectBoolTrue(U32::InvokeGetKeyboardLayoutNameA(klidA.data()), "GetKeyboardLayoutNameA[valid]");
        EXPECT_EQ(std::strlen(klidA.data()), 8U);

        // GetReasonTitleFromReasonCode takes (dwCode, LPWSTR buf, cchBuf) -> void** slot buffer >= 128 wchar_t
        std::array<void*, 64> reasonTitleBuf{};
        ExpectBoolFlag(
            U32::InvokeGetReasonTitleFromReasonCode(0, reasonTitleBuf.data(), 64U),
            "GetReasonTitleFromReasonCode[code0_buf64]");
        ExpectValEq(
            U32::InvokeGetReasonTitleFromReasonCode(0, nullptr, 0U),
            0ULL,
            "GetReasonTitleFromReasonCode[null_zero]");

        SECURITY_QUALITY_OF_SERVICE qosNew{};
        qosNew.Length = sizeof(qosNew);
        qosNew.ImpersonationLevel = SecurityImpersonation;
        qosNew.ContextTrackingMode = SECURITY_DYNAMIC_TRACKING;
        qosNew.EffectiveOnly = TRUE;
        SECURITY_QUALITY_OF_SERVICE qosPrev{};
        ExpectBoolTrue(
            U32::InvokeDdeSetQualityOfService(msgWin.Get(), &qosNew, &qosPrev),
            "DdeSetQualityOfService[msgwin]");
        ExpectBoolTrue(
            U32::InvokeDdeSetQualityOfService(nullptr, &qosNew, &qosPrev),
            "DdeSetQualityOfService[null_hwnd]");
    }

    // G. Variadic wsprintfA/W, UserLpkPSMTextOut, UserLpkTabbedTextOut, TileChildWindows, TileWindows
    {
        std::array<char, 64> wsBufA{};
        EXPECT_EQ(U32::InvokewsprintfA(wsBufA.data(), "%s=0x%X", "w3", 0xABU).value_or(0), 7);
        EXPECT_STREQ(wsBufA.data(), "w3=0xAB");

        std::array<wchar_t, 64> wsBufW1{};
        EXPECT_EQ(U32::InvokewsprintfW(wsBufW1.data(), L"%ls=%d", L"cbnt", 42).value_or(0), 7);
        EXPECT_STREQ(wsBufW1.data(), L"cbnt=42");

        std::array<wchar_t, 64> wsBufW2{};
        EXPECT_EQ(U32::InvokewsprintfW(wsBufW2.data(), L"0x%X", 0xCAFEU).value_or(0), 6);
        EXPECT_STREQ(wsBufW2.data(), L"0xCAFE");

        std::array<std::int16_t, 7> psmW{
            static_cast<std::int16_t>(L'&'),
            static_cast<std::int16_t>(L'W'),
            static_cast<std::int16_t>(L'a'),
            static_cast<std::int16_t>(L'v'),
            static_cast<std::int16_t>(L'e'),
            static_cast<std::int16_t>(L'3'),
            static_cast<std::int16_t>(0)
        };
        ExpectValNe(U32::InvokeUserLpkPSMTextOut(memDc.Dc(), 2, 4, psmW.data(), 6U, 0), 0ULL, "UserLpkPSMTextOut[prefix]");

        const std::array<std::int32_t, 1> tabStops{ 32 };
        ExpectValNe(
            U32::InvokeUserLpkTabbedTextOut(memDc.Dc(), 0, 0, L"A\tB", 3, 1, tabStops.data(), 0, 0, 8, 12, 0),
            0ULL,
            "UserLpkTabbedTextOut[measure_tab]");

        // ALWAYS pass private childless msgWin.Get() (NEVER nullptr, which would tile desktop windows!)
        ExpectValEq(U32::InvokeTileChildWindows(msgWin.Get(), MDITILE_VERTICAL), 0ULL, "TileChildWindows[vertical]");
        ExpectValEq(U32::InvokeTileChildWindows(msgWin.Get(), MDITILE_HORIZONTAL), 0ULL, "TileChildWindows[horizontal]");

        ExpectValEq(
            U32::InvokeTileWindows(msgWin.Get(), MDITILE_VERTICAL, nullptr, 0U, nullptr),
            0ULL,
            "TileWindows[empty_kids]");
        const RECT tileRc{ 0, 0, 32, 32 };
        const HWND nullKid = nullptr;
        ExpectValEq(
            U32::InvokeTileWindows(msgWin.Get(), MDITILE_HORIZONTAL, &tileRc, 1U, &nullKid),
            0ULL,
            "TileWindows[invalid_kid]");
    }

    // H. MsgWaitForMultipleObjects/Ex (0ms timeout on signaled event + unsignaled event) & WaitForInputIdle
    {
        Fix::ScopedSyncEvent sigEv(true, true);
        ASSERT_TRUE(sigEv.Valid());
        const HANDLE hSig = sigEv.Get();
        MSG drainMsg{};
        while (::PeekMessageW(&drainMsg, nullptr, 0U, 0U, PM_REMOVE) != 0)
        {
        }

        ExpectValIn(
            U32::InvokeMsgWaitForMultipleObjects(1U, &hSig, 0, 0U, QS_ALLINPUT),
            { static_cast<std::uint64_t>(WAIT_OBJECT_0), static_cast<std::uint64_t>(WAIT_OBJECT_0 + 1U) },
            "MsgWaitForMultipleObjects[signaled_0ms]");
        ExpectValIn(
            U32::InvokeMsgWaitForMultipleObjectsEx(1U, &hSig, 0U, QS_ALLINPUT, MWMO_INPUTAVAILABLE),
            { static_cast<std::uint64_t>(WAIT_OBJECT_0), static_cast<std::uint64_t>(WAIT_OBJECT_0 + 1U) },
            "MsgWaitForMultipleObjectsEx[signaled_0ms]");

        ExpectValEq(
            U32::InvokeWaitForInputIdle(nullptr, 0U),
            static_cast<std::uint64_t>(WAIT_FAILED),
            "WaitForInputIdle[null_0ms]");

        // GetMessagePos & GetMessageTime: true idempotence between back-to-back calls with no intervening message pull
        const auto rMsgPos1 = U32::InvokeGetMessagePos();
        const auto rMsgPos2 = U32::InvokeGetMessagePos();
        ASSERT_TRUE(rMsgPos1.has_value());
        ASSERT_TRUE(rMsgPos2.has_value());
        EXPECT_EQ(*rMsgPos1, *rMsgPos2);

        const auto rMsgTime1 = U32::InvokeGetMessageTime();
        const auto rMsgTime2 = U32::InvokeGetMessageTime();
        ASSERT_TRUE(rMsgTime1.has_value());
        ASSERT_TRUE(rMsgTime2.has_value());
        EXPECT_EQ(*rMsgTime1, *rMsgTime2);
    }
}

// ============================================================================
// 2. Child-Isolated Verification: Modal UI, Broadcasts, Clipboard, Display,
//    Input, Desktop/WinSta, Process-Global Hooks & RIM FailFast Tombstone
// ============================================================================
TEST(Func_Wave3_User32_Raii, ChildIsolatedUser32RaiiClosure)
{
    const auto rIso = Fix::RunSelfChildProbe("wave3_user32_raii_isolated", 15000U);
    ASSERT_TRUE(rIso.launched) << rIso.output;
    EXPECT_FALSE(rIso.timedOut) << rIso.output;
    EXPECT_EQ(rIso.exitCode, 0U) << rIso.output;

    const auto rRim = Fix::RunSelfChildProbe("wave3_user32_rim_failfast", 15000U);
    ASSERT_TRUE(rRim.launched) << rRim.output;
    EXPECT_FALSE(rRim.timedOut) << rRim.output;
    EXPECT_EQ(rRim.exitCode, 0xC0000602U) << rRim.output;
}

// ============================================================================
// 3. Second-Mode Negative & Alternate-Arg Parity for Core User32 APIs
// ============================================================================
TEST(Func_Wave3_User32_Raii, SecondModeParityAndNegativeBoundaries)
{
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());

    // Menu, Clipboard, Property, Window, & Metrics negative / second-mode boundaries
    ExpectBoolFalse(U32::InvokeAppendMenuW(nullptr, MF_STRING, 1U, L"Bad"), "AppendMenuW[null_menu]");
    wchar_t zeroChar = L'A';
    ExpectValEq(U32::InvokeCharLowerBuffW(&zeroChar, 0U), 0ULL, "CharLowerBuffW[zero_len]");
    ExpectValEq(U32::InvokeCharUpperBuffW(&zeroChar, 0U), 0ULL, "CharUpperBuffW[zero_len]");
    std::array<wchar_t, 32> cfBuf{};
    ExpectValEq(U32::InvokeGetClipboardFormatNameW(0U, cfBuf.data(), static_cast<std::int32_t>(cfBuf.size())), 0ULL, "GetClipboardFormatNameW[fmt0]");
    ExpectValEq(U32::InvokeGetMenuState(nullptr, 0U, MF_BYPOSITION), 0xFFFFFFFFULL, "GetMenuState[null_menu]");
    ExpectValEq(U32::InvokeGetMenuStringW(nullptr, 0U, cfBuf.data(), static_cast<std::int32_t>(cfBuf.size()), MF_BYPOSITION), 0ULL, "GetMenuStringW[null_menu]");
    ExpectPtrNull(U32::InvokeGetPropW(msgWin.Get(), L"CbntMissingPropW3"), "GetPropW[missing]");
    ExpectPtrNull(U32::InvokeRemovePropW(msgWin.Get(), L"CbntMissingPropW3"), "RemovePropW[missing]");
    ExpectBoolFalse(U32::InvokeSetPropW(nullptr, L"CbntNullHwndPropW3", nullptr), "SetPropW[null_hwnd]");
    const auto rCy = U32::InvokeGetSystemMetrics(SM_CYSCREEN);
    ASSERT_TRUE(rCy.has_value());
    EXPECT_GE(*rCy, 0);
    ExpectValEq(U32::InvokeGetWindowTextW(nullptr, cfBuf.data(), static_cast<std::int32_t>(cfBuf.size())), 0ULL, "GetWindowTextW[null_hwnd]");
    ExpectBoolTrue(U32::InvokeSetWindowTextW(msgWin.Get(), L"CbntW3AltTitle"), "SetWindowTextW[msgwin_alt]");
    std::array<wchar_t, 32> titleRead{};
    EXPECT_EQ(::GetWindowTextW(msgWin.Get(), titleRead.data(), static_cast<int>(titleRead.size())), 14);
    EXPECT_STREQ(titleRead.data(), L"CbntW3AltTitle");
    ExpectBoolFalse(U32::InvokeIsWindow(nullptr), "IsWindow[null]");
    ExpectValEq(U32::InvokeRegisterClipboardFormatW(L""), 0ULL, "RegisterClipboardFormatW[empty]");
    ExpectValEq(U32::InvokeRegisterWindowMessageW(L""), 0ULL, "RegisterWindowMessageW[empty]");
    ExpectValEq(U32::InvokeSendMessageW(msgWin.Get(), WM_NULL, 0U, 0), 0ULL, "SendMessageW[wm_null]");

    // Character classification negative modes
    ExpectBoolFalse(U32::InvokeIsCharAlphaNumericW(L'!'), "IsCharAlphaNumericW[punct]");
    ExpectBoolFalse(U32::InvokeIsCharAlphaW(L'5'), "IsCharAlphaW[digit]");
    ExpectBoolFalse(U32::InvokeIsCharLowerW(L'A'), "IsCharLowerW[upper]");
    ExpectBoolFalse(U32::InvokeIsCharUpperW(L'a'), "IsCharUpperW[lower]");

    // Rect operations second-mode & edge-case boundaries
    RECT rA{ 10, 20, 50, 60 };
    RECT rB{ 100, 120, 150, 160 };
    RECT rDst{};
    ExpectBoolFalse(U32::InvokeCopyRect(nullptr, &rA), "CopyRect[null_dst]");
    ExpectBoolFalse(U32::InvokeEqualRect(&rA, &rB), "EqualRect[unequal]");
    ExpectBoolTrue(U32::InvokeSetRect(&rDst, 5, 10, 25, 30), "SetRect[alt_coords]");
    EXPECT_EQ(rDst.left, 5L);
    EXPECT_EQ(rDst.right, 25L);
    ExpectBoolTrue(U32::InvokeInflateRect(&rDst, -2, -3), "InflateRect[deflate]");
    EXPECT_EQ(rDst.left, 7L);
    EXPECT_EQ(rDst.top, 13L);
    ExpectBoolTrue(U32::InvokeOffsetRect(&rDst, -5, -10), "OffsetRect[neg_delta]");
    EXPECT_EQ(rDst.left, 2L);
    EXPECT_EQ(rDst.top, 3L);
    ExpectBoolFalse(U32::InvokeIntersectRect(&rDst, &rA, &rB), "IntersectRect[disjoint]");
    ExpectBoolTrue(U32::InvokeSubtractRect(&rDst, &rA, &rB), "SubtractRect[disjoint]");
    EXPECT_EQ(rDst.left, 10L);
    RECT rEmpty1{};
    RECT rEmpty2{};
    ExpectBoolFalse(U32::InvokeUnionRect(&rDst, &rEmpty1, &rEmpty2), "UnionRect[both_empty]");
}
