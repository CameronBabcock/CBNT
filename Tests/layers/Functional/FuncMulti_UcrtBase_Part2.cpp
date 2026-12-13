/// @file FuncMulti_UcrtBase_Part2.cpp
/// @brief Dual-arch (x64 + Win32) multi-mode direct-invoke functional verification for `ucrtbase.dll`.
///        Every parameterized export executes >= 2 distinct verified calling vectors directly through
///        `CbNt::Layers::UcrtBase::Invoke*` with zero `reinterpret_cast`/`const_cast` and exact outcome checks.

#include "Layers/UcrtBaseExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/TypedSlotArena.h"


#include <gtest/gtest.h>

#include <cstdint>

namespace
{
namespace API = CbNt::Layers::UcrtBase;
using CbNt::Testing::ExpectCalibratedOneOf;
using CbNt::Testing::ExpectCalibratedOutcome;
using CbNt::Testing::TypedSlotArena;
} // namespace

TEST(FuncMulti_UcrtBase_Part2, Group_01)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_floor(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_floor[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_floor(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "_o_floor[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_floorf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_floorf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_floorf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_floorf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_floorf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "_o_floorf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_floorf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_floorf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fmod(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "_o_fmod[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fmod(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "_o_fmod[calib_fp_half_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fmodf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "_o_fmodf[calib_UcrtMathF2]");
#else
    EXPECT_FALSE(API::Invoke_o_fmodf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)).has_value()) << "_o_fmodf[calib_UcrtMathF2] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fmodf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "_o_fmodf[calib_fp_half_half]");
#else
    EXPECT_FALSE(API::Invoke_o_fmodf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)).has_value()) << "_o_fmodf[calib_fp_half_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fputs(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<FILE*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputs[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fputs(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<FILE*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputs[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fputws(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<FILE*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputws[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fputws(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<FILE*>(1U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputws[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fread(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_fread[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fread(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_fread[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fread_s(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<FILE*>(4U, 2U)), 0x0ULL, false, 0x0U, "_o_fread_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fread_s(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<FILE*>(4U, 0U)), 0x0ULL, false, 0x0U, "_o_fread_s[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fseek(arena.LayerArg<FILE*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 25U), arena.LayerArg<std::int32_t>(2U, 25U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fseek[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fseek(arena.LayerArg<FILE*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_fseek[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fwrite(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_fwrite[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_fwrite(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_fwrite[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_getenv(arena.LayerArg<const char*>(0U, 6U)), 0x0ULL, false, 0x0U, "_o_getenv[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_getenv(arena.LayerArg<const char*>(0U, 4U)), 0x0ULL, false, 0x0U, "_o_getenv[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_getenv_s(arena.LayerArg<std::size_t*>(0U, 3U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 6U)), 0x0ULL, false, 0x0U, "_o_getenv_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_getenv_s(arena.LayerArg<std::size_t*>(0U, 3U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 4U)), 0x16ULL, false, 0x0U, "_o_getenv_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_gets(arena.LayerArg<char*>(0U, 0U)), 0x0ULL, false, 0x0U, "_o_gets[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_gets(arena.LayerArg<char*>(0U, 25U)), 0x0ULL, false, 0x0U, "_o_gets[arg0_max]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_hypot_Ord1541(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF1E3779B97F4A8ULL, false, 0x0U, "_o_hypot[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_hypot_Ord1541(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE6A09E667F3BCDULL, false, 0x0U, "_o_hypot[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_is_wctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 10U)), 0x0ULL, false, 0x0U, "_o_is_wctype[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_is_wctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 26U)), 0x1ULL, false, 0x0U, "_o_is_wctype[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isalnum(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_isalnum[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isalnum(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_isalnum[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isalpha(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_isalpha[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isalpha(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_isalpha[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isblank(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_isblank[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isblank(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_isblank[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iscntrl(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iscntrl[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iscntrl(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iscntrl[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isdigit(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_isdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isdigit(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_isdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isgraph(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_isgraph[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isgraph(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_isgraph[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isleadbyte(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_isleadbyte[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isleadbyte(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_isleadbyte[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_islower(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_islower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_islower(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_islower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isprint(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_isprint[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isprint(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_isprint[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_ispunct(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_ispunct[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_ispunct(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_ispunct[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isspace(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_isspace[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isspace(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_isspace[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isupper(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_isupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isupper(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_isupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswalnum(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "_o_iswalnum[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswalnum(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_iswalnum[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswalpha(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "_o_iswalpha[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswalpha(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswalpha[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswascii(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_iswascii[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswascii(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x1ULL, false, 0x0U, "_o_iswascii[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswblank(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswblank[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswblank(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswblank[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswcntrl(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswcntrl[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswcntrl(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswcntrl[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 10U)), 0x0ULL, false, 0x0U, "_o_iswctype[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_o_iswctype[calib_char_alpha_A]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswdigit(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswdigit(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_iswdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswgraph(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "_o_iswgraph[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswgraph(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_iswgraph[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswlower(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswlower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswlower(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswlower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswprint(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "_o_iswprint[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswprint(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "_o_iswprint[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswpunct(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswpunct[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswpunct(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswpunct[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswspace(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "_o_iswspace[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswspace(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswspace[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswupper(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x1ULL, false, 0x0U, "_o_iswupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswupper(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "_o_iswupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswxdigit(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x80ULL, false, 0x0U, "_o_iswxdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_iswxdigit(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x80ULL, false, 0x0U, "_o_iswxdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isxdigit(arena.LayerArg<std::int32_t>(0U, 8U)), 0x80ULL, false, 0x0U, "_o_isxdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_isxdigit(arena.LayerArg<std::int32_t>(0U, 9U)), 0x80ULL, false, 0x0U, "_o_isxdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgamma(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "_o_lgamma[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgamma(arena.LayerArg<double>(0U, 14U)), 0x3FE250D048E7A1BDULL, false, 0x0U, "_o_lgamma[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgammaf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "_o_lgammaf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgammaf(arena.LayerArg<float>(0U, 15U)), 0x3F128682ULL, false, 0x0U, "_o_lgammaf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgammal(arena.LayerArg<double>(0U, 14U)), 0x3FE250D048E7A1BDULL, false, 0x0U, "_o_lgammal[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_lgammal(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "_o_lgammal[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "_o_log[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log(arena.LayerArg<double>(0U, 14U)), 0xBFE62E42FEFA39EFULL, false, 0x0U, "_o_log[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log10(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "_o_log10[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log10(arena.LayerArg<double>(0U, 14U)), 0xBFD34413509F79FFULL, false, 0x0U, "_o_log10[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log10f(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "_o_log10f[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_log10f(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_log10f[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log10f(arena.LayerArg<float>(0U, 15U)), 0xBE9A209BULL, false, 0x0U, "_o_log10f[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_log10f(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_log10f[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1p(arena.LayerArg<double>(0U, 12U)), 0x3FE62E42FEFA39EFULL, false, 0x0U, "_o_log1p[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1p(arena.LayerArg<double>(0U, 14U)), 0x3FD9F323ECBF984CULL, false, 0x0U, "_o_log1p[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1pf(arena.LayerArg<float>(0U, 13U)), 0x3F317218ULL, false, 0x0U, "_o_log1pf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1pf(arena.LayerArg<float>(0U, 15U)), 0x3ECF991FULL, false, 0x0U, "_o_log1pf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1pl(arena.LayerArg<double>(0U, 14U)), 0x3FD9F323ECBF984CULL, false, 0x0U, "_o_log1pl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log1pl(arena.LayerArg<double>(0U, 16U)), 0x3FE62E42FEFA39EFULL, false, 0x0U, "_o_log1pl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "_o_log2[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "_o_log2[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2f(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "_o_log2f[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2f(arena.LayerArg<float>(0U, 15U)), 0xBF800000ULL, false, 0x0U, "_o_log2f[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2l(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "_o_log2l[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_log2l(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "_o_log2l[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logb_Ord1590(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "_o_logb[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logb_Ord1590(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "_o_logb[calib_fp_half]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_02)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logbf_Ord1591(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "_o_logbf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logbf_Ord1591(arena.LayerArg<float>(0U, 15U)), 0xBF800000ULL, false, 0x0U, "_o_logbf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logbl(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "_o_logbl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logbl(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "_o_logbl[calib_fp_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "_o_logf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_logf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_logf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_logf(arena.LayerArg<float>(0U, 15U)), 0xBF317218ULL, false, 0x0U, "_o_logf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_logf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_logf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mblen(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::size_t>(1U, 10U)), 0x1ULL, false, 0x0U, "_o_mblen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mblen(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::size_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_o_mblen[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbrlen(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::size_t>(1U, 10U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x1ULL, false, 0x0U, "_o_mbrlen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbrlen(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x0ULL, false, 0x0U, "_o_mbrlen[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_mbrtoc16(arena.LayerArg<char16_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc16[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_mbrtoc16(arena.LayerArg<char16_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc16[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_mbrtoc32(arena.LayerArg<char32_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc32[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_mbrtoc32(arena.LayerArg<char32_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc32[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbrtowc(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_mbrtowc[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbrtowc(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_mbrtowc[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbsrtowcs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char**>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<std::uint64_t*>(5U, 0U)), 0x16ULL, false, 0x0U, "_o_mbsrtowcs_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbsrtowcs_s(arena.LayerArg<std::size_t*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char**>(3U, 2U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<std::uint64_t*>(5U, 2U)), 0x16ULL, false, 0x0U, "_o_mbsrtowcs_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_mbstowcs(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o_mbstowcs[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbstowcs(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_mbstowcs[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbstowcs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U)), 0x16ULL, false, 0x0U, "_o_mbstowcs_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbstowcs_s(arena.LayerArg<std::size_t*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 42U), arena.LayerArg<std::size_t>(4U, 0U)), 0x16ULL, false, 0x0U, "_o_mbstowcs_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbtowc(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_mbtowc[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_mbtowc(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_mbtowc[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_memcpy_s(arena.LayerArg<void*>(0U, 29U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 29U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_memcpy_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_memcpy_s(arena.LayerArg<void*>(0U, 35U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 35U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_memcpy_s[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyint(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_nearbyint[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyint(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "_o_nearbyint[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyintf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_nearbyintf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyintf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "_o_nearbyintf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyintl(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "_o_nearbyintl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nearbyintl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_nearbyintl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafter_Ord1621(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "_o_nextafter[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafter_Ord1621(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "_o_nextafter[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafterf_Ord1622(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F7FFFFFULL, false, 0x0U, "_o_nextafterf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafterf_Ord1622(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 0U)), 0x3EFFFFFFULL, false, 0x0U, "_o_nextafterf[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafterl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "_o_nextafterl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nextafterl(arena.LayerArg<double>(0U, 15U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "_o_nextafterl[calib_fp_one_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nexttoward(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "_o_nexttoward[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nexttoward(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "_o_nexttoward[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nexttowardl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "_o_nexttowardl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_nexttowardl(arena.LayerArg<double>(0U, 15U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "_o_nexttowardl[calib_fp_one_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_pow(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_pow[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_pow(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE6A09E667F3BCDULL, false, 0x0U, "_o_pow[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_powf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F800000ULL, false, 0x0U, "_o_powf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_powf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F3504F3ULL, false, 0x0U, "_o_powf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rand_s(arena.LayerArg<std::uint32_t*>(0U, 2U)), 0x0ULL, false, 0x0U, "_o_rand_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rand_s(arena.LayerArg<std::uint32_t*>(0U, 0U)), 0x16ULL, false, 0x0U, "_o_rand_s[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainder(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "_o_remainder[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainder(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "_o_remainder[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainderf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "_o_remainderf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainderf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "_o_remainderf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainderl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "_o_remainderl[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_remainderl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000000ULL, false, 0x0U, "_o_remainderl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rint(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_rint[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rint(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "_o_rint[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rintf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_rintf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rintf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "_o_rintf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rintl(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "_o_rintl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_rintl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_rintl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_round(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_round[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_round(arena.LayerArg<double>(0U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_round[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_roundf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_roundf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_roundf(arena.LayerArg<float>(0U, 15U)), 0x3F800000ULL, false, 0x0U, "_o_roundf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_roundl(arena.LayerArg<double>(0U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_roundl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_roundl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_roundl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_setvbuf(arena.LayerArg<FILE*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 26U), arena.LayerArg<std::size_t>(3U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_setvbuf[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_setvbuf(arena.LayerArg<FILE*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0xFFFFFFFFULL, false, 0x0U, "_o_setvbuf[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sin(arena.LayerArg<double>(0U, 12U)), 0x3FEAED548F090CEEULL, false, 0x0U, "_o_sin[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sin(arena.LayerArg<double>(0U, 14U)), 0x3FDEAEE8744B05F0ULL, false, 0x0U, "_o_sin[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinf(arena.LayerArg<float>(0U, 13U)), 0x3F576AA4ULL, false, 0x0U, "_o_sinf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_sinf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_sinf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinf(arena.LayerArg<float>(0U, 15U)), 0x3EF57744ULL, false, 0x0U, "_o_sinf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_sinf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_sinf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinh(arena.LayerArg<double>(0U, 12U)), 0x3FF2CD9FC44EB982ULL, false, 0x0U, "_o_sinh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinh(arena.LayerArg<double>(0U, 14U)), 0x3FE0ACD00FE63B97ULL, false, 0x0U, "_o_sinh[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinhf(arena.LayerArg<float>(0U, 13U)), 0x3F966CFEULL, false, 0x0U, "_o_sinhf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_sinhf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_sinhf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sinhf(arena.LayerArg<float>(0U, 15U)), 0x3F056680ULL, false, 0x0U, "_o_sinhf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_sinhf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_sinhf[calib_fp_half] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sqrtf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_sqrtf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_sqrtf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_sqrtf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_sqrtf(arena.LayerArg<float>(0U, 15U)), 0x3F3504F3ULL, false, 0x0U, "_o_sqrtf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_sqrtf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_sqrtf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcat_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 0U)), 0x16ULL, false, 0x0U, "_o_strcat_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcat_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 42U)), 0x16ULL, false, 0x0U, "_o_strcat_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "_o_strcoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcoll(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U)), 0x0ULL, false, 0x0U, "_o_strcoll[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcpy_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 0U)), 0x16ULL, false, 0x0U, "_o_strcpy_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strcpy_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 42U)), 0x16ULL, false, 0x0U, "_o_strcpy_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strerror_s_Ord1676(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_strerror_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strerror_s_Ord1676(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x16ULL, false, 0x0U, "_o_strerror_s[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strftime(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 6U), arena.LayerArg<const std::tm*>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_strftime[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strftime(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 4U), arena.LayerArg<const std::tm*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_strftime[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strncat_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_strncat_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strncat_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 42U), arena.LayerArg<std::size_t>(3U, 0U)), 0x16ULL, false, 0x0U, "_o_strncat_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strncpy_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_strncpy_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strncpy_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 42U), arena.LayerArg<std::size_t>(3U, 0U)), 0x16ULL, false, 0x0U, "_o_strncpy_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtol(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_strtol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtol(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_strtol[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_strtoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoll(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_strtoll[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoul(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_strtoul[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoul(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_strtoul[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoull(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_strtoull[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_strtoull(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_strtoull[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tan(arena.LayerArg<double>(0U, 12U)), 0x3FF8EB245CBEE3A6ULL, false, 0x0U, "_o_tan[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tan(arena.LayerArg<double>(0U, 14U)), 0x3FE17B4F5BF3474AULL, false, 0x0U, "_o_tan[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanf(arena.LayerArg<float>(0U, 13U)), 0x3FC75923ULL, false, 0x0U, "_o_tanf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_tanf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_tanf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanf(arena.LayerArg<float>(0U, 15U)), 0x3F0BDA7BULL, false, 0x0U, "_o_tanf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_tanf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_tanf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanh(arena.LayerArg<double>(0U, 12U)), 0x3FE85EFAB514F394ULL, false, 0x0U, "_o_tanh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanh(arena.LayerArg<double>(0U, 14U)), 0x3FDD9353D7568AF3ULL, false, 0x0U, "_o_tanh[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanhf(arena.LayerArg<float>(0U, 13U)), 0x3F42F7D6ULL, false, 0x0U, "_o_tanhf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoke_o_tanhf(arena.LayerArg<float>(0U, 13U)).has_value()) << "_o_tanhf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tanhf(arena.LayerArg<float>(0U, 15U)), 0x3EEC9A9FULL, false, 0x0U, "_o_tanhf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoke_o_tanhf(arena.LayerArg<float>(0U, 15U)).has_value()) << "_o_tanhf[calib_fp_half] (x64-only export)";
#endif
}

TEST(FuncMulti_UcrtBase_Part2, Group_03)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgamma(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_tgamma[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgamma(arena.LayerArg<double>(0U, 14U)), 0x3FFC5BF891B4EF6BULL, false, 0x0U, "_o_tgamma[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgammaf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "_o_tgammaf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgammaf(arena.LayerArg<float>(0U, 15U)), 0x3FE2DFC5ULL, false, 0x0U, "_o_tgammaf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgammal(arena.LayerArg<double>(0U, 14U)), 0x3FFC5BF891B4EF6BULL, false, 0x0U, "_o_tgammal[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tgammal(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "_o_tgammal[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tolower_Ord1700(arena.LayerArg<std::int32_t>(0U, 8U)), 0x61ULL, false, 0x0U, "_o_tolower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_tolower_Ord1700(arena.LayerArg<std::int32_t>(0U, 9U)), 0x37ULL, false, 0x0U, "_o_tolower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_toupper_Ord1701(arena.LayerArg<std::int32_t>(0U, 8U)), 0x41ULL, false, 0x0U, "_o_toupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_toupper_Ord1701(arena.LayerArg<std::int32_t>(0U, 9U)), 0x37ULL, false, 0x0U, "_o_toupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_towlower(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x61ULL, false, 0x0U, "_o_towlower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_towlower(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x37ULL, false, 0x0U, "_o_towlower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_towupper(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x41ULL, false, 0x0U, "_o_towupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_towupper(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x37ULL, false, 0x0U, "_o_towupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcrtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<wchar_t>(1U, 0U), arena.LayerArg<void*>(2U, 29U)), 0x1ULL, false, 0x0U, "_o_wcrtomb[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcrtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<wchar_t>(1U, 0U), arena.LayerArg<void*>(2U, 35U)), 0x1ULL, false, 0x0U, "_o_wcrtomb[calib_typed_sized32]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcrtomb_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "_o_wcrtomb_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcrtomb_s(arena.LayerArg<std::size_t*>(0U, 29U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 29U)), 0x0ULL, false, 0x0U, "_o_wcrtomb_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscat_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 0U)), 0x16ULL, false, 0x0U, "_o_wcscat_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscat_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 43U)), 0x16ULL, false, 0x0U, "_o_wcscat_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "_o_wcscoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscoll(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U)), 0x0ULL, false, 0x0U, "_o_wcscoll[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscpy_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 0U)), 0x16ULL, false, 0x0U, "_o_wcscpy_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcscpy_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 43U)), 0x16ULL, false, 0x0U, "_o_wcscpy_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsftime(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<const std::tm*>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wcsftime[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsftime(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<const std::tm*>(3U, 2U)), 0x0ULL, false, 0x0U, "_o_wcsftime[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsncat_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wcsncat_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsncat_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<std::size_t>(3U, 0U)), 0x16ULL, false, 0x0U, "_o_wcsncat_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsncpy_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wcsncpy_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsncpy_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<std::size_t>(3U, 0U)), 0x16ULL, false, 0x0U, "_o_wcsncpy_s[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsrtombs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void**>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<void*>(5U, 0U)), 0x16ULL, false, 0x0U, "_o_wcsrtombs_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcsrtombs_s(arena.LayerArg<std::size_t*>(0U, 29U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void**>(3U, 29U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<void*>(5U, 29U)), 0x16ULL, false, 0x0U, "_o_wcsrtombs_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstol(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_wcstol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstol(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_wcstol[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_wcstoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoll(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_wcstoll[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstombs(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_wcstombs[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_o_wcstombs(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o_wcstombs[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstombs_s(arena.LayerArg<std::size_t*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 5U), arena.LayerArg<std::size_t>(4U, 0U)), 0x16ULL, false, 0x0U, "_o_wcstombs_s[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstombs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U)), 0x16ULL, false, 0x0U, "_o_wcstombs_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoul(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_wcstoul[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoul(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_wcstoul[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoull(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "_o_wcstoull[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wcstoull(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_o_wcstoull[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctob(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x37ULL, false, 0x0U, "_o_wctob[calib_scalar_ch_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctob(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x41ULL, false, 0x0U, "_o_wctob[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<wchar_t>(1U, 26U)), 0x1ULL, false, 0x0U, "_o_wctomb[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctomb(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<wchar_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_o_wctomb[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctomb_s(arena.LayerArg<std::int32_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wctomb_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wctomb_s(arena.LayerArg<std::int32_t*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U)), 0x22ULL, false, 0x0U, "_o_wctomb_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wmemcpy_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wmemcpy_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wmemcpy_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wmemcpy_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wmemmove_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wmemmove_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_o_wmemmove_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "_o_wmemmove_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_open_osfhandle(arena.LayerArg<std::intptr_t>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 26U)), 0xFFFFFFFFULL, false, 0x6U, "_open_osfhandle[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_open_osfhandle(arena.LayerArg<std::intptr_t>(0U, 1U), arena.LayerArg<std::int32_t>(1U, 0U)), 0xFFFFFFFFULL, false, 0x6U, "_open_osfhandle[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_putc_nolock(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_putc_nolock[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_putc_nolock(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_putc_nolock[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_putwc_nolock(arena.LayerArg<wchar_t>(0U, 26U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_putwc_nolock[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_putwc_nolock(arena.LayerArg<wchar_t>(0U, 25U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_putwc_nolock[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_read(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 2U), arena.LayerArg<std::uint32_t>(2U, 40U)), 0x0ULL, false, 0x0U, "_read[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_read(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U), arena.LayerArg<std::uint32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_read[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_register_thread_local_exe_atexit_callback(arena.LayerArg<void*>(0U, 0U)), 0x0ULL, false, 0x0U, "_register_thread_local_exe_atexit_callback[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_resetstkoflw(), 0x1ULL, false, 0x0U, "_resetstkoflw[zero_arg_idempotent]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotl(arena.LayerArg<std::uint32_t>(0U, 20U), arena.LayerArg<std::int32_t>(1U, 10U)), 0x9ABCDEF8ULL, false, 0x0U, "_rotl[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotl(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_rotl[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_rotl64(arena.LayerArg<std::uint64_t>(0U, 20U), arena.LayerArg<std::int32_t>(1U, 10U)), { 0x123456789ABCDEF0ULL, 0x9ABCDEF0ULL }, "_rotl64[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotl64(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_rotl64[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotr(arena.LayerArg<std::uint32_t>(0U, 20U), arena.LayerArg<std::int32_t>(1U, 10U)), 0xF89ABCDEULL, false, 0x0U, "_rotr[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotr(arena.LayerArg<std::uint32_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_rotr[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_rotr64(arena.LayerArg<std::uint64_t>(0U, 20U), arena.LayerArg<std::int32_t>(1U, 10U)), { 0xF0123456789ABCDEULL, 0x89ABCDEULL }, "_rotr64[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_rotr64(arena.LayerArg<std::uint64_t>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U)), 0x0ULL, false, 0x0U, "_rotr64[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_searchenv(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<char*>(2U, 2U)), 0x0ULL, false, 0x0U, "_searchenv[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_searchenv(arena.LayerArg<const char*>(0U, 23U), arena.LayerArg<const char*>(1U, 23U), arena.LayerArg<char*>(2U, 2U)), 0x0ULL, false, 0x0U, "_searchenv[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_setsystime(arena.LayerArg<std::tm*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 26U)), 0x57ULL, false, 0x57U, "_setsystime[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_setsystime(arena.LayerArg<std::tm*>(0U, 2U), arena.LayerArg<std::uint32_t>(1U, 0U)), 0x57ULL, false, 0x57U, "_setsystime[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_splitpath(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<char*>(2U, 2U), arena.LayerArg<char*>(3U, 2U), arena.LayerArg<char*>(4U, 2U)), 0x0ULL, false, 0x0U, "_splitpath[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_splitpath(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<char*>(2U, 2U), arena.LayerArg<char*>(3U, 2U), arena.LayerArg<char*>(4U, 2U)), 0x0ULL, false, 0x0U, "_splitpath[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_splitpath_s(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<char*>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<char*>(5U, 0U), arena.LayerArg<std::size_t>(6U, 0U), arena.LayerArg<char*>(7U, 0U), arena.LayerArg<std::size_t>(8U, 0U)), 0x0ULL, false, 0x0U, "_splitpath_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_splitpath_s(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<char*>(3U, 2U), arena.LayerArg<std::size_t>(4U, 27U), arena.LayerArg<char*>(5U, 2U), arena.LayerArg<std::size_t>(6U, 27U), arena.LayerArg<char*>(7U, 2U), arena.LayerArg<std::size_t>(8U, 27U)), 0x0ULL, false, 0x0U, "_splitpath_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strdate_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_strdate_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strdate_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_strdate_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strerror_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const char*>(2U, 42U)), 0x0ULL, false, 0x0U, "_strerror_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strerror_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<const char*>(2U, 23U)), 0x0ULL, false, 0x0U, "_strerror_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_stricmp(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), 0x0ULL, false, 0x0U, "_stricmp[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_stricmp(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "_stricmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_stricoll(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U)), 0x0ULL, false, 0x0U, "_stricoll[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_stricoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "_stricoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strlwr_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_strlwr_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strlwr_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_strlwr_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strncoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_strncoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strncoll(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_strncoll[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strncoll_l(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_strncoll_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strncoll_l(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_strncoll_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicmp(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_strnicmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicmp(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_strnicmp[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicmp_l(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_strnicmp_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicmp_l(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_strnicmp_l[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_strnicoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicoll(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_strnicoll[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicoll_l(arena.LayerArg<const char*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_strnicoll_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnicoll_l(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_strnicoll_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnset_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "_strnset_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strnset_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<std::int32_t>(2U, 26U), arena.LayerArg<std::size_t>(3U, 40U)), 0x0ULL, false, 0x0U, "_strnset_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strset_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_strset_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strset_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x0ULL, false, 0x0U, "_strset_s[opt_null_out]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_04)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtime_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_strtime_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtime_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_strtime_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtoi64(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_strtoi64[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtoi64(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_strtoi64[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtoui64(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_strtoui64[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strtoui64(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_strtoui64[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strupr_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_strupr_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_strupr_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_strupr_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_swab(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 27U)), 0x0ULL, false, 0x0U, "_swab[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_swab(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 40U)), 0x0ULL, false, 0x0U, "_swab[opt_null_out]");
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_timespec32_get(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 26U)), 0x1ULL, false, 0x0U, "_timespec32_get[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_timespec32_get(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 25U)), 0x0ULL, false, 0x0U, "_timespec32_get[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_timespec64_get(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 26U)), 0x1ULL, false, 0x0U, "_timespec64_get[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_timespec64_get(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 25U)), 0x0ULL, false, 0x0U, "_timespec64_get[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_tolower(arena.LayerArg<std::int32_t>(0U, 8U)), 0x61ULL, false, 0x0U, "_tolower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_tolower(arena.LayerArg<std::int32_t>(0U, 9U)), 0x57ULL, false, 0x0U, "_tolower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_tolower_l(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_tolower_l[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_tolower_l(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "_tolower_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_toupper(arena.LayerArg<std::int32_t>(0U, 8U)), 0x21ULL, false, 0x0U, "_toupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_toupper(arena.LayerArg<std::int32_t>(0U, 9U)), 0x17ULL, false, 0x0U, "_toupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_toupper_l(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_toupper_l[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_toupper_l(arena.LayerArg<std::int32_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "_toupper_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_towlower_l(arena.LayerArg<std::uint16_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_towlower_l[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_towlower_l(arena.LayerArg<std::uint16_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "_towlower_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_towupper_l(arena.LayerArg<std::uint16_t>(0U, 25U), arena.LayerArg<void*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_towupper_l[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_towupper_l(arena.LayerArg<std::uint16_t>(0U, 0U), arena.LayerArg<void*>(1U, 0U)), 0x0ULL, false, 0x0U, "_towupper_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_ungetc_nolock(arena.LayerArg<std::int32_t>(0U, 26U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_ungetc_nolock[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_ungetc_nolock(arena.LayerArg<std::int32_t>(0U, 25U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFFFFFULL, false, 0x0U, "_ungetc_nolock[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_ungetwc_nolock(arena.LayerArg<std::uint16_t>(0U, 26U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_ungetwc_nolock[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_ungetwc_nolock(arena.LayerArg<std::uint16_t>(0U, 25U), arena.LayerArg<FILE*>(1U, 2U)), 0xFFFFULL, false, 0x0U, "_ungetwc_nolock[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_unloaddll(arena.LayerArg<std::intptr_t>(0U, 0U)), 0x7EULL, false, 0x7EU, "_unloaddll[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_unloaddll(arena.LayerArg<std::intptr_t>(0U, 26U)), 0xC1ULL, false, 0xC1U, "_unloaddll[null_ptr_flag1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcserror_s_Ord1904(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_wcserror_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcserror_s_Ord1904(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x0ULL, false, 0x0U, "_wcserror_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsicmp(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), 0x0ULL, false, 0x0U, "_wcsicmp[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsicmp(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "_wcsicmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsicoll(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U)), 0x0ULL, false, 0x0U, "_wcsicoll[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsicoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "_wcsicoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcslwr_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_wcslwr_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcslwr_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_wcslwr_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsncoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_wcsncoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsncoll(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_wcsncoll[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsncoll_l(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_wcsncoll_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsncoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_wcsncoll_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicmp(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_wcsnicmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicmp(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_wcsnicmp[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicmp_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_wcsnicmp_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicmp_l(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_wcsnicmp_l[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "_wcsnicoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicoll(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_wcsnicoll[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicoll_l(arena.LayerArg<const wchar_t*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x0ULL, false, 0x0U, "_wcsnicoll_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnicoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_wcsnicoll_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnset_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<wchar_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "_wcsnset_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsnset_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<wchar_t>(2U, 26U), arena.LayerArg<std::size_t>(3U, 40U)), 0x0ULL, false, 0x0U, "_wcsnset_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsset_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<wchar_t>(2U, 0U)), 0x0ULL, false, 0x0U, "_wcsset_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsset_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<wchar_t>(2U, 26U)), 0x0ULL, false, 0x0U, "_wcsset_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoi64(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_wcstoi64[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoi64(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_wcstoi64[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoi64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x7BULL, false, 0x0U, "_wcstoi64_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoi64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoi64_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoimax_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x7BULL, false, 0x0U, "_wcstoimax_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoimax_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoimax_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstol_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U), arena.LayerArg<void*>(3U, 2U)), 0x1BULL, false, 0x0U, "_wcstol_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstol_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstol_l[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U), arena.LayerArg<void*>(3U, 2U)), 0x1BULL, false, 0x0U, "_wcstoll_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoll_l[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstombs_l(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_wcstombs_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstombs_l(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x0ULL, false, 0x0U, "_wcstombs_l[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoui64(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_wcstoui64[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoui64(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "_wcstoui64[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoui64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x7BULL, false, 0x0U, "_wcstoui64_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoui64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoui64_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoul_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U), arena.LayerArg<void*>(3U, 2U)), 0x1BULL, false, 0x0U, "_wcstoul_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoul_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoul_l[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoull_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U), arena.LayerArg<void*>(3U, 2U)), 0x1BULL, false, 0x0U, "_wcstoull_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoull_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoull_l[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoumax_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 0U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 0U)), 0x7BULL, false, 0x0U, "_wcstoumax_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcstoumax_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U), arena.LayerArg<void*>(3U, 2U)), 0x7BULL, false, 0x0U, "_wcstoumax_l[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsupr_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_wcsupr_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wcsupr_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_wcsupr_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wctomb_s_l(arena.LayerArg<std::int32_t*>(0U, 3U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "_wctomb_s_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wctomb_s_l(arena.LayerArg<std::int32_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "_wctomb_s_l[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wgetenv(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x0ULL, false, 0x0U, "_wgetenv[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wgetenv(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x0ULL, false, 0x0U, "_wgetenv[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wgetenv_s(arena.LayerArg<std::size_t*>(0U, 3U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U)), 0x0ULL, false, 0x0U, "_wgetenv_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wgetenv_s(arena.LayerArg<std::size_t*>(0U, 28U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<const wchar_t*>(3U, 43U)), 0x0ULL, false, 0x0U, "_wgetenv_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wmakepath(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<const wchar_t*>(3U, 43U), arena.LayerArg<const wchar_t*>(4U, 43U)), 0x0ULL, false, 0x0U, "_wmakepath[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wmakepath(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 22U), arena.LayerArg<const wchar_t*>(2U, 22U), arena.LayerArg<const wchar_t*>(3U, 22U), arena.LayerArg<const wchar_t*>(4U, 22U)), 0x0ULL, false, 0x0U, "_wmakepath[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wmakepath_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<const wchar_t*>(3U, 43U), arena.LayerArg<const wchar_t*>(4U, 43U), arena.LayerArg<const wchar_t*>(5U, 43U)), 0x0ULL, false, 0x0U, "_wmakepath_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsearchenv(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U), arena.LayerArg<wchar_t*>(2U, 2U)), 0x0ULL, false, 0x0U, "_wsearchenv[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsearchenv(arena.LayerArg<const wchar_t*>(0U, 22U), arena.LayerArg<const wchar_t*>(1U, 22U), arena.LayerArg<wchar_t*>(2U, 2U)), 0x0ULL, false, 0x0U, "_wsearchenv[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsplitpath(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<wchar_t*>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<wchar_t*>(4U, 0U)), 0x0ULL, false, 0x0U, "_wsplitpath[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsplitpath(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<wchar_t*>(2U, 2U), arena.LayerArg<wchar_t*>(3U, 2U), arena.LayerArg<wchar_t*>(4U, 2U)), 0x0ULL, false, 0x0U, "_wsplitpath[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsplitpath_s(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t*>(3U, 0U), arena.LayerArg<std::size_t>(4U, 0U), arena.LayerArg<wchar_t*>(5U, 0U), arena.LayerArg<std::size_t>(6U, 0U), arena.LayerArg<wchar_t*>(7U, 0U), arena.LayerArg<std::size_t>(8U, 0U)), 0x0ULL, false, 0x0U, "_wsplitpath_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wsplitpath_s(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<wchar_t*>(3U, 2U), arena.LayerArg<std::size_t>(4U, 27U), arena.LayerArg<wchar_t*>(5U, 2U), arena.LayerArg<std::size_t>(6U, 27U), arena.LayerArg<wchar_t*>(7U, 2U), arena.LayerArg<std::size_t>(8U, 27U)), 0x0ULL, false, 0x0U, "_wsplitpath_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wstrdate_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_wstrdate_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wstrdate_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_wstrdate_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wstrtime_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U)), 0x0ULL, false, 0x0U, "_wstrtime_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wstrtime_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U)), 0x0ULL, false, 0x0U, "_wstrtime_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x0ULL, false, 0x0U, "_wtoi[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x7BULL, false, 0x0U, "_wtoi[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi64(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x0ULL, false, 0x0U, "_wtoi64[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi64(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x7BULL, false, 0x0U, "_wtoi64[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 0U)), 0x7BULL, false, 0x0U, "_wtoi64_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi64_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 2U)), 0x7BULL, false, 0x0U, "_wtoi64_l[calib_UcrtPure]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_05)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 0U)), 0x7BULL, false, 0x0U, "_wtoi_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoi_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 2U)), 0x7BULL, false, 0x0U, "_wtoi_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtol(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x0ULL, false, 0x0U, "_wtol[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtol(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x7BULL, false, 0x0U, "_wtol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtol_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 0U)), 0x7BULL, false, 0x0U, "_wtol_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtol_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 2U)), 0x7BULL, false, 0x0U, "_wtol_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoll(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x0ULL, false, 0x0U, "_wtoll[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoll(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x7BULL, false, 0x0U, "_wtoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 0U)), 0x7BULL, false, 0x0U, "_wtoll_l[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_wtoll_l(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<void*>(1U, 2U)), 0x7BULL, false, 0x0U, "_wtoll_l[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_y0(arena.LayerArg<double>(0U, 12U)), 0x3FB6980226F358DEULL, false, 0x0U, "_y0[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_y0(arena.LayerArg<double>(0U, 14U)), 0xBFDC72FEB3B7B8A2ULL, false, 0x0U, "_y0[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoke_y1(arena.LayerArg<double>(0U, 12U)), 0xBFE8FFB207D66B94ULL, false, 0x0U, "_y1[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invoke_y1(arena.LayerArg<double>(0U, 14U)), { 0xBFF78B26A2B7C4DFULL, 0xBFF78B26A2B7C4E0ULL }, "_y1[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeabs(arena.LayerArg<std::int32_t>(0U, 19U)), 0x2AULL, false, 0x0U, "abs[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeabs(arena.LayerArg<std::int32_t>(0U, 0U)), 0x0ULL, false, 0x0U, "abs[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacos(arena.LayerArg<double>(0U, 14U)), 0x3FF0C152382D7366ULL, false, 0x0U, "acos[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacos(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "acos[calib_fp_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacosf(arena.LayerArg<float>(0U, 15U)), 0x3F860A92ULL, false, 0x0U, "acosf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokeacosf(arena.LayerArg<float>(0U, 15U)).has_value()) << "acosf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacosf(arena.LayerArg<float>(0U, 17U)), 0x0ULL, false, 0x0U, "acosf[calib_fp_one]");
#else
    EXPECT_FALSE(API::Invokeacosf(arena.LayerArg<float>(0U, 17U)).has_value()) << "acosf[calib_fp_one] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacosh(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "acosh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacosh(arena.LayerArg<double>(0U, 14U)), 0x7FF8000000000000ULL, false, 0x0U, "acosh[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacoshf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "acoshf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacoshf(arena.LayerArg<float>(0U, 15U)), 0x7FC00000ULL, false, 0x0U, "acoshf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacoshl(arena.LayerArg<double>(0U, 14U)), 0x7FF8000000000000ULL, false, 0x0U, "acoshl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeacoshl(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "acoshl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasin(arena.LayerArg<double>(0U, 14U)), 0x3FE0C152382D7366ULL, false, 0x0U, "asin[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasin(arena.LayerArg<double>(0U, 16U)), 0x3FF921FB54442D18ULL, false, 0x0U, "asin[calib_fp_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinf(arena.LayerArg<float>(0U, 15U)), 0x3F060A92ULL, false, 0x0U, "asinf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokeasinf(arena.LayerArg<float>(0U, 15U)).has_value()) << "asinf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinf(arena.LayerArg<float>(0U, 17U)), 0x3FC90FDBULL, false, 0x0U, "asinf[calib_fp_one]");
#else
    EXPECT_FALSE(API::Invokeasinf(arena.LayerArg<float>(0U, 17U)).has_value()) << "asinf[calib_fp_one] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinh(arena.LayerArg<double>(0U, 12U)), 0x3FEC34366179D427ULL, false, 0x0U, "asinh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinh(arena.LayerArg<double>(0U, 14U)), 0x3FDECC2CAEC5160AULL, false, 0x0U, "asinh[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinhf(arena.LayerArg<float>(0U, 13U)), 0x3F61A1B3ULL, false, 0x0U, "asinhf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinhf(arena.LayerArg<float>(0U, 15U)), 0x3EF66166ULL, false, 0x0U, "asinhf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinhl(arena.LayerArg<double>(0U, 14U)), 0x3FDECC2CAEC5160AULL, false, 0x0U, "asinhl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeasinhl(arena.LayerArg<double>(0U, 16U)), 0x3FEC34366179D427ULL, false, 0x0U, "asinhl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan(arena.LayerArg<double>(0U, 12U)), 0x3FE921FB54442D18ULL, false, 0x0U, "atan[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan(arena.LayerArg<double>(0U, 14U)), 0x3FDDAC670561BB4FULL, false, 0x0U, "atan[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan2(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF1B6E192EBBE44ULL, false, 0x0U, "atan2[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan2(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE921FB54442D18ULL, false, 0x0U, "atan2[calib_fp_half_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan2f(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F8DB70DULL, false, 0x0U, "atan2f[calib_UcrtMathF2]");
#else
    EXPECT_FALSE(API::Invokeatan2f(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)).has_value()) << "atan2f[calib_UcrtMathF2] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatan2f(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F490FDBULL, false, 0x0U, "atan2f[calib_fp_half_half]");
#else
    EXPECT_FALSE(API::Invokeatan2f(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)).has_value()) << "atan2f[calib_fp_half_half] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanf(arena.LayerArg<float>(0U, 13U)), 0x3F490FDBULL, false, 0x0U, "atanf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokeatanf(arena.LayerArg<float>(0U, 13U)).has_value()) << "atanf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanf(arena.LayerArg<float>(0U, 15U)), 0x3EED6338ULL, false, 0x0U, "atanf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokeatanf(arena.LayerArg<float>(0U, 15U)).has_value()) << "atanf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanh(arena.LayerArg<double>(0U, 14U)), 0x3FE193EA7AAD030BULL, false, 0x0U, "atanh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanh(arena.LayerArg<double>(0U, 16U)), 0x7FF0000000000000ULL, false, 0x0U, "atanh[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanhf(arena.LayerArg<float>(0U, 15U)), 0x3F0C9F54ULL, false, 0x0U, "atanhf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanhf(arena.LayerArg<float>(0U, 17U)), 0x7F800000ULL, false, 0x0U, "atanhf[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanhl(arena.LayerArg<double>(0U, 14U)), 0x3FE193EA7AAD030BULL, false, 0x0U, "atanhl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatanhl(arena.LayerArg<double>(0U, 16U)), 0x7FF0000000000000ULL, false, 0x0U, "atanhl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatoi(arena.LayerArg<const char*>(0U, 42U)), 0x0ULL, false, 0x0U, "atoi[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatoi(arena.LayerArg<const char*>(0U, 6U)), 0x7BULL, false, 0x0U, "atoi[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatol(arena.LayerArg<const char*>(0U, 42U)), 0x0ULL, false, 0x0U, "atol[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatol(arena.LayerArg<const char*>(0U, 6U)), 0x7BULL, false, 0x0U, "atol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatoll(arena.LayerArg<const char*>(0U, 42U)), 0x0ULL, false, 0x0U, "atoll[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeatoll(arena.LayerArg<const char*>(0U, 6U)), 0x7BULL, false, 0x0U, "atoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokebtowc(arena.LayerArg<std::int32_t>(0U, 25U)), 0xFFFFULL, false, 0x0U, "btowc[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokebtowc(arena.LayerArg<std::int32_t>(0U, 0U)), 0x0ULL, false, 0x0U, "btowc[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokec16rtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<char16_t>(1U, 26U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x1ULL, false, 0x0U, "c16rtomb[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokec16rtomb(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<char16_t>(1U, 0U), arena.LayerArg<std::uint64_t*>(2U, 0U)), 0x1ULL, false, 0x0U, "c16rtomb[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokec32rtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<char32_t>(1U, 26U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x1ULL, false, 0x0U, "c32rtomb[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokec32rtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<char32_t>(1U, 0U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x1ULL, false, 0x0U, "c32rtomb[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrt(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "cbrt[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrt(arena.LayerArg<double>(0U, 14U)), 0x3FE965FEA53D6E3CULL, false, 0x0U, "cbrt[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrtf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "cbrtf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrtf(arena.LayerArg<float>(0U, 15U)), 0x3F4B2FF5ULL, false, 0x0U, "cbrtf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrtl(arena.LayerArg<double>(0U, 14U)), 0x3FE965FEA53D6E3CULL, false, 0x0U, "cbrtl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecbrtl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "cbrtl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeceil(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "ceil[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeceil(arena.LayerArg<double>(0U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "ceil[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeceilf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "ceilf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokeceilf(arena.LayerArg<float>(0U, 13U)).has_value()) << "ceilf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeceilf(arena.LayerArg<float>(0U, 15U)), 0x3F800000ULL, false, 0x0U, "ceilf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokeceilf(arena.LayerArg<float>(0U, 15U)).has_value()) << "ceilf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysign(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "copysign[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysign(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "copysign[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysignf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F800000ULL, false, 0x0U, "copysignf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysignf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F000000ULL, false, 0x0U, "copysignf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysignl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "copysignl[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecopysignl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000000ULL, false, 0x0U, "copysignl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecos(arena.LayerArg<double>(0U, 12U)), 0x3FE14A280FB5068CULL, false, 0x0U, "cos[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecos(arena.LayerArg<double>(0U, 14U)), 0x3FEC1528065B7D50ULL, false, 0x0U, "cos[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecosf(arena.LayerArg<float>(0U, 13U)), 0x3F0A5140ULL, false, 0x0U, "cosf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokecosf(arena.LayerArg<float>(0U, 13U)).has_value()) << "cosf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecosf(arena.LayerArg<float>(0U, 15U)), 0x3F60A940ULL, false, 0x0U, "cosf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokecosf(arena.LayerArg<float>(0U, 15U)).has_value()) << "cosf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecosh(arena.LayerArg<double>(0U, 12U)), 0x3FF8B07551D9F550ULL, false, 0x0U, "cosh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecosh(arena.LayerArg<double>(0U, 14U)), 0x3FF20AC1862AE8D0ULL, false, 0x0U, "cosh[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecoshf(arena.LayerArg<float>(0U, 13U)), 0x3FC583ABULL, false, 0x0U, "coshf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokecoshf(arena.LayerArg<float>(0U, 13U)).has_value()) << "coshf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokecoshf(arena.LayerArg<float>(0U, 15U)), 0x3F90560CULL, false, 0x0U, "coshf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokecoshf(arena.LayerArg<float>(0U, 15U)).has_value()) << "coshf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerf(arena.LayerArg<double>(0U, 14U)), 0x3FE0A7EF5C18EDD2ULL, false, 0x0U, "erf[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerf(arena.LayerArg<double>(0U, 16U)), 0x3FEAF767A741088BULL, false, 0x0U, "erf[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfc(arena.LayerArg<double>(0U, 14U)), 0x3FDEB02147CE245BULL, false, 0x0U, "erfc[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfc(arena.LayerArg<double>(0U, 16U)), 0x3FC4226162FBDDD4ULL, false, 0x0U, "erfc[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfcf(arena.LayerArg<float>(0U, 15U)), 0x3EF58109ULL, false, 0x0U, "erfcf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfcf(arena.LayerArg<float>(0U, 17U)), 0x3E21130BULL, false, 0x0U, "erfcf[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfcl(arena.LayerArg<double>(0U, 14U)), 0x3FDEB02147CE245BULL, false, 0x0U, "erfcl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfcl(arena.LayerArg<double>(0U, 16U)), 0x3FC4226162FBDDD4ULL, false, 0x0U, "erfcl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerff(arena.LayerArg<float>(0U, 15U)), 0x3F053F7CULL, false, 0x0U, "erff[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerff(arena.LayerArg<float>(0U, 17U)), 0x3F57BB3EULL, false, 0x0U, "erff[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfl(arena.LayerArg<double>(0U, 14U)), 0x3FE0A7EF5C18EDD2ULL, false, 0x0U, "erfl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeerfl(arena.LayerArg<double>(0U, 16U)), 0x3FEAF767A741088BULL, false, 0x0U, "erfl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp(arena.LayerArg<double>(0U, 12U)), 0x4005BF0A8B145769ULL, false, 0x0U, "exp[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp(arena.LayerArg<double>(0U, 14U)), 0x3FFA61298E1E069CULL, false, 0x0U, "exp[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2(arena.LayerArg<double>(0U, 12U)), 0x4000000000000000ULL, false, 0x0U, "exp2[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2(arena.LayerArg<double>(0U, 14U)), 0x3FF6A09E667F3BCDULL, false, 0x0U, "exp2[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2f(arena.LayerArg<float>(0U, 13U)), 0x40000000ULL, false, 0x0U, "exp2f[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2f(arena.LayerArg<float>(0U, 15U)), 0x3FB504F3ULL, false, 0x0U, "exp2f[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2l(arena.LayerArg<double>(0U, 14U)), 0x3FF6A09E667F3BCDULL, false, 0x0U, "exp2l[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexp2l(arena.LayerArg<double>(0U, 16U)), 0x4000000000000000ULL, false, 0x0U, "exp2l[calib_fp_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpf(arena.LayerArg<float>(0U, 13U)), 0x402DF854ULL, false, 0x0U, "expf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokeexpf(arena.LayerArg<float>(0U, 13U)).has_value()) << "expf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpf(arena.LayerArg<float>(0U, 15U)), 0x3FD3094CULL, false, 0x0U, "expf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokeexpf(arena.LayerArg<float>(0U, 15U)).has_value()) << "expf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1(arena.LayerArg<double>(0U, 12U)), 0x3FFB7E151628AED2ULL, false, 0x0U, "expm1[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1(arena.LayerArg<double>(0U, 14U)), 0x3FE4C2531C3C0D38ULL, false, 0x0U, "expm1[calib_fp_half]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_06)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1f(arena.LayerArg<float>(0U, 13U)), 0x3FDBF0A8ULL, false, 0x0U, "expm1f[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1f(arena.LayerArg<float>(0U, 15U)), 0x3F261298ULL, false, 0x0U, "expm1f[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1l(arena.LayerArg<double>(0U, 14U)), 0x3FE4C2531C3C0D38ULL, false, 0x0U, "expm1l[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeexpm1l(arena.LayerArg<double>(0U, 16U)), 0x3FFB7E151628AED2ULL, false, 0x0U, "expm1l[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefabs(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "fabs[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefabs(arena.LayerArg<double>(0U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fabs[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdim(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fdim[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdim(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "fdim[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdimf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F000000ULL, false, 0x0U, "fdimf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdimf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "fdimf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdiml(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "fdiml[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefdiml(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x0ULL, false, 0x0U, "fdiml[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefloor(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "floor[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefloor(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "floor[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefloorf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "floorf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokefloorf(arena.LayerArg<float>(0U, 13U)).has_value()) << "floorf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefloorf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "floorf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokefloorf(arena.LayerArg<float>(0U, 15U)).has_value()) << "floorf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmax(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "fmax[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmax(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fmax[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmaxf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F800000ULL, false, 0x0U, "fmaxf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmaxf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F000000ULL, false, 0x0U, "fmaxf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmaxl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fmaxl[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmaxl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FF0000000000000ULL, false, 0x0U, "fmaxl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmin(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fmin[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmin(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fmin[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefminf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F000000ULL, false, 0x0U, "fminf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefminf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F000000ULL, false, 0x0U, "fminf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefminl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE0000000000000ULL, false, 0x0U, "fminl[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefminl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000000ULL, false, 0x0U, "fminl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmod(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "fmod[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmod(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "fmod[calib_fp_half_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmodf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "fmodf[calib_UcrtMathF2]");
#else
    EXPECT_FALSE(API::Invokefmodf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)).has_value()) << "fmodf[calib_UcrtMathF2] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefmodf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "fmodf[calib_fp_half_half]");
#else
    EXPECT_FALSE(API::Invokefmodf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)).has_value()) << "fmodf[calib_fp_half_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefread(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 2U)), 0x0ULL, false, 0x0U, "fread[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefread(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<FILE*>(3U, 0U)), 0x0ULL, false, 0x0U, "fread[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefread_s(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<FILE*>(4U, 2U)), 0x0ULL, false, 0x0U, "fread_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokefread_s(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U), arena.LayerArg<FILE*>(4U, 0U)), 0x0ULL, false, 0x0U, "fread_s[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetenv(arena.LayerArg<const char*>(0U, 6U)), 0x0ULL, false, 0x0U, "getenv[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetenv(arena.LayerArg<const char*>(0U, 42U)), 0x0ULL, false, 0x0U, "getenv[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetenv_s(arena.LayerArg<std::size_t*>(0U, 3U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 6U)), 0x0ULL, false, 0x0U, "getenv_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokegetenv_s(arena.LayerArg<std::size_t*>(0U, 28U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<const char*>(3U, 42U)), 0x0ULL, false, 0x0U, "getenv_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokehypot(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE6A09E667F3BCDULL, false, 0x0U, "hypot[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokehypot(arena.LayerArg<double>(0U, 16U), arena.LayerArg<double>(1U, 14U)), 0x3FF1E3779B97F4A8ULL, false, 0x0U, "hypot[calib_fp_one_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeimaxabs(arena.LayerArg<std::int64_t>(0U, 19U)), 0x2AULL, false, 0x0U, "imaxabs[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeimaxabs(arena.LayerArg<std::int64_t>(0U, 0U)), 0x0ULL, false, 0x0U, "imaxabs[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeis_wctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 10U)), 0x0ULL, false, 0x0U, "is_wctype[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeis_wctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 26U)), 0x1ULL, false, 0x0U, "is_wctype[calib_scalar_ch_a]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisalnum(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "isalnum[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisalnum(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "isalnum[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisblank(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "isblank[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisblank(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "isblank[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiscntrl(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iscntrl[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiscntrl(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iscntrl[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisdigit(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "isdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisdigit(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "isdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisgraph(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "isgraph[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisgraph(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "isgraph[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisleadbyte(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "isleadbyte[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisleadbyte(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "isleadbyte[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeislower(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "islower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeislower(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "islower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisprint(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "isprint[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisprint(arena.LayerArg<std::int32_t>(0U, 9U)), 0x4ULL, false, 0x0U, "isprint[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeispunct(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "ispunct[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeispunct(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "ispunct[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisspace(arena.LayerArg<std::int32_t>(0U, 8U)), 0x0ULL, false, 0x0U, "isspace[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisspace(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "isspace[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisupper(arena.LayerArg<std::int32_t>(0U, 8U)), 0x1ULL, false, 0x0U, "isupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisupper(arena.LayerArg<std::int32_t>(0U, 9U)), 0x0ULL, false, 0x0U, "isupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswalnum(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "iswalnum[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswalnum(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "iswalnum[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswalpha(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "iswalpha[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswalpha(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswalpha[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswascii(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x1ULL, false, 0x0U, "iswascii[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswascii(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x1ULL, false, 0x0U, "iswascii[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswblank(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswblank[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswblank(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswblank[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswcntrl(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswcntrl[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswcntrl(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswcntrl[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 10U)), 0x0ULL, false, 0x0U, "iswctype[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswctype(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 0U)), 0x0ULL, false, 0x0U, "iswctype[calib_char_alpha_A]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswdigit(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswdigit(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "iswdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswgraph(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "iswgraph[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswgraph(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "iswgraph[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswlower(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswlower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswlower(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswlower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswprint(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x101ULL, false, 0x0U, "iswprint[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswprint(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x4ULL, false, 0x0U, "iswprint[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswpunct(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswpunct[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswpunct(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswpunct[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswspace(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x0ULL, false, 0x0U, "iswspace[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswspace(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswspace[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswupper(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x1ULL, false, 0x0U, "iswupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswupper(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x0ULL, false, 0x0U, "iswupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswxdigit(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x80ULL, false, 0x0U, "iswxdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeiswxdigit(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x80ULL, false, 0x0U, "iswxdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisxdigit(arena.LayerArg<std::int32_t>(0U, 8U)), 0x80ULL, false, 0x0U, "isxdigit[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeisxdigit(arena.LayerArg<std::int32_t>(0U, 9U)), 0x80ULL, false, 0x0U, "isxdigit[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelabs(arena.LayerArg<std::int32_t>(0U, 19U)), 0x2AULL, false, 0x0U, "labs[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelabs(arena.LayerArg<std::int32_t>(0U, 0U)), 0x0ULL, false, 0x0U, "labs[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgamma(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "lgamma[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgamma(arena.LayerArg<double>(0U, 14U)), 0x3FE250D048E7A1BDULL, false, 0x0U, "lgamma[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgammaf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "lgammaf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgammaf(arena.LayerArg<float>(0U, 15U)), 0x3F128682ULL, false, 0x0U, "lgammaf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgammal(arena.LayerArg<double>(0U, 14U)), 0x3FE250D048E7A1BDULL, false, 0x0U, "lgammal[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelgammal(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "lgammal[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokellabs(arena.LayerArg<std::int64_t>(0U, 0U)), 0x0ULL, false, 0x0U, "llabs[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokellabs(arena.LayerArg<std::int64_t>(0U, 19U)), 0x2AULL, false, 0x0U, "llabs[calib_scalar_neg42]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "log[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog(arena.LayerArg<double>(0U, 14U)), 0xBFE62E42FEFA39EFULL, false, 0x0U, "log[calib_fp_half]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_07)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog10(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "log10[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog10(arena.LayerArg<double>(0U, 14U)), 0xBFD34413509F79FFULL, false, 0x0U, "log10[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog10f(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "log10f[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokelog10f(arena.LayerArg<float>(0U, 13U)).has_value()) << "log10f[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog10f(arena.LayerArg<float>(0U, 15U)), 0xBE9A209BULL, false, 0x0U, "log10f[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokelog10f(arena.LayerArg<float>(0U, 15U)).has_value()) << "log10f[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1p(arena.LayerArg<double>(0U, 12U)), 0x3FE62E42FEFA39EFULL, false, 0x0U, "log1p[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1p(arena.LayerArg<double>(0U, 14U)), 0x3FD9F323ECBF984CULL, false, 0x0U, "log1p[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1pf(arena.LayerArg<float>(0U, 13U)), 0x3F317218ULL, false, 0x0U, "log1pf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1pf(arena.LayerArg<float>(0U, 15U)), 0x3ECF991FULL, false, 0x0U, "log1pf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1pl(arena.LayerArg<double>(0U, 14U)), 0x3FD9F323ECBF984CULL, false, 0x0U, "log1pl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog1pl(arena.LayerArg<double>(0U, 16U)), 0x3FE62E42FEFA39EFULL, false, 0x0U, "log1pl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "log2[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "log2[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2f(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "log2f[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2f(arena.LayerArg<float>(0U, 15U)), 0xBF800000ULL, false, 0x0U, "log2f[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2l(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "log2l[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelog2l(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "log2l[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogb(arena.LayerArg<double>(0U, 12U)), 0x0ULL, false, 0x0U, "logb[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogb(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "logb[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogbf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "logbf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogbf(arena.LayerArg<float>(0U, 15U)), 0xBF800000ULL, false, 0x0U, "logbf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogbl(arena.LayerArg<double>(0U, 14U)), 0xBFF0000000000000ULL, false, 0x0U, "logbl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogbl(arena.LayerArg<double>(0U, 16U)), 0x0ULL, false, 0x0U, "logbl[calib_fp_one]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogf(arena.LayerArg<float>(0U, 13U)), 0x0ULL, false, 0x0U, "logf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokelogf(arena.LayerArg<float>(0U, 13U)).has_value()) << "logf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokelogf(arena.LayerArg<float>(0U, 15U)), 0xBF317218ULL, false, 0x0U, "logf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokelogf(arena.LayerArg<float>(0U, 15U)).has_value()) << "logf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokemblen(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::size_t>(1U, 10U)), 0x1ULL, false, 0x0U, "mblen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokemblen(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::size_t>(1U, 0U)), 0x0ULL, false, 0x0U, "mblen[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrlen(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::size_t>(1U, 10U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x1ULL, false, 0x0U, "mbrlen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrlen(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<std::uint64_t*>(2U, 2U)), 0x0ULL, false, 0x0U, "mbrlen[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrtoc16(arena.LayerArg<char16_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 0U)), 0x0ULL, false, 0x0U, "mbrtoc16[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokembrtoc16(arena.LayerArg<char16_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "mbrtoc16[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrtoc32(arena.LayerArg<char32_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 0U)), 0x0ULL, false, 0x0U, "mbrtoc32[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokembrtoc32(arena.LayerArg<char32_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "mbrtoc32[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrtowc(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 0U)), 0x0ULL, false, 0x0U, "mbrtowc[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembrtowc(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<std::uint64_t*>(3U, 2U)), 0x0ULL, false, 0x0U, "mbrtowc[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembstowcs(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "mbstowcs[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembstowcs(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "mbstowcs[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembstowcs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const char*>(3U, 6U), arena.LayerArg<std::size_t>(4U, 0U)), 0x0ULL, false, 0x0U, "mbstowcs_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembstowcs_s(arena.LayerArg<std::size_t*>(0U, 2U), arena.LayerArg<wchar_t*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<const char*>(3U, 42U), arena.LayerArg<std::size_t>(4U, 27U)), 0x0ULL, false, 0x0U, "mbstowcs_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembtowc(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "mbtowc[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokembtowc(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const char*>(1U, 42U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "mbtowc[calib_typed_alpha_cap256]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememchr(arena.LayerArg<const void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "memchr[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememchr(arena.LayerArg<const void*>(0U, 2U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "memchr[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememcpy(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "memcpy[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememcpy_s(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "memcpy_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememcpy_s(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "memcpy_s[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememmove(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<const void*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "memmove[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememmove_s(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 0U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "memmove_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememmove_s(arena.LayerArg<void*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const void*>(2U, 2U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "memmove_s[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokememset(arena.LayerArg<void*>(0U, 0U), arena.LayerArg<std::int32_t>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "memset[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyint(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "nearbyint[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyint(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "nearbyint[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyintf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "nearbyintf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyintf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "nearbyintf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyintl(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "nearbyintl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenearbyintl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "nearbyintl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafter(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "nextafter[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafter(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "nextafter[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafterf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F7FFFFFULL, false, 0x0U, "nextafterf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafterf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 0U)), 0x3EFFFFFFULL, false, 0x0U, "nextafterf[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafterl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "nextafterl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenextafterl(arena.LayerArg<double>(0U, 15U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "nextafterl[calib_fp_one_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenexttoward(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "nexttoward[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenexttoward(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "nexttoward[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenexttowardl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000001ULL, false, 0x0U, "nexttowardl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokenexttowardl(arena.LayerArg<double>(0U, 15U), arena.LayerArg<double>(1U, 14U)), 0x3FEFFFFFFFFFFFFFULL, false, 0x0U, "nexttowardl[calib_fp_one_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokepow(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "pow[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokepow(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x3FE6A09E667F3BCDULL, false, 0x0U, "pow[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokepowf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x3F800000ULL, false, 0x0U, "powf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokepowf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x3F3504F3ULL, false, 0x0U, "powf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainder(arena.LayerArg<double>(0U, 12U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "remainder[calib_UcrtMathD2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainder(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "remainder[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainderf(arena.LayerArg<float>(0U, 13U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "remainderf[calib_UcrtMathF2]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainderf(arena.LayerArg<float>(0U, 15U), arena.LayerArg<float>(1U, 15U)), 0x0ULL, false, 0x0U, "remainderf[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainderl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 14U)), 0x0ULL, false, 0x0U, "remainderl[calib_fp_half_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeremainderl(arena.LayerArg<double>(0U, 14U), arena.LayerArg<double>(1U, 15U)), 0x3FE0000000000000ULL, false, 0x0U, "remainderl[calib_fp_half_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerint(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "rint[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerint(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "rint[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerintf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "rintf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerintf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "rintf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerintl(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "rintl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokerintl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "rintl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeround(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "round[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeround(arena.LayerArg<double>(0U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "round[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeroundf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "roundf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeroundf(arena.LayerArg<float>(0U, 15U)), 0x3F800000ULL, false, 0x0U, "roundf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeroundl(arena.LayerArg<double>(0U, 14U)), 0x3FF0000000000000ULL, false, 0x0U, "roundl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokeroundl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "roundl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesin(arena.LayerArg<double>(0U, 12U)), 0x3FEAED548F090CEEULL, false, 0x0U, "sin[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesin(arena.LayerArg<double>(0U, 14U)), 0x3FDEAEE8744B05F0ULL, false, 0x0U, "sin[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinf(arena.LayerArg<float>(0U, 13U)), 0x3F576AA4ULL, false, 0x0U, "sinf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokesinf(arena.LayerArg<float>(0U, 13U)).has_value()) << "sinf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinf(arena.LayerArg<float>(0U, 15U)), 0x3EF57744ULL, false, 0x0U, "sinf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokesinf(arena.LayerArg<float>(0U, 15U)).has_value()) << "sinf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinh(arena.LayerArg<double>(0U, 12U)), 0x3FF2CD9FC44EB982ULL, false, 0x0U, "sinh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinh(arena.LayerArg<double>(0U, 14U)), 0x3FE0ACD00FE63B97ULL, false, 0x0U, "sinh[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinhf(arena.LayerArg<float>(0U, 13U)), 0x3F966CFEULL, false, 0x0U, "sinhf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokesinhf(arena.LayerArg<float>(0U, 13U)).has_value()) << "sinhf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesinhf(arena.LayerArg<float>(0U, 15U)), 0x3F056680ULL, false, 0x0U, "sinhf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokesinhf(arena.LayerArg<float>(0U, 15U)).has_value()) << "sinhf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesqrt(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "sqrt[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesqrt(arena.LayerArg<double>(0U, 14U)), 0x3FE6A09E667F3BCDULL, false, 0x0U, "sqrt[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesqrtf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "sqrtf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invokesqrtf(arena.LayerArg<float>(0U, 13U)).has_value()) << "sqrtf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokesqrtf(arena.LayerArg<float>(0U, 15U)), 0x3F3504F3ULL, false, 0x0U, "sqrtf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invokesqrtf(arena.LayerArg<float>(0U, 15U)).has_value()) << "sqrtf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrchr(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::int32_t>(1U, 0U)), { 0x7FF7C2924903ULL, 0xACF4EBULL }, "strchr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrchr(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::int32_t>(1U, 0U)), { 0x7FF7C2924A53ULL, 0xACF61BULL }, "strchr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcmp(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), 0x0ULL, false, 0x0U, "strcmp[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcmp(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "strcmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcoll(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), 0x0ULL, false, 0x0U, "strcoll[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "strcoll[calib_UcrtPure]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_08)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcspn(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), 0x0ULL, false, 0x0U, "strcspn[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrcspn(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x0ULL, false, 0x0U, "strcspn[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrerror_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strerror_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrerror_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<std::int32_t>(2U, 26U)), 0x0ULL, false, 0x0U, "strerror_s[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrftime(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const char*>(2U, 42U), arena.LayerArg<const std::tm*>(3U, 29U)), 0x13ULL, false, 0x0U, "strftime[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrftime(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<const char*>(2U, 23U), arena.LayerArg<const std::tm*>(3U, 26U)), 0x0ULL, false, 0x0U, "strftime[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrlen(arena.LayerArg<const char*>(0U, 42U)), 0x13ULL, false, 0x0U, "strlen[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrlen(arena.LayerArg<const char*>(0U, 6U)), 0x3ULL, false, 0x0U, "strlen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncat(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strncat[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncat(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strncat[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncat_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 6U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "strncat_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncat_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const char*>(2U, 42U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "strncat_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncmp(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "strncmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncmp(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<const char*>(1U, 4U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strncmp[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncpy(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strncpy[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncpy(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "strncpy[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncpy_s(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const char*>(2U, 6U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "strncpy_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrncpy_s(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const char*>(2U, 42U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "strncpy_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrnlen(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::size_t>(1U, 10U)), 0x3ULL, false, 0x0U, "strnlen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrnlen(arena.LayerArg<const char*>(0U, 4U), arena.LayerArg<std::size_t>(1U, 0U)), 0x0ULL, false, 0x0U, "strnlen[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrpbrk(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), { 0x7FF7C2924900ULL, 0xACF4E8ULL }, "strpbrk[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrpbrk(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), { 0x7FF7C2924A40ULL, 0xACF608ULL }, "strpbrk[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrrchr(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<std::int32_t>(1U, 0U)), { 0x7FF7C2924903ULL, 0xACF4EBULL }, "strrchr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrrchr(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<std::int32_t>(1U, 0U)), { 0x7FF7C2924A53ULL, 0xACF61BULL }, "strrchr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrspn(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), 0x13ULL, false, 0x0U, "strspn[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrspn(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), 0x3ULL, false, 0x0U, "strspn[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrstr(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<const char*>(1U, 6U)), { 0x7FF7C2924900ULL, 0xACF4E8ULL }, "strstr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokestrstr(arena.LayerArg<const char*>(0U, 42U), arena.LayerArg<const char*>(1U, 42U)), { 0x7FF7C2924A40ULL, 0xACF608ULL }, "strstr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoimax(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtoimax[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoimax(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtoimax[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtol(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtol(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtol[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoll(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtoll[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoul(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtoul[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoul(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtoul[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoull(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtoull[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoull(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtoull[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoumax(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "strtoumax[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrtoumax(arena.LayerArg<const char*>(0U, 6U), arena.LayerArg<char**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "strtoumax[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrxfrm(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U)), 0x3ULL, false, 0x0U, "strxfrm[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokestrxfrm(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<const char*>(1U, 6U), arena.LayerArg<std::size_t>(2U, 0U)), 0x3ULL, false, 0x0U, "strxfrm[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketan(arena.LayerArg<double>(0U, 12U)), 0x3FF8EB245CBEE3A6ULL, false, 0x0U, "tan[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketan(arena.LayerArg<double>(0U, 14U)), 0x3FE17B4F5BF3474AULL, false, 0x0U, "tan[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanf(arena.LayerArg<float>(0U, 13U)), 0x3FC75923ULL, false, 0x0U, "tanf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoketanf(arena.LayerArg<float>(0U, 13U)).has_value()) << "tanf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanf(arena.LayerArg<float>(0U, 15U)), 0x3F0BDA7BULL, false, 0x0U, "tanf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoketanf(arena.LayerArg<float>(0U, 15U)).has_value()) << "tanf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanh(arena.LayerArg<double>(0U, 12U)), 0x3FE85EFAB514F394ULL, false, 0x0U, "tanh[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanh(arena.LayerArg<double>(0U, 14U)), 0x3FDD9353D7568AF3ULL, false, 0x0U, "tanh[calib_fp_half]");
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanhf(arena.LayerArg<float>(0U, 13U)), 0x3F42F7D6ULL, false, 0x0U, "tanhf[calib_UcrtMathF1]");
#else
    EXPECT_FALSE(API::Invoketanhf(arena.LayerArg<float>(0U, 13U)).has_value()) << "tanhf[calib_UcrtMathF1] (x64-only export)";
#endif
#if defined(_M_X64)
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketanhf(arena.LayerArg<float>(0U, 15U)), 0x3EEC9A9FULL, false, 0x0U, "tanhf[calib_fp_half]");
#else
    EXPECT_FALSE(API::Invoketanhf(arena.LayerArg<float>(0U, 15U)).has_value()) << "tanhf[calib_fp_half] (x64-only export)";
#endif
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgamma(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "tgamma[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgamma(arena.LayerArg<double>(0U, 14U)), 0x3FFC5BF891B4EF6BULL, false, 0x0U, "tgamma[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgammaf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "tgammaf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgammaf(arena.LayerArg<float>(0U, 15U)), 0x3FE2DFC5ULL, false, 0x0U, "tgammaf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgammal(arena.LayerArg<double>(0U, 14U)), 0x3FFC5BF891B4EF6BULL, false, 0x0U, "tgammal[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketgammal(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "tgammal[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketolower(arena.LayerArg<std::int32_t>(0U, 8U)), 0x61ULL, false, 0x0U, "tolower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketolower(arena.LayerArg<std::int32_t>(0U, 9U)), 0x37ULL, false, 0x0U, "tolower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketoupper(arena.LayerArg<std::int32_t>(0U, 8U)), 0x41ULL, false, 0x0U, "toupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketoupper(arena.LayerArg<std::int32_t>(0U, 9U)), 0x37ULL, false, 0x0U, "toupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowctrans(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 10U)), 0x61ULL, false, 0x0U, "towctrans[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowctrans(arena.LayerArg<std::uint16_t>(0U, 8U), arena.LayerArg<std::uint16_t>(1U, 0U)), 0x61ULL, false, 0x0U, "towctrans[calib_char_alpha_A]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowlower(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x61ULL, false, 0x0U, "towlower[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowlower(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x37ULL, false, 0x0U, "towlower[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowupper(arena.LayerArg<std::uint16_t>(0U, 8U)), 0x41ULL, false, 0x0U, "towupper[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketowupper(arena.LayerArg<std::uint16_t>(0U, 9U)), 0x37ULL, false, 0x0U, "towupper[calib_char_digit_7]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketrunc(arena.LayerArg<double>(0U, 12U)), 0x3FF0000000000000ULL, false, 0x0U, "trunc[calib_UcrtMathD1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketrunc(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "trunc[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketruncf(arena.LayerArg<float>(0U, 13U)), 0x3F800000ULL, false, 0x0U, "truncf[calib_UcrtMathF1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketruncf(arena.LayerArg<float>(0U, 15U)), 0x0ULL, false, 0x0U, "truncf[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketruncl(arena.LayerArg<double>(0U, 14U)), 0x0ULL, false, 0x0U, "truncl[calib_fp_half]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invoketruncl(arena.LayerArg<double>(0U, 16U)), 0x3FF0000000000000ULL, false, 0x0U, "truncl[calib_fp_one]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcrtomb(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<wchar_t>(1U, 0U), arena.LayerArg<void*>(2U, 0U)), 0x1ULL, false, 0x0U, "wcrtomb[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcrtomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<wchar_t>(1U, 0U), arena.LayerArg<void*>(2U, 2U)), 0x1ULL, false, 0x0U, "wcrtomb[calib_scratch_zero_len]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcrtomb_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 0U)), 0x0ULL, false, 0x0U, "wcrtomb_s[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcrtomb_s(arena.LayerArg<std::size_t*>(0U, 29U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U), arena.LayerArg<void*>(4U, 29U)), 0x0ULL, false, 0x0U, "wcrtomb_s[calib_typed_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcschr(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t>(1U, 0U)), { 0x7FF7C292490EULL, 0xACF4F2ULL }, "wcschr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcschr(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<wchar_t>(1U, 0U)), { 0x7FF7C2924A7EULL, 0xACF642ULL }, "wcschr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscmp(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), 0x0ULL, false, 0x0U, "wcscmp[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscmp(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "wcscmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscoll(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), 0x0ULL, false, 0x0U, "wcscoll[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "wcscoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscspn(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), 0x0ULL, false, 0x0U, "wcscspn[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcscspn(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x0ULL, false, 0x0U, "wcscspn[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsftime(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<const std::tm*>(3U, 29U)), 0x13ULL, false, 0x0U, "wcsftime[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsftime(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 40U), arena.LayerArg<const wchar_t*>(2U, 22U), arena.LayerArg<const std::tm*>(3U, 26U)), 0x0ULL, false, 0x0U, "wcsftime[opt_null_out]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcslen(arena.LayerArg<const wchar_t*>(0U, 43U)), 0x13ULL, false, 0x0U, "wcslen[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcslen(arena.LayerArg<const wchar_t*>(0U, 7U)), 0x3ULL, false, 0x0U, "wcslen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncat_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wcsncat_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncat_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "wcsncat_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncmp(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 10U)), 0x0ULL, false, 0x0U, "wcsncmp[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncmp(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "wcsncmp[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncpy(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "wcsncpy[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncpy(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "wcsncpy[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncpy_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wcsncpy_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsncpy_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 27U), arena.LayerArg<const wchar_t*>(2U, 43U), arena.LayerArg<std::size_t>(3U, 27U)), 0x0ULL, false, 0x0U, "wcsncpy_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsnlen(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<std::size_t>(1U, 10U)), 0x3ULL, false, 0x0U, "wcsnlen[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsnlen(arena.LayerArg<const wchar_t*>(0U, 5U), arena.LayerArg<std::size_t>(1U, 0U)), 0x0ULL, false, 0x0U, "wcsnlen[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcspbrk(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), { 0x7FF7C2924908ULL, 0xACF4ECULL }, "wcspbrk[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcspbrk(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), { 0x7FF7C2924A58ULL, 0xACF61CULL }, "wcspbrk[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcsrchr(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t>(1U, 0U)), { 0x7FF7C292490EULL, 0xACF4F2ULL }, "wcsrchr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcsrchr(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<wchar_t>(1U, 0U)), { 0x7FF7C2924A7EULL, 0xACF642ULL }, "wcsrchr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsspn(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), 0x13ULL, false, 0x0U, "wcsspn[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsspn(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), 0x3ULL, false, 0x0U, "wcsspn[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcsstr(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<const wchar_t*>(1U, 7U)), { 0x7FF7C2924908ULL, 0xACF4ECULL }, "wcsstr[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOneOf(API::Invokewcsstr(arena.LayerArg<const wchar_t*>(0U, 43U), arena.LayerArg<const wchar_t*>(1U, 43U)), { 0x7FF7C2924A58ULL, 0xACF61CULL }, "wcsstr[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoimax(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstoimax[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoimax(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstoimax[calib_sample_str]");
}

TEST(FuncMulti_UcrtBase_Part2, Group_09)
{
    TypedSlotArena arena;
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstol(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstol[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstol(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstol[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstoll[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoll(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstoll[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstombs(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U)), 0x3ULL, false, 0x0U, "wcstombs[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstombs(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 5U), arena.LayerArg<std::size_t>(2U, 0U)), 0x0ULL, false, 0x0U, "wcstombs[calib_empty_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstombs_s(arena.LayerArg<std::size_t*>(0U, 0U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<const wchar_t*>(3U, 7U), arena.LayerArg<std::size_t>(4U, 0U)), 0x0ULL, false, 0x0U, "wcstombs_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstombs_s(arena.LayerArg<std::size_t*>(0U, 2U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<const wchar_t*>(3U, 43U), arena.LayerArg<std::size_t>(4U, 27U)), 0x0ULL, false, 0x0U, "wcstombs_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoul(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstoul[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoul(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstoul[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoull(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstoull[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoull(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstoull[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoumax(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 10U)), 0x1BULL, false, 0x0U, "wcstoumax[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcstoumax(arena.LayerArg<const wchar_t*>(0U, 7U), arena.LayerArg<wchar_t**>(1U, 2U), arena.LayerArg<std::int32_t>(2U, 0U)), 0x7BULL, false, 0x0U, "wcstoumax[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsxfrm(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U)), 0x3ULL, false, 0x0U, "wcsxfrm[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewcsxfrm(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<const wchar_t*>(1U, 7U), arena.LayerArg<std::size_t>(2U, 0U)), 0x3ULL, false, 0x0U, "wcsxfrm[calib_sample_str]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctob(arena.LayerArg<std::uint16_t>(0U, 25U)), 0xFFFFFFFFULL, false, 0x0U, "wctob[alt_flags_invalid]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctob(arena.LayerArg<std::uint16_t>(0U, 0U)), 0x0ULL, false, 0x0U, "wctob[calib_null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctomb(arena.LayerArg<char*>(0U, 2U), arena.LayerArg<wchar_t>(1U, 26U)), 0x1ULL, false, 0x0U, "wctomb[alt_flags_1]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctomb(arena.LayerArg<char*>(0U, 0U), arena.LayerArg<wchar_t>(1U, 0U)), 0x0ULL, false, 0x0U, "wctomb[null_zero]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctomb_s(arena.LayerArg<std::int32_t*>(0U, 3U), arena.LayerArg<char*>(1U, 0U), arena.LayerArg<std::size_t>(2U, 0U), arena.LayerArg<wchar_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wctomb_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctomb_s(arena.LayerArg<std::int32_t*>(0U, 28U), arena.LayerArg<char*>(1U, 2U), arena.LayerArg<std::size_t>(2U, 27U), arena.LayerArg<wchar_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wctomb_s[sized_scratch_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctrans(arena.LayerArg<const char*>(0U, 4U)), 0x0ULL, false, 0x0U, "wctrans[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctrans(arena.LayerArg<const char*>(0U, 6U)), 0x0ULL, false, 0x0U, "wctrans[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctype(arena.LayerArg<const char*>(0U, 4U)), 0x0ULL, false, 0x0U, "wctype[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewctype(arena.LayerArg<const char*>(0U, 6U)), 0x0ULL, false, 0x0U, "wctype[calib_UcrtPure]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewmemcpy_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wmemcpy_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewmemcpy_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wmemcpy_s[invalid_handle_scratch]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewmemmove_s(arena.LayerArg<wchar_t*>(0U, 0U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 7U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wmemmove_s[size_query_zero_buf]");
    arena.PrepareCall();
    ExpectCalibratedOutcome(API::Invokewmemmove_s(arena.LayerArg<wchar_t*>(0U, 2U), arena.LayerArg<std::size_t>(1U, 0U), arena.LayerArg<const wchar_t*>(2U, 5U), arena.LayerArg<std::size_t>(3U, 0U)), 0x0ULL, false, 0x0U, "wmemmove_s[invalid_handle_scratch]");
}

