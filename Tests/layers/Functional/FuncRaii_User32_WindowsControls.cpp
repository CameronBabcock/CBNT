/// @file FuncRaii_User32_WindowsControls.cpp
/// @brief Hand-crafted C++23 RAII positive, negative-boundary, two-phase buffer-sizing,
///        distinct flags/enum, and optional-pointer functional verification for `user32.dll`
///        windows, child controls, dialogs, carets, resources, and data exports.
///        Zero `legacy slot-arena`, zero `legacy calibrated macros`, zero `reinterpret_cast`/
///        `const_cast`, zero handle leaks, dual-arch x64 + Win32 & Session-0 safe.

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
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

class ScopedHwnd final
{
public:
    explicit ScopedHwnd(HWND h = nullptr) noexcept : m_hwnd(h) {}
    ScopedHwnd(const ScopedHwnd&) = delete;
    ScopedHwnd& operator=(const ScopedHwnd&) = delete;
    ~ScopedHwnd() noexcept
    {
        if (m_hwnd != nullptr)
        {
            ::DestroyWindow(m_hwnd);
        }
    }
    [[nodiscard]] HWND Get() const noexcept { return m_hwnd; }
    [[nodiscard]] bool Valid() const noexcept { return m_hwnd != nullptr; }

private:
    HWND m_hwnd{ nullptr };
};

class ScopedCaretGuard final
{
public:
    explicit ScopedCaretGuard(bool created = false) noexcept : m_created(created) {}
    ScopedCaretGuard(const ScopedCaretGuard&) = delete;
    ScopedCaretGuard& operator=(const ScopedCaretGuard&) = delete;
    ~ScopedCaretGuard() noexcept
    {
        if (m_created)
        {
            ::DestroyCaret();
        }
    }

private:
    bool m_created{ false };
};

class ScopedCwdGuard final
{
public:
    ScopedCwdGuard()
    {
        const DWORD need = ::GetCurrentDirectoryW(0U, nullptr);
        if (need > 0U)
        {
            m_saved.resize(static_cast<std::size_t>(need), L'\0');
            const DWORD got = ::GetCurrentDirectoryW(need, m_saved.data());
            if (got == 0U || got >= need)
            {
                m_saved.clear();
            }
        }
    }
    ScopedCwdGuard(const ScopedCwdGuard&) = delete;
    ScopedCwdGuard& operator=(const ScopedCwdGuard&) = delete;
    ~ScopedCwdGuard() noexcept
    {
        if (!m_saved.empty())
        {
            static_cast<void>(::SetCurrentDirectoryW(m_saved.data()));
        }
    }

private:
    std::vector<wchar_t> m_saved;
};

struct alignas(4) MinimalRaiiDlgTemplate
{
    DLGTEMPLATE tmpl;
    std::uint16_t menu;
    std::uint16_t cls;
    std::uint16_t title;
};

struct LocalWindowCompAttrData
{
    std::uint32_t attrib;
    void* pvData;
    std::size_t cbData;
};

INT_PTR __stdcall RaiiModelessDlgProc(HWND, UINT msg, WPARAM, LPARAM) noexcept
{
    return msg == WM_INITDIALOG ? TRUE : FALSE;
}

INT_PTR __stdcall RaiiEndDlgViaInvokeProc(HWND hDlg, UINT msg, WPARAM, LPARAM lp) noexcept
{
    if (msg == WM_INITDIALOG)
    {
        const auto rEnd = U32::InvokeEndDialog(hDlg, lp != 0 ? static_cast<std::intptr_t>(lp) : static_cast<std::intptr_t>(55));
        return (rEnd.has_value() && *rEnd != 0) ? TRUE : FALSE;
    }
    return FALSE;
}

[[nodiscard]] HWND InvalidRaiiHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
}

class ScopedLocalClass final
{
public:
    ScopedLocalClass(const wchar_t* className, HINSTANCE hInst, int cbClsExtra) noexcept
        : m_name(className), m_inst(hInst)
    {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = ::DefWindowProcW;
        wc.hInstance = hInst;
        wc.cbClsExtra = cbClsExtra;
        wc.lpszClassName = className;
        m_atom = ::RegisterClassExW(&wc);
    }
    ScopedLocalClass(const ScopedLocalClass&) = delete;
    ScopedLocalClass& operator=(const ScopedLocalClass&) = delete;
    ~ScopedLocalClass() noexcept
    {
        if (m_atom != 0U)
        {
            ::UnregisterClassW(m_name, m_inst);
        }
    }
    [[nodiscard]] bool Valid() const noexcept { return m_atom != 0U; }

private:
    const wchar_t* m_name{ nullptr };
    HINSTANCE m_inst{ nullptr };
    ATOM m_atom{ 0U };
};

class ScopedAccel final
{
public:
    explicit ScopedAccel(HACCEL h = nullptr) noexcept : m_h(h) {}
    ScopedAccel(const ScopedAccel&) = delete;
    ScopedAccel& operator=(const ScopedAccel&) = delete;
    ~ScopedAccel() noexcept
    {
        if (m_h != nullptr)
        {
            ::DestroyAcceleratorTable(m_h);
        }
    }
    [[nodiscard]] HACCEL Get() const noexcept { return m_h; }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HACCEL m_h{ nullptr };
};

class ScopedGdiObj final
{
public:
    explicit ScopedGdiObj(HGDIOBJ h = nullptr) noexcept : m_h(h) {}
    ScopedGdiObj(const ScopedGdiObj&) = delete;
    ScopedGdiObj& operator=(const ScopedGdiObj&) = delete;
    ~ScopedGdiObj() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteObject(m_h);
        }
    }
    [[nodiscard]] HGDIOBJ Get() const noexcept { return m_h; }
    void Release() noexcept { m_h = nullptr; }

private:
    HGDIOBJ m_h{ nullptr };
};

class ScopedIconObj final
{
public:
    explicit ScopedIconObj(HICON h = nullptr) noexcept : m_h(h) {}
    ScopedIconObj(const ScopedIconObj&) = delete;
    ScopedIconObj& operator=(const ScopedIconObj&) = delete;
    ~ScopedIconObj() noexcept
    {
        if (m_h != nullptr)
        {
            ::DestroyIcon(m_h);
        }
    }
    [[nodiscard]] HICON Get() const noexcept { return m_h; }

private:
    HICON m_h{ nullptr };
};

void __stdcall RaiiNoopWinEventProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) noexcept
{
}

} // namespace

// ============================================================================
// 1. Live Window Management, Carets, Child Controls & DPI/Filter RAII Flows
// ============================================================================
TEST(Func_Raii_User32_WindowsControls, LiveWindowCaretFilterAndShellHookRaii)
{
    Fix::ScopedMessageWindow owner(L"CbntRaiiWinOwner");
    ASSERT_TRUE(owner.Valid());
    const HWND hOwner = owner.Get();
    const HWND kInvalidHwnd = InvalidRaiiHwnd();
    const HINSTANCE hInst = ::GetModuleHandleW(nullptr);

    // Create a hidden top-level overlapped window (destroyed cleanly via RAII) for caret/close/band checks
    ScopedHwnd hiddenTop(::CreateWindowExW(
        0U, L"STATIC", L"CbntHiddenTop", WS_OVERLAPPEDWINDOW, 0, 0, 80, 40, nullptr, nullptr, hInst, nullptr));
    ASSERT_TRUE(hiddenTop.Valid());

    // CreateCaret / ShowCaret / HideCaret live RAII lifecycle + negative boundaries
    {
        const auto rCaret = U32::InvokeCreateCaret(hiddenTop.Get(), nullptr, 2, 12);
        ExpectBoolTrue(rCaret, "CreateCaret[live_top]");
        ScopedCaretGuard caretGuard(rCaret.value_or(0) != 0);

        ExpectBoolTrue(U32::InvokeShowCaret(hiddenTop.Get()), "ShowCaret[live_top]");
        ExpectBoolTrue(U32::InvokeHideCaret(hiddenTop.Get()), "HideCaret[live_top]");
        ExpectBoolTrue(U32::InvokeShowCaret(nullptr), "ShowCaret[null_current_thread]");
        ExpectBoolTrue(U32::InvokeHideCaret(nullptr), "HideCaret[null_current_thread]");
    }
    ExpectBoolFalse(U32::InvokeCreateCaret(nullptr, nullptr, 0, 0), "CreateCaret[null_hwnd]");
    ExpectBoolFalse(U32::InvokeCreateCaret(kInvalidHwnd, nullptr, 2, 12), "CreateCaret[invalid_hwnd]");
    ExpectBoolFalse(U32::InvokeShowCaret(kInvalidHwnd), "ShowCaret[invalid_hwnd]");
    ExpectBoolFalse(U32::InvokeHideCaret(kInvalidHwnd), "HideCaret[invalid_hwnd]");

    // BringWindowToTop / OpenIcon / CloseWindow / ArrangeIconicWindows / AnimateWindow
    ExpectBoolTrue(U32::InvokeBringWindowToTop(hOwner), "BringWindowToTop[live]");
    ExpectBoolFalse(U32::InvokeBringWindowToTop(nullptr), "BringWindowToTop[null]");
    ExpectBoolFalse(U32::InvokeBringWindowToTop(kInvalidHwnd), "BringWindowToTop[invalid]");

    ExpectBoolTrue(U32::InvokeOpenIcon(hOwner), "OpenIcon[live]");
    ExpectBoolFalse(U32::InvokeOpenIcon(nullptr), "OpenIcon[null]");

    // CloseWindow on hidden overlapped window + negative null/invalid
    ExpectBoolTrue(U32::InvokeCloseWindow(hiddenTop.Get()), "CloseWindow[hidden_top]");
    ExpectBoolFalse(U32::InvokeCloseWindow(nullptr), "CloseWindow[null]");
    ExpectBoolFalse(U32::InvokeCloseWindow(kInvalidHwnd), "CloseWindow[invalid]");

    ExpectValEq(U32::InvokeArrangeIconicWindows(hOwner), 0ULL, "ArrangeIconicWindows[no_iconic_children]");
    ExpectValEq(U32::InvokeArrangeIconicWindows(nullptr), 0ULL, "ArrangeIconicWindows[null]");

    // AnimateWindow: invalid/zero flags on live & null HWND (distinct flags!)
    ExpectBoolFalse(U32::InvokeAnimateWindow(hOwner, 0U, 0U), "AnimateWindow[live_zero_flags]");
    ExpectBoolFalse(U32::InvokeAnimateWindow(nullptr, 10U, AW_HIDE | AW_BLEND), "AnimateWindow[null_hide_blend]");

    // ChangeWindowMessageFilterEx: live allow with non-null & null CHANGEFILTERSTRUCT + distinct-action negatives
    CHANGEFILTERSTRUCT cfs{};
    cfs.cbSize = sizeof(cfs);
    ExpectBoolTrue(
        U32::InvokeChangeWindowMessageFilterEx(hOwner, WM_USER + 111U, MSGFLT_ALLOW, &cfs),
        "ChangeWindowMessageFilterEx[allow_with_cfs]");
    ExpectBoolTrue(
        U32::InvokeChangeWindowMessageFilterEx(hOwner, WM_USER + 112U, MSGFLT_ALLOW, nullptr),
        "ChangeWindowMessageFilterEx[allow_null_cfs]");
    ExpectBoolFalse(
        U32::InvokeChangeWindowMessageFilterEx(kInvalidHwnd, WM_USER + 111U, MSGFLT_DISALLOW, &cfs),
        "ChangeWindowMessageFilterEx[invalid_hwnd_disallow]");
    ExpectBoolFalse(
        U32::InvokeChangeWindowMessageFilterEx(nullptr, 0U, MSGFLT_RESET, nullptr),
        "ChangeWindowMessageFilterEx[null_hwnd_reset]");

    // RegisterShellHookWindow / DeregisterShellHookWindow live round-trip + negative boundaries
    ExpectBoolTrue(U32::InvokeRegisterShellHookWindow(hOwner), "RegisterShellHookWindow[live]");
    ExpectBoolTrue(U32::InvokeDeregisterShellHookWindow(hOwner), "DeregisterShellHookWindow[live]");
    ExpectBoolFalse(U32::InvokeRegisterShellHookWindow(kInvalidHwnd), "RegisterShellHookWindow[invalid]");
    ExpectBoolFalse(U32::InvokeDeregisterShellHookWindow(nullptr), "DeregisterShellHookWindow[null]");
    ExpectBoolFalse(U32::InvokeDeregisterShellHookWindow(kInvalidHwnd), "DeregisterShellHookWindow[invalid]");

    // EnableNonClientDpiScaling (only succeeds during WM_NCCREATE on top-level, fails cleanly outside/on invalid)
    ExpectBoolFalse(U32::InvokeEnableNonClientDpiScaling(nullptr), "EnableNonClientDpiScaling[null]");
    ExpectBoolFalse(U32::InvokeEnableNonClientDpiScaling(kInvalidHwnd), "EnableNonClientDpiScaling[invalid]");

    // AdjustWindowRect / Ex / ExForDpi: distinct styles/flags with geometric invariants (lpRect is non-null by contract)
    RECT adjRc{ 0, 0, 200, 100 };
    ExpectBoolTrue(U32::InvokeAdjustWindowRect(&adjRc, WS_OVERLAPPEDWINDOW, 1), "AdjustWindowRect[overlapped_menu]");
    EXPECT_GT(adjRc.right - adjRc.left, 200L);
    EXPECT_GT(adjRc.bottom - adjRc.top, 100L);
    RECT adjPopup{ 0, 0, 100, 50 };
    ExpectBoolTrue(U32::InvokeAdjustWindowRect(&adjPopup, WS_POPUP, 0), "AdjustWindowRect[popup_borderless]");
    EXPECT_EQ(adjPopup.right - adjPopup.left, 100L);
    EXPECT_EQ(adjPopup.bottom - adjPopup.top, 50L);

    RECT adjExRc{ 0, 0, 160, 80 };
    ExpectBoolTrue(
        U32::InvokeAdjustWindowRectEx(&adjExRc, WS_CAPTION | WS_THICKFRAME, 0, WS_EX_TOOLWINDOW),
        "AdjustWindowRectEx[toolwindow]");
    EXPECT_GT(adjExRc.right - adjExRc.left, 160L);
    RECT adjExPopup{ 0, 0, 100, 50 };
    ExpectBoolTrue(
        U32::InvokeAdjustWindowRectEx(&adjExPopup, WS_POPUP, 0, 0U),
        "AdjustWindowRectEx[popup_borderless]");
    EXPECT_EQ(adjExPopup.right - adjExPopup.left, 100L);
    EXPECT_EQ(adjExPopup.bottom - adjExPopup.top, 50L);

    RECT adjDpiRc{ 0, 0, 160, 80 };
    ExpectBoolTrue(
        U32::InvokeAdjustWindowRectExForDpi(&adjDpiRc, WS_OVERLAPPEDWINDOW, 1, WS_EX_CLIENTEDGE, 144U),
        "AdjustWindowRectExForDpi[144dpi]");
    ExpectBoolFalse(
        U32::InvokeAdjustWindowRectExForDpi(&adjDpiRc, WS_OVERLAPPEDWINDOW, 0, 0U, 0U),
        "AdjustWindowRectExForDpi[zero_dpi]");

    // NotifyOverlayWindow / InheritWindowMonitor / CheckWindowThreadDesktop
    ExpectBoolFalse(U32::InvokeNotifyOverlayWindow(kInvalidHwnd, 0U), "NotifyOverlayWindow[invalid_0]");
    ExpectBoolFalse(U32::InvokeNotifyOverlayWindow(nullptr, 1U), "NotifyOverlayWindow[null_1]");
    ExpectBoolFalse(U32::InvokeInheritWindowMonitor(nullptr, nullptr), "InheritWindowMonitor[null]");
    ExpectBoolFalse(U32::InvokeInheritWindowMonitor(kInvalidHwnd, hOwner), "InheritWindowMonitor[invalid]");

    const HANDLE curTidH = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(::GetCurrentThreadId()));
    ExpectBoolFalse(U32::InvokeCheckWindowThreadDesktop(kInvalidHwnd, curTidH), "CheckWindowThreadDesktop[invalid]");
    ExpectBoolFalse(U32::InvokeCheckWindowThreadDesktop(nullptr, nullptr), "CheckWindowThreadDesktop[null]");

    // GhostWindowFromHungWindow / HungWindowFromGhostWindow (non-hung live window & invalid -> nullptr)
    ExpectPtrNull(U32::InvokeGhostWindowFromHungWindow(hOwner), "GhostWindowFromHungWindow[live_healthy]");
    ExpectPtrNull(U32::InvokeGhostWindowFromHungWindow(nullptr), "GhostWindowFromHungWindow[null]");
    ExpectPtrNull(U32::InvokeHungWindowFromGhostWindow(hOwner), "HungWindowFromGhostWindow[live_healthy]");
    ExpectPtrNull(U32::InvokeHungWindowFromGhostWindow(nullptr), "HungWindowFromGhostWindow[null]");

    // CreateMDIWindowA / CreateMDIWindowW (negative non-MDI parent / invalid class -> nullptr)
    ExpectPtrNull(
        U32::InvokeCreateMDIWindowA("CbntNoSuchMdiA", "T", 0U, 0, 0, 50, 50, kInvalidHwnd, hInst, 0),
        "CreateMDIWindowA[invalid_parent]");
    ExpectPtrNull(
        U32::InvokeCreateMDIWindowA(nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, 0),
        "CreateMDIWindowA[null]");
    ExpectPtrNull(
        U32::InvokeCreateMDIWindowW(L"CbntNoSuchMdiW", L"T", 0U, 0, 0, 50, 50, kInvalidHwnd, hInst, 0),
        "CreateMDIWindowW[invalid_parent]");
    ExpectPtrNull(
        U32::InvokeCreateMDIWindowW(nullptr, nullptr, 0U, 0, 0, 0, 0, nullptr, nullptr, 0),
        "CreateMDIWindowW[null]");
}

// ============================================================================
// 2. Live Child Controls (EDIT / BUTTON / LISTBOX / COMBOBOX) & Dialogs
// ============================================================================
TEST(Func_Raii_User32_WindowsControls, LiveDialogsDlgDirControlsAndMapDialogRect)
{
    Fix::ScopedMessageWindow owner(L"CbntRaiiDlgOwner");
    ASSERT_TRUE(owner.Valid());
    const HINSTANCE hInst = ::GetModuleHandleW(nullptr);
    const HWND kInvalidHwnd = InvalidRaiiHwnd();

    // Live in-memory modeless dialog with real LISTBOX + COMBOBOX + EDIT + STATIC child controls!
    MinimalRaiiDlgTemplate dlgT{};
    dlgT.tmpl.style = WS_POPUP;
    dlgT.tmpl.cx = 120;
    dlgT.tmpl.cy = 80;

    const auto rDlg = U32::InvokeCreateDialogIndirectParamW(
        hInst, &dlgT, owner.Get(), std::bit_cast<void*>(&RaiiModelessDlgProc), 0);
    ExpectPtrNonNull(rDlg, "CreateDialogIndirectParamW[raii_dlg]");
    ScopedHwnd dlgGuard(rDlg.value_or(nullptr));
    ASSERT_TRUE(dlgGuard.Valid());
    const HWND hDlg = dlgGuard.Get();

    constexpr int kIdListBox = 301;
    constexpr int kIdComboBox = 302;
    constexpr int kIdStatic = 303;
    constexpr int kIdEdit = 304;

    ScopedHwnd hList(::CreateWindowExW(
        0U, L"LISTBOX", L"", WS_CHILD | LBS_STANDARD, 2, 2, 80, 40, hDlg,
        std::bit_cast<HMENU>(static_cast<std::uintptr_t>(kIdListBox)), hInst, nullptr));
    ScopedHwnd hCombo(::CreateWindowExW(
        0U, L"COMBOBOX", L"", WS_CHILD | CBS_DROPDOWNLIST, 2, 44, 80, 40, hDlg,
        std::bit_cast<HMENU>(static_cast<std::uintptr_t>(kIdComboBox)), hInst, nullptr));
    ScopedHwnd hStatic(::CreateWindowExW(
        0U, L"STATIC", L"", WS_CHILD, 2, 66, 80, 12, hDlg,
        std::bit_cast<HMENU>(static_cast<std::uintptr_t>(kIdStatic)), hInst, nullptr));
    ScopedHwnd hEdit(::CreateWindowExW(
        0U, L"EDIT", L"CbntRaiiEditText", WS_CHILD | ES_LEFT, 84, 2, 40, 16, hDlg,
        std::bit_cast<HMENU>(static_cast<std::uintptr_t>(kIdEdit)), hInst, nullptr));
    ASSERT_TRUE(hList.Valid());
    ASSERT_TRUE(hCombo.Valid());
    ASSERT_TRUE(hStatic.Valid());
    ASSERT_TRUE(hEdit.Valid());

    // MapDialogRect: positive dialog unit conversion + negative null/invalid
    RECT dlgRc{ 0, 0, 100, 50 };
    ExpectBoolTrue(U32::InvokeMapDialogRect(hDlg, &dlgRc), "MapDialogRect[live_dlg]");
    EXPECT_GT(dlgRc.right, 0L);
    EXPECT_GT(dlgRc.bottom, 0L);
    ExpectBoolFalse(U32::InvokeMapDialogRect(nullptr, &dlgRc), "MapDialogRect[null_dlg]");
    ExpectBoolFalse(U32::InvokeMapDialogRect(kInvalidHwnd, &dlgRc), "MapDialogRect[invalid_dlg]");

    // IsDialogMessage / A / W: live child WM_NULL dispatch returns TRUE; invalid dialog returns FALSE
    MSG dlgMsg{};
    dlgMsg.hwnd = hEdit.Get();
    dlgMsg.message = WM_NULL;
    ExpectBoolTrue(U32::InvokeIsDialogMessage(hDlg, &dlgMsg), "IsDialogMessage[live_wm_null]");
    ExpectBoolFalse(U32::InvokeIsDialogMessage(kInvalidHwnd, &dlgMsg), "IsDialogMessage[invalid_hwnd]");
    ExpectBoolTrue(U32::InvokeIsDialogMessageA(hDlg, &dlgMsg), "IsDialogMessageA[live_wm_null]");
    ExpectBoolFalse(U32::InvokeIsDialogMessageA(kInvalidHwnd, &dlgMsg), "IsDialogMessageA[invalid_hwnd]");
    ExpectBoolTrue(U32::InvokeIsDialogMessageW(hDlg, &dlgMsg), "IsDialogMessageW[live_wm_null]");
    ExpectBoolFalse(U32::InvokeIsDialogMessageW(kInvalidHwnd, &dlgMsg), "IsDialogMessageW[invalid_hwnd]");

    // EndDialog: live invocation inside modal DialogBoxIndirectParamW + negative null/invalid
    EXPECT_EQ(
        U32::InvokeDialogBoxIndirectParamW(
            hInst, &dlgT, owner.Get(), std::bit_cast<void*>(&RaiiEndDlgViaInvokeProc), 88)
            .value_or(-1),
        88);
    ExpectBoolFalse(U32::InvokeEndDialog(nullptr, 0), "EndDialog[null]");
    ExpectBoolFalse(U32::InvokeEndDialog(kInvalidHwnd, 1), "EndDialog[invalid]");

    // GetDialogDpiChangeBehavior / GetDialogControlDpiChangeBehavior: live dialog & child + negative
    ExpectValEq(U32::InvokeGetDialogDpiChangeBehavior(hDlg), 0ULL, "GetDialogDpiChangeBehavior[live_default]");
    ExpectValEq(U32::InvokeGetDialogDpiChangeBehavior(kInvalidHwnd), 0ULL, "GetDialogDpiChangeBehavior[invalid]");
    ExpectValEq(
        U32::InvokeGetDialogControlDpiChangeBehavior(hEdit.Get()),
        0ULL,
        "GetDialogControlDpiChangeBehavior[live_default]");
    ExpectValEq(
        U32::InvokeGetDialogControlDpiChangeBehavior(kInvalidHwnd),
        0ULL,
        "GetDialogControlDpiChangeBehavior[invalid]");

    // DlgDirListA/W + DlgDirSelectExA/W + DlgDirListComboBoxA/W + DlgDirSelectComboBoxExA/W
    // backed by real ScopedTempDir + ScopedTempFile (ScopedCwdGuard restores CWD BEFORE ~ScopedTempDir!)
    Fix::ScopedTempDir tmpDir(L"cbnt_u32_dlgdir");
    ASSERT_TRUE(tmpDir.Valid());
    Fix::ScopedTempFile tmpFile(tmpDir, L"alpha_item.txt", "CBNT");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedCwdGuard restoreCwd;

    // Wide LISTBOX flow: populate -> select index 0 -> two-phase/buffer DlgDirSelectExW
    std::wstring specW = tmpDir.ChildPath(L"*.txt");
    std::vector<wchar_t> specBufW(specW.begin(), specW.end());
    specBufW.push_back(L'\0');
    ExpectBoolTrue(
        U32::InvokeDlgDirListW(hDlg, specBufW.data(), kIdListBox, kIdStatic, DDL_READWRITE),
        "DlgDirListW[temp_dir]");
    EXPECT_NE(::SendMessageW(hList.Get(), LB_SETCURSEL, 0U, 0), LB_ERR);
    std::array<wchar_t, MAX_PATH> selOutW{};
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectExW(hDlg, selOutW.data(), static_cast<std::int32_t>(selOutW.size()), kIdListBox),
        "DlgDirSelectExW[file_not_dir]");
    EXPECT_GT(std::wcslen(selOutW.data()), 0U);
    ExpectBoolFalse(U32::InvokeDlgDirListW(kInvalidHwnd, specBufW.data(), kIdListBox, 0, 0U), "DlgDirListW[invalid]");
    ExpectBoolFalse(U32::InvokeDlgDirSelectExW(kInvalidHwnd, selOutW.data(), 16, kIdListBox), "DlgDirSelectExW[invalid]");

    // ANSI LISTBOX flow
    std::string specA = tmpFile.PathAnsi();
    const std::size_t lastSlash = specA.find_last_of("\\/");
    if (lastSlash != std::string::npos)
    {
        specA = specA.substr(0U, lastSlash + 1U) + "*.txt";
    }
    std::vector<char> specBufA(specA.begin(), specA.end());
    specBufA.push_back('\0');
    ExpectBoolTrue(
        U32::InvokeDlgDirListA(hDlg, specBufA.data(), kIdListBox, kIdStatic, DDL_READWRITE),
        "DlgDirListA[temp_dir]");
    EXPECT_NE(::SendMessageA(hList.Get(), LB_SETCURSEL, 0U, 0), LB_ERR);
    std::array<char, MAX_PATH> selOutA{};
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectExA(hDlg, selOutA.data(), static_cast<std::int32_t>(selOutA.size()), kIdListBox),
        "DlgDirSelectExA[file_not_dir]");
    EXPECT_GT(std::strlen(selOutA.data()), 0U);
    ExpectBoolFalse(U32::InvokeDlgDirListA(kInvalidHwnd, specBufA.data(), kIdListBox, 0, 0U), "DlgDirListA[invalid]");
    ExpectBoolFalse(U32::InvokeDlgDirSelectExA(kInvalidHwnd, selOutA.data(), 16, kIdListBox), "DlgDirSelectExA[invalid]");

    // Wide COMBOBOX flow
    specBufW.assign(specW.begin(), specW.end());
    specBufW.push_back(L'\0');
    ExpectBoolTrue(
        U32::InvokeDlgDirListComboBoxW(hDlg, specBufW.data(), kIdComboBox, kIdStatic, DDL_READWRITE),
        "DlgDirListComboBoxW[temp_dir]");
    EXPECT_NE(::SendMessageW(hCombo.Get(), CB_SETCURSEL, 0U, 0), CB_ERR);
    selOutW.fill(L'\0');
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectComboBoxExW(hDlg, selOutW.data(), static_cast<std::int32_t>(selOutW.size()), kIdComboBox),
        "DlgDirSelectComboBoxExW[file_not_dir]");
    EXPECT_GT(std::wcslen(selOutW.data()), 0U);
    ExpectBoolFalse(
        U32::InvokeDlgDirListComboBoxW(kInvalidHwnd, specBufW.data(), kIdComboBox, 0, 0U),
        "DlgDirListComboBoxW[invalid]");
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectComboBoxExW(kInvalidHwnd, selOutW.data(), 16, kIdComboBox),
        "DlgDirSelectComboBoxExW[invalid]");

    // ANSI COMBOBOX flow
    specBufA.assign(specA.begin(), specA.end());
    specBufA.push_back('\0');
    ExpectBoolTrue(
        U32::InvokeDlgDirListComboBoxA(hDlg, specBufA.data(), kIdComboBox, kIdStatic, DDL_READWRITE),
        "DlgDirListComboBoxA[temp_dir]");
    EXPECT_NE(::SendMessageA(hCombo.Get(), CB_SETCURSEL, 0U, 0), CB_ERR);
    selOutA.fill('\0');
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectComboBoxExA(hDlg, selOutA.data(), static_cast<std::int32_t>(selOutA.size()), kIdComboBox),
        "DlgDirSelectComboBoxExA[file_not_dir]");
    EXPECT_GT(std::strlen(selOutA.data()), 0U);
    ExpectBoolFalse(
        U32::InvokeDlgDirListComboBoxA(kInvalidHwnd, specBufA.data(), kIdComboBox, 0, 0U),
        "DlgDirListComboBoxA[invalid]");
    ExpectBoolFalse(
        U32::InvokeDlgDirSelectComboBoxExA(kInvalidHwnd, selOutA.data(), 16, kIdComboBox),
        "DlgDirSelectComboBoxExA[invalid]");
}

// ============================================================================
// 3. Window Queries, Two-Phase Buffer Sizing, Painting Helpers, Resources & Data Exports
// ============================================================================
TEST(Func_Raii_User32_WindowsControls, WindowQueriesResourcesPaintingAndDataExports)
{
    Fix::ScopedMessageWindow msgWin(L"CbntRaiiQueryWnd");
    ASSERT_TRUE(msgWin.Valid());
    const HWND hWnd = msgWin.Get();
    const HWND kInvalidHwnd = InvalidRaiiHwnd();
    const HINSTANCE hInst = ::GetModuleHandleW(nullptr);
    const HINSTANCE hUser32 = ::GetModuleHandleW(L"user32.dll");
    ASSERT_NE(hUser32, nullptr);

    // GetWindowModuleFileName & A/W: two-phase small/zero probe -> full buffer fill + negative
    {
        std::array<char, 4> smallBuf{};
        ExpectValEq(U32::InvokeGetWindowModuleFileName(hWnd, smallBuf.data(), 0U), 0ULL, "GetWindowModuleFileName[cap0]");
        std::vector<char> modBuf(MAX_PATH, '\0');
        const auto rLen = U32::InvokeGetWindowModuleFileName(hWnd, modBuf.data(), static_cast<std::uint32_t>(modBuf.size()));
        ASSERT_TRUE(rLen.has_value());
        EXPECT_GT(*rLen, 0U);
        ExpectValEq(U32::InvokeGetWindowModuleFileName(kInvalidHwnd, modBuf.data(), MAX_PATH), 0ULL, "GetWindowModuleFileName[invalid]");

        ExpectValEq(U32::InvokeGetWindowModuleFileNameA(hWnd, smallBuf.data(), 0U), 0ULL, "GetWindowModuleFileNameA[cap0]");
        const auto rLenA = U32::InvokeGetWindowModuleFileNameA(hWnd, modBuf.data(), static_cast<std::uint32_t>(modBuf.size()));
        ASSERT_TRUE(rLenA.has_value());
        EXPECT_GT(*rLenA, 0U);

        std::array<wchar_t, 4> smallW{};
        ExpectValEq(U32::InvokeGetWindowModuleFileNameW(hWnd, smallW.data(), 0U), 0ULL, "GetWindowModuleFileNameW[cap0]");
        std::vector<wchar_t> modBufW(MAX_PATH, L'\0');
        const auto rLenW = U32::InvokeGetWindowModuleFileNameW(hWnd, modBufW.data(), static_cast<std::uint32_t>(modBufW.size()));
        ASSERT_TRUE(rLenW.has_value());
        EXPECT_GT(*rLenW, 0U);
    }

    // RealGetWindowClass: two-phase 0-cap probe -> allocated buffer fill + negative
    {
        ExpectValEq(U32::InvokeRealGetWindowClass(hWnd, nullptr, 0U), 0ULL, "RealGetWindowClass[cap0]");
        std::vector<char> clsBuf(128U, '\0');
        const auto rCls = U32::InvokeRealGetWindowClass(hWnd, clsBuf.data(), static_cast<std::uint32_t>(clsBuf.size()));
        ASSERT_TRUE(rCls.has_value());
        EXPECT_GT(*rCls, 0U);
        ExpectValEq(U32::InvokeRealGetWindowClass(kInvalidHwnd, clsBuf.data(), 128U), 0ULL, "RealGetWindowClass[invalid]");
    }

    // GetTopLevelWindow / GetWindowBand / GetWindowCompositionAttribute / GetWindowCompositionInfo / GetInternalWindowPos
    ScopedHwnd hiddenTop(::CreateWindowExW(
        0U, L"STATIC", L"CbntQueryTop", WS_OVERLAPPEDWINDOW, 0, 0, 64, 32, nullptr, nullptr, hInst, nullptr));
    ASSERT_TRUE(hiddenTop.Valid());

    ExpectValEq(
        U32::InvokeGetTopLevelWindow(hiddenTop.Get()),
        static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hiddenTop.Get())),
        "GetTopLevelWindow[live_top]");
    ExpectValEq(U32::InvokeGetTopLevelWindow(hWnd), 0ULL, "GetTopLevelWindow[msgonly]");
    ExpectValEq(U32::InvokeGetTopLevelWindow(kInvalidHwnd), 0ULL, "GetTopLevelWindow[invalid]");

    std::uint32_t bandOut = 0U;
    ExpectBoolTrue(U32::InvokeGetWindowBand(hiddenTop.Get(), &bandOut), "GetWindowBand[live_top]");
    EXPECT_GT(bandOut, 0U);
    ExpectBoolFalse(U32::InvokeGetWindowBand(kInvalidHwnd, &bandOut), "GetWindowBand[invalid]");
    ExpectBoolFalse(U32::InvokeGetWindowBand(hiddenTop.Get(), nullptr), "GetWindowBand[null_out]");

    std::uint32_t compVal = 0U;
    LocalWindowCompAttrData wca{};
    wca.attrib = 1U; // WCA_NCRENDERING_ENABLED
    wca.pvData = &compVal;
    wca.cbData = sizeof(compVal);
    {
        const auto rWca = U32::InvokeGetWindowCompositionAttribute(hiddenTop.Get(), &wca);
        ASSERT_TRUE(rWca.has_value());
        EXPECT_TRUE(*rWca == 0 || *rWca == 1);
    }
    ExpectBoolFalse(U32::InvokeGetWindowCompositionAttribute(kInvalidHwnd, &wca), "GetWindowCompositionAttribute[invalid]");

    std::array<std::uint64_t, 8> compInfoBuf{};
    ExpectBoolFalse(
        U32::InvokeGetWindowCompositionInfo(kInvalidHwnd, std::bit_cast<std::uintptr_t>(compInfoBuf.data())),
        "GetWindowCompositionInfo[invalid]");
    ExpectBoolFalse(U32::InvokeGetWindowCompositionInfo(nullptr, 0U), "GetWindowCompositionInfo[null]");

    RECT normRc{};
    POINT minPt{};
    const auto rIwp = U32::InvokeGetInternalWindowPos(hiddenTop.Get(), &normRc, &minPt);
    ASSERT_TRUE(rIwp.has_value());
    EXPECT_GT(*rIwp, 0U);
    ExpectValEq(U32::InvokeGetInternalWindowPos(kInvalidHwnd, &normRc, &minPt), 0ULL, "GetInternalWindowPos[invalid]");
    ExpectValEq(U32::InvokeGetInternalWindowPos(hiddenTop.Get(), nullptr, nullptr), *rIwp, "GetInternalWindowPos[null_opt_ptrs]");

    // GetWindowMinimizeRect / InternalGetWindowIcon / IsWindow* predicates
    RECT minRc{};
    ExpectBoolFalse(U32::InvokeGetWindowMinimizeRect(kInvalidHwnd, &minRc), "GetWindowMinimizeRect[invalid]");
    ExpectBoolFalse(U32::InvokeGetWindowMinimizeRect(kInvalidHwnd, nullptr), "GetWindowMinimizeRect[invalid_null]");

    ExpectPtrNull(U32::InvokeInternalGetWindowIcon(nullptr, 0U), "InternalGetWindowIcon[null]");
    ExpectPtrNull(U32::InvokeInternalGetWindowIcon(kInvalidHwnd, ICON_SMALL), "InternalGetWindowIcon[invalid]");

    ExpectBoolFalse(U32::InvokeIsWindowRedirectedForPrint(hWnd), "IsWindowRedirectedForPrint[live_msgwin]");
    ExpectBoolFalse(U32::InvokeIsWindowRedirectedForPrint(kInvalidHwnd), "IsWindowRedirectedForPrint[invalid]");
    ExpectBoolFalse(U32::InvokeIsWindowDisplayChangeSuppressed(hWnd), "IsWindowDisplayChangeSuppressed[live_msgwin]");
    ExpectBoolFalse(U32::InvokeIsWindowDisplayChangeSuppressed(kInvalidHwnd), "IsWindowDisplayChangeSuppressed[invalid]");
    ExpectPtrNull(U32::InvokeIsServerSideWindow(nullptr), "IsServerSideWindow[null]");
    ExpectPtrNull(U32::InvokeIsServerSideWindow(kInvalidHwnd), "IsServerSideWindow[invalid]");
    ExpectPtrNull(U32::InvokeIsInDesktopWindowBand(nullptr), "IsInDesktopWindowBand[null]");
    ExpectPtrNull(U32::InvokeIsInDesktopWindowBand(kInvalidHwnd), "IsInDesktopWindowBand[invalid]");

    std::int32_t isIntercept = -1;
    ExpectBoolFalse(U32::InvokeIsInterceptWindow(kInvalidHwnd, &isIntercept), "IsInterceptWindow[invalid]");
    ExpectBoolFalse(U32::InvokeIsInterceptWindow(nullptr, &isIntercept), "IsInterceptWindow[null]");

    // GetUpdateRgn: Session 0 negative-only boundaries (NULL / invalid HWND with NULL HRGN -> ERROR == 0)
    ExpectValEq(U32::InvokeGetUpdateRgn(nullptr, nullptr, 0), 0ULL, "GetUpdateRgn[null_0]");
    ExpectValEq(U32::InvokeGetUpdateRgn(kInvalidHwnd, nullptr, 1), 0ULL, "GetUpdateRgn[invalid_1]");

    // GetAltTabInfo / A / W: negative boundaries (Alt-Tab switcher is not active in Session 0)
    ALTTABINFO ati{};
    ati.cbSize = sizeof(ati);
    std::array<char, 64> altTxtA{};
    std::array<wchar_t, 64> altTxtW{};
    ExpectBoolFalse(U32::InvokeGetAltTabInfo(nullptr, 0, &ati, altTxtW.data(), 64U), "GetAltTabInfo[null]");
    ExpectBoolFalse(U32::InvokeGetAltTabInfo(kInvalidHwnd, 0, &ati, nullptr, 0U), "GetAltTabInfo[invalid]");
    ExpectBoolFalse(U32::InvokeGetAltTabInfoA(nullptr, 0, &ati, altTxtA.data(), 64U), "GetAltTabInfoA[null]");
    ExpectBoolFalse(U32::InvokeGetAltTabInfoA(kInvalidHwnd, 0, &ati, nullptr, 0U), "GetAltTabInfoA[invalid]");
    ExpectBoolFalse(U32::InvokeGetAltTabInfoW(nullptr, 0, &ati, altTxtW.data(), 64U), "GetAltTabInfoW[null]");
    ExpectBoolFalse(U32::InvokeGetAltTabInfoW(kInvalidHwnd, 0, &ati, nullptr, 0U), "GetAltTabInfoW[invalid]");

    // Offscreen DC helpers: GetTabbedTextExtentA, AlignRects, PrintWindow, DrawAnimatedRects, PaintDesktop, PaintMenuBar, CalcMenuBar
    Fix::ScopedMemoryDc dc(32, 32);
    ASSERT_TRUE(dc.Valid());
    const std::array<std::int32_t, 2> tabStops{ 16, 32 };
    const auto rTte1 = U32::InvokeGetTabbedTextExtentA(dc.Dc(), "A\tB", 3, 2, tabStops.data());
    ASSERT_TRUE(rTte1.has_value());
    EXPECT_GT(*rTte1, 0U);
    const auto rTte2 = U32::InvokeGetTabbedTextExtentA(dc.Dc(), "A\tB", 3, 0, nullptr);
    ASSERT_TRUE(rTte2.has_value());
    EXPECT_GT(*rTte2, 0U);
    ExpectValEq(U32::InvokeGetTabbedTextExtentA(nullptr, nullptr, 0, 0, nullptr), 0ULL, "GetTabbedTextExtentA[null]");

    std::array<RECT, 2> alignRc{ RECT{ 0, 0, 20, 20 }, RECT{ 25, 0, 45, 20 } };
    ExpectBoolTrue(U32::InvokeAlignRects(alignRc.data(), 0U, 0U, '\0'), "AlignRects[count0_mode0]");
    ExpectBoolTrue(U32::InvokeAlignRects(alignRc.data(), 2U, 0U, '\0'), "AlignRects[count2_mode0]");

    ExpectBoolFalse(U32::InvokePrintWindow(nullptr, dc.Dc(), 0U), "PrintWindow[null_hwnd]");
    ExpectBoolFalse(U32::InvokePrintWindow(kInvalidHwnd, dc.Dc(), PW_CLIENTONLY), "PrintWindow[invalid_hwnd]");

    const RECT aniFrom{ 0, 0, 16, 16 };
    const RECT aniTo{ 16, 16, 32, 32 };
    ExpectBoolFalse(U32::InvokeDrawAnimatedRects(nullptr, IDANI_CAPTION, &aniFrom, &aniTo), "DrawAnimatedRects[null_hwnd]");
    ExpectBoolFalse(U32::InvokeDrawAnimatedRects(kInvalidHwnd, IDANI_CAPTION, &aniFrom, &aniTo), "DrawAnimatedRects[invalid_hwnd]");

    ExpectBoolFalse(U32::InvokePaintDesktop(nullptr), "PaintDesktop[null_dc]");
    ExpectBoolFalse(
        U32::InvokePaintDesktop(std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x12345678U))),
        "PaintDesktop[invalid_dc]");

    ExpectBoolFalse(U32::InvokePaintMenuBar(kInvalidHwnd, dc.Dc(), 0U, 0U, 0, 0U), "PaintMenuBar[invalid_0]");
    ExpectBoolFalse(U32::InvokePaintMenuBar(nullptr, nullptr, 1U, 1U, 1, 1U), "PaintMenuBar[null_1]");

    std::array<std::uint8_t, 64> calcMbBuf{};
    ExpectBoolFalse(U32::InvokeCalcMenuBar(kInvalidHwnd, 0U, 0U, 0U, calcMbBuf.data()), "CalcMenuBar[invalid_0]");
    ExpectBoolFalse(U32::InvokeCalcMenuBar(nullptr, 1U, 1U, 1U, nullptr), "CalcMenuBar[null_1]");

    // Resource loaders: LoadStringA/W (live user32.dll ID 800 "OK" + two-phase + negative),
    // LoadMenuA/W, LoadBitmapA/W, LoadAcceleratorsA/W (negative nonexistent resources -> nullptr)
    {
        wchar_t* strPtrW = nullptr;
        const auto rLen0 = U32::InvokeLoadStringW(hUser32, 800U, std::bit_cast<wchar_t*>(&strPtrW), 0);
        ASSERT_TRUE(rLen0.has_value());
        EXPECT_GT(*rLen0, 0);
        std::vector<wchar_t> strBufW(static_cast<std::size_t>(*rLen0) + 4U, L'\0');
        const auto rLenFill = U32::InvokeLoadStringW(hUser32, 800U, strBufW.data(), static_cast<std::int32_t>(strBufW.size()));
        ASSERT_TRUE(rLenFill.has_value());
        EXPECT_EQ(*rLenFill, *rLen0);
        ExpectValEq(U32::InvokeLoadStringW(hInst, 0xFFFEU, strBufW.data(), static_cast<std::int32_t>(strBufW.size())), 0ULL, "LoadStringW[missing]");

        std::array<char, 4> smallStrA{};
        ExpectValEq(U32::InvokeLoadStringA(hUser32, 800U, smallStrA.data(), 0), -1, "LoadStringA[cap0]");
        std::vector<char> strBufA(64U, '\0');
        const auto rLenA = U32::InvokeLoadStringA(hUser32, 800U, strBufA.data(), static_cast<std::int32_t>(strBufA.size()));
        ASSERT_TRUE(rLenA.has_value());
        EXPECT_GT(*rLenA, 0);
        ExpectValEq(U32::InvokeLoadStringA(hInst, 0xFFFEU, strBufA.data(), 64), 0ULL, "LoadStringA[missing]");
    }

    ExpectPtrNull(U32::InvokeLoadMenuA(hInst, "CbntMissingMenuA"), "LoadMenuA[missing]");
    ExpectPtrNull(U32::InvokeLoadMenuA(nullptr, nullptr), "LoadMenuA[null]");
    ExpectPtrNull(U32::InvokeLoadMenuW(hInst, L"CbntMissingMenuW"), "LoadMenuW[missing]");
    ExpectPtrNull(U32::InvokeLoadMenuW(nullptr, nullptr), "LoadMenuW[null]");

    ExpectPtrNull(U32::InvokeLoadBitmapA(hInst, "CbntMissingBmpA"), "LoadBitmapA[missing]");
    ExpectPtrNull(U32::InvokeLoadBitmapA(nullptr, nullptr), "LoadBitmapA[null]");
    ExpectPtrNull(U32::InvokeLoadBitmapW(hInst, L"CbntMissingBmpW"), "LoadBitmapW[missing]");
    ExpectPtrNull(U32::InvokeLoadBitmapW(nullptr, nullptr), "LoadBitmapW[null]");

    ExpectPtrNull(U32::InvokeLoadAcceleratorsA(hInst, "CbntMissingAccA"), "LoadAcceleratorsA[missing]");
    ExpectPtrNull(U32::InvokeLoadAcceleratorsA(nullptr, nullptr), "LoadAcceleratorsA[null]");
    ExpectPtrNull(U32::InvokeLoadAcceleratorsW(hInst, L"CbntMissingAccW"), "LoadAcceleratorsW[missing]");
    ExpectPtrNull(U32::InvokeLoadAcceleratorsW(nullptr, nullptr), "LoadAcceleratorsW[null]");

    // Data exports: gSharedInfo & gapfnScSendMessage (2nd+ live verification across Data + Address!)
    {
        const auto rSharedData = U32::ResolvegSharedInfoData();
        const auto rSharedAddr = U32::ResolvegSharedInfoAddress();
        ExpectPtrNonNull(rSharedData, "gSharedInfo[data]");
        ExpectPtrNonNull(rSharedAddr, "gSharedInfo[addr]");
        if (rSharedData.has_value() && rSharedAddr.has_value())
        {
            EXPECT_EQ(*rSharedData, *rSharedAddr);
            std::uintptr_t psiWord = 0U;
            std::memcpy(&psiWord, *rSharedData, sizeof(psiWord));
            EXPECT_NE(psiWord, 0U);
        }

        const auto rSendData = U32::ResolvegapfnScSendMessageData();
        const auto rSendAddr = U32::ResolvegapfnScSendMessageAddress();
        ExpectPtrNonNull(rSendData, "gapfnScSendMessage[data]");
        ExpectPtrNonNull(rSendAddr, "gapfnScSendMessage[addr]");
        if (rSendData.has_value() && rSendAddr.has_value())
        {
            EXPECT_EQ(*rSendData, *rSendAddr);
            std::uintptr_t fnWord = 0U;
            std::memcpy(&fnWord, *rSendData, sizeof(fnWord));
            EXPECT_NE(fnWord, 0U);
        }
    }
}

// ============================================================================
// 4. Scrolling, Class/Dialog/Menu/Touch/Accelerator/Hook & Text/Draw RAII
// ============================================================================
TEST(Func_Raii_User32_WindowsControls, ScrollAccelTouchDrawAndTextRaii)
{
    const HINSTANCE hInst = ::GetModuleHandleW(nullptr);
    const HWND kInvalidHwnd = InvalidRaiiHwnd();
    const HANDLE kInvalidH = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));

    Fix::ScopedMessageWindow msgWin(L"CbntRaiiMiscWnd");
    ASSERT_TRUE(msgWin.Valid());

    ScopedHwnd topWin(::CreateWindowExW(
        0U, L"STATIC", L"CbntRaiiScrollTop", WS_OVERLAPPEDWINDOW, 0, 0, 120, 80, nullptr, nullptr, hInst, nullptr));
    ASSERT_TRUE(topWin.Valid());

    Fix::ScopedMemoryDc dc(96, 64);
    ASSERT_TRUE(dc.Valid());

    // ScrollDC / ScrollWindow / ScrollWindowEx (live DC & hidden top-level HWND + null/optional pointers + negative)
    {
        Fix::ScopedGdiObject rgn(::CreateRectRgn(0, 0, 64, 48));
        ASSERT_TRUE(static_cast<bool>(rgn));
        const RECT rc{ 0, 0, 64, 48 };
        RECT updRc{};
        ExpectBoolTrue(U32::InvokeScrollDC(dc.Dc(), 4, 4, &rc, &rc, static_cast<HRGN>(rgn.Get()), &updRc), "ScrollDC[live_all]");
        ExpectBoolTrue(U32::InvokeScrollDC(dc.Dc(), 2, 0, nullptr, nullptr, nullptr, nullptr), "ScrollDC[live_null_opt]");
        ExpectBoolFalse(U32::InvokeScrollDC(nullptr, 4, 4, &rc, &rc, nullptr, &updRc), "ScrollDC[null_dc]");

        ExpectBoolTrue(U32::InvokeScrollWindow(topWin.Get(), 2, 2, &rc, &rc), "ScrollWindow[live_rects]");
        ExpectBoolTrue(U32::InvokeScrollWindow(topWin.Get(), 0, 0, nullptr, nullptr), "ScrollWindow[live_null_opt]");
        ExpectBoolFalse(U32::InvokeScrollWindow(nullptr, 2, 2, &rc, &rc), "ScrollWindow[null_hwnd]");

        const auto rSw1 = U32::InvokeScrollWindowEx(topWin.Get(), 2, 2, &rc, &rc, static_cast<HRGN>(rgn.Get()), &updRc, SW_INVALIDATE);
        ExpectValNe(rSw1, 0ULL, "ScrollWindowEx[live_invalidate]");
        const auto rSw2 = U32::InvokeScrollWindowEx(topWin.Get(), 0, 0, nullptr, nullptr, nullptr, nullptr, SW_SCROLLCHILDREN);
        ExpectValNe(rSw2, 0ULL, "ScrollWindowEx[live_scrollchildren]");
        ExpectValEq(U32::InvokeScrollWindowEx(nullptr, 2, 2, nullptr, nullptr, nullptr, nullptr, 0U), 0ULL, "ScrollWindowEx[null]");
    }

    // SetActiveWindow / SetCapture / SetFocus / SetForegroundWindow / SwitchToThisWindow / ShowOwnedPopups
    {
        ExpectPtrNull(U32::InvokeSetActiveWindow(kInvalidHwnd), "SetActiveWindow[invalid]");
        const auto rAct = U32::InvokeSetActiveWindow(topWin.Get());
        ASSERT_TRUE(rAct.has_value());
        EXPECT_TRUE(*rAct == nullptr || ::IsWindow(*rAct) != FALSE);
        ::SetActiveWindow(nullptr);

        ExpectPtrNull(U32::InvokeSetCapture(kInvalidHwnd), "SetCapture[invalid]");
        const auto rCap = U32::InvokeSetCapture(topWin.Get());
        ASSERT_TRUE(rCap.has_value());
        EXPECT_TRUE(*rCap == nullptr || ::IsWindow(*rCap) != FALSE);
        ::ReleaseCapture();

        ExpectPtrNull(U32::InvokeSetFocus(kInvalidHwnd), "SetFocus[invalid]");
        const auto rFoc = U32::InvokeSetFocus(topWin.Get());
        ASSERT_TRUE(rFoc.has_value());
        EXPECT_TRUE(*rFoc == nullptr || ::IsWindow(*rFoc) != FALSE);
        ::SetFocus(nullptr);

        ExpectBoolFalse(U32::InvokeSetForegroundWindow(nullptr), "SetForegroundWindow[null]");
        ExpectBoolFalse(U32::InvokeSetForegroundWindow(kInvalidHwnd), "SetForegroundWindow[invalid]");

        ExpectVoidOk(U32::InvokeSwitchToThisWindow(nullptr, 0), "SwitchToThisWindow[null_0]");
        ExpectVoidOk(U32::InvokeSwitchToThisWindow(kInvalidHwnd, 1), "SwitchToThisWindow[invalid_1]");

        ExpectBoolTrue(U32::InvokeShowOwnedPopups(topWin.Get(), 0), "ShowOwnedPopups[live_hide]");
        ExpectBoolTrue(U32::InvokeShowOwnedPopups(topWin.Get(), 1), "ShowOwnedPopups[live_show]");
        ExpectBoolFalse(U32::InvokeShowOwnedPopups(nullptr, 0), "ShowOwnedPopups[null]");
    }

    // SetClassLongPtrA / SetClassLongPtrW on isolated RAII local window class (cbClsExtra = 16)
    {
        const wchar_t* kExtraCls = L"CbntRaiiClsExtra4B";
        ScopedLocalClass clsGuard(kExtraCls, hInst, 16);
        ASSERT_TRUE(clsGuard.Valid());
        ScopedHwnd clsWin(::CreateWindowExW(
            0U, kExtraCls, L"", 0U, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr));
        ASSERT_TRUE(clsWin.Valid());

        if constexpr (sizeof(void*) == 8U)
        {
            ExpectValEq(U32::InvokeSetClassLongPtrW(clsWin.Get(), 0, 0x1234), 0ULL, "SetClassLongPtrW[set_first]");
            ExpectValEq(U32::InvokeSetClassLongPtrA(clsWin.Get(), 0, 0x5678), 0x1234ULL, "SetClassLongPtrA[replace]");
            ExpectValEq(U32::InvokeSetClassLongPtrW(clsWin.Get(), 0, 0), 0x5678ULL, "SetClassLongPtrW[restore]");
            ExpectValEq(U32::InvokeSetClassLongPtrA(kInvalidHwnd, 0, 0), 0ULL, "SetClassLongPtrA[invalid]");
            ExpectValEq(U32::InvokeSetClassLongPtrW(kInvalidHwnd, 0, 0), 0ULL, "SetClassLongPtrW[invalid]");
        }
        else
        {
            ExpectValEq(U32::InvokeSetClassLongW(clsWin.Get(), 0, 0x1234), 0ULL, "SetClassLongW[set_first_w32]");
            ExpectValEq(U32::InvokeSetClassLongA(clsWin.Get(), 0, 0x5678), 0x1234ULL, "SetClassLongA[replace_w32]");
            ExpectValEq(U32::InvokeSetClassLongW(clsWin.Get(), 0, 0), 0x5678ULL, "SetClassLongW[restore_w32]");
            ExpectValEq(U32::InvokeSetClassLongA(kInvalidHwnd, 0, 0), 0ULL, "SetClassLongA[invalid_w32]");
            ExpectValEq(U32::InvokeSetClassLongW(kInvalidHwnd, 0, 0), 0ULL, "SetClassLongW[invalid_w32]");
        }
    }

    // SetDialogDpiChangeBehavior / SetDialogControlDpiChangeBehavior on live RAII dialog + child
    {
        MinimalRaiiDlgTemplate tpl{};
        tpl.tmpl.style = WS_POPUP;
        tpl.tmpl.cx = 40;
        tpl.tmpl.cy = 30;
        ScopedHwnd dlg(::CreateDialogIndirectParamW(hInst, &tpl.tmpl, msgWin.Get(), &RaiiModelessDlgProc, 0));
        ASSERT_TRUE(dlg.Valid());
        ScopedHwnd child(::CreateWindowExW(
            0U, L"STATIC", L"c", WS_CHILD, 0, 0, 16, 16, dlg.Get(), nullptr, hInst, nullptr));
        ASSERT_TRUE(child.Valid());

        ExpectBoolTrue(
            U32::InvokeSetDialogDpiChangeBehavior(
                dlg.Get(), static_cast<std::uint32_t>(DDC_DISABLE_ALL), static_cast<std::uint32_t>(DDC_DISABLE_ALL)),
            "SetDialogDpiChangeBehavior[disable_all]");
        ExpectBoolTrue(
            U32::InvokeSetDialogDpiChangeBehavior(
                dlg.Get(), static_cast<std::uint32_t>(DDC_DISABLE_ALL), static_cast<std::uint32_t>(DDC_DEFAULT)),
            "SetDialogDpiChangeBehavior[restore]");
        ExpectBoolFalse(
            U32::InvokeSetDialogDpiChangeBehavior(nullptr, static_cast<std::uint32_t>(DDC_DISABLE_ALL), 0U),
            "SetDialogDpiChangeBehavior[null]");

        ExpectBoolTrue(
            U32::InvokeSetDialogControlDpiChangeBehavior(
                child.Get(),
                static_cast<std::uint32_t>(DCDC_DISABLE_FONT_UPDATE),
                static_cast<std::uint32_t>(DCDC_DISABLE_FONT_UPDATE)),
            "SetDialogControlDpiChangeBehavior[disable_font]");
        ExpectBoolTrue(
            U32::InvokeSetDialogControlDpiChangeBehavior(
                child.Get(),
                static_cast<std::uint32_t>(DCDC_DISABLE_FONT_UPDATE),
                static_cast<std::uint32_t>(DCDC_DEFAULT)),
            "SetDialogControlDpiChangeBehavior[restore]");
        ExpectBoolFalse(
            U32::InvokeSetDialogControlDpiChangeBehavior(
                nullptr, static_cast<std::uint32_t>(DCDC_DISABLE_FONT_UPDATE), 0U),
            "SetDialogControlDpiChangeBehavior[null]");
    }

    // SetMenuItemBitmaps / ChangeMenuA / ChangeMenuW / SetSystemMenu
    {
        Fix::ScopedMenu menu;
        ASSERT_TRUE(menu.Valid());
        ASSERT_NE(::AppendMenuW(menu.Get(), MF_STRING, 101U, L"Item1"), FALSE);
        ScopedGdiObj itemBmp(::CreateCompatibleBitmap(dc.Dc(), 16, 16));
        ASSERT_NE(itemBmp.Get(), nullptr);

        ExpectBoolTrue(
            U32::InvokeSetMenuItemBitmaps(menu.Get(), 101U, MF_BYCOMMAND, static_cast<HBITMAP>(itemBmp.Get()), static_cast<HBITMAP>(itemBmp.Get())),
            "SetMenuItemBitmaps[set]");
        ExpectBoolTrue(
            U32::InvokeSetMenuItemBitmaps(menu.Get(), 101U, MF_BYCOMMAND, nullptr, nullptr),
            "SetMenuItemBitmaps[clear]");
        ExpectBoolFalse(
            U32::InvokeSetMenuItemBitmaps(nullptr, 101U, MF_BYCOMMAND, nullptr, nullptr),
            "SetMenuItemBitmaps[null]");

        ExpectBoolTrue(U32::InvokeChangeMenuA(menu.Get(), 101U, "ItemA", 101U, MF_CHANGE | MF_BYCOMMAND), "ChangeMenuA[change]");
        ExpectBoolTrue(U32::InvokeChangeMenuA(menu.Get(), 0U, "AddedA", 102U, MF_APPEND | MF_STRING), "ChangeMenuA[append]");
        ExpectBoolFalse(U32::InvokeChangeMenuA(nullptr, 101U, "X", 101U, MF_CHANGE), "ChangeMenuA[null]");

        ExpectBoolTrue(U32::InvokeChangeMenuW(menu.Get(), 101U, L"ItemW", 101U, MF_CHANGE | MF_BYCOMMAND), "ChangeMenuW[change]");
        ExpectBoolTrue(U32::InvokeChangeMenuW(menu.Get(), 0U, L"AddedW", 103U, MF_APPEND | MF_STRING), "ChangeMenuW[append]");
        ExpectBoolFalse(U32::InvokeChangeMenuW(nullptr, 101U, L"X", 101U, MF_CHANGE), "ChangeMenuW[null]");

        ExpectBoolFalse(U32::InvokeSetSystemMenu(nullptr, nullptr), "SetSystemMenu[null]");
        ExpectBoolFalse(U32::InvokeSetSystemMenu(kInvalidHwnd, menu.Get()), "SetSystemMenu[invalid]");
    }

    // SetWindowDisplayAffinity / SetWindowFeedbackSetting / SetWindowRgnEx / SetInternalWindowPos
    {
        ExpectBoolFalse(U32::InvokeSetWindowDisplayAffinity(nullptr, WDA_NONE), "SetWindowDisplayAffinity[null]");
        ExpectBoolFalse(U32::InvokeSetWindowDisplayAffinity(kInvalidHwnd, WDA_MONITOR), "SetWindowDisplayAffinity[invalid]");

        BOOL fbVal = TRUE;
        constexpr std::uint32_t kTouchVis = static_cast<std::uint32_t>(FEEDBACK_TOUCH_CONTACTVISUALIZATION);
        ExpectBoolTrue(
            U32::InvokeSetWindowFeedbackSetting(
                topWin.Get(), kTouchVis, 0U, static_cast<std::uint32_t>(sizeof(fbVal)), &fbVal),
            "SetWindowFeedbackSetting[set_true]");
        ExpectBoolTrue(
            U32::InvokeSetWindowFeedbackSetting(topWin.Get(), kTouchVis, 0U, 0U, nullptr),
            "SetWindowFeedbackSetting[reset_null]");
        ExpectBoolFalse(
            U32::InvokeSetWindowFeedbackSetting(
                nullptr, kTouchVis, 0U, static_cast<std::uint32_t>(sizeof(fbVal)), &fbVal),
            "SetWindowFeedbackSetting[null]");

        ScopedGdiObj winRgn(::CreateRectRgn(0, 0, 32, 32));
        ASSERT_NE(winRgn.Get(), nullptr);
        ExpectBoolFalse(U32::InvokeSetWindowRgnEx(kInvalidHwnd, winRgn.Get(), 0U), "SetWindowRgnEx[invalid_rgn]");
        ExpectBoolFalse(U32::InvokeSetWindowRgnEx(nullptr, nullptr, 1U), "SetWindowRgnEx[null_flags1]");

        ExpectBoolFalse(U32::InvokeSetInternalWindowPos(nullptr, 0U, 0U, 0U), "SetInternalWindowPos[null]");
        ExpectBoolFalse(U32::InvokeSetInternalWindowPos(kInvalidHwnd, 1U, 0U, 0U), "SetInternalWindowPos[invalid]");
    }

    // TrackMouseEvent / TranslateAccelerator / A / W / TranslateMDISysAccel / UnhookWinEvent / UnloadKeyboardLayout
    {
        TRACKMOUSEEVENT tme{};
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_QUERY;
        tme.hwndTrack = topWin.Get();
        ExpectBoolTrue(U32::InvokeTrackMouseEvent(&tme), "TrackMouseEvent[query]");
        TRACKMOUSEEVENT badSizeTme{};
        badSizeTme.cbSize = 0U;
        badSizeTme.dwFlags = TME_LEAVE;
        badSizeTme.hwndTrack = topWin.Get();
        ExpectBoolFalse(U32::InvokeTrackMouseEvent(&badSizeTme), "TrackMouseEvent[zero_cbsize]");
        TRACKMOUSEEVENT badWinTme{};
        badWinTme.cbSize = sizeof(badWinTme);
        badWinTme.dwFlags = TME_CANCEL | TME_LEAVE;
        badWinTme.hwndTrack = kInvalidHwnd;
        ExpectBoolFalse(U32::InvokeTrackMouseEvent(&badWinTme), "TrackMouseEvent[invalid_hwnd_cancel]");
        ExpectBoolFalse(U32::InvokeTrackMouseEvent(nullptr), "TrackMouseEvent[null]");

        ACCEL accEntry{};
        accEntry.fVirt = FVIRTKEY;
        accEntry.key = 'Q';
        accEntry.cmd = 501U;
        ScopedAccel acc(::CreateAcceleratorTableW(&accEntry, 1));
        ASSERT_TRUE(acc.Valid());

        MSG matchMsg{};
        matchMsg.hwnd = msgWin.Get();
        matchMsg.message = WM_KEYDOWN;
        matchMsg.wParam = 'Q';
        MSG noopMsg{};
        noopMsg.hwnd = msgWin.Get();
        noopMsg.message = WM_NULL;

        ExpectBoolTrue(U32::InvokeTranslateAccelerator(msgWin.Get(), acc.Get(), &matchMsg), "TranslateAccelerator[match]");
        ExpectBoolFalse(U32::InvokeTranslateAccelerator(msgWin.Get(), acc.Get(), &noopMsg), "TranslateAccelerator[noop]");
        ExpectBoolTrue(U32::InvokeTranslateAcceleratorA(msgWin.Get(), acc.Get(), &matchMsg), "TranslateAcceleratorA[match]");
        ExpectBoolFalse(U32::InvokeTranslateAcceleratorA(msgWin.Get(), acc.Get(), &noopMsg), "TranslateAcceleratorA[noop]");
        ExpectBoolTrue(U32::InvokeTranslateAcceleratorW(msgWin.Get(), acc.Get(), &matchMsg), "TranslateAcceleratorW[match]");
        ExpectBoolFalse(U32::InvokeTranslateAcceleratorW(msgWin.Get(), acc.Get(), &noopMsg), "TranslateAcceleratorW[noop]");

        ExpectBoolFalse(U32::InvokeTranslateMDISysAccel(msgWin.Get(), &noopMsg), "TranslateMDISysAccel[noop]");
        ExpectBoolFalse(U32::InvokeTranslateMDISysAccel(nullptr, &noopMsg), "TranslateMDISysAccel[null]");

        const HWINEVENTHOOK hHook = ::SetWinEventHook(
            EVENT_OBJECT_NAMECHANGE,
            EVENT_OBJECT_NAMECHANGE,
            nullptr,
            &RaiiNoopWinEventProc,
            ::GetCurrentProcessId(),
            ::GetCurrentThreadId(),
            WINEVENT_OUTOFCONTEXT);
        if (hHook != nullptr)
        {
            ExpectBoolTrue(U32::InvokeUnhookWinEvent(hHook), "UnhookWinEvent[live]");
        }
        ExpectBoolFalse(U32::InvokeUnhookWinEvent(nullptr), "UnhookWinEvent[null]");
        ExpectBoolFalse(U32::InvokeUnhookWinEvent(std::bit_cast<HWINEVENTHOOK>(kInvalidH)), "UnhookWinEvent[invalid]");

        ExpectBoolFalse(U32::InvokeUnloadKeyboardLayout(nullptr), "UnloadKeyboardLayout[null]");
        ExpectBoolFalse(U32::InvokeUnloadKeyboardLayout(std::bit_cast<HKL>(kInvalidH)), "UnloadKeyboardLayout[invalid]");
    }

    // Touch / Gesture / Palette / Job Grant / WINNLS / Layered Boundaries
    {
        ExpectBoolTrue(U32::InvokeRegisterTouchWindow(topWin.Get(), 0U), "RegisterTouchWindow[default]");
        ExpectBoolTrue(U32::InvokeUnregisterTouchWindow(topWin.Get()), "UnregisterTouchWindow[after_default]");
        ExpectBoolTrue(U32::InvokeRegisterTouchWindow(topWin.Get(), TWF_FINETOUCH), "RegisterTouchWindow[finetouch]");
        ExpectBoolTrue(U32::InvokeUnregisterTouchWindow(topWin.Get()), "UnregisterTouchWindow[after_finetouch]");
        ExpectBoolFalse(U32::InvokeRegisterTouchWindow(nullptr, 0U), "RegisterTouchWindow[null]");
        ExpectBoolFalse(U32::InvokeUnregisterTouchWindow(nullptr), "UnregisterTouchWindow[null]");

        ExpectBoolTrue(
            U32::InvokeRegisterTouchHitTestingWindow(topWin.Get(), TOUCH_HIT_TESTING_CLIENT),
            "RegisterTouchHitTestingWindow[client]");
        ExpectBoolTrue(
            U32::InvokeRegisterTouchHitTestingWindow(topWin.Get(), TOUCH_HIT_TESTING_DEFAULT),
            "RegisterTouchHitTestingWindow[default]");
        ExpectBoolFalse(U32::InvokeRegisterTouchHitTestingWindow(nullptr, 0U), "RegisterTouchHitTestingWindow[null]");

        ExpectBoolFalse(U32::InvokeRegisterTouchpadCapableWindow(nullptr, 0), "RegisterTouchpadCapableWindow[null]");
        ExpectBoolFalse(U32::InvokeRegisterTouchpadCapableWindow(kInvalidHwnd, 1), "RegisterTouchpadCapableWindow[invalid]");

        GESTURECONFIG gc{};
        gc.dwID = 0U;
        gc.dwWant = 0U;
        gc.dwBlock = GC_ALLGESTURES;
        ExpectBoolTrue(
            U32::InvokeSetGestureConfig(topWin.Get(), 0U, 1U, &gc, static_cast<std::uint32_t>(sizeof(gc))),
            "SetGestureConfig[live]");
        ExpectBoolFalse(U32::InvokeSetGestureConfig(nullptr, 0U, 1U, &gc, static_cast<std::uint32_t>(sizeof(gc))), "SetGestureConfig[null]");

        ExpectValEq(U32::InvokeUserRealizePalette(dc.Dc()), 0ULL, "UserRealizePalette[memdc]");
        ExpectValEq(U32::InvokeUserRealizePalette(nullptr), 0ULL, "UserRealizePalette[null]");

        ExpectBoolFalse(U32::InvokeUserHandleGrantAccess(nullptr, nullptr, 1), "UserHandleGrantAccess[null]");
        ExpectBoolFalse(U32::InvokeUserHandleGrantAccess(kInvalidH, kInvalidH, 0), "UserHandleGrantAccess[invalid]");

        ExpectBoolFalse(U32::InvokeWINNLSEnableIME(nullptr, 0), "WINNLSEnableIME[null]");
        ExpectBoolFalse(U32::InvokeWINNLSEnableIME(kInvalidHwnd, 1), "WINNLSEnableIME[invalid]");
        ExpectBoolFalse(U32::InvokeWINNLSGetEnableStatus(nullptr), "WINNLSGetEnableStatus[null]");
        ExpectBoolFalse(U32::InvokeWINNLSGetEnableStatus(kInvalidHwnd), "WINNLSGetEnableStatus[invalid]");
        ExpectValEq(U32::InvokeWINNLSGetIMEHotkey(topWin.Get()), 0ULL, "WINNLSGetIMEHotkey[live]");
        ExpectValEq(U32::InvokeWINNLSGetIMEHotkey(nullptr), 0ULL, "WINNLSGetIMEHotkey[null]");

        ExpectBoolFalse(
            U32::InvokeUpdateLayeredWindow(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, ULW_ALPHA),
            "UpdateLayeredWindow[null_alpha]");
        ExpectBoolFalse(
            U32::InvokeUpdateLayeredWindow(kInvalidHwnd, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, ULW_COLORKEY),
            "UpdateLayeredWindow[invalid_colorkey]");
        UPDATELAYEREDWINDOWINFO ulwi{};
        ulwi.cbSize = sizeof(ulwi);
        ExpectBoolFalse(U32::InvokeUpdateLayeredWindowIndirect(nullptr, &ulwi), "UpdateLayeredWindowIndirect[null]");
        ExpectBoolFalse(U32::InvokeUpdateLayeredWindowIndirect(kInvalidHwnd, nullptr), "UpdateLayeredWindowIndirect[invalid]");
    }

    // Offscreen Text/Draw/Format/Icon/Popup/Monitor positive RAII expansions (drop_to_1 + buffer + flags!)
    {
        RECT dtRc1{ 0, 0, 80, 32 };
        const auto rDtA1 = U32::InvokeDrawTextA(dc.Dc(), "CBNT", 4, &dtRc1, DT_CALCRECT | DT_SINGLELINE);
        ASSERT_TRUE(rDtA1.has_value());
        EXPECT_GT(*rDtA1, 0);
        RECT dtRc2{ 0, 0, 80, 32 };
        const auto rDtA2 = U32::InvokeDrawTextA(dc.Dc(), "CBNT", 4, &dtRc2, DT_LEFT | DT_NOPREFIX);
        ASSERT_TRUE(rDtA2.has_value());
        EXPECT_GT(*rDtA2, 0);

        RECT dtW1{ 0, 0, 80, 32 };
        const auto rDtW1 = U32::InvokeDrawTextW(dc.Dc(), L"CBNT", 4, &dtW1, DT_CALCRECT | DT_SINGLELINE);
        ASSERT_TRUE(rDtW1.has_value());
        EXPECT_GT(*rDtW1, 0);
        RECT dtW2{ 0, 0, 80, 32 };
        const auto rDtW2 = U32::InvokeDrawTextW(dc.Dc(), L"CBNT", 4, &dtW2, DT_RIGHT | DT_NOPREFIX);
        ASSERT_TRUE(rDtW2.has_value());
        EXPECT_GT(*rDtW2, 0);

        char exBufA[] = "CBNT";
        DRAWTEXTPARAMS dtp{};
        dtp.cbSize = sizeof(dtp);
        RECT exRcA{ 0, 0, 80, 32 };
        const auto rDteA1 = U32::InvokeDrawTextExA(dc.Dc(), exBufA, 4, &exRcA, DT_CALCRECT | DT_SINGLELINE, &dtp);
        ASSERT_TRUE(rDteA1.has_value());
        EXPECT_GT(*rDteA1, 0);
        const auto rDteA2 = U32::InvokeDrawTextExA(dc.Dc(), exBufA, 4, &exRcA, DT_CENTER | DT_NOPREFIX, nullptr);
        ASSERT_TRUE(rDteA2.has_value());
        EXPECT_GT(*rDteA2, 0);

        wchar_t exBufW[] = L"CBNT";
        RECT exRcW{ 0, 0, 80, 32 };
        const auto rDteW1 = U32::InvokeDrawTextExW(dc.Dc(), exBufW, 4, &exRcW, DT_CALCRECT | DT_SINGLELINE, &dtp);
        ASSERT_TRUE(rDteW1.has_value());
        EXPECT_GT(*rDteW1, 0);
        const auto rDteW2 = U32::InvokeDrawTextExW(dc.Dc(), exBufW, 4, &exRcW, DT_LEFT | DT_NOPREFIX, nullptr);
        ASSERT_TRUE(rDteW2.has_value());
        EXPECT_GT(*rDteW2, 0);

        // GetKeyNameTextW (two-phase/sized + zero cap)
        std::array<wchar_t, 64> keyNameW{};
        ExpectValEq(U32::InvokeGetKeyNameTextW(0x001E0001, keyNameW.data(), 0), 0ULL, "GetKeyNameTextW[cap0]");
        const auto rKnW = U32::InvokeGetKeyNameTextW(0x001E0001, keyNameW.data(), static_cast<std::int32_t>(keyNameW.size()));
        ASSERT_TRUE(rKnW.has_value());
        EXPECT_GT(*rKnW, 0);

        // GetClipboardFormatNameA (registered custom format -> cap0 + full fill)
        const std::uint32_t customFmt = ::RegisterClipboardFormatW(L"CbntRaiiFmtProbe4B");
        ASSERT_NE(customFmt, 0U);
        std::array<char, 64> fmtNameA{};
        ExpectValEq(U32::InvokeGetClipboardFormatNameA(customFmt, fmtNameA.data(), 0), 0ULL, "GetClipboardFormatNameA[cap0]");
        const auto rCfA = U32::InvokeGetClipboardFormatNameA(customFmt, fmtNameA.data(), static_cast<std::int32_t>(fmtNameA.size()));
        ASSERT_TRUE(rCfA.has_value());
        EXPECT_GT(*rCfA, 0);

        // GetTabbedTextExtentW / TabbedTextOutA / TabbedTextOutW
        const std::array<std::int32_t, 2> tabStops{ 16, 32 };
        const auto rTteW = U32::InvokeGetTabbedTextExtentW(dc.Dc(), L"A\tB", 3, 2, tabStops.data());
        ASSERT_TRUE(rTteW.has_value());
        EXPECT_GT(*rTteW, 0U);
        const auto rTtoA = U32::InvokeTabbedTextOutA(dc.Dc(), 2, 2, "A\tB", 3, 2, tabStops.data(), 0);
        ASSERT_TRUE(rTtoA.has_value());
        EXPECT_GT(*rTtoA, 0);
        const auto rTtoW = U32::InvokeTabbedTextOutW(dc.Dc(), 2, 16, L"A\tB", 3, 0, nullptr, 0);
        ASSERT_TRUE(rTtoW.has_value());
        EXPECT_GT(*rTtoW, 0);

        // MBToWCSEx / WCSToMBEx (caller buffer, bAllocateMem = 0 -> zero heap leak)
        std::array<wchar_t, 16> wOut{};
        wchar_t* wOutPtr = wOut.data();
        const auto rMbEx = U32::InvokeMBToWCSEx(CP_ACP, "CBNT", 4, &wOutPtr, 16, 0);
        ASSERT_TRUE(rMbEx.has_value());
        EXPECT_EQ(*rMbEx, 4U);
        std::array<char, 16> aOut{};
        char* aOutPtr = aOut.data();
        const auto rWcEx = U32::InvokeWCSToMBEx(CP_ACP, L"CBNT", 4U, &aOutPtr, 16U, 0);
        ASSERT_TRUE(rWcEx.has_value());
        EXPECT_EQ(*rWcEx, 4U);

        // CalculatePopupWindowPosition (distinct TPM flags + optional excludeRect nullptr vs non-null)
        const POINT anchor{ 40, 40 };
        const SIZE popSz{ 20, 20 };
        RECT exclRc{ 35, 35, 45, 45 };
        RECT popOut{};
        ExpectBoolTrue(
            U32::InvokeCalculatePopupWindowPosition(&anchor, &popSz, TPM_LEFTALIGN | TPM_TOPALIGN, &exclRc, &popOut),
            "CalculatePopupWindowPosition[left_excl]");
        ExpectBoolTrue(
            U32::InvokeCalculatePopupWindowPosition(&anchor, &popSz, TPM_RIGHTALIGN | TPM_BOTTOMALIGN, nullptr, &popOut),
            "CalculatePopupWindowPosition[right_null_excl]");

        // CopyImage (live HBITMAP -> RAII delete copy!)
        ScopedGdiObj srcBmp(::CreateCompatibleBitmap(dc.Dc(), 16, 16));
        ASSERT_NE(srcBmp.Get(), nullptr);
        const auto rCopy1 = U32::InvokeCopyImage(srcBmp.Get(), IMAGE_BITMAP, 16, 16, 0U);
        ExpectPtrNonNull(rCopy1, "CopyImage[live_bmp_default]");
        ScopedGdiObj copiedBmp1(static_cast<HGDIOBJ>(rCopy1.value_or(nullptr)));
        const auto rCopy2 = U32::InvokeCopyImage(srcBmp.Get(), IMAGE_BITMAP, 8, 8, LR_CREATEDIBSECTION);
        ExpectPtrNonNull(rCopy2, "CopyImage[live_bmp_dib]");
        ScopedGdiObj copiedBmp2(static_cast<HGDIOBJ>(rCopy2.value_or(nullptr)));

        // GetQueueStatus (distinct QS_* masks + zero mask exact 0 invariant)
        const auto rQs1 = U32::InvokeGetQueueStatus(QS_KEY);
        ASSERT_TRUE(rQs1.has_value());
        EXPECT_EQ(LOWORD(*rQs1) & ~static_cast<std::uint32_t>(QS_KEY), 0U);
        EXPECT_EQ(HIWORD(*rQs1) & ~static_cast<std::uint32_t>(QS_KEY), 0U);
        const auto rQs2 = U32::InvokeGetQueueStatus(QS_ALLEVENTS);
        ASSERT_TRUE(rQs2.has_value());
        EXPECT_EQ(LOWORD(*rQs2) & ~static_cast<std::uint32_t>(QS_ALLEVENTS), 0U);
        ExpectValEq(U32::InvokeGetQueueStatus(0U), 0ULL, "GetQueueStatus[zero_mask]");

        // MB_GetString (valid IDs 0=OK, 1=Cancel -> non-null pointer; invalid 0xFFFFFFFF -> 0)
        ExpectValNe(U32::InvokeMB_GetString(0U), 0ULL, "MB_GetString[ok]");
        ExpectValNe(U32::InvokeMB_GetString(1U), 0ULL, "MB_GetString[cancel]");
        ExpectValEq(U32::InvokeMB_GetString(0xFFFFFFFFU), 0ULL, "MB_GetString[invalid]");

        // MonitorFromRect (distinct MONITOR_DEFAULT* flags)
        const RECT monRc{ 0, 0, 16, 16 };
        ExpectPtrNonNull(U32::InvokeMonitorFromRect(&monRc, MONITOR_DEFAULTTOPRIMARY), "MonitorFromRect[primary]");
        ExpectPtrNonNull(U32::InvokeMonitorFromRect(&monRc, MONITOR_DEFAULTTONEAREST), "MonitorFromRect[nearest]");

        // DrawCaption (message-only / invalid HWND return FALSE deterministically across Session 0 and interactive)
        const RECT capRc{ 0, 0, 80, 20 };
        ExpectBoolFalse(U32::InvokeDrawCaption(msgWin.Get(), dc.Dc(), &capRc, DC_ACTIVE | DC_TEXT), "DrawCaption[msgwin_active]");
        ExpectBoolFalse(U32::InvokeDrawCaption(kInvalidHwnd, dc.Dc(), &capRc, DC_TEXT | DC_SMALLCAP), "DrawCaption[invalid_smallcap]");

        // GrayStringA / GrayStringW (stock gray brush + built-in TextOut callback)
        const auto grayBrush = static_cast<HBRUSH>(::GetStockObject(GRAY_BRUSH));
        const char* grayA = "CBNT";
        const wchar_t* grayW = L"CBNT";
        ExpectBoolTrue(
            U32::InvokeGrayStringA(dc.Dc(), grayBrush, nullptr, std::bit_cast<std::intptr_t>(grayA), 4, 2, 2, 0, 0),
            "GrayStringA[live]");
        ExpectBoolTrue(
            U32::InvokeGrayStringW(dc.Dc(), grayBrush, nullptr, std::bit_cast<std::intptr_t>(grayW), 4, 2, 16, 0, 0),
            "GrayStringW[live]");

        // PrivateExtractIconExA / PrivateExtractIconsA (count query + RAII single icon extraction)
        std::array<char, MAX_PATH> sysDir{};
        const UINT sysLen = ::GetSystemDirectoryA(sysDir.data(), static_cast<UINT>(sysDir.size()));
        ASSERT_GT(sysLen, 0U);
        const std::string user32Path = std::string(sysDir.data()) + "\\user32.dll";
        const auto rPieCnt = U32::InvokePrivateExtractIconExA(user32Path.c_str(), -1, nullptr, nullptr, 0U);
        ASSERT_TRUE(rPieCnt.has_value());
        EXPECT_GT(*rPieCnt, 0U);
        HICON extLarge = nullptr;
        const auto rPieOne = U32::InvokePrivateExtractIconExA(user32Path.c_str(), 0, &extLarge, nullptr, 1U);
        ScopedIconObj extLargeGuard(extLarge);
        ASSERT_TRUE(rPieOne.has_value());
        EXPECT_EQ(*rPieOne, 1U);

        const auto rPiCnt = U32::InvokePrivateExtractIconsA(user32Path.c_str(), 0, 16, 16, nullptr, nullptr, 0U, LR_DEFAULTCOLOR);
        ASSERT_TRUE(rPiCnt.has_value());
        EXPECT_GT(*rPiCnt, 0U);
        HICON extSmall = nullptr;
        std::uint32_t extId = 0U;
        const auto rPiOne = U32::InvokePrivateExtractIconsA(user32Path.c_str(), 0, 16, 16, &extSmall, &extId, 1U, LR_DEFAULTCOLOR);
        ScopedIconObj extSmallGuard(extSmall);
        ASSERT_TRUE(rPiOne.has_value());
        EXPECT_EQ(*rPiOne, 1U);
    }
}
