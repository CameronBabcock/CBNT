/// @file Func_Arguments_UcrtCharacters.cpp
/// @brief Test ASCII masks, UTF-16 code units and Windows code page 932 in isolated CRT state.
/// Regenerate with Scripts/Generation/crt_character_cases.py.
#include <gtest/gtest.h>
#include <Layers/UcrtBaseExports.h>
#include <TestFixtures.h>

#include <cerrno>
#include <cstdint>
#include <locale.h>
#include <memory>
#include <string_view>
#include <type_traits>
#include <wctype.h>

namespace
{
namespace Api = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

struct Sample final
{
    int input;
    int selector;
    int expected;
};

// Predicate results are compared numerically, including the observed class
// mask where the UCRT returns more than a Boolean. The documented nonzero
// contract is weaker. Each rejected JIS conversion must also set EILSEQ.
template <std::size_t N, typename Query>
void Check(const char* name, const Sample (&examples)[N], Query query, int* conversionError = nullptr)
{
    SCOPED_TRACE(name);
    for (const auto& point : examples)
    {
        if (conversionError != nullptr) *conversionError = 0;
        const int result = static_cast<int>(query(point));
        const int condition = conversionError == nullptr ? 0 : *conversionError;
        EXPECT_EQ(result, point.expected) << point.input << " / " << point.selector;
        if (conversionError != nullptr)
        {
            EXPECT_EQ(condition, point.expected == 0 ? EILSEQ : 0) << point.input;
        }
    }
}

constexpr Sample Samples_isascii[]{
    { 0, 0, 1 }, { 127, 0, 1 }, { 0x80, 0, 0 }, { 0xFF, 0, 0 }, { -1, 0, 0 },
};

constexpr Sample Samples_iscsym[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 0 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_iscsymf[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_toascii[]{
    { 0, 0, 0 }, { 127, 0, 127 }, { 0x80, 0, 0 }, { 0xC1, 0, 65 }, { 0xFF, 0, 127 },
};

constexpr Sample Samples_isalnum_l[]{
    { 65, 0, 1 }, { 98, 0, 2 }, { 48, 0, 4 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 2 },
};

constexpr Sample Samples_isalpha_l[]{
    { 65, 0, 1 }, { 98, 0, 2 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 2 },
};

constexpr Sample Samples_isblank_l[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 64 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_iscntrl_l[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 32 },
    { 10, 0, 32 }, { 0, 0, 32 }, { 127, 0, 32 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_isctype[]{
    { 65, 1, 1 }, { 65, 2, 0 }, { 98, 2, 2 }, { 48, 4, 4 }, { 48, 1, 0 }, { 65, 0, 0 }, { 65, 0x2000, 0 },
};

constexpr Sample Samples_isdigit_l[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 4 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_isgraph_l[]{
    { 65, 0, 1 }, { 98, 0, 2 }, { 48, 0, 4 }, { 33, 0, 16 }, { 95, 0, 16 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 2 },
};

constexpr Sample Samples_isleadbyte_l[]{
    { 0x81, 0, 0x8000 }, { 0x9F, 0, 0x8000 }, { 0xE0, 0, 0x8000 }, { 0xFC, 0, 0x8000 }, { 64, 0, 0 },
    { 127, 0, 0 },
};

constexpr Sample Samples_islower_l[]{
    { 65, 0, 0 }, { 98, 0, 2 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 2 },
};

constexpr Sample Samples_ismbbalnum[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 }, { 0xA1, 0, 0 }, { 0xA6, 0, 1 },
};

constexpr Sample Samples_ismbbalpha[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 }, { 0xA1, 0, 0 }, { 0xA6, 0, 1 },
};

constexpr Sample Samples_ismbbblank[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 1 }, { 9, 0, 64 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 }, { 0xA1, 0, 1 }, { 0xA6, 0, 0 },
};

constexpr Sample Samples_ismbbgraph[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 }, { 0xA1, 0, 1 }, { 0xA6, 0, 1 },
};

constexpr Sample Samples_ismbbkalnum[]{
    { 0xA1, 0, 0 }, { 0xA5, 0, 0 }, { 0xA6, 0, 1 }, { 0xDF, 0, 1 }, { 0xE0, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbbkana[]{
    { 0xA1, 0, 1 }, { 0xA5, 0, 1 }, { 0xA6, 0, 1 }, { 0xDF, 0, 1 }, { 0xE0, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbbkpunct[]{
    { 0xA1, 0, 1 }, { 0xA5, 0, 1 }, { 0xA6, 0, 0 }, { 0xDF, 0, 0 }, { 0xE0, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbblead[]{
    { 0x81, 0, 1 }, { 0x9F, 0, 1 }, { 0xE0, 0, 1 }, { 0xFC, 0, 1 }, { 64, 0, 0 }, { 127, 0, 0 },
};

constexpr Sample Samples_ismbbprint[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 1 }, { 9, 0, 1 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 }, { 0xA1, 0, 1 }, { 0xA6, 0, 1 },
};

constexpr Sample Samples_ismbbpunct[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 }, { 0xA1, 0, 1 }, { 0xA6, 0, 0 },
};

constexpr Sample Samples_ismbbtrail[]{
    { 64, 0, 1 }, { 126, 0, 1 }, { 0x80, 0, 1 }, { 0xFC, 0, 1 }, { 63, 0, 0 }, { 127, 0, 0 },
};

constexpr Sample Samples_ismbcalnum[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_ismbcalpha[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_ismbcblank[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 1 }, { 9, 0, 64 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_ismbcgraph[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_ismbchira[]{
    { 0x829F, 0, 1 }, { 0x82A0, 0, 1 }, { 0x82F1, 0, 1 }, { 0x8340, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbckata[]{
    { 0x8340, 0, 1 }, { 0x8341, 0, 1 }, { 0x8396, 0, 1 }, { 0x82A0, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbcl0[]{
    { 0x8140, 0, 1 }, { 0x82A0, 0, 1 }, { 0x889E, 0, 1 }, { 0x889F, 0, 0 }, { 0x989F, 0, 0 },
};

constexpr Sample Samples_ismbcl1[]{
    { 0x889F, 0, 1 }, { 0x9872, 0, 1 }, { 0x8140, 0, 0 }, { 0x989F, 0, 0 }, { 0x82A0, 0, 0 },
};

constexpr Sample Samples_ismbcl2[]{
    { 0x989F, 0, 1 }, { 0xEA9E, 0, 1 }, { 0x8140, 0, 0 }, { 0x889F, 0, 0 }, { 0x82A0, 0, 0 },
};

constexpr Sample Samples_ismbclegal[]{
    { 0x8140, 0, 1 }, { 0x82A0, 0, 1 }, { 0x8240, 0, 1 }, { 0x813F, 0, 0 }, { 0x827F, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbclower[]{
    { 65, 0, 0 }, { 98, 0, 1 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 1 },
};

constexpr Sample Samples_ismbcprint[]{
    { 65, 0, 1 }, { 98, 0, 1 }, { 48, 0, 1 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 1 }, { 9, 0, 1 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 1 },
};

constexpr Sample Samples_ismbcpunct[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 1 }, { 95, 0, 1 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_ismbcspace[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 8 }, { 9, 0, 8 },
    { 10, 0, 8 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_ismbcsymbol[]{
    { 0x8141, 0, 1 }, { 0x81AC, 0, 1 }, { 0x8140, 0, 0 }, { 0x82A0, 0, 0 }, { 65, 0, 0 },
};

constexpr Sample Samples_ismbcupper[]{
    { 65, 0, 1 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 0 },
};

constexpr Sample Samples_isprint_l[]{
    { 65, 0, 1 }, { 98, 0, 2 }, { 48, 0, 4 }, { 33, 0, 16 }, { 95, 0, 16 }, { 32, 0, 64 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 1 }, { 113, 0, 2 },
};

constexpr Sample Samples_ispunct_l[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 16 }, { 95, 0, 16 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_iswalnum_l[]{
    { 65, 0, 0x101 }, { 98, 0, 0x102 }, { 48, 0, 4 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0x101 }, { 113, 0, 0x102 },
};

constexpr Sample Samples_iswalpha_l[]{
    { 65, 0, 0x101 }, { 98, 0, 0x102 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0x101 }, { 113, 0, 0x102 },
};

constexpr Sample Samples_iswblank_l[]{
    { 65, 0, 0 }, { 98, 0, 0 }, { 48, 0, 0 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 64 }, { 9, 0, 64 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0 }, { 113, 0, 0 },
};

constexpr Sample Samples_iswgraph_l[]{
    { 65, 0, 0x101 }, { 98, 0, 0x102 }, { 48, 0, 4 }, { 33, 0, 16 }, { 95, 0, 16 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0x101 }, { 113, 0, 0x102 },
};

constexpr Sample Samples_iswprint_l[]{
    { 65, 0, 0x101 }, { 98, 0, 0x102 }, { 48, 0, 4 }, { 33, 0, 16 }, { 95, 0, 16 }, { 32, 0, 64 },
    { 9, 0, 0 }, { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0x101 }, { 113, 0, 0x102 },
};

constexpr Sample Samples_iswxdigit_l[]{
    { 65, 0, 0x80 }, { 98, 0, 0x80 }, { 48, 0, 0x80 }, { 33, 0, 0 }, { 95, 0, 0 }, { 32, 0, 0 }, { 9, 0, 0 },
    { 10, 0, 0 }, { 0, 0, 0 }, { 127, 0, 0 }, { 70, 0, 0x80 }, { 113, 0, 0 },
};

constexpr Sample Samples_mbbtombc[]{
    { 65, 0, 0x8260 }, { 97, 0, 0x8281 }, { 48, 0, 0x824F }, { 0xB1, 0, 0x8341 },
};

constexpr Sample Samples_mbbtype[]{
    { 65, 0, 0 }, { 0x82, 0, 1 }, { 0xA0, 1, 2 }, { 127, 1, -1 }, { 127, 0, -1 }, { 65, 7, 0 },
};

constexpr Sample Samples_mbcjistojms[]{
    { 0x2121, 0, 0x8140 }, { 0x2422, 0, 0x82A0 }, { 0x2522, 0, 0x8341 }, { 0x2020, 0, 0 },
};

constexpr Sample Samples_mbcjmstojis[]{
    { 0x8140, 0, 0x2121 }, { 0x82A0, 0, 0x2422 }, { 0x8341, 0, 0x2522 }, { 0x813F, 0, 0 },
};

constexpr Sample Samples_mbctohira[]{
    { 0x8340, 0, 0x829F }, { 0x8341, 0, 0x82A0 }, { 0x82A0, 0, 0x82A0 }, { 65, 0, 65 },
};

constexpr Sample Samples_mbctokata[]{
    { 0x829F, 0, 0x8340 }, { 0x82A0, 0, 0x8341 }, { 0x8341, 0, 0x8341 }, { 65, 0, 65 },
};

constexpr Sample Samples_mbctolower[]{
    { 65, 0, 97 }, { 98, 0, 98 }, { 48, 0, 48 }, { 0x8260, 0, 0x8281 }, { 0x8281, 0, 0x8281 },
};

constexpr Sample Samples_mbctombb[]{
    { 0x8260, 0, 65 }, { 0x8281, 0, 97 }, { 0x824F, 0, 48 }, { 0x8341, 0, 0xB1 },
};

constexpr Sample Samples_mbctoupper[]{
    { 65, 0, 65 }, { 98, 0, 66 }, { 48, 0, 48 }, { 0x8260, 0, 0x8260 }, { 0x8281, 0, 0x8260 },
};

constexpr Sample Samples_o_tolower[]{
    { 65, 0, 97 }, { 77, 0, 109 }, { 90, 0, 122 },
};

constexpr Sample Samples_o_tolower_l[]{
    { 65, 0, 97 }, { 98, 0, 98 }, { 48, 0, 48 }, { 33, 0, 33 }, { 95, 0, 95 }, { 32, 0, 32 }, { 9, 0, 9 },
    { 10, 0, 10 }, { 0, 0, 0 }, { 127, 0, 127 }, { 70, 0, 102 }, { 113, 0, 113 },
};

constexpr Sample Samples_o_toupper[]{
    { 97, 0, 65 }, { 109, 0, 77 }, { 122, 0, 90 },
};

constexpr Sample Samples_o_toupper_l[]{
    { 65, 0, 65 }, { 98, 0, 66 }, { 48, 0, 48 }, { 33, 0, 33 }, { 95, 0, 95 }, { 32, 0, 32 }, { 9, 0, 9 },
    { 10, 0, 10 }, { 0, 0, 0 }, { 127, 0, 127 }, { 70, 0, 70 }, { 113, 0, 81 },
};

constexpr Sample Samples_o_btowc[]{
    { 65, 0, 65 }, { 0, 0, 0 }, { 127, 0, 127 }, { -1, 0, 0xFFFF },
};

constexpr Sample Samples_o_iswascii[]{
    { 0, 0, 1 }, { 127, 0, 1 }, { 0x80, 0, 0 }, { 0xFFFF, 0, 0 },
};

constexpr Sample Samples_o_wctob[]{
    { 65, 0, 65 }, { 0, 0, 0 }, { 127, 0, 127 }, { 0xFFFF, 0, -1 },
};

constexpr Sample Samplestowctrans[]{
    { 65, 1, 65 }, { 98, 2, 98 }, { 65, 2, 97 }, { 98, 1, 66 }, { 48, 1, 48 }, { 48, 2, 48 }, { 65, 0, 97 },
};

void PrimaryBasicAndWide()
{
    const auto selected = Api::Invokesetlocale(LC_ALL, "C").value();
    ASSERT_NE(selected, nullptr);
    EXPECT_STREQ(selected, "C");
    ASSERT_EQ(Api::Invoke_setmbcp(0).value(), 0);
    ASSERT_EQ(Api::Invoke_getmbcp().value(), 0);
    const auto raw = Api::Invoke_create_locale(LC_ALL, "C").value();
    ASSERT_NE(raw, nullptr);
    const auto release = [](auto handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<decltype(raw)>, decltype(release)> locale(raw, release);

    Check("__isascii", Samples_isascii, [](const Sample& point)
    {
        return Api::Invoke_isascii(point.input).value();
    });
    Check("__iscsym", Samples_iscsym, [](const Sample& point)
    {
        return Api::Invoke_iscsym(point.input).value();
    });
    Check("__iscsymf", Samples_iscsymf, [](const Sample& point)
    {
        return Api::Invoke_iscsymf(point.input).value();
    });
    Check("__iswcsym", Samples_iscsym, [](const Sample& point)
    {
        return Api::Invoke_iswcsym(static_cast<wint_t>(point.input)).value();
    });
    Check("__iswcsymf", Samples_iscsymf, [](const Sample& point)
    {
        return Api::Invoke_iswcsymf(static_cast<wint_t>(point.input)).value();
    });
    Check("__toascii", Samples_toascii, [](const Sample& point)
    {
        return Api::Invoke_toascii(point.input).value();
    });
    Check("_isalnum_l / nullptr", Samples_isalnum_l, [](const Sample& point)
    {
        return Api::Invoke_isalnum_l(point.input, nullptr).value();
    });
    Check("_isalnum_l / locale.get()", Samples_isalnum_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isalnum_l(point.input, locale.get()).value();
    });
    Check("_isalpha_l / nullptr", Samples_isalpha_l, [](const Sample& point)
    {
        return Api::Invoke_isalpha_l(point.input, nullptr).value();
    });
    Check("_isalpha_l / locale.get()", Samples_isalpha_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isalpha_l(point.input, locale.get()).value();
    });
    Check("_isblank_l / nullptr", Samples_isblank_l, [](const Sample& point)
    {
        return Api::Invoke_isblank_l(point.input, nullptr).value();
    });
    Check("_isblank_l / locale.get()", Samples_isblank_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isblank_l(point.input, locale.get()).value();
    });
    Check("_iscntrl_l / nullptr", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invoke_iscntrl_l(point.input, nullptr).value();
    });
    Check("_iscntrl_l / locale.get()", Samples_iscntrl_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iscntrl_l(point.input, locale.get()).value();
    });
    Check("_isctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_isctype(point.input, point.selector).value();
    });
    Check("_isctype_l / nullptr", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_isctype_l(point.input, point.selector, nullptr).value();
    });
    Check("_isctype_l / locale.get()", Samples_isctype, [&locale](const Sample& point)
    {
        return Api::Invoke_isctype_l(point.input, point.selector, locale.get()).value();
    });
    Check("_isdigit_l / nullptr", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_isdigit_l(point.input, nullptr).value();
    });
    Check("_isdigit_l / locale.get()", Samples_isdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isdigit_l(point.input, locale.get()).value();
    });
    Check("_isgraph_l / nullptr", Samples_isgraph_l, [](const Sample& point)
    {
        return Api::Invoke_isgraph_l(point.input, nullptr).value();
    });
    Check("_isgraph_l / locale.get()", Samples_isgraph_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isgraph_l(point.input, locale.get()).value();
    });
    Check("_islower_l / nullptr", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invoke_islower_l(point.input, nullptr).value();
    });
    Check("_islower_l / locale.get()", Samples_islower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_islower_l(point.input, locale.get()).value();
    });
    Check("_isprint_l / nullptr", Samples_isprint_l, [](const Sample& point)
    {
        return Api::Invoke_isprint_l(point.input, nullptr).value();
    });
    Check("_isprint_l / locale.get()", Samples_isprint_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isprint_l(point.input, locale.get()).value();
    });
    Check("_ispunct_l / nullptr", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invoke_ispunct_l(point.input, nullptr).value();
    });
    Check("_ispunct_l / locale.get()", Samples_ispunct_l, [&locale](const Sample& point)
    {
        return Api::Invoke_ispunct_l(point.input, locale.get()).value();
    });
    Check("_isspace_l / nullptr", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_isspace_l(point.input, nullptr).value();
    });
    Check("_isspace_l / locale.get()", Samples_ismbcspace, [&locale](const Sample& point)
    {
        return Api::Invoke_isspace_l(point.input, locale.get()).value();
    });
    Check("_isupper_l / nullptr", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_isupper_l(point.input, nullptr).value();
    });
    Check("_isupper_l / locale.get()", Samples_ismbcupper, [&locale](const Sample& point)
    {
        return Api::Invoke_isupper_l(point.input, locale.get()).value();
    });
    Check("_iswalnum_l / nullptr", Samples_iswalnum_l, [](const Sample& point)
    {
        return Api::Invoke_iswalnum_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswalnum_l / locale.get()", Samples_iswalnum_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswalnum_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswalpha_l / nullptr", Samples_iswalpha_l, [](const Sample& point)
    {
        return Api::Invoke_iswalpha_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswalpha_l / locale.get()", Samples_iswalpha_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswalpha_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswblank_l / nullptr", Samples_iswblank_l, [](const Sample& point)
    {
        return Api::Invoke_iswblank_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswblank_l / locale.get()", Samples_iswblank_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswblank_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswcntrl_l / nullptr", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invoke_iswcntrl_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswcntrl_l / locale.get()", Samples_iscntrl_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswcntrl_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswcsym_l / nullptr", Samples_iscsym, [](const Sample& point)
    {
        return Api::Invoke_iswcsym_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswcsym_l / locale.get()", Samples_iscsym, [&locale](const Sample& point)
    {
        return Api::Invoke_iswcsym_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswcsymf_l / nullptr", Samples_iscsymf, [](const Sample& point)
    {
        return Api::Invoke_iswcsymf_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswcsymf_l / locale.get()", Samples_iscsymf, [&locale](const Sample& point)
    {
        return Api::Invoke_iswcsymf_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswctype_l / nullptr", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_iswctype_l(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector), nullptr).value();
    });
    Check("_iswctype_l / locale.get()", Samples_isctype, [&locale](const Sample& point)
    {
        return Api::Invoke_iswctype_l(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector), locale.get()).value();
    });
    Check("_iswdigit_l / nullptr", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_iswdigit_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswdigit_l / locale.get()", Samples_isdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswdigit_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswgraph_l / nullptr", Samples_iswgraph_l, [](const Sample& point)
    {
        return Api::Invoke_iswgraph_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswgraph_l / locale.get()", Samples_iswgraph_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswgraph_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswlower_l / nullptr", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invoke_iswlower_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswlower_l / locale.get()", Samples_islower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswlower_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswprint_l / nullptr", Samples_iswprint_l, [](const Sample& point)
    {
        return Api::Invoke_iswprint_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswprint_l / locale.get()", Samples_iswprint_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswprint_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswpunct_l / nullptr", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invoke_iswpunct_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswpunct_l / locale.get()", Samples_ispunct_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswpunct_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswspace_l / nullptr", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_iswspace_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswspace_l / locale.get()", Samples_ismbcspace, [&locale](const Sample& point)
    {
        return Api::Invoke_iswspace_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswupper_l / nullptr", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_iswupper_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswupper_l / locale.get()", Samples_ismbcupper, [&locale](const Sample& point)
    {
        return Api::Invoke_iswupper_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_iswxdigit_l / nullptr", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invoke_iswxdigit_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_iswxdigit_l / locale.get()", Samples_iswxdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_iswxdigit_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_isxdigit_l / nullptr", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invoke_isxdigit_l(point.input, nullptr).value();
    });
    Check("_isxdigit_l / locale.get()", Samples_iswxdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isxdigit_l(point.input, locale.get()).value();
    });
    Check("_tolower", Samples_o_tolower, [](const Sample& point)
    {
        return Api::Invoke_tolower(point.input).value();
    });
    Check("_tolower_l / nullptr", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_tolower_l(point.input, nullptr).value();
    });
    Check("_tolower_l / locale.get()", Samples_o_tolower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_tolower_l(point.input, locale.get()).value();
    });
    Check("_toupper", Samples_o_toupper, [](const Sample& point)
    {
        return Api::Invoke_toupper(point.input).value();
    });
    Check("_toupper_l / nullptr", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_toupper_l(point.input, nullptr).value();
    });
    Check("_toupper_l / locale.get()", Samples_o_toupper_l, [&locale](const Sample& point)
    {
        return Api::Invoke_toupper_l(point.input, locale.get()).value();
    });
    Check("_towlower_l / nullptr", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_towlower_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_towlower_l / locale.get()", Samples_o_tolower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_towlower_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_towupper_l / nullptr", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_towupper_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_towupper_l / locale.get()", Samples_o_toupper_l, [&locale](const Sample& point)
    {
        return Api::Invoke_towupper_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("btowc", Samples_o_btowc, [](const Sample& point)
    {
        return Api::Invokebtowc(point.input).value();
    });
    Check("is_wctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invokeis_wctype(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector)).value();
    });
    Check("isalnum", Samples_isalnum_l, [](const Sample& point)
    {
        return Api::Invokeisalnum(point.input).value();
    });
    Check("isalpha", Samples_isalpha_l, [](const Sample& point)
    {
        return Api::Invokeisalpha(point.input).value();
    });
    Check("isblank", Samples_iswblank_l, [](const Sample& point)
    {
        return Api::Invokeisblank(point.input).value();
    });
    Check("iscntrl", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invokeiscntrl(point.input).value();
    });
    Check("isdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invokeisdigit(point.input).value();
    });
    Check("isgraph", Samples_isgraph_l, [](const Sample& point)
    {
        return Api::Invokeisgraph(point.input).value();
    });
    Check("islower", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invokeislower(point.input).value();
    });
    Check("isprint", Samples_isprint_l, [](const Sample& point)
    {
        return Api::Invokeisprint(point.input).value();
    });
    Check("ispunct", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invokeispunct(point.input).value();
    });
    Check("isspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invokeisspace(point.input).value();
    });
    Check("isupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invokeisupper(point.input).value();
    });
    Check("iswalnum", Samples_iswalnum_l, [](const Sample& point)
    {
        return Api::Invokeiswalnum(static_cast<wint_t>(point.input)).value();
    });
    Check("iswalpha", Samples_iswalpha_l, [](const Sample& point)
    {
        return Api::Invokeiswalpha(static_cast<wint_t>(point.input)).value();
    });
    Check("iswascii", Samples_o_iswascii, [](const Sample& point)
    {
        return Api::Invokeiswascii(static_cast<wint_t>(point.input)).value();
    });
    Check("iswblank", Samples_iswblank_l, [](const Sample& point)
    {
        return Api::Invokeiswblank(static_cast<wint_t>(point.input)).value();
    });
    Check("iswcntrl", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invokeiswcntrl(static_cast<wint_t>(point.input)).value();
    });
    Check("iswctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invokeiswctype(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector)).value();
    });
    Check("iswdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invokeiswdigit(static_cast<wint_t>(point.input)).value();
    });
    Check("iswgraph", Samples_iswgraph_l, [](const Sample& point)
    {
        return Api::Invokeiswgraph(static_cast<wint_t>(point.input)).value();
    });
    Check("iswlower", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invokeiswlower(static_cast<wint_t>(point.input)).value();
    });
    Check("iswprint", Samples_iswprint_l, [](const Sample& point)
    {
        return Api::Invokeiswprint(static_cast<wint_t>(point.input)).value();
    });
    Check("iswpunct", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invokeiswpunct(static_cast<wint_t>(point.input)).value();
    });
    Check("iswspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invokeiswspace(static_cast<wint_t>(point.input)).value();
    });
    Check("iswupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invokeiswupper(static_cast<wint_t>(point.input)).value();
    });
    Check("iswxdigit", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invokeiswxdigit(static_cast<wint_t>(point.input)).value();
    });
    Check("isxdigit", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invokeisxdigit(point.input).value();
    });
    Check("tolower", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoketolower(point.input).value();
    });
    Check("toupper", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoketoupper(point.input).value();
    });
    Check("towctrans", Samplestowctrans, [](const Sample& point)
    {
        return Api::Invoketowctrans(static_cast<wint_t>(point.input), static_cast<wctrans_t>(point.selector)).value();
    });
    Check("towlower", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoketowlower(static_cast<wint_t>(point.input)).value();
    });
    Check("towupper", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoketowupper(static_cast<wint_t>(point.input)).value();
    });
    Check("wctob", Samples_o_wctob, [](const Sample& point)
    {
        return Api::Invokewctob(static_cast<wint_t>(point.input)).value();
    });
    EXPECT_EQ(Api::Invokewctrans("tolower").value(), 2);
    EXPECT_EQ(Api::Invokewctrans("toupper").value(), 1);
    EXPECT_EQ(Api::Invokewctrans("unknown").value(), 0);
    EXPECT_EQ(Api::Invokewctype("upper").value(), 1);
    EXPECT_EQ(Api::Invokewctype("lower").value(), 2);
    EXPECT_EQ(Api::Invokewctype("digit").value(), 4);
    EXPECT_EQ(Api::Invokewctype("alpha").value(), 0x103);
    EXPECT_EQ(Api::Invokewctype("unknown").value(), 0);
}

void AlternateBasicAndWide()
{
    const auto selected = Api::Invoke_o_setlocale(LC_ALL, "C").value();
    ASSERT_NE(selected, nullptr);
    EXPECT_STREQ(selected, "C");
    ASSERT_EQ(Api::Invoke_o_setmbcp(0).value(), 0);
    ASSERT_EQ(Api::Invoke_o_getmbcp().value(), 0);
    const auto raw = Api::Invoke_o_create_locale(LC_ALL, "C").value();
    ASSERT_NE(raw, nullptr);
    const auto release = [](auto handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<decltype(raw)>, decltype(release)> locale(raw, release);

    Check("_o__isctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_o_isctype(point.input, point.selector).value();
    });
    Check("_o__isctype_l / nullptr", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_o_isctype_l(point.input, point.selector, nullptr).value();
    });
    Check("_o__isctype_l / locale.get()", Samples_isctype, [&locale](const Sample& point)
    {
        return Api::Invoke_o_isctype_l(point.input, point.selector, locale.get()).value();
    });
    Check("_o__iswctype_l / nullptr", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_o_iswctype_l(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector), nullptr).value();
    });
    Check("_o__iswctype_l / locale.get()", Samples_isctype, [&locale](const Sample& point)
    {
        return Api::Invoke_o_iswctype_l(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector), locale.get()).value();
    });
    Check("_o__tolower", Samples_o_tolower, [](const Sample& point)
    {
        return Api::Invoke_o_tolower(point.input).value();
    });
    Check("_o__tolower_l / nullptr", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_o_tolower_l(point.input, nullptr).value();
    });
    Check("_o__tolower_l / locale.get()", Samples_o_tolower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_tolower_l(point.input, locale.get()).value();
    });
    Check("_o__toupper", Samples_o_toupper, [](const Sample& point)
    {
        return Api::Invoke_o_toupper(point.input).value();
    });
    Check("_o__toupper_l / nullptr", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_o_toupper_l(point.input, nullptr).value();
    });
    Check("_o__toupper_l / locale.get()", Samples_o_toupper_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_toupper_l(point.input, locale.get()).value();
    });
    Check("_o__towlower_l / nullptr", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_o_towlower_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_o__towlower_l / locale.get()", Samples_o_tolower_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_towlower_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_o__towupper_l / nullptr", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_o_towupper_l(static_cast<wint_t>(point.input), nullptr).value();
    });
    Check("_o__towupper_l / locale.get()", Samples_o_toupper_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_towupper_l(static_cast<wint_t>(point.input), locale.get()).value();
    });
    Check("_o_btowc", Samples_o_btowc, [](const Sample& point)
    {
        return Api::Invoke_o_btowc(point.input).value();
    });
    Check("_o_is_wctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_o_is_wctype(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector)).value();
    });
    Check("_o_isalnum", Samples_isalnum_l, [](const Sample& point)
    {
        return Api::Invoke_o_isalnum(point.input).value();
    });
    Check("_o_isalpha", Samples_isalpha_l, [](const Sample& point)
    {
        return Api::Invoke_o_isalpha(point.input).value();
    });
    Check("_o_isblank", Samples_iswblank_l, [](const Sample& point)
    {
        return Api::Invoke_o_isblank(point.input).value();
    });
    Check("_o_iscntrl", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invoke_o_iscntrl(point.input).value();
    });
    Check("_o_isdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_isdigit(point.input).value();
    });
    Check("_o_isgraph", Samples_isgraph_l, [](const Sample& point)
    {
        return Api::Invoke_o_isgraph(point.input).value();
    });
    Check("_o_islower", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invoke_o_islower(point.input).value();
    });
    Check("_o_isprint", Samples_isprint_l, [](const Sample& point)
    {
        return Api::Invoke_o_isprint(point.input).value();
    });
    Check("_o_ispunct", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invoke_o_ispunct(point.input).value();
    });
    Check("_o_isspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_o_isspace(point.input).value();
    });
    Check("_o_isupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_o_isupper(point.input).value();
    });
    Check("_o_iswalnum", Samples_iswalnum_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswalnum(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswalpha", Samples_iswalpha_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswalpha(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswascii", Samples_o_iswascii, [](const Sample& point)
    {
        return Api::Invoke_o_iswascii(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswblank", Samples_iswblank_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswblank(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswcntrl", Samples_iscntrl_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswcntrl(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswctype", Samples_isctype, [](const Sample& point)
    {
        return Api::Invoke_o_iswctype(static_cast<wint_t>(point.input), static_cast<wctype_t>(point.selector)).value();
    });
    Check("_o_iswdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswdigit(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswgraph", Samples_iswgraph_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswgraph(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswlower", Samples_islower_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswlower(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswprint", Samples_iswprint_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswprint(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswpunct", Samples_ispunct_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswpunct(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_o_iswspace(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_o_iswupper(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_iswxdigit", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_iswxdigit(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_isxdigit", Samples_iswxdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_isxdigit(point.input).value();
    });
    Check("_o_tolower", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_o_tolower_Ord1700(point.input).value();
    });
    Check("_o_toupper", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_o_toupper_Ord1701(point.input).value();
    });
    Check("_o_towlower", Samples_o_tolower_l, [](const Sample& point)
    {
        return Api::Invoke_o_towlower(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_towupper", Samples_o_toupper_l, [](const Sample& point)
    {
        return Api::Invoke_o_towupper(static_cast<wint_t>(point.input)).value();
    });
    Check("_o_wctob", Samples_o_wctob, [](const Sample& point)
    {
        return Api::Invoke_o_wctob(static_cast<wint_t>(point.input)).value();
    });
}

int CharacterBasicAndWide()
{
    PrimaryBasicAndWide();
    AlternateBasicAndWide();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterCharacterBasicAndWide("CharacterBasicAndWide", &CharacterBasicAndWide);

TEST(Func_Arguments_UcrtCharacters, BasicAndWide)
{
    const auto child = Fix::RunSelfChildProbe("CharacterBasicAndWide", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

void PrimaryCodePage932()
{
    const auto selected = Api::Invokesetlocale(LC_ALL, ".932").value();
    ASSERT_NE(selected, nullptr);
    EXPECT_NE(std::string_view(selected).find(".932"), std::string_view::npos);
    ASSERT_EQ(Api::Invoke_setmbcp(932).value(), 0);
    ASSERT_EQ(Api::Invoke_getmbcp().value(), 932);
    const auto raw = Api::Invoke_create_locale(LC_ALL, ".932").value();
    ASSERT_NE(raw, nullptr);
    const auto release = [](auto handle) { Api::Invoke_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<decltype(raw)>, decltype(release)> locale(raw, release);
    int* const conversionError = Api::Invoke_errno().value();
    ASSERT_NE(conversionError, nullptr);

    Check("_isleadbyte_l / nullptr", Samples_isleadbyte_l, [](const Sample& point)
    {
        return Api::Invoke_isleadbyte_l(point.input, nullptr).value();
    });
    Check("_isleadbyte_l / locale.get()", Samples_isleadbyte_l, [&locale](const Sample& point)
    {
        return Api::Invoke_isleadbyte_l(point.input, locale.get()).value();
    });
    Check("_ismbbalnum", Samples_ismbbalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbbalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbalnum_l / nullptr", Samples_ismbbalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbbalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbalnum_l / locale.get()", Samples_ismbbalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbalpha", Samples_ismbbalpha, [](const Sample& point)
    {
        return Api::Invoke_ismbbalpha(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbalpha_l / nullptr", Samples_ismbbalpha, [](const Sample& point)
    {
        return Api::Invoke_ismbbalpha_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbalpha_l / locale.get()", Samples_ismbbalpha, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbalpha_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbblank", Samples_ismbbblank, [](const Sample& point)
    {
        return Api::Invoke_ismbbblank(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbblank_l / nullptr", Samples_ismbbblank, [](const Sample& point)
    {
        return Api::Invoke_ismbbblank_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbblank_l / locale.get()", Samples_ismbbblank, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbblank_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbgraph", Samples_ismbbgraph, [](const Sample& point)
    {
        return Api::Invoke_ismbbgraph(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbgraph_l / nullptr", Samples_ismbbgraph, [](const Sample& point)
    {
        return Api::Invoke_ismbbgraph_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbgraph_l / locale.get()", Samples_ismbbgraph, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbgraph_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbkalnum", Samples_ismbbkalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbbkalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbkalnum_l / nullptr", Samples_ismbbkalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbbkalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbkalnum_l / locale.get()", Samples_ismbbkalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbkalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbkana", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_ismbbkana(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbkana_l / nullptr", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_ismbbkana_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbkana_l / locale.get()", Samples_ismbbkana, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbkana_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbkprint", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_ismbbkprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbkprint_l / nullptr", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_ismbbkprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbkprint_l / locale.get()", Samples_ismbbkana, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbkprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbkpunct", Samples_ismbbkpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbbkpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbkpunct_l / nullptr", Samples_ismbbkpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbbkpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbkpunct_l / locale.get()", Samples_ismbbkpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbkpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbblead", Samples_ismbblead, [](const Sample& point)
    {
        return Api::Invoke_ismbblead(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbblead_l / nullptr", Samples_ismbblead, [](const Sample& point)
    {
        return Api::Invoke_ismbblead_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbblead_l / locale.get()", Samples_ismbblead, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbblead_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbprint", Samples_ismbbprint, [](const Sample& point)
    {
        return Api::Invoke_ismbbprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbprint_l / nullptr", Samples_ismbbprint, [](const Sample& point)
    {
        return Api::Invoke_ismbbprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbprint_l / locale.get()", Samples_ismbbprint, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbpunct", Samples_ismbbpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbbpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbpunct_l / nullptr", Samples_ismbbpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbbpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbpunct_l / locale.get()", Samples_ismbbpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbbtrail", Samples_ismbbtrail, [](const Sample& point)
    {
        return Api::Invoke_ismbbtrail(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbbtrail_l / nullptr", Samples_ismbbtrail, [](const Sample& point)
    {
        return Api::Invoke_ismbbtrail_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbbtrail_l / locale.get()", Samples_ismbbtrail, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbbtrail_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcalnum", Samples_ismbcalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbcalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcalnum_l / nullptr", Samples_ismbcalnum, [](const Sample& point)
    {
        return Api::Invoke_ismbcalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcalnum_l / locale.get()", Samples_ismbcalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcalpha", Samples_ismbcalpha, [](const Sample& point)
    {
        return Api::Invoke_ismbcalpha(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcalpha_l / nullptr", Samples_ismbcalpha, [](const Sample& point)
    {
        return Api::Invoke_ismbcalpha_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcalpha_l / locale.get()", Samples_ismbcalpha, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcalpha_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcblank", Samples_ismbcblank, [](const Sample& point)
    {
        return Api::Invoke_ismbcblank(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcblank_l / nullptr", Samples_ismbcblank, [](const Sample& point)
    {
        return Api::Invoke_ismbcblank_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcblank_l / locale.get()", Samples_ismbcblank, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcblank_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_ismbcdigit(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcdigit_l / nullptr", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_ismbcdigit_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcdigit_l / locale.get()", Samples_isdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcdigit_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcgraph", Samples_ismbcgraph, [](const Sample& point)
    {
        return Api::Invoke_ismbcgraph(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcgraph_l / nullptr", Samples_ismbcgraph, [](const Sample& point)
    {
        return Api::Invoke_ismbcgraph_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcgraph_l / locale.get()", Samples_ismbcgraph, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcgraph_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbchira", Samples_ismbchira, [](const Sample& point)
    {
        return Api::Invoke_ismbchira(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbchira_l / nullptr", Samples_ismbchira, [](const Sample& point)
    {
        return Api::Invoke_ismbchira_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbchira_l / locale.get()", Samples_ismbchira, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbchira_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbckata", Samples_ismbckata, [](const Sample& point)
    {
        return Api::Invoke_ismbckata(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbckata_l / nullptr", Samples_ismbckata, [](const Sample& point)
    {
        return Api::Invoke_ismbckata_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbckata_l / locale.get()", Samples_ismbckata, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbckata_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcl0", Samples_ismbcl0, [](const Sample& point)
    {
        return Api::Invoke_ismbcl0(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcl0_l / nullptr", Samples_ismbcl0, [](const Sample& point)
    {
        return Api::Invoke_ismbcl0_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcl0_l / locale.get()", Samples_ismbcl0, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcl0_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcl1", Samples_ismbcl1, [](const Sample& point)
    {
        return Api::Invoke_ismbcl1(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcl1_l / nullptr", Samples_ismbcl1, [](const Sample& point)
    {
        return Api::Invoke_ismbcl1_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcl1_l / locale.get()", Samples_ismbcl1, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcl1_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcl2", Samples_ismbcl2, [](const Sample& point)
    {
        return Api::Invoke_ismbcl2(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcl2_l / nullptr", Samples_ismbcl2, [](const Sample& point)
    {
        return Api::Invoke_ismbcl2_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcl2_l / locale.get()", Samples_ismbcl2, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcl2_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbclegal", Samples_ismbclegal, [](const Sample& point)
    {
        return Api::Invoke_ismbclegal(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbclegal_l / nullptr", Samples_ismbclegal, [](const Sample& point)
    {
        return Api::Invoke_ismbclegal_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbclegal_l / locale.get()", Samples_ismbclegal, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbclegal_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbclower", Samples_ismbclower, [](const Sample& point)
    {
        return Api::Invoke_ismbclower(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbclower_l / nullptr", Samples_ismbclower, [](const Sample& point)
    {
        return Api::Invoke_ismbclower_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbclower_l / locale.get()", Samples_ismbclower, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbclower_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcprint", Samples_ismbcprint, [](const Sample& point)
    {
        return Api::Invoke_ismbcprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcprint_l / nullptr", Samples_ismbcprint, [](const Sample& point)
    {
        return Api::Invoke_ismbcprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcprint_l / locale.get()", Samples_ismbcprint, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcpunct", Samples_ismbcpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbcpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcpunct_l / nullptr", Samples_ismbcpunct, [](const Sample& point)
    {
        return Api::Invoke_ismbcpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcpunct_l / locale.get()", Samples_ismbcpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_ismbcspace(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcspace_l / nullptr", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_ismbcspace_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcspace_l / locale.get()", Samples_ismbcspace, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcspace_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcsymbol", Samples_ismbcsymbol, [](const Sample& point)
    {
        return Api::Invoke_ismbcsymbol(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcsymbol_l / nullptr", Samples_ismbcsymbol, [](const Sample& point)
    {
        return Api::Invoke_ismbcsymbol_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcsymbol_l / locale.get()", Samples_ismbcsymbol, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcsymbol_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_ismbcupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_ismbcupper(static_cast<unsigned int>(point.input)).value();
    });
    Check("_ismbcupper_l / nullptr", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_ismbcupper_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_ismbcupper_l / locale.get()", Samples_ismbcupper, [&locale](const Sample& point)
    {
        return Api::Invoke_ismbcupper_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbbtombc", Samples_mbbtombc, [](const Sample& point)
    {
        return Api::Invoke_mbbtombc(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbbtombc_l / nullptr", Samples_mbbtombc, [](const Sample& point)
    {
        return Api::Invoke_mbbtombc_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbbtombc_l / locale.get()", Samples_mbbtombc, [&locale](const Sample& point)
    {
        return Api::Invoke_mbbtombc_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbbtype", Samples_mbbtype, [](const Sample& point)
    {
        return Api::Invoke_mbbtype(static_cast<unsigned char>(point.input), point.selector).value();
    });
    Check("_mbbtype_l / nullptr", Samples_mbbtype, [](const Sample& point)
    {
        return Api::Invoke_mbbtype_l(static_cast<unsigned char>(point.input), point.selector, nullptr).value();
    });
    Check("_mbbtype_l / locale.get()", Samples_mbbtype, [&locale](const Sample& point)
    {
        return Api::Invoke_mbbtype_l(static_cast<unsigned char>(point.input), point.selector, locale.get()).value();
    });
    Check("_mbcjistojms", Samples_mbcjistojms, [](const Sample& point)
    {
        return Api::Invoke_mbcjistojms(static_cast<unsigned int>(point.input)).value();
    }, conversionError);
    Check("_mbcjistojms_l / nullptr", Samples_mbcjistojms, [](const Sample& point)
    {
        return Api::Invoke_mbcjistojms_l(static_cast<unsigned int>(point.input), nullptr).value();
    }, conversionError);
    Check("_mbcjistojms_l / locale.get()", Samples_mbcjistojms, [&locale](const Sample& point)
    {
        return Api::Invoke_mbcjistojms_l(static_cast<unsigned int>(point.input), locale.get()).value();
    }, conversionError);
    Check("_mbcjmstojis", Samples_mbcjmstojis, [](const Sample& point)
    {
        return Api::Invoke_mbcjmstojis(static_cast<unsigned int>(point.input)).value();
    }, conversionError);
    Check("_mbcjmstojis_l / nullptr", Samples_mbcjmstojis, [](const Sample& point)
    {
        return Api::Invoke_mbcjmstojis_l(static_cast<unsigned int>(point.input), nullptr).value();
    }, conversionError);
    Check("_mbcjmstojis_l / locale.get()", Samples_mbcjmstojis, [&locale](const Sample& point)
    {
        return Api::Invoke_mbcjmstojis_l(static_cast<unsigned int>(point.input), locale.get()).value();
    }, conversionError);
    Check("_mbctohira", Samples_mbctohira, [](const Sample& point)
    {
        return Api::Invoke_mbctohira(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbctohira_l / nullptr", Samples_mbctohira, [](const Sample& point)
    {
        return Api::Invoke_mbctohira_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbctohira_l / locale.get()", Samples_mbctohira, [&locale](const Sample& point)
    {
        return Api::Invoke_mbctohira_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbctokata", Samples_mbctokata, [](const Sample& point)
    {
        return Api::Invoke_mbctokata(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbctokata_l / nullptr", Samples_mbctokata, [](const Sample& point)
    {
        return Api::Invoke_mbctokata_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbctokata_l / locale.get()", Samples_mbctokata, [&locale](const Sample& point)
    {
        return Api::Invoke_mbctokata_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbctolower", Samples_mbctolower, [](const Sample& point)
    {
        return Api::Invoke_mbctolower(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbctolower_l / nullptr", Samples_mbctolower, [](const Sample& point)
    {
        return Api::Invoke_mbctolower_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbctolower_l / locale.get()", Samples_mbctolower, [&locale](const Sample& point)
    {
        return Api::Invoke_mbctolower_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbctombb", Samples_mbctombb, [](const Sample& point)
    {
        return Api::Invoke_mbctombb(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbctombb_l / nullptr", Samples_mbctombb, [](const Sample& point)
    {
        return Api::Invoke_mbctombb_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbctombb_l / locale.get()", Samples_mbctombb, [&locale](const Sample& point)
    {
        return Api::Invoke_mbctombb_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_mbctoupper", Samples_mbctoupper, [](const Sample& point)
    {
        return Api::Invoke_mbctoupper(static_cast<unsigned int>(point.input)).value();
    });
    Check("_mbctoupper_l / nullptr", Samples_mbctoupper, [](const Sample& point)
    {
        return Api::Invoke_mbctoupper_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_mbctoupper_l / locale.get()", Samples_mbctoupper, [&locale](const Sample& point)
    {
        return Api::Invoke_mbctoupper_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("isleadbyte", Samples_isleadbyte_l, [](const Sample& point)
    {
        return Api::Invokeisleadbyte(point.input).value();
    });
}

void AlternateCodePage932()
{
    const auto selected = Api::Invoke_o_setlocale(LC_ALL, ".932").value();
    ASSERT_NE(selected, nullptr);
    EXPECT_NE(std::string_view(selected).find(".932"), std::string_view::npos);
    ASSERT_EQ(Api::Invoke_o_setmbcp(932).value(), 0);
    ASSERT_EQ(Api::Invoke_o_getmbcp().value(), 932);
    const auto raw = Api::Invoke_o_create_locale(LC_ALL, ".932").value();
    ASSERT_NE(raw, nullptr);
    const auto release = [](auto handle) { Api::Invoke_o_free_locale(handle).value(); };
    const std::unique_ptr<std::remove_pointer_t<decltype(raw)>, decltype(release)> locale(raw, release);
    int* const conversionError = Api::Invoke_o_errno().value();
    ASSERT_NE(conversionError, nullptr);

    Check("_o__isleadbyte_l / nullptr", Samples_isleadbyte_l, [](const Sample& point)
    {
        return Api::Invoke_o_isleadbyte_l(point.input, nullptr).value();
    });
    Check("_o__isleadbyte_l / locale.get()", Samples_isleadbyte_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_isleadbyte_l(point.input, locale.get()).value();
    });
    Check("_o__ismbbalnum", Samples_ismbbalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbalnum_l / nullptr", Samples_ismbbalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbalnum_l / locale.get()", Samples_ismbbalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbalpha", Samples_ismbbalpha, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbalpha(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbalpha_l / nullptr", Samples_ismbbalpha, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbalpha_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbalpha_l / locale.get()", Samples_ismbbalpha, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbalpha_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbblank", Samples_ismbbblank, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbblank(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbblank_l / nullptr", Samples_ismbbblank, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbblank_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbblank_l / locale.get()", Samples_ismbbblank, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbblank_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbgraph", Samples_ismbbgraph, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbgraph(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbgraph_l / nullptr", Samples_ismbbgraph, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbgraph_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbgraph_l / locale.get()", Samples_ismbbgraph, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbgraph_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbkalnum", Samples_ismbbkalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbkalnum_l / nullptr", Samples_ismbbkalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbkalnum_l / locale.get()", Samples_ismbbkalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbkalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbkana", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkana(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbkana_l / nullptr", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkana_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbkana_l / locale.get()", Samples_ismbbkana, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbkana_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbkprint", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbkprint_l / nullptr", Samples_ismbbkana, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbkprint_l / locale.get()", Samples_ismbbkana, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbkprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbkpunct", Samples_ismbbkpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbkpunct_l / nullptr", Samples_ismbbkpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbkpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbkpunct_l / locale.get()", Samples_ismbbkpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbkpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbblead", Samples_ismbblead, [](const Sample& point)
    {
        return Api::Invoke_o_ismbblead(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbblead_l / nullptr", Samples_ismbblead, [](const Sample& point)
    {
        return Api::Invoke_o_ismbblead_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbblead_l / locale.get()", Samples_ismbblead, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbblead_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbprint", Samples_ismbbprint, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbprint_l / nullptr", Samples_ismbbprint, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbprint_l / locale.get()", Samples_ismbbprint, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbpunct", Samples_ismbbpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbpunct_l / nullptr", Samples_ismbbpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbpunct_l / locale.get()", Samples_ismbbpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbbtrail", Samples_ismbbtrail, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbtrail(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbbtrail_l / nullptr", Samples_ismbbtrail, [](const Sample& point)
    {
        return Api::Invoke_o_ismbbtrail_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbbtrail_l / locale.get()", Samples_ismbbtrail, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbbtrail_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcalnum", Samples_ismbcalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcalnum(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcalnum_l / nullptr", Samples_ismbcalnum, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcalnum_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcalnum_l / locale.get()", Samples_ismbcalnum, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcalnum_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcalpha", Samples_ismbcalpha, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcalpha(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcalpha_l / nullptr", Samples_ismbcalpha, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcalpha_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcalpha_l / locale.get()", Samples_ismbcalpha, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcalpha_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcblank", Samples_ismbcblank, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcblank(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcblank_l / nullptr", Samples_ismbcblank, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcblank_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcblank_l / locale.get()", Samples_ismbcblank, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcblank_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcdigit", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcdigit(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcdigit_l / nullptr", Samples_isdigit_l, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcdigit_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcdigit_l / locale.get()", Samples_isdigit_l, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcdigit_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcgraph", Samples_ismbcgraph, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcgraph(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcgraph_l / nullptr", Samples_ismbcgraph, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcgraph_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcgraph_l / locale.get()", Samples_ismbcgraph, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcgraph_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbchira", Samples_ismbchira, [](const Sample& point)
    {
        return Api::Invoke_o_ismbchira(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbchira_l / nullptr", Samples_ismbchira, [](const Sample& point)
    {
        return Api::Invoke_o_ismbchira_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbchira_l / locale.get()", Samples_ismbchira, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbchira_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbckata", Samples_ismbckata, [](const Sample& point)
    {
        return Api::Invoke_o_ismbckata(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbckata_l / nullptr", Samples_ismbckata, [](const Sample& point)
    {
        return Api::Invoke_o_ismbckata_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbckata_l / locale.get()", Samples_ismbckata, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbckata_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcl0", Samples_ismbcl0, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl0(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcl0_l / nullptr", Samples_ismbcl0, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl0_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcl0_l / locale.get()", Samples_ismbcl0, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcl0_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcl1", Samples_ismbcl1, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl1(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcl1_l / nullptr", Samples_ismbcl1, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl1_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcl1_l / locale.get()", Samples_ismbcl1, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcl1_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcl2", Samples_ismbcl2, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl2(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcl2_l / nullptr", Samples_ismbcl2, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcl2_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcl2_l / locale.get()", Samples_ismbcl2, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcl2_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbclegal", Samples_ismbclegal, [](const Sample& point)
    {
        return Api::Invoke_o_ismbclegal(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbclegal_l / nullptr", Samples_ismbclegal, [](const Sample& point)
    {
        return Api::Invoke_o_ismbclegal_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbclegal_l / locale.get()", Samples_ismbclegal, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbclegal_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbclower", Samples_ismbclower, [](const Sample& point)
    {
        return Api::Invoke_o_ismbclower(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbclower_l / nullptr", Samples_ismbclower, [](const Sample& point)
    {
        return Api::Invoke_o_ismbclower_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbclower_l / locale.get()", Samples_ismbclower, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbclower_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcprint", Samples_ismbcprint, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcprint(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcprint_l / nullptr", Samples_ismbcprint, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcprint_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcprint_l / locale.get()", Samples_ismbcprint, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcprint_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcpunct", Samples_ismbcpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcpunct(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcpunct_l / nullptr", Samples_ismbcpunct, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcpunct_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcpunct_l / locale.get()", Samples_ismbcpunct, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcpunct_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcspace", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcspace(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcspace_l / nullptr", Samples_ismbcspace, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcspace_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcspace_l / locale.get()", Samples_ismbcspace, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcspace_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcsymbol", Samples_ismbcsymbol, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcsymbol(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcsymbol_l / nullptr", Samples_ismbcsymbol, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcsymbol_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcsymbol_l / locale.get()", Samples_ismbcsymbol, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcsymbol_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__ismbcupper", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcupper(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__ismbcupper_l / nullptr", Samples_ismbcupper, [](const Sample& point)
    {
        return Api::Invoke_o_ismbcupper_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__ismbcupper_l / locale.get()", Samples_ismbcupper, [&locale](const Sample& point)
    {
        return Api::Invoke_o_ismbcupper_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbbtombc", Samples_mbbtombc, [](const Sample& point)
    {
        return Api::Invoke_o_mbbtombc(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbbtombc_l / nullptr", Samples_mbbtombc, [](const Sample& point)
    {
        return Api::Invoke_o_mbbtombc_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbbtombc_l / locale.get()", Samples_mbbtombc, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbbtombc_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbbtype", Samples_mbbtype, [](const Sample& point)
    {
        return Api::Invoke_o_mbbtype(static_cast<unsigned char>(point.input), point.selector).value();
    });
    Check("_o__mbbtype_l / nullptr", Samples_mbbtype, [](const Sample& point)
    {
        return Api::Invoke_o_mbbtype_l(static_cast<unsigned char>(point.input), point.selector, nullptr).value();
    });
    Check("_o__mbbtype_l / locale.get()", Samples_mbbtype, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbbtype_l(static_cast<unsigned char>(point.input), point.selector, locale.get()).value();
    });
    Check("_o__mbcjistojms", Samples_mbcjistojms, [](const Sample& point)
    {
        return Api::Invoke_o_mbcjistojms(static_cast<unsigned int>(point.input)).value();
    }, conversionError);
    Check("_o__mbcjistojms_l / nullptr", Samples_mbcjistojms, [](const Sample& point)
    {
        return Api::Invoke_o_mbcjistojms_l(static_cast<unsigned int>(point.input), nullptr).value();
    }, conversionError);
    Check("_o__mbcjistojms_l / locale.get()", Samples_mbcjistojms, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbcjistojms_l(static_cast<unsigned int>(point.input), locale.get()).value();
    }, conversionError);
    Check("_o__mbcjmstojis", Samples_mbcjmstojis, [](const Sample& point)
    {
        return Api::Invoke_o_mbcjmstojis(static_cast<unsigned int>(point.input)).value();
    }, conversionError);
    Check("_o__mbcjmstojis_l / nullptr", Samples_mbcjmstojis, [](const Sample& point)
    {
        return Api::Invoke_o_mbcjmstojis_l(static_cast<unsigned int>(point.input), nullptr).value();
    }, conversionError);
    Check("_o__mbcjmstojis_l / locale.get()", Samples_mbcjmstojis, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbcjmstojis_l(static_cast<unsigned int>(point.input), locale.get()).value();
    }, conversionError);
    Check("_o__mbctohira", Samples_mbctohira, [](const Sample& point)
    {
        return Api::Invoke_o_mbctohira(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbctohira_l / nullptr", Samples_mbctohira, [](const Sample& point)
    {
        return Api::Invoke_o_mbctohira_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbctohira_l / locale.get()", Samples_mbctohira, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbctohira_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbctokata", Samples_mbctokata, [](const Sample& point)
    {
        return Api::Invoke_o_mbctokata(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbctokata_l / nullptr", Samples_mbctokata, [](const Sample& point)
    {
        return Api::Invoke_o_mbctokata_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbctokata_l / locale.get()", Samples_mbctokata, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbctokata_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbctolower", Samples_mbctolower, [](const Sample& point)
    {
        return Api::Invoke_o_mbctolower(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbctolower_l / nullptr", Samples_mbctolower, [](const Sample& point)
    {
        return Api::Invoke_o_mbctolower_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbctolower_l / locale.get()", Samples_mbctolower, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbctolower_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbctombb", Samples_mbctombb, [](const Sample& point)
    {
        return Api::Invoke_o_mbctombb(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbctombb_l / nullptr", Samples_mbctombb, [](const Sample& point)
    {
        return Api::Invoke_o_mbctombb_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbctombb_l / locale.get()", Samples_mbctombb, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbctombb_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o__mbctoupper", Samples_mbctoupper, [](const Sample& point)
    {
        return Api::Invoke_o_mbctoupper(static_cast<unsigned int>(point.input)).value();
    });
    Check("_o__mbctoupper_l / nullptr", Samples_mbctoupper, [](const Sample& point)
    {
        return Api::Invoke_o_mbctoupper_l(static_cast<unsigned int>(point.input), nullptr).value();
    });
    Check("_o__mbctoupper_l / locale.get()", Samples_mbctoupper, [&locale](const Sample& point)
    {
        return Api::Invoke_o_mbctoupper_l(static_cast<unsigned int>(point.input), locale.get()).value();
    });
    Check("_o_isleadbyte", Samples_isleadbyte_l, [](const Sample& point)
    {
        return Api::Invoke_o_isleadbyte(point.input).value();
    });
}

int CharacterCodePage932()
{
    PrimaryCodePage932();
    AlternateCodePage932();
    return ::testing::Test::HasFailure() ? 98 : 0;
}
const Fix::ChildSpecRegistrar RegisterCharacterCodePage932("CharacterCodePage932", &CharacterCodePage932);

TEST(Func_Arguments_UcrtCharacters, CodePage932)
{
    const auto child = Fix::RunSelfChildProbe("CharacterCodePage932", 30000U);
    ASSERT_TRUE(child.launched) << child.launchError;
    ASSERT_FALSE(child.timedOut);
    EXPECT_EQ(child.exitCode, 0U) << child.output;
}

} // namespace
