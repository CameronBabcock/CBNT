#pragma once

/// @file IntegerTextChecks.h
/// @brief Compare integer conversion exports against independently formatted digits.

#include <gtest/gtest.h>
#include <array>
#include <cerrno>
#include <charconv>
#include <cstdint>
#include <limits>
#include <system_error>
#include <type_traits>

namespace CbNt::Testing::IntegerText
{
template <typename Integer, typename Write>
void VisitInputs(Write&& write)
{
    // The legacy converters have no size argument. Every call below uses
    // storage for the entire binary expansion plus two guard elements.
    ASSERT_NO_FATAL_FAILURE(write(static_cast<Integer>(0), 10));
    ASSERT_NO_FATAL_FAILURE(write(static_cast<Integer>(35), 36));
    ASSERT_NO_FATAL_FAILURE(write(static_cast<Integer>(41), 2));
    ASSERT_NO_FATAL_FAILURE(write(static_cast<Integer>(0xBEEF), 16));
    if constexpr (std::is_signed_v<Integer>)
    {
        ASSERT_NO_FATAL_FAILURE(write((std::numeric_limits<Integer>::min)(), 10));
        ASSERT_NO_FATAL_FAILURE(write(static_cast<Integer>(-1), 16));
    }
    else
    {
        ASSERT_NO_FATAL_FAILURE(write((std::numeric_limits<Integer>::max)(), 10));
        ASSERT_NO_FATAL_FAILURE(write((std::numeric_limits<Integer>::max)(), 16));
    }
}

template <bool Checked, typename Integer, typename Narrow, typename Wide>
void MatchBoth(Narrow narrow, Wide wide)
{
    using Unsigned = std::make_unsigned_t<Integer>;
    constexpr std::size_t capacity = std::numeric_limits<Unsigned>::digits + 3U;
    VisitInputs<Integer>([&](Integer value, int radix) {
        SCOPED_TRACE(radix);
        SCOPED_TRACE(value);
        std::array<char, capacity> digits{};
        const auto end = digits.data() + digits.size();
        const auto text = radix == 10 ? std::to_chars(digits.data(), end, value, radix)
                                      : std::to_chars(digits.data(), end, static_cast<Unsigned>(value), radix);
        ASSERT_EQ(text.ec, std::errc{});
        const auto length = static_cast<std::size_t>(text.ptr - digits.data());
        ASSERT_LT(length + 1, capacity);
        std::array<char, capacity> a;
        std::array<wchar_t, capacity> w;
        a.fill('!');
        w.fill(L'!');
        if constexpr (Checked)
        {
            const auto an = narrow(value, a.data(), length + 1, radix);
            const auto wn = wide(value, w.data(), length + 1, radix);
            ASSERT_TRUE(an && *an == 0);
            ASSERT_TRUE(wn && *wn == 0);
        }
        else
        {
            const auto an = narrow(value, a.data(), radix);
            const auto wn = wide(value, w.data(), radix);
            ASSERT_TRUE(an && *an == a.data());
            ASSERT_TRUE(wn && *wn == w.data());
        }
        for (std::size_t i = 0; i < length; ++i)
        {
            EXPECT_EQ(a[i], digits[i]);
            EXPECT_EQ(w[i], static_cast<wchar_t>(digits[i]));
        }
        EXPECT_EQ(a[length], '\0');
        EXPECT_EQ(w[length], L'\0');
        EXPECT_EQ(a[length + 1], '!');
        EXPECT_EQ(w[length + 1], L'!');
    });
}

template <typename Char, typename Format>
void Bounds(Format format)
{
    std::array<Char, 12> cells;
    constexpr Char guard = static_cast<Char>('!');
    cells.fill(guard);
    const auto absent = format(123, nullptr, cells.size(), 10);
    EXPECT_TRUE(absent && *absent == EINVAL);
    const auto empty = format(123, cells.data(), std::size_t{0}, 10);
    EXPECT_TRUE(empty && *empty == EINVAL);
    EXPECT_EQ(cells[0], guard);
    // Three digits without storage for a terminator.
    const auto shortByOne = format(123, cells.data(), std::size_t{3}, 10);
    ASSERT_TRUE(shortByOne && *shortByOne == ERANGE);
    EXPECT_EQ(cells[0], Char{});
    EXPECT_EQ(cells[3], guard);
    for (const int radix : { 1, 37 })
    {
        cells.fill(guard);
        const auto invalid = format(123, cells.data(), cells.size() - 1, radix);
        EXPECT_TRUE(invalid && *invalid == EINVAL);
        EXPECT_EQ(cells[0], Char{});
        EXPECT_EQ(cells.back(), guard);
    }
}

template <typename Integer, typename Narrow, typename Wide, typename NarrowS, typename WideS>
void CheckFamily(const char* name, Narrow narrow, Wide wide, NarrowS narrowS, WideS wideS)
{
    SCOPED_TRACE(name);
    ASSERT_NO_FATAL_FAILURE((MatchBoth<false, Integer>(narrow, wide)));
    ASSERT_NO_FATAL_FAILURE((MatchBoth<true, Integer>(narrowS, wideS)));
    ASSERT_NO_FATAL_FAILURE(Bounds<char>(narrowS));
    ASSERT_NO_FATAL_FAILURE(Bounds<wchar_t>(wideS));
}
} // namespace CbNt::Testing::IntegerText
