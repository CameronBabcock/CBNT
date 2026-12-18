#pragma once

/// @file Win32uUser.h
/// @brief Win32k USER subsystem system calls (NtUser*, W32pServiceTable).
/// @note Contains 725 verified W32pServiceTable syscalls for Windows 11 Build 10.0.26340.10032 (x64).
///       Every signature matches W32pArgumentTable `sa` exactly; runtime calls resolve dynamically.

#include "NtCommon.h"
#include "NtEnums.h"
#include "NtPebTeb.h"
#include "NtStructs.h"
#include "Win32uTypes.h"

namespace CbNt::Native
{
/// @brief Win32k/DXGK system call `NtUserAcquireIAMKey` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13AB, `sa=0`).
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAcquireIAMKey` (0x2372A0), ordinal 786, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAcquireIAMKey = ULongPtr(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtUserAcquireIAMKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAcquireIAMKey, NativeError> ResolveNtUserAcquireIAMKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAcquireIAMKey>(s_cache, ModuleNames::Win32u, "NtUserAcquireIAMKey");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAcquireIAMKey(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserAcquireIAMKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserAcquireInteractiveControlBackgroundAccess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13AC, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param value2 [in,optional] Source type `ULONG`.
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAcquireInteractiveControlBackgroundAccess` (0x238350), ordinal 787, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAcquireInteractiveControlBackgroundAccess = ULongPtr(CBNT_NTAPI*)(std::uint32_t value, std::uint32_t value2, HWND windowHandle);
/// @brief Dynamically resolves `NtUserAcquireInteractiveControlBackgroundAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAcquireInteractiveControlBackgroundAccess, NativeError> ResolveNtUserAcquireInteractiveControlBackgroundAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAcquireInteractiveControlBackgroundAccess>(s_cache, ModuleNames::Win32u, "NtUserAcquireInteractiveControlBackgroundAccess");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAcquireInteractiveControlBackgroundAccess(std::uint32_t value, std::uint32_t value2, HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserAcquireInteractiveControlBackgroundAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserActivateKeyboardLayout` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1109, `sa=0`).
/// @param hkl [in] Source type `HKL`.
/// @param flags [in] Source type `UINT`.
/// @return `HKL`
/// @note Kernel stub: `win32kbase.sys!NtUserActivateKeyboardLayout` (0x1D5BA0), ordinal 788, source `sdk_header:WinUser.h(ActivateKeyboardLayout)`.
using TFnNtUserActivateKeyboardLayout = HKL(CBNT_NTAPI*)(HKL hkl, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserActivateKeyboardLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserActivateKeyboardLayout, NativeError> ResolveNtUserActivateKeyboardLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserActivateKeyboardLayout>(s_cache, ModuleNames::Win32u, "NtUserActivateKeyboardLayout");
}
[[nodiscard]] inline std::expected<HKL, NativeError> InvokeNtUserActivateKeyboardLayout(HKL hkl, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserActivateKeyboardLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkl, flags);
}

/// @brief Win32k/DXGK system call `NtUserAddClipboardFormatListener` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13AD, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserAddClipboardFormatListener` (0x213F10), ordinal 789, source `sdk_header:WinUser.h(AddClipboardFormatListener)`.
using TFnNtUserAddClipboardFormatListener = WinBool(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserAddClipboardFormatListener` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAddClipboardFormatListener, NativeError> ResolveNtUserAddClipboardFormatListener() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAddClipboardFormatListener>(s_cache, ModuleNames::Win32u, "NtUserAddClipboardFormatListener");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserAddClipboardFormatListener(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserAddClipboardFormatListener();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserAddVisualIdentifier` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13AE, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserAddVisualIdentifier` (0x1D5CC0), ordinal 790, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserAddVisualIdentifier = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserAddVisualIdentifier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAddVisualIdentifier, NativeError> ResolveNtUserAddVisualIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAddVisualIdentifier>(s_cache, ModuleNames::Win32u, "NtUserAddVisualIdentifier");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAddVisualIdentifier(NtHandle objectHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserAddVisualIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserAllowSetForegroundWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13AF, `sa=0`).
/// @param processId [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserAllowSetForegroundWindow` (0x682A0), ordinal 792, source `sdk_header:WinUser.h(AllowSetForegroundWindow)`.
using TFnNtUserAllowSetForegroundWindow = WinBool(CBNT_NTAPI*)(std::uint32_t processId);
/// @brief Dynamically resolves `NtUserAllowSetForegroundWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAllowSetForegroundWindow, NativeError> ResolveNtUserAllowSetForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAllowSetForegroundWindow>(s_cache, ModuleNames::Win32u, "NtUserAllowSetForegroundWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserAllowSetForegroundWindow(std::uint32_t processId) noexcept
{
    const auto fn = ResolveNtUserAllowSetForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processId);
}

/// @brief Win32k/DXGK system call `NtUserAlterWindowStyle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10C0, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAlterWindowStyle` (0x212210), ordinal 793, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAlterWindowStyle = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr flags, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserAlterWindowStyle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAlterWindowStyle, NativeError> ResolveNtUserAlterWindowStyle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAlterWindowStyle>(s_cache, ModuleNames::Win32u, "NtUserAlterWindowStyle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAlterWindowStyle(HWND windowHandle, ULongPtr flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserAlterWindowStyle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserApplyWindowAction` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13B0, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param action [in] Source type `WINDOW_ACTION*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserApplyWindowAction` (0x2A8340), ordinal 794, source `sdk_header:WinUser.h(ApplyWindowAction)`.
using TFnNtUserApplyWindowAction = WinBool(CBNT_NTAPI*)(HWND hwnd, void* action);
/// @brief Dynamically resolves `NtUserApplyWindowAction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserApplyWindowAction, NativeError> ResolveNtUserApplyWindowAction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserApplyWindowAction>(s_cache, ModuleNames::Win32u, "NtUserApplyWindowAction");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserApplyWindowAction(HWND hwnd, void* action) noexcept
{
    const auto fn = ResolveNtUserApplyWindowAction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, action);
}

/// @brief Win32k/DXGK system call `NtUserArrangeIconicWindows` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13B1, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserArrangeIconicWindows` (0x2A87E0), ordinal 795, source `sdk_header:WinUser.h(ArrangeIconicWindows)`.
using TFnNtUserArrangeIconicWindows = std::uint32_t(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserArrangeIconicWindows` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserArrangeIconicWindows, NativeError> ResolveNtUserArrangeIconicWindows() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserArrangeIconicWindows>(s_cache, ModuleNames::Win32u, "NtUserArrangeIconicWindows");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserArrangeIconicWindows(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserArrangeIconicWindows();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserAssociateInputContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAssociateInputContext` (0x1D5FF0), ordinal 796, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAssociateInputContext = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, NtHandle objectHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtUserAssociateInputContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAssociateInputContext, NativeError> ResolveNtUserAssociateInputContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAssociateInputContext>(s_cache, ModuleNames::Win32u, "NtUserAssociateInputContext");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAssociateInputContext(HWND windowHandle, NtHandle objectHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserAssociateInputContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, objectHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserAttachThreadInput` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D9, `sa=0`).
/// @param idAttach [in] Source type `DWORD`.
/// @param idAttachTo [in] Source type `DWORD`.
/// @param attach [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserAttachThreadInput` (0x1EF6C0), ordinal 797, source `sdk_header:WinUser.h(AttachThreadInput)`.
using TFnNtUserAttachThreadInput = WinBool(CBNT_NTAPI*)(std::uint32_t idAttach, std::uint32_t idAttachTo, WinBool attach);
/// @brief Dynamically resolves `NtUserAttachThreadInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAttachThreadInput, NativeError> ResolveNtUserAttachThreadInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAttachThreadInput>(s_cache, ModuleNames::Win32u, "NtUserAttachThreadInput");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserAttachThreadInput(std::uint32_t idAttach, std::uint32_t idAttachTo, WinBool attach) noexcept
{
    const auto fn = ResolveNtUserAttachThreadInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idAttach, idAttachTo, attach);
}

/// @brief Win32k/DXGK system call `NtUserAutoPromoteMouseInPointer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B3, `sa=0`).
/// @param msg [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAutoPromoteMouseInPointer` (0xD9FE0), ordinal 798, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAutoPromoteMouseInPointer = ULongPtr(CBNT_NTAPI*)(std::uint32_t msg);
/// @brief Dynamically resolves `NtUserAutoPromoteMouseInPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAutoPromoteMouseInPointer, NativeError> ResolveNtUserAutoPromoteMouseInPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAutoPromoteMouseInPointer>(s_cache, ModuleNames::Win32u, "NtUserAutoPromoteMouseInPointer");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAutoPromoteMouseInPointer(std::uint32_t msg) noexcept
{
    const auto fn = ResolveNtUserAutoPromoteMouseInPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg);
}

/// @brief Win32k/DXGK system call `NtUserAutoRotateScreen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B4, `sa=0`).
/// @param autoRotateScreenContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserAutoRotateScreen` (0x2A8870), ordinal 799, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserAutoRotateScreen = ULongPtr(CBNT_NTAPI*)(ULongPtr autoRotateScreenContext);
/// @brief Dynamically resolves `NtUserAutoRotateScreen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAutoRotateScreen, NativeError> ResolveNtUserAutoRotateScreen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAutoRotateScreen>(s_cache, ModuleNames::Win32u, "NtUserAutoRotateScreen");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserAutoRotateScreen(ULongPtr autoRotateScreenContext) noexcept
{
    const auto fn = ResolveNtUserAutoRotateScreen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(autoRotateScreenContext);
}

/// @brief Win32k/DXGK system call `NtUserBeginDeferWindowPos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13B5, `sa=0`).
/// @param numWindows [in] Source type `int`.
/// @return `HDWP`
/// @note Kernel stub: `win32kfull.sys!NtUserBeginDeferWindowPos` (0x12CB0), ordinal 800, source `sdk_header:WinUser.h(BeginDeferWindowPos)`.
using TFnNtUserBeginDeferWindowPos = HDWP(CBNT_NTAPI*)(std::int32_t numWindows);
/// @brief Dynamically resolves `NtUserBeginDeferWindowPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBeginDeferWindowPos, NativeError> ResolveNtUserBeginDeferWindowPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBeginDeferWindowPos>(s_cache, ModuleNames::Win32u, "NtUserBeginDeferWindowPos");
}
[[nodiscard]] inline std::expected<HDWP, NativeError> InvokeNtUserBeginDeferWindowPos(std::int32_t numWindows) noexcept
{
    const auto fn = ResolveNtUserBeginDeferWindowPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numWindows);
}

/// @brief Win32k/DXGK system call `NtUserBeginLayoutUpdate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B6, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBeginLayoutUpdate` (0x1EED00), ordinal 801, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBeginLayoutUpdate = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserBeginLayoutUpdate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBeginLayoutUpdate, NativeError> ResolveNtUserBeginLayoutUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBeginLayoutUpdate>(s_cache, ModuleNames::Win32u, "NtUserBeginLayoutUpdate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBeginLayoutUpdate(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserBeginLayoutUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserBeginPaint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1015, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param paint [in] Source type `LPPAINTSTRUCT`.
/// @return `HDC`
/// @note Kernel stub: `win32kfull.sys!NtUserBeginPaint` (0x206B0), ordinal 802, source `sdk_header:WinUser.h(BeginPaint)`.
using TFnNtUserBeginPaint = HDC(CBNT_NTAPI*)(HWND wnd, void* paint);
/// @brief Dynamically resolves `NtUserBeginPaint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBeginPaint, NativeError> ResolveNtUserBeginPaint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBeginPaint>(s_cache, ModuleNames::Win32u, "NtUserBeginPaint");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtUserBeginPaint(HWND wnd, void* paint) noexcept
{
    const auto fn = ResolveNtUserBeginPaint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, paint);
}

/// @brief Win32k/DXGK system call `NtUserBitBltSysBmp` (manual-audited, Build 10.0.26340.10032 ref SSN 0x10B9, `sa=1`).
/// @param hdc [in] Source type `HDC`.
/// @param xDest [in] Source type `INT`.
/// @param yDest [in] Source type `INT`.
/// @param bitmapIndex [in] Source type `ULONG`.
/// @param rop [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserBitBltSysBmp` (0x21BF50), ordinal 803, source `manual_kernel_audit`.
using TFnNtUserBitBltSysBmp = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t xDest,
    std::int32_t yDest,
    std::uint32_t bitmapIndex,
    std::uint32_t rop);
/// @brief Dynamically resolves `NtUserBitBltSysBmp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBitBltSysBmp, NativeError> ResolveNtUserBitBltSysBmp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBitBltSysBmp>(s_cache, ModuleNames::Win32u, "NtUserBitBltSysBmp");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserBitBltSysBmp(
    HDC hdc,
    std::int32_t xDest,
    std::int32_t yDest,
    std::uint32_t bitmapIndex,
    std::uint32_t rop) noexcept
{
    const auto fn = ResolveNtUserBitBltSysBmp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, xDest, yDest, bitmapIndex, rop);
}

/// @brief Win32k/DXGK system call `NtUserBlockInput` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13B7, `sa=0`).
/// @param blockIt [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserBlockInput` (0x216520), ordinal 804, source `sdk_header:WinUser.h(BlockInput)`.
using TFnNtUserBlockInput = WinBool(CBNT_NTAPI*)(WinBool blockIt);
/// @brief Dynamically resolves `NtUserBlockInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBlockInput, NativeError> ResolveNtUserBlockInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBlockInput>(s_cache, ModuleNames::Win32u, "NtUserBlockInput");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserBlockInput(WinBool blockIt) noexcept
{
    const auto fn = ResolveNtUserBlockInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(blockIt);
}

/// @brief Win32k/DXGK system call `NtUserBroadcastImeShowStatusChange` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B8, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBroadcastImeShowStatusChange` (0x2A8940), ordinal 805, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBroadcastImeShowStatusChange = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserBroadcastImeShowStatusChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBroadcastImeShowStatusChange, NativeError> ResolveNtUserBroadcastImeShowStatusChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBroadcastImeShowStatusChange>(s_cache, ModuleNames::Win32u, "NtUserBroadcastImeShowStatusChange");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBroadcastImeShowStatusChange(HWND windowHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserBroadcastImeShowStatusChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserBroadcastThemeChangeEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13B9, `sa=0`).
/// @param themeChangeEventContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBroadcastThemeChangeEvent` (0xD8B00), ordinal 806, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBroadcastThemeChangeEvent = ULongPtr(CBNT_NTAPI*)(ULongPtr themeChangeEventContext, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserBroadcastThemeChangeEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBroadcastThemeChangeEvent, NativeError> ResolveNtUserBroadcastThemeChangeEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBroadcastThemeChangeEvent>(s_cache, ModuleNames::Win32u, "NtUserBroadcastThemeChangeEvent");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBroadcastThemeChangeEvent(ULongPtr themeChangeEventContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserBroadcastThemeChangeEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(themeChangeEventContext, parameter);
}

/// @brief Win32k/DXGK system call `NtUserBuildHimcList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13BA, `sa=0`).
/// @param outputBuffer [in,optional] Source type `ULONG_PTR`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer2 [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBuildHimcList` (0x21DE70), ordinal 807, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBuildHimcList = ULongPtr(CBNT_NTAPI*)(
    ULongPtr outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputBuffer2,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserBuildHimcList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBuildHimcList, NativeError> ResolveNtUserBuildHimcList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBuildHimcList>(s_cache, ModuleNames::Win32u, "NtUserBuildHimcList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBuildHimcList(
    ULongPtr outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputBuffer2,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserBuildHimcList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBufferLength, outputBuffer2, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserBuildHwndList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x101A, `sa=4`).
/// @param desktopHandle [in,optional] Source type `HDESK`.
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param value [in,optional] Source type `LONG`.
/// @param value2 [in] Source type `LONG`.
/// @param threadId [in,optional] Source type `ULONG`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBuildHwndList` (0x1FDC70), ordinal 808, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBuildHwndList = ULongPtr(CBNT_NTAPI*)(
    HDESK desktopHandle,
    HWND windowHandle,
    std::int32_t value,
    std::int32_t value2,
    std::uint32_t threadId,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserBuildHwndList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBuildHwndList, NativeError> ResolveNtUserBuildHwndList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBuildHwndList>(s_cache, ModuleNames::Win32u, "NtUserBuildHwndList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBuildHwndList(
    HDESK desktopHandle,
    HWND windowHandle,
    std::int32_t value,
    std::int32_t value2,
    std::uint32_t threadId,
    std::uint32_t outputBufferLength,
    void* outputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserBuildHwndList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktopHandle, windowHandle, value, value2, threadId, outputBufferLength, outputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserBuildNameList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10A0, `sa=0`).
/// @param windowStationHandle [in,optional] Source type `HWINSTA`.
/// @param outputBufferLength [in] Source type `SIZE_T`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBuildNameList` (0x17C5E0), ordinal 809, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBuildNameList = ULongPtr(CBNT_NTAPI*)(
    HWINSTA windowStationHandle,
    SizeT outputBufferLength,
    void* outputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserBuildNameList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBuildNameList, NativeError> ResolveNtUserBuildNameList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBuildNameList>(s_cache, ModuleNames::Win32u, "NtUserBuildNameList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBuildNameList(
    HWINSTA windowStationHandle,
    SizeT outputBufferLength,
    void* outputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserBuildNameList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowStationHandle, outputBufferLength, outputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserBuildPropList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13BB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserBuildPropList` (0x12B130), ordinal 810, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserBuildPropList = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled, void* outputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtUserBuildPropList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserBuildPropList, NativeError> ResolveNtUserBuildPropList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserBuildPropList>(s_cache, ModuleNames::Win32u, "NtUserBuildPropList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserBuildPropList(HWND windowHandle, ULongPtr enabled, void* outputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserBuildPropList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled, outputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserCalcMenuBar` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x108F, `sa=1`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCalcMenuBar` (0x254FB0), ordinal 811, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCalcMenuBar = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4);
/// @brief Dynamically resolves `NtUserCalcMenuBar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCalcMenuBar, NativeError> ResolveNtUserCalcMenuBar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCalcMenuBar>(s_cache, ModuleNames::Win32u, "NtUserCalcMenuBar");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCalcMenuBar(
    HWND windowHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4) noexcept
{
    const auto fn = ResolveNtUserCalcMenuBar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter, parameter2, parameter3, parameter4);
}

/// @brief Win32k/DXGK system call `NtUserCalculatePopupWindowPosition` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13BC, `sa=1`).
/// @param anchorPoint [in] Source type `const POINT*`.
/// @param windowSize [in] Source type `const SIZE*`.
/// @param flags [in] Source type `UINT`.
/// @param excludeRect [in,optional] Source type `RECT*`.
/// @param popupWindowPosition [out,optional] Source type `RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserCalculatePopupWindowPosition` (0x2550E0), ordinal 812, source `sdk_header:WinUser.h(CalculatePopupWindowPosition)`.
using TFnNtUserCalculatePopupWindowPosition = WinBool(CBNT_NTAPI*)(
    const POINT* anchorPoint,
    const SIZE* windowSize,
    std::uint32_t flags,
    RECT* excludeRect,
    RECT* popupWindowPosition);
/// @brief Dynamically resolves `NtUserCalculatePopupWindowPosition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCalculatePopupWindowPosition, NativeError> ResolveNtUserCalculatePopupWindowPosition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCalculatePopupWindowPosition>(s_cache, ModuleNames::Win32u, "NtUserCalculatePopupWindowPosition");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCalculatePopupWindowPosition(
    const POINT* anchorPoint,
    const SIZE* windowSize,
    std::uint32_t flags,
    RECT* excludeRect,
    RECT* popupWindowPosition) noexcept
{
    const auto fn = ResolveNtUserCalculatePopupWindowPosition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(anchorPoint, windowSize, flags, excludeRect, popupWindowPosition);
}

/// @brief Win32k/DXGK system call `NtUserCallMsgFilter` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1013, `sa=0`).
/// @param msg [out] Source type `LPMSG`.
/// @param code [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserCallMsgFilter` (0xD1ED0), ordinal 821, source `sdk_header:WinUser.h(CallMsgFilterW)`.
using TFnNtUserCallMsgFilter = WinBool(CBNT_NTAPI*)(void* msg, std::int32_t code);
/// @brief Dynamically resolves `NtUserCallMsgFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallMsgFilter, NativeError> ResolveNtUserCallMsgFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallMsgFilter>(s_cache, ModuleNames::Win32u, "NtUserCallMsgFilter");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCallMsgFilter(void* msg, std::int32_t code) noexcept
{
    const auto fn = ResolveNtUserCallMsgFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, code);
}

/// @brief Win32k/DXGK system call `NtUserCallNextHookEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x101C, `sa=0`).
/// @param hhk [in] Source type `HHOOK`.
/// @param code [in] Source type `int`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCallNextHookEx` (0x189D40), ordinal 822, source `sdk_header:WinUser.h(CallNextHookEx)`.
using TFnNtUserCallNextHookEx = LongPtr(CBNT_NTAPI*)(HHOOK hhk, std::int32_t code, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtUserCallNextHookEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallNextHookEx, NativeError> ResolveNtUserCallNextHookEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallNextHookEx>(s_cache, ModuleNames::Win32u, "NtUserCallNextHookEx");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtUserCallNextHookEx(HHOOK hhk, std::int32_t code, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtUserCallNextHookEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hhk, code, wParam, lParam);
}

/// @brief Win32k/DXGK system call `NtUserCanCurrentThreadChangeForeground` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13BD, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCanCurrentThreadChangeForeground` (0x2A8A10), ordinal 827, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCanCurrentThreadChangeForeground = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCanCurrentThreadChangeForeground` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCanCurrentThreadChangeForeground, NativeError> ResolveNtUserCanCurrentThreadChangeForeground() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCanCurrentThreadChangeForeground>(s_cache, ModuleNames::Win32u, "NtUserCanCurrentThreadChangeForeground");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCanCurrentThreadChangeForeground() noexcept
{
    const auto fn = ResolveNtUserCanCurrentThreadChangeForeground();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCancelQueueEventCompletionPacket` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13BE, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCancelQueueEventCompletionPacket` (0x2A8A80), ordinal 828, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCancelQueueEventCompletionPacket = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCancelQueueEventCompletionPacket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCancelQueueEventCompletionPacket, NativeError> ResolveNtUserCancelQueueEventCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCancelQueueEventCompletionPacket>(s_cache, ModuleNames::Win32u, "NtUserCancelQueueEventCompletionPacket");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCancelQueueEventCompletionPacket() noexcept
{
    const auto fn = ResolveNtUserCancelQueueEventCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserChangeClipboardChain` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1104, `sa=0`).
/// @param wndRemove [in] Source type `HWND`.
/// @param wndNewNext [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserChangeClipboardChain` (0x228FA0), ordinal 829, source `sdk_header:WinUser.h(ChangeClipboardChain)`.
using TFnNtUserChangeClipboardChain = WinBool(CBNT_NTAPI*)(HWND wndRemove, HWND wndNewNext);
/// @brief Dynamically resolves `NtUserChangeClipboardChain` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserChangeClipboardChain, NativeError> ResolveNtUserChangeClipboardChain() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserChangeClipboardChain>(s_cache, ModuleNames::Win32u, "NtUserChangeClipboardChain");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserChangeClipboardChain(HWND wndRemove, HWND wndNewNext) noexcept
{
    const auto fn = ResolveNtUserChangeClipboardChain();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndRemove, wndNewNext);
}

/// @brief Win32k/DXGK system call `NtUserChangeDisplaySettings` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13BF, `sa=0`).
/// @param deviceName [in] Source type `PCSTR`.
/// @param source [in] Source type `const void*`.
/// @param dwflags [in] Source type `ULONG`.
/// @param param [in] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserChangeDisplaySettings` (0x1D5DB0), ordinal 830, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserChangeDisplaySettings = ULongPtr(CBNT_NTAPI*)(
    const char* deviceName,
    const void* source,
    std::uint32_t dwflags,
    void* param);
/// @brief Dynamically resolves `NtUserChangeDisplaySettings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserChangeDisplaySettings, NativeError> ResolveNtUserChangeDisplaySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserChangeDisplaySettings>(s_cache, ModuleNames::Win32u, "NtUserChangeDisplaySettings");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserChangeDisplaySettings(
    const char* deviceName,
    const void* source,
    std::uint32_t dwflags,
    void* param) noexcept
{
    const auto fn = ResolveNtUserChangeDisplaySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceName, source, dwflags, param);
}

/// @brief Win32k/DXGK system call `NtUserChangeWindowMessageFilter` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13C0, `sa=0`).
/// @param message [in] Source type `UINT`.
/// @param flag [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserChangeWindowMessageFilter` (0x255370), ordinal 831, source `sdk_header:WinUser.h(ChangeWindowMessageFilter)`.
using TFnNtUserChangeWindowMessageFilter = WinBool(CBNT_NTAPI*)(std::uint32_t message, std::uint32_t flag);
/// @brief Dynamically resolves `NtUserChangeWindowMessageFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserChangeWindowMessageFilter, NativeError> ResolveNtUserChangeWindowMessageFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserChangeWindowMessageFilter>(s_cache, ModuleNames::Win32u, "NtUserChangeWindowMessageFilter");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserChangeWindowMessageFilter(std::uint32_t message, std::uint32_t flag) noexcept
{
    const auto fn = ResolveNtUserChangeWindowMessageFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, flag);
}

/// @brief Win32k/DXGK system call `NtUserChangeWindowMessageFilterEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13C1, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param message [in] Source type `UINT`.
/// @param action [in] Source type `DWORD`.
/// @param changeFilterStruct [in,optional] Source type `PCHANGEFILTERSTRUCT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserChangeWindowMessageFilterEx` (0x255490), ordinal 832, source `sdk_header:WinUser.h(ChangeWindowMessageFilterEx)`.
using TFnNtUserChangeWindowMessageFilterEx = WinBool(CBNT_NTAPI*)(
    HWND hwnd,
    std::uint32_t message,
    std::uint32_t action,
    const void* changeFilterStruct);
/// @brief Dynamically resolves `NtUserChangeWindowMessageFilterEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserChangeWindowMessageFilterEx, NativeError> ResolveNtUserChangeWindowMessageFilterEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserChangeWindowMessageFilterEx>(s_cache, ModuleNames::Win32u, "NtUserChangeWindowMessageFilterEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserChangeWindowMessageFilterEx(
    HWND hwnd,
    std::uint32_t message,
    std::uint32_t action,
    const void* changeFilterStruct) noexcept
{
    const auto fn = ResolveNtUserChangeWindowMessageFilterEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, message, action, changeFilterStruct);
}

/// @brief Win32k/DXGK system call `NtUserCheckImeShowStatusInThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCheckImeShowStatusInThread` (0x182680), ordinal 834, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCheckImeShowStatusInThread = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserCheckImeShowStatusInThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckImeShowStatusInThread, NativeError> ResolveNtUserCheckImeShowStatusInThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckImeShowStatusInThread>(s_cache, ModuleNames::Win32u, "NtUserCheckImeShowStatusInThread");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCheckImeShowStatusInThread(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserCheckImeShowStatusInThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserCheckMenuItem` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10EF, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @param idCheckItem [in] Source type `UINT`.
/// @param check [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserCheckMenuItem` (0x255650), ordinal 835, source `sdk_header:WinUser.h(CheckMenuItem)`.
using TFnNtUserCheckMenuItem = std::uint32_t(CBNT_NTAPI*)(HMENU menu, std::uint32_t idCheckItem, std::uint32_t check);
/// @brief Dynamically resolves `NtUserCheckMenuItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckMenuItem, NativeError> ResolveNtUserCheckMenuItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckMenuItem>(s_cache, ModuleNames::Win32u, "NtUserCheckMenuItem");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserCheckMenuItem(HMENU menu, std::uint32_t idCheckItem, std::uint32_t check) noexcept
{
    const auto fn = ResolveNtUserCheckMenuItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, idCheckItem, check);
}

/// @brief Win32k/DXGK system call `NtUserCheckProcessForClipboardAccess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C3, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCheckProcessForClipboardAccess` (0x2A8AC0), ordinal 836, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCheckProcessForClipboardAccess = ULongPtr(CBNT_NTAPI*)(std::uint32_t value, void* outputPointer);
/// @brief Dynamically resolves `NtUserCheckProcessForClipboardAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckProcessForClipboardAccess, NativeError> ResolveNtUserCheckProcessForClipboardAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckProcessForClipboardAccess>(s_cache, ModuleNames::Win32u, "NtUserCheckProcessForClipboardAccess");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCheckProcessForClipboardAccess(std::uint32_t value, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserCheckProcessForClipboardAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserCheckProcessSession` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C4, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCheckProcessSession` (0x1D5F60), ordinal 837, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCheckProcessSession = ULongPtr(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtUserCheckProcessSession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckProcessSession, NativeError> ResolveNtUserCheckProcessSession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckProcessSession>(s_cache, ModuleNames::Win32u, "NtUserCheckProcessSession");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCheckProcessSession(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserCheckProcessSession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserCheckWindowThreadDesktop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C5, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param threadId [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCheckWindowThreadDesktop` (0x2A8CB0), ordinal 838, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCheckWindowThreadDesktop = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, NtHandle threadId);
/// @brief Dynamically resolves `NtUserCheckWindowThreadDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckWindowThreadDesktop, NativeError> ResolveNtUserCheckWindowThreadDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckWindowThreadDesktop>(s_cache, ModuleNames::Win32u, "NtUserCheckWindowThreadDesktop");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCheckWindowThreadDesktop(HWND windowHandle, NtHandle threadId) noexcept
{
    const auto fn = ResolveNtUserCheckWindowThreadDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, threadId);
}

/// @brief Win32k/DXGK system call `NtUserChildWindowFromPointEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13C6, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param pt [in] Source type `POINT`.
/// @param flags [in] Source type `UINT`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserChildWindowFromPointEx` (0xD7B90), ordinal 839, source `sdk_header:WinUser.h(ChildWindowFromPointEx)`.
using TFnNtUserChildWindowFromPointEx = HWND(CBNT_NTAPI*)(HWND hwnd, POINT pt, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserChildWindowFromPointEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserChildWindowFromPointEx, NativeError> ResolveNtUserChildWindowFromPointEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserChildWindowFromPointEx>(s_cache, ModuleNames::Win32u, "NtUserChildWindowFromPointEx");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserChildWindowFromPointEx(HWND hwnd, POINT pt, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserChildWindowFromPointEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pt, flags);
}

/// @brief Win32k/DXGK system call `NtUserCitSetInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C7, `sa=0`).
/// @param citSetInfoContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCitSetInfo` (0x27D50), ordinal 840, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCitSetInfo = ULongPtr(CBNT_NTAPI*)(ULongPtr citSetInfoContext, ULongPtr length);
/// @brief Dynamically resolves `NtUserCitSetInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCitSetInfo, NativeError> ResolveNtUserCitSetInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCitSetInfo>(s_cache, ModuleNames::Win32u, "NtUserCitSetInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCitSetInfo(ULongPtr citSetInfoContext, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserCitSetInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(citSetInfoContext, length);
}

/// @brief Win32k/DXGK system call `NtUserClearForeground` (manual-audited, Build 10.0.26340.10032 ref SSN 0x13C8, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserClearForeground` (0x1D1E60), ordinal 841, source `manual_kernel_audit`.
using TFnNtUserClearForeground = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserClearForeground` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserClearForeground, NativeError> ResolveNtUserClearForeground() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserClearForeground>(s_cache, ModuleNames::Win32u, "NtUserClearForeground");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserClearForeground() noexcept
{
    const auto fn = ResolveNtUserClearForeground();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserClearWakeMask` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13C9, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserClearWakeMask` (0x2A8D80), ordinal 842, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserClearWakeMask = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserClearWakeMask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserClearWakeMask, NativeError> ResolveNtUserClearWakeMask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserClearWakeMask>(s_cache, ModuleNames::Win32u, "NtUserClearWakeMask");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserClearWakeMask() noexcept
{
    const auto fn = ResolveNtUserClearWakeMask();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserClearWindowState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13CA, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserClearWindowState` (0x2A8DC0), ordinal 843, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserClearWindowState = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtUserClearWindowState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserClearWindowState, NativeError> ResolveNtUserClearWindowState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserClearWindowState>(s_cache, ModuleNames::Win32u, "NtUserClearWindowState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserClearWindowState(HWND windowHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserClearWindowState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserClipCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13CB, `sa=0`).
/// @param rect [in,optional] Source type `const RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserClipCursor` (0x65950), ordinal 844, source `sdk_header:WinUser.h(ClipCursor)`.
using TFnNtUserClipCursor = WinBool(CBNT_NTAPI*)(const RECT* rect);
/// @brief Dynamically resolves `NtUserClipCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserClipCursor, NativeError> ResolveNtUserClipCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserClipCursor>(s_cache, ModuleNames::Win32u, "NtUserClipCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserClipCursor(const RECT* rect) noexcept
{
    const auto fn = ResolveNtUserClipCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rect);
}

/// @brief Win32k/DXGK system call `NtUserCloseClipboard` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10BC, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserCloseClipboard` (0x369E0), ordinal 845, source `sdk_header:WinUser.h(CloseClipboard)`.
using TFnNtUserCloseClipboard = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCloseClipboard` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCloseClipboard, NativeError> ResolveNtUserCloseClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCloseClipboard>(s_cache, ModuleNames::Win32u, "NtUserCloseClipboard");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCloseClipboard() noexcept
{
    const auto fn = ResolveNtUserCloseClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCloseDesktop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1099, `sa=0`).
/// @param desktop [in] Source type `HDESK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserCloseDesktop` (0x140900), ordinal 846, source `sdk_header:WinUser.h(CloseDesktop)`.
using TFnNtUserCloseDesktop = WinBool(CBNT_NTAPI*)(HDESK desktop);
/// @brief Dynamically resolves `NtUserCloseDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCloseDesktop, NativeError> ResolveNtUserCloseDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCloseDesktop>(s_cache, ModuleNames::Win32u, "NtUserCloseDesktop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCloseDesktop(HDESK desktop) noexcept
{
    const auto fn = ResolveNtUserCloseDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktop);
}

/// @brief Win32k/DXGK system call `NtUserCloseWindowStation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A7, `sa=0`).
/// @param winSta [in] Source type `HWINSTA`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserCloseWindowStation` (0xE8F90), ordinal 847, source `sdk_header:WinUser.h(CloseWindowStation)`.
using TFnNtUserCloseWindowStation = WinBool(CBNT_NTAPI*)(HWINSTA winSta);
/// @brief Dynamically resolves `NtUserCloseWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCloseWindowStation, NativeError> ResolveNtUserCloseWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCloseWindowStation>(s_cache, ModuleNames::Win32u, "NtUserCloseWindowStation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCloseWindowStation(HWINSTA winSta) noexcept
{
    const auto fn = ResolveNtUserCloseWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(winSta);
}

/// @brief Win32k/DXGK system call `NtUserCompositionInputSinkLuidFromPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13CC, `sa=1`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBuffer2 [out,optional] Source type `PVOID`.
/// @param outputBuffer3 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCompositionInputSinkLuidFromPoint` (0x17C980), ordinal 848, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCompositionInputSinkLuidFromPoint = ULongPtr(CBNT_NTAPI*)(
    ULongPtr parameter,
    const void* inputBuffer,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtUserCompositionInputSinkLuidFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCompositionInputSinkLuidFromPoint, NativeError> ResolveNtUserCompositionInputSinkLuidFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCompositionInputSinkLuidFromPoint>(s_cache, ModuleNames::Win32u, "NtUserCompositionInputSinkLuidFromPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCompositionInputSinkLuidFromPoint(
    ULongPtr parameter,
    const void* inputBuffer,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtUserCompositionInputSinkLuidFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, inputBuffer, outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtUserCompositionInputSinkViewInstanceIdFromPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13CD, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCompositionInputSinkViewInstanceIdFromPoint` (0x17C3B0), ordinal 849, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCompositionInputSinkViewInstanceIdFromPoint = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserCompositionInputSinkViewInstanceIdFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCompositionInputSinkViewInstanceIdFromPoint, NativeError> ResolveNtUserCompositionInputSinkViewInstanceIdFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCompositionInputSinkViewInstanceIdFromPoint>(s_cache, ModuleNames::Win32u, "NtUserCompositionInputSinkViewInstanceIdFromPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCompositionInputSinkViewInstanceIdFromPoint(const void* inputBuffer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserCompositionInputSinkViewInstanceIdFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserConfigureActivationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13CE, `sa=1`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param activationobjectstatechangeReason [in,optional] Source type `ULONG`.
/// @param activationObjectConfigBehavior [in,optional] Source type `ULONG`.
/// @param activationObjectState [in] Source type `ULONG`.
/// @param activationObjectState2 [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserConfigureActivationObject` (0x89390), ordinal 850, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserConfigureActivationObject = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    std::uint32_t activationobjectstatechangeReason,
    std::uint32_t activationObjectConfigBehavior,
    std::uint32_t activationObjectState,
    std::uint32_t activationObjectState2);
/// @brief Dynamically resolves `NtUserConfigureActivationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConfigureActivationObject, NativeError> ResolveNtUserConfigureActivationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConfigureActivationObject>(s_cache, ModuleNames::Win32u, "NtUserConfigureActivationObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserConfigureActivationObject(
    const void* inputBuffer,
    std::uint32_t activationobjectstatechangeReason,
    std::uint32_t activationObjectConfigBehavior,
    std::uint32_t activationObjectState,
    std::uint32_t activationObjectState2) noexcept
{
    const auto fn = ResolveNtUserConfigureActivationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, activationobjectstatechangeReason, activationObjectConfigBehavior, activationObjectState, activationObjectState2);
}

/// @brief Win32k/DXGK system call `NtUserConfirmResizeCommit` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13CF, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserConfirmResizeCommit` (0x2A8E90), ordinal 851, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserConfirmResizeCommit = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserConfirmResizeCommit` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConfirmResizeCommit, NativeError> ResolveNtUserConfirmResizeCommit() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConfirmResizeCommit>(s_cache, ModuleNames::Win32u, "NtUserConfirmResizeCommit");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserConfirmResizeCommit(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserConfirmResizeCommit();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserConsoleControl` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10CC, `sa=0`).
/// @param operationClass [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserConsoleControl` (0x1BCDB0), ordinal 852, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserConsoleControl = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtUserConsoleControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConsoleControl, NativeError> ResolveNtUserConsoleControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConsoleControl>(s_cache, ModuleNames::Win32u, "NtUserConsoleControl");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserConsoleControl(
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveNtUserConsoleControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserConvertMemHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10E9, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserConvertMemHandle` (0x201CE0), ordinal 853, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserConvertMemHandle = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserConvertMemHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConvertMemHandle, NativeError> ResolveNtUserConvertMemHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConvertMemHandle>(s_cache, ModuleNames::Win32u, "NtUserConvertMemHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserConvertMemHandle(const void* inputBuffer, std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserConvertMemHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserConvertPrimaryPointerToMouseDrag` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13D0, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserConvertPrimaryPointerToMouseDrag` (0x2A8F50), ordinal 854, source `sdk_header:WinUser.h(ConvertPrimaryPointerToMouseDrag)`.
using TFnNtUserConvertPrimaryPointerToMouseDrag = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserConvertPrimaryPointerToMouseDrag` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConvertPrimaryPointerToMouseDrag, NativeError> ResolveNtUserConvertPrimaryPointerToMouseDrag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConvertPrimaryPointerToMouseDrag>(s_cache, ModuleNames::Win32u, "NtUserConvertPrimaryPointerToMouseDrag");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserConvertPrimaryPointerToMouseDrag() noexcept
{
    const auto fn = ResolveNtUserConvertPrimaryPointerToMouseDrag();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserConvertToInterceptWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13D1, `sa=0`).
/// @param topLevelWindow [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserConvertToInterceptWindow` (0x2A92E0), ordinal 855, source `sdk_header:WinUser.h(ConvertToInterceptWindow)`.
using TFnNtUserConvertToInterceptWindow = WinBool(CBNT_NTAPI*)(HWND topLevelWindow);
/// @brief Dynamically resolves `NtUserConvertToInterceptWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserConvertToInterceptWindow, NativeError> ResolveNtUserConvertToInterceptWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserConvertToInterceptWindow>(s_cache, ModuleNames::Win32u, "NtUserConvertToInterceptWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserConvertToInterceptWindow(HWND topLevelWindow) noexcept
{
    const auto fn = ResolveNtUserConvertToInterceptWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(topLevelWindow);
}

/// @brief Win32k/DXGK system call `NtUserCopyAcceleratorTable` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1027, `sa=0`).
/// @param accelSrc [in] Source type `HACCEL`.
/// @param accelDst [out,optional] Source type `LPACCEL`.
/// @param accelEntries [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserCopyAcceleratorTable` (0x1D5820), ordinal 856, source `sdk_header:WinUser.h(CopyAcceleratorTableW)`.
using TFnNtUserCopyAcceleratorTable = std::int32_t(CBNT_NTAPI*)(HACCEL accelSrc, void* accelDst, std::int32_t accelEntries);
/// @brief Dynamically resolves `NtUserCopyAcceleratorTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCopyAcceleratorTable, NativeError> ResolveNtUserCopyAcceleratorTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCopyAcceleratorTable>(s_cache, ModuleNames::Win32u, "NtUserCopyAcceleratorTable");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserCopyAcceleratorTable(HACCEL accelSrc, void* accelDst, std::int32_t accelEntries) noexcept
{
    const auto fn = ResolveNtUserCopyAcceleratorTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accelSrc, accelDst, accelEntries);
}

/// @brief Win32k/DXGK system call `NtUserCountClipboardFormats` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10FA, `sa=0`).
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserCountClipboardFormats` (0x255770), ordinal 857, source `sdk_header:WinUser.h(CountClipboardFormats)`.
using TFnNtUserCountClipboardFormats = std::int32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCountClipboardFormats` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCountClipboardFormats, NativeError> ResolveNtUserCountClipboardFormats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCountClipboardFormats>(s_cache, ModuleNames::Win32u, "NtUserCountClipboardFormats");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserCountClipboardFormats() noexcept
{
    const auto fn = ResolveNtUserCountClipboardFormats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCreateAcceleratorTable` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10DE, `sa=0`).
/// @param paccel [in] Source type `LPACCEL`.
/// @param accel [in] Source type `int`.
/// @return `HACCEL`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateAcceleratorTable` (0x1F0110), ordinal 858, source `sdk_header:WinUser.h(CreateAcceleratorTableW)`.
using TFnNtUserCreateAcceleratorTable = HACCEL(CBNT_NTAPI*)(void* paccel, std::int32_t accel);
/// @brief Dynamically resolves `NtUserCreateAcceleratorTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateAcceleratorTable, NativeError> ResolveNtUserCreateAcceleratorTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateAcceleratorTable>(s_cache, ModuleNames::Win32u, "NtUserCreateAcceleratorTable");
}
[[nodiscard]] inline std::expected<HACCEL, NativeError> InvokeNtUserCreateAcceleratorTable(void* paccel, std::int32_t accel) noexcept
{
    const auto fn = ResolveNtUserCreateAcceleratorTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(paccel, accel);
}

/// @brief Win32k/DXGK system call `NtUserCreateActivationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D2, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateActivationObject` (0x8A5F0), ordinal 859, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateActivationObject = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, const void* inputBuffer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserCreateActivationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateActivationObject, NativeError> ResolveNtUserCreateActivationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateActivationObject>(s_cache, ModuleNames::Win32u, "NtUserCreateActivationObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateActivationObject(HWND windowHandle, const void* inputBuffer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserCreateActivationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBuffer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserCreateBaseWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D3, `sa=0`).
/// @param baseWindowContext [in] Source type `ULONG_PTR`.
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateBaseWindow` (0x1D5FD0), ordinal 860, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateBaseWindow = ULongPtr(CBNT_NTAPI*)(ULongPtr baseWindowContext, SizeT numberOfBytes, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserCreateBaseWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateBaseWindow, NativeError> ResolveNtUserCreateBaseWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateBaseWindow>(s_cache, ModuleNames::Win32u, "NtUserCreateBaseWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateBaseWindow(ULongPtr baseWindowContext, SizeT numberOfBytes, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserCreateBaseWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(baseWindowContext, numberOfBytes, parameter);
}

/// @brief Win32k/DXGK system call `NtUserCreateCaret` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x102D, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param bitmap [in] Source type `HBITMAP`.
/// @param width [in] Source type `int`.
/// @param height [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateCaret` (0x623C0), ordinal 861, source `sdk_header:WinUser.h(CreateCaret)`.
using TFnNtUserCreateCaret = WinBool(CBNT_NTAPI*)(HWND wnd, HBITMAP bitmap, std::int32_t width, std::int32_t height);
/// @brief Dynamically resolves `NtUserCreateCaret` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateCaret, NativeError> ResolveNtUserCreateCaret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateCaret>(s_cache, ModuleNames::Win32u, "NtUserCreateCaret");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserCreateCaret(HWND wnd, HBITMAP bitmap, std::int32_t width, std::int32_t height) noexcept
{
    const auto fn = ResolveNtUserCreateCaret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, bitmap, width, height);
}

/// @brief Win32k/DXGK system call `NtUserCreateDCompositionHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D4, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param optionValue [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateDCompositionHwndTarget` (0xA70B0), ordinal 862, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateDCompositionHwndTarget = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t optionValue, void* outputPointer);
/// @brief Dynamically resolves `NtUserCreateDCompositionHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateDCompositionHwndTarget, NativeError> ResolveNtUserCreateDCompositionHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateDCompositionHwndTarget>(s_cache, ModuleNames::Win32u, "NtUserCreateDCompositionHwndTarget");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateDCompositionHwndTarget(HWND windowHandle, std::uint32_t optionValue, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserCreateDCompositionHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, optionValue, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserCreateDesktopEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D5, `sa=2`).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param device [in] Source type `PCWSTR`.
/// @param devmode [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param heapSize [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateDesktopEx` (0x17C640), ordinal 863, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateDesktopEx = ULongPtr(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    const wchar_t* device,
    void* devmode,
    std::uint32_t flags,
    AccessMask desiredAccess,
    std::uint32_t heapSize);
/// @brief Dynamically resolves `NtUserCreateDesktopEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateDesktopEx, NativeError> ResolveNtUserCreateDesktopEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateDesktopEx>(s_cache, ModuleNames::Win32u, "NtUserCreateDesktopEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateDesktopEx(
    ObjectAttributes* objectAttributes,
    const wchar_t* device,
    void* devmode,
    std::uint32_t flags,
    AccessMask desiredAccess,
    std::uint32_t heapSize) noexcept
{
    const auto fn = ResolveNtUserCreateDesktopEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, device, devmode, flags, desiredAccess, heapSize);
}

/// @brief Win32k/DXGK system call `NtUserCreateEmptyCursorObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D6, `sa=0`).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateEmptyCursorObject` (0x130720), ordinal 864, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateEmptyCursorObject = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `NtUserCreateEmptyCursorObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateEmptyCursorObject, NativeError> ResolveNtUserCreateEmptyCursorObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateEmptyCursorObject>(s_cache, ModuleNames::Win32u, "NtUserCreateEmptyCursorObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateEmptyCursorObject(ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserCreateEmptyCursorObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Win32k/DXGK system call `NtUserCreateInputContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D7, `sa=0`).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateInputContext` (0x1C27C0), ordinal 865, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateInputContext = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `NtUserCreateInputContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateInputContext, NativeError> ResolveNtUserCreateInputContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateInputContext>(s_cache, ModuleNames::Win32u, "NtUserCreateInputContext");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateInputContext(ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserCreateInputContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Win32k/DXGK system call `NtUserCreateLayoutSyncForHwnd` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13D8, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateLayoutSyncForHwnd` (0x2A9650), ordinal 866, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateLayoutSyncForHwnd = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserCreateLayoutSyncForHwnd` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateLayoutSyncForHwnd, NativeError> ResolveNtUserCreateLayoutSyncForHwnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateLayoutSyncForHwnd>(s_cache, ModuleNames::Win32u, "NtUserCreateLayoutSyncForHwnd");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateLayoutSyncForHwnd(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserCreateLayoutSyncForHwnd();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserCreateLocalMemHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10D8, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateLocalMemHandle` (0x1DD620), ordinal 867, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateLocalMemHandle = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserCreateLocalMemHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateLocalMemHandle, NativeError> ResolveNtUserCreateLocalMemHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateLocalMemHandle>(s_cache, ModuleNames::Win32u, "NtUserCreateLocalMemHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateLocalMemHandle(
    NtHandle objectHandle,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserCreateLocalMemHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer, outputBufferLength, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserCreateMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13D9, `sa=0`).
/// @return `HMENU`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateMenu` (0x255800), ordinal 868, source `sdk_header:WinUser.h(CreateMenu)`.
using TFnNtUserCreateMenu = HMENU(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCreateMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateMenu, NativeError> ResolveNtUserCreateMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateMenu>(s_cache, ModuleNames::Win32u, "NtUserCreateMenu");
}
[[nodiscard]] inline std::expected<HMENU, NativeError> InvokeNtUserCreateMenu() noexcept
{
    const auto fn = ResolveNtUserCreateMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCreatePalmRejectionDelayZone` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13DA, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param rect [in] Source type `const RECT*`.
/// @param objectHandle2 [in,optional] Source type `HANDLE`.
/// @param rect2 [in] Source type `const RECT*`.
/// @param value [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreatePalmRejectionDelayZone` (0x1D6110), ordinal 869, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreatePalmRejectionDelayZone = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const RECT* rect,
    NtHandle objectHandle2,
    const RECT* rect2,
    std::int32_t value);
/// @brief Dynamically resolves `NtUserCreatePalmRejectionDelayZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreatePalmRejectionDelayZone, NativeError> ResolveNtUserCreatePalmRejectionDelayZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreatePalmRejectionDelayZone>(s_cache, ModuleNames::Win32u, "NtUserCreatePalmRejectionDelayZone");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreatePalmRejectionDelayZone(
    NtHandle objectHandle,
    const RECT* rect,
    NtHandle objectHandle2,
    const RECT* rect2,
    std::int32_t value) noexcept
{
    const auto fn = ResolveNtUserCreatePalmRejectionDelayZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, rect, objectHandle2, rect2, value);
}

/// @brief Win32k/DXGK system call `NtUserCreatePopupMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13DB, `sa=0`).
/// @return `HMENU`
/// @note Kernel stub: `win32kfull.sys!NtUserCreatePopupMenu` (0x255860), ordinal 870, source `sdk_header:WinUser.h(CreatePopupMenu)`.
using TFnNtUserCreatePopupMenu = HMENU(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCreatePopupMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreatePopupMenu, NativeError> ResolveNtUserCreatePopupMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreatePopupMenu>(s_cache, ModuleNames::Win32u, "NtUserCreatePopupMenu");
}
[[nodiscard]] inline std::expected<HMENU, NativeError> InvokeNtUserCreatePopupMenu() noexcept
{
    const auto fn = ResolveNtUserCreatePopupMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCreateSyntheticPointerDevice2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13DC, `sa=0`).
/// @param params [in] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateSyntheticPointerDevice2` (0x1D6290), ordinal 871, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateSyntheticPointerDevice2 = ULongPtr(CBNT_NTAPI*)(void* params, void* outputPointer);
/// @brief Dynamically resolves `NtUserCreateSyntheticPointerDevice2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateSyntheticPointerDevice2, NativeError> ResolveNtUserCreateSyntheticPointerDevice2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateSyntheticPointerDevice2>(s_cache, ModuleNames::Win32u, "NtUserCreateSyntheticPointerDevice2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateSyntheticPointerDevice2(void* params, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserCreateSyntheticPointerDevice2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(params, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserCreateSystemThreads` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13DD, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateSystemThreads` (0x150440), ordinal 872, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateSystemThreads = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserCreateSystemThreads` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateSystemThreads, NativeError> ResolveNtUserCreateSystemThreads() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateSystemThreads>(s_cache, ModuleNames::Win32u, "NtUserCreateSystemThreads");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCreateSystemThreads() noexcept
{
    const auto fn = ResolveNtUserCreateSystemThreads();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserCreateWindowEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x106F, `sa=13`).
/// @param exStyle [in] Source type `ULONG`.
/// @param className [in] Source type `PLARGE_STRING`.
/// @param versionedClassName [in,optional] Source type `PLARGE_STRING`.
/// @param windowName [in,optional] Source type `PLARGE_STRING`.
/// @param style [in] Source type `ULONG`.
/// @param x [in] Source type `LONG`.
/// @param y [in] Source type `LONG`.
/// @param width [in] Source type `LONG`.
/// @param height [in] Source type `LONG`.
/// @param parentWindow [in,optional] Source type `HWND`.
/// @param menuHandle [in,optional] Source type `HMENU`.
/// @param instance [in,optional] Source type `PVOID`.
/// @param param [in,optional] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param activationContext [in,optional] Source type `PVOID`.
/// @param zbid [in] Source type `ULONG`.
/// @param extraParam [in,optional] Source type `PVOID`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserCreateWindowEx` (0x2558C0), ordinal 873, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCreateWindowEx = HWND(CBNT_NTAPI*)(
    std::uint32_t exStyle,
    void* className,
    void* versionedClassName,
    void* windowName,
    std::uint32_t style,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    HWND parentWindow,
    HMENU menuHandle,
    void* instance,
    void* param,
    std::uint32_t flags,
    void* activationContext,
    std::uint32_t zbid,
    void* extraParam);
/// @brief Dynamically resolves `NtUserCreateWindowEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateWindowEx, NativeError> ResolveNtUserCreateWindowEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateWindowEx>(s_cache, ModuleNames::Win32u, "NtUserCreateWindowEx");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserCreateWindowEx(
    std::uint32_t exStyle,
    void* className,
    void* versionedClassName,
    void* windowName,
    std::uint32_t style,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    HWND parentWindow,
    HMENU menuHandle,
    void* instance,
    void* param,
    std::uint32_t flags,
    void* activationContext,
    std::uint32_t zbid,
    void* extraParam) noexcept
{
    const auto fn = ResolveNtUserCreateWindowEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(exStyle, className, versionedClassName, windowName, style, x, y, width, height, parentWindow, menuHandle, instance, param, flags, activationContext, zbid, extraParam);
}

/// @brief Win32k/DXGK system call `NtUserCreateWindowStation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13DE, `sa=4`).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @param parameter6 [in] Source type `ULONG_PTR`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateWindowStation` (0x174590), ordinal 874, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateWindowStation = NtHandle(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    AccessMask desiredAccess,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6);
/// @brief Dynamically resolves `NtUserCreateWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateWindowStation, NativeError> ResolveNtUserCreateWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateWindowStation>(s_cache, ModuleNames::Win32u, "NtUserCreateWindowStation");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserCreateWindowStation(
    ObjectAttributes* objectAttributes,
    AccessMask desiredAccess,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6) noexcept
{
    const auto fn = ResolveNtUserCreateWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, desiredAccess, parameter, parameter2, parameter3, parameter4, parameter5, parameter6);
}

/// @brief Win32k/DXGK system call `NtUserCreateWindowStationEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13DF, `sa=5`).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param parameter4 [in] Source type `ULONG_PTR`.
/// @param parameter5 [in] Source type `ULONG_PTR`.
/// @param parameter6 [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kbase.sys!NtUserCreateWindowStationEx` (0x1D6F70), ordinal 875, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserCreateWindowStationEx = NtHandle(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    AccessMask desiredAccess,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserCreateWindowStationEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCreateWindowStationEx, NativeError> ResolveNtUserCreateWindowStationEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCreateWindowStationEx>(s_cache, ModuleNames::Win32u, "NtUserCreateWindowStationEx");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserCreateWindowStationEx(
    ObjectAttributes* objectAttributes,
    AccessMask desiredAccess,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    ULongPtr parameter4,
    ULongPtr parameter5,
    ULongPtr parameter6,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserCreateWindowStationEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, desiredAccess, parameter, parameter2, parameter3, parameter4, parameter5, parameter6, flags);
}

/// @brief Win32k/DXGK system call `NtUserCsDdeUninitialize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E0, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCsDdeUninitialize` (0x22FEB0), ordinal 876, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCsDdeUninitialize = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserCsDdeUninitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCsDdeUninitialize, NativeError> ResolveNtUserCsDdeUninitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCsDdeUninitialize>(s_cache, ModuleNames::Win32u, "NtUserCsDdeUninitialize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCsDdeUninitialize(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserCsDdeUninitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserCtxDisplayIOCtl` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E1, `sa=0`).
/// @param ctxDisplayIOCtlContext [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserCtxDisplayIOCtl` (0x2A9790), ordinal 877, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserCtxDisplayIOCtl = ULongPtr(CBNT_NTAPI*)(
    ULongPtr ctxDisplayIOCtlContext,
    const void* inputBuffer,
    std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserCtxDisplayIOCtl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCtxDisplayIOCtl, NativeError> ResolveNtUserCtxDisplayIOCtl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCtxDisplayIOCtl>(s_cache, ModuleNames::Win32u, "NtUserCtxDisplayIOCtl");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserCtxDisplayIOCtl(
    ULongPtr ctxDisplayIOCtlContext,
    const void* inputBuffer,
    std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserCtxDisplayIOCtl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ctxDisplayIOCtlContext, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserDWP_GetEnabledPopupOffset` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDWP_GetEnabledPopupOffset` (0x1CB530), ordinal 878, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDWP_GetEnabledPopupOffset = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserDWP_GetEnabledPopupOffset` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDWP_GetEnabledPopupOffset, NativeError> ResolveNtUserDWP_GetEnabledPopupOffset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDWP_GetEnabledPopupOffset>(s_cache, ModuleNames::Win32u, "NtUserDWP_GetEnabledPopupOffset");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDWP_GetEnabledPopupOffset(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserDWP_GetEnabledPopupOffset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserDdeInitialize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10F8, `sa=1`).
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param outputPointer3 [out] Source type `PVOID`.
/// @param afCmd [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDdeInitialize` (0x197550), ordinal 879, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDdeInitialize = ULongPtr(CBNT_NTAPI*)(
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    std::uint32_t afCmd,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserDdeInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDdeInitialize, NativeError> ResolveNtUserDdeInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDdeInitialize>(s_cache, ModuleNames::Win32u, "NtUserDdeInitialize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDdeInitialize(
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    std::uint32_t afCmd,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserDdeInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputPointer2, outputPointer3, afCmd, parameter);
}

/// @brief Win32k/DXGK system call `NtUserDefSetText` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1077, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param inputBuffer [in,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDefSetText` (0x1F7500), ordinal 880, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDefSetText = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* inputBuffer);
/// @brief Dynamically resolves `NtUserDefSetText` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDefSetText, NativeError> ResolveNtUserDefSetText() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDefSetText>(s_cache, ModuleNames::Win32u, "NtUserDefSetText");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDefSetText(HWND windowHandle, void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserDefSetText();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserDeferWindowDpiChanges` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDeferWindowDpiChanges` (0x20EC40), ordinal 881, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDeferWindowDpiChanges = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserDeferWindowDpiChanges` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDeferWindowDpiChanges, NativeError> ResolveNtUserDeferWindowDpiChanges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDeferWindowDpiChanges>(s_cache, ModuleNames::Win32u, "NtUserDeferWindowDpiChanges");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDeferWindowDpiChanges(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserDeferWindowDpiChanges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserDeferWindowPosAndBand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E4, `sa=6`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @param value [in] Source type `LONG`.
/// @param value2 [in] Source type `LONG`.
/// @param cx [in] Source type `ULONG_PTR`.
/// @param cy [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @param zbid [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDeferWindowPosAndBand` (0x1CBDC0), ordinal 882, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDeferWindowPosAndBand = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    HWND windowHandle,
    HWND windowHandle2,
    std::int32_t value,
    std::int32_t value2,
    ULongPtr cx,
    ULongPtr cy,
    std::uint32_t flags,
    std::uint32_t zbid,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserDeferWindowPosAndBand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDeferWindowPosAndBand, NativeError> ResolveNtUserDeferWindowPosAndBand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDeferWindowPosAndBand>(s_cache, ModuleNames::Win32u, "NtUserDeferWindowPosAndBand");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDeferWindowPosAndBand(
    NtHandle objectHandle,
    HWND windowHandle,
    HWND windowHandle2,
    std::int32_t value,
    std::int32_t value2,
    ULongPtr cx,
    ULongPtr cy,
    std::uint32_t flags,
    std::uint32_t zbid,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserDeferWindowPosAndBand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, windowHandle, windowHandle2, value, value2, cx, cy, flags, zbid, enabled);
}

/// @brief Win32k/DXGK system call `NtUserDelegateCapturePointers` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E5, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param outputValue [out] Source type `PULONG`.
/// @param returnLength [out] Source type `PULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDelegateCapturePointers` (0x314E0), ordinal 884, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDelegateCapturePointers = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t* outputValue,
    std::uint32_t* returnLength);
/// @brief Dynamically resolves `NtUserDelegateCapturePointers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDelegateCapturePointers, NativeError> ResolveNtUserDelegateCapturePointers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDelegateCapturePointers>(s_cache, ModuleNames::Win32u, "NtUserDelegateCapturePointers");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDelegateCapturePointers(
    std::uint32_t value,
    std::uint32_t* outputValue,
    std::uint32_t* returnLength) noexcept
{
    const auto fn = ResolveNtUserDelegateCapturePointers();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputValue, returnLength);
}

/// @brief Win32k/DXGK system call `NtUserDelegateInput` (manual-audited, Build 10.0.26340.10032 ref SSN 0x13E6, `sa=2`).
/// @param sourceThreadId [in] Source type `ULONG`.
/// @param sourceInputId [in] Source type `ULONG_PTR`.
/// @param targetInputId [in] Source type `ULONG_PTR`.
/// @param receivingHwnd [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @param reserved [reserved,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDelegateInput` (0xC090), ordinal 885, source `manual_kernel_audit`.
using TFnNtUserDelegateInput = WinBool(CBNT_NTAPI*)(
    std::uint32_t sourceThreadId,
    ULongPtr sourceInputId,
    ULongPtr targetInputId,
    HWND receivingHwnd,
    std::uint32_t flags,
    ULongPtr reserved);
/// @brief Dynamically resolves `NtUserDelegateInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDelegateInput, NativeError> ResolveNtUserDelegateInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDelegateInput>(s_cache, ModuleNames::Win32u, "NtUserDelegateInput");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDelegateInput(
    std::uint32_t sourceThreadId,
    ULongPtr sourceInputId,
    ULongPtr targetInputId,
    HWND receivingHwnd,
    std::uint32_t flags,
    ULongPtr reserved) noexcept
{
    const auto fn = ResolveNtUserDelegateInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sourceThreadId, sourceInputId, targetInputId, receivingHwnd, flags, reserved);
}

/// @brief Win32k/DXGK system call `NtUserDeleteMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10AE, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @param position [in] Source type `UINT`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDeleteMenu` (0x256040), ordinal 886, source `sdk_header:WinUser.h(DeleteMenu)`.
using TFnNtUserDeleteMenu = WinBool(CBNT_NTAPI*)(HMENU menu, std::uint32_t position, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserDeleteMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDeleteMenu, NativeError> ResolveNtUserDeleteMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDeleteMenu>(s_cache, ModuleNames::Win32u, "NtUserDeleteMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDeleteMenu(HMENU menu, std::uint32_t position, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserDeleteMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, position, flags);
}

/// @brief Win32k/DXGK system call `NtUserDeregisterShellHookWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13E7, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDeregisterShellHookWindow` (0x1B3870), ordinal 887, source `sdk_header:WinUser.h(DeregisterShellHookWindow)`.
using TFnNtUserDeregisterShellHookWindow = WinBool(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserDeregisterShellHookWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDeregisterShellHookWindow, NativeError> ResolveNtUserDeregisterShellHookWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDeregisterShellHookWindow>(s_cache, ModuleNames::Win32u, "NtUserDeregisterShellHookWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDeregisterShellHookWindow(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserDeregisterShellHookWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserDestroyAcceleratorTable` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10EA, `sa=0`).
/// @param accel [in] Source type `HACCEL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyAcceleratorTable` (0x20E470), ordinal 888, source `sdk_header:WinUser.h(DestroyAcceleratorTable)`.
using TFnNtUserDestroyAcceleratorTable = WinBool(CBNT_NTAPI*)(HACCEL accel);
/// @brief Dynamically resolves `NtUserDestroyAcceleratorTable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyAcceleratorTable, NativeError> ResolveNtUserDestroyAcceleratorTable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyAcceleratorTable>(s_cache, ModuleNames::Win32u, "NtUserDestroyAcceleratorTable");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyAcceleratorTable(HACCEL accel) noexcept
{
    const auto fn = ResolveNtUserDestroyAcceleratorTable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(accel);
}

/// @brief Win32k/DXGK system call `NtUserDestroyActivationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13E8, `sa=0`).
/// @param activationObject [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserDestroyActivationObject` (0x898A0), ordinal 889, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserDestroyActivationObject = WinBool(CBNT_NTAPI*)(const void* activationObject);
/// @brief Dynamically resolves `NtUserDestroyActivationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyActivationObject, NativeError> ResolveNtUserDestroyActivationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyActivationObject>(s_cache, ModuleNames::Win32u, "NtUserDestroyActivationObject");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyActivationObject(const void* activationObject) noexcept
{
    const auto fn = ResolveNtUserDestroyActivationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(activationObject);
}

/// @brief Win32k/DXGK system call `NtUserDestroyCaret` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13E9, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyCaret` (0x61260), ordinal 890, source `sdk_header:WinUser.h(DestroyCaret)`.
using TFnNtUserDestroyCaret = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDestroyCaret` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyCaret, NativeError> ResolveNtUserDestroyCaret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyCaret>(s_cache, ModuleNames::Win32u, "NtUserDestroyCaret");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyCaret() noexcept
{
    const auto fn = ResolveNtUserDestroyCaret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDestroyCursor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1094, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyCursor` (0x91BD0), ordinal 891, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDestroyCursor = WinBool(CBNT_NTAPI*)(NtHandle objectHandle, std::uint32_t enabled);
/// @brief Dynamically resolves `NtUserDestroyCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyCursor, NativeError> ResolveNtUserDestroyCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyCursor>(s_cache, ModuleNames::Win32u, "NtUserDestroyCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyCursor(NtHandle objectHandle, std::uint32_t enabled) noexcept
{
    const auto fn = ResolveNtUserDestroyCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserDestroyDCompositionHwndTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13EA, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyDCompositionHwndTarget` (0x10860), ordinal 892, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDestroyDCompositionHwndTarget = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserDestroyDCompositionHwndTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyDCompositionHwndTarget, NativeError> ResolveNtUserDestroyDCompositionHwndTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyDCompositionHwndTarget>(s_cache, ModuleNames::Win32u, "NtUserDestroyDCompositionHwndTarget");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyDCompositionHwndTarget(HWND windowHandle, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserDestroyDCompositionHwndTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserDestroyInputContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13EB, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyInputContext` (0x2A9920), ordinal 893, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDestroyInputContext = WinBool(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserDestroyInputContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyInputContext, NativeError> ResolveNtUserDestroyInputContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyInputContext>(s_cache, ModuleNames::Win32u, "NtUserDestroyInputContext");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyInputContext(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserDestroyInputContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserDestroyMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10CA, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyMenu` (0x256180), ordinal 894, source `sdk_header:WinUser.h(DestroyMenu)`.
using TFnNtUserDestroyMenu = WinBool(CBNT_NTAPI*)(HMENU menu);
/// @brief Dynamically resolves `NtUserDestroyMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyMenu, NativeError> ResolveNtUserDestroyMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyMenu>(s_cache, ModuleNames::Win32u, "NtUserDestroyMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyMenu(HMENU menu) noexcept
{
    const auto fn = ResolveNtUserDestroyMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu);
}

/// @brief Win32k/DXGK system call `NtUserDestroyPalmRejectionDelayZone` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13EC, `sa=0`).
/// @param delayZoneFromList [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserDestroyPalmRejectionDelayZone` (0x1D7020), ordinal 895, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserDestroyPalmRejectionDelayZone = WinBool(CBNT_NTAPI*)(std::uint32_t delayZoneFromList);
/// @brief Dynamically resolves `NtUserDestroyPalmRejectionDelayZone` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyPalmRejectionDelayZone, NativeError> ResolveNtUserDestroyPalmRejectionDelayZone() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyPalmRejectionDelayZone>(s_cache, ModuleNames::Win32u, "NtUserDestroyPalmRejectionDelayZone");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyPalmRejectionDelayZone(std::uint32_t delayZoneFromList) noexcept
{
    const auto fn = ResolveNtUserDestroyPalmRejectionDelayZone();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(delayZoneFromList);
}

/// @brief Win32k/DXGK system call `NtUserDestroyWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1095, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDestroyWindow` (0x106C90), ordinal 896, source `sdk_header:WinUser.h(DestroyWindow)`.
using TFnNtUserDestroyWindow = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserDestroyWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDestroyWindow, NativeError> ResolveNtUserDestroyWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDestroyWindow>(s_cache, ModuleNames::Win32u, "NtUserDestroyWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDestroyWindow(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserDestroyWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserDisableImmersiveOwner` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13ED, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDisableImmersiveOwner` (0x2A99C0), ordinal 898, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDisableImmersiveOwner = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserDisableImmersiveOwner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisableImmersiveOwner, NativeError> ResolveNtUserDisableImmersiveOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisableImmersiveOwner>(s_cache, ModuleNames::Win32u, "NtUserDisableImmersiveOwner");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDisableImmersiveOwner(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserDisableImmersiveOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserDisableProcessWindowFiltering` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13EE, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDisableProcessWindowFiltering` (0x20C5C0), ordinal 899, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDisableProcessWindowFiltering = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDisableProcessWindowFiltering` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisableProcessWindowFiltering, NativeError> ResolveNtUserDisableProcessWindowFiltering() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisableProcessWindowFiltering>(s_cache, ModuleNames::Win32u, "NtUserDisableProcessWindowFiltering");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDisableProcessWindowFiltering() noexcept
{
    const auto fn = ResolveNtUserDisableProcessWindowFiltering();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDisableProcessWindowsGhosting` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13EF, `sa=0`).
/// @return `void`
/// @note Kernel stub: `win32kfull.sys!NtUserDisableProcessWindowsGhosting` (0x229430), ordinal 900, source `sdk_header:WinUser.h(DisableProcessWindowsGhosting)`.
using TFnNtUserDisableProcessWindowsGhosting = void(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDisableProcessWindowsGhosting` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisableProcessWindowsGhosting, NativeError> ResolveNtUserDisableProcessWindowsGhosting() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisableProcessWindowsGhosting>(s_cache, ModuleNames::Win32u, "NtUserDisableProcessWindowsGhosting");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeNtUserDisableProcessWindowsGhosting() noexcept
{
    const auto fn = ResolveNtUserDisableProcessWindowsGhosting();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)();
    return {};
}

/// @brief Win32k/DXGK system call `NtUserDisableThreadIme` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F0, `sa=0`).
/// @param threadImeEnabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDisableThreadIme` (0x20F330), ordinal 901, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDisableThreadIme = ULongPtr(CBNT_NTAPI*)(ULongPtr threadImeEnabled);
/// @brief Dynamically resolves `NtUserDisableThreadIme` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisableThreadIme, NativeError> ResolveNtUserDisableThreadIme() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisableThreadIme>(s_cache, ModuleNames::Win32u, "NtUserDisableThreadIme");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDisableThreadIme(ULongPtr threadImeEnabled) noexcept
{
    const auto fn = ResolveNtUserDisableThreadIme();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadImeEnabled);
}

/// @brief Win32k/DXGK system call `NtUserDiscardPointerFrameMessages` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F1, `sa=0`).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDiscardPointerFrameMessages` (0x208DD0), ordinal 902, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDiscardPointerFrameMessages = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `NtUserDiscardPointerFrameMessages` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDiscardPointerFrameMessages, NativeError> ResolveNtUserDiscardPointerFrameMessages() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDiscardPointerFrameMessages>(s_cache, ModuleNames::Win32u, "NtUserDiscardPointerFrameMessages");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDiscardPointerFrameMessages(ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserDiscardPointerFrameMessages();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Win32k/DXGK system call `NtUserDispatchMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1031, `sa=0`).
/// @param msg [in] Source type `const MSG*`.
/// @return `LongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDispatchMessage` (0x3B8F0), ordinal 903, source `sdk_header:WinUser.h(DispatchMessageW)`.
using TFnNtUserDispatchMessage = LongPtr(CBNT_NTAPI*)(const void* msg);
/// @brief Dynamically resolves `NtUserDispatchMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDispatchMessage, NativeError> ResolveNtUserDispatchMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDispatchMessage>(s_cache, ModuleNames::Win32u, "NtUserDispatchMessage");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtUserDispatchMessage(const void* msg) noexcept
{
    const auto fn = ResolveNtUserDispatchMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg);
}

/// @brief Win32k/DXGK system call `NtUserDisplayConfigGetDeviceInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13F2, `sa=0`).
/// @param requestPacket [out] Source type `DISPLAYCONFIG_DEVICE_INFO_HEADER*`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserDisplayConfigGetDeviceInfo` (0xCD3F0), ordinal 904, source `sdk_header:WinUser.h(DisplayConfigGetDeviceInfo)`.
using TFnNtUserDisplayConfigGetDeviceInfo = std::int32_t(CBNT_NTAPI*)(void* requestPacket);
/// @brief Dynamically resolves `NtUserDisplayConfigGetDeviceInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisplayConfigGetDeviceInfo, NativeError> ResolveNtUserDisplayConfigGetDeviceInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisplayConfigGetDeviceInfo>(s_cache, ModuleNames::Win32u, "NtUserDisplayConfigGetDeviceInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserDisplayConfigGetDeviceInfo(void* requestPacket) noexcept
{
    const auto fn = ResolveNtUserDisplayConfigGetDeviceInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(requestPacket);
}

/// @brief Win32k/DXGK system call `NtUserDisplayConfigSetDeviceInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13F3, `sa=0`).
/// @param setPacket [in] Source type `DISPLAYCONFIG_DEVICE_INFO_HEADER*`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserDisplayConfigSetDeviceInfo` (0x1D7110), ordinal 905, source `sdk_header:WinUser.h(DisplayConfigSetDeviceInfo)`.
using TFnNtUserDisplayConfigSetDeviceInfo = std::int32_t(CBNT_NTAPI*)(void* setPacket);
/// @brief Dynamically resolves `NtUserDisplayConfigSetDeviceInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDisplayConfigSetDeviceInfo, NativeError> ResolveNtUserDisplayConfigSetDeviceInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDisplayConfigSetDeviceInfo>(s_cache, ModuleNames::Win32u, "NtUserDisplayConfigSetDeviceInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserDisplayConfigSetDeviceInfo(void* setPacket) noexcept
{
    const auto fn = ResolveNtUserDisplayConfigSetDeviceInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(setPacket);
}

/// @brief Win32k/DXGK system call `NtUserDoInitMessagePumpHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F4, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDoInitMessagePumpHook` (0x21BBC0), ordinal 906, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDoInitMessagePumpHook = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDoInitMessagePumpHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDoInitMessagePumpHook, NativeError> ResolveNtUserDoInitMessagePumpHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDoInitMessagePumpHook>(s_cache, ModuleNames::Win32u, "NtUserDoInitMessagePumpHook");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDoInitMessagePumpHook() noexcept
{
    const auto fn = ResolveNtUserDoInitMessagePumpHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDoMenuOperation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F5, `sa=0`).
/// @param outputStruct [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDoMenuOperation` (0x2A9AC0), ordinal 907, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDoMenuOperation = ULongPtr(CBNT_NTAPI*)(void* outputStruct);
/// @brief Dynamically resolves `NtUserDoMenuOperation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDoMenuOperation, NativeError> ResolveNtUserDoMenuOperation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDoMenuOperation>(s_cache, ModuleNames::Win32u, "NtUserDoMenuOperation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDoMenuOperation(void* outputStruct) noexcept
{
    const auto fn = ResolveNtUserDoMenuOperation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputStruct);
}

/// @brief Win32k/DXGK system call `NtUserDoSoundConnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F6, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDoSoundConnect` (0x216800), ordinal 908, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDoSoundConnect = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDoSoundConnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDoSoundConnect, NativeError> ResolveNtUserDoSoundConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDoSoundConnect>(s_cache, ModuleNames::Win32u, "NtUserDoSoundConnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDoSoundConnect() noexcept
{
    const auto fn = ResolveNtUserDoSoundConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDoSoundDisconnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F7, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDoSoundDisconnect` (0x2167E0), ordinal 909, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDoSoundDisconnect = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDoSoundDisconnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDoSoundDisconnect, NativeError> ResolveNtUserDoSoundDisconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDoSoundDisconnect>(s_cache, ModuleNames::Win32u, "NtUserDoSoundDisconnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDoSoundDisconnect() noexcept
{
    const auto fn = ResolveNtUserDoSoundDisconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDoUninitMessagePumpHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F8, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDoUninitMessagePumpHook` (0x234340), ordinal 910, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDoUninitMessagePumpHook = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDoUninitMessagePumpHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDoUninitMessagePumpHook, NativeError> ResolveNtUserDoUninitMessagePumpHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDoUninitMessagePumpHook>(s_cache, ModuleNames::Win32u, "NtUserDoUninitMessagePumpHook");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDoUninitMessagePumpHook() noexcept
{
    const auto fn = ResolveNtUserDoUninitMessagePumpHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDownlevelTouchpad` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13F9, `sa=0`).
/// @param frameFromId [in] Source type `USHORT`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserDownlevelTouchpad` (0xBBA30), ordinal 911, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserDownlevelTouchpad = ULongPtr(CBNT_NTAPI*)(std::uint16_t frameFromId, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserDownlevelTouchpad` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDownlevelTouchpad, NativeError> ResolveNtUserDownlevelTouchpad() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDownlevelTouchpad>(s_cache, ModuleNames::Win32u, "NtUserDownlevelTouchpad");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDownlevelTouchpad(std::uint16_t frameFromId, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserDownlevelTouchpad();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(frameFromId, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserDragDetect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13FA, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param pt [in] Source type `POINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDragDetect` (0x2AA330), ordinal 912, source `sdk_header:WinUser.h(DragDetect)`.
using TFnNtUserDragDetect = WinBool(CBNT_NTAPI*)(HWND hwnd, POINT pt);
/// @brief Dynamically resolves `NtUserDragDetect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDragDetect, NativeError> ResolveNtUserDragDetect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDragDetect>(s_cache, ModuleNames::Win32u, "NtUserDragDetect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDragDetect(HWND hwnd, POINT pt) noexcept
{
    const auto fn = ResolveNtUserDragDetect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pt);
}

/// @brief Win32k/DXGK system call `NtUserDragObject` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13FB, `sa=1`).
/// @param hwndParent [in] Source type `HWND`.
/// @param hwndFrom [in,optional] Source type `HWND`.
/// @param fmt [in] Source type `UINT`.
/// @param data [in] Source type `ULONG_PTR`.
/// @param hcur [in,optional] Source type `HCURSOR`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserDragObject` (0x2AA3D0), ordinal 913, source `sdk_header:WinUser.h(DragObject)`.
using TFnNtUserDragObject = std::uint32_t(CBNT_NTAPI*)(
    HWND hwndParent,
    HWND hwndFrom,
    std::uint32_t fmt,
    ULongPtr data,
    HCURSOR hcur);
/// @brief Dynamically resolves `NtUserDragObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDragObject, NativeError> ResolveNtUserDragObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDragObject>(s_cache, ModuleNames::Win32u, "NtUserDragObject");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserDragObject(
    HWND hwndParent,
    HWND hwndFrom,
    std::uint32_t fmt,
    ULongPtr data,
    HCURSOR hcur) noexcept
{
    const auto fn = ResolveNtUserDragObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, hwndFrom, fmt, data, hcur);
}

/// @brief Win32k/DXGK system call `NtUserDrainThreadCoreMessagingCompletions` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13FC, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDrainThreadCoreMessagingCompletions` (0x2AA510), ordinal 914, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDrainThreadCoreMessagingCompletions = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDrainThreadCoreMessagingCompletions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrainThreadCoreMessagingCompletions, NativeError> ResolveNtUserDrainThreadCoreMessagingCompletions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrainThreadCoreMessagingCompletions>(s_cache, ModuleNames::Win32u, "NtUserDrainThreadCoreMessagingCompletions");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDrainThreadCoreMessagingCompletions() noexcept
{
    const auto fn = ResolveNtUserDrainThreadCoreMessagingCompletions();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDrainThreadCoreMessagingCompletions2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x13FD, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDrainThreadCoreMessagingCompletions2` (0x40940), ordinal 915, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDrainThreadCoreMessagingCompletions2 = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserDrainThreadCoreMessagingCompletions2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrainThreadCoreMessagingCompletions2, NativeError> ResolveNtUserDrainThreadCoreMessagingCompletions2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrainThreadCoreMessagingCompletions2>(s_cache, ModuleNames::Win32u, "NtUserDrainThreadCoreMessagingCompletions2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDrainThreadCoreMessagingCompletions2(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserDrainThreadCoreMessagingCompletions2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserDrawAnimatedRects` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13FE, `sa=0`).
/// @param hwnd [in,optional] Source type `HWND`.
/// @param idAni [in] Source type `int`.
/// @param from [in] Source type `const RECT*`.
/// @param to [in] Source type `const RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawAnimatedRects` (0x2AA550), ordinal 916, source `sdk_header:WinUser.h(DrawAnimatedRects)`.
using TFnNtUserDrawAnimatedRects = WinBool(CBNT_NTAPI*)(HWND hwnd, std::int32_t idAni, const RECT* from, const RECT* to);
/// @brief Dynamically resolves `NtUserDrawAnimatedRects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawAnimatedRects, NativeError> ResolveNtUserDrawAnimatedRects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawAnimatedRects>(s_cache, ModuleNames::Win32u, "NtUserDrawAnimatedRects");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDrawAnimatedRects(HWND hwnd, std::int32_t idAni, const RECT* from, const RECT* to) noexcept
{
    const auto fn = ResolveNtUserDrawAnimatedRects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, idAni, from, to);
}

/// @brief Win32k/DXGK system call `NtUserDrawCaption` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x13FF, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param hdc [in] Source type `HDC`.
/// @param rect [in] Source type `const RECT*`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawCaption` (0x2AA650), ordinal 917, source `sdk_header:WinUser.h(DrawCaption)`.
using TFnNtUserDrawCaption = WinBool(CBNT_NTAPI*)(HWND hwnd, HDC hdc, const RECT* rect, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserDrawCaption` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawCaption, NativeError> ResolveNtUserDrawCaption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawCaption>(s_cache, ModuleNames::Win32u, "NtUserDrawCaption");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDrawCaption(HWND hwnd, HDC hdc, const RECT* rect, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserDrawCaption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, hdc, rect, flags);
}

/// @brief Win32k/DXGK system call `NtUserDrawCaptionTemp` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1400, `sa=3`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param dcHandle [in] Source type `HDC`.
/// @param captionTempData [in] Source type `ULONG_PTR`.
/// @param fontHandle [in] Source type `HFONT`.
/// @param objectHandle [in,optional] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawCaptionTemp` (0x2AA750), ordinal 918, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDrawCaptionTemp = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    HDC dcHandle,
    ULongPtr captionTempData,
    HFONT fontHandle,
    NtHandle objectHandle,
    const std::uint32_t* inputBuffer,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserDrawCaptionTemp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawCaptionTemp, NativeError> ResolveNtUserDrawCaptionTemp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawCaptionTemp>(s_cache, ModuleNames::Win32u, "NtUserDrawCaptionTemp");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDrawCaptionTemp(
    HWND windowHandle,
    HDC dcHandle,
    ULongPtr captionTempData,
    HFONT fontHandle,
    NtHandle objectHandle,
    const std::uint32_t* inputBuffer,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserDrawCaptionTemp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, dcHandle, captionTempData, fontHandle, objectHandle, inputBuffer, flags);
}

/// @brief Win32k/DXGK system call `NtUserDrawIconEx` (manual-audited, Build 10.0.26340.10032 ref SSN 0x105A, `sa=7`).
/// @param hdc [in] Source type `HDC`.
/// @param xLeft [in] Source type `INT`.
/// @param yTop [in] Source type `INT`.
/// @param icon [in] Source type `HICON`.
/// @param cxWidth [in] Source type `INT`.
/// @param cyHeight [in] Source type `INT`.
/// @param istepIfAniCur [in] Source type `ULONG`.
/// @param hbrFlickerFreeDraw [in,optional] Source type `HBRUSH`.
/// @param diFlags [in] Source type `ULONG`.
/// @param meta [in] Source type `BOOL`.
/// @param pdiData [out,optional] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawIconEx` (0x90970), ordinal 919, source `manual_kernel_audit`.
using TFnNtUserDrawIconEx = WinBool(CBNT_NTAPI*)(
    HDC hdc,
    std::int32_t xLeft,
    std::int32_t yTop,
    HICON icon,
    std::int32_t cxWidth,
    std::int32_t cyHeight,
    std::uint32_t istepIfAniCur,
    HBRUSH hbrFlickerFreeDraw,
    std::uint32_t diFlags,
    WinBool meta,
    void* pdiData);
/// @brief Dynamically resolves `NtUserDrawIconEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawIconEx, NativeError> ResolveNtUserDrawIconEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawIconEx>(s_cache, ModuleNames::Win32u, "NtUserDrawIconEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDrawIconEx(
    HDC hdc,
    std::int32_t xLeft,
    std::int32_t yTop,
    HICON icon,
    std::int32_t cxWidth,
    std::int32_t cyHeight,
    std::uint32_t istepIfAniCur,
    HBRUSH hbrFlickerFreeDraw,
    std::uint32_t diFlags,
    WinBool meta,
    void* pdiData) noexcept
{
    const auto fn = ResolveNtUserDrawIconEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, xLeft, yTop, icon, cxWidth, cyHeight, istepIfAniCur, hbrFlickerFreeDraw, diFlags, meta, pdiData);
}

/// @brief Win32k/DXGK system call `NtUserDrawMenuBar` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1401, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawMenuBar` (0x2AAA40), ordinal 920, source `sdk_header:WinUser.h(DrawMenuBar)`.
using TFnNtUserDrawMenuBar = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserDrawMenuBar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawMenuBar, NativeError> ResolveNtUserDrawMenuBar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawMenuBar>(s_cache, ModuleNames::Win32u, "NtUserDrawMenuBar");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserDrawMenuBar(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserDrawMenuBar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserDrawMenuBarTemp` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1402, `sa=1`).
/// @param hwnd [in] Source type `HWND`.
/// @param hdc [in] Source type `HDC`.
/// @param rect [in] Source type `const RECT*`.
/// @param menu [in] Source type `HMENU`.
/// @param font [in,optional] Source type `HFONT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserDrawMenuBarTemp` (0x2AAB30), ordinal 921, source `manual_kernel_audit`.
using TFnNtUserDrawMenuBarTemp = std::int32_t(CBNT_NTAPI*)(HWND hwnd, HDC hdc, const RECT* rect, HMENU menu, HFONT font);
/// @brief Dynamically resolves `NtUserDrawMenuBarTemp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDrawMenuBarTemp, NativeError> ResolveNtUserDrawMenuBarTemp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDrawMenuBarTemp>(s_cache, ModuleNames::Win32u, "NtUserDrawMenuBarTemp");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserDrawMenuBarTemp(HWND hwnd, HDC hdc, const RECT* rect, HMENU menu, HFONT font) noexcept
{
    const auto fn = ResolveNtUserDrawMenuBarTemp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, hdc, rect, menu, font);
}

/// @brief Win32k/DXGK system call `NtUserDwmGetRemoteSessionOcclusionEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1403, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmGetRemoteSessionOcclusionEvent` (0x232620), ordinal 922, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmGetRemoteSessionOcclusionEvent = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDwmGetRemoteSessionOcclusionEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmGetRemoteSessionOcclusionEvent, NativeError> ResolveNtUserDwmGetRemoteSessionOcclusionEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmGetRemoteSessionOcclusionEvent>(s_cache, ModuleNames::Win32u, "NtUserDwmGetRemoteSessionOcclusionEvent");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmGetRemoteSessionOcclusionEvent() noexcept
{
    const auto fn = ResolveNtUserDwmGetRemoteSessionOcclusionEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDwmGetRemoteSessionOcclusionState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1404, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmGetRemoteSessionOcclusionState` (0x2AAB50), ordinal 923, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmGetRemoteSessionOcclusionState = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDwmGetRemoteSessionOcclusionState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmGetRemoteSessionOcclusionState, NativeError> ResolveNtUserDwmGetRemoteSessionOcclusionState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmGetRemoteSessionOcclusionState>(s_cache, ModuleNames::Win32u, "NtUserDwmGetRemoteSessionOcclusionState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmGetRemoteSessionOcclusionState() noexcept
{
    const auto fn = ResolveNtUserDwmGetRemoteSessionOcclusionState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDwmGetThreadDesktopID` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1405, `sa=0`).
/// @param dwmGetThreadDesktopIDContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmGetThreadDesktopID` (0x2AAB80), ordinal 924, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmGetThreadDesktopID = ULongPtr(CBNT_NTAPI*)(ULongPtr dwmGetThreadDesktopIDContext);
/// @brief Dynamically resolves `NtUserDwmGetThreadDesktopID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmGetThreadDesktopID, NativeError> ResolveNtUserDwmGetThreadDesktopID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmGetThreadDesktopID>(s_cache, ModuleNames::Win32u, "NtUserDwmGetThreadDesktopID");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmGetThreadDesktopID(ULongPtr dwmGetThreadDesktopIDContext) noexcept
{
    const auto fn = ResolveNtUserDwmGetThreadDesktopID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwmGetThreadDesktopIDContext);
}

/// @brief Win32k/DXGK system call `NtUserDwmKernelShutdown` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1406, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmKernelShutdown` (0x2AAC20), ordinal 925, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmKernelShutdown = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDwmKernelShutdown` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmKernelShutdown, NativeError> ResolveNtUserDwmKernelShutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmKernelShutdown>(s_cache, ModuleNames::Win32u, "NtUserDwmKernelShutdown");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmKernelShutdown() noexcept
{
    const auto fn = ResolveNtUserDwmKernelShutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDwmKernelStartup` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1407, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmKernelStartup` (0x17C4D0), ordinal 926, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmKernelStartup = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDwmKernelStartup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmKernelStartup, NativeError> ResolveNtUserDwmKernelStartup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmKernelStartup>(s_cache, ModuleNames::Win32u, "NtUserDwmKernelStartup");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmKernelStartup() noexcept
{
    const auto fn = ResolveNtUserDwmKernelStartup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserDwmLockScreenUpdates` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1408, `sa=0`).
/// @param dwmLockScreenUpdatesObject [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmLockScreenUpdates` (0x227270), ordinal 927, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmLockScreenUpdates = ULongPtr(CBNT_NTAPI*)(ULongPtr dwmLockScreenUpdatesObject);
/// @brief Dynamically resolves `NtUserDwmLockScreenUpdates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmLockScreenUpdates, NativeError> ResolveNtUserDwmLockScreenUpdates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmLockScreenUpdates>(s_cache, ModuleNames::Win32u, "NtUserDwmLockScreenUpdates");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmLockScreenUpdates(ULongPtr dwmLockScreenUpdatesObject) noexcept
{
    const auto fn = ResolveNtUserDwmLockScreenUpdates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dwmLockScreenUpdatesObject);
}

/// @brief Win32k/DXGK system call `NtUserDwmValidateWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1409, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmValidateWindow` (0x17C290), ordinal 928, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmValidateWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtUserDwmValidateWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmValidateWindow, NativeError> ResolveNtUserDwmValidateWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmValidateWindow>(s_cache, ModuleNames::Win32u, "NtUserDwmValidateWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmValidateWindow(HWND windowHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserDwmValidateWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserDwmWindowNotificationsEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x140A, `sa=0`).
/// @param value [in] Source type `LONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserDwmWindowNotificationsEnabled` (0x2AACC0), ordinal 929, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserDwmWindowNotificationsEnabled = ULongPtr(CBNT_NTAPI*)(std::int32_t value);
/// @brief Dynamically resolves `NtUserDwmWindowNotificationsEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDwmWindowNotificationsEnabled, NativeError> ResolveNtUserDwmWindowNotificationsEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDwmWindowNotificationsEnabled>(s_cache, ModuleNames::Win32u, "NtUserDwmWindowNotificationsEnabled");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserDwmWindowNotificationsEnabled(std::int32_t value) noexcept
{
    const auto fn = ResolveNtUserDwmWindowNotificationsEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value);
}

/// @brief Win32k/DXGK system call `NtUserEmptyClipboard` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10E4, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEmptyClipboard` (0x1F6010), ordinal 930, source `sdk_header:WinUser.h(EmptyClipboard)`.
using TFnNtUserEmptyClipboard = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserEmptyClipboard` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEmptyClipboard, NativeError> ResolveNtUserEmptyClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEmptyClipboard>(s_cache, ModuleNames::Win32u, "NtUserEmptyClipboard");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEmptyClipboard() noexcept
{
    const auto fn = ResolveNtUserEmptyClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserEnableChildWindowDpiMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x140B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableChildWindowDpiMessage` (0x107B30), ordinal 931, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableChildWindowDpiMessage = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtUserEnableChildWindowDpiMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableChildWindowDpiMessage, NativeError> ResolveNtUserEnableChildWindowDpiMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableChildWindowDpiMessage>(s_cache, ModuleNames::Win32u, "NtUserEnableChildWindowDpiMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableChildWindowDpiMessage(HWND windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtUserEnableChildWindowDpiMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtUserEnableIAMAccess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x140C, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableIAMAccess` (0x69930), ordinal 932, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableIAMAccess = WinBool(CBNT_NTAPI*)(const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtUserEnableIAMAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableIAMAccess, NativeError> ResolveNtUserEnableIAMAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableIAMAccess>(s_cache, ModuleNames::Win32u, "NtUserEnableIAMAccess");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableIAMAccess(const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserEnableIAMAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserEnableMenuItem` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10BF, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @param idEnableItem [in] Source type `UINT`.
/// @param enable [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableMenuItem` (0x256270), ordinal 933, source `sdk_header:WinUser.h(EnableMenuItem)`.
using TFnNtUserEnableMenuItem = WinBool(CBNT_NTAPI*)(HMENU menu, std::uint32_t idEnableItem, std::uint32_t enable);
/// @brief Dynamically resolves `NtUserEnableMenuItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableMenuItem, NativeError> ResolveNtUserEnableMenuItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableMenuItem>(s_cache, ModuleNames::Win32u, "NtUserEnableMenuItem");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableMenuItem(HMENU menu, std::uint32_t idEnableItem, std::uint32_t enable) noexcept
{
    const auto fn = ResolveNtUserEnableMenuItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, idEnableItem, enable);
}

/// @brief Win32k/DXGK system call `NtUserEnableModernAppWindowKeyboardIntercept` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x140D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableModernAppWindowKeyboardIntercept` (0x2AAD80), ordinal 934, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableModernAppWindowKeyboardIntercept = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEnableModernAppWindowKeyboardIntercept` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableModernAppWindowKeyboardIntercept, NativeError> ResolveNtUserEnableModernAppWindowKeyboardIntercept() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableModernAppWindowKeyboardIntercept>(s_cache, ModuleNames::Win32u, "NtUserEnableModernAppWindowKeyboardIntercept");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableModernAppWindowKeyboardIntercept(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEnableModernAppWindowKeyboardIntercept();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserEnableMouseInPointer` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x140E, `sa=0`).
/// @param enable [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserEnableMouseInPointer` (0x137B60), ordinal 935, source `sdk_header:WinUser.h(EnableMouseInPointer)`.
using TFnNtUserEnableMouseInPointer = WinBool(CBNT_NTAPI*)(WinBool enable);
/// @brief Dynamically resolves `NtUserEnableMouseInPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableMouseInPointer, NativeError> ResolveNtUserEnableMouseInPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableMouseInPointer>(s_cache, ModuleNames::Win32u, "NtUserEnableMouseInPointer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableMouseInPointer(WinBool enable) noexcept
{
    const auto fn = ResolveNtUserEnableMouseInPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enable);
}

/// @brief Win32k/DXGK system call `NtUserEnableMouseInPointerForThread` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x140F, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableMouseInPointerForThread` (0x223870), ordinal 936, source `sdk_header:WinUser.h(EnableMouseInPointerForThread)`.
using TFnNtUserEnableMouseInPointerForThread = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserEnableMouseInPointerForThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableMouseInPointerForThread, NativeError> ResolveNtUserEnableMouseInPointerForThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableMouseInPointerForThread>(s_cache, ModuleNames::Win32u, "NtUserEnableMouseInPointerForThread");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableMouseInPointerForThread() noexcept
{
    const auto fn = ResolveNtUserEnableMouseInPointerForThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserEnableMouseInPointerForWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1410, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableMouseInPointerForWindow` (0x1F2770), ordinal 937, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableMouseInPointerForWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserEnableMouseInPointerForWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableMouseInPointerForWindow, NativeError> ResolveNtUserEnableMouseInPointerForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableMouseInPointerForWindow>(s_cache, ModuleNames::Win32u, "NtUserEnableMouseInPointerForWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableMouseInPointerForWindow(HWND windowHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserEnableMouseInPointerForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserEnableMouseInputForCursorSuppression` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1411, `sa=0`).
/// @param mouseInputForCursorSuppressionEnabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableMouseInputForCursorSuppression` (0x15AE60), ordinal 938, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableMouseInputForCursorSuppression = WinBool(CBNT_NTAPI*)(ULongPtr mouseInputForCursorSuppressionEnabled);
/// @brief Dynamically resolves `NtUserEnableMouseInputForCursorSuppression` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableMouseInputForCursorSuppression, NativeError> ResolveNtUserEnableMouseInputForCursorSuppression() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableMouseInputForCursorSuppression>(s_cache, ModuleNames::Win32u, "NtUserEnableMouseInputForCursorSuppression");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableMouseInputForCursorSuppression(ULongPtr mouseInputForCursorSuppressionEnabled) noexcept
{
    const auto fn = ResolveNtUserEnableMouseInputForCursorSuppression();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mouseInputForCursorSuppressionEnabled);
}

/// @brief Win32k/DXGK system call `NtUserEnableNonClientDpiScaling` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1412, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableNonClientDpiScaling` (0x1EB3A0), ordinal 939, source `sdk_header:WinUser.h(EnableNonClientDpiScaling)`.
using TFnNtUserEnableNonClientDpiScaling = WinBool(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserEnableNonClientDpiScaling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableNonClientDpiScaling, NativeError> ResolveNtUserEnableNonClientDpiScaling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableNonClientDpiScaling>(s_cache, ModuleNames::Win32u, "NtUserEnableNonClientDpiScaling");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableNonClientDpiScaling(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserEnableNonClientDpiScaling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserEnableResizeLayoutSynchronization` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1413, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableResizeLayoutSynchronization` (0x20E4F0), ordinal 941, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableResizeLayoutSynchronization = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserEnableResizeLayoutSynchronization` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableResizeLayoutSynchronization, NativeError> ResolveNtUserEnableResizeLayoutSynchronization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableResizeLayoutSynchronization>(s_cache, ModuleNames::Win32u, "NtUserEnableResizeLayoutSynchronization");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableResizeLayoutSynchronization(HWND windowHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserEnableResizeLayoutSynchronization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserEnableScrollBar` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A9, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param sBflags [in] Source type `UINT`.
/// @param arrows [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableScrollBar` (0x1EE8F0), ordinal 942, source `sdk_header:WinUser.h(EnableScrollBar)`.
using TFnNtUserEnableScrollBar = WinBool(CBNT_NTAPI*)(HWND wnd, std::uint32_t sBflags, std::uint32_t arrows);
/// @brief Dynamically resolves `NtUserEnableScrollBar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableScrollBar, NativeError> ResolveNtUserEnableScrollBar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableScrollBar>(s_cache, ModuleNames::Win32u, "NtUserEnableScrollBar");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableScrollBar(HWND wnd, std::uint32_t sBflags, std::uint32_t arrows) noexcept
{
    const auto fn = ResolveNtUserEnableScrollBar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, sBflags, arrows);
}

/// @brief Win32k/DXGK system call `NtUserEnableSessionForMMCSS` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1414, `sa=0`).
/// @param sessionForMMCSSEnabled [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableSessionForMMCSS` (0x1D1E60), ordinal 943, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableSessionForMMCSS = WinBool(CBNT_NTAPI*)(ULongPtr sessionForMMCSSEnabled);
/// @brief Dynamically resolves `NtUserEnableSessionForMMCSS` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableSessionForMMCSS, NativeError> ResolveNtUserEnableSessionForMMCSS() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableSessionForMMCSS>(s_cache, ModuleNames::Win32u, "NtUserEnableSessionForMMCSS");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableSessionForMMCSS(ULongPtr sessionForMMCSSEnabled) noexcept
{
    const auto fn = ResolveNtUserEnableSessionForMMCSS();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sessionForMMCSSEnabled);
}

/// @brief Win32k/DXGK system call `NtUserEnableShellWindowManagementBehavior` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1415, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableShellWindowManagementBehavior` (0x2AAE20), ordinal 944, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableShellWindowManagementBehavior = WinBool(CBNT_NTAPI*)(ULongPtr parameter, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserEnableShellWindowManagementBehavior` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableShellWindowManagementBehavior, NativeError> ResolveNtUserEnableShellWindowManagementBehavior() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableShellWindowManagementBehavior>(s_cache, ModuleNames::Win32u, "NtUserEnableShellWindowManagementBehavior");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableShellWindowManagementBehavior(ULongPtr parameter, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserEnableShellWindowManagementBehavior();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, flags);
}

/// @brief Win32k/DXGK system call `NtUserEnableSoftwareCursorForScreenCapture` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1416, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableSoftwareCursorForScreenCapture` (0x2AAF20), ordinal 945, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableSoftwareCursorForScreenCapture = WinBool(CBNT_NTAPI*)(std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserEnableSoftwareCursorForScreenCapture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableSoftwareCursorForScreenCapture, NativeError> ResolveNtUserEnableSoftwareCursorForScreenCapture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableSoftwareCursorForScreenCapture>(s_cache, ModuleNames::Win32u, "NtUserEnableSoftwareCursorForScreenCapture");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableSoftwareCursorForScreenCapture(std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserEnableSoftwareCursorForScreenCapture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue);
}

/// @brief Win32k/DXGK system call `NtUserEnableSynchronizedLayout` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1417, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableSynchronizedLayout` (0x2AAFB0), ordinal 946, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableSynchronizedLayout = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserEnableSynchronizedLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableSynchronizedLayout, NativeError> ResolveNtUserEnableSynchronizedLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableSynchronizedLayout>(s_cache, ModuleNames::Win32u, "NtUserEnableSynchronizedLayout");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableSynchronizedLayout(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserEnableSynchronizedLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserEnableTouchPad` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1418, `sa=0`).
/// @param handle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserEnableTouchPad` (0x1D7470), ordinal 947, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserEnableTouchPad = WinBool(CBNT_NTAPI*)(NtHandle handle);
/// @brief Dynamically resolves `NtUserEnableTouchPad` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableTouchPad, NativeError> ResolveNtUserEnableTouchPad() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableTouchPad>(s_cache, ModuleNames::Win32u, "NtUserEnableTouchPad");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableTouchPad(NtHandle handle) noexcept
{
    const auto fn = ResolveNtUserEnableTouchPad();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handle);
}

/// @brief Win32k/DXGK system call `NtUserEnableWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1419, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param enable [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableWindow` (0x22CD30), ordinal 948, source `sdk_header:WinUser.h(EnableWindow)`.
using TFnNtUserEnableWindow = WinBool(CBNT_NTAPI*)(HWND wnd, WinBool enable);
/// @brief Dynamically resolves `NtUserEnableWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableWindow, NativeError> ResolveNtUserEnableWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableWindow>(s_cache, ModuleNames::Win32u, "NtUserEnableWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableWindow(HWND wnd, WinBool enable) noexcept
{
    const auto fn = ResolveNtUserEnableWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, enable);
}

/// @brief Win32k/DXGK system call `NtUserEnableWindowGDIScaledDpiMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x141A, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `LONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableWindowGDIScaledDpiMessage` (0x2AB080), ordinal 949, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableWindowGDIScaledDpiMessage = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::int32_t value);
/// @brief Dynamically resolves `NtUserEnableWindowGDIScaledDpiMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableWindowGDIScaledDpiMessage, NativeError> ResolveNtUserEnableWindowGDIScaledDpiMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableWindowGDIScaledDpiMessage>(s_cache, ModuleNames::Win32u, "NtUserEnableWindowGDIScaledDpiMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableWindowGDIScaledDpiMessage(HWND windowHandle, std::int32_t value) noexcept
{
    const auto fn = ResolveNtUserEnableWindowGDIScaledDpiMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserEnableWindowResizeOptimization` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x141C, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableWindowResizeOptimization` (0x2053D0), ordinal 950, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableWindowResizeOptimization = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserEnableWindowResizeOptimization` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableWindowResizeOptimization, NativeError> ResolveNtUserEnableWindowResizeOptimization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableWindowResizeOptimization>(s_cache, ModuleNames::Win32u, "NtUserEnableWindowResizeOptimization");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableWindowResizeOptimization(HWND windowHandle, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserEnableWindowResizeOptimization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserEnableWindowShellWindowManagementBehavior` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x141D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnableWindowShellWindowManagementBehavior` (0x2AB120), ordinal 951, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnableWindowShellWindowManagementBehavior = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr flags, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEnableWindowShellWindowManagementBehavior` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnableWindowShellWindowManagementBehavior, NativeError> ResolveNtUserEnableWindowShellWindowManagementBehavior() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnableWindowShellWindowManagementBehavior>(s_cache, ModuleNames::Win32u, "NtUserEnableWindowShellWindowManagementBehavior");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnableWindowShellWindowManagementBehavior(HWND windowHandle, ULongPtr flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEnableWindowShellWindowManagementBehavior();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserEndDeferWindowPosEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1023, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEndDeferWindowPosEx` (0x13AB0), ordinal 952, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEndDeferWindowPosEx = WinBool(CBNT_NTAPI*)(NtHandle objectHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEndDeferWindowPosEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEndDeferWindowPosEx, NativeError> ResolveNtUserEndDeferWindowPosEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEndDeferWindowPosEx>(s_cache, ModuleNames::Win32u, "NtUserEndDeferWindowPosEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEndDeferWindowPosEx(NtHandle objectHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEndDeferWindowPosEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserEndMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x141E, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEndMenu` (0x2563F0), ordinal 953, source `sdk_header:WinUser.h(EndMenu)`.
using TFnNtUserEndMenu = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserEndMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEndMenu, NativeError> ResolveNtUserEndMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEndMenu>(s_cache, ModuleNames::Win32u, "NtUserEndMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEndMenu() noexcept
{
    const auto fn = ResolveNtUserEndMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserEndPaint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1017, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param paint [in] Source type `const PAINTSTRUCT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEndPaint` (0x205A0), ordinal 954, source `sdk_header:WinUser.h(EndPaint)`.
using TFnNtUserEndPaint = WinBool(CBNT_NTAPI*)(HWND wnd, const void* paint);
/// @brief Dynamically resolves `NtUserEndPaint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEndPaint, NativeError> ResolveNtUserEndPaint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEndPaint>(s_cache, ModuleNames::Win32u, "NtUserEndPaint");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEndPaint(HWND wnd, const void* paint) noexcept
{
    const auto fn = ResolveNtUserEndPaint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, paint);
}

/// @brief Win32k/DXGK system call `NtUserEnsureDpiDepSysMetCacheForPlateau` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x141F, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserEnsureDpiDepSysMetCacheForPlateau` (0x243B70), ordinal 955, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnsureDpiDepSysMetCacheForPlateau = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEnsureDpiDepSysMetCacheForPlateau` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnsureDpiDepSysMetCacheForPlateau, NativeError> ResolveNtUserEnsureDpiDepSysMetCacheForPlateau() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnsureDpiDepSysMetCacheForPlateau>(s_cache, ModuleNames::Win32u, "NtUserEnsureDpiDepSysMetCacheForPlateau");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEnsureDpiDepSysMetCacheForPlateau(ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEnsureDpiDepSysMetCacheForPlateau();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Win32k/DXGK system call `NtUserEnsureDpiMetricsForDpi` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1420, `sa=0`).
/// @param ensureDpiMetricsForDpiContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserEnsureDpiMetricsForDpi` (0x2AB210), ordinal 956, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnsureDpiMetricsForDpi = ULongPtr(CBNT_NTAPI*)(ULongPtr ensureDpiMetricsForDpiContext);
/// @brief Dynamically resolves `NtUserEnsureDpiMetricsForDpi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnsureDpiMetricsForDpi, NativeError> ResolveNtUserEnsureDpiMetricsForDpi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnsureDpiMetricsForDpi>(s_cache, ModuleNames::Win32u, "NtUserEnsureDpiMetricsForDpi");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEnsureDpiMetricsForDpi(ULongPtr ensureDpiMetricsForDpiContext) noexcept
{
    const auto fn = ResolveNtUserEnsureDpiMetricsForDpi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ensureDpiMetricsForDpiContext);
}

/// @brief Win32k/DXGK system call `NtUserEnsureDpiServerInfoForDpi` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1421, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserEnsureDpiServerInfoForDpi` (0x2AB290), ordinal 957, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnsureDpiServerInfoForDpi = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEnsureDpiServerInfoForDpi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnsureDpiServerInfoForDpi, NativeError> ResolveNtUserEnsureDpiServerInfoForDpi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnsureDpiServerInfoForDpi>(s_cache, ModuleNames::Win32u, "NtUserEnsureDpiServerInfoForDpi");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEnsureDpiServerInfoForDpi(ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEnsureDpiServerInfoForDpi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Win32k/DXGK system call `NtUserEnsureOemBitmapInfoForDpi` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1422, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserEnsureOemBitmapInfoForDpi` (0x2AB310), ordinal 958, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEnsureOemBitmapInfoForDpi = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `NtUserEnsureOemBitmapInfoForDpi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnsureOemBitmapInfoForDpi, NativeError> ResolveNtUserEnsureOemBitmapInfoForDpi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnsureOemBitmapInfoForDpi>(s_cache, ModuleNames::Win32u, "NtUserEnsureOemBitmapInfoForDpi");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEnsureOemBitmapInfoForDpi(ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserEnsureOemBitmapInfoForDpi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Win32k/DXGK system call `NtUserEnterMoveSizeLoop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1423, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param ptCursor [in] Source type `POINT`.
/// @param moveSizeCode [in] Source type `MOVESIZE_OPERATION`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserEnterMoveSizeLoop` (0x2AB390), ordinal 959, source `sdk_header:WinUser.h(EnterMoveSizeLoop)`.
using TFnNtUserEnterMoveSizeLoop = WinBool(CBNT_NTAPI*)(HWND hwnd, POINT ptCursor, std::uint32_t moveSizeCode);
/// @brief Dynamically resolves `NtUserEnterMoveSizeLoop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnterMoveSizeLoop, NativeError> ResolveNtUserEnterMoveSizeLoop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnterMoveSizeLoop>(s_cache, ModuleNames::Win32u, "NtUserEnterMoveSizeLoop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnterMoveSizeLoop(HWND hwnd, POINT ptCursor, std::uint32_t moveSizeCode) noexcept
{
    const auto fn = ResolveNtUserEnterMoveSizeLoop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, ptCursor, moveSizeCode);
}

/// @brief Win32k/DXGK system call `NtUserEnumClipboardFormats` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1424, `sa=0`).
/// @param format [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserEnumClipboardFormats` (0x37430), ordinal 960, source `sdk_header:WinUser.h(EnumClipboardFormats)`.
using TFnNtUserEnumClipboardFormats = std::uint32_t(CBNT_NTAPI*)(std::uint32_t format);
/// @brief Dynamically resolves `NtUserEnumClipboardFormats` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnumClipboardFormats, NativeError> ResolveNtUserEnumClipboardFormats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnumClipboardFormats>(s_cache, ModuleNames::Win32u, "NtUserEnumClipboardFormats");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserEnumClipboardFormats(std::uint32_t format) noexcept
{
    const auto fn = ResolveNtUserEnumClipboardFormats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format);
}

/// @brief Win32k/DXGK system call `NtUserEnumDisplayDevices` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10E3, `sa=0`).
/// @param device [in] Source type `LPCWSTR`.
/// @param devNum [in] Source type `DWORD`.
/// @param displayDevice [out] Source type `PVOID`.
/// @param flags [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserEnumDisplayDevices` (0x311B0), ordinal 961, source `sdk_header:WinUser.h(EnumDisplayDevicesW)`.
using TFnNtUserEnumDisplayDevices = WinBool(CBNT_NTAPI*)(
    const wchar_t* device,
    std::uint32_t devNum,
    void* displayDevice,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserEnumDisplayDevices` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnumDisplayDevices, NativeError> ResolveNtUserEnumDisplayDevices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnumDisplayDevices>(s_cache, ModuleNames::Win32u, "NtUserEnumDisplayDevices");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnumDisplayDevices(
    const wchar_t* device,
    std::uint32_t devNum,
    void* displayDevice,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserEnumDisplayDevices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(device, devNum, displayDevice, flags);
}

/// @brief Win32k/DXGK system call `NtUserEnumDisplayMonitors` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1045, `sa=0`).
/// @param hdc [out] Source type `PULONG`.
/// @param clip [in,optional] Source type `LPCRECT`.
/// @param enumValue [in] Source type `MONITORENUMPROC`.
/// @param data [in] Source type `LPARAM`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserEnumDisplayMonitors` (0x67FF0), ordinal 962, source `sdk_header:WinUser.h(EnumDisplayMonitors)`.
using TFnNtUserEnumDisplayMonitors = WinBool(CBNT_NTAPI*)(std::uint32_t* hdc, const RECT* clip, void* enumValue, LongPtr data);
/// @brief Dynamically resolves `NtUserEnumDisplayMonitors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnumDisplayMonitors, NativeError> ResolveNtUserEnumDisplayMonitors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnumDisplayMonitors>(s_cache, ModuleNames::Win32u, "NtUserEnumDisplayMonitors");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserEnumDisplayMonitors(std::uint32_t* hdc, const RECT* clip, void* enumValue, LongPtr data) noexcept
{
    const auto fn = ResolveNtUserEnumDisplayMonitors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, clip, enumValue, data);
}

/// @brief Win32k/DXGK system call `NtUserEnumDisplaySettings` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10FF, `sa=0`).
/// @param unicodeString [in,out] Source type `UNICODE_STRING*`.
/// @param modeNum [in,optional] Source type `ULONG`.
/// @param devicemodeW [in,out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserEnumDisplaySettings` (0x190580), ordinal 963, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserEnumDisplaySettings = ULongPtr(CBNT_NTAPI*)(
    UnicodeString* unicodeString,
    std::uint32_t modeNum,
    void* devicemodeW,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserEnumDisplaySettings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnumDisplaySettings, NativeError> ResolveNtUserEnumDisplaySettings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnumDisplaySettings>(s_cache, ModuleNames::Win32u, "NtUserEnumDisplaySettings");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEnumDisplaySettings(
    UnicodeString* unicodeString,
    std::uint32_t modeNum,
    void* devicemodeW,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserEnumDisplaySettings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unicodeString, modeNum, devicemodeW, flags);
}

/// @brief Win32k/DXGK system call `NtUserEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1425, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserEvent` (0x2AB870), ordinal 964, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserEvent = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUserEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEvent, NativeError> ResolveNtUserEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEvent>(s_cache, ModuleNames::Win32u, "NtUserEvent");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserEvent(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserExcludeUpdateRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x104B, `sa=0`).
/// @param dc [in] Source type `HDC`.
/// @param wnd [in] Source type `HWND`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserExcludeUpdateRgn` (0x20FC10), ordinal 965, source `sdk_header:WinUser.h(ExcludeUpdateRgn)`.
using TFnNtUserExcludeUpdateRgn = std::int32_t(CBNT_NTAPI*)(HDC dc, HWND wnd);
/// @brief Dynamically resolves `NtUserExcludeUpdateRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserExcludeUpdateRgn, NativeError> ResolveNtUserExcludeUpdateRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserExcludeUpdateRgn>(s_cache, ModuleNames::Win32u, "NtUserExcludeUpdateRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserExcludeUpdateRgn(HDC dc, HWND wnd) noexcept
{
    const auto fn = ResolveNtUserExcludeUpdateRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dc, wnd);
}

/// @brief Win32k/DXGK system call `NtUserFillWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1081, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserFillWindow` (0xA7950), ordinal 966, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserFillWindow = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    HWND windowHandle2,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserFillWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFillWindow, NativeError> ResolveNtUserFillWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFillWindow>(s_cache, ModuleNames::Win32u, "NtUserFillWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserFillWindow(
    HWND windowHandle,
    HWND windowHandle2,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserFillWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserFindExistingCursorIcon` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1039, `sa=0`).
/// @param existingCursorIconData [in] Source type `ULONG_PTR`.
/// @param existingCursorIconData2 [in] Source type `ULONG_PTR`.
/// @param cursorfind [in,out] Source type `PVOID`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kfull.sys!NtUserFindExistingCursorIcon` (0x177E60), ordinal 967, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserFindExistingCursorIcon = NtHandle(CBNT_NTAPI*)(
    ULongPtr existingCursorIconData,
    ULongPtr existingCursorIconData2,
    void* cursorfind);
/// @brief Dynamically resolves `NtUserFindExistingCursorIcon` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFindExistingCursorIcon, NativeError> ResolveNtUserFindExistingCursorIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFindExistingCursorIcon>(s_cache, ModuleNames::Win32u, "NtUserFindExistingCursorIcon");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserFindExistingCursorIcon(
    ULongPtr existingCursorIconData,
    ULongPtr existingCursorIconData2,
    void* cursorfind) noexcept
{
    const auto fn = ResolveNtUserFindExistingCursorIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(existingCursorIconData, existingCursorIconData2, cursorfind);
}

/// @brief Win32k/DXGK system call `NtUserFindWindowEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1067, `sa=1`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param windowHandle2 [in,optional] Source type `HWND`.
/// @param objectPointer [in] Source type `PVOID`.
/// @param windowName [in] Source type `PCSTR`.
/// @param unusedArg5 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserFindWindowEx` (0x1D0840), ordinal 968, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserFindWindowEx = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    HWND windowHandle2,
    void* objectPointer,
    const char* windowName,
    ULongPtr unusedArg5);
/// @brief Dynamically resolves `NtUserFindWindowEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFindWindowEx, NativeError> ResolveNtUserFindWindowEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFindWindowEx>(s_cache, ModuleNames::Win32u, "NtUserFindWindowEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserFindWindowEx(
    HWND windowHandle,
    HWND windowHandle2,
    void* objectPointer,
    const char* windowName,
    ULongPtr unusedArg5) noexcept
{
    const auto fn = ResolveNtUserFindWindowEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, objectPointer, windowName, unusedArg5);
}

/// @brief Win32k/DXGK system call `NtUserFlashWindowEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1426, `sa=0`).
/// @param pfwi [in] Source type `PFLASHWINFO`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserFlashWindowEx` (0x1CBFA0), ordinal 969, source `sdk_header:WinUser.h(FlashWindowEx)`.
using TFnNtUserFlashWindowEx = WinBool(CBNT_NTAPI*)(void* pfwi);
/// @brief Dynamically resolves `NtUserFlashWindowEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFlashWindowEx, NativeError> ResolveNtUserFlashWindowEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFlashWindowEx>(s_cache, ModuleNames::Win32u, "NtUserFlashWindowEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserFlashWindowEx(void* pfwi) noexcept
{
    const auto fn = ResolveNtUserFlashWindowEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pfwi);
}

/// @brief Win32k/DXGK system call `NtUserForceEnableNumpadTranslation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1427, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserForceEnableNumpadTranslation` (0x237F70), ordinal 970, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserForceEnableNumpadTranslation = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter);
/// @brief Dynamically resolves `NtUserForceEnableNumpadTranslation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserForceEnableNumpadTranslation, NativeError> ResolveNtUserForceEnableNumpadTranslation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserForceEnableNumpadTranslation>(s_cache, ModuleNames::Win32u, "NtUserForceEnableNumpadTranslation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserForceEnableNumpadTranslation(ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserForceEnableNumpadTranslation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter);
}

/// @brief Win32k/DXGK system call `NtUserForceWindowToDpiForTest` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1428, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserForceWindowToDpiForTest` (0x2AB950), ordinal 972, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserForceWindowToDpiForTest = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserForceWindowToDpiForTest` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserForceWindowToDpiForTest, NativeError> ResolveNtUserForceWindowToDpiForTest() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserForceWindowToDpiForTest>(s_cache, ModuleNames::Win32u, "NtUserForceWindowToDpiForTest");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserForceWindowToDpiForTest(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserForceWindowToDpiForTest();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserFrostCrashedWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1429, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserFrostCrashedWindow` (0x2ABA40), ordinal 973, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserFrostCrashedWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserFrostCrashedWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFrostCrashedWindow, NativeError> ResolveNtUserFrostCrashedWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFrostCrashedWindow>(s_cache, ModuleNames::Win32u, "NtUserFrostCrashedWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserFrostCrashedWindow(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserFrostCrashedWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserFunctionalizeDisplayConfig` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x142A, `sa=2`).
/// @param flags [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param inputBlock16 [in,optional] Source type `const void*`.
/// @param inputBlock16Length [in] Source type `ULONG_PTR`.
/// @param outputBuffer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserFunctionalizeDisplayConfig` (0x1D75B0), ordinal 974, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserFunctionalizeDisplayConfig = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t flags,
    void* outputPointer,
    void* outputBuffer,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtUserFunctionalizeDisplayConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserFunctionalizeDisplayConfig, NativeError> ResolveNtUserFunctionalizeDisplayConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserFunctionalizeDisplayConfig>(s_cache, ModuleNames::Win32u, "NtUserFunctionalizeDisplayConfig");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserFunctionalizeDisplayConfig(
    std::uint32_t flags,
    void* outputPointer,
    void* outputBuffer,
    const void* inputBlock16,
    ULongPtr inputBlock16Length,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtUserFunctionalizeDisplayConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputPointer, outputBuffer, inputBlock16, inputBlock16Length, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtUserGetActiveProcessesDpis` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x142B, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetActiveProcessesDpis` (0x22B920), ordinal 975, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetActiveProcessesDpis = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetActiveProcessesDpis` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetActiveProcessesDpis, NativeError> ResolveNtUserGetActiveProcessesDpis() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetActiveProcessesDpis>(s_cache, ModuleNames::Win32u, "NtUserGetActiveProcessesDpis");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetActiveProcessesDpis() noexcept
{
    const auto fn = ResolveNtUserGetActiveProcessesDpis();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetAncestor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A4, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param gaFlags [in] Source type `UINT`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserGetAncestor` (0x1741B0), ordinal 977, source `sdk_header:WinUser.h(GetAncestor)`.
using TFnNtUserGetAncestor = HWND(CBNT_NTAPI*)(HWND hwnd, std::uint32_t gaFlags);
/// @brief Dynamically resolves `NtUserGetAncestor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAncestor, NativeError> ResolveNtUserGetAncestor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAncestor>(s_cache, ModuleNames::Win32u, "NtUserGetAncestor");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserGetAncestor(HWND hwnd, std::uint32_t gaFlags) noexcept
{
    const auto fn = ResolveNtUserGetAncestor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, gaFlags);
}

/// @brief Win32k/DXGK system call `NtUserGetAppImeLevel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x142C, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetAppImeLevel` (0x2ABAE0), ordinal 978, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetAppImeLevel = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetAppImeLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAppImeLevel, NativeError> ResolveNtUserGetAppImeLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAppImeLevel>(s_cache, ModuleNames::Win32u, "NtUserGetAppImeLevel");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetAppImeLevel(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetAppImeLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetAsyncKeyState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x103F, `sa=0`).
/// @param vKey [in] Source type `int`.
/// @return `std::int16_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetAsyncKeyState` (0x190620), ordinal 979, source `sdk_header:WinUser.h(GetAsyncKeyState)`.
using TFnNtUserGetAsyncKeyState = std::int16_t(CBNT_NTAPI*)(std::int32_t vKey);
/// @brief Dynamically resolves `NtUserGetAsyncKeyState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAsyncKeyState, NativeError> ResolveNtUserGetAsyncKeyState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAsyncKeyState>(s_cache, ModuleNames::Win32u, "NtUserGetAsyncKeyState");
}
[[nodiscard]] inline std::expected<std::int16_t, NativeError> InvokeNtUserGetAsyncKeyState(std::int32_t vKey) noexcept
{
    const auto fn = ResolveNtUserGetAsyncKeyState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(vKey);
}

/// @brief Win32k/DXGK system call `NtUserGetAtomName` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x109C, `sa=0`).
/// @param className [in] Source type `PCWSTR`.
/// @param classValue [in] Source type `PCWSTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetAtomName` (0x1B79C0), ordinal 980, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetAtomName = ULongPtr(CBNT_NTAPI*)(const wchar_t* className, const wchar_t* classValue);
/// @brief Dynamically resolves `NtUserGetAtomName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAtomName, NativeError> ResolveNtUserGetAtomName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAtomName>(s_cache, ModuleNames::Win32u, "NtUserGetAtomName");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetAtomName(const wchar_t* className, const wchar_t* classValue) noexcept
{
    const auto fn = ResolveNtUserGetAtomName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(className, classValue);
}

/// @brief Win32k/DXGK system call `NtUserGetAutoRotationState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x142D, `sa=0`).
/// @param state [out,optional] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetAutoRotationState` (0x1E4D30), ordinal 981, source `sdk_header:WinUser.h(GetAutoRotationState)`.
using TFnNtUserGetAutoRotationState = WinBool(CBNT_NTAPI*)(void* state);
/// @brief Dynamically resolves `NtUserGetAutoRotationState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAutoRotationState, NativeError> ResolveNtUserGetAutoRotationState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAutoRotationState>(s_cache, ModuleNames::Win32u, "NtUserGetAutoRotationState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetAutoRotationState(void* state) noexcept
{
    const auto fn = ResolveNtUserGetAutoRotationState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(state);
}

/// @brief Win32k/DXGK system call `NtUserGetCIMSSM` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x142E, `sa=0`).
/// @param inputMessageSource [out] Source type `INPUT_MESSAGE_SOURCE*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCIMSSM` (0x2ABBA0), ordinal 982, source `sdk_header:WinUser.h(GetCIMSSM)`.
using TFnNtUserGetCIMSSM = WinBool(CBNT_NTAPI*)(void* inputMessageSource);
/// @brief Dynamically resolves `NtUserGetCIMSSM` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCIMSSM, NativeError> ResolveNtUserGetCIMSSM() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCIMSSM>(s_cache, ModuleNames::Win32u, "NtUserGetCIMSSM");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetCIMSSM(void* inputMessageSource) noexcept
{
    const auto fn = ResolveNtUserGetCIMSSM();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputMessageSource);
}

/// @brief Win32k/DXGK system call `NtUserGetCPD` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1040, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCPD` (0x78E60), ordinal 983, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetCPD = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t flags, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserGetCPD` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCPD, NativeError> ResolveNtUserGetCPD() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCPD>(s_cache, ModuleNames::Win32u, "NtUserGetCPD");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetCPD(HWND windowHandle, std::uint32_t flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserGetCPD();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserGetCaretBlinkTime` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10E0, `sa=0`).
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCaretBlinkTime` (0x18F110), ordinal 984, source `sdk_header:WinUser.h(GetCaretBlinkTime)`.
using TFnNtUserGetCaretBlinkTime = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetCaretBlinkTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCaretBlinkTime, NativeError> ResolveNtUserGetCaretBlinkTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCaretBlinkTime>(s_cache, ModuleNames::Win32u, "NtUserGetCaretBlinkTime");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetCaretBlinkTime() noexcept
{
    const auto fn = ResolveNtUserGetCaretBlinkTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetCaretPos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x142F, `sa=0`).
/// @param point [out] Source type `LPPOINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCaretPos` (0x1CBBF0), ordinal 985, source `sdk_header:WinUser.h(GetCaretPos)`.
using TFnNtUserGetCaretPos = WinBool(CBNT_NTAPI*)(POINT* point);
/// @brief Dynamically resolves `NtUserGetCaretPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCaretPos, NativeError> ResolveNtUserGetCaretPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCaretPos>(s_cache, ModuleNames::Win32u, "NtUserGetCaretPos");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetCaretPos(POINT* point) noexcept
{
    const auto fn = ResolveNtUserGetCaretPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(point);
}

/// @brief Win32k/DXGK system call `NtUserGetClassIcoCur` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1430, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param index [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClassIcoCur` (0x225BB0), ordinal 986, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetClassIcoCur = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr index);
/// @brief Dynamically resolves `NtUserGetClassIcoCur` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClassIcoCur, NativeError> ResolveNtUserGetClassIcoCur() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClassIcoCur>(s_cache, ModuleNames::Win32u, "NtUserGetClassIcoCur");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetClassIcoCur(HWND windowHandle, ULongPtr index) noexcept
{
    const auto fn = ResolveNtUserGetClassIcoCur();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, index);
}

/// @brief Win32k/DXGK system call `NtUserGetClassInfoEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10AB, `sa=1`).
/// @param instance [in] Source type `PVOID`.
/// @param classInfoInfo [in] Source type `ULONG_PTR`.
/// @param wndClassEx [out] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClassInfoEx` (0x12C4F0), ordinal 987, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetClassInfoEx = ULongPtr(CBNT_NTAPI*)(
    void* instance,
    ULongPtr classInfoInfo,
    void* wndClassEx,
    void* outputPointer,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserGetClassInfoEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClassInfoEx, NativeError> ResolveNtUserGetClassInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClassInfoEx>(s_cache, ModuleNames::Win32u, "NtUserGetClassInfoEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetClassInfoEx(
    void* instance,
    ULongPtr classInfoInfo,
    void* wndClassEx,
    void* outputPointer,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserGetClassInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(instance, classInfoInfo, wndClassEx, outputPointer, parameter);
}

/// @brief Win32k/DXGK system call `NtUserGetClassName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1074, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param className [in,optional] Source type `LPWSTR`.
/// @param maxCount [in] Source type `PVOID`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClassName` (0x256480), ordinal 988, source `sdk_header:WinUser.h(GetClassNameW)`.
using TFnNtUserGetClassName = std::int32_t(CBNT_NTAPI*)(HWND wnd, wchar_t* className, void* maxCount);
/// @brief Dynamically resolves `NtUserGetClassName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClassName, NativeError> ResolveNtUserGetClassName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClassName>(s_cache, ModuleNames::Win32u, "NtUserGetClassName");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetClassName(HWND wnd, wchar_t* className, void* maxCount) noexcept
{
    const auto fn = ResolveNtUserGetClassName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, className, maxCount);
}

/// @brief Win32k/DXGK system call `NtUserGetClipCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1431, `sa=0`).
/// @param rect [out] Source type `LPRECT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetClipCursor` (0x662F0), ordinal 989, source `sdk_header:WinUser.h(GetClipCursor)`.
using TFnNtUserGetClipCursor = WinBool(CBNT_NTAPI*)(RECT* rect);
/// @brief Dynamically resolves `NtUserGetClipCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipCursor, NativeError> ResolveNtUserGetClipCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipCursor>(s_cache, ModuleNames::Win32u, "NtUserGetClipCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetClipCursor(RECT* rect) noexcept
{
    const auto fn = ResolveNtUserGetClipCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rect);
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardAccessToken` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1432, `sa=0`).
/// @param outputPointer [out] Source type `PVOID`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardAccessToken` (0x2ABCC0), ordinal 990, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetClipboardAccessToken = ULongPtr(CBNT_NTAPI*)(void* outputPointer, AccessMask desiredAccess);
/// @brief Dynamically resolves `NtUserGetClipboardAccessToken` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardAccessToken, NativeError> ResolveNtUserGetClipboardAccessToken() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardAccessToken>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardAccessToken");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetClipboardAccessToken(void* outputPointer, AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveNtUserGetClipboardAccessToken();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, desiredAccess);
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10E5, `sa=0`).
/// @param format [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardData` (0x256660), ordinal 991, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetClipboardData = ULongPtr(CBNT_NTAPI*)(std::uint32_t format, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetClipboardData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardData, NativeError> ResolveNtUserGetClipboardData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardData>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetClipboardData(std::uint32_t format, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetClipboardData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardFormatName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D6, `sa=0`).
/// @param format [in] Source type `UINT`.
/// @param formatName [out] Source type `LPWSTR`.
/// @param maxCount [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardFormatName` (0x1C2650), ordinal 992, source `sdk_header:WinUser.h(GetClipboardFormatNameW)`.
using TFnNtUserGetClipboardFormatName = std::int32_t(CBNT_NTAPI*)(std::uint32_t format, wchar_t* formatName, std::int32_t maxCount);
/// @brief Dynamically resolves `NtUserGetClipboardFormatName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardFormatName, NativeError> ResolveNtUserGetClipboardFormatName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardFormatName>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardFormatName");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetClipboardFormatName(std::uint32_t format, wchar_t* formatName, std::int32_t maxCount) noexcept
{
    const auto fn = ResolveNtUserGetClipboardFormatName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, formatName, maxCount);
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardMetadata` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1433, `sa=0`).
/// @param format [in] Source type `UINT`.
/// @param metadata [in] Source type `PGETCLIPBMETADATA`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardMetadata` (0x36240), ordinal 993, source `sdk_header:WinUser.h(GetClipboardMetadata)`.
using TFnNtUserGetClipboardMetadata = WinBool(CBNT_NTAPI*)(std::uint32_t format, void* metadata);
/// @brief Dynamically resolves `NtUserGetClipboardMetadata` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardMetadata, NativeError> ResolveNtUserGetClipboardMetadata() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardMetadata>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardMetadata");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetClipboardMetadata(std::uint32_t format, void* metadata) noexcept
{
    const auto fn = ResolveNtUserGetClipboardMetadata();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, metadata);
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardOwner` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B7, `sa=0`).
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardOwner` (0x37A30), ordinal 994, source `sdk_header:WinUser.h(GetClipboardOwner)`.
using TFnNtUserGetClipboardOwner = HWND(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetClipboardOwner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardOwner, NativeError> ResolveNtUserGetClipboardOwner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardOwner>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardOwner");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserGetClipboardOwner() noexcept
{
    const auto fn = ResolveNtUserGetClipboardOwner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardSequenceNumber` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1050, `sa=0`).
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardSequenceNumber` (0x37A80), ordinal 995, source `sdk_header:WinUser.h(GetClipboardSequenceNumber)`.
using TFnNtUserGetClipboardSequenceNumber = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetClipboardSequenceNumber` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardSequenceNumber, NativeError> ResolveNtUserGetClipboardSequenceNumber() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardSequenceNumber>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardSequenceNumber");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetClipboardSequenceNumber() noexcept
{
    const auto fn = ResolveNtUserGetClipboardSequenceNumber();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetClipboardViewer` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1434, `sa=0`).
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserGetClipboardViewer` (0x37470), ordinal 996, source `sdk_header:WinUser.h(GetClipboardViewer)`.
using TFnNtUserGetClipboardViewer = HWND(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetClipboardViewer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetClipboardViewer, NativeError> ResolveNtUserGetClipboardViewer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetClipboardViewer>(s_cache, ModuleNames::Win32u, "NtUserGetClipboardViewer");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserGetClipboardViewer() noexcept
{
    const auto fn = ResolveNtUserGetClipboardViewer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetComboBoxInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1435, `sa=0`).
/// @param hwndCombo [in] Source type `HWND`.
/// @param pcbi [out] Source type `PCOMBOBOXINFO`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetComboBoxInfo` (0x1CF7D0), ordinal 997, source `sdk_header:WinUser.h(GetComboBoxInfo)`.
using TFnNtUserGetComboBoxInfo = WinBool(CBNT_NTAPI*)(HWND hwndCombo, const void* pcbi);
/// @brief Dynamically resolves `NtUserGetComboBoxInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetComboBoxInfo, NativeError> ResolveNtUserGetComboBoxInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetComboBoxInfo>(s_cache, ModuleNames::Win32u, "NtUserGetComboBoxInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetComboBoxInfo(HWND hwndCombo, const void* pcbi) noexcept
{
    const auto fn = ResolveNtUserGetComboBoxInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndCombo, pcbi);
}

/// @brief Win32k/DXGK system call `NtUserGetControlBrush` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1073, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetControlBrush` (0x1F4B70), ordinal 998, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetControlBrush = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2, void* destination);
/// @brief Dynamically resolves `NtUserGetControlBrush` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetControlBrush, NativeError> ResolveNtUserGetControlBrush() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetControlBrush>(s_cache, ModuleNames::Win32u, "NtUserGetControlBrush");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetControlBrush(HWND windowHandle, HWND windowHandle2, void* destination) noexcept
{
    const auto fn = ResolveNtUserGetControlBrush();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, destination);
}

/// @brief Win32k/DXGK system call `NtUserGetControlColor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10D0, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @param dcHandle [in] Source type `HDC`.
/// @param destination [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetControlColor` (0x214090), ordinal 999, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetControlColor = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2, HDC dcHandle, void* destination);
/// @brief Dynamically resolves `NtUserGetControlColor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetControlColor, NativeError> ResolveNtUserGetControlColor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetControlColor>(s_cache, ModuleNames::Win32u, "NtUserGetControlColor");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetControlColor(HWND windowHandle, HWND windowHandle2, HDC dcHandle, void* destination) noexcept
{
    const auto fn = ResolveNtUserGetControlColor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, dcHandle, destination);
}

/// @brief Win32k/DXGK system call `NtUserGetCurrentDpiInfoForWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1436, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCurrentDpiInfoForWindow` (0x1BF320), ordinal 1000, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetCurrentDpiInfoForWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetCurrentDpiInfoForWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCurrentDpiInfoForWindow, NativeError> ResolveNtUserGetCurrentDpiInfoForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCurrentDpiInfoForWindow>(s_cache, ModuleNames::Win32u, "NtUserGetCurrentDpiInfoForWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetCurrentDpiInfoForWindow(HWND windowHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetCurrentDpiInfoForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetCurrentInputMessageSource` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1437, `sa=0`).
/// @param inputMessageSource [out,optional] Source type `INPUT_MESSAGE_SOURCE*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCurrentInputMessageSource` (0x1EACB0), ordinal 1001, source `sdk_header:WinUser.h(GetCurrentInputMessageSource)`.
using TFnNtUserGetCurrentInputMessageSource = WinBool(CBNT_NTAPI*)(void* inputMessageSource);
/// @brief Dynamically resolves `NtUserGetCurrentInputMessageSource` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCurrentInputMessageSource, NativeError> ResolveNtUserGetCurrentInputMessageSource() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCurrentInputMessageSource>(s_cache, ModuleNames::Win32u, "NtUserGetCurrentInputMessageSource");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetCurrentInputMessageSource(void* inputMessageSource) noexcept
{
    const auto fn = ResolveNtUserGetCurrentInputMessageSource();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputMessageSource);
}

/// @brief Win32k/DXGK system call `NtUserGetCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1438, `sa=0`).
/// @return `HCURSOR`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCursor` (0x1C8BF0), ordinal 1002, source `sdk_header:WinUser.h(GetCursor)`.
using TFnNtUserGetCursor = HCURSOR(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCursor, NativeError> ResolveNtUserGetCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCursor>(s_cache, ModuleNames::Win32u, "NtUserGetCursor");
}
[[nodiscard]] inline std::expected<HCURSOR, NativeError> InvokeNtUserGetCursor() noexcept
{
    const auto fn = ResolveNtUserGetCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetCursorFrameInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10DF, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `LONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCursorFrameInfo` (0x1B9F60), ordinal 1003, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetCursorFrameInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::int32_t value,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `NtUserGetCursorFrameInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCursorFrameInfo, NativeError> ResolveNtUserGetCursorFrameInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCursorFrameInfo>(s_cache, ModuleNames::Win32u, "NtUserGetCursorFrameInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetCursorFrameInfo(
    NtHandle objectHandle,
    std::int32_t value,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveNtUserGetCursorFrameInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, value, outputPointer, outputPointer2);
}

/// @brief Win32k/DXGK system call `NtUserGetCursorInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1439, `sa=0`).
/// @param pci [out] Source type `PCURSORINFO`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCursorInfo` (0xD3590), ordinal 1004, source `sdk_header:WinUser.h(GetCursorInfo)`.
using TFnNtUserGetCursorInfo = WinBool(CBNT_NTAPI*)(const void* pci);
/// @brief Dynamically resolves `NtUserGetCursorInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCursorInfo, NativeError> ResolveNtUserGetCursorInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCursorInfo>(s_cache, ModuleNames::Win32u, "NtUserGetCursorInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetCursorInfo(const void* pci) noexcept
{
    const auto fn = ResolveNtUserGetCursorInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pci);
}

/// @brief Win32k/DXGK system call `NtUserGetCursorPos` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143A, `sa=0`).
/// @param point [in,out] Source type `POINT*`.
/// @param y [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetCursorPos` (0x3FAE0), ordinal 1005, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetCursorPos = ULongPtr(CBNT_NTAPI*)(POINT* point, std::uint32_t y);
/// @brief Dynamically resolves `NtUserGetCursorPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetCursorPos, NativeError> ResolveNtUserGetCursorPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetCursorPos>(s_cache, ModuleNames::Win32u, "NtUserGetCursorPos");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetCursorPos(POINT* point, std::uint32_t y) noexcept
{
    const auto fn = ResolveNtUserGetCursorPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(point, y);
}

/// @brief Win32k/DXGK system call `NtUserGetDC` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1008, `sa=0`).
/// @param hwnd [in,optional] Source type `HWND`.
/// @return `HDC`
/// @note Kernel stub: `win32kbase.sys!NtUserGetDC` (0xA91B0), ordinal 1006, source `manual_kernel_audit`.
using TFnNtUserGetDC = HDC(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserGetDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDC, NativeError> ResolveNtUserGetDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDC>(s_cache, ModuleNames::Win32u, "NtUserGetDC");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtUserGetDC(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserGetDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserGetDCEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x108A, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param hrgnClip [in,optional] Source type `HRGN`.
/// @param flags [in] Source type `DWORD`.
/// @return `HDC`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDCEx` (0x228BD0), ordinal 1007, source `sdk_header:WinUser.h(GetDCEx)`.
using TFnNtUserGetDCEx = HDC(CBNT_NTAPI*)(HWND wnd, HRGN hrgnClip, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserGetDCEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDCEx, NativeError> ResolveNtUserGetDCEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDCEx>(s_cache, ModuleNames::Win32u, "NtUserGetDCEx");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtUserGetDCEx(HWND wnd, HRGN hrgnClip, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserGetDCEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, hrgnClip, flags);
}

/// @brief Win32k/DXGK system call `NtUserGetDCompositionHwndBitmap` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDCompositionHwndBitmap` (0x234120), ordinal 1008, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDCompositionHwndBitmap = NtHandle(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetDCompositionHwndBitmap` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDCompositionHwndBitmap, NativeError> ResolveNtUserGetDCompositionHwndBitmap() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDCompositionHwndBitmap>(s_cache, ModuleNames::Win32u, "NtUserGetDCompositionHwndBitmap");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserGetDCompositionHwndBitmap(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetDCompositionHwndBitmap();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetDManipHookInitFunction` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143C, `sa=0`).
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBuffer2 [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDManipHookInitFunction` (0x130450), ordinal 1009, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDManipHookInitFunction = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, void* outputBuffer2);
/// @brief Dynamically resolves `NtUserGetDManipHookInitFunction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDManipHookInitFunction, NativeError> ResolveNtUserGetDManipHookInitFunction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDManipHookInitFunction>(s_cache, ModuleNames::Win32u, "NtUserGetDManipHookInitFunction");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDManipHookInitFunction(void* outputBuffer, void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtUserGetDManipHookInitFunction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtUserGetDesktopID` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143D, `sa=0`).
/// @param desktopHandle [in] Source type `HDESK`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDesktopID` (0x17CC50), ordinal 1010, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDesktopID = ULongPtr(CBNT_NTAPI*)(HDESK desktopHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetDesktopID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDesktopID, NativeError> ResolveNtUserGetDesktopID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDesktopID>(s_cache, ModuleNames::Win32u, "NtUserGetDesktopID");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDesktopID(HDESK desktopHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetDesktopID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktopHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetDesktopVisualTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143E, `sa=0`).
/// @param desktopHandle [in] Source type `HDESK`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserGetDesktopVisualTransform` (0x25DB8), ordinal 1011, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserGetDesktopVisualTransform = ULongPtr(CBNT_NTAPI*)(HDESK desktopHandle);
/// @brief Dynamically resolves `NtUserGetDesktopVisualTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDesktopVisualTransform, NativeError> ResolveNtUserGetDesktopVisualTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDesktopVisualTransform>(s_cache, ModuleNames::Win32u, "NtUserGetDesktopVisualTransform");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDesktopVisualTransform(HDESK desktopHandle) noexcept
{
    const auto fn = ResolveNtUserGetDesktopVisualTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktopHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetDeviceChangeInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x143F, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDeviceChangeInfo` (0x2ABE30), ordinal 1012, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDeviceChangeInfo = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetDeviceChangeInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDeviceChangeInfo, NativeError> ResolveNtUserGetDeviceChangeInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDeviceChangeInfo>(s_cache, ModuleNames::Win32u, "NtUserGetDeviceChangeInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDeviceChangeInfo() noexcept
{
    const auto fn = ResolveNtUserGetDeviceChangeInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetDisplayAutoRotationPreferences` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1440, `sa=0`).
/// @param orientation [out] Source type `ORIENTATION_PREFERENCE*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDisplayAutoRotationPreferences` (0x1D72F0), ordinal 1013, source `sdk_header:WinUser.h(GetDisplayAutoRotationPreferences)`.
using TFnNtUserGetDisplayAutoRotationPreferences = WinBool(CBNT_NTAPI*)(void* orientation);
/// @brief Dynamically resolves `NtUserGetDisplayAutoRotationPreferences` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDisplayAutoRotationPreferences, NativeError> ResolveNtUserGetDisplayAutoRotationPreferences() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDisplayAutoRotationPreferences>(s_cache, ModuleNames::Win32u, "NtUserGetDisplayAutoRotationPreferences");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetDisplayAutoRotationPreferences(void* orientation) noexcept
{
    const auto fn = ResolveNtUserGetDisplayAutoRotationPreferences();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(orientation);
}

/// @brief Win32k/DXGK system call `NtUserGetDisplayAutoRotationPreferencesByProcessId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1441, `sa=0`).
/// @param processId [in] Source type `DWORD`.
/// @param orientation [out] Source type `ORIENTATION_PREFERENCE*`.
/// @param rotateScreen [out] Source type `BOOL*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDisplayAutoRotationPreferencesByProcessId` (0x2ABE70), ordinal 1014, source `sdk_header:WinUser.h(GetDisplayAutoRotationPreferencesByProcessId)`.
using TFnNtUserGetDisplayAutoRotationPreferencesByProcessId = WinBool(CBNT_NTAPI*)(std::uint32_t processId, void* orientation, WinBool* rotateScreen);
/// @brief Dynamically resolves `NtUserGetDisplayAutoRotationPreferencesByProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDisplayAutoRotationPreferencesByProcessId, NativeError> ResolveNtUserGetDisplayAutoRotationPreferencesByProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDisplayAutoRotationPreferencesByProcessId>(s_cache, ModuleNames::Win32u, "NtUserGetDisplayAutoRotationPreferencesByProcessId");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId(std::uint32_t processId, void* orientation, WinBool* rotateScreen) noexcept
{
    const auto fn = ResolveNtUserGetDisplayAutoRotationPreferencesByProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processId, orientation, rotateScreen);
}

/// @brief Win32k/DXGK system call `NtUserGetDisplayConfigBufferSizes` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1442, `sa=0`).
/// @param enabled [in] Source type `BOOLEAN`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetDisplayConfigBufferSizes` (0xCDBB0), ordinal 1015, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetDisplayConfigBufferSizes = ULongPtr(CBNT_NTAPI*)(NtBoolean enabled, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserGetDisplayConfigBufferSizes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDisplayConfigBufferSizes, NativeError> ResolveNtUserGetDisplayConfigBufferSizes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDisplayConfigBufferSizes>(s_cache, ModuleNames::Win32u, "NtUserGetDisplayConfigBufferSizes");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDisplayConfigBufferSizes(NtBoolean enabled, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetDisplayConfigBufferSizes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetDoubleClickTime` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10A8, `sa=0`).
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetDoubleClickTime` (0x1359B0), ordinal 1016, source `sdk_header:WinUser.h(GetDoubleClickTime)`.
using TFnNtUserGetDoubleClickTime = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetDoubleClickTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDoubleClickTime, NativeError> ResolveNtUserGetDoubleClickTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDoubleClickTime>(s_cache, ModuleNames::Win32u, "NtUserGetDoubleClickTime");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetDoubleClickTime() noexcept
{
    const auto fn = ResolveNtUserGetDoubleClickTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetDpiForCurrentProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1443, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDpiForCurrentProcess` (0x1EDEE0), ordinal 1017, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDpiForCurrentProcess = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetDpiForCurrentProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDpiForCurrentProcess, NativeError> ResolveNtUserGetDpiForCurrentProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDpiForCurrentProcess>(s_cache, ModuleNames::Win32u, "NtUserGetDpiForCurrentProcess");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDpiForCurrentProcess() noexcept
{
    const auto fn = ResolveNtUserGetDpiForCurrentProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetDpiForMonitor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1444, `sa=0`).
/// @param hmonitor [in] Source type `HMONITOR`.
/// @param dpiType [in] Source type `MONITOR_DPI_TYPE`.
/// @param dpiX [out] Source type `UINT*`.
/// @param dpiY [out] Source type `UINT*`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetDpiForMonitor` (0xB7FC0), ordinal 1018, source `sdk_header:WinUser.h(GetDpiForMonitor)`.
using TFnNtUserGetDpiForMonitor = std::int32_t(CBNT_NTAPI*)(
    HMONITOR hmonitor,
    std::uint32_t dpiType,
    std::uint32_t* dpiX,
    std::uint32_t* dpiY);
/// @brief Dynamically resolves `NtUserGetDpiForMonitor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDpiForMonitor, NativeError> ResolveNtUserGetDpiForMonitor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDpiForMonitor>(s_cache, ModuleNames::Win32u, "NtUserGetDpiForMonitor");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetDpiForMonitor(
    HMONITOR hmonitor,
    std::uint32_t dpiType,
    std::uint32_t* dpiX,
    std::uint32_t* dpiY) noexcept
{
    const auto fn = ResolveNtUserGetDpiForMonitor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmonitor, dpiType, dpiX, dpiY);
}

/// @brief Win32k/DXGK system call `NtUserGetDwmCursorShape` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1445, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetDwmCursorShape` (0x219660), ordinal 1019, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetDwmCursorShape = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserGetDwmCursorShape` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetDwmCursorShape, NativeError> ResolveNtUserGetDwmCursorShape() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetDwmCursorShape>(s_cache, ModuleNames::Win32u, "NtUserGetDwmCursorShape");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetDwmCursorShape(
    std::uint32_t value,
    void* outputBuffer,
    std::uint32_t outputBufferLength,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetDwmCursorShape();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputBuffer, outputBufferLength, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetExtendedPointerDeviceProperty` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1446, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetExtendedPointerDeviceProperty` (0x1D79C0), ordinal 1020, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetExtendedPointerDeviceProperty = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserGetExtendedPointerDeviceProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetExtendedPointerDeviceProperty, NativeError> ResolveNtUserGetExtendedPointerDeviceProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetExtendedPointerDeviceProperty>(s_cache, ModuleNames::Win32u, "NtUserGetExtendedPointerDeviceProperty");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetExtendedPointerDeviceProperty(NtHandle objectHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetExtendedPointerDeviceProperty();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetForegroundWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1037, `sa=0`).
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserGetForegroundWindow` (0x2ABF70), ordinal 1021, source `sdk_header:WinUser.h(GetForegroundWindow)`.
using TFnNtUserGetForegroundWindow = HWND(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetForegroundWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetForegroundWindow, NativeError> ResolveNtUserGetForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetForegroundWindow>(s_cache, ModuleNames::Win32u, "NtUserGetForegroundWindow");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserGetForegroundWindow() noexcept
{
    const auto fn = ResolveNtUserGetForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetGUIThreadInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10EB, `sa=0`).
/// @param idThread [in] Source type `DWORD`.
/// @param pgui [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetGUIThreadInfo` (0x1A5D10), ordinal 1022, source `sdk_header:WinUser.h(GetGUIThreadInfo)`.
using TFnNtUserGetGUIThreadInfo = WinBool(CBNT_NTAPI*)(std::uint32_t idThread, void* pgui);
/// @brief Dynamically resolves `NtUserGetGUIThreadInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetGUIThreadInfo, NativeError> ResolveNtUserGetGUIThreadInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetGUIThreadInfo>(s_cache, ModuleNames::Win32u, "NtUserGetGUIThreadInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetGUIThreadInfo(std::uint32_t idThread, void* pgui) noexcept
{
    const auto fn = ResolveNtUserGetGUIThreadInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idThread, pgui);
}

/// @brief Win32k/DXGK system call `NtUserGetGestureConfig` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1447, `sa=2`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @param gestureConfigData [in] Source type `ULONG_PTR`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetGestureConfig` (0x2AC040), ordinal 1023, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetGestureConfig = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr unusedArg2,
    std::uint32_t flags,
    ULongPtr gestureConfigData,
    void* outputBuffer,
    ULongPtr outputBufferLength);
/// @brief Dynamically resolves `NtUserGetGestureConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetGestureConfig, NativeError> ResolveNtUserGetGestureConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetGestureConfig>(s_cache, ModuleNames::Win32u, "NtUserGetGestureConfig");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetGestureConfig(
    HWND windowHandle,
    ULongPtr unusedArg2,
    std::uint32_t flags,
    ULongPtr gestureConfigData,
    void* outputBuffer,
    ULongPtr outputBufferLength) noexcept
{
    const auto fn = ResolveNtUserGetGestureConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2, flags, gestureConfigData, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserGetGestureExtArgs` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1448, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetGestureExtArgs` (0x2AC260), ordinal 1024, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetGestureExtArgs = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, ULongPtr parameter, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetGestureExtArgs` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetGestureExtArgs, NativeError> ResolveNtUserGetGestureExtArgs() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetGestureExtArgs>(s_cache, ModuleNames::Win32u, "NtUserGetGestureExtArgs");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetGestureExtArgs(NtHandle objectHandle, ULongPtr parameter, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetGestureExtArgs();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, parameter, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetGestureInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1449, `sa=0`).
/// @param gestureInfo [in] Source type `HGESTUREINFO`.
/// @param gestureInfo2 [in] Source type `PGESTUREINFO`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetGestureInfo` (0x21B2B0), ordinal 1025, source `sdk_header:WinUser.h(GetGestureInfo)`.
using TFnNtUserGetGestureInfo = WinBool(CBNT_NTAPI*)(NtHandle gestureInfo, void* gestureInfo2);
/// @brief Dynamically resolves `NtUserGetGestureInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetGestureInfo, NativeError> ResolveNtUserGetGestureInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetGestureInfo>(s_cache, ModuleNames::Win32u, "NtUserGetGestureInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetGestureInfo(NtHandle gestureInfo, void* gestureInfo2) noexcept
{
    const auto fn = ResolveNtUserGetGestureInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(gestureInfo, gestureInfo2);
}

/// @brief Win32k/DXGK system call `NtUserGetGuiResources` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x144A, `sa=0`).
/// @param process [in] Source type `HANDLE`.
/// @param uiFlags [in] Source type `DWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetGuiResources` (0xB9460), ordinal 1026, source `sdk_header:WinUser.h(GetGuiResources)`.
using TFnNtUserGetGuiResources = std::uint32_t(CBNT_NTAPI*)(NtHandle process, std::uint32_t uiFlags);
/// @brief Dynamically resolves `NtUserGetGuiResources` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetGuiResources, NativeError> ResolveNtUserGetGuiResources() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetGuiResources>(s_cache, ModuleNames::Win32u, "NtUserGetGuiResources");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetGuiResources(NtHandle process, std::uint32_t uiFlags) noexcept
{
    const auto fn = ResolveNtUserGetGuiResources();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, uiFlags);
}

/// @brief Win32k/DXGK system call `NtUserGetHDevName` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x144B, `sa=0`).
/// @param monitor [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetHDevName` (0x50360), ordinal 1027, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetHDevName = ULongPtr(CBNT_NTAPI*)(NtHandle monitor, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetHDevName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetHDevName, NativeError> ResolveNtUserGetHDevName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetHDevName>(s_cache, ModuleNames::Win32u, "NtUserGetHDevName");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetHDevName(NtHandle monitor, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetHDevName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(monitor, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetHimetricScaleFactorFromPixelLocation` (manual-audited, Build 10.0.26340.10032 ref SSN 0x144C, `sa=1`).
/// @param monitorOrDevice [in] Source type `HANDLE`.
/// @param pixelLocation [in] Source type `POINT`.
/// @param scaleX [out] Source type `PULONG`.
/// @param scaleY [out] Source type `PULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetHimetricScaleFactorFromPixelLocation` (0x219A00), ordinal 1028, source `manual_kernel_audit`.
using TFnNtUserGetHimetricScaleFactorFromPixelLocation = WinBool(CBNT_NTAPI*)(
    NtHandle monitorOrDevice,
    POINT pixelLocation,
    std::uint32_t* scaleX,
    std::uint32_t* scaleY);
/// @brief Dynamically resolves `NtUserGetHimetricScaleFactorFromPixelLocation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetHimetricScaleFactorFromPixelLocation, NativeError> ResolveNtUserGetHimetricScaleFactorFromPixelLocation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetHimetricScaleFactorFromPixelLocation>(s_cache, ModuleNames::Win32u, "NtUserGetHimetricScaleFactorFromPixelLocation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetHimetricScaleFactorFromPixelLocation(
    NtHandle monitorOrDevice,
    POINT pixelLocation,
    std::uint32_t* scaleX,
    std::uint32_t* scaleY) noexcept
{
    const auto fn = ResolveNtUserGetHimetricScaleFactorFromPixelLocation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(monitorOrDevice, pixelLocation, scaleX, scaleY);
}

/// @brief Win32k/DXGK system call `NtUserGetIMEShowStatus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x144D, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetIMEShowStatus` (0x1D5D90), ordinal 1029, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetIMEShowStatus = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetIMEShowStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetIMEShowStatus, NativeError> ResolveNtUserGetIMEShowStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetIMEShowStatus>(s_cache, ModuleNames::Win32u, "NtUserGetIMEShowStatus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetIMEShowStatus() noexcept
{
    const auto fn = ResolveNtUserGetIMEShowStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetIconInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x104A, `sa=2`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param iconinfo [in,out] Source type `PVOID`.
/// @param outputPointer [in,out,optional] Source type `PVOID`.
/// @param outputPointer2 [in,out,optional] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetIconInfo` (0x92580), ordinal 1030, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetIconInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    void* iconinfo,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserGetIconInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetIconInfo, NativeError> ResolveNtUserGetIconInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetIconInfo>(s_cache, ModuleNames::Win32u, "NtUserGetIconInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetIconInfo(
    NtHandle objectHandle,
    void* iconinfo,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserGetIconInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, iconinfo, outputPointer, outputPointer2, outputPointer3, enabled);
}

/// @brief Win32k/DXGK system call `NtUserGetIconSize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1080, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `LONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetIconSize` (0x1C94C0), ordinal 1031, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetIconSize = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::int32_t value,
    void* outputPointer,
    void* outputPointer2);
/// @brief Dynamically resolves `NtUserGetIconSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetIconSize, NativeError> ResolveNtUserGetIconSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetIconSize>(s_cache, ModuleNames::Win32u, "NtUserGetIconSize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetIconSize(
    NtHandle objectHandle,
    std::int32_t value,
    void* outputPointer,
    void* outputPointer2) noexcept
{
    const auto fn = ResolveNtUserGetIconSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, value, outputPointer, outputPointer2);
}

/// @brief Win32k/DXGK system call `NtUserGetImeHotKey` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x144E, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputPointer2 [out] Source type `PVOID`.
/// @param outputPointer3 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetImeHotKey` (0x20D6A0), ordinal 1032, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetImeHotKey = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3);
/// @brief Dynamically resolves `NtUserGetImeHotKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetImeHotKey, NativeError> ResolveNtUserGetImeHotKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetImeHotKey>(s_cache, ModuleNames::Win32u, "NtUserGetImeHotKey");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetImeHotKey(
    std::uint32_t value,
    void* outputPointer,
    void* outputPointer2,
    void* outputPointer3) noexcept
{
    const auto fn = ResolveNtUserGetImeHotKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputPointer, outputPointer2, outputPointer3);
}

/// @brief Win32k/DXGK system call `NtUserGetImeInfoEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x144F, `sa=0`).
/// @param outputPointer [out] Source type `PVOID`.
/// @param imeinfoexclass [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetImeInfoEx` (0x358E0), ordinal 1033, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetImeInfoEx = ULongPtr(CBNT_NTAPI*)(void* outputPointer, std::uint32_t imeinfoexclass);
/// @brief Dynamically resolves `NtUserGetImeInfoEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetImeInfoEx, NativeError> ResolveNtUserGetImeInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetImeInfoEx>(s_cache, ModuleNames::Win32u, "NtUserGetImeInfoEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetImeInfoEx(void* outputPointer, std::uint32_t imeinfoexclass) noexcept
{
    const auto fn = ResolveNtUserGetImeInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, imeinfoexclass);
}

/// @brief Win32k/DXGK system call `NtUserGetInputContainerId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1450, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetInputContainerId` (0x1D7AE0), ordinal 1034, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetInputContainerId = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr enabled,
    void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetInputContainerId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInputContainerId, NativeError> ResolveNtUserGetInputContainerId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInputContainerId>(s_cache, ModuleNames::Win32u, "NtUserGetInputContainerId");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInputContainerId(
    const void* inputBuffer,
    ULongPtr length,
    ULongPtr enabled,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetInputContainerId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length, enabled, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetInputDesktop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1451, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetInputDesktop` (0x2AC380), ordinal 1035, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetInputDesktop = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetInputDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInputDesktop, NativeError> ResolveNtUserGetInputDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInputDesktop>(s_cache, ModuleNames::Win32u, "NtUserGetInputDesktop");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInputDesktop() noexcept
{
    const auto fn = ResolveNtUserGetInputDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetInputEvent` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1452, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetInputEvent` (0x2AC3C0), ordinal 1036, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetInputEvent = ULongPtr(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `NtUserGetInputEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInputEvent, NativeError> ResolveNtUserGetInputEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInputEvent>(s_cache, ModuleNames::Win32u, "NtUserGetInputEvent");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInputEvent(std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserGetInputEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Win32k/DXGK system call `NtUserGetInputLocaleInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1453, `sa=0`).
/// @param flags [in,optional] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetInputLocaleInfo` (0x1D7D90), ordinal 1037, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetInputLocaleInfo = ULongPtr(CBNT_NTAPI*)(std::uint32_t flags, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetInputLocaleInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInputLocaleInfo, NativeError> ResolveNtUserGetInputLocaleInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInputLocaleInfo>(s_cache, ModuleNames::Win32u, "NtUserGetInputLocaleInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInputLocaleInfo(std::uint32_t flags, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetInputLocaleInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetInteractiveControlDeviceInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1454, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetInteractiveControlDeviceInfo` (0x2AC400), ordinal 1038, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetInteractiveControlDeviceInfo = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetInteractiveControlDeviceInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInteractiveControlDeviceInfo, NativeError> ResolveNtUserGetInteractiveControlDeviceInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInteractiveControlDeviceInfo>(s_cache, ModuleNames::Win32u, "NtUserGetInteractiveControlDeviceInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInteractiveControlDeviceInfo(ULongPtr parameter, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetInteractiveControlDeviceInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetInteractiveControlInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1455, `sa=0`).
/// @param enabled [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetInteractiveControlInfo` (0x2AC510), ordinal 1039, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetInteractiveControlInfo = ULongPtr(CBNT_NTAPI*)(std::uint32_t enabled, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetInteractiveControlInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInteractiveControlInfo, NativeError> ResolveNtUserGetInteractiveControlInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInteractiveControlInfo>(s_cache, ModuleNames::Win32u, "NtUserGetInteractiveControlInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInteractiveControlInfo(std::uint32_t enabled, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetInteractiveControlInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetInteractiveCtrlSupportedWaveforms` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1456, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param inputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetInteractiveCtrlSupportedWaveforms` (0x2AC630), ordinal 1040, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetInteractiveCtrlSupportedWaveforms = ULongPtr(CBNT_NTAPI*)(std::uint32_t value, void* outputBuffer, void* inputBuffer);
/// @brief Dynamically resolves `NtUserGetInteractiveCtrlSupportedWaveforms` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInteractiveCtrlSupportedWaveforms, NativeError> ResolveNtUserGetInteractiveCtrlSupportedWaveforms() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInteractiveCtrlSupportedWaveforms>(s_cache, ModuleNames::Win32u, "NtUserGetInteractiveCtrlSupportedWaveforms");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetInteractiveCtrlSupportedWaveforms(std::uint32_t value, void* outputBuffer, void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetInteractiveCtrlSupportedWaveforms();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, outputBuffer, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyNameText` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1457, `sa=0`).
/// @param lParam [in] Source type `LONG`.
/// @param string [out] Source type `LPWSTR`.
/// @param size [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetKeyNameText` (0x1D5750), ordinal 1042, source `sdk_header:WinUser.h(GetKeyNameTextW)`.
using TFnNtUserGetKeyNameText = std::int32_t(CBNT_NTAPI*)(std::int32_t lParam, wchar_t* string, std::int32_t size);
/// @brief Dynamically resolves `NtUserGetKeyNameText` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyNameText, NativeError> ResolveNtUserGetKeyNameText() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyNameText>(s_cache, ModuleNames::Win32u, "NtUserGetKeyNameText");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetKeyNameText(std::int32_t lParam, wchar_t* string, std::int32_t size) noexcept
{
    const auto fn = ResolveNtUserGetKeyNameText();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lParam, string, size);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1002, `sa=0`).
/// @param virtKey [in] Source type `int`.
/// @return `std::int16_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyState` (0x1909F0), ordinal 1043, source `sdk_header:WinUser.h(GetKeyState)`.
using TFnNtUserGetKeyState = std::int16_t(CBNT_NTAPI*)(std::int32_t virtKey);
/// @brief Dynamically resolves `NtUserGetKeyState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyState, NativeError> ResolveNtUserGetKeyState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyState>(s_cache, ModuleNames::Win32u, "NtUserGetKeyState");
}
[[nodiscard]] inline std::expected<std::int16_t, NativeError> InvokeNtUserGetKeyState(std::int32_t virtKey) noexcept
{
    const auto fn = ResolveNtUserGetKeyState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtKey);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardInputThreadId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1458, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyboardInputThreadId` (0x1D7F00), ordinal 1044, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetKeyboardInputThreadId = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetKeyboardInputThreadId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardInputThreadId, NativeError> ResolveNtUserGetKeyboardInputThreadId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardInputThreadId>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardInputThreadId");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetKeyboardInputThreadId() noexcept
{
    const auto fn = ResolveNtUserGetKeyboardInputThreadId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardLayout` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1459, `sa=0`).
/// @param idThread [in] Source type `DWORD`.
/// @return `HKL`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyboardLayout` (0x8AD30), ordinal 1045, source `sdk_header:WinUser.h(GetKeyboardLayout)`.
using TFnNtUserGetKeyboardLayout = HKL(CBNT_NTAPI*)(std::uint32_t idThread);
/// @brief Dynamically resolves `NtUserGetKeyboardLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardLayout, NativeError> ResolveNtUserGetKeyboardLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardLayout>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardLayout");
}
[[nodiscard]] inline std::expected<HKL, NativeError> InvokeNtUserGetKeyboardLayout(std::uint32_t idThread) noexcept
{
    const auto fn = ResolveNtUserGetKeyboardLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(idThread);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardLayoutList` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1053, `sa=0`).
/// @param buff [in] Source type `int`.
/// @param list [out,optional] Source type `HKL*`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyboardLayoutList` (0x8ABB0), ordinal 1046, source `sdk_header:WinUser.h(GetKeyboardLayoutList)`.
using TFnNtUserGetKeyboardLayoutList = std::int32_t(CBNT_NTAPI*)(std::int32_t buff, HKL* list);
/// @brief Dynamically resolves `NtUserGetKeyboardLayoutList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardLayoutList, NativeError> ResolveNtUserGetKeyboardLayoutList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardLayoutList>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardLayoutList");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetKeyboardLayoutList(std::int32_t buff, HKL* list) noexcept
{
    const auto fn = ResolveNtUserGetKeyboardLayoutList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(buff, list);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardLayoutName` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x145A, `sa=0`).
/// @param klid [in] Source type `LPWSTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetKeyboardLayoutName` (0x1F3B30), ordinal 1047, source `sdk_header:WinUser.h(GetKeyboardLayoutNameW)`.
using TFnNtUserGetKeyboardLayoutName = WinBool(CBNT_NTAPI*)(wchar_t* klid);
/// @brief Dynamically resolves `NtUserGetKeyboardLayoutName` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardLayoutName, NativeError> ResolveNtUserGetKeyboardLayoutName() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardLayoutName>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardLayoutName");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetKeyboardLayoutName(wchar_t* klid) noexcept
{
    const auto fn = ResolveNtUserGetKeyboardLayoutName();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(klid);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1071, `sa=0`).
/// @param keyState [out] Source type `PBYTE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyboardState` (0x190CE0), ordinal 1048, source `sdk_header:WinUser.h(GetKeyboardState)`.
using TFnNtUserGetKeyboardState = WinBool(CBNT_NTAPI*)(std::uint8_t* keyState);
/// @brief Dynamically resolves `NtUserGetKeyboardState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardState, NativeError> ResolveNtUserGetKeyboardState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardState>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetKeyboardState(std::uint8_t* keyState) noexcept
{
    const auto fn = ResolveNtUserGetKeyboardState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyState);
}

/// @brief Win32k/DXGK system call `NtUserGetKeyboardType` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x145B, `sa=0`).
/// @param typeFlag [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetKeyboardType` (0x14CB30), ordinal 1049, source `sdk_header:WinUser.h(GetKeyboardType)`.
using TFnNtUserGetKeyboardType = std::int32_t(CBNT_NTAPI*)(std::int32_t typeFlag);
/// @brief Dynamically resolves `NtUserGetKeyboardType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetKeyboardType, NativeError> ResolveNtUserGetKeyboardType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetKeyboardType>(s_cache, ModuleNames::Win32u, "NtUserGetKeyboardType");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetKeyboardType(std::int32_t typeFlag) noexcept
{
    const auto fn = ResolveNtUserGetKeyboardType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(typeFlag);
}

/// @brief Win32k/DXGK system call `NtUserGetLatestInputMessageData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x145C, `sa=0`).
/// @param latestInputMessageData [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetLatestInputMessageData` (0x2AC7E0), ordinal 1050, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetLatestInputMessageData = ULongPtr(CBNT_NTAPI*)(const void* latestInputMessageData);
/// @brief Dynamically resolves `NtUserGetLatestInputMessageData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetLatestInputMessageData, NativeError> ResolveNtUserGetLatestInputMessageData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetLatestInputMessageData>(s_cache, ModuleNames::Win32u, "NtUserGetLatestInputMessageData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetLatestInputMessageData(const void* latestInputMessageData) noexcept
{
    const auto fn = ResolveNtUserGetLatestInputMessageData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(latestInputMessageData);
}

/// @brief Win32k/DXGK system call `NtUserGetLayeredWindowAttributes` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x145D, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param pcrKey [out,optional] Source type `COLORREF*`.
/// @param alpha [out,optional] Source type `BYTE*`.
/// @param flags [out,optional] Source type `DWORD*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetLayeredWindowAttributes` (0x1B6290), ordinal 1051, source `sdk_header:WinUser.h(GetLayeredWindowAttributes)`.
using TFnNtUserGetLayeredWindowAttributes = WinBool(CBNT_NTAPI*)(
    HWND hwnd,
    std::uint32_t* pcrKey,
    std::uint8_t* alpha,
    std::uint32_t* flags);
/// @brief Dynamically resolves `NtUserGetLayeredWindowAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetLayeredWindowAttributes, NativeError> ResolveNtUserGetLayeredWindowAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetLayeredWindowAttributes>(s_cache, ModuleNames::Win32u, "NtUserGetLayeredWindowAttributes");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetLayeredWindowAttributes(
    HWND hwnd,
    std::uint32_t* pcrKey,
    std::uint8_t* alpha,
    std::uint32_t* flags) noexcept
{
    const auto fn = ResolveNtUserGetLayeredWindowAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pcrKey, alpha, flags);
}

/// @brief Win32k/DXGK system call `NtUserGetListBoxInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x145E, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetListBoxInfo` (0x2AC960), ordinal 1052, source `sdk_header:WinUser.h(GetListBoxInfo)`.
using TFnNtUserGetListBoxInfo = std::uint32_t(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserGetListBoxInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetListBoxInfo, NativeError> ResolveNtUserGetListBoxInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetListBoxInfo>(s_cache, ModuleNames::Win32u, "NtUserGetListBoxInfo");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetListBoxInfo(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserGetListBoxInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserGetMenuBarInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B3, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param idObject [in] Source type `LONG`.
/// @param idItem [in] Source type `LONG`.
/// @param pmbi [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMenuBarInfo` (0x256E00), ordinal 1053, source `sdk_header:WinUser.h(GetMenuBarInfo)`.
using TFnNtUserGetMenuBarInfo = WinBool(CBNT_NTAPI*)(HWND hwnd, std::int32_t idObject, std::int32_t idItem, void* pmbi);
/// @brief Dynamically resolves `NtUserGetMenuBarInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMenuBarInfo, NativeError> ResolveNtUserGetMenuBarInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMenuBarInfo>(s_cache, ModuleNames::Win32u, "NtUserGetMenuBarInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetMenuBarInfo(HWND hwnd, std::int32_t idObject, std::int32_t idItem, void* pmbi) noexcept
{
    const auto fn = ResolveNtUserGetMenuBarInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, idObject, idItem, pmbi);
}

/// @brief Win32k/DXGK system call `NtUserGetMenuIndex` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x145F, `sa=0`).
/// @param menuHandle [in] Source type `HMENU`.
/// @param menuHandle2 [in] Source type `HMENU`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMenuIndex` (0x2AC9F0), ordinal 1054, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetMenuIndex = ULongPtr(CBNT_NTAPI*)(HMENU menuHandle, HMENU menuHandle2);
/// @brief Dynamically resolves `NtUserGetMenuIndex` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMenuIndex, NativeError> ResolveNtUserGetMenuIndex() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMenuIndex>(s_cache, ModuleNames::Win32u, "NtUserGetMenuIndex");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetMenuIndex(HMENU menuHandle, HMENU menuHandle2) noexcept
{
    const auto fn = ResolveNtUserGetMenuIndex();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menuHandle, menuHandle2);
}

/// @brief Win32k/DXGK system call `NtUserGetMenuItemRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1460, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param menu [in] Source type `HMENU`.
/// @param item [in] Source type `UINT`.
/// @param item2 [out] Source type `LPRECT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMenuItemRect` (0x256FD0), ordinal 1055, source `sdk_header:WinUser.h(GetMenuItemRect)`.
using TFnNtUserGetMenuItemRect = WinBool(CBNT_NTAPI*)(HWND wnd, HMENU menu, std::uint32_t item, RECT* item2);
/// @brief Dynamically resolves `NtUserGetMenuItemRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMenuItemRect, NativeError> ResolveNtUserGetMenuItemRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMenuItemRect>(s_cache, ModuleNames::Win32u, "NtUserGetMenuItemRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetMenuItemRect(HWND wnd, HMENU menu, std::uint32_t item, RECT* item2) noexcept
{
    const auto fn = ResolveNtUserGetMenuItemRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, menu, item, item2);
}

/// @brief Win32k/DXGK system call `NtUserGetMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1004, `sa=0`).
/// @param msg [out] Source type `LPMSG`.
/// @param wnd [in] Source type `HWND`.
/// @param msgFilterMin [in] Source type `UINT`.
/// @param msgFilterMax [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMessage` (0x396B0), ordinal 1056, source `sdk_header:WinUser.h(GetMessageW)`.
using TFnNtUserGetMessage = WinBool(CBNT_NTAPI*)(
    void* msg,
    HWND wnd,
    std::uint32_t msgFilterMin,
    std::uint32_t msgFilterMax);
/// @brief Dynamically resolves `NtUserGetMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMessage, NativeError> ResolveNtUserGetMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMessage>(s_cache, ModuleNames::Win32u, "NtUserGetMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetMessage(
    void* msg,
    HWND wnd,
    std::uint32_t msgFilterMin,
    std::uint32_t msgFilterMax) noexcept
{
    const auto fn = ResolveNtUserGetMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, wnd, msgFilterMin, msgFilterMax);
}

/// @brief Win32k/DXGK system call `NtUserGetMessagePos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1461, `sa=0`).
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMessagePos` (0x1A6A60), ordinal 1057, source `sdk_header:WinUser.h(GetMessagePos)`.
using TFnNtUserGetMessagePos = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetMessagePos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMessagePos, NativeError> ResolveNtUserGetMessagePos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMessagePos>(s_cache, ModuleNames::Win32u, "NtUserGetMessagePos");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetMessagePos() noexcept
{
    const auto fn = ResolveNtUserGetMessagePos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetMinuserIdForBaseWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1462, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetMinuserIdForBaseWindow` (0x1D7F30), ordinal 1058, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetMinuserIdForBaseWindow = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserGetMinuserIdForBaseWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMinuserIdForBaseWindow, NativeError> ResolveNtUserGetMinuserIdForBaseWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMinuserIdForBaseWindow>(s_cache, ModuleNames::Win32u, "NtUserGetMinuserIdForBaseWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetMinuserIdForBaseWindow(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserGetMinuserIdForBaseWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetModernAppWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1463, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetModernAppWindow` (0x19BC40), ordinal 1059, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetModernAppWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetModernAppWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetModernAppWindow, NativeError> ResolveNtUserGetModernAppWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetModernAppWindow>(s_cache, ModuleNames::Win32u, "NtUserGetModernAppWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetModernAppWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetModernAppWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetMouseMovePointsEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1464, `sa=1`).
/// @param size [in] Source type `UINT`.
/// @param point [in] Source type `LPMOUSEMOVEPOINT`.
/// @param buf [out] Source type `LPMOUSEMOVEPOINT`.
/// @param bufPoints [in] Source type `int`.
/// @param resolution [in] Source type `DWORD`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetMouseMovePointsEx` (0x2ACAD0), ordinal 1060, source `sdk_header:WinUser.h(GetMouseMovePointsEx)`.
using TFnNtUserGetMouseMovePointsEx = std::int32_t(CBNT_NTAPI*)(
    std::uint32_t size,
    void* point,
    void* buf,
    std::int32_t bufPoints,
    std::uint32_t resolution);
/// @brief Dynamically resolves `NtUserGetMouseMovePointsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetMouseMovePointsEx, NativeError> ResolveNtUserGetMouseMovePointsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetMouseMovePointsEx>(s_cache, ModuleNames::Win32u, "NtUserGetMouseMovePointsEx");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetMouseMovePointsEx(
    std::uint32_t size,
    void* point,
    void* buf,
    std::int32_t bufPoints,
    std::uint32_t resolution) noexcept
{
    const auto fn = ResolveNtUserGetMouseMovePointsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(size, point, buf, bufPoints, resolution);
}

/// @brief Win32k/DXGK system call `NtUserGetObjectInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1065, `sa=1`).
/// @param obj [in] Source type `HANDLE`.
/// @param index [in] Source type `ULONG_PTR`.
/// @param info [in] Source type `PVOID`.
/// @param length [in] Source type `ULONG`.
/// @param lengthNeeded [in] Source type `PULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetObjectInformation` (0x11D9F0), ordinal 1061, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetObjectInformation = ULongPtr(CBNT_NTAPI*)(
    NtHandle obj,
    ULongPtr index,
    void* info,
    std::uint32_t length,
    std::uint32_t* lengthNeeded);
/// @brief Dynamically resolves `NtUserGetObjectInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetObjectInformation, NativeError> ResolveNtUserGetObjectInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetObjectInformation>(s_cache, ModuleNames::Win32u, "NtUserGetObjectInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetObjectInformation(
    NtHandle obj,
    ULongPtr index,
    void* info,
    std::uint32_t length,
    std::uint32_t* lengthNeeded) noexcept
{
    const auto fn = ResolveNtUserGetObjectInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(obj, index, info, length, lengthNeeded);
}

/// @brief Win32k/DXGK system call `NtUserGetOemBitmapSize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1465, `sa=0`).
/// @param data [in] Source type `LPARAM`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetOemBitmapSize` (0x2ACC00), ordinal 1062, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetOemBitmapSize = ULongPtr(CBNT_NTAPI*)(LongPtr data, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetOemBitmapSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetOemBitmapSize, NativeError> ResolveNtUserGetOemBitmapSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetOemBitmapSize>(s_cache, ModuleNames::Win32u, "NtUserGetOemBitmapSize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetOemBitmapSize(LongPtr data, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetOemBitmapSize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(data, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetOpenClipboardWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C5, `sa=0`).
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserGetOpenClipboardWindow` (0x363C0), ordinal 1063, source `sdk_header:WinUser.h(GetOpenClipboardWindow)`.
using TFnNtUserGetOpenClipboardWindow = HWND(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetOpenClipboardWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetOpenClipboardWindow, NativeError> ResolveNtUserGetOpenClipboardWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetOpenClipboardWindow>(s_cache, ModuleNames::Win32u, "NtUserGetOpenClipboardWindow");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserGetOpenClipboardWindow() noexcept
{
    const auto fn = ResolveNtUserGetOpenClipboardWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetOwnerTransformedMonitorRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1337, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param monitorHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `LONG`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetOwnerTransformedMonitorRect` (0x2ACCB0), ordinal 1064, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetOwnerTransformedMonitorRect = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    NtHandle monitorHandle,
    std::int32_t value,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserGetOwnerTransformedMonitorRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetOwnerTransformedMonitorRect, NativeError> ResolveNtUserGetOwnerTransformedMonitorRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetOwnerTransformedMonitorRect>(s_cache, ModuleNames::Win32u, "NtUserGetOwnerTransformedMonitorRect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetOwnerTransformedMonitorRect(
    HWND windowHandle,
    NtHandle monitorHandle,
    std::int32_t value,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetOwnerTransformedMonitorRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, monitorHandle, value, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetPhysicalDeviceRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1466, `sa=0`).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPhysicalDeviceRect` (0x2ACDB0), ordinal 1065, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetPhysicalDeviceRect = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetPhysicalDeviceRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPhysicalDeviceRect, NativeError> ResolveNtUserGetPhysicalDeviceRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPhysicalDeviceRect>(s_cache, ModuleNames::Win32u, "NtUserGetPhysicalDeviceRect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPhysicalDeviceRect(ULongPtr enabled, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetPhysicalDeviceRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerCursorId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1467, `sa=0`).
/// @param pointerId [in] Source type `UINT32`.
/// @param cursorId [out] Source type `UINT32*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerCursorId` (0x1D7FC0), ordinal 1066, source `sdk_header:WinUser.h(GetPointerCursorId)`.
using TFnNtUserGetPointerCursorId = WinBool(CBNT_NTAPI*)(std::uint32_t pointerId, std::uint32_t* cursorId);
/// @brief Dynamically resolves `NtUserGetPointerCursorId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerCursorId, NativeError> ResolveNtUserGetPointerCursorId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerCursorId>(s_cache, ModuleNames::Win32u, "NtUserGetPointerCursorId");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetPointerCursorId(std::uint32_t pointerId, std::uint32_t* cursorId) noexcept
{
    const auto fn = ResolveNtUserGetPointerCursorId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerId, cursorId);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDevice` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1468, `sa=0`).
/// @param device [in] Source type `HANDLE`.
/// @param pointerDevice [out] Source type `POINTER_DEVICE_INFO*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerDevice` (0x194DA0), ordinal 1067, source `sdk_header:WinUser.h(GetPointerDevice)`.
using TFnNtUserGetPointerDevice = WinBool(CBNT_NTAPI*)(NtHandle device, void* pointerDevice);
/// @brief Dynamically resolves `NtUserGetPointerDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDevice, NativeError> ResolveNtUserGetPointerDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDevice>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDevice");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetPointerDevice(NtHandle device, void* pointerDevice) noexcept
{
    const auto fn = ResolveNtUserGetPointerDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(device, pointerDevice);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDeviceCursors` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1469, `sa=0`).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerDeviceCursors` (0x233BA0), ordinal 1068, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetPointerDeviceCursors = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled, void* outputPointer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerDeviceCursors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDeviceCursors, NativeError> ResolveNtUserGetPointerDeviceCursors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDeviceCursors>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDeviceCursors");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerDeviceCursors(ULongPtr enabled, void* outputPointer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerDeviceCursors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, outputPointer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDeviceInputSpace` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x146A, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerDeviceInputSpace` (0x1D8080), ordinal 1069, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetPointerDeviceInputSpace = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerDeviceInputSpace` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDeviceInputSpace, NativeError> ResolveNtUserGetPointerDeviceInputSpace() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDeviceInputSpace>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDeviceInputSpace");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerDeviceInputSpace(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerDeviceInputSpace();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDeviceOrientation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x146B, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerDeviceOrientation` (0xE7650), ordinal 1070, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetPointerDeviceOrientation = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerDeviceOrientation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDeviceOrientation, NativeError> ResolveNtUserGetPointerDeviceOrientation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDeviceOrientation>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDeviceOrientation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerDeviceOrientation(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerDeviceOrientation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDeviceProperties` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x146C, `sa=0`).
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerDeviceProperties` (0x2ACE90), ordinal 1071, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetPointerDeviceProperties = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled, void* outputPointer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerDeviceProperties` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDeviceProperties, NativeError> ResolveNtUserGetPointerDeviceProperties() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDeviceProperties>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDeviceProperties");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerDeviceProperties(ULongPtr enabled, void* outputPointer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerDeviceProperties();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, outputPointer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDeviceRects` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x146D, `sa=0`).
/// @param device [in] Source type `HANDLE`.
/// @param pointerDeviceRect [out] Source type `RECT*`.
/// @param displayRect [out] Source type `RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerDeviceRects` (0x92A90), ordinal 1072, source `sdk_header:WinUser.h(GetPointerDeviceRects)`.
using TFnNtUserGetPointerDeviceRects = WinBool(CBNT_NTAPI*)(NtHandle device, RECT* pointerDeviceRect, RECT* displayRect);
/// @brief Dynamically resolves `NtUserGetPointerDeviceRects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDeviceRects, NativeError> ResolveNtUserGetPointerDeviceRects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDeviceRects>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDeviceRects");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetPointerDeviceRects(NtHandle device, RECT* pointerDeviceRect, RECT* displayRect) noexcept
{
    const auto fn = ResolveNtUserGetPointerDeviceRects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(device, pointerDeviceRect, displayRect);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerDevices` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x146E, `sa=0`).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerDevices` (0xB9DE0), ordinal 1073, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetPointerDevices = ULongPtr(CBNT_NTAPI*)(void* outputPointer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerDevices` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerDevices, NativeError> ResolveNtUserGetPointerDevices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerDevices>(s_cache, ModuleNames::Win32u, "NtUserGetPointerDevices");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerDevices(void* outputPointer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerDevices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerFrameTimes` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x146F, `sa=0`).
/// @param enabled [in] Source type `USHORT`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerFrameTimes` (0x17C2F0), ordinal 1074, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetPointerFrameTimes = ULongPtr(CBNT_NTAPI*)(
    std::uint16_t enabled,
    std::uint32_t outputBufferLength,
    void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerFrameTimes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerFrameTimes, NativeError> ResolveNtUserGetPointerFrameTimes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerFrameTimes>(s_cache, ModuleNames::Win32u, "NtUserGetPointerFrameTimes");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerFrameTimes(
    std::uint16_t enabled,
    std::uint32_t outputBufferLength,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerFrameTimes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, outputBufferLength, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerIdForPromotion` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1470, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPointerIdForPromotion` (0x2AD130), ordinal 1075, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetPointerIdForPromotion = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetPointerIdForPromotion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerIdForPromotion, NativeError> ResolveNtUserGetPointerIdForPromotion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerIdForPromotion>(s_cache, ModuleNames::Win32u, "NtUserGetPointerIdForPromotion");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerIdForPromotion() noexcept
{
    const auto fn = ResolveNtUserGetPointerIdForPromotion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetPointerInfoList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1471, `sa=4`).
/// @param pointerId [in,optional] Source type `ULONG`.
/// @param value [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `LONG`.
/// @param enabled2 [in,optional] Source type `ULONG_PTR`.
/// @param enabled3 [in,optional] Source type `ULONG_PTR`.
/// @param entriesCount [in,out,optional] Source type `PVOID`.
/// @param pointerCount [in,out,optional] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerInfoList` (0x113190), ordinal 1076, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetPointerInfoList = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t pointerId,
    std::uint32_t value,
    std::int32_t enabled,
    ULongPtr enabled2,
    ULongPtr enabled3,
    void* entriesCount,
    void* pointerCount,
    void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerInfoList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerInfoList, NativeError> ResolveNtUserGetPointerInfoList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerInfoList>(s_cache, ModuleNames::Win32u, "NtUserGetPointerInfoList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerInfoList(
    std::uint32_t pointerId,
    std::uint32_t value,
    std::int32_t enabled,
    ULongPtr enabled2,
    ULongPtr enabled3,
    void* entriesCount,
    void* pointerCount,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerInfoList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerId, value, enabled, enabled2, enabled3, entriesCount, pointerCount, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerInputTransform` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1472, `sa=0`).
/// @param pointerId [in] Source type `UINT32`.
/// @param historyCount [in] Source type `UINT32`.
/// @param inputTransform [in] Source type `INPUT_TRANSFORM*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerInputTransform` (0x17B990), ordinal 1077, source `sdk_header:WinUser.h(GetPointerInputTransform)`.
using TFnNtUserGetPointerInputTransform = WinBool(CBNT_NTAPI*)(
    std::uint32_t pointerId,
    std::uint32_t historyCount,
    void* inputTransform);
/// @brief Dynamically resolves `NtUserGetPointerInputTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerInputTransform, NativeError> ResolveNtUserGetPointerInputTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerInputTransform>(s_cache, ModuleNames::Win32u, "NtUserGetPointerInputTransform");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetPointerInputTransform(
    std::uint32_t pointerId,
    std::uint32_t historyCount,
    void* inputTransform) noexcept
{
    const auto fn = ResolveNtUserGetPointerInputTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerId, historyCount, inputTransform);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerProprietaryId` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1473, `sa=0`).
/// @param identifier [in] Source type `ULONG`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerProprietaryId` (0x1D8150), ordinal 1078, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetPointerProprietaryId = ULongPtr(CBNT_NTAPI*)(std::uint32_t identifier, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetPointerProprietaryId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerProprietaryId, NativeError> ResolveNtUserGetPointerProprietaryId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerProprietaryId>(s_cache, ModuleNames::Win32u, "NtUserGetPointerProprietaryId");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetPointerProprietaryId(std::uint32_t identifier, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetPointerProprietaryId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(identifier, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetPointerType` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1474, `sa=0`).
/// @param pointerId [in] Source type `UINT32`.
/// @param pointerType [out] Source type `POINTER_INPUT_TYPE*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetPointerType` (0x1804E0), ordinal 1079, source `sdk_header:WinUser.h(GetPointerType)`.
using TFnNtUserGetPointerType = WinBool(CBNT_NTAPI*)(std::uint32_t pointerId, void* pointerType);
/// @brief Dynamically resolves `NtUserGetPointerType` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPointerType, NativeError> ResolveNtUserGetPointerType() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPointerType>(s_cache, ModuleNames::Win32u, "NtUserGetPointerType");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetPointerType(std::uint32_t pointerId, void* pointerType) noexcept
{
    const auto fn = ResolveNtUserGetPointerType();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerId, pointerType);
}

/// @brief Win32k/DXGK system call `NtUserGetPriorityClipboardFormat` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1475, `sa=0`).
/// @param paFormatPriorityList [in] Source type `UINT*`.
/// @param formats [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetPriorityClipboardFormat` (0x232800), ordinal 1081, source `sdk_header:WinUser.h(GetPriorityClipboardFormat)`.
using TFnNtUserGetPriorityClipboardFormat = std::int32_t(CBNT_NTAPI*)(std::uint32_t* paFormatPriorityList, std::int32_t formats);
/// @brief Dynamically resolves `NtUserGetPriorityClipboardFormat` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPriorityClipboardFormat, NativeError> ResolveNtUserGetPriorityClipboardFormat() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPriorityClipboardFormat>(s_cache, ModuleNames::Win32u, "NtUserGetPriorityClipboardFormat");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetPriorityClipboardFormat(std::uint32_t* paFormatPriorityList, std::int32_t formats) noexcept
{
    const auto fn = ResolveNtUserGetPriorityClipboardFormat();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(paFormatPriorityList, formats);
}

/// @brief Win32k/DXGK system call `NtUserGetProcessDefaultLayout` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1476, `sa=0`).
/// @param defaultLayout [in] Source type `DWORD*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetProcessDefaultLayout` (0x233F90), ordinal 1082, source `sdk_header:WinUser.h(GetProcessDefaultLayout)`.
using TFnNtUserGetProcessDefaultLayout = WinBool(CBNT_NTAPI*)(std::uint32_t* defaultLayout);
/// @brief Dynamically resolves `NtUserGetProcessDefaultLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProcessDefaultLayout, NativeError> ResolveNtUserGetProcessDefaultLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProcessDefaultLayout>(s_cache, ModuleNames::Win32u, "NtUserGetProcessDefaultLayout");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetProcessDefaultLayout(std::uint32_t* defaultLayout) noexcept
{
    const auto fn = ResolveNtUserGetProcessDefaultLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultLayout);
}

/// @brief Win32k/DXGK system call `NtUserGetProcessDpiAwarenessContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1477, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetProcessDpiAwarenessContext` (0x12E450), ordinal 1083, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetProcessDpiAwarenessContext = ULongPtr(CBNT_NTAPI*)(NtHandle processHandle);
/// @brief Dynamically resolves `NtUserGetProcessDpiAwarenessContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProcessDpiAwarenessContext, NativeError> ResolveNtUserGetProcessDpiAwarenessContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProcessDpiAwarenessContext>(s_cache, ModuleNames::Win32u, "NtUserGetProcessDpiAwarenessContext");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetProcessDpiAwarenessContext(NtHandle processHandle) noexcept
{
    const auto fn = ResolveNtUserGetProcessDpiAwarenessContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetProcessUIContextInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1478, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetProcessUIContextInformation` (0x2113B0), ordinal 1084, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetProcessUIContextInformation = ULongPtr(CBNT_NTAPI*)(NtHandle processHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetProcessUIContextInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProcessUIContextInformation, NativeError> ResolveNtUserGetProcessUIContextInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProcessUIContextInformation>(s_cache, ModuleNames::Win32u, "NtUserGetProcessUIContextInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetProcessUIContextInformation(NtHandle processHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetProcessUIContextInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetProcessWindowStation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x101F, `sa=0`).
/// @return `HWINSTA`
/// @note Kernel stub: `win32kbase.sys!NtUserGetProcessWindowStation` (0x1329D0), ordinal 1085, source `sdk_header:WinUser.h(GetProcessWindowStation)`.
using TFnNtUserGetProcessWindowStation = HWINSTA(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetProcessWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProcessWindowStation, NativeError> ResolveNtUserGetProcessWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProcessWindowStation>(s_cache, ModuleNames::Win32u, "NtUserGetProcessWindowStation");
}
[[nodiscard]] inline std::expected<HWINSTA, NativeError> InvokeNtUserGetProcessWindowStation() noexcept
{
    const auto fn = ResolveNtUserGetProcessWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetProp` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x100C, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param string [in] Source type `LPCWSTR`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kfull.sys!NtUserGetProp` (0x1E2B10), ordinal 1086, source `sdk_header:WinUser.h(GetPropW)`.
using TFnNtUserGetProp = NtHandle(CBNT_NTAPI*)(HWND wnd, const wchar_t* string);
/// @brief Dynamically resolves `NtUserGetProp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProp, NativeError> ResolveNtUserGetProp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProp>(s_cache, ModuleNames::Win32u, "NtUserGetProp");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserGetProp(HWND wnd, const wchar_t* string) noexcept
{
    const auto fn = ResolveNtUserGetProp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, string);
}

/// @brief Win32k/DXGK system call `NtUserGetProp2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1479, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param string [in] Source type `PCSTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetProp2` (0x257180), ordinal 1087, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetProp2 = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, const char* string);
/// @brief Dynamically resolves `NtUserGetProp2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetProp2, NativeError> ResolveNtUserGetProp2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetProp2>(s_cache, ModuleNames::Win32u, "NtUserGetProp2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetProp2(HWND windowHandle, const char* string) noexcept
{
    const auto fn = ResolveNtUserGetProp2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, string);
}

/// @brief Win32k/DXGK system call `NtUserGetQueueIocp` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x147A, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetQueueIocp` (0x2AD180), ordinal 1088, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetQueueIocp = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetQueueIocp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetQueueIocp, NativeError> ResolveNtUserGetQueueIocp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetQueueIocp>(s_cache, ModuleNames::Win32u, "NtUserGetQueueIocp");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetQueueIocp() noexcept
{
    const auto fn = ResolveNtUserGetQueueIocp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetQueueStatus` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x147B, `sa=0`).
/// @param flags [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetQueueStatus` (0x3FD20), ordinal 1089, source `sdk_header:WinUser.h(GetQueueStatus)`.
using TFnNtUserGetQueueStatus = std::uint32_t(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `NtUserGetQueueStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetQueueStatus, NativeError> ResolveNtUserGetQueueStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetQueueStatus>(s_cache, ModuleNames::Win32u, "NtUserGetQueueStatus");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetQueueStatus(std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserGetQueueStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Win32k/DXGK system call `NtUserGetQueueStatusReadonly` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x147C, `sa=0`).
/// @param queueStatusReadonly [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetQueueStatusReadonly` (0x188760), ordinal 1090, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetQueueStatusReadonly = ULongPtr(CBNT_NTAPI*)(ULongPtr queueStatusReadonly);
/// @brief Dynamically resolves `NtUserGetQueueStatusReadonly` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetQueueStatusReadonly, NativeError> ResolveNtUserGetQueueStatusReadonly() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetQueueStatusReadonly>(s_cache, ModuleNames::Win32u, "NtUserGetQueueStatusReadonly");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetQueueStatusReadonly(ULongPtr queueStatusReadonly) noexcept
{
    const auto fn = ResolveNtUserGetQueueStatusReadonly();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(queueStatusReadonly);
}

/// @brief Win32k/DXGK system call `NtUserGetRawInputBuffer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x147D, `sa=0`).
/// @param rawinput [in,out,optional] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRawInputBuffer` (0x1D1EE0), ordinal 1091, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetRawInputBuffer = ULongPtr(CBNT_NTAPI*)(void* rawinput, std::uint32_t* outputValue, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserGetRawInputBuffer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRawInputBuffer, NativeError> ResolveNtUserGetRawInputBuffer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRawInputBuffer>(s_cache, ModuleNames::Win32u, "NtUserGetRawInputBuffer");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetRawInputBuffer(void* rawinput, std::uint32_t* outputValue, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserGetRawInputBuffer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawinput, outputValue, parameter);
}

/// @brief Win32k/DXGK system call `NtUserGetRawInputData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x147E, `sa=1`).
/// @param rawInputDataContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG`.
/// @param destination [out,optional] Source type `PVOID`.
/// @param outputValue [out] Source type `PULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRawInputData` (0x18A640), ordinal 1092, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetRawInputData = ULongPtr(CBNT_NTAPI*)(
    ULongPtr rawInputDataContext,
    std::uint32_t length,
    void* destination,
    std::uint32_t* outputValue,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserGetRawInputData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRawInputData, NativeError> ResolveNtUserGetRawInputData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRawInputData>(s_cache, ModuleNames::Win32u, "NtUserGetRawInputData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetRawInputData(
    ULongPtr rawInputDataContext,
    std::uint32_t length,
    void* destination,
    std::uint32_t* outputValue,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserGetRawInputData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawInputDataContext, length, destination, outputValue, parameter);
}

/// @brief Win32k/DXGK system call `NtUserGetRawInputDeviceInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x147F, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRawInputDeviceInfo` (0x90E10), ordinal 1093, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetRawInputDeviceInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserGetRawInputDeviceInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRawInputDeviceInfo, NativeError> ResolveNtUserGetRawInputDeviceInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRawInputDeviceInfo>(s_cache, ModuleNames::Win32u, "NtUserGetRawInputDeviceInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetRawInputDeviceInfo(
    NtHandle objectHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetRawInputDeviceInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, operationClass, outputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetRawInputDeviceList` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1480, `sa=0`).
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRawInputDeviceList` (0xB89A0), ordinal 1094, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetRawInputDeviceList = ULongPtr(CBNT_NTAPI*)(void* outputBuffer, void* outputPointer, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserGetRawInputDeviceList` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRawInputDeviceList, NativeError> ResolveNtUserGetRawInputDeviceList() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRawInputDeviceList>(s_cache, ModuleNames::Win32u, "NtUserGetRawInputDeviceList");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetRawInputDeviceList(void* outputBuffer, void* outputPointer, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserGetRawInputDeviceList();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, outputPointer, parameter);
}

/// @brief Win32k/DXGK system call `NtUserGetRawPointerDeviceData` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1481, `sa=1`).
/// @param pointerId [in] Source type `UINT32`.
/// @param historyCount [in] Source type `UINT32`.
/// @param propertiesCount [in] Source type `UINT32`.
/// @param properties [in] Source type `POINTER_DEVICE_PROPERTY*`.
/// @param values [out] Source type `LONG*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserGetRawPointerDeviceData` (0x1D8220), ordinal 1095, source `sdk_header:WinUser.h(GetRawPointerDeviceData)`.
using TFnNtUserGetRawPointerDeviceData = WinBool(CBNT_NTAPI*)(
    std::uint32_t pointerId,
    std::uint32_t historyCount,
    std::uint32_t propertiesCount,
    void* properties,
    std::int32_t* values);
/// @brief Dynamically resolves `NtUserGetRawPointerDeviceData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRawPointerDeviceData, NativeError> ResolveNtUserGetRawPointerDeviceData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRawPointerDeviceData>(s_cache, ModuleNames::Win32u, "NtUserGetRawPointerDeviceData");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetRawPointerDeviceData(
    std::uint32_t pointerId,
    std::uint32_t historyCount,
    std::uint32_t propertiesCount,
    void* properties,
    std::int32_t* values) noexcept
{
    const auto fn = ResolveNtUserGetRawPointerDeviceData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(pointerId, historyCount, propertiesCount, properties, values);
}

/// @brief Win32k/DXGK system call `NtUserGetRegisteredRawInputDevices` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1482, `sa=0`).
/// @param rawInputDevices [in] Source type `PRAWINPUTDEVICE`.
/// @param puiNumDevices [in] Source type `PUINT`.
/// @param size [in] Source type `UINT`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRegisteredRawInputDevices` (0x223ED0), ordinal 1096, source `sdk_header:WinUser.h(GetRegisteredRawInputDevices)`.
using TFnNtUserGetRegisteredRawInputDevices = std::uint32_t(CBNT_NTAPI*)(void* rawInputDevices, std::uint32_t* puiNumDevices, std::uint32_t size);
/// @brief Dynamically resolves `NtUserGetRegisteredRawInputDevices` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRegisteredRawInputDevices, NativeError> ResolveNtUserGetRegisteredRawInputDevices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRegisteredRawInputDevices>(s_cache, ModuleNames::Win32u, "NtUserGetRegisteredRawInputDevices");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetRegisteredRawInputDevices(void* rawInputDevices, std::uint32_t* puiNumDevices, std::uint32_t size) noexcept
{
    const auto fn = ResolveNtUserGetRegisteredRawInputDevices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawInputDevices, puiNumDevices, size);
}

/// @brief Win32k/DXGK system call `NtUserGetRequiredCursorSizes` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1483, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetRequiredCursorSizes` (0x1D91B0), ordinal 1097, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetRequiredCursorSizes = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetRequiredCursorSizes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetRequiredCursorSizes, NativeError> ResolveNtUserGetRequiredCursorSizes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetRequiredCursorSizes>(s_cache, ModuleNames::Win32u, "NtUserGetRequiredCursorSizes");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetRequiredCursorSizes(NtHandle objectHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetRequiredCursorSizes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetResizeDCompositionSynchronizationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1484, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetResizeDCompositionSynchronizationObject` (0x2AD1D0), ordinal 1098, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetResizeDCompositionSynchronizationObject = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetResizeDCompositionSynchronizationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetResizeDCompositionSynchronizationObject, NativeError> ResolveNtUserGetResizeDCompositionSynchronizationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetResizeDCompositionSynchronizationObject>(s_cache, ModuleNames::Win32u, "NtUserGetResizeDCompositionSynchronizationObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetResizeDCompositionSynchronizationObject(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetResizeDCompositionSynchronizationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetScrollBarInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x108B, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param idObject [in] Source type `LONG`.
/// @param psbi [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetScrollBarInfo` (0x1BFE10), ordinal 1099, source `sdk_header:WinUser.h(GetScrollBarInfo)`.
using TFnNtUserGetScrollBarInfo = WinBool(CBNT_NTAPI*)(HWND hwnd, std::int32_t idObject, void* psbi);
/// @brief Dynamically resolves `NtUserGetScrollBarInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetScrollBarInfo, NativeError> ResolveNtUserGetScrollBarInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetScrollBarInfo>(s_cache, ModuleNames::Win32u, "NtUserGetScrollBarInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetScrollBarInfo(HWND hwnd, std::int32_t idObject, void* psbi) noexcept
{
    const auto fn = ResolveNtUserGetScrollBarInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, idObject, psbi);
}

/// @brief Win32k/DXGK system call `NtUserGetSendMessageReceiver` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1485, `sa=0`).
/// @param sendMessageReceiver [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetSendMessageReceiver` (0x2AD3A0), ordinal 1100, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetSendMessageReceiver = ULongPtr(CBNT_NTAPI*)(ULongPtr sendMessageReceiver);
/// @brief Dynamically resolves `NtUserGetSendMessageReceiver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSendMessageReceiver, NativeError> ResolveNtUserGetSendMessageReceiver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSendMessageReceiver>(s_cache, ModuleNames::Win32u, "NtUserGetSendMessageReceiver");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetSendMessageReceiver(ULongPtr sendMessageReceiver) noexcept
{
    const auto fn = ResolveNtUserGetSendMessageReceiver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sendMessageReceiver);
}

/// @brief Win32k/DXGK system call `NtUserGetSharedWindowData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1486, `sa=0`).
/// @param sharedWindowDataContext [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserGetSharedWindowData` (0x25DF4), ordinal 1101, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserGetSharedWindowData = ULongPtr(CBNT_NTAPI*)(
    ULongPtr sharedWindowDataContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4);
/// @brief Dynamically resolves `NtUserGetSharedWindowData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSharedWindowData, NativeError> ResolveNtUserGetSharedWindowData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSharedWindowData>(s_cache, ModuleNames::Win32u, "NtUserGetSharedWindowData");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetSharedWindowData(
    ULongPtr sharedWindowDataContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4) noexcept
{
    const auto fn = ResolveNtUserGetSharedWindowData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedWindowDataContext, unusedArg2, unusedArg3, unusedArg4);
}

/// @brief Win32k/DXGK system call `NtUserGetSysMenuOffset` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1487, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetSysMenuOffset` (0x2AD4E0), ordinal 1103, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetSysMenuOffset = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetSysMenuOffset` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSysMenuOffset, NativeError> ResolveNtUserGetSysMenuOffset() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSysMenuOffset>(s_cache, ModuleNames::Win32u, "NtUserGetSysMenuOffset");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetSysMenuOffset(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetSysMenuOffset();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetSystemContentRects` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1488, `sa=0`).
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetSystemContentRects` (0x1D8410), ordinal 1104, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetSystemContentRects = ULongPtr(CBNT_NTAPI*)(void* outputPointer, void* outputBuffer);
/// @brief Dynamically resolves `NtUserGetSystemContentRects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSystemContentRects, NativeError> ResolveNtUserGetSystemContentRects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSystemContentRects>(s_cache, ModuleNames::Win32u, "NtUserGetSystemContentRects");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetSystemContentRects(void* outputPointer, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetSystemContentRects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetSystemDpiForProcess` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1489, `sa=0`).
/// @param process [in] Source type `HANDLE`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetSystemDpiForProcess` (0x16D7C0), ordinal 1105, source `sdk_header:WinUser.h(GetSystemDpiForProcess)`.
using TFnNtUserGetSystemDpiForProcess = std::uint32_t(CBNT_NTAPI*)(NtHandle process);
/// @brief Dynamically resolves `NtUserGetSystemDpiForProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSystemDpiForProcess, NativeError> ResolveNtUserGetSystemDpiForProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSystemDpiForProcess>(s_cache, ModuleNames::Win32u, "NtUserGetSystemDpiForProcess");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetSystemDpiForProcess(NtHandle process) noexcept
{
    const auto fn = ResolveNtUserGetSystemDpiForProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process);
}

/// @brief Win32k/DXGK system call `NtUserGetSystemMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x105B, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param revert [in] Source type `BOOL`.
/// @return `HMENU`
/// @note Kernel stub: `win32kfull.sys!NtUserGetSystemMenu` (0x2AD590), ordinal 1106, source `sdk_header:WinUser.h(GetSystemMenu)`.
using TFnNtUserGetSystemMenu = HMENU(CBNT_NTAPI*)(HWND wnd, WinBool revert);
/// @brief Dynamically resolves `NtUserGetSystemMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSystemMenu, NativeError> ResolveNtUserGetSystemMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSystemMenu>(s_cache, ModuleNames::Win32u, "NtUserGetSystemMenu");
}
[[nodiscard]] inline std::expected<HMENU, NativeError> InvokeNtUserGetSystemMenu(HWND wnd, WinBool revert) noexcept
{
    const auto fn = ResolveNtUserGetSystemMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, revert);
}

/// @brief Win32k/DXGK system call `NtUserGetThreadDesktop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x107B, `sa=0`).
/// @param threadId [in] Source type `DWORD`.
/// @return `HDESK`
/// @note Kernel stub: `win32kbase.sys!NtUserGetThreadDesktop` (0x134B60), ordinal 1107, source `sdk_header:WinUser.h(GetThreadDesktop)`.
using TFnNtUserGetThreadDesktop = HDESK(CBNT_NTAPI*)(std::uint32_t threadId);
/// @brief Dynamically resolves `NtUserGetThreadDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetThreadDesktop, NativeError> ResolveNtUserGetThreadDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetThreadDesktop>(s_cache, ModuleNames::Win32u, "NtUserGetThreadDesktop");
}
[[nodiscard]] inline std::expected<HDESK, NativeError> InvokeNtUserGetThreadDesktop(std::uint32_t threadId) noexcept
{
    const auto fn = ResolveNtUserGetThreadDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId);
}

/// @brief Win32k/DXGK system call `NtUserGetThreadState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1000, `sa=0`).
/// @param operationClass [in,optional] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetThreadState` (0x1D10D0), ordinal 1108, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetThreadState = ULongPtr(CBNT_NTAPI*)(std::uint32_t operationClass);
/// @brief Dynamically resolves `NtUserGetThreadState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetThreadState, NativeError> ResolveNtUserGetThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetThreadState>(s_cache, ModuleNames::Win32u, "NtUserGetThreadState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetThreadState(std::uint32_t operationClass) noexcept
{
    const auto fn = ResolveNtUserGetThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass);
}

/// @brief Win32k/DXGK system call `NtUserGetTitleBarInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1087, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param pti [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetTitleBarInfo` (0x1D5320), ordinal 1109, source `sdk_header:WinUser.h(GetTitleBarInfo)`.
using TFnNtUserGetTitleBarInfo = WinBool(CBNT_NTAPI*)(HWND hwnd, void* pti);
/// @brief Dynamically resolves `NtUserGetTitleBarInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetTitleBarInfo, NativeError> ResolveNtUserGetTitleBarInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetTitleBarInfo>(s_cache, ModuleNames::Win32u, "NtUserGetTitleBarInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetTitleBarInfo(HWND hwnd, void* pti) noexcept
{
    const auto fn = ResolveNtUserGetTitleBarInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, pti);
}

/// @brief Win32k/DXGK system call `NtUserGetTopLevelWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x148A, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetTopLevelWindow` (0x22C5A0), ordinal 1110, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetTopLevelWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetTopLevelWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetTopLevelWindow, NativeError> ResolveNtUserGetTopLevelWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetTopLevelWindow>(s_cache, ModuleNames::Win32u, "NtUserGetTopLevelWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetTopLevelWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetTopLevelWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetTouchInputInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x148B, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param length [in] Source type `SIZE_T`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetTouchInputInfo` (0x20D400), ordinal 1111, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetTouchInputInfo = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    SizeT length,
    void* outputBuffer,
    ULongPtr outputBufferLength);
/// @brief Dynamically resolves `NtUserGetTouchInputInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetTouchInputInfo, NativeError> ResolveNtUserGetTouchInputInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetTouchInputInfo>(s_cache, ModuleNames::Win32u, "NtUserGetTouchInputInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetTouchInputInfo(
    NtHandle objectHandle,
    SizeT length,
    void* outputBuffer,
    ULongPtr outputBufferLength) noexcept
{
    const auto fn = ResolveNtUserGetTouchInputInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, length, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserGetTouchValidationStatus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x148C, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetTouchValidationStatus` (0x2AD640), ordinal 1112, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetTouchValidationStatus = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserGetTouchValidationStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetTouchValidationStatus, NativeError> ResolveNtUserGetTouchValidationStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetTouchValidationStatus>(s_cache, ModuleNames::Win32u, "NtUserGetTouchValidationStatus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetTouchValidationStatus(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserGetTouchValidationStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetUniformSpaceMapping` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x148D, `sa=0`).
/// @param uniformSpaceMappingContext [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserGetUniformSpaceMapping` (0x106920), ordinal 1113, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserGetUniformSpaceMapping = ULongPtr(CBNT_NTAPI*)(ULongPtr uniformSpaceMappingContext, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetUniformSpaceMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetUniformSpaceMapping, NativeError> ResolveNtUserGetUniformSpaceMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetUniformSpaceMapping>(s_cache, ModuleNames::Win32u, "NtUserGetUniformSpaceMapping");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetUniformSpaceMapping(ULongPtr uniformSpaceMappingContext, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetUniformSpaceMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uniformSpaceMappingContext, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetUnpredictedMessagePos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x148E, `sa=0`).
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetUnpredictedMessagePos` (0x2AD6D0), ordinal 1114, source `sdk_header:WinUser.h(GetUnpredictedMessagePos)`.
using TFnNtUserGetUnpredictedMessagePos = std::uint32_t(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserGetUnpredictedMessagePos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetUnpredictedMessagePos, NativeError> ResolveNtUserGetUnpredictedMessagePos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetUnpredictedMessagePos>(s_cache, ModuleNames::Win32u, "NtUserGetUnpredictedMessagePos");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetUnpredictedMessagePos() noexcept
{
    const auto fn = ResolveNtUserGetUnpredictedMessagePos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserGetUpdateRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x104E, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param rect [out,optional] Source type `LPRECT`.
/// @param erase [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetUpdateRect` (0x19FC00), ordinal 1115, source `sdk_header:WinUser.h(GetUpdateRect)`.
using TFnNtUserGetUpdateRect = WinBool(CBNT_NTAPI*)(HWND wnd, RECT* rect, WinBool erase);
/// @brief Dynamically resolves `NtUserGetUpdateRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetUpdateRect, NativeError> ResolveNtUserGetUpdateRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetUpdateRect>(s_cache, ModuleNames::Win32u, "NtUserGetUpdateRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetUpdateRect(HWND wnd, RECT* rect, WinBool erase) noexcept
{
    const auto fn = ResolveNtUserGetUpdateRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rect, erase);
}

/// @brief Win32k/DXGK system call `NtUserGetUpdateRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x107E, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param rgn [in] Source type `HRGN`.
/// @param erase [in] Source type `BOOL`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetUpdateRgn` (0x12E10), ordinal 1116, source `sdk_header:WinUser.h(GetUpdateRgn)`.
using TFnNtUserGetUpdateRgn = std::int32_t(CBNT_NTAPI*)(HWND wnd, HRGN rgn, WinBool erase);
/// @brief Dynamically resolves `NtUserGetUpdateRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetUpdateRgn, NativeError> ResolveNtUserGetUpdateRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetUpdateRgn>(s_cache, ModuleNames::Win32u, "NtUserGetUpdateRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserGetUpdateRgn(HWND wnd, HRGN rgn, WinBool erase) noexcept
{
    const auto fn = ResolveNtUserGetUpdateRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rgn, erase);
}

/// @brief Win32k/DXGK system call `NtUserGetUpdatedClipboardFormats` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x148F, `sa=0`).
/// @param formats [in] Source type `PUINT`.
/// @param formats2 [in] Source type `UINT`.
/// @param pcFormatsOut [out] Source type `PUINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetUpdatedClipboardFormats` (0x2572E0), ordinal 1117, source `sdk_header:WinUser.h(GetUpdatedClipboardFormats)`.
using TFnNtUserGetUpdatedClipboardFormats = WinBool(CBNT_NTAPI*)(
    std::uint32_t* formats,
    std::uint32_t formats2,
    std::uint32_t* pcFormatsOut);
/// @brief Dynamically resolves `NtUserGetUpdatedClipboardFormats` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetUpdatedClipboardFormats, NativeError> ResolveNtUserGetUpdatedClipboardFormats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetUpdatedClipboardFormats>(s_cache, ModuleNames::Win32u, "NtUserGetUpdatedClipboardFormats");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetUpdatedClipboardFormats(
    std::uint32_t* formats,
    std::uint32_t formats2,
    std::uint32_t* pcFormatsOut) noexcept
{
    const auto fn = ResolveNtUserGetUpdatedClipboardFormats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(formats, formats2, pcFormatsOut);
}

/// @brief Win32k/DXGK system call `NtUserGetWOWClass` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1490, `sa=0`).
/// @param wowClassContext [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWOWClass` (0x2AD720), ordinal 1118, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWOWClass = ULongPtr(CBNT_NTAPI*)(ULongPtr wowClassContext, const std::uint32_t* inputBuffer);
/// @brief Dynamically resolves `NtUserGetWOWClass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWOWClass, NativeError> ResolveNtUserGetWOWClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWOWClass>(s_cache, ModuleNames::Win32u, "NtUserGetWOWClass");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWOWClass(ULongPtr wowClassContext, const std::uint32_t* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetWOWClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wowClassContext, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetWinStationInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1491, `sa=0`).
/// @param winStationInfo [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWinStationInfo` (0x2AD830), ordinal 1119, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWinStationInfo = ULongPtr(CBNT_NTAPI*)(ULongPtr winStationInfo);
/// @brief Dynamically resolves `NtUserGetWinStationInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWinStationInfo, NativeError> ResolveNtUserGetWinStationInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWinStationInfo>(s_cache, ModuleNames::Win32u, "NtUserGetWinStationInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWinStationInfo(ULongPtr winStationInfo) noexcept
{
    const auto fn = ResolveNtUserGetWinStationInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(winStationInfo);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowBand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1492, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowBand` (0x2AD870), ordinal 1120, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowBand = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetWindowBand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowBand, NativeError> ResolveNtUserGetWindowBand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowBand>(s_cache, ModuleNames::Win32u, "NtUserGetWindowBand");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowBand(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetWindowBand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowCompositionAttribute` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1493, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowCompositionAttribute` (0x1E9930), ordinal 1121, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowCompositionAttribute = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserGetWindowCompositionAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowCompositionAttribute, NativeError> ResolveNtUserGetWindowCompositionAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowCompositionAttribute>(s_cache, ModuleNames::Win32u, "NtUserGetWindowCompositionAttribute");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowCompositionAttribute(HWND windowHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserGetWindowCompositionAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowCompositionInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1494, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedParam2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowCompositionInfo` (0x2AD920), ordinal 1122, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowCompositionInfo = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr unusedParam2);
/// @brief Dynamically resolves `NtUserGetWindowCompositionInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowCompositionInfo, NativeError> ResolveNtUserGetWindowCompositionInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowCompositionInfo>(s_cache, ModuleNames::Win32u, "NtUserGetWindowCompositionInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowCompositionInfo(HWND windowHandle, ULongPtr unusedParam2) noexcept
{
    const auto fn = ResolveNtUserGetWindowCompositionInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedParam2);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowContextHelpId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1495, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowContextHelpId` (0x2AD970), ordinal 1123, source `sdk_header:WinUser.h(GetWindowContextHelpId)`.
using TFnNtUserGetWindowContextHelpId = std::uint32_t(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetWindowContextHelpId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowContextHelpId, NativeError> ResolveNtUserGetWindowContextHelpId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowContextHelpId>(s_cache, ModuleNames::Win32u, "NtUserGetWindowContextHelpId");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetWindowContextHelpId(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetWindowContextHelpId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowDC` (manual-audited, Build 10.0.26340.10032 ref SSN 0x105E, `sa=0`).
/// @param hwnd [in,optional] Source type `HWND`.
/// @return `HDC`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowDC` (0x1B96D0), ordinal 1124, source `manual_kernel_audit`.
using TFnNtUserGetWindowDC = HDC(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserGetWindowDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowDC, NativeError> ResolveNtUserGetWindowDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowDC>(s_cache, ModuleNames::Win32u, "NtUserGetWindowDC");
}
[[nodiscard]] inline std::expected<HDC, NativeError> InvokeNtUserGetWindowDC(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserGetWindowDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowDisplayAffinity` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1496, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param affinity [out] Source type `DWORD*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowDisplayAffinity` (0x1CBAD0), ordinal 1125, source `sdk_header:WinUser.h(GetWindowDisplayAffinity)`.
using TFnNtUserGetWindowDisplayAffinity = WinBool(CBNT_NTAPI*)(HWND wnd, std::uint32_t* affinity);
/// @brief Dynamically resolves `NtUserGetWindowDisplayAffinity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowDisplayAffinity, NativeError> ResolveNtUserGetWindowDisplayAffinity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowDisplayAffinity>(s_cache, ModuleNames::Win32u, "NtUserGetWindowDisplayAffinity");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetWindowDisplayAffinity(HWND wnd, std::uint32_t* affinity) noexcept
{
    const auto fn = ResolveNtUserGetWindowDisplayAffinity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, affinity);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowFeedbackSetting` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1497, `sa=1`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in] Source type `BOOLEAN`.
/// @param flags [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBuffer2 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowFeedbackSetting` (0x1D5B80), ordinal 1126, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowFeedbackSetting = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    NtBoolean enabled,
    std::uint32_t flags,
    void* outputBuffer,
    void* outputBuffer2);
/// @brief Dynamically resolves `NtUserGetWindowFeedbackSetting` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowFeedbackSetting, NativeError> ResolveNtUserGetWindowFeedbackSetting() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowFeedbackSetting>(s_cache, ModuleNames::Win32u, "NtUserGetWindowFeedbackSetting");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowFeedbackSetting(
    HWND windowHandle,
    NtBoolean enabled,
    std::uint32_t flags,
    void* outputBuffer,
    void* outputBuffer2) noexcept
{
    const auto fn = ResolveNtUserGetWindowFeedbackSetting();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled, flags, outputBuffer, outputBuffer2);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowMinimizeRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1498, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowMinimizeRect` (0x1F2080), ordinal 1127, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowMinimizeRect = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserGetWindowMinimizeRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowMinimizeRect, NativeError> ResolveNtUserGetWindowMinimizeRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowMinimizeRect>(s_cache, ModuleNames::Win32u, "NtUserGetWindowMinimizeRect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowMinimizeRect(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserGetWindowMinimizeRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowPlacement` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C2, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param windowPlacement [out] Source type `WINDOWPLACEMENT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowPlacement` (0x208580), ordinal 1128, source `sdk_header:WinUser.h(GetWindowPlacement)`.
using TFnNtUserGetWindowPlacement = WinBool(CBNT_NTAPI*)(HWND wnd, void* windowPlacement);
/// @brief Dynamically resolves `NtUserGetWindowPlacement` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowPlacement, NativeError> ResolveNtUserGetWindowPlacement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowPlacement>(s_cache, ModuleNames::Win32u, "NtUserGetWindowPlacement");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserGetWindowPlacement(HWND wnd, void* windowPlacement) noexcept
{
    const auto fn = ResolveNtUserGetWindowPlacement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, windowPlacement);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowProcessHandle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1499, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowProcessHandle` (0x2ADA00), ordinal 1129, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowProcessHandle = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtUserGetWindowProcessHandle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowProcessHandle, NativeError> ResolveNtUserGetWindowProcessHandle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowProcessHandle>(s_cache, ModuleNames::Win32u, "NtUserGetWindowProcessHandle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowProcessHandle(HWND windowHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserGetWindowProcessHandle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowRgnEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x149A, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param regionHandle [in,optional] Source type `HRGN`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowRgnEx` (0x2ADA80), ordinal 1130, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowRgnEx = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, HRGN regionHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserGetWindowRgnEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowRgnEx, NativeError> ResolveNtUserGetWindowRgnEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowRgnEx>(s_cache, ModuleNames::Win32u, "NtUserGetWindowRgnEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowRgnEx(HWND windowHandle, HRGN regionHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserGetWindowRgnEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, regionHandle, flags);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowThreadProcessId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x149B, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param processId [out,optional] Source type `LPDWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserGetWindowThreadProcessId` (0x1D8740), ordinal 1131, source `sdk_header:WinUser.h(GetWindowThreadProcessId)`.
using TFnNtUserGetWindowThreadProcessId = std::uint32_t(CBNT_NTAPI*)(HWND wnd, std::uint32_t* processId);
/// @brief Dynamically resolves `NtUserGetWindowThreadProcessId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowThreadProcessId, NativeError> ResolveNtUserGetWindowThreadProcessId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowThreadProcessId>(s_cache, ModuleNames::Win32u, "NtUserGetWindowThreadProcessId");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserGetWindowThreadProcessId(HWND wnd, std::uint32_t* processId) noexcept
{
    const auto fn = ResolveNtUserGetWindowThreadProcessId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, processId);
}

/// @brief Win32k/DXGK system call `NtUserGetWindowTrackInfoAsync` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x149C, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGetWindowTrackInfoAsync` (0x2ADCB0), ordinal 1132, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGetWindowTrackInfoAsync = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGetWindowTrackInfoAsync` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetWindowTrackInfoAsync, NativeError> ResolveNtUserGetWindowTrackInfoAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetWindowTrackInfoAsync>(s_cache, ModuleNames::Win32u, "NtUserGetWindowTrackInfoAsync");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGetWindowTrackInfoAsync(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGetWindowTrackInfoAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserGhostWindowFromHungWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x149D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserGhostWindowFromHungWindow` (0x1BCD50), ordinal 1133, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserGhostWindowFromHungWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserGhostWindowFromHungWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGhostWindowFromHungWindow, NativeError> ResolveNtUserGhostWindowFromHungWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGhostWindowFromHungWindow>(s_cache, ModuleNames::Win32u, "NtUserGhostWindowFromHungWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserGhostWindowFromHungWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserGhostWindowFromHungWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserHandleDelegatedInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x149E, `sa=0`).
/// @param handleDelegatedInputData [in] Source type `ULONG_PTR`.
/// @param hdioption [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHandleDelegatedInput` (0x1A9BE0), ordinal 1135, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHandleDelegatedInput = ULongPtr(CBNT_NTAPI*)(ULongPtr handleDelegatedInputData, std::uint32_t hdioption);
/// @brief Dynamically resolves `NtUserHandleDelegatedInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHandleDelegatedInput, NativeError> ResolveNtUserHandleDelegatedInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHandleDelegatedInput>(s_cache, ModuleNames::Win32u, "NtUserHandleDelegatedInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHandleDelegatedInput(ULongPtr handleDelegatedInputData, std::uint32_t hdioption) noexcept
{
    const auto fn = ResolveNtUserHandleDelegatedInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(handleDelegatedInputData, hdioption);
}

/// @brief Win32k/DXGK system call `NtUserHandleSystemThreadCreationFailure` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x149F, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHandleSystemThreadCreationFailure` (0x2ADDD0), ordinal 1136, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHandleSystemThreadCreationFailure = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserHandleSystemThreadCreationFailure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHandleSystemThreadCreationFailure, NativeError> ResolveNtUserHandleSystemThreadCreationFailure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHandleSystemThreadCreationFailure>(s_cache, ModuleNames::Win32u, "NtUserHandleSystemThreadCreationFailure");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHandleSystemThreadCreationFailure() noexcept
{
    const auto fn = ResolveNtUserHandleSystemThreadCreationFailure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserHardErrorControl` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A0, `sa=0`).
/// @param operationClass [in] Source type `ULONG`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param outputPointer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHardErrorControl` (0x22D5B0), ordinal 1137, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHardErrorControl = ULongPtr(CBNT_NTAPI*)(std::uint32_t operationClass, ULongPtr unusedArg2, void* outputPointer);
/// @brief Dynamically resolves `NtUserHardErrorControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHardErrorControl, NativeError> ResolveNtUserHardErrorControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHardErrorControl>(s_cache, ModuleNames::Win32u, "NtUserHardErrorControl");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHardErrorControl(std::uint32_t operationClass, ULongPtr unusedArg2, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserHardErrorControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(operationClass, unusedArg2, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserHideCaret` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x101D, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserHideCaret` (0x62560), ordinal 1138, source `sdk_header:WinUser.h(HideCaret)`.
using TFnNtUserHideCaret = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserHideCaret` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHideCaret, NativeError> ResolveNtUserHideCaret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHideCaret>(s_cache, ModuleNames::Win32u, "NtUserHideCaret");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserHideCaret(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserHideCaret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserHideCursorNoCapture` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A1, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHideCursorNoCapture` (0x2ADE20), ordinal 1139, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHideCursorNoCapture = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserHideCursorNoCapture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHideCursorNoCapture, NativeError> ResolveNtUserHideCursorNoCapture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHideCursorNoCapture>(s_cache, ModuleNames::Win32u, "NtUserHideCursorNoCapture");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHideCursorNoCapture() noexcept
{
    const auto fn = ResolveNtUserHideCursorNoCapture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserHidePointerContactVisualization` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A2, `sa=0`).
/// @param wordValue [in] Source type `USHORT`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHidePointerContactVisualization` (0x201C60), ordinal 1140, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHidePointerContactVisualization = ULongPtr(CBNT_NTAPI*)(std::uint16_t wordValue);
/// @brief Dynamically resolves `NtUserHidePointerContactVisualization` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHidePointerContactVisualization, NativeError> ResolveNtUserHidePointerContactVisualization() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHidePointerContactVisualization>(s_cache, ModuleNames::Win32u, "NtUserHidePointerContactVisualization");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHidePointerContactVisualization(std::uint16_t wordValue) noexcept
{
    const auto fn = ResolveNtUserHidePointerContactVisualization();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wordValue);
}

/// @brief Win32k/DXGK system call `NtUserHiliteMenuItem` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14A3, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param menu [in] Source type `HMENU`.
/// @param idHiliteItem [in] Source type `UINT`.
/// @param hilite [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserHiliteMenuItem` (0x2ADEA0), ordinal 1141, source `sdk_header:WinUser.h(HiliteMenuItem)`.
using TFnNtUserHiliteMenuItem = WinBool(CBNT_NTAPI*)(HWND wnd, HMENU menu, std::uint32_t idHiliteItem, std::uint32_t hilite);
/// @brief Dynamically resolves `NtUserHiliteMenuItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHiliteMenuItem, NativeError> ResolveNtUserHiliteMenuItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHiliteMenuItem>(s_cache, ModuleNames::Win32u, "NtUserHiliteMenuItem");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserHiliteMenuItem(HWND wnd, HMENU menu, std::uint32_t idHiliteItem, std::uint32_t hilite) noexcept
{
    const auto fn = ResolveNtUserHiliteMenuItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, menu, idHiliteItem, hilite);
}

/// @brief Win32k/DXGK system call `NtUserHungWindowFromGhostWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A4, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHungWindowFromGhostWindow` (0xCEE50), ordinal 1142, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHungWindowFromGhostWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserHungWindowFromGhostWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHungWindowFromGhostWindow, NativeError> ResolveNtUserHungWindowFromGhostWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHungWindowFromGhostWindow>(s_cache, ModuleNames::Win32u, "NtUserHungWindowFromGhostWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHungWindowFromGhostWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserHungWindowFromGhostWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserHwndQueryRedirectionInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A5, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHwndQueryRedirectionInfo` (0x11420), ordinal 1143, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHwndQueryRedirectionInfo = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    void* outputBuffer,
    const void* inputBuffer,
    ULongPtr length);
/// @brief Dynamically resolves `NtUserHwndQueryRedirectionInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHwndQueryRedirectionInfo, NativeError> ResolveNtUserHwndQueryRedirectionInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHwndQueryRedirectionInfo>(s_cache, ModuleNames::Win32u, "NtUserHwndQueryRedirectionInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHwndQueryRedirectionInfo(
    HWND windowHandle,
    void* outputBuffer,
    const void* inputBuffer,
    ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserHwndQueryRedirectionInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer, inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserHwndSetRedirectionInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A6, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param informationClass [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserHwndSetRedirectionInfo` (0x2AE000), ordinal 1144, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserHwndSetRedirectionInfo = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr parameter,
    const void* inputBuffer,
    ULongPtr informationClass);
/// @brief Dynamically resolves `NtUserHwndSetRedirectionInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserHwndSetRedirectionInfo, NativeError> ResolveNtUserHwndSetRedirectionInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserHwndSetRedirectionInfo>(s_cache, ModuleNames::Win32u, "NtUserHwndSetRedirectionInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserHwndSetRedirectionInfo(
    HWND windowHandle,
    ULongPtr parameter,
    const void* inputBuffer,
    ULongPtr informationClass) noexcept
{
    const auto fn = ResolveNtUserHwndSetRedirectionInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter, inputBuffer, informationClass);
}

/// @brief Win32k/DXGK system call `NtUserImpersonateDdeClientWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14A7, `sa=0`).
/// @param wndClient [in] Source type `HWND`.
/// @param wndServer [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserImpersonateDdeClientWindow` (0x2AE150), ordinal 1145, source `sdk_header:WinUser.h(ImpersonateDdeClientWindow)`.
using TFnNtUserImpersonateDdeClientWindow = WinBool(CBNT_NTAPI*)(HWND wndClient, HWND wndServer);
/// @brief Dynamically resolves `NtUserImpersonateDdeClientWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserImpersonateDdeClientWindow, NativeError> ResolveNtUserImpersonateDdeClientWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserImpersonateDdeClientWindow>(s_cache, ModuleNames::Win32u, "NtUserImpersonateDdeClientWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserImpersonateDdeClientWindow(HWND wndClient, HWND wndServer) noexcept
{
    const auto fn = ResolveNtUserImpersonateDdeClientWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndClient, wndServer);
}

/// @brief Win32k/DXGK system call `NtUserInheritWindowMonitor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14A8, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param hwndInherit [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInheritWindowMonitor` (0x1F4F00), ordinal 1146, source `sdk_header:WinUser.h(InheritWindowMonitor)`.
using TFnNtUserInheritWindowMonitor = WinBool(CBNT_NTAPI*)(HWND hwnd, HWND hwndInherit);
/// @brief Dynamically resolves `NtUserInheritWindowMonitor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInheritWindowMonitor, NativeError> ResolveNtUserInheritWindowMonitor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInheritWindowMonitor>(s_cache, ModuleNames::Win32u, "NtUserInheritWindowMonitor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInheritWindowMonitor(HWND hwnd, HWND hwndInherit) noexcept
{
    const auto fn = ResolveNtUserInheritWindowMonitor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, hwndInherit);
}

/// @brief Win32k/DXGK system call `NtUserInitAnsiOem` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14A9, `sa=0`).
/// @param inputBlock16 [in] Source type `const void*`.
/// @param inputBlock162 [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInitAnsiOem` (0x2AE270), ordinal 1147, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInitAnsiOem = ULongPtr(CBNT_NTAPI*)(const void* inputBlock16, const void* inputBlock162);
/// @brief Dynamically resolves `NtUserInitAnsiOem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitAnsiOem, NativeError> ResolveNtUserInitAnsiOem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitAnsiOem>(s_cache, ModuleNames::Win32u, "NtUserInitAnsiOem");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitAnsiOem(const void* inputBlock16, const void* inputBlock162) noexcept
{
    const auto fn = ResolveNtUserInitAnsiOem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBlock16, inputBlock162);
}

/// @brief Win32k/DXGK system call `NtUserInitThreadCoreMessagingIocp` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AA, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInitThreadCoreMessagingIocp` (0x2AE2C0), ordinal 1149, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInitThreadCoreMessagingIocp = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserInitThreadCoreMessagingIocp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitThreadCoreMessagingIocp, NativeError> ResolveNtUserInitThreadCoreMessagingIocp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitThreadCoreMessagingIocp>(s_cache, ModuleNames::Win32u, "NtUserInitThreadCoreMessagingIocp");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitThreadCoreMessagingIocp(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserInitThreadCoreMessagingIocp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserInitThreadCoreMessagingIocp2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInitThreadCoreMessagingIocp2` (0x1D2290), ordinal 1150, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInitThreadCoreMessagingIocp2 = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserInitThreadCoreMessagingIocp2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitThreadCoreMessagingIocp2, NativeError> ResolveNtUserInitThreadCoreMessagingIocp2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitThreadCoreMessagingIocp2>(s_cache, ModuleNames::Win32u, "NtUserInitThreadCoreMessagingIocp2");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitThreadCoreMessagingIocp2(HWND windowHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserInitThreadCoreMessagingIocp2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserInitialize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AC, `sa=0`).
/// @param initializeContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserInitialize` (0x14860), ordinal 1151, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserInitialize = ULongPtr(CBNT_NTAPI*)(ULongPtr initializeContext, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitialize, NativeError> ResolveNtUserInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitialize>(s_cache, ModuleNames::Win32u, "NtUserInitialize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitialize(ULongPtr initializeContext, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(initializeContext, parameter);
}

/// @brief Win32k/DXGK system call `NtUserInitializeClientPfnArrays` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AD, `sa=0`).
/// @param inputBuffer [in] Source type `PVOID`.
/// @param inputBuffer2 [in] Source type `PVOID`.
/// @param inputBuffer3 [in] Source type `PVOID`.
/// @param inputBuffer3Length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInitializeClientPfnArrays` (0x2AE380), ordinal 1152, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInitializeClientPfnArrays = ULongPtr(CBNT_NTAPI*)(
    void* inputBuffer,
    void* inputBuffer2,
    void* inputBuffer3,
    ULongPtr inputBuffer3Length);
/// @brief Dynamically resolves `NtUserInitializeClientPfnArrays` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializeClientPfnArrays, NativeError> ResolveNtUserInitializeClientPfnArrays() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializeClientPfnArrays>(s_cache, ModuleNames::Win32u, "NtUserInitializeClientPfnArrays");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitializeClientPfnArrays(
    void* inputBuffer,
    void* inputBuffer2,
    void* inputBuffer3,
    ULongPtr inputBuffer3Length) noexcept
{
    const auto fn = ResolveNtUserInitializeClientPfnArrays();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, inputBuffer3, inputBuffer3Length);
}

/// @brief Win32k/DXGK system call `NtUserInitializeGenericHidInjection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AE, `sa=0`).
/// @param genericHidInjectionContext [in] Source type `ULONG_PTR`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInitializeGenericHidInjection` (0x1D87B0), ordinal 1153, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInitializeGenericHidInjection = ULongPtr(CBNT_NTAPI*)(ULongPtr genericHidInjectionContext, void* outputPointer);
/// @brief Dynamically resolves `NtUserInitializeGenericHidInjection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializeGenericHidInjection, NativeError> ResolveNtUserInitializeGenericHidInjection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializeGenericHidInjection>(s_cache, ModuleNames::Win32u, "NtUserInitializeGenericHidInjection");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitializeGenericHidInjection(ULongPtr genericHidInjectionContext, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserInitializeGenericHidInjection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(genericHidInjectionContext, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserInitializeInputDeviceInjection` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14AF, `sa=3`).
/// @param numberOfBytes [in] Source type `SIZE_T`.
/// @param numberOfBytes2 [in] Source type `SIZE_T`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param outputValue64 [out] Source type `PULONG64`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInitializeInputDeviceInjection` (0x1D8C40), ordinal 1154, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInitializeInputDeviceInjection = ULongPtr(CBNT_NTAPI*)(
    SizeT numberOfBytes,
    SizeT numberOfBytes2,
    const void* inputBuffer,
    std::uint32_t optionValue,
    ULongPtr enabled,
    ULongPtr parameter,
    std::uint64_t* outputValue64);
/// @brief Dynamically resolves `NtUserInitializeInputDeviceInjection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializeInputDeviceInjection, NativeError> ResolveNtUserInitializeInputDeviceInjection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializeInputDeviceInjection>(s_cache, ModuleNames::Win32u, "NtUserInitializeInputDeviceInjection");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitializeInputDeviceInjection(
    SizeT numberOfBytes,
    SizeT numberOfBytes2,
    const void* inputBuffer,
    std::uint32_t optionValue,
    ULongPtr enabled,
    ULongPtr parameter,
    std::uint64_t* outputValue64) noexcept
{
    const auto fn = ResolveNtUserInitializeInputDeviceInjection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numberOfBytes, numberOfBytes2, inputBuffer, optionValue, enabled, parameter, outputValue64);
}

/// @brief Win32k/DXGK system call `NtUserInitializeTouchInjection` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14B0, `sa=0`).
/// @param maxCount [in] Source type `UINT32`.
/// @param mode [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInitializeTouchInjection` (0x2AE480), ordinal 1157, source `sdk_header:WinUser.h(InitializeTouchInjection)`.
using TFnNtUserInitializeTouchInjection = WinBool(CBNT_NTAPI*)(std::uint32_t maxCount, std::uint32_t mode);
/// @brief Dynamically resolves `NtUserInitializeTouchInjection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializeTouchInjection, NativeError> ResolveNtUserInitializeTouchInjection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializeTouchInjection>(s_cache, ModuleNames::Win32u, "NtUserInitializeTouchInjection");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInitializeTouchInjection(std::uint32_t maxCount, std::uint32_t mode) noexcept
{
    const auto fn = ResolveNtUserInitializeTouchInjection();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxCount, mode);
}

/// @brief Win32k/DXGK system call `NtUserInitializeUserModeMenus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B1, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInitializeUserModeMenus` (0x2AE510), ordinal 1158, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInitializeUserModeMenus = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserInitializeUserModeMenus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializeUserModeMenus, NativeError> ResolveNtUserInitializeUserModeMenus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializeUserModeMenus>(s_cache, ModuleNames::Win32u, "NtUserInitializeUserModeMenus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInitializeUserModeMenus() noexcept
{
    const auto fn = ResolveNtUserInitializeUserModeMenus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserInjectDeviceInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B2, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param source [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInjectDeviceInput` (0x1D8F60), ordinal 1159, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInjectDeviceInput = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* source, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserInjectDeviceInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectDeviceInput, NativeError> ResolveNtUserInjectDeviceInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectDeviceInput>(s_cache, ModuleNames::Win32u, "NtUserInjectDeviceInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectDeviceInput(NtHandle objectHandle, const void* source, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserInjectDeviceInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, source, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserInjectGenericHidInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B3, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param source [in] Source type `const void*`.
/// @param length [in,optional] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInjectGenericHidInput` (0x190F00), ordinal 1160, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInjectGenericHidInput = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, const void* source, SizeT length);
/// @brief Dynamically resolves `NtUserInjectGenericHidInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectGenericHidInput, NativeError> ResolveNtUserInjectGenericHidInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectGenericHidInput>(s_cache, ModuleNames::Win32u, "NtUserInjectGenericHidInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectGenericHidInput(NtHandle objectHandle, const void* source, SizeT length) noexcept
{
    const auto fn = ResolveNtUserInjectGenericHidInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, source, length);
}

/// @brief Win32k/DXGK system call `NtUserInjectGesture` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B4, `sa=1`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @param enabled2 [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBuffer2 [in,optional] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInjectGesture` (0x2AE5A0), ordinal 1161, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInjectGesture = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    const void* inputBuffer,
    const void* inputBuffer2);
/// @brief Dynamically resolves `NtUserInjectGesture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectGesture, NativeError> ResolveNtUserInjectGesture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectGesture>(s_cache, ModuleNames::Win32u, "NtUserInjectGesture");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectGesture(
    HWND windowHandle,
    ULongPtr enabled,
    ULongPtr enabled2,
    const void* inputBuffer,
    const void* inputBuffer2) noexcept
{
    const auto fn = ResolveNtUserInjectGesture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled, enabled2, inputBuffer, inputBuffer2);
}

/// @brief Win32k/DXGK system call `NtUserInjectKeyboardInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B5, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInjectKeyboardInput` (0x17F620), ordinal 1162, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInjectKeyboardInput = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtUserInjectKeyboardInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectKeyboardInput, NativeError> ResolveNtUserInjectKeyboardInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectKeyboardInput>(s_cache, ModuleNames::Win32u, "NtUserInjectKeyboardInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectKeyboardInput(const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserInjectKeyboardInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserInjectMouseInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B6, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInjectMouseInput` (0x1D9890), ordinal 1163, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInjectMouseInput = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, ULongPtr length);
/// @brief Dynamically resolves `NtUserInjectMouseInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectMouseInput, NativeError> ResolveNtUserInjectMouseInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectMouseInput>(s_cache, ModuleNames::Win32u, "NtUserInjectMouseInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectMouseInput(const void* inputBuffer, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserInjectMouseInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserInjectPointerInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14B7, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param pointerInputData [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserInjectPointerInput` (0x1DA1A0), ordinal 1164, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserInjectPointerInput = ULongPtr(CBNT_NTAPI*)(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr pointerInputData);
/// @brief Dynamically resolves `NtUserInjectPointerInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectPointerInput, NativeError> ResolveNtUserInjectPointerInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectPointerInput>(s_cache, ModuleNames::Win32u, "NtUserInjectPointerInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInjectPointerInput(
    NtHandle objectHandle,
    const void* inputBuffer,
    ULongPtr pointerInputData) noexcept
{
    const auto fn = ResolveNtUserInjectPointerInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBuffer, pointerInputData);
}

/// @brief Win32k/DXGK system call `NtUserInjectTouchInput` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14B8, `sa=0`).
/// @param count [in] Source type `UINT32`.
/// @param contacts [in] Source type `const POINTER_TOUCH_INFO*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInjectTouchInput` (0x2AE870), ordinal 1165, source `sdk_header:WinUser.h(InjectTouchInput)`.
using TFnNtUserInjectTouchInput = WinBool(CBNT_NTAPI*)(std::uint32_t count, const void* contacts);
/// @brief Dynamically resolves `NtUserInjectTouchInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectTouchInput, NativeError> ResolveNtUserInjectTouchInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectTouchInput>(s_cache, ModuleNames::Win32u, "NtUserInjectTouchInput");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInjectTouchInput(std::uint32_t count, const void* contacts) noexcept
{
    const auto fn = ResolveNtUserInjectTouchInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, contacts);
}

/// @brief Win32k/DXGK system call `NtUserInjectTouchpadAction` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14B9, `sa=0`).
/// @param device [in] Source type `HSYNTHETICPOINTERDEVICE`.
/// @param action [in] Source type `TOUCHPAD_ACTION`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInjectTouchpadAction` (0x2AED00), ordinal 1166, source `sdk_header:WinUser.h(InjectTouchpadAction)`.
using TFnNtUserInjectTouchpadAction = WinBool(CBNT_NTAPI*)(NtHandle device, std::uint32_t action);
/// @brief Dynamically resolves `NtUserInjectTouchpadAction` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInjectTouchpadAction, NativeError> ResolveNtUserInjectTouchpadAction() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInjectTouchpadAction>(s_cache, ModuleNames::Win32u, "NtUserInjectTouchpadAction");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInjectTouchpadAction(NtHandle device, std::uint32_t action) noexcept
{
    const auto fn = ResolveNtUserInjectTouchpadAction();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(device, action);
}

/// @brief Win32k/DXGK system call `NtUserInteractiveControlQueryUsage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14BA, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param wordValue [in] Source type `USHORT`.
/// @param wordValue2 [in] Source type `USHORT`.
/// @param wordValue3 [in] Source type `USHORT`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInteractiveControlQueryUsage` (0x2AF190), ordinal 1167, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInteractiveControlQueryUsage = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint16_t wordValue,
    std::uint16_t wordValue2,
    std::uint16_t wordValue3,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserInteractiveControlQueryUsage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInteractiveControlQueryUsage, NativeError> ResolveNtUserInteractiveControlQueryUsage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInteractiveControlQueryUsage>(s_cache, ModuleNames::Win32u, "NtUserInteractiveControlQueryUsage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInteractiveControlQueryUsage(
    std::uint32_t value,
    std::uint16_t wordValue,
    std::uint16_t wordValue2,
    std::uint16_t wordValue3,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserInteractiveControlQueryUsage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, wordValue, wordValue2, wordValue3, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserInternalGetWindowIcon` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14BB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param index [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserInternalGetWindowIcon` (0x12F3D0), ordinal 1168, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserInternalGetWindowIcon = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr index);
/// @brief Dynamically resolves `NtUserInternalGetWindowIcon` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInternalGetWindowIcon, NativeError> ResolveNtUserInternalGetWindowIcon() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInternalGetWindowIcon>(s_cache, ModuleNames::Win32u, "NtUserInternalGetWindowIcon");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInternalGetWindowIcon(HWND windowHandle, ULongPtr index) noexcept
{
    const auto fn = ResolveNtUserInternalGetWindowIcon();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, index);
}

/// @brief Win32k/DXGK system call `NtUserInternalGetWindowText` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x105D, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param string [out] Source type `LPWSTR`.
/// @param maxCount [in] Source type `int`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserInternalGetWindowText` (0x18B820), ordinal 1169, source `sdk_header:WinUser.h(InternalGetWindowText)`.
using TFnNtUserInternalGetWindowText = std::int32_t(CBNT_NTAPI*)(HWND wnd, wchar_t* string, std::int32_t maxCount);
/// @brief Dynamically resolves `NtUserInternalGetWindowText` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInternalGetWindowText, NativeError> ResolveNtUserInternalGetWindowText() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInternalGetWindowText>(s_cache, ModuleNames::Win32u, "NtUserInternalGetWindowText");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserInternalGetWindowText(HWND wnd, wchar_t* string, std::int32_t maxCount) noexcept
{
    const auto fn = ResolveNtUserInternalGetWindowText();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, string, maxCount);
}

/// @brief Win32k/DXGK system call `NtUserInternalToUnicode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14BC, `sa=2`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param unusedArg4 [in] Source type `ULONG_PTR`.
/// @param unusedArg5 [in] Source type `ULONG_PTR`.
/// @param unusedArg6 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserInternalToUnicode` (0x245D0), ordinal 1171, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserInternalToUnicode = ULongPtr(CBNT_NTAPI*)(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr unusedArg5,
    ULongPtr unusedArg6);
/// @brief Dynamically resolves `NtUserInternalToUnicode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInternalToUnicode, NativeError> ResolveNtUserInternalToUnicode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInternalToUnicode>(s_cache, ModuleNames::Win32u, "NtUserInternalToUnicode");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserInternalToUnicode(
    ULongPtr unusedParam1,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    ULongPtr unusedArg4,
    ULongPtr unusedArg5,
    ULongPtr unusedArg6) noexcept
{
    const auto fn = ResolveNtUserInternalToUnicode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2, unusedArg3, unusedArg4, unusedArg5, unusedArg6);
}

/// @brief Win32k/DXGK system call `NtUserInvalidateRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1003, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param rect [in,optional] Source type `const RECT*`.
/// @param erase [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInvalidateRect` (0x1F5580), ordinal 1172, source `sdk_header:WinUser.h(InvalidateRect)`.
using TFnNtUserInvalidateRect = WinBool(CBNT_NTAPI*)(HWND wnd, const RECT* rect, WinBool erase);
/// @brief Dynamically resolves `NtUserInvalidateRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInvalidateRect, NativeError> ResolveNtUserInvalidateRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInvalidateRect>(s_cache, ModuleNames::Win32u, "NtUserInvalidateRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInvalidateRect(HWND wnd, const RECT* rect, WinBool erase) noexcept
{
    const auto fn = ResolveNtUserInvalidateRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rect, erase);
}

/// @brief Win32k/DXGK system call `NtUserInvalidateRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B6, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param rgn [in] Source type `HRGN`.
/// @param erase [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserInvalidateRgn` (0x1D4F30), ordinal 1173, source `sdk_header:WinUser.h(InvalidateRgn)`.
using TFnNtUserInvalidateRgn = WinBool(CBNT_NTAPI*)(HWND wnd, HRGN rgn, WinBool erase);
/// @brief Dynamically resolves `NtUserInvalidateRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInvalidateRgn, NativeError> ResolveNtUserInvalidateRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInvalidateRgn>(s_cache, ModuleNames::Win32u, "NtUserInvalidateRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserInvalidateRgn(HWND wnd, HRGN rgn, WinBool erase) noexcept
{
    const auto fn = ResolveNtUserInvalidateRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rgn, erase);
}

/// @brief Win32k/DXGK system call `NtUserIsChildWindowDpiMessageEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14BD, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsChildWindowDpiMessageEnabled` (0x13190), ordinal 1174, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsChildWindowDpiMessageEnabled = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsChildWindowDpiMessageEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsChildWindowDpiMessageEnabled, NativeError> ResolveNtUserIsChildWindowDpiMessageEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsChildWindowDpiMessageEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsChildWindowDpiMessageEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsChildWindowDpiMessageEnabled(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsChildWindowDpiMessageEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsClipboardFormatAvailable` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x102A, `sa=0`).
/// @param format [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsClipboardFormatAvailable` (0x38120), ordinal 1175, source `sdk_header:WinUser.h(IsClipboardFormatAvailable)`.
using TFnNtUserIsClipboardFormatAvailable = WinBool(CBNT_NTAPI*)(std::uint32_t format);
/// @brief Dynamically resolves `NtUserIsClipboardFormatAvailable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsClipboardFormatAvailable, NativeError> ResolveNtUserIsClipboardFormatAvailable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsClipboardFormatAvailable>(s_cache, ModuleNames::Win32u, "NtUserIsClipboardFormatAvailable");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsClipboardFormatAvailable(std::uint32_t format) noexcept
{
    const auto fn = ResolveNtUserIsClipboardFormatAvailable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format);
}

/// @brief Win32k/DXGK system call `NtUserIsInterceptWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14BE, `sa=0`).
/// @param topLevelWindow [in] Source type `HWND`.
/// @param isIntercept [out] Source type `BOOL*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsInterceptWindow` (0x2AF270), ordinal 1176, source `sdk_header:WinUser.h(IsInterceptWindow)`.
using TFnNtUserIsInterceptWindow = WinBool(CBNT_NTAPI*)(HWND topLevelWindow, WinBool* isIntercept);
/// @brief Dynamically resolves `NtUserIsInterceptWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsInterceptWindow, NativeError> ResolveNtUserIsInterceptWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsInterceptWindow>(s_cache, ModuleNames::Win32u, "NtUserIsInterceptWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsInterceptWindow(HWND topLevelWindow, WinBool* isIntercept) noexcept
{
    const auto fn = ResolveNtUserIsInterceptWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(topLevelWindow, isIntercept);
}

/// @brief Win32k/DXGK system call `NtUserIsMouseInPointerEnabled` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14BF, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserIsMouseInPointerEnabled` (0x179400), ordinal 1177, source `sdk_header:WinUser.h(IsMouseInPointerEnabled)`.
using TFnNtUserIsMouseInPointerEnabled = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserIsMouseInPointerEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsMouseInPointerEnabled, NativeError> ResolveNtUserIsMouseInPointerEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsMouseInPointerEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsMouseInPointerEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsMouseInPointerEnabled() noexcept
{
    const auto fn = ResolveNtUserIsMouseInPointerEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserIsMouseInputEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C0, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsMouseInputEnabled` (0x2AF330), ordinal 1178, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsMouseInputEnabled = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserIsMouseInputEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsMouseInputEnabled, NativeError> ResolveNtUserIsMouseInputEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsMouseInputEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsMouseInputEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsMouseInputEnabled() noexcept
{
    const auto fn = ResolveNtUserIsMouseInputEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserIsNonClientDpiScalingEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C1, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsNonClientDpiScalingEnabled` (0x13230), ordinal 1179, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsNonClientDpiScalingEnabled = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsNonClientDpiScalingEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsNonClientDpiScalingEnabled, NativeError> ResolveNtUserIsNonClientDpiScalingEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsNonClientDpiScalingEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsNonClientDpiScalingEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsNonClientDpiScalingEnabled(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsNonClientDpiScalingEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsResizeLayoutSynchronizationEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsResizeLayoutSynchronizationEnabled` (0x2AF3A0), ordinal 1181, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsResizeLayoutSynchronizationEnabled = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsResizeLayoutSynchronizationEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsResizeLayoutSynchronizationEnabled, NativeError> ResolveNtUserIsResizeLayoutSynchronizationEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsResizeLayoutSynchronizationEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsResizeLayoutSynchronizationEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsResizeLayoutSynchronizationEnabled(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsResizeLayoutSynchronizationEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsTopLevelWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsTopLevelWindow` (0x27910), ordinal 1182, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsTopLevelWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsTopLevelWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsTopLevelWindow, NativeError> ResolveNtUserIsTopLevelWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsTopLevelWindow>(s_cache, ModuleNames::Win32u, "NtUserIsTopLevelWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsTopLevelWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsTopLevelWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsTouchWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14C4, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param flags [out,optional] Source type `PULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsTouchWindow` (0x231F10), ordinal 1183, source `sdk_header:WinUser.h(IsTouchWindow)`.
using TFnNtUserIsTouchWindow = WinBool(CBNT_NTAPI*)(HWND hwnd, std::uint32_t* flags);
/// @brief Dynamically resolves `NtUserIsTouchWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsTouchWindow, NativeError> ResolveNtUserIsTouchWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsTouchWindow>(s_cache, ModuleNames::Win32u, "NtUserIsTouchWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsTouchWindow(HWND hwnd, std::uint32_t* flags) noexcept
{
    const auto fn = ResolveNtUserIsTouchWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, flags);
}

/// @brief Win32k/DXGK system call `NtUserIsUtilitySession` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C5, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsUtilitySession` (0x2AF450), ordinal 1184, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsUtilitySession = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserIsUtilitySession` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsUtilitySession, NativeError> ResolveNtUserIsUtilitySession() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsUtilitySession>(s_cache, ModuleNames::Win32u, "NtUserIsUtilitySession");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsUtilitySession() noexcept
{
    const auto fn = ResolveNtUserIsUtilitySession();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserIsWindowBroadcastingDpiToChildren` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C6, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsWindowBroadcastingDpiToChildren` (0x10D1E0), ordinal 1185, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsWindowBroadcastingDpiToChildren = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsWindowBroadcastingDpiToChildren` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsWindowBroadcastingDpiToChildren, NativeError> ResolveNtUserIsWindowBroadcastingDpiToChildren() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsWindowBroadcastingDpiToChildren>(s_cache, ModuleNames::Win32u, "NtUserIsWindowBroadcastingDpiToChildren");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsWindowBroadcastingDpiToChildren(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsWindowBroadcastingDpiToChildren();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsWindowDisplayChangeSuppressed` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C7, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsWindowDisplayChangeSuppressed` (0x2AF4E0), ordinal 1186, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsWindowDisplayChangeSuppressed = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsWindowDisplayChangeSuppressed` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsWindowDisplayChangeSuppressed, NativeError> ResolveNtUserIsWindowDisplayChangeSuppressed() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsWindowDisplayChangeSuppressed>(s_cache, ModuleNames::Win32u, "NtUserIsWindowDisplayChangeSuppressed");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsWindowDisplayChangeSuppressed(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsWindowDisplayChangeSuppressed();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserIsWindowGDIScaledDpiMessageEnabled` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C8, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserIsWindowGDIScaledDpiMessageEnabled` (0x2AF570), ordinal 1187, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserIsWindowGDIScaledDpiMessageEnabled = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserIsWindowGDIScaledDpiMessageEnabled` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsWindowGDIScaledDpiMessageEnabled, NativeError> ResolveNtUserIsWindowGDIScaledDpiMessageEnabled() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsWindowGDIScaledDpiMessageEnabled>(s_cache, ModuleNames::Win32u, "NtUserIsWindowGDIScaledDpiMessageEnabled");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserIsWindowGDIScaledDpiMessageEnabled(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserIsWindowGDIScaledDpiMessageEnabled();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserKillSystemTimer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14C9, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserKillSystemTimer` (0x2AF650), ordinal 1188, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserKillSystemTimer = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserKillSystemTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserKillSystemTimer, NativeError> ResolveNtUserKillSystemTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserKillSystemTimer>(s_cache, ModuleNames::Win32u, "NtUserKillSystemTimer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserKillSystemTimer(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserKillSystemTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserKillTimer` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1019, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param idEvent [in] Source type `UINT_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserKillTimer` (0xD2F80), ordinal 1189, source `sdk_header:WinUser.h(KillTimer)`.
using TFnNtUserKillTimer = WinBool(CBNT_NTAPI*)(HWND wnd, ULongPtr idEvent);
/// @brief Dynamically resolves `NtUserKillTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserKillTimer, NativeError> ResolveNtUserKillTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserKillTimer>(s_cache, ModuleNames::Win32u, "NtUserKillTimer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserKillTimer(HWND wnd, ULongPtr idEvent) noexcept
{
    const auto fn = ResolveNtUserKillTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, idEvent);
}

/// @brief Win32k/DXGK system call `NtUserLW_LoadFonts` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CA, `sa=0`).
/// @param interval [in] Source type `PLARGE_INTEGER`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLW_LoadFonts` (0x15E3D0), ordinal 1190, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLW_LoadFonts = ULongPtr(CBNT_NTAPI*)(LARGE_INTEGER* interval);
/// @brief Dynamically resolves `NtUserLW_LoadFonts` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLW_LoadFonts, NativeError> ResolveNtUserLW_LoadFonts() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLW_LoadFonts>(s_cache, ModuleNames::Win32u, "NtUserLW_LoadFonts");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLW_LoadFonts(LARGE_INTEGER* interval) noexcept
{
    const auto fn = ResolveNtUserLW_LoadFonts();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(interval);
}

/// @brief Win32k/DXGK system call `NtUserLayoutCompleted` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLayoutCompleted` (0x2AF700), ordinal 1191, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLayoutCompleted = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserLayoutCompleted` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLayoutCompleted, NativeError> ResolveNtUserLayoutCompleted() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLayoutCompleted>(s_cache, ModuleNames::Win32u, "NtUserLayoutCompleted");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLayoutCompleted(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserLayoutCompleted();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserLinkDpiCursor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CC, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLinkDpiCursor` (0x1D5A40), ordinal 1192, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLinkDpiCursor = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle objectHandle2, std::uint32_t enabled);
/// @brief Dynamically resolves `NtUserLinkDpiCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLinkDpiCursor, NativeError> ResolveNtUserLinkDpiCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLinkDpiCursor>(s_cache, ModuleNames::Win32u, "NtUserLinkDpiCursor");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLinkDpiCursor(NtHandle objectHandle, NtHandle objectHandle2, std::uint32_t enabled) noexcept
{
    const auto fn = ResolveNtUserLinkDpiCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, objectHandle2, enabled);
}

/// @brief Win32k/DXGK system call `NtUserLoadCursorsAndIcons` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CD, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLoadCursorsAndIcons` (0x233EA0), ordinal 1193, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLoadCursorsAndIcons = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserLoadCursorsAndIcons` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLoadCursorsAndIcons, NativeError> ResolveNtUserLoadCursorsAndIcons() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLoadCursorsAndIcons>(s_cache, ModuleNames::Win32u, "NtUserLoadCursorsAndIcons");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLoadCursorsAndIcons() noexcept
{
    const auto fn = ResolveNtUserLoadCursorsAndIcons();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserLoadKeyboardLayoutEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CE, `sa=4`).
/// @param callback [in] Source type `ULONG_PTR`.
/// @param callbackContext [in] Source type `ULONG`.
/// @param callbackContext2 [in] Source type `ULONG`.
/// @param kbdtableMultInternal [in,out,optional] Source type `PVOID`.
/// @param keyboardLayout [in] Source type `HKL`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserLoadKeyboardLayoutEx` (0x1DADE0), ordinal 1194, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserLoadKeyboardLayoutEx = ULongPtr(CBNT_NTAPI*)(
    ULongPtr callback,
    std::uint32_t callbackContext,
    std::uint32_t callbackContext2,
    void* kbdtableMultInternal,
    HKL keyboardLayout,
    const std::uint32_t* inputBuffer,
    std::uint32_t inputBufferLength,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserLoadKeyboardLayoutEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLoadKeyboardLayoutEx, NativeError> ResolveNtUserLoadKeyboardLayoutEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLoadKeyboardLayoutEx>(s_cache, ModuleNames::Win32u, "NtUserLoadKeyboardLayoutEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLoadKeyboardLayoutEx(
    ULongPtr callback,
    std::uint32_t callbackContext,
    std::uint32_t callbackContext2,
    void* kbdtableMultInternal,
    HKL keyboardLayout,
    const std::uint32_t* inputBuffer,
    std::uint32_t inputBufferLength,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserLoadKeyboardLayoutEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(callback, callbackContext, callbackContext2, kbdtableMultInternal, keyboardLayout, inputBuffer, inputBufferLength, flags);
}

/// @brief Win32k/DXGK system call `NtUserLoadUserApiHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14CF, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLoadUserApiHook` (0x1DC890), ordinal 1195, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLoadUserApiHook = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserLoadUserApiHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLoadUserApiHook, NativeError> ResolveNtUserLoadUserApiHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLoadUserApiHook>(s_cache, ModuleNames::Win32u, "NtUserLoadUserApiHook");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLoadUserApiHook() noexcept
{
    const auto fn = ResolveNtUserLoadUserApiHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserLockCursor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D0, `sa=0`).
/// @param cursor [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserLockCursor` (0x64110), ordinal 1196, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserLockCursor = WinBool(CBNT_NTAPI*)(ULongPtr cursor);
/// @brief Dynamically resolves `NtUserLockCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLockCursor, NativeError> ResolveNtUserLockCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLockCursor>(s_cache, ModuleNames::Win32u, "NtUserLockCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLockCursor(ULongPtr cursor) noexcept
{
    const auto fn = ResolveNtUserLockCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cursor);
}

/// @brief Win32k/DXGK system call `NtUserLockSetForegroundWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14D1, `sa=0`).
/// @param lockCode [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserLockSetForegroundWindow` (0x347E0), ordinal 1197, source `sdk_header:WinUser.h(LockSetForegroundWindow)`.
using TFnNtUserLockSetForegroundWindow = WinBool(CBNT_NTAPI*)(std::uint32_t lockCode);
/// @brief Dynamically resolves `NtUserLockSetForegroundWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLockSetForegroundWindow, NativeError> ResolveNtUserLockSetForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLockSetForegroundWindow>(s_cache, ModuleNames::Win32u, "NtUserLockSetForegroundWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLockSetForegroundWindow(std::uint32_t lockCode) noexcept
{
    const auto fn = ResolveNtUserLockSetForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lockCode);
}

/// @brief Win32k/DXGK system call `NtUserLockWindowStation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D2, `sa=0`).
/// @param windowStationHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserLockWindowStation` (0x2127E0), ordinal 1198, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLockWindowStation = WinBool(CBNT_NTAPI*)(NtHandle windowStationHandle);
/// @brief Dynamically resolves `NtUserLockWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLockWindowStation, NativeError> ResolveNtUserLockWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLockWindowStation>(s_cache, ModuleNames::Win32u, "NtUserLockWindowStation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLockWindowStation(NtHandle windowStationHandle) noexcept
{
    const auto fn = ResolveNtUserLockWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowStationHandle);
}

/// @brief Win32k/DXGK system call `NtUserLockWindowUpdate` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10F2, `sa=0`).
/// @param wndLock [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserLockWindowUpdate` (0x1CC410), ordinal 1199, source `sdk_header:WinUser.h(LockWindowUpdate)`.
using TFnNtUserLockWindowUpdate = WinBool(CBNT_NTAPI*)(HWND wndLock);
/// @brief Dynamically resolves `NtUserLockWindowUpdate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLockWindowUpdate, NativeError> ResolveNtUserLockWindowUpdate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLockWindowUpdate>(s_cache, ModuleNames::Win32u, "NtUserLockWindowUpdate");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLockWindowUpdate(HWND wndLock) noexcept
{
    const auto fn = ResolveNtUserLockWindowUpdate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndLock);
}

/// @brief Win32k/DXGK system call `NtUserLockWorkStation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14D3, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserLockWorkStation` (0x2AF820), ordinal 1200, source `sdk_header:WinUser.h(LockWorkStation)`.
using TFnNtUserLockWorkStation = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserLockWorkStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLockWorkStation, NativeError> ResolveNtUserLockWorkStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLockWorkStation>(s_cache, ModuleNames::Win32u, "NtUserLockWorkStation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLockWorkStation() noexcept
{
    const auto fn = ResolveNtUserLockWorkStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserLogicalToPerMonitorDPIPhysicalPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D4, `sa=0`).
/// @param windowHandle [in,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLogicalToPerMonitorDPIPhysicalPoint` (0x1C4440), ordinal 1201, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLogicalToPerMonitorDPIPhysicalPoint = ULongPtr(CBNT_NTAPI*)(void* windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserLogicalToPerMonitorDPIPhysicalPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLogicalToPerMonitorDPIPhysicalPoint, NativeError> ResolveNtUserLogicalToPerMonitorDPIPhysicalPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLogicalToPerMonitorDPIPhysicalPoint>(s_cache, ModuleNames::Win32u, "NtUserLogicalToPerMonitorDPIPhysicalPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLogicalToPerMonitorDPIPhysicalPoint(void* windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserLogicalToPerMonitorDPIPhysicalPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserLogicalToPhysicalDpiPointForWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D5, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserLogicalToPhysicalDpiPointForWindow` (0x1080A0), ordinal 1202, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserLogicalToPhysicalDpiPointForWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserLogicalToPhysicalDpiPointForWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLogicalToPhysicalDpiPointForWindow, NativeError> ResolveNtUserLogicalToPhysicalDpiPointForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLogicalToPhysicalDpiPointForWindow>(s_cache, ModuleNames::Win32u, "NtUserLogicalToPhysicalDpiPointForWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserLogicalToPhysicalDpiPointForWindow(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserLogicalToPhysicalDpiPointForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserLogicalToPhysicalPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14D6, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param point [out] Source type `LPPOINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserLogicalToPhysicalPoint` (0x1C47C0), ordinal 1203, source `sdk_header:WinUser.h(LogicalToPhysicalPoint)`.
using TFnNtUserLogicalToPhysicalPoint = WinBool(CBNT_NTAPI*)(HWND wnd, POINT* point);
/// @brief Dynamically resolves `NtUserLogicalToPhysicalPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserLogicalToPhysicalPoint, NativeError> ResolveNtUserLogicalToPhysicalPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserLogicalToPhysicalPoint>(s_cache, ModuleNames::Win32u, "NtUserLogicalToPhysicalPoint");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserLogicalToPhysicalPoint(HWND wnd, POINT* point) noexcept
{
    const auto fn = ResolveNtUserLogicalToPhysicalPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, point);
}

/// @brief Win32k/DXGK system call `NtUserMNDragLeave` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D7, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMNDragLeave` (0x2AF890), ordinal 1204, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMNDragLeave = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserMNDragLeave` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMNDragLeave, NativeError> ResolveNtUserMNDragLeave() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMNDragLeave>(s_cache, ModuleNames::Win32u, "NtUserMNDragLeave");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMNDragLeave() noexcept
{
    const auto fn = ResolveNtUserMNDragLeave();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserMNDragOver` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D8, `sa=0`).
/// @param point [in,out] Source type `PPOINT`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMNDragOver` (0x2AF8E0), ordinal 1205, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMNDragOver = ULongPtr(CBNT_NTAPI*)(POINT* point, void* outputBuffer);
/// @brief Dynamically resolves `NtUserMNDragOver` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMNDragOver, NativeError> ResolveNtUserMNDragOver() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMNDragOver>(s_cache, ModuleNames::Win32u, "NtUserMNDragOver");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMNDragOver(POINT* point, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserMNDragOver();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(point, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserMagControl` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14D9, `sa=0`).
/// @param magControlContext [in] Source type `ULONG_PTR`.
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMagControl` (0x1C79F0), ordinal 1206, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMagControl = ULongPtr(CBNT_NTAPI*)(ULongPtr magControlContext, HWND windowHandle);
/// @brief Dynamically resolves `NtUserMagControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMagControl, NativeError> ResolveNtUserMagControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMagControl>(s_cache, ModuleNames::Win32u, "NtUserMagControl");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMagControl(ULongPtr magControlContext, HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserMagControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(magControlContext, windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserMagGetContextInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14DA, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param operationClass [in,optional] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMagGetContextInformation` (0x257530), ordinal 1207, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMagGetContextInformation = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    void* outputPointer);
/// @brief Dynamically resolves `NtUserMagGetContextInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMagGetContextInformation, NativeError> ResolveNtUserMagGetContextInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMagGetContextInformation>(s_cache, ModuleNames::Win32u, "NtUserMagGetContextInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMagGetContextInformation(
    HWND windowHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserMagGetContextInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, operationClass, inputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserMagSetContextInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14DB, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param operationClass [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param informationClass [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMagSetContextInformation` (0x2AF9B0), ordinal 1208, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMagSetContextInformation = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    ULongPtr informationClass);
/// @brief Dynamically resolves `NtUserMagSetContextInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMagSetContextInformation, NativeError> ResolveNtUserMagSetContextInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMagSetContextInformation>(s_cache, ModuleNames::Win32u, "NtUserMagSetContextInformation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMagSetContextInformation(
    HWND windowHandle,
    std::uint32_t operationClass,
    const void* inputBuffer,
    ULongPtr informationClass) noexcept
{
    const auto fn = ResolveNtUserMagSetContextInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, operationClass, inputBuffer, informationClass);
}

/// @brief Win32k/DXGK system call `NtUserMapDesktopObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14DC, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMapDesktopObject` (0x90930), ordinal 1209, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMapDesktopObject = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserMapDesktopObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMapDesktopObject, NativeError> ResolveNtUserMapDesktopObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMapDesktopObject>(s_cache, ModuleNames::Win32u, "NtUserMapDesktopObject");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMapDesktopObject(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserMapDesktopObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserMapPointsByVisualIdentifier` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14DD, `sa=1`).
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param inputBuffer2 [in,optional] Source type `const void*`.
/// @param inputData [in] Source type `ULONG`.
/// @param inputBuffer3 [in] Source type `const void*`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserMapPointsByVisualIdentifier` (0x1DB120), ordinal 1210, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserMapPointsByVisualIdentifier = ULongPtr(CBNT_NTAPI*)(
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t inputData,
    const void* inputBuffer3,
    void* outputBuffer);
/// @brief Dynamically resolves `NtUserMapPointsByVisualIdentifier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMapPointsByVisualIdentifier, NativeError> ResolveNtUserMapPointsByVisualIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMapPointsByVisualIdentifier>(s_cache, ModuleNames::Win32u, "NtUserMapPointsByVisualIdentifier");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMapPointsByVisualIdentifier(
    const void* inputBuffer,
    const void* inputBuffer2,
    std::uint32_t inputData,
    const void* inputBuffer3,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserMapPointsByVisualIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2, inputData, inputBuffer3, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserMapVirtualKeyEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1055, `sa=0`).
/// @param code [in] Source type `ULONG`.
/// @param mapType [in] Source type `ULONG`.
/// @param dwhkl [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserMapVirtualKeyEx` (0xB7720), ordinal 1211, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserMapVirtualKeyEx = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t code,
    std::uint32_t mapType,
    NtHandle dwhkl,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserMapVirtualKeyEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMapVirtualKeyEx, NativeError> ResolveNtUserMapVirtualKeyEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMapVirtualKeyEx>(s_cache, ModuleNames::Win32u, "NtUserMapVirtualKeyEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMapVirtualKeyEx(
    std::uint32_t code,
    std::uint32_t mapType,
    NtHandle dwhkl,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserMapVirtualKeyEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(code, mapType, dwhkl, enabled);
}

/// @brief Win32k/DXGK system call `NtUserMarkWindowForRawMouse` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14DE, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserMarkWindowForRawMouse` (0x2464C), ordinal 1212, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserMarkWindowForRawMouse = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtUserMarkWindowForRawMouse` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMarkWindowForRawMouse, NativeError> ResolveNtUserMarkWindowForRawMouse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMarkWindowForRawMouse>(s_cache, ModuleNames::Win32u, "NtUserMarkWindowForRawMouse");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMarkWindowForRawMouse(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtUserMarkWindowForRawMouse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtUserMenuItemFromPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14DF, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param menu [in] Source type `HMENU`.
/// @param ptScreen [in] Source type `POINT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserMenuItemFromPoint` (0x257BA0), ordinal 1213, source `sdk_header:WinUser.h(MenuItemFromPoint)`.
using TFnNtUserMenuItemFromPoint = std::int32_t(CBNT_NTAPI*)(HWND wnd, HMENU menu, POINT ptScreen);
/// @brief Dynamically resolves `NtUserMenuItemFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMenuItemFromPoint, NativeError> ResolveNtUserMenuItemFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMenuItemFromPoint>(s_cache, ModuleNames::Win32u, "NtUserMenuItemFromPoint");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserMenuItemFromPoint(HWND wnd, HMENU menu, POINT ptScreen) noexcept
{
    const auto fn = ResolveNtUserMenuItemFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, menu, ptScreen);
}

/// @brief Win32k/DXGK system call `NtUserMessageBeep` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14E0, `sa=0`).
/// @param type [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserMessageBeep` (0x34DC0), ordinal 1214, source `sdk_header:WinUser.h(MessageBeep)`.
using TFnNtUserMessageBeep = WinBool(CBNT_NTAPI*)(std::uint32_t type);
/// @brief Dynamically resolves `NtUserMessageBeep` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMessageBeep, NativeError> ResolveNtUserMessageBeep() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMessageBeep>(s_cache, ModuleNames::Win32u, "NtUserMessageBeep");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserMessageBeep(std::uint32_t type) noexcept
{
    const auto fn = ResolveNtUserMessageBeep();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(type);
}

/// @brief Win32k/DXGK system call `NtUserMessageCall` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1005, `sa=3`).
/// @param windowHandle [in] Source type `HWND`.
/// @param msg [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @param fuFlags [in] Source type `ULONG`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @param msg2 [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMessageCall` (0x257D20), ordinal 1215, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMessageCall = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t msg,
    ULongPtr wParam,
    LongPtr lParam,
    std::uint32_t fuFlags,
    HWND windowHandle2,
    std::uint32_t msg2);
/// @brief Dynamically resolves `NtUserMessageCall` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMessageCall, NativeError> ResolveNtUserMessageCall() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMessageCall>(s_cache, ModuleNames::Win32u, "NtUserMessageCall");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMessageCall(
    HWND windowHandle,
    std::uint32_t msg,
    ULongPtr wParam,
    LongPtr lParam,
    std::uint32_t fuFlags,
    HWND windowHandle2,
    std::uint32_t msg2) noexcept
{
    const auto fn = ResolveNtUserMessageCall();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, msg, wParam, lParam, fuFlags, windowHandle2, msg2);
}

/// @brief Win32k/DXGK system call `NtUserMinInitialize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E1, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32k.sys!NtUserMinInitialize` (0x25E5C), ordinal 1216, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserMinInitialize = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtUserMinInitialize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMinInitialize, NativeError> ResolveNtUserMinInitialize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMinInitialize>(s_cache, ModuleNames::Win32u, "NtUserMinInitialize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMinInitialize(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtUserMinInitialize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtUserMinMaximize` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserMinMaximize` (0x2B0720), ordinal 1217, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserMinMaximize = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t value, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserMinMaximize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMinMaximize, NativeError> ResolveNtUserMinMaximize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMinMaximize>(s_cache, ModuleNames::Win32u, "NtUserMinMaximize");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserMinMaximize(HWND windowHandle, std::uint32_t value, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserMinMaximize();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value, enabled);
}

/// @brief Win32k/DXGK system call `NtUserModifyUserStartupInfoFlags` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10F9, `sa=0`).
/// @param userStartupInfoFlagsContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserModifyUserStartupInfoFlags` (0x2B0810), ordinal 1218, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserModifyUserStartupInfoFlags = ULongPtr(CBNT_NTAPI*)(ULongPtr userStartupInfoFlagsContext, ULongPtr length);
/// @brief Dynamically resolves `NtUserModifyUserStartupInfoFlags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserModifyUserStartupInfoFlags, NativeError> ResolveNtUserModifyUserStartupInfoFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserModifyUserStartupInfoFlags>(s_cache, ModuleNames::Win32u, "NtUserModifyUserStartupInfoFlags");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserModifyUserStartupInfoFlags(ULongPtr userStartupInfoFlagsContext, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserModifyUserStartupInfoFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userStartupInfoFlagsContext, length);
}

/// @brief Win32k/DXGK system call `NtUserModifyWindowTouchCapability` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserModifyWindowTouchCapability` (0x20FB30), ordinal 1219, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserModifyWindowTouchCapability = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t flags, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserModifyWindowTouchCapability` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserModifyWindowTouchCapability, NativeError> ResolveNtUserModifyWindowTouchCapability() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserModifyWindowTouchCapability>(s_cache, ModuleNames::Win32u, "NtUserModifyWindowTouchCapability");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserModifyWindowTouchCapability(HWND windowHandle, std::uint32_t flags, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserModifyWindowTouchCapability();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, enabled);
}

/// @brief Win32k/DXGK system call `NtUserMoveWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1058, `sa=2`).
/// @param wnd [in] Source type `HWND`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param width [in] Source type `int`.
/// @param height [in] Source type `int`.
/// @param repaint [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserMoveWindow` (0x12FB0), ordinal 1220, source `sdk_header:WinUser.h(MoveWindow)`.
using TFnNtUserMoveWindow = WinBool(CBNT_NTAPI*)(
    HWND wnd,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    WinBool repaint);
/// @brief Dynamically resolves `NtUserMoveWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMoveWindow, NativeError> ResolveNtUserMoveWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMoveWindow>(s_cache, ModuleNames::Win32u, "NtUserMoveWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserMoveWindow(
    HWND wnd,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    WinBool repaint) noexcept
{
    const auto fn = ResolveNtUserMoveWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, x, y, width, height, repaint);
}

/// @brief Win32k/DXGK system call `NtUserMsgWaitForMultipleObjectsEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14E4, `sa=1`).
/// @param count [in] Source type `DWORD`.
/// @param handles [in] Source type `const HANDLE*`.
/// @param milliseconds [in] Source type `DWORD`.
/// @param wakeMask [in] Source type `DWORD`.
/// @param flags [in] Source type `DWORD`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserMsgWaitForMultipleObjectsEx` (0x3E550), ordinal 1221, source `sdk_header:WinUser.h(MsgWaitForMultipleObjectsEx)`.
using TFnNtUserMsgWaitForMultipleObjectsEx = std::uint32_t(CBNT_NTAPI*)(
    std::uint32_t count,
    const NtHandle* handles,
    std::uint32_t milliseconds,
    std::uint32_t wakeMask,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserMsgWaitForMultipleObjectsEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserMsgWaitForMultipleObjectsEx, NativeError> ResolveNtUserMsgWaitForMultipleObjectsEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserMsgWaitForMultipleObjectsEx>(s_cache, ModuleNames::Win32u, "NtUserMsgWaitForMultipleObjectsEx");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserMsgWaitForMultipleObjectsEx(
    std::uint32_t count,
    const NtHandle* handles,
    std::uint32_t milliseconds,
    std::uint32_t wakeMask,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserMsgWaitForMultipleObjectsEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, handles, milliseconds, wakeMask, flags);
}

/// @brief Win32k/DXGK system call `NtUserNavigateFocus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E5, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserNavigateFocus` (0x2B08B0), ordinal 1222, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserNavigateFocus = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtUserNavigateFocus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNavigateFocus, NativeError> ResolveNtUserNavigateFocus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNavigateFocus>(s_cache, ModuleNames::Win32u, "NtUserNavigateFocus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserNavigateFocus(HWND windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtUserNavigateFocus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtUserNlsKbdSendIMENotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E6, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserNlsKbdSendIMENotification` (0x2B0B70), ordinal 1223, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserNlsKbdSendIMENotification = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserNlsKbdSendIMENotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNlsKbdSendIMENotification, NativeError> ResolveNtUserNlsKbdSendIMENotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNlsKbdSendIMENotification>(s_cache, ModuleNames::Win32u, "NtUserNlsKbdSendIMENotification");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserNlsKbdSendIMENotification(ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserNlsKbdSendIMENotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserNotifyIMEStatus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E7, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserNotifyIMEStatus` (0x1C9F40), ordinal 1224, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserNotifyIMEStatus = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t value, std::uint32_t value2);
/// @brief Dynamically resolves `NtUserNotifyIMEStatus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNotifyIMEStatus, NativeError> ResolveNtUserNotifyIMEStatus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNotifyIMEStatus>(s_cache, ModuleNames::Win32u, "NtUserNotifyIMEStatus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserNotifyIMEStatus(HWND windowHandle, std::uint32_t value, std::uint32_t value2) noexcept
{
    const auto fn = ResolveNtUserNotifyIMEStatus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value, value2);
}

/// @brief Win32k/DXGK system call `NtUserNotifyOverlayWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14E8, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserNotifyOverlayWindow` (0x2B0BD0), ordinal 1225, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserNotifyOverlayWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserNotifyOverlayWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNotifyOverlayWindow, NativeError> ResolveNtUserNotifyOverlayWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNotifyOverlayWindow>(s_cache, ModuleNames::Win32u, "NtUserNotifyOverlayWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserNotifyOverlayWindow(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserNotifyOverlayWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserNotifyProcessCreate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1085, `sa=0`).
/// @param processCreateContext [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserNotifyProcessCreate` (0x22B010), ordinal 1226, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserNotifyProcessCreate = ULongPtr(CBNT_NTAPI*)(
    ULongPtr processCreateContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserNotifyProcessCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNotifyProcessCreate, NativeError> ResolveNtUserNotifyProcessCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNotifyProcessCreate>(s_cache, ModuleNames::Win32u, "NtUserNotifyProcessCreate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserNotifyProcessCreate(
    ULongPtr processCreateContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserNotifyProcessCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processCreateContext, unusedArg2, unusedArg3, flags);
}

/// @brief Win32k/DXGK system call `NtUserNotifyWinEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1028, `sa=0`).
/// @param event [in] Source type `DWORD`.
/// @param hwnd [in] Source type `HWND`.
/// @param idObject [in] Source type `LONG`.
/// @param idChild [in] Source type `LONG`.
/// @return `void`
/// @note Kernel stub: `win32kfull.sys!NtUserNotifyWinEvent` (0x62960), ordinal 1227, source `sdk_header:WinUser.h(NotifyWinEvent)`.
using TFnNtUserNotifyWinEvent = void(CBNT_NTAPI*)(
    std::uint32_t event,
    HWND hwnd,
    std::int32_t idObject,
    std::int32_t idChild);
/// @brief Dynamically resolves `NtUserNotifyWinEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserNotifyWinEvent, NativeError> ResolveNtUserNotifyWinEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserNotifyWinEvent>(s_cache, ModuleNames::Win32u, "NtUserNotifyWinEvent");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeNtUserNotifyWinEvent(
    std::uint32_t event,
    HWND hwnd,
    std::int32_t idObject,
    std::int32_t idChild) noexcept
{
    const auto fn = ResolveNtUserNotifyWinEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(event, hwnd, idObject, idChild);
    return {};
}

/// @brief Win32k/DXGK system call `NtUserOpenClipboard` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10BD, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param outputValue [out] Source type `PULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserOpenClipboard` (0x258020), ordinal 1228, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserOpenClipboard = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t* outputValue);
/// @brief Dynamically resolves `NtUserOpenClipboard` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserOpenClipboard, NativeError> ResolveNtUserOpenClipboard() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserOpenClipboard>(s_cache, ModuleNames::Win32u, "NtUserOpenClipboard");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserOpenClipboard(HWND windowHandle, std::uint32_t* outputValue) noexcept
{
    const auto fn = ResolveNtUserOpenClipboard();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputValue);
}

/// @brief Win32k/DXGK system call `NtUserOpenDesktop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x109A, `sa=0`).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param flags [in] Source type `ULONG`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserOpenDesktop` (0x17B6F0), ordinal 1229, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserOpenDesktop = WinBool(CBNT_NTAPI*)(
    ObjectAttributes* objectAttributes,
    std::uint32_t flags,
    AccessMask desiredAccess);
/// @brief Dynamically resolves `NtUserOpenDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserOpenDesktop, NativeError> ResolveNtUserOpenDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserOpenDesktop>(s_cache, ModuleNames::Win32u, "NtUserOpenDesktop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserOpenDesktop(
    ObjectAttributes* objectAttributes,
    std::uint32_t flags,
    AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveNtUserOpenDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, flags, desiredAccess);
}

/// @brief Win32k/DXGK system call `NtUserOpenInputDesktop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14E9, `sa=0`).
/// @param flags [in] Source type `DWORD`.
/// @param inherit [in] Source type `BOOL`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @return `HDESK`
/// @note Kernel stub: `win32kbase.sys!NtUserOpenInputDesktop` (0x145330), ordinal 1230, source `sdk_header:WinUser.h(OpenInputDesktop)`.
using TFnNtUserOpenInputDesktop = HDESK(CBNT_NTAPI*)(std::uint32_t flags, WinBool inherit, AccessMask desiredAccess);
/// @brief Dynamically resolves `NtUserOpenInputDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserOpenInputDesktop, NativeError> ResolveNtUserOpenInputDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserOpenInputDesktop>(s_cache, ModuleNames::Win32u, "NtUserOpenInputDesktop");
}
[[nodiscard]] inline std::expected<HDESK, NativeError> InvokeNtUserOpenInputDesktop(std::uint32_t flags, WinBool inherit, AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveNtUserOpenInputDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, inherit, desiredAccess);
}

/// @brief Win32k/DXGK system call `NtUserOpenThreadDesktop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14EA, `sa=0`).
/// @param threadId [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserOpenThreadDesktop` (0x217730), ordinal 1231, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserOpenThreadDesktop = WinBool(CBNT_NTAPI*)(
    NtHandle threadId,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserOpenThreadDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserOpenThreadDesktop, NativeError> ResolveNtUserOpenThreadDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserOpenThreadDesktop>(s_cache, ModuleNames::Win32u, "NtUserOpenThreadDesktop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserOpenThreadDesktop(
    NtHandle threadId,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserOpenThreadDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId, parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserOpenWindowStation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1097, `sa=0`).
/// @param objectAttributes [in] Source type `POBJECT_ATTRIBUTES`.
/// @param desiredAccess [in] Source type `ACCESS_MASK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserOpenWindowStation` (0x1CD9B0), ordinal 1232, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserOpenWindowStation = WinBool(CBNT_NTAPI*)(ObjectAttributes* objectAttributes, AccessMask desiredAccess);
/// @brief Dynamically resolves `NtUserOpenWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserOpenWindowStation, NativeError> ResolveNtUserOpenWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserOpenWindowStation>(s_cache, ModuleNames::Win32u, "NtUserOpenWindowStation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserOpenWindowStation(ObjectAttributes* objectAttributes, AccessMask desiredAccess) noexcept
{
    const auto fn = ResolveNtUserOpenWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectAttributes, desiredAccess);
}

/// @brief Win32k/DXGK system call `NtUserPaintDesktop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1100, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserPaintDesktop` (0x2B0C70), ordinal 1233, source `sdk_header:WinUser.h(PaintDesktop)`.
using TFnNtUserPaintDesktop = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtUserPaintDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPaintDesktop, NativeError> ResolveNtUserPaintDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPaintDesktop>(s_cache, ModuleNames::Win32u, "NtUserPaintDesktop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPaintDesktop(HDC hdc) noexcept
{
    const auto fn = ResolveNtUserPaintDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtUserPaintMenuBar` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10DB, `sa=2`).
/// @param windowHandle [in] Source type `HWND`.
/// @param dcHandle [in] Source type `HDC`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPaintMenuBar` (0x258800), ordinal 1234, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPaintMenuBar = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    HDC dcHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserPaintMenuBar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPaintMenuBar, NativeError> ResolveNtUserPaintMenuBar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPaintMenuBar>(s_cache, ModuleNames::Win32u, "NtUserPaintMenuBar");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPaintMenuBar(
    HWND windowHandle,
    HDC dcHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserPaintMenuBar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, dcHandle, parameter, parameter2, parameter3, flags);
}

/// @brief Win32k/DXGK system call `NtUserPaintMonitor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14EB, `sa=0`).
/// @param monitorHandle [in] Source type `HANDLE`.
/// @param dcHandle [in] Source type `HDC`.
/// @param monitorData [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPaintMonitor` (0x2B0D00), ordinal 1235, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPaintMonitor = ULongPtr(CBNT_NTAPI*)(NtHandle monitorHandle, HDC dcHandle, ULongPtr monitorData);
/// @brief Dynamically resolves `NtUserPaintMonitor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPaintMonitor, NativeError> ResolveNtUserPaintMonitor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPaintMonitor>(s_cache, ModuleNames::Win32u, "NtUserPaintMonitor");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPaintMonitor(NtHandle monitorHandle, HDC dcHandle, ULongPtr monitorData) noexcept
{
    const auto fn = ResolveNtUserPaintMonitor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(monitorHandle, dcHandle, monitorData);
}

/// @brief Win32k/DXGK system call `NtUserPeekMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1001, `sa=2`).
/// @param message [in,out] Source type `PVOID`.
/// @param window [in,out] Source type `PVOID`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param timeout [in,optional] Source type `PLARGE_INTEGER`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPeekMessage` (0x397A0), ordinal 1236, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPeekMessage = ULongPtr(CBNT_NTAPI*)(
    void* message,
    void* window,
    NtHandle objectHandle,
    NtHandle objectHandle2,
    std::uint32_t flags,
    LARGE_INTEGER* timeout);
/// @brief Dynamically resolves `NtUserPeekMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPeekMessage, NativeError> ResolveNtUserPeekMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPeekMessage>(s_cache, ModuleNames::Win32u, "NtUserPeekMessage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPeekMessage(
    void* message,
    void* window,
    NtHandle objectHandle,
    NtHandle objectHandle2,
    std::uint32_t flags,
    LARGE_INTEGER* timeout) noexcept
{
    const auto fn = ResolveNtUserPeekMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(message, window, objectHandle, objectHandle2, flags, timeout);
}

/// @brief Win32k/DXGK system call `NtUserPerMonitorDPIPhysicalToLogicalPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14EC, `sa=0`).
/// @param windowHandle [in,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPerMonitorDPIPhysicalToLogicalPoint` (0x1C4270), ordinal 1237, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPerMonitorDPIPhysicalToLogicalPoint = ULongPtr(CBNT_NTAPI*)(void* windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserPerMonitorDPIPhysicalToLogicalPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPerMonitorDPIPhysicalToLogicalPoint, NativeError> ResolveNtUserPerMonitorDPIPhysicalToLogicalPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPerMonitorDPIPhysicalToLogicalPoint>(s_cache, ModuleNames::Win32u, "NtUserPerMonitorDPIPhysicalToLogicalPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPerMonitorDPIPhysicalToLogicalPoint(void* windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserPerMonitorDPIPhysicalToLogicalPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserPhysicalToLogicalDpiPointForWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14ED, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPhysicalToLogicalDpiPointForWindow` (0x107F90), ordinal 1238, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPhysicalToLogicalDpiPointForWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputPointer);
/// @brief Dynamically resolves `NtUserPhysicalToLogicalDpiPointForWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPhysicalToLogicalDpiPointForWindow, NativeError> ResolveNtUserPhysicalToLogicalDpiPointForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPhysicalToLogicalDpiPointForWindow>(s_cache, ModuleNames::Win32u, "NtUserPhysicalToLogicalDpiPointForWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPhysicalToLogicalDpiPointForWindow(HWND windowHandle, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserPhysicalToLogicalDpiPointForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserPhysicalToLogicalPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14EE, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param point [out] Source type `LPPOINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserPhysicalToLogicalPoint` (0x1C4650), ordinal 1239, source `sdk_header:WinUser.h(PhysicalToLogicalPoint)`.
using TFnNtUserPhysicalToLogicalPoint = WinBool(CBNT_NTAPI*)(HWND wnd, POINT* point);
/// @brief Dynamically resolves `NtUserPhysicalToLogicalPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPhysicalToLogicalPoint, NativeError> ResolveNtUserPhysicalToLogicalPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPhysicalToLogicalPoint>(s_cache, ModuleNames::Win32u, "NtUserPhysicalToLogicalPoint");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPhysicalToLogicalPoint(HWND wnd, POINT* point) noexcept
{
    const auto fn = ResolveNtUserPhysicalToLogicalPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, point);
}

/// @brief Win32k/DXGK system call `NtUserPlayEventSound` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14EF, `sa=0`).
/// @param playEventSoundContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPlayEventSound` (0x2B0E10), ordinal 1240, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPlayEventSound = ULongPtr(CBNT_NTAPI*)(ULongPtr playEventSoundContext);
/// @brief Dynamically resolves `NtUserPlayEventSound` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPlayEventSound, NativeError> ResolveNtUserPlayEventSound() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPlayEventSound>(s_cache, ModuleNames::Win32u, "NtUserPlayEventSound");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPlayEventSound(ULongPtr playEventSoundContext) noexcept
{
    const auto fn = ResolveNtUserPlayEventSound();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(playEventSoundContext);
}

/// @brief Win32k/DXGK system call `NtUserPostKeyboardInputMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F0, `sa=0`).
/// @param keyboardInputMessageContext [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserPostKeyboardInputMessage` (0x1DB520), ordinal 1241, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserPostKeyboardInputMessage = WinBool(CBNT_NTAPI*)(
    ULongPtr keyboardInputMessageContext,
    const void* inputBuffer,
    ULongPtr length);
/// @brief Dynamically resolves `NtUserPostKeyboardInputMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPostKeyboardInputMessage, NativeError> ResolveNtUserPostKeyboardInputMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPostKeyboardInputMessage>(s_cache, ModuleNames::Win32u, "NtUserPostKeyboardInputMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPostKeyboardInputMessage(
    ULongPtr keyboardInputMessageContext,
    const void* inputBuffer,
    ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserPostKeyboardInputMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyboardInputMessageContext, inputBuffer, length);
}

/// @brief Win32k/DXGK system call `NtUserPostMessage` (manual-audited, Build 10.0.26340.10032 ref SSN 0x100D, `sa=0`).
/// @param hwnd [in,optional] Source type `HWND`.
/// @param message [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserPostMessage` (0x416D0), ordinal 1242, source `manual_kernel_audit`.
using TFnNtUserPostMessage = WinBool(CBNT_NTAPI*)(HWND hwnd, std::uint32_t message, ULongPtr wParam, LongPtr lParam);
/// @brief Dynamically resolves `NtUserPostMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPostMessage, NativeError> ResolveNtUserPostMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPostMessage>(s_cache, ModuleNames::Win32u, "NtUserPostMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPostMessage(HWND hwnd, std::uint32_t message, ULongPtr wParam, LongPtr lParam) noexcept
{
    const auto fn = ResolveNtUserPostMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, message, wParam, lParam);
}

/// @brief Win32k/DXGK system call `NtUserPostQuitMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14F1, `sa=0`).
/// @param exitCode [in] Source type `int`.
/// @return `void`
/// @note Kernel stub: `win32kfull.sys!NtUserPostQuitMessage` (0xDA2E0), ordinal 1243, source `sdk_header:WinUser.h(PostQuitMessage)`.
using TFnNtUserPostQuitMessage = void(CBNT_NTAPI*)(std::int32_t exitCode);
/// @brief Dynamically resolves `NtUserPostQuitMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPostQuitMessage, NativeError> ResolveNtUserPostQuitMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPostQuitMessage>(s_cache, ModuleNames::Win32u, "NtUserPostQuitMessage");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeNtUserPostQuitMessage(std::int32_t exitCode) noexcept
{
    const auto fn = ResolveNtUserPostQuitMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(exitCode);
    return {};
}

/// @brief Win32k/DXGK system call `NtUserPostThreadMessage` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1059, `sa=0`).
/// @param threadId [in] Source type `ULONG`.
/// @param message [in] Source type `ULONG`.
/// @param wParam [in] Source type `WPARAM`.
/// @param lParam [in] Source type `LPARAM`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserPostThreadMessage` (0x258910), ordinal 1244, source `manual_kernel_audit`.
using TFnNtUserPostThreadMessage = WinBool(CBNT_NTAPI*)(
    std::uint32_t threadId,
    std::uint32_t message,
    ULongPtr wParam,
    LongPtr lParam);
/// @brief Dynamically resolves `NtUserPostThreadMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPostThreadMessage, NativeError> ResolveNtUserPostThreadMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPostThreadMessage>(s_cache, ModuleNames::Win32u, "NtUserPostThreadMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPostThreadMessage(
    std::uint32_t threadId,
    std::uint32_t message,
    ULongPtr wParam,
    LongPtr lParam) noexcept
{
    const auto fn = ResolveNtUserPostThreadMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadId, message, wParam, lParam);
}

/// @brief Win32k/DXGK system call `NtUserPrepareForLogoff` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F2, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPrepareForLogoff` (0x225CA0), ordinal 1245, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPrepareForLogoff = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserPrepareForLogoff` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPrepareForLogoff, NativeError> ResolveNtUserPrepareForLogoff() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPrepareForLogoff>(s_cache, ModuleNames::Win32u, "NtUserPrepareForLogoff");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPrepareForLogoff() noexcept
{
    const auto fn = ResolveNtUserPrepareForLogoff();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserPrintWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14F3, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param hdcBlt [in] Source type `HDC`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserPrintWindow` (0x2B0E50), ordinal 1246, source `sdk_header:WinUser.h(PrintWindow)`.
using TFnNtUserPrintWindow = WinBool(CBNT_NTAPI*)(HWND hwnd, HDC hdcBlt, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserPrintWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPrintWindow, NativeError> ResolveNtUserPrintWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPrintWindow>(s_cache, ModuleNames::Win32u, "NtUserPrintWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserPrintWindow(HWND hwnd, HDC hdcBlt, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserPrintWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, hdcBlt, flags);
}

/// @brief Win32k/DXGK system call `NtUserProcessConnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10E2, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param length [in] Source type `SIZE_T`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserProcessConnect` (0x307C0), ordinal 1247, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserProcessConnect = ULongPtr(CBNT_NTAPI*)(NtHandle processHandle, SizeT length, void* outputBuffer);
/// @brief Dynamically resolves `NtUserProcessConnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserProcessConnect, NativeError> ResolveNtUserProcessConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserProcessConnect>(s_cache, ModuleNames::Win32u, "NtUserProcessConnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserProcessConnect(NtHandle processHandle, SizeT length, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserProcessConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, length, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserProcessInkFeedbackCommand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F4, `sa=0`).
/// @param inkFeedbackCommand [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserProcessInkFeedbackCommand` (0x2B0F30), ordinal 1248, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserProcessInkFeedbackCommand = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t inkFeedbackCommand,
    const void* inputBuffer,
    std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserProcessInkFeedbackCommand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserProcessInkFeedbackCommand, NativeError> ResolveNtUserProcessInkFeedbackCommand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserProcessInkFeedbackCommand>(s_cache, ModuleNames::Win32u, "NtUserProcessInkFeedbackCommand");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserProcessInkFeedbackCommand(
    std::uint32_t inkFeedbackCommand,
    const void* inputBuffer,
    std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserProcessInkFeedbackCommand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inkFeedbackCommand, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserPromoteMouseInPointer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F5, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPromoteMouseInPointer` (0x2B1070), ordinal 1249, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPromoteMouseInPointer = ULongPtr(CBNT_NTAPI*)(ULongPtr unusedParam1);
/// @brief Dynamically resolves `NtUserPromoteMouseInPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPromoteMouseInPointer, NativeError> ResolveNtUserPromoteMouseInPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPromoteMouseInPointer>(s_cache, ModuleNames::Win32u, "NtUserPromoteMouseInPointer");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPromoteMouseInPointer(ULongPtr unusedParam1) noexcept
{
    const auto fn = ResolveNtUserPromoteMouseInPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1);
}

/// @brief Win32k/DXGK system call `NtUserPromotePointer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F6, `sa=0`).
/// @param param [in] Source type `WPARAM`.
/// @param flags [in,optional] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserPromotePointer` (0x31420), ordinal 1250, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserPromotePointer = ULongPtr(CBNT_NTAPI*)(ULongPtr param, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserPromotePointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPromotePointer, NativeError> ResolveNtUserPromotePointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPromotePointer>(s_cache, ModuleNames::Win32u, "NtUserPromotePointer");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserPromotePointer(ULongPtr param, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserPromotePointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(param, flags);
}

/// @brief Win32k/DXGK system call `NtUserQueryBSDRWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F7, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserQueryBSDRWindow` (0x2B10E0), ordinal 1252, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserQueryBSDRWindow = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserQueryBSDRWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQueryBSDRWindow, NativeError> ResolveNtUserQueryBSDRWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQueryBSDRWindow>(s_cache, ModuleNames::Win32u, "NtUserQueryBSDRWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserQueryBSDRWindow() noexcept
{
    const auto fn = ResolveNtUserQueryBSDRWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserQueryDisplayConfig` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F8, `sa=1`).
/// @param flags [in] Source type `ULONG`.
/// @param outputValue [in,out] Source type `PULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBuffer2 [out,optional] Source type `PVOID`.
/// @param outputBuffer3 [out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserQueryDisplayConfig` (0xCDD10), ordinal 1253, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserQueryDisplayConfig = ULongPtr(CBNT_NTAPI*)(
    std::uint32_t flags,
    std::uint32_t* outputValue,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3);
/// @brief Dynamically resolves `NtUserQueryDisplayConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQueryDisplayConfig, NativeError> ResolveNtUserQueryDisplayConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQueryDisplayConfig>(s_cache, ModuleNames::Win32u, "NtUserQueryDisplayConfig");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserQueryDisplayConfig(
    std::uint32_t flags,
    std::uint32_t* outputValue,
    void* outputBuffer,
    void* outputBuffer2,
    void* outputBuffer3) noexcept
{
    const auto fn = ResolveNtUserQueryDisplayConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, outputValue, outputBuffer, outputBuffer2, outputBuffer3);
}

/// @brief Win32k/DXGK system call `NtUserQueryInformationThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14F9, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserQueryInformationThread` (0x16A60), ordinal 1254, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserQueryInformationThread = ULongPtr(CBNT_NTAPI*)(
    NtHandle processHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtUserQueryInformationThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQueryInformationThread, NativeError> ResolveNtUserQueryInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQueryInformationThread>(s_cache, ModuleNames::Win32u, "NtUserQueryInformationThread");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserQueryInformationThread(
    NtHandle processHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveNtUserQueryInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, operationClass, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserQueryInputContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14FA, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserQueryInputContext` (0x1E8F50), ordinal 1255, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserQueryInputContext = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserQueryInputContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQueryInputContext, NativeError> ResolveNtUserQueryInputContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQueryInputContext>(s_cache, ModuleNames::Win32u, "NtUserQueryInputContext");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserQueryInputContext(NtHandle objectHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserQueryInputContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserQueryWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x100E, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param operationClass [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserQueryWindow` (0x1F4180), ordinal 1257, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserQueryWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t operationClass);
/// @brief Dynamically resolves `NtUserQueryWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQueryWindow, NativeError> ResolveNtUserQueryWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQueryWindow>(s_cache, ModuleNames::Win32u, "NtUserQueryWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserQueryWindow(HWND windowHandle, std::uint32_t operationClass) noexcept
{
    const auto fn = ResolveNtUserQueryWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, operationClass);
}

/// @brief Win32k/DXGK system call `NtUserRaiseLowerShellWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14FB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRaiseLowerShellWindow` (0x2B1150), ordinal 1258, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRaiseLowerShellWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserRaiseLowerShellWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRaiseLowerShellWindow, NativeError> ResolveNtUserRaiseLowerShellWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRaiseLowerShellWindow>(s_cache, ModuleNames::Win32u, "NtUserRaiseLowerShellWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRaiseLowerShellWindow(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserRaiseLowerShellWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserRealChildWindowFromPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14FC, `sa=0`).
/// @param hwndParent [in] Source type `HWND`.
/// @param ptParentClientCoords [in] Source type `POINT`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserRealChildWindowFromPoint` (0xD7650), ordinal 1259, source `sdk_header:WinUser.h(RealChildWindowFromPoint)`.
using TFnNtUserRealChildWindowFromPoint = HWND(CBNT_NTAPI*)(HWND hwndParent, POINT ptParentClientCoords);
/// @brief Dynamically resolves `NtUserRealChildWindowFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRealChildWindowFromPoint, NativeError> ResolveNtUserRealChildWindowFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRealChildWindowFromPoint>(s_cache, ModuleNames::Win32u, "NtUserRealChildWindowFromPoint");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserRealChildWindowFromPoint(HWND hwndParent, POINT ptParentClientCoords) noexcept
{
    const auto fn = ResolveNtUserRealChildWindowFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwndParent, ptParentClientCoords);
}

/// @brief Win32k/DXGK system call `NtUserRealInternalGetMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10D7, `sa=2`).
/// @param outputPointer [out] Source type `PVOID`.
/// @param window [in,out] Source type `PVOID`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param objectHandle2 [in] Source type `HANDLE`.
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRealInternalGetMessage` (0x395A0), ordinal 1260, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRealInternalGetMessage = ULongPtr(CBNT_NTAPI*)(
    void* outputPointer,
    void* window,
    NtHandle objectHandle,
    NtHandle objectHandle2,
    std::uint32_t flags,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserRealInternalGetMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRealInternalGetMessage, NativeError> ResolveNtUserRealInternalGetMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRealInternalGetMessage>(s_cache, ModuleNames::Win32u, "NtUserRealInternalGetMessage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRealInternalGetMessage(
    void* outputPointer,
    void* window,
    NtHandle objectHandle,
    NtHandle objectHandle2,
    std::uint32_t flags,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserRealInternalGetMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer, window, objectHandle, objectHandle2, flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserRealWaitMessageEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14FD, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRealWaitMessageEx` (0x2B12C0), ordinal 1261, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRealWaitMessageEx = ULongPtr(CBNT_NTAPI*)(std::uint32_t flags, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserRealWaitMessageEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRealWaitMessageEx, NativeError> ResolveNtUserRealWaitMessageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRealWaitMessageEx>(s_cache, ModuleNames::Win32u, "NtUserRealWaitMessageEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRealWaitMessageEx(std::uint32_t flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserRealWaitMessageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserRealizePalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x14FE, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserRealizePalette` (0x1E4AF0), ordinal 1262, source `sdk_header:WinUser.h(RealizePalette)`.
using TFnNtUserRealizePalette = std::uint32_t(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtUserRealizePalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRealizePalette, NativeError> ResolveNtUserRealizePalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRealizePalette>(s_cache, ModuleNames::Win32u, "NtUserRealizePalette");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserRealizePalette(HDC hdc) noexcept
{
    const auto fn = ResolveNtUserRealizePalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtUserReassociateQueueEventCompletionPacket` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x14FF, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserReassociateQueueEventCompletionPacket` (0x2B1340), ordinal 1263, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserReassociateQueueEventCompletionPacket = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserReassociateQueueEventCompletionPacket` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReassociateQueueEventCompletionPacket, NativeError> ResolveNtUserReassociateQueueEventCompletionPacket() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReassociateQueueEventCompletionPacket>(s_cache, ModuleNames::Win32u, "NtUserReassociateQueueEventCompletionPacket");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserReassociateQueueEventCompletionPacket() noexcept
{
    const auto fn = ResolveNtUserReassociateQueueEventCompletionPacket();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRedrawFrame` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1500, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRedrawFrame` (0x2B1380), ordinal 1264, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRedrawFrame = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserRedrawFrame` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRedrawFrame, NativeError> ResolveNtUserRedrawFrame() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRedrawFrame>(s_cache, ModuleNames::Win32u, "NtUserRedrawFrame");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRedrawFrame(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserRedrawFrame();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserRedrawFrameAndHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1501, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRedrawFrameAndHook` (0x2B1430), ordinal 1265, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRedrawFrameAndHook = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserRedrawFrameAndHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRedrawFrameAndHook, NativeError> ResolveNtUserRedrawFrameAndHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRedrawFrameAndHook>(s_cache, ModuleNames::Win32u, "NtUserRedrawFrameAndHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRedrawFrameAndHook(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserRedrawFrameAndHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserRedrawTitle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1502, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRedrawTitle` (0x2B1510), ordinal 1266, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRedrawTitle = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserRedrawTitle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRedrawTitle, NativeError> ResolveNtUserRedrawTitle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRedrawTitle>(s_cache, ModuleNames::Win32u, "NtUserRedrawTitle");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRedrawTitle(HWND windowHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserRedrawTitle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags);
}

/// @brief Win32k/DXGK system call `NtUserRedrawWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1011, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param update [in,optional] Source type `const RECT*`.
/// @param hrgnUpdate [in] Source type `HRGN`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRedrawWindow` (0x1BB00), ordinal 1267, source `sdk_header:WinUser.h(RedrawWindow)`.
using TFnNtUserRedrawWindow = WinBool(CBNT_NTAPI*)(HWND wnd, const RECT* update, HRGN hrgnUpdate, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserRedrawWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRedrawWindow, NativeError> ResolveNtUserRedrawWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRedrawWindow>(s_cache, ModuleNames::Win32u, "NtUserRedrawWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRedrawWindow(HWND wnd, const RECT* update, HRGN hrgnUpdate, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserRedrawWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, update, hrgnUpdate, flags);
}

/// @brief Win32k/DXGK system call `NtUserRegisterBSDRWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1503, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterBSDRWindow` (0x2B15B0), ordinal 1268, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterBSDRWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserRegisterBSDRWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterBSDRWindow, NativeError> ResolveNtUserRegisterBSDRWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterBSDRWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterBSDRWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterBSDRWindow(HWND windowHandle, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserRegisterBSDRWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserRegisterClassExWOW` (manual-audited, Build 10.0.26340.10032 ref SSN 0x10A2, `sa=3`).
/// @param wndClassEx [in] Source type `PVOID`.
/// @param className [in] Source type `PUNICODE_STRING`.
/// @param versionedClassName [in,optional] Source type `PUNICODE_STRING`.
/// @param classMenuName [in,optional] Source type `PVOID`.
/// @param fnId [in] Source type `USHORT`.
/// @param flags [in] Source type `ULONG`.
/// @param wowWords [in,optional] Source type `PULONG`.
/// @return `std::uint16_t`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterClassExWOW` (0x12C860), ordinal 1269, source `manual_kernel_audit`.
using TFnNtUserRegisterClassExWOW = std::uint16_t(CBNT_NTAPI*)(
    void* wndClassEx,
    UnicodeString* className,
    UnicodeString* versionedClassName,
    void* classMenuName,
    std::uint16_t fnId,
    std::uint32_t flags,
    std::uint32_t* wowWords);
/// @brief Dynamically resolves `NtUserRegisterClassExWOW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterClassExWOW, NativeError> ResolveNtUserRegisterClassExWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterClassExWOW>(s_cache, ModuleNames::Win32u, "NtUserRegisterClassExWOW");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> InvokeNtUserRegisterClassExWOW(
    void* wndClassEx,
    UnicodeString* className,
    UnicodeString* versionedClassName,
    void* classMenuName,
    std::uint16_t fnId,
    std::uint32_t flags,
    std::uint32_t* wowWords) noexcept
{
    const auto fn = ResolveNtUserRegisterClassExWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndClassEx, className, versionedClassName, classMenuName, fnId, flags, wowWords);
}

/// @brief Win32k/DXGK system call `NtUserRegisterCloakedNotification` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1504, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param registerValue [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterCloakedNotification` (0x2B1720), ordinal 1270, source `sdk_header:WinUser.h(RegisterCloakedNotification)`.
using TFnNtUserRegisterCloakedNotification = WinBool(CBNT_NTAPI*)(HWND hwnd, WinBool registerValue);
/// @brief Dynamically resolves `NtUserRegisterCloakedNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterCloakedNotification, NativeError> ResolveNtUserRegisterCloakedNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterCloakedNotification>(s_cache, ModuleNames::Win32u, "NtUserRegisterCloakedNotification");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterCloakedNotification(HWND hwnd, WinBool registerValue) noexcept
{
    const auto fn = ResolveNtUserRegisterCloakedNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, registerValue);
}

/// @brief Win32k/DXGK system call `NtUserRegisterCoreMessagingEndPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1505, `sa=0`).
/// @param coremessagingkEndpointId [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterCoreMessagingEndPoint` (0x2B1810), ordinal 1271, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterCoreMessagingEndPoint = WinBool(CBNT_NTAPI*)(std::uint32_t coremessagingkEndpointId, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserRegisterCoreMessagingEndPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterCoreMessagingEndPoint, NativeError> ResolveNtUserRegisterCoreMessagingEndPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterCoreMessagingEndPoint>(s_cache, ModuleNames::Win32u, "NtUserRegisterCoreMessagingEndPoint");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterCoreMessagingEndPoint(std::uint32_t coremessagingkEndpointId, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserRegisterCoreMessagingEndPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(coremessagingkEndpointId, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRegisterDManipHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1506, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterDManipHook` (0x233410), ordinal 1272, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterDManipHook = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRegisterDManipHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterDManipHook, NativeError> ResolveNtUserRegisterDManipHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterDManipHook>(s_cache, ModuleNames::Win32u, "NtUserRegisterDManipHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterDManipHook() noexcept
{
    const auto fn = ResolveNtUserRegisterDManipHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRegisterEdgy` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1507, `sa=0`).
/// @param count [in,optional] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterEdgy` (0x5DE50), ordinal 1273, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterEdgy = WinBool(CBNT_NTAPI*)(ULongPtr count, const void* inputBuffer, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserRegisterEdgy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterEdgy, NativeError> ResolveNtUserRegisterEdgy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterEdgy>(s_cache, ModuleNames::Win32u, "NtUserRegisterEdgy");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterEdgy(ULongPtr count, const void* inputBuffer, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserRegisterEdgy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(count, inputBuffer, enabled);
}

/// @brief Win32k/DXGK system call `NtUserRegisterErrorReportingDialog` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1508, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterErrorReportingDialog` (0x2B1B00), ordinal 1274, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterErrorReportingDialog = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserRegisterErrorReportingDialog` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterErrorReportingDialog, NativeError> ResolveNtUserRegisterErrorReportingDialog() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterErrorReportingDialog>(s_cache, ModuleNames::Win32u, "NtUserRegisterErrorReportingDialog");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterErrorReportingDialog(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserRegisterErrorReportingDialog();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserRegisterForCustomDockTargets` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1509, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterForCustomDockTargets` (0x2B1BA0), ordinal 1275, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterForCustomDockTargets = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserRegisterForCustomDockTargets` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterForCustomDockTargets, NativeError> ResolveNtUserRegisterForCustomDockTargets() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterForCustomDockTargets>(s_cache, ModuleNames::Win32u, "NtUserRegisterForCustomDockTargets");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterForCustomDockTargets(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserRegisterForCustomDockTargets();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserRegisterForTooltipDismissNotification` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x150A, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param tdFlags [in] Source type `TOOLTIP_DISMISS_FLAGS`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterForTooltipDismissNotification` (0x2B1F30), ordinal 1276, source `sdk_header:WinUser.h(RegisterForTooltipDismissNotification)`.
using TFnNtUserRegisterForTooltipDismissNotification = WinBool(CBNT_NTAPI*)(HWND wnd, std::uint32_t tdFlags);
/// @brief Dynamically resolves `NtUserRegisterForTooltipDismissNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterForTooltipDismissNotification, NativeError> ResolveNtUserRegisterForTooltipDismissNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterForTooltipDismissNotification>(s_cache, ModuleNames::Win32u, "NtUserRegisterForTooltipDismissNotification");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterForTooltipDismissNotification(HWND wnd, std::uint32_t tdFlags) noexcept
{
    const auto fn = ResolveNtUserRegisterForTooltipDismissNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, tdFlags);
}

/// @brief Win32k/DXGK system call `NtUserRegisterGhostWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x150B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterGhostWindow` (0x17B380), ordinal 1277, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterGhostWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserRegisterGhostWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterGhostWindow, NativeError> ResolveNtUserRegisterGhostWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterGhostWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterGhostWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterGhostWindow(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserRegisterGhostWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserRegisterHotKey` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x150C, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param id [in] Source type `int`.
/// @param fsModifiers [in] Source type `UINT`.
/// @param vk [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterHotKey` (0x1D7630), ordinal 1278, source `sdk_header:WinUser.h(RegisterHotKey)`.
using TFnNtUserRegisterHotKey = WinBool(CBNT_NTAPI*)(HWND wnd, std::int32_t id, std::uint32_t fsModifiers, std::uint32_t vk);
/// @brief Dynamically resolves `NtUserRegisterHotKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterHotKey, NativeError> ResolveNtUserRegisterHotKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterHotKey>(s_cache, ModuleNames::Win32u, "NtUserRegisterHotKey");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterHotKey(HWND wnd, std::int32_t id, std::uint32_t fsModifiers, std::uint32_t vk) noexcept
{
    const auto fn = ResolveNtUserRegisterHotKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, id, fsModifiers, vk);
}

/// @brief Win32k/DXGK system call `NtUserRegisterLPK` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x150D, `sa=0`).
/// @param langPackContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterLPK` (0x1DBC50), ordinal 1279, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterLPK = WinBool(CBNT_NTAPI*)(ULongPtr langPackContext);
/// @brief Dynamically resolves `NtUserRegisterLPK` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterLPK, NativeError> ResolveNtUserRegisterLPK() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterLPK>(s_cache, ModuleNames::Win32u, "NtUserRegisterLPK");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterLPK(ULongPtr langPackContext) noexcept
{
    const auto fn = ResolveNtUserRegisterLPK();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(langPackContext);
}

/// @brief Win32k/DXGK system call `NtUserRegisterLogonProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x150E, `sa=0`).
/// @param logonProcessContext [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in] Source type `const ULONG*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserRegisterLogonProcess` (0x1704C0), ordinal 1280, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRegisterLogonProcess = WinBool(CBNT_NTAPI*)(ULongPtr logonProcessContext, const std::uint32_t* inputBuffer);
/// @brief Dynamically resolves `NtUserRegisterLogonProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterLogonProcess, NativeError> ResolveNtUserRegisterLogonProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterLogonProcess>(s_cache, ModuleNames::Win32u, "NtUserRegisterLogonProcess");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterLogonProcess(ULongPtr logonProcessContext, const std::uint32_t* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserRegisterLogonProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(logonProcessContext, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRegisterManipulationThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x150F, `sa=0`).
/// @param manipulationThreadContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserRegisterManipulationThread` (0x1DB740), ordinal 1281, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRegisterManipulationThread = WinBool(CBNT_NTAPI*)(ULongPtr manipulationThreadContext);
/// @brief Dynamically resolves `NtUserRegisterManipulationThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterManipulationThread, NativeError> ResolveNtUserRegisterManipulationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterManipulationThread>(s_cache, ModuleNames::Win32u, "NtUserRegisterManipulationThread");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterManipulationThread(ULongPtr manipulationThreadContext) noexcept
{
    const auto fn = ResolveNtUserRegisterManipulationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(manipulationThreadContext);
}

/// @brief Win32k/DXGK system call `NtUserRegisterPointerDeviceNotifications` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1510, `sa=0`).
/// @param window [in] Source type `HWND`.
/// @param notifyRange [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterPointerDeviceNotifications` (0x258B70), ordinal 1282, source `sdk_header:WinUser.h(RegisterPointerDeviceNotifications)`.
using TFnNtUserRegisterPointerDeviceNotifications = WinBool(CBNT_NTAPI*)(HWND window, WinBool notifyRange);
/// @brief Dynamically resolves `NtUserRegisterPointerDeviceNotifications` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterPointerDeviceNotifications, NativeError> ResolveNtUserRegisterPointerDeviceNotifications() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterPointerDeviceNotifications>(s_cache, ModuleNames::Win32u, "NtUserRegisterPointerDeviceNotifications");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterPointerDeviceNotifications(HWND window, WinBool notifyRange) noexcept
{
    const auto fn = ResolveNtUserRegisterPointerDeviceNotifications();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(window, notifyRange);
}

/// @brief Win32k/DXGK system call `NtUserRegisterPointerInputTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1511, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param pointerType [in] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterPointerInputTarget` (0x2B2020), ordinal 1283, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterPointerInputTarget = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr unusedArg2,
    void* pointerType,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserRegisterPointerInputTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterPointerInputTarget, NativeError> ResolveNtUserRegisterPointerInputTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterPointerInputTarget>(s_cache, ModuleNames::Win32u, "NtUserRegisterPointerInputTarget");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterPointerInputTarget(
    HWND windowHandle,
    ULongPtr unusedArg2,
    void* pointerType,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserRegisterPointerInputTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2, pointerType, enabled);
}

/// @brief Win32k/DXGK system call `NtUserRegisterRawInputDevices` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1512, `sa=0`).
/// @param rawInputDevices [in] Source type `PCRAWINPUTDEVICE`.
/// @param uiNumDevices [in] Source type `UINT`.
/// @param size [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterRawInputDevices` (0xDBF30), ordinal 1285, source `sdk_header:WinUser.h(RegisterRawInputDevices)`.
using TFnNtUserRegisterRawInputDevices = WinBool(CBNT_NTAPI*)(
    const void* rawInputDevices,
    std::uint32_t uiNumDevices,
    std::uint32_t size);
/// @brief Dynamically resolves `NtUserRegisterRawInputDevices` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterRawInputDevices, NativeError> ResolveNtUserRegisterRawInputDevices() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterRawInputDevices>(s_cache, ModuleNames::Win32u, "NtUserRegisterRawInputDevices");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterRawInputDevices(
    const void* rawInputDevices,
    std::uint32_t uiNumDevices,
    std::uint32_t size) noexcept
{
    const auto fn = ResolveNtUserRegisterRawInputDevices();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rawInputDevices, uiNumDevices, size);
}

/// @brief Win32k/DXGK system call `NtUserRegisterServicesProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1513, `sa=0`).
/// @param servicesProcessContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterServicesProcess` (0x2B21A0), ordinal 1286, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterServicesProcess = WinBool(CBNT_NTAPI*)(ULongPtr servicesProcessContext);
/// @brief Dynamically resolves `NtUserRegisterServicesProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterServicesProcess, NativeError> ResolveNtUserRegisterServicesProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterServicesProcess>(s_cache, ModuleNames::Win32u, "NtUserRegisterServicesProcess");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterServicesProcess(ULongPtr servicesProcessContext) noexcept
{
    const auto fn = ResolveNtUserRegisterServicesProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(servicesProcessContext);
}

/// @brief Win32k/DXGK system call `NtUserRegisterSessionPort` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1514, `sa=0`).
/// @param portHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserRegisterSessionPort` (0x178780), ordinal 1287, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRegisterSessionPort = WinBool(CBNT_NTAPI*)(NtHandle portHandle);
/// @brief Dynamically resolves `NtUserRegisterSessionPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterSessionPort, NativeError> ResolveNtUserRegisterSessionPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterSessionPort>(s_cache, ModuleNames::Win32u, "NtUserRegisterSessionPort");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterSessionPort(NtHandle portHandle) noexcept
{
    const auto fn = ResolveNtUserRegisterSessionPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(portHandle);
}

/// @brief Win32k/DXGK system call `NtUserRegisterShellHookWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1515, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterShellHookWindow` (0x1C39A0), ordinal 1288, source `sdk_header:WinUser.h(RegisterShellHookWindow)`.
using TFnNtUserRegisterShellHookWindow = WinBool(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserRegisterShellHookWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterShellHookWindow, NativeError> ResolveNtUserRegisterShellHookWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterShellHookWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterShellHookWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterShellHookWindow(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserRegisterShellHookWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserRegisterSiblingFrostWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1516, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterSiblingFrostWindow` (0x2B2260), ordinal 1290, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterSiblingFrostWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserRegisterSiblingFrostWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterSiblingFrostWindow, NativeError> ResolveNtUserRegisterSiblingFrostWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterSiblingFrostWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterSiblingFrostWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterSiblingFrostWindow(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserRegisterSiblingFrostWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserRegisterSystemThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1517, `sa=0`).
/// @param systemThreadContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterSystemThread` (0x2B22B0), ordinal 1291, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterSystemThread = WinBool(CBNT_NTAPI*)(ULongPtr systemThreadContext);
/// @brief Dynamically resolves `NtUserRegisterSystemThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterSystemThread, NativeError> ResolveNtUserRegisterSystemThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterSystemThread>(s_cache, ModuleNames::Win32u, "NtUserRegisterSystemThread");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterSystemThread(ULongPtr systemThreadContext) noexcept
{
    const auto fn = ResolveNtUserRegisterSystemThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemThreadContext);
}

/// @brief Win32k/DXGK system call `NtUserRegisterTasklist` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1518, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterTasklist` (0x2B2300), ordinal 1292, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterTasklist = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserRegisterTasklist` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterTasklist, NativeError> ResolveNtUserRegisterTasklist() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterTasklist>(s_cache, ModuleNames::Win32u, "NtUserRegisterTasklist");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterTasklist(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserRegisterTasklist();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserRegisterTouchHitTestingWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1519, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterTouchHitTestingWindow` (0x1E5300), ordinal 1293, source `sdk_header:WinUser.h(RegisterTouchHitTestingWindow)`.
using TFnNtUserRegisterTouchHitTestingWindow = WinBool(CBNT_NTAPI*)(HWND hwnd, std::uint32_t value);
/// @brief Dynamically resolves `NtUserRegisterTouchHitTestingWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterTouchHitTestingWindow, NativeError> ResolveNtUserRegisterTouchHitTestingWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterTouchHitTestingWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterTouchHitTestingWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterTouchHitTestingWindow(HWND hwnd, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserRegisterTouchHitTestingWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, value);
}

/// @brief Win32k/DXGK system call `NtUserRegisterTouchPadCapable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x151A, `sa=0`).
/// @param touchPadCapableContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserRegisterTouchPadCapable` (0x1834D0), ordinal 1294, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRegisterTouchPadCapable = WinBool(CBNT_NTAPI*)(ULongPtr touchPadCapableContext);
/// @brief Dynamically resolves `NtUserRegisterTouchPadCapable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterTouchPadCapable, NativeError> ResolveNtUserRegisterTouchPadCapable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterTouchPadCapable>(s_cache, ModuleNames::Win32u, "NtUserRegisterTouchPadCapable");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterTouchPadCapable(ULongPtr touchPadCapableContext) noexcept
{
    const auto fn = ResolveNtUserRegisterTouchPadCapable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(touchPadCapableContext);
}

/// @brief Win32k/DXGK system call `NtUserRegisterTouchpadCapableWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x151B, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param enable [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterTouchpadCapableWindow` (0x2B2390), ordinal 1295, source `sdk_header:WinUser.h(RegisterTouchpadCapableWindow)`.
using TFnNtUserRegisterTouchpadCapableWindow = WinBool(CBNT_NTAPI*)(HWND wnd, WinBool enable);
/// @brief Dynamically resolves `NtUserRegisterTouchpadCapableWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterTouchpadCapableWindow, NativeError> ResolveNtUserRegisterTouchpadCapableWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterTouchpadCapableWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterTouchpadCapableWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterTouchpadCapableWindow(HWND wnd, WinBool enable) noexcept
{
    const auto fn = ResolveNtUserRegisterTouchpadCapableWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, enable);
}

/// @brief Win32k/DXGK system call `NtUserRegisterUserApiHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x151C, `sa=0`).
/// @param userApiHookContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterUserApiHook` (0x225490), ordinal 1296, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterUserApiHook = WinBool(CBNT_NTAPI*)(
    ULongPtr userApiHookContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserRegisterUserApiHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterUserApiHook, NativeError> ResolveNtUserRegisterUserApiHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterUserApiHook>(s_cache, ModuleNames::Win32u, "NtUserRegisterUserApiHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterUserApiHook(
    ULongPtr userApiHookContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserRegisterUserApiHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(userApiHookContext, parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserRegisterWindowArrangementCallout` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x151D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `LONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterWindowArrangementCallout` (0x2B2450), ordinal 1298, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRegisterWindowArrangementCallout = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::int32_t value);
/// @brief Dynamically resolves `NtUserRegisterWindowArrangementCallout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterWindowArrangementCallout, NativeError> ResolveNtUserRegisterWindowArrangementCallout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterWindowArrangementCallout>(s_cache, ModuleNames::Win32u, "NtUserRegisterWindowArrangementCallout");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRegisterWindowArrangementCallout(HWND windowHandle, std::int32_t value) noexcept
{
    const auto fn = ResolveNtUserRegisterWindowArrangementCallout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserRegisterWindowMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1032, `sa=0`).
/// @param string [in] Source type `LPCWSTR`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserRegisterWindowMessage` (0x206370), ordinal 1299, source `sdk_header:WinUser.h(RegisterWindowMessageW)`.
using TFnNtUserRegisterWindowMessage = std::uint32_t(CBNT_NTAPI*)(const wchar_t* string);
/// @brief Dynamically resolves `NtUserRegisterWindowMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterWindowMessage, NativeError> ResolveNtUserRegisterWindowMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterWindowMessage>(s_cache, ModuleNames::Win32u, "NtUserRegisterWindowMessage");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserRegisterWindowMessage(const wchar_t* string) noexcept
{
    const auto fn = ResolveNtUserRegisterWindowMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(string);
}

/// @brief Win32k/DXGK system call `NtUserReleaseCapture` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x151E, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserReleaseCapture` (0xA6870), ordinal 1300, source `sdk_header:WinUser.h(ReleaseCapture)`.
using TFnNtUserReleaseCapture = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserReleaseCapture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReleaseCapture, NativeError> ResolveNtUserReleaseCapture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReleaseCapture>(s_cache, ModuleNames::Win32u, "NtUserReleaseCapture");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserReleaseCapture() noexcept
{
    const auto fn = ResolveNtUserReleaseCapture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserReleaseDC` (manual-audited, Build 10.0.26340.10032 ref SSN 0x151F, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserReleaseDC` (0x527D0), ordinal 1301, source `manual_kernel_audit`.
using TFnNtUserReleaseDC = WinBool(CBNT_NTAPI*)(HDC hdc);
/// @brief Dynamically resolves `NtUserReleaseDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReleaseDC, NativeError> ResolveNtUserReleaseDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReleaseDC>(s_cache, ModuleNames::Win32u, "NtUserReleaseDC");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserReleaseDC(HDC hdc) noexcept
{
    const auto fn = ResolveNtUserReleaseDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc);
}

/// @brief Win32k/DXGK system call `NtUserReleaseDwmHitTestWaiters` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1520, `sa=0`).
/// @return `WinBool` (ICF-folded kernel stub returning `1` on Build 10.0.26340.10032).
/// @note Kernel stub: `win32kbase.sys!NtUserReleaseDwmHitTestWaiters` (0x121590), ordinal 1302, source `manual_kernel_audit`.
using TFnNtUserReleaseDwmHitTestWaiters = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserReleaseDwmHitTestWaiters` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReleaseDwmHitTestWaiters, NativeError> ResolveNtUserReleaseDwmHitTestWaiters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReleaseDwmHitTestWaiters>(s_cache, ModuleNames::Win32u, "NtUserReleaseDwmHitTestWaiters");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserReleaseDwmHitTestWaiters() noexcept
{
    const auto fn = ResolveNtUserReleaseDwmHitTestWaiters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteConnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1521, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param optionValue [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteConnect` (0x205C00), ordinal 1303, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteConnect = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, std::uint32_t optionValue, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserRemoteConnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteConnect, NativeError> ResolveNtUserRemoteConnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteConnect>(s_cache, ModuleNames::Win32u, "NtUserRemoteConnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteConnect(const void* inputBuffer, std::uint32_t optionValue, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserRemoteConnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue, parameter);
}

/// @brief Win32k/DXGK system call `NtUserRemoteConnectState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1522, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteConnectState` (0x1DDC90), ordinal 1304, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteConnectState = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteConnectState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteConnectState, NativeError> ResolveNtUserRemoteConnectState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteConnectState>(s_cache, ModuleNames::Win32u, "NtUserRemoteConnectState");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteConnectState() noexcept
{
    const auto fn = ResolveNtUserRemoteConnectState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteConsoleShadowStop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1523, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteConsoleShadowStop` (0x2B24F0), ordinal 1305, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteConsoleShadowStop = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteConsoleShadowStop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteConsoleShadowStop, NativeError> ResolveNtUserRemoteConsoleShadowStop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteConsoleShadowStop>(s_cache, ModuleNames::Win32u, "NtUserRemoteConsoleShadowStop");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteConsoleShadowStop() noexcept
{
    const auto fn = ResolveNtUserRemoteConsoleShadowStop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteDisconnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1524, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteDisconnect` (0x1EC950), ordinal 1306, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteDisconnect = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteDisconnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteDisconnect, NativeError> ResolveNtUserRemoteDisconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteDisconnect>(s_cache, ModuleNames::Win32u, "NtUserRemoteDisconnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteDisconnect() noexcept
{
    const auto fn = ResolveNtUserRemoteDisconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteNotify` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1525, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteNotify` (0x229E40), ordinal 1307, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteNotify = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUserRemoteNotify` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteNotify, NativeError> ResolveNtUserRemoteNotify() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteNotify>(s_cache, ModuleNames::Win32u, "NtUserRemoteNotify");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteNotify(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserRemoteNotify();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRemotePassthruDisable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1526, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemotePassthruDisable` (0x2B2530), ordinal 1308, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemotePassthruDisable = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemotePassthruDisable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemotePassthruDisable, NativeError> ResolveNtUserRemotePassthruDisable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemotePassthruDisable>(s_cache, ModuleNames::Win32u, "NtUserRemotePassthruDisable");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemotePassthruDisable() noexcept
{
    const auto fn = ResolveNtUserRemotePassthruDisable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemotePassthruEnable` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1527, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemotePassthruEnable` (0x2B2570), ordinal 1309, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemotePassthruEnable = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemotePassthruEnable` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemotePassthruEnable, NativeError> ResolveNtUserRemotePassthruEnable() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemotePassthruEnable>(s_cache, ModuleNames::Win32u, "NtUserRemotePassthruEnable");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemotePassthruEnable() noexcept
{
    const auto fn = ResolveNtUserRemotePassthruEnable();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteReconnect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1528, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteReconnect` (0x2B25B0), ordinal 1310, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteReconnect = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUserRemoteReconnect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteReconnect, NativeError> ResolveNtUserRemoteReconnect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteReconnect>(s_cache, ModuleNames::Win32u, "NtUserRemoteReconnect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteReconnect(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserRemoteReconnect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRemoteRedrawRectangle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1529, `sa=0`).
/// @param remoteRedrawRectangleContext [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteRedrawRectangle` (0x2B25F0), ordinal 1311, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteRedrawRectangle = ULongPtr(CBNT_NTAPI*)(
    ULongPtr remoteRedrawRectangleContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserRemoteRedrawRectangle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteRedrawRectangle, NativeError> ResolveNtUserRemoteRedrawRectangle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteRedrawRectangle>(s_cache, ModuleNames::Win32u, "NtUserRemoteRedrawRectangle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteRedrawRectangle(
    ULongPtr remoteRedrawRectangleContext,
    ULongPtr parameter,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserRemoteRedrawRectangle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(remoteRedrawRectangleContext, parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserRemoteRedrawScreen` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152A, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteRedrawScreen` (0x2B26A0), ordinal 1312, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteRedrawScreen = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteRedrawScreen` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteRedrawScreen, NativeError> ResolveNtUserRemoteRedrawScreen() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteRedrawScreen>(s_cache, ModuleNames::Win32u, "NtUserRemoteRedrawScreen");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteRedrawScreen() noexcept
{
    const auto fn = ResolveNtUserRemoteRedrawScreen();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteShadowCleanup` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152B, `sa=0`).
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteShadowCleanup` (0x2B2750), ordinal 1313, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteShadowCleanup = ULongPtr(CBNT_NTAPI*)(const void* source, SizeT length);
/// @brief Dynamically resolves `NtUserRemoteShadowCleanup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteShadowCleanup, NativeError> ResolveNtUserRemoteShadowCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteShadowCleanup>(s_cache, ModuleNames::Win32u, "NtUserRemoteShadowCleanup");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteShadowCleanup(const void* source, SizeT length) noexcept
{
    const auto fn = ResolveNtUserRemoteShadowCleanup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, length);
}

/// @brief Win32k/DXGK system call `NtUserRemoteShadowSetup` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152C, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteShadowSetup` (0x2B27A0), ordinal 1314, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteShadowSetup = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteShadowSetup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteShadowSetup, NativeError> ResolveNtUserRemoteShadowSetup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteShadowSetup>(s_cache, ModuleNames::Win32u, "NtUserRemoteShadowSetup");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteShadowSetup() noexcept
{
    const auto fn = ResolveNtUserRemoteShadowSetup();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteShadowStart` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152D, `sa=0`).
/// @param source [in] Source type `const void*`.
/// @param length [in] Source type `SIZE_T`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteShadowStart` (0x2B27E0), ordinal 1315, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteShadowStart = ULongPtr(CBNT_NTAPI*)(const void* source, SizeT length);
/// @brief Dynamically resolves `NtUserRemoteShadowStart` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteShadowStart, NativeError> ResolveNtUserRemoteShadowStart() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteShadowStart>(s_cache, ModuleNames::Win32u, "NtUserRemoteShadowStart");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteShadowStart(const void* source, SizeT length) noexcept
{
    const auto fn = ResolveNtUserRemoteShadowStart();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(source, length);
}

/// @brief Win32k/DXGK system call `NtUserRemoteShadowStop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152E, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteShadowStop` (0x2B2830), ordinal 1316, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteShadowStop = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteShadowStop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteShadowStop, NativeError> ResolveNtUserRemoteShadowStop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteShadowStop>(s_cache, ModuleNames::Win32u, "NtUserRemoteShadowStop");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteShadowStop() noexcept
{
    const auto fn = ResolveNtUserRemoteShadowStop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteStopScreenUpdates` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x152F, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteStopScreenUpdates` (0x2B2870), ordinal 1317, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteStopScreenUpdates = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoteStopScreenUpdates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteStopScreenUpdates, NativeError> ResolveNtUserRemoteStopScreenUpdates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteStopScreenUpdates>(s_cache, ModuleNames::Win32u, "NtUserRemoteStopScreenUpdates");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteStopScreenUpdates() noexcept
{
    const auto fn = ResolveNtUserRemoteStopScreenUpdates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoteThinwireStats` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1530, `sa=0`).
/// @param outputBuffer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoteThinwireStats` (0x2B28F0), ordinal 1318, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoteThinwireStats = ULongPtr(CBNT_NTAPI*)(void* outputBuffer);
/// @brief Dynamically resolves `NtUserRemoteThinwireStats` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoteThinwireStats, NativeError> ResolveNtUserRemoteThinwireStats() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoteThinwireStats>(s_cache, ModuleNames::Win32u, "NtUserRemoteThinwireStats");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoteThinwireStats(void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserRemoteThinwireStats();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRemoveClipboardFormatListener` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1531, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoveClipboardFormatListener` (0x36180), ordinal 1319, source `sdk_header:WinUser.h(RemoveClipboardFormatListener)`.
using TFnNtUserRemoveClipboardFormatListener = WinBool(CBNT_NTAPI*)(HWND hwnd);
/// @brief Dynamically resolves `NtUserRemoveClipboardFormatListener` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveClipboardFormatListener, NativeError> ResolveNtUserRemoveClipboardFormatListener() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveClipboardFormatListener>(s_cache, ModuleNames::Win32u, "NtUserRemoveClipboardFormatListener");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRemoveClipboardFormatListener(HWND hwnd) noexcept
{
    const auto fn = ResolveNtUserRemoveClipboardFormatListener();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd);
}

/// @brief Win32k/DXGK system call `NtUserRemoveInjectionDevice` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1532, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserRemoveInjectionDevice` (0x1DB860), ordinal 1320, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRemoveInjectionDevice = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserRemoveInjectionDevice` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveInjectionDevice, NativeError> ResolveNtUserRemoveInjectionDevice() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveInjectionDevice>(s_cache, ModuleNames::Win32u, "NtUserRemoveInjectionDevice");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoveInjectionDevice(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserRemoveInjectionDevice();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserRemoveMenu` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10E6, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @param position [in] Source type `UINT`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoveMenu` (0x258CE0), ordinal 1321, source `sdk_header:WinUser.h(RemoveMenu)`.
using TFnNtUserRemoveMenu = WinBool(CBNT_NTAPI*)(HMENU menu, std::uint32_t position, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserRemoveMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveMenu, NativeError> ResolveNtUserRemoveMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveMenu>(s_cache, ModuleNames::Win32u, "NtUserRemoveMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserRemoveMenu(HMENU menu, std::uint32_t position, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserRemoveMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, position, flags);
}

/// @brief Win32k/DXGK system call `NtUserRemoveProp` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1041, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param string [in] Source type `LPCWSTR`.
/// @return `NtHandle`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoveProp` (0x221CE0), ordinal 1322, source `sdk_header:WinUser.h(RemovePropW)`.
using TFnNtUserRemoveProp = NtHandle(CBNT_NTAPI*)(HWND wnd, const wchar_t* string);
/// @brief Dynamically resolves `NtUserRemoveProp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveProp, NativeError> ResolveNtUserRemoveProp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveProp>(s_cache, ModuleNames::Win32u, "NtUserRemoveProp");
}
[[nodiscard]] inline std::expected<NtHandle, NativeError> InvokeNtUserRemoveProp(HWND wnd, const wchar_t* string) noexcept
{
    const auto fn = ResolveNtUserRemoveProp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, string);
}

/// @brief Win32k/DXGK system call `NtUserRemoveQueueCompletion` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1533, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRemoveQueueCompletion` (0x2B2930), ordinal 1323, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRemoveQueueCompletion = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserRemoveQueueCompletion` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveQueueCompletion, NativeError> ResolveNtUserRemoveQueueCompletion() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveQueueCompletion>(s_cache, ModuleNames::Win32u, "NtUserRemoveQueueCompletion");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoveQueueCompletion() noexcept
{
    const auto fn = ResolveNtUserRemoveQueueCompletion();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserRemoveVisualIdentifier` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1534, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserRemoveVisualIdentifier` (0x1DBA20), ordinal 1324, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserRemoveVisualIdentifier = ULongPtr(CBNT_NTAPI*)(NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserRemoveVisualIdentifier` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRemoveVisualIdentifier, NativeError> ResolveNtUserRemoveVisualIdentifier() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRemoveVisualIdentifier>(s_cache, ModuleNames::Win32u, "NtUserRemoveVisualIdentifier");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRemoveVisualIdentifier(NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserRemoveVisualIdentifier();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserReplyMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1535, `sa=0`).
/// @param result [in] Source type `LRESULT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserReplyMessage` (0xDA3D0), ordinal 1325, source `sdk_header:WinUser.h(ReplyMessage)`.
using TFnNtUserReplyMessage = WinBool(CBNT_NTAPI*)(LongPtr result);
/// @brief Dynamically resolves `NtUserReplyMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReplyMessage, NativeError> ResolveNtUserReplyMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReplyMessage>(s_cache, ModuleNames::Win32u, "NtUserReplyMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserReplyMessage(LongPtr result) noexcept
{
    const auto fn = ResolveNtUserReplyMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(result);
}

/// @brief Win32k/DXGK system call `NtUserReportInertia` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1536, `sa=2`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param startInertia [in] Source type `BOOLEAN`.
/// @param windowHandle2 [in,optional] Source type `HWND`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param outputBuffer [in,out,optional] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserReportInertia` (0x16C130), ordinal 1326, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserReportInertia = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    NtBoolean startInertia,
    HWND windowHandle2,
    const void* inputBuffer,
    ULongPtr length,
    void* outputBuffer);
/// @brief Dynamically resolves `NtUserReportInertia` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserReportInertia, NativeError> ResolveNtUserReportInertia() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserReportInertia>(s_cache, ModuleNames::Win32u, "NtUserReportInertia");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserReportInertia(
    HWND windowHandle,
    NtBoolean startInertia,
    HWND windowHandle2,
    const void* inputBuffer,
    ULongPtr length,
    void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserReportInertia();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, startInertia, windowHandle2, inputBuffer, length, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserRequestLowLatencyProfile` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1537, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param llpRequestReasonInternal [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRequestLowLatencyProfile` (0x2B2970), ordinal 1327, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRequestLowLatencyProfile = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer, std::uint32_t llpRequestReasonInternal);
/// @brief Dynamically resolves `NtUserRequestLowLatencyProfile` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRequestLowLatencyProfile, NativeError> ResolveNtUserRequestLowLatencyProfile() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRequestLowLatencyProfile>(s_cache, ModuleNames::Win32u, "NtUserRequestLowLatencyProfile");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRequestLowLatencyProfile(const void* inputBuffer, std::uint32_t llpRequestReasonInternal) noexcept
{
    const auto fn = ResolveNtUserRequestLowLatencyProfile();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, llpRequestReasonInternal);
}

/// @brief Win32k/DXGK system call `NtUserResetDblClk` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1538, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserResetDblClk` (0x2B2BC0), ordinal 1328, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserResetDblClk = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserResetDblClk` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserResetDblClk, NativeError> ResolveNtUserResetDblClk() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserResetDblClk>(s_cache, ModuleNames::Win32u, "NtUserResetDblClk");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserResetDblClk() noexcept
{
    const auto fn = ResolveNtUserResetDblClk();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserResolveDesktopForWOW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1539, `sa=0`).
/// @param outputPointer [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserResolveDesktopForWOW` (0x2B2C10), ordinal 1329, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserResolveDesktopForWOW = ULongPtr(CBNT_NTAPI*)(void* outputPointer);
/// @brief Dynamically resolves `NtUserResolveDesktopForWOW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserResolveDesktopForWOW, NativeError> ResolveNtUserResolveDesktopForWOW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserResolveDesktopForWOW>(s_cache, ModuleNames::Win32u, "NtUserResolveDesktopForWOW");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserResolveDesktopForWOW(void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserResolveDesktopForWOW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserRestoreWindowDpiChanges` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153A, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserRestoreWindowDpiChanges` (0x233840), ordinal 1330, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserRestoreWindowDpiChanges = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserRestoreWindowDpiChanges` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRestoreWindowDpiChanges, NativeError> ResolveNtUserRestoreWindowDpiChanges() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRestoreWindowDpiChanges>(s_cache, ModuleNames::Win32u, "NtUserRestoreWindowDpiChanges");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserRestoreWindowDpiChanges(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserRestoreWindowDpiChanges();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSBGetParms` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1049, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `LONG`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @param scrollInfo [in,out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSBGetParms` (0x224770), ordinal 1331, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSBGetParms = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::int32_t value, ULongPtr flags, void* scrollInfo);
/// @brief Dynamically resolves `NtUserSBGetParms` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSBGetParms, NativeError> ResolveNtUserSBGetParms() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSBGetParms>(s_cache, ModuleNames::Win32u, "NtUserSBGetParms");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSBGetParms(HWND windowHandle, std::int32_t value, ULongPtr flags, void* scrollInfo) noexcept
{
    const auto fn = ResolveNtUserSBGetParms();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value, flags, scrollInfo);
}

/// @brief Win32k/DXGK system call `NtUserScaleSystemMetricForDPIWithoutCache` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153B, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserScaleSystemMetricForDPIWithoutCache` (0x2079C0), ordinal 1332, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserScaleSystemMetricForDPIWithoutCache = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserScaleSystemMetricForDPIWithoutCache` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserScaleSystemMetricForDPIWithoutCache, NativeError> ResolveNtUserScaleSystemMetricForDPIWithoutCache() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserScaleSystemMetricForDPIWithoutCache>(s_cache, ModuleNames::Win32u, "NtUserScaleSystemMetricForDPIWithoutCache");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserScaleSystemMetricForDPIWithoutCache(ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserScaleSystemMetricForDPIWithoutCache();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserScheduleDispatchNotification` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153C, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserScheduleDispatchNotification` (0x188AA0), ordinal 1333, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserScheduleDispatchNotification = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserScheduleDispatchNotification` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserScheduleDispatchNotification, NativeError> ResolveNtUserScheduleDispatchNotification() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserScheduleDispatchNotification>(s_cache, ModuleNames::Win32u, "NtUserScheduleDispatchNotification");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserScheduleDispatchNotification(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserScheduleDispatchNotification();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserScrollDC` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1064, `sa=3`).
/// @param dc [in] Source type `HDC`.
/// @param dx [in] Source type `int`.
/// @param dy [in] Source type `int`.
/// @param scroll [in,optional] Source type `const RECT*`.
/// @param clip [in,optional] Source type `const RECT*`.
/// @param hrgnUpdate [in] Source type `HRGN`.
/// @param update [out,optional] Source type `LPRECT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserScrollDC` (0x1E17C0), ordinal 1334, source `sdk_header:WinUser.h(ScrollDC)`.
using TFnNtUserScrollDC = WinBool(CBNT_NTAPI*)(
    HDC dc,
    std::int32_t dx,
    std::int32_t dy,
    const RECT* scroll,
    const RECT* clip,
    HRGN hrgnUpdate,
    RECT* update);
/// @brief Dynamically resolves `NtUserScrollDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserScrollDC, NativeError> ResolveNtUserScrollDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserScrollDC>(s_cache, ModuleNames::Win32u, "NtUserScrollDC");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserScrollDC(
    HDC dc,
    std::int32_t dx,
    std::int32_t dy,
    const RECT* scroll,
    const RECT* clip,
    HRGN hrgnUpdate,
    RECT* update) noexcept
{
    const auto fn = ResolveNtUserScrollDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dc, dx, dy, scroll, clip, hrgnUpdate, update);
}

/// @brief Win32k/DXGK system call `NtUserScrollWindowEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B0, `sa=4`).
/// @param wnd [in] Source type `HWND`.
/// @param dx [in] Source type `int`.
/// @param dy [in] Source type `int`.
/// @param prcScroll [in,optional] Source type `const RECT*`.
/// @param prcClip [in,optional] Source type `const RECT*`.
/// @param hrgnUpdate [in] Source type `HRGN`.
/// @param prcUpdate [out,optional] Source type `LPRECT`.
/// @param flags [in] Source type `UINT`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserScrollWindowEx` (0x21D1D0), ordinal 1335, source `sdk_header:WinUser.h(ScrollWindowEx)`.
using TFnNtUserScrollWindowEx = std::int32_t(CBNT_NTAPI*)(
    HWND wnd,
    std::int32_t dx,
    std::int32_t dy,
    const RECT* prcScroll,
    const RECT* prcClip,
    HRGN hrgnUpdate,
    RECT* prcUpdate,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserScrollWindowEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserScrollWindowEx, NativeError> ResolveNtUserScrollWindowEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserScrollWindowEx>(s_cache, ModuleNames::Win32u, "NtUserScrollWindowEx");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserScrollWindowEx(
    HWND wnd,
    std::int32_t dx,
    std::int32_t dy,
    const RECT* prcScroll,
    const RECT* prcClip,
    HRGN hrgnUpdate,
    RECT* prcUpdate,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserScrollWindowEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, dx, dy, prcScroll, prcClip, hrgnUpdate, prcUpdate, flags);
}

/// @brief Win32k/DXGK system call `NtUserSelectPalette` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x101B, `sa=0`).
/// @param hdc [in] Source type `HDC`.
/// @param pal [in] Source type `HPALETTE`.
/// @param forceBkgd [in] Source type `BOOL`.
/// @return `HPALETTE`
/// @note Kernel stub: `win32kfull.sys!NtUserSelectPalette` (0x191F60), ordinal 1336, source `sdk_header:WinUser.h(SelectPalette)`.
using TFnNtUserSelectPalette = HPALETTE(CBNT_NTAPI*)(HDC hdc, HPALETTE pal, WinBool forceBkgd);
/// @brief Dynamically resolves `NtUserSelectPalette` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSelectPalette, NativeError> ResolveNtUserSelectPalette() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSelectPalette>(s_cache, ModuleNames::Win32u, "NtUserSelectPalette");
}
[[nodiscard]] inline std::expected<HPALETTE, NativeError> InvokeNtUserSelectPalette(HDC hdc, HPALETTE pal, WinBool forceBkgd) noexcept
{
    const auto fn = ResolveNtUserSelectPalette();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hdc, pal, forceBkgd);
}

/// @brief Win32k/DXGK system call `NtUserSendEventMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @param flags2 [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSendEventMessage` (0x258E20), ordinal 1337, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSendEventMessage = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t flags,
    std::uint32_t flags2,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSendEventMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSendEventMessage, NativeError> ResolveNtUserSendEventMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSendEventMessage>(s_cache, ModuleNames::Win32u, "NtUserSendEventMessage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSendEventMessage(
    HWND windowHandle,
    std::uint32_t flags,
    std::uint32_t flags2,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSendEventMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, flags2, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSendInput` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x107A, `sa=0`).
/// @param inputs [in] Source type `UINT`.
/// @param inputs2 [in] Source type `LPINPUT`.
/// @param size [in] Source type `int`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSendInput` (0x23D890), ordinal 1338, source `sdk_header:WinUser.h(SendInput)`.
using TFnNtUserSendInput = std::uint32_t(CBNT_NTAPI*)(std::uint32_t inputs, void* inputs2, std::int32_t size);
/// @brief Dynamically resolves `NtUserSendInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSendInput, NativeError> ResolveNtUserSendInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSendInput>(s_cache, ModuleNames::Win32u, "NtUserSendInput");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserSendInput(std::uint32_t inputs, void* inputs2, std::int32_t size) noexcept
{
    const auto fn = ResolveNtUserSendInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputs, inputs2, size);
}

/// @brief Win32k/DXGK system call `NtUserSendInteractiveControlHapticsReport` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153E, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSendInteractiveControlHapticsReport` (0x2B2E30), ordinal 1339, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSendInteractiveControlHapticsReport = ULongPtr(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserSendInteractiveControlHapticsReport` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSendInteractiveControlHapticsReport, NativeError> ResolveNtUserSendInteractiveControlHapticsReport() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSendInteractiveControlHapticsReport>(s_cache, ModuleNames::Win32u, "NtUserSendInteractiveControlHapticsReport");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSendInteractiveControlHapticsReport(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserSendInteractiveControlHapticsReport();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserSetActivationFilter` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x153F, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetActivationFilter` (0x210150), ordinal 1340, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetActivationFilter = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetActivationFilter` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetActivationFilter, NativeError> ResolveNtUserSetActivationFilter() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetActivationFilter>(s_cache, ModuleNames::Win32u, "NtUserSetActivationFilter");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetActivationFilter(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetActivationFilter();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetActiveProcessForMonitor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1540, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param monitorHandle [in,optional] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetActiveProcessForMonitor` (0x160190), ordinal 1341, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetActiveProcessForMonitor = WinBool(CBNT_NTAPI*)(std::uint32_t optionValue, NtHandle monitorHandle);
/// @brief Dynamically resolves `NtUserSetActiveProcessForMonitor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetActiveProcessForMonitor, NativeError> ResolveNtUserSetActiveProcessForMonitor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetActiveProcessForMonitor>(s_cache, ModuleNames::Win32u, "NtUserSetActiveProcessForMonitor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetActiveProcessForMonitor(std::uint32_t optionValue, NtHandle monitorHandle) noexcept
{
    const auto fn = ResolveNtUserSetActiveProcessForMonitor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, monitorHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetActiveWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10CD, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserSetActiveWindow` (0x1F6860), ordinal 1342, source `sdk_header:WinUser.h(SetActiveWindow)`.
using TFnNtUserSetActiveWindow = HWND(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserSetActiveWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetActiveWindow, NativeError> ResolveNtUserSetActiveWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetActiveWindow>(s_cache, ModuleNames::Win32u, "NtUserSetActiveWindow");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserSetActiveWindow(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserSetActiveWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserSetAdditionalForegroundBoostProcesses` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1541, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param processHandleCount [in] Source type `ULONG`.
/// @param processHandles [in,optional] Source type `PHANDLE`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserSetAdditionalForegroundBoostProcesses` (0x1DBAB0), ordinal 1343, source `manual_kernel_audit`.
using TFnNtUserSetAdditionalForegroundBoostProcesses = std::uint32_t(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t processHandleCount,
    NtHandle* processHandles);
/// @brief Dynamically resolves `NtUserSetAdditionalForegroundBoostProcesses` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetAdditionalForegroundBoostProcesses, NativeError> ResolveNtUserSetAdditionalForegroundBoostProcesses() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetAdditionalForegroundBoostProcesses>(s_cache, ModuleNames::Win32u, "NtUserSetAdditionalForegroundBoostProcesses");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserSetAdditionalForegroundBoostProcesses(
    HWND windowHandle,
    std::uint32_t processHandleCount,
    NtHandle* processHandles) noexcept
{
    const auto fn = ResolveNtUserSetAdditionalForegroundBoostProcesses();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, processHandleCount, processHandles);
}

/// @brief Win32k/DXGK system call `NtUserSetAdditionalPowerThrottlingProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1542, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetAdditionalPowerThrottlingProcess` (0x2B2EF0), ordinal 1344, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetAdditionalPowerThrottlingProcess = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t inputBufferLength,
    const void* inputBuffer);
/// @brief Dynamically resolves `NtUserSetAdditionalPowerThrottlingProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetAdditionalPowerThrottlingProcess, NativeError> ResolveNtUserSetAdditionalPowerThrottlingProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetAdditionalPowerThrottlingProcess>(s_cache, ModuleNames::Win32u, "NtUserSetAdditionalPowerThrottlingProcess");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetAdditionalPowerThrottlingProcess(
    HWND windowHandle,
    std::uint32_t inputBufferLength,
    const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetAdditionalPowerThrottlingProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBufferLength, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetAppImeLevel` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1543, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetAppImeLevel` (0x2B3120), ordinal 1345, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetAppImeLevel = WinBool(CBNT_NTAPI*)(HWND windowHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserSetAppImeLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetAppImeLevel, NativeError> ResolveNtUserSetAppImeLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetAppImeLevel>(s_cache, ModuleNames::Win32u, "NtUserSetAppImeLevel");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetAppImeLevel(HWND windowHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetAppImeLevel();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetAutoRotation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1544, `sa=0`).
/// @param autoRotation [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetAutoRotation` (0x2B3200), ordinal 1346, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetAutoRotation = WinBool(CBNT_NTAPI*)(ULongPtr autoRotation);
/// @brief Dynamically resolves `NtUserSetAutoRotation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetAutoRotation, NativeError> ResolveNtUserSetAutoRotation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetAutoRotation>(s_cache, ModuleNames::Win32u, "NtUserSetAutoRotation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetAutoRotation(ULongPtr autoRotation) noexcept
{
    const auto fn = ResolveNtUserSetAutoRotation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(autoRotation);
}

/// @brief Win32k/DXGK system call `NtUserSetBridgeWindowChild` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1545, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetBridgeWindowChild` (0x2B3270), ordinal 1347, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetBridgeWindowChild = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserSetBridgeWindowChild` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetBridgeWindowChild, NativeError> ResolveNtUserSetBridgeWindowChild() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetBridgeWindowChild>(s_cache, ModuleNames::Win32u, "NtUserSetBridgeWindowChild");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetBridgeWindowChild(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserSetBridgeWindowChild();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserSetBrokeredForeground` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1546, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetBrokeredForeground` (0x232E40), ordinal 1348, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetBrokeredForeground = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetBrokeredForeground` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetBrokeredForeground, NativeError> ResolveNtUserSetBrokeredForeground() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetBrokeredForeground>(s_cache, ModuleNames::Win32u, "NtUserSetBrokeredForeground");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetBrokeredForeground(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetBrokeredForeground();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetCalibrationData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1547, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param inputBufferLength2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCalibrationData` (0x2B33B0), ordinal 1349, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCalibrationData = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint32_t inputBufferLength,
    const void* inputBuffer,
    ULongPtr inputBufferLength2);
/// @brief Dynamically resolves `NtUserSetCalibrationData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCalibrationData, NativeError> ResolveNtUserSetCalibrationData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCalibrationData>(s_cache, ModuleNames::Win32u, "NtUserSetCalibrationData");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCalibrationData(
    NtHandle objectHandle,
    std::uint32_t inputBufferLength,
    const void* inputBuffer,
    ULongPtr inputBufferLength2) noexcept
{
    const auto fn = ResolveNtUserSetCalibrationData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, inputBufferLength, inputBuffer, inputBufferLength2);
}

/// @brief Win32k/DXGK system call `NtUserSetCancelRotationDelayHintWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1548, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCancelRotationDelayHintWindow` (0x2B36E0), ordinal 1350, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCancelRotationDelayHintWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetCancelRotationDelayHintWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCancelRotationDelayHintWindow, NativeError> ResolveNtUserSetCancelRotationDelayHintWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCancelRotationDelayHintWindow>(s_cache, ModuleNames::Win32u, "NtUserSetCancelRotationDelayHintWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCancelRotationDelayHintWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetCancelRotationDelayHintWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetCapture` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1044, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCapture` (0xA6150), ordinal 1351, source `sdk_header:WinUser.h(SetCapture)`.
using TFnNtUserSetCapture = HWND(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserSetCapture` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCapture, NativeError> ResolveNtUserSetCapture() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCapture>(s_cache, ModuleNames::Win32u, "NtUserSetCapture");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserSetCapture(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserSetCapture();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserSetCaretBlinkTime` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1549, `sa=0`).
/// @param mSeconds [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCaretBlinkTime` (0xD4150), ordinal 1352, source `sdk_header:WinUser.h(SetCaretBlinkTime)`.
using TFnNtUserSetCaretBlinkTime = WinBool(CBNT_NTAPI*)(std::uint32_t mSeconds);
/// @brief Dynamically resolves `NtUserSetCaretBlinkTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCaretBlinkTime, NativeError> ResolveNtUserSetCaretBlinkTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCaretBlinkTime>(s_cache, ModuleNames::Win32u, "NtUserSetCaretBlinkTime");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCaretBlinkTime(std::uint32_t mSeconds) noexcept
{
    const auto fn = ResolveNtUserSetCaretBlinkTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(mSeconds);
}

/// @brief Win32k/DXGK system call `NtUserSetCaretPos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x154A, `sa=0`).
/// @param x [in] Source type `int`.
/// @param y [out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCaretPos` (0x625E0), ordinal 1353, source `sdk_header:WinUser.h(SetCaretPos)`.
using TFnNtUserSetCaretPos = WinBool(CBNT_NTAPI*)(std::int32_t x, void* y);
/// @brief Dynamically resolves `NtUserSetCaretPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCaretPos, NativeError> ResolveNtUserSetCaretPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCaretPos>(s_cache, ModuleNames::Win32u, "NtUserSetCaretPos");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCaretPos(std::int32_t x, void* y) noexcept
{
    const auto fn = ResolveNtUserSetCaretPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x, y);
}

/// @brief Win32k/DXGK system call `NtUserSetChildWindowNoActivate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x154B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetChildWindowNoActivate` (0x22A4F0), ordinal 1354, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetChildWindowNoActivate = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetChildWindowNoActivate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetChildWindowNoActivate, NativeError> ResolveNtUserSetChildWindowNoActivate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetChildWindowNoActivate>(s_cache, ModuleNames::Win32u, "NtUserSetChildWindowNoActivate");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetChildWindowNoActivate(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetChildWindowNoActivate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetClassLong` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10B2, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param index [in] Source type `ULONG_PTR`.
/// @param objectHandle [out] Source type `PHANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetClassLong` (0xCF20), ordinal 1355, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetClassLong = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr index,
    NtHandle* objectHandle,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetClassLong` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetClassLong, NativeError> ResolveNtUserSetClassLong() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetClassLong>(s_cache, ModuleNames::Win32u, "NtUserSetClassLong");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetClassLong(
    HWND windowHandle,
    ULongPtr index,
    NtHandle* objectHandle,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetClassLong();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, index, objectHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetClassLongPtr` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15DB, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param index [in] Source type `int`.
/// @param newLong [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSetClassLongPtr` (0x2B37B0), ordinal 1356, source `sdk_header:WinUser.h(SetClassLongPtrW)`.
using TFnNtUserSetClassLongPtr = ULongPtr(CBNT_NTAPI*)(HWND wnd, std::int32_t index, void* newLong);
/// @brief Dynamically resolves `NtUserSetClassLongPtr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetClassLongPtr, NativeError> ResolveNtUserSetClassLongPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetClassLongPtr>(s_cache, ModuleNames::Win32u, "NtUserSetClassLongPtr");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSetClassLongPtr(HWND wnd, std::int32_t index, void* newLong) noexcept
{
    const auto fn = ResolveNtUserSetClassLongPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, index, newLong);
}

/// @brief Win32k/DXGK system call `NtUserSetClassWord` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x154C, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param index [in] Source type `int`.
/// @param newWord [in] Source type `WORD`.
/// @return `std::uint16_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSetClassWord` (0x2B3A10), ordinal 1357, source `sdk_header:WinUser.h(SetClassWord)`.
using TFnNtUserSetClassWord = std::uint16_t(CBNT_NTAPI*)(HWND wnd, std::int32_t index, std::uint16_t newWord);
/// @brief Dynamically resolves `NtUserSetClassWord` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetClassWord, NativeError> ResolveNtUserSetClassWord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetClassWord>(s_cache, ModuleNames::Win32u, "NtUserSetClassWord");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> InvokeNtUserSetClassWord(HWND wnd, std::int32_t index, std::uint16_t newWord) noexcept
{
    const auto fn = ResolveNtUserSetClassWord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, index, newWord);
}

/// @brief Win32k/DXGK system call `NtUserSetClipboardData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10BE, `sa=0`).
/// @param format [in] Source type `ULONG`.
/// @param mem [in] Source type `HANDLE`.
/// @param handle [out] Source type `PHANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetClipboardData` (0x258FD0), ordinal 1358, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetClipboardData = WinBool(CBNT_NTAPI*)(std::uint32_t format, NtHandle mem, NtHandle* handle);
/// @brief Dynamically resolves `NtUserSetClipboardData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetClipboardData, NativeError> ResolveNtUserSetClipboardData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetClipboardData>(s_cache, ModuleNames::Win32u, "NtUserSetClipboardData");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetClipboardData(std::uint32_t format, NtHandle mem, NtHandle* handle) noexcept
{
    const auto fn = ResolveNtUserSetClipboardData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(format, mem, handle);
}

/// @brief Win32k/DXGK system call `NtUserSetClipboardViewer` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1105, `sa=0`).
/// @param wndNewViewer [in,optional] Source type `HWND`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserSetClipboardViewer` (0x2411D0), ordinal 1359, source `sdk_header:WinUser.h(SetClipboardViewer)`.
using TFnNtUserSetClipboardViewer = HWND(CBNT_NTAPI*)(HWND wndNewViewer);
/// @brief Dynamically resolves `NtUserSetClipboardViewer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetClipboardViewer, NativeError> ResolveNtUserSetClipboardViewer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetClipboardViewer>(s_cache, ModuleNames::Win32u, "NtUserSetClipboardViewer");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserSetClipboardViewer(HWND wndNewViewer) noexcept
{
    const auto fn = ResolveNtUserSetClipboardViewer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndNewViewer);
}

/// @brief Win32k/DXGK system call `NtUserSetCoreWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x154D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowsNetworkingNetworkOperatorsUiccAppKind [in,out,optional] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCoreWindow` (0x2B3A90), ordinal 1360, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCoreWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, void* windowsNetworkingNetworkOperatorsUiccAppKind);
/// @brief Dynamically resolves `NtUserSetCoreWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCoreWindow, NativeError> ResolveNtUserSetCoreWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCoreWindow>(s_cache, ModuleNames::Win32u, "NtUserSetCoreWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCoreWindow(HWND windowHandle, void* windowsNetworkingNetworkOperatorsUiccAppKind) noexcept
{
    const auto fn = ResolveNtUserSetCoreWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowsNetworkingNetworkOperatorsUiccAppKind);
}

/// @brief Win32k/DXGK system call `NtUserSetCoreWindowPartner` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x154E, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in,optional] Source type `ULONG`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCoreWindowPartner` (0x1CBC90), ordinal 1361, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCoreWindowPartner = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t flags, NtHandle objectHandle);
/// @brief Dynamically resolves `NtUserSetCoreWindowPartner` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCoreWindowPartner, NativeError> ResolveNtUserSetCoreWindowPartner() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCoreWindowPartner>(s_cache, ModuleNames::Win32u, "NtUserSetCoreWindowPartner");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCoreWindowPartner(HWND windowHandle, std::uint32_t flags, NtHandle objectHandle) noexcept
{
    const auto fn = ResolveNtUserSetCoreWindowPartner();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, objectHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetCoveredWindowStates` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x154F, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCoveredWindowStates` (0x17B590), ordinal 1362, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCoveredWindowStates = WinBool(CBNT_NTAPI*)(const void* inputBuffer, void* outputBuffer, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSetCoveredWindowStates` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCoveredWindowStates, NativeError> ResolveNtUserSetCoveredWindowStates() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCoveredWindowStates>(s_cache, ModuleNames::Win32u, "NtUserSetCoveredWindowStates");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCoveredWindowStates(const void* inputBuffer, void* outputBuffer, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSetCoveredWindowStates();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, outputBuffer, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSetCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1018, `sa=0`).
/// @param cursor [in,optional] Source type `HCURSOR`.
/// @return `HCURSOR`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCursor` (0x135A0), ordinal 1363, source `sdk_header:WinUser.h(SetCursor)`.
using TFnNtUserSetCursor = HCURSOR(CBNT_NTAPI*)(HCURSOR cursor);
/// @brief Dynamically resolves `NtUserSetCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCursor, NativeError> ResolveNtUserSetCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCursor>(s_cache, ModuleNames::Win32u, "NtUserSetCursor");
}
[[nodiscard]] inline std::expected<HCURSOR, NativeError> InvokeNtUserSetCursor(HCURSOR cursor) noexcept
{
    const auto fn = ResolveNtUserSetCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(cursor);
}

/// @brief Win32k/DXGK system call `NtUserSetCursorIconData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1098, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param cursordata [in,out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCursorIconData` (0x2B3B50), ordinal 1365, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCursorIconData = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* cursordata);
/// @brief Dynamically resolves `NtUserSetCursorIconData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCursorIconData, NativeError> ResolveNtUserSetCursorIconData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCursorIconData>(s_cache, ModuleNames::Win32u, "NtUserSetCursorIconData");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCursorIconData(
    NtHandle objectHandle,
    ULongPtr parameter,
    ULongPtr parameter2,
    void* cursordata) noexcept
{
    const auto fn = ResolveNtUserSetCursorIconData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, parameter, parameter2, cursordata);
}

/// @brief Win32k/DXGK system call `NtUserSetCursorIconDataEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1550, `sa=1`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param cursorIconDataData [in] Source type `ULONG_PTR`.
/// @param cursorIconDataData2 [in] Source type `ULONG_PTR`.
/// @param cursordata [in,out] Source type `PVOID`.
/// @param cursordataLength [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCursorIconDataEx` (0x12F5E0), ordinal 1366, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetCursorIconDataEx = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    ULongPtr cursorIconDataData,
    ULongPtr cursorIconDataData2,
    void* cursordata,
    std::uint32_t cursordataLength);
/// @brief Dynamically resolves `NtUserSetCursorIconDataEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCursorIconDataEx, NativeError> ResolveNtUserSetCursorIconDataEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCursorIconDataEx>(s_cache, ModuleNames::Win32u, "NtUserSetCursorIconDataEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCursorIconDataEx(
    NtHandle objectHandle,
    ULongPtr cursorIconDataData,
    ULongPtr cursorIconDataData2,
    void* cursordata,
    std::uint32_t cursordataLength) noexcept
{
    const auto fn = ResolveNtUserSetCursorIconDataEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, cursorIconDataData, cursorIconDataData2, cursordata, cursordataLength);
}

/// @brief Win32k/DXGK system call `NtUserSetCursorPos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1551, `sa=0`).
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetCursorPos` (0xD4220), ordinal 1367, source `sdk_header:WinUser.h(SetCursorPos)`.
using TFnNtUserSetCursorPos = WinBool(CBNT_NTAPI*)(std::int32_t x, std::int32_t y);
/// @brief Dynamically resolves `NtUserSetCursorPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCursorPos, NativeError> ResolveNtUserSetCursorPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCursorPos>(s_cache, ModuleNames::Win32u, "NtUserSetCursorPos");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetCursorPos(std::int32_t x, std::int32_t y) noexcept
{
    const auto fn = ResolveNtUserSetCursorPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(x, y);
}

/// @brief Win32k/DXGK system call `NtUserSetDesktopColorTransform` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1552, `sa=0`).
/// @param desktopHandle [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDesktopColorTransform` (0x2B3B70), ordinal 1368, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetDesktopColorTransform = WinBool(CBNT_NTAPI*)(const void* desktopHandle);
/// @brief Dynamically resolves `NtUserSetDesktopColorTransform` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDesktopColorTransform, NativeError> ResolveNtUserSetDesktopColorTransform() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDesktopColorTransform>(s_cache, ModuleNames::Win32u, "NtUserSetDesktopColorTransform");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDesktopColorTransform(const void* desktopHandle) noexcept
{
    const auto fn = ResolveNtUserSetDesktopColorTransform();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktopHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetDesktopVisualInputSink` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1553, `sa=0`).
/// @param desktopHandle [in,out,optional] Source type `PVOID`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetDesktopVisualInputSink` (0x1DBDB0), ordinal 1369, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetDesktopVisualInputSink = WinBool(CBNT_NTAPI*)(void* desktopHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserSetDesktopVisualInputSink` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDesktopVisualInputSink, NativeError> ResolveNtUserSetDesktopVisualInputSink() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDesktopVisualInputSink>(s_cache, ModuleNames::Win32u, "NtUserSetDesktopVisualInputSink");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDesktopVisualInputSink(void* desktopHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetDesktopVisualInputSink();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktopHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetDialogControlDpiChangeBehavior` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1554, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param mask [in] Source type `DIALOG_CONTROL_DPI_CHANGE_BEHAVIORS`.
/// @param values [in] Source type `DIALOG_CONTROL_DPI_CHANGE_BEHAVIORS`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDialogControlDpiChangeBehavior` (0x2B3C50), ordinal 1370, source `sdk_header:WinUser.h(SetDialogControlDpiChangeBehavior)`.
using TFnNtUserSetDialogControlDpiChangeBehavior = WinBool(CBNT_NTAPI*)(HWND wnd, std::uint32_t mask, std::uint32_t values);
/// @brief Dynamically resolves `NtUserSetDialogControlDpiChangeBehavior` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDialogControlDpiChangeBehavior, NativeError> ResolveNtUserSetDialogControlDpiChangeBehavior() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDialogControlDpiChangeBehavior>(s_cache, ModuleNames::Win32u, "NtUserSetDialogControlDpiChangeBehavior");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDialogControlDpiChangeBehavior(HWND wnd, std::uint32_t mask, std::uint32_t values) noexcept
{
    const auto fn = ResolveNtUserSetDialogControlDpiChangeBehavior();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, mask, values);
}

/// @brief Win32k/DXGK system call `NtUserSetDialogPointer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1555, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param x [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDialogPointer` (0x2B3D50), ordinal 1371, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetDialogPointer = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr x);
/// @brief Dynamically resolves `NtUserSetDialogPointer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDialogPointer, NativeError> ResolveNtUserSetDialogPointer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDialogPointer>(s_cache, ModuleNames::Win32u, "NtUserSetDialogPointer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDialogPointer(HWND windowHandle, ULongPtr x) noexcept
{
    const auto fn = ResolveNtUserSetDialogPointer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, x);
}

/// @brief Win32k/DXGK system call `NtUserSetDialogSystemMenu` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1556, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDialogSystemMenu` (0x2B3DF0), ordinal 1372, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetDialogSystemMenu = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetDialogSystemMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDialogSystemMenu, NativeError> ResolveNtUserSetDialogSystemMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDialogSystemMenu>(s_cache, ModuleNames::Win32u, "NtUserSetDialogSystemMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDialogSystemMenu(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetDialogSystemMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetDisplayAutoRotationPreferences` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1557, `sa=0`).
/// @param orientation [in] Source type `ORIENTATION_PREFERENCE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDisplayAutoRotationPreferences` (0x2437D0), ordinal 1373, source `sdk_header:WinUser.h(SetDisplayAutoRotationPreferences)`.
using TFnNtUserSetDisplayAutoRotationPreferences = WinBool(CBNT_NTAPI*)(std::uint32_t orientation);
/// @brief Dynamically resolves `NtUserSetDisplayAutoRotationPreferences` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDisplayAutoRotationPreferences, NativeError> ResolveNtUserSetDisplayAutoRotationPreferences() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDisplayAutoRotationPreferences>(s_cache, ModuleNames::Win32u, "NtUserSetDisplayAutoRotationPreferences");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDisplayAutoRotationPreferences(std::uint32_t orientation) noexcept
{
    const auto fn = ResolveNtUserSetDisplayAutoRotationPreferences();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(orientation);
}

/// @brief Win32k/DXGK system call `NtUserSetDisplayConfig` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1558, `sa=1`).
/// @param numPathArrayElements [in] Source type `UINT32`.
/// @param pathArray [in] Source type `DISPLAYCONFIG_PATH_INFO*`.
/// @param numModeInfoArrayElements [in] Source type `UINT32`.
/// @param modeInfoArray [in,optional] Source type `DISPLAYCONFIG_MODE_INFO*`.
/// @param flags [in] Source type `UINT32`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserSetDisplayConfig` (0x1DBE80), ordinal 1374, source `sdk_header:WinUser.h(SetDisplayConfig)`.
using TFnNtUserSetDisplayConfig = std::int32_t(CBNT_NTAPI*)(
    std::uint32_t numPathArrayElements,
    void* pathArray,
    std::uint32_t numModeInfoArrayElements,
    void* modeInfoArray,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetDisplayConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDisplayConfig, NativeError> ResolveNtUserSetDisplayConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDisplayConfig>(s_cache, ModuleNames::Win32u, "NtUserSetDisplayConfig");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserSetDisplayConfig(
    std::uint32_t numPathArrayElements,
    void* pathArray,
    std::uint32_t numModeInfoArrayElements,
    void* modeInfoArray,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetDisplayConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(numPathArrayElements, pathArray, numModeInfoArrayElements, modeInfoArray, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetDisplayMapping` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1559, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param monitorHandle [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDisplayMapping` (0x2B3E90), ordinal 1375, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetDisplayMapping = WinBool(CBNT_NTAPI*)(NtHandle objectHandle, NtHandle monitorHandle);
/// @brief Dynamically resolves `NtUserSetDisplayMapping` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDisplayMapping, NativeError> ResolveNtUserSetDisplayMapping() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDisplayMapping>(s_cache, ModuleNames::Win32u, "NtUserSetDisplayMapping");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDisplayMapping(NtHandle objectHandle, NtHandle monitorHandle) noexcept
{
    const auto fn = ResolveNtUserSetDisplayMapping();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, monitorHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetDoubleClickTime` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x155A, `sa=0`).
/// @param doubleClickTime [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDoubleClickTime` (0x2B4080), ordinal 1376, source `sdk_header:WinUser.h(SetDoubleClickTime)`.
using TFnNtUserSetDoubleClickTime = WinBool(CBNT_NTAPI*)(std::uint32_t doubleClickTime);
/// @brief Dynamically resolves `NtUserSetDoubleClickTime` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDoubleClickTime, NativeError> ResolveNtUserSetDoubleClickTime() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDoubleClickTime>(s_cache, ModuleNames::Win32u, "NtUserSetDoubleClickTime");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDoubleClickTime(std::uint32_t doubleClickTime) noexcept
{
    const auto fn = ResolveNtUserSetDoubleClickTime();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(doubleClickTime);
}

/// @brief Win32k/DXGK system call `NtUserSetDpiForWindow` (manual-audited, Build 10.0.26340.10032 ref SSN 0x155B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param dpi [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetDpiForWindow` (0x2B40C0), ordinal 1377, source `manual_kernel_audit`.
using TFnNtUserSetDpiForWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t dpi);
/// @brief Dynamically resolves `NtUserSetDpiForWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetDpiForWindow, NativeError> ResolveNtUserSetDpiForWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetDpiForWindow>(s_cache, ModuleNames::Win32u, "NtUserSetDpiForWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetDpiForWindow(HWND windowHandle, std::uint32_t dpi) noexcept
{
    const auto fn = ResolveNtUserSetDpiForWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, dpi);
}

/// @brief Win32k/DXGK system call `NtUserSetFeatureReportResponse` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x155C, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param source [in] Source type `const void*`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetFeatureReportResponse` (0x1DC5A0), ordinal 1379, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetFeatureReportResponse = WinBool(CBNT_NTAPI*)(NtHandle objectHandle, const void* source, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserSetFeatureReportResponse` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetFeatureReportResponse, NativeError> ResolveNtUserSetFeatureReportResponse() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetFeatureReportResponse>(s_cache, ModuleNames::Win32u, "NtUserSetFeatureReportResponse");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetFeatureReportResponse(NtHandle objectHandle, const void* source, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserSetFeatureReportResponse();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, source, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserSetFocus` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x104C, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserSetFocus` (0x213D0), ordinal 1380, source `sdk_header:WinUser.h(SetFocus)`.
using TFnNtUserSetFocus = HWND(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserSetFocus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetFocus, NativeError> ResolveNtUserSetFocus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetFocus>(s_cache, ModuleNames::Win32u, "NtUserSetFocus");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserSetFocus(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserSetFocus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserSetForegroundRedirectionForActivationObject` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x155D, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBuffer2 [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetForegroundRedirectionForActivationObject` (0x1DCAB0), ordinal 1381, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetForegroundRedirectionForActivationObject = WinBool(CBNT_NTAPI*)(const void* inputBuffer, const void* inputBuffer2);
/// @brief Dynamically resolves `NtUserSetForegroundRedirectionForActivationObject` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetForegroundRedirectionForActivationObject, NativeError> ResolveNtUserSetForegroundRedirectionForActivationObject() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetForegroundRedirectionForActivationObject>(s_cache, ModuleNames::Win32u, "NtUserSetForegroundRedirectionForActivationObject");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetForegroundRedirectionForActivationObject(const void* inputBuffer, const void* inputBuffer2) noexcept
{
    const auto fn = ResolveNtUserSetForegroundRedirectionForActivationObject();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, inputBuffer2);
}

/// @brief Win32k/DXGK system call `NtUserSetForegroundWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x155E, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetForegroundWindow` (0x2B4160), ordinal 1382, source `sdk_header:WinUser.h(SetForegroundWindow)`.
using TFnNtUserSetForegroundWindow = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserSetForegroundWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetForegroundWindow, NativeError> ResolveNtUserSetForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetForegroundWindow>(s_cache, ModuleNames::Win32u, "NtUserSetForegroundWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetForegroundWindow(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserSetForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserSetForegroundWindowForApplication` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x155F, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetForegroundWindowForApplication` (0x2B4200), ordinal 1383, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetForegroundWindowForApplication = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetForegroundWindowForApplication` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetForegroundWindowForApplication, NativeError> ResolveNtUserSetForegroundWindowForApplication() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetForegroundWindowForApplication>(s_cache, ModuleNames::Win32u, "NtUserSetForegroundWindowForApplication");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetForegroundWindowForApplication(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetForegroundWindowForApplication();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetFullscreenMagnifierOffsetsDWMUpdated` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1560, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetFullscreenMagnifierOffsetsDWMUpdated` (0x2B42C0), ordinal 1384, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetFullscreenMagnifierOffsetsDWMUpdated = WinBool(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserSetFullscreenMagnifierOffsetsDWMUpdated` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetFullscreenMagnifierOffsetsDWMUpdated, NativeError> ResolveNtUserSetFullscreenMagnifierOffsetsDWMUpdated() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetFullscreenMagnifierOffsetsDWMUpdated>(s_cache, ModuleNames::Win32u, "NtUserSetFullscreenMagnifierOffsetsDWMUpdated");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserSetFullscreenMagnifierOffsetsDWMUpdated();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserSetGUISystemInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1561, `sa=0`).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param copilotKeyRemap [in,out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetGUISystemInformation` (0x2B4340), ordinal 1385, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetGUISystemInformation = WinBool(CBNT_NTAPI*)(ULongPtr enabled, void* copilotKeyRemap, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetGUISystemInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetGUISystemInformation, NativeError> ResolveNtUserSetGUISystemInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetGUISystemInformation>(s_cache, ModuleNames::Win32u, "NtUserSetGUISystemInformation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetGUISystemInformation(ULongPtr enabled, void* copilotKeyRemap, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetGUISystemInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, copilotKeyRemap, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetGestureConfig` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1562, `sa=1`).
/// @param hwnd [in] Source type `HWND`.
/// @param reserved [in] Source type `DWORD`.
/// @param iDs [in] Source type `UINT`.
/// @param gestureConfig [in] Source type `PVOID`.
/// @param size [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetGestureConfig` (0x2B43E0), ordinal 1386, source `sdk_header:WinUser.h(SetGestureConfig)`.
using TFnNtUserSetGestureConfig = WinBool(CBNT_NTAPI*)(
    HWND hwnd,
    std::uint32_t reserved,
    std::uint32_t iDs,
    void* gestureConfig,
    std::uint32_t size);
/// @brief Dynamically resolves `NtUserSetGestureConfig` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetGestureConfig, NativeError> ResolveNtUserSetGestureConfig() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetGestureConfig>(s_cache, ModuleNames::Win32u, "NtUserSetGestureConfig");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetGestureConfig(
    HWND hwnd,
    std::uint32_t reserved,
    std::uint32_t iDs,
    void* gestureConfig,
    std::uint32_t size) noexcept
{
    const auto fn = ResolveNtUserSetGestureConfig();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, reserved, iDs, gestureConfig, size);
}

/// @brief Win32k/DXGK system call `NtUserSetImeHotKey` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1563, `sa=1`).
/// @param value [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param value3 [in] Source type `ULONG`.
/// @param keyboardLayout [in] Source type `HKL`.
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetImeHotKey` (0x1E54C0), ordinal 1387, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetImeHotKey = WinBool(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    HKL keyboardLayout,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetImeHotKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetImeHotKey, NativeError> ResolveNtUserSetImeHotKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetImeHotKey>(s_cache, ModuleNames::Win32u, "NtUserSetImeHotKey");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetImeHotKey(
    std::uint32_t value,
    std::uint32_t value2,
    std::uint32_t value3,
    HKL keyboardLayout,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetImeHotKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, value2, value3, keyboardLayout, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetImeInfoEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1564, `sa=0`).
/// @param inputBuffer [in] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetImeInfoEx` (0x2B4590), ordinal 1388, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetImeInfoEx = WinBool(CBNT_NTAPI*)(void* inputBuffer);
/// @brief Dynamically resolves `NtUserSetImeInfoEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetImeInfoEx, NativeError> ResolveNtUserSetImeInfoEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetImeInfoEx>(s_cache, ModuleNames::Win32u, "NtUserSetImeInfoEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetImeInfoEx(void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetImeInfoEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetImeOwnerWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1565, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetImeOwnerWindow` (0x5FA90), ordinal 1389, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetImeOwnerWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserSetImeOwnerWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetImeOwnerWindow, NativeError> ResolveNtUserSetImeOwnerWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetImeOwnerWindow>(s_cache, ModuleNames::Win32u, "NtUserSetImeOwnerWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetImeOwnerWindow(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserSetImeOwnerWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserSetInformationThread` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10CE, `sa=0`).
/// @param threadHandle [in] Source type `HANDLE`.
/// @param operationClass [in] Source type `ULONG`.
/// @param outputBuffer [out] Source type `PVOID`.
/// @param outputBufferLength [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetInformationThread` (0x38620), ordinal 1390, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetInformationThread = WinBool(CBNT_NTAPI*)(
    NtHandle threadHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength);
/// @brief Dynamically resolves `NtUserSetInformationThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetInformationThread, NativeError> ResolveNtUserSetInformationThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetInformationThread>(s_cache, ModuleNames::Win32u, "NtUserSetInformationThread");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetInformationThread(
    NtHandle threadHandle,
    std::uint32_t operationClass,
    void* outputBuffer,
    std::uint32_t outputBufferLength) noexcept
{
    const auto fn = ResolveNtUserSetInformationThread();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadHandle, operationClass, outputBuffer, outputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserSetInputServiceState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1566, `sa=0`).
/// @param inputBuffer [in,optional] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetInputServiceState` (0xB0070), ordinal 1391, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetInputServiceState = WinBool(CBNT_NTAPI*)(void* inputBuffer, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserSetInputServiceState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetInputServiceState, NativeError> ResolveNtUserSetInputServiceState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetInputServiceState>(s_cache, ModuleNames::Win32u, "NtUserSetInputServiceState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetInputServiceState(void* inputBuffer, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserSetInputServiceState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserSetInteractiveControlFocus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1567, `sa=0`).
/// @param value [in] Source type `ULONG`.
/// @param interactivectrlPromotionType [in] Source type `ULONG`.
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetInteractiveControlFocus` (0x2B46C0), ordinal 1392, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetInteractiveControlFocus = WinBool(CBNT_NTAPI*)(
    std::uint32_t value,
    std::uint32_t interactivectrlPromotionType,
    HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetInteractiveControlFocus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetInteractiveControlFocus, NativeError> ResolveNtUserSetInteractiveControlFocus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetInteractiveControlFocus>(s_cache, ModuleNames::Win32u, "NtUserSetInteractiveControlFocus");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetInteractiveControlFocus(
    std::uint32_t value,
    std::uint32_t interactivectrlPromotionType,
    HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetInteractiveControlFocus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, interactivectrlPromotionType, windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetInteractiveCtrlRotationAngle` (manual-audited, Build 10.0.26340.10032 ref SSN 0x1568, `sa=1`).
/// @param deviceId [in] Source type `ULONG`.
/// @param componentId [in] Source type `ULONG`.
/// @param hapticsMode [in] Source type `ULONG`.
/// @param resolution [in] Source type `ULONG`.
/// @param reserved [reserved,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetInteractiveCtrlRotationAngle` (0x2B47D0), ordinal 1393, source `manual_kernel_audit`.
using TFnNtUserSetInteractiveCtrlRotationAngle = WinBool(CBNT_NTAPI*)(
    std::uint32_t deviceId,
    std::uint32_t componentId,
    std::uint32_t hapticsMode,
    std::uint32_t resolution,
    ULongPtr reserved);
/// @brief Dynamically resolves `NtUserSetInteractiveCtrlRotationAngle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetInteractiveCtrlRotationAngle, NativeError> ResolveNtUserSetInteractiveCtrlRotationAngle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetInteractiveCtrlRotationAngle>(s_cache, ModuleNames::Win32u, "NtUserSetInteractiveCtrlRotationAngle");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetInteractiveCtrlRotationAngle(
    std::uint32_t deviceId,
    std::uint32_t componentId,
    std::uint32_t hapticsMode,
    std::uint32_t resolution,
    ULongPtr reserved) noexcept
{
    const auto fn = ResolveNtUserSetInteractiveCtrlRotationAngle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(deviceId, componentId, hapticsMode, resolution, reserved);
}

/// @brief Win32k/DXGK system call `NtUserSetInternalWindowPos` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1569, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @param internalWindowPosData [in] Source type `ULONG_PTR`.
/// @param internalWindowPosData2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetInternalWindowPos` (0x2B4860), ordinal 1394, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetInternalWindowPos = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t flags,
    ULongPtr internalWindowPosData,
    ULongPtr internalWindowPosData2);
/// @brief Dynamically resolves `NtUserSetInternalWindowPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetInternalWindowPos, NativeError> ResolveNtUserSetInternalWindowPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetInternalWindowPos>(s_cache, ModuleNames::Win32u, "NtUserSetInternalWindowPos");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetInternalWindowPos(
    HWND windowHandle,
    std::uint32_t flags,
    ULongPtr internalWindowPosData,
    ULongPtr internalWindowPosData2) noexcept
{
    const auto fn = ResolveNtUserSetInternalWindowPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags, internalWindowPosData, internalWindowPosData2);
}

/// @brief Win32k/DXGK system call `NtUserSetJobUILimits` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x156A, `sa=0`).
/// @param jobHandle [in] Source type `HANDLE`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetJobUILimits` (0x2B49A0), ordinal 1395, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetJobUILimits = WinBool(CBNT_NTAPI*)(NtHandle jobHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetJobUILimits` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetJobUILimits, NativeError> ResolveNtUserSetJobUILimits() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetJobUILimits>(s_cache, ModuleNames::Win32u, "NtUserSetJobUILimits");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetJobUILimits(NtHandle jobHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetJobUILimits();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(jobHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetKeyboardState` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10DC, `sa=0`).
/// @param keyState [in] Source type `LPBYTE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetKeyboardState` (0x191600), ordinal 1396, source `sdk_header:WinUser.h(SetKeyboardState)`.
using TFnNtUserSetKeyboardState = WinBool(CBNT_NTAPI*)(std::uint8_t* keyState);
/// @brief Dynamically resolves `NtUserSetKeyboardState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetKeyboardState, NativeError> ResolveNtUserSetKeyboardState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetKeyboardState>(s_cache, ModuleNames::Win32u, "NtUserSetKeyboardState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetKeyboardState(std::uint8_t* keyState) noexcept
{
    const auto fn = ResolveNtUserSetKeyboardState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(keyState);
}

/// @brief Win32k/DXGK system call `NtUserSetLayeredWindowAttributes` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x156B, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param crKey [in] Source type `COLORREF`.
/// @param alpha [in] Source type `BYTE`.
/// @param flags [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetLayeredWindowAttributes` (0x11FA0), ordinal 1397, source `sdk_header:WinUser.h(SetLayeredWindowAttributes)`.
using TFnNtUserSetLayeredWindowAttributes = WinBool(CBNT_NTAPI*)(HWND hwnd, std::uint32_t crKey, std::uint8_t alpha, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetLayeredWindowAttributes` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetLayeredWindowAttributes, NativeError> ResolveNtUserSetLayeredWindowAttributes() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetLayeredWindowAttributes>(s_cache, ModuleNames::Win32u, "NtUserSetLayeredWindowAttributes");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetLayeredWindowAttributes(HWND hwnd, std::uint32_t crKey, std::uint8_t alpha, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetLayeredWindowAttributes();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, crKey, alpha, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated` (manual-audited, Build 10.0.26340.10032 ref SSN 0x156C, `sa=0`).
/// @param offsets [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated` (0x1D1E60), ordinal 1398, source `manual_kernel_audit`.
using TFnNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated = WinBool(CBNT_NTAPI*)(const void* offsets);
/// @brief Dynamically resolves `NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated, NativeError> ResolveNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated>(s_cache, ModuleNames::Win32u, "NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated(const void* offsets) noexcept
{
    const auto fn = ResolveNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(offsets);
}

/// @brief Win32k/DXGK system call `NtUserSetManipulationInputTarget` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x156D, `sa=2`).
/// @param value [in] Source type `ULONG`.
/// @param objectHandle [in] Source type `HANDLE`.
/// @param optionValue [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param telemetryPointerFrameTimes [in,out] Source type `PVOID`.
/// @param count [in] Source type `LONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetManipulationInputTarget` (0xAAC0), ordinal 1399, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetManipulationInputTarget = WinBool(CBNT_NTAPI*)(
    std::uint32_t value,
    NtHandle objectHandle,
    std::uint32_t optionValue,
    const void* inputBuffer,
    void* telemetryPointerFrameTimes,
    std::int32_t count);
/// @brief Dynamically resolves `NtUserSetManipulationInputTarget` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetManipulationInputTarget, NativeError> ResolveNtUserSetManipulationInputTarget() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetManipulationInputTarget>(s_cache, ModuleNames::Win32u, "NtUserSetManipulationInputTarget");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetManipulationInputTarget(
    std::uint32_t value,
    NtHandle objectHandle,
    std::uint32_t optionValue,
    const void* inputBuffer,
    void* telemetryPointerFrameTimes,
    std::int32_t count) noexcept
{
    const auto fn = ResolveNtUserSetManipulationInputTarget();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(value, objectHandle, optionValue, inputBuffer, telemetryPointerFrameTimes, count);
}

/// @brief Win32k/DXGK system call `NtUserSetMaxTouchpadSensitivity` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x156E, `sa=0`).
/// @param maxSensitivity [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMaxTouchpadSensitivity` (0x2B4AC0), ordinal 1400, source `sdk_header:WinUser.h(SetMaxTouchpadSensitivity)`.
using TFnNtUserSetMaxTouchpadSensitivity = WinBool(CBNT_NTAPI*)(WinBool maxSensitivity);
/// @brief Dynamically resolves `NtUserSetMaxTouchpadSensitivity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMaxTouchpadSensitivity, NativeError> ResolveNtUserSetMaxTouchpadSensitivity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMaxTouchpadSensitivity>(s_cache, ModuleNames::Win32u, "NtUserSetMaxTouchpadSensitivity");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMaxTouchpadSensitivity(WinBool maxSensitivity) noexcept
{
    const auto fn = ResolveNtUserSetMaxTouchpadSensitivity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(maxSensitivity);
}

/// @brief Win32k/DXGK system call `NtUserSetMenu` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x156F, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param menuHandle [in,optional] Source type `HMENU`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMenu` (0x259680), ordinal 1401, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetMenu = WinBool(CBNT_NTAPI*)(HWND windowHandle, HMENU menuHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMenu, NativeError> ResolveNtUserSetMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMenu>(s_cache, ModuleNames::Win32u, "NtUserSetMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMenu(HWND windowHandle, HMENU menuHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, menuHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetMenuContextHelpId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1570, `sa=0`).
/// @param menuHandle [in] Source type `HMENU`.
/// @param contextHelpId [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMenuContextHelpId` (0x2B4B50), ordinal 1402, source `sdk_header:WinUser.h(SetMenuContextHelpId)`.
using TFnNtUserSetMenuContextHelpId = WinBool(CBNT_NTAPI*)(HMENU menuHandle, std::uint32_t contextHelpId);
/// @brief Dynamically resolves `NtUserSetMenuContextHelpId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMenuContextHelpId, NativeError> ResolveNtUserSetMenuContextHelpId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMenuContextHelpId>(s_cache, ModuleNames::Win32u, "NtUserSetMenuContextHelpId");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMenuContextHelpId(HMENU menuHandle, std::uint32_t contextHelpId) noexcept
{
    const auto fn = ResolveNtUserSetMenuContextHelpId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menuHandle, contextHelpId);
}

/// @brief Win32k/DXGK system call `NtUserSetMenuDefaultItem` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10EE, `sa=0`).
/// @param menu [in] Source type `HMENU`.
/// @param item [in] Source type `UINT`.
/// @param byPos [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMenuDefaultItem` (0x259810), ordinal 1403, source `sdk_header:WinUser.h(SetMenuDefaultItem)`.
using TFnNtUserSetMenuDefaultItem = WinBool(CBNT_NTAPI*)(HMENU menu, std::uint32_t item, std::uint32_t byPos);
/// @brief Dynamically resolves `NtUserSetMenuDefaultItem` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMenuDefaultItem, NativeError> ResolveNtUserSetMenuDefaultItem() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMenuDefaultItem>(s_cache, ModuleNames::Win32u, "NtUserSetMenuDefaultItem");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMenuDefaultItem(HMENU menu, std::uint32_t item, std::uint32_t byPos) noexcept
{
    const auto fn = ResolveNtUserSetMenuDefaultItem();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, item, byPos);
}

/// @brief Win32k/DXGK system call `NtUserSetMenuFlagRtoL` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1571, `sa=0`).
/// @param menuHandle [in] Source type `HMENU`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMenuFlagRtoL` (0x259920), ordinal 1404, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetMenuFlagRtoL = WinBool(CBNT_NTAPI*)(HMENU menuHandle);
/// @brief Dynamically resolves `NtUserSetMenuFlagRtoL` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMenuFlagRtoL, NativeError> ResolveNtUserSetMenuFlagRtoL() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMenuFlagRtoL>(s_cache, ModuleNames::Win32u, "NtUserSetMenuFlagRtoL");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMenuFlagRtoL(HMENU menuHandle) noexcept
{
    const auto fn = ResolveNtUserSetMenuFlagRtoL();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menuHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetMessageExtraInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1572, `sa=0`).
/// @param lParam [in] Source type `LPARAM`.
/// @return `LongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMessageExtraInfo` (0x213EA0), ordinal 1405, source `sdk_header:WinUser.h(SetMessageExtraInfo)`.
using TFnNtUserSetMessageExtraInfo = LongPtr(CBNT_NTAPI*)(LongPtr lParam);
/// @brief Dynamically resolves `NtUserSetMessageExtraInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMessageExtraInfo, NativeError> ResolveNtUserSetMessageExtraInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMessageExtraInfo>(s_cache, ModuleNames::Win32u, "NtUserSetMessageExtraInfo");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtUserSetMessageExtraInfo(LongPtr lParam) noexcept
{
    const auto fn = ResolveNtUserSetMessageExtraInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(lParam);
}

/// @brief Win32k/DXGK system call `NtUserSetMirrorRendering` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1573, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMirrorRendering` (0x2B4C60), ordinal 1406, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetMirrorRendering = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSetMirrorRendering` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMirrorRendering, NativeError> ResolveNtUserSetMirrorRendering() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMirrorRendering>(s_cache, ModuleNames::Win32u, "NtUserSetMirrorRendering");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMirrorRendering(HWND windowHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSetMirrorRendering();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSetModernAppWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1574, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetModernAppWindow` (0x2B4D30), ordinal 1407, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetModernAppWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2);
/// @brief Dynamically resolves `NtUserSetModernAppWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetModernAppWindow, NativeError> ResolveNtUserSetModernAppWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetModernAppWindow>(s_cache, ModuleNames::Win32u, "NtUserSetModernAppWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetModernAppWindow(HWND windowHandle, HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserSetModernAppWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserSetMonitorWorkArea` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1575, `sa=0`).
/// @param unusedParam1 [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32k.sys!NtUserSetMonitorWorkArea` (0x25E98), ordinal 1408, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserSetMonitorWorkArea = WinBool(CBNT_NTAPI*)(ULongPtr unusedParam1, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtUserSetMonitorWorkArea` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMonitorWorkArea, NativeError> ResolveNtUserSetMonitorWorkArea() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMonitorWorkArea>(s_cache, ModuleNames::Win32u, "NtUserSetMonitorWorkArea");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMonitorWorkArea(ULongPtr unusedParam1, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtUserSetMonitorWorkArea();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(unusedParam1, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtUserSetMsgBox` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1576, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetMsgBox` (0x22B610), ordinal 1409, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetMsgBox = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetMsgBox` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetMsgBox, NativeError> ResolveNtUserSetMsgBox() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetMsgBox>(s_cache, ModuleNames::Win32u, "NtUserSetMsgBox");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetMsgBox(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetMsgBox();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetObjectInformation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1577, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputPointer [in,out] Source type `PVOID*`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetObjectInformation` (0x2B4DD0), ordinal 1410, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetObjectInformation = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    void** outputPointer,
    const void* inputBuffer,
    std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserSetObjectInformation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetObjectInformation, NativeError> ResolveNtUserSetObjectInformation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetObjectInformation>(s_cache, ModuleNames::Win32u, "NtUserSetObjectInformation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetObjectInformation(
    NtHandle objectHandle,
    void** outputPointer,
    const void* inputBuffer,
    std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserSetObjectInformation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputPointer, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserSetParent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1070, `sa=0`).
/// @param wndChild [in] Source type `HWND`.
/// @param wndNewParent [in,optional] Source type `HWND`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserSetParent` (0x1C95F0), ordinal 1411, source `sdk_header:WinUser.h(SetParent)`.
using TFnNtUserSetParent = HWND(CBNT_NTAPI*)(HWND wndChild, HWND wndNewParent);
/// @brief Dynamically resolves `NtUserSetParent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetParent, NativeError> ResolveNtUserSetParent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetParent>(s_cache, ModuleNames::Win32u, "NtUserSetParent");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserSetParent(HWND wndChild, HWND wndNewParent) noexcept
{
    const auto fn = ResolveNtUserSetParent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wndChild, wndNewParent);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessDefaultLayout` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1578, `sa=0`).
/// @param defaultLayout [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProcessDefaultLayout` (0x22BE30), ordinal 1413, source `sdk_header:WinUser.h(SetProcessDefaultLayout)`.
using TFnNtUserSetProcessDefaultLayout = WinBool(CBNT_NTAPI*)(std::uint32_t defaultLayout);
/// @brief Dynamically resolves `NtUserSetProcessDefaultLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessDefaultLayout, NativeError> ResolveNtUserSetProcessDefaultLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessDefaultLayout>(s_cache, ModuleNames::Win32u, "NtUserSetProcessDefaultLayout");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessDefaultLayout(std::uint32_t defaultLayout) noexcept
{
    const auto fn = ResolveNtUserSetProcessDefaultLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(defaultLayout);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessDpiAwarenessContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1579, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetProcessDpiAwarenessContext` (0x65B30), ordinal 1414, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetProcessDpiAwarenessContext = WinBool(CBNT_NTAPI*)(NtHandle processHandle, ULongPtr callbackContext);
/// @brief Dynamically resolves `NtUserSetProcessDpiAwarenessContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessDpiAwarenessContext, NativeError> ResolveNtUserSetProcessDpiAwarenessContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessDpiAwarenessContext>(s_cache, ModuleNames::Win32u, "NtUserSetProcessDpiAwarenessContext");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessDpiAwarenessContext(NtHandle processHandle, ULongPtr callbackContext) noexcept
{
    const auto fn = ResolveNtUserSetProcessDpiAwarenessContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, callbackContext);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessInteractionFlags` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x157A, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @param parameter3 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProcessInteractionFlags` (0x2767A0), ordinal 1415, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetProcessInteractionFlags = WinBool(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserSetProcessInteractionFlags` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessInteractionFlags, NativeError> ResolveNtUserSetProcessInteractionFlags() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessInteractionFlags>(s_cache, ModuleNames::Win32u, "NtUserSetProcessInteractionFlags");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessInteractionFlags(ULongPtr parameter, ULongPtr parameter2, ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserSetProcessInteractionFlags();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessLaunchForegroundPolicy` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x157B, `sa=0`).
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetProcessLaunchForegroundPolicy` (0x191730), ordinal 1416, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetProcessLaunchForegroundPolicy = WinBool(CBNT_NTAPI*)(void* outputBuffer, ULongPtr flags);
/// @brief Dynamically resolves `NtUserSetProcessLaunchForegroundPolicy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessLaunchForegroundPolicy, NativeError> ResolveNtUserSetProcessLaunchForegroundPolicy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessLaunchForegroundPolicy>(s_cache, ModuleNames::Win32u, "NtUserSetProcessLaunchForegroundPolicy");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessLaunchForegroundPolicy(void* outputBuffer, ULongPtr flags) noexcept
{
    const auto fn = ResolveNtUserSetProcessLaunchForegroundPolicy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(outputBuffer, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessMousewheelRoutingMode` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x157C, `sa=0`).
/// @param processMousewheelRoutingMode [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetProcessMousewheelRoutingMode` (0x1DCC40), ordinal 1417, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetProcessMousewheelRoutingMode = WinBool(CBNT_NTAPI*)(ULongPtr processMousewheelRoutingMode);
/// @brief Dynamically resolves `NtUserSetProcessMousewheelRoutingMode` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessMousewheelRoutingMode, NativeError> ResolveNtUserSetProcessMousewheelRoutingMode() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessMousewheelRoutingMode>(s_cache, ModuleNames::Win32u, "NtUserSetProcessMousewheelRoutingMode");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessMousewheelRoutingMode(ULongPtr processMousewheelRoutingMode) noexcept
{
    const auto fn = ResolveNtUserSetProcessMousewheelRoutingMode();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processMousewheelRoutingMode);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessRestrictionExemption` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x157D, `sa=0`).
/// @param enableExemption [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProcessRestrictionExemption` (0x2B4F20), ordinal 1418, source `sdk_header:WinUser.h(SetProcessRestrictionExemption)`.
using TFnNtUserSetProcessRestrictionExemption = WinBool(CBNT_NTAPI*)(WinBool enableExemption);
/// @brief Dynamically resolves `NtUserSetProcessRestrictionExemption` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessRestrictionExemption, NativeError> ResolveNtUserSetProcessRestrictionExemption() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessRestrictionExemption>(s_cache, ModuleNames::Win32u, "NtUserSetProcessRestrictionExemption");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessRestrictionExemption(WinBool enableExemption) noexcept
{
    const auto fn = ResolveNtUserSetProcessRestrictionExemption();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enableExemption);
}

/// @brief Win32k/DXGK system call `NtUserSetProcessUIAccessZorder` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x157E, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProcessUIAccessZorder` (0x2B4FD0), ordinal 1419, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetProcessUIAccessZorder = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserSetProcessUIAccessZorder` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessUIAccessZorder, NativeError> ResolveNtUserSetProcessUIAccessZorder() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessUIAccessZorder>(s_cache, ModuleNames::Win32u, "NtUserSetProcessUIAccessZorder");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessUIAccessZorder() noexcept
{
    const auto fn = ResolveNtUserSetProcessUIAccessZorder();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserSetProcessWindowStation` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x109B, `sa=0`).
/// @param winSta [in] Source type `HWINSTA`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetProcessWindowStation` (0x170D50), ordinal 1420, source `sdk_header:WinUser.h(SetProcessWindowStation)`.
using TFnNtUserSetProcessWindowStation = WinBool(CBNT_NTAPI*)(HWINSTA winSta);
/// @brief Dynamically resolves `NtUserSetProcessWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProcessWindowStation, NativeError> ResolveNtUserSetProcessWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProcessWindowStation>(s_cache, ModuleNames::Win32u, "NtUserSetProcessWindowStation");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProcessWindowStation(HWINSTA winSta) noexcept
{
    const auto fn = ResolveNtUserSetProcessWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(winSta);
}

/// @brief Win32k/DXGK system call `NtUserSetProgmanWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x157F, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProgmanWindow` (0x2B5050), ordinal 1421, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetProgmanWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetProgmanWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProgmanWindow, NativeError> ResolveNtUserSetProgmanWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProgmanWindow>(s_cache, ModuleNames::Win32u, "NtUserSetProgmanWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProgmanWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetProgmanWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetProp` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1047, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param string [in] Source type `LPCWSTR`.
/// @param hData [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProp` (0x232CD0), ordinal 1422, source `sdk_header:WinUser.h(SetPropW)`.
using TFnNtUserSetProp = WinBool(CBNT_NTAPI*)(HWND wnd, const wchar_t* string, NtHandle hData);
/// @brief Dynamically resolves `NtUserSetProp` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProp, NativeError> ResolveNtUserSetProp() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProp>(s_cache, ModuleNames::Win32u, "NtUserSetProp");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProp(HWND wnd, const wchar_t* string, NtHandle hData) noexcept
{
    const auto fn = ResolveNtUserSetProp();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, string, hData);
}

/// @brief Win32k/DXGK system call `NtUserSetProp2` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1580, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param string [in] Source type `PCSTR`.
/// @param data [in] Source type `HANDLE`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetProp2` (0x259A10), ordinal 1423, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetProp2 = WinBool(CBNT_NTAPI*)(HWND windowHandle, const char* string, NtHandle data);
/// @brief Dynamically resolves `NtUserSetProp2` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetProp2, NativeError> ResolveNtUserSetProp2() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetProp2>(s_cache, ModuleNames::Win32u, "NtUserSetProp2");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetProp2(HWND windowHandle, const char* string, NtHandle data) noexcept
{
    const auto fn = ResolveNtUserSetProp2();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, string, data);
}

/// @brief Win32k/DXGK system call `NtUserSetScrollInfo` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x102B, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param bar [in] Source type `int`.
/// @param scrollInfo [in] Source type `LPCSCROLLINFO`.
/// @param redraw [in] Source type `BOOL`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSetScrollInfo` (0x103F30), ordinal 1424, source `sdk_header:WinUser.h(SetScrollInfo)`.
using TFnNtUserSetScrollInfo = std::int32_t(CBNT_NTAPI*)(HWND hwnd, std::int32_t bar, const void* scrollInfo, WinBool redraw);
/// @brief Dynamically resolves `NtUserSetScrollInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetScrollInfo, NativeError> ResolveNtUserSetScrollInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetScrollInfo>(s_cache, ModuleNames::Win32u, "NtUserSetScrollInfo");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserSetScrollInfo(HWND hwnd, std::int32_t bar, const void* scrollInfo, WinBool redraw) noexcept
{
    const auto fn = ResolveNtUserSetScrollInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, bar, scrollInfo, redraw);
}

/// @brief Win32k/DXGK system call `NtUserSetSensorPresence` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x141B, `sa=0`).
/// @param sensorPresence [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetSensorPresence` (0x236630), ordinal 1425, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetSensorPresence = WinBool(CBNT_NTAPI*)(ULongPtr sensorPresence);
/// @brief Dynamically resolves `NtUserSetSensorPresence` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSensorPresence, NativeError> ResolveNtUserSetSensorPresence() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSensorPresence>(s_cache, ModuleNames::Win32u, "NtUserSetSensorPresence");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSensorPresence(ULongPtr sensorPresence) noexcept
{
    const auto fn = ResolveNtUserSetSensorPresence();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sensorPresence);
}

/// @brief Win32k/DXGK system call `NtUserSetSharedWindowData` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1581, `sa=0`).
/// @param sharedWindowDataContext [in] Source type `ULONG_PTR`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @param unusedArg3 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32k.sys!NtUserSetSharedWindowData` (0x25EE4), ordinal 1426, source `kernel_binary_inferred:win32k.sys`.
using TFnNtUserSetSharedWindowData = WinBool(CBNT_NTAPI*)(
    ULongPtr sharedWindowDataContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3);
/// @brief Dynamically resolves `NtUserSetSharedWindowData` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSharedWindowData, NativeError> ResolveNtUserSetSharedWindowData() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSharedWindowData>(s_cache, ModuleNames::Win32u, "NtUserSetSharedWindowData");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSharedWindowData(
    ULongPtr sharedWindowDataContext,
    ULongPtr unusedArg2,
    ULongPtr unusedArg3) noexcept
{
    const auto fn = ResolveNtUserSetSharedWindowData();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(sharedWindowDataContext, unusedArg2, unusedArg3);
}

/// @brief Win32k/DXGK system call `NtUserSetShellChangeNotifyHWND` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1582, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetShellChangeNotifyHWND` (0x2326C0), ordinal 1427, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetShellChangeNotifyHWND = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetShellChangeNotifyHWND` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetShellChangeNotifyHWND, NativeError> ResolveNtUserSetShellChangeNotifyHWND() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetShellChangeNotifyHWND>(s_cache, ModuleNames::Win32u, "NtUserSetShellChangeNotifyHWND");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetShellChangeNotifyHWND(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetShellChangeNotifyHWND();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetShellSpecialWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1583, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param optionValue [in,optional] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetShellSpecialWindow` (0x2B5130), ordinal 1428, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetShellSpecialWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserSetShellSpecialWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetShellSpecialWindow, NativeError> ResolveNtUserSetShellSpecialWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetShellSpecialWindow>(s_cache, ModuleNames::Win32u, "NtUserSetShellSpecialWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetShellSpecialWindow(HWND windowHandle, std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserSetShellSpecialWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, optionValue);
}

/// @brief Win32k/DXGK system call `NtUserSetShellWindowEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1584, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetShellWindowEx` (0x2B52D0), ordinal 1429, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetShellWindowEx = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtUserSetShellWindowEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetShellWindowEx, NativeError> ResolveNtUserSetShellWindowEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetShellWindowEx>(s_cache, ModuleNames::Win32u, "NtUserSetShellWindowEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetShellWindowEx(HWND windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtUserSetShellWindowEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtUserSetSysColors` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1585, `sa=0`).
/// @param elements [in] Source type `ULONG_PTR`.
/// @param elements2 [in] Source type `const void*`.
/// @param rgbValues [in] Source type `const void*`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetSysColors` (0x1DCD90), ordinal 1430, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetSysColors = WinBool(CBNT_NTAPI*)(
    ULongPtr elements,
    const void* elements2,
    const void* rgbValues,
    ULongPtr count);
/// @brief Dynamically resolves `NtUserSetSysColors` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSysColors, NativeError> ResolveNtUserSetSysColors() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSysColors>(s_cache, ModuleNames::Win32u, "NtUserSetSysColors");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSysColors(
    ULongPtr elements,
    const void* elements2,
    const void* rgbValues,
    ULongPtr count) noexcept
{
    const auto fn = ResolveNtUserSetSysColors();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(elements, elements2, rgbValues, count);
}

/// @brief Win32k/DXGK system call `NtUserSetSysMenu` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1586, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetSysMenu` (0x2B54D0), ordinal 1431, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetSysMenu = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetSysMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSysMenu, NativeError> ResolveNtUserSetSysMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSysMenu>(s_cache, ModuleNames::Win32u, "NtUserSetSysMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSysMenu(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetSysMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetSystemContentRects` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1587, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSetSystemContentRects` (0x1DD090), ordinal 1432, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserSetSystemContentRects = WinBool(CBNT_NTAPI*)(std::uint32_t optionValue, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserSetSystemContentRects` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSystemContentRects, NativeError> ResolveNtUserSetSystemContentRects() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSystemContentRects>(s_cache, ModuleNames::Win32u, "NtUserSetSystemContentRects");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSystemContentRects(std::uint32_t optionValue, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetSystemContentRects();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetSystemCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1588, `sa=0`).
/// @param hcur [in] Source type `HCURSOR`.
/// @param id [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetSystemCursor` (0x21D010), ordinal 1433, source `sdk_header:WinUser.h(SetSystemCursor)`.
using TFnNtUserSetSystemCursor = WinBool(CBNT_NTAPI*)(HCURSOR hcur, std::uint32_t id);
/// @brief Dynamically resolves `NtUserSetSystemCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSystemCursor, NativeError> ResolveNtUserSetSystemCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSystemCursor>(s_cache, ModuleNames::Win32u, "NtUserSetSystemCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSystemCursor(HCURSOR hcur, std::uint32_t id) noexcept
{
    const auto fn = ResolveNtUserSetSystemCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hcur, id);
}

/// @brief Win32k/DXGK system call `NtUserSetSystemMenu` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10F3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param menuHandle [in] Source type `HMENU`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetSystemMenu` (0x259BA0), ordinal 1434, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetSystemMenu = WinBool(CBNT_NTAPI*)(HWND windowHandle, HMENU menuHandle);
/// @brief Dynamically resolves `NtUserSetSystemMenu` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSystemMenu, NativeError> ResolveNtUserSetSystemMenu() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSystemMenu>(s_cache, ModuleNames::Win32u, "NtUserSetSystemMenu");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSystemMenu(HWND windowHandle, HMENU menuHandle) noexcept
{
    const auto fn = ResolveNtUserSetSystemMenu();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, menuHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetSystemTimer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1589, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetSystemTimer` (0x2B5570), ordinal 1435, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetSystemTimer = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserSetSystemTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetSystemTimer, NativeError> ResolveNtUserSetSystemTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetSystemTimer>(s_cache, ModuleNames::Win32u, "NtUserSetSystemTimer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetSystemTimer(HWND windowHandle, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserSetSystemTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserSetTSFEventState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x158A, `sa=0`).
/// @param tsfEventState [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetTSFEventState` (0x2B5610), ordinal 1436, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetTSFEventState = WinBool(CBNT_NTAPI*)(ULongPtr tsfEventState);
/// @brief Dynamically resolves `NtUserSetTSFEventState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetTSFEventState, NativeError> ResolveNtUserSetTSFEventState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetTSFEventState>(s_cache, ModuleNames::Win32u, "NtUserSetTSFEventState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetTSFEventState(ULongPtr tsfEventState) noexcept
{
    const auto fn = ResolveNtUserSetTSFEventState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(tsfEventState);
}

/// @brief Win32k/DXGK system call `NtUserSetTargetForResourceBrokering` (manual-audited, Build 10.0.26340.10032 ref SSN 0x158B, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param processId [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetTargetForResourceBrokering` (0x2466E0), ordinal 1437, source `manual_kernel_audit`.
using TFnNtUserSetTargetForResourceBrokering = WinBool(CBNT_NTAPI*)(HWND hwnd, std::uint32_t processId);
/// @brief Dynamically resolves `NtUserSetTargetForResourceBrokering` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetTargetForResourceBrokering, NativeError> ResolveNtUserSetTargetForResourceBrokering() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetTargetForResourceBrokering>(s_cache, ModuleNames::Win32u, "NtUserSetTargetForResourceBrokering");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetTargetForResourceBrokering(HWND hwnd, std::uint32_t processId) noexcept
{
    const auto fn = ResolveNtUserSetTargetForResourceBrokering();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, processId);
}

/// @brief Win32k/DXGK system call `NtUserSetTaskmanWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x158C, `sa=0`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetTaskmanWindow` (0x238C90), ordinal 1438, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetTaskmanWindow = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserSetTaskmanWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetTaskmanWindow, NativeError> ResolveNtUserSetTaskmanWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetTaskmanWindow>(s_cache, ModuleNames::Win32u, "NtUserSetTaskmanWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetTaskmanWindow(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserSetTaskmanWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSetThreadDesktop` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1089, `sa=0`).
/// @param desktop [in] Source type `HDESK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetThreadDesktop` (0x38550), ordinal 1439, source `sdk_header:WinUser.h(SetThreadDesktop)`.
using TFnNtUserSetThreadDesktop = WinBool(CBNT_NTAPI*)(HDESK desktop);
/// @brief Dynamically resolves `NtUserSetThreadDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetThreadDesktop, NativeError> ResolveNtUserSetThreadDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetThreadDesktop>(s_cache, ModuleNames::Win32u, "NtUserSetThreadDesktop");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetThreadDesktop(HDESK desktop) noexcept
{
    const auto fn = ResolveNtUserSetThreadDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktop);
}

/// @brief Win32k/DXGK system call `NtUserSetThreadInputBlocked` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x158D, `sa=0`).
/// @param threadInputBlockedContext [in] Source type `ULONG_PTR`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetThreadInputBlocked` (0x1BAC00), ordinal 1440, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetThreadInputBlocked = WinBool(CBNT_NTAPI*)(ULongPtr threadInputBlockedContext, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSetThreadInputBlocked` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetThreadInputBlocked, NativeError> ResolveNtUserSetThreadInputBlocked() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetThreadInputBlocked>(s_cache, ModuleNames::Win32u, "NtUserSetThreadInputBlocked");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetThreadInputBlocked(ULongPtr threadInputBlockedContext, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSetThreadInputBlocked();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadInputBlockedContext, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSetThreadLayoutHandles` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x158E, `sa=0`).
/// @param threadLayoutHandlesContext [in] Source type `ULONG_PTR`.
/// @param count [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetThreadLayoutHandles` (0x245F00), ordinal 1441, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetThreadLayoutHandles = WinBool(CBNT_NTAPI*)(ULongPtr threadLayoutHandlesContext, ULongPtr count);
/// @brief Dynamically resolves `NtUserSetThreadLayoutHandles` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetThreadLayoutHandles, NativeError> ResolveNtUserSetThreadLayoutHandles() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetThreadLayoutHandles>(s_cache, ModuleNames::Win32u, "NtUserSetThreadLayoutHandles");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetThreadLayoutHandles(ULongPtr threadLayoutHandlesContext, ULongPtr count) noexcept
{
    const auto fn = ResolveNtUserSetThreadLayoutHandles();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(threadLayoutHandlesContext, count);
}

/// @brief Win32k/DXGK system call `NtUserSetThreadQueueMergeSetting` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x158F, `sa=0`).
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetThreadQueueMergeSetting` (0x2B5660), ordinal 1442, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetThreadQueueMergeSetting = WinBool(CBNT_NTAPI*)(ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserSetThreadQueueMergeSetting` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetThreadQueueMergeSetting, NativeError> ResolveNtUserSetThreadQueueMergeSetting() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetThreadQueueMergeSetting>(s_cache, ModuleNames::Win32u, "NtUserSetThreadQueueMergeSetting");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetThreadQueueMergeSetting(ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserSetThreadQueueMergeSetting();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserSetThreadState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10C6, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetThreadState` (0x208680), ordinal 1443, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetThreadState = WinBool(CBNT_NTAPI*)(std::uint32_t flags, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetThreadState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetThreadState, NativeError> ResolveNtUserSetThreadState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetThreadState>(s_cache, ModuleNames::Win32u, "NtUserSetThreadState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetThreadState(std::uint32_t flags, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetThreadState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetTimer` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1016, `sa=1`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param idEvent [in] Source type `ULONG_PTR`.
/// @param elapse [in] Source type `ULONG`.
/// @param timerFunc [in] Source type `ULONG_PTR`.
/// @param bufferSize [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetTimer` (0x40DF0), ordinal 1444, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetTimer = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr idEvent,
    std::uint32_t elapse,
    ULongPtr timerFunc,
    ULongPtr bufferSize);
/// @brief Dynamically resolves `NtUserSetTimer` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetTimer, NativeError> ResolveNtUserSetTimer() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetTimer>(s_cache, ModuleNames::Win32u, "NtUserSetTimer");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetTimer(
    HWND windowHandle,
    ULongPtr idEvent,
    std::uint32_t elapse,
    ULongPtr timerFunc,
    ULongPtr bufferSize) noexcept
{
    const auto fn = ResolveNtUserSetTimer();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, idEvent, elapse, timerFunc, bufferSize);
}

/// @brief Win32k/DXGK system call `NtUserSetUserObjectCapability` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1590, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetUserObjectCapability` (0x2B56B0), ordinal 1445, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetUserObjectCapability = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint32_t value,
    ULongPtr parameter,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSetUserObjectCapability` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetUserObjectCapability, NativeError> ResolveNtUserSetUserObjectCapability() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetUserObjectCapability>(s_cache, ModuleNames::Win32u, "NtUserSetUserObjectCapability");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetUserObjectCapability(
    NtHandle objectHandle,
    std::uint32_t value,
    ULongPtr parameter,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSetUserObjectCapability();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, value, parameter, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSetVisible` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1591, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param unusedArg2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetVisible` (0x2B5830), ordinal 1446, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetVisible = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr unusedArg2);
/// @brief Dynamically resolves `NtUserSetVisible` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetVisible, NativeError> ResolveNtUserSetVisible() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetVisible>(s_cache, ModuleNames::Win32u, "NtUserSetVisible");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetVisible(HWND windowHandle, ULongPtr unusedArg2) noexcept
{
    const auto fn = ResolveNtUserSetVisible();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, unusedArg2);
}

/// @brief Win32k/DXGK system call `NtUserSetWaitForQueueAttach` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1592, `sa=0`).
/// @param waitForQueueAttach [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWaitForQueueAttach` (0x2B58C0), ordinal 1447, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWaitForQueueAttach = WinBool(CBNT_NTAPI*)(ULongPtr waitForQueueAttach);
/// @brief Dynamically resolves `NtUserSetWaitForQueueAttach` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWaitForQueueAttach, NativeError> ResolveNtUserSetWaitForQueueAttach() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWaitForQueueAttach>(s_cache, ModuleNames::Win32u, "NtUserSetWaitForQueueAttach");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWaitForQueueAttach(ULongPtr waitForQueueAttach) noexcept
{
    const auto fn = ResolveNtUserSetWaitForQueueAttach();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(waitForQueueAttach);
}

/// @brief Win32k/DXGK system call `NtUserSetWatermarkStrings` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1593, `sa=0`).
/// @param optionValue [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWatermarkStrings` (0x2343B0), ordinal 1448, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWatermarkStrings = WinBool(CBNT_NTAPI*)(std::uint32_t optionValue);
/// @brief Dynamically resolves `NtUserSetWatermarkStrings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWatermarkStrings, NativeError> ResolveNtUserSetWatermarkStrings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWatermarkStrings>(s_cache, ModuleNames::Win32u, "NtUserSetWatermarkStrings");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWatermarkStrings(std::uint32_t optionValue) noexcept
{
    const auto fn = ResolveNtUserSetWatermarkStrings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(optionValue);
}

/// @brief Win32k/DXGK system call `NtUserSetWinEventHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10F0, `sa=4`).
/// @param eventMin [in] Source type `ULONG`.
/// @param eventMax [in] Source type `ULONG`.
/// @param hmodWinEventProc [in] Source type `PVOID`.
/// @param winEventProc [in] Source type `ULONG_PTR`.
/// @param winEventProc2 [in] Source type `ULONG_PTR`.
/// @param idProcess [in] Source type `ULONG`.
/// @param idThread [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWinEventHook` (0x2B5900), ordinal 1449, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWinEventHook = WinBool(CBNT_NTAPI*)(
    std::uint32_t eventMin,
    std::uint32_t eventMax,
    void* hmodWinEventProc,
    ULongPtr winEventProc,
    ULongPtr winEventProc2,
    std::uint32_t idProcess,
    std::uint32_t idThread,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetWinEventHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWinEventHook, NativeError> ResolveNtUserSetWinEventHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWinEventHook>(s_cache, ModuleNames::Win32u, "NtUserSetWinEventHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWinEventHook(
    std::uint32_t eventMin,
    std::uint32_t eventMax,
    void* hmodWinEventProc,
    ULongPtr winEventProc,
    ULongPtr winEventProc2,
    std::uint32_t idProcess,
    std::uint32_t idThread,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetWinEventHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventMin, eventMax, hmodWinEventProc, winEventProc, winEventProc2, idProcess, idThread, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowBand` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1594, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in,optional] Source type `HWND`.
/// @param zbid [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowBand` (0x23DD00), ordinal 1451, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowBand = WinBool(CBNT_NTAPI*)(HWND windowHandle, HWND windowHandle2, std::uint32_t zbid);
/// @brief Dynamically resolves `NtUserSetWindowBand` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowBand, NativeError> ResolveNtUserSetWindowBand() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowBand>(s_cache, ModuleNames::Win32u, "NtUserSetWindowBand");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowBand(HWND windowHandle, HWND windowHandle2, std::uint32_t zbid) noexcept
{
    const auto fn = ResolveNtUserSetWindowBand();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, zbid);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowCompositionAttribute` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1595, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowCompositionAttribute` (0x1B1F50), ordinal 1452, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowCompositionAttribute = WinBool(CBNT_NTAPI*)(HWND windowHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserSetWindowCompositionAttribute` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowCompositionAttribute, NativeError> ResolveNtUserSetWindowCompositionAttribute() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowCompositionAttribute>(s_cache, ModuleNames::Win32u, "NtUserSetWindowCompositionAttribute");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowCompositionAttribute(HWND windowHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserSetWindowCompositionAttribute();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowCompositionTransition` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1596, `sa=3`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param inputData [in,optional] Source type `ULONG_PTR`.
/// @param inputData2 [in,optional] Source type `ULONG_PTR`.
/// @param length [in,optional] Source type `ULONG_PTR`.
/// @param parameter2 [in,optional] Source type `ULONG_PTR`.
/// @param parameter3 [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowCompositionTransition` (0x1EB750), ordinal 1453, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowCompositionTransition = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr parameter,
    ULongPtr inputData,
    ULongPtr inputData2,
    ULongPtr length,
    ULongPtr parameter2,
    ULongPtr parameter3);
/// @brief Dynamically resolves `NtUserSetWindowCompositionTransition` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowCompositionTransition, NativeError> ResolveNtUserSetWindowCompositionTransition() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowCompositionTransition>(s_cache, ModuleNames::Win32u, "NtUserSetWindowCompositionTransition");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowCompositionTransition(
    HWND windowHandle,
    ULongPtr parameter,
    ULongPtr inputData,
    ULongPtr inputData2,
    ULongPtr length,
    ULongPtr parameter2,
    ULongPtr parameter3) noexcept
{
    const auto fn = ResolveNtUserSetWindowCompositionTransition();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter, inputData, inputData2, length, parameter2, parameter3);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowContextHelpId` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1597, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param contextHelpId [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowContextHelpId` (0x2B5B00), ordinal 1454, source `sdk_header:WinUser.h(SetWindowContextHelpId)`.
using TFnNtUserSetWindowContextHelpId = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t contextHelpId);
/// @brief Dynamically resolves `NtUserSetWindowContextHelpId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowContextHelpId, NativeError> ResolveNtUserSetWindowContextHelpId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowContextHelpId>(s_cache, ModuleNames::Win32u, "NtUserSetWindowContextHelpId");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowContextHelpId(HWND windowHandle, std::uint32_t contextHelpId) noexcept
{
    const auto fn = ResolveNtUserSetWindowContextHelpId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, contextHelpId);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowDisplayAffinity` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1598, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param affinity [in] Source type `DWORD`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowDisplayAffinity` (0x1CB8F0), ordinal 1455, source `sdk_header:WinUser.h(SetWindowDisplayAffinity)`.
using TFnNtUserSetWindowDisplayAffinity = WinBool(CBNT_NTAPI*)(HWND wnd, std::uint32_t affinity);
/// @brief Dynamically resolves `NtUserSetWindowDisplayAffinity` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowDisplayAffinity, NativeError> ResolveNtUserSetWindowDisplayAffinity() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowDisplayAffinity>(s_cache, ModuleNames::Win32u, "NtUserSetWindowDisplayAffinity");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowDisplayAffinity(HWND wnd, std::uint32_t affinity) noexcept
{
    const auto fn = ResolveNtUserSetWindowDisplayAffinity();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, affinity);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowFNID` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x108D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowFNID` (0x259CD0), ordinal 1456, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowFNID = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSetWindowFNID` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowFNID, NativeError> ResolveNtUserSetWindowFNID() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowFNID>(s_cache, ModuleNames::Win32u, "NtUserSetWindowFNID");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowFNID(HWND windowHandle, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSetWindowFNID();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowFeedbackSetting` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1599, `sa=1`).
/// @param hwnd [in] Source type `HWND`.
/// @param feedback [in] Source type `FEEDBACK_TYPE`.
/// @param flags [in] Source type `DWORD`.
/// @param size [in] Source type `UINT32`.
/// @param configuration [in,optional] Source type `const void*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowFeedbackSetting` (0xA5640), ordinal 1457, source `sdk_header:WinUser.h(SetWindowFeedbackSetting)`.
using TFnNtUserSetWindowFeedbackSetting = WinBool(CBNT_NTAPI*)(
    HWND hwnd,
    std::uint32_t feedback,
    std::uint32_t flags,
    std::uint32_t size,
    const void* configuration);
/// @brief Dynamically resolves `NtUserSetWindowFeedbackSetting` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowFeedbackSetting, NativeError> ResolveNtUserSetWindowFeedbackSetting() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowFeedbackSetting>(s_cache, ModuleNames::Win32u, "NtUserSetWindowFeedbackSetting");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowFeedbackSetting(
    HWND hwnd,
    std::uint32_t feedback,
    std::uint32_t flags,
    std::uint32_t size,
    const void* configuration) noexcept
{
    const auto fn = ResolveNtUserSetWindowFeedbackSetting();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, feedback, flags, size, configuration);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowLong` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1056, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param index [in] Source type `ULONG_PTR`.
/// @param newLong [out] Source type `PVOID`.
/// @param value [in] Source type `LONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowLong` (0x196AF0), ordinal 1458, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowLong = WinBool(CBNT_NTAPI*)(HWND windowHandle, ULongPtr index, void* newLong, std::int32_t value);
/// @brief Dynamically resolves `NtUserSetWindowLong` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowLong, NativeError> ResolveNtUserSetWindowLong() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowLong>(s_cache, ModuleNames::Win32u, "NtUserSetWindowLong");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowLong(HWND windowHandle, ULongPtr index, void* newLong, std::int32_t value) noexcept
{
    const auto fn = ResolveNtUserSetWindowLong();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, index, newLong, value);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowLongPtr` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15DC, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param index [in] Source type `int`.
/// @param newLong [in] Source type `LONG_PTR`.
/// @return `LongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowLongPtr` (0x197AB0), ordinal 1459, source `sdk_header:WinUser.h(SetWindowLongPtrW)`.
using TFnNtUserSetWindowLongPtr = LongPtr(CBNT_NTAPI*)(HWND wnd, std::int32_t index, LongPtr newLong);
/// @brief Dynamically resolves `NtUserSetWindowLongPtr` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowLongPtr, NativeError> ResolveNtUserSetWindowLongPtr() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowLongPtr>(s_cache, ModuleNames::Win32u, "NtUserSetWindowLongPtr");
}
[[nodiscard]] inline std::expected<LongPtr, NativeError> InvokeNtUserSetWindowLongPtr(HWND wnd, std::int32_t index, LongPtr newLong) noexcept
{
    const auto fn = ResolveNtUserSetWindowLongPtr();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, index, newLong);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowMessageCapability` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159A, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param value [in] Source type `ULONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowMessageCapability` (0x2B5BA0), ordinal 1460, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowMessageCapability = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    std::uint32_t value,
    ULongPtr parameter,
    ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSetWindowMessageCapability` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowMessageCapability, NativeError> ResolveNtUserSetWindowMessageCapability() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowMessageCapability>(s_cache, ModuleNames::Win32u, "NtUserSetWindowMessageCapability");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowMessageCapability(
    HWND windowHandle,
    std::uint32_t value,
    ULongPtr parameter,
    ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSetWindowMessageCapability();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value, parameter, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowPlacement` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10CF, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param windowPlacement [in] Source type `const WINDOWPLACEMENT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowPlacement` (0x104F30), ordinal 1461, source `sdk_header:WinUser.h(SetWindowPlacement)`.
using TFnNtUserSetWindowPlacement = WinBool(CBNT_NTAPI*)(HWND wnd, const void* windowPlacement);
/// @brief Dynamically resolves `NtUserSetWindowPlacement` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowPlacement, NativeError> ResolveNtUserSetWindowPlacement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowPlacement>(s_cache, ModuleNames::Win32u, "NtUserSetWindowPlacement");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowPlacement(HWND wnd, const void* windowPlacement) noexcept
{
    const auto fn = ResolveNtUserSetWindowPlacement();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, windowPlacement);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowPos` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1021, `sa=3`).
/// @param wnd [in] Source type `HWND`.
/// @param wndInsertAfter [in] Source type `HWND`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param width [in] Source type `int`.
/// @param height [in] Source type `int`.
/// @param flags [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowPos` (0x20B020), ordinal 1462, source `sdk_header:WinUser.h(SetWindowPos)`.
using TFnNtUserSetWindowPos = WinBool(CBNT_NTAPI*)(
    HWND wnd,
    HWND wndInsertAfter,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetWindowPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowPos, NativeError> ResolveNtUserSetWindowPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowPos>(s_cache, ModuleNames::Win32u, "NtUserSetWindowPos");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowPos(
    HWND wnd,
    HWND wndInsertAfter,
    std::int32_t x,
    std::int32_t y,
    std::int32_t width,
    std::int32_t height,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetWindowPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, wndInsertAfter, x, y, width, height, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10B8, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param rgn [in] Source type `HRGN`.
/// @param redraw [in] Source type `BOOL`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowRgn` (0x10B10), ordinal 1463, source `sdk_header:WinUser.h(SetWindowRgn)`.
using TFnNtUserSetWindowRgn = std::int32_t(CBNT_NTAPI*)(HWND wnd, HRGN rgn, WinBool redraw);
/// @brief Dynamically resolves `NtUserSetWindowRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowRgn, NativeError> ResolveNtUserSetWindowRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowRgn>(s_cache, ModuleNames::Win32u, "NtUserSetWindowRgn");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserSetWindowRgn(HWND wnd, HRGN rgn, WinBool redraw) noexcept
{
    const auto fn = ResolveNtUserSetWindowRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rgn, redraw);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowRgnEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159B, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param regionHandle [in,optional] Source type `HRGN`.
/// @param redraw [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowRgnEx` (0x2B5CD0), ordinal 1464, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowRgnEx = WinBool(CBNT_NTAPI*)(HWND windowHandle, HRGN regionHandle, WinBool redraw);
/// @brief Dynamically resolves `NtUserSetWindowRgnEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowRgnEx, NativeError> ResolveNtUserSetWindowRgnEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowRgnEx>(s_cache, ModuleNames::Win32u, "NtUserSetWindowRgnEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowRgnEx(HWND windowHandle, HRGN regionHandle, WinBool redraw) noexcept
{
    const auto fn = ResolveNtUserSetWindowRgnEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, regionHandle, redraw);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowShowState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159C, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param xrectfRb [in,out] Source type `PVOID`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param rect [in,out,optional] Source type `RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowShowState` (0x2B5E60), ordinal 1465, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowShowState = WinBool(CBNT_NTAPI*)(HWND windowHandle, void* xrectfRb, ULongPtr enabled, RECT* rect);
/// @brief Dynamically resolves `NtUserSetWindowShowState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowShowState, NativeError> ResolveNtUserSetWindowShowState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowShowState>(s_cache, ModuleNames::Win32u, "NtUserSetWindowShowState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowShowState(HWND windowHandle, void* xrectfRb, ULongPtr enabled, RECT* rect) noexcept
{
    const auto fn = ResolveNtUserSetWindowShowState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, xrectfRb, enabled, rect);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowState` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159D, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowState` (0x2B60E0), ordinal 1466, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowState = WinBool(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t flags);
/// @brief Dynamically resolves `NtUserSetWindowState` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowState, NativeError> ResolveNtUserSetWindowState() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowState>(s_cache, ModuleNames::Win32u, "NtUserSetWindowState");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowState(HWND windowHandle, std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserSetWindowState();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, flags);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowStationUser` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159E, `sa=0`).
/// @param windowStationHandle [in] Source type `HANDLE`.
/// @param windowStationUserData [in] Source type `ULONG_PTR`.
/// @param inputBuffer [in,optional] Source type `const void*`.
/// @param inputBufferLength [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowStationUser` (0x206AC0), ordinal 1467, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowStationUser = WinBool(CBNT_NTAPI*)(
    NtHandle windowStationHandle,
    ULongPtr windowStationUserData,
    const void* inputBuffer,
    std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserSetWindowStationUser` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowStationUser, NativeError> ResolveNtUserSetWindowStationUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowStationUser>(s_cache, ModuleNames::Win32u, "NtUserSetWindowStationUser");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowStationUser(
    NtHandle windowStationHandle,
    ULongPtr windowStationUserData,
    const void* inputBuffer,
    std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserSetWindowStationUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowStationHandle, windowStationUserData, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowWord` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10D5, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param index [in] Source type `int`.
/// @param newWord [in] Source type `WORD`.
/// @return `std::uint16_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowWord` (0x210970), ordinal 1468, source `sdk_header:WinUser.h(SetWindowWord)`.
using TFnNtUserSetWindowWord = std::uint16_t(CBNT_NTAPI*)(HWND wnd, std::int32_t index, std::uint16_t newWord);
/// @brief Dynamically resolves `NtUserSetWindowWord` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowWord, NativeError> ResolveNtUserSetWindowWord() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowWord>(s_cache, ModuleNames::Win32u, "NtUserSetWindowWord");
}
[[nodiscard]] inline std::expected<std::uint16_t, NativeError> InvokeNtUserSetWindowWord(HWND wnd, std::int32_t index, std::uint16_t newWord) noexcept
{
    const auto fn = ResolveNtUserSetWindowWord();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, index, newWord);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowsHookAW` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10ED, `sa=0`).
/// @param filterType [in] Source type `ULONG_PTR`.
/// @param callbackRoutine [in] Source type `PVOID`.
/// @param hookFlags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowsHookAW` (0x2B61B0), ordinal 1469, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowsHookAW = WinBool(CBNT_NTAPI*)(ULongPtr filterType, void* callbackRoutine, std::uint32_t hookFlags);
/// @brief Dynamically resolves `NtUserSetWindowsHookAW` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowsHookAW, NativeError> ResolveNtUserSetWindowsHookAW() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowsHookAW>(s_cache, ModuleNames::Win32u, "NtUserSetWindowsHookAW");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowsHookAW(ULongPtr filterType, void* callbackRoutine, std::uint32_t hookFlags) noexcept
{
    const auto fn = ResolveNtUserSetWindowsHookAW();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(filterType, callbackRoutine, hookFlags);
}

/// @brief Win32k/DXGK system call `NtUserSetWindowsHookEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1084, `sa=2`).
/// @param hmod [in,optional] Source type `PVOID`.
/// @param inputBuffer [in,optional] Source type `const ULONG*`.
/// @param threadId [in,optional] Source type `ULONG`.
/// @param idHook [in] Source type `ULONG_PTR`.
/// @param callbackRoutine [in] Source type `PVOID`.
/// @param hookFlags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSetWindowsHookEx` (0x1F6450), ordinal 1470, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSetWindowsHookEx = WinBool(CBNT_NTAPI*)(
    void* hmod,
    const std::uint32_t* inputBuffer,
    std::uint32_t threadId,
    ULongPtr idHook,
    void* callbackRoutine,
    std::uint32_t hookFlags);
/// @brief Dynamically resolves `NtUserSetWindowsHookEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowsHookEx, NativeError> ResolveNtUserSetWindowsHookEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowsHookEx>(s_cache, ModuleNames::Win32u, "NtUserSetWindowsHookEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSetWindowsHookEx(
    void* hmod,
    const std::uint32_t* inputBuffer,
    std::uint32_t threadId,
    ULongPtr idHook,
    void* callbackRoutine,
    std::uint32_t hookFlags) noexcept
{
    const auto fn = ResolveNtUserSetWindowsHookEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hmod, inputBuffer, threadId, idHook, callbackRoutine, hookFlags);
}

/// @brief Win32k/DXGK system call `NtUserShellForegroundBoostProcess` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x159F, `sa=0`).
/// @param processHandle [in] Source type `HANDLE`.
/// @param callbackContext [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellForegroundBoostProcess` (0x5ECA0), ordinal 1471, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellForegroundBoostProcess = ULongPtr(CBNT_NTAPI*)(NtHandle processHandle, ULongPtr callbackContext);
/// @brief Dynamically resolves `NtUserShellForegroundBoostProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellForegroundBoostProcess, NativeError> ResolveNtUserShellForegroundBoostProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellForegroundBoostProcess>(s_cache, ModuleNames::Win32u, "NtUserShellForegroundBoostProcess");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellForegroundBoostProcess(NtHandle processHandle, ULongPtr callbackContext) noexcept
{
    const auto fn = ResolveNtUserShellForegroundBoostProcess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(processHandle, callbackContext);
}

/// @brief Win32k/DXGK system call `NtUserShellHandwritingDelegateInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A0, `sa=0`).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellHandwritingDelegateInput` (0x2B6290), ordinal 1472, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellHandwritingDelegateInput = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled, ULongPtr parameter, ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserShellHandwritingDelegateInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellHandwritingDelegateInput, NativeError> ResolveNtUserShellHandwritingDelegateInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellHandwritingDelegateInput>(s_cache, ModuleNames::Win32u, "NtUserShellHandwritingDelegateInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellHandwritingDelegateInput(ULongPtr enabled, ULongPtr parameter, ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserShellHandwritingDelegateInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserShellHandwritingHandleDelegatedInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A1, `sa=0`).
/// @param inputData [in] Source type `ULONG_PTR`.
/// @param hdioption [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellHandwritingHandleDelegatedInput` (0x1BBFA0), ordinal 1473, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellHandwritingHandleDelegatedInput = ULongPtr(CBNT_NTAPI*)(ULongPtr inputData, std::uint32_t hdioption);
/// @brief Dynamically resolves `NtUserShellHandwritingHandleDelegatedInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellHandwritingHandleDelegatedInput, NativeError> ResolveNtUserShellHandwritingHandleDelegatedInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellHandwritingHandleDelegatedInput>(s_cache, ModuleNames::Win32u, "NtUserShellHandwritingHandleDelegatedInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellHandwritingHandleDelegatedInput(ULongPtr inputData, std::uint32_t hdioption) noexcept
{
    const auto fn = ResolveNtUserShellHandwritingHandleDelegatedInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputData, hdioption);
}

/// @brief Win32k/DXGK system call `NtUserShellHandwritingUndelegateInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A2, `sa=0`).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param hdioption [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellHandwritingUndelegateInput` (0x1BBEC0), ordinal 1474, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellHandwritingUndelegateInput = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled, std::uint32_t hdioption);
/// @brief Dynamically resolves `NtUserShellHandwritingUndelegateInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellHandwritingUndelegateInput, NativeError> ResolveNtUserShellHandwritingUndelegateInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellHandwritingUndelegateInput>(s_cache, ModuleNames::Win32u, "NtUserShellHandwritingUndelegateInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellHandwritingUndelegateInput(ULongPtr enabled, std::uint32_t hdioption) noexcept
{
    const auto fn = ResolveNtUserShellHandwritingUndelegateInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled, hdioption);
}

/// @brief Win32k/DXGK system call `NtUserShellMigrateWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param monitorHandle [in] Source type `HANDLE`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellMigrateWindow` (0x2B63F0), ordinal 1475, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellMigrateWindow = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, NtHandle monitorHandle, std::uint32_t value);
/// @brief Dynamically resolves `NtUserShellMigrateWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellMigrateWindow, NativeError> ResolveNtUserShellMigrateWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellMigrateWindow>(s_cache, ModuleNames::Win32u, "NtUserShellMigrateWindow");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellMigrateWindow(HWND windowHandle, NtHandle monitorHandle, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserShellMigrateWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, monitorHandle, value);
}

/// @brief Win32k/DXGK system call `NtUserShellRegisterHotKey` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A4, `sa=1`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param value [in] Source type `LONG`.
/// @param flags [in] Source type `ULONG`.
/// @param value2 [in] Source type `ULONG`.
/// @param windowHandle2 [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellRegisterHotKey` (0x5EAB0), ordinal 1476, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellRegisterHotKey = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    std::int32_t value,
    std::uint32_t flags,
    std::uint32_t value2,
    HWND windowHandle2);
/// @brief Dynamically resolves `NtUserShellRegisterHotKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellRegisterHotKey, NativeError> ResolveNtUserShellRegisterHotKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellRegisterHotKey>(s_cache, ModuleNames::Win32u, "NtUserShellRegisterHotKey");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellRegisterHotKey(
    HWND windowHandle,
    std::int32_t value,
    std::uint32_t flags,
    std::uint32_t value2,
    HWND windowHandle2) noexcept
{
    const auto fn = ResolveNtUserShellRegisterHotKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, value, flags, value2, windowHandle2);
}

/// @brief Win32k/DXGK system call `NtUserShellSetWindowPos` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A5, `sa=2`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowHandle2 [in,optional] Source type `HWND`.
/// @param shellSetWindowPosData [in,optional] Source type `ULONG_PTR`.
/// @param shellsetwindowposState [in] Source type `ULONG`.
/// @param shellsetwindowposOptions [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShellSetWindowPos` (0x2B68C0), ordinal 1477, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShellSetWindowPos = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    HWND windowHandle2,
    ULongPtr shellSetWindowPosData,
    std::uint32_t shellsetwindowposState,
    std::uint32_t shellsetwindowposOptions,
    std::uint32_t flags);
/// @brief Dynamically resolves `NtUserShellSetWindowPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShellSetWindowPos, NativeError> ResolveNtUserShellSetWindowPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShellSetWindowPos>(s_cache, ModuleNames::Win32u, "NtUserShellSetWindowPos");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShellSetWindowPos(
    HWND windowHandle,
    HWND windowHandle2,
    ULongPtr shellSetWindowPosData,
    std::uint32_t shellsetwindowposState,
    std::uint32_t shellsetwindowposOptions,
    std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserShellSetWindowPos();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowHandle2, shellSetWindowPosData, shellsetwindowposState, shellsetwindowposOptions, flags);
}

/// @brief Win32k/DXGK system call `NtUserShowCaret` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1022, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowCaret` (0x62630), ordinal 1478, source `sdk_header:WinUser.h(ShowCaret)`.
using TFnNtUserShowCaret = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserShowCaret` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowCaret, NativeError> ResolveNtUserShowCaret() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowCaret>(s_cache, ModuleNames::Win32u, "NtUserShowCaret");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowCaret(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserShowCaret();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserShowCursor` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15A6, `sa=0`).
/// @param show [in] Source type `BOOL`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserShowCursor` (0x648A0), ordinal 1479, source `sdk_header:WinUser.h(ShowCursor)`.
using TFnNtUserShowCursor = std::int32_t(CBNT_NTAPI*)(WinBool show);
/// @brief Dynamically resolves `NtUserShowCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowCursor, NativeError> ResolveNtUserShowCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowCursor>(s_cache, ModuleNames::Win32u, "NtUserShowCursor");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserShowCursor(WinBool show) noexcept
{
    const auto fn = ResolveNtUserShowCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(show);
}

/// @brief Win32k/DXGK system call `NtUserShowOwnedPopups` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15A7, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param show [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowOwnedPopups` (0x2B7930), ordinal 1480, source `sdk_header:WinUser.h(ShowOwnedPopups)`.
using TFnNtUserShowOwnedPopups = WinBool(CBNT_NTAPI*)(HWND wnd, WinBool show);
/// @brief Dynamically resolves `NtUserShowOwnedPopups` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowOwnedPopups, NativeError> ResolveNtUserShowOwnedPopups() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowOwnedPopups>(s_cache, ModuleNames::Win32u, "NtUserShowOwnedPopups");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowOwnedPopups(HWND wnd, WinBool show) noexcept
{
    const auto fn = ResolveNtUserShowOwnedPopups();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, show);
}

/// @brief Win32k/DXGK system call `NtUserShowScrollBar` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1038, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param bar [in] Source type `int`.
/// @param show [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowScrollBar` (0x104BE0), ordinal 1481, source `sdk_header:WinUser.h(ShowScrollBar)`.
using TFnNtUserShowScrollBar = WinBool(CBNT_NTAPI*)(HWND wnd, std::int32_t bar, WinBool show);
/// @brief Dynamically resolves `NtUserShowScrollBar` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowScrollBar, NativeError> ResolveNtUserShowScrollBar() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowScrollBar>(s_cache, ModuleNames::Win32u, "NtUserShowScrollBar");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowScrollBar(HWND wnd, std::int32_t bar, WinBool show) noexcept
{
    const auto fn = ResolveNtUserShowScrollBar();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, bar, show);
}

/// @brief Win32k/DXGK system call `NtUserShowStartGlass` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A8, `sa=0`).
/// @param startGlassContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowStartGlass` (0x2B79E0), ordinal 1482, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShowStartGlass = WinBool(CBNT_NTAPI*)(ULongPtr startGlassContext);
/// @brief Dynamically resolves `NtUserShowStartGlass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowStartGlass, NativeError> ResolveNtUserShowStartGlass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowStartGlass>(s_cache, ModuleNames::Win32u, "NtUserShowStartGlass");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowStartGlass(ULongPtr startGlassContext) noexcept
{
    const auto fn = ResolveNtUserShowStartGlass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(startGlassContext);
}

/// @brief Win32k/DXGK system call `NtUserShowSystemCursor` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15A9, `sa=0`).
/// @param systemCursorContext [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowSystemCursor` (0x2B7A30), ordinal 1483, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShowSystemCursor = WinBool(CBNT_NTAPI*)(ULongPtr systemCursorContext);
/// @brief Dynamically resolves `NtUserShowSystemCursor` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowSystemCursor, NativeError> ResolveNtUserShowSystemCursor() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowSystemCursor>(s_cache, ModuleNames::Win32u, "NtUserShowSystemCursor");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowSystemCursor(ULongPtr systemCursorContext) noexcept
{
    const auto fn = ResolveNtUserShowSystemCursor();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(systemCursorContext);
}

/// @brief Win32k/DXGK system call `NtUserShowWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1052, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param cmdShow [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowWindow` (0x105560), ordinal 1484, source `sdk_header:WinUser.h(ShowWindow)`.
using TFnNtUserShowWindow = WinBool(CBNT_NTAPI*)(HWND wnd, std::int32_t cmdShow);
/// @brief Dynamically resolves `NtUserShowWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowWindow, NativeError> ResolveNtUserShowWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowWindow>(s_cache, ModuleNames::Win32u, "NtUserShowWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowWindow(HWND wnd, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveNtUserShowWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, cmdShow);
}

/// @brief Win32k/DXGK system call `NtUserShowWindowAsync` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1106, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param cmdShow [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserShowWindowAsync` (0xD8C00), ordinal 1485, source `sdk_header:WinUser.h(ShowWindowAsync)`.
using TFnNtUserShowWindowAsync = WinBool(CBNT_NTAPI*)(HWND wnd, std::int32_t cmdShow);
/// @brief Dynamically resolves `NtUserShowWindowAsync` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShowWindowAsync, NativeError> ResolveNtUserShowWindowAsync() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShowWindowAsync>(s_cache, ModuleNames::Win32u, "NtUserShowWindowAsync");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserShowWindowAsync(HWND wnd, std::int32_t cmdShow) noexcept
{
    const auto fn = ResolveNtUserShowWindowAsync();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, cmdShow);
}

/// @brief Win32k/DXGK system call `NtUserShutdownBlockReasonCreate` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15AA, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param inputBuffer [in] Source type `const void*`.
/// @param inputBufferLength [in,optional] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShutdownBlockReasonCreate` (0x12F9A0), ordinal 1486, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShutdownBlockReasonCreate = ULongPtr(CBNT_NTAPI*)(
    HWND windowHandle,
    const void* inputBuffer,
    std::uint32_t inputBufferLength);
/// @brief Dynamically resolves `NtUserShutdownBlockReasonCreate` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShutdownBlockReasonCreate, NativeError> ResolveNtUserShutdownBlockReasonCreate() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShutdownBlockReasonCreate>(s_cache, ModuleNames::Win32u, "NtUserShutdownBlockReasonCreate");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShutdownBlockReasonCreate(
    HWND windowHandle,
    const void* inputBuffer,
    std::uint32_t inputBufferLength) noexcept
{
    const auto fn = ResolveNtUserShutdownBlockReasonCreate();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputBuffer, inputBufferLength);
}

/// @brief Win32k/DXGK system call `NtUserShutdownBlockReasonQuery` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15AB, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param outputBuffer [out,optional] Source type `PVOID`.
/// @param outputPointer [out] Source type `PVOID`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShutdownBlockReasonQuery` (0x1CDCA0), ordinal 1487, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShutdownBlockReasonQuery = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, void* outputBuffer, void* outputPointer);
/// @brief Dynamically resolves `NtUserShutdownBlockReasonQuery` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShutdownBlockReasonQuery, NativeError> ResolveNtUserShutdownBlockReasonQuery() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShutdownBlockReasonQuery>(s_cache, ModuleNames::Win32u, "NtUserShutdownBlockReasonQuery");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShutdownBlockReasonQuery(HWND windowHandle, void* outputBuffer, void* outputPointer) noexcept
{
    const auto fn = ResolveNtUserShutdownBlockReasonQuery();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer, outputPointer);
}

/// @brief Win32k/DXGK system call `NtUserShutdownReasonDestroy` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15AC, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserShutdownReasonDestroy` (0x222CA0), ordinal 1488, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserShutdownReasonDestroy = ULongPtr(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserShutdownReasonDestroy` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserShutdownReasonDestroy, NativeError> ResolveNtUserShutdownReasonDestroy() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserShutdownReasonDestroy>(s_cache, ModuleNames::Win32u, "NtUserShutdownReasonDestroy");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserShutdownReasonDestroy(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserShutdownReasonDestroy();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserSignalRedirectionStartComplete` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15AD, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSignalRedirectionStartComplete` (0x281400), ordinal 1489, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSignalRedirectionStartComplete = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserSignalRedirectionStartComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSignalRedirectionStartComplete, NativeError> ResolveNtUserSignalRedirectionStartComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSignalRedirectionStartComplete>(s_cache, ModuleNames::Win32u, "NtUserSignalRedirectionStartComplete");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSignalRedirectionStartComplete() noexcept
{
    const auto fn = ResolveNtUserSignalRedirectionStartComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserSlicerControl` (manual-audited, Build 10.0.26340.10032 ref SSN 0x15AE, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param command [in] Source type `ULONG`.
/// @param data [in,out,optional] Source type `PVOID`.
/// @param dataSize [in] Source type `ULONG`.
/// @return `std::uint32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserSlicerControl` (0x1D1E60), ordinal 1490, source `manual_kernel_audit`.
using TFnNtUserSlicerControl = std::uint32_t(CBNT_NTAPI*)(HWND hwnd, std::uint32_t command, void* data, std::uint32_t dataSize);
/// @brief Dynamically resolves `NtUserSlicerControl` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSlicerControl, NativeError> ResolveNtUserSlicerControl() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSlicerControl>(s_cache, ModuleNames::Win32u, "NtUserSlicerControl");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeNtUserSlicerControl(HWND hwnd, std::uint32_t command, void* data, std::uint32_t dataSize) noexcept
{
    const auto fn = ResolveNtUserSlicerControl();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hwnd, command, data, dataSize);
}

/// @brief Win32k/DXGK system call `NtUserSoundSentry` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15AF, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSoundSentry` (0x34F20), ordinal 1491, source `sdk_header:WinUser.h(SoundSentry)`.
using TFnNtUserSoundSentry = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserSoundSentry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSoundSentry, NativeError> ResolveNtUserSoundSentry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSoundSentry>(s_cache, ModuleNames::Win32u, "NtUserSoundSentry");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSoundSentry() noexcept
{
    const auto fn = ResolveNtUserSoundSentry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserStopAndEndInertia` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B0, `sa=0`).
/// @param andEndInertiaContext [in] Source type `ULONG_PTR`.
/// @param value [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserStopAndEndInertia` (0x1DD450), ordinal 1492, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserStopAndEndInertia = ULongPtr(CBNT_NTAPI*)(ULongPtr andEndInertiaContext, std::uint32_t value);
/// @brief Dynamically resolves `NtUserStopAndEndInertia` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserStopAndEndInertia, NativeError> ResolveNtUserStopAndEndInertia() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserStopAndEndInertia>(s_cache, ModuleNames::Win32u, "NtUserStopAndEndInertia");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserStopAndEndInertia(ULongPtr andEndInertiaContext, std::uint32_t value) noexcept
{
    const auto fn = ResolveNtUserStopAndEndInertia();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(andEndInertiaContext, value);
}

/// @brief Win32k/DXGK system call `NtUserSuppressWindowDisplayChange` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B1, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param enabled [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSuppressWindowDisplayChange` (0x2B7AA0), ordinal 1494, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSuppressWindowDisplayChange = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserSuppressWindowDisplayChange` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSuppressWindowDisplayChange, NativeError> ResolveNtUserSuppressWindowDisplayChange() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSuppressWindowDisplayChange>(s_cache, ModuleNames::Win32u, "NtUserSuppressWindowDisplayChange");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSuppressWindowDisplayChange(HWND windowHandle, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserSuppressWindowDisplayChange();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, enabled);
}

/// @brief Win32k/DXGK system call `NtUserSwapMouseButton` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15B2, `sa=0`).
/// @param swap [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSwapMouseButton` (0x2103B0), ordinal 1495, source `sdk_header:WinUser.h(SwapMouseButton)`.
using TFnNtUserSwapMouseButton = WinBool(CBNT_NTAPI*)(WinBool swap);
/// @brief Dynamically resolves `NtUserSwapMouseButton` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSwapMouseButton, NativeError> ResolveNtUserSwapMouseButton() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSwapMouseButton>(s_cache, ModuleNames::Win32u, "NtUserSwapMouseButton");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSwapMouseButton(WinBool swap) noexcept
{
    const auto fn = ResolveNtUserSwapMouseButton();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(swap);
}

/// @brief Win32k/DXGK system call `NtUserSwitchDesktop` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B3, `sa=0`).
/// @param desktop [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserSwitchDesktop` (0x2B7C90), ordinal 1496, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserSwitchDesktop = ULongPtr(CBNT_NTAPI*)(NtHandle desktop, ULongPtr enabled, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserSwitchDesktop` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSwitchDesktop, NativeError> ResolveNtUserSwitchDesktop() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSwitchDesktop>(s_cache, ModuleNames::Win32u, "NtUserSwitchDesktop");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserSwitchDesktop(NtHandle desktop, ULongPtr enabled, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserSwitchDesktop();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(desktop, enabled, parameter);
}

/// @brief Win32k/DXGK system call `NtUserSwitchToThisWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15B4, `sa=0`).
/// @param hwnd [in] Source type `HWND`.
/// @param altTabSwitch [in] Source type `BOOL`.
/// @return `void`
/// @note Kernel stub: `win32kfull.sys!NtUserSwitchToThisWindow` (0x2B7DD0), ordinal 1497, source `sdk_header:WinUser.h(SwitchToThisWindow)`.
using TFnNtUserSwitchToThisWindow = void(CBNT_NTAPI*)(HWND hwnd, WinBool altTabSwitch);
/// @brief Dynamically resolves `NtUserSwitchToThisWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSwitchToThisWindow, NativeError> ResolveNtUserSwitchToThisWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSwitchToThisWindow>(s_cache, ModuleNames::Win32u, "NtUserSwitchToThisWindow");
}
[[nodiscard]] inline std::expected<void, NativeError> InvokeNtUserSwitchToThisWindow(HWND hwnd, WinBool altTabSwitch) noexcept
{
    const auto fn = ResolveNtUserSwitchToThisWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    (*fn)(hwnd, altTabSwitch);
    return {};
}

/// @brief Win32k/DXGK system call `NtUserSystemParametersInfo` (manual-audited, Build 10.0.26340.10032 ref SSN 0x103D, `sa=0`).
/// @param action [in] Source type `ULONG`.
/// @param param [in] Source type `ULONG`.
/// @param parameterValue [in,out,optional] Source type `PVOID`.
/// @param winIni [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserSystemParametersInfo` (0x191D60), ordinal 1498, source `manual_kernel_audit`.
using TFnNtUserSystemParametersInfo = WinBool(CBNT_NTAPI*)(
    std::uint32_t action,
    std::uint32_t param,
    void* parameterValue,
    std::uint32_t winIni);
/// @brief Dynamically resolves `NtUserSystemParametersInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSystemParametersInfo, NativeError> ResolveNtUserSystemParametersInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSystemParametersInfo>(s_cache, ModuleNames::Win32u, "NtUserSystemParametersInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSystemParametersInfo(
    std::uint32_t action,
    std::uint32_t param,
    void* parameterValue,
    std::uint32_t winIni) noexcept
{
    const auto fn = ResolveNtUserSystemParametersInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(action, param, parameterValue, winIni);
}

/// @brief Win32k/DXGK system call `NtUserSystemParametersInfoForDpi` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15B5, `sa=1`).
/// @param uiAction [in] Source type `UINT`.
/// @param uiParam [in] Source type `UINT`.
/// @param param [in] Source type `PVOID`.
/// @param winIni [in] Source type `UINT`.
/// @param dpi [in] Source type `UINT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserSystemParametersInfoForDpi` (0xCEA40), ordinal 1499, source `sdk_header:WinUser.h(SystemParametersInfoForDpi)`.
using TFnNtUserSystemParametersInfoForDpi = WinBool(CBNT_NTAPI*)(
    std::uint32_t uiAction,
    std::uint32_t uiParam,
    void* param,
    std::uint32_t winIni,
    std::uint32_t dpi);
/// @brief Dynamically resolves `NtUserSystemParametersInfoForDpi` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSystemParametersInfoForDpi, NativeError> ResolveNtUserSystemParametersInfoForDpi() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSystemParametersInfoForDpi>(s_cache, ModuleNames::Win32u, "NtUserSystemParametersInfoForDpi");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserSystemParametersInfoForDpi(
    std::uint32_t uiAction,
    std::uint32_t uiParam,
    void* param,
    std::uint32_t winIni,
    std::uint32_t dpi) noexcept
{
    const auto fn = ResolveNtUserSystemParametersInfoForDpi();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(uiAction, uiParam, param, winIni, dpi);
}

/// @brief Win32k/DXGK system call `NtUserTestForInteractiveUser` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B6, `sa=0`).
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserTestForInteractiveUser` (0x2B7E80), ordinal 1500, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserTestForInteractiveUser = ULongPtr(CBNT_NTAPI*)(const void* inputBuffer);
/// @brief Dynamically resolves `NtUserTestForInteractiveUser` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTestForInteractiveUser, NativeError> ResolveNtUserTestForInteractiveUser() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTestForInteractiveUser>(s_cache, ModuleNames::Win32u, "NtUserTestForInteractiveUser");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserTestForInteractiveUser(const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserTestForInteractiveUser();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserThreadMessageQueueAttached` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B7, `sa=0`).
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserThreadMessageQueueAttached` (0x18C050), ordinal 1501, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserThreadMessageQueueAttached = ULongPtr(CBNT_NTAPI*)(ULongPtr enabled);
/// @brief Dynamically resolves `NtUserThreadMessageQueueAttached` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserThreadMessageQueueAttached, NativeError> ResolveNtUserThreadMessageQueueAttached() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserThreadMessageQueueAttached>(s_cache, ModuleNames::Win32u, "NtUserThreadMessageQueueAttached");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserThreadMessageQueueAttached(ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserThreadMessageQueueAttached();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(enabled);
}

/// @brief Win32k/DXGK system call `NtUserThunkedMenuInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10F4, `sa=0`).
/// @param menuHandle [in] Source type `HMENU`.
/// @param inputBuffer [in] Source type `const void*`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserThunkedMenuInfo` (0x259E30), ordinal 1502, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserThunkedMenuInfo = ULongPtr(CBNT_NTAPI*)(HMENU menuHandle, const void* inputBuffer);
/// @brief Dynamically resolves `NtUserThunkedMenuInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserThunkedMenuInfo, NativeError> ResolveNtUserThunkedMenuInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserThunkedMenuInfo>(s_cache, ModuleNames::Win32u, "NtUserThunkedMenuInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserThunkedMenuInfo(HMENU menuHandle, const void* inputBuffer) noexcept
{
    const auto fn = ResolveNtUserThunkedMenuInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menuHandle, inputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserThunkedMenuItemInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1090, `sa=2`).
/// @param menuHandle [in] Source type `HMENU`.
/// @param check [in] Source type `ULONG`.
/// @param flags [in] Source type `ULONG`.
/// @param enabled [in,optional] Source type `LONG`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @param parameter2 [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserThunkedMenuItemInfo` (0x259F90), ordinal 1503, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserThunkedMenuItemInfo = ULongPtr(CBNT_NTAPI*)(
    HMENU menuHandle,
    std::uint32_t check,
    std::uint32_t flags,
    std::int32_t enabled,
    ULongPtr parameter,
    ULongPtr parameter2);
/// @brief Dynamically resolves `NtUserThunkedMenuItemInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserThunkedMenuItemInfo, NativeError> ResolveNtUserThunkedMenuItemInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserThunkedMenuItemInfo>(s_cache, ModuleNames::Win32u, "NtUserThunkedMenuItemInfo");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserThunkedMenuItemInfo(
    HMENU menuHandle,
    std::uint32_t check,
    std::uint32_t flags,
    std::int32_t enabled,
    ULongPtr parameter,
    ULongPtr parameter2) noexcept
{
    const auto fn = ResolveNtUserThunkedMenuItemInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menuHandle, check, flags, enabled, parameter, parameter2);
}

/// @brief Win32k/DXGK system call `NtUserToUnicodeEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1072, `sa=3`).
/// @param virtKey [out] Source type `PVOID`.
/// @param scanCode [in] Source type `UINT`.
/// @param keyState [in] Source type `const BYTE*`.
/// @param buff [out] Source type `LPWSTR`.
/// @param buff2 [in] Source type `int`.
/// @param flags [in] Source type `UINT`.
/// @param dwhkl [in] Source type `HKL`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kbase.sys!NtUserToUnicodeEx` (0xDBD90), ordinal 1504, source `sdk_header:WinUser.h(ToUnicodeEx)`.
using TFnNtUserToUnicodeEx = std::int32_t(CBNT_NTAPI*)(
    void* virtKey,
    std::uint32_t scanCode,
    const std::uint8_t* keyState,
    wchar_t* buff,
    std::int32_t buff2,
    std::uint32_t flags,
    HKL dwhkl);
/// @brief Dynamically resolves `NtUserToUnicodeEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserToUnicodeEx, NativeError> ResolveNtUserToUnicodeEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserToUnicodeEx>(s_cache, ModuleNames::Win32u, "NtUserToUnicodeEx");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserToUnicodeEx(
    void* virtKey,
    std::uint32_t scanCode,
    const std::uint8_t* keyState,
    wchar_t* buff,
    std::int32_t buff2,
    std::uint32_t flags,
    HKL dwhkl) noexcept
{
    const auto fn = ResolveNtUserToUnicodeEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(virtKey, scanCode, keyState, buff, buff2, flags, dwhkl);
}

/// @brief Win32k/DXGK system call `NtUserTraceLoggingSendMixedModeTelemetry` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15B8, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserTraceLoggingSendMixedModeTelemetry` (0x218F80), ordinal 1505, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserTraceLoggingSendMixedModeTelemetry = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserTraceLoggingSendMixedModeTelemetry` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTraceLoggingSendMixedModeTelemetry, NativeError> ResolveNtUserTraceLoggingSendMixedModeTelemetry() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTraceLoggingSendMixedModeTelemetry>(s_cache, ModuleNames::Win32u, "NtUserTraceLoggingSendMixedModeTelemetry");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserTraceLoggingSendMixedModeTelemetry() noexcept
{
    const auto fn = ResolveNtUserTraceLoggingSendMixedModeTelemetry();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserTrackMouseEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10C8, `sa=0`).
/// @param eventTrack [out] Source type `LPTRACKMOUSEEVENT`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserTrackMouseEvent` (0x1A71C0), ordinal 1506, source `sdk_header:WinUser.h(TrackMouseEvent)`.
using TFnNtUserTrackMouseEvent = WinBool(CBNT_NTAPI*)(void* eventTrack);
/// @brief Dynamically resolves `NtUserTrackMouseEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTrackMouseEvent, NativeError> ResolveNtUserTrackMouseEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTrackMouseEvent>(s_cache, ModuleNames::Win32u, "NtUserTrackMouseEvent");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserTrackMouseEvent(void* eventTrack) noexcept
{
    const auto fn = ResolveNtUserTrackMouseEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(eventTrack);
}

/// @brief Win32k/DXGK system call `NtUserTrackPopupMenuEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15B9, `sa=2`).
/// @param menu [in] Source type `HMENU`.
/// @param flags [in] Source type `UINT`.
/// @param x [in] Source type `int`.
/// @param y [in] Source type `int`.
/// @param hwnd [in] Source type `HWND`.
/// @param trackPopupParams [in,optional] Source type `LPTPMPARAMS`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserTrackPopupMenuEx` (0x25A280), ordinal 1507, source `sdk_header:WinUser.h(TrackPopupMenuEx)`.
using TFnNtUserTrackPopupMenuEx = WinBool(CBNT_NTAPI*)(
    HMENU menu,
    std::uint32_t flags,
    std::int32_t x,
    std::int32_t y,
    HWND hwnd,
    void* trackPopupParams);
/// @brief Dynamically resolves `NtUserTrackPopupMenuEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTrackPopupMenuEx, NativeError> ResolveNtUserTrackPopupMenuEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTrackPopupMenuEx>(s_cache, ModuleNames::Win32u, "NtUserTrackPopupMenuEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserTrackPopupMenuEx(
    HMENU menu,
    std::uint32_t flags,
    std::int32_t x,
    std::int32_t y,
    HWND hwnd,
    void* trackPopupParams) noexcept
{
    const auto fn = ResolveNtUserTrackPopupMenuEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(menu, flags, x, y, hwnd, trackPopupParams);
}

/// @brief Win32k/DXGK system call `NtUserTransformPoint` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15BA, `sa=0`).
/// @param ptScreen [out] Source type `PVOID`.
/// @param optionValue [in] Source type `ULONG`.
/// @param optionValue2 [in] Source type `ULONG`.
/// @param monitorHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserTransformPoint` (0x19B830), ordinal 1508, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserTransformPoint = ULongPtr(CBNT_NTAPI*)(
    void* ptScreen,
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    NtHandle monitorHandle);
/// @brief Dynamically resolves `NtUserTransformPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTransformPoint, NativeError> ResolveNtUserTransformPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTransformPoint>(s_cache, ModuleNames::Win32u, "NtUserTransformPoint");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserTransformPoint(
    void* ptScreen,
    std::uint32_t optionValue,
    std::uint32_t optionValue2,
    NtHandle monitorHandle) noexcept
{
    const auto fn = ResolveNtUserTransformPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ptScreen, optionValue, optionValue2, monitorHandle);
}

/// @brief Win32k/DXGK system call `NtUserTransformRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15BB, `sa=0`).
/// @param rect [out] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param flags2 [in] Source type `ULONG`.
/// @param monitorHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserTransformRect` (0x181540), ordinal 1509, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserTransformRect = ULongPtr(CBNT_NTAPI*)(
    void* rect,
    std::uint32_t flags,
    std::uint32_t flags2,
    NtHandle monitorHandle);
/// @brief Dynamically resolves `NtUserTransformRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTransformRect, NativeError> ResolveNtUserTransformRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTransformRect>(s_cache, ModuleNames::Win32u, "NtUserTransformRect");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserTransformRect(
    void* rect,
    std::uint32_t flags,
    std::uint32_t flags2,
    NtHandle monitorHandle) noexcept
{
    const auto fn = ResolveNtUserTransformRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(rect, flags, flags2, monitorHandle);
}

/// @brief Win32k/DXGK system call `NtUserTranslateAccelerator` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x100F, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param accTable [in] Source type `HACCEL`.
/// @param msg [in] Source type `LPMSG`.
/// @return `std::int32_t`
/// @note Kernel stub: `win32kfull.sys!NtUserTranslateAccelerator` (0x18B2F0), ordinal 1510, source `sdk_header:WinUser.h(TranslateAcceleratorW)`.
using TFnNtUserTranslateAccelerator = std::int32_t(CBNT_NTAPI*)(HWND wnd, HACCEL accTable, void* msg);
/// @brief Dynamically resolves `NtUserTranslateAccelerator` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTranslateAccelerator, NativeError> ResolveNtUserTranslateAccelerator() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTranslateAccelerator>(s_cache, ModuleNames::Win32u, "NtUserTranslateAccelerator");
}
[[nodiscard]] inline std::expected<std::int32_t, NativeError> InvokeNtUserTranslateAccelerator(HWND wnd, HACCEL accTable, void* msg) noexcept
{
    const auto fn = ResolveNtUserTranslateAccelerator();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, accTable, msg);
}

/// @brief Win32k/DXGK system call `NtUserTranslateMessage` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x100B, `sa=0`).
/// @param msg [in] Source type `const void*`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserTranslateMessage` (0x1B0000), ordinal 1511, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserTranslateMessage = ULongPtr(CBNT_NTAPI*)(const void* msg, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserTranslateMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserTranslateMessage, NativeError> ResolveNtUserTranslateMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserTranslateMessage>(s_cache, ModuleNames::Win32u, "NtUserTranslateMessage");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserTranslateMessage(const void* msg, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserTranslateMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(msg, parameter);
}

/// @brief Win32k/DXGK system call `NtUserUndelegateInput` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15BC, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param hdioption [in] Source type `ULONG`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserUndelegateInput` (0x1A9B00), ordinal 1512, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUndelegateInput = ULongPtr(CBNT_NTAPI*)(HWND windowHandle, std::uint32_t hdioption);
/// @brief Dynamically resolves `NtUserUndelegateInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUndelegateInput, NativeError> ResolveNtUserUndelegateInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUndelegateInput>(s_cache, ModuleNames::Win32u, "NtUserUndelegateInput");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserUndelegateInput(HWND windowHandle, std::uint32_t hdioption) noexcept
{
    const auto fn = ResolveNtUserUndelegateInput();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, hdioption);
}

/// @brief Win32k/DXGK system call `NtUserUnhookWinEvent` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10F1, `sa=0`).
/// @param winEventHook [in] Source type `HWINEVENTHOOK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnhookWinEvent` (0x14E7A0), ordinal 1513, source `sdk_header:WinUser.h(UnhookWinEvent)`.
using TFnNtUserUnhookWinEvent = WinBool(CBNT_NTAPI*)(HWINEVENTHOOK winEventHook);
/// @brief Dynamically resolves `NtUserUnhookWinEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnhookWinEvent, NativeError> ResolveNtUserUnhookWinEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnhookWinEvent>(s_cache, ModuleNames::Win32u, "NtUserUnhookWinEvent");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnhookWinEvent(HWINEVENTHOOK winEventHook) noexcept
{
    const auto fn = ResolveNtUserUnhookWinEvent();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(winEventHook);
}

/// @brief Win32k/DXGK system call `NtUserUnhookWindowsHook` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15BD, `sa=0`).
/// @param code [in] Source type `int`.
/// @param filterProc [in] Source type `HOOKPROC`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnhookWindowsHook` (0x2B7F30), ordinal 1514, source `sdk_header:WinUser.h(UnhookWindowsHook)`.
using TFnNtUserUnhookWindowsHook = WinBool(CBNT_NTAPI*)(std::int32_t code, void* filterProc);
/// @brief Dynamically resolves `NtUserUnhookWindowsHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnhookWindowsHook, NativeError> ResolveNtUserUnhookWindowsHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnhookWindowsHook>(s_cache, ModuleNames::Win32u, "NtUserUnhookWindowsHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnhookWindowsHook(std::int32_t code, void* filterProc) noexcept
{
    const auto fn = ResolveNtUserUnhookWindowsHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(code, filterProc);
}

/// @brief Win32k/DXGK system call `NtUserUnhookWindowsHookEx` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1069, `sa=0`).
/// @param hhk [in] Source type `HHOOK`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnhookWindowsHookEx` (0x90D10), ordinal 1515, source `sdk_header:WinUser.h(UnhookWindowsHookEx)`.
using TFnNtUserUnhookWindowsHookEx = WinBool(CBNT_NTAPI*)(HHOOK hhk);
/// @brief Dynamically resolves `NtUserUnhookWindowsHookEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnhookWindowsHookEx, NativeError> ResolveNtUserUnhookWindowsHookEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnhookWindowsHookEx>(s_cache, ModuleNames::Win32u, "NtUserUnhookWindowsHookEx");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnhookWindowsHookEx(HHOOK hhk) noexcept
{
    const auto fn = ResolveNtUserUnhookWindowsHookEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hhk);
}

/// @brief Win32k/DXGK system call `NtUserUnloadKeyboardLayout` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15BE, `sa=0`).
/// @param hkl [in] Source type `HKL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserUnloadKeyboardLayout` (0x1DD550), ordinal 1516, source `sdk_header:WinUser.h(UnloadKeyboardLayout)`.
using TFnNtUserUnloadKeyboardLayout = WinBool(CBNT_NTAPI*)(HKL hkl);
/// @brief Dynamically resolves `NtUserUnloadKeyboardLayout` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnloadKeyboardLayout, NativeError> ResolveNtUserUnloadKeyboardLayout() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnloadKeyboardLayout>(s_cache, ModuleNames::Win32u, "NtUserUnloadKeyboardLayout");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnloadKeyboardLayout(HKL hkl) noexcept
{
    const auto fn = ResolveNtUserUnloadKeyboardLayout();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hkl);
}

/// @brief Win32k/DXGK system call `NtUserUnlockWindowStation` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15BF, `sa=0`).
/// @param windowStationHandle [in] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserUnlockWindowStation` (0x20FF60), ordinal 1517, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUnlockWindowStation = ULongPtr(CBNT_NTAPI*)(NtHandle windowStationHandle);
/// @brief Dynamically resolves `NtUserUnlockWindowStation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnlockWindowStation, NativeError> ResolveNtUserUnlockWindowStation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnlockWindowStation>(s_cache, ModuleNames::Win32u, "NtUserUnlockWindowStation");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserUnlockWindowStation(NtHandle windowStationHandle) noexcept
{
    const auto fn = ResolveNtUserUnlockWindowStation();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowStationHandle);
}

/// @brief Win32k/DXGK system call `NtUserUnregisterClass` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x10AD, `sa=0`).
/// @param classData [in] Source type `ULONG_PTR`.
/// @param instance [in] Source type `PVOID`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnregisterClass` (0x12E490), ordinal 1518, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUnregisterClass = WinBool(CBNT_NTAPI*)(ULongPtr classData, void* instance, void* outputBuffer);
/// @brief Dynamically resolves `NtUserUnregisterClass` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnregisterClass, NativeError> ResolveNtUserUnregisterClass() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnregisterClass>(s_cache, ModuleNames::Win32u, "NtUserUnregisterClass");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnregisterClass(ULongPtr classData, void* instance, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserUnregisterClass();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(classData, instance, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserUnregisterHotKey` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15C0, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param id [in] Source type `int`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnregisterHotKey` (0x1AC0B0), ordinal 1519, source `sdk_header:WinUser.h(UnregisterHotKey)`.
using TFnNtUserUnregisterHotKey = WinBool(CBNT_NTAPI*)(HWND wnd, std::int32_t id);
/// @brief Dynamically resolves `NtUserUnregisterHotKey` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnregisterHotKey, NativeError> ResolveNtUserUnregisterHotKey() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnregisterHotKey>(s_cache, ModuleNames::Win32u, "NtUserUnregisterHotKey");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnregisterHotKey(HWND wnd, std::int32_t id) noexcept
{
    const auto fn = ResolveNtUserUnregisterHotKey();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, id);
}

/// @brief Win32k/DXGK system call `NtUserUnregisterSessionPort` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C1, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kbase.sys!NtUserUnregisterSessionPort` (0x1DD650), ordinal 1520, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserUnregisterSessionPort = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserUnregisterSessionPort` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnregisterSessionPort, NativeError> ResolveNtUserUnregisterSessionPort() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnregisterSessionPort>(s_cache, ModuleNames::Win32u, "NtUserUnregisterSessionPort");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnregisterSessionPort() noexcept
{
    const auto fn = ResolveNtUserUnregisterSessionPort();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserUnregisterUserApiHook` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C2, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUnregisterUserApiHook` (0x2B7F80), ordinal 1521, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUnregisterUserApiHook = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserUnregisterUserApiHook` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUnregisterUserApiHook, NativeError> ResolveNtUserUnregisterUserApiHook() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUnregisterUserApiHook>(s_cache, ModuleNames::Win32u, "NtUserUnregisterUserApiHook");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUnregisterUserApiHook() noexcept
{
    const auto fn = ResolveNtUserUnregisterUserApiHook();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserUpdateClientRect` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C3, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateClientRect` (0x2B7FE0), ordinal 1522, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateClientRect = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserUpdateClientRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateClientRect, NativeError> ResolveNtUserUpdateClientRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateClientRect>(s_cache, ModuleNames::Win32u, "NtUserUpdateClientRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateClientRect(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserUpdateClientRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserUpdateDefaultDesktopThumbnail` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C4, `sa=1`).
/// @param windowHandle [in,optional] Source type `HWND`.
/// @param inputData [in] Source type `ULONG_PTR`.
/// @param inputData2 [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateDefaultDesktopThumbnail` (0x2B8090), ordinal 1523, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateDefaultDesktopThumbnail = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr inputData,
    ULongPtr inputData2,
    ULongPtr length,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserUpdateDefaultDesktopThumbnail` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateDefaultDesktopThumbnail, NativeError> ResolveNtUserUpdateDefaultDesktopThumbnail() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateDefaultDesktopThumbnail>(s_cache, ModuleNames::Win32u, "NtUserUpdateDefaultDesktopThumbnail");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateDefaultDesktopThumbnail(
    HWND windowHandle,
    ULongPtr inputData,
    ULongPtr inputData2,
    ULongPtr length,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserUpdateDefaultDesktopThumbnail();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, inputData, inputData2, length, parameter);
}

/// @brief Win32k/DXGK system call `NtUserUpdateInputContext` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C5, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param updateinputcontextclass [in] Source type `ULONG`.
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateInputContext` (0x1DC200), ordinal 1524, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateInputContext = WinBool(CBNT_NTAPI*)(
    NtHandle objectHandle,
    std::uint32_t updateinputcontextclass,
    HWND windowHandle);
/// @brief Dynamically resolves `NtUserUpdateInputContext` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateInputContext, NativeError> ResolveNtUserUpdateInputContext() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateInputContext>(s_cache, ModuleNames::Win32u, "NtUserUpdateInputContext");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateInputContext(
    NtHandle objectHandle,
    std::uint32_t updateinputcontextclass,
    HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserUpdateInputContext();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, updateinputcontextclass, windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserUpdateInstance` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C6, `sa=0`).
/// @param objectHandle [in] Source type `HANDLE`.
/// @param outputPointer [out] Source type `PVOID`.
/// @param parameter [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateInstance` (0x2B8210), ordinal 1525, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateInstance = WinBool(CBNT_NTAPI*)(NtHandle objectHandle, void* outputPointer, ULongPtr parameter);
/// @brief Dynamically resolves `NtUserUpdateInstance` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateInstance, NativeError> ResolveNtUserUpdateInstance() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateInstance>(s_cache, ModuleNames::Win32u, "NtUserUpdateInstance");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateInstance(NtHandle objectHandle, void* outputPointer, ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserUpdateInstance();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(objectHandle, outputPointer, parameter);
}

/// @brief Win32k/DXGK system call `NtUserUpdateLayeredWindow` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C7, `sa=6`).
/// @param windowHandle [in] Source type `HWND`.
/// @param hdcDst [in] Source type `HDC`.
/// @param pptDst [in,optional] Source type `PVOID`.
/// @param psize [in,optional] Source type `PVOID`.
/// @param dcHandle [in] Source type `HDC`.
/// @param bwl [in,out,optional] Source type `PVOID`.
/// @param crKey [in] Source type `ULONG_PTR`.
/// @param pblend [in] Source type `PVOID`.
/// @param flags [in] Source type `ULONG`.
/// @param parameter [in,optional] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateLayeredWindow` (0x20090), ordinal 1526, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateLayeredWindow = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    HDC hdcDst,
    void* pptDst,
    void* psize,
    HDC dcHandle,
    void* bwl,
    ULongPtr crKey,
    void* pblend,
    std::uint32_t flags,
    ULongPtr parameter);
/// @brief Dynamically resolves `NtUserUpdateLayeredWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateLayeredWindow, NativeError> ResolveNtUserUpdateLayeredWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateLayeredWindow>(s_cache, ModuleNames::Win32u, "NtUserUpdateLayeredWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateLayeredWindow(
    HWND windowHandle,
    HDC hdcDst,
    void* pptDst,
    void* psize,
    HDC dcHandle,
    void* bwl,
    ULongPtr crKey,
    void* pblend,
    std::uint32_t flags,
    ULongPtr parameter) noexcept
{
    const auto fn = ResolveNtUserUpdateLayeredWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, hdcDst, pptDst, psize, dcHandle, bwl, crKey, pblend, flags, parameter);
}

/// @brief Win32k/DXGK system call `NtUserUpdatePerUserImmEnabling` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C8, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdatePerUserImmEnabling` (0x2224A0), ordinal 1527, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdatePerUserImmEnabling = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserUpdatePerUserImmEnabling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdatePerUserImmEnabling, NativeError> ResolveNtUserUpdatePerUserImmEnabling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdatePerUserImmEnabling>(s_cache, ModuleNames::Win32u, "NtUserUpdatePerUserImmEnabling");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdatePerUserImmEnabling() noexcept
{
    const auto fn = ResolveNtUserUpdatePerUserImmEnabling();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserUpdatePerUserSystemParameters` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15C9, `sa=0`).
/// @param flags [in] Source type `ULONG`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdatePerUserSystemParameters` (0x21E040), ordinal 1528, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdatePerUserSystemParameters = WinBool(CBNT_NTAPI*)(std::uint32_t flags);
/// @brief Dynamically resolves `NtUserUpdatePerUserSystemParameters` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdatePerUserSystemParameters, NativeError> ResolveNtUserUpdatePerUserSystemParameters() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdatePerUserSystemParameters>(s_cache, ModuleNames::Win32u, "NtUserUpdatePerUserSystemParameters");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdatePerUserSystemParameters(std::uint32_t flags) noexcept
{
    const auto fn = ResolveNtUserUpdatePerUserSystemParameters();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(flags);
}

/// @brief Win32k/DXGK system call `NtUserUpdateWindow` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15CA, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateWindow` (0x22F860), ordinal 1529, source `sdk_header:WinUser.h(UpdateWindow)`.
using TFnNtUserUpdateWindow = WinBool(CBNT_NTAPI*)(HWND wnd);
/// @brief Dynamically resolves `NtUserUpdateWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateWindow, NativeError> ResolveNtUserUpdateWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateWindow>(s_cache, ModuleNames::Win32u, "NtUserUpdateWindow");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateWindow(HWND wnd) noexcept
{
    const auto fn = ResolveNtUserUpdateWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd);
}

/// @brief Win32k/DXGK system call `NtUserUpdateWindowInputSinkHints` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15CB, `sa=0`).
/// @param windowHandle [in] Source type `const void*`.
/// @param outputBuffer [in,out] Source type `PVOID`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateWindowInputSinkHints` (0x1EBBF0), ordinal 1530, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateWindowInputSinkHints = WinBool(CBNT_NTAPI*)(const void* windowHandle, void* outputBuffer);
/// @brief Dynamically resolves `NtUserUpdateWindowInputSinkHints` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateWindowInputSinkHints, NativeError> ResolveNtUserUpdateWindowInputSinkHints() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateWindowInputSinkHints>(s_cache, ModuleNames::Win32u, "NtUserUpdateWindowInputSinkHints");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateWindowInputSinkHints(const void* windowHandle, void* outputBuffer) noexcept
{
    const auto fn = ResolveNtUserUpdateWindowInputSinkHints();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, outputBuffer);
}

/// @brief Win32k/DXGK system call `NtUserUpdateWindowTrackingInfo` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15CC, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param windowTrackingInfoInfo [in] Source type `ULONG_PTR`.
/// @param windowTrackingInfoInfo2 [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateWindowTrackingInfo` (0x2B82E0), ordinal 1531, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateWindowTrackingInfo = WinBool(CBNT_NTAPI*)(
    HWND windowHandle,
    ULongPtr windowTrackingInfoInfo,
    ULongPtr windowTrackingInfoInfo2);
/// @brief Dynamically resolves `NtUserUpdateWindowTrackingInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateWindowTrackingInfo, NativeError> ResolveNtUserUpdateWindowTrackingInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateWindowTrackingInfo>(s_cache, ModuleNames::Win32u, "NtUserUpdateWindowTrackingInfo");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateWindowTrackingInfo(
    HWND windowHandle,
    ULongPtr windowTrackingInfoInfo,
    ULongPtr windowTrackingInfoInfo2) noexcept
{
    const auto fn = ResolveNtUserUpdateWindowTrackingInfo();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, windowTrackingInfoInfo, windowTrackingInfoInfo2);
}

/// @brief Win32k/DXGK system call `NtUserUpdateWindows` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15CD, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @param regionHandle [in] Source type `HRGN`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUpdateWindows` (0x2B8480), ordinal 1532, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUpdateWindows = WinBool(CBNT_NTAPI*)(HWND windowHandle, HRGN regionHandle);
/// @brief Dynamically resolves `NtUserUpdateWindows` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUpdateWindows, NativeError> ResolveNtUserUpdateWindows() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUpdateWindows>(s_cache, ModuleNames::Win32u, "NtUserUpdateWindows");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUpdateWindows(HWND windowHandle, HRGN regionHandle) noexcept
{
    const auto fn = ResolveNtUserUpdateWindows();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle, regionHandle);
}

/// @brief Win32k/DXGK system call `NtUserUserHandleGrantAccess` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15CE, `sa=0`).
/// @param hUserHandle [in] Source type `HANDLE`.
/// @param job [in] Source type `HANDLE`.
/// @param grant [in] Source type `BOOL`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserUserHandleGrantAccess` (0x2B8520), ordinal 1533, source `sdk_header:WinUser.h(UserHandleGrantAccess)`.
using TFnNtUserUserHandleGrantAccess = WinBool(CBNT_NTAPI*)(NtHandle hUserHandle, NtHandle job, WinBool grant);
/// @brief Dynamically resolves `NtUserUserHandleGrantAccess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUserHandleGrantAccess, NativeError> ResolveNtUserUserHandleGrantAccess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUserHandleGrantAccess>(s_cache, ModuleNames::Win32u, "NtUserUserHandleGrantAccess");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserUserHandleGrantAccess(NtHandle hUserHandle, NtHandle job, WinBool grant) noexcept
{
    const auto fn = ResolveNtUserUserHandleGrantAccess();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(hUserHandle, job, grant);
}

/// @brief Win32k/DXGK system call `NtUserUserPowerCalloutWorker` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15CF, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserUserPowerCalloutWorker` (0x1C9450), ordinal 1534, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserUserPowerCalloutWorker = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserUserPowerCalloutWorker` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserUserPowerCalloutWorker, NativeError> ResolveNtUserUserPowerCalloutWorker() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserUserPowerCalloutWorker>(s_cache, ModuleNames::Win32u, "NtUserUserPowerCalloutWorker");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserUserPowerCalloutWorker() noexcept
{
    const auto fn = ResolveNtUserUserPowerCalloutWorker();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserValidateHandleSecure` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D0, `sa=0`).
/// @param windowHandle [in] Source type `HWND`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserValidateHandleSecure` (0x1A6260), ordinal 1535, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserValidateHandleSecure = WinBool(CBNT_NTAPI*)(HWND windowHandle);
/// @brief Dynamically resolves `NtUserValidateHandleSecure` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserValidateHandleSecure, NativeError> ResolveNtUserValidateHandleSecure() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserValidateHandleSecure>(s_cache, ModuleNames::Win32u, "NtUserValidateHandleSecure");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserValidateHandleSecure(HWND windowHandle) noexcept
{
    const auto fn = ResolveNtUserValidateHandleSecure();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(windowHandle);
}

/// @brief Win32k/DXGK system call `NtUserValidateRect` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x10BB, `sa=0`).
/// @param wnd [in,optional] Source type `HWND`.
/// @param rect [in,optional] Source type `const RECT*`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserValidateRect` (0x1C13B0), ordinal 1536, source `sdk_header:WinUser.h(ValidateRect)`.
using TFnNtUserValidateRect = WinBool(CBNT_NTAPI*)(HWND wnd, const RECT* rect);
/// @brief Dynamically resolves `NtUserValidateRect` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserValidateRect, NativeError> ResolveNtUserValidateRect() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserValidateRect>(s_cache, ModuleNames::Win32u, "NtUserValidateRect");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserValidateRect(HWND wnd, const RECT* rect) noexcept
{
    const auto fn = ResolveNtUserValidateRect();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rect);
}

/// @brief Win32k/DXGK system call `NtUserValidateRgn` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15D1, `sa=0`).
/// @param wnd [in] Source type `HWND`.
/// @param rgn [in] Source type `HRGN`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserValidateRgn` (0x245D50), ordinal 1537, source `sdk_header:WinUser.h(ValidateRgn)`.
using TFnNtUserValidateRgn = WinBool(CBNT_NTAPI*)(HWND wnd, HRGN rgn);
/// @brief Dynamically resolves `NtUserValidateRgn` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserValidateRgn, NativeError> ResolveNtUserValidateRgn() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserValidateRgn>(s_cache, ModuleNames::Win32u, "NtUserValidateRgn");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserValidateRgn(HWND wnd, HRGN rgn) noexcept
{
    const auto fn = ResolveNtUserValidateRgn();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(wnd, rgn);
}

/// @brief Win32k/DXGK system call `NtUserValidateTimerCallback` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1014, `sa=0`).
/// @param timerCallback [in] Source type `ULONG_PTR`.
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserValidateTimerCallback` (0x158DA0), ordinal 1538, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserValidateTimerCallback = WinBool(CBNT_NTAPI*)(ULongPtr timerCallback);
/// @brief Dynamically resolves `NtUserValidateTimerCallback` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserValidateTimerCallback, NativeError> ResolveNtUserValidateTimerCallback() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserValidateTimerCallback>(s_cache, ModuleNames::Win32u, "NtUserValidateTimerCallback");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserValidateTimerCallback(ULongPtr timerCallback) noexcept
{
    const auto fn = ResolveNtUserValidateTimerCallback();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(timerCallback);
}

/// @brief Win32k/DXGK system call `NtUserVkKeyScanEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x1024, `sa=0`).
/// @param ch [in] Source type `WCHAR`.
/// @param dwhkl [in] Source type `HANDLE`.
/// @param enabled [in,optional] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kbase.sys!NtUserVkKeyScanEx` (0xB7400), ordinal 1539, source `kernel_binary_inferred:win32kbase.sys`.
using TFnNtUserVkKeyScanEx = ULongPtr(CBNT_NTAPI*)(wchar_t ch, NtHandle dwhkl, ULongPtr enabled);
/// @brief Dynamically resolves `NtUserVkKeyScanEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserVkKeyScanEx, NativeError> ResolveNtUserVkKeyScanEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserVkKeyScanEx>(s_cache, ModuleNames::Win32u, "NtUserVkKeyScanEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserVkKeyScanEx(wchar_t ch, NtHandle dwhkl, ULongPtr enabled) noexcept
{
    const auto fn = ResolveNtUserVkKeyScanEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(ch, dwhkl, enabled);
}

/// @brief Win32k/DXGK system call `NtUserWaitAvailableMessageEx` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D2, `sa=0`).
/// @param availableMessageContext [in] Source type `ULONG_PTR`.
/// @param length [in] Source type `ULONG_PTR`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserWaitAvailableMessageEx` (0x2B87E0), ordinal 1542, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserWaitAvailableMessageEx = ULongPtr(CBNT_NTAPI*)(ULongPtr availableMessageContext, ULongPtr length);
/// @brief Dynamically resolves `NtUserWaitAvailableMessageEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWaitAvailableMessageEx, NativeError> ResolveNtUserWaitAvailableMessageEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWaitAvailableMessageEx>(s_cache, ModuleNames::Win32u, "NtUserWaitAvailableMessageEx");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserWaitAvailableMessageEx(ULongPtr availableMessageContext, ULongPtr length) noexcept
{
    const auto fn = ResolveNtUserWaitAvailableMessageEx();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(availableMessageContext, length);
}

/// @brief Win32k/DXGK system call `NtUserWaitForInputIdle` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D3, `sa=0`).
/// @param process [in] Source type `HANDLE`.
/// @param milliseconds [in] Source type `ULONG`.
/// @param process2 [in,optional] Source type `HANDLE`.
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserWaitForInputIdle` (0x15EE70), ordinal 1543, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserWaitForInputIdle = ULongPtr(CBNT_NTAPI*)(NtHandle process, std::uint32_t milliseconds, NtHandle process2);
/// @brief Dynamically resolves `NtUserWaitForInputIdle` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWaitForInputIdle, NativeError> ResolveNtUserWaitForInputIdle() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWaitForInputIdle>(s_cache, ModuleNames::Win32u, "NtUserWaitForInputIdle");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserWaitForInputIdle(NtHandle process, std::uint32_t milliseconds, NtHandle process2) noexcept
{
    const auto fn = ResolveNtUserWaitForInputIdle();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(process, milliseconds, process2);
}

/// @brief Win32k/DXGK system call `NtUserWaitForRedirectionStartComplete` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D4, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserWaitForRedirectionStartComplete` (0x2B8840), ordinal 1545, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserWaitForRedirectionStartComplete = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserWaitForRedirectionStartComplete` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWaitForRedirectionStartComplete, NativeError> ResolveNtUserWaitForRedirectionStartComplete() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWaitForRedirectionStartComplete>(s_cache, ModuleNames::Win32u, "NtUserWaitForRedirectionStartComplete");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserWaitForRedirectionStartComplete() noexcept
{
    const auto fn = ResolveNtUserWaitForRedirectionStartComplete();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserWaitMessage` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x100A, `sa=0`).
/// @return `WinBool`
/// @note Kernel stub: `win32kfull.sys!NtUserWaitMessage` (0x3D710), ordinal 1546, source `sdk_header:WinUser.h(WaitMessage)`.
using TFnNtUserWaitMessage = WinBool(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserWaitMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWaitMessage, NativeError> ResolveNtUserWaitMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWaitMessage>(s_cache, ModuleNames::Win32u, "NtUserWaitMessage");
}
[[nodiscard]] inline std::expected<WinBool, NativeError> InvokeNtUserWaitMessage() noexcept
{
    const auto fn = ResolveNtUserWaitMessage();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserWakeRITForShutdown` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D5, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserWakeRITForShutdown` (0x2B8900), ordinal 1547, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserWakeRITForShutdown = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserWakeRITForShutdown` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWakeRITForShutdown, NativeError> ResolveNtUserWakeRITForShutdown() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWakeRITForShutdown>(s_cache, ModuleNames::Win32u, "NtUserWakeRITForShutdown");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserWakeRITForShutdown() noexcept
{
    const auto fn = ResolveNtUserWakeRITForShutdown();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

/// @brief Win32k/DXGK system call `NtUserWindowFromDC` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15D6, `sa=0`).
/// @param dc [in] Source type `HDC`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserWindowFromDC` (0x174500), ordinal 1548, source `sdk_header:WinUser.h(WindowFromDC)`.
using TFnNtUserWindowFromDC = HWND(CBNT_NTAPI*)(HDC dc);
/// @brief Dynamically resolves `NtUserWindowFromDC` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWindowFromDC, NativeError> ResolveNtUserWindowFromDC() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWindowFromDC>(s_cache, ModuleNames::Win32u, "NtUserWindowFromDC");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserWindowFromDC(HDC dc) noexcept
{
    const auto fn = ResolveNtUserWindowFromDC();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(dc);
}

/// @brief Win32k/DXGK system call `NtUserWindowFromPhysicalPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x15D7, `sa=0`).
/// @param point [in] Source type `POINT`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserWindowFromPhysicalPoint` (0x654A0), ordinal 1549, source `sdk_header:WinUser.h(WindowFromPhysicalPoint)`.
using TFnNtUserWindowFromPhysicalPoint = HWND(CBNT_NTAPI*)(POINT point);
/// @brief Dynamically resolves `NtUserWindowFromPhysicalPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWindowFromPhysicalPoint, NativeError> ResolveNtUserWindowFromPhysicalPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWindowFromPhysicalPoint>(s_cache, ModuleNames::Win32u, "NtUserWindowFromPhysicalPoint");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserWindowFromPhysicalPoint(POINT point) noexcept
{
    const auto fn = ResolveNtUserWindowFromPhysicalPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(point);
}

/// @brief Win32k/DXGK system call `NtUserWindowFromPoint` (SDK-verified, Build 10.0.26340.10032 ref SSN 0x1012, `sa=0`).
/// @param point [in] Source type `POINT`.
/// @return `HWND`
/// @note Kernel stub: `win32kfull.sys!NtUserWindowFromPoint` (0x654A0), ordinal 1550, source `sdk_header:WinUser.h(WindowFromPoint)`.
using TFnNtUserWindowFromPoint = HWND(CBNT_NTAPI*)(POINT point);
/// @brief Dynamically resolves `NtUserWindowFromPoint` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWindowFromPoint, NativeError> ResolveNtUserWindowFromPoint() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWindowFromPoint>(s_cache, ModuleNames::Win32u, "NtUserWindowFromPoint");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeNtUserWindowFromPoint(POINT point) noexcept
{
    const auto fn = ResolveNtUserWindowFromPoint();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(point);
}

/// @brief Win32k/DXGK system call `NtUserZapActiveAndFocus` (clean-room kernel binary inference, Build 10.0.26340.10032 ref SSN 0x15D8, `sa=0`).
/// @return `ULongPtr`
/// @note Kernel stub: `win32kfull.sys!NtUserZapActiveAndFocus` (0x233F50), ordinal 1552, source `kernel_binary_inferred:win32kfull.sys`.
using TFnNtUserZapActiveAndFocus = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserZapActiveAndFocus` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserZapActiveAndFocus, NativeError> ResolveNtUserZapActiveAndFocus() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserZapActiveAndFocus>(s_cache, ModuleNames::Win32u, "NtUserZapActiveAndFocus");
}
[[nodiscard]] inline std::expected<ULongPtr, NativeError> InvokeNtUserZapActiveAndFocus() noexcept
{
    const auto fn = ResolveNtUserZapActiveAndFocus();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)();
}

} // namespace CbNt::Native
