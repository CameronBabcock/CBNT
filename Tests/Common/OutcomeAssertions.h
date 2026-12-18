#pragma once

/// @file OutcomeAssertions.h
/// @brief Strictly falsifiable C++23 outcome-verification helpers for CBNT functional tests
///        and isolated --child-exec subprocess workers.
///
/// Every non-void Windows API invocation must verify an actual return value, output buffer,
/// or Win32/NTSTATUS/HRESULT error code rather than bare `EXPECT_TRUE(res.has_value())` or
/// discarding the result via `static_cast<void>(...)`.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <bit>
#include <cstdint>
#include <cstdio>
#include <expected>
#include <initializer_list>
#include <type_traits>

namespace CbNt::Testing
{
    namespace Detail
    {
        template <typename T>
        [[nodiscard]] inline std::uint64_t ToAuditBits(const T& val) noexcept
        {
            if constexpr (std::is_pointer_v<T>)
            {
                return static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(val));
            }
            else if constexpr (std::is_enum_v<T>)
            {
                return static_cast<std::uint64_t>(static_cast<std::underlying_type_t<T>>(val));
            }
            else if constexpr (std::is_same_v<T, bool>)
            {
                return val ? 1ULL : 0ULL;
            }
            else if constexpr (std::is_floating_point_v<T>)
            {
                if constexpr (sizeof(T) == sizeof(std::uint32_t))
                {
                    return static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(val));
                }
                else
                {
                    return std::bit_cast<std::uint64_t>(val);
                }
            }
            else if constexpr (std::is_integral_v<T>)
            {
                if constexpr (std::is_signed_v<T>)
                {
                    return static_cast<std::uint64_t>(static_cast<std::int64_t>(val));
                }
                else
                {
                    return static_cast<std::uint64_t>(val);
                }
            }
            else
            {
                return 0ULL;
            }
        }

        template <typename T>
        [[nodiscard]] inline std::int32_t ToSigned32(const T& val) noexcept
        {
            if constexpr (std::is_enum_v<T>)
            {
                return static_cast<std::int32_t>(static_cast<std::underlying_type_t<T>>(val));
            }
            else if constexpr (std::is_pointer_v<T>)
            {
                return static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(val));
            }
            else
            {
                return static_cast<std::int32_t>(val);
            }
        }

        template <typename T>
        [[nodiscard]] inline std::uint64_t ToUnsigned64(const T& val) noexcept
        {
            return ToAuditBits(val);
        }

        template <typename T>
        [[nodiscard]] constexpr std::uint64_t MaxRepresentableUnsigned64() noexcept
        {
            if constexpr (std::is_pointer_v<T> || std::is_unsigned_v<T>)
            {
                if constexpr (sizeof(T) == 1U) { return 0xFFULL; }
                else if constexpr (sizeof(T) == 2U) { return 0xFFFFULL; }
                else if constexpr (sizeof(T) == 4U) { return 0xFFFFFFFFULL; }
                else { return 0xFFFFFFFFFFFFFFFFULL; }
            }
            else if constexpr (std::is_enum_v<T>)
            {
                return MaxRepresentableUnsigned64<std::underlying_type_t<T>>();
            }
            else
            {
                return 0xFFFFFFFFFFFFFFFFULL;
            }
        }

        template <typename ErrT>
        [[nodiscard]] inline bool IsExportNotFoundError(const ErrT& err) noexcept
        {
            if constexpr (requires { err.code; })
            {
                return err.code == decltype(err.code)::ExportNotFound;
            }
            else if constexpr (requires { ErrT::ExportNotFound; })
            {
                return err == ErrT::ExportNotFound;
            }
            else
            {
                return false;
            }
        }
    } // namespace Detail

    template <typename ErrT>
    inline void ExpectVoidOk(const std::expected<void, ErrT>& res, const char* label = "")
    {
        EXPECT_TRUE(res.has_value()) << label;
    }

    /// @brief Strictly for Windows void-returning APIs whose generated SDK header models raw scratch RAX/EAX.
    ///        Callers must assert the mutated output struct/buffer/side-effect adjacent to this call.
    template <typename T, typename ErrT>
    inline void ExpectVoidAbiCall(const std::expected<T, ErrT>& res, const char* label = "")
    {
        EXPECT_TRUE(res.has_value()) << label;
    }

    template <typename T, typename ErrT>
    inline void ExpectNtOk(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::int32_t st = Detail::ToSigned32(*res);
            EXPECT_GE(st, 0) << label << " NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectNtErr(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::int32_t st = Detail::ToSigned32(*res);
            EXPECT_LT(st, 0) << label << " expected negative NTSTATUS, got 0x" << std::hex << static_cast<std::uint32_t>(st);
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectNtIn(
        const std::expected<T, ErrT>& res,
        std::initializer_list<std::int32_t> allowed,
        const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::int32_t st = Detail::ToSigned32(*res);
            bool matched = false;
            for (const std::int32_t code : allowed)
            {
                if (st == code)
                {
                    matched = true;
                    break;
                }
            }
            EXPECT_TRUE(matched) << label << " unexpected NTSTATUS=0x" << std::hex << static_cast<std::uint32_t>(st);
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectHrOk(const std::expected<T, ErrT>& res, const char* label = "")
    {
        ExpectNtOk(res, label);
    }

    template <typename T, typename ErrT>
    inline void ExpectHrErr(const std::expected<T, ErrT>& res, const char* label = "")
    {
        ExpectNtErr(res, label);
    }

    template <typename T, typename ErrT>
    inline void ExpectHrIn(
        const std::expected<T, ErrT>& res,
        std::initializer_list<std::int32_t> allowed,
        const char* label = "")
    {
        ExpectNtIn(res, allowed, label);
    }

    template <typename T, typename ErrT>
    inline void ExpectStatusZeroOrNeg(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::int32_t st = Detail::ToSigned32(*res);
            EXPECT_TRUE(st == 0 || st < 0) << label << " expected 0 or negative NTSTATUS/HRESULT, got 0x" << std::hex << static_cast<std::uint32_t>(st);
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectWin32Ok(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_EQ(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectWin32Err(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_NE(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectBoolTrue(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_NE(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectBoolFalse(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_EQ(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectBoolFlag(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            EXPECT_TRUE(v == 0ULL || v == 1ULL) << label << " non-boolean value=0x" << std::hex << v;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectLowByteTrue(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_NE(Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectLowByteFalse(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_EQ(Detail::ToUnsigned64(*res) & 0xFFULL, 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectLowByteBoolFlag(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::uint64_t b = Detail::ToUnsigned64(*res) & 0xFFULL;
            EXPECT_TRUE(b == 0ULL || b == 1ULL) << label << " non-boolean AL=0x" << std::hex << b;
        }
    }

    template <typename T, typename ErrT, typename U>
    inline void ExpectValEq(const std::expected<T, ErrT>& res, const U& expected, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_EQ(Detail::ToUnsigned64(*res), Detail::ToUnsigned64(expected)) << label;
        }
    }

    template <typename T, typename ErrT, typename U>
    inline void ExpectValNe(const std::expected<T, ErrT>& res, const U& unexpected, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        const std::uint64_t unexpBits = Detail::ToUnsigned64(unexpected);
        if constexpr ((std::is_unsigned_v<T> || std::is_pointer_v<T>) && sizeof(T) < sizeof(std::uint64_t))
        {
            EXPECT_LE(unexpBits, Detail::MaxRepresentableUnsigned64<T>())
                << label << " tautological ExpectValNe sentinel exceeds return type bit-width";
        }
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_NE(Detail::ToUnsigned64(*res), unexpBits) << label;
        }
    }

    template <std::uint64_t Unexpected, typename T, typename ErrT>
    inline void ExpectValNeConst(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        static_assert(
            !((std::is_unsigned_v<T> || std::is_pointer_v<T>) && sizeof(T) < sizeof(std::uint64_t)
                && Unexpected > Detail::MaxRepresentableUnsigned64<T>()),
            "Tautological ExpectValNeConst sentinel exceeds return type bit-width");
        ExpectValNe(res, Unexpected, label);
    }

    template <typename T, typename ErrT>
    inline void ExpectValIn(
        const std::expected<T, ErrT>& res,
        std::initializer_list<std::uint64_t> allowed,
        const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            bool matched = false;
            for (const std::uint64_t cand : allowed)
            {
                if (v == cand)
                {
                    matched = true;
                    break;
                }
            }
            EXPECT_TRUE(matched) << label << " unexpected value=0x" << std::hex << v;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectPtrNonNull(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_NE(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectPtrNull(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            EXPECT_EQ(Detail::ToUnsigned64(*res), 0ULL) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectNonZeroOrLastError(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        EXPECT_TRUE(res.has_value()) << label;
        if (res.has_value())
        {
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            const DWORD gle = ::GetLastError();
            EXPECT_TRUE(v != 0ULL || gle != 0U) << label << " returned 0 with GetLastError()==0";
        }
    }

    /// @brief Clears thread last-error immediately before invoking `fn` so stale GLE cannot mask a 0 return.
    template <typename Fn>
    inline void ExpectCallNonZeroOrLastError(Fn&& fn, const char* label = "")
    {
        ::SetLastError(0U);
        ExpectNonZeroOrLastError(fn(), label);
    }

    template <typename T, typename ErrT>
    inline void ExpectNt26340OrErr(const std::expected<T, ErrT>& res, const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        if (res.has_value())
        {
            const std::int32_t st = Detail::ToSigned32(*res);
            EXPECT_LT(st, 0) << label << " expected negative NTSTATUS on Build 26340+, got 0x" << std::hex << static_cast<std::uint32_t>(st);
        }
        else
        {
            EXPECT_TRUE(Detail::IsExportNotFoundError(res.error())) << label;
        }
    }

    template <typename T, typename ErrT>
    inline void ExpectNt26340OrIn(
        const std::expected<T, ErrT>& res,
        std::initializer_list<std::int32_t> allowed,
        const char* label = "")
    {
        static_assert(!std::is_void_v<T>, "Use ExpectVoidOk for void results");
        if (res.has_value())
        {
            ExpectNtIn(res, allowed, label);
        }
        else
        {
            EXPECT_TRUE(Detail::IsExportNotFoundError(res.error())) << label;
        }
    }

    /// @brief Lightweight verifier for isolated `--child-exec` subprocess workers.
    ///        Records every verified API outcome and fails the child exit code on any mismatch.
    class ChildOutcomeTracker final
    {
    public:
        template <typename ErrT>
        void VerifyVoid(const std::expected<void, ErrT>& res, const char* label) noexcept
        {
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
            }
        }

        template <typename T, typename ErrT>
        void VerifyVoidAbiCall(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
            }
        }

        template <typename T, typename ErrT>
        void VerifyNtOk(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::int32_t st = Detail::ToSigned32(*res);
            if (st < 0)
            {
                Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "expected_nt_ok");
            }
        }

        template <typename T, typename ErrT>
        void VerifyNtErr(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::int32_t st = Detail::ToSigned32(*res);
            if (st >= 0)
            {
                Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "expected_nt_err");
            }
        }

        template <typename T, typename ErrT>
        void VerifyNtIn(
            const std::expected<T, ErrT>& res,
            std::initializer_list<std::int32_t> allowed,
            const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::int32_t st = Detail::ToSigned32(*res);
            for (const std::int32_t code : allowed)
            {
                if (st == code)
                {
                    return;
                }
            }
            Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "unexpected_nt_status");
        }

        template <typename T, typename ErrT>
        void VerifyHrOk(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyNtOk(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyHrErr(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyNtErr(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyHrIn(
            const std::expected<T, ErrT>& res,
            std::initializer_list<std::int32_t> allowed,
            const char* label) noexcept
        {
            VerifyNtIn(res, allowed, label);
        }

        template <typename T, typename ErrT>
        void VerifyStatusZeroOrNeg(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::int32_t st = Detail::ToSigned32(*res);
            if (st != 0 && st >= 0)
            {
                Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "expected_status_zero_or_neg");
            }
        }

        template <typename T, typename ErrT>
        void VerifyWin32Ok(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            if (v != 0ULL)
            {
                Fail(label, v, "expected_win32_ok");
            }
        }

        template <typename T, typename ErrT>
        void VerifyWin32Err(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            if (v == 0ULL)
            {
                Fail(label, v, "expected_win32_err");
            }
        }

        template <typename T, typename ErrT>
        void VerifyBoolTrue(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyWin32Err(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyBoolFalse(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyWin32Ok(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyBoolFlag(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            if (v != 0ULL && v != 1ULL)
            {
                Fail(label, v, "expected_bool_0_or_1");
            }
        }

        template <typename T, typename ErrT>
        void VerifyLowByteTrue(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            if ((Detail::ToUnsigned64(*res) & 0xFFULL) == 0ULL)
            {
                Fail(label, Detail::ToUnsigned64(*res), "expected_lowbyte_true");
            }
        }

        template <typename T, typename ErrT>
        void VerifyLowByteFalse(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            if ((Detail::ToUnsigned64(*res) & 0xFFULL) != 0ULL)
            {
                Fail(label, Detail::ToUnsigned64(*res), "expected_lowbyte_false");
            }
        }

        template <typename T, typename ErrT>
        void VerifyLowByteBoolFlag(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t b = Detail::ToUnsigned64(*res) & 0xFFULL;
            if (b != 0ULL && b != 1ULL)
            {
                Fail(label, b, "expected_lowbyte_bool_flag");
            }
        }

        template <typename T, typename ErrT, typename U>
        void VerifyEq(const std::expected<T, ErrT>& res, const U& expected, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            if (v != Detail::ToUnsigned64(expected))
            {
                Fail(label, v, "expected_eq");
            }
        }

        template <typename T, typename ErrT, typename U>
        void VerifyNe(const std::expected<T, ErrT>& res, const U& unexpected, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            const std::uint64_t unexpBits = Detail::ToUnsigned64(unexpected);
            if constexpr ((std::is_unsigned_v<T> || std::is_pointer_v<T>) && sizeof(T) < sizeof(std::uint64_t))
            {
                if (unexpBits > Detail::MaxRepresentableUnsigned64<T>())
                {
                    Fail(label, unexpBits, "tautological_sentinel_exceeds_type_width");
                    return;
                }
            }
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            if (v == unexpBits)
            {
                Fail(label, v, "expected_ne");
            }
        }

        template <std::uint64_t Unexpected, typename T, typename ErrT>
        void VerifyNeConst(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            static_assert(
                !((std::is_unsigned_v<T> || std::is_pointer_v<T>) && sizeof(T) < sizeof(std::uint64_t)
                    && Unexpected > Detail::MaxRepresentableUnsigned64<T>()),
                "Tautological VerifyNeConst sentinel exceeds return type bit-width");
            VerifyNe(res, Unexpected, label);
        }

        template <typename T, typename ErrT>
        void VerifyValIn(
            const std::expected<T, ErrT>& res,
            std::initializer_list<std::uint64_t> allowed,
            const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            for (const std::uint64_t cand : allowed)
            {
                if (v == cand)
                {
                    return;
                }
            }
            Fail(label, v, "unexpected_value");
        }

        template <typename T, typename ErrT>
        void VerifyNonNull(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyWin32Err(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyNull(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            VerifyWin32Ok(res, label);
        }

        template <typename T, typename ErrT>
        void VerifyNonZeroOrLastError(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (!res.has_value())
            {
                Fail(label, 0ULL, "missing_value");
                return;
            }
            const std::uint64_t v = Detail::ToUnsigned64(*res);
            const DWORD gle = ::GetLastError();
            if (v == 0ULL && gle == 0U)
            {
                Fail(label, 0ULL, "zero_with_gle_0");
            }
        }

        template <typename Fn>
        void VerifyCallNonZeroOrLastError(Fn&& fn, const char* label) noexcept
        {
            ::SetLastError(0U);
            VerifyNonZeroOrLastError(fn(), label);
        }

        void VerifyCond(bool cond, const char* label) noexcept
        {
            ++m_checked;
            if (!cond)
            {
                Fail(label, 0ULL, "cond_false");
            }
        }

        template <typename T, typename ErrT>
        void VerifyNt26340OrErr(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (res.has_value())
            {
                const std::int32_t st = Detail::ToSigned32(*res);
                if (st >= 0)
                {
                    Fail(label, static_cast<std::uint64_t>(static_cast<std::uint32_t>(st)), "expected_nt_err_26340");
                }
            }
            else if (!Detail::IsExportNotFoundError(res.error()))
            {
                Fail(label, 0ULL, "expected_export_not_found");
            }
        }

        template <typename T, typename ErrT>
        void Verify26340BoolOrNotFound(const std::expected<T, ErrT>& res, const char* label) noexcept
        {
            static_assert(!std::is_void_v<T>);
            ++m_checked;
            if (res.has_value())
            {
                const std::uint64_t v = Detail::ToUnsigned64(*res);
                if (v != 0ULL && v != 1ULL)
                {
                    Fail(label, v, "expected_bool_26340");
                }
            }
            else if (!Detail::IsExportNotFoundError(res.error()))
            {
                Fail(label, 0ULL, "expected_export_not_found");
            }
        }

        [[nodiscard]] std::uint32_t CheckedCount() const noexcept
        {
            return m_checked;
        }

        [[nodiscard]] std::uint32_t FailCount() const noexcept
        {
            return m_failed;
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
            std::fprintf(stderr, "[ChildOutcomeFail] %s (%s) got=0x%llx gle=%lu\n",
                label != nullptr ? label : "?",
                kind,
                static_cast<unsigned long long>(got),
                static_cast<unsigned long>(::GetLastError()));
        }

        std::uint32_t m_checked{ 0U };
        std::uint32_t m_failed{ 0U };
    };
} // namespace CbNt::Testing
