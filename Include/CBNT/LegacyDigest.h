#pragma once

/// @file LegacyDigest.h
/// @brief Caller-owned storage for the legacy Ntdll digest routines and Advapi32 forwarders.
/// @note These compatibility layouts describe the two inspected Windows builds.
///       Use modern cryptographic APIs for new protocols.

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace CbNt
{
/// @brief SHA-1 partial block, five chaining words and high/low halves of the byte count.
struct Sha1Context final
{
    std::uint8_t block[64];
    std::uint32_t state[5];
    std::uint32_t byteCountHigh;
    std::uint32_t byteCountLow;
};

/// @brief MD4 chaining words precede the split bit count. Final writes 16 digest bytes.
struct Md4Context final
{
    std::uint32_t state[4];
    std::uint32_t bitCountLow;
    std::uint32_t bitCountHigh;
    std::uint8_t block[64];
    std::uint8_t digest[16];
};

/// @brief MD5 places the split bit count first. Its prefix differs from Md4Context.
struct Md5Context final
{
    std::uint32_t bitCountLow;
    std::uint32_t bitCountHigh;
    std::uint32_t state[4];
    std::uint8_t block[64];
    std::uint8_t digest[16];
};

static_assert(std::is_standard_layout_v<Sha1Context> && sizeof(Sha1Context) == 92U && alignof(Sha1Context) == 4U);
static_assert(offsetof(Sha1Context, block) == 0U && offsetof(Sha1Context, state) == 64U);
static_assert(offsetof(Sha1Context, byteCountHigh) == 84U && offsetof(Sha1Context, byteCountLow) == 88U);
static_assert(std::is_standard_layout_v<Md4Context> && sizeof(Md4Context) == 104U && alignof(Md4Context) == 4U);
static_assert(offsetof(Md4Context, state) == 0U);
static_assert(offsetof(Md4Context, bitCountLow) == 16U && offsetof(Md4Context, bitCountHigh) == 20U);
static_assert(offsetof(Md4Context, block) == 24U && offsetof(Md4Context, digest) == 88U);
static_assert(std::is_standard_layout_v<Md5Context> && sizeof(Md5Context) == 104U && alignof(Md5Context) == 4U);
static_assert(offsetof(Md5Context, state) == 8U);
static_assert(offsetof(Md5Context, bitCountLow) == 0U && offsetof(Md5Context, bitCountHigh) == 4U);
static_assert(offsetof(Md5Context, block) == 24U && offsetof(Md5Context, digest) == 88U);
} // namespace CbNt
