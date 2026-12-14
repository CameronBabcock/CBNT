/// @file Func_Cap3_UcrtBase.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `ucrtbase.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/UcrtBaseExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <locale.h>
#include <memory>
#include <type_traits>

namespace
{
namespace API = CbNt::Layers::UcrtBase;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_UcrtBase, Group_01)
{
    RaiiBank bank;
    // ucrtbase!_IsExceptionObjectToBeDestroyed
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_IsExceptionObjectToBeDestroyed(bank.SizedStruct<void*>(0U, 256U)), 0x1ULL, false, 0x0U, "_IsExceptionObjectToBeDestroyed[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_IsExceptionObjectToBeDestroyed(bank.SizedStruct<void*>(0U, 32U)), 0x1ULL, false, 0x0U, "_IsExceptionObjectToBeDestroyed[calib_typed_sized32]");
    // ucrtbase!_Strftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_Strftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi), bank.SizedStruct<const std::tm*>(3U, 256U), bank.Scratch<void*>(4U)), 0x13ULL, false, 0x0U, "_Strftime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_Strftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromPtr<const char*>(kNonexistentAnsi), FromBits<const std::tm*>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "_Strftime[opt_null_out]");
    // ucrtbase!_Wcsftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_Wcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const std::tm*>(3U, 256U), bank.Scratch<void*>(4U)), 0x13ULL, false, 0x0U, "_Wcsftime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_Wcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<const std::tm*>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "_Wcsftime[opt_null_out]");
    // ucrtbase!__CxxDetectRethrow
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_CxxDetectRethrow(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "__CxxDetectRethrow[null_zero]");
    // ucrtbase!__DestructExceptionObject
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_DestructExceptionObject(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(1ULL)), 0x0ULL, false, 0x0U, "__DestructExceptionObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_DestructExceptionObject(bank.Scratch<void*>(0U), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x0U, "__DestructExceptionObject[invalid_handle_scratch]");
    // ucrtbase!__NLG_Dispatch2
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_NLG_Dispatch2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "__NLG_Dispatch2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_NLG_Dispatch2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "__NLG_Dispatch2[invalid_handle_scratch]");
#else
    { const auto missing = API::Resolve_NLG_Dispatch2(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ucrtbase!__NLG_Return2
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_NLG_Return2(), 0x0ULL, false, 0x0U, "__NLG_Return2[zero_arg_idempotent]");
#else
    { const auto missing = API::Resolve_NLG_Return2(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ucrtbase!__RTCastToVoid
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_RTCastToVoid(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "__RTCastToVoid[null_zero]");
    // ucrtbase!__initialize_lconv_for_unsigned_char
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_initialize_lconv_for_unsigned_char(), 0x0ULL, false, 0x0U, "__initialize_lconv_for_unsigned_char[zero_arg_idempotent]");
    // ucrtbase!__intrinsic_setjmp
    alignas(16) std::array<std::uint8_t, 256U> jb1{};
    alignas(16) std::array<std::uint8_t, 256U> jb2{};
    ExpectValEq(API::Invoke_intrinsic_setjmp(jb1.data(), nullptr), 0ULL, "__intrinsic_setjmp[jb1]");
    ExpectValEq(API::Invoke_intrinsic_setjmp(jb2.data(), nullptr), 0ULL, "__intrinsic_setjmp[jb2]");
    // ucrtbase!__intrinsic_setjmpex
#if defined(_M_X64)
    alignas(16) std::array<std::uint8_t, 256U> jbEx1{};
    alignas(16) std::array<std::uint8_t, 256U> jbEx2{};
    ExpectValEq(API::Invoke_intrinsic_setjmpex(jbEx1.data(), nullptr), 0ULL, "__intrinsic_setjmpex[jb1]");
    ExpectValEq(API::Invoke_intrinsic_setjmpex(jbEx2.data(), nullptr), 0ULL, "__intrinsic_setjmpex[jb2]");
#else
    { const auto missing = API::Resolve_intrinsic_setjmpex(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // ucrtbase!__setusermatherr
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_setusermatherr(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "__setusermatherr[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_setusermatherr(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "__setusermatherr[null_zero]");
    // ucrtbase!__strncnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncnt(FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "__strncnt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncnt(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "__strncnt[calib_typed_alpha_cap256]");
    // ucrtbase!__unDName
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unDName(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "__unDName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unDName(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "__unDName[null_zero]");
    // ucrtbase!__unDNameEx
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unDNameEx(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "__unDNameEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unDNameEx(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "__unDNameEx[null_zero]");
    // ucrtbase!__wcsncnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncnt(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "__wcsncnt[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncnt(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "__wcsncnt[calib_typed_alpha_cap256]");
    // ucrtbase!_abs64
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_abs64(FromBits<std::int64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x2AULL, false, 0x0U, "_abs64[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_abs64(FromBits<std::int64_t>(static_cast<std::uint64_t>('A'))), 0x41ULL, false, 0x0U, "_abs64[calib_scalar_ch_a]");
    // ucrtbase!_byteswap_uint64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_byteswap_uint64(FromBits<std::uint64_t>(0x0123456789ABCDEFULL)), { 0xEFCDAB8967452301ULL, 0x0ULL }, "_byteswap_uint64[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_byteswap_uint64(FromBits<std::uint64_t>(0ULL)), 0x0ULL, false, 0x0U, "_byteswap_uint64[calib_null_zero]");
    // ucrtbase!_byteswap_ulong
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_byteswap_ulong(FromBits<std::uint32_t>(0x0123456789ABCDEFULL)), 0xEFCDAB89ULL, false, 0x0U, "_byteswap_ulong[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_byteswap_ulong(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "_byteswap_ulong[calib_null_zero]");
    // ucrtbase!_byteswap_ushort
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_byteswap_ushort(FromBits<std::uint16_t>(0x0123456789ABCDEFULL)), 0xEFCDULL, false, 0x0U, "_byteswap_ushort[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_byteswap_ushort(FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "_byteswap_ushort[calib_null_zero]");
    // ucrtbase!_d_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_d_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_d_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_d_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_d_int[alt_flags_invalid]");
    // ucrtbase!_dscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_dscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_dscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_dscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_dscale[alt_flags_invalid]");
    // ucrtbase!_fd_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fd_int(bank.Scratch<float*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_fd_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fd_int(bank.Scratch<float*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_fd_int[alt_flags_invalid]");
    // ucrtbase!_fdscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fdscale(bank.Scratch<float*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_fdscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fdscale(bank.Scratch<float*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_fdscale[alt_flags_invalid]");
    // ucrtbase!_fpieee_flt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fpieee_flt(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_fpieee_flt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fpieee_flt(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_fpieee_flt[invalid_handle_scratch]");
}

TEST(Func_Cap3_UcrtBase, Group_02)
{
    RaiiBank bank;
    // ucrtbase!_fread_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fread_nolock(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_fread_nolock[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fread_nolock(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_fread_nolock[invalid_handle_scratch]");
    // ucrtbase!_fread_nolock_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fread_nolock_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::size_t>(16ULL), FromBits<std::size_t>(16ULL), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "_fread_nolock_s[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fread_nolock_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "_fread_nolock_s[invalid_handle_scratch]");
    // ucrtbase!_fseek_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fseek_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "_fseek_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fseek_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_fseek_nolock[alt_flags_invalid]");
    // ucrtbase!_fseeki64_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fseeki64_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int64_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "_fseeki64_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fseeki64_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_fseeki64_nolock[alt_flags_invalid]");
    // ucrtbase!_fwrite_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fwrite_nolock(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x5U, "_fwrite_nolock[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_fwrite_nolock(bank.Scratch<const void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_fwrite_nolock[invalid_handle_scratch]");
    // ucrtbase!_get_stream_buffer_pointers
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_get_stream_buffer_pointers(bank.Scratch<FILE*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "_get_stream_buffer_pointers[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_get_stream_buffer_pointers(FromBits<FILE*>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "_get_stream_buffer_pointers[arg0_one]");
    // ucrtbase!_get_tzname
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_get_tzname(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_get_tzname[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_get_tzname(bank.OutLen<std::size_t*>(0U, kScratchBytes), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_get_tzname[sized_scratch_buf]");
    // ucrtbase!_getdiskfree
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getdiskfree(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x3ULL, false, 0x3U, "_getdiskfree[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getdiskfree(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "_getdiskfree[invalid_handle_scratch]");
    // ucrtbase!_getdllprocaddr
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getdllprocaddr(InvalidHandle<std::intptr_t>(), FromBits<char*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x7EU, "_getdllprocaddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getdllprocaddr(InvalidHandle<std::intptr_t>(), bank.Scratch<char*>(1U), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "_getdllprocaddr[invalid_handle_scratch]");
    // ucrtbase!_getws
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getws(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "_getws[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_getws(FromBits<wchar_t*>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_getws[arg0_max]");
    // ucrtbase!_gmtime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_gmtime32_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int32_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_gmtime32_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_gmtime32_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "_gmtime32_s[invalid_handle_scratch]");
    // ucrtbase!_gmtime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_gmtime64_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int64_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_gmtime64_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_gmtime64_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int64_t*>(1U)), 0x0ULL, false, 0x0U, "_gmtime64_s[invalid_handle_scratch]");
    // ucrtbase!_isatty
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_isatty(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_isatty[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_isatty(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "_isatty[calib_char_digit_7]");
    // ucrtbase!_ismbslead
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ismbslead(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_ismbslead[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ismbslead(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_ismbslead[calib_scratch_zero_len]");
    // ucrtbase!_ismbstrail
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ismbstrail(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_ismbstrail[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ismbstrail(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_ismbstrail[calib_scratch_zero_len]");
    // ucrtbase!_j0
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_j0(1.0), 0x3FE87C7FDBD7B8EFULL, false, 0x0U, "_j0[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_j0(0.5), 0x3FEE07F1D54C3F34ULL, false, 0x0U, "_j0[calib_fp_half]");
    // ucrtbase!_j1
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_j1(1.0), 0x3FDC29C9EE970C6DULL, false, 0x0U, "_j1[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_j1(0.5), 0x3FCF02A71F4870D6ULL, false, 0x0U, "_j1[calib_fp_half]");
    // ucrtbase!_ld_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ld_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_ld_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ld_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_ld_int[alt_flags_invalid]");
    // ucrtbase!_ldscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ldscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_ldscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ldscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_ldscale[alt_flags_invalid]");
    // ucrtbase!_loaddll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_loaddll(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x57U, "_loaddll[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_loaddll(FromBits<char*>(0ULL)), 0x0ULL, false, 0x57U, "_loaddll[null_zero]");
    // ucrtbase!_localtime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_localtime32_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int32_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_localtime32_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_localtime32_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "_localtime32_s[invalid_handle_scratch]");
    // ucrtbase!_localtime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_localtime64_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int64_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_localtime64_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_localtime64_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int64_t*>(1U)), 0x0ULL, false, 0x0U, "_localtime64_s[invalid_handle_scratch]");
    // ucrtbase!_lrotl
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_lrotl(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x2ULL, false, 0x0U, "_lrotl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_lrotl(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_lrotl[null_zero]");
    // ucrtbase!_lrotr
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_lrotr(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x80000000ULL, false, 0x0U, "_lrotr[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_lrotr(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_lrotr[null_zero]");
    // ucrtbase!_makepath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_makepath(bank.Scratch<char*>(0U), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_makepath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_makepath(bank.Scratch<char*>(0U), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "_makepath[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_UcrtBase, Group_03)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_mbccpy
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbccpy(bank.Scratch<std::uint8_t*>(0U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_mbccpy[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbccpy(bank.Scratch<std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbccpy[calib_scratch_zero_len]");
    // ucrtbase!_mbclen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbclen(bank.SizedStruct<const std::uint8_t*>(0U, 256U)), 0x1ULL, false, 0x0U, "_mbclen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbclen(bank.Scratch<const std::uint8_t*>(0U)), 0x1ULL, false, 0x0U, "_mbclen[calib_scratch_zero_len]");
    // ucrtbase!_mblen_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mblen_l(FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mblen_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mblen_l(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mblen_l[calib_sample_str]");
    // ucrtbase!_mbsbtype
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsbtype(bank.SizedStruct<const std::uint8_t*>(0U, 256U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsbtype[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsbtype(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsbtype[calib_scratch_zero_len]");
    // ucrtbase!_mbscmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_mbscmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbscmp[calib_typed_scratch]");
    // ucrtbase!_mbscoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_mbscoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbscoll[calib_scratch_zero_len]");
    // ucrtbase!_mbscspn
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscspn(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_mbscspn[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbscspn(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbscspn[calib_typed_scratch]");
    // ucrtbase!_mbsicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_mbsicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbsicmp[calib_typed_scratch]");
    // ucrtbase!_mbsicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsicoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_mbsicoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsicoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbsicoll[calib_scratch_zero_len]");
    // ucrtbase!_mbslen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslen(FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "_mbslen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslen(bank.Scratch<const std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "_mbslen[calib_typed_scratch]");
    // ucrtbase!_mbslwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslwr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbslwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslwr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_mbslwr_s[opt_null_out]");
    // ucrtbase!_mbslwr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslwr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), locale.get()), 0x0ULL, false, 0x0U, "_mbslwr_s_l[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbslwr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbslwr_s_l[opt_null_out]");
    // ucrtbase!_mbsnbcat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcat_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnbcat_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcat_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbcat_s[calib_null_zero]");
    // ucrtbase!_mbsnbcmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_mbsnbcmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbcmp[calib_typed_scratch]");
    // ucrtbase!_mbsnbcmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcmp_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnbcmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnbcmp_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnbcnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcnt(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_mbsnbcnt[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcnt(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbcnt[calib_typed_scratch]");
    // ucrtbase!_mbsnbcnt_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcnt_l(bank.SizedStruct<const std::uint8_t*>(0U, 256U), FromBits<std::size_t>(kScratchBytes), locale.get()), 0x0ULL, false, 0x0U, "_mbsnbcnt_l[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcnt_l(FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnbcnt_l[calib_null_zero]");
    // ucrtbase!_mbsnbcoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnbcoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcoll(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbcoll[calib_null_zero]");
    // ucrtbase!_mbsnbcoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcoll_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnbcoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnbcoll_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnbcpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnbcpy_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbcpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbcpy_s[calib_null_zero]");
    // ucrtbase!_mbsnbicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_mbsnbicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbicmp[calib_typed_scratch]");
    // ucrtbase!_mbsnbicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicmp_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnbicmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnbicmp_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnbicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnbicoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicoll(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnbicoll[calib_null_zero]");
    // ucrtbase!_mbsnbicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicoll_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnbicoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbicoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnbicoll_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnbset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnbset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnbset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_mbsnbset_s[opt_null_out]");
}

TEST(Func_Cap3_UcrtBase, Group_04)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_mbsncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncat_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsncat_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncat_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsncat_s[calib_null_zero]");
    // ucrtbase!_mbsnccnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnccnt(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_mbsnccnt[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnccnt(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnccnt[calib_typed_scratch]");
    // ucrtbase!_mbsnccnt_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnccnt_l(bank.SizedStruct<const std::uint8_t*>(0U, 256U), FromBits<std::size_t>(kScratchBytes), locale.get()), 0x0ULL, false, 0x0U, "_mbsnccnt_l[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnccnt_l(FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnccnt_l[calib_null_zero]");
    // ucrtbase!_mbsncmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_mbsncmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsncmp[calib_typed_scratch]");
    // ucrtbase!_mbsncmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncmp_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsncmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsncmp_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsncoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncoll(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsncoll[calib_null_zero]");
    // ucrtbase!_mbsncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncoll_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsncoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsncoll_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsncpy_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsncpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsncpy_s[calib_null_zero]");
    // ucrtbase!_mbsnextc
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnextc(bank.SizedStruct<const std::uint8_t*>(0U, 256U)), 0x0ULL, false, 0x0U, "_mbsnextc[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnextc(bank.Scratch<const std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "_mbsnextc[calib_scratch_zero_len]");
    // ucrtbase!_mbsnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_mbsnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnicmp[calib_typed_scratch]");
    // ucrtbase!_mbsnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicmp_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnicmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnicmp_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicoll(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnicoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicoll(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnicoll[calib_null_zero]");
    // ucrtbase!_mbsnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicoll_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbsnicoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnicoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsnicoll_l[calib_scratch_zero_len]");
    // ucrtbase!_mbsnlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnlen(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_mbsnlen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnlen(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsnlen[calib_typed_scratch]");
    // ucrtbase!_mbsnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsnset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_mbsnset_s[opt_null_out]");
    // ucrtbase!_mbspbrk
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbspbrk(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_mbspbrk[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbspbrk(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbspbrk[calib_scratch_zero_len]");
    // ucrtbase!_mbsset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbsset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "_mbsset_s[opt_null_out]");
    // ucrtbase!_mbsspn
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsspn(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "_mbsspn[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsspn(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbsspn[calib_typed_scratch]");
    // ucrtbase!_mbsspnp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsspnp(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_mbsspnp[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsspnp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_mbsspnp[calib_scratch_zero_len]");
    // ucrtbase!_mbstowcs_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstowcs_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "_mbstowcs_l[calib_sample_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstowcs_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "_mbstowcs_l[calib_scratch_zero_len]");
    // ucrtbase!_mbstrlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstrlen(FromPtr<const char*>(kAlphaAnsi)), 0x13ULL, false, 0x0U, "_mbstrlen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstrlen(FromPtr<const char*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "_mbstrlen[calib_sample_str]");
    // ucrtbase!_mbstrnlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstrnlen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(kScratchBytes)), 0x13ULL, false, 0x0U, "_mbstrnlen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbstrnlen(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_mbstrnlen[calib_sample_str]");
    // ucrtbase!_mbsupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsupr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_mbsupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsupr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_mbsupr_s[opt_null_out]");
    // ucrtbase!_mbsupr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsupr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), locale.get()), 0x0ULL, false, 0x0U, "_mbsupr_s_l[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbsupr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(16ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbsupr_s_l[opt_null_out]");
    // ucrtbase!_mbtowc_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbtowc_l(FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_mbtowc_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_mbtowc_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_mbtowc_l[calib_sample_str]");
}

TEST(Func_Cap3_UcrtBase, Group_05)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_memccpy
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memccpy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_memccpy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memccpy(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_memccpy[calib_scratch_zero_len]");
    // ucrtbase!_memicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memicmp(FromPtr<const void*>(kSampleAnsi), FromPtr<const void*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_memicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memicmp(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_memicmp[calib_null_zero]");
    // ucrtbase!_memicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memicmp_l(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_memicmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_memicmp_l(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_memicmp_l[calib_scratch_zero_len]");
    // ucrtbase!_o__Strftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_Strftime(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<const std::tm*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_o__Strftime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_Strftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::tm*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "_o__Strftime[invalid_handle_scratch]");
    // ucrtbase!_o__Wcsftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_Wcsftime(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const std::tm*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_o__Wcsftime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_Wcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::tm*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "_o__Wcsftime[invalid_handle_scratch]");
    // ucrtbase!_o__ctime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ctime32_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::int32_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "_o__ctime32_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ctime32_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::int32_t*>(2U)), 0x16ULL, false, 0x0U, "_o__ctime32_s[invalid_handle_scratch]");
    // ucrtbase!_o__ctime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ctime64_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::int64_t*>(2U, 256U)), 0x0ULL, false, 0x0U, "_o__ctime64_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ctime64_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::int64_t*>(2U)), 0x16ULL, false, 0x0U, "_o__ctime64_s[invalid_handle_scratch]");
    // ucrtbase!_o__d_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_d_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__d_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_d_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__d_int[alt_flags_invalid]");
    // ucrtbase!_o__dscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_dscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__dscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_dscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__dscale[alt_flags_invalid]");
    // ucrtbase!_o__fd_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fd_int(bank.Scratch<float*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__fd_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fd_int(bank.Scratch<float*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__fd_int[alt_flags_invalid]");
    // ucrtbase!_o__fdscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fdscale(bank.Scratch<float*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__fdscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fdscale(bank.Scratch<float*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__fdscale[alt_flags_invalid]");
    // ucrtbase!_o__fileno
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fileno(bank.Scratch<FILE*>(0U)), 0x0ULL, false, 0x0U, "_o__fileno[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fileno(FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fileno[null_zero]");
    // ucrtbase!_o__fread_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_nolock(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_o__fread_nolock[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_nolock(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_o__fread_nolock[invalid_handle_scratch]");
    // ucrtbase!_o__fread_nolock_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_nolock_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "_o__fread_nolock_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_nolock_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "_o__fread_nolock_s[invalid_handle_scratch]");
    // ucrtbase!_o__fseek_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseek_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseek_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseek_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseek_nolock[alt_flags_invalid]");
    // ucrtbase!_o__fseeki64
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseeki64(bank.Scratch<FILE*>(0U), FromBits<std::int64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseeki64[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseeki64(FromBits<FILE*>(0ULL), FromBits<std::int64_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseeki64[null_zero]");
    // ucrtbase!_o__fseeki64_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseeki64_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int64_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseeki64_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseeki64_nolock(bank.Scratch<FILE*>(0U), FromBits<std::int64_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fseeki64_nolock[alt_flags_invalid]");
    // ucrtbase!_o__fstat32
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat32(InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat32[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat32(InvalidHandle<std::int32_t>(), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat32[invalid_handle_scratch]");
    // ucrtbase!_o__fstat32i64
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat32i64(InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat32i64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat32i64(InvalidHandle<std::int32_t>(), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat32i64[invalid_handle_scratch]");
    // ucrtbase!_o__fstat64
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat64(InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat64[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat64(InvalidHandle<std::int32_t>(), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat64[invalid_handle_scratch]");
    // ucrtbase!_o__fstat64i32
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat64i32(InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat64i32[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fstat64i32(InvalidHandle<std::int32_t>(), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__fstat64i32[invalid_handle_scratch]");
    // ucrtbase!_o__ftime32
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime32(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "_o__ftime32[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime32(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_o__ftime32[null_zero]");
    // ucrtbase!_o__ftime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime32_s(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "_o__ftime32_s[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime32_s(FromBits<void*>(0ULL)), 0x16ULL, false, 0x0U, "_o__ftime32_s[calib_null_zero]");
    // ucrtbase!_o__ftime64
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime64(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "_o__ftime64[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime64(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_o__ftime64[null_zero]");
    // ucrtbase!_o__ftime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime64_s(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "_o__ftime64_s[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ftime64_s(FromBits<void*>(0ULL)), 0x16ULL, false, 0x0U, "_o__ftime64_s[calib_null_zero]");
}

TEST(Func_Cap3_UcrtBase, Group_06)
{
    RaiiBank bank;
    // ucrtbase!_o__fullpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fullpath(bank.Scratch<char*>(0U), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_o__fullpath[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fullpath(bank.Scratch<char*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__fullpath[invalid_handle_scratch]");
    // ucrtbase!_o__fwrite_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fwrite_nolock(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x5U, "_o__fwrite_nolock[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fwrite_nolock(bank.Scratch<const void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_o__fwrite_nolock[invalid_handle_scratch]");
    // ucrtbase!_o__get_daylight
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_daylight(bank.Scratch<std::int32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_daylight[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_daylight(FromBits<std::int32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_daylight[null_zero]");
    // ucrtbase!_o__get_doserrno
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_doserrno(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_doserrno[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_doserrno(FromBits<std::uint32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_doserrno[null_zero]");
    // ucrtbase!_o__get_dstbias
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_dstbias(bank.Scratch<std::int32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_dstbias[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_dstbias(FromBits<std::int32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_dstbias[null_zero]");
    // ucrtbase!_o__get_errno
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_errno(bank.Scratch<std::int32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_errno[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_errno(FromBits<std::int32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_errno[null_zero]");
    // ucrtbase!_o__get_fmode
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_fmode(bank.Scratch<std::int32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_fmode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_fmode(FromBits<std::int32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_fmode[null_zero]");
    // ucrtbase!_o__get_stream_buffer_pointers
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_stream_buffer_pointers(bank.Scratch<FILE*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "_o__get_stream_buffer_pointers[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_stream_buffer_pointers(FromBits<FILE*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_stream_buffer_pointers[null_zero]");
    // ucrtbase!_o__get_timezone
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_timezone(bank.Scratch<std::int32_t*>(0U)), 0x0ULL, false, 0x0U, "_o__get_timezone[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_timezone(FromBits<std::int32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_timezone[null_zero]");
    // ucrtbase!_o__get_tzname
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_tzname(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__get_tzname[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_get_tzname(bank.OutLen<std::size_t*>(0U, 0ULL), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__get_tzname[invalid_handle_scratch]");
    // ucrtbase!_o__getc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getc_nolock(bank.Scratch<FILE*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "_o__getc_nolock[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getc_nolock(FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__getc_nolock[null_zero]");
    // ucrtbase!_o__getdcwd
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdcwd(FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__getdcwd[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdcwd(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__getdcwd[invalid_handle_scratch]");
    // ucrtbase!_o__getdiskfree
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdiskfree(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x3ULL, false, 0x3U, "_o__getdiskfree[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdiskfree(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "_o__getdiskfree[invalid_handle_scratch]");
    // ucrtbase!_o__getdllprocaddr
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdllprocaddr(InvalidHandle<std::intptr_t>(), FromBits<char*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x7EU, "_o__getdllprocaddr[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getdllprocaddr(InvalidHandle<std::intptr_t>(), bank.Scratch<char*>(1U), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__getdllprocaddr[invalid_handle_scratch]");
    // ucrtbase!_o__getws
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getws(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "_o__getws[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getws(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__getws[null_zero]");
    // ucrtbase!_o__gmtime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gmtime32_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int32_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__gmtime32_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gmtime32_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "_o__gmtime32_s[invalid_handle_scratch]");
    // ucrtbase!_o__gmtime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gmtime64_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int64_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__gmtime64_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gmtime64_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int64_t*>(1U)), 0x0ULL, false, 0x0U, "_o__gmtime64_s[invalid_handle_scratch]");
    // ucrtbase!_o__isatty
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_isatty(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "_o__isatty[calib_char_alpha_A]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_isatty(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "_o__isatty[calib_char_digit_7]");
    // ucrtbase!_o__ismbslead
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ismbslead(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__ismbslead[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ismbslead(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__ismbslead[calib_null_zero]");
    // ucrtbase!_o__ismbstrail
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ismbstrail(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__ismbstrail[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ismbstrail(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__ismbstrail[calib_null_zero]");
    // ucrtbase!_o__j0
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_j0(1.0), 0x3FE87C7FDBD7B8EFULL, false, 0x0U, "_o__j0[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_j0(0.5), 0x3FEE07F1D54C3F34ULL, false, 0x0U, "_o__j0[calib_fp_half]");
    // ucrtbase!_o__j1
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_j1(1.0), 0x3FDC29C9EE970C6DULL, false, 0x0U, "_o__j1[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_j1(0.5), 0x3FCF02A71F4870D6ULL, false, 0x0U, "_o__j1[calib_fp_half]");
    // ucrtbase!_o__ld_int
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ld_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__ld_int[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ld_int(bank.Scratch<double*>(0U), FromBits<std::int16_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__ld_int[alt_flags_invalid]");
    // ucrtbase!_o__ldscale
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ldscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_o__ldscale[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ldscale(bank.Scratch<double*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o__ldscale[alt_flags_invalid]");
    // ucrtbase!_o__loaddll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_loaddll(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x57U, "_o__loaddll[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_loaddll(FromBits<char*>(0ULL)), 0x0ULL, false, 0x57U, "_o__loaddll[null_zero]");
}

TEST(Func_Cap3_UcrtBase, Group_07)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__localtime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_localtime32_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int32_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__localtime32_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_localtime32_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "_o__localtime32_s[invalid_handle_scratch]");
    // ucrtbase!_o__localtime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_localtime64_s(bank.Scratch<std::tm*>(0U), bank.SizedStruct<const std::int64_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__localtime64_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_localtime64_s(bank.Scratch<std::tm*>(0U), bank.Scratch<const std::int64_t*>(1U)), 0x0ULL, false, 0x0U, "_o__localtime64_s[invalid_handle_scratch]");
    // ucrtbase!_o__lseek
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_lseek(InvalidHandle<std::int32_t>(), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__lseek[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_lseek(InvalidHandle<std::int32_t>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__lseek[invalid_handle_scratch]");
    // ucrtbase!_o__lseeki64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_lseeki64(InvalidHandle<std::int32_t>(), FromBits<std::int64_t>(1ULL), FromBits<std::int32_t>(1ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__lseeki64[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_lseeki64(InvalidHandle<std::int32_t>(), FromBits<std::int64_t>(0ULL), FromBits<std::int32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__lseeki64[invalid_handle_scratch]");
    // ucrtbase!_o__makepath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_makepath(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "_o__makepath[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_makepath(bank.Scratch<char*>(0U), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "_o__makepath[calib_typed_alpha_cap256]");
    // ucrtbase!_o__makepath_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_makepath_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x16ULL, false, 0x0U, "_o__makepath_s[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_makepath_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x16ULL, false, 0x0U, "_o__makepath_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o__mbccpy
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy(bank.Scratch<std::uint8_t*>(0U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__mbccpy[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy(FromBits<std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbccpy[calib_null_zero]");
    // ucrtbase!_o__mbccpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<std::int32_t*>(2U), bank.SizedStruct<const std::uint8_t*>(3U, 256U)), 0x0ULL, false, 0x0U, "_o__mbccpy_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbccpy_s[calib_null_zero]");
    // ucrtbase!_o__mbccpy_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__mbccpy_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbccpy_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<std::int32_t*>(2U), bank.Scratch<const std::uint8_t*>(3U), locale.get()), 0x16ULL, false, 0x0U, "_o__mbccpy_s_l[calib_scratch_zero_len]");
    // ucrtbase!_o__mbclen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbclen(bank.SizedStruct<const std::uint8_t*>(0U, 256U)), 0x1ULL, false, 0x0U, "_o__mbclen[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbclen(bank.Scratch<const std::uint8_t*>(0U)), 0x1ULL, false, 0x0U, "_o__mbclen[calib_scratch_zero_len]");
    // ucrtbase!_o__mblen_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mblen_l(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mblen_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mblen_l(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mblen_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsbtype
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsbtype(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsbtype[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsbtype(bank.SizedStruct<const std::uint8_t*>(0U, 32U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsbtype[calib_typed_sized32]");
    // ucrtbase!_o__mbscat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscat_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbscat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscat_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U)), 0x16ULL, false, 0x0U, "_o__mbscat_s[calib_typed_scratch]");
    // ucrtbase!_o__mbscat_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscat_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__mbscat_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscat_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), locale.get()), 0x16ULL, false, 0x0U, "_o__mbscat_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbscmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o__mbscmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbscmp[calib_typed_scratch]");
    // ucrtbase!_o__mbscoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbscoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "_o__mbscoll[calib_typed_sized32]");
    // ucrtbase!_o__mbscpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbscpy_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U)), 0x16ULL, false, 0x0U, "_o__mbscpy_s[calib_typed_scratch]");
    // ucrtbase!_o__mbscpy_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscpy_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__mbscpy_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscpy_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), locale.get()), 0x16ULL, false, 0x0U, "_o__mbscpy_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbscspn
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscspn(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o__mbscspn[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbscspn(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbscspn[calib_typed_scratch]");
    // ucrtbase!_o__mbsdec_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsdec_l(FromBits<const std::uint8_t*>(1ULL), FromBits<const std::uint8_t*>(1ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsdec_l[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsdec_l(FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsdec_l[null_zero]");
    // ucrtbase!_o__mbsicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o__mbsicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbsicmp[calib_typed_scratch]");
    // ucrtbase!_o__mbsicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsicoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbsicoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsicoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "_o__mbsicoll[calib_typed_sized32]");
    // ucrtbase!_o__mbslen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslen(FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "_o__mbslen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslen(bank.Scratch<const std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "_o__mbslen[calib_typed_scratch]");
    // ucrtbase!_o__mbslwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslwr_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbslwr_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslwr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbslwr_s[calib_typed_scratch]");
    // ucrtbase!_o__mbslwr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslwr_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbslwr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbslwr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbslwr_s_l[calib_typed_scratch]");
}

TEST(Func_Cap3_UcrtBase, Group_08)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__mbsnbcat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcat_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcat_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsnbcat_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbcat_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcat_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsnbcat_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcat_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsnbcat_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbcmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcmp[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbcmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcmp_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcmp_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcmp_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbcnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcnt(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_o__mbsnbcnt[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcnt(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcnt[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbcnt_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcnt_l(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcnt_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcnt_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcnt_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbcoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcoll[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbcoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcoll_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcoll_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbcoll_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbcpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbcpy_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsnbcpy_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbcpy_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcpy_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsnbcpy_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbcpy_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsnbcpy_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbicmp[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbicmp_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicmp_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbicmp_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbicoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbicoll[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbicoll_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbicoll_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnbicoll_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnbset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbset_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnbset_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsnbset_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsnbset_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbset_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsnbset_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnbset_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsnbset_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncat_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsncat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncat_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsncat_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsncat_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncat_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsncat_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncat_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsncat_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsnccnt
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnccnt(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_o__mbsnccnt[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnccnt(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnccnt[calib_typed_scratch]");
    // ucrtbase!_o__mbsnccnt_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnccnt_l(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnccnt_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnccnt_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnccnt_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsncmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__mbsncmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsncmp[calib_typed_scratch]");
    // ucrtbase!_o__mbsncmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsncmp_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncmp_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsncmp_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsncoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsncoll[calib_typed_sized32]");
    // ucrtbase!_o__mbsncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsncoll_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncoll_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsncoll_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncpy_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsncpy_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncpy_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsncpy_s[calib_typed_scratch]");
}

TEST(Func_Cap3_UcrtBase, Group_09)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__mbsncpy_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncpy_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsncpy_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsncpy_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsncpy_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsnextc
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnextc(bank.Scratch<const std::uint8_t*>(0U)), 0x0ULL, false, 0x0U, "_o__mbsnextc[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnextc(bank.SizedStruct<const std::uint8_t*>(0U, 32U)), 0x20ULL, false, 0x0U, "_o__mbsnextc[calib_typed_sized32]");
    // ucrtbase!_o__mbsnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicmp(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__mbsnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicmp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnicmp[calib_typed_scratch]");
    // ucrtbase!_o__mbsnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicmp_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnicmp_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicmp_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnicmp_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicoll(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnicoll[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicoll(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnicoll[calib_typed_sized32]");
    // ucrtbase!_o__mbsnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicoll_l(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnicoll_l[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnicoll_l(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbsnicoll_l[calib_typed_sized32]");
    // ucrtbase!_o__mbsnlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnlen(FromPtr<const std::uint8_t*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "_o__mbsnlen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnlen(bank.Scratch<const std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnlen[calib_typed_scratch]");
    // ucrtbase!_o__mbsnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnset_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsnset_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsnset_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsnset_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnset_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsnset_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsnset_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsnset_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbspbrk
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbspbrk(bank.SizedStruct<const std::uint8_t*>(0U, 256U), bank.SizedStruct<const std::uint8_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "_o__mbspbrk[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbspbrk(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbspbrk[calib_typed_scratch]");
    // ucrtbase!_o__mbsset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsset_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsset_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsset_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsset_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsset_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsset_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__mbsset_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsset_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsset_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbsspn
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsspn(FromPtr<const std::uint8_t*>(kSampleAnsi), FromPtr<const std::uint8_t*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "_o__mbsspn[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsspn(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbsspn[calib_typed_scratch]");
    // ucrtbase!_o__mbsspnp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsspnp(bank.Scratch<const std::uint8_t*>(0U), bank.Scratch<const std::uint8_t*>(1U)), 0x0ULL, false, 0x0U, "_o__mbsspnp[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsspnp(bank.SizedStruct<const std::uint8_t*>(0U, 32U), bank.SizedStruct<const std::uint8_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "_o__mbsspnp[calib_typed_sized32]");
    // ucrtbase!_o__mbstowcs_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "_o__mbstowcs_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "_o__mbstowcs_l[calib_typed_scratch]");
    // ucrtbase!_o__mbstowcs_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_s_l(FromBits<std::size_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__mbstowcs_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_s_l(bank.SizedStruct<std::size_t*>(0U, 256U), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbstowcs_s_l[calib_typed_alpha_cap256]");
    // ucrtbase!_o__mbstrlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstrlen(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_o__mbstrlen[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstrlen(FromPtr<const char*>(kAlphaAnsi)), 0x13ULL, false, 0x0U, "_o__mbstrlen[calib_typed_alpha_cap256]");
    // ucrtbase!_o__mbstrnlen
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbstrnlen(FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mbstrnlen[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstrnlen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbstrnlen[calib_typed_alpha_cap256]");
    // ucrtbase!_o__mbstrnlen_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstrnlen_l(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbstrnlen_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbstrnlen_l(FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mbstrnlen_l[null_zero]");
    // ucrtbase!_o__mbsupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsupr_s(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__mbsupr_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsupr_s(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mbsupr_s[calib_typed_scratch]");
    // ucrtbase!_o__mbsupr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsupr_s_l(FromBits<std::uint8_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__mbsupr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsupr_s_l(bank.Scratch<std::uint8_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__mbsupr_s_l[calib_typed_scratch]");
    // ucrtbase!_o__mbtowc_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbtowc_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbtowc_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbtowc_l(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__mbtowc_l[calib_typed_scratch]");
    // ucrtbase!_o__memicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_memicmp(FromPtr<const void*>(kSampleAnsi), FromPtr<const void*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__memicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_memicmp(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__memicmp[calib_null_zero]");
    // ucrtbase!_o__memicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_memicmp_l(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__memicmp_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_memicmp_l(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__memicmp_l[calib_scratch_zero_len]");
    // ucrtbase!_o__mkgmtime32
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mkgmtime32(bank.Scratch<std::tm*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "_o__mkgmtime32[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mkgmtime32(FromBits<std::tm*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__mkgmtime32[null_zero]");
}

TEST(Func_Cap3_UcrtBase, Group_10)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__mkgmtime64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mkgmtime64(bank.Scratch<std::tm*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mkgmtime64[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mkgmtime64(FromBits<std::tm*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mkgmtime64[null_zero]");
    // ucrtbase!_o__mktemp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktemp(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x0U, "_o__mktemp[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktemp(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "_o__mktemp[null_zero]");
    // ucrtbase!_o__mktemp_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktemp_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x16ULL, false, 0x0U, "_o__mktemp_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktemp_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__mktemp_s[invalid_handle_scratch]");
    // ucrtbase!_o__mktime32
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktime32(bank.Scratch<std::tm*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "_o__mktime32[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mktime32(FromBits<std::tm*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__mktime32[null_zero]");
    // ucrtbase!_o__mktime64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mktime64(bank.Scratch<std::tm*>(0U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mktime64[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mktime64(FromBits<std::tm*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o__mktime64[null_zero]");
    // ucrtbase!_o__open_osfhandle
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_open_osfhandle(InvalidHandle<std::intptr_t>(), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "_o__open_osfhandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_open_osfhandle(InvalidHandle<std::intptr_t>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "_o__open_osfhandle[invalid_handle_scratch]");
    // ucrtbase!_o__putc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_putc_nolock(FromBits<std::int32_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__putc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_putc_nolock(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__putc_nolock[alt_flags_invalid]");
    // ucrtbase!_o__putwc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_putwc_nolock(FromBits<wchar_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_o__putwc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_putwc_nolock(FromBits<wchar_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_o__putwc_nolock[alt_flags_invalid]");
    // ucrtbase!_o__read
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_read(InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__read[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_read(InvalidHandle<std::int32_t>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__read[invalid_handle_scratch]");
    // ucrtbase!_o__resetstkoflw
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_resetstkoflw(), 0x1ULL, false, 0x0U, "_o__resetstkoflw[zero_arg_idempotent]");
    // ucrtbase!_o__searchenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_searchenv(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "_o__searchenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_searchenv(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x0U, "_o__searchenv[invalid_handle_scratch]");
    // ucrtbase!_o__searchenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_searchenv_s(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__searchenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_searchenv_s(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__searchenv_s[invalid_handle_scratch]");
    // ucrtbase!_o__setsystime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_setsystime(bank.Scratch<std::tm*>(0U), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "_o__setsystime[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_setsystime(bank.Scratch<std::tm*>(0U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "_o__setsystime[invalid_handle_scratch]");
    // ucrtbase!_o__splitpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_splitpath(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "_o__splitpath[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_splitpath(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U)), 0x0ULL, false, 0x0U, "_o__splitpath[calib_typed_alpha_cap256]");
    // ucrtbase!_o__splitpath_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_splitpath_s(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__splitpath_s[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_splitpath_s(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<char*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<char*>(5U), FromBits<std::size_t>(0ULL), bank.Scratch<char*>(7U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__splitpath_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o__strcoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strcoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), nullptr), 0x0ULL, false, 0x0U, "_o__strcoll_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strcoll_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__strcoll_l[calib_null_zero]");
    // ucrtbase!_o__strdate_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strdate_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__strdate_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strdate_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__strdate_s[null_zero]");
    // ucrtbase!_o__strftime_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strftime_l(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<const std::tm*>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__strftime_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strftime_l(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const std::tm*>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__strftime_l[null_zero]");
    // ucrtbase!_o__stricmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricmp(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o__stricmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricmp(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_o__stricmp[calib_empty_str]");
    // ucrtbase!_o__stricmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricmp_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), nullptr), 0x0ULL, false, 0x0U, "_o__stricmp_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricmp_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__stricmp_l[calib_null_zero]");
    // ucrtbase!_o__stricoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricoll(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x7FFFFFFFULL, false, 0x0U, "_o__stricoll[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o__stricoll[calib_UcrtPure]");
    // ucrtbase!_o__stricoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), nullptr), 0x0ULL, false, 0x0U, "_o__stricoll_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_stricoll_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__stricoll_l[null_zero]");
    // ucrtbase!_o__strlwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strlwr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__strlwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strlwr_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__strlwr_s[calib_null_zero]");
    // ucrtbase!_o__strlwr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strlwr_s_l(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__strlwr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strlwr_s_l(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__strlwr_s_l[calib_typed_scratch]");
    // ucrtbase!_o__strncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__strncoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncoll(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__strncoll[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_UcrtBase, Group_11)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__strncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncoll_l(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__strncoll_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__strncoll_l[calib_typed_scratch]");
    // ucrtbase!_o__strnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicmp(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__strnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicmp(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__strnicmp[calib_empty_str]");
    // ucrtbase!_o__strnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicmp_l(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__strnicmp_l[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicmp_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__strnicmp_l[calib_null_zero]");
    // ucrtbase!_o__strnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__strnicoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicoll(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__strnicoll[calib_typed_alpha_cap256]");
    // ucrtbase!_o__strnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicoll_l(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__strnicoll_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnicoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__strnicoll_l[calib_typed_scratch]");
    // ucrtbase!_o__strnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__strnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strnset_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__strnset_s[calib_null_zero]");
    // ucrtbase!_o__strset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__strset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strset_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__strset_s[calib_null_zero]");
    // ucrtbase!_o__strtime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strtime_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__strtime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strtime_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__strtime_s[null_zero]");
    // ucrtbase!_o__strupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strupr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__strupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strupr_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__strupr_s[calib_null_zero]");
    // ucrtbase!_o__strupr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strupr_s_l(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__strupr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strupr_s_l(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__strupr_s_l[calib_typed_scratch]");
    // ucrtbase!_o__strxfrm_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strxfrm_l(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), nullptr), 0x3ULL, false, 0x0U, "_o__strxfrm_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strxfrm_l(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__strxfrm_l[null_zero]");
    // ucrtbase!_o__swab
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_swab(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__swab[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_swab(FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__swab[null_zero]");
    // ucrtbase!_o__timespec32_get
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_timespec32_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "_o__timespec32_get[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_timespec32_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__timespec32_get[invalid_handle_scratch]");
    // ucrtbase!_o__timespec64_get
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_timespec64_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "_o__timespec64_get[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_timespec64_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__timespec64_get[invalid_handle_scratch]");
    // ucrtbase!_o__ungetc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ungetc_nolock(FromBits<std::int32_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__ungetc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ungetc_nolock(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_o__ungetc_nolock[alt_flags_invalid]");
    // ucrtbase!_o__ungetwc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ungetwc_nolock(FromBits<std::uint16_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_o__ungetwc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ungetwc_nolock(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_o__ungetwc_nolock[alt_flags_invalid]");
    // ucrtbase!_o__unloaddll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_unloaddll(FromBits<std::intptr_t>(0ULL)), 0x7EULL, false, 0x7EU, "_o__unloaddll[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_unloaddll(FromBits<std::intptr_t>(1ULL)), 0xC1ULL, false, 0xC1U, "_o__unloaddll[null_ptr_flag1]");
    // ucrtbase!_o__wasctime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wasctime(bank.SizedStruct<const std::tm*>(0U, 256U)), 0x0ULL, false, 0x0U, "_o__wasctime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wasctime(bank.Scratch<const std::tm*>(0U)), 0x0ULL, false, 0x0U, "_o__wasctime[invalid_handle_scratch]");
    // ucrtbase!_o__wasctime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wasctime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::tm*>(2U, 256U)), 0x16ULL, false, 0x0U, "_o__wasctime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wasctime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::tm*>(2U)), 0x16ULL, false, 0x0U, "_o__wasctime_s[invalid_handle_scratch]");
    // ucrtbase!_o__wcscoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), nullptr), 0x0ULL, false, 0x0U, "_o__wcscoll_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscoll_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__wcscoll_l[calib_null_zero]");
    // ucrtbase!_o__wcserror_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcserror_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcserror_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcserror_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wcserror_s[calib_null_zero]");
    // ucrtbase!_o__wcsftime_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsftime_l(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const std::tm*>(3U), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsftime_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsftime_l(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const std::tm*>(3U), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsftime_l[calib_typed_scratch]");
    // ucrtbase!_o__wcsicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicmp(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o__wcsicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicmp(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "_o__wcsicmp[calib_empty_str]");
    // ucrtbase!_o__wcsicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicmp_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), nullptr), 0x0ULL, false, 0x0U, "_o__wcsicmp_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicmp_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__wcsicmp_l[calib_null_zero]");
    // ucrtbase!_o__wcsicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicoll(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x7FFFFFFFULL, false, 0x0U, "_o__wcsicoll[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o__wcsicoll[calib_UcrtPure]");
}

TEST(Func_Cap3_UcrtBase, Group_12)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_o__wcsicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), nullptr), 0x0ULL, false, 0x0U, "_o__wcsicoll_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsicoll_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__wcsicoll_l[null_zero]");
    // ucrtbase!_o__wcslwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcslwr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__wcslwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcslwr_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wcslwr_s[calib_null_zero]");
    // ucrtbase!_o__wcslwr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcslwr_s_l(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__wcslwr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcslwr_s_l(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__wcslwr_s_l[calib_typed_scratch]");
    // ucrtbase!_o__wcsncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__wcsncoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncoll(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcsncoll[calib_typed_alpha_cap256]");
    // ucrtbase!_o__wcsncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncoll_l(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsncoll_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsncoll_l[calib_typed_scratch]");
    // ucrtbase!_o__wcsnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicmp(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__wcsnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicmp(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcsnicmp[calib_empty_str]");
    // ucrtbase!_o__wcsnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicmp_l(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsnicmp_l[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicmp_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__wcsnicmp_l[calib_null_zero]");
    // ucrtbase!_o__wcsnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_o__wcsnicoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicoll(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcsnicoll[calib_typed_alpha_cap256]");
    // ucrtbase!_o__wcsnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicoll_l(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsnicoll_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnicoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_o__wcsnicoll_l[calib_typed_scratch]");
    // ucrtbase!_o__wcsnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<wchar_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__wcsnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsnset_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcsnset_s[calib_null_zero]");
    // ucrtbase!_o__wcsset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wcsset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsset_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wcsset_s[calib_null_zero]");
    // ucrtbase!_o__wcstombs_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_l(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "_o__wcstombs_l[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_l(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "_o__wcstombs_l[calib_typed_scratch]");
    // ucrtbase!_o__wcstombs_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_s_l(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__wcstombs_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_s_l(bank.SizedStruct<std::size_t*>(0U, 256U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__wcstombs_s_l[calib_typed_alpha_cap256]");
    // ucrtbase!_o__wcsupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsupr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__wcsupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsupr_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wcsupr_s[calib_null_zero]");
    // ucrtbase!_o__wcsupr_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsupr_s_l(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x16ULL, false, 0x0U, "_o__wcsupr_s_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsupr_s_l(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), locale.get()), 0x16ULL, false, 0x0U, "_o__wcsupr_s_l[calib_typed_scratch]");
    // ucrtbase!_o__wcsxfrm_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsxfrm_l(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), nullptr), 0x3ULL, false, 0x0U, "_o__wcsxfrm_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsxfrm_l(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x7FFFFFFFULL, false, 0x0U, "_o__wcsxfrm_l[null_zero]");
    // ucrtbase!_o__wctime32_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctime32_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::int32_t*>(2U)), 0x16ULL, false, 0x0U, "_o__wctime32_s[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctime32_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.SizedStruct<const std::int32_t*>(2U, 32U)), 0x16ULL, false, 0x0U, "_o__wctime32_s[calib_typed_sized32]");
    // ucrtbase!_o__wctime64_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctime64_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::int64_t*>(2U)), 0x16ULL, false, 0x0U, "_o__wctime64_s[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctime64_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), bank.SizedStruct<const std::int64_t*>(2U, 32U)), 0x16ULL, false, 0x0U, "_o__wctime64_s[calib_typed_sized32]");
    // ucrtbase!_o__wctomb_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb_s_l(bank.OutLen<std::int32_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__wctomb_s_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb_s_l(FromBits<std::int32_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_o__wctomb_s_l[calib_null_zero]");
    // ucrtbase!_o__wfullpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wfullpath(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_o__wfullpath[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wfullpath(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wfullpath[invalid_handle_scratch]");
    // ucrtbase!_o__wgetcwd
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetcwd(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x0U, "_o__wgetcwd[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetcwd(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wgetcwd[invalid_handle_scratch]");
    // ucrtbase!_o__wgetdcwd
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetdcwd(FromBits<std::int32_t>(1ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wgetdcwd[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetdcwd(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wgetdcwd[invalid_handle_scratch]");
    // ucrtbase!_o__wgetenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetenv(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o__wgetenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetenv(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "_o__wgetenv[invalid_handle_scratch]");
    // ucrtbase!_o__wgetenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o__wgetenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wgetenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x16ULL, false, 0x0U, "_o__wgetenv_s[invalid_handle_scratch]");
    // ucrtbase!_o__wmakepath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmakepath(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o__wmakepath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmakepath(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "_o__wmakepath[invalid_handle_scratch]");
}

TEST(Func_Cap3_UcrtBase, Group_13)
{
    RaiiBank bank;
    // ucrtbase!_o__wmakepath_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmakepath_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x16ULL, false, 0x0U, "_o__wmakepath_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmakepath_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x16ULL, false, 0x0U, "_o__wmakepath_s[invalid_handle_scratch]");
    // ucrtbase!_o__wmktemp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmktemp(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "_o__wmktemp[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmktemp(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__wmktemp[null_zero]");
    // ucrtbase!_o__wmktemp_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmktemp_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x16ULL, false, 0x0U, "_o__wmktemp_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmktemp_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wmktemp_s[invalid_handle_scratch]");
    // ucrtbase!_o__write
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_write(InvalidHandle<std::int32_t>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__write[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_write(InvalidHandle<std::int32_t>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o__write[invalid_handle_scratch]");
    // ucrtbase!_o__wsearchenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsearchenv(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__wsearchenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsearchenv(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x0U, "_o__wsearchenv[invalid_handle_scratch]");
    // ucrtbase!_o__wsearchenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsearchenv_s(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wsearchenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsearchenv_s(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wsearchenv_s[invalid_handle_scratch]");
    // ucrtbase!_o__wsplitpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsplitpath(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_o__wsplitpath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsplitpath(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U)), 0x0ULL, false, 0x0U, "_o__wsplitpath[invalid_handle_scratch]");
    // ucrtbase!_o__wsplitpath_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsplitpath_s(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o__wsplitpath_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wsplitpath_s(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t*>(5U), FromBits<std::size_t>(0ULL), bank.Scratch<wchar_t*>(7U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wsplitpath_s[invalid_handle_scratch]");
    // ucrtbase!_o__wstrdate_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wstrdate_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__wstrdate_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wstrdate_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wstrdate_s[invalid_handle_scratch]");
    // ucrtbase!_o__wstrtime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wstrtime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_o__wstrtime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wstrtime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o__wstrtime_s[invalid_handle_scratch]");
    // ucrtbase!_o__y0
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_y0(1.0), 0x3FB6980226F358DEULL, false, 0x0U, "_o__y0[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_y0(0.5), 0xBFDC72FEB3B7B8A2ULL, false, 0x0U, "_o__y0[calib_fp_half]");
    // ucrtbase!_o__y1
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_y1(1.0), 0xBFE8FFB207D66B94ULL, false, 0x0U, "_o__y1[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_y1(0.5), { 0xBFF78B26A2B7C4DFULL, 0xBFF78B26A2B7C4E0ULL }, "_o__y1[calib_fp_half]");
    // ucrtbase!_o_asctime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_asctime(bank.SizedStruct<const std::tm*>(0U, 256U)), 0x0ULL, false, 0x0U, "_o_asctime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_asctime(bank.Scratch<const std::tm*>(0U)), 0x0ULL, false, 0x0U, "_o_asctime[invalid_handle_scratch]");
    // ucrtbase!_o_asctime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_asctime_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const std::tm*>(2U, 256U)), 0x16ULL, false, 0x0U, "_o_asctime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_asctime_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), bank.Scratch<const std::tm*>(2U)), 0x16ULL, false, 0x0U, "_o_asctime_s[invalid_handle_scratch]");
    // ucrtbase!_o_feof
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_feof(bank.Scratch<FILE*>(0U)), 0x0ULL, false, 0x0U, "_o_feof[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_feof(FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_feof[null_zero]");
    // ucrtbase!_o_ferror
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ferror(bank.Scratch<FILE*>(0U)), 0x0ULL, false, 0x0U, "_o_ferror[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_ferror(FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_ferror[null_zero]");
    // ucrtbase!_o_fgetpos
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgetpos(FromBits<FILE*>(0ULL), FromBits<std::int64_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fgetpos[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgetpos(FromBits<FILE*>(1ULL), FromBits<std::int64_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fgetpos[arg0_one]");
    // ucrtbase!_o_fgets
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgets(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<FILE*>(2U)), 0x0ULL, false, 0x0U, "_o_fgets[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgets(FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_fgets[null_zero]");
    // ucrtbase!_o_fgetws
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgetws(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<FILE*>(2U)), 0x0ULL, false, 0x0U, "_o_fgetws[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fgetws(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_fgetws[null_zero]");
    // ucrtbase!_o_fputs
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fputs(FromPtr<const char*>(kSampleAnsi), FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fputs(FromBits<const char*>(0ULL), FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputs[null_zero]");
    // ucrtbase!_o_fputws
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fputws(FromPtr<const wchar_t*>(kSampleWide), FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputws[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fputws(FromBits<const wchar_t*>(0ULL), FromBits<FILE*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fputws[null_zero]");
    // ucrtbase!_o_fread
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_o_fread[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_fread[null_zero]");
    // ucrtbase!_o_fread_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "_o_fread_s[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fread_s(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_fread_s[null_zero]");
    // ucrtbase!_o_fseek
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseek(bank.Scratch<FILE*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fseek[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fseek(FromBits<FILE*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_fseek[null_zero]");
    // ucrtbase!_o_fwrite
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fwrite(bank.Scratch<const void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(3U)), 0x0ULL, false, 0x0U, "_o_fwrite[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_fwrite(FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "_o_fwrite[null_zero]");
}

TEST(Func_Cap3_UcrtBase, Group_14)
{
    RaiiBank bank;
    // ucrtbase!_o_getenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getenv(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o_getenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getenv(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_o_getenv[invalid_handle_scratch]");
    // ucrtbase!_o_getenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o_getenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_getenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x16ULL, false, 0x0U, "_o_getenv_s[invalid_handle_scratch]");
    // ucrtbase!_o_gets
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gets(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "_o_gets[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_gets(FromBits<char*>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_o_gets[arg0_max]");
    // ucrtbase!_o_mblen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mblen(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x1ULL, false, 0x0U, "_o_mblen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mblen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_mblen[calib_typed_alpha_cap256]");
    // ucrtbase!_o_mbrlen
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbrlen(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "_o_mbrlen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbrlen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x0ULL, false, 0x0U, "_o_mbrlen[calib_typed_alpha_cap256]");
    // ucrtbase!_o_mbrtoc16
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbrtoc16(bank.Scratch<char16_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc16[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbrtoc16(bank.Scratch<char16_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc16[calib_typed_scratch]");
    // ucrtbase!_o_mbrtoc32
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbrtoc32(bank.Scratch<char32_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc32[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbrtoc32(bank.Scratch<char32_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "_o_mbrtoc32[calib_typed_scratch]");
    // ucrtbase!_o_mbrtowc
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbrtowc(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x0U, "_o_mbrtowc[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbrtowc(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x0U, "_o_mbrtowc[calib_typed_scratch]");
    // ucrtbase!_o_mbsrtowcs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsrtowcs_s(FromBits<std::size_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char**>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o_mbsrtowcs_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbsrtowcs_s(bank.Scratch<std::size_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<const char**>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(5U)), 0x16ULL, false, 0x0U, "_o_mbsrtowcs_s[calib_typed_scratch]");
    // ucrtbase!_o_mbstowcs
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_mbstowcs(FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o_mbstowcs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_mbstowcs[calib_typed_alpha_cap256]");
    // ucrtbase!_o_mbstowcs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_s(FromBits<std::size_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_mbstowcs_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbstowcs_s(bank.Scratch<std::size_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_mbstowcs_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o_mbtowc
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbtowc(FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_mbtowc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_mbtowc(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_mbtowc[calib_typed_alpha_cap256]");
    // ucrtbase!_o_rand_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_rand_s(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "_o_rand_s[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_rand_s(FromBits<std::uint32_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o_rand_s[null_zero]");
    // ucrtbase!_o_setvbuf
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_setvbuf(bank.Scratch<FILE*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(1ULL), FromBits<std::size_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_setvbuf[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_setvbuf(bank.Scratch<FILE*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "_o_setvbuf[invalid_handle_scratch]");
    // ucrtbase!_o_strcoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strcoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_o_strcoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strcoll(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_o_strcoll[calib_empty_str]");
    // ucrtbase!_o_strerror_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strerror_s_Ord1676(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_strerror_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strerror_s_Ord1676(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_strerror_s[null_zero]");
    // ucrtbase!_o_strftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strftime(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<const std::tm*>(0ULL)), 0x0ULL, false, 0x0U, "_o_strftime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const std::tm*>(3U)), 0x0ULL, false, 0x0U, "_o_strftime[invalid_handle_scratch]");
    // ucrtbase!_o_strncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncat_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_strncat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncat_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_strncat_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o_strncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncpy_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_strncpy_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_strncpy_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_strncpy_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o_wcrtomb
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcrtomb(bank.Scratch<char*>(0U), FromBits<wchar_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x1ULL, false, 0x0U, "_o_wcrtomb[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcrtomb(bank.Scratch<char*>(0U), FromBits<wchar_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x1ULL, false, 0x0U, "_o_wcrtomb[calib_typed_sized32]");
    // ucrtbase!_o_wcrtomb_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcrtomb_s(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_o_wcrtomb_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcrtomb_s(bank.SizedStruct<std::size_t*>(0U, 256U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), bank.SizedStruct<void*>(4U, 256U)), 0x0ULL, false, 0x0U, "_o_wcrtomb_s[calib_typed_scratch]");
    // ucrtbase!_o_wcscat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscat_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcscat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscat_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide)), 0x16ULL, false, 0x0U, "_o_wcscat_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o_wcscoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_o_wcscoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcscoll(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "_o_wcscoll[calib_empty_str]");
    // ucrtbase!_o_wcsftime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsftime(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const std::tm*>(0ULL)), 0x0ULL, false, 0x0U, "_o_wcsftime[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::tm*>(3U)), 0x0ULL, false, 0x0U, "_o_wcsftime[invalid_handle_scratch]");
    // ucrtbase!_o_wcsncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncat_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wcsncat_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncat_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcsncat_s[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_UcrtBase, Group_15)
{
    RaiiBank bank;
    // ucrtbase!_o_wcsncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncpy_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wcsncpy_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsncpy_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcsncpy_s[calib_typed_alpha_cap256]");
    // ucrtbase!_o_wcsrtombs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsrtombs_s(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void**>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcsrtombs_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcsrtombs_s(bank.SizedStruct<std::size_t*>(0U, 256U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), bank.SizedStruct<void**>(3U, 256U), FromBits<std::size_t>(0ULL), bank.SizedStruct<void*>(5U, 256U)), 0x16ULL, false, 0x0U, "_o_wcsrtombs_s[calib_typed_scratch]");
    // ucrtbase!_o_wcstombs
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wcstombs[calib_empty_str]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_o_wcstombs(FromBits<char*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "_o_wcstombs[calib_null_zero]");
    // ucrtbase!_o_wcstombs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_s(bank.Scratch<std::size_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcstombs_s[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wcstombs_s(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x16ULL, false, 0x0U, "_o_wcstombs_s[calib_null_zero]");
    // ucrtbase!_o_wctomb
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb(bank.Scratch<char*>(0U), FromBits<wchar_t>(1ULL)), 0x1ULL, false, 0x0U, "_o_wctomb[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb(FromBits<char*>(0ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wctomb[null_zero]");
    // ucrtbase!_o_wctomb_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb_s(FromBits<std::int32_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wctomb_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wctomb_s(bank.Scratch<std::int32_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL)), 0x22ULL, false, 0x0U, "_o_wctomb_s[calib_typed_scratch]");
    // ucrtbase!_o_wmemcpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmemcpy_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wmemcpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmemcpy_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wmemcpy_s[invalid_handle_scratch]");
    // ucrtbase!_o_wmemmove_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmemmove_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wmemmove_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_o_wmemmove_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_o_wmemmove_s[invalid_handle_scratch]");
    // ucrtbase!_open_osfhandle
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_open_osfhandle(InvalidHandle<std::intptr_t>(), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "_open_osfhandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_open_osfhandle(InvalidHandle<std::intptr_t>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "_open_osfhandle[invalid_handle_scratch]");
    // ucrtbase!_putc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_putc_nolock(FromBits<std::int32_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_putc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_putc_nolock(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_putc_nolock[alt_flags_invalid]");
    // ucrtbase!_putwc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_putwc_nolock(FromBits<wchar_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_putwc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_putwc_nolock(FromBits<wchar_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_putwc_nolock[alt_flags_invalid]");
    // ucrtbase!_register_thread_local_exe_atexit_callback
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_register_thread_local_exe_atexit_callback(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "_register_thread_local_exe_atexit_callback[null_zero]");
    // ucrtbase!_resetstkoflw
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_resetstkoflw(), 0x1ULL, false, 0x0U, "_resetstkoflw[zero_arg_idempotent]");
    // ucrtbase!_rotl
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotl(FromBits<std::uint32_t>(0x0123456789ABCDEFULL), FromBits<std::int32_t>(4ULL)), 0x9ABCDEF8ULL, false, 0x0U, "_rotl[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotl(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_rotl[calib_null_zero]");
    // ucrtbase!_rotl64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_rotl64(FromBits<std::uint64_t>(0x0123456789ABCDEFULL), FromBits<std::int32_t>(4ULL)), { 0x123456789ABCDEF0ULL, 0x9ABCDEF0ULL }, "_rotl64[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotl64(FromBits<std::uint64_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_rotl64[calib_null_zero]");
    // ucrtbase!_rotr
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotr(FromBits<std::uint32_t>(0x0123456789ABCDEFULL), FromBits<std::int32_t>(4ULL)), 0xF89ABCDEULL, false, 0x0U, "_rotr[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotr(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_rotr[calib_null_zero]");
    // ucrtbase!_rotr64
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_rotr64(FromBits<std::uint64_t>(0x0123456789ABCDEFULL), FromBits<std::int32_t>(4ULL)), { 0xF0123456789ABCDEULL, 0x89ABCDEULL }, "_rotr64[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_rotr64(FromBits<std::uint64_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_rotr64[calib_null_zero]");
    // ucrtbase!_searchenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_searchenv(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x0U, "_searchenv[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_searchenv(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x0U, "_searchenv[opt_null_out]");
    // ucrtbase!_setsystime
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_setsystime(bank.Scratch<std::tm*>(0U), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "_setsystime[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_setsystime(bank.Scratch<std::tm*>(0U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "_setsystime[invalid_handle_scratch]");
    // ucrtbase!_splitpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_splitpath(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U)), 0x0ULL, false, 0x0U, "_splitpath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_splitpath(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), bank.Scratch<char*>(3U), bank.Scratch<char*>(4U)), 0x0ULL, false, 0x0U, "_splitpath[calib_typed_alpha_cap256]");
    // ucrtbase!_splitpath_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_splitpath_s(FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_splitpath_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_splitpath_s(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<char*>(3U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<char*>(5U), FromBits<std::size_t>(kScratchBytes), bank.Scratch<char*>(7U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_splitpath_s[sized_scratch_buf]");
    // ucrtbase!_strdate_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strdate_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_strdate_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strdate_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_strdate_s[opt_null_out]");
    // ucrtbase!_strerror_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strerror_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "_strerror_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strerror_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromPtr<const char*>(kNonexistentAnsi)), 0x0ULL, false, 0x0U, "_strerror_s[opt_null_out]");
    // ucrtbase!_stricoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_stricoll(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "_stricoll[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_stricoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "_stricoll[calib_UcrtPure]");
    // ucrtbase!_strlwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strlwr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_strlwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strlwr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_strlwr_s[opt_null_out]");
}

TEST(Func_Cap3_UcrtBase, Group_16)
{
    RaiiBank bank;
    const auto release = [](_locale_t handle) { CbNt::Testing::ExpectVoidOk(API::Invoke_free_locale(handle)); };
    const std::unique_ptr<std::remove_pointer_t<_locale_t>, decltype(release)> locale(
        API::Invoke_create_locale(LC_ALL, "C").value(), release);
    ASSERT_NE(locale.get(), nullptr);
    // ucrtbase!_strncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_strncoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncoll(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_strncoll[calib_typed_alpha_cap256]");
    // ucrtbase!_strncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncoll_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_strncoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strncoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_strncoll_l[calib_sample_str]");
    // ucrtbase!_strnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicmp(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_strnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicmp(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_strnicmp[calib_empty_str]");
    // ucrtbase!_strnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicmp_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_strnicmp_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicmp_l(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_strnicmp_l[calib_empty_str]");
    // ucrtbase!_strnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_strnicoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicoll(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_strnicoll[calib_typed_alpha_cap256]");
    // ucrtbase!_strnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicoll_l(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_strnicoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnicoll_l(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_strnicoll_l[calib_sample_str]");
    // ucrtbase!_strnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_strnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strnset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::int32_t>(1ULL), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_strnset_s[opt_null_out]");
    // ucrtbase!_strset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_strset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strset_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_strset_s[opt_null_out]");
    // ucrtbase!_strtime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strtime_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_strtime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strtime_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_strtime_s[opt_null_out]");
    // ucrtbase!_strupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strupr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_strupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_strupr_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_strupr_s[opt_null_out]");
    // ucrtbase!_swab
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_swab(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_swab[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_swab(bank.Scratch<char*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x0U, "_swab[opt_null_out]");
    // ucrtbase!_timespec32_get
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_timespec32_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "_timespec32_get[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_timespec32_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_timespec32_get[alt_flags_invalid]");
    // ucrtbase!_timespec64_get
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_timespec64_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "_timespec64_get[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_timespec64_get(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "_timespec64_get[alt_flags_invalid]");
    // ucrtbase!_ungetc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ungetc_nolock(FromBits<std::int32_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_ungetc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ungetc_nolock(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "_ungetc_nolock[alt_flags_invalid]");
    // ucrtbase!_ungetwc_nolock
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ungetwc_nolock(FromBits<std::uint16_t>(1ULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_ungetwc_nolock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_ungetwc_nolock(FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<FILE*>(1U)), 0xFFFFULL, false, 0x0U, "_ungetwc_nolock[alt_flags_invalid]");
    // ucrtbase!_unloaddll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unloaddll(FromBits<std::intptr_t>(0ULL)), 0x7EULL, false, 0x7EU, "_unloaddll[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_unloaddll(FromBits<std::intptr_t>(1ULL)), 0xC1ULL, false, 0xC1U, "_unloaddll[null_ptr_flag1]");
    // ucrtbase!_wcserror_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcserror_s_Ord1904(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcserror_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcserror_s_Ord1904(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "_wcserror_s[opt_null_out]");
    // ucrtbase!_wcsicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsicoll(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "_wcsicoll[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsicoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_wcsicoll[calib_UcrtPure]");
    // ucrtbase!_wcslwr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcslwr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_wcslwr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcslwr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_wcslwr_s[opt_null_out]");
    // ucrtbase!_wcsncoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_wcsncoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncoll(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcsncoll[calib_typed_alpha_cap256]");
    // ucrtbase!_wcsncoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncoll_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_wcsncoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsncoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_wcsncoll_l[calib_sample_str]");
    // ucrtbase!_wcsnicmp
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicmp(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_wcsnicmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicmp(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcsnicmp[calib_empty_str]");
    // ucrtbase!_wcsnicmp_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicmp_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_wcsnicmp_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicmp_l(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_wcsnicmp_l[calib_empty_str]");
    // ucrtbase!_wcsnicoll
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "_wcsnicoll[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicoll(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcsnicoll[calib_typed_alpha_cap256]");
    // ucrtbase!_wcsnicoll_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicoll_l(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_wcsnicoll_l[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnicoll_l(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), locale.get()), 0x0ULL, false, 0x0U, "_wcsnicoll_l[calib_sample_str]");
}

TEST(Func_Cap3_UcrtBase, Group_17)
{
    RaiiBank bank;
    // ucrtbase!_wcsnset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<wchar_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_wcsnset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsnset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<wchar_t>(1ULL), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_wcsnset_s[opt_null_out]");
    // ucrtbase!_wcsset_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "_wcsset_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsset_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL), FromBits<wchar_t>(1ULL)), 0x0ULL, false, 0x0U, "_wcsset_s[opt_null_out]");
    // ucrtbase!_wcstombs_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcstombs_l(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "_wcstombs_l[calib_sample_str]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcstombs_l(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "_wcstombs_l[calib_scratch_zero_len]");
    // ucrtbase!_wcsupr_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsupr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_wcsupr_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wcsupr_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_wcsupr_s[opt_null_out]");
    // ucrtbase!_wctomb_s_l
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wctomb_s_l(bank.OutLen<std::int32_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_wctomb_s_l[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wctomb_s_l(FromBits<std::int32_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), nullptr), 0x0ULL, false, 0x0U, "_wctomb_s_l[calib_null_zero]");
    // ucrtbase!_wgetenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wgetenv(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_wgetenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wgetenv(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "_wgetenv[sized_scratch_buf]");
    // ucrtbase!_wgetenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wgetenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "_wgetenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wgetenv_s(bank.OutLen<std::size_t*>(0U, kScratchBytes), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "_wgetenv_s[sized_scratch_buf]");
    // ucrtbase!_wmakepath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wmakepath(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "_wmakepath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wmakepath(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x0U, "_wmakepath[opt_null_out]");
    // ucrtbase!_wsearchenv
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wsearchenv(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x0U, "_wsearchenv[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wsearchenv(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x0U, "_wsearchenv[opt_null_out]");
    // ucrtbase!_wsplitpath
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wsplitpath(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "_wsplitpath[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wsplitpath(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U)), 0x0ULL, false, 0x0U, "_wsplitpath[sized_scratch_buf]");
    // ucrtbase!_wstrdate_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wstrdate_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_wstrdate_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wstrdate_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_wstrdate_s[opt_null_out]");
    // ucrtbase!_wstrtime_s
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wstrtime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "_wstrtime_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_wstrtime_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL)), 0x0ULL, false, 0x0U, "_wstrtime_s[opt_null_out]");
    // ucrtbase!_y0
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_y0(1.0), 0x3FB6980226F358DEULL, false, 0x0U, "_y0[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_y0(0.5), 0xBFDC72FEB3B7B8A2ULL, false, 0x0U, "_y0[calib_fp_half]");
    // ucrtbase!_y1
    bank.ResetError();
    ExpectExactOutcome(API::Invoke_y1(1.0), 0xBFE8FFB207D66B94ULL, false, 0x0U, "_y1[calib_UcrtMathD1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invoke_y1(0.5), { 0xBFF78B26A2B7C4DFULL, 0xBFF78B26A2B7C4E0ULL }, "_y1[calib_fp_half]");
    // ucrtbase!c16rtomb
    bank.ResetError();
    ExpectExactOutcome(API::Invokec16rtomb(bank.Scratch<char*>(0U), FromBits<char16_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "c16rtomb[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokec16rtomb(FromBits<char*>(0ULL), FromBits<char16_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x1ULL, false, 0x0U, "c16rtomb[calib_null_zero]");
    // ucrtbase!c32rtomb
    bank.ResetError();
    ExpectExactOutcome(API::Invokec32rtomb(bank.Scratch<char*>(0U), FromBits<char32_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "c32rtomb[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokec32rtomb(bank.Scratch<char*>(0U), FromBits<char32_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "c32rtomb[calib_scratch_zero_len]");
    // ucrtbase!fread_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokefread_s(bank.Scratch<void*>(0U), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<FILE*>(4U)), 0x0ULL, false, 0x0U, "fread_s[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokefread_s(FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<FILE*>(0ULL)), 0x0ULL, false, 0x0U, "fread_s[null_zero]");
    // ucrtbase!getenv
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetenv(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "getenv[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetenv(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "getenv[sized_scratch_buf]");
    // ucrtbase!getenv_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetenv_s(bank.OutLen<std::size_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "getenv_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokegetenv_s(bank.OutLen<std::size_t*>(0U, kScratchBytes), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "getenv_s[sized_scratch_buf]");
    // ucrtbase!imaxabs
    bank.ResetError();
    ExpectExactOutcome(API::Invokeimaxabs(FromBits<std::int64_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x2AULL, false, 0x0U, "imaxabs[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokeimaxabs(FromBits<std::int64_t>(0ULL)), 0x0ULL, false, 0x0U, "imaxabs[calib_null_zero]");
    // ucrtbase!labs
    bank.ResetError();
    ExpectExactOutcome(API::Invokelabs(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x2AULL, false, 0x0U, "labs[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokelabs(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "labs[calib_null_zero]");
    // ucrtbase!mblen
    bank.ResetError();
    ExpectExactOutcome(API::Invokemblen(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL)), 0x1ULL, false, 0x0U, "mblen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokemblen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mblen[calib_typed_alpha_cap256]");
    // ucrtbase!mbrlen
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrlen(FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(4ULL), bank.Scratch<std::uint64_t*>(2U)), 0x1ULL, false, 0x0U, "mbrlen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrlen(FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(2U)), 0x0ULL, false, 0x0U, "mbrlen[calib_typed_alpha_cap256]");
    // ucrtbase!mbrtoc16
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrtoc16(FromBits<char16_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "mbrtoc16[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokembrtoc16(bank.Scratch<char16_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "mbrtoc16[calib_sample_str]");
    // ucrtbase!mbrtoc32
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrtoc32(FromBits<char32_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "mbrtoc32[calib_null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokembrtoc32(bank.Scratch<char32_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), { 0xFFFFFFFFFFFFFFFEULL, 0xFFFFFFFEULL }, "mbrtoc32[calib_sample_str]");
}

TEST(Func_Cap3_UcrtBase, Group_18)
{
    RaiiBank bank;
    // ucrtbase!mbrtowc
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrtowc(FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "mbrtowc[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokembrtowc(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x0U, "mbrtowc[calib_sample_str]");
    // ucrtbase!mbstowcs
    bank.ResetError();
    ExpectExactOutcome(API::Invokembstowcs(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mbstowcs[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokembstowcs(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mbstowcs[calib_typed_alpha_cap256]");
    // ucrtbase!mbstowcs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokembstowcs_s(FromBits<std::size_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mbstowcs_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokembstowcs_s(bank.Scratch<std::size_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "mbstowcs_s[sized_scratch_buf]");
    // ucrtbase!mbtowc
    bank.ResetError();
    ExpectExactOutcome(API::Invokembtowc(FromBits<wchar_t*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mbtowc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokembtowc(bank.Scratch<wchar_t*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "mbtowc[calib_typed_alpha_cap256]");
    // ucrtbase!strcoll
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrcoll(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "strcoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrcoll(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "strcoll[calib_UcrtPure]");
    // ucrtbase!strcspn
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrcspn(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x0U, "strcspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrcspn(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "strcspn[calib_UcrtPure]");
    // ucrtbase!strerror_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrerror_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "strerror_s[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrerror_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "strerror_s[opt_null_out]");
    // ucrtbase!strftime
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi), bank.SizedStruct<const std::tm*>(3U, 256U)), 0x13ULL, false, 0x0U, "strftime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrftime(bank.Scratch<char*>(0U), FromBits<std::size_t>(16ULL), FromPtr<const char*>(kNonexistentAnsi), FromBits<const std::tm*>(1ULL)), 0x0ULL, false, 0x0U, "strftime[opt_null_out]");
    // ucrtbase!strncat
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncat(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncat(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncat[calib_null_zero]");
    // ucrtbase!strncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncat_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncat_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "strncat_s[sized_scratch_buf]");
    // ucrtbase!strncpy
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncpy(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncpy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncpy(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncpy[calib_null_zero]");
    // ucrtbase!strncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncpy_s(FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "strncpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrncpy_s(bank.Scratch<char*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const char*>(kAlphaAnsi), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "strncpy_s[sized_scratch_buf]");
    // ucrtbase!strpbrk
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokestrpbrk(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), { 0x7FF7C2924900ULL, 0xACF4E8ULL }, "strpbrk[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokestrpbrk(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), { 0x7FF7C2924A40ULL, 0xACF608ULL }, "strpbrk[sized_scratch_buf]");
    // ucrtbase!strspn
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrspn(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi)), 0x13ULL, false, 0x0U, "strspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrspn(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x3ULL, false, 0x0U, "strspn[calib_UcrtPure]");
    // ucrtbase!strxfrm
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrxfrm(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x3ULL, false, 0x0U, "strxfrm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokestrxfrm(bank.Scratch<char*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::size_t>(0ULL)), 0x3ULL, false, 0x0U, "strxfrm[calib_sample_str]");
    // ucrtbase!wcrtomb
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcrtomb(FromBits<char*>(0ULL), FromBits<wchar_t>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "wcrtomb[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcrtomb(bank.Scratch<char*>(0U), FromBits<wchar_t>(0ULL), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "wcrtomb[calib_scratch_zero_len]");
    // ucrtbase!wcrtomb_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcrtomb_s(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "wcrtomb_s[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcrtomb_s(bank.SizedStruct<std::size_t*>(0U, 256U), bank.Scratch<char*>(1U), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL), bank.SizedStruct<void*>(4U, 256U)), 0x0ULL, false, 0x0U, "wcrtomb_s[calib_typed_scratch]");
    // ucrtbase!wcschr
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcschr(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t>(0ULL)), { 0x7FF7C292490EULL, 0xACF4F2ULL }, "wcschr[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcschr(FromPtr<const wchar_t*>(kAlphaWide), FromBits<wchar_t>(0ULL)), { 0x7FF7C2924A7EULL, 0xACF642ULL }, "wcschr[sized_scratch_buf]");
    // ucrtbase!wcscoll
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcscoll(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "wcscoll[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcscoll(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "wcscoll[calib_UcrtPure]");
    // ucrtbase!wcscspn
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcscspn(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "wcscspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcscspn(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "wcscspn[calib_UcrtPure]");
    // ucrtbase!wcsftime
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<const std::tm*>(3U, 256U)), 0x13ULL, false, 0x0U, "wcsftime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsftime(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(16ULL), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<const std::tm*>(1ULL)), 0x0ULL, false, 0x0U, "wcsftime[opt_null_out]");
    // ucrtbase!wcsncat_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncat_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncat_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncat_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "wcsncat_s[sized_scratch_buf]");
    // ucrtbase!wcsncmp
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncmp(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x0ULL, false, 0x0U, "wcsncmp[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncmp(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncmp[calib_empty_str]");
    // ucrtbase!wcsncpy
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncpy(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncpy(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy[calib_null_zero]");
    // ucrtbase!wcsncpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncpy_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsncpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsncpy_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "wcsncpy_s[sized_scratch_buf]");
}

TEST(Func_Cap3_UcrtBase, Group_19)
{
    RaiiBank bank;
    // ucrtbase!wcsnlen
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsnlen(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(4ULL)), 0x3ULL, false, 0x0U, "wcsnlen[calib_UcrtPure]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsnlen(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcsnlen[calib_empty_str]");
    // ucrtbase!wcspbrk
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcspbrk(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7C2924908ULL, 0xACF4ECULL }, "wcspbrk[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcspbrk(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), { 0x7FF7C2924A58ULL, 0xACF61CULL }, "wcspbrk[sized_scratch_buf]");
    // ucrtbase!wcsrchr
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcsrchr(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t>(0ULL)), { 0x7FF7C292490EULL, 0xACF4F2ULL }, "wcsrchr[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::Invokewcsrchr(FromPtr<const wchar_t*>(kAlphaWide), FromBits<wchar_t>(0ULL)), { 0x7FF7C2924A7EULL, 0xACF642ULL }, "wcsrchr[sized_scratch_buf]");
    // ucrtbase!wcsspn
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsspn(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x13ULL, false, 0x0U, "wcsspn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsspn(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x3ULL, false, 0x0U, "wcsspn[calib_UcrtPure]");
    // ucrtbase!wcstombs
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcstombs(FromBits<char*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x3ULL, false, 0x0U, "wcstombs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcstombs(bank.Scratch<char*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcstombs[calib_empty_str]");
    // ucrtbase!wcstombs_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcstombs_s(FromBits<std::size_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wcstombs_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcstombs_s(bank.Scratch<std::size_t*>(0U), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "wcstombs_s[sized_scratch_buf]");
    // ucrtbase!wcsxfrm
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsxfrm(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x3ULL, false, 0x0U, "wcsxfrm[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewcsxfrm(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x3ULL, false, 0x0U, "wcsxfrm[calib_sample_str]");
    // ucrtbase!wctomb
    bank.ResetError();
    ExpectExactOutcome(API::Invokewctomb(bank.Scratch<char*>(0U), FromBits<wchar_t>(1ULL)), 0x1ULL, false, 0x0U, "wctomb[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewctomb(FromBits<char*>(0ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "wctomb[null_zero]");
    // ucrtbase!wctomb_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewctomb_s(bank.OutLen<std::int32_t*>(0U, 0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "wctomb_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewctomb_s(bank.OutLen<std::int32_t*>(0U, kScratchBytes), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "wctomb_s[sized_scratch_buf]");
    // ucrtbase!wmemcpy_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewmemcpy_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wmemcpy_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewmemcpy_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wmemcpy_s[invalid_handle_scratch]");
    // ucrtbase!wmemmove_s
    bank.ResetError();
    ExpectExactOutcome(API::Invokewmemmove_s(FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wmemmove_s[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::Invokewmemmove_s(bank.Scratch<wchar_t*>(0U), FromBits<std::size_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "wmemmove_s[invalid_handle_scratch]");
}
