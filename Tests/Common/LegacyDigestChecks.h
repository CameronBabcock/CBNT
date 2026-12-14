#pragma once

/// @file LegacyDigestChecks.h
/// @brief Known answers, byte counts and caller-buffer boundaries for legacy exports.

#include "CBNT/LegacyDigest.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <type_traits>

namespace CbNt::Testing::LegacyDigest
{
template<class Context>
struct Guarded final
{
    std::uint32_t before{ 0xC9A5CB17U };
    Context value{};
    std::uint32_t after{ 0x395A8D61U };

    void Check() const
    {
        EXPECT_EQ(before, 0xC9A5CB17U);
        EXPECT_EQ(after, 0x395A8D61U);
    }
};

template<std::size_t Length>
consteval auto Answer(const char (&hex)[Length])
{
    static_assert(Length == 33U || Length == 41U);
    const auto digit = [](char c) -> unsigned int {
        if (c >= '0' && c <= '9') return static_cast<unsigned int>(c - '0');
        if (c >= 'a' && c <= 'f') return static_cast<unsigned int>(c - 'a') + 10U;
        throw "invalid digest";
    };
    std::array<std::uint8_t, Length / 2U> bytes{};
    for (std::size_t i = 0; i != bytes.size(); ++i)
    {
        bytes[i] = static_cast<std::uint8_t>(16U * digit(hex[2U * i]) + digit(hex[2U * i + 1U]));
    }
    return bytes;
}

template<class Context>
void CheckLength(const Context& context, std::uint32_t count)
{
    if constexpr (std::is_same_v<Context, Sha1Context>)
    {
        EXPECT_EQ(context.byteCountLow, count);
        EXPECT_EQ(context.byteCountHigh, 0U);
    }
    else
    {
        EXPECT_EQ(context.bitCountLow, 8U * count);
        EXPECT_EQ(context.bitCountHigh, 0U);
    }
}

template<class Context>
void Initial(const Context& context)
{
    CheckLength(context, 0U);
    EXPECT_EQ(context.state[0], 0x67452301U);
    EXPECT_EQ(context.state[1], 0xEFCDAB89U);
    EXPECT_EQ(context.state[2], 0x98BADCFEU);
    EXPECT_EQ(context.state[3], 0x10325476U);
    if constexpr (std::is_same_v<Context, Sha1Context>)
    {
        EXPECT_EQ(context.state[4], 0xC3D2E1F0U);
    }
}

template<class Context, class Init, class Update, class Final, std::size_t Length>
void Stream(Init init, Update update, Final finish, const std::array<std::uint8_t, Length>& empty,
            const std::array<std::uint8_t, Length>& abc, const std::array<std::uint8_t, Length>& digits)
{
    std::array<std::uint8_t, 80> data{};
    for (std::size_t i = 0; i < data.size(); ++i)
    {
        data[i] = static_cast<std::uint8_t>("1234567890"[i % 10U]);
    }
    const auto original = data;
    std::array<std::uint8_t, 4> shortMessage{ 'a', 'b', 'c', 0xEDU };
    const auto messageCopy = shortMessage;
    Guarded<Context> storage{};
    auto& ctx = storage.value;
    const auto verify = [&](const std::array<std::uint8_t, Length>& expected) {
        if constexpr (std::is_same_v<Context, Sha1Context>)
        {
            static_assert(Length == 20U);
            Guarded<std::array<std::uint8_t, Length>> out{};
            out.value.fill(0xD6U);
            ASSERT_TRUE(finish(&ctx, out.value.data()));
            out.Check();
            EXPECT_EQ(out.value, expected);
        }
        else
        {
            static_assert(Length == 16U);
            ASSERT_TRUE(finish(&ctx));
            EXPECT_EQ(std::to_array(ctx.digest), expected);
        }
        storage.Check();
    };

    // Stop before the non-message byte. A zero-length append must leave the count unchanged.
    std::memset(&ctx, 0xA5, sizeof(ctx));
    ASSERT_TRUE(init(&ctx));
    Initial(ctx);
    storage.Check();
    ASSERT_TRUE(update(&ctx, shortMessage.data(), 0U));
    Initial(ctx);
    storage.Check();
    ASSERT_NO_FATAL_FAILURE(verify(empty));

    ASSERT_TRUE(init(&ctx));
    Initial(ctx);
    ASSERT_TRUE(update(&ctx, shortMessage.data(), 3U));
    CheckLength(ctx, 3U);
    EXPECT_TRUE(std::equal(shortMessage.begin(), shortMessage.begin() + 3, std::begin(ctx.block)));
    storage.Check();
    ASSERT_NO_FATAL_FAILURE(verify(abc));

    // Reinitialize an unfinished message. Digest the 80-digit answer in one call,
    // then split it before, at and after the SHA-1 and MD block boundary.
    ASSERT_TRUE(init(&ctx));
    ASSERT_TRUE(update(&ctx, shortMessage.data(), 2U));
    CheckLength(ctx, 2U);
    for (const auto split : { 80U, 55U, 56U, 63U, 64U, 65U })
    {
        SCOPED_TRACE(split);
        ASSERT_TRUE(init(&ctx));
        Initial(ctx);
        ASSERT_TRUE(update(&ctx, data.data(), split));
        CheckLength(ctx, split);
        storage.Check();
        if (split != 80U)
        {
            ASSERT_TRUE(update(&ctx, data.data() + split, 80U - split));
            CheckLength(ctx, 80U);
            storage.Check();
        }
        EXPECT_TRUE(std::equal(data.begin() + 64, data.end(), std::begin(ctx.block)));
        ASSERT_NO_FATAL_FAILURE(verify(digits));
        EXPECT_EQ(data, original);
    }
    EXPECT_EQ(shortMessage, messageCopy);
}
} // namespace CbNt::Testing::LegacyDigest
