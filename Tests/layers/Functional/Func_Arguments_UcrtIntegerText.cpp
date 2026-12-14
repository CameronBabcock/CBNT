/// @file Func_Arguments_UcrtIntegerText.cpp
/// @brief Isolated radix, size and encoding checks for CRT integer formatting.

#include <gtest/gtest.h>
#include "IntegerTextChecks.h"
#include "TestFixtures.h"
#include "Layers/UcrtBaseExports.h"

#include <cstdint>

namespace
{
namespace Fix = CbNt::Testing;
namespace CRT = CbNt::Layers::UcrtBase;

thread_local unsigned InvalidInputCount{};
thread_local unsigned GlobalInputCount{};

void __cdecl CountGlobalInput(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, std::uintptr_t) noexcept
{
    ++GlobalInputCount;
}

void __cdecl CountInvalidInput(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, std::uintptr_t) noexcept
{
    ++InvalidInputCount;
}

struct HandlerScope final
{
    using Setter = decltype(&CRT::Invoke_set_thread_local_invalid_parameter_handler);
    using Getter = decltype(&CRT::Invoke_get_thread_local_invalid_parameter_handler);
    const Setter set;
    const Getter get;
    const _invalid_parameter_handler handler;
    _invalid_parameter_handler saved{};
    bool changed{};
    bool installed{};

    HandlerScope(Setter setter, Getter getter, _invalid_parameter_handler callback) noexcept
        : set(setter), get(getter), handler(callback)
    {
        const auto before = get();
        if (!before) return;
        const auto prior = set(handler);
        if (!prior) return;
        saved = *prior;
        changed = true;
        const auto active = get();
        installed = saved == *before && active && *active == handler;
    }

    ~HandlerScope() noexcept
    {
        if (!changed) return;
        const auto replaced = set(saved);
        EXPECT_TRUE(replaced && *replaced == handler);
        const auto restored = get();
        EXPECT_TRUE(restored && *restored == saved);
    }

    HandlerScope(const HandlerScope&) = delete;
    HandlerScope& operator=(const HandlerScope&) = delete;
};

void VerifyStandard()
{
    const HandlerScope global{ CRT::Invoke_set_invalid_parameter_handler,
        CRT::Invoke_get_invalid_parameter_handler, &CountGlobalInput };
    ASSERT_TRUE(global.installed);
    GlobalInputCount = 0;
    const auto initial = CRT::Invoke_get_thread_local_invalid_parameter_handler();
    ASSERT_TRUE(initial && *initial == nullptr);
    const auto first = CRT::Invoke_itow_s(123, nullptr, 4U, 10);
    ASSERT_TRUE(first && *first == EINVAL);
    EXPECT_EQ(GlobalInputCount, 1U);
    {
        const HandlerScope handlers{ CRT::Invoke_set_thread_local_invalid_parameter_handler,
            CRT::Invoke_get_thread_local_invalid_parameter_handler, &CountInvalidInput };
        ASSERT_TRUE(handlers.installed);
        InvalidInputCount = 0;
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("i",
            CRT::Invoke_itoa, CRT::Invoke_itow, CRT::Invoke_itoa_s, CRT::Invoke_itow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("l",
            CRT::Invoke_ltoa, CRT::Invoke_ltow, CRT::Invoke_ltoa_s, CRT::Invoke_ltow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint32_t>("ul",
            CRT::Invoke_ultoa, CRT::Invoke_ultow, CRT::Invoke_ultoa_s, CRT::Invoke_ultow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int64_t>("i64",
            CRT::Invoke_i64toa, CRT::Invoke_i64tow, CRT::Invoke_i64toa_s, CRT::Invoke_i64tow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint64_t>("ui64",
            CRT::Invoke_ui64toa, CRT::Invoke_ui64tow, CRT::Invoke_ui64toa_s, CRT::Invoke_ui64tow_s));
        EXPECT_EQ(InvalidInputCount, 50U);
        EXPECT_EQ(GlobalInputCount, 1U);
    }
    const auto finalCall = CRT::Invoke_itoa_s(123, nullptr, 4U, 10);
    ASSERT_TRUE(finalCall && *finalCall == EINVAL);
    EXPECT_EQ(GlobalInputCount, 2U);
    EXPECT_EQ(InvalidInputCount, 50U);
    {
        // Clearing the global slot is safe here. No invalid conversion runs while it is empty.
        const HandlerScope clear{ CRT::Invoke_set_invalid_parameter_handler,
            CRT::Invoke_get_invalid_parameter_handler, nullptr };
        ASSERT_TRUE(clear.installed);
        EXPECT_TRUE(clear.saved == &CountGlobalInput);
    }
}

int ChildStandard()
{
    VerifyStandard();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterStandard("IntegerTextStandard", &ChildStandard);

void VerifyOneCore()
{
    const HandlerScope global{ CRT::Invoke_o_set_invalid_parameter_handler,
        CRT::Invoke_o_get_invalid_parameter_handler, &CountGlobalInput };
    ASSERT_TRUE(global.installed);
    GlobalInputCount = 0;
    const auto initial = CRT::Invoke_o_get_thread_local_invalid_parameter_handler();
    ASSERT_TRUE(initial && *initial == nullptr);
    const auto first = CRT::Invoke_o_itow_s(123, nullptr, 4U, 10);
    ASSERT_TRUE(first && *first == EINVAL);
    EXPECT_EQ(GlobalInputCount, 1U);
    {
        const HandlerScope handlers{ CRT::Invoke_o_set_thread_local_invalid_parameter_handler,
            CRT::Invoke_o_get_thread_local_invalid_parameter_handler, &CountInvalidInput };
        ASSERT_TRUE(handlers.installed);
        InvalidInputCount = 0;
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("i",
            CRT::Invoke_o_itoa, CRT::Invoke_o_itow, CRT::Invoke_o_itoa_s, CRT::Invoke_o_itow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int32_t>("l",
            CRT::Invoke_o_ltoa, CRT::Invoke_o_ltow, CRT::Invoke_o_ltoa_s, CRT::Invoke_o_ltow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint32_t>("ul",
            CRT::Invoke_o_ultoa, CRT::Invoke_o_ultow, CRT::Invoke_o_ultoa_s, CRT::Invoke_o_ultow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::int64_t>("i64",
            CRT::Invoke_o_i64toa, CRT::Invoke_o_i64tow, CRT::Invoke_o_i64toa_s, CRT::Invoke_o_i64tow_s));
        ASSERT_NO_FATAL_FAILURE(Fix::IntegerText::CheckFamily<std::uint64_t>("ui64",
            CRT::Invoke_o_ui64toa, CRT::Invoke_o_ui64tow, CRT::Invoke_o_ui64toa_s, CRT::Invoke_o_ui64tow_s));
        EXPECT_EQ(InvalidInputCount, 50U);
        EXPECT_EQ(GlobalInputCount, 1U);
    }
    const auto finalCall = CRT::Invoke_o_itoa_s(123, nullptr, 4U, 10);
    ASSERT_TRUE(finalCall && *finalCall == EINVAL);
    EXPECT_EQ(GlobalInputCount, 2U);
    EXPECT_EQ(InvalidInputCount, 50U);
    {
        // Clearing the global slot is safe here. No invalid conversion runs while it is empty.
        const HandlerScope clear{ CRT::Invoke_o_set_invalid_parameter_handler,
            CRT::Invoke_o_get_invalid_parameter_handler, nullptr };
        ASSERT_TRUE(clear.installed);
        EXPECT_TRUE(clear.saved == &CountGlobalInput);
    }
}

int ChildOneCore()
{
    VerifyOneCore();
    return ::testing::Test::HasFailure() ? 121 : 0;
}
const Fix::ChildSpecRegistrar RegisterOneCore("IntegerTextOneCore", &ChildOneCore);
} // namespace

TEST(Func_Arguments_UcrtIntegerText, Standard)
{
    const auto child = Fix::RunSelfChildProbe("IntegerTextStandard", 15000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

TEST(Func_Arguments_UcrtIntegerText, OneCore)
{
    const auto child = Fix::RunSelfChildProbe("IntegerTextOneCore", 15000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}
