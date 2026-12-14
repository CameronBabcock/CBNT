#pragma once

/// @file Win32uExports.h
/// @brief All 54 non-syscall exports in win32u.dll on Windows 11 Build 10.0.26340.10032:
///        7 Build 26340 `ABI_Get_*` accessors, 46 retired `RaiseFailFastException` tombstones
///        (including legacy `NtUserCallNoParam`/`OneParam`/`TwoParam`/`Hwnd*`), and 1 data export
///        (`gDispatchTableValues`).

#include "NtCommon.h"
#include "NtStructs.h"
#include "Win32uTypes.h"

namespace CbNt::Native
{
/// @brief Returns pointer to DPI metrics array at offset +0x1DE8 in Win32k server info (pure pointer arithmetic).
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `const void*` (offset `0x1DE8`, op `lea`).
/// @note Ordinal 1, RVA 0x10A0. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_DpiMetricsArray = const void*(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_DpiMetricsArray` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_DpiMetricsArray, NativeError> ResolveABI_Get_DpiMetricsArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_DpiMetricsArray>(s_cache, ModuleNames::Win32u, "ABI_Get_DpiMetricsArray");
}
[[nodiscard]] inline std::expected<const void*, NativeError> InvokeABI_Get_DpiMetricsArray(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_DpiMetricsArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Reads foreground HWND at offset +0x1DE0 in Win32k server info.
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `HWND` (offset `0x1DE0`, op `mov64`).
/// @note Ordinal 2, RVA 0x1090. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_ForegroundWindow = HWND(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_ForegroundWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_ForegroundWindow, NativeError> ResolveABI_Get_ForegroundWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_ForegroundWindow>(s_cache, ModuleNames::Win32u, "ABI_Get_ForegroundWindow");
}
[[nodiscard]] inline std::expected<HWND, NativeError> InvokeABI_Get_ForegroundWindow(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_ForegroundWindow();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Returns pointer to OEM bitmap set array at offset +0x2388 in Win32k server info (pure pointer arithmetic).
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `const void*` (offset `0x2388`, op `lea`).
/// @note Ordinal 3, RVA 0x10B0. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_OemBitmapSetArray = const void*(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_OemBitmapSetArray` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_OemBitmapSetArray, NativeError> ResolveABI_Get_OemBitmapSetArray() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_OemBitmapSetArray>(s_cache, ModuleNames::Win32u, "ABI_Get_OemBitmapSetArray");
}
[[nodiscard]] inline std::expected<const void*, NativeError> InvokeABI_Get_OemBitmapSetArray(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_OemBitmapSetArray();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Returns pointer to apfnClientWorkerNtDll table at offset +0x1D50 in Win32k server info (pure pointer arithmetic).
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `const void*` (offset `0x1D50`, op `lea`).
/// @note Ordinal 4, RVA 0x1080. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_apfnClientWorkerNtDll = const void*(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_apfnClientWorkerNtDll` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_apfnClientWorkerNtDll, NativeError> ResolveABI_Get_apfnClientWorkerNtDll() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_apfnClientWorkerNtDll>(s_cache, ModuleNames::Win32u, "ABI_Get_apfnClientWorkerNtDll");
}
[[nodiscard]] inline std::expected<const void*, NativeError> InvokeABI_Get_apfnClientWorkerNtDll(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_apfnClientWorkerNtDll();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Reads 32-bit internal cbwndExtra offset value at +0x150 in Win32k server/window info.
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `std::uint32_t` (offset `0x150`, op `mov32`).
/// @note Ordinal 5, RVA 0x10C0. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_cbwndExtraInternal = std::uint32_t(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_cbwndExtraInternal` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_cbwndExtraInternal, NativeError> ResolveABI_Get_cbwndExtraInternal() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_cbwndExtraInternal>(s_cache, ModuleNames::Win32u, "ABI_Get_cbwndExtraInternal");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeABI_Get_cbwndExtraInternal(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_cbwndExtraInternal();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Reads 32-bit current monitor topology ID at offset +0x1D4C in Win32k server info.
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `std::uint32_t` (offset `0x1D4C`, op `mov32`).
/// @note Ordinal 6, RVA 0x1070. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_currentMonitorTopologyId = std::uint32_t(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_currentMonitorTopologyId` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_currentMonitorTopologyId, NativeError> ResolveABI_Get_currentMonitorTopologyId() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_currentMonitorTopologyId>(s_cache, ModuleNames::Win32u, "ABI_Get_currentMonitorTopologyId");
}
[[nodiscard]] inline std::expected<std::uint32_t, NativeError> InvokeABI_Get_currentMonitorTopologyId(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_currentMonitorTopologyId();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Returns pointer to tooltip strings at offset +0x1BB0 in Win32k server info (pure pointer arithmetic).
/// @param serverInfoBase [in] Base pointer to Win32k shared server/window info structure.
/// @return `const void*` (offset `0x1BB0`, op `lea`).
/// @note Ordinal 7, RVA 0x1060. Introduced in Windows 11 26H2 / Build 10.0.26340.10032.
using TFnABI_Get_tooltipStrings = const void*(__cdecl*)(const void* serverInfoBase);
/// @brief Dynamically resolves `ABI_Get_tooltipStrings` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnABI_Get_tooltipStrings, NativeError> ResolveABI_Get_tooltipStrings() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnABI_Get_tooltipStrings>(s_cache, ModuleNames::Win32u, "ABI_Get_tooltipStrings");
}
[[nodiscard]] inline std::expected<const void*, NativeError> InvokeABI_Get_tooltipStrings(const void* serverInfoBase) noexcept
{
    const auto fn = ResolveABI_Get_tooltipStrings();
    if (!fn)
    {
        return std::unexpected{ fn.error() };
    }
    return (*fn)(serverInfoBase);
}

/// @brief Read-only dispatch metadata. Only the initial four bytes have been established on the reference image.
/// @note Ordinal 1555, RVA 0xCE68. Read-only symbol — do NOT invoke as a function.
[[nodiscard]] inline std::expected<const std::uint8_t*, NativeError> ResolvegDispatchTableValues() noexcept
{
    return ResolveDataExport<const std::uint8_t*>(ModuleNames::Win32u, "gDispatchTableValues");
}

/// @brief Retired win32u.dll export `NtCompositionInputThread` (ordinal 10, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtCompositionInputThread` is intentionally omitted.
using TFnNtCompositionInputThread = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtCompositionInputThread` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtCompositionInputThread, NativeError> ResolveNtCompositionInputThread() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtCompositionInputThread>(s_cache, ModuleNames::Win32u, "NtCompositionInputThread");
}

/// @brief Retired win32u.dll export `NtDCompositionGetMaterialProperty` (ordinal 45, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtDCompositionGetMaterialProperty` is intentionally omitted.
using TFnNtDCompositionGetMaterialProperty = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtDCompositionGetMaterialProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionGetMaterialProperty, NativeError> ResolveNtDCompositionGetMaterialProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionGetMaterialProperty>(s_cache, ModuleNames::Win32u, "NtDCompositionGetMaterialProperty");
}

/// @brief Retired win32u.dll export `NtDCompositionSetMaterialProperty` (ordinal 60, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtDCompositionSetMaterialProperty` is intentionally omitted.
using TFnNtDCompositionSetMaterialProperty = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtDCompositionSetMaterialProperty` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtDCompositionSetMaterialProperty, NativeError> ResolveNtDCompositionSetMaterialProperty() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtDCompositionSetMaterialProperty>(s_cache, ModuleNames::Win32u, "NtDCompositionSetMaterialProperty");
}

/// @brief Retired win32u.dll export `NtRIMRegisterForInput` (ordinal 759, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtRIMRegisterForInput` is intentionally omitted.
using TFnNtRIMRegisterForInput = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5,
    ULongPtr reserved6,
    ULongPtr reserved7,
    ULongPtr reserved8,
    ULongPtr reserved9);
/// @brief Dynamically resolves `NtRIMRegisterForInput` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtRIMRegisterForInput, NativeError> ResolveNtRIMRegisterForInput() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtRIMRegisterForInput>(s_cache, ModuleNames::Win32u, "NtRIMRegisterForInput");
}

/// @brief Retired win32u.dll export `NtUserAllowForegroundActivation` (ordinal 791, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserAllowForegroundActivation` is intentionally omitted.
using TFnNtUserAllowForegroundActivation = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserAllowForegroundActivation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserAllowForegroundActivation, NativeError> ResolveNtUserAllowForegroundActivation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserAllowForegroundActivation>(s_cache, ModuleNames::Win32u, "NtUserAllowForegroundActivation");
}

/// @brief Retired win32u.dll export `NtUserCallHwnd` (ordinal 813, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwnd` is intentionally omitted.
using TFnNtUserCallHwnd = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallHwnd` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwnd, NativeError> ResolveNtUserCallHwnd() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwnd>(s_cache, ModuleNames::Win32u, "NtUserCallHwnd");
}

/// @brief Retired win32u.dll export `NtUserCallHwndLock` (ordinal 814, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndLock` is intentionally omitted.
using TFnNtUserCallHwndLock = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallHwndLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndLock, NativeError> ResolveNtUserCallHwndLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndLock>(s_cache, ModuleNames::Win32u, "NtUserCallHwndLock");
}

/// @brief Retired win32u.dll export `NtUserCallHwndLockSafe` (ordinal 815, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndLockSafe` is intentionally omitted.
using TFnNtUserCallHwndLockSafe = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallHwndLockSafe` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndLockSafe, NativeError> ResolveNtUserCallHwndLockSafe() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndLockSafe>(s_cache, ModuleNames::Win32u, "NtUserCallHwndLockSafe");
}

/// @brief Retired win32u.dll export `NtUserCallHwndOpt` (ordinal 816, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndOpt` is intentionally omitted.
using TFnNtUserCallHwndOpt = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallHwndOpt` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndOpt, NativeError> ResolveNtUserCallHwndOpt() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndOpt>(s_cache, ModuleNames::Win32u, "NtUserCallHwndOpt");
}

/// @brief Retired win32u.dll export `NtUserCallHwndParam` (ordinal 817, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndParam` is intentionally omitted.
using TFnNtUserCallHwndParam = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserCallHwndParam` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndParam, NativeError> ResolveNtUserCallHwndParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndParam>(s_cache, ModuleNames::Win32u, "NtUserCallHwndParam");
}

/// @brief Retired win32u.dll export `NtUserCallHwndParamLock` (ordinal 818, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndParamLock` is intentionally omitted.
using TFnNtUserCallHwndParamLock = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserCallHwndParamLock` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndParamLock, NativeError> ResolveNtUserCallHwndParamLock() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndParamLock>(s_cache, ModuleNames::Win32u, "NtUserCallHwndParamLock");
}

/// @brief Retired win32u.dll export `NtUserCallHwndParamLockSafe` (ordinal 819, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndParamLockSafe` is intentionally omitted.
using TFnNtUserCallHwndParamLockSafe = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserCallHwndParamLockSafe` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndParamLockSafe, NativeError> ResolveNtUserCallHwndParamLockSafe() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndParamLockSafe>(s_cache, ModuleNames::Win32u, "NtUserCallHwndParamLockSafe");
}

/// @brief Retired win32u.dll export `NtUserCallHwndSafe` (ordinal 820, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallHwndSafe` is intentionally omitted.
using TFnNtUserCallHwndSafe = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallHwndSafe` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallHwndSafe, NativeError> ResolveNtUserCallHwndSafe() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallHwndSafe>(s_cache, ModuleNames::Win32u, "NtUserCallHwndSafe");
}

/// @brief Retired win32u.dll export `NtUserCallNoParam` (ordinal 823, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallNoParam` is intentionally omitted.
using TFnNtUserCallNoParam = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserCallNoParam` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallNoParam, NativeError> ResolveNtUserCallNoParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallNoParam>(s_cache, ModuleNames::Win32u, "NtUserCallNoParam");
}

/// @brief Retired win32u.dll export `NtUserCallOneParam` (ordinal 824, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallOneParam` is intentionally omitted.
using TFnNtUserCallOneParam = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserCallOneParam` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallOneParam, NativeError> ResolveNtUserCallOneParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallOneParam>(s_cache, ModuleNames::Win32u, "NtUserCallOneParam");
}

/// @brief Retired win32u.dll export `NtUserCallTwoParam` (ordinal 825, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCallTwoParam` is intentionally omitted.
using TFnNtUserCallTwoParam = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserCallTwoParam` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCallTwoParam, NativeError> ResolveNtUserCallTwoParam() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCallTwoParam>(s_cache, ModuleNames::Win32u, "NtUserCallTwoParam");
}

/// @brief Retired win32u.dll export `NtUserCanBrokerForceForeground` (ordinal 826, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCanBrokerForceForeground` is intentionally omitted.
using TFnNtUserCanBrokerForceForeground = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserCanBrokerForceForeground` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCanBrokerForceForeground, NativeError> ResolveNtUserCanBrokerForceForeground() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCanBrokerForceForeground>(s_cache, ModuleNames::Win32u, "NtUserCanBrokerForceForeground");
}

/// @brief Retired win32u.dll export `NtUserCheckAccessForIntegrityLevel` (ordinal 833, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserCheckAccessForIntegrityLevel` is intentionally omitted.
using TFnNtUserCheckAccessForIntegrityLevel = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserCheckAccessForIntegrityLevel` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserCheckAccessForIntegrityLevel, NativeError> ResolveNtUserCheckAccessForIntegrityLevel() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserCheckAccessForIntegrityLevel>(s_cache, ModuleNames::Win32u, "NtUserCheckAccessForIntegrityLevel");
}

/// @brief Retired win32u.dll export `NtUserDeferredDesktopRotation` (ordinal 883, RVA 0x1040).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserDeferredDesktopRotation` is intentionally omitted.
using TFnNtUserDeferredDesktopRotation = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserDeferredDesktopRotation` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDeferredDesktopRotation, NativeError> ResolveNtUserDeferredDesktopRotation() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDeferredDesktopRotation>(s_cache, ModuleNames::Win32u, "NtUserDeferredDesktopRotation");
}

/// @brief Retired win32u.dll export `NtUserDirectedYield` (ordinal 897, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserDirectedYield` is intentionally omitted.
using TFnNtUserDirectedYield = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserDirectedYield` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserDirectedYield, NativeError> ResolveNtUserDirectedYield() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserDirectedYield>(s_cache, ModuleNames::Win32u, "NtUserDirectedYield");
}

/// @brief Retired win32u.dll export `NtUserEnablePerMonitorMenuScaling` (ordinal 940, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserEnablePerMonitorMenuScaling` is intentionally omitted.
using TFnNtUserEnablePerMonitorMenuScaling = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserEnablePerMonitorMenuScaling` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserEnablePerMonitorMenuScaling, NativeError> ResolveNtUserEnablePerMonitorMenuScaling() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserEnablePerMonitorMenuScaling>(s_cache, ModuleNames::Win32u, "NtUserEnablePerMonitorMenuScaling");
}

/// @brief Retired win32u.dll export `NtUserForceMaxTouchpadSensitivityForCurrentProcess` (ordinal 971, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserForceMaxTouchpadSensitivityForCurrentProcess` is intentionally omitted.
using TFnNtUserForceMaxTouchpadSensitivityForCurrentProcess = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserForceMaxTouchpadSensitivityForCurrentProcess` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserForceMaxTouchpadSensitivityForCurrentProcess, NativeError> ResolveNtUserForceMaxTouchpadSensitivityForCurrentProcess() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserForceMaxTouchpadSensitivityForCurrentProcess>(s_cache, ModuleNames::Win32u, "NtUserForceMaxTouchpadSensitivityForCurrentProcess");
}

/// @brief Retired win32u.dll export `NtUserGetAltTabInfo` (ordinal 976, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserGetAltTabInfo` is intentionally omitted.
using TFnNtUserGetAltTabInfo = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5,
    ULongPtr reserved6);
/// @brief Dynamically resolves `NtUserGetAltTabInfo` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetAltTabInfo, NativeError> ResolveNtUserGetAltTabInfo() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetAltTabInfo>(s_cache, ModuleNames::Win32u, "NtUserGetAltTabInfo");
}

/// @brief Retired win32u.dll export `NtUserGetInternalWindowPos` (ordinal 1041, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserGetInternalWindowPos` is intentionally omitted.
using TFnNtUserGetInternalWindowPos = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserGetInternalWindowPos` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetInternalWindowPos, NativeError> ResolveNtUserGetInternalWindowPos() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetInternalWindowPos>(s_cache, ModuleNames::Win32u, "NtUserGetInternalWindowPos");
}

/// @brief Retired win32u.dll export `NtUserGetPrecisionTouchPadConfiguration` (ordinal 1080, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserGetPrecisionTouchPadConfiguration` is intentionally omitted.
using TFnNtUserGetPrecisionTouchPadConfiguration = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserGetPrecisionTouchPadConfiguration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetPrecisionTouchPadConfiguration, NativeError> ResolveNtUserGetPrecisionTouchPadConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetPrecisionTouchPadConfiguration>(s_cache, ModuleNames::Win32u, "NtUserGetPrecisionTouchPadConfiguration");
}

/// @brief Retired win32u.dll export `NtUserGetSuppressedWindowActions` (ordinal 1102, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserGetSuppressedWindowActions` is intentionally omitted.
using TFnNtUserGetSuppressedWindowActions = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserGetSuppressedWindowActions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGetSuppressedWindowActions, NativeError> ResolveNtUserGetSuppressedWindowActions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGetSuppressedWindowActions>(s_cache, ModuleNames::Win32u, "NtUserGetSuppressedWindowActions");
}

/// @brief Retired win32u.dll export `NtUserGrantJobUIRestrictionException` (ordinal 1134, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserGrantJobUIRestrictionException` is intentionally omitted.
using TFnNtUserGrantJobUIRestrictionException = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2, ULongPtr reserved3);
/// @brief Dynamically resolves `NtUserGrantJobUIRestrictionException` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserGrantJobUIRestrictionException, NativeError> ResolveNtUserGrantJobUIRestrictionException() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserGrantJobUIRestrictionException>(s_cache, ModuleNames::Win32u, "NtUserGrantJobUIRestrictionException");
}

/// @brief Retired win32u.dll export `NtUserInitTask` (ordinal 1148, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserInitTask` is intentionally omitted.
using TFnNtUserInitTask = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5,
    ULongPtr reserved6,
    ULongPtr reserved7,
    ULongPtr reserved8,
    ULongPtr reserved9,
    ULongPtr reserved10,
    ULongPtr reserved11,
    ULongPtr reserved12);
/// @brief Dynamically resolves `NtUserInitTask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitTask, NativeError> ResolveNtUserInitTask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitTask>(s_cache, ModuleNames::Win32u, "NtUserInitTask");
}

/// @brief Retired win32u.dll export `NtUserInitializePointerDeviceInjection` (ordinal 1155, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserInitializePointerDeviceInjection` is intentionally omitted.
using TFnNtUserInitializePointerDeviceInjection = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5);
/// @brief Dynamically resolves `NtUserInitializePointerDeviceInjection` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializePointerDeviceInjection, NativeError> ResolveNtUserInitializePointerDeviceInjection() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializePointerDeviceInjection>(s_cache, ModuleNames::Win32u, "NtUserInitializePointerDeviceInjection");
}

/// @brief Retired win32u.dll export `NtUserInitializePointerDeviceInjectionEx` (ordinal 1156, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserInitializePointerDeviceInjectionEx` is intentionally omitted.
using TFnNtUserInitializePointerDeviceInjectionEx = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4,
    ULongPtr reserved5,
    ULongPtr reserved6);
/// @brief Dynamically resolves `NtUserInitializePointerDeviceInjectionEx` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInitializePointerDeviceInjectionEx, NativeError> ResolveNtUserInitializePointerDeviceInjectionEx() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInitializePointerDeviceInjectionEx>(s_cache, ModuleNames::Win32u, "NtUserInitializePointerDeviceInjectionEx");
}

/// @brief Retired win32u.dll export `NtUserInternalStartMoveSize` (ordinal 1170, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserInternalStartMoveSize` is intentionally omitted.
using TFnNtUserInternalStartMoveSize = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4);
/// @brief Dynamically resolves `NtUserInternalStartMoveSize` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserInternalStartMoveSize, NativeError> ResolveNtUserInternalStartMoveSize() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserInternalStartMoveSize>(s_cache, ModuleNames::Win32u, "NtUserInternalStartMoveSize");
}

/// @brief Retired win32u.dll export `NtUserIsQueueAttached` (ordinal 1180, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserIsQueueAttached` is intentionally omitted.
using TFnNtUserIsQueueAttached = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserIsQueueAttached` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserIsQueueAttached, NativeError> ResolveNtUserIsQueueAttached() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserIsQueueAttached>(s_cache, ModuleNames::Win32u, "NtUserIsQueueAttached");
}

/// @brief Retired win32u.dll export `NtUserPromotePrimaryPointerToDrag` (ordinal 1251, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserPromotePrimaryPointerToDrag` is intentionally omitted.
using TFnNtUserPromotePrimaryPointerToDrag = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserPromotePrimaryPointerToDrag` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserPromotePrimaryPointerToDrag, NativeError> ResolveNtUserPromotePrimaryPointerToDrag() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserPromotePrimaryPointerToDrag>(s_cache, ModuleNames::Win32u, "NtUserPromotePrimaryPointerToDrag");
}

/// @brief Retired win32u.dll export `NtUserQuerySendMessage` (ordinal 1256, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserQuerySendMessage` is intentionally omitted.
using TFnNtUserQuerySendMessage = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserQuerySendMessage` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserQuerySendMessage, NativeError> ResolveNtUserQuerySendMessage() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserQuerySendMessage>(s_cache, ModuleNames::Win32u, "NtUserQuerySendMessage");
}

/// @brief Retired win32u.dll export `NtUserRegisterPrecisionTouchpadWindow` (ordinal 1284, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserRegisterPrecisionTouchpadWindow` is intentionally omitted.
using TFnNtUserRegisterPrecisionTouchpadWindow = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserRegisterPrecisionTouchpadWindow` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterPrecisionTouchpadWindow, NativeError> ResolveNtUserRegisterPrecisionTouchpadWindow() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterPrecisionTouchpadWindow>(s_cache, ModuleNames::Win32u, "NtUserRegisterPrecisionTouchpadWindow");
}

/// @brief Retired win32u.dll export `NtUserRegisterShellPTPListener` (ordinal 1289, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserRegisterShellPTPListener` is intentionally omitted.
using TFnNtUserRegisterShellPTPListener = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserRegisterShellPTPListener` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterShellPTPListener, NativeError> ResolveNtUserRegisterShellPTPListener() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterShellPTPListener>(s_cache, ModuleNames::Win32u, "NtUserRegisterShellPTPListener");
}

/// @brief Retired win32u.dll export `NtUserRegisterUserHungAppHandlers` (ordinal 1297, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserRegisterUserHungAppHandlers` is intentionally omitted.
using TFnNtUserRegisterUserHungAppHandlers = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserRegisterUserHungAppHandlers` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserRegisterUserHungAppHandlers, NativeError> ResolveNtUserRegisterUserHungAppHandlers() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserRegisterUserHungAppHandlers>(s_cache, ModuleNames::Win32u, "NtUserRegisterUserHungAppHandlers");
}

/// @brief Retired win32u.dll export `NtUserSetCursorContents` (ordinal 1364, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserSetCursorContents` is intentionally omitted.
using TFnNtUserSetCursorContents = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserSetCursorContents` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetCursorContents, NativeError> ResolveNtUserSetCursorContents() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetCursorContents>(s_cache, ModuleNames::Win32u, "NtUserSetCursorContents");
}

/// @brief Retired win32u.dll export `NtUserSetFallbackForeground` (ordinal 1378, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserSetFallbackForeground` is intentionally omitted.
using TFnNtUserSetFallbackForeground = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserSetFallbackForeground` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetFallbackForeground, NativeError> ResolveNtUserSetFallbackForeground() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetFallbackForeground>(s_cache, ModuleNames::Win32u, "NtUserSetFallbackForeground");
}

/// @brief Retired win32u.dll export `NtUserSetPrecisionTouchPadConfiguration` (ordinal 1412, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserSetPrecisionTouchPadConfiguration` is intentionally omitted.
using TFnNtUserSetPrecisionTouchPadConfiguration = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserSetPrecisionTouchPadConfiguration` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetPrecisionTouchPadConfiguration, NativeError> ResolveNtUserSetPrecisionTouchPadConfiguration() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetPrecisionTouchPadConfiguration>(s_cache, ModuleNames::Win32u, "NtUserSetPrecisionTouchPadConfiguration");
}

/// @brief Retired win32u.dll export `NtUserSetWindowArrangement` (ordinal 1450, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserSetWindowArrangement` is intentionally omitted.
using TFnNtUserSetWindowArrangement = ULongPtr(CBNT_NTAPI*)(
    ULongPtr reserved1,
    ULongPtr reserved2,
    ULongPtr reserved3,
    ULongPtr reserved4);
/// @brief Dynamically resolves `NtUserSetWindowArrangement` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSetWindowArrangement, NativeError> ResolveNtUserSetWindowArrangement() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSetWindowArrangement>(s_cache, ModuleNames::Win32u, "NtUserSetWindowArrangement");
}

/// @brief Retired win32u.dll export `NtUserSuppressWindowActions` (ordinal 1493, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserSuppressWindowActions` is intentionally omitted.
using TFnNtUserSuppressWindowActions = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserSuppressWindowActions` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserSuppressWindowActions, NativeError> ResolveNtUserSuppressWindowActions() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserSuppressWindowActions>(s_cache, ModuleNames::Win32u, "NtUserSuppressWindowActions");
}

/// @brief Retired win32u.dll export `NtUserWOWCleanup` (ordinal 1540, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserWOWCleanup` is intentionally omitted.
using TFnNtUserWOWCleanup = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1, ULongPtr reserved2);
/// @brief Dynamically resolves `NtUserWOWCleanup` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWOWCleanup, NativeError> ResolveNtUserWOWCleanup() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWOWCleanup>(s_cache, ModuleNames::Win32u, "NtUserWOWCleanup");
}

/// @brief Retired win32u.dll export `NtUserWOWModuleUnload` (ordinal 1541, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserWOWModuleUnload` is intentionally omitted.
using TFnNtUserWOWModuleUnload = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserWOWModuleUnload` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWOWModuleUnload, NativeError> ResolveNtUserWOWModuleUnload() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWOWModuleUnload>(s_cache, ModuleNames::Win32u, "NtUserWOWModuleUnload");
}

/// @brief Retired win32u.dll export `NtUserWaitForMsgAndEvent` (ordinal 1544, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserWaitForMsgAndEvent` is intentionally omitted.
using TFnNtUserWaitForMsgAndEvent = ULongPtr(CBNT_NTAPI*)(ULongPtr reserved1);
/// @brief Dynamically resolves `NtUserWaitForMsgAndEvent` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserWaitForMsgAndEvent, NativeError> ResolveNtUserWaitForMsgAndEvent() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserWaitForMsgAndEvent>(s_cache, ModuleNames::Win32u, "NtUserWaitForMsgAndEvent");
}

/// @brief Retired win32u.dll export `NtUserYieldTask` (ordinal 1551, RVA 0x1010).
/// @warning RETIRED TOMBSTONE on Build 10.0.26340.10032: invokes `RaiseFailFastException(nullptr, nullptr, 0)` and terminates the process immediately! `InvokeNtUserYieldTask` is intentionally omitted.
using TFnNtUserYieldTask = ULongPtr(CBNT_NTAPI*)();
/// @brief Dynamically resolves `NtUserYieldTask` (build-adaptive, lock-free cached).
[[nodiscard]] inline std::expected<TFnNtUserYieldTask, NativeError> ResolveNtUserYieldTask() noexcept
{
    static std::atomic<void*> s_cache{ nullptr };
    return ResolveExportCached<TFnNtUserYieldTask>(s_cache, ModuleNames::Win32u, "NtUserYieldTask");
}

} // namespace CbNt::Native
