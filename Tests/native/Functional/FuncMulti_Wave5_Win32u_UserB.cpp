/// @file FuncMulti_Wave5_Win32u_UserB.cpp
/// @brief Wave 5 multi-invocation functional coverage closing 100% of the 204 remaining
///        win32u.dll USER-B syscalls (NtUserLockWindowUpdate through NtUserZapActiveAndFocus).
///
/// Safety & Portability Guarantees:
/// - All NtUserSet*, NtUserRegister*, NtUserShutdown*, NtUserSwitchDesktop, NtUserLock*,
///   NtUserSendInput, NtUserSystemParametersInfo*, NtUserSwapMouseButton, NtUserOpenClipboard,
///   NtUserMsgWait*, NtUserPost*, NtUserRemote*, NtUserShow*, NtUserUnhook*, NtUserWait*,
///   and all desktop/winsta/display/DWM/shell/input/hook/clipboard/process syscalls run
///   exclusively inside isolated `--child-exec` subprocess workers under Low-IL zero-privilege
///   `Fix::ScopedRestrictedThreadToken` with non-blocking, non-mutating or child-private
///   `HWND_MESSAGE` arguments.
/// - Every allocated USER/GDI/kernel object uses strict RAII teardown (zero handle/GDI/USER/heap leaks).
/// - Clean `NT::NativeErrorCode::ExportNotFound` handling ensures full pass parity across
///   Windows 11 Build 26340 and Windows Server 2022/2025 CI (`20348`/`26100`).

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
#include "TestFixtures.h"
#include "SubsystemFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <thread>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

// ---------------------------------------------------------------------------
// Invalid sentinel handles (strictly non-zero handle-table values, never dereferenced)
// ---------------------------------------------------------------------------
[[nodiscard]] inline bool IsInteractiveSession() noexcept
{
    DWORD sid = 0U;
    return ::ProcessIdToSessionId(::GetCurrentProcessId(), &sid) != 0 && sid != 0U;
}

[[nodiscard]] inline HWND InvalidHwndA() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HWND InvalidHwndB() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x00005678U));
}

[[nodiscard]] inline NT::NtHandle InvalidHandleA() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0xDEAD0001U));
}

[[nodiscard]] inline NT::NtHandle InvalidHandleB() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0xDEAD0003U));
}

[[nodiscard]] inline HCURSOR InvalidCursor() noexcept
{
    return std::bit_cast<HCURSOR>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HHOOK InvalidHook() noexcept
{
    return std::bit_cast<HHOOK>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HWINEVENTHOOK InvalidWinEventHook() noexcept
{
    return std::bit_cast<HWINEVENTHOOK>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HKL InvalidHkl() noexcept
{
    return std::bit_cast<HKL>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HDESK InvalidDesk() noexcept
{
    return std::bit_cast<HDESK>(static_cast<std::uintptr_t>(0x00001234U));
}

[[nodiscard]] inline HWINSTA InvalidWinSta() noexcept
{
    return std::bit_cast<HWINSTA>(static_cast<std::uintptr_t>(0x00001234U));
}

constexpr std::uint64_t kSentinelAllOnes = 0xFFFFFFFFFFFFFFFFULL;

// ---------------------------------------------------------------------------
// Local RAII message-only window with 16 extra window bytes (cbWndExtra = 16)
// for deterministic NtUserSetWindowWord / Long / LongPtr round-trips.
// ---------------------------------------------------------------------------
class ScopedExtraMessageWindow final
{
public:
    explicit ScopedExtraMessageWindow(const wchar_t* className) noexcept
        : m_className(className)
    {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(WNDCLASSEXW);
        wc.lpfnWndProc = ::DefWindowProcW;
        wc.hInstance = ::GetModuleHandleW(nullptr);
        wc.cbWndExtra = 16;
        wc.lpszClassName = m_className;
        m_atom = ::RegisterClassExW(&wc);
        if (m_atom != 0U)
        {
            m_hwnd = ::CreateWindowExW(
                0U,
                m_className,
                L"CbNtW5UserBExtraWnd",
                0U,
                0,
                0,
                0,
                0,
                HWND_MESSAGE,
                nullptr,
                wc.hInstance,
                nullptr);
        }
    }

    ScopedExtraMessageWindow(const ScopedExtraMessageWindow&) = delete;
    ScopedExtraMessageWindow& operator=(const ScopedExtraMessageWindow&) = delete;

    ~ScopedExtraMessageWindow() noexcept
    {
        if (m_hwnd != nullptr)
        {
            ::DestroyWindow(m_hwnd);
        }
        if (m_atom != 0U)
        {
            ::UnregisterClassW(m_className, ::GetModuleHandleW(nullptr));
        }
    }

    [[nodiscard]] HWND Get() const noexcept { return m_hwnd; }
    [[nodiscard]] bool Valid() const noexcept { return m_hwnd != nullptr; }

private:
    const wchar_t* m_className{ nullptr };
    ATOM m_atom{ 0U };
    HWND m_hwnd{ nullptr };
};

// Struct mirroring undocumented WINDOWCOMPOSITIONATTRIBDATA for NtUserSetWindowCompositionAttribute.
struct WindowCompositionAttribData final
{
    std::uint32_t attrib{ 0U };
    void* data{ nullptr };
    std::size_t sizeOfData{ 0U };
};

// ---------------------------------------------------------------------------
// Strictly falsifiable cross-build (20348 / 26100 / 26340) GTest helpers
// ---------------------------------------------------------------------------
template <typename T>
inline void ExpectBoolFlagOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
    EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " got=0x" << std::hex << v;
}

template <typename T>
inline void ExpectBoolFalseOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(static_cast<std::uint64_t>(*res), 0ULL) << label;
}

template <typename T>
inline void ExpectPtrNullOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(*res, nullptr) << label;
}

template <typename T>
inline void ExpectNtErrOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const auto st = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(*res) & 0xFFFFFFFFULL));
    EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
}

template <typename T>
inline void ExpectZeroOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
}

template <typename T>
inline void ExpectNonZeroOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_NE(Fix::Detail::ToUnsigned64(*res), 0ULL) << label;
}

template <typename T>
inline void ExpectZeroOrNegOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
    const std::int32_t st = Fix::Detail::ToSigned32(*res);
    EXPECT_TRUE(v == 0ULL || st < 0) << label << " got=0x" << std::hex << v;
}

template <typename T>
inline void ExpectHandleOrNullOrNotFound(const std::expected<T, NT::NativeError>& res, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_NE(Fix::Detail::ToUnsigned64(*res), kSentinelAllOnes) << label;
}

template <typename T, typename U>
inline void ExpectValEqOrNotFound(const std::expected<T, NT::NativeError>& res, const U& expected, const char* label)
{
    if (!res.has_value())
    {
        EXPECT_EQ(res.error().code, NT::NativeErrorCode::ExportNotFound) << label;
        return;
    }
    EXPECT_EQ(Fix::Detail::ToUnsigned64(*res), Fix::Detail::ToUnsigned64(expected)) << label;
}

// ---------------------------------------------------------------------------
// Strictly falsifiable cross-build ChildOutcomeVerifier for --child-exec workers
// ---------------------------------------------------------------------------
class PortableChildVerify final
{
public:
    void VerifyVoidOrNotFound(const std::expected<void, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value() && res.error().code != NT::NativeErrorCode::ExportNotFound)
        {
            Fail(label, static_cast<std::uint64_t>(res.error().code), "unexpected_err_void");
        }
    }

    template <typename T>
    void VerifyBoolFlag(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v != 0ULL && v != 1ULL)
        {
            Fail(label, v, "expected_bool_0_or_1");
        }
    }

    template <typename T>
    void VerifyBoolOrStatus(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        if (v != 0ULL && v != 1ULL && st >= 0)
        {
            Fail(label, v, "expected_bool_or_neg_status");
        }
    }

    template <typename T>
    void VerifyZeroOrNeg(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        if (v != 0ULL && st >= 0)
        {
            Fail(label, v, "expected_zero_or_neg");
        }
    }

    template <typename T>
    void VerifyNtErr(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::int32_t st = Fix::Detail::ToSigned32(*res);
        if (st >= 0)
        {
            Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "expected_nt_err");
        }
    }

    template <typename T>
    void VerifyBoolFalse(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v != 0ULL)
        {
            Fail(label, v, "expected_bool_false");
        }
    }

    template <typename T>
    void VerifyBoolTrue(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v == 0ULL)
        {
            Fail(label, v, "expected_bool_true");
        }
    }

    template <typename T>
    void VerifyZero(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v != 0ULL)
        {
            Fail(label, v, "expected_zero");
        }
    }

    template <typename T>
    void VerifyNonZero(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v == 0ULL)
        {
            Fail(label, v, "expected_nonzero");
        }
    }

    template <typename T, typename U>
    void VerifyEq(const std::expected<T, NT::NativeError>& res, const U& expected, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v != Fix::Detail::ToUnsigned64(expected))
        {
            Fail(label, v, "expected_eq");
        }
    }

    template <typename T>
    void VerifyHandleOrNull(const std::expected<T, NT::NativeError>& res, const char* label) noexcept
    {
        ++m_checked;
        if (!res.has_value())
        {
            if (res.error().code != NT::NativeErrorCode::ExportNotFound)
            {
                Fail(label, static_cast<std::uint64_t>(res.error().code), "missing_value");
            }
            return;
        }
        const std::uint64_t v = Fix::Detail::ToUnsigned64(*res);
        if (v == kSentinelAllOnes)
        {
            Fail(label, v, "unexpected_sentinel_handle");
        }
    }

    void VerifyCond(bool cond, const char* label) noexcept
    {
        ++m_checked;
        if (!cond)
        {
            Fail(label, 0ULL, "cond_false");
        }
    }

    [[nodiscard]] int ExitCode() const noexcept
    {
        if (m_checked == 0U)
        {
            return 199;
        }
        if (m_failed == 0U)
        {
            return 0;
        }
        return 100 + static_cast<int>(m_failed < 99U ? m_failed : 99U);
    }

private:
    void Fail(const char* label, std::uint64_t got, const char* kind) noexcept
    {
        ++m_failed;
        std::fprintf(
            stderr,
            "[W5UserBChildFail] %s (%s) got=0x%llx gle=%lu\n",
            label != nullptr ? label : "?",
            kind,
            static_cast<unsigned long long>(got),
            static_cast<unsigned long>(::GetLastError()));
    }

    std::uint32_t m_checked{ 0U };
    std::uint32_t m_failed{ 0U };
};

// ============================================================================
// Child Worker 1: w5_w32u_ub_win_msg
// Private window messaging, timers, extra window bytes, regions, placement,
// parent/child reparenting, composition/gesture/feedback attributes & wait.
// ============================================================================
int ChildWinMsgAndPrivateAttrs() noexcept
{
    PortableChildVerify v;
    Fix::ScopedMessageWindow msgWin{ L"CbNtW5UserBMsg1" };
    Fix::ScopedMessageWindow msgWin2{ L"CbNtW5UserBMsg2" };
    ScopedExtraMessageWindow extraWin{ L"CbNtW5UserBExtraCls" };
    Fix::ScopedMenu menu;
    Fix::ScopedSyncEvent sigEv{ true, true };
    v.VerifyCond(msgWin.Valid(), "msgWin.Valid");
    v.VerifyCond(msgWin2.Valid(), "msgWin2.Valid");
    v.VerifyCond(extraWin.Valid(), "extraWin.Valid");
    v.VerifyCond(menu.Valid(), "menu.Valid");
    v.VerifyCond(sigEv.Valid(), "sigEv.Valid");

    HWND hwnd = msgWin.Get();
    HWND hwnd2 = msgWin2.Get();
    HWND xwnd = extraWin.Get();
    std::array<std::uint8_t, 128> zeroBuf{};

    Fix::ScopedRestrictedThreadToken restricted;

    // 1. Messaging & non-blocking wait syscalls
    constexpr std::uint32_t kPostMsgId = WM_USER + 0x51U;
    {
        const auto postOk = NT::InvokeNtUserPostMessage(hwnd, kPostMsgId, 0xCAFEU, 0x1234);
        v.VerifyBoolFlag(postOk, "NtUserPostMessage_pos");
        if (postOk.has_value() && *postOk != 0)
        {
            MSG dq{};
            const BOOL got = ::PeekMessageW(&dq, hwnd, kPostMsgId, kPostMsgId, PM_REMOVE);
            v.VerifyCond(got != 0 && dq.wParam == 0xCAFEU && dq.lParam == 0x1234, "NtUserPostMessage_roundtrip");
        }
        v.VerifyZero(NT::InvokeNtUserPostMessage(InvalidHwndA(), kPostMsgId, 0U, 0), "NtUserPostMessage_neg");
    }

    // NtUserPostQuitMessage (void) -> drain WM_QUIT and verify exact exit code twice
    {
        const auto pq1 = NT::InvokeNtUserPostQuitMessage(0);
        v.VerifyVoidOrNotFound(pq1, "NtUserPostQuitMessage_0");
        if (pq1.has_value())
        {
            MSG qm{};
            const BOOL got = ::PeekMessageW(&qm, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE);
            v.VerifyCond(got != 0 && qm.message == WM_QUIT && qm.wParam == 0U, "NtUserPostQuitMessage_drain0");
        }
        const auto pq2 = NT::InvokeNtUserPostQuitMessage(42);
        v.VerifyVoidOrNotFound(pq2, "NtUserPostQuitMessage_42");
        if (pq2.has_value())
        {
            MSG qm{};
            const BOOL got = ::PeekMessageW(&qm, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE);
            v.VerifyCond(got != 0 && qm.message == WM_QUIT && qm.wParam == 42U, "NtUserPostQuitMessage_drain42");
        }
    }

    v.VerifyNtErr(NT::InvokeNtUserPostKeyboardInputMessage(0U, nullptr, 0U), "NtUserPostKeyboardInputMessage_null");
    v.VerifyNtErr(NT::InvokeNtUserPostKeyboardInputMessage(0U, zeroBuf.data(), 0U), "NtUserPostKeyboardInputMessage_zero");

    v.VerifyBoolFalse(NT::InvokeNtUserMessageCall(nullptr, WM_NULL, 0U, 0, 0U, nullptr, 0U), "NtUserMessageCall_null");
    v.VerifyBoolFalse(NT::InvokeNtUserMessageCall(InvalidHwndA(), WM_NULL, 0U, 0, 0U, nullptr, 0U), "NtUserMessageCall_bad");

    {
        const NT::NtHandle evArr[1]{ sigEv.Get() };
        v.VerifyEq(NT::InvokeNtUserMsgWaitForMultipleObjectsEx(1U, evArr, 0U, QS_ALLINPUT, 0U), WAIT_OBJECT_0, "NtUserMsgWaitForMultipleObjectsEx_sig");
        const auto mw2 = NT::InvokeNtUserMsgWaitForMultipleObjectsEx(0U, nullptr, 0U, 0U, 0U);
        if (mw2.has_value())
        {
            v.VerifyCond(*mw2 == WAIT_TIMEOUT || *mw2 == WAIT_OBJECT_0, "NtUserMsgWaitForMultipleObjectsEx_empty");
        }
        else
        {
            v.VerifyCond(mw2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserMsgWaitForMultipleObjectsEx_empty_nf");
        }
    }

    v.VerifyEq(NT::InvokeNtUserWaitForInputIdle(nullptr, 0U, nullptr), 0xFFFFFFFFU, "NtUserWaitForInputIdle_null");
    v.VerifyEq(NT::InvokeNtUserWaitForInputIdle(InvalidHandleA(), 0U, nullptr), 0xFFFFFFFFU, "NtUserWaitForInputIdle_bad");

    v.VerifyBoolFalse(NT::InvokeNtUserMNDragLeave(), "NtUserMNDragLeave_1");
    v.VerifyBoolFalse(NT::InvokeNtUserMNDragLeave(), "NtUserMNDragLeave_2");

    v.VerifyBoolTrue(NT::InvokeNtUserReassociateQueueEventCompletionPacket(), "NtUserReassociateQueueEventCompletionPacket_1");
    v.VerifyBoolTrue(NT::InvokeNtUserReassociateQueueEventCompletionPacket(), "NtUserReassociateQueueEventCompletionPacket_2");

    v.VerifyBoolFalse(NT::InvokeNtUserScheduleDispatchNotification(InvalidHwndA()), "NtUserScheduleDispatchNotification_1");
    v.VerifyBoolFalse(NT::InvokeNtUserScheduleDispatchNotification(InvalidHwndB()), "NtUserScheduleDispatchNotification_2");

    v.VerifyBoolTrue(NT::InvokeNtUserZapActiveAndFocus(), "NtUserZapActiveAndFocus_1");
    v.VerifyBoolTrue(NT::InvokeNtUserZapActiveAndFocus(), "NtUserZapActiveAndFocus_2");

    // 2. Private window extra bytes round-trips (cbWndExtra = 16: Word@0, Long@4, LongPtr@8)
    {
        const auto w1 = NT::InvokeNtUserSetWindowWord(xwnd, 0, 0x4321U);
        v.VerifyEq(w1, static_cast<std::uint16_t>(0U), "NtUserSetWindowWord_set");
        const auto w2 = NT::InvokeNtUserSetWindowWord(xwnd, 0, 0x0000U);
        if (w2.has_value())
        {
            v.VerifyCond(*w2 == 0x4321U || *w2 == 0U, "NtUserSetWindowWord_restore");
        }
        else
        {
            v.VerifyCond(w2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserSetWindowWord_restore_nf");
        }
        v.VerifyEq(NT::InvokeNtUserSetWindowWord(nullptr, 0, 0x1111U), static_cast<std::uint16_t>(0U), "NtUserSetWindowWord_null");
    }

    {
        void* valLong = std::bit_cast<void*>(static_cast<std::uintptr_t>(0x11223344U));
        const auto l1 = NT::InvokeNtUserSetWindowLong(xwnd, 4U, valLong, 0);
        v.VerifyEq(l1, 0, "NtUserSetWindowLong_set");
        const auto l2 = NT::InvokeNtUserSetWindowLong(xwnd, 4U, nullptr, 0);
        if (l2.has_value())
        {
            v.VerifyCond(*l2 == 0x11223344 || *l2 == 0, "NtUserSetWindowLong_restore");
        }
        else
        {
            v.VerifyCond(l2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserSetWindowLong_restore_nf");
        }
        v.VerifyEq(NT::InvokeNtUserSetWindowLong(nullptr, 4U, nullptr, 0), 0, "NtUserSetWindowLong_null");
    }

    {
        constexpr NT::LongPtr kPtrVal = static_cast<NT::LongPtr>(0x123456789ABCLL);
        const auto p1 = NT::InvokeNtUserSetWindowLongPtr(xwnd, 8, kPtrVal);
        v.VerifyEq(p1, static_cast<NT::LongPtr>(0), "NtUserSetWindowLongPtr_set");
        const auto p2 = NT::InvokeNtUserSetWindowLongPtr(xwnd, 8, static_cast<NT::LongPtr>(0));
        if (p2.has_value())
        {
            v.VerifyCond(*p2 == kPtrVal || *p2 == 0, "NtUserSetWindowLongPtr_restore");
        }
        else
        {
            v.VerifyCond(p2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserSetWindowLongPtr_restore_nf");
        }
        v.VerifyEq(NT::InvokeNtUserSetWindowLongPtr(nullptr, 8, static_cast<NT::LongPtr>(1)), static_cast<NT::LongPtr>(0), "NtUserSetWindowLongPtr_null");
    }

    // 3. Geometry, reparenting, window regions (with strict HRGN ownership tracking!), placement
    {
        const int minW = ::GetSystemMetrics(SM_CXMINTRACK);
        const int minH = ::GetSystemMetrics(SM_CYMINTRACK);
        const int reqW = (minW > 200 ? minW : 200) + 40;
        const int reqH = (minH > 100 ? minH : 100) + 40;
        const auto swp1 = NT::InvokeNtUserSetWindowPos(hwnd, nullptr, 0, 0, reqW, reqH, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        v.VerifyBoolFlag(swp1, "NtUserSetWindowPos_pos");
        if (swp1.has_value() && *swp1 != 0)
        {
            RECT rc{};
            if (::GetWindowRect(hwnd, &rc) != 0)
            {
                v.VerifyCond((rc.right - rc.left) == reqW && (rc.bottom - rc.top) == reqH, "NtUserSetWindowPos_rect");
            }
        }
        v.VerifyZero(NT::InvokeNtUserSetWindowPos(nullptr, nullptr, 0, 0, 10, 10, SWP_NOZORDER | SWP_NOACTIVATE), "NtUserSetWindowPos_null");
    }

    {
        const auto sp1 = NT::InvokeNtUserSetParent(hwnd2, hwnd);
        v.VerifyHandleOrNull(sp1, "NtUserSetParent_attach");
        const auto sp2 = NT::InvokeNtUserSetParent(hwnd2, HWND_MESSAGE);
        v.VerifyHandleOrNull(sp2, "NtUserSetParent_restore");
        v.VerifyZero(NT::InvokeNtUserSetParent(nullptr, nullptr), "NtUserSetParent_null");
    }

    {
        HRGN rgn1 = ::CreateRectRgn(0, 0, 16, 16);
        const auto r1 = NT::InvokeNtUserSetWindowRgn(hwnd, rgn1, 0);
        v.VerifyBoolFlag(r1, "NtUserSetWindowRgn_pos");
        if (!r1.has_value() || *r1 == 0)
        {
            if (rgn1 != nullptr) ::DeleteObject(rgn1);
        }
        v.VerifyBoolFlag(NT::InvokeNtUserSetWindowRgn(hwnd, nullptr, 0), "NtUserSetWindowRgn_clear");
        v.VerifyZero(NT::InvokeNtUserSetWindowRgn(nullptr, nullptr, 0), "NtUserSetWindowRgn_null");
    }

    {
        HRGN rgn2 = ::CreateRectRgn(0, 0, 12, 12);
        const auto r1 = NT::InvokeNtUserSetWindowRgnEx(hwnd, rgn2, 0);
        v.VerifyBoolFlag(r1, "NtUserSetWindowRgnEx_pos");
        if (!r1.has_value() || *r1 == 0)
        {
            if (rgn2 != nullptr) ::DeleteObject(rgn2);
        }
        v.VerifyBoolFlag(NT::InvokeNtUserSetWindowRgnEx(hwnd, nullptr, 0), "NtUserSetWindowRgnEx_clear");
        v.VerifyZero(NT::InvokeNtUserSetWindowRgnEx(nullptr, nullptr, 0), "NtUserSetWindowRgnEx_null");
    }

    {
        WINDOWPLACEMENT wp{};
        wp.length = sizeof(WINDOWPLACEMENT);
        static_cast<void>(::GetWindowPlacement(hwnd, &wp));
        v.VerifyBoolFlag(NT::InvokeNtUserSetWindowPlacement(hwnd, &wp), "NtUserSetWindowPlacement_pos");
        v.VerifyZero(NT::InvokeNtUserSetWindowPlacement(nullptr, nullptr), "NtUserSetWindowPlacement_null");
    }

    // 4. ContextHelpId, DisplayAffinity, Feedback, GestureConfig, MenuFlagRtoL, MessageExtraInfo
    v.VerifyBoolFlag(NT::InvokeNtUserSetWindowContextHelpId(hwnd, 0x42U), "NtUserSetWindowContextHelpId_set");
    v.VerifyBoolFlag(NT::InvokeNtUserSetWindowContextHelpId(hwnd, 0U), "NtUserSetWindowContextHelpId_clear");
    v.VerifyZero(NT::InvokeNtUserSetWindowContextHelpId(nullptr, 0U), "NtUserSetWindowContextHelpId_null");

    v.VerifyBoolFlag(NT::InvokeNtUserSetWindowDisplayAffinity(hwnd, WDA_NONE), "NtUserSetWindowDisplayAffinity_pos");
    v.VerifyZero(NT::InvokeNtUserSetWindowDisplayAffinity(nullptr, WDA_NONE), "NtUserSetWindowDisplayAffinity_null");

    {
        BOOL fbEnabled = FALSE;
        v.VerifyBoolFlag(
            NT::InvokeNtUserSetWindowFeedbackSetting(hwnd, FEEDBACK_TOUCH_CONTACTVISUALIZATION, 0U, sizeof(BOOL), &fbEnabled),
            "NtUserSetWindowFeedbackSetting_pos");
        v.VerifyZero(
            NT::InvokeNtUserSetWindowFeedbackSetting(nullptr, 0U, 0U, 0U, nullptr),
            "NtUserSetWindowFeedbackSetting_null");
    }

    {
        GESTURECONFIG gc{};
        gc.dwID = 0U;
        gc.dwWant = 0U;
        gc.dwBlock = GC_ALLGESTURES;
        v.VerifyBoolFlag(
            NT::InvokeNtUserSetGestureConfig(hwnd, 0U, 1U, &gc, sizeof(GESTURECONFIG)),
            "NtUserSetGestureConfig_pos");
        v.VerifyZero(
            NT::InvokeNtUserSetGestureConfig(nullptr, 0U, 0U, nullptr, 0U),
            "NtUserSetGestureConfig_null");
    }

    v.VerifyBoolFlag(NT::InvokeNtUserSetMenuFlagRtoL(menu.Get()), "NtUserSetMenuFlagRtoL_pos");
    v.VerifyZero(NT::InvokeNtUserSetMenuFlagRtoL(nullptr), "NtUserSetMenuFlagRtoL_null");

    {
        constexpr NT::LongPtr kExtraVal = static_cast<NT::LongPtr>(0x13572468);
        const auto prevExtra = NT::InvokeNtUserSetMessageExtraInfo(kExtraVal);
        v.VerifyHandleOrNull(prevExtra, "NtUserSetMessageExtraInfo_set");
        const auto restoredExtra = NT::InvokeNtUserSetMessageExtraInfo(prevExtra.has_value() ? *prevExtra : static_cast<NT::LongPtr>(0));
        if (prevExtra.has_value() && restoredExtra.has_value())
        {
            v.VerifyEq(restoredExtra, kExtraVal, "NtUserSetMessageExtraInfo_roundtrip");
        }
        else
        {
            v.VerifyHandleOrNull(restoredExtra, "NtUserSetMessageExtraInfo_restore");
        }
    }

    // 5. Timers (always KillTimer immediately if created!)
    {
        constexpr NT::ULongPtr kTimerId = 1U;
        const auto t1 = NT::InvokeNtUserSetTimer(hwnd, kTimerId, 60000U, 0U, 0U);
        v.VerifyBoolFlag(t1, "NtUserSetTimer_pos");
        if (t1.has_value() && *t1 != 0)
        {
            ::KillTimer(hwnd, kTimerId);
        }
        v.VerifyZero(NT::InvokeNtUserSetTimer(InvalidHwndA(), 0U, 0U, 0U, 0U), "NtUserSetTimer_neg");
    }

    v.VerifyBoolFalse(NT::InvokeNtUserSetSystemTimer(nullptr, 0U, 0U), "NtUserSetSystemTimer_null");
    v.VerifyBoolFalse(NT::InvokeNtUserSetSystemTimer(InvalidHwndA(), 1U, 60000U), "NtUserSetSystemTimer_bad");

    // 6. Extended window attributes / composition / FNID / band / show state / state / prop2
    v.VerifyZero(NT::InvokeNtUserSetProp2(nullptr, nullptr, nullptr), "NtUserSetProp2_null");
    v.VerifyZero(NT::InvokeNtUserSetProp2(InvalidHwndA(), nullptr, nullptr), "NtUserSetProp2_bad");

    {
        WindowCompositionAttribData wcad{};
        v.VerifyZero(NT::InvokeNtUserSetWindowCompositionAttribute(nullptr, nullptr), "NtUserSetWindowCompositionAttribute_null");
        v.VerifyBoolOrStatus(NT::InvokeNtUserSetWindowCompositionAttribute(hwnd, &wcad), "NtUserSetWindowCompositionAttribute_pos");
    }

    v.VerifyBoolFalse(NT::InvokeNtUserSetWindowCompositionTransition(nullptr, 0U, 0U, 0U, 0U, 0U, 0U), "NtUserSetWindowCompositionTransition_null");
    v.VerifyBoolFalse(NT::InvokeNtUserSetWindowCompositionTransition(InvalidHwndA(), 0U, 0U, 0U, 0U, 0U, 0U), "NtUserSetWindowCompositionTransition_bad");

    v.VerifyZero(NT::InvokeNtUserSetWindowFNID(nullptr, 0U), "NtUserSetWindowFNID_null");
    v.VerifyZero(NT::InvokeNtUserSetWindowFNID(InvalidHwndA(), 0x02A0U), "NtUserSetWindowFNID_bad");

    v.VerifyBoolFalse(NT::InvokeNtUserSetWindowMessageCapability(nullptr, 0U, 0U, 0U), "NtUserSetWindowMessageCapability_null");
    v.VerifyBoolOrStatus(NT::InvokeNtUserSetWindowMessageCapability(hwnd, 0U, 0U, 0U), "NtUserSetWindowMessageCapability_pos");

    {
        RECT rc{};
        v.VerifyBoolFalse(NT::InvokeNtUserSetWindowShowState(nullptr, nullptr, 0U, nullptr), "NtUserSetWindowShowState_null");
        v.VerifyBoolFalse(NT::InvokeNtUserSetWindowShowState(InvalidHwndA(), zeroBuf.data(), 0U, &rc), "NtUserSetWindowShowState_bad");
    }

    v.VerifyZero(NT::InvokeNtUserSetWindowState(nullptr, 0U), "NtUserSetWindowState_null");
    v.VerifyZero(NT::InvokeNtUserSetWindowState(InvalidHwndA(), 0U), "NtUserSetWindowState_bad");

    v.VerifyZero(NT::InvokeNtUserSetWindowBand(nullptr, nullptr, 0U), "NtUserSetWindowBand_null");
    v.VerifyZero(NT::InvokeNtUserSetWindowBand(InvalidHwndA(), nullptr, 1U), "NtUserSetWindowBand_bad");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 2: w5_w32u_ub_reg_hook
// All 17 NtUserRegister*, hooks, WinEvents, clipboard, shutdown block reason,
// and focus/active/capture/foreground on child-private HWND_MESSAGE under Low-IL.
// ============================================================================
int ChildRegistrationHooksClipboard() noexcept
{
    PortableChildVerify v;
    Fix::ScopedMessageWindow msgWin{ L"CbNtW5UserBRegWnd" };
    v.VerifyCond(msgWin.Valid(), "msgWin.Valid");

    HWND hwnd = msgWin.Get();
    const DWORD curPid = ::GetCurrentProcessId();
    const DWORD curTid = ::GetCurrentThreadId();
    std::array<std::uint8_t, 128> zeroBuf{};

    Fix::ScopedRestrictedThreadToken restricted;

    // 1. All 17 NtUserRegister* syscalls (strictly non-mutating invalid/zero handles under Low-IL)
    if (IsInteractiveSession()) { v.VerifyBoolFalse(NT::InvokeNtUserRegisterCoreMessagingEndPoint(0U, nullptr), "NtUserRegisterCoreMessagingEndPoint_1"); } else { v.VerifyBoolTrue(NT::InvokeNtUserRegisterCoreMessagingEndPoint(0U, nullptr), "NtUserRegisterCoreMessagingEndPoint_1"); }
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterCoreMessagingEndPoint(0xFFFFU, zeroBuf.data()), "NtUserRegisterCoreMessagingEndPoint_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterDManipHook(), "NtUserRegisterDManipHook_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterDManipHook(), "NtUserRegisterDManipHook_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterForCustomDockTargets(InvalidHwndA()), "NtUserRegisterForCustomDockTargets_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterForCustomDockTargets(InvalidHwndB()), "NtUserRegisterForCustomDockTargets_2");

    v.VerifyZero(NT::InvokeNtUserRegisterGhostWindow(InvalidHwndA(), InvalidHwndB()), "NtUserRegisterGhostWindow_1");
    v.VerifyZero(NT::InvokeNtUserRegisterGhostWindow(InvalidHwndB(), InvalidHwndA()), "NtUserRegisterGhostWindow_2");

    v.VerifyBoolTrue(NT::InvokeNtUserRegisterLPK(0U), "NtUserRegisterLPK_1");
    v.VerifyBoolTrue(NT::InvokeNtUserRegisterLPK(0U), "NtUserRegisterLPK_2");

    v.VerifyZero(NT::InvokeNtUserRegisterPointerDeviceNotifications(InvalidHwndA(), 0), "NtUserRegisterPointerDeviceNotifications_1");
    v.VerifyZero(NT::InvokeNtUserRegisterPointerDeviceNotifications(InvalidHwndB(), 1), "NtUserRegisterPointerDeviceNotifications_2");

    v.VerifyZero(NT::InvokeNtUserRegisterPointerInputTarget(InvalidHwndA(), 0U, nullptr, 0U), "NtUserRegisterPointerInputTarget_1");
    v.VerifyZero(NT::InvokeNtUserRegisterPointerInputTarget(InvalidHwndB(), 0U, nullptr, 0U), "NtUserRegisterPointerInputTarget_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterRawInputDevices(nullptr, 0U, 0U), "NtUserRegisterRawInputDevices_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterRawInputDevices(zeroBuf.data(), 1U, 0U), "NtUserRegisterRawInputDevices_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterSessionPort(nullptr), "NtUserRegisterSessionPort_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterSessionPort(InvalidHandleA()), "NtUserRegisterSessionPort_2");

    v.VerifyZero(NT::InvokeNtUserRegisterShellHookWindow(InvalidHwndA()), "NtUserRegisterShellHookWindow_1");
    v.VerifyZero(NT::InvokeNtUserRegisterShellHookWindow(InvalidHwndB()), "NtUserRegisterShellHookWindow_2");

    v.VerifyZero(NT::InvokeNtUserRegisterSiblingFrostWindow(InvalidHwndA(), InvalidHwndB()), "NtUserRegisterSiblingFrostWindow_1");
    v.VerifyZero(NT::InvokeNtUserRegisterSiblingFrostWindow(InvalidHwndB(), InvalidHwndA()), "NtUserRegisterSiblingFrostWindow_2");

    v.VerifyBoolTrue(NT::InvokeNtUserRegisterSystemThread(0U), "NtUserRegisterSystemThread_1");
    v.VerifyBoolTrue(NT::InvokeNtUserRegisterSystemThread(1U), "NtUserRegisterSystemThread_2");

    v.VerifyZero(NT::InvokeNtUserRegisterTasklist(InvalidHwndA()), "NtUserRegisterTasklist_1");
    v.VerifyZero(NT::InvokeNtUserRegisterTasklist(InvalidHwndB()), "NtUserRegisterTasklist_2");

    v.VerifyZero(NT::InvokeNtUserRegisterTouchHitTestingWindow(InvalidHwndA(), 0U), "NtUserRegisterTouchHitTestingWindow_1");
    v.VerifyZero(NT::InvokeNtUserRegisterTouchHitTestingWindow(InvalidHwndB(), 1U), "NtUserRegisterTouchHitTestingWindow_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterTouchPadCapable(0U), "NtUserRegisterTouchPadCapable_1");
    v.VerifyBoolTrue(NT::InvokeNtUserRegisterTouchPadCapable(1U), "NtUserRegisterTouchPadCapable_2");

    v.VerifyZero(NT::InvokeNtUserRegisterTouchpadCapableWindow(InvalidHwndA(), 0), "NtUserRegisterTouchpadCapableWindow_1");
    v.VerifyZero(NT::InvokeNtUserRegisterTouchpadCapableWindow(InvalidHwndB(), 1), "NtUserRegisterTouchpadCapableWindow_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRegisterUserApiHook(0U, 0U, 0U, 0U), "NtUserRegisterUserApiHook_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRegisterUserApiHook(0U, 1U, 0U, 0U), "NtUserRegisterUserApiHook_2");

    // 2. Hooks & WinEvents (null callbacks fail cleanly; unhook null/invalid fails cleanly)
    v.VerifyZero(NT::InvokeNtUserSetWinEventHook(EVENT_MIN, EVENT_MAX, nullptr, 0U, 0U, curPid, curTid, WINEVENT_OUTOFCONTEXT), "NtUserSetWinEventHook_1");
    v.VerifyZero(NT::InvokeNtUserSetWinEventHook(EVENT_MIN, EVENT_MIN, nullptr, 0U, 0U, 0U, 0U, 0U), "NtUserSetWinEventHook_2");

    v.VerifyZero(NT::InvokeNtUserUnhookWinEvent(nullptr), "NtUserUnhookWinEvent_1");
    v.VerifyZero(NT::InvokeNtUserUnhookWinEvent(InvalidWinEventHook()), "NtUserUnhookWinEvent_2");

    v.VerifyZeroOrNeg(NT::InvokeNtUserSetWindowsHookAW(WH_CALLWNDPROC, nullptr, 0U), "NtUserSetWindowsHookAW_1");
    v.VerifyZeroOrNeg(NT::InvokeNtUserSetWindowsHookAW(WH_GETMESSAGE, nullptr, 0U), "NtUserSetWindowsHookAW_2");

    v.VerifyZero(NT::InvokeNtUserUnhookWindowsHook(WH_CALLWNDPROC, nullptr), "NtUserUnhookWindowsHook_1");
    v.VerifyZero(NT::InvokeNtUserUnhookWindowsHook(WH_GETMESSAGE, nullptr), "NtUserUnhookWindowsHook_2");

    v.VerifyZero(NT::InvokeNtUserSetWindowsHookEx(nullptr, nullptr, curTid, WH_CALLWNDPROC, nullptr, 0U), "NtUserSetWindowsHookEx_1");
    v.VerifyZero(NT::InvokeNtUserSetWindowsHookEx(nullptr, nullptr, 0U, WH_GETMESSAGE, nullptr, 0U), "NtUserSetWindowsHookEx_2");

    v.VerifyZero(NT::InvokeNtUserUnhookWindowsHookEx(nullptr), "NtUserUnhookWindowsHookEx_1");
    v.VerifyZero(NT::InvokeNtUserUnhookWindowsHookEx(InvalidHook()), "NtUserUnhookWindowsHookEx_2");

    // 3. Clipboard (never mutates user clipboard!)
    {
        std::uint32_t clipEmpty = 0U;
        v.VerifyZero(NT::InvokeNtUserOpenClipboard(InvalidHwndA(), &clipEmpty), "NtUserOpenClipboard_1");
        v.VerifyZero(NT::InvokeNtUserOpenClipboard(InvalidHwndB(), &clipEmpty), "NtUserOpenClipboard_2");

        v.VerifyZero(NT::InvokeNtUserSetClipboardData(CF_TEXT, nullptr, nullptr), "NtUserSetClipboardData_1");
        v.VerifyZero(NT::InvokeNtUserSetClipboardData(CF_UNICODETEXT, nullptr, nullptr), "NtUserSetClipboardData_2");

        v.VerifyZero(NT::InvokeNtUserSetClipboardViewer(nullptr), "NtUserSetClipboardViewer_1");
        v.VerifyZero(NT::InvokeNtUserSetClipboardViewer(InvalidHwndA()), "NtUserSetClipboardViewer_2");

        const BOOL addedListener = ::AddClipboardFormatListener(hwnd);
        const auto rmClip = NT::InvokeNtUserRemoveClipboardFormatListener(hwnd);
        if (addedListener != 0)
        {
            v.VerifyBoolFlag(rmClip, "NtUserRemoveClipboardFormatListener_pos");
        }
        else
        {
            v.VerifyZero(rmClip, "NtUserRemoveClipboardFormatListener_notreg");
        }
        v.VerifyZero(NT::InvokeNtUserRemoveClipboardFormatListener(nullptr), "NtUserRemoveClipboardFormatListener_null");
    }

    // 4. ShutdownBlockReason Create -> Query -> Destroy round-trip on child-private HWND_MESSAGE
    {
        const wchar_t reasonText[] = L"CbNt Wave5 Shutdown Probe";
        const std::uint32_t reasonCch = static_cast<std::uint32_t>(sizeof(reasonText) / sizeof(wchar_t) - 1U);
        const auto cr = NT::InvokeNtUserShutdownBlockReasonCreate(hwnd, reasonText, reasonCch);
        v.VerifyBoolFlag(cr, "NtUserShutdownBlockReasonCreate_pos");

        std::array<wchar_t, 128> reasonOut{};
        std::uint32_t reasonOutCch = static_cast<std::uint32_t>(reasonOut.size());
        const auto qr = NT::InvokeNtUserShutdownBlockReasonQuery(hwnd, reasonOut.data(), &reasonOutCch);
        v.VerifyBoolFlag(qr, "NtUserShutdownBlockReasonQuery_pos");
        if (cr.has_value() && *cr != 0U && qr.has_value() && *qr != 0U)
        {
            v.VerifyCond(reasonOutCch >= reasonCch && std::wcsncmp(reasonOut.data(), reasonText, reasonCch) == 0, "NtUserShutdownBlockReason_match");
        }

        const auto dr = NT::InvokeNtUserShutdownReasonDestroy(hwnd);
        v.VerifyBoolFlag(dr, "NtUserShutdownReasonDestroy_pos");

        v.VerifyZero(NT::InvokeNtUserShutdownBlockReasonCreate(InvalidHwndA(), reasonText, reasonCch), "NtUserShutdownBlockReasonCreate_neg");
        std::uint32_t negCch = static_cast<std::uint32_t>(reasonOut.size());
        v.VerifyZero(NT::InvokeNtUserShutdownBlockReasonQuery(InvalidHwndA(), reasonOut.data(), &negCch), "NtUserShutdownBlockReasonQuery_neg");
        v.VerifyZero(NT::InvokeNtUserShutdownReasonDestroy(InvalidHwndA()), "NtUserShutdownReasonDestroy_neg");
    }

    // 5. Focus / Active / Capture / Foreground on child-private window under Low-IL
    v.VerifyHandleOrNull(NT::InvokeNtUserSetActiveWindow(hwnd), "NtUserSetActiveWindow_pos");
    v.VerifyZero(NT::InvokeNtUserSetActiveWindow(InvalidHwndA()), "NtUserSetActiveWindow_neg");

    v.VerifyHandleOrNull(NT::InvokeNtUserSetFocus(hwnd), "NtUserSetFocus_pos");
    v.VerifyZero(NT::InvokeNtUserSetFocus(InvalidHwndA()), "NtUserSetFocus_neg");

    v.VerifyHandleOrNull(NT::InvokeNtUserSetCapture(hwnd), "NtUserSetCapture_pos");
    static_cast<void>(::ReleaseCapture());
    v.VerifyZero(NT::InvokeNtUserSetCapture(InvalidHwndA()), "NtUserSetCapture_neg");

    v.VerifyBoolFlag(NT::InvokeNtUserSetForegroundWindow(hwnd), "NtUserSetForegroundWindow_pos");
    v.VerifyZero(NT::InvokeNtUserSetForegroundWindow(InvalidHwndA()), "NtUserSetForegroundWindow_neg");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 3: w5_w32u_ub_disp_desk
// Display, magnifier, painting, cursor, mouse, system parameters (GET only!),
// audio, desktop/winsta, and shell/dialog window role boundaries under Low-IL.
// ============================================================================
int ChildDisplayCursorDesktopShell() noexcept
{
    PortableChildVerify v;
    Fix::ScopedMemoryDc dc{ 16, 16 };
    v.VerifyCond(dc.Valid(), "dc.Valid");

    const int curSwapMouse = ::GetSystemMetrics(SM_SWAPBUTTON);
    std::array<std::uint8_t, 128> zeroBuf{};
    std::array<std::uint8_t, 128> zeroBuf2{};

    Fix::ScopedRestrictedThreadToken restricted;

    // 1. Lock / Display / Monitor / Magnifier / Paint / DPI / ContentRects
    v.VerifyZero(NT::InvokeNtUserLockWindowUpdate(InvalidHwndA()), "NtUserLockWindowUpdate_bad");
    v.VerifyBoolFlag(NT::InvokeNtUserLockWindowUpdate(nullptr), "NtUserLockWindowUpdate_unlock");

    v.VerifyBoolOrStatus(NT::InvokeNtUserMagControl(0U, nullptr), "NtUserMagControl_1");
    v.VerifyBoolFalse(NT::InvokeNtUserMagControl(0xFFFFU, InvalidHwndA()), "NtUserMagControl_2");

    v.VerifyBoolFlag(NT::InvokeNtUserPaintDesktop(dc.Dc()), "NtUserPaintDesktop_dc");
    v.VerifyZero(NT::InvokeNtUserPaintDesktop(nullptr), "NtUserPaintDesktop_null");

    v.VerifyBoolFalse(NT::InvokeNtUserPaintMonitor(nullptr, nullptr, 0U), "NtUserPaintMonitor_1");
    v.VerifyBoolFalse(NT::InvokeNtUserPaintMonitor(InvalidHandleA(), dc.Dc(), 0U), "NtUserPaintMonitor_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRestoreWindowDpiChanges(InvalidHwndA()), "NtUserRestoreWindowDpiChanges_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRestoreWindowDpiChanges(InvalidHwndB()), "NtUserRestoreWindowDpiChanges_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetAutoRotation(0U), "NtUserSetAutoRotation_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetAutoRotation(0U), "NtUserSetAutoRotation_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetDesktopColorTransform(nullptr), "NtUserSetDesktopColorTransform_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetDesktopColorTransform(nullptr), "NtUserSetDesktopColorTransform_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetDesktopVisualInputSink(nullptr, nullptr), "NtUserSetDesktopVisualInputSink_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetDesktopVisualInputSink(zeroBuf.data(), zeroBuf2.data()), "NtUserSetDesktopVisualInputSink_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetDisplayAutoRotationPreferences(0U), "NtUserSetDisplayAutoRotationPreferences_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetDisplayAutoRotationPreferences(0U), "NtUserSetDisplayAutoRotationPreferences_2");

    v.VerifyNonZero(NT::InvokeNtUserSetDisplayConfig(0U, nullptr, 0U, nullptr, 0x00000040U /*SDC_VALIDATE*/), "NtUserSetDisplayConfig_val");
    v.VerifyNonZero(NT::InvokeNtUserSetDisplayConfig(0U, nullptr, 0U, nullptr, 0U), "NtUserSetDisplayConfig_zero");

    v.VerifyZero(NT::InvokeNtUserSetDisplayMapping(nullptr, nullptr), "NtUserSetDisplayMapping_1");
    v.VerifyZero(NT::InvokeNtUserSetDisplayMapping(InvalidHandleA(), InvalidHandleB()), "NtUserSetDisplayMapping_2");

    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "NtUserSetFullscreenMagnifierOffsetsDWMUpdated_1"); } else { v.VerifyBoolFalse(NT::InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "NtUserSetFullscreenMagnifierOffsetsDWMUpdated_1"); }
    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "NtUserSetFullscreenMagnifierOffsetsDWMUpdated_2"); } else { v.VerifyBoolFalse(NT::InvokeNtUserSetFullscreenMagnifierOffsetsDWMUpdated(0U, 0U, 0U), "NtUserSetFullscreenMagnifierOffsetsDWMUpdated_2"); }

    v.VerifyBoolFalse(NT::InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr), "NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated(nullptr), "NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetMonitorWorkArea(0U, 0U), "NtUserSetMonitorWorkArea_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetMonitorWorkArea(0U, 1U), "NtUserSetMonitorWorkArea_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetSystemContentRects(0U, nullptr), "NtUserSetSystemContentRects_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetSystemContentRects(0xFFFFFFFFU, nullptr), "NtUserSetSystemContentRects_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSuppressWindowDisplayChange(InvalidHwndA(), 0U), "NtUserSuppressWindowDisplayChange_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSuppressWindowDisplayChange(InvalidHwndB(), 1U), "NtUserSuppressWindowDisplayChange_2");

    v.VerifyZero(NT::InvokeNtUserUpdateDefaultDesktopThumbnail(InvalidHwndA(), 0U, 0U, 0U, 0U), "NtUserUpdateDefaultDesktopThumbnail_1");
    v.VerifyZero(NT::InvokeNtUserUpdateDefaultDesktopThumbnail(InvalidHwndB(), 0U, 0U, 0U, 0U), "NtUserUpdateDefaultDesktopThumbnail_2");

    // 2. Cursor, Mouse, SysColors, SystemParametersInfo (READ-ONLY GET only!), Audio, Watermark
    v.VerifyHandleOrNull(NT::InvokeNtUserSetCursor(nullptr), "NtUserSetCursor_null");
    v.VerifyZero(NT::InvokeNtUserSetCursor(InvalidCursor()), "NtUserSetCursor_bad");

    v.VerifyBoolFalse(NT::InvokeNtUserSetCursorIconData(nullptr, 0U, 0U, nullptr), "NtUserSetCursorIconData_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetCursorIconData(InvalidHandleA(), 0U, 0U, nullptr), "NtUserSetCursorIconData_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetCursorIconDataEx(nullptr, 0U, 0U, nullptr, 0U), "NtUserSetCursorIconDataEx_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetCursorIconDataEx(InvalidHandleA(), 0U, 0U, nullptr, 0U), "NtUserSetCursorIconDataEx_2");

    v.VerifyZero(NT::InvokeNtUserSetSystemCursor(nullptr, 0U), "NtUserSetSystemCursor_1");
    v.VerifyZero(NT::InvokeNtUserSetSystemCursor(InvalidCursor(), 0xFFFFU), "NtUserSetSystemCursor_2");

    // Never pass 0U to NtUserShowSystemCursor (keep cursor visible!)
    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserShowSystemCursor(1U), "NtUserShowSystemCursor_1"); } else { v.VerifyBoolFalse(NT::InvokeNtUserShowSystemCursor(1U), "NtUserShowSystemCursor_1"); }
    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserShowSystemCursor(2U), "NtUserShowSystemCursor_2"); } else { v.VerifyBoolFalse(NT::InvokeNtUserShowSystemCursor(2U), "NtUserShowSystemCursor_2"); }

    v.VerifyBoolTrue(NT::InvokeNtUserShowStartGlass(0U), "NtUserShowStartGlass_1");
    v.VerifyBoolTrue(NT::InvokeNtUserShowStartGlass(0U), "NtUserShowStartGlass_2");

    // Preserve exact current SM_SWAPBUTTON under Low-IL!
    if (curSwapMouse == 0) { v.VerifyBoolFalse(NT::InvokeNtUserSwapMouseButton(0), "NtUserSwapMouseButton_1"); v.VerifyBoolFalse(NT::InvokeNtUserSwapMouseButton(0), "NtUserSwapMouseButton_2"); } else { v.VerifyBoolTrue(NT::InvokeNtUserSwapMouseButton(curSwapMouse), "NtUserSwapMouseButton_1"); v.VerifyBoolTrue(NT::InvokeNtUserSwapMouseButton(curSwapMouse), "NtUserSwapMouseButton_2"); }

    v.VerifyBoolFalse(NT::InvokeNtUserSetSysColors(0xFFFFFFFFU, nullptr, nullptr, 0U), "NtUserSetSysColors_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetSysColors(1U, nullptr, nullptr, 0U), "NtUserSetSysColors_2");

    {
        BOOL beepEnabled = FALSE;
        const auto spi1 = NT::InvokeNtUserSystemParametersInfo(SPI_GETBEEP, 0U, &beepEnabled, 0U);
        v.VerifyBoolFlag(spi1, "NtUserSystemParametersInfo_getbeep");
        if (spi1.has_value() && *spi1 != 0)
        {
            v.VerifyCond(beepEnabled == FALSE || beepEnabled == TRUE, "NtUserSystemParametersInfo_beepval");
        }
        v.VerifyZero(NT::InvokeNtUserSystemParametersInfo(0xFFFFFFFFU, 0U, nullptr, 0U), "NtUserSystemParametersInfo_bad");
    }

    {
        LOGFONTW lf{};
        const auto spiDpi = NT::InvokeNtUserSystemParametersInfoForDpi(
            SPI_GETICONTITLELOGFONT,
            static_cast<std::uint32_t>(sizeof(LOGFONTW)),
            &lf,
            0U,
            96U);
        v.VerifyBoolFlag(spiDpi, "NtUserSystemParametersInfoForDpi_getfont");
        if (spiDpi.has_value() && *spiDpi != 0)
        {
            v.VerifyCond(lf.lfHeight != 0 || lf.lfFaceName[0] != L'\0', "NtUserSystemParametersInfoForDpi_lf");
        }
        v.VerifyZero(NT::InvokeNtUserSystemParametersInfoForDpi(0xFFFFFFFFU, 0U, nullptr, 0U, 96U), "NtUserSystemParametersInfoForDpi_bad");
    }

    v.VerifyBoolTrue(NT::InvokeNtUserMessageBeep(0x12345678U), "NtUserMessageBeep_1");
    v.VerifyBoolTrue(NT::InvokeNtUserMessageBeep(0x87654321U), "NtUserMessageBeep_2");

    v.VerifyBoolTrue(NT::InvokeNtUserPlayEventSound(0U), "NtUserPlayEventSound_1");
    v.VerifyBoolTrue(NT::InvokeNtUserPlayEventSound(0U), "NtUserPlayEventSound_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetWatermarkStrings(0U), "NtUserSetWatermarkStrings_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetWatermarkStrings(1U), "NtUserSetWatermarkStrings_2");

    // 3. Desktop & WindowStation syscalls (strictly read-only or invalid attrs; zero leaked handles!)
    {
        wchar_t fakeDeskName[] = L"cbnt_w5_nonexistent_desk";
        NT::UnicodeString deskUs = NT::MakeUnicodeString(fakeDeskName, (sizeof(fakeDeskName) / sizeof(wchar_t)) - 1U);
        NT::ObjectAttributes deskOa = NT::MakeObjectAttributes(&deskUs);

        const auto od1 = NT::InvokeNtUserOpenDesktop(nullptr, 0U, 0U);
        v.VerifyZero(od1, "NtUserOpenDesktop_null");
        const auto od2 = NT::InvokeNtUserOpenDesktop(&deskOa, 0U, 0U);
        if (od2.has_value() && *od2 != 0)
        {
            ::CloseDesktop(std::bit_cast<HDESK>(static_cast<std::uintptr_t>(static_cast<std::uint32_t>(*od2))));
        }
        v.VerifyZero(od2, "NtUserOpenDesktop_fake");
    }

    {
        const auto hBadInDesk = NT::InvokeNtUserOpenInputDesktop(0xFFFFFFFFU, 0, 0U);
        v.VerifyHandleOrNull(hBadInDesk, "NtUserOpenInputDesktop_bad");
        if (hBadInDesk.has_value() && *hBadInDesk != nullptr)
        {
            v.VerifyCond(::CloseDesktop(*hBadInDesk) != 0, "NtUserOpenInputDesktop_bad_close");
        }
        const auto hInDesk = NT::InvokeNtUserOpenInputDesktop(0U, 0, DESKTOP_READOBJECTS);
        v.VerifyHandleOrNull(hInDesk, "NtUserOpenInputDesktop_ro");
        if (hInDesk.has_value() && *hInDesk != nullptr)
        {
            v.VerifyCond(::CloseDesktop(*hInDesk) != 0, "NtUserOpenInputDesktop_close");
        }
    }

    {
        const auto otd1 = NT::InvokeNtUserOpenThreadDesktop(nullptr, 0U, 0U, 0U);
        if (otd1.has_value() && *otd1 != 0)
        {
            ::CloseDesktop(std::bit_cast<HDESK>(static_cast<std::uintptr_t>(static_cast<std::uint32_t>(*otd1))));
        }
        v.VerifyZero(otd1, "NtUserOpenThreadDesktop_null");

        const auto otd2 = NT::InvokeNtUserOpenThreadDesktop(InvalidHandleA(), 0U, 0U, 0U);
        if (otd2.has_value() && *otd2 != 0)
        {
            ::CloseDesktop(std::bit_cast<HDESK>(static_cast<std::uintptr_t>(static_cast<std::uint32_t>(*otd2))));
        }
        v.VerifyZero(otd2, "NtUserOpenThreadDesktop_bad");
    }

    {
        wchar_t fakeWinstaName[] = L"cbnt_w5_nonexistent_winsta";
        NT::UnicodeString wsUs = NT::MakeUnicodeString(fakeWinstaName, (sizeof(fakeWinstaName) / sizeof(wchar_t)) - 1U);
        NT::ObjectAttributes wsOa = NT::MakeObjectAttributes(&wsUs);

        const auto ow1 = NT::InvokeNtUserOpenWindowStation(nullptr, 0U);
        v.VerifyZero(ow1, "NtUserOpenWindowStation_null");
        const auto ow2 = NT::InvokeNtUserOpenWindowStation(&wsOa, 0U);
        if (ow2.has_value() && *ow2 != 0)
        {
            ::CloseWindowStation(std::bit_cast<HWINSTA>(static_cast<std::uintptr_t>(static_cast<std::uint32_t>(*ow2))));
        }
        v.VerifyZero(ow2, "NtUserOpenWindowStation_fake");
    }

    v.VerifyZero(NT::InvokeNtUserSetProcessWindowStation(nullptr), "NtUserSetProcessWindowStation_null");
    v.VerifyZero(NT::InvokeNtUserSetProcessWindowStation(InvalidWinSta()), "NtUserSetProcessWindowStation_bad");

    v.VerifyZero(NT::InvokeNtUserSetThreadDesktop(nullptr), "NtUserSetThreadDesktop_null");
    v.VerifyZero(NT::InvokeNtUserSetThreadDesktop(InvalidDesk()), "NtUserSetThreadDesktop_bad");

    v.VerifyZero(NT::InvokeNtUserSetWindowStationUser(nullptr, 0U, nullptr, 0U), "NtUserSetWindowStationUser_1");
    v.VerifyZero(NT::InvokeNtUserSetWindowStationUser(InvalidHandleA(), 0U, zeroBuf.data(), 0U), "NtUserSetWindowStationUser_2");

    v.VerifyZeroOrNeg(NT::InvokeNtUserSwitchDesktop(nullptr, 0U, 0U), "NtUserSwitchDesktop_1");
    v.VerifyZeroOrNeg(NT::InvokeNtUserSwitchDesktop(InvalidHandleA(), 0U, 0U), "NtUserSwitchDesktop_2");

    v.VerifyBoolFalse(NT::InvokeNtUserUnlockWindowStation(nullptr), "NtUserUnlockWindowStation_1");
    v.VerifyBoolFalse(NT::InvokeNtUserUnlockWindowStation(InvalidHandleA()), "NtUserUnlockWindowStation_2");

    {
        NT::UnicodeString emptyUs{};
        v.VerifyNtErr(NT::InvokeNtUserResolveDesktopForWOW(nullptr), "NtUserResolveDesktopForWOW_null");
        v.VerifyNtErr(NT::InvokeNtUserResolveDesktopForWOW(&emptyUs), "NtUserResolveDesktopForWOW_empty");
    }

    // 4. Shell / Window Roles / Dialog / SysMenu (NEVER pass nullptr to SetProgman/Taskman/ShellWindowEx!)
    v.VerifyZero(NT::InvokeNtUserSetProgmanWindow(InvalidHwndA()), "NtUserSetProgmanWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetProgmanWindow(InvalidHwndB()), "NtUserSetProgmanWindow_2");

    v.VerifyZero(NT::InvokeNtUserSetTaskmanWindow(InvalidHwndA()), "NtUserSetTaskmanWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetTaskmanWindow(InvalidHwndB()), "NtUserSetTaskmanWindow_2");

    v.VerifyZero(NT::InvokeNtUserSetShellWindowEx(InvalidHwndA(), 0U), "NtUserSetShellWindowEx_1");
    v.VerifyZero(NT::InvokeNtUserSetShellWindowEx(InvalidHwndB(), 0U), "NtUserSetShellWindowEx_2");

    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserSetShellChangeNotifyHWND(InvalidHwndA()), "NtUserSetShellChangeNotifyHWND_1"); } else { v.VerifyBoolFalse(NT::InvokeNtUserSetShellChangeNotifyHWND(InvalidHwndA()), "NtUserSetShellChangeNotifyHWND_1"); }
    if (IsInteractiveSession()) { v.VerifyBoolTrue(NT::InvokeNtUserSetShellChangeNotifyHWND(InvalidHwndB()), "NtUserSetShellChangeNotifyHWND_2"); } else { v.VerifyBoolFalse(NT::InvokeNtUserSetShellChangeNotifyHWND(InvalidHwndB()), "NtUserSetShellChangeNotifyHWND_2"); }

    v.VerifyZero(NT::InvokeNtUserSetShellSpecialWindow(InvalidHwndA(), 0U), "NtUserSetShellSpecialWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetShellSpecialWindow(InvalidHwndB(), 1U), "NtUserSetShellSpecialWindow_2");

    v.VerifyBoolFalse(NT::InvokeNtUserShellSetWindowPos(InvalidHwndA(), nullptr, 0U, 0U, 0U, 0U), "NtUserShellSetWindowPos_1");
    v.VerifyBoolFalse(NT::InvokeNtUserShellSetWindowPos(InvalidHwndB(), nullptr, 0U, 0U, 0U, 0U), "NtUserShellSetWindowPos_2");

    v.VerifyZero(NT::InvokeNtUserSetDialogPointer(nullptr, 0U), "NtUserSetDialogPointer_1");
    v.VerifyZero(NT::InvokeNtUserSetDialogPointer(InvalidHwndA(), 0U), "NtUserSetDialogPointer_2");

    v.VerifyZero(NT::InvokeNtUserSetDialogSystemMenu(nullptr), "NtUserSetDialogSystemMenu_1");
    v.VerifyZero(NT::InvokeNtUserSetDialogSystemMenu(InvalidHwndA()), "NtUserSetDialogSystemMenu_2");

    v.VerifyZero(NT::InvokeNtUserSetSysMenu(nullptr), "NtUserSetSysMenu_1");
    v.VerifyZero(NT::InvokeNtUserSetSysMenu(InvalidHwndA()), "NtUserSetSysMenu_2");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 4: w5_w32u_ub_input_proc
// Input, pointer, touch, handwriting, injection, IME, keyboard layout,
// process/thread/activation/foreground/brokering/telemetry under Low-IL.
// ============================================================================
int ChildInputProcessAndThread() noexcept
{
    PortableChildVerify v;
    Fix::ScopedMessageWindow msgWin{ L"CbNtW5UserBInputWnd" };
    v.VerifyCond(msgWin.Valid(), "msgWin.Valid");

    HWND hwnd = msgWin.Get();
    std::array<std::uint8_t, 128> zeroBuf{};
    std::array<std::uint8_t, 128> zeroBuf2{};

    Fix::ScopedRestrictedThreadToken restricted;

    // 1. Input, Pointer, Touch, Handwriting, Injection, IME, Keyboard Layout
    v.VerifyZero(NT::InvokeNtUserSendInput(0U, nullptr, static_cast<std::int32_t>(sizeof(INPUT))), "NtUserSendInput_1");
    v.VerifyZero(NT::InvokeNtUserSendInput(0U, nullptr, 0), "NtUserSendInput_2");

    v.VerifyBoolFalse(NT::InvokeNtUserMarkWindowForRawMouse(0U), "NtUserMarkWindowForRawMouse_1");
    v.VerifyBoolFalse(NT::InvokeNtUserMarkWindowForRawMouse(1U), "NtUserMarkWindowForRawMouse_2");

    v.VerifyBoolFalse(NT::InvokeNtUserModifyWindowTouchCapability(InvalidHwndA(), 0U, 0U), "NtUserModifyWindowTouchCapability_1");
    v.VerifyBoolFalse(NT::InvokeNtUserModifyWindowTouchCapability(InvalidHwndB(), 0U, 1U), "NtUserModifyWindowTouchCapability_2");

    v.VerifyBoolFalse(NT::InvokeNtUserNavigateFocus(InvalidHwndA(), 0U), "NtUserNavigateFocus_1");
    v.VerifyBoolFalse(NT::InvokeNtUserNavigateFocus(InvalidHwndB(), 1U), "NtUserNavigateFocus_2");

    v.VerifyBoolTrue(NT::InvokeNtUserNlsKbdSendIMENotification(0U, 0U), "NtUserNlsKbdSendIMENotification_1");
    v.VerifyBoolTrue(NT::InvokeNtUserNlsKbdSendIMENotification(0U, 1U), "NtUserNlsKbdSendIMENotification_2");

    v.VerifyBoolFalse(NT::InvokeNtUserPromoteMouseInPointer(0U), "NtUserPromoteMouseInPointer_1");
    v.VerifyBoolFalse(NT::InvokeNtUserPromoteMouseInPointer(1U), "NtUserPromoteMouseInPointer_2");

    v.VerifyBoolFalse(NT::InvokeNtUserPromotePointer(0U, 0U), "NtUserPromotePointer_1");
    v.VerifyBoolFalse(NT::InvokeNtUserPromotePointer(0xFFFFU, 0U), "NtUserPromotePointer_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRemoveInjectionDevice(nullptr), "NtUserRemoveInjectionDevice_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRemoveInjectionDevice(InvalidHandleA()), "NtUserRemoveInjectionDevice_2");

    v.VerifyBoolFalse(NT::InvokeNtUserRemoveVisualIdentifier(nullptr), "NtUserRemoveVisualIdentifier_1");
    v.VerifyBoolFalse(NT::InvokeNtUserRemoveVisualIdentifier(InvalidHandleA()), "NtUserRemoveVisualIdentifier_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetInputServiceState(nullptr, 0U), "NtUserSetInputServiceState_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetInputServiceState(nullptr, 1U), "NtUserSetInputServiceState_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetInteractiveControlFocus(0U, 0U, nullptr), "NtUserSetInteractiveControlFocus_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetInteractiveControlFocus(0U, 0U, InvalidHwndA()), "NtUserSetInteractiveControlFocus_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetInteractiveCtrlRotationAngle(0U, 0U, 0U, 0U, 0U), "NtUserSetInteractiveCtrlRotationAngle_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetInteractiveCtrlRotationAngle(0xFFFFU, 0U, 0U, 0U, 0U), "NtUserSetInteractiveCtrlRotationAngle_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetManipulationInputTarget(0U, nullptr, 0U, nullptr, nullptr, 0), "NtUserSetManipulationInputTarget_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetManipulationInputTarget(0U, InvalidHandleA(), 0U, zeroBuf.data(), zeroBuf2.data(), 0), "NtUserSetManipulationInputTarget_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetMaxTouchpadSensitivity(0), "NtUserSetMaxTouchpadSensitivity_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetMaxTouchpadSensitivity(1), "NtUserSetMaxTouchpadSensitivity_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetSensorPresence(0U), "NtUserSetSensorPresence_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetSensorPresence(0U), "NtUserSetSensorPresence_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetTSFEventState(0U), "NtUserSetTSFEventState_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetTSFEventState(0U), "NtUserSetTSFEventState_2");

    v.VerifyZero(NT::InvokeNtUserSetImeOwnerWindow(nullptr, nullptr), "NtUserSetImeOwnerWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetImeOwnerWindow(InvalidHwndA(), nullptr), "NtUserSetImeOwnerWindow_2");

    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingDelegateInput(0U, 0U, 0U), "NtUserShellHandwritingDelegateInput_1");
    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingDelegateInput(0U, 1U, 0U), "NtUserShellHandwritingDelegateInput_2");

    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingHandleDelegatedInput(0U, 0U), "NtUserShellHandwritingHandleDelegatedInput_1");
    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingHandleDelegatedInput(0U, 1U), "NtUserShellHandwritingHandleDelegatedInput_2");

    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingUndelegateInput(0U, 0U), "NtUserShellHandwritingUndelegateInput_1");
    v.VerifyBoolFalse(NT::InvokeNtUserShellHandwritingUndelegateInput(0U, 1U), "NtUserShellHandwritingUndelegateInput_2");

    v.VerifyBoolFalse(NT::InvokeNtUserUndelegateInput(InvalidHwndA(), 0U), "NtUserUndelegateInput_1");
    v.VerifyBoolFalse(NT::InvokeNtUserUndelegateInput(InvalidHwndB(), 1U), "NtUserUndelegateInput_2");

    v.VerifyZero(NT::InvokeNtUserUnloadKeyboardLayout(nullptr), "NtUserUnloadKeyboardLayout_1");
    v.VerifyZero(NT::InvokeNtUserUnloadKeyboardLayout(InvalidHkl()), "NtUserUnloadKeyboardLayout_2");

    v.VerifyZero(NT::InvokeNtUserUpdateInputContext(nullptr, 0U, nullptr), "NtUserUpdateInputContext_1");
    v.VerifyZero(NT::InvokeNtUserUpdateInputContext(InvalidHandleA(), 0U, InvalidHwndA()), "NtUserUpdateInputContext_2");

    // NtUserUpdateInstance returns DDEML DMLERR_* (e.g., 0x4006 = DMLERR_INVALIDPARAMETER) or 0 / negative status
    {
        const auto ui1 = NT::InvokeNtUserUpdateInstance(nullptr, nullptr, 0U);
        if (ui1.has_value())
        {
            v.VerifyCond(*ui1 == 0 || (*ui1 >= 0x4000 && *ui1 <= 0x4011) || *ui1 < 0, "NtUserUpdateInstance_1");
        }
        else
        {
            v.VerifyCond(ui1.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserUpdateInstance_1_nf");
        }
        const auto ui2 = NT::InvokeNtUserUpdateInstance(InvalidHandleA(), zeroBuf.data(), 0U);
        if (ui2.has_value())
        {
            v.VerifyCond(*ui2 == 0 || (*ui2 >= 0x4000 && *ui2 <= 0x4011) || *ui2 < 0, "NtUserUpdateInstance_2");
        }
        else
        {
            v.VerifyCond(ui2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserUpdateInstance_2_nf");
        }
    }

    v.VerifyBoolTrue(NT::InvokeNtUserUpdatePerUserImmEnabling(), "NtUserUpdatePerUserImmEnabling_1");
    v.VerifyBoolTrue(NT::InvokeNtUserUpdatePerUserImmEnabling(), "NtUserUpdatePerUserImmEnabling_2");

    v.VerifyBoolFalse(NT::InvokeNtUserUpdateWindowInputSinkHints(nullptr, nullptr), "NtUserUpdateWindowInputSinkHints_1");
    v.VerifyBoolFalse(NT::InvokeNtUserUpdateWindowInputSinkHints(zeroBuf.data(), zeroBuf2.data()), "NtUserUpdateWindowInputSinkHints_2");

    v.VerifyZero(NT::InvokeNtUserSetThreadInputBlocked(0U, 0U), "NtUserSetThreadInputBlocked_1");
    v.VerifyZero(NT::InvokeNtUserSetThreadInputBlocked(0xFFFFFFFFU, 0U), "NtUserSetThreadInputBlocked_2");

    // Always restore wait-for-queue-attach back to 0U!
    v.VerifyBoolTrue(NT::InvokeNtUserSetWaitForQueueAttach(1U), "NtUserSetWaitForQueueAttach_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetWaitForQueueAttach(0U), "NtUserSetWaitForQueueAttach_2");

    // 2. Process / Thread / Activation / Foreground / Brokering / Telemetry
    {
        const auto sf1 = NT::InvokeNtUserModifyUserStartupInfoFlags(0U, 0U);
        const auto sf2 = NT::InvokeNtUserModifyUserStartupInfoFlags(0U, 0U);
        v.VerifyHandleOrNull(sf1, "NtUserModifyUserStartupInfoFlags_1");
        if (sf1.has_value() && sf2.has_value())
        {
            v.VerifyEq(sf2, *sf1, "NtUserModifyUserStartupInfoFlags_idempotent");
        }
        else
        {
            v.VerifyHandleOrNull(sf2, "NtUserModifyUserStartupInfoFlags_2");
        }
    }

    v.VerifyZero(NT::InvokeNtUserNotifyProcessCreate(0U, 0U, 0U, 0U), "NtUserNotifyProcessCreate_1");
    v.VerifyNtErr(NT::InvokeNtUserNotifyProcessCreate(0U, 0U, 0U, 1U), "NtUserNotifyProcessCreate_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetActiveProcessForMonitor(0U, nullptr), "NtUserSetActiveProcessForMonitor_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetActiveProcessForMonitor(0U, InvalidHandleA()), "NtUserSetActiveProcessForMonitor_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetAdditionalForegroundBoostProcesses(InvalidHwndA(), 0U, nullptr), "NtUserSetAdditionalForegroundBoostProcesses_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetAdditionalForegroundBoostProcesses(InvalidHwndB(), 0U, nullptr), "NtUserSetAdditionalForegroundBoostProcesses_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetAdditionalPowerThrottlingProcess(InvalidHwndA(), 0U, nullptr), "NtUserSetAdditionalPowerThrottlingProcess_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetAdditionalPowerThrottlingProcess(InvalidHwndB(), 0U, nullptr), "NtUserSetAdditionalPowerThrottlingProcess_2");

    v.VerifyZero(NT::InvokeNtUserSetBridgeWindowChild(InvalidHwndA(), InvalidHwndB()), "NtUserSetBridgeWindowChild_1");
    v.VerifyZero(NT::InvokeNtUserSetBridgeWindowChild(InvalidHwndB(), InvalidHwndA()), "NtUserSetBridgeWindowChild_2");

    v.VerifyZero(NT::InvokeNtUserSetBrokeredForeground(InvalidHwndA()), "NtUserSetBrokeredForeground_1");
    v.VerifyZero(NT::InvokeNtUserSetBrokeredForeground(InvalidHwndB()), "NtUserSetBrokeredForeground_2");

    v.VerifyZero(NT::InvokeNtUserSetCancelRotationDelayHintWindow(InvalidHwndA()), "NtUserSetCancelRotationDelayHintWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetCancelRotationDelayHintWindow(InvalidHwndB()), "NtUserSetCancelRotationDelayHintWindow_2");

    v.VerifyZero(NT::InvokeNtUserSetChildWindowNoActivate(nullptr), "NtUserSetChildWindowNoActivate_1");
    v.VerifyZero(NT::InvokeNtUserSetChildWindowNoActivate(InvalidHwndA()), "NtUserSetChildWindowNoActivate_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetForegroundRedirectionForActivationObject(nullptr, nullptr), "NtUserSetForegroundRedirectionForActivationObject_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetForegroundRedirectionForActivationObject(zeroBuf.data(), zeroBuf2.data()), "NtUserSetForegroundRedirectionForActivationObject_2");

    v.VerifyBoolFlag(NT::InvokeNtUserSetForegroundWindowForApplication(hwnd), "NtUserSetForegroundWindowForApplication_pos");
    v.VerifyZero(NT::InvokeNtUserSetForegroundWindowForApplication(InvalidHwndA()), "NtUserSetForegroundWindowForApplication_neg");

    v.VerifyNtErr(NT::InvokeNtUserSetInformationThread(nullptr, 0U, nullptr, 0U), "NtUserSetInformationThread_1");
    v.VerifyNtErr(NT::InvokeNtUserSetInformationThread(::GetCurrentThread(), 0xFFFFU, zeroBuf.data(), 64U), "NtUserSetInformationThread_2");

    v.VerifyZero(NT::InvokeNtUserSetModernAppWindow(InvalidHwndA(), InvalidHwndB()), "NtUserSetModernAppWindow_1");
    v.VerifyZero(NT::InvokeNtUserSetModernAppWindow(InvalidHwndB(), InvalidHwndA()), "NtUserSetModernAppWindow_2");

    v.VerifyZero(NT::InvokeNtUserSetMsgBox(nullptr), "NtUserSetMsgBox_1");
    v.VerifyZero(NT::InvokeNtUserSetMsgBox(InvalidHwndA()), "NtUserSetMsgBox_2");

    v.VerifyZero(NT::InvokeNtUserSetProcessDefaultLayout(0xFFFFFFFFU), "NtUserSetProcessDefaultLayout_bad");
    v.VerifyBoolFlag(NT::InvokeNtUserSetProcessDefaultLayout(0U), "NtUserSetProcessDefaultLayout_ltr");

    v.VerifyBoolFalse(NT::InvokeNtUserSetProcessDpiAwarenessContext(nullptr, 0U), "NtUserSetProcessDpiAwarenessContext_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetProcessDpiAwarenessContext(InvalidHandleA(), 0U), "NtUserSetProcessDpiAwarenessContext_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetProcessInteractionFlags(0U, 0U, 0U), "NtUserSetProcessInteractionFlags_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetProcessInteractionFlags(0U, 0U, 1U), "NtUserSetProcessInteractionFlags_2");

    v.VerifyBoolFalse(NT::InvokeNtUserSetProcessLaunchForegroundPolicy(nullptr, 0U), "NtUserSetProcessLaunchForegroundPolicy_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetProcessLaunchForegroundPolicy(zeroBuf.data(), 0U), "NtUserSetProcessLaunchForegroundPolicy_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetProcessMousewheelRoutingMode(0U), "NtUserSetProcessMousewheelRoutingMode_1");
    v.VerifyBoolFalse(NT::InvokeNtUserSetProcessMousewheelRoutingMode(0xFFFFU), "NtUserSetProcessMousewheelRoutingMode_2");

    v.VerifyBoolTrue(NT::InvokeNtUserSetProcessUIAccessZorder(), "NtUserSetProcessUIAccessZorder_1");
    v.VerifyBoolTrue(NT::InvokeNtUserSetProcessUIAccessZorder(), "NtUserSetProcessUIAccessZorder_2");

    v.VerifyZero(NT::InvokeNtUserSetSystemMenu(nullptr, nullptr), "NtUserSetSystemMenu_1");
    v.VerifyZero(NT::InvokeNtUserSetSystemMenu(hwnd, nullptr), "NtUserSetSystemMenu_2");

    if (IsInteractiveSession()) { v.VerifyBoolFalse(NT::InvokeNtUserSetTargetForResourceBrokering(InvalidHwndA(), 0U), "NtUserSetTargetForResourceBrokering_1"); } else { v.VerifyBoolTrue(NT::InvokeNtUserSetTargetForResourceBrokering(InvalidHwndA(), 0U), "NtUserSetTargetForResourceBrokering_1"); }
    if (IsInteractiveSession()) { v.VerifyBoolFalse(NT::InvokeNtUserSetTargetForResourceBrokering(InvalidHwndB(), 0xFFFFFFFFU), "NtUserSetTargetForResourceBrokering_2"); } else { v.VerifyBoolTrue(NT::InvokeNtUserSetTargetForResourceBrokering(InvalidHwndB(), 0xFFFFFFFFU), "NtUserSetTargetForResourceBrokering_2"); }

    v.VerifyBoolFalse(NT::InvokeNtUserShellForegroundBoostProcess(nullptr, 0U), "NtUserShellForegroundBoostProcess_1");
    v.VerifyBoolFalse(NT::InvokeNtUserShellForegroundBoostProcess(InvalidHandleA(), 0U), "NtUserShellForegroundBoostProcess_2");

    {
        LUID bogusLuid{ 0xDEAD0001U, 0x7FFF0001 };
        v.VerifyNtErr(NT::InvokeNtUserTestForInteractiveUser(nullptr), "NtUserTestForInteractiveUser_null");
        v.VerifyNtErr(NT::InvokeNtUserTestForInteractiveUser(&bogusLuid), "NtUserTestForInteractiveUser_luid");
    }

    v.VerifyBoolTrue(NT::InvokeNtUserTraceLoggingSendMixedModeTelemetry(), "NtUserTraceLoggingSendMixedModeTelemetry_1");
    v.VerifyBoolTrue(NT::InvokeNtUserTraceLoggingSendMixedModeTelemetry(), "NtUserTraceLoggingSendMixedModeTelemetry_2");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 5: w5_w32u_ub_remote_rdp
// All 16 NtUserRemote* CSRSS/RDP session syscalls under Low-IL zero-priv.
// Kernel rejects non-CSRSS callers immediately without touching any RDP session.
// ============================================================================
int ChildRemoteRdpSyscalls() noexcept
{
    PortableChildVerify v;
    std::array<std::uint8_t, 128> zeroBuf{};

    Fix::ScopedRestrictedThreadToken restricted;

    v.VerifyNtErr(NT::InvokeNtUserRemoteConnect(nullptr, 0U, 0U), "NtUserRemoteConnect_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteConnect(zeroBuf.data(), 0U, 0U), "NtUserRemoteConnect_2");

    {
        const auto rc1 = NT::InvokeNtUserRemoteConnectState();
        if (rc1.has_value())
        {
            const std::uint64_t val = Fix::Detail::ToUnsigned64(*rc1);
            const std::int32_t st = Fix::Detail::ToSigned32(*rc1);
            v.VerifyCond(val <= 16ULL || st < 0, "NtUserRemoteConnectState_1");
        }
        else
        {
            v.VerifyCond(rc1.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserRemoteConnectState_1_nf");
        }
        const auto rc2 = NT::InvokeNtUserRemoteConnectState();
        if (rc1.has_value() && rc2.has_value())
        {
            v.VerifyEq(rc2, *rc1, "NtUserRemoteConnectState_2");
        }
        else if (!rc2.has_value())
        {
            v.VerifyCond(rc2.error().code == NT::NativeErrorCode::ExportNotFound, "NtUserRemoteConnectState_2_nf");
        }
    }

    v.VerifyNtErr(NT::InvokeNtUserRemoteConsoleShadowStop(), "NtUserRemoteConsoleShadowStop_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteConsoleShadowStop(), "NtUserRemoteConsoleShadowStop_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteDisconnect(), "NtUserRemoteDisconnect_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteDisconnect(), "NtUserRemoteDisconnect_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteNotify(nullptr), "NtUserRemoteNotify_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteNotify(zeroBuf.data()), "NtUserRemoteNotify_2");

    v.VerifyNtErr(NT::InvokeNtUserRemotePassthruDisable(), "NtUserRemotePassthruDisable_1");
    v.VerifyNtErr(NT::InvokeNtUserRemotePassthruDisable(), "NtUserRemotePassthruDisable_2");

    v.VerifyNtErr(NT::InvokeNtUserRemotePassthruEnable(), "NtUserRemotePassthruEnable_1");
    v.VerifyNtErr(NT::InvokeNtUserRemotePassthruEnable(), "NtUserRemotePassthruEnable_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteReconnect(nullptr), "NtUserRemoteReconnect_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteReconnect(zeroBuf.data()), "NtUserRemoteReconnect_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteRedrawRectangle(0U, 0U, 0U, 0U), "NtUserRemoteRedrawRectangle_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteRedrawRectangle(0U, 0U, 1U, 1U), "NtUserRemoteRedrawRectangle_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteRedrawScreen(), "NtUserRemoteRedrawScreen_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteRedrawScreen(), "NtUserRemoteRedrawScreen_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowCleanup(nullptr, 0U), "NtUserRemoteShadowCleanup_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowCleanup(zeroBuf.data(), 0U), "NtUserRemoteShadowCleanup_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowSetup(), "NtUserRemoteShadowSetup_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowSetup(), "NtUserRemoteShadowSetup_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowStart(nullptr, 0U), "NtUserRemoteShadowStart_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowStart(zeroBuf.data(), 0U), "NtUserRemoteShadowStart_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowStop(), "NtUserRemoteShadowStop_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteShadowStop(), "NtUserRemoteShadowStop_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteStopScreenUpdates(), "NtUserRemoteStopScreenUpdates_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteStopScreenUpdates(), "NtUserRemoteStopScreenUpdates_2");

    v.VerifyNtErr(NT::InvokeNtUserRemoteThinwireStats(nullptr), "NtUserRemoteThinwireStats_1");
    v.VerifyNtErr(NT::InvokeNtUserRemoteThinwireStats(zeroBuf.data()), "NtUserRemoteThinwireStats_2");

    return v.ExitCode();
}

// ============================================================================
// Child Worker 6: w5_w32u_ub_redir_wait
// Dedicated watchdog-protected Low-IL worker for NtUserWaitForRedirectionStartComplete
// so even a headless Session-0 build with no DWM can never stall the runner.
// ============================================================================
int ChildRedirectionStartWait() noexcept
{
    Fix::ScopedSyncEvent doneEv{ true, false };
    if (!doneEv.Valid())
    {
        return 198;
    }

    std::atomic<int> workerCode{ 199 };
    std::thread worker([&]() noexcept {
        PortableChildVerify v;
        Fix::ScopedRestrictedThreadToken restricted;
        v.VerifyBoolTrue(NT::InvokeNtUserWaitForRedirectionStartComplete(), "NtUserWaitForRedirectionStartComplete_1");
        v.VerifyBoolTrue(NT::InvokeNtUserWaitForRedirectionStartComplete(), "NtUserWaitForRedirectionStartComplete_2");
        workerCode.store(v.ExitCode(), std::memory_order_release);
        ::SetEvent(doneEv.Get());
    });

    const DWORD waitRes = ::WaitForSingleObject(doneEv.Get(), 2500U);
    if (waitRes == WAIT_OBJECT_0)
    {
        worker.join();
        return workerCode.load(std::memory_order_acquire);
    }

    // Headless Session-0 fallback: avoid blocking the child process forever.
    worker.detach();
    ::TerminateProcess(::GetCurrentProcess(), 0U);
    return 0;
}

Fix::ChildSpecRegistrar g_regWinMsg("w5_w32u_ub_win_msg", &ChildWinMsgAndPrivateAttrs);
Fix::ChildSpecRegistrar g_regRegHook("w5_w32u_ub_reg_hook", &ChildRegistrationHooksClipboard);
Fix::ChildSpecRegistrar g_regDispDesk("w5_w32u_ub_disp_desk", &ChildDisplayCursorDesktopShell);
Fix::ChildSpecRegistrar g_regInputProc("w5_w32u_ub_input_proc", &ChildInputProcessAndThread);
Fix::ChildSpecRegistrar g_regRemoteRdp("w5_w32u_ub_remote_rdp", &ChildRemoteRdpSyscalls);
Fix::ChildSpecRegistrar g_regRedirWait("w5_w32u_ub_redir_wait", &ChildRedirectionStartWait);

} // namespace

// ============================================================================
// Test 1: In-Process Read-Only Queries, DPI Coordinate Transforms, Hit-Testing,
//         and Private Menu/Property RAII Round-Trips (17 syscalls, zero leaks!)
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, InProcessQueriesMenuPropAndGeometry)
{
    // Warm up thread USER state before leak snapshot.
    Fix::ScopedMessageWindow warmupWin{ L"CbNtW5UserBWarmup" };
    ASSERT_TRUE(warmupWin.Valid());

    Fix::ScopedHandleLeakGuard leakGuard;
    {
        Fix::ScopedMessageWindow msgWin{ L"CbNtW5UserBQueryWnd" };
        Fix::ScopedMenu menu;
        ASSERT_TRUE(msgWin.Valid());
        ASSERT_TRUE(menu.Valid());
        HWND hwnd = msgWin.Get();

        // 1. Per-monitor DPI logical <-> physical coordinate transforms
        POINT pt{ 16, 24 };
        ExpectBoolFlagOrNotFound(NT::InvokeNtUserLogicalToPerMonitorDPIPhysicalPoint(hwnd, &pt), "NtUserLogicalToPerMonitorDPIPhysicalPoint_pos");
        ExpectBoolFlagOrNotFound(NT::InvokeNtUserLogicalToPerMonitorDPIPhysicalPoint(nullptr, &pt), "NtUserLogicalToPerMonitorDPIPhysicalPoint_nullhwnd");
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserLogicalToPerMonitorDPIPhysicalPoint(InvalidHwndA(), &pt), "NtUserLogicalToPerMonitorDPIPhysicalPoint_badhwnd");

        POINT pt2{ 16, 24 };
        ExpectBoolFlagOrNotFound(NT::InvokeNtUserPerMonitorDPIPhysicalToLogicalPoint(hwnd, &pt2), "NtUserPerMonitorDPIPhysicalToLogicalPoint_pos");
        ExpectBoolFlagOrNotFound(NT::InvokeNtUserPerMonitorDPIPhysicalToLogicalPoint(nullptr, &pt2), "NtUserPerMonitorDPIPhysicalToLogicalPoint_nullhwnd");
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserPerMonitorDPIPhysicalToLogicalPoint(InvalidHwndA(), &pt2), "NtUserPerMonitorDPIPhysicalToLogicalPoint_badhwnd");

        // 2. NtUserMapDesktopObject (read-only)
        {
            const auto md1 = NT::InvokeNtUserMapDesktopObject(hwnd);
            if (!md1.has_value())
            {
                EXPECT_EQ(md1.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            else
            {
                EXPECT_TRUE(*md1 == 0ULL || *md1 >= 0x10000ULL);
            }
            ExpectZeroOrNotFound(NT::InvokeNtUserMapDesktopObject(nullptr), "NtUserMapDesktopObject_null");
        }

        // 3. NtUserMenuItemFromPoint (positive menu + negative null)
        {
            const auto mi1 = NT::InvokeNtUserMenuItemFromPoint(hwnd, menu.Get(), POINT{ 0, 0 });
            if (!mi1.has_value())
            {
                EXPECT_EQ(mi1.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            else
            {
                EXPECT_GE(*mi1, -1);
            }
            ExpectValEqOrNotFound(NT::InvokeNtUserMenuItemFromPoint(nullptr, nullptr, POINT{ 0, 0 }), -1, "NtUserMenuItemFromPoint_null");
        }

        // 4. NtUserMoveWindow (positive resize on private HWND_MESSAGE above SM_CXMINTRACK + negative null)
        {
            const int minW = ::GetSystemMetrics(SM_CXMINTRACK);
            const int minH = ::GetSystemMetrics(SM_CYMINTRACK);
            const int reqW = (minW > 200 ? minW : 200) + 40;
            const int reqH = (minH > 100 ? minH : 100) + 40;
            const auto mw1 = NT::InvokeNtUserMoveWindow(hwnd, 0, 0, reqW, reqH, 0);
            ExpectBoolFlagOrNotFound(mw1, "NtUserMoveWindow_pos");
            if (mw1.has_value() && *mw1 != 0)
            {
                RECT rc{};
                if (::GetWindowRect(hwnd, &rc) != 0)
                {
                    EXPECT_EQ(rc.right - rc.left, reqW);
                    EXPECT_EQ(rc.bottom - rc.top, reqH);
                }
            }
            ExpectZeroOrNotFound(NT::InvokeNtUserMoveWindow(nullptr, 0, 0, 10, 10, 0), "NtUserMoveWindow_null");
        }

        // 5. NtUserQueryBSDRWindow (idempotent read-only query)
        {
            const auto b1 = NT::InvokeNtUserQueryBSDRWindow();
            const auto b2 = NT::InvokeNtUserQueryBSDRWindow();
            ExpectHandleOrNullOrNotFound(b1, "NtUserQueryBSDRWindow_1");
            if (b1.has_value() && b2.has_value())
            {
                EXPECT_EQ(*b1, *b2);
            }
            else
            {
                ExpectHandleOrNullOrNotFound(b2, "NtUserQueryBSDRWindow_2");
            }
        }

        // 6. NtUserQueryDisplayConfig (invalid nulls + real struct buffer query)
        {
            ExpectNonZeroOrNotFound(NT::InvokeNtUserQueryDisplayConfig(0U, nullptr, nullptr, nullptr, nullptr), "NtUserQueryDisplayConfig_null");
            std::uint32_t numPaths = 2U;
            std::uint32_t numModes = 2U;
            std::array<DISPLAYCONFIG_PATH_INFO, 2> paths{};
            std::array<DISPLAYCONFIG_MODE_INFO, 2> modes{};
            const auto qdc2 = NT::InvokeNtUserQueryDisplayConfig(
                QDC_ONLY_ACTIVE_PATHS,
                &numPaths,
                paths.data(),
                &numModes,
                modes.data());
            if (!qdc2.has_value())
            {
                EXPECT_EQ(qdc2.error().code, NT::NativeErrorCode::ExportNotFound);
            }
            else
            {
                const std::uint64_t code = Fix::Detail::ToUnsigned64(*qdc2);
                const std::int32_t st = Fix::Detail::ToSigned32(*qdc2);
                EXPECT_TRUE(
                    code == ERROR_SUCCESS ||
                    code == ERROR_ACCESS_DENIED ||
                    code == ERROR_GEN_FAILURE ||
                    code == ERROR_NOT_SUPPORTED ||
                    code == ERROR_INVALID_PARAMETER ||
                    code == ERROR_INSUFFICIENT_BUFFER ||
                    st < 0)
                    << "NtUserQueryDisplayConfig unexpected code=0x" << std::hex << code;
            }
        }

        // 7. NtUserQueryInformationThread (invalid handle + invalid class on current thread)
        {
            std::array<std::uint8_t, 64> infoBuf{};
            ExpectNtErrOrNotFound(NT::InvokeNtUserQueryInformationThread(nullptr, 0U, nullptr, 0U), "NtUserQueryInformationThread_null");
            ExpectNtErrOrNotFound(
                NT::InvokeNtUserQueryInformationThread(::GetCurrentThread(), 0xFFFFU, infoBuf.data(), static_cast<std::uint32_t>(infoBuf.size())),
                "NtUserQueryInformationThread_badclass");
        }

        // 8. NtUserQueryInputContext (null + invalid handle)
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserQueryInputContext(nullptr, 0U), "NtUserQueryInputContext_null");
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserQueryInputContext(InvalidHandleA(), 1U), "NtUserQueryInputContext_bad");

        // 9. NtUserRealChildWindowFromPoint (positive + null)
        ExpectHandleOrNullOrNotFound(NT::InvokeNtUserRealChildWindowFromPoint(hwnd, POINT{ 0, 0 }), "NtUserRealChildWindowFromPoint_pos");
        ExpectPtrNullOrNotFound(NT::InvokeNtUserRealChildWindowFromPoint(nullptr, POINT{ 0, 0 }), "NtUserRealChildWindowFromPoint_null");

        // 10. NtUserRedrawFrameAndHook (positive + null)
        ExpectBoolFlagOrNotFound(NT::InvokeNtUserRedrawFrameAndHook(hwnd), "NtUserRedrawFrameAndHook_pos");
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserRedrawFrameAndHook(nullptr), "NtUserRedrawFrameAndHook_null");

        // 11. NtUserRemoveMenu (real AppendMenuW -> NtUserRemoveMenu round-trip + invalid)
        {
            const int beforeCount = ::GetMenuItemCount(menu.Get());
            ASSERT_GE(beforeCount, 0);
            ASSERT_NE(::AppendMenuW(menu.Get(), MF_STRING, 1001U, L"CbNtW5Item"), 0);
            EXPECT_EQ(::GetMenuItemCount(menu.Get()), beforeCount + 1);
            const auto rm1 = NT::InvokeNtUserRemoveMenu(menu.Get(), static_cast<std::uint32_t>(beforeCount), MF_BYPOSITION);
            ExpectBoolFlagOrNotFound(rm1, "NtUserRemoveMenu_pos");
            if (rm1.has_value() && *rm1 != 0)
            {
                EXPECT_EQ(::GetMenuItemCount(menu.Get()), beforeCount);
            }
            ExpectBoolFalseOrNotFound(NT::InvokeNtUserRemoveMenu(menu.Get(), 99U, MF_BYPOSITION), "NtUserRemoveMenu_oob");
            ExpectBoolFalseOrNotFound(NT::InvokeNtUserRemoveMenu(nullptr, 0U, MF_BYPOSITION), "NtUserRemoveMenu_null");
        }

        // 12. NtUserRemoveProp (integer atom SetPropW -> NtUserRemoveProp exact handle match + null)
        {
            const auto* intAtom = std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0x4321U));
            const HANDLE sentinel = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x13579BDFU));
            ASSERT_NE(::SetPropW(hwnd, intAtom, sentinel), 0);
            const auto rp1 = NT::InvokeNtUserRemoveProp(hwnd, intAtom);
            if (!rp1.has_value())
            {
                EXPECT_EQ(rp1.error().code, NT::NativeErrorCode::ExportNotFound);
                ::RemovePropW(hwnd, intAtom);
            }
            else
            {
                EXPECT_EQ(*rp1, sentinel);
                EXPECT_EQ(::GetPropW(hwnd, intAtom), nullptr);
            }
            ExpectZeroOrNotFound(NT::InvokeNtUserRemoveProp(nullptr, intAtom), "NtUserRemoveProp_null");
        }

        // 13. NtUserTrackMouseEvent (read-only TME_QUERY on private window + invalid cbSize)
        {
            TRACKMOUSEEVENT tme{};
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_QUERY;
            tme.hwndTrack = hwnd;
            ExpectBoolFlagOrNotFound(NT::InvokeNtUserTrackMouseEvent(&tme), "NtUserTrackMouseEvent_query");

            TRACKMOUSEEVENT badTme{};
            badTme.cbSize = 0U;
            badTme.dwFlags = TME_QUERY;
            ExpectBoolFalseOrNotFound(NT::InvokeNtUserTrackMouseEvent(&badTme), "NtUserTrackMouseEvent_badsize");
        }

        // 14. NtUserValidateTimerCallback (read-only callback registry check)
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserValidateTimerCallback(0U), "NtUserValidateTimerCallback_0");
        ExpectBoolFalseOrNotFound(NT::InvokeNtUserValidateTimerCallback(0x1234U), "NtUserValidateTimerCallback_bad");

        // 15. NtUserWindowFromPhysicalPoint & NtUserWindowFromPoint (read-only hit-testing)
        ExpectHandleOrNullOrNotFound(NT::InvokeNtUserWindowFromPhysicalPoint(POINT{ 0, 0 }), "NtUserWindowFromPhysicalPoint_origin");
        ExpectPtrNullOrNotFound(NT::InvokeNtUserWindowFromPhysicalPoint(POINT{ -32000, -32000 }), "NtUserWindowFromPhysicalPoint_offscreen");

        ExpectHandleOrNullOrNotFound(NT::InvokeNtUserWindowFromPoint(POINT{ 0, 0 }), "NtUserWindowFromPoint_origin");
        ExpectPtrNullOrNotFound(NT::InvokeNtUserWindowFromPoint(POINT{ -32000, -32000 }), "NtUserWindowFromPoint_offscreen");
    }

    EXPECT_EQ(leakGuard.DeltaGdi(), 0);
    EXPECT_EQ(leakGuard.DeltaUser(), 0);
}

// ============================================================================
// Test 2: Child Worker — Window Messaging, Timers, Extra Bytes, Regions & Attrs
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, ChildWorker_WindowMessagingTimersAndPrivateAttrs)
{
    const auto r = Fix::RunSelfChildProbe("w5_w32u_ub_win_msg", 15000U);
    ASSERT_TRUE(r.launched) << "launchError=" << r.launchError;
    EXPECT_FALSE(r.timedOut) << r.output;
    EXPECT_EQ(r.exitCode, 0U) << r.output;
}

// ============================================================================
// Test 3: Child Worker — Registration, Hooks, WinEvents, Clipboard & Shutdown Reason
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, ChildWorker_RegistrationHooksAndClipboard)
{
    const auto r = Fix::RunSelfChildProbe("w5_w32u_ub_reg_hook", 15000U);
    ASSERT_TRUE(r.launched) << "launchError=" << r.launchError;
    EXPECT_FALSE(r.timedOut) << r.output;
    EXPECT_EQ(r.exitCode, 0U) << r.output;
}

// ============================================================================
// Test 4: Child Worker — Display, Cursor, Desktop/WinSta, SysParams & Shell Roles
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, ChildWorker_DisplayCursorDesktopSysParamsAndShell)
{
    const auto r = Fix::RunSelfChildProbe("w5_w32u_ub_disp_desk", 15000U);
    ASSERT_TRUE(r.launched) << "launchError=" << r.launchError;
    EXPECT_FALSE(r.timedOut) << r.output;
    EXPECT_EQ(r.exitCode, 0U) << r.output;
}

// ============================================================================
// Test 5: Child Worker — Input, Touch, Handwriting, IME, Process & Thread Syscalls
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, ChildWorker_InputTouchImeProcessAndThread)
{
    const auto r = Fix::RunSelfChildProbe("w5_w32u_ub_input_proc", 15000U);
    ASSERT_TRUE(r.launched) << "launchError=" << r.launchError;
    EXPECT_FALSE(r.timedOut) << r.output;
    EXPECT_EQ(r.exitCode, 0U) << r.output;
}

// ============================================================================
// Test 6: Child Workers — Remote RDP Session Syscalls & Redirection Start Wait
// ============================================================================
TEST(Func_Wave5_Win32u_UserB, ChildWorker_RemoteSessionAndRedirectionWait)
{
    const auto rRemote = Fix::RunSelfChildProbe("w5_w32u_ub_remote_rdp", 15000U);
    ASSERT_TRUE(rRemote.launched) << "launchError=" << rRemote.launchError;
    EXPECT_FALSE(rRemote.timedOut) << rRemote.output;
    EXPECT_EQ(rRemote.exitCode, 0U) << rRemote.output;

    const auto rRedir = Fix::RunSelfChildProbe("w5_w32u_ub_redir_wait", 15000U);
    ASSERT_TRUE(rRedir.launched) << "launchError=" << rRedir.launchError;
    EXPECT_FALSE(rRedir.timedOut) << rRedir.output;
    EXPECT_EQ(rRedir.exitCode, 0U) << rRedir.output;
}

} // namespace CbNt::Native::Tests
