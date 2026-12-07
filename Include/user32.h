#pragma once

/// @file user32.h
/// @brief Verified C++23 declarations and resolvers for user32.dll exports.

#include "CBNT/Common.h"

#include <cstdint>

namespace CbNt::User32
{
    inline constexpr const wchar_t* ModuleName = L"user32.dll";

    // --- Family: Metrics & DPI ---
    using TFnGetSystemMetrics = int(CBNT_WINAPI*)(int index);
    using TFnGetSystemMetricsForDpi = int(CBNT_WINAPI*)(int index, UINT dpi);
    using TFnGetDpiForSystem = UINT(CBNT_WINAPI*)();
    using TFnGetDoubleClickTime = UINT(CBNT_WINAPI*)();

    // --- Family: Windowing & Messaging ---
    using TFnRegisterWindowMessageW = UINT(CBNT_WINAPI*)(const wchar_t* string);
    using TFnGetDesktopWindow = HWND(CBNT_WINAPI*)();
    using TFnIsWindow = BOOL(CBNT_WINAPI*)(HWND windowHandle);

    // --- Family: Geometry (Rectangles) ---
    using TFnSetRect = BOOL(CBNT_WINAPI*)(RECT* rect, int xLeft, int yTop, int xRight, int yBottom);
    using TFnOffsetRect = BOOL(CBNT_WINAPI*)(RECT* rect, int dx, int dy);
    using TFnInflateRect = BOOL(CBNT_WINAPI*)(RECT* rect, int dx, int dy);
    using TFnIntersectRect = BOOL(CBNT_WINAPI*)(RECT* dst, const RECT* src1, const RECT* src2);
    using TFnUnionRect = BOOL(CBNT_WINAPI*)(RECT* dst, const RECT* src1, const RECT* src2);
    using TFnEqualRect = BOOL(CBNT_WINAPI*)(const RECT* rect1, const RECT* rect2);
    using TFnIsRectEmpty = BOOL(CBNT_WINAPI*)(const RECT* rect);
    using TFnPtInRect = BOOL(CBNT_WINAPI*)(const RECT* rect, POINT pt);

    // --- Family: String & Character Case ---
    using TFnCharUpperBuffW = DWORD(CBNT_WINAPI*)(wchar_t* buffer, DWORD length);
    using TFnCharLowerBuffW = DWORD(CBNT_WINAPI*)(wchar_t* buffer, DWORD length);

    template <typename TFn>
    [[nodiscard]] std::expected<TFn, LoadError> Resolve(const char* exportName)
    {
        return ResolveExport<TFn>(ModuleName, exportName);
    }
} // namespace CbNt::User32
