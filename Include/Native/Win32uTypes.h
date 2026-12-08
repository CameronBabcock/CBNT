#pragma once

/// @file Win32uTypes.h
/// @brief Verified C++23 constants and helper structures for win32u.dll (Win32k & DXGK syscalls)
///        on Windows 11 Build 10.0.26340.10032.

#include "NtCommon.h"
#include "NtStructs.h"

#include <cstddef>
#include <cstdint>

namespace CbNt::Native::Win32u
{
/// @brief Common routine selector constants for NtUserGetThreadState (SSN 0x1000 on Build 26340).
struct ThreadStateRoutine
{
    constexpr static std::uint32_t FocusWindow = 0x00000000U;
    constexpr static std::uint32_t ActiveWindow = 0x00000001U;
    constexpr static std::uint32_t CaptureWindow = 0x00000002U;
    constexpr static std::uint32_t DefaultImeWindow = 0x00000003U;
    constexpr static std::uint32_t DefaultInputContext = 0x00000004U;
    constexpr static std::uint32_t InputState = 0x00000005U;
    constexpr static std::uint32_t Cursor = 0x00000006U;
    constexpr static std::uint32_t ChangeBits = 0x00000007U;
    constexpr static std::uint32_t PeekMessage = 0x00000008U;
    constexpr static std::uint32_t ExtraInfo = 0x00000009U;
    constexpr static std::uint32_t InSendMessage = 0x0000000AU;
    constexpr static std::uint32_t MessageTime = 0x0000000BU;
    constexpr static std::uint32_t MessagePos = 0x0000000CU;
    constexpr static std::uint32_t MessageQueue = 0x0000000DU;
    constexpr static std::uint32_t IsWinlogon = 0x0000000EU;
};

/// @brief Build 10.0.26340.10032 byte offsets implemented by win32u.dll `ABI_Get_*` server-info accessors.
struct AbiAccessorOffsets26340
{
    constexpr static std::size_t CbwndExtraInternal = 0x0150U;
    constexpr static std::size_t TooltipStrings = 0x1BB0U;
    constexpr static std::size_t CurrentMonitorTopologyId = 0x1D4CU;
    constexpr static std::size_t ApfnClientWorkerNtDll = 0x1D50U;
    constexpr static std::size_t ForegroundWindow = 0x1DE0U;
    constexpr static std::size_t DpiMetricsArray = 0x1DE8U;
    constexpr static std::size_t OemBitmapSetArray = 0x2388U;
};

/// @brief Standard GDI device capability indices for NtGdiGetDeviceCaps.
struct GdiDeviceCapIndex
{
    constexpr static std::int32_t HorzRes = 8;
    constexpr static std::int32_t VertRes = 10;
    constexpr static std::int32_t BitsPixel = 12;
    constexpr static std::int32_t Planes = 14;
    constexpr static std::int32_t LogPixelsX = 88;
    constexpr static std::int32_t LogPixelsY = 90;
};

/// @brief Common window-query relationship selectors for NtUserQueryWindow.
struct QueryWindowInfo
{
    constexpr static std::uint32_t UniqueProcess = 0U;
    constexpr static std::uint32_t UniqueThread = 1U;
    constexpr static std::uint32_t ActiveWindow = 2U;
    constexpr static std::uint32_t FocusWindow = 3U;
    constexpr static std::uint32_t IsHung = 4U;
    constexpr static std::uint32_t RealDpi = 9U;
};
} // namespace CbNt::Native::Win32u
