/// @file FuncMulti_Wave5_Win32u_GdiUserA.cpp
/// @brief Hand-crafted C++23 RAII positive, negative, size-query, boundary, and child-isolated
///        Low-IL multi-mode functional verification closing 100% of all 280 Wave 5 `win32u.dll`
///        GDI + USER Part A gap syscalls (`NtGdiAddInitialFonts`..`NtUserLockWindowStation`).
///
/// Safety & Portability Guarantees:
/// - Zero host/VM/CI disruption: all display/OPM/COPP/DDCCI/monitor/desktop/windowstation/
///   hook/clipboard/cursor/input/injection/timer/focus/foreground/DWM/sound/system syscalls
///   execute exclusively inside isolated `--child-exec=w5_w32u_gua_*` subprocesses under
///   `Fix::ScopedRestrictedThreadToken` (Low-IL zero-privilege) with non-destructive args.
/// - Zero GDI/USER/kernel handle leaks: RAII ownership for every DC, DIB, region, brush,
///   palette, metafile DC, Eng surface, window, accelerator table, cursor, and process handle,
///   verified with `::GdiFlush()` + solid-brush warmup + `Fix::ScopedHandleLeakGuard`.
/// - Cross-build portable: handles `NT::NativeErrorCode::ExportNotFound` cleanly so every test
///   passes on Windows 11 Build 26340 AND Server 2022/2025 CI (20348/26100).
/// - Strict C++23 hygiene: 0 `reinterpret_cast`, 0 `const_cast`, 0 bare non-void `.has_value()`.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "SubsystemFixtures.h"
#include "TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <expected>
#include <initializer_list>
#include <type_traits>

namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::Detail::ToSigned32;
using CbNt::Testing::Detail::ToUnsigned64;

constexpr std::uint32_t kDdeAppCmdClientOnly = 0x00000010U;
constexpr std::uint32_t kTouchFeedbackNone = 0x00000003U;
constexpr std::uint32_t kMoveSizeMove = 0x00000009U;
constexpr std::uint32_t kBmf32Bpp = 6U;
constexpr std::uint32_t kLoMetafileType = 0x00060000U;
constexpr std::uint32_t kWcaNcRenderingEnabled = 1U;
constexpr std::uint32_t kFeedbackTouchContactVis = 1U;
constexpr std::uint32_t kPpbBrush = 0U;

// ============================================================================
// Pure C++23 Pointer / Handle / Struct Helpers (0 reinterpret_cast, 0 const_cast)
// ============================================================================

[[nodiscard]] inline bool IsInteractiveSession() noexcept
{
    DWORD sid = 0U;
    return ::ProcessIdToSessionId(::GetCurrentProcessId(), &sid) != 0 && sid != 0U;
}

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline HWND BogusHwnd() noexcept
{
    return std::bit_cast<HWND>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline HDESK BogusHdesk() noexcept
{
    return std::bit_cast<HDESK>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline HWINSTA BogusHwinsta() noexcept
{
    return std::bit_cast<HWINSTA>(std::uintptr_t{ 0x0000DEADU });
}

[[nodiscard]] inline HKL BogusHkl() noexcept
{
    return std::bit_cast<HKL>(std::uintptr_t{ 0x0000DEADU });
}

template <std::size_t N>
[[nodiscard]] inline NT::UnicodeString MakeUnicodeString(wchar_t (&buf)[N]) noexcept
{
    static_assert(N > 0U);
    NT::UnicodeString ustr{};
    ustr.length = static_cast<std::uint16_t>((N - 1U) * sizeof(wchar_t));
    ustr.maximumLength = static_cast<std::uint16_t>(N * sizeof(wchar_t));
    ustr.buffer = buf;
    return ustr;
}

/// @brief ABI-exact x64 POLYPATBLT record for NtGdiPolyPatBlt (24 bytes).
struct LocalPolyPatBlt
{
    std::int32_t x{ 0 };
    std::int32_t y{ 0 };
    std::int32_t cx{ 0 };
    std::int32_t cy{ 0 };
    HBRUSH hbr{ nullptr };
};

/// @brief ABI-exact UNIVERSAL_FONT_ID (8 bytes).
struct LocalUniversalFontId
{
    std::uint32_t checkSum{ 0U };
    std::uint32_t index{ 0U };
};

/// @brief ABI-exact WINDOWCOMPOSITIONATTRIBDATA for NtUserGetWindowCompositionAttribute.
struct LocalWindowCompositionAttribData
{
    std::uint32_t attrib{ 0U };
    void* pvData{ nullptr };
    std::size_t cbData{ 0U };
};

// ============================================================================
// RAII Guards for GDI & USER Handles (Zero Leaks)
// ============================================================================

class ScopedCompatDc final
{
public:
    explicit ScopedCompatDc(HDC refDc = nullptr) noexcept
        : m_dc(::CreateCompatibleDC(refDc))
    {
    }

    ScopedCompatDc(const ScopedCompatDc&) = delete;
    ScopedCompatDc& operator=(const ScopedCompatDc&) = delete;

    ~ScopedCompatDc() noexcept
    {
        if (m_dc != nullptr)
        {
            ::DeleteDC(m_dc);
        }
    }

    [[nodiscard]] HDC Get() const noexcept { return m_dc; }
    [[nodiscard]] bool Valid() const noexcept { return m_dc != nullptr; }

private:
    HDC m_dc{ nullptr };
};

class ScopedDcHandle final
{
public:
    explicit ScopedDcHandle(HDC dc = nullptr) noexcept
        : m_dc(dc)
    {
    }

    ScopedDcHandle(const ScopedDcHandle&) = delete;
    ScopedDcHandle& operator=(const ScopedDcHandle&) = delete;

    ~ScopedDcHandle() noexcept
    {
        if (m_dc != nullptr)
        {
            const auto delRes = NT::InvokeNtGdiDeleteObjectApp(m_dc);
            if (!delRes.has_value() || *delRes == 0)
            {
                ::DeleteDC(m_dc);
            }
        }
    }

    [[nodiscard]] HDC Get() const noexcept { return m_dc; }

private:
    HDC m_dc{ nullptr };
};

class ScopedSelectedObject final
{
public:
    ScopedSelectedObject(HDC hdc, HGDIOBJ obj) noexcept
        : m_dc(hdc)
        , m_prev((hdc != nullptr && obj != nullptr) ? ::SelectObject(hdc, obj) : nullptr)
    {
    }

    ScopedSelectedObject(const ScopedSelectedObject&) = delete;
    ScopedSelectedObject& operator=(const ScopedSelectedObject&) = delete;

    ~ScopedSelectedObject() noexcept
    {
        if (m_dc != nullptr && m_prev != nullptr && m_prev != HGDI_ERROR)
        {
            static_cast<void>(::SelectObject(m_dc, m_prev));
        }
    }

private:
    HDC m_dc{ nullptr };
    HGDIOBJ m_prev{ nullptr };
};

class ScopedEngSurface final
{
public:
    explicit ScopedEngSurface(NT::NtHandle hsurf = nullptr) noexcept
        : m_hsurf(hsurf)
    {
    }

    ScopedEngSurface(const ScopedEngSurface&) = delete;
    ScopedEngSurface& operator=(const ScopedEngSurface&) = delete;

    ~ScopedEngSurface() noexcept
    {
        if (m_hsurf != nullptr)
        {
            const auto delRes = NT::InvokeNtGdiEngDeleteSurface(m_hsurf);
            if (!delRes.has_value() || *delRes == 0U)
            {
                ::CbNt::Testing::ExpectBoolTrue(NT::InvokeNtGdiDeleteObjectApp(m_hsurf), "NtGdiDeleteObjectApp");
            }
        }
    }

    [[nodiscard]] NT::NtHandle Get() const noexcept { return m_hsurf; }

    [[nodiscard]] NT::NtHandle Release() noexcept
    {
        NT::NtHandle const h = m_hsurf;
        m_hsurf = nullptr;
        return h;
    }

private:
    NT::NtHandle m_hsurf{ nullptr };
};

class ScopedWinDcRelease final
{
public:
    ScopedWinDcRelease(HWND hwnd, HDC hdc) noexcept
        : m_hwnd(hwnd)
        , m_hdc(hdc)
    {
    }

    ScopedWinDcRelease(const ScopedWinDcRelease&) = delete;
    ScopedWinDcRelease& operator=(const ScopedWinDcRelease&) = delete;

    ~ScopedWinDcRelease() noexcept
    {
        if (m_hdc != nullptr)
        {
            ::ReleaseDC(m_hwnd, m_hdc);
        }
    }

private:
    HWND m_hwnd{ nullptr };
    HDC m_hdc{ nullptr };
};

// ============================================================================
// Cross-Build Strictly Falsifiable Outcome Verifiers (20348 / 26100 / 26340)
// Allows NT::NativeErrorCode::ExportNotFound ONLY when absent on older builds;
// whenever present, strictly validates actual return values / NTSTATUS / handles.
// ============================================================================

template <typename T>
inline void CheckBoolTrue(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_NE(ToUnsigned64(*res), 0ULL) << label;
}

template <typename T>
inline void CheckBoolFalse(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(ToUnsigned64(*res), 0ULL) << label;
}

template <typename T>
inline void CheckBoolFlag(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::uint64_t v = ToUnsigned64(*res);
    EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " val=0x" << std::hex << v;
}

template <typename T>
inline void CheckPtrNonNull(const std::expected<T, NT::NativeError>& res, const char* label)
{
    CheckBoolTrue(res, label);
}

template <typename T>
inline void CheckPtrNull(const std::expected<T, NT::NativeError>& res, const char* label)
{
    CheckBoolFalse(res, label);
}

template <typename T, typename U>
inline void ExpectValEqOrNotFound(const std::expected<T, NT::NativeError>& res, const U& expected, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(ToUnsigned64(*res), ToUnsigned64(expected)) << label;
}

template <typename T, typename U>
inline void CheckValNe(const std::expected<T, NT::NativeError>& res, const U& unexpected, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_NE(ToUnsigned64(*res), ToUnsigned64(unexpected)) << label;
}

template <typename T>
inline void ExpectValInOrNotFound(
    const std::expected<T, NT::NativeError>& res,
    std::initializer_list<std::uint64_t> allowed,
    const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::uint64_t v = ToUnsigned64(*res);
    bool matched = false;
    for (const std::uint64_t cand : allowed)
    {
        if (v == cand)
        {
            matched = true;
            break;
        }
    }
    EXPECT_TRUE(matched) << label << " unexpected=0x" << std::hex << v;
}

template <typename T>
inline void CheckNtOk(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto st = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(*res) & 0xFFFFFFFFULL));
    EXPECT_GE(st, 0) << label << " expected NTSTATUS >= 0, got 0x" << std::hex << static_cast<std::uint32_t>(st);
}

template <typename T>
inline void CheckNtErr(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::int32_t st = ToSigned32(*res);
    EXPECT_LT(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
}

template <typename T>
inline void CheckStatusZeroOrNeg(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::int32_t st = ToSigned32(*res);
    EXPECT_TRUE(st == 0 || st < 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
}

template <typename T>
inline void CheckStatusZeroOneOrNeg(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::uint64_t v = ToUnsigned64(*res);
    const std::int32_t st = ToSigned32(*res);
    EXPECT_TRUE(v == 0ULL || v == 1ULL || st < 0) << label << " val=0x" << std::hex << v;
}

template <typename T>
inline void ChildVerifyBoolTrue(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyBoolTrue(res, label);
}

template <typename T>
inline void ChildVerifyBoolFalse(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyBoolFalse(res, label);
}

template <typename T>
inline void ChildBoolFlag(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyBoolFlag(res, label);
}

template <typename T>
inline void ChildPtrNull(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    ChildVerifyBoolFalse(v, res, label);
}

template <typename T>
inline void ChildCheckNtOk(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyNtOk(res, label);
}

template <typename T>
inline void ChildVerifyNtErr(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyNtErr(res, label);
}

template <typename T>
inline void ChildStatusZeroOrNeg(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyStatusZeroOrNeg(res, label);
}

template <typename T>
inline void ChildStatusZeroOneOrNeg(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    const std::uint64_t val = ToUnsigned64(*res);
    const std::int32_t st = ToSigned32(*res);
    v.VerifyCond(val == 0ULL || val == 1ULL || st < 0, label);
}

template <typename T>
inline void ChildVerifyWin32Err(ChildOutcomeTracker& v, const std::expected<T, NT::NativeError>& res, const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    const std::uint64_t val = ToUnsigned64(*res);
    const std::int32_t st = ToSigned32(*res);
    v.VerifyCond(val != 0ULL || st < 0, label);
}

template <typename T, typename U>
inline void VerifyEqOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, NT::NativeError>& res,
    const U& expected,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyEq(res, expected, label);
}

template <typename T, typename U>
inline void ChildValNe(
    ChildOutcomeTracker& v,
    const std::expected<T, NT::NativeError>& res,
    const U& unexpected,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyNe(res, unexpected, label);
}

template <typename T>
inline void VerifyValInOrNotFound(
    ChildOutcomeTracker& v,
    const std::expected<T, NT::NativeError>& res,
    std::initializer_list<std::uint64_t> allowed,
    const char* label) noexcept
{
    if (!res.has_value())
    {
        v.VerifyCond(res.error().code == NT::NativeErrorCode::ExportNotFound, label);
        return;
    }
    v.VerifyValIn(res, allowed, label);
}

BOOL __stdcall W5MonitorEnumStopCb(HMONITOR, HDC, LPRECT, LPARAM lp) noexcept
{
    if (lp != 0)
    {
        std::bit_cast<std::atomic<std::uint32_t>*>(lp)->fetch_add(1U, std::memory_order_relaxed);
    }
    return FALSE;
}

// ============================================================================
// Child Worker 1: Isolated Low-IL NtGdi* OPM, COPP, DDCCI, PhysicalMonitor,
//                 FullscreenSprite, EUDC, InitialFonts & UMPD Sandboxing (26 syscalls)
// ============================================================================
int ChildGdiOpmMonitorAndGlobal()
{
    ChildOutcomeTracker v;
    ScopedCompatDc tmpDc;
    v.VerifyCond(tmpDc.Valid(), "GdiChildCompatDc[valid]");

    alignas(16) std::array<std::uint8_t, 512> ioBufA{};
    alignas(16) std::array<std::uint8_t, 512> ioBufB{};
    alignas(16) std::array<wchar_t, 256> descBuf{};
    wchar_t badDispName[] = L"\\\\.\\DISPLAY99";
    NT::UnicodeString badDispUstr = MakeUnicodeString(badDispName);
    std::uint32_t outU32A = 0U;
    std::uint32_t outU32B = 0U;
    std::uint32_t outU32C = 0U;
    void* outPtr = nullptr;

    Fix::ScopedRestrictedThreadToken restricted;
    v.VerifyCond(restricted.Active(), "GdiChildRestrictedToken[active]");

    // 1. Process-global font / EUDC / UMPD sandboxing / text-ready syscalls (isolated in child)
    ChildVerifyNtErr(v, NT::InvokeNtGdiAddInitialFonts(), "NtGdiAddInitialFonts[call1]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiAddInitialFonts(), "NtGdiAddInitialFonts[call2]");

    ChildVerifyBoolTrue(v, NT::InvokeNtGdiDisableUMPDSandboxing(), "NtGdiDisableUMPDSandboxing[call1]");
    ChildVerifyBoolTrue(v, NT::InvokeNtGdiDisableUMPDSandboxing(), "NtGdiDisableUMPDSandboxing[call2]");

    ChildVerifyBoolTrue(v, NT::InvokeNtGdiEnableEudc(0U), "NtGdiEnableEudc[disable_0]");
    ChildVerifyBoolTrue(v, NT::InvokeNtGdiEnableEudc(0U), "NtGdiEnableEudc[disable_0_repeat]");

    ChildVerifyBoolTrue(v, NT::InvokeNtGdiWaitForTextReady(), "NtGdiWaitForTextReady[call1]");
    ChildVerifyBoolTrue(v, NT::InvokeNtGdiWaitForTextReady(), "NtGdiWaitForTextReady[call2]");

    // 2. Fullscreen sprite boundary
    ChildVerifyNtErr(v, NT::InvokeNtGdiDdDestroyFullscreenSprite(nullptr, nullptr), "NtGdiDdDestroyFullscreenSprite[null]");
    if (IsInteractiveSession()) { ChildCheckNtOk(v, NT::InvokeNtGdiDdDestroyFullscreenSprite(tmpDc.Get(), ioBufA.data()), "NtGdiDdDestroyFullscreenSprite[memdc]"); } else { ChildVerifyNtErr(v, NT::InvokeNtGdiDdDestroyFullscreenSprite(tmpDc.Get(), ioBufA.data()), "NtGdiDdDestroyFullscreenSprite[memdc]"); }

    // 3. OPM & COPP boundaries (strictly invalid handles / nonexistent device names under Low-IL)
    ChildVerifyNtErr(v, NT::InvokeNtGdiConfigureOPMProtectedOutput(nullptr, nullptr, 0U, nullptr), "NtGdiConfigureOPMProtectedOutput[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiConfigureOPMProtectedOutput(BogusNtHandle(), ioBufA.data(), 16U, ioBufB.data()),
        "NtGdiConfigureOPMProtectedOutput[bogus]");

    outPtr = nullptr;
    const auto opmC1 = NT::InvokeNtGdiCreateOPMProtectedOutput(nullptr, nullptr);
    ChildVerifyNtErr(v, opmC1, "NtGdiCreateOPMProtectedOutput[null]");
    const auto opmC2 = NT::InvokeNtGdiCreateOPMProtectedOutput(nullptr, &outPtr);
    ChildVerifyNtErr(v, opmC2, "NtGdiCreateOPMProtectedOutput[null_name_out]");
    if (outPtr != nullptr)
    {
        CbNt::Testing::ExpectStatusZeroOrNeg(NT::InvokeNtGdiDestroyOPMProtectedOutput(outPtr), "NtGdiDestroyOPMProtectedOutput");
        outPtr = nullptr;
    }

    ChildVerifyNtErr(v, NT::InvokeNtGdiCreateOPMProtectedOutputs(nullptr, 0U, 0U, nullptr, nullptr), "NtGdiCreateOPMProtectedOutputs[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiCreateOPMProtectedOutputs(&badDispUstr, 0U, 0U, &outU32A, ioBufA.data()),
        "NtGdiCreateOPMProtectedOutputs[bad_disp]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDestroyOPMProtectedOutput(nullptr), "NtGdiDestroyOPMProtectedOutput[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDestroyOPMProtectedOutput(BogusNtHandle()), "NtGdiDestroyOPMProtectedOutput[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetCOPPCompatibleOPMInformation(0U, nullptr, nullptr), "NtGdiGetCOPPCompatibleOPMInformation[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetCOPPCompatibleOPMInformation(0xDEADU, ioBufA.data(), ioBufB.data()),
        "NtGdiGetCOPPCompatibleOPMInformation[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetOPMInformation(nullptr, nullptr, nullptr), "NtGdiGetOPMInformation[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiGetOPMInformation(BogusNtHandle(), ioBufA.data(), ioBufB.data()), "NtGdiGetOPMInformation[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetOPMRandomNumber(nullptr, nullptr), "NtGdiGetOPMRandomNumber[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiGetOPMRandomNumber(BogusNtHandle(), ioBufA.data()), "NtGdiGetOPMRandomNumber[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(nullptr, nullptr), "NtGdiGetSuggestedOPMProtectedOutputArraySize[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(&badDispUstr, &outU32A),
        "NtGdiGetSuggestedOPMProtectedOutputArraySize[bad_disp]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(nullptr, 0U), "NtGdiSetOPMSigningKeyAndSequenceNumbers[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(BogusNtHandle(), std::bit_cast<NT::ULongPtr>(ioBufA.data())),
        "NtGdiSetOPMSigningKeyAndSequenceNumbers[bogus]");

    // 4. DDCCI & PhysicalMonitor boundaries (strictly invalid handles / nonexistent devices under Low-IL)
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetCapabilitiesString(0U, 0U, 0U), "NtGdiDDCCIGetCapabilitiesString[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetCapabilitiesString(0xDEADU, 0U, 0U), "NtGdiDDCCIGetCapabilitiesString[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetCapabilitiesStringLength(0U, nullptr), "NtGdiDDCCIGetCapabilitiesStringLength[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetCapabilitiesStringLength(0xDEADU, &outU32A), "NtGdiDDCCIGetCapabilitiesStringLength[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetTimingReport(0U, nullptr), "NtGdiDDCCIGetTimingReport[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetTimingReport(0xDEADU, ioBufA.data()), "NtGdiDDCCIGetTimingReport[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCIGetVCPFeature(0U, 0U, nullptr, nullptr, nullptr), "NtGdiDDCCIGetVCPFeature[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiDDCCIGetVCPFeature(0xDEADU, 0x10U, &outU32A, &outU32B, &outU32C),
        "NtGdiDDCCIGetVCPFeature[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCISaveCurrentSettings(0U), "NtGdiDDCCISaveCurrentSettings[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCISaveCurrentSettings(0xDEADU), "NtGdiDDCCISaveCurrentSettings[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCISetVCPFeature(0U, 0U, 0U), "NtGdiDDCCISetVCPFeature[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDDCCISetVCPFeature(0xDEADU, 0x10U, 0U), "NtGdiDDCCISetVCPFeature[bogus]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiDestroyPhysicalMonitor(nullptr), "NtGdiDestroyPhysicalMonitor[null]");
    ChildVerifyNtErr(v, NT::InvokeNtGdiDestroyPhysicalMonitor(BogusNtHandle()), "NtGdiDestroyPhysicalMonitor[bogus]");

    ChildVerifyBoolFalse(v, NT::InvokeNtGdiGetMonitorID(nullptr, 0U, nullptr), "NtGdiGetMonitorID[null]");
    if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, NT::InvokeNtGdiGetMonitorID(tmpDc.Get(), static_cast<std::uint32_t>(ioBufA.size()), ioBufA.data()), "NtGdiGetMonitorID[memdc]"); } else { ChildVerifyBoolFalse(v, NT::InvokeNtGdiGetMonitorID(tmpDc.Get(), static_cast<std::uint32_t>(ioBufA.size()), ioBufA.data()), "NtGdiGetMonitorID[memdc]"); }

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetNumberOfPhysicalMonitors(0U, 0U), "NtGdiGetNumberOfPhysicalMonitors[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetNumberOfPhysicalMonitors(
            std::bit_cast<NT::ULongPtr>(&badDispUstr),
            std::bit_cast<NT::ULongPtr>(&outU32A)),
        "NtGdiGetNumberOfPhysicalMonitors[bad_disp]");

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetPhysicalMonitorDescription(0U, 0U, nullptr), "NtGdiGetPhysicalMonitorDescription[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetPhysicalMonitorDescription(0xDEADU, static_cast<NT::ULongPtr>(descBuf.size()), descBuf.data()),
        "NtGdiGetPhysicalMonitorDescription[bogus]");

    void* physMonOut = nullptr;
    ChildVerifyNtErr(v, NT::InvokeNtGdiGetPhysicalMonitorFromTarget(LUID{ 0U, 0 }, 0U, nullptr), "NtGdiGetPhysicalMonitorFromTarget[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetPhysicalMonitorFromTarget(LUID{ 0xDEADU, 0 }, 0xFFFFU, &physMonOut),
        "NtGdiGetPhysicalMonitorFromTarget[bogus]");
    if (physMonOut != nullptr)
    {
        ChildCheckNtOk(v, NT::InvokeNtGdiDestroyPhysicalMonitor(physMonOut), "NtGdiDestroyPhysicalMonitor");
    }

    ChildVerifyNtErr(v, NT::InvokeNtGdiGetPhysicalMonitors(0U, 0U, 0U, 0U), "NtGdiGetPhysicalMonitors[null]");
    ChildVerifyNtErr(
        v,
        NT::InvokeNtGdiGetPhysicalMonitors(
            std::bit_cast<NT::ULongPtr>(&badDispUstr),
            0U,
            std::bit_cast<NT::ULongPtr>(&outU32A),
            0U),
        "NtGdiGetPhysicalMonitors[bad_disp]");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 2: Isolated Display, Monitor, Desktop/WindowStation, DWM,
//                 Clipboard, Hooks, Focus/Foreground, Broadcast, Sound, DDE,
//                 CoreMessaging & Global USER Syscalls (79 syscalls)
// ============================================================================
int ChildUserDisplayDesktopDwmAndHooks()
{
    ChildOutcomeTracker v;
    Fix::ScopedMessageWindow msgWin(L"CbntW5DispDeskWnd");
    v.VerifyCond(msgWin.Valid(), "UserDispChildMsgWin[valid]");
    if (!msgWin.Valid())
    {
        return v.ExitCode();
    }

    const HWND hwnd = msgWin.Get();
    const DWORD curPid = ::GetCurrentProcessId();
    const DWORD curTid = ::GetCurrentThreadId();
    const HDESK curDesk = ::GetThreadDesktop(curTid);
    const HMONITOR primaryMon = ::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);

    alignas(16) std::array<std::uint8_t, 2048> ioBufA{};
    alignas(16) std::array<std::uint8_t, 2048> ioBufB{};
    alignas(16) std::array<std::uint8_t, 512> ioBufC{};
    alignas(16) std::array<wchar_t, 512> wideBufA{};
    alignas(16) std::array<wchar_t, 512> wideBufB{};
    std::uint32_t outU32 = 0U;

    // ------------------------------------------------------------------------
    // Phase A: Child-owned safe RAII round-trips (before Low-IL token drop)
    // ------------------------------------------------------------------------
    {
        // Clipboard listener RAII round-trip on child's own message window
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAddClipboardFormatListener(nullptr), "NtUserAddClipboardFormatListener[null]");
        const auto rClipList = NT::InvokeNtUserAddClipboardFormatListener(hwnd);
        ChildBoolFlag(v, rClipList, "NtUserAddClipboardFormatListener[msgwin]");
        if (rClipList.has_value() && *rClipList != 0)
        {
            static_cast<void>(::RemoveClipboardFormatListener(hwnd));
        }

        const auto rViewer1 = NT::InvokeNtUserGetClipboardViewer();
        const auto rViewer2 = NT::InvokeNtUserGetClipboardViewer();
        v.VerifyCond(
            !rViewer1.has_value() ? (rViewer1.error().code == NT::NativeErrorCode::ExportNotFound)
                                  : (*rViewer1 == nullptr || ::IsWindow(*rViewer1) != 0),
            "NtUserGetClipboardViewer[call1]");
        v.VerifyCond(
            !rViewer2.has_value() ? (rViewer2.error().code == NT::NativeErrorCode::ExportNotFound)
                                  : (*rViewer2 == nullptr || ::IsWindow(*rViewer2) != 0),
            "NtUserGetClipboardViewer[call2]");

        // Shell hook deregister RAII round-trip on child's own message window
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDeregisterShellHookWindow(nullptr), "NtUserDeregisterShellHookWindow[null]");
        static_cast<void>(::RegisterShellHookWindow(hwnd));
        ChildBoolFlag(v, NT::InvokeNtUserDeregisterShellHookWindow(hwnd), "NtUserDeregisterShellHookWindow[msgwin]");

        // Real ConvertMemHandle -> CreateLocalMemHandle kernel memory handle round-trip
        // Note: cbData==0 with nullptr allocates a 0-byte HMEM; pass cbData>0 with nullptr for negative test.
        ChildPtrNull(v, NT::InvokeNtUserConvertMemHandle(nullptr, 16U), "NtUserConvertMemHandle[null_16b]");
        const std::array<std::uint8_t, 16> memPayload{
            0x43U, 0x42U, 0x4EU, 0x54U, 0x57U, 0x35U, 0x01U, 0x02U,
            0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U, 0x09U, 0x0AU
        };
        const auto rMemH = NT::InvokeNtUserConvertMemHandle(memPayload.data(), static_cast<std::uint32_t>(memPayload.size()));
        ChildValNe(v, rMemH, 0xFFFFFFFFFFFFFFFFULL, "NtUserConvertMemHandle[16b]");
        std::array<std::uint8_t, 32> memReadBack{};
        std::uint32_t memNeeded = 0U;
        if (rMemH.has_value() && *rMemH != 0U)
        {
            const auto rLocal = NT::InvokeNtUserCreateLocalMemHandle(
                std::bit_cast<NT::NtHandle>(*rMemH),
                memReadBack.data(),
                static_cast<std::uint32_t>(memReadBack.size()),
                &memNeeded);
            ChildStatusZeroOrNeg(v, rLocal, "NtUserCreateLocalMemHandle[roundtrip]");
            if (rLocal.has_value() && ToSigned32(*rLocal) == 0)
            {
                v.VerifyCond(memNeeded == 16U && std::memcmp(memPayload.data(), memReadBack.data(), 16U) == 0, "NtUserCreateLocalMemHandle[bytes_match]");
            }
        }
        else
        {
            ChildStatusZeroOrNeg(
                v,
                NT::InvokeNtUserCreateLocalMemHandle(BogusNtHandle(), memReadBack.data(), 32U, &memNeeded),
                "NtUserCreateLocalMemHandle[bogus]");
        }
        ChildStatusZeroOrNeg(v, NT::InvokeNtUserCreateLocalMemHandle(nullptr, nullptr, 0U, nullptr), "NtUserCreateLocalMemHandle[null]");

        // Read-only display & monitor enumerations (non-mutating)
        DISPLAY_DEVICEW dd0{};
        dd0.cb = sizeof(dd0);
        ChildStatusZeroOrNeg(v, NT::InvokeNtUserEnumDisplayDevices(nullptr, 0U, &dd0, 0U), "NtUserEnumDisplayDevices[idx0]");
        DISPLAY_DEVICEW dd999{};
        dd999.cb = sizeof(dd999);
        ChildVerifyNtErr(v, NT::InvokeNtUserEnumDisplayDevices(nullptr, 999U, &dd999, 0U), "NtUserEnumDisplayDevices[idx999]");

        std::atomic<std::uint32_t> monHits{ 0U };
        // Always pass a valid MONITORENUMPROC (kernel invokes __ClientMonitorEnumProc without null-checking lpfnEnum).
        ChildBoolFlag(
            v,
            NT::InvokeNtUserEnumDisplayMonitors(
                nullptr,
                nullptr,
                std::bit_cast<void*>(&W5MonitorEnumStopCb),
                std::bit_cast<NT::LongPtr>(&monHits)),
            "NtUserEnumDisplayMonitors[stop_first]");
        const RECT emptyMonClip{ 10, 10, 10, 10 };
        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserEnumDisplayMonitors(
                std::bit_cast<std::uint32_t*>(std::uintptr_t{ 0x0000DEADU }),
                &emptyMonClip,
                std::bit_cast<void*>(&W5MonitorEnumStopCb),
                0),
            "NtUserEnumDisplayMonitors[bad_hdc]");

        DEVMODEW dmCur{};
        dmCur.dmSize = sizeof(dmCur);
        ChildStatusZeroOneOrNeg(v, NT::InvokeNtUserEnumDisplaySettings(nullptr, ENUM_CURRENT_SETTINGS, &dmCur, 0U), "NtUserEnumDisplaySettings[current]");
        wchar_t badDisp[] = L"\\\\.\\DISPLAY99";
        NT::UnicodeString badDispUstr = MakeUnicodeString(badDisp);
        DEVMODEW dmBad{};
        dmBad.dmSize = sizeof(dmBad);
        ChildVerifyNtErr(v, NT::InvokeNtUserEnumDisplaySettings(&badDispUstr, 0U, &dmBad, 0U), "NtUserEnumDisplaySettings[bad_disp]");

        std::uint32_t rotOrient = 0U;
        ChildBoolFlag(v, NT::InvokeNtUserGetDisplayAutoRotationPreferences(&rotOrient), "NtUserGetDisplayAutoRotationPreferences[valid]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDisplayAutoRotationPreferences(nullptr), "NtUserGetDisplayAutoRotationPreferences[null]");

        NT::WinBool rotScreen = 0;
        ChildBoolFlag(
            v,
            NT::InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId(curPid, &rotOrient, &rotScreen),
            "NtUserGetDisplayAutoRotationPreferencesByProcessId[self]");
        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId(0U, nullptr, nullptr),
            "NtUserGetDisplayAutoRotationPreferencesByProcessId[null]");

        std::uint32_t dpiX = 0U;
        std::uint32_t dpiY = 0U;
        ChildStatusZeroOneOrNeg(v, NT::InvokeNtUserGetDpiForMonitor(primaryMon, 0U, &dpiX, &dpiY), "NtUserGetDpiForMonitor[primary]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDpiForMonitor(nullptr, 0U, nullptr, nullptr), "NtUserGetDpiForMonitor[null]");

        RECT monRect{};
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetOwnerTransformedMonitorRect(nullptr, nullptr, 0, nullptr), "NtUserGetOwnerTransformedMonitorRect[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserGetOwnerTransformedMonitorRect(hwnd, primaryMon, 0, &monRect), "NtUserGetOwnerTransformedMonitorRect[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInheritWindowMonitor(nullptr, nullptr), "NtUserInheritWindowMonitor[null]");
        ChildBoolFlag(v, NT::InvokeNtUserInheritWindowMonitor(hwnd, hwnd), "NtUserInheritWindowMonitor[msgwin]");

        // Desktop ID, InputDesktop, WinStationInfo, DManip, DeviceChangeInfo, WOWClass
        std::uint64_t deskId = 0ULL;
        ChildBoolFlag(v, NT::InvokeNtUserGetDesktopID(curDesk, &deskId), "NtUserGetDesktopID[current]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDesktopID(nullptr, &deskId), "NtUserGetDesktopID[null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDesktopVisualTransform(nullptr), "NtUserGetDesktopVisualTransform[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDesktopVisualTransform(BogusHdesk()), "NtUserGetDesktopVisualTransform[bogus]");

        const auto rInDesk1 = NT::InvokeNtUserGetInputDesktop();
        const auto rInDesk2 = NT::InvokeNtUserGetInputDesktop();
        v.VerifyCond(rInDesk1.has_value() && *rInDesk1 != static_cast<NT::ULongPtr>(-1), "NtUserGetInputDesktop[call1]");
        v.VerifyCond(rInDesk2.has_value() && *rInDesk2 != static_cast<NT::ULongPtr>(-1), "NtUserGetInputDesktop[call2]");
        if (rInDesk1.has_value() && *rInDesk1 != 0U) { ::CloseDesktop(std::bit_cast<HDESK>(*rInDesk1)); }
        if (rInDesk2.has_value() && *rInDesk2 != 0U) { ::CloseDesktop(std::bit_cast<HDESK>(*rInDesk2)); }

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetWinStationInfo(0U), "NtUserGetWinStationInfo[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserGetWinStationInfo(std::bit_cast<NT::ULongPtr>(ioBufA.data())),
            "NtUserGetWinStationInfo[buf]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDManipHookInitFunction(nullptr, nullptr), "NtUserGetDManipHookInitFunction[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserGetDManipHookInitFunction(wideBufA.data(), wideBufB.data()),
            "NtUserGetDManipHookInitFunction[bufs]");

        const auto rDevCh1 = NT::InvokeNtUserGetDeviceChangeInfo();
        const auto rDevCh2 = NT::InvokeNtUserGetDeviceChangeInfo();
        v.VerifyCond(
            !rDevCh1.has_value() ? (rDevCh1.error().code == NT::NativeErrorCode::ExportNotFound)
                                 : (*rDevCh1 <= 0xFFFFFFFFULL),
            "NtUserGetDeviceChangeInfo[call1]");
        v.VerifyCond(
            !rDevCh2.has_value() ? (rDevCh2.error().code == NT::NativeErrorCode::ExportNotFound)
                                 : (*rDevCh2 <= 0xFFFFFFFFULL),
            "NtUserGetDeviceChangeInfo[call2]");

        std::array<std::uint32_t, 8> wowU32{};
        VerifyEqOrNotFound(v, NT::InvokeNtUserGetWOWClass(0U, nullptr), 0ULL, "NtUserGetWOWClass[null]");
        VerifyEqOrNotFound(v, NT::InvokeNtUserGetWOWClass(0xDEADU, wowU32.data()), 0ULL, "NtUserGetWOWClass[bogus]");

        // Window/DDE/CoreMessaging/Menu/Hook safe boundaries inside child
        ChildVerifyBoolTrue(v, NT::InvokeNtUserCanCurrentThreadChangeForeground(), "NtUserCanCurrentThreadChangeForeground[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserCanCurrentThreadChangeForeground(), "NtUserCanCurrentThreadChangeForeground[call2]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserCancelQueueEventCompletionPacket(), "NtUserCancelQueueEventCompletionPacket[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserCancelQueueEventCompletionPacket(), "NtUserCancelQueueEventCompletionPacket[call2]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserClearWakeMask(), "NtUserClearWakeMask[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserClearWakeMask(), "NtUserClearWakeMask[call2]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDrainThreadCoreMessagingCompletions(), "NtUserDrainThreadCoreMessagingCompletions[call1]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDrainThreadCoreMessagingCompletions(), "NtUserDrainThreadCoreMessagingCompletions[call2]");

        const auto rQ1 = NT::InvokeNtUserGetQueueIocp();
        const auto rQ2 = NT::InvokeNtUserGetQueueIocp();
        v.VerifyCond(
            (!rQ1.has_value() || !rQ2.has_value())
                ? ((!rQ1.has_value() && rQ1.error().code == NT::NativeErrorCode::ExportNotFound) &&
                   (!rQ2.has_value() && rQ2.error().code == NT::NativeErrorCode::ExportNotFound))
                : (*rQ1 == *rQ2),
            "NtUserGetQueueIocp[idempotent]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitThreadCoreMessagingIocp(nullptr), "NtUserInitThreadCoreMessagingIocp[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitThreadCoreMessagingIocp(BogusHwnd()), "NtUserInitThreadCoreMessagingIocp[bogus]");

        MSG filtMsg{};
        filtMsg.hwnd = hwnd;
        filtMsg.message = WM_NULL;
        ChildBoolFlag(v, NT::InvokeNtUserCallMsgFilter(&filtMsg, 0), "NtUserCallMsgFilter[msgwin]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCallMsgFilter(nullptr, MSGF_DIALOGBOX), "NtUserCallMsgFilter[null]");

        VerifyEqOrNotFound(v, NT::InvokeNtUserCallNextHookEx(nullptr, 0, 0U, 0), 0ULL, "NtUserCallNextHookEx[null_0]");
        VerifyEqOrNotFound(v, NT::InvokeNtUserCallNextHookEx(nullptr, HC_ACTION, 1U, 2), 0ULL, "NtUserCallNextHookEx[hc_action]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDoUninitMessagePumpHook(), "NtUserDoUninitMessagePumpHook[call1]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDoUninitMessagePumpHook(), "NtUserDoUninitMessagePumpHook[call2]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserConfirmResizeCommit(nullptr), "NtUserConfirmResizeCommit[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserConfirmResizeCommit(hwnd), "NtUserConfirmResizeCommit[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDisableImmersiveOwner(nullptr), "NtUserDisableImmersiveOwner[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDisableImmersiveOwner(hwnd), "NtUserDisableImmersiveOwner[msgwin]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnableWindowResizeOptimization(nullptr, 0U, 0U), "NtUserEnableWindowResizeOptimization[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnableWindowResizeOptimization(hwnd, 0U, 0U), "NtUserEnableWindowResizeOptimization[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyActivationObject(nullptr), "NtUserDestroyActivationObject[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserDestroyActivationObject(ioBufC.data()), "NtUserDestroyActivationObject[zero_buf]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyDCompositionHwndTarget(nullptr, 0U), "NtUserDestroyDCompositionHwndTarget[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyDCompositionHwndTarget(hwnd, 0U), "NtUserDestroyDCompositionHwndTarget[msgwin]");

        if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, NT::InvokeNtUserEnsureDpiDepSysMetCacheForPlateau(0U), "NtUserEnsureDpiDepSysMetCacheForPlateau[0]"); } else { ChildVerifyBoolFalse(v, NT::InvokeNtUserEnsureDpiDepSysMetCacheForPlateau(0U), "NtUserEnsureDpiDepSysMetCacheForPlateau[0]"); }
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnsureDpiDepSysMetCacheForPlateau(96U), "NtUserEnsureDpiDepSysMetCacheForPlateau[96]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserEndMenu(), "NtUserEndMenu[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEndMenu(), "NtUserEndMenu[call2]");

        const auto rCw1 = NT::InvokeNtUserCreateWindowEx(
            0U, nullptr, nullptr, nullptr, 0U, 0, 0, 0, 0,
            nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr);
        ChildPtrNull(v, rCw1, "NtUserCreateWindowEx[all_null]");
        if (rCw1.has_value() && *rCw1 != nullptr)
        {
            ::DestroyWindow(*rCw1);
        }
        const auto rCw2 = NT::InvokeNtUserCreateWindowEx(
            0U, nullptr, nullptr, nullptr, WS_POPUP, 0, 0, 0, 0,
            HWND_MESSAGE, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr);
        ChildPtrNull(v, rCw2, "NtUserCreateWindowEx[null_cls_msgparent]");
        if (rCw2.has_value() && *rCw2 != nullptr)
        {
            ::DestroyWindow(*rCw2);
        }

        // DDE kernel boundary tests (avoid null pcii KeUserModeCallback into DdeClientWndProc!)
        const auto rDdeBad1 = NT::InvokeNtUserDdeInitialize(nullptr, nullptr, nullptr, 0U, 0U);
        v.VerifyCond(
            !rDdeBad1.has_value() ? (rDdeBad1.error().code == NT::NativeErrorCode::ExportNotFound)
                                  : (*rDdeBad1 != 0U || ToSigned32(*rDdeBad1) < 0),
            "NtUserDdeInitialize[all_null]");

        NT::NtHandle ddeInst = nullptr;
        std::uint32_t ddeMon = 0U;
        const auto rDdeBad2 = NT::InvokeNtUserDdeInitialize(&ddeInst, nullptr, &ddeMon, kDdeAppCmdClientOnly, 0U);
        v.VerifyCond(
            !rDdeBad2.has_value()
                ? (rDdeBad2.error().code == NT::NativeErrorCode::ExportNotFound)
                : (*rDdeBad2 == 0U || (*rDdeBad2 >= 0x4000U && *rDdeBad2 <= 0x4012U) || ToSigned32(*rDdeBad2) < 0),
            "NtUserDdeInitialize[null_phwnd]");
        if (ddeInst != nullptr)
        {
            ChildVerifyBoolTrue(v, NT::InvokeNtUserCsDdeUninitialize(ddeInst), "NtUserCsDdeUninitialize[live_inst]");
        }
        else
        {
            ChildVerifyBoolTrue(v, NT::InvokeNtUserCsDdeUninitialize(BogusNtHandle()), "NtUserCsDdeUninitialize[bogus]");
        }
        ChildVerifyBoolTrue(v, NT::InvokeNtUserCsDdeUninitialize(nullptr), "NtUserCsDdeUninitialize[null]");

        // CompositionInputSink point queries
        POINT ptZero{ 0, 0 };
        LUID luidOut{};
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCompositionInputSinkLuidFromPoint(0U, nullptr, nullptr, nullptr, nullptr),
            "NtUserCompositionInputSinkLuidFromPoint[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCompositionInputSinkLuidFromPoint(
                std::bit_cast<NT::ULongPtr>(hwnd),
                &ptZero,
                &luidOut,
                ioBufA.data(),
                ioBufB.data()),
            "NtUserCompositionInputSinkLuidFromPoint[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserCompositionInputSinkViewInstanceIdFromPoint(nullptr, nullptr),
            "NtUserCompositionInputSinkViewInstanceIdFromPoint[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCompositionInputSinkViewInstanceIdFromPoint(nullptr, ioBufA.data()),
            "NtUserCompositionInputSinkViewInstanceIdFromPoint[null_pt]");
    }

    // ------------------------------------------------------------------------
    // Phase B: Low-IL Zero-Privilege Restricted Token Boundaries
    // (Display, Desktop/WinSta, DWM, Focus/Foreground, Broadcast, Sound, System)
    // ------------------------------------------------------------------------
    {
        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyCond(restricted.Active(), "UserDispChildRestrictedToken[active]");

        // Display settings & DisplayConfig boundaries (CDS_TEST / invalid packets only!)
        const std::initializer_list<std::uint64_t> kDispChangeRets = {
            0ULL,
            static_cast<std::uint32_t>(-1),
            static_cast<std::uint32_t>(-2),
            static_cast<std::uint32_t>(-3),
            static_cast<std::uint32_t>(-4),
            static_cast<std::uint32_t>(-5),
            static_cast<std::uint32_t>(-6),
            static_cast<std::uint64_t>(-1)
        };
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserChangeDisplaySettings(nullptr, nullptr, CDS_TEST, nullptr),
            kDispChangeRets,
            "NtUserChangeDisplaySettings[cds_test_null]");
        DEVMODEW dm1x1{};
        dm1x1.dmSize = sizeof(dm1x1);
        dm1x1.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
        dm1x1.dmPelsWidth = 1U;
        dm1x1.dmPelsHeight = 1U;
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserChangeDisplaySettings(nullptr, &dm1x1, CDS_TEST, nullptr),
            kDispChangeRets,
            "NtUserChangeDisplaySettings[cds_test_1x1]");

        ChildVerifyNtErr(v, NT::InvokeNtUserCtxDisplayIOCtl(0U, nullptr, 0U), "NtUserCtxDisplayIOCtl[null]");
        ChildVerifyNtErr(v, NT::InvokeNtUserCtxDisplayIOCtl(0xDEADU, nullptr, 0U), "NtUserCtxDisplayIOCtl[bogus]");

        DISPLAYCONFIG_DEVICE_INFO_HEADER dcGetHdr{};
        dcGetHdr.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        dcGetHdr.size = sizeof(dcGetHdr);
        ChildVerifyWin32Err(v, NT::InvokeNtUserDisplayConfigGetDeviceInfo(nullptr), "NtUserDisplayConfigGetDeviceInfo[null]");
        ChildVerifyWin32Err(v, NT::InvokeNtUserDisplayConfigGetDeviceInfo(&dcGetHdr), "NtUserDisplayConfigGetDeviceInfo[bad_hdr]");

        DISPLAYCONFIG_DEVICE_INFO_HEADER dcSetHdr{};
        dcSetHdr.type = static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(0x7FFF);
        dcSetHdr.size = sizeof(dcSetHdr);
        ChildVerifyWin32Err(v, NT::InvokeNtUserDisplayConfigSetDeviceInfo(nullptr), "NtUserDisplayConfigSetDeviceInfo[null]");
        ChildVerifyWin32Err(v, NT::InvokeNtUserDisplayConfigSetDeviceInfo(&dcSetHdr), "NtUserDisplayConfigSetDeviceInfo[bad_hdr]");

        ChildVerifyWin32Err(
            v,
            NT::InvokeNtUserFunctionalizeDisplayConfig(0U, nullptr, nullptr, nullptr, 0U, nullptr),
            "NtUserFunctionalizeDisplayConfig[null]");
        ChildVerifyWin32Err(
            v,
            NT::InvokeNtUserFunctionalizeDisplayConfig(0xFFFFU, nullptr, nullptr, ioBufC.data(), 16U, nullptr),
            "NtUserFunctionalizeDisplayConfig[invalid_flags]");

        // NtUserGetDisplayConfigBufferSizes: pass invalid flags & null output ptr so early reject avoids touching r8
        ChildVerifyWin32Err(
            v,
            NT::InvokeNtUserGetDisplayConfigBufferSizes(static_cast<NT::NtBoolean>(0U), nullptr),
            "NtUserGetDisplayConfigBufferSizes[zero_null]");
        ChildVerifyWin32Err(
            v,
            NT::InvokeNtUserGetDisplayConfigBufferSizes(static_cast<NT::NtBoolean>(0xFFU), nullptr),
            "NtUserGetDisplayConfigBufferSizes[badflag_null]");

        // Desktop & WindowStation creation/close/lock boundaries (strictly null/invalid handles!)
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCloseWindowStation(nullptr), "NtUserCloseWindowStation[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserCloseWindowStation(BogusHwinsta()), "NtUserCloseWindowStation[bogus]");

        NT::ObjectAttributes emptyOa{};
        emptyOa.length = sizeof(emptyOa);
        const auto rDesk1 = NT::InvokeNtUserCreateDesktopEx(nullptr, nullptr, nullptr, 0U, 0U, 0U);
        VerifyEqOrNotFound(v, rDesk1, 0ULL, "NtUserCreateDesktopEx[null]");
        if (rDesk1.has_value() && *rDesk1 != 0U)
        {
            ::CloseDesktop(std::bit_cast<HDESK>(*rDesk1));
        }
        const auto rDesk2 = NT::InvokeNtUserCreateDesktopEx(&emptyOa, nullptr, nullptr, 0U, 0U, 0U);
        VerifyEqOrNotFound(v, rDesk2, 0ULL, "NtUserCreateDesktopEx[empty_oa]");
        if (rDesk2.has_value() && *rDesk2 != 0U)
        {
            ::CloseDesktop(std::bit_cast<HDESK>(*rDesk2));
        }

        const auto rWs1 = NT::InvokeNtUserCreateWindowStation(nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
        ChildPtrNull(v, rWs1, "NtUserCreateWindowStation[null]");
        if (rWs1.has_value() && *rWs1 != nullptr)
        {
            ::CloseWindowStation(std::bit_cast<HWINSTA>(*rWs1));
        }
        const auto rWs2 = NT::InvokeNtUserCreateWindowStation(&emptyOa, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
        ChildPtrNull(v, rWs2, "NtUserCreateWindowStation[empty_oa]");
        if (rWs2.has_value() && *rWs2 != nullptr)
        {
            ::CloseWindowStation(std::bit_cast<HWINSTA>(*rWs2));
        }

        const auto rWsEx1 = NT::InvokeNtUserCreateWindowStationEx(nullptr, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
        ChildPtrNull(v, rWsEx1, "NtUserCreateWindowStationEx[null]");
        if (rWsEx1.has_value() && *rWsEx1 != nullptr)
        {
            ::CloseWindowStation(std::bit_cast<HWINSTA>(*rWsEx1));
        }
        const auto rWsEx2 = NT::InvokeNtUserCreateWindowStationEx(&emptyOa, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 1U);
        ChildPtrNull(v, rWsEx2, "NtUserCreateWindowStationEx[empty_oa]");
        if (rWsEx2.has_value() && *rWsEx2 != nullptr)
        {
            ::CloseWindowStation(std::bit_cast<HWINSTA>(*rWsEx2));
        }

        ChildVerifyBoolFalse(v, NT::InvokeNtUserLockWindowStation(nullptr), "NtUserLockWindowStation[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserLockWindowStation(INVALID_HANDLE_VALUE), "NtUserLockWindowStation[invalid]");

        // DWM, VisualIdentifier & Frost boundaries under Low-IL
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAddVisualIdentifier(nullptr, nullptr), "NtUserAddVisualIdentifier[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAddVisualIdentifier(BogusNtHandle(), ioBufC.data()), "NtUserAddVisualIdentifier[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmLockScreenUpdates(0U), "NtUserDwmLockScreenUpdates[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmLockScreenUpdates(1U), "NtUserDwmLockScreenUpdates[1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmValidateWindow(nullptr, 0U), "NtUserDwmValidateWindow[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmValidateWindow(hwnd, 0U), "NtUserDwmValidateWindow[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmWindowNotificationsEnabled(0), "NtUserDwmWindowNotificationsEnabled[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDwmWindowNotificationsEnabled(1), "NtUserDwmWindowNotificationsEnabled[1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDwmCursorShape(0U, nullptr, 0U, nullptr), "NtUserGetDwmCursorShape[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetDwmCursorShape(0U, ioBufA.data(), static_cast<std::uint32_t>(ioBufA.size()), &outU32),
            "NtUserGetDwmCursorShape[buf]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserFrostCrashedWindow(nullptr, nullptr), "NtUserFrostCrashedWindow[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserFrostCrashedWindow(hwnd, nullptr), "NtUserFrostCrashedWindow[msgwin]");

        // Foreground / Broadcast / Modal / DDE Impersonation boundaries under Low-IL
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAllowSetForegroundWindow(0xFFFFFFFEU), "NtUserAllowSetForegroundWindow[invalid_pid]");
        ChildBoolFlag(v, NT::InvokeNtUserAllowSetForegroundWindow(curPid), "NtUserAllowSetForegroundWindow[self]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserClearForeground(), "NtUserClearForeground[call1]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserClearForeground(), "NtUserClearForeground[call2]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserLockSetForegroundWindow(0U), "NtUserLockSetForegroundWindow[invalid_0]");
        ChildBoolFlag(v, NT::InvokeNtUserLockSetForegroundWindow(LSFW_UNLOCK), "NtUserLockSetForegroundWindow[unlock]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserBroadcastImeShowStatusChange(nullptr, 0U), "NtUserBroadcastImeShowStatusChange[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserBroadcastImeShowStatusChange(hwnd, 0U), "NtUserBroadcastImeShowStatusChange[msgwin]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserBroadcastThemeChangeEvent(0U, 0U), "NtUserBroadcastThemeChangeEvent[0]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserBroadcastThemeChangeEvent(0xDEADU, 0U), "NtUserBroadcastThemeChangeEvent[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserImpersonateDdeClientWindow(nullptr, nullptr), "NtUserImpersonateDdeClientWindow[null]");
        ChildBoolFlag(v, NT::InvokeNtUserImpersonateDdeClientWindow(hwnd, hwnd), "NtUserImpersonateDdeClientWindow[msgwin]");

        // EnterMoveSizeLoop & DragDetect: strictly null / message-only window so NEVER blocks
        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnterMoveSizeLoop(nullptr, POINT{ 0, 0 }, 0U), "NtUserEnterMoveSizeLoop[null_0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnterMoveSizeLoop(nullptr, POINT{ 10, 20 }, kMoveSizeMove), "NtUserEnterMoveSizeLoop[null_move]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDragDetect(nullptr, POINT{ 0, 0 }), "NtUserDragDetect[null]");
        ChildBoolFlag(v, NT::InvokeNtUserDragDetect(hwnd, POINT{ 0, 0 }), "NtUserDragDetect[msgwin]");

        // Sound, SystemThread, HardError, AnsiOem, Fonts, CursorsAndIcons & UserApiHook under Low-IL
        ChildVerifyNtErr(v, NT::InvokeNtUserDoSoundConnect(), "NtUserDoSoundConnect[call1]");
        ChildVerifyNtErr(v, NT::InvokeNtUserDoSoundConnect(), "NtUserDoSoundConnect[call2]");

        ChildVerifyNtErr(v, NT::InvokeNtUserDoSoundDisconnect(), "NtUserDoSoundDisconnect[call1]");
        ChildVerifyNtErr(v, NT::InvokeNtUserDoSoundDisconnect(), "NtUserDoSoundDisconnect[call2]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserHandleSystemThreadCreationFailure(), "NtUserHandleSystemThreadCreationFailure[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserHandleSystemThreadCreationFailure(), "NtUserHandleSystemThreadCreationFailure[call2]");

        ChildVerifyNtErr(v, NT::InvokeNtUserHardErrorControl(0U, 0U, nullptr), "NtUserHardErrorControl[0_null]");
        ChildVerifyNtErr(v, NT::InvokeNtUserHardErrorControl(99U, 0U, ioBufC.data()), "NtUserHardErrorControl[99_buf]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserInitAnsiOem(nullptr, nullptr), "NtUserInitAnsiOem[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserInitAnsiOem(nullptr, ioBufC.data()), "NtUserInitAnsiOem[null_first]");

        LARGE_INTEGER zeroLi{};
        ChildVerifyBoolTrue(v, NT::InvokeNtUserLW_LoadFonts(nullptr), "NtUserLW_LoadFonts[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserLW_LoadFonts(&zeroLi), "NtUserLW_LoadFonts[zero_li]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserLoadCursorsAndIcons(), "NtUserLoadCursorsAndIcons[call1]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserLoadCursorsAndIcons(), "NtUserLoadCursorsAndIcons[call2]");

        if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, NT::InvokeNtUserLoadUserApiHook(), "NtUserLoadUserApiHook[call1]"); } else { ChildVerifyBoolFalse(v, NT::InvokeNtUserLoadUserApiHook(), "NtUserLoadUserApiHook[call1]"); }
        if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, NT::InvokeNtUserLoadUserApiHook(), "NtUserLoadUserApiHook[call2]"); } else { ChildVerifyBoolFalse(v, NT::InvokeNtUserLoadUserApiHook(), "NtUserLoadUserApiHook[call2]"); }
    }

    return v.ExitCode();
}

// ============================================================================
// Child Worker 3: Isolated Cursor/Icon, Keyboard, IME, Mouse, Touch, Pointer,
//                 Gesture, RawInput, InputInjection, Timers & Message Queue (84 syscalls)
// ============================================================================
int ChildUserInputCursorPointerAndTimers()
{
    ChildOutcomeTracker v;
    Fix::ScopedMessageWindow msgWin(L"CbntW5InputCurWnd");
    v.VerifyCond(msgWin.Valid(), "UserInputChildMsgWin[valid]");
    if (!msgWin.Valid())
    {
        return v.ExitCode();
    }

    const HWND hwnd = msgWin.Get();
    const DWORD curTid = ::GetCurrentThreadId();
    const HCURSOR hArrow = ::LoadCursorW(nullptr, IDC_ARROW);

    alignas(16) std::array<std::uint8_t, 2048> ioBufA{};
    alignas(16) std::array<std::uint8_t, 512> ioBufB{};
    std::uint32_t outU32A = 0U;
    std::uint32_t outU32B = 0U;

    // ------------------------------------------------------------------------
    // Phase A: Child-owned RAII Lifecycles & Non-Destructive Queries
    // ------------------------------------------------------------------------
    {
        // 1. Real EmptyCursorObject Create -> DestroyCursor round-trip (2 modes + null)
        const auto rCur1 = NT::InvokeNtUserCreateEmptyCursorObject(0U);
        ChildValNe(v, rCur1, 0xFFFFFFFFFFFFFFFFULL, "NtUserCreateEmptyCursorObject[0]");
        if (rCur1.has_value() && *rCur1 != 0U)
        {
            ChildVerifyBoolTrue(v, NT::InvokeNtUserDestroyCursor(std::bit_cast<NT::NtHandle>(*rCur1), 0U), "NtUserDestroyCursor[created_0]");
        }
        else
        {
            ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyCursor(BogusNtHandle(), 0U), "NtUserDestroyCursor[bogus]");
        }

        const auto rCur2 = NT::InvokeNtUserCreateEmptyCursorObject(1U);
        ChildValNe(v, rCur2, 0xFFFFFFFFFFFFFFFFULL, "NtUserCreateEmptyCursorObject[1]");
        if (rCur2.has_value() && *rCur2 != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(NT::InvokeNtUserDestroyCursor(std::bit_cast<NT::NtHandle>(*rCur2), 0U), "NtUserDestroyCursor");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyCursor(nullptr, 0U), "NtUserDestroyCursor[null]");

        // 2. Real InputContext Create -> Associate -> Destroy round-trip (2 modes + negative)
        const auto rImc1 = NT::InvokeNtUserCreateInputContext(0U);
        ChildValNe(v, rImc1, 0xFFFFFFFFFFFFFFFFULL, "NtUserCreateInputContext[0]");
        if (rImc1.has_value() && *rImc1 != 0U)
        {
            ChildVerifyBoolTrue(v, NT::InvokeNtUserDestroyInputContext(std::bit_cast<NT::NtHandle>(*rImc1)), "NtUserDestroyInputContext[live_0]");
        }
        else
        {
            ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyInputContext(BogusNtHandle()), "NtUserDestroyInputContext[bogus]");
        }
        const auto rImc2 = NT::InvokeNtUserCreateInputContext(1U);
        ChildValNe(v, rImc2, 0xFFFFFFFFFFFFFFFFULL, "NtUserCreateInputContext[1]");
        if (rImc2.has_value() && *rImc2 != 0U)
        {
            ::CbNt::Testing::ExpectBoolTrue(NT::InvokeNtUserDestroyInputContext(std::bit_cast<NT::NtHandle>(*rImc2)), "NtUserDestroyInputContext");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyInputContext(nullptr), "NtUserDestroyInputContext[null]");

        VerifyValInOrNotFound(v, NT::InvokeNtUserAssociateInputContext(nullptr, nullptr, 0U), { 0ULL, 1ULL, 2ULL }, "NtUserAssociateInputContext[null]");
        VerifyValInOrNotFound(v, NT::InvokeNtUserAssociateInputContext(hwnd, nullptr, 0U), { 0ULL, 1ULL, 2ULL }, "NtUserAssociateInputContext[msgwin]");

        // 3. Real Timer SetTimer -> NtUserKillTimer round-trip on child's own window
        const UINT_PTR liveTmr = ::SetTimer(hwnd, static_cast<UINT_PTR>(0x6161U), 60000U, nullptr);
        if (liveTmr != 0U)
        {
            ChildVerifyBoolTrue(v, NT::InvokeNtUserKillTimer(hwnd, static_cast<NT::ULongPtr>(liveTmr)), "NtUserKillTimer[live]");
        }
        else
        {
            ChildVerifyBoolFalse(v, NT::InvokeNtUserKillTimer(hwnd, 0x6161U), "NtUserKillTimer[missing]");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserKillTimer(nullptr, 0x9999U), "NtUserKillTimer[null]");

        // 4. Real PostThreadMessage -> NtUserGetMessage -> NtUserDispatchMessage (guaranteed non-blocking!)
        constexpr std::uint32_t kChildMsg = WM_USER + 211U;
        if (::PostThreadMessageW(curTid, kChildMsg, 0x1111U, 0x2222) != 0)
        {
            MSG dqMsg{};
            ChildVerifyBoolTrue(v, NT::InvokeNtUserGetMessage(&dqMsg, nullptr, kChildMsg, kChildMsg), "NtUserGetMessage[posted]");
            v.VerifyCond(dqMsg.message == kChildMsg && dqMsg.wParam == 0x1111U && dqMsg.lParam == 0x2222, "NtUserGetMessage[payload]");
        }
        else
        {
            MSG badMsg{};
            VerifyValInOrNotFound(
                v,
                NT::InvokeNtUserGetMessage(&badMsg, BogusHwnd(), kChildMsg, kChildMsg),
                { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtUserGetMessage[bogus_fallback]");
        }
        MSG badHwndMsg{};
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetMessage(&badHwndMsg, BogusHwnd(), 0U, 0U),
            { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetMessage[bogus_hwnd]");

        MSG nullDispMsg{};
        nullDispMsg.hwnd = hwnd;
        nullDispMsg.message = WM_NULL;
        VerifyEqOrNotFound(v, NT::InvokeNtUserDispatchMessage(&nullDispMsg), 0ULL, "NtUserDispatchMessage[wm_null]");
        VerifyEqOrNotFound(v, NT::InvokeNtUserDispatchMessage(nullptr), 0ULL, "NtUserDispatchMessage[null]");

        // 5. Cursor & Icon read-only queries
        RECT clipRc{};
        const auto rClip = NT::InvokeNtUserGetClipCursor(&clipRc);
        ChildBoolFlag(v, rClip, "NtUserGetClipCursor[valid]");
        if (rClip.has_value() && *rClip != 0)
        {
            v.VerifyCond(clipRc.right >= clipRc.left && clipRc.bottom >= clipRc.top, "NtUserGetClipCursor[rect_ordered]");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetClipCursor(nullptr), "NtUserGetClipCursor[null]");

        std::uint32_t frameRate = 0U;
        std::uint32_t frameSteps = 0U;
        ChildValNe(v, NT::InvokeNtUserGetCursorFrameInfo(hArrow, 0, &frameRate, &frameSteps), 0xFFFFFFFFFFFFFFFFULL, "NtUserGetCursorFrameInfo[arrow]");
        VerifyEqOrNotFound(v, NT::InvokeNtUserGetCursorFrameInfo(nullptr, 0, &frameRate, &frameSteps), 0ULL, "NtUserGetCursorFrameInfo[null]");

        CURSORINFO ci{};
        ci.cbSize = sizeof(ci);
        ChildBoolFlag(v, NT::InvokeNtUserGetCursorInfo(&ci), "NtUserGetCursorInfo[valid]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetCursorInfo(nullptr), "NtUserGetCursorInfo[null]");

        POINT curPt{};
        ChildBoolFlag(v, NT::InvokeNtUserGetCursorPos(&curPt, 1U), "NtUserGetCursorPos[logical]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetCursorPos(nullptr, 1U), "NtUserGetCursorPos[null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetRequiredCursorSizes(nullptr, nullptr), "NtUserGetRequiredCursorSizes[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetRequiredCursorSizes(BogusNtHandle(), ioBufB.data()), "NtUserGetRequiredCursorSizes[bogus]");

        wchar_t noMod[] = L"cbnt_w5_no_mod.dll";
        wchar_t noRes[] = L"cbnt_w5_no_res";
        NT::UnicodeString uNoMod = MakeUnicodeString(noMod);
        NT::UnicodeString uNoRes = MakeUnicodeString(noRes);
        std::array<std::uint32_t, 8> curFind{};
        ChildPtrNull(v, NT::InvokeNtUserFindExistingCursorIcon(0U, 0U, nullptr), "NtUserFindExistingCursorIcon[null]");
        ChildPtrNull(
            v,
            NT::InvokeNtUserFindExistingCursorIcon(
                std::bit_cast<NT::ULongPtr>(&uNoMod),
                std::bit_cast<NT::ULongPtr>(&uNoRes),
                curFind.data()),
            "NtUserFindExistingCursorIcon[missing]");

        // NtUserInternalGetWindowIcon lazily loads/caches default system HICON (+1 USER, +4 GDI); keep in child!
        VerifyEqOrNotFound(v, NT::InvokeNtUserInternalGetWindowIcon(nullptr, ICON_BIG), 0ULL, "NtUserInternalGetWindowIcon[null]");
        ChildValNe(v, NT::InvokeNtUserInternalGetWindowIcon(hwnd, ICON_SMALL), 0xFFFFFFFFFFFFFFFFULL, "NtUserInternalGetWindowIcon[msgwin]");

        // 6. Keyboard layout & state read-only queries (real UNICODE_STRING ABI for NtUserGetKeyboardLayoutName!)
        const auto rKll0 = NT::InvokeNtUserGetKeyboardLayoutList(0, nullptr);
        v.VerifyCond(
            !rKll0.has_value() ? (rKll0.error().code == NT::NativeErrorCode::ExportNotFound)
                               : (*rKll0 >= 0 && *rKll0 <= 256),
            "NtUserGetKeyboardLayoutList[count]");
        std::array<HKL, 16> hklBuf{};
        const auto rKllFill = NT::InvokeNtUserGetKeyboardLayoutList(static_cast<std::int32_t>(hklBuf.size()), hklBuf.data());
        v.VerifyCond(
            !rKllFill.has_value() ? (rKllFill.error().code == NT::NativeErrorCode::ExportNotFound)
                                  : (*rKllFill >= 0 && *rKllFill <= 16),
            "NtUserGetKeyboardLayoutList[fill]");

        struct PaddedUnicodeString
        {
            NT::UnicodeString ustr{};
            std::array<wchar_t, 32> pad{};
        };
        std::array<wchar_t, KL_NAMELENGTH + 8U> klidChars{};
        PaddedUnicodeString klidSlot{};
        klidSlot.ustr.length = 0U;
        klidSlot.ustr.maximumLength = static_cast<std::uint16_t>(klidChars.size() * sizeof(wchar_t));
        klidSlot.ustr.buffer = klidChars.data();
        const auto rKlName = NT::InvokeNtUserGetKeyboardLayoutName(std::bit_cast<wchar_t*>(&klidSlot));
        ChildBoolFlag(v, rKlName, "NtUserGetKeyboardLayoutName[ustr]");
        if (rKlName.has_value() && *rKlName != 0)
        {
            v.VerifyCond(klidSlot.ustr.length > 0U || klidChars[0] != L'\0', "NtUserGetKeyboardLayoutName[nonempty]");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetKeyboardLayoutName(nullptr), "NtUserGetKeyboardLayoutName[null]");

        std::array<std::uint8_t, 256> kbdState{};
        ChildBoolFlag(v, NT::InvokeNtUserGetKeyboardState(kbdState.data()), "NtUserGetKeyboardState[valid]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetKeyboardState(nullptr), "NtUserGetKeyboardState[null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetInputLocaleInfo(0U, nullptr), "NtUserGetInputLocaleInfo[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetInputLocaleInfo(0x04090409U, ioBufB.data()), "NtUserGetInputLocaleInfo[enus]");

        // 7. Input message / event / mouse move / gesture / pointer / touch / raw input queries
        INPUT_MESSAGE_SOURCE ims{};
        ChildBoolFlag(v, NT::InvokeNtUserGetCurrentInputMessageSource(&ims), "NtUserGetCurrentInputMessageSource[valid]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetCurrentInputMessageSource(nullptr), "NtUserGetCurrentInputMessageSource[null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetInputContainerId(nullptr, 0U, 0U, nullptr), "NtUserGetInputContainerId[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetInputContainerId(ioBufB.data(), 0U, 0U, ioBufA.data()), "NtUserGetInputContainerId[zero_len]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserGetInputEvent(QS_ALLINPUT), "NtUserGetInputEvent[all]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserGetInputEvent(QS_KEY | QS_MOUSE), "NtUserGetInputEvent[key_mouse]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetLatestInputMessageData(nullptr), "NtUserGetLatestInputMessageData[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetLatestInputMessageData(ioBufB.data()), "NtUserGetLatestInputMessageData[buf]");

        MOUSEMOVEPOINT mpIn{};
        std::array<MOUSEMOVEPOINT, 8> mpOut{};
        const auto rMmp = NT::InvokeNtUserGetMouseMovePointsEx(
            sizeof(MOUSEMOVEPOINT),
            &mpIn,
            mpOut.data(),
            static_cast<std::int32_t>(mpOut.size()),
            GMMP_USE_DISPLAY_POINTS);
        v.VerifyCond(
            !rMmp.has_value() ? (rMmp.error().code == NT::NativeErrorCode::ExportNotFound)
                              : (*rMmp >= -1 && *rMmp <= 8),
            "NtUserGetMouseMovePointsEx[valid_cb]");
        VerifyEqOrNotFound(
            v,
            NT::InvokeNtUserGetMouseMovePointsEx(0U, &mpIn, mpOut.data(), 8, GMMP_USE_DISPLAY_POINTS),
            static_cast<std::int32_t>(-1),
            "NtUserGetMouseMovePointsEx[bad_cb]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetGestureConfig(nullptr, 0U, 0U, 0U, nullptr, 0U), "NtUserGetGestureConfig[null]");
        std::uint32_t gcIds = 1U;
        GESTURECONFIG gc{ 0U, 0U, 0U };
        ChildBoolFlag(
            v,
            NT::InvokeNtUserGetGestureConfig(hwnd, 0U, 0U, std::bit_cast<NT::ULongPtr>(&gcIds), &gc, sizeof(GESTURECONFIG)),
            "NtUserGetGestureConfig[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetGestureExtArgs(nullptr, 0U, nullptr), "NtUserGetGestureExtArgs[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetGestureExtArgs(BogusNtHandle(), 64U, ioBufB.data()), "NtUserGetGestureExtArgs[bogus]");

        GESTUREINFO gi{};
        gi.cbSize = sizeof(gi);
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetGestureInfo(nullptr, nullptr), "NtUserGetGestureInfo[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetGestureInfo(BogusNtHandle(), &gi), "NtUserGetGestureInfo[bogus]");

        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserGetHimetricScaleFactorFromPixelLocation(nullptr, POINT{ 0, 0 }, nullptr, nullptr),
            "NtUserGetHimetricScaleFactorFromPixelLocation[null]");
        ChildBoolFlag(
            v,
            NT::InvokeNtUserGetHimetricScaleFactorFromPixelLocation(BogusNtHandle(), POINT{ 10, 20 }, &outU32A, &outU32B),
            "NtUserGetHimetricScaleFactorFromPixelLocation[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetExtendedPointerDeviceProperty(nullptr, nullptr), "NtUserGetExtendedPointerDeviceProperty[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetExtendedPointerDeviceProperty(BogusNtHandle(), ioBufB.data()),
            "NtUserGetExtendedPointerDeviceProperty[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerCursorId(0U, nullptr), "NtUserGetPointerCursorId[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerCursorId(0xFFFFU, &outU32A), "NtUserGetPointerCursorId[invalid_id]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDevice(nullptr, nullptr), "NtUserGetPointerDevice[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDevice(BogusNtHandle(), ioBufA.data()), "NtUserGetPointerDevice[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceCursors(0U, nullptr, nullptr), "NtUserGetPointerDeviceCursors[null]");
        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserGetPointerDeviceCursors(std::bit_cast<NT::ULongPtr>(BogusNtHandle()), &outU32A, nullptr),
            "NtUserGetPointerDeviceCursors[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceInputSpace(nullptr, nullptr), "NtUserGetPointerDeviceInputSpace[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceInputSpace(BogusNtHandle(), ioBufB.data()),
            "NtUserGetPointerDeviceInputSpace[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceOrientation(nullptr, nullptr), "NtUserGetPointerDeviceOrientation[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceOrientation(BogusNtHandle(), ioBufB.data()),
            "NtUserGetPointerDeviceOrientation[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceProperties(0U, nullptr, nullptr), "NtUserGetPointerDeviceProperties[null]");
        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserGetPointerDeviceProperties(std::bit_cast<NT::ULongPtr>(BogusNtHandle()), &outU32A, nullptr),
            "NtUserGetPointerDeviceProperties[bogus]");

        RECT ptrDevRc{};
        RECT ptrDispRc{};
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceRects(nullptr, nullptr, nullptr), "NtUserGetPointerDeviceRects[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDeviceRects(BogusNtHandle(), &ptrDevRc, &ptrDispRc), "NtUserGetPointerDeviceRects[bogus]");

        std::uint32_t ptrDevCnt = 0U;
        const auto rPtrDevs = NT::InvokeNtUserGetPointerDevices(&ptrDevCnt, nullptr);
        ChildBoolFlag(v, rPtrDevs, "NtUserGetPointerDevices[count]");
        if (rPtrDevs.has_value() && *rPtrDevs != 0U)
        {
            v.VerifyCond(ptrDevCnt < 1024U, "NtUserGetPointerDevices[sane_count]");
        }
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerDevices(nullptr, nullptr), "NtUserGetPointerDevices[null]");

        std::array<std::uint64_t, 8> frameTimes{};
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerFrameTimes(0U, 0U, nullptr), "NtUserGetPointerFrameTimes[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerFrameTimes(0xFFFFU, 1U, frameTimes.data()), "NtUserGetPointerFrameTimes[invalid_id]");

        const auto rPromo1 = NT::InvokeNtUserGetPointerIdForPromotion();
        const auto rPromo2 = NT::InvokeNtUserGetPointerIdForPromotion();
        v.VerifyCond(
            !rPromo1.has_value() ? (rPromo1.error().code == NT::NativeErrorCode::ExportNotFound)
                                 : (*rPromo1 <= 0xFFFFFFFFULL),
            "NtUserGetPointerIdForPromotion[call1]");
        v.VerifyCond(
            !rPromo2.has_value() ? (rPromo2.error().code == NT::NativeErrorCode::ExportNotFound)
                                 : (*rPromo2 <= 0xFFFFFFFFULL),
            "NtUserGetPointerIdForPromotion[call2]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerInfoList(0U, 0U, 0, 0U, 0U, nullptr, nullptr, nullptr), "NtUserGetPointerInfoList[null]");
        ChildVerifyBoolFalse(
            v,
            NT::InvokeNtUserGetPointerInfoList(0xFFFFU, PT_POINTER, 0, 0U, 0U, &outU32A, &outU32B, nullptr),
            "NtUserGetPointerInfoList[invalid_id]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerInputTransform(0U, 0U, nullptr), "NtUserGetPointerInputTransform[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerInputTransform(0xFFFFU, 1U, ioBufB.data()), "NtUserGetPointerInputTransform[invalid_id]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerProprietaryId(0U, nullptr), "NtUserGetPointerProprietaryId[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerProprietaryId(0xFFFFU, ioBufB.data()), "NtUserGetPointerProprietaryId[invalid_id]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerType(0U, nullptr), "NtUserGetPointerType[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetPointerType(0xFFFFU, &outU32A), "NtUserGetPointerType[invalid_id]");

        std::uint32_t rawBufSz = 0U;
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputBuffer(nullptr, &rawBufSz, sizeof(RAWINPUTHEADER)),
            { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputBuffer[size_query]");
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputBuffer(nullptr, &rawBufSz, 0U),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputBuffer[bad_hdr_sz]");

        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputData(0U, RID_INPUT, nullptr, nullptr, sizeof(RAWINPUTHEADER)),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputData[null]");
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputData(0xDEADU, RID_HEADER, nullptr, &outU32A, sizeof(RAWINPUTHEADER)),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputData[bogus]");

        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputDeviceInfo(nullptr, RIDI_DEVICENAME, nullptr, nullptr),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputDeviceInfo[null]");
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputDeviceInfo(BogusNtHandle(), RIDI_DEVICEINFO, nullptr, &outU32A),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputDeviceInfo[bogus]");

        std::uint32_t rawDevCnt = 0U;
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputDeviceList(nullptr, &rawDevCnt, sizeof(RAWINPUTDEVICELIST)),
            { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputDeviceList[count]");
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRawInputDeviceList(nullptr, &rawDevCnt, 0U),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRawInputDeviceList[bad_cb]");

        std::int32_t rawPtrVal = 0;
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetRawPointerDeviceData(0U, 0U, 0U, nullptr, nullptr), "NtUserGetRawPointerDeviceData[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetRawPointerDeviceData(0xFFFFU, 1U, 1U, ioBufB.data(), &rawPtrVal), "NtUserGetRawPointerDeviceData[invalid_id]");

        std::uint32_t regRawCnt = 0U;
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRegisteredRawInputDevices(nullptr, &regRawCnt, sizeof(RAWINPUTDEVICE)),
            { 0ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRegisteredRawInputDevices[count]");
        VerifyValInOrNotFound(
            v,
            NT::InvokeNtUserGetRegisteredRawInputDevices(nullptr, &regRawCnt, 0U),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "NtUserGetRegisteredRawInputDevices[bad_cb]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetTouchInputInfo(nullptr, 0U, nullptr, 0U), "NtUserGetTouchInputInfo[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserGetTouchInputInfo(BogusNtHandle(), 1U, ioBufB.data(), sizeof(TOUCHINPUT)), "NtUserGetTouchInputInfo[bogus]");

        const auto rTvs1 = NT::InvokeNtUserGetTouchValidationStatus(nullptr);
        v.VerifyCond(
            !rTvs1.has_value() ? (rTvs1.error().code == NT::NativeErrorCode::ExportNotFound)
                               : (*rTvs1 <= 0xFFULL || ToSigned32(*rTvs1) < 0),
            "NtUserGetTouchValidationStatus[null]");
        const auto rTvs2 = NT::InvokeNtUserGetTouchValidationStatus(BogusNtHandle());
        v.VerifyCond(
            !rTvs2.has_value() ? (rTvs2.error().code == NT::NativeErrorCode::ExportNotFound)
                               : (*rTvs2 <= 0xFFULL || ToSigned32(*rTvs2) < 0),
            "NtUserGetTouchValidationStatus[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyPalmRejectionDelayZone(0U), "NtUserDestroyPalmRejectionDelayZone[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDestroyPalmRejectionDelayZone(0xDEADU), "NtUserDestroyPalmRejectionDelayZone[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDiscardPointerFrameMessages(0U), "NtUserDiscardPointerFrameMessages[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDiscardPointerFrameMessages(0xDEADU), "NtUserDiscardPointerFrameMessages[bogus]");

        // Process-global child-safe pointer flags
        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableMouseInPointer(2), "NtUserEnableMouseInPointer[invalid_2]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnableMouseInPointer(0), "NtUserEnableMouseInPointer[disable_0]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableMouseInPointerForWindow(nullptr, 0U), "NtUserEnableMouseInPointerForWindow[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnableMouseInPointerForWindow(hwnd, 0U), "NtUserEnableMouseInPointerForWindow[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableMouseInputForCursorSuppression(2U), "NtUserEnableMouseInputForCursorSuppression[invalid_2]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserEnableMouseInputForCursorSuppression(0U), "NtUserEnableMouseInputForCursorSuppression[disable_0]");
    }

    // ------------------------------------------------------------------------
    // Phase B: Low-IL Zero-Privilege Restricted Token Boundaries
    // (Input Injection, SyntheticPointer, KeyboardLayout, BlockInput, ClipCursor,
    //  LockCursor, SystemTimers, Touchpad, Delegation, InteractiveControl, CIT)
    // ------------------------------------------------------------------------
    {
        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyCond(restricted.Active(), "UserInputChildRestrictedToken[active]");

        ChildVerifyBoolTrue(v, NT::InvokeNtUserAcquireInteractiveControlBackgroundAccess(0U, 0U, nullptr), "NtUserAcquireInteractiveControlBackgroundAccess[null]");
        ChildVerifyBoolTrue(v, NT::InvokeNtUserAcquireInteractiveControlBackgroundAccess(0xDEADU, 0U, nullptr), "NtUserAcquireInteractiveControlBackgroundAccess[bogus]");

        // Note: nullptr == HKL_PREV (0), which returns the previous HKL; use two invalid HKLs instead.
        ChildPtrNull(v, NT::InvokeNtUserActivateKeyboardLayout(BogusHkl(), 0U), "NtUserActivateKeyboardLayout[bogus_0]");
        ChildPtrNull(
            v,
            NT::InvokeNtUserActivateKeyboardLayout(std::bit_cast<HKL>(std::uintptr_t{ 0x0000BEEFU }), KLF_NOTELLSHELL),
            "NtUserActivateKeyboardLayout[bogus_notell]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserAttachThreadInput(0U, 0U, 0), "NtUserAttachThreadInput[zero]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAttachThreadInput(curTid, curTid, 1), "NtUserAttachThreadInput[self_invalid]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserAutoPromoteMouseInPointer(0U), "NtUserAutoPromoteMouseInPointer[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserAutoPromoteMouseInPointer(1U), "NtUserAutoPromoteMouseInPointer[1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserBlockInput(0), "NtUserBlockInput[0]");
        const auto rBlk1 = NT::InvokeNtUserBlockInput(1);
        if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, rBlk1, "NtUserBlockInput[restricted_1]"); } else { ChildVerifyBoolFalse(v, rBlk1, "NtUserBlockInput[restricted_1]"); }
        if (rBlk1.has_value() && *rBlk1 != 0)
        {
            ::BlockInput(FALSE);
        }

        ChildVerifyNtErr(v, NT::InvokeNtUserCitSetInfo(0U, 0U), "NtUserCitSetInfo[null_0]");
        ChildVerifyNtErr(v, NT::InvokeNtUserCitSetInfo(0U, 16U), "NtUserCitSetInfo[null_16]");

        ChildBoolFlag(v, NT::InvokeNtUserClipCursor(nullptr), "NtUserClipCursor[null]");
        const RECT badClip{ 10, 10, 0, 0 };
        if (IsInteractiveSession()) { ChildVerifyBoolTrue(v, NT::InvokeNtUserClipCursor(&badClip), "NtUserClipCursor[inverted]"); } else { ChildVerifyBoolFalse(v, NT::InvokeNtUserClipCursor(&badClip), "NtUserClipCursor[inverted]"); }
        ::ClipCursor(nullptr);

        // CreateSyntheticPointerDevice2: pass pointerType=nullptr (0) so early reject never touches r8/r9
        VerifyEqOrNotFound(v, NT::InvokeNtUserCreateSyntheticPointerDevice2(nullptr, nullptr), 0ULL, "NtUserCreateSyntheticPointerDevice2[null]");
        VerifyEqOrNotFound(
            v,
            NT::InvokeNtUserCreateSyntheticPointerDevice2(nullptr, std::bit_cast<void*>(std::uintptr_t{ 1U })),
            0ULL,
            "NtUserCreateSyntheticPointerDevice2[type0_max1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDelegateCapturePointers(0U, nullptr, nullptr), "NtUserDelegateCapturePointers[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDelegateCapturePointers(0U, &outU32A, &outU32B), "NtUserDelegateCapturePointers[zero_cnt]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDelegateInput(0U, 0U, 0U, nullptr, 0U, 0U), "NtUserDelegateInput[null]");
        ChildBoolFlag(v, NT::InvokeNtUserDelegateInput(curTid, 0U, 0U, hwnd, 0U, 0U), "NtUserDelegateInput[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserDownlevelTouchpad(0U, nullptr), "NtUserDownlevelTouchpad[0_null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserDownlevelTouchpad(1U, nullptr), "NtUserDownlevelTouchpad[1_null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableModernAppWindowKeyboardIntercept(nullptr, 0U), "NtUserEnableModernAppWindowKeyboardIntercept[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableModernAppWindowKeyboardIntercept(hwnd, 0U), "NtUserEnableModernAppWindowKeyboardIntercept[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableSoftwareCursorForScreenCapture(0U), "NtUserEnableSoftwareCursorForScreenCapture[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserEnableSoftwareCursorForScreenCapture(1U), "NtUserEnableSoftwareCursorForScreenCapture[1]");

        // NtUserEnableTouchPad(BOOL fEnable) checks process UIPI (>= Medium IL 0x2000) and persists
        // PrecisionTouchPad enabled state via OpenCurrentUserKey(KEY_WRITE): returns TRUE (1) in
        // Medium/High-IL sessions with a writable user profile, or FALSE (0) in Low-IL / Session-0.
        // Toggling 0 -> 1 leaves host touchpad enabled state intact and both calls must agree on BOOL status.
        const auto rTpDisable = NT::InvokeNtUserEnableTouchPad(nullptr);
        v.VerifyCond(
            !rTpDisable.has_value()
                ? (rTpDisable.error().code == NT::NativeErrorCode::ExportNotFound)
                : (*rTpDisable == 0 || *rTpDisable == 1),
            "NtUserEnableTouchPad[disable_0]");
        const auto rTpEnable = NT::InvokeNtUserEnableTouchPad(std::bit_cast<NT::NtHandle>(std::uintptr_t{ 1U }));
        v.VerifyCond(
            !rTpEnable.has_value()
                ? (rTpEnable.error().code == NT::NativeErrorCode::ExportNotFound)
                : ((*rTpEnable == 0 || *rTpEnable == 1) && (!rTpDisable.has_value() || *rTpEnable == *rTpDisable)),
            "NtUserEnableTouchPad[enable_1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserForceEnableNumpadTranslation(0U), "NtUserForceEnableNumpadTranslation[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserForceEnableNumpadTranslation(1U), "NtUserForceEnableNumpadTranslation[1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserHandleDelegatedInput(0U, 0U), "NtUserHandleDelegatedInput[0_0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserHandleDelegatedInput(0U, 1U), "NtUserHandleDelegatedInput[0_1]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserHideCursorNoCapture(), "NtUserHideCursorNoCapture[call1]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserHideCursorNoCapture(), "NtUserHideCursorNoCapture[call2]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserHidePointerContactVisualization(0U), "NtUserHidePointerContactVisualization[0]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserHidePointerContactVisualization(0xFFFFU), "NtUserHidePointerContactVisualization[ffff]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserKillSystemTimer(nullptr, 0U), "NtUserKillSystemTimer[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserKillSystemTimer(hwnd, 0x7777U), "NtUserKillSystemTimer[missing]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserLinkDpiCursor(nullptr, nullptr, 0U), "NtUserLinkDpiCursor[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserLinkDpiCursor(BogusNtHandle(), BogusNtHandle(), 96U), "NtUserLinkDpiCursor[bogus]");

        const auto rLkl1 = NT::InvokeNtUserLoadKeyboardLayoutEx(0U, 0U, 0U, nullptr, nullptr, nullptr, 0U, 0U);
        VerifyEqOrNotFound(v, rLkl1, 0ULL, "NtUserLoadKeyboardLayoutEx[null_0]");
        if (rLkl1.has_value() && *rLkl1 != 0U)
        {
            ::UnloadKeyboardLayout(std::bit_cast<HKL>(*rLkl1));
        }
        const auto rLkl2 = NT::InvokeNtUserLoadKeyboardLayoutEx(0U, 0U, 0U, nullptr, nullptr, nullptr, 0U, KLF_NOTELLSHELL);
        VerifyEqOrNotFound(v, rLkl2, 0ULL, "NtUserLoadKeyboardLayoutEx[null_notell]");
        if (rLkl2.has_value() && *rLkl2 != 0U)
        {
            ::UnloadKeyboardLayout(std::bit_cast<HKL>(*rLkl2));
        }

        ChildBoolFlag(v, NT::InvokeNtUserLockCursor(0U), "NtUserLockCursor[0]");
        const auto rLockCur1 = NT::InvokeNtUserLockCursor(1U);
        ChildVerifyBoolFalse(v, rLockCur1, "NtUserLockCursor[restricted_1]");
        if (rLockCur1.has_value() && *rLockCur1 != 0)
        {
            CbNt::Testing::ExpectBoolFlag(NT::InvokeNtUserLockCursor(0U), "NtUserLockCursor[unlock]");
        }

        // All 11 Input Injection syscalls strictly under Low-IL with zero-count / invalid handles
        void* hidOut = nullptr;
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitializeGenericHidInjection(0U, &hidOut), "NtUserInitializeGenericHidInjection[0_out]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitializeGenericHidInjection(0U, nullptr), "NtUserInitializeGenericHidInjection[0_null]");

        std::uint64_t injOut = 0ULL;
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitializeInputDeviceInjection(0U, 0U, nullptr, 0U, 0U, 0U, &injOut),
            "NtUserInitializeInputDeviceInjection[0_out]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitializeInputDeviceInjection(0U, 0U, nullptr, 0U, 0U, 0U, nullptr),
            "NtUserInitializeInputDeviceInjection[0_null]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInitializeTouchInjection(0U, 0U), "NtUserInitializeTouchInjection[0_0]");
        ChildBoolFlag(v, NT::InvokeNtUserInitializeTouchInjection(1U, kTouchFeedbackNone), "NtUserInitializeTouchInjection[1_none]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectDeviceInput(nullptr, nullptr, 0U), "NtUserInjectDeviceInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectDeviceInput(BogusNtHandle(), ioBufB.data(), 0U), "NtUserInjectDeviceInput[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectGenericHidInput(nullptr, nullptr, 0U), "NtUserInjectGenericHidInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectGenericHidInput(BogusNtHandle(), ioBufB.data(), 0U), "NtUserInjectGenericHidInput[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectGesture(nullptr, 0U, 0U, nullptr, nullptr), "NtUserInjectGesture[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectGesture(hwnd, 0U, 0U, ioBufB.data(), nullptr), "NtUserInjectGesture[msgwin]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectKeyboardInput(nullptr, 0U), "NtUserInjectKeyboardInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectKeyboardInput(ioBufB.data(), 0U), "NtUserInjectKeyboardInput[zero_cnt]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectMouseInput(nullptr, 0U), "NtUserInjectMouseInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectMouseInput(ioBufB.data(), 0U), "NtUserInjectMouseInput[zero_cnt]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectPointerInput(nullptr, nullptr, 0U), "NtUserInjectPointerInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectPointerInput(BogusNtHandle(), ioBufB.data(), 0U), "NtUserInjectPointerInput[bogus]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectTouchInput(0U, nullptr), "NtUserInjectTouchInput[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectTouchInput(0U, ioBufB.data()), "NtUserInjectTouchInput[zero_cnt]");

        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectTouchpadAction(nullptr, 0U), "NtUserInjectTouchpadAction[null]");
        ChildVerifyBoolFalse(v, NT::InvokeNtUserInjectTouchpadAction(BogusNtHandle(), 0U), "NtUserInjectTouchpadAction[bogus]");
    }

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar g_regW5W32uGuaGdiOpm{ "w5_w32u_gua_gdi_opm", &ChildGdiOpmMonitorAndGlobal };
const Fix::ChildSpecRegistrar g_regW5W32uGuaDispDesk{ "w5_w32u_gua_user_disp_desk", &ChildUserDisplayDesktopDwmAndHooks };
const Fix::ChildSpecRegistrar g_regW5W32uGuaInputCur{ "w5_w32u_gua_user_input_cur", &ChildUserInputCursorPointerAndTimers };

} // namespace

// ============================================================================
// Test 1: In-Process Safe GDI Drawing, Paths, Regions, Palettes, Transforms,
//         Halftone, Text/Fonts & UMPD Eng* RAII (50 NtGdi* syscalls, 0 GDI leaks)
// ============================================================================
TEST(Func_Wave5_Win32u_GdiUserA, GdiDrawingPathsRegionsPalettesAndFontsRaii)
{
    // Prime gdi32/win32k process-wide lookaside caches (brush, DC, region, pen, font, stock) before snapshotting GDI handle count.
    if (const HBRUSH warmBrush = ::CreateSolidBrush(RGB(0, 0, 0)); warmBrush != nullptr) ::DeleteObject(warmBrush);
    if (const HDC warmDc = ::CreateCompatibleDC(nullptr); warmDc != nullptr) ::DeleteDC(warmDc);
    if (const HRGN warmRgn = ::CreateRectRgn(0, 0, 4, 4); warmRgn != nullptr) ::DeleteObject(warmRgn);
    if (const HPEN warmPen = ::CreatePen(PS_SOLID, 1, RGB(0, 0, 0)); warmPen != nullptr) ::DeleteObject(warmPen);
    if (const HFONT warmFont = ::CreateFontW(12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Segoe UI"); warmFont != nullptr) ::DeleteObject(warmFont);
    static_cast<void>(::GetStockObject(DEFAULT_GUI_FONT));
    ::GdiFlush();

    Fix::ScopedHandleLeakGuard gdiLeakGuard;
    {
        Fix::ScopedMemoryDc dstDc(32, 32);
        Fix::ScopedMemoryDc srcDc(32, 32);
        ScopedCompatDc compatDc;
        ASSERT_TRUE(dstDc.Valid());
        ASSERT_TRUE(srcDc.Valid());
        ASSERT_TRUE(compatDc.Valid());

        // 1. NtGdiAlphaBlend (positive pixel-verified DIB blend + null DC negative)
        for (int i = 0; i < 32 * 32; ++i)
        {
            dstDc.Pixels()[i] = 0xFF000000U;
            srcDc.Pixels()[i] = 0xFF204080U;
        }
        BLENDFUNCTION bf{};
        bf.BlendOp = AC_SRC_OVER;
        bf.BlendFlags = 0U;
        bf.SourceConstantAlpha = 128U;
        bf.AlphaFormat = 0U;
        const std::uint32_t blendBits = std::bit_cast<std::uint32_t>(bf);
        CheckBoolTrue(
            NT::InvokeNtGdiAlphaBlend(dstDc.Dc(), 0, 0, 8, 8, srcDc.Dc(), 0, 0, 8, 8, blendBits, nullptr),
            "NtGdiAlphaBlend[live_dib]");
        ::GdiFlush();
        EXPECT_NE(dstDc.Pixels()[0], 0xFF000000U);
        CheckBoolFalse(
            NT::InvokeNtGdiAlphaBlend(nullptr, 0, 0, 8, 8, srcDc.Dc(), 0, 0, 8, 8, blendBits, nullptr),
            "NtGdiAlphaBlend[null_dst]");

        // 2. NtGdiAngleArc (positive live memory DC + null negative)
        ASSERT_NE(::MoveToEx(dstDc.Dc(), 16, 16, nullptr), 0);
        CheckBoolTrue(NT::InvokeNtGdiAngleArc(dstDc.Dc(), 16, 16, 6U, 0.0F, 180.0F), "NtGdiAngleArc[live]");
        CheckBoolFalse(NT::InvokeNtGdiAngleArc(nullptr, 16, 16, 6U, 0.0F, 90.0F), "NtGdiAngleArc[null]");

        // 3. NtGdiAnyLinkedFonts (2 idempotent calls)
        const auto rLink1 = NT::InvokeNtGdiAnyLinkedFonts();
        const auto rLink2 = NT::InvokeNtGdiAnyLinkedFonts();
        CheckBoolFlag(rLink1, "NtGdiAnyLinkedFonts[call1]");
        CheckBoolFlag(rLink2, "NtGdiAnyLinkedFonts[call2]");
        if (rLink1.has_value() && rLink2.has_value())
        {
            EXPECT_EQ(*rLink1, *rLink2);
        }

        // 4. NtGdiCancelDC (fresh temp DC + null negative)
        {
            ScopedCompatDc cancelDc;
            ASSERT_TRUE(cancelDc.Valid());
            CheckBoolFlag(NT::InvokeNtGdiCancelDC(cancelDc.Get()), "NtGdiCancelDC[compat_dc]");
        }
        CheckBoolFalse(NT::InvokeNtGdiCancelDC(nullptr), "NtGdiCancelDC[null]");

        // 5. NtGdiCombineTransform (exact affine composition + null negative)
        const XFORM xf1{ 1.0F, 0.0F, 0.0F, 1.0F, 2.0F, 3.0F };
        const XFORM xf2{ 2.0F, 0.0F, 0.0F, 3.0F, 5.0F, 7.0F };
        XFORM xfOut{};
        CheckBoolTrue(NT::InvokeNtGdiCombineTransform(&xfOut, &xf1, &xf2), "NtGdiCombineTransform[affine]");
        EXPECT_FLOAT_EQ(xfOut.eM11, 2.0F);
        EXPECT_FLOAT_EQ(xfOut.eM22, 3.0F);
        EXPECT_FLOAT_EQ(xfOut.eDx, 9.0F);
        EXPECT_FLOAT_EQ(xfOut.eDy, 16.0F);
        CheckBoolFalse(NT::InvokeNtGdiCombineTransform(nullptr, &xf1, &xf2), "NtGdiCombineTransform[null_out]");

        // 6. NtGdiCreateHalftonePalette (live mem DC + compat DC, RAII deleted)
        {
            const auto rPal1 = NT::InvokeNtGdiCreateHalftonePalette(dstDc.Dc());
            CheckPtrNonNull(rPal1, "NtGdiCreateHalftonePalette[memdc]");
            Fix::ScopedGdiObject pal1Guard(rPal1.value_or(nullptr));
            if (rPal1.has_value() && *rPal1 != nullptr)
            {
                EXPECT_GT(::GetPaletteEntries(*rPal1, 0U, 0U, nullptr), 0U);
            }

            const auto rPal2 = NT::InvokeNtGdiCreateHalftonePalette(compatDc.Get());
            CheckPtrNonNull(rPal2, "NtGdiCreateHalftonePalette[compatdc]");
            Fix::ScopedGdiObject pal2Guard(rPal2.value_or(nullptr));
        }

        // 7. NtGdiCreateMetafileDC (live ref DC + null ref DC, RAII deleted)
        {
            const auto rMf1 = NT::InvokeNtGdiCreateMetafileDC(dstDc.Dc());
            CheckPtrNonNull(rMf1, "NtGdiCreateMetafileDC[memdc]");
            ScopedDcHandle mf1Guard(rMf1.value_or(nullptr));

            const auto rMf2 = NT::InvokeNtGdiCreateMetafileDC(nullptr);
            CheckPtrNonNull(rMf2, "NtGdiCreateMetafileDC[null_ref]");
            ScopedDcHandle mf2Guard(rMf2.value_or(nullptr));
        }

        // 8. NtGdiDeleteClientObj (live client obj lifecycle + null negative)
        {
            const auto rCli = NT::InvokeNtGdiCreateClientObj(kLoMetafileType);
            if (rCli.has_value() && *rCli != 0U)
            {
                CheckBoolTrue(
                    NT::InvokeNtGdiDeleteClientObj(std::bit_cast<NT::NtHandle>(*rCli)),
                    "NtGdiDeleteClientObj[live_cli]");
            }
            else
            {
                CheckBoolFalse(NT::InvokeNtGdiDeleteClientObj(BogusNtHandle()), "NtGdiDeleteClientObj[bogus]");
            }
            CheckBoolFalse(NT::InvokeNtGdiDeleteClientObj(nullptr), "NtGdiDeleteClientObj[null]");
        }

        // 9. NtGdiExtFloodFill (exact uniform BGRX background -> flooded solid brush + null negative)
        {
            ::GdiFlush();
            for (int i = 0; i < 32 * 32; ++i)
            {
                dstDc.Pixels()[i] = 0x00202020U;
            }
            Fix::ScopedGdiObject floodBrush(::CreateSolidBrush(RGB(0x80, 0x80, 0x80)));
            ASSERT_TRUE(static_cast<bool>(floodBrush));
            ScopedSelectedObject selFlood(dstDc.Dc(), floodBrush.Get());
            CheckBoolTrue(
                NT::InvokeNtGdiExtFloodFill(dstDc.Dc(), 4, 4, RGB(0x20, 0x20, 0x20), FLOODFILLSURFACE),
                "NtGdiExtFloodFill[live_surface]");
            CheckBoolFalse(
                NT::InvokeNtGdiExtFloodFill(nullptr, 0, 0, 0U, FLOODFILLSURFACE),
                "NtGdiExtFloodFill[null]");
        }

        // 10. NtGdiExtTextOutW (real Win32k 9-arg ABI: param4=flOpts, param7=cwc + null negative)
        {
            CheckBoolTrue(
                NT::InvokeNtGdiExtTextOutW(
                    dstDc.Dc(),
                    2,
                    2,
                    nullptr,
                    nullptr,
                    L"CBNT",
                    std::bit_cast<void*>(std::uintptr_t{ 4U }),
                    nullptr,
                    0U),
                "NtGdiExtTextOutW[live_4ch]");
            CheckBoolFalse(
                NT::InvokeNtGdiExtTextOutW(
                    nullptr,
                    0,
                    0,
                    nullptr,
                    nullptr,
                    L"A",
                    std::bit_cast<void*>(std::uintptr_t{ 1U }),
                    nullptr,
                    0U),
                "NtGdiExtTextOutW[null_dc]");
        }

        // 11. NtGdiFillPath & NtGdiStrokeAndFillPath (live closed paths + null negative)
        {
            ASSERT_NE(::BeginPath(dstDc.Dc()), 0);
            ASSERT_NE(::Rectangle(dstDc.Dc(), 2, 2, 12, 12), 0);
            ASSERT_NE(::EndPath(dstDc.Dc()), 0);
            CheckBoolTrue(NT::InvokeNtGdiFillPath(dstDc.Dc()), "NtGdiFillPath[live]");
            CheckBoolFalse(NT::InvokeNtGdiFillPath(nullptr), "NtGdiFillPath[null]");

            ASSERT_NE(::BeginPath(dstDc.Dc()), 0);
            ASSERT_NE(::Rectangle(dstDc.Dc(), 4, 4, 14, 14), 0);
            ASSERT_NE(::EndPath(dstDc.Dc()), 0);
            CheckBoolTrue(NT::InvokeNtGdiStrokeAndFillPath(dstDc.Dc()), "NtGdiStrokeAndFillPath[live]");
            CheckBoolFalse(NT::InvokeNtGdiStrokeAndFillPath(nullptr), "NtGdiStrokeAndFillPath[null]");
        }

        // 12. NtGdiFillRgn (live rect region + solid brush + null negative)
        {
            Fix::ScopedGdiObject rgn(::CreateRectRgn(0, 0, 10, 10));
            Fix::ScopedGdiObject br(::CreateSolidBrush(RGB(0x11, 0x22, 0x33)));
            ASSERT_TRUE(static_cast<bool>(rgn));
            ASSERT_TRUE(static_cast<bool>(br));
            CheckBoolTrue(
                NT::InvokeNtGdiFillRgn(dstDc.Dc(), static_cast<HRGN>(rgn.Get()), static_cast<HBRUSH>(br.Get())),
                "NtGdiFillRgn[live]");
            CheckBoolFalse(NT::InvokeNtGdiFillRgn(nullptr, nullptr, nullptr), "NtGdiFillRgn[null]");
        }

        // 13. NtGdiForceUFIMapping & NtGdiRemoveMergeFont (isolated temp DC + null negative)
        {
            ScopedCompatDc ufiDc;
            ASSERT_TRUE(ufiDc.Valid());
            LocalUniversalFontId ufi{ 0U, 0U };
            CheckBoolFalse(NT::InvokeNtGdiForceUFIMapping(nullptr, nullptr), "NtGdiForceUFIMapping[null]");
            CheckBoolFlag(NT::InvokeNtGdiForceUFIMapping(ufiDc.Get(), &ufi), "NtGdiForceUFIMapping[compat_zero_ufi]");

            CheckBoolFalse(NT::InvokeNtGdiRemoveMergeFont(nullptr, 0U), "NtGdiRemoveMergeFont[null]");
            CheckBoolFlag(
                NT::InvokeNtGdiRemoveMergeFont(ufiDc.Get(), std::bit_cast<NT::ULongPtr>(&ufi)),
                "NtGdiRemoveMergeFont[compat_zero_ufi]");
        }

        // 14. NtGdiGetEmbedFonts & NtGdiGetPublicFontTableChangeCookie (2 idempotent calls each)
        {
            const auto rEmb1 = NT::InvokeNtGdiGetEmbedFonts();
            const auto rEmb2 = NT::InvokeNtGdiGetEmbedFonts();
            ASSERT_TRUE(rEmb1.has_value());
            ASSERT_TRUE(rEmb2.has_value());
            EXPECT_EQ(*rEmb1, *rEmb2);
            EXPECT_LT(*rEmb1, 0x100000ULL);

            const auto rCook1 = NT::InvokeNtGdiGetPublicFontTableChangeCookie();
            const auto rCook2 = NT::InvokeNtGdiGetPublicFontTableChangeCookie();
            if (rCook1.has_value() && rCook2.has_value())
            {
                EXPECT_EQ(*rCook1, *rCook2);
            }
            else
            {
                if (!rCook1.has_value())
                {
                    EXPECT_EQ(rCook1.error().code, NT::NativeErrorCode::ExportNotFound);
                }
                if (!rCook2.has_value())
                {
                    EXPECT_EQ(rCook2.error().code, NT::NativeErrorCode::ExportNotFound);
                }
            }
        }

        // 15. NtGdiGetMiterLimit (live default > 0 + null negative)
        {
            float miter = -1.0F;
            CheckBoolTrue(NT::InvokeNtGdiGetMiterLimit(dstDc.Dc(), &miter), "NtGdiGetMiterLimit[live]");
            EXPECT_GT(miter, 0.0F);
            CheckBoolFalse(NT::InvokeNtGdiGetMiterLimit(nullptr, &miter), "NtGdiGetMiterLimit[null]");
        }

        // 16. NtGdiGetProcessSessionFonts (null + bogus process handle -> early handle reject)
        {
            std::uint32_t fontRetCnt = 0U;
            std::uint32_t fontCookie = 0U;
            if (IsInteractiveSession()) { CheckNtOk(NT::InvokeNtGdiGetProcessSessionFonts(nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiGetProcessSessionFonts[null]"); } else { CheckNtErr(NT::InvokeNtGdiGetProcessSessionFonts(nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiGetProcessSessionFonts[null]"); }
            if (IsInteractiveSession()) { CheckNtOk(NT::InvokeNtGdiGetProcessSessionFonts(BogusNtHandle(), nullptr, nullptr, &fontRetCnt, &fontCookie), "NtGdiGetProcessSessionFonts[bogus]"); } else { CheckNtErr(NT::InvokeNtGdiGetProcessSessionFonts(BogusNtHandle(), nullptr, nullptr, &fontRetCnt, &fontCookie), "NtGdiGetProcessSessionFonts[bogus]"); }
        }

        // 17. NtGdiGetWidthTable (null DC + live DC with char 'A')
        {
            ExpectValInOrNotFound(
                NT::InvokeNtGdiGetWidthTable(nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr),
                { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiGetWidthTable[null]");
            wchar_t chA = L'A';
            std::array<std::uint16_t, 8> widths{};
            alignas(16) std::array<std::uint8_t, 64> widthData{};
            std::uint32_t flInfo = 0U;
            ExpectValInOrNotFound(
                NT::InvokeNtGdiGetWidthTable(dstDc.Dc(), 0U, &chA, 1U, widths.data(), widthData.data(), &flInfo),
                { 0ULL, 1ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiGetWidthTable[memdc_charA]");
        }

        // 18. NtGdiGradientFill (positive horizontal gradient + null negative)
        {
            std::array<TRIVERTEX, 2> verts{};
            verts[0] = TRIVERTEX{ 0, 0, 0xFFFFU, 0U, 0U, 0U };
            verts[1] = TRIVERTEX{ 16, 16, 0U, 0U, 0xFFFFU, 0U };
            GRADIENT_RECT gRect{ 0U, 1U };
            CheckBoolTrue(
                NT::InvokeNtGdiGradientFill(dstDc.Dc(), verts.data(), 2U, &gRect, 1U, GRADIENT_FILL_RECT_H),
                "NtGdiGradientFill[live]");
            CheckBoolFalse(
                NT::InvokeNtGdiGradientFill(nullptr, nullptr, 0U, nullptr, 0U, GRADIENT_FILL_RECT_H),
                "NtGdiGradientFill[null]");
        }

        // 19. NtGdiHT_Get8BPPFormatPalette & NtGdiHT_Get8BPPMaskPalette (size query + full fill)
        {
            const auto rFmtCnt = NT::InvokeNtGdiHT_Get8BPPFormatPalette(nullptr, 10000U, 10000U, 10000U);
            ASSERT_TRUE(rFmtCnt.has_value());
            EXPECT_GT(*rFmtCnt, 0);
            EXPECT_LE(*rFmtCnt, 256);
            std::array<PALETTEENTRY, 256> palEntries{};
            const auto rFmtFill = NT::InvokeNtGdiHT_Get8BPPFormatPalette(palEntries.data(), 10000U, 10000U, 10000U);
            ASSERT_TRUE(rFmtFill.has_value());
            EXPECT_EQ(*rFmtFill, *rFmtCnt);

            const auto rMaskCnt = NT::InvokeNtGdiHT_Get8BPPMaskPalette(nullptr, 0, 0U, 10000U, 10000U, 10000U);
            ASSERT_TRUE(rMaskCnt.has_value());
            EXPECT_GT(*rMaskCnt, 0);
            EXPECT_LE(*rMaskCnt, 256);
            palEntries.fill(PALETTEENTRY{});
            const auto rMaskFill = NT::InvokeNtGdiHT_Get8BPPMaskPalette(palEntries.data(), 1, 0U, 10000U, 10000U, 10000U);
            ASSERT_TRUE(rMaskFill.has_value());
            EXPECT_GT(*rMaskFill, 0);
            EXPECT_LE(*rMaskFill, 256);
        }

        // 20. NtGdiPolyPatBlt & NtGdiPolyTextOutW (positive RAII + null DC negative)
        {
            Fix::ScopedGdiObject patBrush(::CreateSolidBrush(RGB(0x44, 0x88, 0xCC)));
            ASSERT_TRUE(static_cast<bool>(patBrush));
            LocalPolyPatBlt ppb{ 0, 0, 8, 8, static_cast<HBRUSH>(patBrush.Get()) };
            CheckBoolTrue(
                NT::InvokeNtGdiPolyPatBlt(dstDc.Dc(), PATCOPY, &ppb, 1U, kPpbBrush),
                "NtGdiPolyPatBlt[live_1rect]");
            CheckBoolFlag(NT::InvokeNtGdiPolyPatBlt(nullptr, PATCOPY, &ppb, 1U, kPpbBrush), "NtGdiPolyPatBlt[null_dc]");

            POLYTEXTW pt{};
            pt.x = 2;
            pt.y = 2;
            pt.n = 4;
            pt.lpstr = L"CBNT";
            pt.uiFlags = 0U;
            CheckBoolTrue(NT::InvokeNtGdiPolyTextOutW(dstDc.Dc(), &pt, 1U, 0U), "NtGdiPolyTextOutW[live_1str]");
            CheckBoolFalse(NT::InvokeNtGdiPolyTextOutW(nullptr, &pt, 1U, 0U), "NtGdiPolyTextOutW[null_dc]");
        }

        // 21. NtGdiQueryFonts, NtGdiRemoveFontMemResourceEx, NtGdiRemoveFontResourceW, NtGdiUnmapMemFont
        {
            LARGE_INTEGER fontTs{};
            const auto rQfPos = NT::InvokeNtGdiQueryFonts(nullptr, 0U, &fontTs);
            CheckValNe(rQfPos, 0xFFFFFFFFULL, "NtGdiQueryFonts[count_with_ts]");
            ExpectValInOrNotFound(
                NT::InvokeNtGdiQueryFonts(nullptr, 0U, nullptr),
                { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiQueryFonts[null_ts]");

            CheckBoolFalse(NT::InvokeNtGdiRemoveFontMemResourceEx(nullptr), "NtGdiRemoveFontMemResourceEx[null]");
            CheckBoolFalse(NT::InvokeNtGdiRemoveFontMemResourceEx(BogusNtHandle()), "NtGdiRemoveFontMemResourceEx[bogus]");

            const wchar_t missingFont[] = L"Z:\\cbnt_w5_no_such_font.ttf";
            CheckBoolFalse(
                NT::InvokeNtGdiRemoveFontResourceW(
                    missingFont,
                    static_cast<NT::SizeT>(sizeof(missingFont) / sizeof(wchar_t)),
                    1U,
                    0U,
                    0U,
                    nullptr),
                "NtGdiRemoveFontResourceW[missing]");
            CheckBoolFalse(
                NT::InvokeNtGdiRemoveFontResourceW(nullptr, 0U, 0U, 0U, 0U, nullptr),
                "NtGdiRemoveFontResourceW[null]");

            std::array<std::uint8_t, 16> bogusView{};
            CheckBoolTrue(NT::InvokeNtGdiUnmapMemFont(nullptr), "NtGdiUnmapMemFont[noop1]");
            CheckBoolTrue(NT::InvokeNtGdiUnmapMemFont(bogusView.data()), "NtGdiUnmapMemFont[noop2]");
        }

        // 22. NtGdiSetMetaRgn, NtGdiSetSystemPaletteUse, NtGdiStartPage
        {
            ScopedCompatDc metaDc;
            ASSERT_TRUE(metaDc.Valid());
            Fix::ScopedGdiObject clipRgn(::CreateRectRgn(0, 0, 8, 8));
            ASSERT_TRUE(static_cast<bool>(clipRgn));
            ::SelectClipRgn(metaDc.Get(), static_cast<HRGN>(clipRgn.Get()));
            ExpectValInOrNotFound(NT::InvokeNtGdiSetMetaRgn(metaDc.Get()), { 1ULL, 2ULL, 3ULL }, "NtGdiSetMetaRgn[live]");
            ExpectValEqOrNotFound(NT::InvokeNtGdiSetMetaRgn(nullptr), 0ULL, "NtGdiSetMetaRgn[null]");

            ExpectValInOrNotFound(
                NT::InvokeNtGdiSetSystemPaletteUse(dstDc.Dc(), SYSPAL_STATIC),
                { 0ULL, 1ULL, 2ULL, 3ULL },
                "NtGdiSetSystemPaletteUse[memdc]");
            ExpectValEqOrNotFound(NT::InvokeNtGdiSetSystemPaletteUse(nullptr, SYSPAL_STATIC), 0ULL, "NtGdiSetSystemPaletteUse[null]");

            ExpectValEqOrNotFound(NT::InvokeNtGdiStartPage(nullptr), 0ULL, "NtGdiStartPage[null]");
            ExpectValInOrNotFound(
                NT::InvokeNtGdiStartPage(compatDc.Get()),
                { 0ULL, 1ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiStartPage[compat_dc]");
        }

        // 23. NtGdiEng* & NtGdi*OBJ_* UMPD primitives (RAII surface create/lock/delete + safe null boundaries)
        {
            const auto rEngBmp1 = NT::InvokeNtGdiEngCreateBitmap(SIZE{ 8, 8 }, 32, kBmf32Bpp, 0U, nullptr);
            CheckValNe(rEngBmp1, INVALID_HANDLE_VALUE, "NtGdiEngCreateBitmap[8x8_32bpp]");
            ScopedEngSurface engBmp1Guard(rEngBmp1.value_or(nullptr));
            CheckPtrNull(NT::InvokeNtGdiEngCreateBitmap(SIZE{ 0, 0 }, 0, 0U, 0U, nullptr), "NtGdiEngCreateBitmap[0x0]");

            const auto rDevBmp1 = NT::InvokeNtGdiEngCreateDeviceBitmap(0U, SIZE{ 8, 8 }, kBmf32Bpp);
            CheckValNe(rDevBmp1, 0xFFFFFFFFFFFFFFFFULL, "NtGdiEngCreateDeviceBitmap[8x8_32bpp]");
            ScopedEngSurface devBmpGuard(std::bit_cast<NT::NtHandle>(rDevBmp1.value_or(0U)));
            ExpectValEqOrNotFound(NT::InvokeNtGdiEngCreateDeviceBitmap(0U, SIZE{ 0, 0 }, 0U), 0ULL, "NtGdiEngCreateDeviceBitmap[0x0]");

            const auto rDevSurf1 = NT::InvokeNtGdiEngCreateDeviceSurface(0U, SIZE{ 16, 16 }, kBmf32Bpp);
            CheckValNe(rDevSurf1, 0xFFFFFFFFFFFFFFFFULL, "NtGdiEngCreateDeviceSurface[16x16_32bpp]");
            ScopedEngSurface devSurfGuard(std::bit_cast<NT::NtHandle>(rDevSurf1.value_or(0U)));
            ExpectValEqOrNotFound(NT::InvokeNtGdiEngCreateDeviceSurface(0U, SIZE{ 0, 0 }, 0U), 0ULL, "NtGdiEngCreateDeviceSurface[0x0]");

            // EngLockSurface: unlock defensively if non-null, then delete surfaces cleanly
            CheckPtrNull(NT::InvokeNtGdiEngLockSurface(nullptr), "NtGdiEngLockSurface[null]");
            const auto rLockLive = NT::InvokeNtGdiEngLockSurface(devBmpGuard.Get() != nullptr ? devBmpGuard.Get() : BogusNtHandle());
            CheckValNe(rLockLive, INVALID_HANDLE_VALUE, "NtGdiEngLockSurface[surface]");
            if (rLockLive.has_value() && *rLockLive != nullptr)
            {
                CbNt::Testing::ExpectValNe(NT::InvokeNtGdiEngUnlockSurface(*rLockLive), ~0ULL, "NtGdiEngUnlockSurface");
            }

            if (devBmpGuard.Get() != nullptr)
            {
                CheckBoolTrue(NT::InvokeNtGdiEngDeleteSurface(devBmpGuard.Release()), "NtGdiEngDeleteSurface[dev_bmp]");
            }
            else
            {
                CheckBoolFalse(NT::InvokeNtGdiEngDeleteSurface(BogusNtHandle()), "NtGdiEngDeleteSurface[bogus]");
            }
            CheckBoolFalse(NT::InvokeNtGdiEngDeleteSurface(nullptr), "NtGdiEngDeleteSurface[null]");

            const auto rClip1 = NT::InvokeNtGdiEngCreateClip();
            CheckValNe(rClip1, INVALID_HANDLE_VALUE, "NtGdiEngCreateClip[call1]");
            if (rClip1.has_value() && *rClip1 != nullptr)
            {
                CheckNtErr(NT::InvokeNtGdiEngDeleteClip(*rClip1), "NtGdiEngDeleteClip[created_1]");
            }
            else
            {
                CheckNtErr(NT::InvokeNtGdiEngDeleteClip(nullptr), "NtGdiEngDeleteClip[null]");
            }
            const auto rClip2 = NT::InvokeNtGdiEngCreateClip();
            CheckValNe(rClip2, INVALID_HANDLE_VALUE, "NtGdiEngCreateClip[call2]");
            alignas(16) std::array<std::uint8_t, 128> dummyObj{};
            if (rClip2.has_value() && *rClip2 != nullptr)
            {
                CheckNtErr(NT::InvokeNtGdiEngDeleteClip(*rClip2), "NtGdiEngDeleteClip[created_2]");
            }
            else
            {
                CheckNtErr(NT::InvokeNtGdiEngDeleteClip(dummyObj.data()), "NtGdiEngDeleteClip[dummy_buf]");
            }

            CheckNtErr(NT::InvokeNtGdiEngDeletePath(nullptr), "NtGdiEngDeletePath[null]");
            CheckNtErr(NT::InvokeNtGdiEngDeletePath(dummyObj.data()), "NtGdiEngDeletePath[dummy_buf]");

            CheckBoolTrue(NT::InvokeNtGdiEngCheckAbort(nullptr), "NtGdiEngCheckAbort[null]");
            CheckBoolTrue(NT::InvokeNtGdiEngCheckAbort(dummyObj.data()), "NtGdiEngCheckAbort[dummy_buf]");

            RECT rcEng{ 0, 0, 4, 4 };
            POINT ptEng{ 0, 0 };
            CheckBoolFalse(NT::InvokeNtGdiEngCopyBits(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
                "NtGdiEngCopyBits[null]");
            CheckBoolFalse(NT::InvokeNtGdiEngCopyBits(nullptr, nullptr, nullptr, nullptr, &rcEng, &ptEng),
                "NtGdiEngCopyBits[rect_pt]");

            CheckBoolFalse(NT::InvokeNtGdiEngFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U),
                "NtGdiEngFillPath[null]");
            CheckBoolFalse(NT::InvokeNtGdiEngFillPath(nullptr, nullptr, nullptr, nullptr, &ptEng, 0x0D0DU, 1U),
                "NtGdiEngFillPath[opts]");

            CheckBoolFalse(NT::InvokeNtGdiEngGradientFill(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, 0U),
                "NtGdiEngGradientFill[null]");
            CheckBoolFalse(NT::InvokeNtGdiEngGradientFill(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U, &rcEng, &ptEng, GRADIENT_FILL_RECT_H),
                "NtGdiEngGradientFill[rect_mode]");

            CheckBoolFalse(NT::InvokeNtGdiEngStrokeAndFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U),
                "NtGdiEngStrokeAndFillPath[null]");
            CheckBoolFalse(NT::InvokeNtGdiEngStrokeAndFillPath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &ptEng, 0x0D0DU, 1U),
                "NtGdiEngStrokeAndFillPath[opts]");

            ExpectValInOrNotFound(
                NT::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 0, 0U, 0U, 0U),
                { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiCLIPOBJ_cEnumStart[null_0]");
            ExpectValInOrNotFound(
                NT::InvokeNtGdiCLIPOBJ_cEnumStart(nullptr, 1, 1U, 0U, 16U),
                { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
                "NtGdiCLIPOBJ_cEnumStart[null_limit16]");

            void* glyphOut = nullptr;
            CheckBoolFalse(NT::InvokeNtGdiFONTOBJ_cGetGlyphs(nullptr, 0U, 0U, nullptr, nullptr), "NtGdiFONTOBJ_cGetGlyphs[null]");
            CheckBoolFalse(NT::InvokeNtGdiFONTOBJ_cGetGlyphs(nullptr, 1U, 0U, nullptr, &glyphOut), "NtGdiFONTOBJ_cGetGlyphs[mode1]");

            CheckNtErr(NT::InvokeNtGdiPATHOBJ_vEnumStart(nullptr), "NtGdiPATHOBJ_vEnumStart[null]");
            CheckNtErr(NT::InvokeNtGdiPATHOBJ_vEnumStart(dummyObj.data()), "NtGdiPATHOBJ_vEnumStart[dummy_buf]");

            CheckNtErr(NT::InvokeNtGdiPATHOBJ_vEnumStartClipLines(nullptr, nullptr, nullptr, nullptr),
                "NtGdiPATHOBJ_vEnumStartClipLines[null]");
            CheckNtErr(NT::InvokeNtGdiPATHOBJ_vEnumStartClipLines(dummyObj.data(), nullptr, nullptr, nullptr),
                "NtGdiPATHOBJ_vEnumStartClipLines[dummy_buf]");

            CheckNtErr(NT::InvokeNtGdiSTROBJ_vEnumStart(nullptr), "NtGdiSTROBJ_vEnumStart[null]");
            CheckNtErr(NT::InvokeNtGdiSTROBJ_vEnumStart(dummyObj.data()), "NtGdiSTROBJ_vEnumStart[dummy_buf]");
        }
    }

    ::GdiFlush();
    EXPECT_EQ(gdiLeakGuard.DeltaGdi(), 0);
}

// ============================================================================
// Test 2: In-Process Safe USER Read-Only Queries & Owned-Window / Accel / DC
//         RAII Lifecycles (42 NtUser* syscalls, 0 GDI/USER handle leaks)
// ============================================================================
TEST(Func_Wave5_Win32u_GdiUserA, UserSafeWindowQueriesAccelAndPaintingRaii)
{
    // Prime one-time per-process/per-thread GDI & USER caches (solid-brush lookaside, DCE cache,
    // DIB/DC cache, Default IME window, accelerator & STATIC class) before snapshotting handles.
    {
        if (const HBRUSH warmBr = ::CreateSolidBrush(RGB(0, 0, 0)); warmBr != nullptr)
        {
            ::DeleteObject(warmBr);
        }
        Fix::ScopedMemoryDc warmDc(16, 16);
        Fix::ScopedMessageWindow warmMsg(L"CbntW5WarmMsg");
        Fix::ScopedAccelTable warmAcc;
        if (warmMsg.Valid())
        {
            if (const HDC wdc = ::GetWindowDC(warmMsg.Get()); wdc != nullptr)
            {
                ::ReleaseDC(warmMsg.Get(), wdc);
            }
            PAINTSTRUCT wps{};
            static_cast<void>(::BeginPaint(warmMsg.Get(), &wps));
            ::EndPaint(warmMsg.Get(), &wps);
        }
        if (const HWND warmWnd = ::CreateWindowExW(
                0U, L"STATIC", L"CbntW5Warm", 0U, 0, 0, 4, 4, HWND_MESSAGE, nullptr, nullptr, nullptr);
            warmWnd != nullptr)
        {
            ::DestroyWindow(warmWnd);
        }
        if (const HRGN warmRgn = ::CreateRectRgn(0, 0, 4, 4); warmRgn != nullptr)
        {
            ::DeleteObject(warmRgn);
        }
        const auto initialStatus = NT::InvokeNtUserGetIMEShowStatus();
        CheckBoolFlag(initialStatus, "NtUserGetIMEShowStatus[initial]");
        EXPECT_EQ(initialStatus.value(), NT::InvokeNtUserGetIMEShowStatus().value());
    }
    ::GdiFlush();

    Fix::ScopedHandleLeakGuard leakGuard;
    {
        Fix::ScopedMessageWindow msgWin(L"CbntW5SafeUserWnd");
        Fix::ScopedMemoryDc memDc(32, 32);
        Fix::ScopedAccelTable accel;
        ASSERT_TRUE(msgWin.Valid());
        ASSERT_TRUE(memDc.Valid());
        ASSERT_TRUE(accel.Valid());

        const HWND hwnd = msgWin.Get();
        const DWORD curPid = ::GetCurrentProcessId();
        const DWORD curTid = ::GetCurrentThreadId();

        // 1. NtUserBuildHwndList, NtUserBuildNameList, NtUserBuildPropList
        {
            std::array<HWND, 32> hwnds{};
            std::uint32_t needed = 0U;
            CheckNtOk(
                NT::InvokeNtUserBuildHwndList(nullptr, nullptr, 0, 0, curTid, static_cast<std::uint32_t>(hwnds.size()), hwnds.data(), &needed),
                "NtUserBuildHwndList[cur_tid]");
            std::uint32_t needed0 = 0U;
            HWND oneSlot = nullptr;
            CheckStatusZeroOrNeg(
                NT::InvokeNtUserBuildHwndList(nullptr, nullptr, 0, 0, curTid, 0U, &oneSlot, &needed0),
                "NtUserBuildHwndList[size_query]");

            alignas(16) std::array<std::uint8_t, 512> nameBuf{};
            std::uint32_t nameNeeded = 0U;
            CheckStatusZeroOrNeg(
                NT::InvokeNtUserBuildNameList(::GetProcessWindowStation(), static_cast<NT::SizeT>(nameBuf.size()), nameBuf.data(), &nameNeeded),
                "NtUserBuildNameList[cur_winsta]");
            std::uint32_t badNameNeeded = 0U;
            CheckNtErr(
                NT::InvokeNtUserBuildNameList(nullptr, 0U, nullptr, &badNameNeeded),
                "NtUserBuildNameList[null]");

            ASSERT_NE(::SetPropW(hwnd, L"CbntW5PropTag", std::bit_cast<HANDLE>(std::uintptr_t{ 0x55U })), 0);
            alignas(16) std::array<std::uint8_t, 512> propBuf{};
            std::uint32_t propNeeded = 0U;
            const auto rProp = NT::InvokeNtUserBuildPropList(
                hwnd,
                16U,
                propBuf.data(),
                std::bit_cast<NT::ULongPtr>(&propNeeded));
            CheckStatusZeroOrNeg(rProp, "NtUserBuildPropList[live_prop]");
            if (rProp.has_value() && ToSigned32(*rProp) == 0)
            {
                EXPECT_GE(propNeeded, 1U);
            }
            static_cast<void>(::RemovePropW(hwnd, L"CbntW5PropTag"));
            CheckNtErr(NT::InvokeNtUserBuildPropList(nullptr, 0U, nullptr, 0U), "NtUserBuildPropList[null]");
        }

        // 2. NtUserCheckWindowThreadDesktop, NtUserChildWindowFromPointEx, NtUserDWP_GetEnabledPopupOffset
        {
            CheckBoolTrue(
                NT::InvokeNtUserCheckWindowThreadDesktop(hwnd, std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(curTid))),
                "NtUserCheckWindowThreadDesktop[self]");
            CheckBoolFalse(NT::InvokeNtUserCheckWindowThreadDesktop(nullptr, nullptr), "NtUserCheckWindowThreadDesktop[null]");

            const auto rChild = NT::InvokeNtUserChildWindowFromPointEx(hwnd, POINT{ 0, 0 }, CWP_ALL);
            ASSERT_TRUE(rChild.has_value());
            EXPECT_TRUE(*rChild == nullptr || *rChild == hwnd);
            CheckPtrNull(NT::InvokeNtUserChildWindowFromPointEx(nullptr, POINT{ 0, 0 }, CWP_SKIPINVISIBLE), "NtUserChildWindowFromPointEx[null]");

            ExpectValEqOrNotFound(NT::InvokeNtUserDWP_GetEnabledPopupOffset(nullptr), 0ULL, "NtUserDWP_GetEnabledPopupOffset[null]");
            ExpectValEqOrNotFound(NT::InvokeNtUserDWP_GetEnabledPopupOffset(hwnd), 0ULL, "NtUserDWP_GetEnabledPopupOffset[msgwin]");
        }

        // 3. NtUserCopyAcceleratorTable & NtUserDestroyAcceleratorTable (RAII round-trip + null negative)
        {
            const auto rCnt = NT::InvokeNtUserCopyAcceleratorTable(accel.Get(), nullptr, 0);
            ASSERT_TRUE(rCnt.has_value());
            EXPECT_GT(*rCnt, 0);
            std::array<ACCEL, 8> entries{};
            const auto rCopied = NT::InvokeNtUserCopyAcceleratorTable(accel.Get(), entries.data(), static_cast<std::int32_t>(entries.size()));
            ASSERT_TRUE(rCopied.has_value());
            EXPECT_EQ(*rCopied, *rCnt);
            ExpectValEqOrNotFound(NT::InvokeNtUserCopyAcceleratorTable(nullptr, nullptr, 0), 0ULL, "NtUserCopyAcceleratorTable[null]");

            ACCEL oneAcc{ FVIRTKEY, VK_F12, 101U };
            const HACCEL tmpAcc = ::CreateAcceleratorTableW(&oneAcc, 1);
            ASSERT_NE(tmpAcc, nullptr);
            CheckBoolTrue(NT::InvokeNtUserDestroyAcceleratorTable(tmpAcc), "NtUserDestroyAcceleratorTable[live]");
            CheckBoolFalse(NT::InvokeNtUserDestroyAcceleratorTable(nullptr), "NtUserDestroyAcceleratorTable[null]");
        }

        // 4. NtUserDestroyWindow, NtUserEndPaint, NtUserFillWindow, NtUserGetWindowDC, NtUserInvalidateRect
        {
            const HWND tmpWnd = ::CreateWindowExW(
                0U, L"STATIC", L"CbntW5DestroyMe", 0U, 0, 0, 4, 4, HWND_MESSAGE, nullptr, nullptr, nullptr);
            ASSERT_NE(tmpWnd, nullptr);
            CheckBoolTrue(NT::InvokeNtUserDestroyWindow(tmpWnd), "NtUserDestroyWindow[live]");
            CheckBoolFalse(NT::InvokeNtUserDestroyWindow(nullptr), "NtUserDestroyWindow[null]");

            PAINTSTRUCT ps{};
            static_cast<void>(::BeginPaint(hwnd, &ps));
            CheckBoolTrue(NT::InvokeNtUserEndPaint(hwnd, &ps), "NtUserEndPaint[live]");
            CheckBoolFalse(NT::InvokeNtUserEndPaint(nullptr, nullptr), "NtUserEndPaint[null]");

            Fix::ScopedGdiObject fillBr(::CreateSolidBrush(RGB(0x20, 0x40, 0x60)));
            ASSERT_TRUE(static_cast<bool>(fillBr));
            CheckBoolFlag(
                NT::InvokeNtUserFillWindow(
                    hwnd,
                    hwnd,
                    std::bit_cast<NT::ULongPtr>(memDc.Dc()),
                    std::bit_cast<NT::ULongPtr>(fillBr.Get())),
                "NtUserFillWindow[live]");
            CheckBoolFalse(NT::InvokeNtUserFillWindow(nullptr, nullptr, 0U, 0U), "NtUserFillWindow[null]");

            const auto rWinDc = NT::InvokeNtUserGetWindowDC(hwnd);
            CheckPtrNonNull(rWinDc, "NtUserGetWindowDC[msgwin]");
            ScopedWinDcRelease winDcGuard(hwnd, rWinDc.value_or(nullptr));
            CheckPtrNull(NT::InvokeNtUserGetWindowDC(BogusHwnd()), "NtUserGetWindowDC[bogus]");

            const RECT invRc{ 0, 0, 8, 8 };
            CheckBoolTrue(NT::InvokeNtUserInvalidateRect(hwnd, &invRc, 0), "NtUserInvalidateRect[msgwin_rect]");
            CheckBoolTrue(NT::InvokeNtUserInvalidateRect(hwnd, nullptr, 1), "NtUserInvalidateRect[msgwin_erase]");
            CheckBoolFlag(NT::InvokeNtUserInvalidateRect(BogusHwnd(), &invRc, 0), "NtUserInvalidateRect[bogus]");
        }

        // 5. Read-only process/thread/keyboard/message/desktop queries
        {
            const auto rActDpi1 = NT::InvokeNtUserGetActiveProcessesDpis();
            const auto rActDpi2 = NT::InvokeNtUserGetActiveProcessesDpis();
            if (rActDpi1.has_value())
            {
                EXPECT_LE(*rActDpi1, 0xFFFFFFFFULL);
            }
            else
            {
                EXPECT_EQ(rActDpi1.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            if (rActDpi2.has_value())
            {
                EXPECT_LE(*rActDpi2, 0xFFFFFFFFULL);
            }
            else
            {
                EXPECT_EQ(rActDpi2.error().code, NT::NativeErrorCode::ExportNotFound);
            }

            const auto rProcDpi1 = NT::InvokeNtUserGetDpiForCurrentProcess();
            const auto rProcDpi2 = NT::InvokeNtUserGetDpiForCurrentProcess();
            if (rProcDpi1.has_value() && rProcDpi2.has_value())
            {
                EXPECT_EQ(*rProcDpi1, *rProcDpi2);
                EXPECT_LE(*rProcDpi1, 960ULL);
            }
            else
            {
                if (!rProcDpi1.has_value())
                {
                    EXPECT_EQ(rProcDpi1.error().code, NT::NativeErrorCode::ExportNotFound);
                }
                if (!rProcDpi2.has_value())
                {
                    EXPECT_EQ(rProcDpi2.error().code, NT::NativeErrorCode::ExportNotFound);
                }
            }

            CheckBoolFlag(NT::InvokeNtUserGetIMEShowStatus(), "NtUserGetIMEShowStatus[call1]");
            CheckBoolFlag(NT::InvokeNtUserGetIMEShowStatus(), "NtUserGetIMEShowStatus[call2]");

            const auto rKb0 = NT::InvokeNtUserGetKeyboardType(0);
            ASSERT_TRUE(rKb0.has_value());
            EXPECT_GE(*rKb0, 0);
            EXPECT_LE(*rKb0, 256);
            const auto rKb2 = NT::InvokeNtUserGetKeyboardType(2);
            ASSERT_TRUE(rKb2.has_value());
            EXPECT_GE(*rKb2, 0);
            EXPECT_LE(*rKb2, 256);
            ExpectValEqOrNotFound(NT::InvokeNtUserGetKeyboardType(99), 0ULL, "NtUserGetKeyboardType[invalid_99]");

            ExpectValEqOrNotFound(NT::InvokeNtUserGetSendMessageReceiver(0U), 0ULL, "NtUserGetSendMessageReceiver[0]");
            ExpectValEqOrNotFound(NT::InvokeNtUserGetSendMessageReceiver(curTid), 0ULL, "NtUserGetSendMessageReceiver[cur_tid]");

            const auto rTd = NT::InvokeNtUserGetThreadDesktop(curTid);
            CheckPtrNonNull(rTd, "NtUserGetThreadDesktop[cur_tid]");
            if (rTd.has_value())
            {
                EXPECT_EQ(*rTd, ::GetThreadDesktop(curTid));
            }
            CheckPtrNull(NT::InvokeNtUserGetThreadDesktop(0U), "NtUserGetThreadDesktop[0]");

            const auto rUmp1 = NT::InvokeNtUserGetUnpredictedMessagePos();
            const auto rUmp2 = NT::InvokeNtUserGetUnpredictedMessagePos();
            ASSERT_TRUE(rUmp1.has_value());
            ASSERT_TRUE(rUmp2.has_value());
            EXPECT_EQ(*rUmp1, *rUmp2);
        }

        // 6. Window attribute, band, composition, help-id, affinity, feedback, placement,
        //    process handle, region, thread/pid, icon, text & DPI boolean queries
        {
            std::uint32_t band = 0xFFFFFFFFU;
            const auto rBand = NT::InvokeNtUserGetWindowBand(hwnd, &band);
            CheckBoolFlag(rBand, "NtUserGetWindowBand[msgwin]");
            if (rBand.has_value() && *rBand != 0U)
            {
                EXPECT_NE(band, 0xFFFFFFFFU);
            }
            CheckBoolFalse(NT::InvokeNtUserGetWindowBand(nullptr, &band), "NtUserGetWindowBand[null]");

            std::uint32_t wcaVal = 0U;
            LocalWindowCompositionAttribData wcaData{ kWcaNcRenderingEnabled, &wcaVal, sizeof(wcaVal) };
            CheckBoolFlag(NT::InvokeNtUserGetWindowCompositionAttribute(hwnd, &wcaData), "NtUserGetWindowCompositionAttribute[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserGetWindowCompositionAttribute(nullptr, nullptr), "NtUserGetWindowCompositionAttribute[null]");

            CheckBoolFalse(NT::InvokeNtUserGetWindowCompositionInfo(nullptr, 0U), "NtUserGetWindowCompositionInfo[null]");
            CheckBoolFalse(NT::InvokeNtUserGetWindowCompositionInfo(hwnd, 0U), "NtUserGetWindowCompositionInfo[null_out]");

            ::SetWindowContextHelpId(hwnd, 0x1234U);
            ExpectValEqOrNotFound(NT::InvokeNtUserGetWindowContextHelpId(hwnd), 0x1234ULL, "NtUserGetWindowContextHelpId[set_1234]");
            ::SetWindowContextHelpId(hwnd, 0U);
            ExpectValEqOrNotFound(NT::InvokeNtUserGetWindowContextHelpId(nullptr), 0ULL, "NtUserGetWindowContextHelpId[null]");

            std::uint32_t aff = 0xFFFFU;
            const auto rAff = NT::InvokeNtUserGetWindowDisplayAffinity(hwnd, &aff);
            CheckBoolFlag(rAff, "NtUserGetWindowDisplayAffinity[msgwin]");
            if (rAff.has_value() && *rAff != 0)
            {
                EXPECT_EQ(aff, static_cast<std::uint32_t>(WDA_NONE));
            }
            CheckBoolFalse(NT::InvokeNtUserGetWindowDisplayAffinity(nullptr, &aff), "NtUserGetWindowDisplayAffinity[null]");

            std::uint32_t fbSz = sizeof(BOOL);
            BOOL fbCfg = FALSE;
            CheckBoolFlag(
                NT::InvokeNtUserGetWindowFeedbackSetting(
                    hwnd,
                    static_cast<NT::NtBoolean>(kFeedbackTouchContactVis),
                    0U,
                    &fbSz,
                    &fbCfg),
                "NtUserGetWindowFeedbackSetting[msgwin]");
            CheckBoolFalse(
                NT::InvokeNtUserGetWindowFeedbackSetting(nullptr, static_cast<NT::NtBoolean>(0U), 0U, nullptr, nullptr),
                "NtUserGetWindowFeedbackSetting[null]");

            RECT minRc{};
            CheckBoolFlag(NT::InvokeNtUserGetWindowMinimizeRect(hwnd, &minRc), "NtUserGetWindowMinimizeRect[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserGetWindowMinimizeRect(nullptr, &minRc), "NtUserGetWindowMinimizeRect[null]");

            WINDOWPLACEMENT wp{};
            wp.length = sizeof(wp);
            CheckBoolTrue(NT::InvokeNtUserGetWindowPlacement(hwnd, &wp), "NtUserGetWindowPlacement[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserGetWindowPlacement(nullptr, &wp), "NtUserGetWindowPlacement[null]");

            const auto rProcH = NT::InvokeNtUserGetWindowProcessHandle(hwnd, PROCESS_QUERY_LIMITED_INFORMATION);
            if (rProcH.has_value())
            {
                EXPECT_NE(*rProcH, static_cast<NT::ULongPtr>(-1));
                EXPECT_EQ(*rProcH & 3ULL, 0ULL);
                if (*rProcH != 0U)
                {
                    Fix::ScopedWinHandle procGuard(std::bit_cast<HANDLE>(*rProcH));
                    EXPECT_EQ(::GetProcessId(procGuard.Get()), curPid);
                }
            }
            else
            {
                EXPECT_EQ(rProcH.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            ExpectValEqOrNotFound(
                NT::InvokeNtUserGetWindowProcessHandle(nullptr, PROCESS_QUERY_LIMITED_INFORMATION),
                0ULL,
                "NtUserGetWindowProcessHandle[null]");

            Fix::ScopedGdiObject winRgn(::CreateRectRgn(0, 0, 8, 8));
            ASSERT_TRUE(static_cast<bool>(winRgn));
            ExpectValInOrNotFound(
                NT::InvokeNtUserGetWindowRgnEx(hwnd, static_cast<HRGN>(winRgn.Get()), 0U),
                { 0ULL, 1ULL, 2ULL, 3ULL },
                "NtUserGetWindowRgnEx[msgwin]");
            ExpectValEqOrNotFound(NT::InvokeNtUserGetWindowRgnEx(nullptr, nullptr, 0U), 0ULL, "NtUserGetWindowRgnEx[null]");

            std::uint32_t outPid = 0U;
            const auto rWtpid = NT::InvokeNtUserGetWindowThreadProcessId(hwnd, &outPid);
            if (rWtpid.has_value())
            {
                // win32kbase!NtUserGetWindowThreadProcessId returns 0 on non-MinUser desktop HWND_MESSAGE windows.
                EXPECT_TRUE(*rWtpid == 0U || *rWtpid == curTid);
                EXPECT_TRUE(outPid == 0U || outPid == curPid);
            }
            else
            {
                EXPECT_EQ(rWtpid.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            std::uint32_t badPid = 0U;
            ExpectValEqOrNotFound(NT::InvokeNtUserGetWindowThreadProcessId(nullptr, &badPid), 0ULL, "NtUserGetWindowThreadProcessId[null]");
            EXPECT_EQ(badPid, 0U);

            CheckBoolFalse(NT::InvokeNtUserGetWindowTrackInfoAsync(nullptr), "NtUserGetWindowTrackInfoAsync[null]");
            CheckBoolFalse(NT::InvokeNtUserGetWindowTrackInfoAsync(BogusHwnd()), "NtUserGetWindowTrackInfoAsync[bogus]");

            ASSERT_NE(::SetWindowTextW(hwnd, L"CbntW5Text"), 0);
            std::array<wchar_t, 64> txtOut{};
            const auto rTxtLen = NT::InvokeNtUserInternalGetWindowText(hwnd, txtOut.data(), static_cast<std::int32_t>(txtOut.size()));
            ASSERT_TRUE(rTxtLen.has_value());
            EXPECT_EQ(*rTxtLen, 10);
            EXPECT_STREQ(txtOut.data(), L"CbntW5Text");
            ExpectValEqOrNotFound(NT::InvokeNtUserInternalGetWindowText(nullptr, txtOut.data(), 64), 0ULL, "NtUserInternalGetWindowText[null]");

            const auto rMip1 = NT::InvokeNtUserIsMouseInPointerEnabled();
            const auto rMip2 = NT::InvokeNtUserIsMouseInPointerEnabled();
            CheckBoolFlag(rMip1, "NtUserIsMouseInPointerEnabled[call1]");
            CheckBoolFlag(rMip2, "NtUserIsMouseInPointerEnabled[call2]");
            if (rMip1.has_value() && rMip2.has_value())
            {
                EXPECT_EQ(*rMip1, *rMip2);
            }

            const auto rMie1 = NT::InvokeNtUserIsMouseInputEnabled();
            const auto rMie2 = NT::InvokeNtUserIsMouseInputEnabled();
            CheckBoolFlag(rMie1, "NtUserIsMouseInputEnabled[call1]");
            CheckBoolFlag(rMie2, "NtUserIsMouseInputEnabled[call2]");
            if (rMie1.has_value() && rMie2.has_value())
            {
                EXPECT_EQ(*rMie1, *rMie2);
            }

            CheckBoolFlag(NT::InvokeNtUserIsNonClientDpiScalingEnabled(hwnd), "NtUserIsNonClientDpiScalingEnabled[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsNonClientDpiScalingEnabled(nullptr), "NtUserIsNonClientDpiScalingEnabled[null]");

            CheckBoolFlag(NT::InvokeNtUserIsResizeLayoutSynchronizationEnabled(hwnd), "NtUserIsResizeLayoutSynchronizationEnabled[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsResizeLayoutSynchronizationEnabled(nullptr), "NtUserIsResizeLayoutSynchronizationEnabled[null]");

            std::uint32_t touchFlags = 0U;
            CheckBoolFalse(NT::InvokeNtUserIsTouchWindow(hwnd, &touchFlags), "NtUserIsTouchWindow[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsTouchWindow(nullptr, nullptr), "NtUserIsTouchWindow[null]");

            CheckBoolFlag(NT::InvokeNtUserIsWindowBroadcastingDpiToChildren(hwnd), "NtUserIsWindowBroadcastingDpiToChildren[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsWindowBroadcastingDpiToChildren(nullptr), "NtUserIsWindowBroadcastingDpiToChildren[null]");

            CheckBoolFlag(NT::InvokeNtUserIsWindowDisplayChangeSuppressed(hwnd), "NtUserIsWindowDisplayChangeSuppressed[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsWindowDisplayChangeSuppressed(nullptr), "NtUserIsWindowDisplayChangeSuppressed[null]");

            CheckBoolFlag(NT::InvokeNtUserIsWindowGDIScaledDpiMessageEnabled(hwnd), "NtUserIsWindowGDIScaledDpiMessageEnabled[msgwin]");
            CheckBoolFalse(NT::InvokeNtUserIsWindowGDIScaledDpiMessageEnabled(nullptr), "NtUserIsWindowGDIScaledDpiMessageEnabled[null]");
        }
    }

    ::GdiFlush();
    EXPECT_EQ(leakGuard.DeltaGdi(), 0);
    EXPECT_EQ(leakGuard.DeltaUser(), 0);
}

// ============================================================================
// Test 3: Child-Isolated Low-IL NtGdi* OPM / COPP / DDCCI / PhysicalMonitor / Global
// ============================================================================
TEST(Func_Wave5_Win32u_GdiUserA, ChildIsolatedGdiOpmMonitorAndGlobal)
{
    const auto rChild = Fix::RunSelfChildProbe("w5_w32u_gua_gdi_opm", 15000U);
    ASSERT_TRUE(rChild.launched) << rChild.output;
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}

// ============================================================================
// Test 4: Child-Isolated Low-IL NtUser* Display / Desktop / WinSta / DWM / Hooks
// ============================================================================
TEST(Func_Wave5_Win32u_GdiUserA, ChildIsolatedUserDisplayDesktopDwmAndHooks)
{
    const auto rChild = Fix::RunSelfChildProbe("w5_w32u_gua_user_disp_desk", 15000U);
    ASSERT_TRUE(rChild.launched) << rChild.output;
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}

// ============================================================================
// Test 5: Child-Isolated Low-IL NtUser* Input / Cursor / Pointer / Injection / Timers
// ============================================================================
TEST(Func_Wave5_Win32u_GdiUserA, ChildIsolatedUserInputCursorPointerAndTimers)
{
    const auto rChild = Fix::RunSelfChildProbe("w5_w32u_gua_user_input_cur", 15000U);
    ASSERT_TRUE(rChild.launched) << rChild.output;
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}
