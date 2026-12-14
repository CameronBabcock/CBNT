/// @file Func_Arguments_Nls.cpp
/// @brief Cross-check character, locale and language data in Kernel32 and KernelBase.

#include <gtest/gtest.h>
#include "OutcomeAssertions.h"
#include "Layers/Kernel32Exports.h"
#include "Layers/KernelBaseExports.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <limits>
#include <source_location>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#pragma comment(lib, "mincore.lib")

namespace
{
namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;
constexpr std::uint32_t english = 0x0409U;
constexpr std::uint32_t french = 0x040CU;

template <typename Value, typename Error, typename Expected>
void Result(const std::expected<Value, Error>& value, Expected want,
    const std::source_location& caller = std::source_location::current())
{
    SCOPED_TRACE(caller.line());
    ASSERT_TRUE(value && *value == static_cast<Value>(want))
        << "resolved=" << static_cast<bool>(value) << " got=" << value.value_or(Value{}) << " expected=" << want;
}

template <typename Call>
void Failure(Call call, DWORD want, const std::source_location& caller = std::source_location::current())
{
    SCOPED_TRACE(caller.line());
    ::SetLastError(ERROR_SUCCESS);
    const auto value = call();
    const DWORD code = ::GetLastError();
    ASSERT_TRUE(value && *value == 0) << "result=" << value.value_or(-1) << " last error=" << code;
    EXPECT_EQ(code, want);
}

template <typename Ch>
std::basic_string<Ch> Ascii(std::string_view value)
{
    return { value.begin(), value.end() };
}

template <typename Ch, typename Fetch>
void Counted(const std::basic_string<Ch>& expected, Fetch fetch,
    const std::source_location& caller = std::source_location::current())
{
    SCOPED_TRACE(caller.line());
    SCOPED_TRACE(::testing::PrintToString(expected));
    const auto need = static_cast<int>(expected.size() + 1U);
    ASSERT_NO_FATAL_FAILURE(Result(fetch(nullptr, 0), need));
    std::basic_string<Ch> out(static_cast<std::size_t>(need) + 1, static_cast<Ch>('#'));
    ASSERT_NO_FATAL_FAILURE(Failure([&] { return fetch(out.data(), need - 1); }, ERROR_INSUFFICIENT_BUFFER));
    EXPECT_EQ(out[need], static_cast<Ch>('#'));
    out.assign(out.size(), static_cast<Ch>('#'));
    ASSERT_NO_FATAL_FAILURE(Result(fetch(out.data(), need), need));
    EXPECT_EQ(out.substr(0, expected.size()), expected);
    EXPECT_EQ(out[expected.size()], Ch{});
    EXPECT_EQ(out[need], static_cast<Ch>('#'));
}

template <typename Ch>
void Classify(auto inspect)
{
    std::array<WORD, 3> type{};
    type.back() = 0xF33FU;
    const auto sample = Ascii<Ch>("G4");
    ASSERT_NO_FATAL_FAILURE(Result(inspect(CT_CTYPE1, sample.c_str(), 2, type.data()), TRUE));
    constexpr WORD mask = C1_ALPHA | C1_DIGIT | C1_UPPER | C1_LOWER | C1_XDIGIT;
    EXPECT_EQ(type[0] & mask, C1_ALPHA | C1_UPPER);
    EXPECT_EQ(type[1] & mask, C1_DIGIT | C1_XDIGIT);
    EXPECT_EQ(type.back(), 0xF33FU);
    ASSERT_NO_FATAL_FAILURE(Result(inspect(CT_CTYPE2, sample.c_str(), 2, type.data()), TRUE));
    EXPECT_EQ(type[0], C2_LEFTTORIGHT);
    EXPECT_EQ(type[1], C2_EUROPENUMBER);
    EXPECT_EQ(type.back(), 0xF33FU);
    Failure([&] { return inspect(0, sample.c_str(), 2, type.data()); }, ERROR_INVALID_FLAGS);
}

template <typename Ch>
void Collate(auto compare)
{
    const auto upper = Ascii<Ch>("Alpha");
    const auto lower = Ascii<Ch>("alpha");
    const auto next = Ascii<Ch>("Beta");
    Result(compare(0, upper.c_str(), -1, next.c_str(), -1), CSTR_LESS_THAN);
    Result(compare(NORM_IGNORECASE, upper.c_str(), 5, lower.c_str(), 5), CSTR_EQUAL);
    Result(compare(SORT_STRINGSORT, next.c_str(), 4, upper.c_str(), 5), CSTR_GREATER_THAN);
    Failure([&] { return compare(0xFFFFFFFFU, upper.c_str(), 5, next.c_str(), 4); }, ERROR_INVALID_FLAGS);
}

template <typename Ch>
void MapCase(auto map)
{
    const auto mixed = Ascii<Ch>("Ab3");
    Counted(Ascii<Ch>("AB3"), [&](Ch* out, int count) {
        return map(LCMAP_UPPERCASE, mixed.c_str(), -1, out, count);
    });
    Counted(Ascii<Ch>("ab3"), [&](Ch* out, int count) {
        return map(LCMAP_LOWERCASE, mixed.c_str(), -1, out, count);
    });
    Failure([&] { return map(LCMAP_HIRAGANA | LCMAP_KATAKANA, mixed.c_str(), -1, nullptr, 0); }, ERROR_INVALID_FLAGS);
}

template <typename Ch>
void Fold(auto fold)
{
    const auto input = Ascii<Ch>("a4c");
    Counted(input, [&](Ch* out, int count) { return fold(MAP_FOLDDIGITS, input.c_str(), -1, out, count); });
    Counted(input, [&](Ch* out, int count) { return fold(MAP_PRECOMPOSED, input.c_str(), -1, out, count); });
    Failure([&] { return fold(MAP_COMPOSITE | MAP_PRECOMPOSED, input.c_str(), -1, nullptr, 0); }, ERROR_INVALID_FLAGS);
    if constexpr (std::is_same_v<Ch, wchar_t>)
    {
        Counted(std::wstring(L"e\u0301"), [&](Ch* out, int count) {
            return fold(MAP_COMPOSITE, L"\u00e9", -1, out, count);
        });
    }
    else
    {
        Counted(input, [&](Ch* out, int count) { return fold(MAP_COMPOSITE, input.c_str(), -1, out, count); });
    }
}

void ByCodePoint(auto compare)
{
    Result(compare(L"Ax", 1, L"Ay", 1, FALSE), CSTR_EQUAL);
    Result(compare(L"abc", -1, L"ABC", -1, TRUE), CSTR_EQUAL);
    Result(compare(L"ABC", -1, L"abc", -1, FALSE), CSTR_LESS_THAN);
    Result(compare(L"abc", -1, L"ABC", -1, FALSE), CSTR_GREATER_THAN);
    Failure([&] { return compare(nullptr, 1, L"A", 1, FALSE); }, ERROR_INVALID_PARAMETER);
}

void ScriptNames(auto scripts)
{
    Counted(std::wstring(L"Latn;"), [&](wchar_t* out, int count) {
        return scripts(0, L"abc.", -1, out, count);
    });
    Counted(std::wstring(L"Zyyy;Latn;"), [&](wchar_t* out, int count) {
        return scripts(GSS_ALLOW_INHERITED_COMMON, L"abc.", 4, out, count);
    });
    Failure([&] { return scripts(0x80000000U, L"A", 1, nullptr, 0); }, ERROR_INVALID_FLAGS);
}

void NormalForms(auto normalize, auto check)
{
    const auto convert = [&](NORM_FORM form, const wchar_t* src, const std::wstring& expected) {
        SCOPED_TRACE(static_cast<unsigned>(form));
        const auto estimate = normalize(form, src, -1, nullptr, 0);
        const int exact = static_cast<int>(expected.size() + 1U);
        ASSERT_TRUE(estimate && *estimate >= exact && *estimate < 128);
        std::array<wchar_t, 128> text{};
        ::SetLastError(ERROR_SUCCESS);
        const auto shortResult = normalize(form, src, -1, text.data(), exact - 1);
        const auto error = ::GetLastError();
        ASSERT_TRUE(shortResult && *shortResult == -(exact + 2)) << shortResult.value_or(0);
        EXPECT_EQ(error, ERROR_INSUFFICIENT_BUFFER);
        text.fill(L'#');
        Result(normalize(form, src, -1, text.data(), exact), exact);
        EXPECT_EQ(std::wstring_view(text.data(), expected.size()), expected);
        EXPECT_EQ(text[expected.size()], L'\0');
        EXPECT_EQ(text[exact], L'#');
        Result(check(form, text.data(), -1), TRUE);
        Result(check(form, src, -1), FALSE);
    };
    convert(NormalizationC, L"e\u0301", L"\u00e9");
    convert(NormalizationD, L"\u00e9", L"e\u0301");
    constexpr auto invalid = static_cast<NORM_FORM>(0);
    Failure([&] { return normalize(invalid, L"a", 1, nullptr, 0); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return check(invalid, L"a", 1); }, ERROR_INVALID_PARAMETER);
}

void Transcode(auto decode, auto encode)
{
    constexpr auto utf8 = "A\xC3\xA9";
    constexpr auto wide = L"A\u00E9";
    Counted(std::wstring(wide), [&](wchar_t* out, int n) {
        return decode(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1, out, n);
    });
    Counted(std::string(utf8), [&](char* out, int n) {
        return encode(CP_UTF8, WC_ERR_INVALID_CHARS, wide, -1, out, n, nullptr, nullptr);
    });
    std::array<wchar_t, 4> decoded{ L'#', L'#', L'#', L'#' };
    Result(decode(CP_UTF8, 0, utf8, 3, decoded.data(), 2), 2);
    EXPECT_EQ(std::wstring_view(decoded.data(), 2), wide);
    EXPECT_EQ(decoded[2], L'#');
    std::array<char, 4> encoded{ '#', '#', '#', '#' };
    Result(encode(CP_UTF8, 0, decoded.data(), 2, encoded.data(), 3, nullptr, nullptr), 3);
    EXPECT_EQ(std::string_view(encoded.data(), 3), utf8);
    EXPECT_EQ(encoded[3], '#');
    Failure([&] { return decode(CP_UTF8, MB_ERR_INVALID_CHARS, "\xC3(", 2, nullptr, 0); }, ERROR_NO_UNICODE_TRANSLATION);
    constexpr wchar_t lone[] = { static_cast<wchar_t>(0xD800U), L'\0' };
    Failure([&] { return encode(CP_UTF8, WC_ERR_INVALID_CHARS, lone, 1, nullptr, 0, nullptr, nullptr); },
        ERROR_NO_UNICODE_TRANSLATION);
    Failure([&] { return decode(1252, 0x80000000U, utf8, -1, decoded.data(), 4); }, ERROR_INVALID_FLAGS);
    Failure([&] { return encode(1252, 0x80000000U, wide, -1, encoded.data(), 4, nullptr, nullptr); },
        ERROR_INVALID_FLAGS);
    BOOL used = FALSE;
    Result(encode(1252, WC_NO_BEST_FIT_CHARS, L"\u4E2D", 1, encoded.data(), 1, "!", &used), 1);
    EXPECT_EQ(used, TRUE);
    EXPECT_EQ(encoded[0], '!');
    Result(encode(1252, WC_NO_BEST_FIT_CHARS, L"A", 1, encoded.data(), 1, "!", &used), 1);
    EXPECT_EQ(used, FALSE);
    EXPECT_EQ(encoded[0], 'A');
}

template <typename Ch>
void LocaleData(auto query)
{
    Counted(Ascii<Ch>("en"), [&](Ch* out, int n) { return query(LOCALE_SISO639LANGNAME, out, n); });
    Counted(Ascii<Ch>("US"), [&](Ch* out, int n) { return query(LOCALE_SISO3166CTRYNAME, out, n); });
    Failure([&] { return query(0xFFFFU, nullptr, 0); }, ERROR_INVALID_FLAGS);
}

template <typename Ch>
void Calendar(auto query)
{
    Counted(Ascii<Ch>("January"), [&](Ch* out, int n) {
        return query(CAL_GREGORIAN, CAL_SMONTHNAME1, out, n, nullptr);
    });
    Counted(Ascii<Ch>("Monday"), [&](Ch* out, int n) {
        return query(CAL_GREGORIAN, CAL_SDAYNAME1, out, n, nullptr);
    });
    std::uint32_t calendar{};
    const auto read = query(CAL_GREGORIAN, CAL_ICALINTVALUE | CAL_RETURN_NUMBER, nullptr, 0, &calendar);
    Result(read, sizeof(DWORD) / sizeof(Ch));
    EXPECT_EQ(calendar, static_cast<std::uint32_t>(CAL_GREGORIAN));
    Failure([&] { return query(CAL_GREGORIAN, 0xFFFFU, nullptr, 0, nullptr); }, ERROR_INVALID_FLAGS);
}

template <typename Ch, typename Format, bool Currency>
void FormatDecimal(auto format)
{
    auto decimal = Ascii<Ch>(":");
    auto separator = Ascii<Ch>("'");
    auto symbol = Ascii<Ch>("X");
    const auto input = Ascii<Ch>("1234.5");
    const auto invalid = Ascii<Ch>("1.2.3");
    Format style{};
    style.NumDigits = 3;
    style.LeadingZero = 1;
    style.Grouping = 3;
    style.lpDecimalSep = decimal.data();
    style.lpThousandSep = separator.data();
    if constexpr (Currency)
        style.lpCurrencySymbol = symbol.data();
    Counted(Ascii<Ch>(Currency ? "X1'234:500" : "1'234:500"), [&](Ch* out, int n) {
        return format(0, input.c_str(), &style, out, n);
    });
    Counted(Ascii<Ch>(Currency ? "$1,234.50" : "1,234.50"), [&](Ch* out, int n) {
        return format(LOCALE_NOUSEROVERRIDE, input.c_str(), nullptr, out, n);
    });
    Failure([&] { return format(LOCALE_NOUSEROVERRIDE, input.c_str(), &style, nullptr, 0); }, ERROR_INVALID_FLAGS);
    Failure([&] { return format(0, invalid.c_str(), &style, nullptr, 0); }, ERROR_INVALID_PARAMETER);
}

template <typename Ch>
void DateText(auto format)
{
    SYSTEMTIME time{};
    time.wYear = 2024;
    time.wMonth = 2;
    time.wDay = 29;
    const auto pattern = Ascii<Ch>("yyyy'-'MM'-'dd");
    Counted(Ascii<Ch>("2024-02-29"), [&](Ch* out, int n) {
        return format(0, &time, pattern.c_str(), out, n);
    });
    Counted(Ascii<Ch>("2/29/2024"), [&](Ch* out, int n) {
        return format(LOCALE_NOUSEROVERRIDE | DATE_SHORTDATE, &time, nullptr, out, n);
    });
    Failure([&] { return format(DATE_SHORTDATE | DATE_LONGDATE, &time, nullptr, nullptr, 0); }, ERROR_INVALID_FLAGS);
    time.wYear = 2023;
    Failure([&] { return format(0, &time, pattern.c_str(), nullptr, 0); }, ERROR_INVALID_PARAMETER);
    // Use a quoted literal to test the optional current-time input through a stable output.
    const auto constant = Ascii<Ch>("'Today'");
    Counted(Ascii<Ch>("Today"), [&](Ch* out, int n) { return format(0, nullptr, constant.c_str(), out, n); });
}

template <typename Ch>
void TimeText(auto format)
{
    SYSTEMTIME input{};
    input.wHour = 13;
    input.wMinute = 6;
    input.wSecond = 42;
    const auto pattern = Ascii<Ch>("HH':'mm':'ss");
    Counted(Ascii<Ch>("13:06:42"), [&](Ch* out, int n) {
        return format(0, &input, pattern.c_str(), out, n);
    });
    Counted(Ascii<Ch>("13:06"), [&](Ch* out, int n) {
        return format(LOCALE_NOUSEROVERRIDE | TIME_FORCE24HOURFORMAT | TIME_NOTIMEMARKER | TIME_NOSECONDS,
            &input, nullptr, out, n);
    });
    Failure([&] { return format(0x10000000U, &input, nullptr, nullptr, 0); }, ERROR_INVALID_FLAGS);
    input.wHour = 24;
    Failure([&] { return format(0, &input, pattern.c_str(), nullptr, 0); }, ERROR_INVALID_PARAMETER);
    const auto constant = Ascii<Ch>("'Clock'");
    Counted(Ascii<Ch>("Clock"), [&](Ch* out, int n) { return format(0, nullptr, constant.c_str(), out, n); });
}

template<typename Ch>
void Geography(auto query)
{
    Counted(Ascii<Ch>("US"), [&](Ch* out, int n) { return query(GEO_ISO2, out, n); });
    Counted(Ascii<Ch>("USA"), [&](Ch* out, int n) { return query(GEO_ISO3, out, n); });
    Failure([&] { return query(0xFFFFU, nullptr, 0); }, ERROR_INVALID_FLAGS);
}

void Country(auto query, auto user)
{
    Counted(std::wstring(L"US"), [&](wchar_t* out, int n) {
        wchar_t code[] = L"US";
        return query(code, GEO_ISO2, out, n);
    });
    Counted(std::wstring(L"CAN"), [&](wchar_t* out, int n) {
        wchar_t code[] = L"CA";
        return query(code, GEO_ISO3, out, n);
    });
    wchar_t invalid[] = L"UNKNOWN";
    Failure([&] { return query(invalid, GEO_ISO2, nullptr, 0); }, ERROR_INVALID_PARAMETER);
    wchar_t country[] = L"US";
    Failure([&] { return query(country, 0xFFFFU, nullptr, 0); }, ERROR_INVALID_FLAGS);
    const auto need = user(nullptr, 0);
    ASSERT_TRUE(need && *need >= 3 && *need <= 4);
    std::array<wchar_t, 8> name{};
    Failure([&] { return user(name.data(), 1); }, ERROR_INSUFFICIENT_BUFFER);
    Result(user(name.data(), *need), *need);
    ASSERT_EQ(name[*need - 1], L'\0');
    std::array<wchar_t, 8> duplicate{};
    Result(user(duplicate.data(), static_cast<int>(duplicate.size())), *need);
    EXPECT_EQ(name, duplicate);
    EXPECT_NE(name[0], L'\0');
}

void LocaleNames(auto fromId, auto fromName, auto resolve, auto valid, auto validName, auto group)
{
    Counted(std::wstring(L"en-US"), [&](wchar_t* out, int n) { return fromId(english, out, n, 0); });
    Counted(std::wstring(L"fr"), [&](wchar_t* out, int n) {
        return fromId(0xCU, out, n, LOCALE_ALLOW_NEUTRAL_NAMES);
    });
    Failure([&] { return fromId(0xFFFFFFFFU, nullptr, 0, 0); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return fromId(english, nullptr, 0, 1); }, ERROR_INVALID_PARAMETER);
    Result(fromName(L"EN-us", 0), english);
    Result(fromName(L"fr-FR", 0), french);
    Result(fromName(L"fr", LOCALE_ALLOW_NEUTRAL_NAMES), 0xCU);
    Failure([&] { return fromName(L"?", 0); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return fromName(L"en-US", 1); }, ERROR_INVALID_PARAMETER);
    Counted(std::wstring(L"en-US"), [&](wchar_t* out, int n) { return resolve(L"EN-us", out, n); });
    Counted(std::wstring(L"fr-FR"), [&](wchar_t* out, int n) { return resolve(L"fr-fr", out, n); });
    Result(valid(english, LCID_SUPPORTED), TRUE);
    Result(valid(english, LCID_INSTALLED), TRUE);
    Result(valid(0xFFFFFFFFU, LCID_INSTALLED), FALSE);
    Result(valid(english, 0x80000000U), FALSE);
    Result(validName(L"en-US"), TRUE);
    Result(validName(L"fr-FR"), TRUE);
    Result(validName(L"?"), FALSE);
    Result(group(LGRPID_WESTERN_EUROPE, LGRPID_INSTALLED), TRUE);
    Result(group(LGRPID_WESTERN_EUROPE, LGRPID_SUPPORTED), TRUE);
    Result(group(0xFFFFFFFFU, LGRPID_INSTALLED), FALSE);
    Result(group(LGRPID_WESTERN_EUROPE, 0x80000000U), FALSE);
}

void NlsVersion(auto query, auto extended, auto matches, auto defined)
{
    NLSVERSIONINFO basic{};
    basic.dwNLSVersionInfoSize = sizeof(basic);
    NLSVERSIONINFOEX current{};
    current.dwNLSVersionInfoSize = sizeof(current);
    ASSERT_NO_FATAL_FAILURE(Result(query(COMPARE_STRING, english, &basic), TRUE));
    ASSERT_NO_FATAL_FAILURE(Result(extended(COMPARE_STRING, L"en-US", &current), TRUE));
    EXPECT_NE(current.dwNLSVersion, 0U);
    EXPECT_EQ(current.dwNLSVersion, basic.dwNLSVersion);
    EXPECT_EQ(current.dwDefinedVersion, basic.dwDefinedVersion);
    Result(matches(COMPARE_STRING, L"en-US", &current), current.dwNLSVersion);
    Result(defined(COMPARE_STRING, 0, nullptr, L"abc", 3), TRUE);
    Result(defined(COMPARE_STRING, 0, &basic, L"abc", 3), TRUE);
    Result(defined(COMPARE_STRING, 0, nullptr, L"\u0378", 1), FALSE);
    Failure([&] { return defined(0xFFFFFFFFU, 0, nullptr, L"abc", 3); }, ERROR_INVALID_FLAGS);
    Failure([&] { return query(0xFFFFFFFFU, english, &basic); }, ERROR_INVALID_FLAGS);
    Failure([&] { return extended(0xFFFFFFFFU, L"en-US", &current); }, ERROR_INVALID_FLAGS);
    Failure([&] { return matches(0xFFFFFFFFU, L"en-US", &current); }, ERROR_INVALID_PARAMETER);
    basic.dwNLSVersionInfoSize = 0;
    current.dwNLSVersionInfoSize = 0;
    Failure([&] { return query(COMPARE_STRING, english, &basic); }, ERROR_INSUFFICIENT_BUFFER);
    Failure([&] { return extended(COMPARE_STRING, L"en-US", &current); }, ERROR_INSUFFICIENT_BUFFER);
    Failure([&] { return matches(COMPARE_STRING, L"en-US", &current); }, ERROR_INVALID_PARAMETER);
}

template<typename Info>
void CodePage(auto query)
{
    Info info{};
    ASSERT_NO_FATAL_FAILURE(Result(query(CP_UTF8, &info), TRUE));
    EXPECT_EQ(info.MaxCharSize, 4U);
    EXPECT_EQ(info.DefaultChar[0], static_cast<BYTE>('?'));
    if constexpr (!std::is_same_v<Info, CPINFO>)
    {
        EXPECT_EQ(info.CodePage, static_cast<UINT>(CP_UTF8));
        EXPECT_NE(info.CodePageName[0], 0);
    }
    ASSERT_NO_FATAL_FAILURE(Result(query(1252, &info), TRUE));
    EXPECT_EQ(info.MaxCharSize, 1U);
    EXPECT_EQ(info.DefaultChar[0], static_cast<BYTE>('?'));
    EXPECT_TRUE(std::all_of(std::begin(info.LeadByte), std::end(info.LeadByte), [](BYTE value) { return !value; }));
    if constexpr (!std::is_same_v<Info, CPINFO>)
    {
        EXPECT_EQ(info.CodePage, 1252U);
        EXPECT_NE(info.CodePageName[0], 0);
    }
    Failure([&] { return query(0xFFFFU, &info); }, ERROR_INVALID_PARAMETER);
}

void CodePageQueries(auto ansi, auto oem, auto valid)
{
    const auto check = [&](UINT selector, auto get) {
        CPINFOEXW descriptor{};
        ASSERT_NE(::GetCPInfoExW(selector, 0, &descriptor), FALSE);
        EXPECT_GT(descriptor.CodePage, 0U);
        Result(get(), descriptor.CodePage);
        Result(get(), descriptor.CodePage);
    };
    check(CP_ACP, ansi);
    check(CP_OEMCP, oem);
    Result(valid(CP_UTF8), TRUE);
    Result(valid(1252), TRUE);
    Result(valid(0xFFFFU), FALSE);
    Result(valid(0), FALSE);
}

void DefaultLocale(auto name, auto id, auto lang, auto ui, bool machine)
{
    std::array<wchar_t, LOCALE_NAME_MAX_LENGTH> text{};
    const auto size = name(text.data(), static_cast<int>(text.size()));
    ASSERT_TRUE(size && *size > 1 && *size <= static_cast<int>(text.size()));
    ASSERT_EQ(text[*size - 1], L'\0');
    const auto observed = ::LocaleNameToLCID(text.data(), 0);
    ASSERT_NE(observed, 0U);
    Result(id(), observed);
    Result(id(), observed);
    Result(lang(), LANGIDFROMLCID(observed));
    Result(lang(), LANGIDFROMLCID(observed));
    const auto selected = machine ? ::GetSystemDefaultUILanguage() : ::GetUserDefaultUILanguage();
    ASSERT_NE(selected, 0U);
    Result(ui(), selected);
    Result(ui(), selected);
    std::array<wchar_t, LOCALE_NAME_MAX_LENGTH> copy{};
    Failure([&] { return name(copy.data(), *size - 1); }, machine ? ERROR_INSUFFICIENT_BUFFER : ERROR_CANNOT_COPY);
    Result(name(copy.data(), *size), *size);
    EXPECT_TRUE(std::equal(text.begin(), text.begin() + *size, copy.begin()));
}

void ThreadSettings(auto locale, auto change, auto language)
{
    const auto initial = locale();
    ASSERT_TRUE(initial && *initial != 0U && *initial == ::GetThreadLocale());
    const auto lang = language();
    ASSERT_TRUE(lang && *lang != 0U && *lang == ::GetThreadUILanguage());
    struct Restore final
    {
        decltype(change) set;
        std::uint32_t saved;
        ~Restore() noexcept { Result(set(saved), TRUE); }
    };
    {
        const Restore restore{ change, *initial };
        Result(change(english), TRUE);
        Result(locale(), english);
        Result(change(french), TRUE);
        Result(locale(), french);
        Failure([&] { return change(0xFFFFFFFFU); }, ERROR_INVALID_PARAMETER);
        Result(locale(), french);
    }
    Result(locale(), *initial);
    Result(language(), *lang);
}

void LanguageLabels(auto narrow, auto wide)
{
    for (const std::uint32_t id : { english, french })
    {
        SCOPED_TRACE(id);
        std::array<wchar_t, 256> w{};
        std::array<char, 512> a{}, converted{};
        const auto chars = wide(id, w.data(), static_cast<std::uint32_t>(w.size()));
        ASSERT_TRUE(chars && *chars > 0 && *chars < w.size());
        EXPECT_EQ(w[*chars], L'\0');
        const int bytes = ::WideCharToMultiByte(CP_ACP, 0, w.data(), -1, converted.data(),
            static_cast<int>(converted.size()), nullptr, nullptr);
        ASSERT_GT(bytes, 1);
        Result(narrow(id, a.data(), static_cast<std::uint32_t>(a.size())), bytes - 1);
        EXPECT_EQ(a, converted);
        std::array<wchar_t, 256> exact{};
        Result(wide(id, exact.data(), *chars + 1U), *chars);
        EXPECT_EQ(exact, w);
        a.fill('\0');
        Result(narrow(id, a.data(), static_cast<std::uint32_t>(bytes)), bytes - 1);
        EXPECT_EQ(a, converted);
    }
    Result(narrow(english, nullptr, 0), 0U);
    Result(wide(english, nullptr, 0), 0U);
}

void GeographicIds(auto geo)
{
    for (const auto id : { GEOCLASS_NATION, GEOCLASS_REGION })
    {
        const GEOID selected = ::GetUserGeoID(id);
        Result(geo(id), selected);
        Result(geo(id), selected);
    }
    Result(geo(0xFFFFFFFFU), GEOID_NOT_AVAILABLE);
}

void UiList(auto query)
{
    for (const std::uint32_t flags : { MUI_LANGUAGE_ID, MUI_LANGUAGE_NAME })
    {
        SCOPED_TRACE(flags);
        std::uint32_t before{}, need{};
        ASSERT_NO_FATAL_FAILURE(Result(query(flags, &before, nullptr, &need), TRUE));
        ASSERT_GT(need, 0U);
        ASSERT_LT(need, 65536U);
        std::vector<wchar_t> text(need + 1U, L'#');
        std::uint32_t count{}, capacity = need - 1U;
        Failure([&] { return query(flags, &count, text.data(), &capacity); }, ERROR_INSUFFICIENT_BUFFER);
        EXPECT_EQ(capacity, need);
        capacity = need;
        ASSERT_NO_FATAL_FAILURE(Result(query(flags, &count, text.data(), &capacity), TRUE));
        ASSERT_EQ(capacity, need);
        EXPECT_EQ(count, before);
        EXPECT_EQ(text[need], L'#');
        ASSERT_EQ(text[need - 1U], L'\0');
        std::size_t pos{};
        for (std::uint32_t i = 0; i < count; ++i)
        {
            const auto start = pos;
            while (pos < need && text[pos] != 0)
                ++pos;
            ASSERT_GT(pos, start);
            ASSERT_LT(pos, need);
            if (flags == MUI_LANGUAGE_ID)
            {
                ASSERT_EQ(pos - start, 4U);
                for (auto j = start; j < pos; ++j)
                    EXPECT_NE(std::wstring_view(L"0123456789abcdefABCDEF").find(text[j]), std::wstring_view::npos);
            }
            else
            {
                EXPECT_NE(::IsValidLocaleName(text.data() + start), FALSE);
            }
            ++pos;
        }
        if (count == 0)
        {
            ASSERT_EQ(need, 2U);
            EXPECT_EQ(text[0], L'\0');
        }
        else
        {
            EXPECT_EQ(pos + 1U, need);
        }
        std::vector<wchar_t> repeat(need + 1U, L'#');
        Result(query(flags, &count, repeat.data(), &capacity), TRUE);
        EXPECT_EQ(count, before);
        EXPECT_EQ(capacity, need);
        EXPECT_EQ(repeat, text);
    }
    std::uint32_t count{}, size{};
    Failure([&] { return query(MUI_LANGUAGE_ID | MUI_LANGUAGE_NAME, &count, nullptr, &size); }, ERROR_INVALID_PARAMETER);
}

void FallbackLanguages(auto query)
{
    for (const std::uint32_t flags : { MUI_LANGUAGE_ID, MUI_LANGUAGE_NAME })
    {
        SCOPED_TRACE(flags);
        const auto* requested = flags == MUI_LANGUAGE_NAME ? L"en-US\0" : L"0409\0";
        std::uint32_t need{}, attr{};
        ASSERT_NO_FATAL_FAILURE(Result(query(flags, requested, nullptr, &need, &attr), TRUE));
        ASSERT_GT(need, 0U);
        ASSERT_LT(need, 65536U);
        EXPECT_NE(attr & MUI_FULL_LANGUAGE, 0U);
        std::uint32_t capacity = need - 1U;
        std::vector<wchar_t> data(need + 1U, L'#');
        Failure([&] { return query(flags, requested, data.data(), &capacity, &attr); }, ERROR_INSUFFICIENT_BUFFER);
        EXPECT_EQ(capacity, need);
        capacity = need;
        std::uint32_t again{};
        ASSERT_NO_FATAL_FAILURE(Result(query(flags, requested, data.data(), &capacity, &again), TRUE));
        ASSERT_EQ(capacity, need);
        EXPECT_EQ(again, attr);
        EXPECT_EQ(data[need], L'#');
        EXPECT_EQ(data[need-1U], L'\0');
        std::vector<wchar_t> repeat(need + 1U, L'#');
        Result(query(flags, requested, repeat.data(), &capacity, nullptr), TRUE);
        EXPECT_EQ(data, repeat);
    }
    std::uint32_t count{}, attrs{};
    Failure([&] { return query(MUI_LANGUAGE_NAME | MUI_LANGUAGE_ID, L"en-US\0", nullptr, &count, &attrs); },
        ERROR_INVALID_PARAMETER);
}

void PreferenceOverride(auto get, auto set, std::uint32_t selection)
{
    const auto nameFlags = MUI_LANGUAGE_NAME | selection;
    std::uint32_t count{}, size{};
    ASSERT_NO_FATAL_FAILURE(Result(get(nameFlags, &count, nullptr, &size), TRUE));
    ASSERT_GE(size, 2U);
    ASSERT_LT(size, 65536U);
    std::vector<wchar_t> previous(size);
    ASSERT_NO_FATAL_FAILURE(Result(get(nameFlags, &count, previous.data(), &size), TRUE));
    ASSERT_EQ(size, previous.size());
    ASSERT_EQ(previous.back(), L'\0');
    const auto savedCount = count;
    struct Restore final
    {
        decltype(set) put;
        const wchar_t* data;
        ~Restore() noexcept { Result(put(MUI_LANGUAGE_NAME, data, nullptr), TRUE); }
    };
    {
        const Restore restore{ set, count ? previous.data() : nullptr };
        std::uint32_t applied{};
        ASSERT_NO_FATAL_FAILURE(Result(set(MUI_LANGUAGE_NAME, L"en-US\0fr-FR\0", &applied), TRUE));
        EXPECT_EQ(applied, 2U);
        std::array<wchar_t, 64> list{};
        std::uint32_t room = static_cast<std::uint32_t>(list.size());
        ASSERT_NO_FATAL_FAILURE(Result(get(nameFlags, &count, list.data(), &room), TRUE));
        EXPECT_EQ(count, 2U);
        constexpr wchar_t sequence[] = L"en-US\0fr-FR\0";
        ASSERT_EQ(room, std::size(sequence));
        EXPECT_TRUE(std::equal(std::begin(sequence), std::end(sequence), list.data()));
        ASSERT_NO_FATAL_FAILURE(Result(set(MUI_LANGUAGE_ID, L"0409\0", nullptr), TRUE));
        room = static_cast<std::uint32_t>(list.size());
        ASSERT_NO_FATAL_FAILURE(Result(get(nameFlags, &count, list.data(), &room), TRUE));
        EXPECT_EQ(count, 1U);
        constexpr wchar_t only[] = L"en-US\0";
        ASSERT_EQ(room, std::size(only));
        EXPECT_TRUE(std::equal(std::begin(only), std::end(only), list.data()));
        Failure([&] { return set(MUI_LANGUAGE_ID | MUI_LANGUAGE_NAME, L"en-US\0", &applied); }, ERROR_INVALID_PARAMETER);
        applied = 0x1234U;
        ASSERT_NO_FATAL_FAILURE(Result(set(MUI_LANGUAGE_NAME, nullptr, &applied), TRUE));
        EXPECT_EQ(applied, 0x1234U);
        count = 0x5678U;
        room = static_cast<std::uint32_t>(list.size());
        list.fill(L'#');
        Result(get(nameFlags, &count, list.data(), &room), TRUE);
        EXPECT_EQ(count, selection == 0U ? 0x5678U : 0U);
        EXPECT_EQ(room, 2U);
        EXPECT_EQ(list[0], L'\0');
        EXPECT_EQ(list[1], L'\0');
    }
    count = 0;
    std::vector<wchar_t> restored(size);
    Result(get(nameFlags, &count, restored.data(), &size), TRUE);
    EXPECT_EQ(count, savedCount);
    EXPECT_EQ(size, previous.size());
    EXPECT_EQ(restored, previous);
}

std::uint64_t Ticks(FILETIME time)
{
    return (static_cast<std::uint64_t>(time.dwHighDateTime) << 32) | time.dwLowDateTime;
}

std::uint64_t Ticks(const SYSTEMTIME& time)
{
    FILETIME result{};
    EXPECT_NE(::SystemTimeToFileTime(&time, &result), FALSE);
    return Ticks(result);
}

void MatchTime(const SYSTEMTIME& time, const SYSTEMTIME& expected)
{
    EXPECT_EQ(time.wYear, expected.wYear);
    EXPECT_EQ(time.wMonth, expected.wMonth);
    EXPECT_EQ(time.wDayOfWeek, expected.wDayOfWeek);
    EXPECT_EQ(time.wDay, expected.wDay);
    EXPECT_EQ(time.wHour, expected.wHour);
    EXPECT_EQ(time.wMinute, expected.wMinute);
    EXPECT_EQ(time.wSecond, expected.wSecond);
    EXPECT_EQ(time.wMilliseconds, expected.wMilliseconds);
}

void FileDate(auto encode, auto decode, auto compare)
{
    constexpr SYSTEMTIME base{ 1601, 1, 1, 1, 0, 0, 0, 0 };
    constexpr SYSTEMTIME epoch{ 1970, 1, 4, 1, 0, 0, 0, 0 };
    constexpr SYSTEMTIME leap{ 2024, 2, 4, 29, 23, 59, 58, 750 };
    constexpr auto unixEpoch = 116444736000000000ULL;
    FILETIME zero{}, start{}, leapTime{};
    Result(encode(&base, &zero), TRUE);
    EXPECT_EQ(Ticks(zero), 0U);
    Result(encode(&epoch, &start), TRUE);
    EXPECT_EQ(Ticks(start), unixEpoch);
    Result(encode(&leap, &leapTime), TRUE);
    EXPECT_EQ(Ticks(leapTime), unixEpoch + 17092511987500000ULL);
    Result(compare(&zero, &start), -1);
    Result(compare(&leapTime, &start), 1);
    const FILETIME same = leapTime;
    Result(compare(&same, &leapTime), 0);
    SYSTEMTIME output{};
    Result(decode(&zero, &output), TRUE);
    MatchTime(output, base);
    Result(decode(&start, &output), TRUE);
    MatchTime(output, epoch);
    Result(decode(&leapTime, &output), TRUE);
    MatchTime(output, leap);
    SYSTEMTIME impossible = leap;
    impossible.wYear = 2023;
    Failure([&] { return encode(&impossible, &start); }, ERROR_INVALID_PARAMETER);
    impossible = epoch;
    impossible.wYear = 1600;
    Failure([&] { return encode(&impossible, &start); }, ERROR_INVALID_PARAMETER);
    constexpr FILETIME negative{ 0U, 0x80000000U };
    Failure([&] { return decode(&negative, &output); }, ERROR_INVALID_PARAMETER);
}

void FileOffset(auto local, auto utc)
{
    constexpr std::uint64_t gap = 2ULL * 60 * 60 * 10000000;
    std::uint64_t prior{};
    for (const auto value : { 133537247987500000ULL, 133537247987500000ULL + gap })
    {
        const FILETIME input{ static_cast<DWORD>(value), static_cast<DWORD>(value >> 32) };
        FILETIME converted{}, result{};
        Result(local(&input, &converted), TRUE);
        Result(utc(&converted, &result), TRUE);
        EXPECT_EQ(Ticks(result), value);
        if (prior != 0)
            EXPECT_EQ(Ticks(converted) - prior, gap);
        prior = Ticks(converted);
        FILETIME expected{};
        ASSERT_NE(::FileTimeToLocalFileTime(&input, &expected), FALSE);
        EXPECT_EQ(Ticks(converted), Ticks(expected));
    }
}

void DosDates(auto unpack, auto pack)
{
    for (const auto date : { 0x0021U, 0x585DU })
    {
        const auto day = static_cast<std::uint16_t>(date);
        constexpr std::uint16_t time = static_cast<std::uint16_t>((13U << 11) | (6U << 5) | 21U);
        FILETIME stamp{};
        Result(unpack(day, time, &stamp), TRUE);
        SYSTEMTIME when{};
        ASSERT_NE(::FileTimeToSystemTime(&stamp, &when), FALSE);
        EXPECT_EQ(when.wHour, 13U);
        EXPECT_EQ(when.wMinute, 6U);
        EXPECT_EQ(when.wSecond, 42U);
        EXPECT_EQ(when.wYear, date == 0x0021U ? 1980U : 2024U);
        EXPECT_EQ(when.wMonth, date == 0x0021U ? 1U : 2U);
        EXPECT_EQ(when.wDay, date == 0x0021U ? 1U : 29U);
        std::uint16_t backDay{}, backTime{};
        Result(pack(&stamp, &backDay, &backTime), TRUE);
        EXPECT_EQ(backDay, day);
        EXPECT_EQ(backTime, time);
    }
    FILETIME epoch{};
    std::uint16_t day{}, time{};
    Failure([&] { return pack(&epoch, &day, &time); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return unpack(0, 0, &epoch); }, ERROR_INVALID_PARAMETER);
}

template<typename Zone>
void ZoneConversions(auto local, auto utc)
{
    constexpr SYSTEMTIME input{ 2024, 2, 4, 29, 23, 45, 16, 123 };
    for (LONG bias : { -330L, 0L })
    {
        Zone zone{};
        zone.Bias = bias;
        if constexpr (std::is_same_v<Zone, DYNAMIC_TIME_ZONE_INFORMATION>)
        {
            std::wstring_view key = bias ? L"India Standard Time" : L"UTC";
            std::copy(key.begin(), key.end(), zone.TimeZoneKeyName);
        }
        SYSTEMTIME converted{}, back{};
        ASSERT_NO_FATAL_FAILURE(Result(local(&zone, &input, &converted), TRUE));
        MatchTime(converted, bias < 0 ? SYSTEMTIME{ 2024, 3, 5, 1, 5, 15, 16, 123 }
                                      : input);
        Result(utc(&zone, &converted, &back), TRUE);
        MatchTime(back, input);
    }
    SYSTEMTIME actual{}, expected{};
    ASSERT_NE(::SystemTimeToTzSpecificLocalTime(nullptr, &input, &expected), FALSE);
    Result(local(nullptr, &input, &actual), TRUE);
    MatchTime(actual, expected);
    ASSERT_NE(::TzSpecificLocalTimeToSystemTime(nullptr, &input, &expected), FALSE);
    Result(utc(nullptr, &input, &actual), TRUE);
    MatchTime(actual, expected);
    Zone zone{};
    if constexpr (std::is_same_v<Zone, DYNAMIC_TIME_ZONE_INFORMATION>)
        std::copy_n(L"UTC", 4, zone.TimeZoneKeyName);
    SYSTEMTIME invalid = input;
    invalid.wMonth = 13;
    Failure([&] { return local(&zone, &invalid, &actual); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return utc(&zone, &invalid, &actual); }, ERROR_INVALID_PARAMETER);
}

void ZoneRules(auto query, auto current, auto annual)
{
    DYNAMIC_TIME_ZONE_INFORMATION zone{};
    TIME_ZONE_INFORMATION standard{};
    const auto mode = query(&standard);
    ASSERT_TRUE(mode && *mode <= TIME_ZONE_ID_DAYLIGHT);
    Result(current(&zone), *mode);
    EXPECT_EQ(zone.Bias, standard.Bias);
    EXPECT_EQ(zone.StandardBias, standard.StandardBias);
    EXPECT_EQ(zone.DaylightBias, standard.DaylightBias);
    EXPECT_STREQ(zone.StandardName, standard.StandardName);
    EXPECT_STREQ(zone.DaylightName, standard.DaylightName);
    TIME_ZONE_INFORMATION repeat{};
    DYNAMIC_TIME_ZONE_INFORMATION repeatDynamic{};
    Result(query(&repeat), *mode);
    Result(current(&repeatDynamic), *mode);
    EXPECT_EQ(repeat.Bias, standard.Bias);
    EXPECT_STREQ(repeatDynamic.TimeZoneKeyName, zone.TimeZoneKeyName);
    MatchTime(repeat.DaylightDate, standard.DaylightDate);
    MatchTime(repeatDynamic.StandardDate, zone.StandardDate);
    // Current settings can describe a custom zone with no registry key.
    // The explicit form needs a valid key, even if the caller has a bias.
    DYNAMIC_TIME_ZONE_INFORMATION utc{};
    std::copy_n(L"UTC", 4, utc.TimeZoneKeyName);
    for (std::uint16_t year : std::array<std::uint16_t, 2>{ 2020U, 2024U })
    {
        SCOPED_TRACE(year);
        TIME_ZONE_INFORMATION defaults{}, reference{}, explicitZone{};
        ASSERT_NE(::GetTimeZoneInformationForYear(year, nullptr, &reference), FALSE);
        ASSERT_NO_FATAL_FAILURE(Result(annual(year, nullptr, &defaults), TRUE));
        EXPECT_EQ(defaults.Bias, reference.Bias);
        EXPECT_EQ(defaults.StandardBias, reference.StandardBias);
        EXPECT_EQ(defaults.DaylightBias, reference.DaylightBias);
        MatchTime(defaults.DaylightDate, reference.DaylightDate);
        MatchTime(defaults.StandardDate, reference.StandardDate);
        EXPECT_STREQ(defaults.StandardName, reference.StandardName);
        EXPECT_STREQ(defaults.DaylightName, reference.DaylightName);
        ASSERT_NO_FATAL_FAILURE(Result(annual(year, &utc, &explicitZone), TRUE));
        EXPECT_EQ(explicitZone.Bias, 0);
        EXPECT_EQ(explicitZone.StandardBias, 0);
        EXPECT_EQ(explicitZone.DaylightDate.wMonth, 0U);
        EXPECT_EQ(explicitZone.StandardDate.wMonth, 0U);
        EXPECT_NE(explicitZone.StandardName[0], L'\0');
    }
    DYNAMIC_TIME_ZONE_INFORMATION missing{};
    constexpr wchar_t key[] = L"Missing test time zone";
    std::copy_n(key, std::size(key), missing.TimeZoneKeyName);
    Failure([&] { return annual(2024U, &missing, &repeat); }, ERROR_FILE_NOT_FOUND);
}

template<typename Ch>
void WebDate(auto parse)
{
    SYSTEMTIME output{};
    const auto stamp = Ascii<Ch>("Sun, 06 Nov 1994 08:49:37 GMT");
    const auto old = Ascii<Ch>("Sunday, 06-Nov-94 08:49:37 GMT");
    constexpr SYSTEMTIME expected{ 1994, 11, 0, 6, 8, 49, 37, 0 };
    Result(parse(stamp.c_str(), &output, 0U), TRUE);
    MatchTime(output, expected);
    output = {};
    Result(parse(old.c_str(), &output, 0U), TRUE);
    MatchTime(output, expected);
    Failure([&] { return parse(stamp.c_str(), &output, 1U); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return parse(stamp.c_str(), nullptr, 0U); }, ERROR_INVALID_PARAMETER);
    Failure([&] { return parse(nullptr, &output, 0U); }, ERROR_INVALID_PARAMETER);
    // The implementation accepts a punctuation-only string and fills in
    // the current UTC timestamp. This is an observation, not an HTTP format.
    SYSTEMTIME before{}, after{};
    output = {};
    ::GetSystemTime(&before);
    Result(parse(Ascii<Ch>("!").c_str(), &output, 0U), TRUE);
    ::GetSystemTime(&after);
    EXPECT_GE(Ticks(output), Ticks(before));
    EXPECT_LE(Ticks(output), Ticks(after));
}

template<typename T>
void ReadClock(auto time, auto sample)
{
    std::uint64_t last{};
    for (int i = 0; i < 2; ++i)
    {
        T lo{}, value{}, hi{};
        sample(&lo);
        CbNt::Testing::ExpectVoidOk(time(&value));
        sample(&hi);
        const auto tick = Ticks(value);
        EXPECT_GE(tick, Ticks(lo));
        EXPECT_LE(tick, Ticks(hi));
        EXPECT_GT(tick, 0U);
        EXPECT_GE(tick, last);
        last = tick;
    }
}

void GetCounters(auto counter, auto frequency)
{
    LARGE_INTEGER hz{};
    ASSERT_NE(::QueryPerformanceFrequency(&hz), FALSE);
    ASSERT_GT(hz.QuadPart, 0LL);
    for (int i = 0; i < 2; ++i)
    {
        LARGE_INTEGER rate{}, before{}, value{}, after{};
        Result(frequency(&rate), TRUE);
        EXPECT_EQ(rate.QuadPart, hz.QuadPart);
        ASSERT_NE(::QueryPerformanceCounter(&before), FALSE);
        Result(counter(&value), TRUE);
        ASSERT_NE(::QueryPerformanceCounter(&after), FALSE);
        EXPECT_GE(value.QuadPart, before.QuadPart);
        EXPECT_LE(value.QuadPart, after.QuadPart);
    }
}

void Elapsed(auto shortTick, auto longTick, auto awake)
{
    for (int i = 0; i < 2; ++i)
    {
        const auto before = ::GetTickCount64();
        const auto low = shortTick();
        const auto full = longTick();
        const auto after = ::GetTickCount64();
        ASSERT_TRUE(full && *full >= before && *full <= after);
        ASSERT_TRUE(low && static_cast<std::uint32_t>(*low - static_cast<std::uint32_t>(before)) <= after - before);
        std::uint64_t lo{}, hi{}, value{};
        ASSERT_NE(::QueryUnbiasedInterruptTime(&lo), FALSE);
        Result(awake(&value), TRUE);
        ASSERT_NE(::QueryUnbiasedInterruptTime(&hi), FALSE);
        EXPECT_GE(value, lo);
        EXPECT_LE(value, hi);
        EXPECT_NE(value, 0U);
    }
    Failure([&] { return awake(nullptr); }, ERROR_INVALID_PARAMETER);
}

void InterruptTimes(auto get, auto sample)
{
    for (int i = 0; i < 2; ++i)
    {
        std::uint64_t before{}, value{}, after{};
        sample(&before);
        CbNt::Testing::ExpectVoidOk(get(&value));
        sample(&after);
        EXPECT_GE(value, before);
        EXPECT_LE(value, after);
        EXPECT_GT(value, 0U);
    }
}

template<typename Value>
void Adjustment(auto get)
{
    Value adjustment{}, increment{};
    int off = -1;
    ASSERT_NO_FATAL_FAILURE(Result(get(&adjustment, &increment, &off), TRUE));
    EXPECT_TRUE(off == FALSE || off == TRUE);
    EXPECT_GT(increment, 0U);
    if (off == FALSE)
        EXPECT_GT(adjustment, 0U);
    Value repeat{}, step{};
    int mode = -1;
    ASSERT_NO_FATAL_FAILURE(Result(get(&repeat, &step, &mode), TRUE));
    EXPECT_EQ(increment, step);
    EXPECT_EQ(adjustment, repeat);
    EXPECT_EQ(off, mode);
}

} // namespace

TEST(Func_Arguments_Nls, BaseCharacters)
{
    {
        SCOPED_TRACE("KB CompareStringA");
        Collate<char>([](auto... args) { return KB::InvokeCompareStringA(english, args...); });
    }
    {
        SCOPED_TRACE("KB CompareStringW");
        Collate<wchar_t>([](auto... args) { return KB::InvokeCompareStringW(english, args...); });
    }
    {
        SCOPED_TRACE("KB CompareStringEx");
        Collate<wchar_t>([](auto... args) {
            return KB::InvokeCompareStringEx(L"en-US", args..., nullptr, nullptr, 0);
        });
    }
    {
        SCOPED_TRACE("KB CompareStringOrdinal");
        ByCodePoint(KB::InvokeCompareStringOrdinal);
    }
    {
        SCOPED_TRACE("KB LCMapStringA");
        MapCase<char>([](auto... args) { return KB::InvokeLCMapStringA(english, args...); });
    }
    {
        SCOPED_TRACE("KB LCMapStringW");
        MapCase<wchar_t>([](auto... args) { return KB::InvokeLCMapStringW(english, args...); });
    }
    {
        SCOPED_TRACE("KB LCMapStringEx");
        MapCase<wchar_t>([](auto... args) {
            return KB::InvokeLCMapStringEx(L"en-US", args..., nullptr, nullptr, 0);
        });
    }
    {
        SCOPED_TRACE("KB GetStringTypeA");
        Classify<char>([](auto... args) { return KB::InvokeGetStringTypeA(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetStringTypeW");
        Classify<wchar_t>(KB::InvokeGetStringTypeW);
    }
    {
        SCOPED_TRACE("KB GetStringTypeExW");
        Classify<wchar_t>([](auto... args) { return KB::InvokeGetStringTypeExW(english, args...); });
    }
    {
        SCOPED_TRACE("KB FoldStringW");
        Fold<wchar_t>(KB::InvokeFoldStringW);
    }
    {
        SCOPED_TRACE("KB GetStringScripts");
        ScriptNames(KB::InvokeGetStringScripts);
    }
    {
        SCOPED_TRACE("KB NormalizeString IsNormalizedString");
        NormalForms(KB::InvokeNormalizeString,
            KB::InvokeIsNormalizedString);
    }
    {
        SCOPED_TRACE("KB MultiByteToWideChar WideCharToMultiByte");
        Transcode(KB::InvokeMultiByteToWideChar,
            KB::InvokeWideCharToMultiByte);
    }
}

TEST(Func_Arguments_Nls, KernelCharacters)
{
    {
        SCOPED_TRACE("K32 CompareStringA");
        Collate<char>([](auto... args) { return K32::InvokeCompareStringA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 CompareStringW");
        Collate<wchar_t>([](auto... args) { return K32::InvokeCompareStringW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 CompareStringEx");
        Collate<wchar_t>([](auto... args) {
            return K32::InvokeCompareStringEx(L"en-US", args..., nullptr, nullptr, 0);
        });
    }
    {
        SCOPED_TRACE("K32 CompareStringOrdinal");
        ByCodePoint(K32::InvokeCompareStringOrdinal);
    }
    {
        SCOPED_TRACE("K32 LCMapStringA");
        MapCase<char>([](auto... args) { return K32::InvokeLCMapStringA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 LCMapStringW");
        MapCase<wchar_t>([](auto... args) { return K32::InvokeLCMapStringW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 LCMapStringEx");
        MapCase<wchar_t>([](auto... args) {
            return K32::InvokeLCMapStringEx(L"en-US", args..., nullptr, nullptr, 0);
        });
    }
    {
        SCOPED_TRACE("K32 GetStringTypeA");
        Classify<char>([](auto... args) { return K32::InvokeGetStringTypeA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetStringTypeExA");
        Classify<char>([](auto... args) { return K32::InvokeGetStringTypeExA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetStringTypeW");
        Classify<wchar_t>(K32::InvokeGetStringTypeW);
    }
    {
        SCOPED_TRACE("K32 GetStringTypeExW");
        Classify<wchar_t>([](auto... args) { return K32::InvokeGetStringTypeExW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 FoldStringA");
        Fold<char>(K32::InvokeFoldStringA);
    }
    {
        SCOPED_TRACE("K32 FoldStringW");
        Fold<wchar_t>(K32::InvokeFoldStringW);
    }
    {
        SCOPED_TRACE("K32 GetStringScripts");
        ScriptNames(K32::InvokeGetStringScripts);
    }
    {
        SCOPED_TRACE("K32 NormalizeString IsNormalizedString");
        NormalForms(K32::InvokeNormalizeString,
            K32::InvokeIsNormalizedString);
    }
    {
        SCOPED_TRACE("K32 MultiByteToWideChar WideCharToMultiByte");
        Transcode(K32::InvokeMultiByteToWideChar,
            K32::InvokeWideCharToMultiByte);
    }
}

TEST(Func_Arguments_Nls, BaseRegionalText)
{
    {
        SCOPED_TRACE("KB GetLocaleInfoA");
        LocaleData<char>([](auto... args) { return KB::InvokeGetLocaleInfoA(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetLocaleInfoW");
        LocaleData<wchar_t>([](auto... args) { return KB::InvokeGetLocaleInfoW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetLocaleInfoEx");
        LocaleData<wchar_t>([](auto... args) { return KB::InvokeGetLocaleInfoEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("KB GetCalendarInfoW");
        Calendar<wchar_t>([](auto... args) { return KB::InvokeGetCalendarInfoW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetCalendarInfoEx");
        Calendar<wchar_t>([](auto cal, auto... args) { return KB::InvokeGetCalendarInfoEx(L"en-US", cal, nullptr, args...); });
    }
    {
        SCOPED_TRACE("KB GetNumberFormatW");
        FormatDecimal<wchar_t, NUMBERFMTW, false>([](auto... args) { return KB::InvokeGetNumberFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetNumberFormatEx");
        FormatDecimal<wchar_t, NUMBERFMTW, false>([](auto... args) { return KB::InvokeGetNumberFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("KB GetCurrencyFormatW");
        FormatDecimal<wchar_t, CURRENCYFMTW, true>([](auto... args) { return KB::InvokeGetCurrencyFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetCurrencyFormatEx");
        FormatDecimal<wchar_t, CURRENCYFMTW, true>([](auto... args) { return KB::InvokeGetCurrencyFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("KB GetDateFormatA");
        DateText<char>([](auto... args) { return KB::InvokeGetDateFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetDateFormatW");
        DateText<wchar_t>([](auto... args) { return KB::InvokeGetDateFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetDateFormatEx");
        DateText<wchar_t>([](auto... args) { return KB::InvokeGetDateFormatEx(L"en-US", args..., nullptr); });
    }
    {
        SCOPED_TRACE("KB GetTimeFormatA");
        TimeText<char>([](auto... args) { return KB::InvokeGetTimeFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetTimeFormatW");
        TimeText<wchar_t>([](auto... args) { return KB::InvokeGetTimeFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("KB GetTimeFormatEx");
        TimeText<wchar_t>([](auto... args) { return KB::InvokeGetTimeFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("KB GetGeoInfoW");
        Geography<wchar_t>([](auto... args) { return KB::InvokeGetGeoInfoW(244, args..., 0); });
    }
    {
        SCOPED_TRACE("KB GetGeoInfoEx GetUserDefaultGeoName");
        Country(KB::InvokeGetGeoInfoEx,
            KB::InvokeGetUserDefaultGeoName);
    }
}

TEST(Func_Arguments_Nls, KernelRegionalText)
{
    {
        SCOPED_TRACE("K32 GetLocaleInfoA");
        LocaleData<char>([](auto... args) { return K32::InvokeGetLocaleInfoA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetLocaleInfoW");
        LocaleData<wchar_t>([](auto... args) { return K32::InvokeGetLocaleInfoW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetLocaleInfoEx");
        LocaleData<wchar_t>([](auto... args) { return K32::InvokeGetLocaleInfoEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("K32 GetCalendarInfoA");
        Calendar<char>([](auto... args) { return K32::InvokeGetCalendarInfoA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetCalendarInfoW");
        Calendar<wchar_t>([](auto... args) { return K32::InvokeGetCalendarInfoW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetCalendarInfoEx");
        Calendar<wchar_t>([](auto cal, auto... args) { return K32::InvokeGetCalendarInfoEx(L"en-US", cal, nullptr, args...); });
    }
    {
        SCOPED_TRACE("K32 GetNumberFormatA");
        FormatDecimal<char, NUMBERFMTA, false>([](auto... args) { return K32::InvokeGetNumberFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetNumberFormatW");
        FormatDecimal<wchar_t, NUMBERFMTW, false>([](auto... args) { return K32::InvokeGetNumberFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetNumberFormatEx");
        FormatDecimal<wchar_t, NUMBERFMTW, false>([](auto... args) { return K32::InvokeGetNumberFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("K32 GetCurrencyFormatA");
        FormatDecimal<char, CURRENCYFMTA, true>([](auto... args) { return K32::InvokeGetCurrencyFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetCurrencyFormatW");
        FormatDecimal<wchar_t, CURRENCYFMTW, true>([](auto... args) { return K32::InvokeGetCurrencyFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetCurrencyFormatEx");
        FormatDecimal<wchar_t, CURRENCYFMTW, true>([](auto... args) { return K32::InvokeGetCurrencyFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("K32 GetDateFormatA");
        DateText<char>([](auto... args) { return K32::InvokeGetDateFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetDateFormatW");
        DateText<wchar_t>([](auto... args) { return K32::InvokeGetDateFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetDateFormatEx");
        DateText<wchar_t>([](auto... args) { return K32::InvokeGetDateFormatEx(L"en-US", args..., nullptr); });
    }
    {
        SCOPED_TRACE("K32 GetTimeFormatA");
        TimeText<char>([](auto... args) { return K32::InvokeGetTimeFormatA(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetTimeFormatW");
        TimeText<wchar_t>([](auto... args) { return K32::InvokeGetTimeFormatW(english, args...); });
    }
    {
        SCOPED_TRACE("K32 GetTimeFormatEx");
        TimeText<wchar_t>([](auto... args) { return K32::InvokeGetTimeFormatEx(L"en-US", args...); });
    }
    {
        SCOPED_TRACE("K32 GetGeoInfoA");
        Geography<char>([](auto... args) { return K32::InvokeGetGeoInfoA(244, args..., 0); });
    }
    {
        SCOPED_TRACE("K32 GetGeoInfoW");
        Geography<wchar_t>([](auto... args) { return K32::InvokeGetGeoInfoW(244, args..., 0); });
    }
    {
        SCOPED_TRACE("K32 GetGeoInfoEx GetUserDefaultGeoName");
        Country(K32::InvokeGetGeoInfoEx,
            K32::InvokeGetUserDefaultGeoName);
    }
}

TEST(Func_Arguments_Nls, BaseLocales)
{
    {
        SCOPED_TRACE("KB LCIDToLocaleName LocaleNameToLCID ResolveLocaleName IsValidLocale IsValidLocaleName IsValidLanguageGroup");
        LocaleNames(KB::InvokeLCIDToLocaleName,
            KB::InvokeLocaleNameToLCID,
            KB::InvokeResolveLocaleName,
            KB::InvokeIsValidLocale,
            KB::InvokeIsValidLocaleName,
            KB::InvokeIsValidLanguageGroup);
    }
    {
        SCOPED_TRACE("KB GetNLSVersion GetNLSVersionEx IsValidNLSVersion IsNLSDefinedString");
        NlsVersion(KB::InvokeGetNLSVersion,
            KB::InvokeGetNLSVersionEx,
            KB::InvokeIsValidNLSVersion,
            KB::InvokeIsNLSDefinedString);
    }
    {
        SCOPED_TRACE("KB GetCPInfo");
        CodePage<CPINFO>(KB::InvokeGetCPInfo);
    }
    {
        SCOPED_TRACE("KB GetCPInfoExW");
        CodePage<CPINFOEXW>([](auto cp, auto info) { return KB::InvokeGetCPInfoExW(cp, 0, info); });
    }
    {
        SCOPED_TRACE("KB GetACP GetOEMCP IsValidCodePage");
        CodePageQueries(KB::InvokeGetACP,
            KB::InvokeGetOEMCP,
            KB::InvokeIsValidCodePage);
    }
    {
        SCOPED_TRACE("KB GetSystemDefaultLocaleName GetSystemDefaultLCID GetSystemDefaultLangID GetSystemDefaultUILanguage");
        DefaultLocale(KB::InvokeGetSystemDefaultLocaleName,
            KB::InvokeGetSystemDefaultLCID,
            KB::InvokeGetSystemDefaultLangID,
            KB::InvokeGetSystemDefaultUILanguage, true);
    }
    {
        SCOPED_TRACE("KB GetUserDefaultLocaleName GetUserDefaultLCID GetUserDefaultLangID GetUserDefaultUILanguage");
        DefaultLocale(KB::InvokeGetUserDefaultLocaleName,
            KB::InvokeGetUserDefaultLCID,
            KB::InvokeGetUserDefaultLangID,
            KB::InvokeGetUserDefaultUILanguage, false);
    }
    {
        SCOPED_TRACE("KB GetThreadLocale SetThreadLocale GetThreadUILanguage");
        ThreadSettings(KB::InvokeGetThreadLocale,
            KB::InvokeSetThreadLocale,
            KB::InvokeGetThreadUILanguage);
    }
}

TEST(Func_Arguments_Nls, KernelLocales)
{
    {
        SCOPED_TRACE("K32 LCIDToLocaleName LocaleNameToLCID ResolveLocaleName IsValidLocale IsValidLocaleName IsValidLanguageGroup");
        LocaleNames(K32::InvokeLCIDToLocaleName,
            K32::InvokeLocaleNameToLCID,
            K32::InvokeResolveLocaleName,
            K32::InvokeIsValidLocale,
            K32::InvokeIsValidLocaleName,
            K32::InvokeIsValidLanguageGroup);
    }
    {
        SCOPED_TRACE("K32 GetNLSVersion GetNLSVersionEx IsValidNLSVersion IsNLSDefinedString");
        NlsVersion(K32::InvokeGetNLSVersion,
            K32::InvokeGetNLSVersionEx,
            K32::InvokeIsValidNLSVersion,
            K32::InvokeIsNLSDefinedString);
    }
    {
        SCOPED_TRACE("K32 GetCPInfo");
        CodePage<CPINFO>(K32::InvokeGetCPInfo);
    }
    {
        SCOPED_TRACE("K32 GetCPInfoExA");
        CodePage<CPINFOEXA>([](auto cp, auto info) { return K32::InvokeGetCPInfoExA(cp, 0, info); });
    }
    {
        SCOPED_TRACE("K32 GetCPInfoExW");
        CodePage<CPINFOEXW>([](auto cp, auto info) { return K32::InvokeGetCPInfoExW(cp, 0, info); });
    }
    {
        SCOPED_TRACE("K32 GetACP GetOEMCP IsValidCodePage");
        CodePageQueries(K32::InvokeGetACP,
            K32::InvokeGetOEMCP,
            K32::InvokeIsValidCodePage);
    }
    {
        SCOPED_TRACE("K32 GetSystemDefaultLocaleName GetSystemDefaultLCID GetSystemDefaultLangID GetSystemDefaultUILanguage");
        DefaultLocale(K32::InvokeGetSystemDefaultLocaleName,
            K32::InvokeGetSystemDefaultLCID,
            K32::InvokeGetSystemDefaultLangID,
            K32::InvokeGetSystemDefaultUILanguage, true);
    }
    {
        SCOPED_TRACE("K32 GetUserDefaultLocaleName GetUserDefaultLCID GetUserDefaultLangID GetUserDefaultUILanguage");
        DefaultLocale(K32::InvokeGetUserDefaultLocaleName,
            K32::InvokeGetUserDefaultLCID,
            K32::InvokeGetUserDefaultLangID,
            K32::InvokeGetUserDefaultUILanguage, false);
    }
    {
        SCOPED_TRACE("K32 GetThreadLocale SetThreadLocale GetThreadUILanguage");
        ThreadSettings(K32::InvokeGetThreadLocale,
            K32::InvokeSetThreadLocale,
            K32::InvokeGetThreadUILanguage);
    }
}

TEST(Func_Arguments_Nls, BaseLanguages)
{
    {
        SCOPED_TRACE("KB VerLanguageNameA VerLanguageNameW");
        LanguageLabels(KB::InvokeVerLanguageNameA,
            KB::InvokeVerLanguageNameW);
    }
    {
        SCOPED_TRACE("KB GetUserGeoID");
        GeographicIds(KB::InvokeGetUserGeoID);
    }
    {
        SCOPED_TRACE("KB GetProcessPreferredUILanguages");
        UiList(KB::InvokeGetProcessPreferredUILanguages);
    }
    {
        SCOPED_TRACE("KB GetThreadPreferredUILanguages");
        UiList(KB::InvokeGetThreadPreferredUILanguages);
    }
    {
        SCOPED_TRACE("KB GetSystemPreferredUILanguages");
        UiList(KB::InvokeGetSystemPreferredUILanguages);
    }
    {
        SCOPED_TRACE("KB GetUserPreferredUILanguages");
        UiList(KB::InvokeGetUserPreferredUILanguages);
    }
    {
        SCOPED_TRACE("KB GetUILanguageInfo");
        FallbackLanguages(KB::InvokeGetUILanguageInfo);
    }
}

TEST(Func_Arguments_Nls, KernelLanguages)
{
    {
        SCOPED_TRACE("K32 VerLanguageNameA VerLanguageNameW");
        LanguageLabels(K32::InvokeVerLanguageNameA,
            K32::InvokeVerLanguageNameW);
    }
    {
        SCOPED_TRACE("K32 GetUserGeoID");
        GeographicIds(K32::InvokeGetUserGeoID);
    }
    {
        SCOPED_TRACE("K32 GetProcessPreferredUILanguages");
        UiList(K32::InvokeGetProcessPreferredUILanguages);
    }
    {
        SCOPED_TRACE("K32 GetThreadPreferredUILanguages");
        UiList(K32::InvokeGetThreadPreferredUILanguages);
    }
    {
        SCOPED_TRACE("K32 GetSystemPreferredUILanguages");
        UiList(K32::InvokeGetSystemPreferredUILanguages);
    }
    {
        SCOPED_TRACE("K32 GetUserPreferredUILanguages");
        UiList(K32::InvokeGetUserPreferredUILanguages);
    }
    {
        SCOPED_TRACE("K32 GetUILanguageInfo");
        FallbackLanguages(K32::InvokeGetUILanguageInfo);
    }
}

TEST(Func_Arguments_Nls, BaseLanguageOverrides)
{
    {
        SCOPED_TRACE("KB GetProcessPreferredUILanguages SetProcessPreferredUILanguages");
        PreferenceOverride(KB::InvokeGetProcessPreferredUILanguages,
            KB::InvokeSetProcessPreferredUILanguages, 0U);
    }
    {
        SCOPED_TRACE("KB GetThreadPreferredUILanguages SetThreadPreferredUILanguages");
        PreferenceOverride(KB::InvokeGetThreadPreferredUILanguages,
            KB::InvokeSetThreadPreferredUILanguages, MUI_THREAD_LANGUAGES);
    }
}

TEST(Func_Arguments_Nls, KernelLanguageOverrides)
{
    {
        SCOPED_TRACE("K32 GetProcessPreferredUILanguages SetProcessPreferredUILanguages");
        PreferenceOverride(K32::InvokeGetProcessPreferredUILanguages,
            K32::InvokeSetProcessPreferredUILanguages, 0U);
    }
    {
        SCOPED_TRACE("K32 GetThreadPreferredUILanguages SetThreadPreferredUILanguages");
        PreferenceOverride(K32::InvokeGetThreadPreferredUILanguages,
            K32::InvokeSetThreadPreferredUILanguages, MUI_THREAD_LANGUAGES);
    }
}

TEST(Func_Arguments_Nls, BaseCivilTime)
{
    {
        SCOPED_TRACE("KB SystemTimeToFileTime FileTimeToSystemTime CompareFileTime");
        FileDate(KB::InvokeSystemTimeToFileTime,
            KB::InvokeFileTimeToSystemTime,
            KB::InvokeCompareFileTime);
    }
    {
        SCOPED_TRACE("KB FileTimeToLocalFileTime LocalFileTimeToFileTime");
        FileOffset(KB::InvokeFileTimeToLocalFileTime,
            KB::InvokeLocalFileTimeToFileTime);
    }
    {
        SCOPED_TRACE("KB SystemTimeToTzSpecificLocalTime TzSpecificLocalTimeToSystemTime");
        ZoneConversions<TIME_ZONE_INFORMATION>(KB::InvokeSystemTimeToTzSpecificLocalTime,
            KB::InvokeTzSpecificLocalTimeToSystemTime);
    }
    {
        SCOPED_TRACE("KB SystemTimeToTzSpecificLocalTimeEx TzSpecificLocalTimeToSystemTimeEx");
        ZoneConversions<DYNAMIC_TIME_ZONE_INFORMATION>(KB::InvokeSystemTimeToTzSpecificLocalTimeEx,
            KB::InvokeTzSpecificLocalTimeToSystemTimeEx);
    }
    {
        SCOPED_TRACE("KB GetTimeZoneInformation GetDynamicTimeZoneInformation GetTimeZoneInformationForYear");
        ZoneRules(KB::InvokeGetTimeZoneInformation,
            KB::InvokeGetDynamicTimeZoneInformation,
            KB::InvokeGetTimeZoneInformationForYear);
    }
    {
        SCOPED_TRACE("KB InternetTimeToSystemTimeA");
        WebDate<char>(KB::InvokeInternetTimeToSystemTimeA);
    }
    {
        SCOPED_TRACE("KB InternetTimeToSystemTimeW");
        WebDate<wchar_t>(KB::InvokeInternetTimeToSystemTimeW);
    }
}

TEST(Func_Arguments_Nls, KernelCivilTime)
{
    {
        SCOPED_TRACE("K32 SystemTimeToFileTime FileTimeToSystemTime CompareFileTime");
        FileDate(K32::InvokeSystemTimeToFileTime,
            K32::InvokeFileTimeToSystemTime,
            K32::InvokeCompareFileTime);
    }
    {
        SCOPED_TRACE("K32 FileTimeToLocalFileTime LocalFileTimeToFileTime");
        FileOffset(K32::InvokeFileTimeToLocalFileTime,
            K32::InvokeLocalFileTimeToFileTime);
    }
    {
        SCOPED_TRACE("K32 DosDateTimeToFileTime FileTimeToDosDateTime");
        DosDates(K32::InvokeDosDateTimeToFileTime,
            K32::InvokeFileTimeToDosDateTime);
    }
    {
        SCOPED_TRACE("K32 SystemTimeToTzSpecificLocalTime TzSpecificLocalTimeToSystemTime");
        ZoneConversions<TIME_ZONE_INFORMATION>(K32::InvokeSystemTimeToTzSpecificLocalTime,
            K32::InvokeTzSpecificLocalTimeToSystemTime);
    }
    {
        SCOPED_TRACE("K32 SystemTimeToTzSpecificLocalTimeEx TzSpecificLocalTimeToSystemTimeEx");
        ZoneConversions<DYNAMIC_TIME_ZONE_INFORMATION>(K32::InvokeSystemTimeToTzSpecificLocalTimeEx,
            K32::InvokeTzSpecificLocalTimeToSystemTimeEx);
    }
    {
        SCOPED_TRACE("K32 GetTimeZoneInformation GetDynamicTimeZoneInformation GetTimeZoneInformationForYear");
        ZoneRules(K32::InvokeGetTimeZoneInformation,
            K32::InvokeGetDynamicTimeZoneInformation,
            K32::InvokeGetTimeZoneInformationForYear);
    }
}

TEST(Func_Arguments_Nls, BaseClocks)
{
    {
        SCOPED_TRACE("KB GetSystemTime");
        ReadClock<SYSTEMTIME>(KB::InvokeGetSystemTime, ::GetSystemTime);
    }
    {
        SCOPED_TRACE("KB GetLocalTime");
        ReadClock<SYSTEMTIME>(KB::InvokeGetLocalTime, ::GetLocalTime);
    }
    {
        SCOPED_TRACE("KB GetSystemTimeAsFileTime");
        ReadClock<FILETIME>(KB::InvokeGetSystemTimeAsFileTime, ::GetSystemTimeAsFileTime);
    }
    {
        SCOPED_TRACE("KB GetSystemTimePreciseAsFileTime");
        ReadClock<FILETIME>(KB::InvokeGetSystemTimePreciseAsFileTime, ::GetSystemTimePreciseAsFileTime);
    }
    {
        SCOPED_TRACE("KB GetTickCount GetTickCount64 QueryUnbiasedInterruptTime");
        Elapsed(KB::InvokeGetTickCount,
            KB::InvokeGetTickCount64,
            KB::InvokeQueryUnbiasedInterruptTime);
    }
    {
        SCOPED_TRACE("KB QueryPerformanceCounter QueryPerformanceFrequency");
        GetCounters(KB::InvokeQueryPerformanceCounter,
            KB::InvokeQueryPerformanceFrequency);
    }
    {
        SCOPED_TRACE("KB QueryInterruptTime");
        InterruptTimes(KB::InvokeQueryInterruptTime, ::QueryInterruptTime);
    }
    {
        SCOPED_TRACE("KB QueryInterruptTimePrecise");
        InterruptTimes(KB::InvokeQueryInterruptTimePrecise, ::QueryInterruptTimePrecise);
    }
    {
        SCOPED_TRACE("KB QueryUnbiasedInterruptTimePrecise");
        InterruptTimes(KB::InvokeQueryUnbiasedInterruptTimePrecise, ::QueryUnbiasedInterruptTimePrecise);
    }
    {
        SCOPED_TRACE("KB GetSystemTimeAdjustment");
        Adjustment<std::uint32_t>(KB::InvokeGetSystemTimeAdjustment);
    }
    {
        SCOPED_TRACE("KB GetSystemTimeAdjustmentPrecise");
        Adjustment<std::uint64_t>(KB::InvokeGetSystemTimeAdjustmentPrecise);
    }
}

TEST(Func_Arguments_Nls, KernelClocks)
{
    {
        SCOPED_TRACE("K32 GetSystemTime");
        ReadClock<SYSTEMTIME>(K32::InvokeGetSystemTime, ::GetSystemTime);
    }
    {
        SCOPED_TRACE("K32 GetLocalTime");
        ReadClock<SYSTEMTIME>(K32::InvokeGetLocalTime, ::GetLocalTime);
    }
    {
        SCOPED_TRACE("K32 GetSystemTimeAsFileTime");
        ReadClock<FILETIME>(K32::InvokeGetSystemTimeAsFileTime, ::GetSystemTimeAsFileTime);
    }
    {
        SCOPED_TRACE("K32 GetSystemTimePreciseAsFileTime");
        ReadClock<FILETIME>(K32::InvokeGetSystemTimePreciseAsFileTime, ::GetSystemTimePreciseAsFileTime);
    }
    {
        SCOPED_TRACE("K32 GetTickCount GetTickCount64 QueryUnbiasedInterruptTime");
        Elapsed(K32::InvokeGetTickCount,
            K32::InvokeGetTickCount64,
            K32::InvokeQueryUnbiasedInterruptTime);
    }
    {
        SCOPED_TRACE("K32 QueryPerformanceCounter QueryPerformanceFrequency");
        GetCounters(K32::InvokeQueryPerformanceCounter,
            K32::InvokeQueryPerformanceFrequency);
    }
    {
        SCOPED_TRACE("K32 GetSystemTimeAdjustment");
        Adjustment<std::uint32_t>(K32::InvokeGetSystemTimeAdjustment);
    }
}
