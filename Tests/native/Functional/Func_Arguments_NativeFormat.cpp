/// @file Func_Arguments_NativeFormat.cpp
/// @brief Embedded CRT formatting and scanning with real ellipsis arguments.
#include <gtest/gtest.h>

#include "../NativeArgumentList.h"
#include <Native/NtCrt.h>

#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string_view>

namespace CbNt::Native::Tests
{
namespace
{
namespace NT = CbNt::Native;

template <typename Char, typename Call>
void CheckOutput(Call call, const Char* expected, std::size_t extent, int result, bool terminated = true)
{
    const std::basic_string_view<Char> wanted(expected);
    std::array<Char, 34U> buffer{};
    ASSERT_LE(extent + 2U, buffer.size());
    ASSERT_LE(wanted.size() + (terminated ? 1U : 0U), extent);
    buffer.fill(Char('#'));
    Char* const output = buffer.data() + 1;
    ASSERT_EQ(call(output).value(), result);
    EXPECT_TRUE(std::equal(wanted.begin(), wanted.end(), output));
    if (terminated)
        EXPECT_EQ(output[wanted.size()], Char{});
    EXPECT_EQ(buffer.front(), Char('#'));
    EXPECT_TRUE(std::all_of(output + extent, buffer.data() + buffer.size(), [](Char c) { return c == Char('#'); }));
}

template <typename Scan>
void CheckScan(int expectedEmpty, Scan scan)
{
    int decimal = 81;
    unsigned hex = 92U;
    ASSERT_EQ(scan(0U, &decimal, &hex).value(), 2);
    EXPECT_EQ(decimal, -7);
    EXPECT_EQ(hex, 42U);

    decimal = 81;
    hex = 92U;
    ASSERT_EQ(scan(1U, &decimal, &hex).value(), 1);
    EXPECT_EQ(decimal, 23);
    EXPECT_EQ(hex, 92U);

    decimal = 81;
    ASSERT_EQ(scan(2U, &decimal, &hex).value(), 0);
    EXPECT_EQ(decimal, 81);
    EXPECT_EQ(hex, 92U);
    ASSERT_EQ(scan(3U, &decimal, &hex).value(), expectedEmpty);
    EXPECT_EQ(decimal, 81);
    EXPECT_EQ(hex, 92U);
}

TEST(Func_Arguments_NativeFormat, sprintf)
{
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf(output, "%d:%04X", -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf(output, "%d:%04X", values);
            }, 0, -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf(output, "%*.*d", 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf(output, "%*.*d", values);
            }, 0, 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf(output, "");
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf(output, "", values);
            }, 0);
        }, "", 1U, 0);
}

TEST(Func_Arguments_NativeFormat, LegacyWide)
{
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_swprintf(output, L"%d:%04X", -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vswprintf(output, L"%d:%04X", values);
            }, 0, -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_swprintf(output, L"%*.*d", 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vswprintf(output, L"%*.*d", values);
            }, 0, 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_swprintf(output, L"");
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vswprintf(output, L"", values);
            }, 0);
        }, L"", 1U, 0);
}

TEST(Func_Arguments_NativeFormat, swprintf)
{
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf(output, L"%d:%04X", -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf(output, L"%*.*d", 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf(output, L"");
        }, L"", 1U, 0);
}

TEST(Func_Arguments_NativeFormat, sprintf_s)
{
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf_s(output, 8U, "%d:%04X", -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf_s(output, 8U, "%d:%04X", values);
            }, 0, -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf_s(output, 18U, "%*.*d", 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf_s(output, 18U, "%*.*d", values);
            }, 0, 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return NT::Invokesprintf_s(output, 1U, "");
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevsprintf_s(output, 1U, "", values);
            }, 0);
        }, "", 1U, 0);
}

TEST(Func_Arguments_NativeFormat, swprintf_s)
{
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf_s(output, 8U, L"%d:%04X", -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevswprintf_s(output, 8U, L"%d:%04X", values);
            }, 0, -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf_s(output, 18U, L"%*.*d", 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevswprintf_s(output, 18U, L"%*.*d", values);
            }, 0, 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invokeswprintf_s(output, 1U, L"");
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invokevswprintf_s(output, 1U, L"", values);
            }, 0);
        }, L"", 1U, 0);
}

TEST(Func_Arguments_NativeFormat, snprintf)
{
    EXPECT_EQ(NT::Invoke_snprintf(nullptr, 0U, "%d", 12345).value(), 5);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vsnprintf(nullptr, 0U, "%d", values);
        }, 0, 12345).value(), 5);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 8U, "%d:%04X", -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 8U, "%d:%04X", values);
            }, 0, -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 18U, "%*.*d", 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 18U, "%*.*d", values);
            }, 0, 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 1U, "");
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 1U, "", values);
            }, 0);
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 0U, "%d", 12345);
        }, "", 0U, -1, false);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 0U, "%d", values);
            }, 0, 12345);
        }, "", 0U, -1, false);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 3U, "%d", 12345);
        }, "123", 3U, -1, false);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 3U, "%d", values);
            }, 0, 12345);
        }, "123", 3U, -1, false);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf(output, 5U, "%d", 12345);
        }, "12345", 5U, 5, false);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf(output, 5U, "%d", values);
            }, 0, 12345);
        }, "12345", 5U, 5, false);
}

TEST(Func_Arguments_NativeFormat, snwprintf)
{
    EXPECT_EQ(NT::Invoke_snwprintf(nullptr, 0U, L"%d", 12345).value(), 5);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vsnwprintf(nullptr, 0U, L"%d", values);
        }, 0, 12345).value(), 5);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 8U, L"%d:%04X", -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 8U, L"%d:%04X", values);
            }, 0, -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 18U, L"%*.*d", 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 18U, L"%*.*d", values);
            }, 0, 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 1U, L"");
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 1U, L"", values);
            }, 0);
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 0U, L"%d", 12345);
        }, L"", 0U, -1, false);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 0U, L"%d", values);
            }, 0, 12345);
        }, L"", 0U, -1, false);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 3U, L"%d", 12345);
        }, L"123", 3U, -1, false);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 3U, L"%d", values);
            }, 0, 12345);
        }, L"123", 3U, -1, false);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf(output, 5U, L"%d", 12345);
        }, L"12345", 5U, 5, false);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf(output, 5U, L"%d", values);
            }, 0, 12345);
        }, L"12345", 5U, 5, false);
}

TEST(Func_Arguments_NativeFormat, snprintf_s)
{
    EXPECT_EQ(NT::Invoke_snprintf_s(nullptr, 0U, 0U, "%d", 12345).value(), 0);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vsnprintf_s(nullptr, 0U, 0U, "%d", values);
        }, 0, 12345).value(), 0);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf_s(output, 8U, 7U, "%d:%04X", -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf_s(output, 8U, 7U, "%d:%04X", values);
            }, 0, -7, 42U);
        }, "-7:002A", 8U, 7);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf_s(output, 18U, 17U, "%*.*d", 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf_s(output, 18U, 17U, "%*.*d", values);
            }, 0, 6, 3, 12);
        }, "   012", 18U, 6);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf_s(output, 1U, 0U, "");
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf_s(output, 1U, 0U, "", values);
            }, 0);
        }, "", 1U, 0);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf_s(output, 8U, 3U, "%d", 12345);
        }, "123", 8U, -1);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf_s(output, 8U, 3U, "%d", values);
            }, 0, 12345);
        }, "123", 8U, -1);
    CheckOutput([](char* output)
        {
            return NT::Invoke_snprintf_s(output, 4U, std::numeric_limits<std::size_t>::max(), "%d", 12345);
        }, "123", 4U, -1);
    CheckOutput([](char* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnprintf_s(output, 4U, std::numeric_limits<std::size_t>::max(), "%d", values);
            }, 0, 12345);
        }, "123", 4U, -1);
}

TEST(Func_Arguments_NativeFormat, snwprintf_s)
{
    EXPECT_EQ(NT::Invoke_snwprintf_s(nullptr, 0U, 0U, L"%d", 12345).value(), 0);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vsnwprintf_s(nullptr, 0U, 0U, L"%d", values);
        }, 0, 12345).value(), 0);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf_s(output, 8U, 7U, L"%d:%04X", -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf_s(output, 8U, 7U, L"%d:%04X", values);
            }, 0, -7, 42U);
        }, L"-7:002A", 8U, 7);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf_s(output, 18U, 17U, L"%*.*d", 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf_s(output, 18U, 17U, L"%*.*d", values);
            }, 0, 6, 3, 12);
        }, L"   012", 18U, 6);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf_s(output, 1U, 0U, L"");
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf_s(output, 1U, 0U, L"", values);
            }, 0);
        }, L"", 1U, 0);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf_s(output, 8U, 3U, L"%d", 12345);
        }, L"123", 8U, -1);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf_s(output, 8U, 3U, L"%d", values);
            }, 0, 12345);
        }, L"123", 8U, -1);
    CheckOutput([](wchar_t* output)
        {
            return NT::Invoke_snwprintf_s(output, 4U, std::numeric_limits<std::size_t>::max(), L"%d", 12345);
        }, L"123", 4U, -1);
    CheckOutput([](wchar_t* output)
        {
            return WithArgumentList([&](std::va_list values) noexcept
            {
                return NT::Invoke_vsnwprintf_s(output, 4U, std::numeric_limits<std::size_t>::max(), L"%d", values);
            }, 0, 12345);
        }, L"123", 4U, -1);
}

TEST(Func_Arguments_NativeFormat, RequiredLengths)
{
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscprintf("%d:%04X", values);
        }, 0, -7, 42U).value(), 7);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscprintf("%*.*d", values);
        }, 0, 6, 3, 12).value(), 6);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscprintf("", values);
        }, 0).value(), 0);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscwprintf(L"%d:%04X", values);
        }, 0, -7, 42U).value(), 7);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscwprintf(L"%*.*d", values);
        }, 0, 6, 3, 12).value(), 6);
    EXPECT_EQ(WithArgumentList([](std::va_list values) noexcept
        {
            return NT::Invoke_vscwprintf(L"", values);
        }, 0).value(), 0);
}

TEST(Func_Arguments_NativeFormat, sscanf)
{
    CheckScan(-1, [](std::size_t which, int* decimal, unsigned* hex)
    {
        constexpr std::array<const char*, 4U> input{ "-7/2a", "23/z", "?", "" };
        return NT::Invokesscanf(input[which], "%d/%x", decimal, hex);
    });
}

TEST(Func_Arguments_NativeFormat, sscanf_s)
{
    CheckScan(-1, [](std::size_t which, int* decimal, unsigned* hex)
    {
        constexpr std::array<const char*, 4U> input{ "-7/2a", "23/z", "?", "" };
        return NT::Invokesscanf_s(input[which], "%d/%x", decimal, hex);
    });
}

TEST(Func_Arguments_NativeFormat, swscanf_s)
{
    CheckScan(0, [](std::size_t which, int* decimal, unsigned* hex)
    {
        constexpr std::array<const wchar_t*, 4U> input{ L"-7/2a", L"23/z", L"?", L"" };
        return NT::Invokeswscanf_s(input[which], L"%d/%x", decimal, hex);
    });
}

TEST(Func_Arguments_NativeFormat, snscanf_s)
{
    CheckScan(0, [](std::size_t which, int* decimal, unsigned* hex)
    {
        constexpr std::array<const char*, 4U> input{ "-7/2a", "23/z", "?", "" };
        constexpr std::array<std::size_t, 4U> limits{ 5U, 4U, 1U, 1U };
        return NT::Invoke_snscanf_s(input[which], limits[which], "%d/%x", decimal, hex);
    });
    int prefix = 0;
    EXPECT_EQ(NT::Invoke_snscanf_s("7890", 2U, "%d", &prefix).value(), 1);
    EXPECT_EQ(prefix, 78);
}

TEST(Func_Arguments_NativeFormat, snwscanf_s)
{
    CheckScan(0, [](std::size_t which, int* decimal, unsigned* hex)
    {
        constexpr std::array<const wchar_t*, 4U> input{ L"-7/2a", L"23/z", L"?", L"" };
        constexpr std::array<std::size_t, 4U> limits{ 5U, 4U, 1U, 1U };
        return NT::Invoke_snwscanf_s(input[which], limits[which], L"%d/%x", decimal, hex);
    });
    int prefix = 0;
    EXPECT_EQ(NT::Invoke_snwscanf_s(L"7890", 2U, L"%d", &prefix).value(), 1);
    EXPECT_EQ(prefix, 78);
}
} // namespace
} // namespace CbNt::Native::Tests
