/// @file Func_Arguments_NativeIntegerText.cpp
/// @brief Isolated radix, size and encoding checks for NT integer formatting.

#include <gtest/gtest.h>
#include "IntegerTextChecks.h"
#include "TestFixtures.h"
#include "Native/WindowsNative.h"

#include <bit>
#include <cstdint>

namespace
{
namespace Fix = CbNt::Testing;
namespace NT = CbNt::Native;

void VerifyNative()
{
    ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("i",
        NT::Invoke_itoa, NT::Invoke_itow, NT::Invoke_itoa_s, NT::Invoke_itow_s));
    ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("l",
        NT::Invoke_ltoa, NT::Invoke_ltow, NT::Invoke_ltoa_s, NT::Invoke_ltow_s));
    ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint32_t>("ul",
        NT::Invoke_ultoa, NT::Invoke_ultow, NT::Invoke_ultoa_s, NT::Invoke_ultow_s));
    ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int64_t>("i64",
        NT::Invoke_i64toa, NT::Invoke_i64tow, NT::Invoke_i64toa_s, NT::Invoke_i64tow_s));
    ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint64_t>("ui64",
        NT::Invoke_ui64toa, NT::Invoke_ui64tow, NT::Invoke_ui64toa_s, NT::Invoke_ui64tow_s));
}

int ChildNative()
{
    VerifyNative();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterNative("IntegerTextNative", &ChildNative);
} // namespace

TEST(Func_Arguments_NativeIntegerText, Native)
{
    const auto child = Fix::RunSelfChildProbe("IntegerTextNative", 15000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}
