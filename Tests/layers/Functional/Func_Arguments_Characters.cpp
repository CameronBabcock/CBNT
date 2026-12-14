/// @file Func_Arguments_Characters.cpp
/// @brief Character classification, navigation, script comparison and exact string bounds.
#include <gtest/gtest.h>
#include <Layers/KernelBaseExports.h>
#include <Layers/Kernel32Exports.h>
#include <Layers/User32Exports.h>
#include <Layers/ShlwApiExports.h>
#include <combaseapi.h>
#include <array>
#include <bit>
#include <cstdint>
#include <string_view>
#include <type_traits>

#pragma comment(lib, "ole32.lib")

namespace
{
namespace Base = CbNt::Layers::KernelBase;
namespace Kernel = CbNt::Layers::Kernel32;
namespace Ui = CbNt::Layers::User32;
namespace Shell = CbNt::Layers::ShlwApi;

struct Character final
{
    char ascii;
    int alpha;
    int alnum;
    int lower;
    int upper;
    int space;
};

TEST(Func_Arguments_Characters, Classification)
{
    constexpr Character examples[]{
        { 'A', 1, 1, 0, 1, 0 },
        { 'r', 1, 1, 1, 0, 0 },
        { '7', 0, 1, 0, 0, 0 },
        { '!', 0, 0, 0, 0, 0 },
        { ' ', 0, 0, 0, 0, 1 },
        { '\t', 0, 0, 0, 0, 1 },
        { '\0', 0, 0, 0, 0, 0 },
    };
    for (const auto& sample : examples)
    {
        const auto ch = sample.ascii;
        const auto wc = static_cast<wchar_t>(ch);
        SCOPED_TRACE(static_cast<int>(ch));
        EXPECT_EQ(Base::InvokeIsCharAlphaA(ch).value(), sample.alpha);
        EXPECT_EQ(Base::InvokeIsCharAlphaW(wc).value(), sample.alpha);
        EXPECT_EQ(Ui::InvokeIsCharAlphaA(ch).value(), sample.alpha);
        EXPECT_EQ(Ui::InvokeIsCharAlphaW(wc).value(), sample.alpha);
        EXPECT_EQ(Base::InvokeIsCharAlphaNumericA(ch).value(), sample.alnum);
        EXPECT_EQ(Base::InvokeIsCharAlphaNumericW(wc).value(), sample.alnum);
        EXPECT_EQ(Ui::InvokeIsCharAlphaNumericA(ch).value(), sample.alnum);
        EXPECT_EQ(Ui::InvokeIsCharAlphaNumericW(wc).value(), sample.alnum);
        EXPECT_EQ(Base::InvokeIsCharLowerA(ch).value(), sample.lower);
        EXPECT_EQ(Base::InvokeIsCharLowerW(wc).value(), sample.lower);
        EXPECT_EQ(Ui::InvokeIsCharLowerA(ch).value(), sample.lower);
        EXPECT_EQ(Ui::InvokeIsCharLowerW(wc).value(), sample.lower);
        EXPECT_EQ(Base::InvokeIsCharUpperA(ch).value(), sample.upper);
        EXPECT_EQ(Base::InvokeIsCharUpperW(wc).value(), sample.upper);
        EXPECT_EQ(Ui::InvokeIsCharUpperA(ch).value(), sample.upper);
        EXPECT_EQ(Ui::InvokeIsCharUpperW(wc).value(), sample.upper);
        EXPECT_EQ(Base::InvokeIsCharSpaceA(ch).value(), sample.space);
        EXPECT_EQ(Base::InvokeIsCharSpaceW(wc).value(), sample.space);
        EXPECT_EQ(Shell::InvokeIsCharSpaceA(ch).value(), sample.space);
        EXPECT_EQ(Shell::InvokeIsCharSpaceW(wc).value(), sample.space);
    }
}

TEST(Func_Arguments_Characters, WideClasses)
{
    struct Sample final
    {
        wchar_t code;
        bool blank;
        bool control;
        bool digit;
        bool punct;
        bool hex;
    };
    constexpr Sample examples[]{
        { L'\0', false, true, false, false, false },
        { L'\t', true, true, false, false, false },
        { L'\n', false, true, false, false, false },
        { L' ', true, false, false, false, false },
        { L'!', false, false, false, true, false },
        { L'0', false, false, true, false, true },
        { L'9', false, false, true, false, true },
        { L'F', false, false, false, false, true },
        { L'g', false, false, false, false, false },
        { L'\x007f', false, true, false, false, false },
        { L'\x00a0', true, false, false, false, false },
        { L'\x3000', true, false, false, false, false },
        { L'\xff16', false, false, true, false, true },
    };
    for (const auto& sample : examples)
    {
        const auto code = sample.code;
        SCOPED_TRACE(static_cast<unsigned>(code));
        EXPECT_EQ(Base::InvokeIsCharBlankW(code).value(), static_cast<int>(sample.blank));
        EXPECT_EQ(Base::InvokeIsCharCntrlW(code).value(), static_cast<int>(sample.control));
        EXPECT_EQ(Base::InvokeIsCharDigitW(code).value(), static_cast<int>(sample.digit));
        EXPECT_EQ(Base::InvokeIsCharPunctW(code).value(), static_cast<int>(sample.punct));
        EXPECT_EQ(Base::InvokeIsCharXDigitW(code).value(), static_cast<int>(sample.hex));
    }
}

template <typename Call>
void CheckScripts(Call invoke)
{
    constexpr wchar_t locales[] = L"Hani;Kana;";
    constexpr wchar_t mixed[] = L"Kana;Latn;";
    const auto check = [invoke](std::uint32_t flags, const wchar_t* supported, int size,
        const wchar_t* requested, int length, int expected, DWORD error)
    {
        SCOPED_TRACE(flags);
        SCOPED_TRACE(size);
        SCOPED_TRACE(length);
        ::SetLastError(ERROR_SUCCESS);
        const auto result = invoke(flags, supported, size, requested, length);
        const auto observed = ::GetLastError();
        EXPECT_EQ(result.value(), expected);
        if (expected == FALSE)
        {
            EXPECT_EQ(observed, error);
        }
    };
    check(0, locales, -1, L"Kana;", -1, TRUE, ERROR_SUCCESS);
    check(0, locales, 10, mixed, 5, TRUE, ERROR_SUCCESS);
    check(0, locales, 5, mixed, 5, FALSE, ERROR_SUCCESS);
    check(0, locales, -1, mixed, -1, FALSE, ERROR_SUCCESS);
    check(VS_ALLOW_LATIN, locales, 10, mixed, 10, TRUE, ERROR_SUCCESS);
    check(VS_ALLOW_LATIN, locales, -1, L"Cyrl;", -1, FALSE, ERROR_SUCCESS);
    check(2, locales, -1, mixed, -1, FALSE, ERROR_INVALID_FLAGS);
    check(0, nullptr, -1, mixed, -1, FALSE, ERROR_INVALID_PARAMETER);
    check(0, locales, -1, nullptr, -1, FALSE, ERROR_INVALID_PARAMETER);
    check(0, locales, -2, mixed, -1, FALSE, ERROR_INVALID_PARAMETER);
    check(0, locales, -1, mixed, -2, FALSE, ERROR_INVALID_PARAMETER);
    check(0, locales, -1, L"Cyrl", 4, FALSE, ERROR_INVALID_PARAMETER);
}

TEST(Func_Arguments_Characters, ScriptLists)
{
    CheckScripts(Base::InvokeVerifyScripts);
    CheckScripts(Kernel::InvokeVerifyScripts);
}

TEST(Func_Arguments_Characters, CodePage)
{
    CPINFO info{};
    ASSERT_NE(::GetCPInfo(CP_ACP, &info), FALSE);
    for (const auto value : { 0x00, 0x41, 0x80, 0x81, 0x9f, 0xa0, 0xe0, 0xfc, 0xfd, 0xff })
    {
        const auto byte = static_cast<BYTE>(value);
        bool lead = false;
        for (std::size_t i = 0; i + 1 < std::size(info.LeadByte) && info.LeadByte[i] != 0; i += 2)
        {
            lead |= (byte >= info.LeadByte[i] && byte <= info.LeadByte[i + 1]);
        }
        SCOPED_TRACE(value);
        const int japanese = ((byte >= 0x81 && byte <= 0x9f) || (byte >= 0xe0 && byte <= 0xfc)) ? TRUE : FALSE;
        EXPECT_EQ(Base::InvokeIsDBCSLeadByte(byte).value(), static_cast<int>(lead));
        EXPECT_EQ(Kernel::InvokeIsDBCSLeadByte(byte).value(), static_cast<int>(lead));
        EXPECT_EQ(Base::InvokeIsDBCSLeadByteEx(CP_ACP, byte).value(), static_cast<int>(lead));
        EXPECT_EQ(Kernel::InvokeIsDBCSLeadByteEx(CP_ACP, byte).value(), static_cast<int>(lead));
        EXPECT_EQ(Base::InvokeIsDBCSLeadByteEx(932, byte).value(), japanese);
        EXPECT_EQ(Kernel::InvokeIsDBCSLeadByteEx(932, byte).value(), japanese);
        EXPECT_EQ(Base::InvokeIsDBCSLeadByteEx(1252, byte).value(), FALSE);
        EXPECT_EQ(Kernel::InvokeIsDBCSLeadByteEx(1252, byte).value(), FALSE);
    }
    for (const auto check : { Base::InvokeIsDBCSLeadByteEx, Kernel::InvokeIsDBCSLeadByteEx })
    {
        ::SetLastError(ERROR_SUCCESS);
        const auto result = check(0xffffffffU, 0x81U);
        const auto error = ::GetLastError();
        EXPECT_EQ(result.value(), FALSE);
        EXPECT_EQ(error, ERROR_INVALID_PARAMETER);
    }
}

template <typename Char, typename Next, typename Prev>
void CheckSteps(Next next, Prev prev)
{
    const Char text[]{ 'a', '5', 'Z', 0 };
    for (int pos = 0; pos <= 3; ++pos)
    {
        SCOPED_TRACE(pos);
        EXPECT_EQ(next(text + pos).value(), text + (pos == 3 ? 3 : pos + 1));
        EXPECT_EQ(prev(text, text + pos).value(), text + (pos == 0 ? 0 : pos - 1));
    }
    EXPECT_EQ(prev(text + 1, text + 1).value(), text + 1);
    EXPECT_EQ(next(text + 1).value(), text + 2);
}

template <typename Next, typename Prev>
void CheckEncodedSteps(Next next, Prev prev)
{
    // Shift-JIS 0x82 0xA0 is one character. The same bytes occupy two positions in CP1252.
    const char text[]{ '\x82', '\xa0', 'X', 0 };
    constexpr std::uint16_t sjis = 932;
    constexpr std::uint16_t western = 1252;
    EXPECT_EQ(next(sjis, text, 0).value(), text + 2);
    EXPECT_EQ(next(western, text, 0).value(), text + 1);
    EXPECT_EQ(prev(sjis, text, text + 2, 0).value(), text);
    EXPECT_EQ(prev(western, text, text + 2, 0).value(), text + 1);
    EXPECT_EQ(next(sjis, text + 2, 0).value(), text + 3);
    EXPECT_EQ(next(sjis, text + 3, 0).value(), text + 3);
    EXPECT_EQ(prev(sjis, text, text + 3, 0).value(), text + 2);
    EXPECT_EQ(prev(sjis, text, text, 0).value(), text);
    const char incomplete[]{ '\x82', 0 };
    EXPECT_EQ(next(sjis, incomplete, 0).value(), incomplete + 1);
    EXPECT_EQ(prev(sjis, incomplete, incomplete + 1, 0).value(), incomplete);
}

TEST(Func_Arguments_Characters, Navigation)
{
    CheckSteps<char>(Base::InvokeCharNextA, Base::InvokeCharPrevA);
    CheckSteps<wchar_t>(Base::InvokeCharNextW, Base::InvokeCharPrevW);
    CheckSteps<char>(Ui::InvokeCharNextA, Ui::InvokeCharPrevA);
    CheckSteps<wchar_t>(Ui::InvokeCharNextW, Ui::InvokeCharPrevW);
    CheckEncodedSteps(Base::InvokeCharNextExA, Base::InvokeCharPrevExA);
    CheckEncodedSteps(Ui::InvokeCharNextExA, Ui::InvokeCharPrevExA);
}

template <typename Char, typename Map, typename MapBuffer>
void CheckMapping(Map map, MapBuffer mapBuffer, Char original, Char converted)
{
    std::array<Char, 6> text{ original, '7', converted, 0, original, '!' };
    const std::array<Char, 6> expected{ converted, '7', converted, 0, original, '!' };
    EXPECT_EQ(map(text.data()).value(), text.data());
    EXPECT_EQ(text, expected);
    EXPECT_EQ(map(text.data() + 3).value(), text.data() + 3);
    EXPECT_EQ(text, expected);
    // The low-word form carries one character instead of an address to dereference.
    const auto single = std::bit_cast<Char*>(static_cast<std::uintptr_t>(original));
    const auto unchanged = std::bit_cast<Char*>(static_cast<std::uintptr_t>('7'));
    EXPECT_EQ(std::bit_cast<std::uintptr_t>(map(single).value()), static_cast<std::uintptr_t>(converted));
    EXPECT_EQ(std::bit_cast<std::uintptr_t>(map(unchanged).value()), static_cast<std::uintptr_t>('7'));
    EXPECT_EQ(map(nullptr).value(), nullptr);

    text = { original, '7', original, 0, original, '!' };
    const auto before = text;
    EXPECT_EQ(mapBuffer(text.data(), 0).value(), 0U);
    EXPECT_EQ(text, before);
    const std::array<Char, 6> prefix{ converted, '7', original, 0, original, '!' };
    EXPECT_EQ(mapBuffer(text.data(), 2).value(), 2U);
    EXPECT_EQ(text, prefix);
    const std::array<Char, 6> counted{ converted, '7', converted, 0, converted, '!' };
    EXPECT_EQ(mapBuffer(text.data(), 5).value(), 5U);
    EXPECT_EQ(text, counted);
}

TEST(Func_Arguments_Characters, Mapping)
{
    CheckMapping(Base::InvokeCharLowerA, Base::InvokeCharLowerBuffA, 'R', 'r');
    CheckMapping(Base::InvokeCharLowerW, Base::InvokeCharLowerBuffW, L'R', L'r');
    CheckMapping(Base::InvokeCharUpperA, Base::InvokeCharUpperBuffA, 'r', 'R');
    CheckMapping(Base::InvokeCharUpperW, Base::InvokeCharUpperBuffW, L'r', L'R');
    CheckMapping(Ui::InvokeCharLowerA, Ui::InvokeCharLowerBuffA, 'R', 'r');
    CheckMapping(Ui::InvokeCharLowerW, Ui::InvokeCharLowerBuffW, L'R', L'r');
    CheckMapping(Ui::InvokeCharUpperA, Ui::InvokeCharUpperBuffA, 'r', 'R');
    CheckMapping(Ui::InvokeCharUpperW, Ui::InvokeCharUpperBuffW, L'r', L'R');
}

template <typename Char, typename Compare, typename Fold>
void CheckComparison(Compare compare, Fold fold)
{
    constexpr Char first[]{ 'A', '1', 0, '9', 0 };
    constexpr Char same[]{ 'A', '1', 0 };
    constexpr Char lower[]{ 'a', '1', 0 };
    constexpr Char last[]{ 'A', '9', 0 };
    constexpr Char empty[]{ 0 };
    EXPECT_EQ(compare(first, same).value(), 0);
    EXPECT_EQ(fold(first, same).value(), 0);
    EXPECT_EQ(compare(first, last).value(), -1);
    EXPECT_EQ(fold(first, last).value(), -1);
    EXPECT_EQ(compare(last, first).value(), 1);
    EXPECT_EQ(fold(last, first).value(), 1);
    EXPECT_EQ(compare(empty, same).value(), -1);
    EXPECT_EQ(fold(empty, same).value(), -1);
    EXPECT_EQ(compare(same, empty).value(), 1);
    EXPECT_EQ(fold(same, empty).value(), 1);
    EXPECT_EQ(fold(first, lower).value(), 0);
    // Case-sensitive collation order is locale-specific.
    const int collation = ::CompareStringW(LOCALE_USER_DEFAULT, 0, L"A1", -1, L"a1", -1);
    ASSERT_NE(collation, 0);
    EXPECT_EQ(compare(first, lower).value(), collation - CSTR_EQUAL);
    EXPECT_EQ(compare(nullptr, same).value(), -1);
    EXPECT_EQ(fold(nullptr, same).value(), -1);
    EXPECT_EQ(compare(same, nullptr).value(), 1);
    EXPECT_EQ(fold(same, nullptr).value(), 1);
    EXPECT_EQ(compare(nullptr, nullptr).value(), 0);
    EXPECT_EQ(fold(nullptr, nullptr).value(), 0);
}

TEST(Func_Arguments_Characters, StringOrder)
{
    CheckComparison<char>(Base::Invokelstrcmp, Base::Invokelstrcmpi);
    CheckComparison<char>(Base::InvokelstrcmpA, Base::InvokelstrcmpiA);
    CheckComparison<wchar_t>(Base::InvokelstrcmpW, Base::InvokelstrcmpiW);
    CheckComparison<char>(Kernel::Invokelstrcmp, Kernel::Invokelstrcmpi);
    CheckComparison<char>(Kernel::InvokelstrcmpA, Kernel::InvokelstrcmpiA);
    CheckComparison<wchar_t>(Kernel::InvokelstrcmpW, Kernel::InvokelstrcmpiW);
}

template <typename Char, typename Length, typename Copy>
void CheckLimit(Length length, Copy copy)
{
    constexpr Char input[]{ 'Q', '2', 'x', 0, '9', 0 };
    constexpr Char empty[]{ 0 };
    EXPECT_EQ(length(input).value(), 3);
    EXPECT_EQ(length(input + 1).value(), 2);
    EXPECT_EQ(length(empty).value(), 0);
    EXPECT_EQ(length(nullptr).value(), 0);
    const auto check = [copy](const Char* source, int size, std::array<Char, 6> expected)
    {
        SCOPED_TRACE(size);
        std::array<Char, 6> output{ '@', '@', '@', '@', '@', '@' };
        EXPECT_EQ(copy(output.data() + 1, source, size).value(), output.data() + 1);
        EXPECT_EQ(output, expected);
    };
    check(input, 0, { '@', '@', '@', '@', '@', '@' });
    check(input, 1, { '@', 0, '@', '@', '@', '@' });
    check(input, 3, { '@', 'Q', '2', 0, '@', '@' });
    check(input, 4, { '@', 'Q', '2', 'x', 0, '@' });
    check(empty, 4, { '@', 0, '@', '@', '@', '@' });
}

TEST(Func_Arguments_Characters, CopyLimit)
{
    CheckLimit<char>(Base::Invokelstrlen, Base::Invokelstrcpyn);
    CheckLimit<char>(Base::InvokelstrlenA, Base::InvokelstrcpynA);
    CheckLimit<wchar_t>(Base::InvokelstrlenW, Base::InvokelstrcpynW);
    CheckLimit<char>(Kernel::Invokelstrlen, Kernel::Invokelstrcpyn);
    CheckLimit<char>(Kernel::InvokelstrlenA, Kernel::InvokelstrcpynA);
    CheckLimit<wchar_t>(Kernel::InvokelstrlenW, Kernel::InvokelstrcpynW);
}

template <typename Char, typename Copy, typename Append>
void CheckConcatenation(Copy copy, Append append)
{
    constexpr Char initial[]{ 'B', 'r', 0, 'Z', 0 };
    constexpr Char suffix[]{ '7', '5', 0 };
    constexpr Char empty[]{ 0 };
    std::array<Char, 7> text{ '#', '#', '#', '#', '#', '#', '#' };
    auto* dst = text.data() + 1;
    const std::array<Char, 7> copied{ '#', 'B', 'r', 0, '#', '#', '#' };
    const std::array<Char, 7> joined{ '#', 'B', 'r', '7', '5', 0, '#' };
    const std::array<Char, 7> cleared{ '#', 0, 'r', '7', '5', 0, '#' };
    const std::array<Char, 7> filled{ '#', '7', '5', 0, '5', 0, '#' };
    EXPECT_EQ(copy(dst, initial).value(), dst);
    EXPECT_EQ(text, copied);
    EXPECT_EQ(append(dst, empty).value(), dst);
    EXPECT_EQ(text, copied);
    EXPECT_EQ(append(dst, suffix).value(), dst);
    EXPECT_EQ(text, joined);
    EXPECT_EQ(copy(dst, empty).value(), dst);
    EXPECT_EQ(text, cleared);
    EXPECT_EQ(append(dst, suffix).value(), dst);
    EXPECT_EQ(text, filled);
}

TEST(Func_Arguments_Characters, TerminatedDestinations)
{
    CheckConcatenation<char>(Kernel::Invokelstrcpy, Kernel::Invokelstrcat);
    CheckConcatenation<char>(Kernel::InvokelstrcpyA, Kernel::InvokelstrcatA);
    CheckConcatenation<wchar_t>(Kernel::InvokelstrcpyW, Kernel::InvokelstrcatW);
    CheckConcatenation<wchar_t>(Shell::InvokeStrCpyW, Shell::InvokeStrCatW);
}

template <typename Char, typename Strip>
void CheckAccessKey(Strip strip)
{
    std::array<Char, 6> label{ 'a', '&', 'B', 'c', 0, '#' };
    EXPECT_EQ(strip(label.data()).value(), static_cast<Char>('B'));
    EXPECT_EQ(label[0], static_cast<Char>('a'));
    EXPECT_EQ(label[1], static_cast<Char>('B'));
    EXPECT_EQ(label[2], static_cast<Char>('c'));
    EXPECT_EQ(label[3], static_cast<Char>(0));
    EXPECT_EQ(label[5], static_cast<Char>('#'));
    std::array<Char, 4> plain{ 'T', '1', 0, '#' };
    const auto before = plain;
    EXPECT_EQ(strip(plain.data()).value(), static_cast<Char>('T'));
    EXPECT_EQ(plain, before);
    std::array<Char, 2> empty{ 0, '#' };
    EXPECT_EQ(strip(empty.data()).value(), static_cast<Char>(0));
    EXPECT_EQ(empty[0], static_cast<Char>(0));
    EXPECT_EQ(empty[1], static_cast<Char>('#'));
}

TEST(Func_Arguments_Characters, MenuLabel)
{
    CheckAccessKey<char>(Shell::InvokeSHStripMneumonicA);
    CheckAccessKey<wchar_t>(Shell::InvokeSHStripMneumonicW);
}

struct TaskText final
{
    wchar_t* data{};
    TaskText() = default;
    TaskText(const TaskText&) = delete;
    TaskText& operator=(const TaskText&) = delete;
    ~TaskText() { ::CoTaskMemFree(data); }
};

TEST(Func_Arguments_Characters, IndependentText)
{
    for (const auto input : { std::string_view("Ab9"), std::string_view("") })
    {
        TaskText ansi;
        TaskText wide;
        const wchar_t* expected = input.empty() ? L"" : L"Ab9";
        ASSERT_EQ(Shell::InvokeSHStrDupA(input.data(), &ansi.data).value(), S_OK);
        ASSERT_EQ(Shell::InvokeSHStrDupW(expected, &wide.data).value(), S_OK);
        ASSERT_NE(ansi.data, nullptr);
        ASSERT_NE(wide.data, nullptr);
        ASSERT_NE(ansi.data, wide.data);
        ASSERT_NE(wide.data, expected);
        EXPECT_STREQ(ansi.data, expected);
        EXPECT_STREQ(wide.data, expected);
        if (!input.empty())
        {
            ansi.data[1] = L'X';
            EXPECT_STREQ(ansi.data, L"AX9");
            EXPECT_STREQ(wide.data, L"Ab9");
            EXPECT_STREQ(expected, L"Ab9");
        }
    }
}

TEST(Func_Arguments_Characters, FindBytes)
{
    char text[]{ 'Q', 'a', 'B', 'a', 0, 'a', 0 };
    for (const auto multibyte : { 0, 1 })
    {
        EXPECT_EQ(Base::InvokeStrChrA_MB(text, 'Q', multibyte).value(), text);
        EXPECT_EQ(Base::InvokeStrChrA_MB(text, 'a', multibyte).value(), text + 1);
        EXPECT_EQ(Base::InvokeStrChrA_MB(text + 2, 'a', multibyte).value(), text + 3);
        EXPECT_EQ(Base::InvokeStrChrA_MB(text, 'z', multibyte).value(), nullptr);
        EXPECT_EQ(Base::InvokeStrChrA_MB(text, 0, multibyte).value(), nullptr);
    }
    EXPECT_STREQ(text, "QaBa");
    EXPECT_EQ(text[5], 'a');
}

template <typename Char, typename Copy>
void CheckTerminatorAddress(Copy copy)
{
    using Buffer = std::array<Char, 6>;
    constexpr Char input[]{ 'X', '3', 'y', 0, 'Z', 0 };
    const auto check = [copy](const Char* source, int capacity, std::size_t offset, const Buffer& expected)
    {
        SCOPED_TRACE(capacity);
        Buffer dest{ '#', '#', '#', '#', '#', '#' };
        auto* begin = dest.data() + 1;
        const auto result = copy(begin, source, capacity);
        ASSERT_EQ(result.value(), begin + offset);
        EXPECT_EQ(dest, expected);
        if (capacity > 0)
        {
            EXPECT_EQ(*result.value(), static_cast<Char>(0));
        }
    };
    check(input, -1, 0, { '#', '#', '#', '#', '#', '#' });
    check(input, 0, 0, { '#', '#', '#', '#', '#', '#' });
    check(input, 1, 0, { '#', 0, '#', '#', '#', '#' });
    check(input, 3, 2, { '#', 'X', '3', 0, '#', '#' });
    check(input, 4, 3, { '#', 'X', '3', 'y', 0, '#' });
    check(input + 1, 4, 2, { '#', '3', 'y', 0, '#', '#' });
    check(input + 3, 4, 0, { '#', 0, '#', '#', '#', '#' });
    check(nullptr, 4, 0, { '#', 0, '#', '#', '#', '#' });
}

TEST(Func_Arguments_Characters, TerminatorAddress)
{
    using CopyA = char*(WINAPI*)(char*, const char*, std::int32_t);
    using CopyW = wchar_t*(WINAPI*)(wchar_t*, const wchar_t*, std::int32_t);
    using Find = char*(WINAPI*)(const char*, std::uint16_t, std::int32_t);
    using CharacterTest = std::int32_t(WINAPI*)(wchar_t);
    static_assert(std::is_same_v<Base::TFnStrCpyNXA, CopyA>);
    static_assert(std::is_same_v<Base::TFnStrCpyNXW, CopyW>);
    static_assert(std::is_same_v<Base::TFnStrChrA_MB, Find>);
    static_assert(std::is_same_v<Base::TFnIsCharBlankW, CharacterTest>);
    static_assert(std::is_same_v<Base::TFnIsCharCntrlW, CharacterTest>);
    static_assert(std::is_same_v<Base::TFnIsCharDigitW, CharacterTest>);
    static_assert(std::is_same_v<Base::TFnIsCharPunctW, CharacterTest>);
    static_assert(std::is_same_v<Base::TFnIsCharXDigitW, CharacterTest>);
    CheckTerminatorAddress<char>(Base::InvokeStrCpyNXA);
    CheckTerminatorAddress<wchar_t>(Base::InvokeStrCpyNXW);
}

} // namespace
