/// @file Func_Arguments_UcrtNumbers.cpp
/// @brief Compare decimal, radix and floating conversions in isolated C and German locales.
/// Regenerate with Scripts/Generation/crt_numeric_cases.py.
#include <gtest/gtest.h>
#include <Layers/UcrtBaseExports.h>
#include <TestFixtures.h>

#include <algorithm>
#include <array>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <limits>
#include <locale.h>
#include <memory>
#include <string_view>
#include <type_traits>

namespace
{
namespace Api = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

thread_local int InvalidCount = 0;

void __cdecl CountInvalid(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, std::uintptr_t)
{
    ++InvalidCount;
}

template<typename Unit, typename Value>
struct Example final
{
    const Unit* text;
    Value expected;
    int end;
    int radix;
    bool explicitLocale;
    int error;
};

template<typename Unit, typename Value, std::size_t N, typename Invoke>
void Check(const char* name, const Example<Unit, Value> (&rows)[N], _locale_t locale, int* error, Invoke invoke)
{
    SCOPED_TRACE(name);
    std::size_t index = 0;
    for (const auto& row : rows)
    {
        SCOPED_TRACE(index++);
        Unit sentinel{};
        Unit* end = &sentinel;
        InvalidCount = 0;
        *error = 0;
        const auto actual = invoke(row.text, row.end < 0 ? nullptr : &end, row.radix,
                                   row.explicitLocale ? locale : nullptr);
        const int observedError = *error;
        const int callbacks = InvalidCount;
        EXPECT_EQ(observedError, row.error);
        EXPECT_EQ(callbacks, row.error == EINVAL ? 1 : 0);
        EXPECT_EQ(actual, row.expected);
        if constexpr (std::is_floating_point_v<Value>)
            EXPECT_EQ(std::signbit(actual), std::signbit(row.expected));
        if (row.end >= 0)
            EXPECT_EQ(end, row.text + row.end);
        else
            EXPECT_EQ(end, &sentinel);
    }
}

struct ResultExample final
{
    const char* text;
    bool explicitLocale;
    int status;
    double expected;
    std::array<unsigned char, 10> extended;
};

template<typename Structure, std::size_t N, typename Invoke>
void CheckResult(const char* name, const ResultExample (&rows)[N], _locale_t locale, int* error, Invoke invoke)
{
    SCOPED_TRACE(name);
    for (const auto& row : rows)
    {
        SCOPED_TRACE(row.text);
        std::array<char, 48> buffer{};
        const std::string_view original(row.text);
        ASSERT_LT(original.size(), buffer.size());
        std::copy(original.begin(), original.end(), buffer.begin());
        Structure output{};
        if constexpr (std::is_same_v<Structure, _LDOUBLE>)
            std::fill_n(output.ld, sizeof(output.ld), 0x33);
        else if constexpr (std::is_same_v<Structure, _CRT_FLOAT>)
            output.f = 17.0f;
        else
            output.x = 17.0;
        InvalidCount = 0;
        *error = 0;
        const auto status = invoke(&output, buffer.data(), row.explicitLocale ? locale : nullptr);
        const int observedError = *error;
        const int callbacks = InvalidCount;
        EXPECT_EQ(status, row.status);
        EXPECT_EQ(callbacks, 0);
        EXPECT_EQ(observedError, 0);
        EXPECT_EQ(std::string_view(buffer.data(), original.size()), original);
        EXPECT_EQ(buffer[original.size()], '\0');
        if constexpr (std::is_same_v<Structure, _LDOUBLE>)
        {
            static_assert(sizeof(output.ld) == 10U);
            for (std::size_t i = 0; i < row.extended.size(); ++i)
                EXPECT_EQ(static_cast<unsigned char>(output.ld[i]), row.extended[i]) << i;
        }
        else
        {
            double observed{};
            if constexpr (std::is_same_v<Structure, _CRT_FLOAT>)
                observed = output.f;
            else
                observed = output.x;
            EXPECT_EQ(observed, row.expected);
            EXPECT_EQ(std::signbit(observed), std::signbit(row.expected));
        }
    }
}


constexpr ResultExample Inputsatodbl[] =
{
    {" -3.25x", false, 0, -3.25, {}},
    {"+25e-1!", false, 0, 2.5, {}},
    {"-0.5", false, 0, -0.5, {}},
    {"no digits", false, 0, 0.0, {}},
    {"12.5!", false, 0, 12.5, {}},
    {"1e9000!", false, _OVERFLOW, std::numeric_limits<double>::infinity(), {}},
    {"-1e-9000!", false, _UNDERFLOW, -0.0, {}},
};

constexpr ResultExample Inputsatodbl_l[] =
{
    {" -3.25x", false, 0, -3.25, {}},
    {"+25e-1!", false, 0, 2.5, {}},
    {"-0.5", false, 0, -0.5, {}},
    {"no digits", false, 0, 0.0, {}},
    {"12.5!", false, 0, 12.5, {}},
    {"1e9000!", false, _OVERFLOW, std::numeric_limits<double>::infinity(), {}},
    {"-1e-9000!", false, _UNDERFLOW, -0.0, {}},
    {" -3,25x", true, 0, -3.25, {}},
    {"+25e-1!", true, 0, 2.5, {}},
    {"-0,5", true, 0, -0.5, {}},
    {"no digits", true, 0, 0.0, {}},
    {"12.5!", true, 0, 12.0, {}},
    {"1e9000!", true, _OVERFLOW, std::numeric_limits<double>::infinity(), {}},
    {"-1e-9000!", true, _UNDERFLOW, -0.0, {}},
};

constexpr Example<char, double> Inputsatof_l[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {" -3.25x", -3.25, -1, 10, false, 0},
    {"+25e-1!", 2.5, -1, 10, false, 0},
    {"-0.5", -0.5, -1, 10, false, 0},
    {"no digits", 0.0, -1, 10, false, 0},
    {"12.5!", 12.5, -1, 10, false, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, false, 0},
    {"-1e-9000!", -0.0, -1, 10, false, 0},
    {nullptr, 0.0, -1, 10, true, EINVAL},
    {" -3,25x", -3.25, -1, 10, true, 0},
    {"+25e-1!", 2.5, -1, 10, true, 0},
    {"-0,5", -0.5, -1, 10, true, 0},
    {"no digits", 0.0, -1, 10, true, 0},
    {"12.5!", 12.0, -1, 10, true, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, true, 0},
    {"-1e-9000!", -0.0, -1, 10, true, 0},
};

constexpr Example<char, std::int64_t> Inputsatoi64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, false, ERANGE},
};

constexpr Example<char, std::int64_t> Inputsatoi64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, -1, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, -1, 10, true, 0},
    {"0x2a", 0, -1, 10, true, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, true, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, true, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, true, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, true, ERANGE},
};

constexpr Example<char, int> Inputsatoi_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"2147483647", 2147483647, -1, 10, false, 0},
    {"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<int>::min(), -1, 10, false, 0},
    {"-2147483649!", std::numeric_limits<int>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, -1, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, -1, 10, true, 0},
    {"0x2a", 0, -1, 10, true, 0},
    {"2147483647", 2147483647, -1, 10, true, 0},
    {"2147483648!", 2147483647, -1, 10, true, ERANGE},
    {"-2147483648", std::numeric_limits<int>::min(), -1, 10, true, 0},
    {"-2147483649!", std::numeric_limits<int>::min(), -1, 10, true, ERANGE},
};

constexpr Example<char, long> Inputsatol_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"2147483647", 2147483647, -1, 10, false, 0},
    {"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), -1, 10, false, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, -1, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, -1, 10, true, 0},
    {"0x2a", 0, -1, 10, true, 0},
    {"2147483647", 2147483647, -1, 10, true, 0},
    {"2147483648!", 2147483647, -1, 10, true, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), -1, 10, true, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), -1, 10, true, ERANGE},
};

constexpr ResultExample Inputsatoldbl[] =
{
    {" -3.25x", false, 0, -3.25, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x00, 0xC0}},
    {"+25e-1!", false, 0, 2.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x40}},
    {"-0.5", false, 0, -0.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xFE, 0xBF}},
    {"no digits", false, 0, 0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"12.5!", false, 0, 12.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0x02, 0x40}},
    {"1e9000!", false, _OVERFLOW, std::numeric_limits<double>::infinity(), {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x7F}},
    {"-1e-9000!", false, _UNDERFLOW, -0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80}},
};

constexpr ResultExample Inputsatoldbl_l[] =
{
    {" -3.25x", false, 0, -3.25, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x00, 0xC0}},
    {"+25e-1!", false, 0, 2.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x40}},
    {"-0.5", false, 0, -0.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xFE, 0xBF}},
    {"no digits", false, 0, 0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"12.5!", false, 0, 12.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0x02, 0x40}},
    {"1e9000!", false, _OVERFLOW, std::numeric_limits<double>::infinity(), {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x7F}},
    {"-1e-9000!", false, _UNDERFLOW, -0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80}},
    {" -3,25x", true, 0, -3.25, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x00, 0xC0}},
    {"+25e-1!", true, 0, 2.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x40}},
    {"-0,5", true, 0, -0.5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xFE, 0xBF}},
    {"no digits", true, 0, 0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"12.5!", true, 0, 12.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x02, 0x40}},
    {"1e9000!", true, _OVERFLOW, std::numeric_limits<double>::infinity(), {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x7F}},
    {"-1e-9000!", true, _UNDERFLOW, -0.0, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80}},
};

constexpr Example<char, long long> Inputsatoll_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, -1, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, -1, 10, true, 0},
    {"0x2a", 0, -1, 10, true, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, true, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, true, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, true, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, true, ERANGE},
};

constexpr Example<char, double> Inputsstrtod_l[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {" -3.25x", -3.25, 6, 10, false, 0},
    {"+25e-1!", 2.5, 6, 10, false, 0},
    {"-0.5", -0.5, -1, 10, false, 0},
    {"no digits", 0.0, 0, 10, false, 0},
    {"12.5!", 12.5, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0, 8, 10, false, ERANGE},
    {nullptr, 0.0, -1, 10, true, EINVAL},
    {" -3,25x", -3.25, 6, 10, true, 0},
    {"+25e-1!", 2.5, 6, 10, true, 0},
    {"-0,5", -0.5, -1, 10, true, 0},
    {"no digits", 0.0, 0, 10, true, 0},
    {"12.5!", 12.0, 2, 10, true, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, true, ERANGE},
    {"-1e-9000!", -0.0, 8, 10, true, ERANGE},
};

constexpr Example<char, float> Inputsstrtof_l[] =
{
    {nullptr, 0.0f, -1, 10, false, EINVAL},
    {" -3.25x", -3.25f, 6, 10, false, 0},
    {"+25e-1!", 2.5f, 6, 10, false, 0},
    {"-0.5", -0.5f, -1, 10, false, 0},
    {"no digits", 0.0f, 0, 10, false, 0},
    {"12.5!", 12.5f, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0f, 8, 10, false, ERANGE},
    {nullptr, 0.0f, -1, 10, true, EINVAL},
    {" -3,25x", -3.25f, 6, 10, true, 0},
    {"+25e-1!", 2.5f, 6, 10, true, 0},
    {"-0,5", -0.5f, -1, 10, true, 0},
    {"no digits", 0.0f, 0, 10, true, 0},
    {"12.5!", 12.0f, 2, 10, true, 0},
    {"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, true, ERANGE},
    {"-1e-9000!", -0.0f, 8, 10, true, ERANGE},
};

constexpr Example<char, std::int64_t> Inputsstrtoi64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, std::int64_t> Inputsstrtoi64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, true, 0},
    {"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, long> Inputsstrtol_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"2147483647", 2147483647, 10, 10, false, 0},
    {"2147483648!", 2147483647, 10, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), 11, 10, false, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), 11, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"2147483647", 2147483647, 10, 10, true, 0},
    {"2147483648!", 2147483647, 10, 10, true, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), 11, 10, true, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), 11, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, long double> Inputsstrtold_l[] =
{
    {nullptr, 0.0L, -1, 10, false, EINVAL},
    {" -3.25x", -3.25L, 6, 10, false, 0},
    {"+25e-1!", 2.5L, 6, 10, false, 0},
    {"-0.5", -0.5L, -1, 10, false, 0},
    {"no digits", 0.0L, 0, 10, false, 0},
    {"12.5!", 12.5L, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0L, 8, 10, false, ERANGE},
    {nullptr, 0.0L, -1, 10, true, EINVAL},
    {" -3,25x", -3.25L, 6, 10, true, 0},
    {"+25e-1!", 2.5L, 6, 10, true, 0},
    {"-0,5", -0.5L, -1, 10, true, 0},
    {"no digits", 0.0L, 0, 10, true, 0},
    {"12.5!", 12.0L, 2, 10, true, 0},
    {"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, true, ERANGE},
    {"-1e-9000!", -0.0L, 8, 10, true, ERANGE},
};

constexpr Example<char, long long> Inputsstrtoll_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, true, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, std::uint64_t> Inputsstrtoui64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, std::uint64_t> Inputsstrtoui64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, unsigned long> Inputsstrtoul_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 4294967254, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"4294967295", 4294967295, 10, 10, false, 0},
    {"4294967296!", 4294967295, 10, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", 4294967254, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"4294967295", 4294967295, 10, 10, true, 0},
    {"4294967296!", 4294967295, 10, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, unsigned long long> Inputsstrtoull_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, double> Inputswcstod_l[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25, 6, 10, false, 0},
    {L"+25e-1!", 2.5, 6, 10, false, 0},
    {L"-0.5", -0.5, -1, 10, false, 0},
    {L"no digits", 0.0, 0, 10, false, 0},
    {L"12.5!", 12.5, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0, 8, 10, false, ERANGE},
    {nullptr, 0.0, -1, 10, true, EINVAL},
    {L" -3,25x", -3.25, 6, 10, true, 0},
    {L"+25e-1!", 2.5, 6, 10, true, 0},
    {L"-0,5", -0.5, -1, 10, true, 0},
    {L"no digits", 0.0, 0, 10, true, 0},
    {L"12.5!", 12.0, 2, 10, true, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, true, ERANGE},
    {L"-1e-9000!", -0.0, 8, 10, true, ERANGE},
};

constexpr Example<wchar_t, float> Inputswcstof_l[] =
{
    {nullptr, 0.0f, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25f, 6, 10, false, 0},
    {L"+25e-1!", 2.5f, 6, 10, false, 0},
    {L"-0.5", -0.5f, -1, 10, false, 0},
    {L"no digits", 0.0f, 0, 10, false, 0},
    {L"12.5!", 12.5f, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0f, 8, 10, false, ERANGE},
    {nullptr, 0.0f, -1, 10, true, EINVAL},
    {L" -3,25x", -3.25f, 6, 10, true, 0},
    {L"+25e-1!", 2.5f, 6, 10, true, 0},
    {L"-0,5", -0.5f, -1, 10, true, 0},
    {L"no digits", 0.0f, 0, 10, true, 0},
    {L"12.5!", 12.0f, 2, 10, true, 0},
    {L"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, true, ERANGE},
    {L"-1e-9000!", -0.0f, 8, 10, true, ERANGE},
};

constexpr Example<wchar_t, std::int64_t> Inputswcstoi64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, std::int64_t> Inputswcstoi64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), 20, 10, true, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, long> Inputswcstol_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"2147483647", 2147483647, 10, 10, false, 0},
    {L"2147483648!", 2147483647, 10, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), 11, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), 11, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"2147483647", 2147483647, 10, 10, true, 0},
    {L"2147483648!", 2147483647, 10, 10, true, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), 11, 10, true, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), 11, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, long double> Inputswcstold_l[] =
{
    {nullptr, 0.0L, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25L, 6, 10, false, 0},
    {L"+25e-1!", 2.5L, 6, 10, false, 0},
    {L"-0.5", -0.5L, -1, 10, false, 0},
    {L"no digits", 0.0L, 0, 10, false, 0},
    {L"12.5!", 12.5L, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0L, 8, 10, false, ERANGE},
    {nullptr, 0.0L, -1, 10, true, EINVAL},
    {L" -3,25x", -3.25L, 6, 10, true, 0},
    {L"+25e-1!", 2.5L, 6, 10, true, 0},
    {L"-0,5", -0.5L, -1, 10, true, 0},
    {L"no digits", 0.0L, 0, 10, true, 0},
    {L"12.5!", 12.0L, 2, 10, true, 0},
    {L"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, true, ERANGE},
    {L"-1e-9000!", -0.0L, 8, 10, true, ERANGE},
};

constexpr Example<wchar_t, long long> Inputswcstoll_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, true, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, std::uint64_t> Inputswcstoui64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, std::uint64_t> Inputswcstoui64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, unsigned long> Inputswcstoul_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 4294967254, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"4294967295", 4294967295, 10, 10, false, 0},
    {L"4294967296!", 4294967295, 10, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", 4294967254, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"4294967295", 4294967295, 10, 10, true, 0},
    {L"4294967296!", 4294967295, 10, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, unsigned long long> Inputswcstoull_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, double> Inputswtof[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25, -1, 10, false, 0},
    {L"+25e-1!", 2.5, -1, 10, false, 0},
    {L"-0.5", -0.5, -1, 10, false, 0},
    {L"no digits", 0.0, -1, 10, false, 0},
    {L"12.5!", 12.5, -1, 10, false, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, false, 0},
    {L"-1e-9000!", -0.0, -1, 10, false, 0},
};

constexpr Example<wchar_t, double> Inputswtof_l[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25, -1, 10, false, 0},
    {L"+25e-1!", 2.5, -1, 10, false, 0},
    {L"-0.5", -0.5, -1, 10, false, 0},
    {L"no digits", 0.0, -1, 10, false, 0},
    {L"12.5!", 12.5, -1, 10, false, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, false, 0},
    {L"-1e-9000!", -0.0, -1, 10, false, 0},
    {nullptr, 0.0, -1, 10, true, EINVAL},
    {L" -3,25x", -3.25, -1, 10, true, 0},
    {L"+25e-1!", 2.5, -1, 10, true, 0},
    {L"-0,5", -0.5, -1, 10, true, 0},
    {L"no digits", 0.0, -1, 10, true, 0},
    {L"12.5!", 12.0, -1, 10, true, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, true, 0},
    {L"-1e-9000!", -0.0, -1, 10, true, 0},
};

constexpr Example<wchar_t, int> Inputswtoi[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"2147483647", 2147483647, -1, 10, false, 0},
    {L"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<int>::min(), -1, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<int>::min(), -1, 10, false, ERANGE},
};

constexpr Example<wchar_t, std::int64_t> Inputswtoi64[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, false, ERANGE},
};

constexpr Example<wchar_t, std::int64_t> Inputswtoi64_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, -1, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, -1, 10, true, 0},
    {L"0x2a", 0, -1, 10, true, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, true, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, true, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::int64_t>::min(), -1, 10, true, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::int64_t>::min(), -1, 10, true, ERANGE},
};

constexpr Example<wchar_t, int> Inputswtoi_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"2147483647", 2147483647, -1, 10, false, 0},
    {L"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<int>::min(), -1, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<int>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, -1, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, -1, 10, true, 0},
    {L"0x2a", 0, -1, 10, true, 0},
    {L"2147483647", 2147483647, -1, 10, true, 0},
    {L"2147483648!", 2147483647, -1, 10, true, ERANGE},
    {L"-2147483648", std::numeric_limits<int>::min(), -1, 10, true, 0},
    {L"-2147483649!", std::numeric_limits<int>::min(), -1, 10, true, ERANGE},
};

constexpr Example<wchar_t, long> Inputswtol[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"2147483647", 2147483647, -1, 10, false, 0},
    {L"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), -1, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), -1, 10, false, ERANGE},
};

constexpr Example<wchar_t, long> Inputswtol_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"2147483647", 2147483647, -1, 10, false, 0},
    {L"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), -1, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, -1, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, -1, 10, true, 0},
    {L"0x2a", 0, -1, 10, true, 0},
    {L"2147483647", 2147483647, -1, 10, true, 0},
    {L"2147483648!", 2147483647, -1, 10, true, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), -1, 10, true, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), -1, 10, true, ERANGE},
};

constexpr Example<wchar_t, long long> Inputswtoll[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, false, ERANGE},
};

constexpr Example<wchar_t, long long> Inputswtoll_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, -1, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, -1, 10, false, 0},
    {L"0x2a", 0, -1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, false, ERANGE},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, -1, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, -1, 10, true, 0},
    {L"0x2a", 0, -1, 10, true, 0},
    {L"9223372036854775807", 9223372036854775807, -1, 10, true, 0},
    {L"9223372036854775808!", 9223372036854775807, -1, 10, true, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, true, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, true, ERANGE},
};

constexpr Example<char, double> Inputsatof[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {" -3.25x", -3.25, -1, 10, false, 0},
    {"+25e-1!", 2.5, -1, 10, false, 0},
    {"-0.5", -0.5, -1, 10, false, 0},
    {"no digits", 0.0, -1, 10, false, 0},
    {"12.5!", 12.5, -1, 10, false, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), -1, 10, false, 0},
    {"-1e-9000!", -0.0, -1, 10, false, 0},
};

constexpr Example<char, int> Inputsatoi[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"2147483647", 2147483647, -1, 10, false, 0},
    {"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<int>::min(), -1, 10, false, 0},
    {"-2147483649!", std::numeric_limits<int>::min(), -1, 10, false, ERANGE},
};

constexpr Example<char, long> Inputsatol[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"2147483647", 2147483647, -1, 10, false, 0},
    {"2147483648!", 2147483647, -1, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), -1, 10, false, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), -1, 10, false, ERANGE},
};

constexpr Example<char, long long> Inputsatoll[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, -1, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, -1, 10, false, 0},
    {"0x2a", 0, -1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, -1, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, -1, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), -1, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), -1, 10, false, ERANGE},
};

constexpr Example<char, double> Inputsstrtod[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {" -3.25x", -3.25, 6, 10, false, 0},
    {"+25e-1!", 2.5, 6, 10, false, 0},
    {"-0.5", -0.5, -1, 10, false, 0},
    {"no digits", 0.0, 0, 10, false, 0},
    {"12.5!", 12.5, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0, 8, 10, false, ERANGE},
};

constexpr Example<char, float> Inputsstrtof[] =
{
    {nullptr, 0.0f, -1, 10, false, EINVAL},
    {" -3.25x", -3.25f, 6, 10, false, 0},
    {"+25e-1!", 2.5f, 6, 10, false, 0},
    {"-0.5", -0.5f, -1, 10, false, 0},
    {"no digits", 0.0f, 0, 10, false, 0},
    {"12.5!", 12.5f, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0f, 8, 10, false, ERANGE},
};

constexpr Example<char, long> Inputsstrtol[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"2147483647", 2147483647, 10, 10, false, 0},
    {"2147483648!", 2147483647, 10, 10, false, ERANGE},
    {"-2147483648", std::numeric_limits<long>::min(), 11, 10, false, 0},
    {"-2147483649!", std::numeric_limits<long>::min(), 11, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, long double> Inputsstrtold[] =
{
    {nullptr, 0.0L, -1, 10, false, EINVAL},
    {" -3.25x", -3.25L, 6, 10, false, 0},
    {"+25e-1!", 2.5L, 6, 10, false, 0},
    {"-0.5", -0.5L, -1, 10, false, 0},
    {"no digits", 0.0L, 0, 10, false, 0},
    {"12.5!", 12.5L, 4, 10, false, 0},
    {"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, false, ERANGE},
    {"-1e-9000!", -0.0L, 8, 10, false, ERANGE},
};

constexpr Example<char, long long> Inputsstrtoll[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, unsigned long> Inputsstrtoul[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 4294967254, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"4294967295", 4294967295, 10, 10, false, 0},
    {"4294967296!", 4294967295, 10, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, unsigned long long> Inputsstrtoull[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, double> Inputswcstod[] =
{
    {nullptr, 0.0, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25, 6, 10, false, 0},
    {L"+25e-1!", 2.5, 6, 10, false, 0},
    {L"-0.5", -0.5, -1, 10, false, 0},
    {L"no digits", 0.0, 0, 10, false, 0},
    {L"12.5!", 12.5, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<double>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0, 8, 10, false, ERANGE},
};

constexpr Example<wchar_t, float> Inputswcstof[] =
{
    {nullptr, 0.0f, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25f, 6, 10, false, 0},
    {L"+25e-1!", 2.5f, 6, 10, false, 0},
    {L"-0.5", -0.5f, -1, 10, false, 0},
    {L"no digits", 0.0f, 0, 10, false, 0},
    {L"12.5!", 12.5f, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<float>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0f, 8, 10, false, ERANGE},
};

constexpr Example<wchar_t, long> Inputswcstol[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"2147483647", 2147483647, 10, 10, false, 0},
    {L"2147483648!", 2147483647, 10, 10, false, ERANGE},
    {L"-2147483648", std::numeric_limits<long>::min(), 11, 10, false, 0},
    {L"-2147483649!", std::numeric_limits<long>::min(), 11, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, long double> Inputswcstold[] =
{
    {nullptr, 0.0L, -1, 10, false, EINVAL},
    {L" -3.25x", -3.25L, 6, 10, false, 0},
    {L"+25e-1!", 2.5L, 6, 10, false, 0},
    {L"-0.5", -0.5L, -1, 10, false, 0},
    {L"no digits", 0.0L, 0, 10, false, 0},
    {L"12.5!", 12.5L, 4, 10, false, 0},
    {L"1e9000!", std::numeric_limits<long double>::infinity(), 6, 10, false, ERANGE},
    {L"-1e-9000!", -0.0L, 8, 10, false, ERANGE},
};

constexpr Example<wchar_t, long long> Inputswcstoll[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<long long>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<long long>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, unsigned long> Inputswcstoul[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 4294967254, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"4294967295", 4294967295, 10, 10, false, 0},
    {L"4294967296!", 4294967295, 10, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, unsigned long long> Inputswcstoull[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, std::intmax_t> Inputsstrtoimax_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", -42, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, true, 0},
    {"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, std::uintmax_t> Inputsstrtoumax_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {"+17", 17, -1, 10, true, 0},
    {"  +?", 0, 0, 10, true, 0},
    {"0x2a", 0, 1, 10, true, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {"0x2a!", 42, 4, 0, true, 0},
    {"0778", 63, 3, 0, true, 0},
    {"10Z", 10, 2, 0, true, 0},
    {"+101?", 5, 4, 2, true, 0},
    {"fF?", 255, -1, 16, true, 0},
    {"Z!", 35, 1, 36, true, 0},
    {"14", 0, 0, 1, true, EINVAL},
    {"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, std::intmax_t> Inputswcstoimax_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", -42, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, true, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, true, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, true, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<wchar_t, std::uintmax_t> Inputswcstoumax_l[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
    {nullptr, 0, -1, 10, true, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, true, 0},
    {L"+17", 17, -1, 10, true, 0},
    {L"  +?", 0, 0, 10, true, 0},
    {L"0x2a", 0, 1, 10, true, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, true, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, true, ERANGE},
    {L"0x2a!", 42, 4, 0, true, 0},
    {L"0778", 63, 3, 0, true, 0},
    {L"10Z", 10, 2, 0, true, 0},
    {L"+101?", 5, 4, 2, true, 0},
    {L"fF?", 255, -1, 16, true, 0},
    {L"Z!", 35, 1, 36, true, 0},
    {L"14", 0, 0, 1, true, EINVAL},
    {L"14", 0, 0, 37, true, EINVAL},
};

constexpr Example<char, std::intmax_t> Inputsstrtoimax[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", -42, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, 0},
    {"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<char, std::uintmax_t> Inputsstrtoumax[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {"+17", 17, -1, 10, false, 0},
    {"  +?", 0, 0, 10, false, 0},
    {"0x2a", 0, 1, 10, false, 0},
    {"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {"0x2a!", 42, 4, 0, false, 0},
    {"0778", 63, 3, 0, false, 0},
    {"10Z", 10, 2, 0, false, 0},
    {"+101?", 5, 4, 2, false, 0},
    {"fF?", 255, -1, 16, false, 0},
    {"Z!", 35, 1, 36, false, 0},
    {"14", 0, 0, 1, false, EINVAL},
    {"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, std::intmax_t> Inputswcstoimax[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", -42, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"9223372036854775807", 9223372036854775807, 19, 10, false, 0},
    {L"9223372036854775808!", 9223372036854775807, 19, 10, false, ERANGE},
    {L"-9223372036854775808", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, 0},
    {L"-9223372036854775809!", std::numeric_limits<std::intmax_t>::min(), 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

constexpr Example<wchar_t, std::uintmax_t> Inputswcstoumax[] =
{
    {nullptr, 0, -1, 10, false, EINVAL},
    {L"  -42!", 18446744073709551574ULL, 5, 10, false, 0},
    {L"+17", 17, -1, 10, false, 0},
    {L"  +?", 0, 0, 10, false, 0},
    {L"0x2a", 0, 1, 10, false, 0},
    {L"18446744073709551615", 18446744073709551615ULL, 20, 10, false, 0},
    {L"18446744073709551616!", 18446744073709551615ULL, 20, 10, false, ERANGE},
    {L"0x2a!", 42, 4, 0, false, 0},
    {L"0778", 63, 3, 0, false, 0},
    {L"10Z", 10, 2, 0, false, 0},
    {L"+101?", 5, 4, 2, false, 0},
    {L"fF?", 255, -1, 16, false, 0},
    {L"Z!", 35, 1, 36, false, 0},
    {L"14", 0, 0, 1, false, EINVAL},
    {L"14", 0, 0, 37, false, EINVAL},
};

void PrimaryDecimalIntegers()
{
    ASSERT_STREQ(Api::Invokesetlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_atoi64", Inputsatoi64, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_atoi64(text).value(); });
    Check("_atoi64_l", Inputsatoi64_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_atoi64_l(text, settings).value(); });
    Check("_atoi_l", Inputsatoi_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_atoi_l(text, settings).value(); });
    Check("_atol_l", Inputsatol_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_atol_l(text, settings).value(); });
    Check("_atoll_l", Inputsatoll_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_atoll_l(text, settings).value(); });
    Check("_wtoi", Inputswtoi, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_wtoi(text).value(); });
    Check("_wtoi64", Inputswtoi64, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_wtoi64(text).value(); });
    Check("_wtoi64_l", Inputswtoi64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_wtoi64_l(text, settings).value(); });
    Check("_wtoi_l", Inputswtoi_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_wtoi_l(text, settings).value(); });
    Check("_wtol", Inputswtol, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_wtol(text).value(); });
    Check("_wtol_l", Inputswtol_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_wtol_l(text, settings).value(); });
    Check("_wtoll", Inputswtoll, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_wtoll(text).value(); });
    Check("_wtoll_l", Inputswtoll_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_wtoll_l(text, settings).value(); });
    Check("atoi", Inputsatoi, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invokeatoi(text).value(); });
    Check("atol", Inputsatol, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invokeatol(text).value(); });
    Check("atoll", Inputsatoll, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invokeatoll(text).value(); });
    EXPECT_EQ(Api::Invoke_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), initial);
}

void DispatchDecimalIntegers()
{
    ASSERT_STREQ(Api::Invoke_o_setlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_o_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_o_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_o_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_o_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_o__atoi64", Inputsatoi64, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_o_atoi64(text).value(); });
    Check("_o__atoi64_l", Inputsatoi64_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_o_atoi64_l(text, settings).value(); });
    Check("_o__atoi_l", Inputsatoi_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_o_atoi_l(text, settings).value(); });
    Check("_o__atol_l", Inputsatol_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_o_atol_l(text, settings).value(); });
    Check("_o__atoll_l", Inputsatoll_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_o_atoll_l(text, settings).value(); });
    Check("_o__wtoi", Inputswtoi, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_o_wtoi(text).value(); });
    Check("_o__wtoi64", Inputswtoi64, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_o_wtoi64(text).value(); });
    Check("_o__wtoi64_l", Inputswtoi64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_o_wtoi64_l(text, settings).value(); });
    Check("_o__wtoi_l", Inputswtoi_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_o_wtoi_l(text, settings).value(); });
    Check("_o__wtol", Inputswtol, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_o_wtol(text).value(); });
    Check("_o__wtol_l", Inputswtol_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_o_wtol_l(text, settings).value(); });
    Check("_o__wtoll", Inputswtoll, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_o_wtoll(text).value(); });
    Check("_o__wtoll_l", Inputswtoll_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_o_wtoll_l(text, settings).value(); });
    Check("_o_atoi", Inputsatoi, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_o_atoi(text).value(); });
    Check("_o_atol", Inputsatol, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_o_atol(text).value(); });
    Check("_o_atoll", Inputsatoll, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_o_atoll(text).value(); });
    EXPECT_EQ(Api::Invoke_o_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), initial);
}

int NumberDecimalIntegers()
{
    PrimaryDecimalIntegers();
    DispatchDecimalIntegers();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterNumberDecimalIntegers("NumberDecimalIntegers", &NumberDecimalIntegers);

TEST(Func_Arguments_UcrtNumbers, DecimalIntegers)
{
    const auto child = Fix::RunSelfChildProbe("NumberDecimalIntegers", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

void PrimaryIntegerRadix()
{
    ASSERT_STREQ(Api::Invokesetlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_strtoi64", Inputsstrtoi64, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_strtoi64(text, end, radix).value(); });
    Check("_strtoi64_l", Inputsstrtoi64_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoi64_l(text, end, radix, settings).value(); });
    Check("_strtoimax_l", Inputsstrtoimax_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoimax_l(text, end, radix, settings).value(); });
    Check("_strtol_l", Inputsstrtol_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtol_l(text, end, radix, settings).value(); });
    Check("_strtoll_l", Inputsstrtoll_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoll_l(text, end, radix, settings).value(); });
    Check("_strtoui64", Inputsstrtoui64, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_strtoui64(text, end, radix).value(); });
    Check("_strtoui64_l", Inputsstrtoui64_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoui64_l(text, end, radix, settings).value(); });
    Check("_strtoul_l", Inputsstrtoul_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoul_l(text, end, radix, settings).value(); });
    Check("_strtoull_l", Inputsstrtoull_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoull_l(text, end, radix, settings).value(); });
    Check("_strtoumax_l", Inputsstrtoumax_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_strtoumax_l(text, end, radix, settings).value(); });
    Check("_wcstoi64", Inputswcstoi64, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_wcstoi64(text, end, radix).value(); });
    Check("_wcstoi64_l", Inputswcstoi64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoi64_l(text, end, radix, settings).value(); });
    Check("_wcstoimax_l", Inputswcstoimax_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoimax_l(text, end, radix, settings).value(); });
    Check("_wcstol_l", Inputswcstol_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstol_l(text, end, radix, settings).value(); });
    Check("_wcstoll_l", Inputswcstoll_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoll_l(text, end, radix, settings).value(); });
    Check("_wcstoui64", Inputswcstoui64, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_wcstoui64(text, end, radix).value(); });
    Check("_wcstoui64_l", Inputswcstoui64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoui64_l(text, end, radix, settings).value(); });
    Check("_wcstoul_l", Inputswcstoul_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoul_l(text, end, radix, settings).value(); });
    Check("_wcstoull_l", Inputswcstoull_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoull_l(text, end, radix, settings).value(); });
    Check("_wcstoumax_l", Inputswcstoumax_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_wcstoumax_l(text, end, radix, settings).value(); });
    Check("strtoimax", Inputsstrtoimax, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtoimax(text, end, radix).value(); });
    Check("strtol", Inputsstrtol, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtol(text, end, radix).value(); });
    Check("strtoll", Inputsstrtoll, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtoll(text, end, radix).value(); });
    Check("strtoul", Inputsstrtoul, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtoul(text, end, radix).value(); });
    Check("strtoull", Inputsstrtoull, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtoull(text, end, radix).value(); });
    Check("strtoumax", Inputsstrtoumax, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invokestrtoumax(text, end, radix).value(); });
    Check("wcstoimax", Inputswcstoimax, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstoimax(text, end, radix).value(); });
    Check("wcstol", Inputswcstol, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstol(text, end, radix).value(); });
    Check("wcstoll", Inputswcstoll, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstoll(text, end, radix).value(); });
    Check("wcstoul", Inputswcstoul, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstoul(text, end, radix).value(); });
    Check("wcstoull", Inputswcstoull, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstoull(text, end, radix).value(); });
    Check("wcstoumax", Inputswcstoumax, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invokewcstoumax(text, end, radix).value(); });
    EXPECT_EQ(Api::Invoke_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), initial);
}

void DispatchIntegerRadix()
{
    ASSERT_STREQ(Api::Invoke_o_setlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_o_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_o_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_o_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_o_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_o__strtoi64", Inputsstrtoi64, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtoi64(text, end, radix).value(); });
    Check("_o__strtoi64_l", Inputsstrtoi64_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtoi64_l(text, end, radix, settings).value(); });
    Check("_o__strtol_l", Inputsstrtol_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtol_l(text, end, radix, settings).value(); });
    Check("_o__strtoll_l", Inputsstrtoll_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtoll_l(text, end, radix, settings).value(); });
    Check("_o__strtoui64", Inputsstrtoui64, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtoui64(text, end, radix).value(); });
    Check("_o__strtoui64_l", Inputsstrtoui64_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtoui64_l(text, end, radix, settings).value(); });
    Check("_o__strtoul_l", Inputsstrtoul_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtoul_l(text, end, radix, settings).value(); });
    Check("_o__strtoull_l", Inputsstrtoull_l, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t settings)
        { return Api::Invoke_o_strtoull_l(text, end, radix, settings).value(); });
    Check("_o__wcstoi64", Inputswcstoi64, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstoi64(text, end, radix).value(); });
    Check("_o__wcstoi64_l", Inputswcstoi64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstoi64_l(text, end, radix, settings).value(); });
    Check("_o__wcstol_l", Inputswcstol_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstol_l(text, end, radix, settings).value(); });
    Check("_o__wcstoll_l", Inputswcstoll_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstoll_l(text, end, radix, settings).value(); });
    Check("_o__wcstoui64", Inputswcstoui64, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstoui64(text, end, radix).value(); });
    Check("_o__wcstoui64_l", Inputswcstoui64_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstoui64_l(text, end, radix, settings).value(); });
    Check("_o__wcstoul_l", Inputswcstoul_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstoul_l(text, end, radix, settings).value(); });
    Check("_o__wcstoull_l", Inputswcstoull_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t settings)
        { return Api::Invoke_o_wcstoull_l(text, end, radix, settings).value(); });
    Check("_o_strtol", Inputsstrtol, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtol(text, end, radix).value(); });
    Check("_o_strtoll", Inputsstrtoll, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtoll(text, end, radix).value(); });
    Check("_o_strtoul", Inputsstrtoul, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtoul(text, end, radix).value(); });
    Check("_o_strtoull", Inputsstrtoull, locale.get(), error,
        [](const char* text, char** end, int radix, _locale_t)
        { return Api::Invoke_o_strtoull(text, end, radix).value(); });
    Check("_o_wcstol", Inputswcstol, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstol(text, end, radix).value(); });
    Check("_o_wcstoll", Inputswcstoll, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstoll(text, end, radix).value(); });
    Check("_o_wcstoul", Inputswcstoul, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstoul(text, end, radix).value(); });
    Check("_o_wcstoull", Inputswcstoull, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int radix, _locale_t)
        { return Api::Invoke_o_wcstoull(text, end, radix).value(); });
    EXPECT_EQ(Api::Invoke_o_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), initial);
}

int NumberIntegerRadix()
{
    PrimaryIntegerRadix();
    DispatchIntegerRadix();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterNumberIntegerRadix("NumberIntegerRadix", &NumberIntegerRadix);

TEST(Func_Arguments_UcrtNumbers, IntegerRadix)
{
    const auto child = Fix::RunSelfChildProbe("NumberIntegerRadix", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

void PrimaryRealNumbers()
{
    ASSERT_STREQ(Api::Invokesetlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_atof_l", Inputsatof_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_atof_l(text, settings).value(); });
    Check("_strtod_l", Inputsstrtod_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_strtod_l(text, end, settings).value(); });
    Check("_strtof_l", Inputsstrtof_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_strtof_l(text, end, settings).value(); });
    Check("_strtold_l", Inputsstrtold_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_strtold_l(text, end, settings).value(); });
    Check("_wcstod_l", Inputswcstod_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_wcstod_l(text, end, settings).value(); });
    Check("_wcstof_l", Inputswcstof_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_wcstof_l(text, end, settings).value(); });
    Check("_wcstold_l", Inputswcstold_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_wcstold_l(text, end, settings).value(); });
    Check("_wtof", Inputswtof, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_wtof(text).value(); });
    Check("_wtof_l", Inputswtof_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_wtof_l(text, settings).value(); });
    Check("atof", Inputsatof, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invokeatof(text).value(); });
    Check("strtod", Inputsstrtod, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invokestrtod(text, end).value(); });
    Check("strtof", Inputsstrtof, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invokestrtof(text, end).value(); });
    Check("strtold", Inputsstrtold, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invokestrtold(text, end).value(); });
    Check("wcstod", Inputswcstod, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invokewcstod(text, end).value(); });
    Check("wcstof", Inputswcstof, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invokewcstof(text, end).value(); });
    Check("wcstold", Inputswcstold, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invokewcstold(text, end).value(); });
    EXPECT_EQ(Api::Invoke_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), initial);
}

void DispatchRealNumbers()
{
    ASSERT_STREQ(Api::Invoke_o_setlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_o_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_o_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_o_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_o_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    Check("_o__atof_l", Inputsatof_l, locale.get(), error,
        [](const char* text, char**, int, _locale_t settings)
        { return Api::Invoke_o_atof_l(text, settings).value(); });
    Check("_o__strtod_l", Inputsstrtod_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_o_strtod_l(text, end, settings).value(); });
    Check("_o__strtof_l", Inputsstrtof_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_o_strtof_l(text, end, settings).value(); });
    Check("_o__strtold_l", Inputsstrtold_l, locale.get(), error,
        [](const char* text, char** end, int, _locale_t settings)
        { return Api::Invoke_o_strtold_l(text, end, settings).value(); });
    Check("_o__wcstod_l", Inputswcstod_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_o_wcstod_l(text, end, settings).value(); });
    Check("_o__wcstof_l", Inputswcstof_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_o_wcstof_l(text, end, settings).value(); });
    Check("_o__wcstold_l", Inputswcstold_l, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t settings)
        { return Api::Invoke_o_wcstold_l(text, end, settings).value(); });
    Check("_o__wtof", Inputswtof, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t)
        { return Api::Invoke_o_wtof(text).value(); });
    Check("_o__wtof_l", Inputswtof_l, locale.get(), error,
        [](const wchar_t* text, wchar_t**, int, _locale_t settings)
        { return Api::Invoke_o_wtof_l(text, settings).value(); });
    Check("_o_atof", Inputsatof, locale.get(), error,
        [](const char* text, char**, int, _locale_t)
        { return Api::Invoke_o_atof(text).value(); });
    Check("_o_strtod", Inputsstrtod, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invoke_o_strtod(text, end).value(); });
    Check("_o_strtof", Inputsstrtof, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invoke_o_strtof(text, end).value(); });
    Check("_o_strtold", Inputsstrtold, locale.get(), error,
        [](const char* text, char** end, int, _locale_t)
        { return Api::Invoke_o_strtold(text, end).value(); });
    Check("_o_wcstod", Inputswcstod, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invoke_o_wcstod(text, end).value(); });
    Check("_o_wcstof", Inputswcstof, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invoke_o_wcstof(text, end).value(); });
    Check("_o_wcstold", Inputswcstold, locale.get(), error,
        [](const wchar_t* text, wchar_t** end, int, _locale_t)
        { return Api::Invoke_o_wcstold(text, end).value(); });
    EXPECT_EQ(Api::Invoke_o_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), initial);
}

int NumberRealNumbers()
{
    PrimaryRealNumbers();
    DispatchRealNumbers();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterNumberRealNumbers("NumberRealNumbers", &NumberRealNumbers);

TEST(Func_Arguments_UcrtNumbers, RealNumbers)
{
    const auto child = Fix::RunSelfChildProbe("NumberRealNumbers", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

void PrimaryResultStructs()
{
    ASSERT_STREQ(Api::Invokesetlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    CheckResult<_CRT_DOUBLE>("_atodbl", Inputsatodbl, locale.get(), error,
        [](_CRT_DOUBLE* result, char* text, _locale_t)
        { return Api::Invoke_atodbl(result, text).value(); });
    CheckResult<_CRT_DOUBLE>("_atodbl_l", Inputsatodbl_l, locale.get(), error,
        [](_CRT_DOUBLE* result, char* text, _locale_t settings)
        { return Api::Invoke_atodbl_l(result, text, settings).value(); });
    CheckResult<_CRT_FLOAT>("_atoflt", Inputsatodbl, locale.get(), error,
        [](_CRT_FLOAT* result, char* text, _locale_t)
        { return Api::Invoke_atoflt(result, text).value(); });
    CheckResult<_CRT_FLOAT>("_atoflt_l", Inputsatodbl_l, locale.get(), error,
        [](_CRT_FLOAT* result, char* text, _locale_t settings)
        { return Api::Invoke_atoflt_l(result, text, settings).value(); });
    CheckResult<_LDOUBLE>("_atoldbl", Inputsatoldbl, locale.get(), error,
        [](_LDOUBLE* result, char* text, _locale_t)
        { return Api::Invoke_atoldbl(result, text).value(); });
    CheckResult<_LDOUBLE>("_atoldbl_l", Inputsatoldbl_l, locale.get(), error,
        [](_LDOUBLE* result, char* text, _locale_t settings)
        { return Api::Invoke_atoldbl_l(result, text, settings).value(); });
    EXPECT_EQ(Api::Invoke_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_get_thread_local_invalid_parameter_handler().value(), initial);
}

void DispatchResultStructs()
{
    ASSERT_STREQ(Api::Invoke_o_setlocale(LC_ALL, "C").value(), "C");
    const auto sample = Api::Invoke_o_create_locale(LC_ALL, "de-DE").value();
    ASSERT_NE(sample, nullptr);
    const auto release = [](_locale_t handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(sample, release);
    int* const error = Api::Invoke_o_errno().value();
    ASSERT_NE(error, nullptr);
    const auto initial = Api::Invoke_o_get_thread_local_invalid_parameter_handler().value();
    const auto saved = Api::Invoke_o_set_thread_local_invalid_parameter_handler(&CountInvalid).value();
    EXPECT_EQ(saved, initial);
    ASSERT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), &CountInvalid);
    CheckResult<_CRT_DOUBLE>("_o__atodbl", Inputsatodbl, locale.get(), error,
        [](_CRT_DOUBLE* result, char* text, _locale_t)
        { return Api::Invoke_o_atodbl(result, text).value(); });
    CheckResult<_CRT_DOUBLE>("_o__atodbl_l", Inputsatodbl_l, locale.get(), error,
        [](_CRT_DOUBLE* result, char* text, _locale_t settings)
        { return Api::Invoke_o_atodbl_l(result, text, settings).value(); });
    CheckResult<_CRT_FLOAT>("_o__atoflt", Inputsatodbl, locale.get(), error,
        [](_CRT_FLOAT* result, char* text, _locale_t)
        { return Api::Invoke_o_atoflt(result, text).value(); });
    CheckResult<_CRT_FLOAT>("_o__atoflt_l", Inputsatodbl_l, locale.get(), error,
        [](_CRT_FLOAT* result, char* text, _locale_t settings)
        { return Api::Invoke_o_atoflt_l(result, text, settings).value(); });
    CheckResult<_LDOUBLE>("_o__atoldbl", Inputsatoldbl, locale.get(), error,
        [](_LDOUBLE* result, char* text, _locale_t)
        { return Api::Invoke_o_atoldbl(result, text).value(); });
    CheckResult<_LDOUBLE>("_o__atoldbl_l", Inputsatoldbl_l, locale.get(), error,
        [](_LDOUBLE* result, char* text, _locale_t settings)
        { return Api::Invoke_o_atoldbl_l(result, text, settings).value(); });
    EXPECT_EQ(Api::Invoke_o_set_thread_local_invalid_parameter_handler(saved).value(), &CountInvalid);
    EXPECT_EQ(Api::Invoke_o_get_thread_local_invalid_parameter_handler().value(), initial);
}

int NumberResultStructs()
{
    PrimaryResultStructs();
    DispatchResultStructs();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterNumberResultStructs("NumberResultStructs", &NumberResultStructs);

TEST(Func_Arguments_UcrtNumbers, ResultStructs)
{
    const auto child = Fix::RunSelfChildProbe("NumberResultStructs", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

} // namespace
