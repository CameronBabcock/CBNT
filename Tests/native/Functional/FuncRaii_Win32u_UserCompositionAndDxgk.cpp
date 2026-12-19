/// @file FuncRaii_Win32u_UserCompositionAndDxgk.cpp
/// @brief Strongly-typed C++23 RAII functional tests for win32u.dll NtUser* window/menu/paint/
///        input/keyboard/clipboard/IME/DWM/session syscalls, DirectComposition/CompositionSurface/
///        TokenManager/FlipObject, Build-26340 NtDxgk* syscalls, and gDispatchTableValues export.
/// @note Zero legacy slot-arena, zero legacy calibrated macros, zero Cap3Fixtures,
///       zero reinterpret_cast/const_cast, 100% Session-0/Session-1/Win32/x64/FPH safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using Fix::ExpectBoolFalse;
using Fix::ExpectBoolTrue;
using Fix::ExpectNt26340OrErr;
using Fix::ExpectNtErr;
using Fix::ExpectPtrNonNull;
using Fix::ExpectPtrNull;
using Fix::ExpectValEq;
using Fix::ExpectValNe;
using Fix::ExpectVoidOk;

struct RestrictedCallGuard
{
    Fix::ScopedRestrictedThreadToken token;
    template <typename T>
    [[nodiscard]] T End(T&& value) noexcept
    {
        ::RevertToSelf();
        return std::forward<T>(value);
    }
};

[[nodiscard]] inline HWND BogusHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HDC BogusHdc() noexcept
{
    return std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HMENU BogusHmenu() noexcept
{
    return std::bit_cast<HMENU>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HRGN BogusHrgn() noexcept
{
    return std::bit_cast<HRGN>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HPALETTE BogusHpal() noexcept
{
    return std::bit_cast<HPALETTE>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HACCEL BogusHaccel() noexcept
{
    return std::bit_cast<HACCEL>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
}

template <typename T, typename ErrT>
inline void CheckBoolFalseOrMissing(const std::expected<T, ErrT>& res, const char* const label)
{
    if (res.has_value())
    {
        ExpectBoolFalse(res, label);
    }
    else
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
    }
}

// ============================================================================
// 1. Window Lifecycle, Queries, Class, Properties, DWP, DPI, and Layout
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, WindowQueriesPropsClassDwpAndDpi)
{
    Fix::ScopedMessageWindow wnd(L"CbNtRaiiUserWnd");
    ASSERT_TRUE(wnd.Valid());
    const HWND hwnd = wnd.Get();
    const HWND badHwnd = BogusHwnd();

    // NtUserQueryWindow / NtUserGetAncestor / NtUserIsTopLevelWindow / NtUserValidateHandleSecure
    {
        ExpectValEq(NT::InvokeNtUserQueryWindow(hwnd, 0U /*QUERY_WINDOW_UNIQUE_PROCESS_ID*/), static_cast<std::uint64_t>(::GetCurrentProcessId()), "NtUserQueryWindow_pid");
        ExpectPtrNull(NT::InvokeNtUserGetAncestor(badHwnd, GA_PARENT), "NtUserGetAncestor_bad");
        ExpectBoolFalse(NT::InvokeNtUserIsTopLevelWindow(badHwnd), "NtUserIsTopLevelWindow_bad");
        // Normal unrestricted processes do not have the Win32k secure-handle-restriction flag set, so NtUserValidateHandleSecure returns FALSE
        ExpectBoolFalse(NT::InvokeNtUserValidateHandleSecure(hwnd), "NtUserValidateHandleSecure_live");
        ExpectBoolFalse(NT::InvokeNtUserValidateHandleSecure(badHwnd), "NtUserValidateHandleSecure_bad");
    }

    // NtUserSetProp / NtUserGetProp / NtUserGetProp2 (real global atom round-trip + cleanup!)
    {
        const ATOM propAtom = ::GlobalAddAtomW(L"CbNtRaiiUserPropTest");
        ASSERT_NE(propAtom, 0U);
        const auto* const atomAsPtr = std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(propAtom));
        const NT::NtHandle marker = std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x4242U));
        ExpectBoolTrue(NT::InvokeNtUserSetProp(hwnd, atomAsPtr, marker), "NtUserSetProp_live");
        ExpectValEq(NT::InvokeNtUserGetProp(hwnd, atomAsPtr), 0x4242ULL, "NtUserGetProp_live");
        EXPECT_EQ(::RemovePropW(hwnd, atomAsPtr), marker);
        ::GlobalDeleteAtom(propAtom);

        ExpectValEq(NT::InvokeNtUserGetProp2(hwnd, "CbNtNoSuchProp2"), 0ULL, "NtUserGetProp2_missing");
        ExpectValEq(NT::InvokeNtUserGetProp2(badHwnd, nullptr), 0ULL, "NtUserGetProp2_bad");
    }

    // NtUserDefSetText / NtUserGetClassName / NtUserGetClassInfoEx / NtUserGetClassIcoCur / SetClassWord/Long/LongPtr / Register/UnregisterClass
    {
        // NtUserDefSetText expects Win32k LARGE_STRING (ULONG Length, ULONG MaximumLength:31 + bAnsi:1, PWSTR Buffer)
        struct LocalLargeString
        {
            std::uint32_t length;
            std::uint32_t maximumLength;
            wchar_t* buffer;
        };
        wchar_t titleBuf[] = L"CbNtRaiiTitle";
        LocalLargeString titleLs{
            static_cast<std::uint32_t>((sizeof(titleBuf) / sizeof(wchar_t) - 1U) * sizeof(wchar_t)),
            static_cast<std::uint32_t>(sizeof(titleBuf)),
            titleBuf
        };
        ExpectBoolTrue(NT::InvokeNtUserDefSetText(hwnd, &titleLs), "NtUserDefSetText_live");
        ExpectBoolFalse(NT::InvokeNtUserDefSetText(badHwnd, &titleLs), "NtUserDefSetText_bad");

        // NtUserGetClassName kernel ABI: (HWND hwnd, BOOL bReal [param2], PUNICODE_STRING pstrClassName [param3])
        std::array<wchar_t, 64> clsStorage{};
        NT::UnicodeString clsUs{ 0U, static_cast<std::uint16_t>(clsStorage.size() * sizeof(wchar_t)), clsStorage.data() };
        const auto clsLen = NT::InvokeNtUserGetClassName(hwnd, nullptr, &clsUs);
        ASSERT_TRUE(clsLen.has_value());
        EXPECT_GT(*clsLen, 0);
        ExpectValEq(NT::InvokeNtUserGetClassName(badHwnd, nullptr, &clsUs), 0ULL, "NtUserGetClassName_bad");

        std::array<std::uint8_t, 128> wcxBuf{};
        ExpectBoolFalse(NT::InvokeNtUserGetClassInfoEx(nullptr, 0U, wcxBuf.data(), nullptr, 0U), "NtUserGetClassInfoEx_null");
        ExpectBoolFalse(NT::InvokeNtUserGetClassInfoEx(::GetModuleHandleW(nullptr), 0U, wcxBuf.data(), nullptr, 1U), "NtUserGetClassInfoEx_zero_name");

        ExpectPtrNull(NT::InvokeNtUserGetClassIcoCur(badHwnd, 0U), "NtUserGetClassIcoCur_bad");
        ExpectPtrNull(NT::InvokeNtUserGetClassIcoCur(nullptr, 1U), "NtUserGetClassIcoCur_null");

        ExpectBoolFalse(NT::InvokeNtUserSetClassLong(badHwnd, 0U, nullptr, 0U), "NtUserSetClassLong_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetClassLong(nullptr, 0U, nullptr, 1U), "NtUserSetClassLong_null");

        // NtUserSetClassLongPtr is x64-only (ExportNotFound allowed on Win32)
        CheckBoolFalseOrMissing(NT::InvokeNtUserSetClassLongPtr(badHwnd, 0, nullptr), "NtUserSetClassLongPtr_bad");
        CheckBoolFalseOrMissing(NT::InvokeNtUserSetClassLongPtr(nullptr, 0, nullptr), "NtUserSetClassLongPtr_null");

        ExpectValEq(NT::InvokeNtUserSetClassWord(badHwnd, 0, 0U), 0ULL, "NtUserSetClassWord_bad");
        ExpectValEq(NT::InvokeNtUserSetClassWord(nullptr, 0, 1U), 0ULL, "NtUserSetClassWord_null");

        ExpectValEq(NT::InvokeNtUserRegisterClassExWOW(nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr), 0ULL, "NtUserRegisterClassExWOW_null");
        ExpectBoolFalse(NT::InvokeNtUserUnregisterClass(0U, nullptr, nullptr), "NtUserUnregisterClass_zero");

        std::array<wchar_t, 64> atomBuf{};
        ExpectValEq(NT::InvokeNtUserGetAtomName(nullptr, atomBuf.data()), 0ULL, "NtUserGetAtomName_zero");
        ExpectValEq(NT::InvokeNtUserGetAtomName(std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0xFFFFU)), atomBuf.data()), 0ULL, "NtUserGetAtomName_bad");
    }

    // DWP lifecycle: NtUserBeginDeferWindowPos + NtUserDeferWindowPosAndBand + NtUserEndDeferWindowPosEx
    {
        const auto hdwpRes = NT::InvokeNtUserBeginDeferWindowPos(1);
        ASSERT_TRUE(hdwpRes.has_value() && *hdwpRes != nullptr);
        const HDWP hdwp = *hdwpRes;
        ExpectPtrNull(
            NT::InvokeNtUserDeferWindowPosAndBand(hdwp, badHwnd, nullptr, 0, 0, 0U, 0U, SWP_NOZORDER, 0U, 0U),
            "NtUserDeferWindowPosAndBand_bad_hwnd");
        ExpectBoolTrue(NT::InvokeNtUserEndDeferWindowPosEx(hdwp, 0U), "NtUserEndDeferWindowPosEx_live");
    }

    // Window state, style, DPI, layout, redirection, layered, interception, and misc window boundaries
    {
        ExpectBoolFalse(NT::InvokeNtUserAlterWindowStyle(badHwnd, 0U, 0U), "NtUserAlterWindowStyle_bad");
        ExpectBoolFalse(NT::InvokeNtUserAlterWindowStyle(nullptr, 1U, 0U), "NtUserAlterWindowStyle_null");

        std::array<std::uint8_t, 64> actBuf{};
        ExpectBoolFalse(NT::InvokeNtUserApplyWindowAction(badHwnd, actBuf.data()), "NtUserApplyWindowAction_bad");
        ExpectBoolFalse(NT::InvokeNtUserApplyWindowAction(nullptr, nullptr), "NtUserApplyWindowAction_null");

        ExpectValEq(NT::InvokeNtUserArrangeIconicWindows(badHwnd), 0ULL, "NtUserArrangeIconicWindows_bad");
        ExpectValEq(NT::InvokeNtUserArrangeIconicWindows(nullptr), 0ULL, "NtUserArrangeIconicWindows_null");

        ExpectBoolFalse(NT::InvokeNtUserBeginLayoutUpdate(badHwnd), "NtUserBeginLayoutUpdate_bad");
        ExpectBoolFalse(NT::InvokeNtUserBeginLayoutUpdate(nullptr), "NtUserBeginLayoutUpdate_null");
        ExpectBoolFalse(NT::InvokeNtUserLayoutCompleted(badHwnd), "NtUserLayoutCompleted_bad");
        ExpectBoolFalse(NT::InvokeNtUserLayoutCompleted(nullptr), "NtUserLayoutCompleted_null");

        ExpectBoolFalse(NT::InvokeNtUserClearWindowState(badHwnd, 0U), "NtUserClearWindowState_bad");
        ExpectBoolFalse(NT::InvokeNtUserClearWindowState(nullptr, 1U), "NtUserClearWindowState_null");

        ExpectBoolFalse(NT::InvokeNtUserConvertToInterceptWindow(badHwnd), "NtUserConvertToInterceptWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserConvertToInterceptWindow(nullptr), "NtUserConvertToInterceptWindow_null");
        NT::WinBool isInter = 0;
        ExpectBoolFalse(NT::InvokeNtUserIsInterceptWindow(badHwnd, &isInter), "NtUserIsInterceptWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserIsInterceptWindow(nullptr, nullptr), "NtUserIsInterceptWindow_null");

        ExpectPtrNull(NT::InvokeNtUserCreateBaseWindow(0U, 0U, 0U), "NtUserCreateBaseWindow_zero");
        ExpectPtrNull(NT::InvokeNtUserCreateBaseWindow(1U, 16U, 0U), "NtUserCreateBaseWindow_bad");
        ExpectValEq(NT::InvokeNtUserGetMinuserIdForBaseWindow(nullptr), 0ULL, "NtUserGetMinuserIdForBaseWindow_null");
        ExpectValEq(NT::InvokeNtUserGetMinuserIdForBaseWindow(BogusNtHandle()), 0ULL, "NtUserGetMinuserIdForBaseWindow_bad");

        void* dcompOut = nullptr;
        ExpectBoolFalse(NT::InvokeNtUserCreateDCompositionHwndTarget(badHwnd, 0U, &dcompOut), "NtUserCreateDCompositionHwndTarget_bad");
        ExpectPtrNull(NT::InvokeNtUserGetDCompositionHwndBitmap(badHwnd, &dcompOut), "NtUserGetDCompositionHwndBitmap_bad");

        // Build-26340-only NtUserCreateLayoutSyncForHwnd (ExportNotFound allowed on 26100)
        void* lsOut = nullptr;
        CheckBoolFalseOrMissing(NT::InvokeNtUserCreateLayoutSyncForHwnd(badHwnd, &lsOut), "NtUserCreateLayoutSyncForHwnd_bad");

        ExpectBoolFalse(NT::InvokeNtUserDeferWindowDpiChanges(badHwnd), "NtUserDeferWindowDpiChanges_bad");
        ExpectBoolFalse(NT::InvokeNtUserDeferWindowDpiChanges(nullptr), "NtUserDeferWindowDpiChanges_null");
        ExpectBoolFalse(NT::InvokeNtUserEnableChildWindowDpiMessage(badHwnd, 0U), "NtUserEnableChildWindowDpiMessage_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableChildWindowDpiMessage(nullptr, 1U), "NtUserEnableChildWindowDpiMessage_null");
        ExpectBoolFalse(NT::InvokeNtUserIsChildWindowDpiMessageEnabled(badHwnd), "NtUserIsChildWindowDpiMessageEnabled_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableResizeLayoutSynchronization(badHwnd, 0U), "NtUserEnableResizeLayoutSync_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableResizeLayoutSynchronization(nullptr, 1U), "NtUserEnableResizeLayoutSync_null");
        ExpectBoolFalse(NT::InvokeNtUserEnableWindowGDIScaledDpiMessage(badHwnd, 0), "NtUserEnableWindowGDIScaledDpi_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableWindowGDIScaledDpiMessage(nullptr, 1), "NtUserEnableWindowGDIScaledDpi_null");
        ExpectBoolFalse(NT::InvokeNtUserEnableWindowShellWindowManagementBehavior(badHwnd, 0U, 0U), "NtUserEnableWindowShellBehavior_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableWindowShellWindowManagementBehavior(nullptr, 1U, 0U), "NtUserEnableWindowShellBehavior_null");
        ExpectBoolFalse(NT::InvokeNtUserForceWindowToDpiForTest(badHwnd, 96U), "NtUserForceWindowToDpiForTest_bad");
        ExpectBoolFalse(NT::InvokeNtUserForceWindowToDpiForTest(nullptr, 96U), "NtUserForceWindowToDpiForTest_null");
        ExpectBoolFalse(NT::InvokeNtUserSetDialogControlDpiChangeBehavior(badHwnd, 0U, 0U), "NtUserSetDialogControlDpiBehavior_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetDialogControlDpiChangeBehavior(nullptr, 1U, 1U), "NtUserSetDialogControlDpiBehavior_null");
        ExpectBoolFalse(NT::InvokeNtUserSetDpiForWindow(badHwnd, 96U), "NtUserSetDpiForWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetDpiForWindow(nullptr, 96U), "NtUserSetDpiForWindow_null");

        std::array<std::uint8_t, 128> dpiInfoBuf{};
        ExpectBoolFalse(NT::InvokeNtUserGetCurrentDpiInfoForWindow(badHwnd, dpiInfoBuf.data()), "NtUserGetCurrentDpiInfoForWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserGetCurrentDpiInfoForWindow(nullptr, nullptr), "NtUserGetCurrentDpiInfoForWindow_null");

        POINT dpiPt{ 10, 10 };
        ExpectBoolFalse(NT::InvokeNtUserLogicalToPhysicalDpiPointForWindow(badHwnd, &dpiPt), "NtUserLogicalToPhysicalDpiPoint_bad");
        ExpectBoolFalse(NT::InvokeNtUserLogicalToPhysicalDpiPointForWindow(nullptr, nullptr), "NtUserLogicalToPhysicalDpiPoint_null");
        ExpectBoolFalse(NT::InvokeNtUserPhysicalToLogicalDpiPointForWindow(badHwnd, &dpiPt), "NtUserPhysicalToLogicalDpiPoint_bad");
        ExpectBoolFalse(NT::InvokeNtUserPhysicalToLogicalDpiPointForWindow(nullptr, nullptr), "NtUserPhysicalToLogicalDpiPoint_null");

        ExpectPtrNull(NT::InvokeNtUserFindWindowEx(badHwnd, nullptr, nullptr, nullptr, 0U), "NtUserFindWindowEx_bad");
        ExpectPtrNull(NT::InvokeNtUserFindWindowEx(nullptr, badHwnd, nullptr, nullptr, 0U), "NtUserFindWindowEx_bad_child");

        ExpectBoolFalse(NT::InvokeNtUserFlashWindowEx(nullptr), "NtUserFlashWindowEx_null");
        ExpectBoolFalse(NT::InvokeNtUserFlashWindowEx(actBuf.data()), "NtUserFlashWindowEx_zero_struct");

        ExpectValEq(NT::InvokeNtUserGetCPD(badHwnd, 0U, 0U), 0ULL, "NtUserGetCPD_bad");
        ExpectValEq(NT::InvokeNtUserGetCPD(nullptr, 1U, 0U), 0ULL, "NtUserGetCPD_null");

        COMBOBOXINFO cbi{};
        cbi.cbSize = sizeof(cbi);
        ExpectBoolFalse(NT::InvokeNtUserGetComboBoxInfo(badHwnd, &cbi), "NtUserGetComboBoxInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserGetComboBoxInfo(nullptr, nullptr), "NtUserGetComboBoxInfo_null");
        ExpectValEq(NT::InvokeNtUserGetListBoxInfo(badHwnd), 0ULL, "NtUserGetListBoxInfo_bad");
        ExpectValEq(NT::InvokeNtUserGetListBoxInfo(nullptr), 0ULL, "NtUserGetListBoxInfo_null");

        ExpectPtrNull(NT::InvokeNtUserGetControlBrush(badHwnd, badHwnd, nullptr), "NtUserGetControlBrush_bad");
        ExpectPtrNull(NT::InvokeNtUserGetControlBrush(nullptr, nullptr, nullptr), "NtUserGetControlBrush_null");
        ExpectPtrNull(NT::InvokeNtUserGetControlColor(badHwnd, badHwnd, BogusHdc(), nullptr), "NtUserGetControlColor_bad");
        ExpectPtrNull(NT::InvokeNtUserGetControlColor(nullptr, nullptr, nullptr, nullptr), "NtUserGetControlColor_null");

        std::uint32_t lwaKey = 0U;
        std::uint8_t lwaAlpha = 0U;
        std::uint32_t lwaFlags = 0U;
        ExpectBoolFalse(NT::InvokeNtUserGetLayeredWindowAttributes(badHwnd, &lwaKey, &lwaAlpha, &lwaFlags), "NtUserGetLayeredWindowAttributes_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetLayeredWindowAttributes(badHwnd, 0U, 255U, LWA_ALPHA), "NtUserSetLayeredWindowAttributes_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetLayeredWindowAttributes(nullptr, 0U, 128U, LWA_COLORKEY), "NtUserSetLayeredWindowAttributes_null");
        ExpectBoolFalse(NT::InvokeNtUserUpdateLayeredWindow(badHwnd, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U), "NtUserUpdateLayeredWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserUpdateLayeredWindow(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 1U, 0U), "NtUserUpdateLayeredWindow_null");

        ExpectPtrNull(NT::InvokeNtUserGetModernAppWindow(badHwnd), "NtUserGetModernAppWindow_bad");
        ExpectPtrNull(NT::InvokeNtUserGetModernAppWindow(nullptr), "NtUserGetModernAppWindow_null");
        ExpectPtrNull(NT::InvokeNtUserGhostWindowFromHungWindow(badHwnd), "NtUserGhostWindowFromHungWindow_bad");
        ExpectPtrNull(NT::InvokeNtUserGhostWindowFromHungWindow(nullptr), "NtUserGhostWindowFromHungWindow_null");
        ExpectPtrNull(NT::InvokeNtUserHungWindowFromGhostWindow(badHwnd), "NtUserHungWindowFromGhostWindow_bad");
        ExpectPtrNull(NT::InvokeNtUserHungWindowFromGhostWindow(nullptr), "NtUserHungWindowFromGhostWindow_null");

        ExpectValEq(NT::InvokeNtUserGetSharedWindowData(0U, 0U, 0U, 0U), 0ULL, "NtUserGetSharedWindowData_zero");
        ExpectValEq(NT::InvokeNtUserGetSharedWindowData(0x12345678U, 0U, 0U, 0U), 0ULL, "NtUserGetSharedWindowData_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetSharedWindowData(0U, 0U, 0U), "NtUserSetSharedWindowData_zero");
        ExpectBoolFalse(NT::InvokeNtUserSetSharedWindowData(0x12345678U, 0U, 0U), "NtUserSetSharedWindowData_bad");

        TITLEBARINFO tbi{};
        tbi.cbSize = sizeof(tbi);
        ExpectBoolFalse(NT::InvokeNtUserGetTitleBarInfo(badHwnd, &tbi), "NtUserGetTitleBarInfo_bad");

        ExpectBoolFalse(NT::InvokeNtUserHwndQueryRedirectionInfo(badHwnd, actBuf.data(), nullptr, 0U), "NtUserHwndQueryRedirectionInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserHwndQueryRedirectionInfo(nullptr, nullptr, nullptr, 0U), "NtUserHwndQueryRedirectionInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserHwndSetRedirectionInfo(badHwnd, 0U, nullptr, 0U), "NtUserHwndSetRedirectionInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserHwndSetRedirectionInfo(nullptr, 1U, nullptr, 0U), "NtUserHwndSetRedirectionInfo_null");

        ExpectBoolFalse(NT::InvokeNtUserMinMaximize(badHwnd, SW_MINIMIZE, 0U), "NtUserMinMaximize_bad");
        ExpectBoolFalse(NT::InvokeNtUserMinMaximize(nullptr, SW_RESTORE, 0U), "NtUserMinMaximize_null");
        ExpectBoolFalse(NT::InvokeNtUserNotifyOverlayWindow(badHwnd, 0U), "NtUserNotifyOverlayWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserNotifyOverlayWindow(nullptr, 1U), "NtUserNotifyOverlayWindow_null");

        ExpectBoolFalse(NT::InvokeNtUserSetCoreWindow(badHwnd, nullptr), "NtUserSetCoreWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetCoreWindow(nullptr, nullptr), "NtUserSetCoreWindow_null");
        ExpectBoolFalse(NT::InvokeNtUserSetCoreWindowPartner(badHwnd, 0U, nullptr), "NtUserSetCoreWindowPartner_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetCoreWindowPartner(nullptr, 1U, nullptr), "NtUserSetCoreWindowPartner_null");
        ExpectBoolFalse(NT::InvokeNtUserSetCoveredWindowStates(nullptr, nullptr, 0U), "NtUserSetCoveredWindowStates_null");
        ExpectBoolFalse(NT::InvokeNtUserSetCoveredWindowStates(actBuf.data(), actBuf.data(), 1U), "NtUserSetCoveredWindowStates_invalid");
        ExpectBoolFalse(NT::InvokeNtUserSetInternalWindowPos(badHwnd, 0U, 0U, 0U), "NtUserSetInternalWindowPos_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetInternalWindowPos(nullptr, 1U, 0U, 0U), "NtUserSetInternalWindowPos_null");
        ExpectBoolFalse(NT::InvokeNtUserSetMirrorRendering(badHwnd, 0U), "NtUserSetMirrorRendering_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetMirrorRendering(nullptr, 1U), "NtUserSetMirrorRendering_null");
        ExpectBoolFalse(NT::InvokeNtUserSetVisible(badHwnd, 0U), "NtUserSetVisible_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetVisible(nullptr, 1U), "NtUserSetVisible_null");
        ExpectBoolFalse(NT::InvokeNtUserShowOwnedPopups(badHwnd, 0), "NtUserShowOwnedPopups_bad");
        ExpectBoolFalse(NT::InvokeNtUserShowOwnedPopups(nullptr, 1), "NtUserShowOwnedPopups_null");
        ExpectBoolFalse(NT::InvokeNtUserShowWindow(badHwnd, SW_HIDE), "NtUserShowWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserShowWindowAsync(badHwnd, SW_HIDE), "NtUserShowWindowAsync_bad");
        ExpectBoolFalse(NT::InvokeNtUserShowWindowAsync(nullptr, SW_HIDE), "NtUserShowWindowAsync_null");

        // NtUserSwitchToThisWindow (void wrapper)
        ExpectVoidOk(NT::InvokeNtUserSwitchToThisWindow(badHwnd, 0), "NtUserSwitchToThisWindow_bad");
        ExpectVoidOk(NT::InvokeNtUserSwitchToThisWindow(nullptr, 0), "NtUserSwitchToThisWindow_null");
    }
}

// ============================================================================
// 2. Paint, DC, Scroll, Menus, Icons, Accelerators, and Message Queue
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, PaintDcScrollMenusIconsAndMessages)
{
    Fix::ScopedMessageWindow wnd(L"CbNtRaiiPaintWnd");
    Fix::ScopedMemoryDc memDc(32, 32);
    Fix::ScopedMenu menu;
    Fix::ScopedIcon icon;
    ASSERT_TRUE(wnd.Valid());
    ASSERT_TRUE(memDc.Valid());
    ASSERT_TRUE(menu.Valid());
    ASSERT_TRUE(icon.Valid());

    const HWND hwnd = wnd.Get();
    const HWND badHwnd = BogusHwnd();
    const HDC badDc = BogusHdc();
    const HMENU badMenu = BogusHmenu();

    // DC, Paint, Redraw, Validate, Invalidate, Update, PrintWindow, Scroll, Palette
    {
        const auto dcRes = NT::InvokeNtUserGetDC(hwnd);
        ASSERT_TRUE(dcRes.has_value() && *dcRes != nullptr);
        EXPECT_NE(::ReleaseDC(hwnd, *dcRes), 0);

        const auto dcExRes = NT::InvokeNtUserGetDCEx(hwnd, nullptr, DCX_CACHE);
        ASSERT_TRUE(dcExRes.has_value() && *dcExRes != nullptr);
        EXPECT_NE(::ReleaseDC(hwnd, *dcExRes), 0);

        PAINTSTRUCT ps{};
        const auto bpRes = NT::InvokeNtUserBeginPaint(hwnd, &ps);
        ASSERT_TRUE(bpRes.has_value() && *bpRes != nullptr);
        ::EndPaint(hwnd, &ps);

        ExpectBoolTrue(NT::InvokeNtUserValidateRect(hwnd, nullptr), "NtUserValidateRect_live");
        ExpectBoolTrue(NT::InvokeNtUserInvalidateRgn(hwnd, nullptr, 0), "NtUserInvalidateRgn_live");
        ExpectBoolTrue(NT::InvokeNtUserRedrawWindow(hwnd, nullptr, nullptr, RDW_VALIDATE), "NtUserRedrawWindow_live");

        ExpectBoolFalse(NT::InvokeNtUserRedrawFrame(badHwnd), "NtUserRedrawFrame_bad");
        ExpectBoolFalse(NT::InvokeNtUserRedrawFrame(nullptr), "NtUserRedrawFrame_null");
        ExpectBoolFalse(NT::InvokeNtUserRedrawTitle(badHwnd, 0U), "NtUserRedrawTitle_bad");
        ExpectBoolFalse(NT::InvokeNtUserRedrawTitle(nullptr, 1U), "NtUserRedrawTitle_null");

        ExpectValEq(NT::InvokeNtUserExcludeUpdateRgn(badDc, badHwnd), 0ULL, "NtUserExcludeUpdateRgn_bad");
        ExpectValEq(NT::InvokeNtUserExcludeUpdateRgn(nullptr, nullptr), 0ULL, "NtUserExcludeUpdateRgn_null");

        ExpectBoolFalse(NT::InvokeNtUserPrintWindow(badHwnd, memDc.Dc(), 0U), "NtUserPrintWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserPrintWindow(nullptr, nullptr, 0U), "NtUserPrintWindow_null");

        ExpectBoolFalse(NT::InvokeNtUserUpdateClientRect(badHwnd), "NtUserUpdateClientRect_bad");
        ExpectBoolFalse(NT::InvokeNtUserUpdateClientRect(nullptr), "NtUserUpdateClientRect_null");
        ExpectBoolFalse(NT::InvokeNtUserUpdateWindows(badHwnd, BogusHrgn()), "NtUserUpdateWindows_bad");
        ExpectBoolFalse(NT::InvokeNtUserUpdateWindows(nullptr, nullptr), "NtUserUpdateWindows_null");
        ExpectBoolFalse(NT::InvokeNtUserUpdateWindowTrackingInfo(badHwnd, 0U, 0U), "NtUserUpdateWindowTrackingInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserUpdateWindowTrackingInfo(nullptr, 1U, 0U), "NtUserUpdateWindowTrackingInfo_null");

        RECT scRc{ 0, 0, 16, 16 };
        RECT updRc{};
        ExpectBoolTrue(NT::InvokeNtUserScrollDC(memDc.Dc(), 0, 0, &scRc, &scRc, nullptr, &updRc), "NtUserScrollDC_live");
        ExpectBoolFalse(NT::InvokeNtUserScrollDC(badDc, 0, 0, &scRc, &scRc, nullptr, &updRc), "NtUserScrollDC_bad");

        ExpectValEq(NT::InvokeNtUserScrollWindowEx(badHwnd, 0, 0, nullptr, nullptr, nullptr, nullptr, 0U), 0ULL, "NtUserScrollWindowEx_bad");
        ExpectValEq(NT::InvokeNtUserScrollWindowEx(nullptr, 1, 1, nullptr, nullptr, nullptr, nullptr, 0U), 0ULL, "NtUserScrollWindowEx_null");

        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_RANGE;
        ExpectBoolFalse(NT::InvokeNtUserSBGetParms(badHwnd, SB_VERT, 0U, &si), "NtUserSBGetParms_bad");
        ExpectBoolFalse(NT::InvokeNtUserSBGetParms(nullptr, SB_HORZ, 0U, nullptr), "NtUserSBGetParms_null");
        ExpectValEq(NT::InvokeNtUserSetScrollInfo(badHwnd, SB_VERT, &si, 0), 0ULL, "NtUserSetScrollInfo_bad");
        ExpectValEq(NT::InvokeNtUserSetScrollInfo(nullptr, SB_HORZ, nullptr, 0), 0ULL, "NtUserSetScrollInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserEnableScrollBar(badHwnd, SB_BOTH, ESB_ENABLE_BOTH), "NtUserEnableScrollBar_bad");
        ExpectBoolFalse(NT::InvokeNtUserEnableScrollBar(nullptr, SB_BOTH, ESB_DISABLE_BOTH), "NtUserEnableScrollBar_null");
        ExpectBoolFalse(NT::InvokeNtUserShowScrollBar(badHwnd, SB_BOTH, 0), "NtUserShowScrollBar_bad");
        ExpectBoolFalse(NT::InvokeNtUserShowScrollBar(nullptr, SB_BOTH, 1), "NtUserShowScrollBar_null");

        ExpectPtrNull(NT::InvokeNtUserSelectPalette(badDc, BogusHpal(), 0), "NtUserSelectPalette_bad");
        ExpectPtrNull(NT::InvokeNtUserSelectPalette(nullptr, nullptr, 1), "NtUserSelectPalette_null");
        ExpectValEq(NT::InvokeNtUserRealizePalette(badDc), 0ULL, "NtUserRealizePalette_bad");
        ExpectValEq(NT::InvokeNtUserRealizePalette(nullptr), 0ULL, "NtUserRealizePalette_null");
    }

    // Icons, OEM Bitmaps, Captions, AnimatedRects, Menus, DragObject
    {
        SIZE oemSz{};
        ExpectBoolTrue(NT::InvokeNtUserGetOemBitmapSize(0, &oemSz), "NtUserGetOemBitmapSize_id0");
        ExpectBoolTrue(NT::InvokeNtUserGetOemBitmapSize(1, &oemSz), "NtUserGetOemBitmapSize_id1");

        ExpectBoolFalse(NT::InvokeNtUserBitBltSysBmp(badDc, 0, 0, 0U, SRCCOPY), "NtUserBitBltSysBmp_bad");
        ExpectBoolFalse(NT::InvokeNtUserBitBltSysBmp(nullptr, 0, 0, 1U, SRCCOPY), "NtUserBitBltSysBmp_null");

        ICONINFO iconInfo{};
        ExpectBoolTrue(NT::InvokeNtUserGetIconInfo(icon.Get(), &iconInfo, nullptr, nullptr, nullptr, 0U), "NtUserGetIconInfo_live");
        if (iconInfo.hbmMask != nullptr) ::DeleteObject(iconInfo.hbmMask);
        if (iconInfo.hbmColor != nullptr) ::DeleteObject(iconInfo.hbmColor);
        ExpectBoolFalse(NT::InvokeNtUserGetIconInfo(BogusNtHandle(), &iconInfo, nullptr, nullptr, nullptr, 0U), "NtUserGetIconInfo_bad");

        std::int32_t icoW = 0;
        std::int32_t icoH = 0;
        ExpectBoolTrue(NT::InvokeNtUserGetIconSize(icon.Get(), 0, &icoW, &icoH), "NtUserGetIconSize_live");
        EXPECT_GT(icoW, 0);
        ExpectBoolFalse(NT::InvokeNtUserGetIconSize(BogusNtHandle(), 0, &icoW, &icoH), "NtUserGetIconSize_bad");

        ExpectBoolTrue(NT::InvokeNtUserDrawIconEx(memDc.Dc(), 0, 0, icon.Get(), 16, 16, 0U, nullptr, DI_NORMAL, 0, nullptr), "NtUserDrawIconEx_live");
        ExpectBoolFalse(NT::InvokeNtUserDrawIconEx(memDc.Dc(), 0, 0, std::bit_cast<HICON>(BogusNtHandle()), 16, 16, 0U, nullptr, DI_NORMAL, 0, nullptr), "NtUserDrawIconEx_bad");

        RECT capRc{ 0, 0, 32, 16 };
        ExpectBoolFalse(NT::InvokeNtUserDrawAnimatedRects(badHwnd, IDANI_CAPTION, &capRc, &capRc), "NtUserDrawAnimatedRects_bad");
        ExpectBoolFalse(NT::InvokeNtUserDrawAnimatedRects(nullptr, 0, nullptr, nullptr), "NtUserDrawAnimatedRects_null");
        ExpectBoolFalse(NT::InvokeNtUserDrawCaption(badHwnd, memDc.Dc(), &capRc, DC_TEXT), "NtUserDrawCaption_bad");
        ExpectBoolFalse(NT::InvokeNtUserDrawCaption(nullptr, nullptr, nullptr, 0U), "NtUserDrawCaption_null");
        ExpectBoolFalse(NT::InvokeNtUserDrawCaptionTemp(badHwnd, memDc.Dc(), 0U, nullptr, nullptr, nullptr, 0U), "NtUserDrawCaptionTemp_bad");
        ExpectBoolFalse(NT::InvokeNtUserDrawCaptionTemp(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 1U), "NtUserDrawCaptionTemp_null");

        // Menus
        ExpectValEq(NT::InvokeNtUserCalcMenuBar(badHwnd, 0U, 0U, 0U, 0U), 0ULL, "NtUserCalcMenuBar_bad");
        ExpectValEq(NT::InvokeNtUserCalcMenuBar(nullptr, 1U, 1U, 0U, 0U), 0ULL, "NtUserCalcMenuBar_null");

        POINT anchorPt{ 10, 10 };
        SIZE popSz{ 100, 100 };
        RECT popOut{};
        ExpectBoolTrue(NT::InvokeNtUserCalculatePopupWindowPosition(&anchorPt, &popSz, TPM_LEFTALIGN | TPM_TOPALIGN, nullptr, &popOut), "NtUserCalculatePopupWindowPosition_live");
        ExpectBoolFalse(NT::InvokeNtUserCalculatePopupWindowPosition(nullptr, nullptr, 0U, nullptr, nullptr), "NtUserCalculatePopupWindowPosition_null");

        ExpectBoolFalse(NT::InvokeNtUserDrawMenuBar(badHwnd), "NtUserDrawMenuBar_bad");
        ExpectBoolFalse(NT::InvokeNtUserDrawMenuBar(nullptr), "NtUserDrawMenuBar_null");
        ExpectValEq(NT::InvokeNtUserDrawMenuBarTemp(badHwnd, memDc.Dc(), &capRc, menu.Get(), nullptr), 0ULL, "NtUserDrawMenuBarTemp_bad");
        ExpectValEq(NT::InvokeNtUserDrawMenuBarTemp(nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "NtUserDrawMenuBarTemp_null");
        ExpectValEq(NT::InvokeNtUserPaintMenuBar(badHwnd, memDc.Dc(), 0U, 0U, 0U, 0U), 0ULL, "NtUserPaintMenuBar_bad");
        ExpectValEq(NT::InvokeNtUserPaintMenuBar(nullptr, nullptr, 0U, 0U, 0U, 1U), 0ULL, "NtUserPaintMenuBar_null");

        MENUBARINFO mbi{};
        mbi.cbSize = sizeof(mbi);
        ExpectBoolFalse(NT::InvokeNtUserGetMenuBarInfo(badHwnd, OBJID_MENU, 0, &mbi), "NtUserGetMenuBarInfo_bad");
        ExpectValEq(NT::InvokeNtUserGetMenuIndex(badMenu, badMenu), 0ULL, "NtUserGetMenuIndex_bad");
        RECT miRc{};
        ExpectBoolFalse(NT::InvokeNtUserGetMenuItemRect(badHwnd, menu.Get(), 0U, &miRc), "NtUserGetMenuItemRect_bad");
        ExpectPtrNull(NT::InvokeNtUserGetSystemMenu(badHwnd, 0), "NtUserGetSystemMenu_bad");
        ExpectValEq(NT::InvokeNtUserGetSysMenuOffset(badHwnd), 0ULL, "NtUserGetSysMenuOffset_bad");
        ExpectValEq(NT::InvokeNtUserGetSysMenuOffset(nullptr), 0ULL, "NtUserGetSysMenuOffset_null");
        ExpectBoolFalse(NT::InvokeNtUserHiliteMenuItem(badHwnd, menu.Get(), 0U, MF_BYPOSITION), "NtUserHiliteMenuItem_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetMenu(badHwnd, menu.Get(), 0U), "NtUserSetMenu_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetMenu(nullptr, nullptr, 0U), "NtUserSetMenu_null");

        std::array<std::uint8_t, 64> menuBuf{};
        ExpectBoolFalse(NT::InvokeNtUserThunkedMenuInfo(badMenu, menuBuf.data()), "NtUserThunkedMenuInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserThunkedMenuInfo(nullptr, nullptr), "NtUserThunkedMenuInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserThunkedMenuItemInfo(badMenu, 0U, 0U, 0, 0U, 0U), "NtUserThunkedMenuItemInfo_bad");
        ExpectBoolFalse(NT::InvokeNtUserThunkedMenuItemInfo(nullptr, 1U, 1U, 0, 0U, 0U), "NtUserThunkedMenuItemInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserTrackPopupMenuEx(nullptr, 0U, 0, 0, nullptr, nullptr), "NtUserTrackPopupMenuEx_null");

        ExpectValEq(NT::InvokeNtUserDragObject(badHwnd, badHwnd, 0U, 0U, nullptr), 0ULL, "NtUserDragObject_bad");
        ExpectValEq(NT::InvokeNtUserDragObject(nullptr, nullptr, 0U, 0U, nullptr), 0ULL, "NtUserDragObject_null");
        ExpectBoolFalse(NT::InvokeNtUserMNDragOver(&anchorPt, menuBuf.data()), "NtUserMNDragOver_idle");
        ExpectBoolFalse(NT::InvokeNtUserMNDragOver(nullptr, nullptr), "NtUserMNDragOver_null");
    }

    // Accelerators, Message Filter, RegisterWindowMessage, Peek/Get/Wait/Translate/Reply, NotifyWinEvent
    {
        ACCEL acc{ FVIRTKEY, 'A', 101U };
        const auto hAccRes = NT::InvokeNtUserCreateAcceleratorTable(&acc, 1);
        ASSERT_TRUE(hAccRes.has_value() && *hAccRes != nullptr);
        const HACCEL hAcc = *hAccRes;

        MSG dummyMsg{};
        ExpectValEq(NT::InvokeNtUserTranslateAccelerator(badHwnd, hAcc, &dummyMsg), 0ULL, "NtUserTranslateAccelerator_bad_hwnd");
        ExpectValEq(NT::InvokeNtUserTranslateAccelerator(nullptr, BogusHaccel(), &dummyMsg), 0ULL, "NtUserTranslateAccelerator_bad_accel");
        EXPECT_NE(::DestroyAcceleratorTable(hAcc), 0);

        ExpectBoolTrue(NT::InvokeNtUserChangeWindowMessageFilter(WM_USER + 0x200, MSGFLT_ADD), "NtUserChangeWindowMessageFilter_add");
        ExpectBoolTrue(NT::InvokeNtUserChangeWindowMessageFilter(WM_USER + 0x200, MSGFLT_REMOVE), "NtUserChangeWindowMessageFilter_remove");
        ExpectBoolTrue(NT::InvokeNtUserChangeWindowMessageFilterEx(hwnd, WM_USER + 0x201, MSGFLT_ALLOW, nullptr), "NtUserChangeWindowMessageFilterEx_allow");
        ExpectBoolFalse(NT::InvokeNtUserChangeWindowMessageFilterEx(badHwnd, WM_USER + 0x201, MSGFLT_ALLOW, nullptr), "NtUserChangeWindowMessageFilterEx_bad");

        wchar_t regMsgName[] = L"CbNtRaiiUserRegMsg";
        NT::UnicodeString regMsgUs = NT::MakeUnicodeString(regMsgName);
        const auto regMsgId = NT::InvokeNtUserRegisterWindowMessage(std::bit_cast<const wchar_t*>(&regMsgUs));
        ASSERT_TRUE(regMsgId.has_value());
        EXPECT_GE(*regMsgId, 0xC000U);

        // Live non-blocking message round-trip:
        // Note: NtUserGetQueueStatus clears QS_POSTMESSAGE from fsChangeBits, so post kRaiiMsg2 AFTER GetQueueStatus
        // and pass a finite timeout (100ms) to NtUserRealWaitMessageEx(dwWakeMask, uTimeout) so it wakes immediately and can never block!
        constexpr UINT kRaiiMsg1 = WM_USER + 0x210U;
        constexpr UINT kRaiiMsg2 = WM_USER + 0x211U;
        ASSERT_NE(::PostMessageW(hwnd, kRaiiMsg1, 1U, 2), 0);

        ExpectValNe(NT::InvokeNtUserGetQueueStatus(QS_POSTMESSAGE), 0ULL, "NtUserGetQueueStatus_posted");

        MSG peeked{};
        ExpectBoolTrue(
            NT::InvokeNtUserPeekMessage(
                &peeked, hwnd,
                std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(kRaiiMsg1)),
                std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(kRaiiMsg1)),
                PM_REMOVE, nullptr),
            "NtUserPeekMessage_posted");
        EXPECT_EQ(peeked.message, kRaiiMsg1);

        ASSERT_NE(::PostMessageW(hwnd, kRaiiMsg2, 3U, 4), 0);
        ExpectBoolTrue(NT::InvokeNtUserRealWaitMessageEx(QS_ALLINPUT, 100U), "NtUserRealWaitMessageEx_ready");

        MSG dequeued{};
        ExpectBoolTrue(
            NT::InvokeNtUserRealInternalGetMessage(
                &dequeued, hwnd,
                std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(kRaiiMsg2)),
                std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(kRaiiMsg2)),
                PM_REMOVE, 0U),
            "NtUserRealInternalGetMessage_posted");
        EXPECT_EQ(dequeued.message, kRaiiMsg2);

        ExpectBoolFalse(NT::InvokeNtUserTranslateMessage(&dequeued, 0U), "NtUserTranslateMessage_non_key");
        ExpectBoolFalse(NT::InvokeNtUserReplyMessage(0), "NtUserReplyMessage_not_in_send");
        ExpectBoolFalse(NT::InvokeNtUserReplyMessage(1), "NtUserReplyMessage_not_in_send_one");

        ExpectValEq(NT::InvokeNtUserGetThreadState(0x7FFFFFFFU), 0ULL, "NtUserGetThreadState_invalid_op");
        ExpectVoidOk(NT::InvokeNtUserNotifyWinEvent(EVENT_OBJECT_LOCATIONCHANGE, badHwnd, OBJID_CLIENT, CHILDID_SELF), "NtUserNotifyWinEvent_bad_hwnd");
    }
}

// ============================================================================
// 1. Keyboard, Input, Clipboard, Caret, Double-Click, Hotkeys, and WaitMsg
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, InputKeyboardClipboardCaretAndHotkeys)
{
    Fix::ScopedMessageWindow wnd(L"CbNtRaiiInputWnd");
    ASSERT_TRUE(wnd.Valid());
    const HWND hwnd = wnd.Get();
    const HWND badHwnd = BogusHwnd();

    // Keyboard & Character mapping: MapVirtualKeyEx, VkKeyScanEx, GetKeyNameText, ToUnicodeEx, InternalToUnicode
    {
        const HKL curHkl = ::GetKeyboardLayout(0U);
        ExpectValNe(NT::InvokeNtUserMapVirtualKeyEx(VK_RETURN, MAPVK_VK_TO_VSC, curHkl, 0U), 0ULL, "NtUserMapVirtualKeyEx_enter");
        ExpectValEq(NT::InvokeNtUserVkKeyScanEx(L'a', curHkl, 0U), 0x41ULL, "NtUserVkKeyScanEx_lower_a");

        std::array<wchar_t, 64> keyName{};
        ExpectValNe(
            NT::InvokeNtUserGetKeyNameText(0x001C0001, keyName.data(), static_cast<std::int32_t>(keyName.size())),
            0ULL, "NtUserGetKeyNameText_enter");

        std::array<std::uint8_t, 256> keyState{};
        std::array<wchar_t, 8> uniBuf{};
        ExpectValEq(
            NT::InvokeNtUserToUnicodeEx(
                std::bit_cast<void*>(static_cast<std::uintptr_t>('A')),
                0U, keyState.data(), uniBuf.data(), static_cast<std::int32_t>(uniBuf.size()), 0U, ::GetKeyboardLayout(0U)),
            1ULL, "NtUserToUnicodeEx_key_a");
        ExpectValEq(
            NT::InvokeNtUserToUnicodeEx(nullptr, 0U, nullptr, nullptr, 0, 0U, nullptr),
            0ULL, "NtUserToUnicodeEx_null");

        ExpectValEq(NT::InvokeNtUserInternalToUnicode(0U, 0U, 0U, 0U, 0U, 0U), 0ULL, "NtUserInternalToUnicode_zero");
        ExpectValEq(NT::InvokeNtUserInternalToUnicode(1U, 0U, 0U, 0U, 0U, 0U), 0ULL, "NtUserInternalToUnicode_one");
    }

    // Clipboard: CloseClipboard, EnumClipboardFormats, IsClipboardFormatAvailable, ChangeClipboardChain, Access, Data, Metadata
    {
        ExpectBoolFalse(NT::InvokeNtUserCloseClipboard(), "NtUserCloseClipboard_not_open");
        ExpectValEq(NT::InvokeNtUserEnumClipboardFormats(0U), 0ULL, "NtUserEnumClipboardFormats_not_open");
        ExpectBoolFalse(NT::InvokeNtUserIsClipboardFormatAvailable(0U), "NtUserIsClipboardFormatAvailable_zero_fmt");
        ExpectBoolFalse(NT::InvokeNtUserIsClipboardFormatAvailable(0xFFFFU), "NtUserIsClipboardFormatAvailable_bogus_fmt");

        ExpectBoolFalse(NT::InvokeNtUserChangeClipboardChain(badHwnd, nullptr), "NtUserChangeClipboardChain_bad");
        ExpectBoolFalse(NT::InvokeNtUserChangeClipboardChain(nullptr, nullptr), "NtUserChangeClipboardChain_null");

        std::uint32_t cbAccess = 0U;
        ExpectBoolFalse(NT::InvokeNtUserCheckProcessForClipboardAccess(0U, nullptr), "NtUserCheckProcessForClipboardAccess_null");
        ExpectBoolFalse(NT::InvokeNtUserCheckProcessForClipboardAccess(0xFFFFFFFEU, &cbAccess), "NtUserCheckProcessForClipboardAccess_bad_pid");

        NT::NtHandle cbTok = nullptr;
        ExpectBoolFalse(NT::InvokeNtUserGetClipboardAccessToken(nullptr, 0U), "NtUserGetClipboardAccessToken_null");
        ExpectBoolFalse(NT::InvokeNtUserGetClipboardAccessToken(&cbTok, TOKEN_QUERY), "NtUserGetClipboardAccessToken_not_open");

        std::array<std::uint8_t, 64> cbBuf{};
        ExpectPtrNull(NT::InvokeNtUserGetClipboardData(0U, nullptr), "NtUserGetClipboardData_zero");
        ExpectPtrNull(NT::InvokeNtUserGetClipboardData(0xFFFFU, cbBuf.data()), "NtUserGetClipboardData_missing");

        ExpectBoolFalse(NT::InvokeNtUserGetClipboardMetadata(0U, nullptr), "NtUserGetClipboardMetadata_null");
        ExpectBoolFalse(NT::InvokeNtUserGetClipboardMetadata(0xFFFFU, cbBuf.data()), "NtUserGetClipboardMetadata_missing");
    }

    // Caret & Double-Click (100% zero-mutation, Session-0 and Session-1 deterministic!)
    {
        POINT caretPt{};
        ExpectBoolTrue(NT::InvokeNtUserGetCaretPos(&caretPt), "NtUserGetCaretPos_live");
        ExpectBoolFalse(NT::InvokeNtUserCreateCaret(nullptr, nullptr, 0, 0), "NtUserCreateCaret_null");
        ExpectBoolFalse(NT::InvokeNtUserCreateCaret(badHwnd, nullptr, 2, 16), "NtUserCreateCaret_bad");
        ExpectBoolFalse(NT::InvokeNtUserHideCaret(badHwnd), "NtUserHideCaret_bad");
        ExpectBoolFalse(NT::InvokeNtUserHideCaret(hwnd), "NtUserHideCaret_no_caret");
        ExpectBoolFalse(NT::InvokeNtUserShowCaret(badHwnd), "NtUserShowCaret_bad");
        ExpectBoolFalse(NT::InvokeNtUserShowCaret(hwnd), "NtUserShowCaret_no_caret");

        // Ensure this thread owns no caret, then NtUserSetCaretPos deterministically returns FALSE (0)
        ::DestroyCaret();
        ExpectBoolFalse(NT::InvokeNtUserSetCaretPos(0, nullptr), "NtUserSetCaretPos_no_caret_origin");
        ExpectBoolFalse(
            NT::InvokeNtUserSetCaretPos(10, std::bit_cast<void*>(static_cast<std::uintptr_t>(20U))),
            "NtUserSetCaretPos_no_caret_offset");

        // NtUserSetCaretBlinkTime: write back the EXACT existing value (zero host state mutation)
        const UINT origBlink = ::GetCaretBlinkTime();
        if (::SetCaretBlinkTime(origBlink) != 0)
        {
            ExpectBoolTrue(NT::InvokeNtUserSetCaretBlinkTime(origBlink), "NtUserSetCaretBlinkTime_preserve_call1");
            ExpectBoolTrue(NT::InvokeNtUserSetCaretBlinkTime(origBlink), "NtUserSetCaretBlinkTime_preserve_call2");
        }
        else
        {
            ExpectBoolFalse(NT::InvokeNtUserSetCaretBlinkTime(origBlink), "NtUserSetCaretBlinkTime_restricted_call1");
            ExpectBoolFalse(NT::InvokeNtUserSetCaretBlinkTime(origBlink), "NtUserSetCaretBlinkTime_restricted_call2");
        }

        // NtUserSetDoubleClickTime: write back the EXACT existing value (zero host state mutation)
        const UINT origDbl = ::GetDoubleClickTime();
        if (::SetDoubleClickTime(origDbl) != 0)
        {
            ExpectBoolTrue(NT::InvokeNtUserSetDoubleClickTime(origDbl), "NtUserSetDoubleClickTime_preserve_call1");
            ExpectBoolTrue(NT::InvokeNtUserSetDoubleClickTime(origDbl), "NtUserSetDoubleClickTime_preserve_call2");
        }
        else
        {
            ExpectBoolFalse(NT::InvokeNtUserSetDoubleClickTime(origDbl), "NtUserSetDoubleClickTime_restricted_call1");
            ExpectBoolFalse(NT::InvokeNtUserSetDoubleClickTime(origDbl), "NtUserSetDoubleClickTime_restricted_call2");
        }
    }

    // Hotkeys & WaitAvailableMessageEx (non-blocking positive + non-blocking timeout negative!)
    {
        ExpectBoolFalse(NT::InvokeNtUserShellRegisterHotKey(nullptr, 0, 0xFFFFFFFFU, 0U, nullptr), "NtUserShellRegisterHotKey_bad_mods");

        // NtUserWaitAvailableMessageEx kernel ABI: (DWORD dwWakeMask [param1], DWORD dwTimeoutMs [param2])
        // Drain any stale messages, verify 1ms timeout on QS_HOTKEY returns FALSE, then post a message & verify QS_POSTMESSAGE wakes immediately (100ms bound)!
        MSG drain{};
        while (::PeekMessageW(&drain, nullptr, 0U, 0U, PM_REMOVE) != 0) {}

        ExpectBoolFalse(NT::InvokeNtUserWaitAvailableMessageEx(QS_HOTKEY, 1U), "NtUserWaitAvailableMessageEx_empty_timeout");

        constexpr UINT kWaitMsg = WM_USER + 0x240U;
        ASSERT_NE(::PostMessageW(hwnd, kWaitMsg, 0U, 0), 0);
        ExpectBoolTrue(NT::InvokeNtUserWaitAvailableMessageEx(QS_POSTMESSAGE, 100U), "NtUserWaitAvailableMessageEx_posted_ready");
        while (::PeekMessageW(&drain, hwnd, kWaitMsg, kWaitMsg, PM_REMOVE) != 0) {}
    }
}

// ============================================================================
// 2. IME, Interactive Controls, Inertia, Magnifier, Shell, and Session Syscalls
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, ImeInteractiveControlsMagDwmAndSession)
{
    Fix::ScopedMessageWindow wnd(L"CbNtRaiiSessionWnd");
    ASSERT_TRUE(wnd.Valid());
    const HWND hwnd = wnd.Get();
    const HWND badHwnd = BogusHwnd();
    const NT::NtHandle badH = BogusNtHandle();
    std::array<std::uint8_t, 128> buf{};
    std::array<std::uint8_t, 128> buf2{};

    // IME syscalls: BuildHimcList, CheckImeShowStatusInThread, AppImeLevel, ImeHotKey, ImeInfoEx, NotifyIMEStatus
    {
        std::uint32_t himcNeeded = 0U;
        ExpectNtErr(NT::InvokeNtUserBuildHimcList(0xFFFFFFFEU, 0U, nullptr, &himcNeeded), "NtUserBuildHimcList_bad_tid1");
        ExpectNtErr(NT::InvokeNtUserBuildHimcList(0xFFFFFFFDU, 4U, buf.data(), &himcNeeded), "NtUserBuildHimcList_bad_tid2");

        ExpectBoolTrue(NT::InvokeNtUserCheckImeShowStatusInThread(hwnd), "NtUserCheckImeShowStatusInThread_live");
        ExpectBoolFalse(NT::InvokeNtUserCheckImeShowStatusInThread(badHwnd), "NtUserCheckImeShowStatusInThread_bad");

        ExpectValEq(NT::InvokeNtUserGetAppImeLevel(badHwnd), 0ULL, "NtUserGetAppImeLevel_bad");
        ExpectValEq(NT::InvokeNtUserGetAppImeLevel(nullptr), 0ULL, "NtUserGetAppImeLevel_null");
        ExpectBoolFalse(NT::InvokeNtUserSetAppImeLevel(badHwnd, nullptr), "NtUserSetAppImeLevel_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetAppImeLevel(nullptr, nullptr), "NtUserSetAppImeLevel_null");

        std::uint32_t modOut = 0U;
        std::uint32_t vkOut = 0U;
        HKL hklOut = nullptr;
        ExpectBoolFalse(NT::InvokeNtUserGetImeHotKey(0U, &modOut, &vkOut, &hklOut), "NtUserGetImeHotKey_zero");
        ExpectBoolFalse(NT::InvokeNtUserGetImeHotKey(0xFFFFU, &modOut, &vkOut, &hklOut), "NtUserGetImeHotKey_missing");
        ExpectBoolFalse(NT::InvokeNtUserSetImeHotKey(0U, 0U, 0U, nullptr, 0U), "NtUserSetImeHotKey_zero");

        ExpectBoolFalse(NT::InvokeNtUserGetImeInfoEx(nullptr, 0U), "NtUserGetImeInfoEx_null");
        ExpectBoolFalse(NT::InvokeNtUserGetImeInfoEx(buf.data(), 0xFFU), "NtUserGetImeInfoEx_bad_cls");
        ExpectBoolFalse(NT::InvokeNtUserSetImeInfoEx(nullptr), "NtUserSetImeInfoEx_null");

        ExpectBoolFalse(NT::InvokeNtUserNotifyIMEStatus(badHwnd, 0U, 0U), "NtUserNotifyIMEStatus_bad");
        ExpectBoolFalse(NT::InvokeNtUserNotifyIMEStatus(nullptr, 1U, 0U), "NtUserNotifyIMEStatus_null");
    }

    // Interactive Controls, Ink, Inertia, Palm Rejection, Calibration, FeatureReport, Mag, Slicer, Transforms
    {
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveControlDeviceInfo(0U, nullptr), "NtUserGetInteractiveControlDeviceInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveControlDeviceInfo(1U, buf.data()), "NtUserGetInteractiveControlDeviceInfo_missing");
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveControlInfo(0U, nullptr), "NtUserGetInteractiveControlInfo_null");
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveControlInfo(1U, buf.data()), "NtUserGetInteractiveControlInfo_missing");
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveCtrlSupportedWaveforms(0U, nullptr, nullptr), "NtUserGetInteractiveCtrlSupportedWaveforms_null");
        ExpectBoolFalse(NT::InvokeNtUserGetInteractiveCtrlSupportedWaveforms(1U, buf.data(), buf2.data()), "NtUserGetInteractiveCtrlSupportedWaveforms_missing");
        ExpectBoolFalse(NT::InvokeNtUserInteractiveControlQueryUsage(0U, 0U, 0U, 0U, nullptr), "NtUserInteractiveControlQueryUsage_null");
        ExpectBoolFalse(NT::InvokeNtUserInteractiveControlQueryUsage(1U, 1U, 1U, 1U, buf.data()), "NtUserInteractiveControlQueryUsage_missing");
        ExpectBoolFalse(NT::InvokeNtUserSendInteractiveControlHapticsReport(0U, 0U, 0U), "NtUserSendInteractiveControlHapticsReport_zero");

        ExpectBoolFalse(NT::InvokeNtUserProcessInkFeedbackCommand(0U, nullptr, 0U), "NtUserProcessInkFeedbackCommand_null");
        ExpectBoolFalse(NT::InvokeNtUserProcessInkFeedbackCommand(1U, buf.data(), 16U), "NtUserProcessInkFeedbackCommand_invalid");

        ExpectBoolFalse(NT::InvokeNtUserReportInertia(badHwnd, 0U, badHwnd, nullptr, 0U, nullptr), "NtUserReportInertia_bad");
        ExpectBoolFalse(NT::InvokeNtUserReportInertia(nullptr, 1U, nullptr, buf.data(), 16U, buf2.data()), "NtUserReportInertia_null");
        ExpectBoolFalse(NT::InvokeNtUserStopAndEndInertia(0U, 0U), "NtUserStopAndEndInertia_zero");
        ExpectBoolFalse(NT::InvokeNtUserStopAndEndInertia(0x12345678U, 1U), "NtUserStopAndEndInertia_bad");

        RECT zRc{ 0, 0, 10, 10 };
        ExpectValEq(NT::InvokeNtUserCreatePalmRejectionDelayZone(nullptr, nullptr, nullptr, nullptr, 0), 0ULL, "NtUserCreatePalmRejectionDelayZone_null");
        ExpectValEq(NT::InvokeNtUserCreatePalmRejectionDelayZone(badH, &zRc, badH, &zRc, 1), 0ULL, "NtUserCreatePalmRejectionDelayZone_bad");

        ExpectBoolFalse(NT::InvokeNtUserSetCalibrationData(nullptr, 0U, nullptr, 0U), "NtUserSetCalibrationData_null");
        ExpectBoolFalse(NT::InvokeNtUserSetCalibrationData(badH, 16U, buf.data(), 16U), "NtUserSetCalibrationData_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetFeatureReportResponse(nullptr, nullptr, 0U), "NtUserSetFeatureReportResponse_null");
        ExpectBoolFalse(NT::InvokeNtUserSetFeatureReportResponse(badH, buf.data(), 1U), "NtUserSetFeatureReportResponse_bad");

        ExpectBoolFalse(NT::InvokeNtUserMagGetContextInformation(badHwnd, 0U, nullptr, nullptr), "NtUserMagGetContextInformation_bad");
        ExpectBoolFalse(NT::InvokeNtUserMagGetContextInformation(nullptr, 1U, buf.data(), buf2.data()), "NtUserMagGetContextInformation_null");
        ExpectBoolFalse(NT::InvokeNtUserMagSetContextInformation(badHwnd, 0U, nullptr, 0U), "NtUserMagSetContextInformation_bad");
        ExpectBoolFalse(NT::InvokeNtUserMagSetContextInformation(nullptr, 1U, buf.data(), 16U), "NtUserMagSetContextInformation_null");

        ExpectValEq(NT::InvokeNtUserSlicerControl(badHwnd, 0U, nullptr, 0U), 0ULL, "NtUserSlicerControl_bad");
        ExpectValEq(NT::InvokeNtUserSlicerControl(nullptr, 1U, buf.data(), 16U), 0ULL, "NtUserSlicerControl_null");

        POINT trPt{ 10, 10 };
        ExpectBoolFalse(NT::InvokeNtUserTransformPoint(nullptr, 0U, 0U, nullptr), "NtUserTransformPoint_null");
        ExpectBoolFalse(NT::InvokeNtUserTransformPoint(&trPt, 1U, 1U, badH), "NtUserTransformPoint_bad");
        ExpectBoolFalse(NT::InvokeNtUserTransformRect(nullptr, 0U, 0U, nullptr), "NtUserTransformRect_null");
        ExpectBoolFalse(NT::InvokeNtUserTransformRect(&zRc, 1U, 1U, badH), "NtUserTransformRect_bad");
        ExpectBoolFalse(NT::InvokeNtUserGetUniformSpaceMapping(0U, nullptr), "NtUserGetUniformSpaceMapping_null");
        ExpectBoolFalse(NT::InvokeNtUserGetUniformSpaceMapping(0x12345678U, buf.data()), "NtUserGetUniformSpaceMapping_bad");
        ExpectBoolFalse(NT::InvokeNtUserGetPhysicalDeviceRect(0U, nullptr), "NtUserGetPhysicalDeviceRect_null");
        ExpectBoolFalse(NT::InvokeNtUserGetPhysicalDeviceRect(0x12345678U, buf.data()), "NtUserGetPhysicalDeviceRect_bad");
        ExpectBoolFalse(NT::InvokeNtUserGetHDevName(nullptr, nullptr), "NtUserGetHDevName_null");
        ExpectBoolFalse(NT::InvokeNtUserGetHDevName(badH, buf.data()), "NtUserGetHDevName_bad");
    }

    // DWM, Process/Object/Metrics, Activation/CoreMessaging, Shell, and Privileged Session Boundaries
    {
        // NtUserDwmGetRemoteSessionOcclusionState (non-owned ambiguous -> deterministic 0 on local/Session-0!)
        ExpectBoolFalse(NT::InvokeNtUserDwmGetRemoteSessionOcclusionState(), "NtUserDwmGetRemoteSessionOcclusionState_local");

        // Build-26340-only NtUserDwmGetThreadDesktopID (ExportNotFound allowed on Build 26100)
        CheckBoolFalseOrMissing(NT::InvokeNtUserDwmGetThreadDesktopID(0U), "NtUserDwmGetThreadDesktopID_zero");

        // Positive queries: AutoRotationState, CIMSSM, ProcessDefaultLayout, GuiResources, SystemDpiForProcess, GetObjectInformation, ProcessUIContext, ScaleSystemMetric
        std::uint32_t arState = 0U;
        ExpectBoolTrue(NT::InvokeNtUserGetAutoRotationState(&arState), "NtUserGetAutoRotationState_live");

        INPUT_MESSAGE_SOURCE ims{};
        ExpectBoolTrue(NT::InvokeNtUserGetCIMSSM(&ims), "NtUserGetCIMSSM_live");
        ExpectBoolFalse(NT::InvokeNtUserGetCIMSSM(nullptr), "NtUserGetCIMSSM_null");

        std::uint32_t defLayout = 0U;
        ExpectBoolTrue(NT::InvokeNtUserGetProcessDefaultLayout(&defLayout), "NtUserGetProcessDefaultLayout_live");

        ExpectValNe(NT::InvokeNtUserGetGuiResources(::GetCurrentProcess(), GR_GDIOBJECTS), 0ULL, "NtUserGetGuiResources_gdi");
        ExpectValNe(NT::InvokeNtUserGetSystemDpiForProcess(nullptr), 0ULL, "NtUserGetSystemDpiForProcess_self");

        HDESK hDesk = ::GetThreadDesktop(::GetCurrentThreadId());
        ASSERT_NE(hDesk, nullptr);
        std::uint32_t deskNeeded = 0U;
        ExpectBoolFalse(NT::InvokeNtUserGetObjectInformation(hDesk, UOI_NAME, nullptr, 0U, &deskNeeded), "NtUserGetObjectInformation_size_query");
        EXPECT_GT(deskNeeded, 0U);
        std::vector<std::uint8_t> deskNameBuf(static_cast<std::size_t>(deskNeeded) + 16U, 0U);
        ExpectBoolTrue(
            NT::InvokeNtUserGetObjectInformation(hDesk, UOI_NAME, deskNameBuf.data(), static_cast<std::uint32_t>(deskNameBuf.size()), &deskNeeded),
            "NtUserGetObjectInformation_fill");

        std::uint32_t uiCtx = 0U;
        ExpectBoolTrue(NT::InvokeNtUserGetProcessUIContextInformation(::GetCurrentProcess(), &uiCtx), "NtUserGetProcessUIContextInformation_self");
        ExpectBoolFalse(NT::InvokeNtUserGetProcessUIContextInformation(badH, &uiCtx), "NtUserGetProcessUIContextInformation_bad");

        ExpectValNe(NT::InvokeNtUserScaleSystemMetricForDPIWithoutCache(SM_CXICON, 96U), 0ULL, "NtUserScaleSystemMetricForDPI_cxicon");
        ExpectValEq(NT::InvokeNtUserScaleSystemMetricForDPIWithoutCache(0xFFFFU, 96U), 0ULL, "NtUserScaleSystemMetricForDPI_invalid");

        // Calibrated positive+negative boundaries: ResizeDCompSyncObj, SystemContentRects, MapPointsByVisualIdentifier
        void* syncObjOut = nullptr;
        ExpectBoolFalse(NT::InvokeNtUserGetResizeDCompositionSynchronizationObject(nullptr, nullptr), "NtUserGetResizeDCompSyncObj_null");
        ExpectBoolTrue(NT::InvokeNtUserGetResizeDCompositionSynchronizationObject(nullptr, &syncObjOut), "NtUserGetResizeDCompSyncObj_out");
        if (syncObjOut != nullptr)
        {
            ::CloseHandle(syncObjOut);
        }

        ExpectBoolFalse(NT::InvokeNtUserGetSystemContentRects(nullptr, nullptr), "NtUserGetSystemContentRects_null");
        ExpectBoolTrue(NT::InvokeNtUserGetSystemContentRects(buf.data(), buf2.data()), "NtUserGetSystemContentRects_bufs");

        ExpectBoolTrue(NT::InvokeNtUserMapPointsByVisualIdentifier(nullptr, nullptr, 0U, nullptr, nullptr), "NtUserMapPointsByVisualId_zero_pts");
        ExpectBoolFalse(NT::InvokeNtUserMapPointsByVisualIdentifier(nullptr, nullptr, 1U, nullptr, nullptr), "NtUserMapPointsByVisualId_null_one");

        // Activation / CoreMessaging / IAM / Shell / Registration / Privileged Boundaries
        ExpectBoolFalse(NT::InvokeNtUserAcquireIAMKey(nullptr), "NtUserAcquireIAMKey_null");
        ExpectBoolFalse(NT::InvokeNtUserAcquireIAMKey(buf.data()), "NtUserAcquireIAMKey_denied");
        ExpectValEq(NT::InvokeNtUserAutoRotateScreen(1U), 0xFFFFFFFFULL, "NtUserAutoRotateScreen_1");
        ExpectValEq(NT::InvokeNtUserAutoRotateScreen(0x7FFFFFFFU), 0xFFFFFFFFULL, "NtUserAutoRotateScreen_invalid");
        ExpectBoolFalse(NT::InvokeNtUserCheckProcessSession(nullptr), "NtUserCheckProcessSession_null");
        ExpectBoolFalse(NT::InvokeNtUserCheckProcessSession(buf.data()), "NtUserCheckProcessSession_invalid");

        ExpectBoolFalse(NT::InvokeNtUserConfigureActivationObject(nullptr, 0U, 0U, 0U, 0U), "NtUserConfigureActivationObject_null");
        ExpectBoolFalse(NT::InvokeNtUserConfigureActivationObject(buf.data(), 1U, 0U, 0U, 0U), "NtUserConfigureActivationObject_invalid");
        ExpectBoolFalse(NT::InvokeNtUserCreateActivationObject(badHwnd, nullptr, nullptr), "NtUserCreateActivationObject_bad");
        ExpectBoolFalse(NT::InvokeNtUserCreateActivationObject(nullptr, buf.data(), buf2.data()), "NtUserCreateActivationObject_null");
        ExpectBoolFalse(NT::InvokeNtUserDrainThreadCoreMessagingCompletions2(badHwnd), "NtUserDrainThreadCoreMessagingCompletions2_bad");
        ExpectBoolFalse(NT::InvokeNtUserDrainThreadCoreMessagingCompletions2(nullptr), "NtUserDrainThreadCoreMessagingCompletions2_null");
        ExpectBoolFalse(NT::InvokeNtUserInitThreadCoreMessagingIocp2(badHwnd, nullptr), "NtUserInitThreadCoreMessagingIocp2_bad");
        ExpectBoolFalse(NT::InvokeNtUserInitThreadCoreMessagingIocp2(nullptr, buf.data()), "NtUserInitThreadCoreMessagingIocp2_null");

        ExpectBoolFalse(NT::InvokeNtUserEvent(nullptr), "NtUserEvent_null");
        ExpectBoolFalse(NT::InvokeNtUserEvent(buf.data()), "NtUserEvent_invalid");
        ExpectBoolFalse(NT::InvokeNtUserMinInitialize(0U), "NtUserMinInitialize_zero");
        ExpectBoolFalse(NT::InvokeNtUserMinInitialize(1U), "NtUserMinInitialize_one");
        ExpectBoolFalse(NT::InvokeNtUserRaiseLowerShellWindow(badHwnd, 0U), "NtUserRaiseLowerShellWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserRaiseLowerShellWindow(nullptr, 1U), "NtUserRaiseLowerShellWindow_null");
        ExpectBoolFalse(NT::InvokeNtUserShellMigrateWindow(badHwnd, nullptr, 0U), "NtUserShellMigrateWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserShellMigrateWindow(nullptr, badH, 1U), "NtUserShellMigrateWindow_null");

        ExpectBoolFalse(NT::InvokeNtUserRegisterBSDRWindow(badHwnd, 0U), "NtUserRegisterBSDRWindow_bad");
        ExpectBoolFalse(NT::InvokeNtUserRegisterBSDRWindow(nullptr, 1U), "NtUserRegisterBSDRWindow_null");
        ExpectBoolFalse(NT::InvokeNtUserRegisterCloakedNotification(badHwnd, 1), "NtUserRegisterCloakedNotification_bad");
        ExpectBoolFalse(NT::InvokeNtUserRegisterCloakedNotification(nullptr, 0), "NtUserRegisterCloakedNotification_null");
        ExpectBoolFalse(NT::InvokeNtUserRegisterEdgy(0U, nullptr, 0U), "NtUserRegisterEdgy_null");
        ExpectBoolFalse(NT::InvokeNtUserRegisterEdgy(1U, buf.data(), 1U), "NtUserRegisterEdgy_invalid");
        ExpectBoolFalse(NT::InvokeNtUserRegisterErrorReportingDialog(badHwnd, 0U), "NtUserRegisterErrorReportingDialog_bad");
        ExpectBoolFalse(NT::InvokeNtUserRegisterForTooltipDismissNotification(badHwnd, 0U), "NtUserRegisterForTooltipDismissNotification_bad");
        ExpectBoolFalse(NT::InvokeNtUserRegisterForTooltipDismissNotification(nullptr, 1U), "NtUserRegisterForTooltipDismissNotification_null");
        ExpectBoolFalse(NT::InvokeNtUserRegisterManipulationThread(0U), "NtUserRegisterManipulationThread_zero");
        ExpectBoolFalse(NT::InvokeNtUserRegisterManipulationThread(1U), "NtUserRegisterManipulationThread_one");
        ExpectBoolFalse(NT::InvokeNtUserRegisterWindowArrangementCallout(badHwnd, 0), "NtUserRegisterWindowArrangementCallout_bad");
        ExpectBoolFalse(NT::InvokeNtUserRegisterWindowArrangementCallout(nullptr, 1), "NtUserRegisterWindowArrangementCallout_null");

        ExpectBoolFalse(NT::InvokeNtUserSendEventMessage(badHwnd, 0U, 0U, 0U), "NtUserSendEventMessage_bad");
        ExpectBoolFalse(NT::InvokeNtUserSendEventMessage(nullptr, 1U, 0U, 0U), "NtUserSendEventMessage_null");
        ExpectBoolFalse(NT::InvokeNtUserSetActivationFilter(badHwnd, 0U), "NtUserSetActivationFilter_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetActivationFilter(nullptr, 1U), "NtUserSetActivationFilter_null");
        ExpectBoolFalse(NT::InvokeNtUserSetObjectInformation(badH, nullptr, nullptr, 0U), "NtUserSetObjectInformation_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetObjectInformation(nullptr, nullptr, buf.data(), 16U), "NtUserSetObjectInformation_null");
        ExpectBoolFalse(NT::InvokeNtUserSetThreadLayoutHandles(0U, 0U), "NtUserSetThreadLayoutHandles_zero");
        ExpectBoolFalse(NT::InvokeNtUserSetThreadLayoutHandles(1U, 1U), "NtUserSetThreadLayoutHandles_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetThreadQueueMergeSetting(0U, 0U), "NtUserSetThreadQueueMergeSetting_zero");
        ExpectBoolFalse(NT::InvokeNtUserSetThreadQueueMergeSetting(1U, 1U), "NtUserSetThreadQueueMergeSetting_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetUserObjectCapability(badH, 0U, 0U, 0U), "NtUserSetUserObjectCapability_bad");
        ExpectBoolFalse(NT::InvokeNtUserSetUserObjectCapability(nullptr, 1U, 0U, 1U), "NtUserSetUserObjectCapability_null");

        Fix::ScopedJobObject job;
        ASSERT_TRUE(job.Valid());
        ExpectBoolFalse(NT::InvokeNtUserUserHandleGrantAccess(badHwnd, job.Get(), 1), "NtUserUserHandleGrantAccess_bad_hwnd");

        // Privileged / Session / Kernel-Init boundaries under ScopedRestrictedThreadToken.
        // RestrictedCallGuard::End reverts to self BEFORE GTest assertions execute (prevents OpenThread ACCESS_DENIED on High-IL CI).
        {
            std::uint32_t devModeEnabled = 0U;
            DWORD devModeSize = sizeof(devModeEnabled);
            const bool hasDevMode = (::RegGetValueW(
                HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock",
                L"AllowDevelopmentWithoutDevLicense",
                RRF_RT_REG_DWORD,
                nullptr,
                &devModeEnabled,
                &devModeSize) == ERROR_SUCCESS) && (devModeEnabled != 0U);
            if (hasDevMode)
            {
                ExpectBoolTrue(RestrictedCallGuard().End(NT::InvokeNtUserSetProcessRestrictionExemption(1)), "NtUserSetProcessRestrictionExemption_devmode_1");
                ExpectBoolTrue(RestrictedCallGuard().End(NT::InvokeNtUserSetProcessRestrictionExemption(0)), "NtUserSetProcessRestrictionExemption_devmode_0");
            }
            else
            {
                ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserSetProcessRestrictionExemption(1)), "NtUserSetProcessRestrictionExemption_restricted_1");
                ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserSetProcessRestrictionExemption(0)), "NtUserSetProcessRestrictionExemption_restricted_0");
            }
            ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserRegisterLogonProcess(0U, nullptr)), "NtUserRegisterLogonProcess_restricted");
            ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserRegisterServicesProcess(0U)), "NtUserRegisterServicesProcess_restricted");
            ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserSignalRedirectionStartComplete()), "NtUserSignalRedirectionStartComplete_restricted");
            ExpectBoolFalse(RestrictedCallGuard().End(NT::InvokeNtUserUnregisterSessionPort()), "NtUserUnregisterSessionPort_restricted");
        }

        // NTSTATUS-returning Win32k system control syscalls
        ExpectNtErr(NT::InvokeNtUserConsoleControl(0U, nullptr, 0U), "NtUserConsoleControl_null");
        ExpectNtErr(NT::InvokeNtUserConsoleControl(0xFFU, buf.data(), 16U), "NtUserConsoleControl_bad_op");
        ExpectNtErr(NT::InvokeNtUserInitialize(0U, 0U), "NtUserInitialize_zero");
        ExpectNtErr(NT::InvokeNtUserInitialize(1U, 1U), "NtUserInitialize_one");
        ExpectNtErr(NT::InvokeNtUserProcessConnect(nullptr, 0U, nullptr), "NtUserProcessConnect_null");
        ExpectNtErr(NT::InvokeNtUserProcessConnect(badH, 16U, buf.data()), "NtUserProcessConnect_bad");
    }
}

// ============================================================================
// 1. DirectComposition, CompositionSurface, and TokenManager Syscalls (27)
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, CompositionSurfaceAndDirectCompositionBoundaries)
{
    const NT::NtHandle badH = BogusNtHandle();
    // Heap-backed 4096-byte buffers: dxgkrnl!NtQueryCompositionSurfaceBinding (0x520 bytes) and
    // dxgkrnl!NtOpenCompositionSurfaceDirtyRegion (0xA4 bytes) unconditionally CopyToUser even on error,
    // and dxgkrnl!NtBindCompositionSurface reads 0x520 bytes from inputBuffer.
    std::vector<std::uint8_t> inBuf(4096U, 0U);
    std::vector<std::uint8_t> outBuf(4096U, 0U);
    std::vector<std::uint8_t> outBuf2(4096U, 0U);
    std::vector<std::uint8_t> outBuf3(4096U, 0U);
    std::vector<std::uint8_t> outBuf4(4096U, 0U);
    NT::ObjectAttributes oa = NT::MakeObjectAttributes(nullptr);

    // NtIsOneCoreTransformMode: deterministic 0 on standard desktop Win32 processes
    ExpectValEq(NT::InvokeNtIsOneCoreTransformMode(), 0ULL, "NtIsOneCoreTransformMode_desktop_call1");
    ExpectValEq(NT::InvokeNtIsOneCoreTransformMode(), 0ULL, "NtIsOneCoreTransformMode_desktop_call2");

    // NtMapVisualRelativePoints: count==0 vacuously returns TRUE (1) (win32kbase!NtMapVisualRelativePoints);
    // count==1 with null pointers or invalid visual identifiers returns FALSE (0).
    ExpectBoolTrue(
        NT::InvokeNtMapVisualRelativePoints(nullptr, nullptr, 0U, nullptr, nullptr, 0U, 0U),
        "NtMapVisualRelativePoints_zero_pts");
    ExpectBoolFalse(
        NT::InvokeNtMapVisualRelativePoints(nullptr, nullptr, 1U, nullptr, nullptr, 0U, 0U),
        "NtMapVisualRelativePoints_null_one_pt");
    ExpectBoolFalse(
        NT::InvokeNtMapVisualRelativePoints(inBuf.data(), inBuf.data(), 1U, inBuf.data(), outBuf.data(), 0U, 0U),
        "NtMapVisualRelativePoints_invalid_visuals");

    // NtBindCompositionSurface & NtCompositionSetDropTarget & NtCreateCompositionSurfaceHandle
    ExpectNtErr(
        NT::InvokeNtBindCompositionSurface(nullptr, 0U, 0U, 0U, nullptr, nullptr),
        "NtBindCompositionSurface_null_boundary");
    ExpectNtErr(
        NT::InvokeNtBindCompositionSurface(badH, 1U, 0U, 0U, inBuf.data(), outBuf.data()),
        "NtBindCompositionSurface_bad_handle");

    ExpectNtErr(
        NT::InvokeNtCompositionSetDropTarget(nullptr, nullptr, nullptr),
        "NtCompositionSetDropTarget_null_boundary");
    ExpectNtErr(
        NT::InvokeNtCompositionSetDropTarget(badH, inBuf.data(), outBuf.data()),
        "NtCompositionSetDropTarget_bad_handle");

    ExpectNtErr(
        NT::InvokeNtCreateCompositionSurfaceHandle(nullptr, 0U, nullptr),
        "NtCreateCompositionSurfaceHandle_null_boundary");
    ExpectNtErr(
        NT::InvokeNtCreateCompositionSurfaceHandle(&oa, GENERIC_ALL, nullptr),
        "NtCreateCompositionSurfaceHandle_null_out");

    // NtDComposition* channel / connection / buffer collection / shared resource / stats / thumbnail
    {
        NT::NtHandle collOut = nullptr;
        NT::NtHandle surfArr[1]{ badH };
        ExpectNtErr(
            NT::InvokeNtDCompositionCreateBufferCollection(0U, nullptr, nullptr, nullptr, 0U),
            "NtDCompositionCreateBufferCollection_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionCreateBufferCollection(1U, surfArr, badH, &collOut, 0U),
            "NtDCompositionCreateBufferCollection_bad_handle");

        ExpectNtErr(
            NT::InvokeNtDCompositionCreateChannel(nullptr, nullptr, nullptr),
            "NtDCompositionCreateChannel_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionCreateChannel(outBuf.data(), nullptr, outBuf2.data()),
            "NtDCompositionCreateChannel_null_section");

        ExpectNtErr(
            NT::InvokeNtDCompositionCreateConnection(0U, nullptr, nullptr),
            "NtDCompositionCreateConnection_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionCreateConnection(1U, badH, outBuf.data()),
            "NtDCompositionCreateConnection_bad_handle");

        ExpectNtErr(
            NT::InvokeNtDCompositionCreateSharedResourceHandle(0U, nullptr),
            "NtDCompositionCreateSharedResourceHandle_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionCreateSharedResourceHandle(1U, outBuf.data()),
            "NtDCompositionCreateSharedResourceHandle_invalid_opt");

        ExpectNtErr(
            NT::InvokeNtDCompositionGetFrameLegacyTokens(nullptr, nullptr, nullptr),
            "NtDCompositionGetFrameLegacyTokens_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionGetFrameLegacyTokens(outBuf.data(), outBuf2.data(), outBuf3.data()),
            "NtDCompositionGetFrameLegacyTokens_invalid_frame");

        ExpectNtErr(
            NT::InvokeNtDCompositionGetStatistics(0U, nullptr, nullptr, nullptr, nullptr),
            "NtDCompositionGetStatistics_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionGetStatistics(
                1U, outBuf.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(1U)), outBuf3.data(), outBuf4.data()),
            "NtDCompositionGetStatistics_invalid_frame");

        ExpectNtErr(
            NT::InvokeNtDCompositionGetTargetStatistics(0U, nullptr, nullptr),
            "NtDCompositionGetTargetStatistics_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionGetTargetStatistics(1U, inBuf.data(), outBuf.data()),
            "NtDCompositionGetTargetStatistics_invalid_frame");

        ExpectNtErr(
            NT::InvokeNtDCompositionRegisterThumbnailVisual(nullptr, nullptr, 0U, 0U, nullptr, nullptr, 0U, nullptr, nullptr),
            "NtDCompositionRegisterThumbnailVisual_null");
        ExpectNtErr(
            NT::InvokeNtDCompositionRegisterThumbnailVisual(outBuf.data(), outBuf2.data(), 1U, 0U, inBuf.data(), inBuf.data(), 16U, inBuf.data(), badH),
            "NtDCompositionRegisterThumbnailVisual_bad_handle");
    }

    // Open / Query / Set / Validate CompositionSurface & Build-26340-only FlipAwayFence
    {
        ExpectNtErr(
            NT::InvokeNtOpenCompositionSurfaceDirtyRegion(nullptr, nullptr, nullptr, nullptr),
            "NtOpenCompositionSurfaceDirtyRegion_null");
        ExpectNtErr(
            NT::InvokeNtOpenCompositionSurfaceDirtyRegion(badH, inBuf.data(), inBuf.data(), outBuf.data()),
            "NtOpenCompositionSurfaceDirtyRegion_bad_handle");

        ExpectNtErr(
            NT::InvokeNtOpenCompositionSurfaceSectionInfo(nullptr, nullptr, nullptr, nullptr),
            "NtOpenCompositionSurfaceSectionInfo_null");
        ExpectNtErr(
            NT::InvokeNtOpenCompositionSurfaceSectionInfo(badH, inBuf.data(), inBuf.data(), outBuf.data()),
            "NtOpenCompositionSurfaceSectionInfo_bad_handle");

        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceBinding(nullptr, nullptr, nullptr),
            "NtQueryCompositionSurfaceBinding_null");
        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceBinding(badH, inBuf.data(), outBuf.data()),
            "NtQueryCompositionSurfaceBinding_bad_handle");

        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceFrameRate(nullptr, nullptr),
            "NtQueryCompositionSurfaceFrameRate_null");
        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceFrameRate(badH, outBuf.data()),
            "NtQueryCompositionSurfaceFrameRate_bad_handle");

        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceStatistics(nullptr, nullptr),
            "NtQueryCompositionSurfaceStatistics_null");
        ExpectNtErr(
            NT::InvokeNtQueryCompositionSurfaceStatistics(badH, outBuf.data()),
            "NtQueryCompositionSurfaceStatistics_bad_handle");

        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceBufferUsage(nullptr, nullptr, nullptr, 0U, 0U),
            "NtSetCompositionSurfaceBufferUsage_null");
        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceBufferUsage(badH, inBuf.data(), outBuf.data(), 1U, 0U),
            "NtSetCompositionSurfaceBufferUsage_bad_handle");

        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceDirectFlipState(nullptr, nullptr, 0U, 0U),
            "NtSetCompositionSurfaceDirectFlipState_null");
        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceDirectFlipState(badH, inBuf.data(), 1U, 1U),
            "NtSetCompositionSurfaceDirectFlipState_bad_handle");

        const std::uint64_t bindId = 0ULL;
        ExpectNt26340OrErr(
            NT::InvokeNtSetCompositionSurfaceFlipAwayFence(nullptr, nullptr, nullptr, 0ULL),
            "NtSetCompositionSurfaceFlipAwayFence_null");
        ExpectNt26340OrErr(
            NT::InvokeNtSetCompositionSurfaceFlipAwayFence(badH, &bindId, inBuf.data(), 1ULL),
            "NtSetCompositionSurfaceFlipAwayFence_bad_handle");

        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceIndependentFlipInfo(nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr, nullptr),
            "NtSetCompositionSurfaceIndependentFlipInfo_null");
        ExpectNtErr(
            NT::InvokeNtSetCompositionSurfaceIndependentFlipInfo(badH, inBuf.data(), 1U, 1U, 16U, outBuf.data(), outBuf2.data(), outBuf3.data()),
            "NtSetCompositionSurfaceIndependentFlipInfo_bad_handle");

        ExpectNtErr(
            NT::InvokeNtValidateCompositionSurfaceHandle(nullptr, nullptr),
            "NtValidateCompositionSurfaceHandle_null");
        ExpectNtErr(
            NT::InvokeNtValidateCompositionSurfaceHandle(badH, outBuf.data()),
            "NtValidateCompositionSurfaceHandle_bad_handle");
    }

    // NtTokenManager* syscalls
    {
        std::uint64_t val64 = 0ULL;
        ExpectNtErr(
            NT::InvokeNtTokenManagerCreateCompositionTokenHandle(nullptr, 0U, nullptr, nullptr, nullptr, nullptr),
            "NtTokenManagerCreateCompositionTokenHandle_null");
        ExpectNtErr(
            NT::InvokeNtTokenManagerCreateCompositionTokenHandle(inBuf.data(), 1U, inBuf.data(), inBuf.data(), inBuf.data(), outBuf.data()),
            "NtTokenManagerCreateCompositionTokenHandle_invalid");

        ExpectNtErr(
            NT::InvokeNtTokenManagerCreateFlipObjectTokenHandle(nullptr, nullptr, nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr),
            "NtTokenManagerCreateFlipObjectTokenHandle_null");
        ExpectNtErr(
            NT::InvokeNtTokenManagerCreateFlipObjectTokenHandle(badH, badH, &val64, 1U, 16U, outBuf.data(), badH, outBuf2.data(), outBuf3.data()),
            "NtTokenManagerCreateFlipObjectTokenHandle_bad_handle");

        ExpectNtErr(
            NT::InvokeNtTokenManagerOpenSectionAndEvents(nullptr, nullptr, nullptr, nullptr),
            "NtTokenManagerOpenSectionAndEvents_null");
        ExpectNtErr(
            NT::InvokeNtTokenManagerOpenSectionAndEvents(outBuf.data(), outBuf2.data(), outBuf3.data(), outBuf4.data()),
            "NtTokenManagerOpenSectionAndEvents_denied");

        ExpectNtErr(NT::InvokeNtTokenManagerThread(nullptr), "NtTokenManagerThread_null");
        ExpectNtErr(NT::InvokeNtTokenManagerThread(inBuf.data()), "NtTokenManagerThread_invalid");
    }
}

// ============================================================================
// 2. FlipObject & Build-26340 NtDxgk* Syscalls (21) + gDispatchTableValues (1)
// ============================================================================

TEST(Func_Raii_Win32u_UserCompositionAndDxgk, FlipObjectDxgk26340AndDispatchTableExport)
{
    const NT::NtHandle badH = BogusNtHandle();
    std::vector<std::uint8_t> inBuf(4096U, 0U);
    std::vector<std::uint8_t> outBuf(4096U, 0U);
    std::vector<std::uint8_t> outBuf2(4096U, 0U);
    std::uint64_t val64 = 0ULL;
    LUID luid{};

    // All 7 Build-26340-only NtDxgk* exports (ExportNotFound allowed on Build 26100)
    {
        ExpectNt26340OrErr(NT::InvokeNtDxgkAcquireExclusiveEngineAccess(nullptr), "NtDxgkAcquireExclusiveEngineAccess_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkAcquireExclusiveEngineAccess(inBuf.data()), "NtDxgkAcquireExclusiveEngineAccess_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkCheckEngineAccess(nullptr), "NtDxgkCheckEngineAccess_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkCheckEngineAccess(inBuf.data()), "NtDxgkCheckEngineAccess_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkDDisplayEnum2(0U), "NtDxgkDDisplayEnum2_zero");
        ExpectNt26340OrErr(NT::InvokeNtDxgkDDisplayEnum2(std::bit_cast<NT::ULongPtr>(inBuf.data())), "NtDxgkDDisplayEnum2_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkGetContextQos(nullptr), "NtDxgkGetContextQos_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkGetContextQos(inBuf.data()), "NtDxgkGetContextQos_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkMapProcessDebugBlob(nullptr), "NtDxgkMapProcessDebugBlob_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkMapProcessDebugBlob(inBuf.data()), "NtDxgkMapProcessDebugBlob_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkSetContextQosOverride(nullptr), "NtDxgkSetContextQosOverride_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkSetContextQosOverride(inBuf.data()), "NtDxgkSetContextQosOverride_invalid");

        ExpectNt26340OrErr(NT::InvokeNtDxgkUnmapProcessDebugBlob(nullptr), "NtDxgkUnmapProcessDebugBlob_null");
        ExpectNt26340OrErr(NT::InvokeNtDxgkUnmapProcessDebugBlob(inBuf.data()), "NtDxgkUnmapProcessDebugBlob_invalid");
    }

    // All 14 d0 NtFlipObject* syscalls (>= 2 distinct boundary calls each)
    {
        ExpectNtErr(NT::InvokeNtFlipObjectAddContent(nullptr, nullptr, 0U, nullptr), "NtFlipObjectAddContent_null");
        ExpectNtErr(NT::InvokeNtFlipObjectAddContent(badH, inBuf.data(), 16U, outBuf.data()), "NtFlipObjectAddContent_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectAddPoolBuffer(nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "NtFlipObjectAddPoolBuffer_null");
        ExpectNtErr(NT::InvokeNtFlipObjectAddPoolBuffer(badH, inBuf.data(), badH, &luid, 16U, outBuf.data()), "NtFlipObjectAddPoolBuffer_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectConsumerAdjustUsageReference(nullptr, nullptr, 0U), "NtFlipObjectConsumerAdjustUsageReference_null");
        ExpectNtErr(NT::InvokeNtFlipObjectConsumerAdjustUsageReference(badH, inBuf.data(), 1U), "NtFlipObjectConsumerAdjustUsageReference_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectConsumerBeginProcessPresent(nullptr, nullptr, nullptr), "NtFlipObjectConsumerBeginProcessPresent_null");
        ExpectNtErr(NT::InvokeNtFlipObjectConsumerBeginProcessPresent(badH, outBuf.data(), outBuf2.data()), "NtFlipObjectConsumerBeginProcessPresent_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectConsumerQueryBufferInfo(nullptr, nullptr, nullptr, nullptr), "NtFlipObjectConsumerQueryBufferInfo_null");
        ExpectNtErr(NT::InvokeNtFlipObjectConsumerQueryBufferInfo(badH, inBuf.data(), outBuf.data(), &val64), "NtFlipObjectConsumerQueryBufferInfo_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectDisconnectEndpoint(nullptr, 0U), "NtFlipObjectDisconnectEndpoint_null");
        ExpectNtErr(NT::InvokeNtFlipObjectDisconnectEndpoint(badH, 1U), "NtFlipObjectDisconnectEndpoint_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectEnablePresentStatisticsType(nullptr, 0U, 0U), "NtFlipObjectEnablePresentStatisticsType_null");
        ExpectNtErr(NT::InvokeNtFlipObjectEnablePresentStatisticsType(badH, 1U, 1U), "NtFlipObjectEnablePresentStatisticsType_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectOpen(nullptr, 0U, nullptr, nullptr), "NtFlipObjectOpen_null");
        ExpectNtErr(NT::InvokeNtFlipObjectOpen(badH, 1U, outBuf.data(), outBuf2.data()), "NtFlipObjectOpen_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectQueryBufferAvailableEvent(nullptr, nullptr, nullptr), "NtFlipObjectQueryBufferAvailableEvent_null");
        ExpectNtErr(NT::InvokeNtFlipObjectQueryBufferAvailableEvent(badH, inBuf.data(), &val64), "NtFlipObjectQueryBufferAvailableEvent_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectQueryEndpointConnected(nullptr, 0U, nullptr), "NtFlipObjectQueryEndpointConnected_null");
        ExpectNtErr(NT::InvokeNtFlipObjectQueryEndpointConnected(badH, 1U, outBuf.data()), "NtFlipObjectQueryEndpointConnected_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectQueryLostEvent(nullptr, nullptr), "NtFlipObjectQueryLostEvent_null");
        ExpectNtErr(NT::InvokeNtFlipObjectQueryLostEvent(badH, outBuf.data()), "NtFlipObjectQueryLostEvent_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectQueryNextMessageToProducer(nullptr, nullptr), "NtFlipObjectQueryNextMessageToProducer_null");
        ExpectNtErr(NT::InvokeNtFlipObjectQueryNextMessageToProducer(badH, outBuf.data()), "NtFlipObjectQueryNextMessageToProducer_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectReadNextMessageToProducer(nullptr, nullptr, nullptr), "NtFlipObjectReadNextMessageToProducer_null");
        ExpectNtErr(NT::InvokeNtFlipObjectReadNextMessageToProducer(badH, outBuf.data(), outBuf2.data()), "NtFlipObjectReadNextMessageToProducer_bad_handle");

        ExpectNtErr(NT::InvokeNtFlipObjectSetContent(nullptr, nullptr, nullptr, 0U, nullptr), "NtFlipObjectSetContent_null");
        ExpectNtErr(NT::InvokeNtFlipObjectSetContent(badH, inBuf.data(), inBuf.data(), 16U, outBuf.data()), "NtFlipObjectSetContent_bad_handle");
    }

    // win32u!gDispatchTableValues PE data export (2nd independent live verification)
    {
        const auto dispatch = NT::ResolvegDispatchTableValues();
        ASSERT_TRUE(dispatch.has_value());
        ASSERT_NE(*dispatch, nullptr);
        EXPECT_NE(std::bit_cast<std::uintptr_t>(*dispatch), 0U);
    }
}
} // namespace
} // namespace CbNt::Native::Tests
