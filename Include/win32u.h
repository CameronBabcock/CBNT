#pragma once

/// @file win32u.h
/// @brief Verified C++23 declarations and resolvers for win32u.dll (Win32k & DXGK System Calls).
/// @note win32u.dll hosts 1,501 direct Win32k/DXGK x64 syscall stubs on Windows 11 Build 10.0.26340.10032
///       (SSNs starting at 0x1000).

#include "CBNT/Common.h"

#include <cstdint>

namespace CbNt::Win32u
{
    inline constexpr const wchar_t* ModuleName = L"win32u.dll";

    inline constexpr std::uint32_t ThreadStateIsWinlogon = 0x0000000EU;
    inline constexpr std::uint32_t ThreadStateActiveWindow = 0x00000001U;

    // --- Family: Win32k User Syscalls ---
    /// @brief Queries per-thread Win32k USER state (SSN 0x1000 on Build 26340.10032).
    using TFnNtUserGetThreadState = std::uintptr_t(CBNT_NTAPI*)(std::uint32_t routine);

    /// @brief Acquires a display device context handle for the given window or screen (SSN 0x1008 on Build 26340.10032).
    using TFnNtUserGetDC = HDC(CBNT_NTAPI*)(HWND hwnd);

    /// @brief Releases a display device context previously acquired via NtUserGetDC.
    using TFnNtUserReleaseDC = std::int32_t(CBNT_NTAPI*)(HDC hdc);

    /// @brief Queries the foreground window handle directly via Win32k.
    using TFnNtUserGetForegroundWindow = HWND(CBNT_NTAPI*)();

    // --- Family: Win32k GDI Syscalls ---
    /// @brief Creates a memory device context compatible with the specified device.
    using TFnNtGdiCreateCompatibleDC = HDC(CBNT_NTAPI*)(HDC hdc);

    /// @brief Deletes a GDI object handle (such as a memory DC created by NtGdiCreateCompatibleDC).
    using TFnNtGdiDeleteObjectApp = BOOL(CBNT_NTAPI*)(HANDLE objectHandle);

    /// @brief Queries a GDI device capability integer (e.g., LOGPIXELSX = 88).
    using TFnNtGdiGetDeviceCaps = std::int32_t(CBNT_NTAPI*)(HDC hdc, std::int32_t index);

    // --- Family: Build 26340 ABI & DXGK Extensions ---
    /// @brief Computes offset (+7656 / 0x1DE8 bytes on Build 26340.10032, RVA 0x10A0) to the DPI metrics array
    ///        within a Win32k shared server-info base structure (introduced in Build 26340).
    /// @note Does not dereference serverInfoBase; pure pointer-arithmetic ABI accessor.
    using TFnABI_Get_DpiMetricsArray = const void*(CBNT_WINAPI*)(const void* serverInfoBase);

    /// @brief DirectX Graphics Kernel exclusive engine access check (SSN 0x1147, introduced in Build 26340).
    using TFnNtDxgkCheckEngineAccess = NtStatus(CBNT_NTAPI*)(void* params);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::Win32u
