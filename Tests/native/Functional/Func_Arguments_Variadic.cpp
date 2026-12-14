/// @file Func_Arguments_Variadic.cpp
/// @brief Check the promoted arguments, fixed fields and returned status of native variadic calls.
#include <gtest/gtest.h>
#include "Native/WindowsNative.h"
#include "OutcomeAssertions.h"
#include "TestFixtures.h"

#include <array>
#include <bit>
#include <cstdarg>
#include <cstdint>
#include <type_traits>

namespace
{
namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;
using PrintSignature = std::uint32_t(__cdecl*)(const char*, ...);
using ExtendedPrint = std::uint32_t(__cdecl*)(std::uint32_t, std::uint32_t, const char*, ...);
using InitializeSid = NT::NtStatus(__cdecl*)(NT::SidBuffer*, SID_IDENTIFIER_AUTHORITY*, std::uint8_t, ...);
static_assert(std::is_same_v<NT::TFnDbgPrint, PrintSignature>);
static_assert(std::is_same_v<NT::TFnDbgPrintEx, ExtendedPrint>);
static_assert(std::is_same_v<NT::TFnDbgPrintReturnControlC, PrintSignature>);
static_assert(std::is_same_v<NT::TFnRtlInitializeSidEx, InitializeSid>);
static_assert(sizeof(NT::SidBuffer) == 68U && sizeof(SID_IDENTIFIER_AUTHORITY) == 6U);

void CheckArgumentList(const char* prefix, std::uint32_t component, std::uint32_t level, const char* format, ...)
{
    std::va_list arguments;
    va_start(arguments, format);
    const auto result = prefix
        ? NT::InvokevDbgPrintExWithPrefix(prefix, component, level, format, arguments)
        : NT::InvokevDbgPrintEx(component, level, format, arguments);
    va_end(arguments);
    Fix::ExpectValEq(result, 0U, "debug message status");
}

TEST(Func_Arguments_Variadic, PrintStatusWithLiteralAndPromotedArguments)
{
    // The component filter may suppress display. The return status is observable in either session.
    Fix::ExpectValEq(NT::InvokeDbgPrint(""), 0U, "DbgPrint empty");
    Fix::ExpectValEq(NT::InvokeDbgPrint("CBNT %u %s\n", 17U, "value"), 0U, "DbgPrint conversions");
    Fix::ExpectValEq(NT::InvokeDbgPrintEx(0x65U, 3U, ""), 0U, "DbgPrintEx info");
    Fix::ExpectValEq(NT::InvokeDbgPrintEx(0x66U, 2U, "CBNT %u\n", 42U), 0U, "DbgPrintEx trace");
    Fix::ExpectValEq(NT::InvokeDbgPrintReturnControlC(""), 0U, "DbgPrintReturnControlC empty");
    Fix::ExpectValEq(NT::InvokeDbgPrintReturnControlC("CBNT %d\n", -41), 0U, "DbgPrintReturnControlC signed");
    CheckArgumentList(nullptr, 0x65U, 3U, "");
    CheckArgumentList(nullptr, 0x66U, 2U, "%s %d\n", "CBNT", 17);
    CheckArgumentList("", 0x65U, 3U, "");
    CheckArgumentList("CBNT ", 0x66U, 2U, "%u\n", 42U);
}

TEST(Func_Arguments_Variadic, SidBytesCountAndUpperBoundary)
{
    SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;
    NT::SidBuffer sid{};
    sid.subAuthority.fill(0xCDCDCDCDU);
    const auto expectedAuthority = std::bit_cast<std::array<std::byte, 6>>(authority);
    Fix::ExpectValEq(NT::InvokeRtlInitializeSidEx(&sid, &authority, 0U), 0U, "SID without a subauthority");
    EXPECT_EQ(sid.revision, 1U);
    EXPECT_EQ(sid.subAuthorityCount, 0U);
    EXPECT_EQ(sid.identifierAuthority, expectedAuthority);
    EXPECT_EQ(sid.subAuthority[0], 0xCDCDCDCDU);
    EXPECT_NE(::IsValidSid(&sid), 0);
    EXPECT_EQ(::GetLengthSid(&sid), 8U);

    Fix::ExpectValEq(NT::InvokeRtlInitializeSidEx(&sid, &authority, 2U, 32U, 544U), 0U, "two subauthorities");
    ASSERT_EQ(sid.subAuthorityCount, 2U);
    EXPECT_EQ(sid.identifierAuthority, expectedAuthority);
    EXPECT_EQ(sid.subAuthority[0], 32U);
    EXPECT_EQ(sid.subAuthority[1], 544U);
    EXPECT_EQ(sid.subAuthority[2], 0xCDCDCDCDU);
    EXPECT_EQ(::GetLengthSid(&sid), 16U);
    EXPECT_EQ(*::GetSidSubAuthority(&sid, 1U), 544U);

    authority.Value[5] = 1U;
    Fix::ExpectValEq(NT::InvokeRtlInitializeSidEx(&sid, &authority, 15U,
        1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U, 13U, 14U, 15U), 0U, "maximum count");
    EXPECT_EQ(sid.identifierAuthority[5], std::byte{ 1U });
    EXPECT_EQ(sid.subAuthorityCount, 15U);
    EXPECT_NE(::IsValidSid(&sid), 0);
    EXPECT_EQ(::GetLengthSid(&sid), sizeof(sid));
    for (std::size_t i = 0U; i < sid.subAuthority.size(); ++i) EXPECT_EQ(sid.subAuthority[i], i + 1U);

    using Bytes = std::array<std::byte, sizeof(sid)>;
    const auto before = std::bit_cast<Bytes>(sid);
    // Supply all sixteen values so this exercises the system count check, not the wrapper's pack check.
    Fix::ExpectNtIn(NT::InvokeRtlInitializeSidEx(&sid, &authority, 16U,
        1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U, 11U, 12U, 13U, 14U, 15U, 16U),
        { static_cast<std::int32_t>(0xC000000DU) }, "count exceeds SID_MAX_SUB_AUTHORITIES");
    EXPECT_EQ(std::bit_cast<Bytes>(sid), before);
    const auto mismatch = NT::InvokeRtlInitializeSidEx(&sid, &authority, 2U, 1U);
    ASSERT_FALSE(mismatch.has_value());
    EXPECT_EQ(mismatch.error().code, NT::NativeErrorCode::NtStatusFailure);
    EXPECT_EQ(std::bit_cast<Bytes>(sid), before);
}

TEST(Func_Arguments_Variadic, TraceMessageRequiresSession)
{
    const GUID group{0x61C2B002U, 0x5A5AU, 0x4B4BU, {0x82U, 0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDFU}};
    const std::uint32_t payload = 42U;
    Fix::ExpectValEq(NT::InvokeEtwTraceMessage(0ULL, 0U, &group, 1U, nullptr),
        ERROR_INVALID_HANDLE, "missing session");
    Fix::ExpectValEq(NT::InvokeEtwTraceMessage(0xDEAD0001ULL, 3U, &group, 2U, &payload, sizeof(payload), nullptr),
        ERROR_INVALID_HANDLE, "invalid session with one payload field");
}
} // namespace
