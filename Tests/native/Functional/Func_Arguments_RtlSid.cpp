/// @file Func_Arguments_RtlSid.cpp
/// @brief Verify identifier values, storage boundaries and the borrowed field addresses.
#include <gtest/gtest.h>
#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>

namespace
{
namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;
constexpr auto kInvalidSid = static_cast<std::int32_t>(0xC0000078U);
constexpr auto kInvalidParameter = static_cast<std::int32_t>(0xC000000DU);
constexpr auto kBufferTooSmall = static_cast<std::int32_t>(0xC0000023U);

struct OwnedSid final
{
    PSID value = nullptr;
    OwnedSid() = default;
    OwnedSid(const OwnedSid&) = delete;
    OwnedSid& operator=(const OwnedSid&) = delete;
    ~OwnedSid() noexcept
    {
        if (value) Fix::ExpectPtrNull(NT::InvokeRtlFreeSid(value), "release allocated SID");
    }
};

void CheckFields(PSID sid, const SID_IDENTIFIER_AUTHORITY& auth, const std::uint32_t* values, std::uint8_t count)
{
    ASSERT_NE(sid, nullptr);
    EXPECT_EQ(NT::InvokeRtlValidSid(sid).value(), 1U);
    const auto size = static_cast<std::uint32_t>(8U + 4U * count);
    EXPECT_EQ(NT::InvokeRtlLengthSid(sid).value(), size);
    EXPECT_EQ(NT::InvokeRtlLengthRequiredSid(count).value(), size);
    EXPECT_EQ(::GetLengthSid(sid), size);
    const auto actualAuthority = NT::InvokeRtlIdentifierAuthoritySid(sid).value();
    ASSERT_EQ(actualAuthority, ::GetSidIdentifierAuthority(sid));
    EXPECT_EQ(std::memcmp(actualAuthority, &auth, sizeof(auth)), 0);
    const auto actualCount = NT::InvokeRtlSubAuthorityCountSid(sid).value();
    ASSERT_EQ(actualCount, ::GetSidSubAuthorityCount(sid));
    ASSERT_EQ(*actualCount, count);
    for (std::uint32_t i = 0; i < count; ++i)
    {
        const auto rid = NT::InvokeRtlSubAuthoritySid(sid, i).value();
        ASSERT_EQ(static_cast<const void*>(rid), ::GetSidSubAuthority(sid, i));
        EXPECT_EQ(*rid, values[i]);
    }
}

TEST(Func_Arguments_RtlSid, FixedAndArrayAllocatorsPreserveValuesAndOwnership)
{
    SID_IDENTIFIER_AUTHORITY world = SECURITY_WORLD_SID_AUTHORITY;
    SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;
    OwnedSid single;
    Fix::ExpectValEq(NT::InvokeRtlAllocateAndInitializeSid(&world, 1U, 0U, 99U, 99U, 99U, 99U, 99U, 99U, 99U,
                                                          &single.value), 0U, "one active argument");
    const std::uint32_t zero = 0U;
    CheckFields(single.value, world, &zero, 1U);

    std::array<std::uint32_t, 16> values{ 10U, 21U, 32U, 43U, 54U, 65U, 76U, 87U, 98U, 109U, 110U, 111U, 112U, 113U, 114U, 115U };
    OwnedSid eight;
    Fix::ExpectValEq(NT::InvokeRtlAllocateAndInitializeSid(&authority, 8U, 10U, 21U, 32U, 43U, 54U, 65U, 76U, 87U,
                                                          &eight.value), 0U, "all eight fixed arguments");
    CheckFields(eight.value, authority, values.data(), 8U);
    OwnedSid fromArray;
    Fix::ExpectValEq(NT::InvokeRtlAllocateAndInitializeSidEx(&authority, 8U, values.data(), &fromArray.value),
                     0U, "eight array elements");
    ASSERT_NE(eight.value, nullptr);
    ASSERT_NE(fromArray.value, nullptr);
    EXPECT_NE(eight.value, fromArray.value);
    EXPECT_EQ(NT::InvokeRtlEqualSid(eight.value, fromArray.value).value(), 1U);
    EXPECT_EQ(std::memcmp(eight.value, fromArray.value, 40U), 0);

    OwnedSid maximum;
    Fix::ExpectValEq(NT::InvokeRtlAllocateAndInitializeSidEx(&authority, 15U, values.data(), &maximum.value),
                     0U, "maximum array");
    CheckFields(maximum.value, authority, values.data(), 15U);
    values[0] = 0xFFFFFFFEU;
    ASSERT_NE(maximum.value, nullptr);
    EXPECT_EQ(*NT::InvokeRtlSubAuthoritySid(maximum.value, 0U).value(), 10U);

    OwnedSid rejected;
    Fix::ExpectNtIn(NT::InvokeRtlAllocateAndInitializeSid(&authority, 9U, 0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U,
                                                         &rejected.value), { kInvalidSid }, "nine fixed subauthorities");
    ASSERT_EQ(rejected.value, nullptr);
    Fix::ExpectNtIn(NT::InvokeRtlAllocateAndInitializeSidEx(&authority, 16U, values.data(), &rejected.value),
                    { kInvalidParameter }, "sixteen array entries");
    EXPECT_EQ(rejected.value, nullptr);
}

TEST(Func_Arguments_RtlSid, CopyCapacityAndPrefixEquality)
{
    SID_IDENTIFIER_AUTHORITY auth = SECURITY_NT_AUTHORITY;
    NT::SidBuffer sid{}, other{};
    using Bytes = std::array<std::byte, sizeof(sid)>;
    sid.subAuthority[0] = 0x11112222U;
    Fix::ExpectValEq(NT::InvokeRtlInitializeSid(&sid, &auth, 0U), 0U, "header only");
    EXPECT_EQ(sid.subAuthority[0], 0x11112222U);
    EXPECT_EQ(NT::InvokeRtlLengthSid(&sid).value(), 8U);
    Fix::ExpectValEq(NT::InvokeRtlInitializeSid(&sid, &auth, 2U), 0U, "two entries");
    sid.subAuthority[0] = 32U;
    sid.subAuthority[1] = 544U;
    const auto original = std::bit_cast<Bytes>(sid);
    Fix::ExpectNtIn(NT::InvokeRtlInitializeSid(&sid, &auth, 16U), { kInvalidParameter }, "invalid count");
    EXPECT_EQ(std::bit_cast<Bytes>(sid), original);
    EXPECT_EQ(NT::InvokeRtlLengthRequiredSid(std::numeric_limits<std::uint32_t>::max()).value(),
              std::numeric_limits<std::uint32_t>::max());

    other.subAuthority.fill(0xA5A5A5A5U);
    const auto sentinel = std::bit_cast<Bytes>(other);
    for (auto tooSmall : { 0U, 15U })
    {
        Fix::ExpectNtIn(NT::InvokeRtlCopySid(tooSmall, &other, &sid), { kBufferTooSmall }, "undersized copy");
        EXPECT_EQ(std::bit_cast<Bytes>(other), sentinel);
    }
    Fix::ExpectValEq(NT::InvokeRtlCopySid(16U, &other, &sid), 0U, "exact capacity");
    EXPECT_EQ(std::memcmp(&other, &sid, 16U), 0);
    EXPECT_EQ(other.subAuthority[2], 0xA5A5A5A5U);
    EXPECT_EQ(NT::InvokeRtlEqualSid(&sid, &other).value(), 1U);
    EXPECT_EQ(NT::InvokeRtlEqualPrefixSid(&sid, &other).value(), 1U);
    ++other.subAuthority[1];
    EXPECT_EQ(NT::InvokeRtlEqualSid(&sid, &other).value(), 0U);
    EXPECT_EQ(NT::InvokeRtlEqualPrefixSid(&sid, &other).value(), 1U);
    ++other.subAuthority[0];
    EXPECT_EQ(NT::InvokeRtlEqualPrefixSid(&sid, &other).value(), 0U);
    other.revision = 0U;
    EXPECT_EQ(NT::InvokeRtlValidSid(&other).value(), 0U);
    other.revision = 1U;
    other.subAuthorityCount = 16U;
    EXPECT_EQ(NT::InvokeRtlValidSid(&other).value(), 0U);
    EXPECT_EQ(std::bit_cast<Bytes>(sid), original);
}
} // namespace
