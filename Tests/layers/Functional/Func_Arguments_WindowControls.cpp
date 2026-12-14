/// @file Func_Arguments_WindowControls.cpp
/// @brief Hidden, test-owned windows for control IDs, text, buttons and traversal.

#include <gtest/gtest.h>
#include <TestHelpers.h>
#include "Layers/User32Exports.h"

#include <array>
#include <bit>
#include <cstdint>
#include <string_view>

namespace
{
namespace UI = CbNt::Layers::User32;

constexpr int kText = 210;
constexpr int kOther = 211;
constexpr int kMissing = 700;
constexpr DWORD kChild = WS_VISIBLE | WS_CHILD | WS_TABSTOP;

HMENU ControlId(int id) noexcept
{
    return std::bit_cast<HMENU>(static_cast<std::uintptr_t>(id));
}

// Window coordinates and menu order below are specified in LTR client space.
// A process default may be inherited from the system or an earlier caller.
struct OwnedLayout final
{
    DWORD original{};
    bool valid{ ::GetProcessDefaultLayout(&original) != FALSE };
    OwnedLayout()
    {
        EXPECT_TRUE(valid);
        if (valid && original != 0U) EXPECT_NE(::SetProcessDefaultLayout(0U), FALSE);
    }
    ~OwnedLayout()
    {
        if (valid)
        {
            EXPECT_NE(::SetProcessDefaultLayout(original), FALSE);
            DWORD restored{};
            EXPECT_NE(::GetProcessDefaultLayout(&restored), FALSE);
            EXPECT_EQ(restored, original);
        }
    }
    OwnedLayout(const OwnedLayout&) = delete;
    OwnedLayout& operator=(const OwnedLayout&) = delete;
};

// A hidden top-level window owns all the child controls. Destroying it releases
// the controls even when an assertion prevents the rest of a case from running.
struct Controls final
{
    OwnedLayout layout;
    HWND parent{ ::CreateWindowExW(0, L"STATIC", L"LocalControlTest", WS_OVERLAPPEDWINDOW,
                                   0, 0, 480, 320, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr) };
    Controls() = default;
    Controls(const Controls&) = delete;
    Controls& operator=(const Controls&) = delete;
    ~Controls()
    {
        if (parent != nullptr) EXPECT_NE(::DestroyWindow(parent), FALSE);
    }

    HWND Add(int id, const wchar_t* type, const wchar_t* text, DWORD style = kChild) const
    {
        if (parent == nullptr) return nullptr;
        return ::CreateWindowExW(0, type, text, style, 8, 8, 160, 84, parent, ControlId(id),
                                 ::GetModuleHandleW(nullptr), nullptr);
    }

    HWND Expired() const
    {
        const auto temporary = Add(615, L"STATIC", L"expired");
        if (!temporary || !::DestroyWindow(temporary)) return nullptr;
        return temporary;
    }
};
} // namespace

TEST(Func_Arguments_WindowControls, CreateInspectDestroy)
{
    Controls controls;
    const auto parent = controls.parent;
    ASSERT_NE(parent, nullptr);
    const auto instance = ::GetModuleHandleW(nullptr);
    const auto ansi = UI::InvokeCreateWindowExA(0, "STATIC", "First", kChild, 4, 4, 60, 28,
                                                parent, ControlId(kText), instance, nullptr).value();
    const auto wide = UI::InvokeCreateWindowExW(0, L"STATIC", L"Second", kChild, 4, 36, 60, 28,
                                                parent, ControlId(kOther), instance, nullptr).value();
    ASSERT_NE(ansi, nullptr);
    ASSERT_NE(wide, nullptr);
    ASSERT_NE(ansi, wide);
    int creationValue = 42;
    const auto borderA = UI::InvokeCreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", kChild, 4, 68, 60, 28,
                                                  parent, ControlId(212), instance, &creationValue).value();
    const auto borderW = UI::InvokeCreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", kChild, 4, 96, 60, 28,
                                                  parent, ControlId(213), instance, &creationValue).value();
    ASSERT_NE(borderA, nullptr);
    ASSERT_NE(borderW, nullptr);
    EXPECT_NE(::GetWindowLongW(borderA, GWL_EXSTYLE) & WS_EX_CLIENTEDGE, 0L);
    EXPECT_NE(::GetWindowLongW(borderW, GWL_EXSTYLE) & WS_EX_CLIENTEDGE, 0L);
    ::SetLastError(0U);
    const auto unknownA = UI::InvokeCreateWindowExA(0, "LocalMissingClass_8FE1026D", "", kChild,
                                                    0, 0, 1, 1, parent, ControlId(214), instance, nullptr).value();
    const auto codeA = ::GetLastError();
    ::SetLastError(0U);
    const auto unknownW = UI::InvokeCreateWindowExW(0, L"LocalMissingClass_8FE1026D", L"", kChild,
                                                    0, 0, 1, 1, parent, ControlId(215), instance, nullptr).value();
    const auto codeW = ::GetLastError();
    EXPECT_EQ(unknownA, nullptr);
    EXPECT_EQ(unknownW, nullptr);
    EXPECT_EQ(codeA, ERROR_CANNOT_FIND_WND_CLASS);
    EXPECT_EQ(codeW, ERROR_CANNOT_FIND_WND_CLASS);

    EXPECT_EQ(UI::InvokeGetDlgCtrlID(ansi).value(), kText);
    EXPECT_EQ(UI::InvokeGetDlgCtrlID(wide).value(), kOther);
    EXPECT_EQ(UI::InvokeGetDlgItem(parent, kText).value(), ansi);
    EXPECT_EQ(UI::InvokeGetDlgItem(parent, kOther).value(), wide);
    ::SetLastError(0U);
    const auto missing = UI::InvokeGetDlgItem(parent, kMissing).value();
    const auto missingCode = ::GetLastError();
    EXPECT_EQ(missing, nullptr);
    EXPECT_EQ(missingCode, ERROR_CONTROL_ID_NOT_FOUND);
    EXPECT_EQ(UI::InvokeGetParent(ansi).value(), parent);
    EXPECT_EQ(UI::InvokeGetParent(parent).value(), nullptr);
    EXPECT_NE(UI::InvokeIsChild(parent, wide).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsChild(wide, parent).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsChild(parent, parent).value(), FALSE);
    EXPECT_NE(UI::InvokeIsWindow(ansi).value(), FALSE);
    EXPECT_NE(UI::InvokeIsWindow(wide).value(), FALSE);
    EXPECT_NE(UI::InvokeDestroyWindow(ansi).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindow(ansi).value(), FALSE);
    ::SetLastError(0U);
    const auto goneId = UI::InvokeGetDlgCtrlID(ansi).value();
    const auto goneIdError = ::GetLastError();
    EXPECT_EQ(goneId, 0);
    EXPECT_EQ(goneIdError, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeGetParent(ansi).value(), nullptr);
    EXPECT_EQ(UI::InvokeIsChild(parent, ansi).value(), FALSE);
    ::SetLastError(0U);
    const auto again = UI::InvokeDestroyWindow(ansi).value();
    const auto againCode = ::GetLastError();
    EXPECT_EQ(again, FALSE);
    EXPECT_EQ(againCode, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_NE(UI::InvokeDestroyWindow(wide).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindow(wide).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, TextLengthEncodingAndTruncation)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto edit = controls.Add(kText, L"EDIT", L"");
    ASSERT_NE(edit, nullptr);
    const auto expired = controls.Expired();
    ASSERT_NE(expired, nullptr);
    std::array<char, 12> a{};
    std::array<wchar_t, 12> w{};
    EXPECT_NE(UI::InvokeSetDlgItemTextA(parent, kText, "alpha").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthA(edit).value(), 5);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthW(edit).value(), 5);
    EXPECT_EQ(UI::InvokeGetDlgItemTextA(parent, kText, a.data(), 6).value(), 5U);
    EXPECT_EQ(UI::InvokeGetDlgItemTextW(parent, kText, w.data(), 6).value(), 5U);
    EXPECT_STREQ(a.data(), "alpha");
    EXPECT_STREQ(w.data(), L"alpha");

    a.fill('!');
    w.fill(L'!');
    EXPECT_EQ(UI::InvokeGetDlgItemTextA(parent, kText, a.data(), 3).value(), 2U);
    EXPECT_EQ(UI::InvokeGetDlgItemTextW(parent, kText, w.data(), 3).value(), 2U);
    EXPECT_EQ(a[2], '\0');
    EXPECT_EQ(w[2], L'\0');
    EXPECT_EQ(a[3], '!');
    EXPECT_EQ(w[3], L'!');
    EXPECT_EQ(std::string_view(a.data(), 2U), "al");
    EXPECT_EQ(std::wstring_view(w.data(), 2U), L"al");
    EXPECT_NE(UI::InvokeSetDlgItemTextW(parent, kText, L"bravo").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextA(edit, a.data(), 6).value(), 5);
    EXPECT_EQ(UI::InvokeGetWindowTextW(edit, w.data(), 6).value(), 5);
    EXPECT_STREQ(a.data(), "bravo");
    EXPECT_STREQ(w.data(), L"bravo");
    EXPECT_EQ(UI::InvokeGetWindowTextA(edit, a.data(), 1).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowTextW(edit, w.data(), 1).value(), 0);
    EXPECT_EQ(a[0], '\0');
    EXPECT_EQ(w[0], L'\0');
    EXPECT_EQ(a[1], 'r');
    EXPECT_EQ(w[1], L'r');

    EXPECT_NE(UI::InvokeSetWindowTextA(edit, "left").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthA(edit).value(), 4);
    EXPECT_EQ(UI::InvokeGetWindowTextA(edit, a.data(), 5).value(), 4);
    EXPECT_STREQ(a.data(), "left");
    EXPECT_EQ(UI::InvokeGetDlgItemTextW(parent, kText, w.data(), 12).value(), 4U);
    EXPECT_STREQ(w.data(), L"left");
    EXPECT_NE(UI::InvokeSetWindowTextW(edit, L"right").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetDlgItemTextA(parent, kText, a.data(), 12).value(), 5U);
    EXPECT_STREQ(a.data(), "right");
    EXPECT_NE(UI::InvokeSetWindowTextW(edit, L"\x03BB\x03A9").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthW(edit).value(), 2);
    EXPECT_EQ(UI::InvokeGetWindowTextW(edit, w.data(), 12).value(), 2);
    EXPECT_STREQ(w.data(), L"\x03BB\x03A9");
    EXPECT_NE(UI::InvokeSetWindowTextA(edit, "").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthA(edit).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthW(edit).value(), 0);

    ASSERT_NE(UI::InvokeSetWindowTextA(edit, "reset").value(), FALSE);
    ASSERT_NE(UI::InvokeSetWindowTextW(edit, nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthW(edit).value(), 0);
    ASSERT_NE(UI::InvokeSetWindowTextW(edit, L"reset").value(), FALSE);
    ASSERT_NE(UI::InvokeSetWindowTextA(edit, nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthA(edit).value(), 0);
    EXPECT_EQ(UI::InvokeSetDlgItemTextW(parent, kMissing, L"missing").value(), FALSE);
    EXPECT_EQ(UI::InvokeSetDlgItemTextA(parent, kMissing, "missing").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetDlgItemTextW(parent, kMissing, w.data(), 12).value(), 0U);
    EXPECT_EQ(UI::InvokeGetDlgItemTextA(parent, kMissing, a.data(), 12).value(), 0U);
    // Both implementations translate a nonnegative message result to TRUE.
    // A validation failure can therefore leave a zero result and still return TRUE.
    ASSERT_EQ(::IsWindow(expired), FALSE);
    ::SetLastError(0U);
    const auto staleW = UI::InvokeSetWindowTextW(expired, L"gone").value();
    const auto errorW = ::GetLastError();
    ::SetLastError(0U);
    const auto staleA = UI::InvokeSetWindowTextA(expired, "gone").value();
    const auto errorA = ::GetLastError();
    EXPECT_EQ(staleW, TRUE);
    EXPECT_EQ(staleA, TRUE);
    EXPECT_EQ(errorW, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(errorA, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeGetWindowTextW(expired, w.data(), 12).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowTextA(expired, a.data(), 12).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthA(expired).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowTextLengthW(expired).value(), 0);
}

TEST(Func_Arguments_WindowControls, NumericParsingAndTranslationFlag)
{
    Controls controls;
    const auto parent = controls.parent;
    ASSERT_NE(controls.Add(kText, L"EDIT", L""), nullptr);
    std::int32_t translated = FALSE;
    const auto negative = static_cast<std::uint32_t>(-17);
    EXPECT_NE(UI::InvokeSetDlgItemInt(parent, kText, negative, TRUE).value(), FALSE);
    std::array<wchar_t, 32> text{};
    EXPECT_EQ(UI::InvokeGetDlgItemTextW(parent, kText, text.data(), 32).value(), 3U);
    EXPECT_STREQ(text.data(), L"-17");
    EXPECT_EQ(UI::InvokeGetDlgItemInt(parent, kText, &translated, TRUE).value(), negative);
    EXPECT_NE(translated, FALSE);
    EXPECT_NE(UI::InvokeSetDlgItemInt(parent, kText, 123456U, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetDlgItemInt(parent, kText, nullptr, FALSE).value(), 123456U);
    EXPECT_NE(UI::InvokeSetDlgItemTextA(parent, kText, "0").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetDlgItemInt(parent, kText, &translated, FALSE).value(), 0U);
    EXPECT_NE(translated, FALSE);
    EXPECT_NE(UI::InvokeSetDlgItemTextW(parent, kText, L"not numeric").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetDlgItemInt(parent, kText, &translated, TRUE).value(), 0U);
    EXPECT_EQ(translated, FALSE);
    EXPECT_EQ(UI::InvokeSetDlgItemInt(parent, kMissing, 7U, FALSE).value(), FALSE);
    translated = TRUE;
    EXPECT_EQ(UI::InvokeGetDlgItemInt(parent, kMissing, &translated, FALSE).value(), 0U);
    EXPECT_EQ(translated, FALSE);
}

TEST(Func_Arguments_WindowControls, ButtonStatesAndSiblingOrder)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto first = controls.Add(kText, L"BUTTON", L"one", kChild | WS_GROUP | BS_RADIOBUTTON);
    const auto next = controls.Add(kOther, L"BUTTON", L"two", kChild | BS_RADIOBUTTON);
    const auto box = controls.Add(212, L"BUTTON", L"box", kChild | WS_GROUP | BS_3STATE);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(next, nullptr);
    ASSERT_NE(box, nullptr);
    EXPECT_EQ(UI::InvokeGetTopWindow(parent).value(), first);
    EXPECT_EQ(UI::InvokeGetTopWindow(box).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetWindow(parent, GW_CHILD).value(), first);
    EXPECT_EQ(UI::InvokeGetWindow(first, GW_HWNDNEXT).value(), next);
    EXPECT_EQ(UI::InvokeGetWindow(next, GW_HWNDPREV).value(), first);
    EXPECT_EQ(UI::InvokeGetWindow(box, GW_HWNDNEXT).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetWindow(first, 0xFAU).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetAncestor(first, GA_PARENT).value(), parent);
    EXPECT_EQ(UI::InvokeGetAncestor(next, GA_ROOT).value(), parent);
    EXPECT_EQ(UI::InvokeGetAncestor(box, GA_ROOTOWNER).value(), parent);
    EXPECT_EQ(UI::InvokeGetAncestor(first, 0xF2U).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetNextDlgGroupItem(parent, first, FALSE).value(), next);
    EXPECT_EQ(UI::InvokeGetNextDlgGroupItem(parent, next, TRUE).value(), first);
    EXPECT_EQ(UI::InvokeGetNextDlgTabItem(parent, first, FALSE).value(), next);
    EXPECT_EQ(UI::InvokeGetNextDlgTabItem(parent, box, TRUE).value(), next);
    EXPECT_EQ(UI::InvokeGetNextDlgTabItem(parent, nullptr, FALSE).value(), first);
    for (const auto state : { BST_UNCHECKED, BST_CHECKED, BST_INDETERMINATE })
    {
        ASSERT_NE(UI::InvokeCheckDlgButton(parent, 212, state).value(), FALSE);
        EXPECT_EQ(UI::InvokeIsDlgButtonChecked(parent, 212).value(), static_cast<std::uint32_t>(state));
    }
    EXPECT_EQ(UI::InvokeCheckDlgButton(parent, kMissing, BST_CHECKED).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsDlgButtonChecked(parent, kMissing).value(), BST_UNCHECKED);
    EXPECT_NE(UI::InvokeCheckRadioButton(parent, kText, kOther, kText).value(), FALSE);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageA(parent, kText, BM_GETCHECK, 0, 0).value(), BST_CHECKED);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageW(parent, kOther, BM_GETCHECK, 0, 0).value(), BST_UNCHECKED);
    EXPECT_NE(UI::InvokeCheckRadioButton(parent, kText, kOther, kOther).value(), FALSE);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageW(parent, kText, BM_GETCHECK, 0, 0).value(), BST_UNCHECKED);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageA(parent, kOther, BM_GETCHECK, 0, 0).value(), BST_CHECKED);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageA(parent, kOther, WM_GETTEXTLENGTH, 0, 0).value(), 3);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageW(parent, kOther, WM_GETTEXTLENGTH, 0, 0).value(), 3);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageA(parent, kMissing, BM_GETCHECK, 0, 0).value(), 0);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageW(parent, kMissing, BM_GETCHECK, 0, 0).value(), 0);
    EXPECT_NE(UI::InvokeIsWindowEnabled(first).value(), FALSE);
    EXPECT_EQ(UI::InvokeEnableWindow(first, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindowEnabled(first).value(), FALSE);
    EXPECT_NE(UI::InvokeEnableWindow(first, TRUE).value(), FALSE);
    EXPECT_NE(UI::InvokeIsWindowEnabled(first).value(), FALSE);
}

namespace
{
constexpr char kNarrow[] = "Local_7B64216C_A";
constexpr wchar_t kWide[] = L"Local_7B64216C_W";
constexpr char kNarrowEx[] = "Local_7B64216C_EX_A";
constexpr wchar_t kWideEx[] = L"Local_7B64216C_EX_W";

LRESULT CALLBACK RejectWide(HWND window, UINT message, WPARAM first, LPARAM second)
{
    if (message == WM_SETTEXT) return -1;
    return ::DefWindowProcW(window, message, first, second);
}

LRESULT CALLBACK RejectNarrow(HWND window, UINT message, WPARAM first, LPARAM second)
{
    if (message == WM_SETTEXT) return -1;
    return ::DefWindowProcA(window, message, first, second);
}

struct ClassScope final
{
    HINSTANCE instance = ::GetModuleHandleW(nullptr);
    ATOM ansi{};
    ATOM wide{};
    ATOM ansiEx{};
    ATOM wideEx{};

    ClassScope() = default;
    ClassScope(const ClassScope&) = delete;
    ClassScope& operator=(const ClassScope&) = delete;
    ~ClassScope()
    {
        if (ansi != 0U) EXPECT_NE(::UnregisterClassA(kNarrow, instance), FALSE);
        if (wide != 0U) EXPECT_NE(::UnregisterClassW(kWide, instance), FALSE);
        if (ansiEx != 0U) EXPECT_NE(::UnregisterClassA(kNarrowEx, instance), FALSE);
        if (wideEx != 0U) EXPECT_NE(::UnregisterClassW(kWideEx, instance), FALSE);
    }
};
} // namespace

TEST(Func_Arguments_WindowControls, RegisteredClassesAndRejectedMessages)
{
    ClassScope classes;
    WNDCLASSA a{};
    a.hInstance = classes.instance;
    a.lpszClassName = kNarrow;
    a.lpfnWndProc = &RejectNarrow;
    a.style = CS_HREDRAW;
    a.cbClsExtra = 8;
    a.cbWndExtra = 8;
    WNDCLASSW w{};
    w.hInstance = classes.instance;
    w.lpszClassName = kWide;
    w.lpfnWndProc = &RejectWide;
    w.style = CS_VREDRAW;
    w.cbClsExtra = 8;
    w.cbWndExtra = 8;
    WNDCLASSEXA ax{};
    ax.cbSize = sizeof(ax);
    ax.hInstance = classes.instance;
    ax.lpszClassName = kNarrowEx;
    ax.lpfnWndProc = &RejectNarrow;
    ax.style = CS_DBLCLKS;
    WNDCLASSEXW wx{};
    wx.cbSize = sizeof(wx);
    wx.hInstance = classes.instance;
    wx.lpszClassName = kWideEx;
    wx.lpfnWndProc = &RejectWide;
    wx.style = CS_DBLCLKS;
    classes.ansi = UI::InvokeRegisterClassA(&a).value();
    classes.wide = UI::InvokeRegisterClassW(&w).value();
    classes.ansiEx = UI::InvokeRegisterClassExA(&ax).value();
    classes.wideEx = UI::InvokeRegisterClassExW(&wx).value();
    ASSERT_NE(classes.ansi, 0U);
    ASSERT_NE(classes.wide, 0U);
    ASSERT_NE(classes.ansiEx, 0U);
    ASSERT_NE(classes.wideEx, 0U);
    const auto duplicate = [](auto call, const auto* spec) {
        ::SetLastError(0U);
        const auto atom = call(spec).value();
        const auto error = ::GetLastError();
        EXPECT_EQ(atom, 0U);
        EXPECT_EQ(error, ERROR_CLASS_ALREADY_EXISTS);
    };
    duplicate(UI::InvokeRegisterClassA, &a);
    duplicate(UI::InvokeRegisterClassW, &w);
    duplicate(UI::InvokeRegisterClassExA, &ax);
    duplicate(UI::InvokeRegisterClassExW, &wx);

    WNDCLASSA classA{};
    WNDCLASSW classW{};
    WNDCLASSEXA classExA{};
    WNDCLASSEXW classExW{};
    classExA.cbSize = sizeof(classExA);
    classExW.cbSize = sizeof(classExW);
    ASSERT_NE(UI::InvokeGetClassInfoA(classes.instance, kNarrow, &classA).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClassInfoW(classes.instance, kWide, &classW).value(), FALSE);
    EXPECT_EQ(classA.lpfnWndProc, &RejectNarrow);
    EXPECT_EQ(classW.lpfnWndProc, &RejectWide);
    EXPECT_EQ(classA.cbClsExtra, 8);
    EXPECT_EQ(classW.cbWndExtra, 8);
    ASSERT_NE(UI::InvokeGetClassInfoExA(classes.instance, kNarrowEx, &classExA).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClassInfoExW(classes.instance, kWideEx, &classExW).value(), FALSE);
    EXPECT_EQ(classExA.lpfnWndProc, &RejectNarrow);
    EXPECT_EQ(classExW.lpfnWndProc, &RejectWide);
    EXPECT_EQ(classExA.style, static_cast<UINT>(CS_DBLCLKS));
    EXPECT_EQ(classExW.style, static_cast<UINT>(CS_DBLCLKS));
    ASSERT_NE(UI::InvokeGetClassInfoA(nullptr, "BUTTON", &classA).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClassInfoW(nullptr, L"BUTTON", &classW).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClassInfoExA(nullptr, "BUTTON", &classExA).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClassInfoExW(nullptr, L"BUTTON", &classExW).value(), FALSE);
    EXPECT_EQ(classA.style, classW.style);
    EXPECT_EQ(classExA.style, classA.style);
    EXPECT_EQ(classExW.style, classW.style);
    EXPECT_NE(classA.lpfnWndProc, nullptr);
    EXPECT_NE(classW.lpfnWndProc, nullptr);

    {
        Controls controls;
        ASSERT_NE(controls.parent, nullptr);
        const auto ansi = UI::InvokeCreateWindowExA(0, kNarrow, "original", kChild, 2, 2, 20, 20,
                                                     controls.parent, ControlId(218), classes.instance, nullptr).value();
        const auto wide = UI::InvokeCreateWindowExW(0, kWide, L"original", kChild, 22, 2, 20, 20,
                                                     controls.parent, ControlId(219), classes.instance, nullptr).value();
        ASSERT_NE(ansi, nullptr);
        ASSERT_NE(wide, nullptr);
        EXPECT_EQ(UI::InvokeIsWindowUnicode(ansi).value(), FALSE);
        EXPECT_NE(UI::InvokeIsWindowUnicode(wide).value(), FALSE);
        EXPECT_EQ(UI::InvokeSetWindowTextW(wide, L"rejected").value(), FALSE);
        EXPECT_EQ(UI::InvokeSetWindowTextA(ansi, "rejected").value(), FALSE);
        std::array<char, 40> bufferA{};
        std::array<wchar_t, 40> bufferW{};
        EXPECT_EQ(UI::InvokeGetWindowTextA(ansi, bufferA.data(), 40).value(), 8);
        EXPECT_EQ(UI::InvokeGetWindowTextW(wide, bufferW.data(), 40).value(), 8);
        EXPECT_STREQ(bufferA.data(), "original");
        EXPECT_STREQ(bufferW.data(), L"original");
        const auto busy = [&](auto call, const auto* name) {
            ::SetLastError(0U);
            const auto removed = call(name, classes.instance).value();
            const auto error = ::GetLastError();
            EXPECT_EQ(removed, FALSE);
            EXPECT_EQ(error, ERROR_CLASS_HAS_WINDOWS);
        };
        busy(UI::InvokeUnregisterClassA, kNarrow);
        busy(UI::InvokeUnregisterClassW, kWide);
        EXPECT_EQ(UI::InvokeGetClassNameA(ansi, bufferA.data(), 40).value(), static_cast<int>(std::size(kNarrow) - 1U));
        EXPECT_EQ(UI::InvokeGetClassNameW(wide, bufferW.data(), 40).value(), static_cast<int>(std::size(kWide) - 1U));
        EXPECT_STREQ(bufferA.data(), kNarrow);
        EXPECT_STREQ(bufferW.data(), kWide);
        EXPECT_EQ(UI::InvokeRealGetWindowClassA(ansi, bufferA.data(), 40).value(), std::size(kNarrow) - 1U);
        EXPECT_EQ(UI::InvokeRealGetWindowClassW(wide, bufferW.data(), 40).value(), std::size(kWide) - 1U);
        EXPECT_STREQ(bufferA.data(), kNarrow);
        EXPECT_STREQ(bufferW.data(), kWide);
        EXPECT_EQ(UI::InvokeGetClassNameA(ansi, bufferA.data(), 4).value(), 3);
        EXPECT_EQ(UI::InvokeGetClassNameW(wide, bufferW.data(), 4).value(), 3);
        EXPECT_STREQ(bufferA.data(), "Loc");
        EXPECT_STREQ(bufferW.data(), L"Loc");
        EXPECT_EQ(UI::InvokeRealGetWindowClassA(ansi, bufferA.data(), 4).value(), 3U);
        EXPECT_EQ(UI::InvokeRealGetWindowClassW(wide, bufferW.data(), 4).value(), 3U);
        EXPECT_STREQ(bufferA.data(), "Loc");
        EXPECT_STREQ(bufferW.data(), L"Loc");
        const auto expired = controls.Expired();
        ASSERT_NE(expired, nullptr);
        EXPECT_EQ(UI::InvokeGetClassNameA(expired, bufferA.data(), 40).value(), 0);
        EXPECT_EQ(UI::InvokeGetClassNameW(expired, bufferW.data(), 40).value(), 0);
        EXPECT_EQ(UI::InvokeRealGetWindowClassA(expired, bufferA.data(), 40).value(), 0U);
        EXPECT_EQ(UI::InvokeRealGetWindowClassW(expired, bufferW.data(), 40).value(), 0U);
        EXPECT_EQ(UI::InvokeIsWindowUnicode(expired).value(), FALSE);

        EXPECT_EQ(UI::InvokeGetClassLongA(ansi, GCL_STYLE).value(), static_cast<UINT>(CS_HREDRAW));
        EXPECT_EQ(UI::InvokeGetClassLongW(wide, GCL_STYLE).value(), static_cast<UINT>(CS_VREDRAW));
        EXPECT_EQ(UI::InvokeGetClassLongA(ansi, GCL_CBCLSEXTRA).value(), 8U);
        EXPECT_EQ(UI::InvokeGetClassLongW(wide, GCL_CBCLSEXTRA).value(), 8U);
        EXPECT_EQ(UI::InvokeGetClassLongA(ansi, 8).value(), 0U);
        EXPECT_EQ(UI::InvokeGetClassLongW(wide, 8).value(), 0U);
        EXPECT_EQ(UI::InvokeSetClassWord(ansi, 0, 0x3C0AU).value(), 0U);
        EXPECT_EQ(UI::InvokeGetClassWord(ansi, 0).value(), 0x3C0AU);
        EXPECT_EQ(UI::InvokeSetClassWord(ansi, 0, 0x53AEU).value(), 0x3C0AU);
        EXPECT_EQ(UI::InvokeGetClassWord(ansi, 0).value(), 0x53AEU);
        EXPECT_EQ(UI::InvokeSetClassWord(ansi, 8, 0xA11AU).value(), 0U);
        EXPECT_EQ(UI::InvokeGetClassWord(ansi, 8).value(), 0U);
        EXPECT_EQ(UI::InvokeSetWindowWord(wide, 2, 0x3CAF).value(), 0U);
        EXPECT_EQ(UI::InvokeGetWindowWord(wide, 2).value(), 0x3CAFU);
        EXPECT_EQ(UI::InvokeSetWindowWord(wide, 2, 0x6402U).value(), 0x3CAFU);
        EXPECT_EQ(UI::InvokeGetWindowWord(wide, 2).value(), 0x6402U);
        EXPECT_EQ(UI::InvokeSetWindowWord(wide, 8, 0x0055U).value(), 0U);
        EXPECT_EQ(UI::InvokeGetWindowWord(wide, 8).value(), 0U);
        EXPECT_EQ(UI::InvokeSetWindowLongA(ansi, 0, 0x01020304).value(), 0);
        EXPECT_EQ(UI::InvokeGetWindowLongW(ansi, 0).value(), 0x01020304);
        EXPECT_EQ(UI::InvokeSetWindowLongW(ansi, 0, -2345).value(), 0x01020304);
        EXPECT_EQ(UI::InvokeGetWindowLongA(ansi, 0).value(), -2345);
        EXPECT_EQ(UI::InvokeGetWindowLongA(ansi, GWL_ID).value(), 218);
        EXPECT_EQ(UI::InvokeGetWindowLongW(wide, GWL_ID).value(), 219);
        EXPECT_EQ(UI::InvokeSetWindowLongW(wide, GWL_ID, 220).value(), 219);
        EXPECT_EQ(UI::InvokeGetDlgItem(controls.parent, 220).value(), wide);
        EXPECT_EQ(UI::InvokeSetWindowLongA(wide, GWL_ID, 219).value(), 220);
        EXPECT_EQ(UI::InvokeGetDlgItem(controls.parent, 219).value(), wide);
        EXPECT_EQ(UI::InvokeSetWindowLongA(ansi, 8, 1).value(), 0);
        EXPECT_EQ(UI::InvokeSetWindowLongW(wide, 8, 1).value(), 0);
        EXPECT_EQ(UI::InvokeGetWindowLongA(ansi, 8).value(), 0);
        EXPECT_EQ(UI::InvokeGetWindowLongW(wide, 8).value(), 0);
    }
    ASSERT_NE(UI::InvokeUnregisterClassA(kNarrow, classes.instance).value(), FALSE);
    classes.ansi = 0;
    ASSERT_NE(UI::InvokeUnregisterClassW(kWide, classes.instance).value(), FALSE);
    classes.wide = 0;
    ASSERT_NE(UI::InvokeUnregisterClassA(kNarrowEx, classes.instance).value(), FALSE);
    classes.ansiEx = 0;
    ASSERT_NE(UI::InvokeUnregisterClassW(kWideEx, classes.instance).value(), FALSE);
    classes.wideEx = 0;
    const auto removed = [&](auto call, const auto* name, auto* info) {
        ::SetLastError(0U);
        const auto ret = call(classes.instance, name, info).value();
        const auto error = ::GetLastError();
        EXPECT_EQ(ret, FALSE);
        EXPECT_EQ(error, ERROR_CLASS_DOES_NOT_EXIST);
    };
    removed(UI::InvokeGetClassInfoA, kNarrow, &classA);
    removed(UI::InvokeGetClassInfoW, kWide, &classW);
    removed(UI::InvokeGetClassInfoExA, kNarrowEx, &classExA);
    removed(UI::InvokeGetClassInfoExW, kWideEx, &classExW);
}

TEST(Func_Arguments_WindowControls, PropertiesSearchAndIdentity)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto first = controls.Add(kText, L"STATIC", L"alpha");
    const auto second = controls.Add(kOther, L"STATIC", L"beta");
    const auto expired = controls.Expired();
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(expired, nullptr);
    EXPECT_EQ(UI::InvokeFindWindowExA(parent, nullptr, "STATIC", "alpha").value(), first);
    EXPECT_EQ(UI::InvokeFindWindowExW(parent, nullptr, L"STATIC", L"alpha").value(), first);
    EXPECT_EQ(UI::InvokeFindWindowExA(parent, first, "STATIC", nullptr).value(), second);
    EXPECT_EQ(UI::InvokeFindWindowExW(parent, first, L"STATIC", nullptr).value(), second);
    EXPECT_EQ(UI::InvokeFindWindowExA(parent, nullptr, nullptr, "beta").value(), second);
    EXPECT_EQ(UI::InvokeFindWindowExW(parent, nullptr, nullptr, L"beta").value(), second);
    EXPECT_EQ(UI::InvokeFindWindowExA(parent, second, "STATIC", "alpha").value(), nullptr);
    EXPECT_EQ(UI::InvokeFindWindowExW(parent, second, L"STATIC", L"alpha").value(), nullptr);
    DWORD process = 0;
    EXPECT_EQ(UI::InvokeGetWindowThreadProcessId(first, &process).value(), ::GetCurrentThreadId());
    EXPECT_EQ(process, ::GetCurrentProcessId());
    EXPECT_EQ(UI::InvokeGetWindowThreadProcessId(second, nullptr).value(), ::GetCurrentThreadId());
    ::SetLastError(0U);
    const auto missing = UI::InvokeGetWindowThreadProcessId(expired, &process).value();
    const auto error = ::GetLastError();
    EXPECT_EQ(missing, 0U);
    EXPECT_EQ(error, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeGetWindowContextHelpId(first).value(), 0U);
    EXPECT_NE(UI::InvokeSetWindowContextHelpId(first, 35U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowContextHelpId(first).value(), 35U);
    EXPECT_NE(UI::InvokeSetWindowContextHelpId(first, 86U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowContextHelpId(first).value(), 86U);
    EXPECT_EQ(UI::InvokeGetWindowContextHelpId(second).value(), 0U);
    EXPECT_EQ(UI::InvokeSetWindowContextHelpId(expired, 123U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowContextHelpId(expired).value(), 0U);

    int original = 5;
    int replacement = 12;
    constexpr char tagA[] = "Local_Test_Value";
    constexpr wchar_t tagW[] = L"Local_Test_Value";
    EXPECT_EQ(UI::InvokeGetPropA(first, tagA).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetPropW(first, tagW).value(), nullptr);
    EXPECT_NE(UI::InvokeSetPropA(first, tagA, &original).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetPropW(first, tagW).value(), &original);
    EXPECT_NE(UI::InvokeSetPropW(first, tagW, &replacement).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetPropA(first, tagA).value(), &replacement);
    EXPECT_EQ(UI::InvokeGetPropA(second, tagA).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetPropW(second, tagW).value(), nullptr);
    EXPECT_EQ(UI::InvokeRemovePropA(first, tagA).value(), &replacement);
    EXPECT_EQ(UI::InvokeRemovePropW(first, tagW).value(), nullptr);
    ASSERT_NE(UI::InvokeSetPropA(second, tagA, &replacement).value(), FALSE);
    EXPECT_EQ(::GetPropW(second, tagW), &replacement);
    EXPECT_NE(UI::InvokeSetPropW(second, tagW, &original).value(), FALSE);
    EXPECT_EQ(UI::InvokeRemovePropW(second, tagW).value(), &original);
    EXPECT_EQ(UI::InvokeRemovePropA(second, tagA).value(), nullptr);
    EXPECT_EQ(UI::InvokeSetPropA(expired, tagA, &original).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetPropW(expired, tagW, &replacement).value(), FALSE);
    EXPECT_EQ(original, 5);
    EXPECT_EQ(replacement, 12);
}

TEST(Func_Arguments_WindowControls, ComboListAndMessageResults)
{
    Controls controls;
    const auto list = controls.Add(kText, L"LISTBOX", L"", kChild | LBS_NOINTEGRALHEIGHT | LBS_NOTIFY);
    const auto columns = controls.Add(213, L"LISTBOX", L"", kChild | LBS_MULTICOLUMN | LBS_NOINTEGRALHEIGHT);
    ASSERT_NE(columns, nullptr);
    const auto combo = controls.Add(kOther, L"COMBOBOX", L"", kChild | CBS_DROPDOWN);
    const auto dropdown = controls.Add(212, L"COMBOBOX", L"", kChild | CBS_DROPDOWNLIST);
    ASSERT_NE(list, nullptr);
    ASSERT_NE(combo, nullptr);
    ASSERT_NE(dropdown, nullptr);
    COMBOBOXINFO ci{};
    ci.cbSize = sizeof(ci);
    ASSERT_NE(UI::InvokeGetComboBoxInfo(combo, &ci).value(), FALSE);
    EXPECT_EQ(ci.hwndCombo, combo);
    EXPECT_NE(ci.hwndItem, nullptr);
    EXPECT_NE(ci.hwndList, nullptr);
    EXPECT_NE(ci.hwndItem, ci.hwndList);
    EXPECT_EQ(::GetParent(ci.hwndItem), combo);
    EXPECT_LT(ci.rcButton.left, ci.rcButton.right);
    const HWND firstList = ci.hwndList;
    ASSERT_NE(UI::InvokeGetComboBoxInfo(dropdown, &ci).value(), FALSE);
    EXPECT_EQ(ci.hwndCombo, dropdown);
    EXPECT_NE(ci.hwndList, firstList);
    EXPECT_NE(ci.hwndList, nullptr);
    ci.cbSize = sizeof(ci) - 1U;
    EXPECT_EQ(UI::InvokeGetComboBoxInfo(combo, &ci).value(), FALSE);
    ci.cbSize = sizeof(ci);
    EXPECT_EQ(UI::InvokeGetComboBoxInfo(list, &ci).value(), FALSE);

    const auto itemHeight = UI::InvokeSendMessageW(list, LB_GETITEMHEIGHT, 0U, 0).value();
    ASSERT_GT(itemHeight, 0);
    EXPECT_EQ(UI::InvokeSendMessageA(list, LB_GETITEMHEIGHT, 0U, 0).value(), itemHeight);
    RECT area{};
    ASSERT_NE(::GetClientRect(list, &area), FALSE);
    const auto rows = (area.bottom - area.top) / itemHeight;
    ASSERT_GT(rows, 0);
    EXPECT_EQ(UI::InvokeGetListBoxInfo(list).value(), 0U);
    EXPECT_EQ(UI::InvokeGetListBoxInfo(columns).value(), static_cast<std::uint32_t>(rows));
    EXPECT_EQ(UI::InvokeGetListBoxInfo(combo).value(), 0U);
    const char itemA[] = "item A";
    const wchar_t itemW[] = L"item B";
    EXPECT_EQ(UI::InvokeSendMessageA(list, LB_ADDSTRING, 0U, std::bit_cast<LPARAM>(itemA + 0)).value(), 0);
    EXPECT_EQ(UI::InvokeSendMessageW(list, LB_ADDSTRING, 0U, std::bit_cast<LPARAM>(itemW + 0)).value(), 1);
    EXPECT_EQ(UI::InvokeSendMessageA(list, LB_GETCOUNT, 0U, 0).value(), 2);
    EXPECT_EQ(UI::InvokeSendMessageW(list, LB_GETCOUNT, 0U, 0).value(), 2);
    EXPECT_EQ(UI::InvokeSendMessageA(list, LB_GETTEXTLEN, 1U, 0).value(), 6);
    EXPECT_EQ(UI::InvokeSendMessageW(list, LB_GETTEXTLEN, 0U, 0).value(), 6);
    EXPECT_EQ(UI::InvokeSendMessageA(list, LB_GETTEXTLEN, 2U, 0).value(), LB_ERR);
    EXPECT_EQ(UI::InvokeSendMessageW(list, LB_GETTEXTLEN, 2U, 0).value(), LB_ERR);
}

namespace
{
struct MenuOwner final
{
    HMENU handle;
    explicit MenuOwner(HMENU menu) : handle(menu) {}
    MenuOwner(const MenuOwner&) = delete;
    MenuOwner& operator=(const MenuOwner&) = delete;
    ~MenuOwner()
    {
        if (handle) EXPECT_NE(::DestroyMenu(handle), FALSE);
    }
    void Transfer() noexcept { handle = nullptr; }
};
constexpr std::uint32_t kNoMenuItem = 0xFFFFFFFFU;
std::uint32_t ValidMenuState(std::uint32_t state)
{
    EXPECT_NE(state, kNoMenuItem);
    return state;
}
} // namespace

TEST(Func_Arguments_WindowControls, MenuOwnershipAndAttachment)
{
    Controls controls;
    const auto window = controls.parent;
    ASSERT_NE(window, nullptr);
    const auto expired = controls.Expired();
    ASSERT_NE(expired, nullptr);
    MenuOwner main(UI::InvokeCreateMenu().value());
    MenuOwner detached(UI::InvokeCreateMenu().value());
    MenuOwner first(UI::InvokeCreatePopupMenu().value());
    MenuOwner second(UI::InvokeCreatePopupMenu().value());
    ASSERT_NE(main.handle, nullptr);
    ASSERT_NE(detached.handle, nullptr);
    ASSERT_NE(first.handle, nullptr);
    ASSERT_NE(second.handle, nullptr);
    EXPECT_NE(main.handle, detached.handle);
    EXPECT_NE(first.handle, second.handle);
    const auto root = main.handle;
    const auto child = first.handle;
    const auto other = second.handle;
    EXPECT_NE(UI::InvokeIsMenu(root).value(), FALSE);
    EXPECT_NE(UI::InvokeIsMenu(child).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(root).value(), 0);
    ASSERT_NE(UI::InvokeAppendMenuW(child, MF_STRING, 501U, L"Red").value(), FALSE);
    ASSERT_NE(UI::InvokeAppendMenuA(other, MF_STRING, 502U, "Blue").value(), FALSE);
    ASSERT_NE(UI::InvokeAppendMenuW(root, MF_POPUP, std::bit_cast<UINT_PTR>(child), L"File").value(), FALSE);
    first.Transfer();
    ASSERT_NE(UI::InvokeAppendMenuA(root, MF_POPUP, std::bit_cast<UINT_PTR>(other), "Edit").value(), FALSE);
    second.Transfer();
    EXPECT_EQ(UI::InvokeGetMenuItemCount(root).value(), 2);
    EXPECT_EQ(UI::InvokeGetSubMenu(root, 0).value(), child);
    EXPECT_EQ(UI::InvokeGetSubMenu(root, 1).value(), other);
    EXPECT_EQ(UI::InvokeGetSubMenu(root, 2).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetMenuItemID(root, 1).value(), kNoMenuItem);
    EXPECT_EQ(UI::InvokeGetMenuItemID(child, 0).value(), 501U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(other, 0).value(), 502U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(other, 1).value(), kNoMenuItem);

    EXPECT_EQ(UI::InvokeGetMenu(window).value(), nullptr);
    ASSERT_NE(UI::InvokeSetMenu(window, root).value(), FALSE);
    main.Transfer();
    EXPECT_EQ(UI::InvokeGetMenu(window).value(), root);
    EXPECT_NE(UI::InvokeDrawMenuBar(window).value(), FALSE);
    MENUBARINFO bar{};
    bar.cbSize = sizeof(bar);
    ASSERT_NE(UI::InvokeGetMenuBarInfo(window, OBJID_MENU, 0, &bar).value(), FALSE);
    EXPECT_EQ(bar.hMenu, root);
    ASSERT_NE(UI::InvokeGetMenuBarInfo(window, OBJID_MENU, 1, &bar).value(), FALSE);
    EXPECT_EQ(bar.hMenu, root);
    EXPECT_EQ(UI::InvokeGetMenuBarInfo(window, OBJID_MENU, 9, &bar).value(), FALSE);
    bar.cbSize = 0;
    EXPECT_EQ(UI::InvokeGetMenuBarInfo(window, OBJID_MENU, 0, &bar).value(), FALSE);
    RECT item{};
    ASSERT_NE(UI::InvokeGetMenuItemRect(window, root, 0U, &item).value(), FALSE);
    EXPECT_LT(item.left, item.right);
    EXPECT_LT(item.top, item.bottom);
    RECT another{};
    ASSERT_NE(UI::InvokeGetMenuItemRect(window, root, 1U, &another).value(), FALSE);
    EXPECT_LE(item.right, another.left);
    EXPECT_EQ(UI::InvokeGetMenuItemRect(window, root, 99U, &another).value(), FALSE);
    ASSERT_NE(UI::InvokeSetMenu(window, nullptr).value(), FALSE);
    main.handle = root;
    EXPECT_EQ(UI::InvokeGetMenu(window).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetMenu(expired).value(), nullptr);
    EXPECT_EQ(UI::InvokeSetMenu(expired, detached.handle).value(), FALSE);
    EXPECT_EQ(UI::InvokeDrawMenuBar(expired).value(), FALSE);

    const auto system = UI::InvokeGetSystemMenu(window, FALSE).value();
    ASSERT_NE(system, nullptr);
    EXPECT_NE(UI::InvokeIsMenu(system).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetSystemMenu(window, TRUE).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetSystemMenu(expired, FALSE).value(), nullptr);
    EXPECT_EQ(UI::InvokeRemoveMenu(root, 4U, MF_BYPOSITION).value(), FALSE);
    ASSERT_NE(UI::InvokeRemoveMenu(root, 1U, MF_BYPOSITION).value(), FALSE);
    second.handle = other;
    EXPECT_NE(UI::InvokeIsMenu(other).value(), FALSE);
    ASSERT_NE(UI::InvokeDeleteMenu(root, 0U, MF_BYPOSITION).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsMenu(child).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(root).value(), 0);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(child).value(), -1);
    EXPECT_EQ(UI::InvokeAppendMenuA(child, MF_STRING, 200U, "missing").value(), FALSE);
    EXPECT_EQ(UI::InvokeAppendMenuW(child, MF_STRING, 200U, L"missing").value(), FALSE);
    EXPECT_EQ(UI::InvokeDeleteMenu(root, 501U, MF_BYCOMMAND).value(), FALSE);
    ASSERT_NE(UI::InvokeDestroyMenu(other).value(), FALSE);
    second.Transfer();
    EXPECT_EQ(UI::InvokeIsMenu(other).value(), FALSE);
    EXPECT_EQ(UI::InvokeDestroyMenu(other).value(), FALSE);
    ASSERT_NE(UI::InvokeDestroyMenu(root).value(), FALSE);
    main.Transfer();
    EXPECT_EQ(UI::InvokeIsMenu(root).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, MenuItemsTextFlagsAndIds)
{
    MenuOwner owner(::CreatePopupMenu());
    const auto menu = owner.handle;
    ASSERT_NE(menu, nullptr);
    ASSERT_NE(UI::InvokeInsertMenuA(menu, 0U, MF_BYPOSITION | MF_STRING, 301U, "One").value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuW(menu, 301U, MF_BYCOMMAND | MF_STRING, 302U, L"Two").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 302U);
    ASSERT_NE(UI::InvokeInsertMenuA(menu, 301U, MF_BYCOMMAND | MF_STRING, 303U, "Three").value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuW(menu, 3U, MF_BYPOSITION | MF_STRING, 304U, L"Four").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(menu).value(), 4);
    EXPECT_EQ(UI::InvokeInsertMenuA(nullptr, 0U, MF_BYPOSITION, 208U, "bad").value(), FALSE);
    EXPECT_EQ(UI::InvokeInsertMenuW(nullptr, 0U, MF_BYPOSITION, 208U, L"bad").value(), FALSE);
    EXPECT_NE(UI::InvokeModifyMenuA(menu, 302U, MF_BYCOMMAND | MF_STRING, 305U, "Delta").value(), FALSE);
    EXPECT_NE(UI::InvokeModifyMenuW(menu, 1U, MF_BYPOSITION | MF_STRING, 306U, L"Echo").value(), FALSE);
    EXPECT_NE(UI::InvokeModifyMenuA(menu, 3U, MF_BYPOSITION | MF_STRING, 307U, "Foxtrot").value(), FALSE);
    EXPECT_NE(UI::InvokeModifyMenuW(menu, 301U, MF_BYCOMMAND | MF_STRING, 308U, L"Golf").value(), FALSE);
    EXPECT_EQ(UI::InvokeModifyMenuA(menu, 997U, MF_BYCOMMAND, 1U, "bad").value(), FALSE);
    EXPECT_EQ(UI::InvokeModifyMenuW(menu, 997U, MF_BYCOMMAND, 1U, L"bad").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 305U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 1).value(), 306U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 2).value(), 308U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 3).value(), 307U);
    EXPECT_EQ(UI::InvokeGetMenuStringA(menu, 305U, nullptr, 0, MF_BYCOMMAND).value(), 5);
    EXPECT_EQ(UI::InvokeGetMenuStringW(menu, 305U, nullptr, 0, MF_BYCOMMAND).value(), 5);
    std::array<char, 16> labelA{};
    std::array<wchar_t, 16> labelW{};
    EXPECT_EQ(UI::InvokeGetMenuStringA(menu, 0U, labelA.data(), 6, MF_BYPOSITION).value(), 5);
    EXPECT_EQ(UI::InvokeGetMenuStringW(menu, 0U, labelW.data(), 6, MF_BYPOSITION).value(), 5);
    EXPECT_STREQ(labelA.data(), "Delta");
    EXPECT_STREQ(labelW.data(), L"Delta");
    EXPECT_EQ(UI::InvokeGetMenuStringA(menu, 306U, labelA.data(), 3, MF_BYCOMMAND).value(), 2);
    EXPECT_EQ(UI::InvokeGetMenuStringW(menu, 306U, labelW.data(), 3, MF_BYCOMMAND).value(), 2);
    EXPECT_STREQ(labelA.data(), "Ec");
    EXPECT_STREQ(labelW.data(), L"Ec");
    EXPECT_EQ(UI::InvokeGetMenuStringA(menu, 997U, labelA.data(), 16, MF_BYCOMMAND).value(), 0);
    EXPECT_EQ(UI::InvokeGetMenuStringW(menu, 997U, labelW.data(), 16, MF_BYCOMMAND).value(), 0);

    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, FALSE, 0U).value(), kNoMenuItem);
    EXPECT_NE(UI::InvokeSetMenuDefaultItem(menu, 306U, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, FALSE, 0U).value(), 306U);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, TRUE, GMDI_USEDISABLED).value(), 1U);
    EXPECT_NE(UI::InvokeSetMenuDefaultItem(menu, 2U, TRUE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, FALSE, GMDI_GOINTOPOPUPS).value(), 308U);
    EXPECT_EQ(UI::InvokeSetMenuDefaultItem(menu, 997U, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeCheckMenuItem(menu, 305U, MF_BYCOMMAND | MF_CHECKED).value(), MF_UNCHECKED);
    EXPECT_EQ(ValidMenuState(UI::InvokeGetMenuState(menu, 0U, MF_BYPOSITION).value()) & MF_CHECKED, MF_CHECKED);
    EXPECT_EQ(UI::InvokeCheckMenuItem(menu, 0U, MF_BYPOSITION | MF_UNCHECKED).value(), MF_CHECKED);
    EXPECT_EQ(ValidMenuState(UI::InvokeGetMenuState(menu, 305U, MF_BYCOMMAND).value()) & MF_CHECKED, MF_UNCHECKED);
    EXPECT_EQ(UI::InvokeCheckMenuItem(menu, 997U, MF_BYCOMMAND).value(), kNoMenuItem);
    EXPECT_EQ(UI::InvokeGetMenuState(menu, 997U, MF_BYCOMMAND).value(), kNoMenuItem);
    EXPECT_EQ(UI::InvokeEnableMenuItem(menu, 305U, MF_BYCOMMAND | MF_GRAYED).value(), 0);
    EXPECT_NE(ValidMenuState(UI::InvokeGetMenuState(menu, 305U, MF_BYCOMMAND).value()) & MF_GRAYED, 0U);
    const auto disabledState = UI::InvokeEnableMenuItem(menu, 0U, MF_BYPOSITION | MF_ENABLED).value();
    EXPECT_NE(disabledState, -1);
    EXPECT_NE(disabledState & MF_GRAYED, 0);
    EXPECT_EQ(UI::InvokeEnableMenuItem(menu, 997U, MF_BYCOMMAND | MF_ENABLED).value(), -1);
    EXPECT_NE(UI::InvokeCheckMenuRadioItem(menu, 0U, 2U, 1U, MF_BYPOSITION).value(), FALSE);
    EXPECT_NE(ValidMenuState(UI::InvokeGetMenuState(menu, 306U, MF_BYCOMMAND).value()) & MF_CHECKED, 0U);
    EXPECT_NE(UI::InvokeCheckMenuRadioItem(menu, 305U, 308U, 308U, MF_BYCOMMAND).value(), FALSE);
    EXPECT_EQ(ValidMenuState(UI::InvokeGetMenuState(menu, 306U, MF_BYCOMMAND).value()) & MF_CHECKED, 0U);
    EXPECT_NE(ValidMenuState(UI::InvokeGetMenuState(menu, 308U, MF_BYCOMMAND).value()) & MF_CHECKED, 0U);
    EXPECT_EQ(UI::InvokeCheckMenuRadioItem(menu, 0U, 2U, 99U, MF_BYPOSITION).value(), FALSE);
    EXPECT_NE(UI::InvokeRemoveMenu(menu, 305U, MF_BYCOMMAND).value(), FALSE);
    EXPECT_NE(UI::InvokeDeleteMenu(menu, 308U, MF_BYCOMMAND).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(menu).value(), 2);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 306U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 1).value(), 307U);
}

TEST(Func_Arguments_WindowControls, MenuMetadataAndBufferSizing)
{
    MenuOwner owner(::CreatePopupMenu());
    const auto menu = owner.handle;
    ASSERT_NE(menu, nullptr);
    EXPECT_NE(UI::InvokeSetMenuContextHelpId(menu, 107U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuContextHelpId(menu).value(), 107U);
    EXPECT_NE(UI::InvokeSetMenuContextHelpId(menu, 0U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuContextHelpId(menu).value(), 0U);
    EXPECT_EQ(UI::InvokeSetMenuContextHelpId(nullptr, 22U).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuContextHelpId(nullptr).value(), 0U);
    MENUINFO info{};
    info.cbSize = sizeof(info);
    info.fMask = MIM_HELPID;
    info.dwContextHelpID = 551U;
    ASSERT_NE(UI::InvokeSetMenuInfo(menu, &info).value(), FALSE);
    info = {};
    info.cbSize = sizeof(info);
    info.fMask = MIM_MENUDATA;
    info.dwMenuData = 0x29A4U;
    ASSERT_NE(UI::InvokeSetMenuInfo(menu, &info).value(), FALSE);
    info.dwMenuData = 0;
    ASSERT_NE(UI::InvokeGetMenuInfo(menu, &info).value(), FALSE);
    EXPECT_EQ(info.dwMenuData, 0x29A4U);
    info.fMask = MIM_HELPID;
    ASSERT_NE(UI::InvokeGetMenuInfo(menu, &info).value(), FALSE);
    EXPECT_EQ(info.dwContextHelpID, 551U);
    info.cbSize = 1U;
    EXPECT_EQ(UI::InvokeGetMenuInfo(menu, &info).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuInfo(menu, &info).value(), FALSE);

    MENUITEMINFOA a{};
    MENUITEMINFOW w{};
    a.cbSize = sizeof(a);
    w.cbSize = sizeof(w);
    a.fMask = w.fMask = MIIM_ID | MIIM_STRING;
    char first[] = "First";
    wchar_t last[] = L"Second";
    a.dwTypeData = first;
    w.dwTypeData = last;
    a.wID = 801U;
    w.wID = 802U;
    ASSERT_NE(UI::InvokeInsertMenuItemW(menu, 0U, TRUE, &w).value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuItemA(menu, 802U, FALSE, &a).value(), FALSE);
    a.wID = 803U;
    w.wID = 804U;
    ASSERT_NE(UI::InvokeInsertMenuItemA(menu, 2U, TRUE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuItemW(menu, 803U, FALSE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 801U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 1).value(), 802U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 2).value(), 804U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 3).value(), 803U);
    a.fMask = w.fMask = MIIM_STRING;
    a.dwTypeData = nullptr;
    w.dwTypeData = nullptr;
    ASSERT_NE(UI::InvokeGetMenuItemInfoA(menu, 801U, FALSE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeGetMenuItemInfoW(menu, 801U, FALSE, &w).value(), FALSE);
    EXPECT_EQ(a.cch, 5U);
    EXPECT_EQ(w.cch, 5U);
    std::array<char, 6> bufferA{};
    std::array<wchar_t, 6> bufferW{};
    a.cch = w.cch = 6U;
    a.dwTypeData = bufferA.data();
    w.dwTypeData = bufferW.data();
    ASSERT_NE(UI::InvokeGetMenuItemInfoA(menu, 0, TRUE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeGetMenuItemInfoW(menu, 0, TRUE, &w).value(), FALSE);
    EXPECT_STREQ(bufferA.data(), "First");
    EXPECT_STREQ(bufferW.data(), L"First");
    a.fMask = w.fMask = MIIM_DATA;
    a.dwItemData = 0x125U;
    w.dwItemData = 0x564U;
    ASSERT_NE(UI::InvokeSetMenuItemInfoA(menu, 801U, FALSE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeSetMenuItemInfoW(menu, 1, TRUE, &w).value(), FALSE);
    a.dwItemData = w.dwItemData = 0U;
    ASSERT_NE(UI::InvokeGetMenuItemInfoW(menu, 0U, TRUE, &w).value(), FALSE);
    ASSERT_NE(UI::InvokeGetMenuItemInfoA(menu, 802U, FALSE, &a).value(), FALSE);
    EXPECT_EQ(a.dwItemData, 0x564U);
    EXPECT_EQ(w.dwItemData, 0x125U);
    a.fMask = w.fMask = MIIM_ID;
    a.wID = 901U;
    w.wID = 902U;
    ASSERT_NE(UI::InvokeSetMenuItemInfoA(menu, 0U, TRUE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeSetMenuItemInfoW(menu, 802U, FALSE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 901U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 1).value(), 902U);
    a.cbSize = w.cbSize = 1U;
    EXPECT_EQ(UI::InvokeGetMenuItemInfoA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemInfoW(menu, 0U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuItemInfoA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuItemInfoW(menu, 0U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeInsertMenuItemA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeInsertMenuItemW(menu, 0U, TRUE, &w).value(), FALSE);
}

// cbSize and mask validation changed between the two Windows builds.
// Back the query with a complete record and compare the SDK call, the wrapper,
// and the independently known thumb position. Do not reuse this output as input.
void CheckScrollQuery(HWND view, const SCROLLINFO& input, int position)
{
    const auto build = CbNt::Testing::GetVerifiedWindowsBuildNumber();
    ASSERT_NE(build, 0U);
    auto reference = input;
    auto actual = input;
    ::SetLastError(ERROR_SUCCESS);
    const BOOL accepted = ::GetScrollInfo(view, SB_VERT, &reference);
    const DWORD expectedError = ::GetLastError();
    ::SetLastError(ERROR_SUCCESS);
    const auto result = UI::InvokeGetScrollInfo(view, SB_VERT, &actual).value();
    const DWORD error = ::GetLastError();
    EXPECT_EQ(result, accepted);
    EXPECT_EQ(actual.cbSize, reference.cbSize);
    EXPECT_EQ(actual.fMask, reference.fMask);
    EXPECT_EQ(actual.nMin, reference.nMin);
    EXPECT_EQ(actual.nMax, reference.nMax);
    EXPECT_EQ(actual.nPage, reference.nPage);
    EXPECT_EQ(actual.nPos, reference.nPos);
    EXPECT_EQ(actual.nTrackPos, reference.nTrackPos);
    if (build == 26100U)
        EXPECT_NE(result, FALSE);
    if (build == 26340U)
        EXPECT_EQ(result, FALSE);
    if (accepted)
    {
        EXPECT_EQ(actual.nPos, position);
        EXPECT_NE(input.nPos, position);
    }
    else
    {
        EXPECT_EQ(error, expectedError);
    }
}

TEST(Func_Arguments_WindowControls, ScrollBarsRangePositionPageAndArrows)
{
    Controls controls;
    const auto control = controls.Add(kText, L"SCROLLBAR", L"", kChild | SBS_HORZ);
    const auto view = controls.Add(kOther, L"STATIC", L"", kChild | WS_HSCROLL | WS_VSCROLL);
    ASSERT_NE(control, nullptr);
    ASSERT_NE(view, nullptr);
    const auto gone = controls.Expired();
    ASSERT_NE(gone, nullptr);
    int first = 0;
    int last = 0;
    ASSERT_NE(UI::InvokeSetScrollRange(control, SB_CTL, -40, 120, FALSE).value(), FALSE);
    EXPECT_NE(UI::InvokeGetScrollRange(control, SB_CTL, &first, &last).value(), FALSE);
    EXPECT_EQ(first, -40);
    EXPECT_EQ(last, 120);
    ASSERT_NE(UI::InvokeSetScrollRange(view, SB_HORZ, 0, 65, TRUE).value(), FALSE);
    EXPECT_NE(UI::InvokeGetScrollRange(view, SB_HORZ, &first, &last).value(), FALSE);
    EXPECT_EQ(first, 0);
    EXPECT_EQ(last, 65);
    EXPECT_EQ(UI::InvokeSetScrollPos(control, SB_CTL, 16, TRUE).value(), 0);
    EXPECT_EQ(UI::InvokeSetScrollPos(control, SB_CTL, -64, FALSE).value(), 16);
    EXPECT_EQ(UI::InvokeGetScrollPos(control, SB_CTL).value(), -40);
    EXPECT_EQ(UI::InvokeSetScrollPos(view, SB_HORZ, 87, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeGetScrollPos(view, SB_HORZ).value(), 65);
    SCROLLINFO info{};
    info.cbSize = sizeof(info);
    info.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    info.nMin = 7;
    info.nMax = 65;
    info.nPage = 10;
    info.nPos = 65;
    EXPECT_EQ(UI::InvokeSetScrollInfo(view, SB_VERT, &info, TRUE).value(), 56);
    info = {};
    info.cbSize = sizeof(info);
    info.fMask = SIF_ALL;
    ASSERT_NE(UI::InvokeGetScrollInfo(view, SB_VERT, &info).value(), FALSE);
    EXPECT_EQ(info.nMin, 7);
    EXPECT_EQ(info.nMax, 65);
    EXPECT_EQ(info.nPage, 10U);
    EXPECT_EQ(info.nPos, 56);
    info.fMask = SIF_POS;
    info.nPos = 13;
    EXPECT_EQ(UI::InvokeSetScrollInfo(control, SB_CTL, &info, FALSE).value(), 13);
    info.nPos = -1;
    ASSERT_NE(UI::InvokeGetScrollInfo(control, SB_CTL, &info).value(), FALSE);
    EXPECT_EQ(info.nPos, 13);
    EXPECT_EQ(info.nMin, 7);
    EXPECT_EQ(info.nMax, 65);
    info.cbSize = 1U;
    CheckScrollQuery(view, info, 56);
    // The full backing record remains initialized with 13 for this separate write.
    ASSERT_EQ(info.nPos, 13);
    EXPECT_EQ(UI::InvokeSetScrollInfo(view, SB_VERT, &info, FALSE).value(), 13);
    EXPECT_EQ(UI::InvokeGetScrollPos(view, SB_VERT).value(), 13);

    SCROLLBARINFO sb{};
    sb.cbSize = sizeof(sb);
    EXPECT_NE(UI::InvokeEnableScrollBar(control, SB_CTL, ESB_DISABLE_BOTH).value(), FALSE);
    EXPECT_EQ(::IsWindowEnabled(control), FALSE);
    ASSERT_NE(UI::InvokeGetScrollBarInfo(control, OBJID_CLIENT, &sb).value(), FALSE);
    EXPECT_LT(sb.rcScrollBar.left, sb.rcScrollBar.right);
    EXPECT_NE(UI::InvokeEnableScrollBar(control, SB_CTL, ESB_ENABLE_BOTH).value(), FALSE);
    EXPECT_NE(::IsWindowEnabled(control), FALSE);
    EXPECT_NE(UI::InvokeEnableScrollBar(view, SB_VERT, ESB_DISABLE_UP).value(), FALSE);
    ASSERT_NE(UI::InvokeGetScrollBarInfo(view, OBJID_VSCROLL, &sb).value(), FALSE);
    EXPECT_NE(sb.rgstate[1] & STATE_SYSTEM_UNAVAILABLE, 0U);
    EXPECT_EQ(sb.rgstate[5] & STATE_SYSTEM_UNAVAILABLE, 0U);
    ASSERT_NE(UI::InvokeGetScrollBarInfo(view, OBJID_HSCROLL, &sb).value(), FALSE);
    EXPECT_EQ(sb.rgstate[1] & STATE_SYSTEM_UNAVAILABLE, 0U);
    sb.cbSize = 0;
    EXPECT_EQ(UI::InvokeGetScrollBarInfo(control, OBJID_CLIENT, &sb).value(), FALSE);
    EXPECT_NE(UI::InvokeShowScrollBar(view, SB_BOTH, FALSE).value(), FALSE);
    EXPECT_EQ(::GetWindowLongW(view, GWL_STYLE) & (WS_VSCROLL | WS_HSCROLL), 0L);
    EXPECT_NE(UI::InvokeShowScrollBar(view, SB_VERT, TRUE).value(), FALSE);
    EXPECT_EQ(::GetWindowLongW(view, GWL_STYLE) & (WS_VSCROLL | WS_HSCROLL), WS_VSCROLL);
    constexpr int invalid = 0x58;
    EXPECT_EQ(UI::InvokeGetScrollPos(view, invalid).value(), 0);
    EXPECT_EQ(UI::InvokeSetScrollPos(view, invalid, 17, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeGetScrollRange(view, invalid, &first, &last).value(), FALSE);
    // The legacy setter can report success for an unsupported selector.
    EXPECT_NE(UI::InvokeSetScrollRange(view, invalid, 1, 7, FALSE).value(), FALSE);
    EXPECT_NE(UI::InvokeGetScrollRange(view, SB_VERT, &first, &last).value(), FALSE);
    EXPECT_EQ(first, 7);
    EXPECT_EQ(last, 65);
    EXPECT_NE(UI::InvokeGetScrollRange(view, SB_HORZ, &first, &last).value(), FALSE);
    EXPECT_EQ(first, 0);
    EXPECT_EQ(last, 65);
    ::SetLastError(ERROR_SUCCESS);
    const auto tooWide = UI::InvokeSetScrollRange(view, SB_VERT, INT_MIN, INT_MAX, FALSE).value();
    const auto rangeError = ::GetLastError();
    EXPECT_EQ(tooWide, FALSE);
    EXPECT_EQ(rangeError, ERROR_INVALID_SCROLLBAR_RANGE);
    EXPECT_EQ(UI::InvokeGetScrollPos(view, SB_VERT).value(), 13);
    EXPECT_EQ(UI::InvokeShowScrollBar(view, invalid, TRUE).value(), FALSE);
    EXPECT_EQ(UI::InvokeEnableScrollBar(view, invalid, ESB_ENABLE_BOTH).value(), FALSE);
    sb.cbSize = sizeof(sb);
    EXPECT_EQ(UI::InvokeGetScrollBarInfo(view, invalid, &sb).value(), FALSE);
    info.cbSize = sizeof(info);
    EXPECT_EQ(UI::InvokeGetScrollInfo(view, invalid, &info).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetScrollInfo(view, invalid, &info, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeSetScrollInfo(gone, SB_VERT, &info, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeGetScrollPos(gone, SB_VERT).value(), 0);
    EXPECT_EQ(UI::InvokeSetScrollPos(gone, SB_VERT, 90, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeGetScrollRange(gone, SB_HORZ, &first, &last).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetScrollRange(gone, SB_HORZ, 0, 200, TRUE).value(), FALSE);
    EXPECT_EQ(UI::InvokeEnableScrollBar(gone, SB_HORZ, ESB_DISABLE_BOTH).value(), FALSE);
    EXPECT_EQ(UI::InvokeShowScrollBar(gone, SB_HORZ, FALSE).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, CoordinatesPlacementAndHitTesting)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto child = controls.Add(kText, L"STATIC", L"near");
    ASSERT_NE(child, nullptr);
    const auto gone = controls.Expired();
    ASSERT_NE(gone, nullptr);
    ASSERT_NE(UI::InvokeMoveWindow(child, 15, 24, 96, 57, FALSE).value(), FALSE);
    RECT client{};
    ASSERT_NE(UI::InvokeGetClientRect(child, &client).value(), FALSE);
    EXPECT_EQ(client.left, 0L);
    EXPECT_EQ(client.top, 0L);
    EXPECT_EQ(client.right, 96L);
    EXPECT_EQ(client.bottom, 57L);
    POINT origin{0, 0};
    ASSERT_NE(UI::InvokeClientToScreen(parent, &origin).value(), FALSE);
    RECT screen{};
    ASSERT_NE(UI::InvokeGetWindowRect(child, &screen).value(), FALSE);
    EXPECT_EQ(screen.left, origin.x + 15);
    EXPECT_EQ(screen.top, origin.y + 24);
    EXPECT_EQ(screen.right - screen.left, 96L);
    EXPECT_EQ(screen.bottom - screen.top, 57L);
    POINT point{7, 13};
    const auto pair = UI::InvokeMapWindowPoints(child, parent, &point, 1U).value();
    EXPECT_EQ(LOWORD(pair), 15U);
    EXPECT_EQ(HIWORD(pair), 24U);
    EXPECT_EQ(point.x, 22L);
    EXPECT_EQ(point.y, 37L);
    std::array<POINT, 2> corners{ POINT{0, 0}, POINT{96, 57} };
    const auto delta = UI::InvokeMapWindowPoints(child, nullptr, corners.data(), 2U).value();
    EXPECT_EQ(static_cast<short>(LOWORD(delta)), screen.left);
    EXPECT_EQ(static_cast<short>(HIWORD(delta)), screen.top);
    EXPECT_EQ(corners[0].x, screen.left);
    EXPECT_EQ(corners[0].y, screen.top);
    EXPECT_EQ(corners[1].x, screen.right);
    EXPECT_EQ(corners[1].y, screen.bottom);
    POINT local{8, 23};
    EXPECT_NE(UI::InvokeClientToScreen(child, &local).value(), FALSE);
    EXPECT_EQ(local.x, screen.left + 8);
    EXPECT_EQ(local.y, screen.top + 23);
    EXPECT_NE(UI::InvokeScreenToClient(parent, &local).value(), FALSE);
    EXPECT_EQ(local.x, 23L);
    EXPECT_EQ(local.y, 47L);
    EXPECT_NE(UI::InvokeScreenToClient(child, &corners[1]).value(), FALSE);
    EXPECT_EQ(corners[1].x, 96L);
    EXPECT_EQ(corners[1].y, 57L);
    const POINT outside{ -7, -12 };
    EXPECT_EQ(UI::InvokeChildWindowFromPoint(parent, point).value(), child);
    EXPECT_EQ(UI::InvokeChildWindowFromPoint(parent, outside).value(), nullptr);
    EXPECT_EQ(UI::InvokeRealChildWindowFromPoint(parent, point).value(), child);
    EXPECT_EQ(UI::InvokeRealChildWindowFromPoint(parent, outside).value(), nullptr);
    EXPECT_EQ(UI::InvokeChildWindowFromPointEx(parent, point, CWP_ALL).value(), child);
    ASSERT_EQ(::EnableWindow(child, FALSE), FALSE);
    EXPECT_EQ(UI::InvokeChildWindowFromPointEx(parent, point, CWP_SKIPDISABLED).value(), parent);
    EXPECT_EQ(UI::InvokeChildWindowFromPointEx(parent, point, CWP_SKIPINVISIBLE).value(), child);
    EXPECT_EQ(UI::InvokeChildWindowFromPointEx(parent, outside, CWP_ALL).value(), nullptr);
    EXPECT_EQ(UI::InvokeChildWindowFromPointEx(parent, point, 0x80000000U).value(), child);
    EXPECT_NE(::EnableWindow(child, TRUE), FALSE);
    ASSERT_NE(UI::InvokeSetWindowPos(child, nullptr, 30, 40, 0, 0,
                                    SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE).value(), FALSE);
    ASSERT_NE(UI::InvokeSetWindowPos(child, HWND_TOP, 44, 0, 100, 64,
                                    SWP_NOMOVE | SWP_NOACTIVATE).value(), FALSE);
    ASSERT_NE(UI::InvokeGetWindowRect(child, &screen).value(), FALSE);
    EXPECT_EQ(screen.left, origin.x + 30);
    EXPECT_EQ(screen.top, origin.y + 40);
    EXPECT_EQ(screen.right - screen.left, 100L);
    EXPECT_EQ(screen.bottom - screen.top, 64L);
    ASSERT_NE(UI::InvokeMoveWindow(child, 5, 8, 78, 49, TRUE).value(), FALSE);
    ASSERT_NE(UI::InvokeGetClientRect(child, &client).value(), FALSE);
    EXPECT_EQ(client.right, 78L);
    EXPECT_EQ(client.bottom, 49L);

    ::SetLastError(ERROR_SUCCESS);
    const auto badRect = UI::InvokeGetClientRect(gone, &client).value();
    const auto badRectCode = ::GetLastError();
    EXPECT_EQ(badRect, FALSE);
    EXPECT_EQ(badRectCode, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeGetWindowRect(gone, &screen).value(), FALSE);
    EXPECT_EQ(UI::InvokeMoveWindow(gone, 0, 0, 12, 16, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetWindowPos(gone, nullptr, 0, 0, 50, 50, SWP_NOZORDER).value(), FALSE);
    EXPECT_EQ(UI::InvokeMapWindowPoints(gone, parent, &point, 1U).value(), 0);
    EXPECT_EQ(UI::InvokeClientToScreen(gone, &local).value(), FALSE);
    EXPECT_EQ(UI::InvokeScreenToClient(gone, &local).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, WindowIdentityStylesAndMetrics)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto child = controls.Add(kText, L"BUTTON", L"identity");
    ASSERT_NE(child, nullptr);
    const auto gone = controls.Expired();
    ASSERT_NE(gone, nullptr);
    const auto dpi = UI::InvokeGetDpiForWindow(parent).value();
    ASSERT_NE(dpi, 0U);
    EXPECT_EQ(UI::InvokeGetDpiForWindow(child).value(), dpi);
    EXPECT_EQ(UI::InvokeGetDpiForWindow(gone).value(), 0U);
    EXPECT_EQ(UI::InvokeGetLastActivePopup(parent).value(), parent);
    EXPECT_EQ(UI::InvokeGetLastActivePopup(child).value(), child);
    EXPECT_EQ(UI::InvokeGetLastActivePopup(gone).value(), nullptr);
    EXPECT_EQ(UI::InvokeIsWindowVisible(parent).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindowVisible(child).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindowVisible(gone).value(), FALSE);
    EXPECT_NE(::GetWindowLongW(child, GWL_STYLE) & WS_VISIBLE, 0L);

    WINDOWINFO wi{};
    wi.cbSize = sizeof(wi);
    ASSERT_NE(UI::InvokeGetWindowInfo(parent, &wi).value(), FALSE);
    EXPECT_NE(wi.dwStyle & WS_CAPTION, 0U);
    EXPECT_EQ(wi.dwStyle & WS_VISIBLE, 0U);
    ASSERT_NE(UI::InvokeGetWindowInfo(child, &wi).value(), FALSE);
    EXPECT_EQ(wi.dwStyle & kChild, kChild);
    EXPECT_EQ(wi.rcWindow.right - wi.rcWindow.left, 160L);
    EXPECT_EQ(wi.rcWindow.bottom - wi.rcWindow.top, 84L);
    EXPECT_EQ(UI::InvokeGetWindowInfo(gone, &wi).value(), FALSE);
    TITLEBARINFO title{};
    title.cbSize = sizeof(title);
    ASSERT_NE(UI::InvokeGetTitleBarInfo(parent, &title).value(), FALSE);
    EXPECT_GT(title.rcTitleBar.right, title.rcTitleBar.left);
    EXPECT_GT(title.rcTitleBar.bottom, title.rcTitleBar.top);
    title.cbSize = 0;
    EXPECT_EQ(UI::InvokeGetTitleBarInfo(parent, &title).value(), FALSE);
    title.cbSize = sizeof(title);
    EXPECT_EQ(UI::InvokeGetTitleBarInfo(gone, &title).value(), FALSE);

    WINDOWPLACEMENT current{};
    current.length = sizeof(current);
    ASSERT_NE(UI::InvokeGetWindowPlacement(parent, &current).value(), FALSE);
    EXPECT_EQ(current.showCmd, SW_SHOWNORMAL);
    EXPECT_EQ(current.rcNormalPosition.right - current.rcNormalPosition.left, 480L);
    EXPECT_EQ(current.rcNormalPosition.bottom - current.rcNormalPosition.top, 320L);
    current.showCmd = SW_HIDE;
    current.rcNormalPosition.right -= 5;
    current.rcNormalPosition.bottom -= 9;
    ASSERT_NE(UI::InvokeSetWindowPlacement(parent, &current).value(), FALSE);
    WINDOWPLACEMENT next{};
    next.length = sizeof(next);
    ASSERT_NE(UI::InvokeGetWindowPlacement(parent, &next).value(), FALSE);
    EXPECT_EQ(next.rcNormalPosition.right - next.rcNormalPosition.left, 475L);
    EXPECT_EQ(next.rcNormalPosition.bottom - next.rcNormalPosition.top, 311L);
    EXPECT_EQ(::IsWindowVisible(parent), FALSE);
    EXPECT_EQ(UI::InvokeGetWindowPlacement(gone, &current).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetWindowPlacement(gone, &current).value(), FALSE);

    ::GUITHREADINFO thread{};
    thread.cbSize = sizeof(thread);
    ASSERT_NE(UI::InvokeGetGUIThreadInfo(::GetCurrentThreadId(), &thread).value(), FALSE);
    EXPECT_EQ(thread.hwndActive, ::GetActiveWindow());
    EXPECT_EQ(thread.hwndFocus, ::GetFocus());
    EXPECT_EQ(thread.hwndCapture, ::GetCapture());
    thread.cbSize = 1U;
    ::SetLastError(ERROR_SUCCESS);
    const auto invalidSize = UI::InvokeGetGUIThreadInfo(::GetCurrentThreadId(), &thread).value();
    const auto badSize = ::GetLastError();
    EXPECT_EQ(invalidSize, FALSE);
    EXPECT_EQ(badSize, ERROR_INVALID_PARAMETER);
    thread.cbSize = sizeof(thread);
    EXPECT_EQ(UI::InvokeGetGUIThreadInfo(0xFFFFFFFFU, &thread).value(), FALSE);
}

namespace
{
struct Popup final
{
    HWND window;
    explicit Popup(DWORD extra = 0)
        : window(::CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | extra, L"STATIC", L"LocalPaintTest",
                                    WS_POPUP, -24000, -24000, 180, 110, nullptr, nullptr,
                                    ::GetModuleHandleW(nullptr), nullptr)) {}
    Popup(const Popup&) = delete;
    Popup& operator=(const Popup&) = delete;
    ~Popup()
    {
        if (window) EXPECT_NE(::DestroyWindow(window), FALSE);
    }
};

struct Region final
{
    HRGN handle;
    explicit Region(RECT rect)
        : handle(::CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom)) {}
    Region(const Region&) = delete;
    Region& operator=(const Region&) = delete;
    ~Region()
    {
        if (handle) EXPECT_NE(::DeleteObject(handle), FALSE);
    }
};

struct WindowDc final
{
    HWND window;
    HDC dc;
    WindowDc(HWND target, HDC acquired) : window(target), dc(acquired) {}
    WindowDc(const WindowDc&) = delete;
    WindowDc& operator=(const WindowDc&) = delete;
    ~WindowDc()
    {
        if (dc) EXPECT_EQ(::ReleaseDC(window, dc), 1);
    }
};

bool InteractiveStation()
{
    USEROBJECTFLAGS flags{};
    DWORD cb{};
    const auto ok = ::GetUserObjectInformationW(::GetProcessWindowStation(), UOI_FLAGS, &flags, sizeof(flags), &cb);
    EXPECT_NE(ok, FALSE);
    EXPECT_EQ(cb, sizeof(flags));
    return (flags.dwFlags & WSF_VISIBLE) != 0;
}

void ExpectBounds(RECT got, RECT want)
{
    EXPECT_EQ(got.left, want.left);
    EXPECT_EQ(got.right, want.right);
    EXPECT_EQ(got.top, want.top);
    EXPECT_EQ(got.bottom, want.bottom);
}
} // namespace

TEST(Func_Arguments_WindowControls, ValidateRedrawAndPaintRegions)
{
    Popup offscreen;
    const auto window = offscreen.window;
    ASSERT_NE(window, nullptr);
    EXPECT_EQ(UI::InvokeIsWindowVisible(window).value(), FALSE);
    ASSERT_NE(UI::InvokeSetWindowPos(window, HWND_BOTTOM, 0, 0, 0, 0,
                                    SWP_SHOWWINDOW | SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE).value(), FALSE);
    const bool interactive = InteractiveStation();
    EXPECT_NE(::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE, 0L);
    EXPECT_EQ(UI::InvokeIsWindowVisible(window).value() != FALSE, interactive);
    EXPECT_NE(::ValidateRect(window, nullptr), FALSE);
    constexpr RECT bounds{ 4, 7, 78, 63 };
    constexpr RECT all{ 0, 0, 180, 110 };
    Region patch(bounds);
    Region readback(RECT{});
    ASSERT_NE(patch.handle, nullptr);
    ASSERT_NE(readback.handle, nullptr);
    RECT rect{};
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRgn(window, readback.handle, FALSE).value(), NULLREGION);
    ASSERT_NE(UI::InvokeInvalidateRect(window, &bounds, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, &rect, FALSE).value() != FALSE, interactive);
    ExpectBounds(rect, interactive ? bounds : RECT{});
    ASSERT_EQ(UI::InvokeGetUpdateRgn(window, readback.handle, TRUE).value(), interactive ? SIMPLEREGION : NULLREGION);
    EXPECT_EQ(::EqualRgn(readback.handle, patch.handle) != FALSE, interactive);
    ASSERT_NE(UI::InvokeValidateRect(window, &bounds).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, &rect, FALSE).value(), FALSE);
    ASSERT_NE(UI::InvokeInvalidateRgn(window, patch.handle, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, TRUE).value() != FALSE, interactive);
    ASSERT_NE(UI::InvokeValidateRgn(window, patch.handle).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRgn(window, readback.handle, FALSE).value(), NULLREGION);
    ASSERT_NE(UI::InvokeInvalidateRect(window, nullptr, TRUE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, &rect, FALSE).value() != FALSE, interactive);
    RECT wholeClient{};
    ASSERT_EQ(::GetUpdateRect(window, &wholeClient, FALSE) != FALSE, interactive);
    ExpectBounds(rect, wholeClient);
    if (interactive) ExpectBounds(rect, all);
    else ExpectBounds(rect, RECT{});
    ASSERT_NE(UI::InvokeValidateRect(window, nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);

    EXPECT_NE(UI::InvokeRedrawWindow(window, &bounds, nullptr, RDW_INVALIDATE | RDW_NOERASE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRgn(window, readback.handle, FALSE).value(), interactive ? SIMPLEREGION : NULLREGION);
    EXPECT_EQ(::EqualRgn(readback.handle, patch.handle) != FALSE, interactive);
    EXPECT_NE(UI::InvokeRedrawWindow(window, nullptr, patch.handle, RDW_VALIDATE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);

    // BeginPaint can clip an off-screen popup to an empty visible region even
    // when GetUpdateRect reports a full client invalidation. Replay the same
    // invalidation after a direct SDK paint cycle and compare all four edges.
    ASSERT_NE(::InvalidateRgn(window, nullptr, TRUE), FALSE);
    PAINTSTRUCT referencePaint{};
    const auto referenceDc = ::BeginPaint(window, &referencePaint);
    ASSERT_NE(referenceDc, nullptr);
    EXPECT_EQ(referencePaint.hdc, referenceDc);
    EXPECT_EQ(::WindowFromDC(referenceDc), window);
    EXPECT_NE(::EndPaint(window, &referencePaint), FALSE);
    EXPECT_EQ(::GetUpdateRect(window, nullptr, FALSE), FALSE);
    if (::IsRectEmpty(&referencePaint.rcPaint))
        ExpectBounds(referencePaint.rcPaint, RECT{});
    else
        ExpectBounds(referencePaint.rcPaint, all);
    ASSERT_NE(UI::InvokeInvalidateRgn(window, nullptr, TRUE).value(), FALSE);
    PAINTSTRUCT paint{};
    const auto first = UI::InvokeBeginPaint(window, &paint).value();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first, paint.hdc);
    EXPECT_EQ(::WindowFromDC(first), window);
    ExpectBounds(paint.rcPaint, referencePaint.rcPaint);
    EXPECT_NE(UI::InvokeEndPaint(window, &paint).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);
    PAINTSTRUCT empty{};
    const auto second = UI::InvokeBeginPaint(window, &empty).value();
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second, empty.hdc);
    EXPECT_NE(::IsRectEmpty(&empty.rcPaint), FALSE);
    EXPECT_NE(UI::InvokeEndPaint(window, &empty).value(), FALSE);
    ASSERT_NE(UI::InvokeInvalidateRgn(window, patch.handle, FALSE).value(), FALSE);
    ASSERT_NE(UI::InvokeValidateRgn(window, nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);
    EXPECT_NE(UI::InvokeUpdateWindow(window).value(), FALSE);
    ASSERT_NE(UI::InvokeInvalidateRect(window, &bounds, FALSE).value(), FALSE);
    EXPECT_NE(UI::InvokeUpdateWindow(window).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(window, nullptr, FALSE).value(), FALSE);

    Controls controls;
    const auto expired = controls.Expired();
    ASSERT_NE(expired, nullptr);
    PAINTSTRUCT invalid{};
    ::SetLastError(0U);
    const auto result = UI::InvokeBeginPaint(expired, &invalid).value();
    const auto error = ::GetLastError();
    EXPECT_EQ(result, nullptr);
    EXPECT_EQ(error, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeGetUpdateRect(expired, &rect, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetUpdateRgn(expired, readback.handle, FALSE).value(), ERROR);
    EXPECT_EQ(UI::InvokeValidateRect(expired, &bounds).value(), FALSE);
    ::SetLastError(0U);
    const auto staleRect = UI::InvokeInvalidateRect(expired, &bounds, FALSE).value();
    const auto staleCode = ::GetLastError();
    EXPECT_EQ(staleRect, TRUE);
    EXPECT_EQ(staleCode, ERROR_INVALID_WINDOW_HANDLE);
    EXPECT_EQ(UI::InvokeValidateRgn(expired, patch.handle).value(), FALSE);
    EXPECT_EQ(UI::InvokeInvalidateRgn(expired, patch.handle, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeUpdateWindow(expired).value(), FALSE);
    EXPECT_EQ(UI::InvokeRedrawWindow(expired, &bounds, nullptr, RDW_VALIDATE).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, DeviceContextsAndClipping)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto child = controls.Add(kText, L"STATIC", L"local dc");
    ASSERT_NE(child, nullptr);
    const auto expired = controls.Expired();
    ASSERT_NE(expired, nullptr);
    WindowDc screen(nullptr, UI::InvokeGetDC(nullptr).value());
    ASSERT_NE(screen.dc, nullptr);
    EXPECT_EQ(::GetObjectType(screen.dc), OBJ_DC);
    ASSERT_EQ(UI::InvokeReleaseDC(nullptr, screen.dc).value(), 1);
    screen.dc = nullptr;
    WindowDc first(parent, UI::InvokeGetDC(parent).value());
    WindowDc second(child, UI::InvokeGetDC(child).value());
    ASSERT_NE(first.dc, nullptr);
    ASSERT_NE(second.dc, nullptr);
    EXPECT_NE(first.dc, second.dc);
    EXPECT_EQ(UI::InvokeWindowFromDC(first.dc).value(), parent);
    EXPECT_EQ(UI::InvokeWindowFromDC(second.dc).value(), child);
    EXPECT_EQ(UI::InvokeWindowFromDC(nullptr).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetDC(expired).value(), nullptr);
    EXPECT_EQ(UI::InvokeReleaseDC(child, nullptr).value(), 0);
    ASSERT_EQ(UI::InvokeReleaseDC(parent, first.dc).value(), 1);
    first.dc = nullptr;
    ASSERT_EQ(UI::InvokeReleaseDC(child, second.dc).value(), 1);
    second.dc = nullptr;

    WindowDc desktop(nullptr, UI::InvokeGetDCEx(nullptr, nullptr, DCX_CACHE | DCX_WINDOW).value());
    ASSERT_NE(desktop.dc, nullptr);
    EXPECT_EQ(::GetObjectType(desktop.dc), OBJ_DC);
    WindowDc client(child, UI::InvokeGetDCEx(child, nullptr, DCX_CACHE).value());
    ASSERT_NE(client.dc, nullptr);
    EXPECT_EQ(::WindowFromDC(client.dc), child);
    Region clip(RECT{ 2, 3, 12, 14 });
    ASSERT_NE(clip.handle, nullptr);
    WindowDc clipped(parent, UI::InvokeGetDCEx(parent, clip.handle,
                                               DCX_CACHE | DCX_WINDOW | DCX_INTERSECTRGN).value());
    ASSERT_NE(clipped.dc, nullptr);
    clip.handle = nullptr; // The DC now owns the region.
    EXPECT_EQ(::WindowFromDC(clipped.dc), parent);
    EXPECT_EQ(UI::InvokeGetDCEx(expired, nullptr, DCX_CACHE).value(), nullptr);
    EXPECT_EQ(UI::InvokeExcludeUpdateRgn(client.dc, child).value(), NULLREGION);
    EXPECT_EQ(UI::InvokeExcludeUpdateRgn(clipped.dc, parent).value(), NULLREGION);
    EXPECT_EQ(UI::InvokeExcludeUpdateRgn(nullptr, child).value(), ERROR);
    EXPECT_EQ(UI::InvokeExcludeUpdateRgn(client.dc, expired).value(), ERROR);
}

TEST(Func_Arguments_WindowControls, WindowRegionOwnershipAndBounds)
{
    Controls controls;
    const auto child = controls.Add(kText, L"STATIC", L"region");
    ASSERT_NE(child, nullptr);
    const auto expired = controls.Expired();
    ASSERT_NE(expired, nullptr);
    const RECT patch{5, 6, 90, 62};
    Region destination(RECT{});
    Region input(patch);
    Region expected(patch);
    ASSERT_NE(destination.handle, nullptr);
    ASSERT_NE(input.handle, nullptr);
    ASSERT_NE(expected.handle, nullptr);
    RECT box{};
    EXPECT_EQ(UI::InvokeGetWindowRgn(child, destination.handle).value(), ERROR);
    ASSERT_NE(UI::InvokeSetWindowRgn(child, input.handle, FALSE).value(), 0);
    input.handle = nullptr;
    ASSERT_EQ(UI::InvokeGetWindowRgn(child, destination.handle).value(), SIMPLEREGION);
    EXPECT_NE(::EqualRgn(destination.handle, expected.handle), FALSE);
    ASSERT_EQ(UI::InvokeGetWindowRgnBox(child, &box).value(), SIMPLEREGION);
    ExpectBounds(box, patch);
    ASSERT_NE(UI::InvokeSetWindowRgn(child, nullptr, TRUE).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowRgn(child, destination.handle).value(), ERROR);
    EXPECT_EQ(UI::InvokeGetWindowRgnBox(child, &box).value(), ERROR);
    EXPECT_EQ(UI::InvokeSetWindowRgn(expired, expected.handle, FALSE).value(), 0);
    EXPECT_EQ(UI::InvokeGetWindowRgn(expired, destination.handle).value(), ERROR);
    EXPECT_EQ(UI::InvokeGetWindowRgnBox(expired, &box).value(), ERROR);
}

TEST(Func_Arguments_WindowControls, LayeredOpacityColorAndOptionalOutputs)
{
    Popup layered(WS_EX_LAYERED);
    Popup regular;
    const auto window = layered.window;
    ASSERT_NE(window, nullptr);
    ASSERT_NE(regular.window, nullptr);
    COLORREF key = 0U;
    DWORD flags = 0U;
    BYTE opacity = 0U;
    constexpr std::uint32_t color = RGB(39, 110, 206);
    constexpr std::uint32_t other = RGB(19, 105, 81);
    EXPECT_EQ(UI::InvokeGetLayeredWindowAttributes(regular.window, &key, &opacity, &flags).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetLayeredWindowAttributes(regular.window, color, 201U, LWA_ALPHA).value(), FALSE);
    if (!InteractiveStation())
    {
        ::SetLastError(ERROR_SUCCESS);
        const auto alphaResult = UI::InvokeSetLayeredWindowAttributes(window, color, 99U, LWA_ALPHA).value();
        const auto alphaError = ::GetLastError();
        EXPECT_EQ(alphaResult, FALSE);
        EXPECT_EQ(alphaError, ERROR_GEN_FAILURE);
        EXPECT_EQ(UI::InvokeGetLayeredWindowAttributes(window, nullptr, &opacity, &flags).value(), FALSE);
        ::SetLastError(ERROR_SUCCESS);
        const auto keyResult = UI::InvokeSetLayeredWindowAttributes(window, other, 30U, LWA_COLORKEY).value();
        const auto keyError = ::GetLastError();
        EXPECT_EQ(keyResult, FALSE);
        EXPECT_EQ(keyError, ERROR_GEN_FAILURE);
        EXPECT_EQ(UI::InvokeGetLayeredWindowAttributes(window, &key, nullptr, nullptr).value(), FALSE);
        ::SetLastError(ERROR_SUCCESS);
        const auto invalidMask = UI::InvokeSetLayeredWindowAttributes(window, other, 32U, 0x4000U).value();
        const auto maskError = ::GetLastError();
        EXPECT_EQ(invalidMask, FALSE);
        EXPECT_EQ(maskError, ERROR_INVALID_PARAMETER);
        EXPECT_EQ(UI::InvokeGetLayeredWindowAttributes(window, &key, &opacity, &flags).value(), FALSE);
        return;
    }
    ASSERT_NE(UI::InvokeSetLayeredWindowAttributes(window, color, 99U, LWA_ALPHA).value(), FALSE);
    ASSERT_NE(UI::InvokeGetLayeredWindowAttributes(window, nullptr, &opacity, &flags).value(), FALSE);
    EXPECT_EQ(opacity, 99U);
    EXPECT_EQ(flags, LWA_ALPHA);
    ASSERT_NE(UI::InvokeSetLayeredWindowAttributes(window, color, 99U, LWA_COLORKEY).value(), FALSE);
    ASSERT_NE(UI::InvokeGetLayeredWindowAttributes(window, &key, nullptr, nullptr).value(), FALSE);
    EXPECT_EQ(key, color);
    ASSERT_NE(UI::InvokeSetLayeredWindowAttributes(window, other, 210U, LWA_ALPHA | LWA_COLORKEY).value(), FALSE);
    ASSERT_NE(UI::InvokeGetLayeredWindowAttributes(window, &key, &opacity, &flags).value(), FALSE);
    EXPECT_EQ(key, other);
    EXPECT_EQ(opacity, 210U);
    EXPECT_EQ(flags, LWA_ALPHA | LWA_COLORKEY);
    ::SetLastError(0U);
    const auto invalid = UI::InvokeSetLayeredWindowAttributes(window, color, 32U, 0x4000U).value();
    const auto error = ::GetLastError();
    EXPECT_EQ(invalid, FALSE);
    EXPECT_EQ(error, ERROR_INVALID_PARAMETER);
    ASSERT_NE(UI::InvokeGetLayeredWindowAttributes(window, &key, &opacity, &flags).value(), FALSE);
    EXPECT_EQ(key, other);
    EXPECT_EQ(opacity, 210U);
    EXPECT_EQ(flags, LWA_ALPHA | LWA_COLORKEY);
}

TEST(Func_Arguments_WindowControls, OptionalNamesHandlesAndBounds)
{
    Controls controls;
    const auto parent = controls.parent;
    ASSERT_NE(parent, nullptr);
    const auto gone = controls.Expired();
    ASSERT_NE(gone, nullptr);
    const auto a = UI::InvokeCreateWindowExA(WS_EX_TOOLWINDOW, "STATIC", nullptr, WS_POPUP,
                                              0, 0, 24, 24, nullptr, nullptr, nullptr, nullptr).value();
    const auto w = UI::InvokeCreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", nullptr, WS_POPUP,
                                              0, 0, 24, 24, nullptr, nullptr, nullptr, nullptr).value();
    EXPECT_NE(a, nullptr);
    EXPECT_NE(w, nullptr);
    if (a)
    {
        EXPECT_EQ(::GetWindowTextLengthA(a), 0);
        EXPECT_NE(::DestroyWindow(a), FALSE);
    }
    if (w)
    {
        EXPECT_EQ(::GetWindowTextLengthW(w), 0);
        EXPECT_NE(::DestroyWindow(w), FALSE);
    }
    EXPECT_EQ(UI::InvokeGetDlgItem(nullptr, kMissing).value(), nullptr);
    EXPECT_EQ(UI::InvokeIsWindow(nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeEnableWindow(gone, TRUE).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsWindowEnabled(gone).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetTopWindow(gone).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetNextDlgGroupItem(parent, nullptr, FALSE).value(), parent);
    EXPECT_EQ(UI::InvokeGetNextDlgTabItem(gone, nullptr, FALSE).value(), nullptr);
    EXPECT_EQ(UI::InvokeGetNextDlgGroupItem(gone, nullptr, FALSE).value(), nullptr);
    const auto button = controls.Add(kText, L"BUTTON", L"check", kChild | WS_GROUP | BS_3STATE);
    ASSERT_NE(button, nullptr);
    EXPECT_EQ(UI::InvokeGetNextDlgGroupItem(parent, nullptr, FALSE).value(), button);
    EXPECT_NE(UI::InvokeCheckDlgButton(parent, kText, 0x37U).value(), FALSE);
    EXPECT_EQ(UI::InvokeIsDlgButtonChecked(parent, kText).value(), BST_INDETERMINATE);
    EXPECT_EQ(UI::InvokeCheckRadioButton(gone, kText, kOther, kOther).value(), FALSE);
    EXPECT_NE(UI::InvokeSetPropA(button, "LocalNullValue", nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetPropW(button, L"LocalNullValue").value(), nullptr);
    EXPECT_EQ(UI::InvokeRemovePropA(button, "LocalNullValue").value(), nullptr);
    EXPECT_NE(UI::InvokeSetPropW(button, L"LocalNullValue", nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetPropA(button, "LocalNullValue").value(), nullptr);
    EXPECT_EQ(UI::InvokeRemovePropW(button, L"LocalNullValue").value(), nullptr);
    POINT origin{0, 0};
    ASSERT_NE(::ClientToScreen(parent, &origin), FALSE);
    POINT point = origin;
    const auto delta = UI::InvokeMapWindowPoints(nullptr, parent, &point, 1U).value();
    EXPECT_EQ(static_cast<short>(LOWORD(delta)), -origin.x);
    EXPECT_EQ(static_cast<short>(HIWORD(delta)), -origin.y);
    EXPECT_EQ(point.x, 0L);
    EXPECT_EQ(point.y, 0L);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(nullptr).value(), -1);
    MenuOwner owner(::CreatePopupMenu());
    const auto menu = owner.handle;
    ASSERT_NE(menu, nullptr);
    ASSERT_NE(UI::InvokeAppendMenuA(menu, MF_SEPARATOR, 0U, nullptr).value(), FALSE);
    ASSERT_NE(UI::InvokeAppendMenuW(menu, MF_SEPARATOR, 0U, nullptr).value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuA(menu, 1U, MF_BYPOSITION | MF_SEPARATOR, 0U, nullptr).value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuW(menu, 3U, MF_BYPOSITION | MF_SEPARATOR, 0U, nullptr).value(), FALSE);
    ASSERT_NE(UI::InvokeModifyMenuA(menu, 1U, MF_BYPOSITION | MF_STRING, 321U, nullptr).value(), FALSE);
    ASSERT_NE(UI::InvokeModifyMenuW(menu, 3U, MF_BYPOSITION | MF_STRING, 322U, nullptr).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(menu).value(), 4);
    for (unsigned i = 0; i < 4; ++i)
    {
        MENUITEMINFOW item{};
        item.cbSize = sizeof(item);
        item.fMask = MIIM_FTYPE;
        ASSERT_NE(::GetMenuItemInfoW(menu, i, TRUE, &item), FALSE);
        EXPECT_NE(item.fType & MFT_SEPARATOR, 0U);
    }
    RECT rect{};
    EXPECT_EQ(UI::InvokeGetMenuItemRect(nullptr, menu, 99U, &rect).value(), FALSE);
    const auto systemPopup = ::GetSystemMenu(parent, FALSE);
    ASSERT_NE(systemPopup, nullptr);
    MENUBARINFO bar{};
    bar.cbSize = sizeof(bar);
    ASSERT_NE(UI::InvokeGetMenuBarInfo(parent, OBJID_SYSMENU, 0, &bar).value(), FALSE);
    ASSERT_NE(bar.hMenu, nullptr);
    EXPECT_NE(::IsMenu(bar.hMenu), FALSE);
    EXPECT_EQ(::GetSubMenu(bar.hMenu, 0), systemPopup);
    EXPECT_EQ(UI::InvokeGetMenuBarInfo(parent, 0x71, 0, &bar).value(), FALSE);
}

TEST(Func_Arguments_WindowControls, MenuFlagValidationAndEmptyLabels)
{
    MenuOwner owner(::CreatePopupMenu());
    const auto menu = owner.handle;
    ASSERT_NE(menu, nullptr);
    constexpr UINT unknown = 0x80000000U;
    // Exercise an unassigned flag separately from a missing menu or item.
    ASSERT_NE(UI::InvokeAppendMenuA(menu, unknown | MF_STRING, 41U, "Red").value(), FALSE);
    ASSERT_NE(UI::InvokeAppendMenuW(menu, unknown | MF_STRING, 42U, L"Blue").value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuA(menu, 41U, unknown | MF_BYCOMMAND, 43U, "Green").value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuW(menu, 0U, unknown | MF_BYPOSITION, 44U, L"Grey").value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 0).value(), 44U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 1).value(), 43U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 2).value(), 41U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 3).value(), 42U);
    ASSERT_NE(UI::InvokeModifyMenuW(menu, 41U, unknown | MF_BYCOMMAND, 51U, L"First").value(), FALSE);
    ASSERT_NE(UI::InvokeModifyMenuA(menu, 3U, unknown | MF_BYPOSITION, 52U, "Second").value(), FALSE);
    std::array<char, 8> labelA{};
    std::array<wchar_t, 8> labelW{};
    EXPECT_EQ(UI::InvokeGetMenuStringA(menu, 51U, labelA.data(), 8, unknown | MF_BYCOMMAND).value(), 5);
    EXPECT_EQ(UI::InvokeGetMenuStringW(menu, 3U, labelW.data(), 8, unknown | MF_BYPOSITION).value(), 6);
    EXPECT_STREQ(labelA.data(), "First");
    EXPECT_STREQ(labelW.data(), L"Second");
    ::SetLastError(ERROR_SUCCESS);
    const auto rejected = UI::InvokeGetMenuStringA(menu, 740U, labelA.data(), 8, MF_BYCOMMAND).value();
    const auto lookupError = ::GetLastError();
    EXPECT_EQ(rejected, 0);
    EXPECT_EQ(lookupError, ERROR_MENU_ITEM_NOT_FOUND);
    ::SetLastError(ERROR_SUCCESS);
    const auto rejectedWide = UI::InvokeGetMenuStringW(menu, 740U, labelW.data(), 8, MF_BYCOMMAND).value();
    const auto lookupErrorWide = ::GetLastError();
    EXPECT_EQ(rejectedWide, 0);
    EXPECT_EQ(lookupErrorWide, ERROR_MENU_ITEM_NOT_FOUND);
    ::SetLastError(0U);
    const auto invalidCheck = UI::InvokeCheckMenuItem(menu, 43U, MF_CHECKED | unknown).value();
    const auto checkError = ::GetLastError();
    EXPECT_EQ(invalidCheck, kNoMenuItem);
    EXPECT_EQ(checkError, ERROR_INVALID_FLAGS);
    EXPECT_EQ(UI::InvokeGetMenuState(menu, 43U, unknown).value(), kNoMenuItem);
    EXPECT_EQ(UI::InvokeGetMenuState(menu, 43U, MF_BYCOMMAND).value(), 0U);
    ::SetLastError(0U);
    const auto invalidEnable = UI::InvokeEnableMenuItem(menu, 43U, MF_GRAYED | unknown).value();
    const auto enableError = ::GetLastError();
    EXPECT_EQ(invalidEnable, -1);
    EXPECT_EQ(enableError, ERROR_INVALID_FLAGS);
    EXPECT_EQ(UI::InvokeGetMenuState(menu, 43U, MF_BYCOMMAND).value(), 0U);
    ASSERT_EQ(UI::InvokeEnableMenuItem(menu, 43U, MF_GRAYED).value(), MF_ENABLED);
    EXPECT_NE(ValidMenuState(UI::InvokeGetMenuState(menu, 43U, MF_BYCOMMAND).value()) & MF_GRAYED, 0U);
    EXPECT_NE(UI::InvokeSetMenuDefaultItem(menu, 43U, FALSE).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, FALSE, 0U).value(), kNoMenuItem);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, FALSE, GMDI_USEDISABLED).value(), 43U);
    EXPECT_EQ(UI::InvokeGetMenuDefaultItem(menu, TRUE, GMDI_USEDISABLED | unknown).value(), 1U);
    EXPECT_NE(UI::InvokeCheckMenuRadioItem(menu, 0U, 3U, 3U, MF_BYPOSITION | unknown).value(), FALSE);
    EXPECT_NE(ValidMenuState(UI::InvokeGetMenuState(menu, 52U, MF_BYCOMMAND).value()) & MF_CHECKED, 0U);
    EXPECT_EQ(ValidMenuState(UI::InvokeGetMenuState(menu, 43U, MF_BYCOMMAND).value()) & MF_CHECKED, 0U);

    MENUINFO info{};
    info.cbSize = sizeof(info);
    info.fMask = 0x00100000U;
    EXPECT_EQ(UI::InvokeGetMenuInfo(menu, &info).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuInfo(menu, &info).value(), FALSE);
    MENUITEMINFOA a{};
    MENUITEMINFOW w{};
    a.cbSize = sizeof(a);
    w.cbSize = sizeof(w);
    // MIIM_TYPE is incompatible with MIIM_STRING. The structure is full-size
    // and on a valid item so that just the combination is under test.
    a.fMask = w.fMask = MIIM_TYPE | MIIM_STRING;
    EXPECT_EQ(UI::InvokeGetMenuItemInfoA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemInfoW(menu, 0U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuItemInfoA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeSetMenuItemInfoW(menu, 0U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeInsertMenuItemA(menu, 0U, TRUE, &a).value(), FALSE);
    EXPECT_EQ(UI::InvokeInsertMenuItemW(menu, 0U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(menu).value(), 4);
    a.fMask = w.fMask = MIIM_ID | MIIM_DATA;
    a.wID = 901U;
    w.wID = 902U;
    a.dwItemData = 123U;
    w.dwItemData = 678U;
    ASSERT_NE(UI::InvokeInsertMenuItemA(menu, 4U, TRUE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeInsertMenuItemW(menu, 5U, TRUE, &w).value(), FALSE);
    a.dwItemData = w.dwItemData = 0;
    ASSERT_NE(UI::InvokeGetMenuItemInfoA(menu, 5U, TRUE, &a).value(), FALSE);
    ASSERT_NE(UI::InvokeGetMenuItemInfoW(menu, 4U, TRUE, &w).value(), FALSE);
    EXPECT_EQ(a.dwItemData, 678U);
    EXPECT_EQ(w.dwItemData, 123U);
    EXPECT_EQ(a.wID, 902U);
    EXPECT_EQ(w.wID, 901U);
    ::SetLastError(0U);
    const auto badRemove = UI::InvokeRemoveMenu(menu, 4U, MF_BYPOSITION | unknown).value();
    const auto removeError = ::GetLastError();
    EXPECT_EQ(badRemove, FALSE);
    EXPECT_EQ(removeError, ERROR_INVALID_FLAGS);
    ::SetLastError(0U);
    const auto badDelete = UI::InvokeDeleteMenu(menu, 902U, MF_BYCOMMAND | unknown).value();
    const auto deleteError = ::GetLastError();
    EXPECT_EQ(badDelete, FALSE);
    EXPECT_EQ(deleteError, ERROR_INVALID_FLAGS);
    EXPECT_EQ(UI::InvokeGetMenuItemCount(menu).value(), 6);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 4).value(), 901U);
    EXPECT_EQ(UI::InvokeGetMenuItemID(menu, 5).value(), 902U);
}

TEST(Func_Arguments_WindowControls, StructureAndSelectorBoundaries)
{
    Controls controls;
    const auto parent = controls.parent;
    const auto child = controls.Add(kText, L"BUTTON", L"text", kChild | BS_CHECKBOX);
    ASSERT_NE(child, nullptr);
    constexpr UINT unusedMessage = WM_APP + 0x23U;
    EXPECT_EQ(UI::InvokeSendMessageA(child, unusedMessage, 5U, 7).value(), 0);
    EXPECT_EQ(UI::InvokeSendMessageW(child, unusedMessage, 9U, 11).value(), 0);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageA(parent, kText, unusedMessage, 5U, 7).value(), 0);
    EXPECT_EQ(UI::InvokeSendDlgItemMessageW(parent, kText, unusedMessage, 9U, 11).value(), 0);
    WINDOWINFO wi{};
    wi.cbSize = 1U;
    // Always provide a full backing object, even for a bad declared size.
    ASSERT_NE(UI::InvokeGetWindowInfo(child, &wi).value(), FALSE);
    EXPECT_EQ(wi.dwStyle & kChild, kChild);
    EXPECT_EQ(wi.rcWindow.right - wi.rcWindow.left, 160L);
    WINDOWPLACEMENT placement{};
    placement.length = 1U;
    ASSERT_NE(UI::InvokeGetWindowPlacement(parent, &placement).value(), FALSE);
    EXPECT_EQ(placement.rcNormalPosition.right - placement.rcNormalPosition.left, 480L);
    placement.length = sizeof(placement);
    ASSERT_NE(UI::InvokeGetWindowPlacement(parent, &placement).value(), FALSE);
    placement.showCmd = SW_HIDE;
    placement.length = 1U;
    EXPECT_EQ(UI::InvokeSetWindowPlacement(parent, &placement).value(), FALSE);
    EXPECT_EQ(::IsWindowVisible(parent), FALSE);
    SCROLLINFO scroll{};
    scroll.cbSize = sizeof(scroll);
    scroll.fMask = SIF_POS | 0x40000000U;
    scroll.nPos = 42;
    const auto view = controls.Add(kOther, L"STATIC", L"", kChild | WS_VSCROLL);
    ASSERT_NE(view, nullptr);
    ASSERT_NE(::SetScrollRange(view, SB_VERT, 0, 200, FALSE), FALSE);
    EXPECT_EQ(UI::InvokeSetScrollInfo(view, SB_VERT, &scroll, FALSE).value(), 42);
    scroll.nPos = -1;
    CheckScrollQuery(view, scroll, 42);
    EXPECT_EQ(UI::InvokeGetScrollPos(view, SB_VERT).value(), 42);
    EXPECT_EQ(UI::InvokeEnableScrollBar(view, SB_VERT, 0x40000000U).value(), FALSE);
    const auto style = ::GetWindowLongW(view, GWL_STYLE);
    EXPECT_NE(style & WS_VSCROLL, 0L);
    EXPECT_NE(UI::InvokeShowScrollBar(view, SB_HORZ, TRUE).value(), FALSE);
    EXPECT_NE(::GetWindowLongW(view, GWL_STYLE) & WS_HSCROLL, 0L);
    ::SetLastError(0U);
    const auto invalidPosition = UI::InvokeSetWindowPos(child, view, 12, 22, 108, 54, SWP_NOACTIVATE | 0x40000000U).value();
    const auto positionError = ::GetLastError();
    EXPECT_EQ(invalidPosition, FALSE);
    EXPECT_EQ(positionError, ERROR_INVALID_FLAGS);
    RECT original{};
    ASSERT_NE(::GetWindowRect(child, &original), FALSE);
    EXPECT_EQ(original.right - original.left, 160L);
    EXPECT_EQ(original.bottom - original.top, 84L);
    ASSERT_NE(UI::InvokeSetWindowPos(child, view, 12, 22, 108, 54, SWP_NOACTIVATE).value(), FALSE);
    RECT rect{};
    ASSERT_NE(::GetWindowRect(child, &rect), FALSE);
    EXPECT_EQ(rect.right - rect.left, 108L);
    EXPECT_EQ(rect.bottom - rect.top, 54L);
    EXPECT_EQ(::GetWindow(view, GW_HWNDNEXT), child);
}

TEST(Func_Arguments_ProcessLayout, DefaultForNewWindows)
{
    namespace LayoutApi = CbNt::Layers::User32;
    OwnedLayout scope;
    ASSERT_TRUE(scope.valid);
    std::uint32_t current = 0xFFFFFFFFU;
    ASSERT_NE(LayoutApi::InvokeSetProcessDefaultLayout(0U).value(), FALSE);
    ASSERT_NE(LayoutApi::InvokeGetProcessDefaultLayout(&current).value(), FALSE);
    EXPECT_EQ(current, 0U);
    const auto instance = ::GetModuleHandleW(nullptr);
    struct HiddenWindow final
    {
        HWND window;
        explicit HiddenWindow(HINSTANCE module)
            : window(::CreateWindowExW(0U, L"STATIC", L"Layout", WS_OVERLAPPEDWINDOW,
                                       0, 0, 210, 160, nullptr, nullptr, module, nullptr)) {}
        HiddenWindow(const HiddenWindow&) = delete;
        HiddenWindow& operator=(const HiddenWindow&) = delete;
        ~HiddenWindow() { if (window) EXPECT_NE(::DestroyWindow(window), FALSE); }
        [[nodiscard]] bool Mirrored() const
        {
            return (::GetWindowLongW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
        }
    };
    const HiddenWindow left(instance);
    ASSERT_NE(left.window, nullptr);
    EXPECT_FALSE(left.Mirrored());

    ASSERT_NE(LayoutApi::InvokeSetProcessDefaultLayout(LAYOUT_RTL).value(), FALSE);
    ASSERT_NE(LayoutApi::InvokeGetProcessDefaultLayout(&current).value(), FALSE);
    EXPECT_EQ(current, static_cast<std::uint32_t>(LAYOUT_RTL));
    const HiddenWindow right(instance);
    ASSERT_NE(right.window, nullptr);
    EXPECT_TRUE(right.Mirrored());
    EXPECT_FALSE(left.Mirrored());
    ::SetLastError(ERROR_SUCCESS);
    const auto badFlags = LayoutApi::InvokeSetProcessDefaultLayout(0x80000000U).value();
    const auto flagError = ::GetLastError();
    EXPECT_EQ(badFlags, FALSE);
    EXPECT_EQ(flagError, ERROR_INVALID_PARAMETER);
    current = 0U;
    ASSERT_NE(LayoutApi::InvokeGetProcessDefaultLayout(&current).value(), FALSE);
    EXPECT_EQ(current, static_cast<std::uint32_t>(LAYOUT_RTL));
    ::SetLastError(0U);
    const auto rejected = LayoutApi::InvokeGetProcessDefaultLayout(nullptr).value();
    const auto error = ::GetLastError();
    EXPECT_EQ(rejected, FALSE);
    EXPECT_EQ(error, ERROR_NOACCESS);
}
