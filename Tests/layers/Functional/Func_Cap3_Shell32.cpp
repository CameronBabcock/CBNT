/// @file Func_Cap3_Shell32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `shell32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Shell32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Shell32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Shell32, Group_01)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!Ordinal_15
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_15(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_15[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_15(bank.Scratch<const void*>(0U), bank.Scratch<wchar_t*>(1U)), 0x1ULL, false, 0x2U, "Ordinal_15[invalid_handle_scratch]");
    // shell32!Ordinal_20
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_20(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_20[null_zero]");
    // shell32!Ordinal_29
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_29(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "Ordinal_29[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_29(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "Ordinal_29[invalid_handle_scratch]");
    // shell32!Ordinal_31
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_31(FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7915648EEULL, 0x6EF4D2ULL }, "Ordinal_31[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_31(FromPtr<const wchar_t*>(kEmptyWide)), { 0x7FF7915648DCULL, 0x6EF4C4ULL }, "Ordinal_31[invalid_handle_scratch]");
    // shell32!Ordinal_32
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_32(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_32[null_zero]");
    // shell32!Ordinal_33
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_33(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_33[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_33(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_33[calib_typed_scratch]");
    // shell32!Ordinal_34
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_34(FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7915648E8ULL, 0x6EF4CCULL }, "Ordinal_34[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_34(FromPtr<const wchar_t*>(kEmptyWide)), { 0x7FF7915648DCULL, 0x6EF4C4ULL }, "Ordinal_34[invalid_handle_scratch]");
    // shell32!Ordinal_35
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_35(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_35[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_35(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_35[calib_typed_scratch]");
    // shell32!Ordinal_36
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_36(bank.Scratch<char*>(0U), FromPtr<const char*>(kEmptyAnsi)), 0x1ULL, false, 0x0U, "Ordinal_36[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_36(FromBits<char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_36[null_zero]");
    // shell32!Ordinal_37
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_37(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "Ordinal_37[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_37(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_37[null_zero]");
    // shell32!Ordinal_38
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_38(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_38[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_38(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_38[null_zero]");
    // shell32!Ordinal_39
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_39(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_39[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_39(FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x0U, "Ordinal_39[calib_typed_scratch]");
    // shell32!Ordinal_40
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_40(FromBits<const wchar_t*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_40[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_40(FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x0U, "Ordinal_40[calib_typed_scratch]");
    // shell32!Ordinal_45
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_45(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x3U, "Ordinal_45[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_45(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_45[null_zero]");
    // shell32!Ordinal_46
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_46(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_46[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_46(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "Ordinal_46[calib_typed_alpha_cap256]");
    // shell32!Ordinal_48
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_48(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_48[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_48(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x578U, "Ordinal_48[calib_inv_h_scratch]");
    // shell32!Ordinal_50
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_50(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_50[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_50(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_50[calib_typed_scratch]");
    // shell32!Ordinal_52
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_52(FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7915648EEULL, 0x6EF4D2ULL }, "Ordinal_52[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_52(FromPtr<const wchar_t*>(kEmptyWide)), { 0x7FF7915648DCULL, 0x6EF4C4ULL }, "Ordinal_52[invalid_handle_scratch]");
    // shell32!Ordinal_55
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_55(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_55[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_55(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_55[calib_typed_scratch]");
    // shell32!Ordinal_56
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_56(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_56[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_56(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_56[calib_typed_scratch]");
    // shell32!Ordinal_57
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_57(FromBits<const wchar_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_57[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_57(FromPtr<const wchar_t*>(kNonexistentWide)), 0x19ULL, false, 0x0U, "Ordinal_57[calib_typed_scratch]");
    // shell32!Ordinal_58
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_58(bank.Scratch<std::uint16_t*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(2U), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_58[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_58(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_58[null_zero]");
    // shell32!Ordinal_61
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_61(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_61[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_61(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x578U, "Ordinal_61[alt_flags_invalid]");
    // shell32!Ordinal_65
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_65(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_65[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_65(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_65[calib_scalar_ch_a]");
    // shell32!Ordinal_69
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_69(FromBits<HGLOBAL>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HLOCAL>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_69[null_zero]");
}

TEST(Func_Cap3_Shell32, Group_02)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!Ordinal_70
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_70(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), InvalidGuidPtr<const GUID*>()), 0x80004002ULL, false, 0x0U, "Ordinal_70[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_70(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), InvalidGuidPtr<const GUID*>()), 0x80004002ULL, false, 0x0U, "Ordinal_70[invalid_handle_scratch]");
    // shell32!Ordinal_76
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_76(FromBits<HGLOBAL>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_76[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_76(FromBits<HGLOBAL>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_76[null_zero]");
    // shell32!Ordinal_94
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_94(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "Ordinal_94[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_94(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_94[null_zero]");
    // shell32!Ordinal_95
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_95(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_95[null_zero]");
    // shell32!Ordinal_97
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_97[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_97[alt_flags_invalid]");
    // shell32!Ordinal_128
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(bank.Scratch<const GUID*>(0U), bank.Scratch<const GUID*>(1U), bank.Scratch<void**>(2U)), 0x80040111ULL, false, 0x0U, "Ordinal_128[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(bank.SizedStruct<const GUID*>(0U, 32U), bank.SizedStruct<const GUID*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80040111ULL, false, 0x0U, "Ordinal_128[calib_typed_sized32]");
    // shell32!Ordinal_145
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_145[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "Ordinal_145[calib_typed_scratch]");
    // shell32!Ordinal_156
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_156(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_156[null_zero]");
    // shell32!Ordinal_159
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "Ordinal_159[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_159[null_zero]");
    // shell32!Ordinal_175
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_175(bank.LiveWindow<HWND>(), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_175[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_175(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_175[invalid_handle_scratch]");
    // shell32!Ordinal_184
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_184(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const HWND*>(4U, 64U)), 0x0ULL, false, 0x0U, "Ordinal_184[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_184(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 32U), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<const HWND*>(4U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_184[calib_inv_h_sized32]");
    // shell32!Ordinal_186
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_186(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_186[null_zero]");
    // shell32!Ordinal_204
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_204(FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_204[null_zero]");
    // shell32!Ordinal_205
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_205(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_205[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_205(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3F0U, "Ordinal_205[null_zero]");
    // shell32!Ordinal_206
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_206(bank.Scratch<void*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_206[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_206(bank.Scratch<void*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_206[invalid_handle_scratch]");
#endif
    // shell32!Ordinal_209
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_209(FromBits<std::int64_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_209[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_209(FromBits<std::int64_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(4U, 32U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_209[calib_typed_sized32]");
    // shell32!Ordinal_210
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_210(bank.SizedStruct<std::int64_t*>(0U, 256U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<char>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_210[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_210(bank.SizedStruct<std::int64_t*>(0U, 32U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U), FromBits<char>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_210[calib_typed_sized32]");
    // shell32!Ordinal_212
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_212(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x709U, "Ordinal_212[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_212(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x709U, "Ordinal_212[invalid_handle_scratch]");
    // shell32!Ordinal_236
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_236(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x521U, "Ordinal_236[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_236(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_236[null_zero]");
    // shell32!Ordinal_237
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_237(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_237[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_237(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x0U, "Ordinal_237[calib_scalar_ch_a]");
    // shell32!Ordinal_241
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_241(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_241[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_241(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_241[null_zero]");
    // shell32!Ordinal_244
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_244(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "Ordinal_244[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_244(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_244[invalid_handle_scratch]");
    // shell32!Ordinal_249
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_249(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_249[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_249(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_249[calib_typed_scratch]");
    // shell32!Ordinal_250
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_250(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_250[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_250(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_250[calib_typed_scratch]");
    // shell32!Ordinal_251
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_251(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_251[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_251(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_251[calib_typed_scratch]");
}

TEST(Func_Cap3_Shell32, Group_03)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!Ordinal_252
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_252(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_252[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_252(FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x0U, "Ordinal_252[calib_typed_scratch]");
    // shell32!Ordinal_257
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_257(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_257[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_257(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_257[alt_flags_invalid]");
    // shell32!Ordinal_259
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_259(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_259[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_259(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "Ordinal_259[alt_flags_invalid]");
    // shell32!Ordinal_260
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_260(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<char*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0xCBU, "Ordinal_260[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_260(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 32U), bank.Scratch<char*>(2U), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void**>(4U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_260[calib_typed_sized32]");
    // shell32!Ordinal_261
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_261(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(2U), FromBits<std::int32_t>(1ULL)), 0x8007007AULL, false, 0x3F0U, "Ordinal_261[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_261(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0xB7U, "Ordinal_261[invalid_handle_scratch]");
    // shell32!Ordinal_270
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_270(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint16_t*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_270[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_270(FromBits<const wchar_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_270[null_zero]");
    // shell32!Ordinal_650
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_650(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_650[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_650(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide)), 0x1ULL, false, 0x0U, "Ordinal_650[calib_typed_scratch]");
    // shell32!Ordinal_660
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_660(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_660[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_660(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "Ordinal_660[alt_flags_invalid]");
    // shell32!Ordinal_690
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_690(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_690[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_690(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x0U, "Ordinal_690[invalid_handle_scratch]");
    // shell32!Ordinal_703
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_703(FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_703[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_703(FromPtr<const char*>(kSampleAnsi), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_703[calib_typed_sized32]");
    // shell32!Ordinal_704
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_704(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_704[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_704(FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<void*>()), 0x0ULL, false, 0x0U, "Ordinal_704[calib_typed_scratch]");
    // shell32!Ordinal_713
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_713(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x3F0U, "Ordinal_713[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_713(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x3F0U, "Ordinal_713[invalid_handle_scratch]");
    // shell32!Ordinal_714
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_714(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3F0U, "Ordinal_714[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_714(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x3F0U, "Ordinal_714[sized_scratch_buf]");
    // shell32!Ordinal_748
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_748(bank.LiveWindow<HWND>(), FromBits<std::intptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_748[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_748(InvalidHwnd<HWND>(), FromBits<std::intptr_t>(1ULL)), 0x80004005ULL, false, 0x578U, "Ordinal_748[alt_flags_1]");
    // shell32!Ordinal_751
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_751(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x80070005ULL, false, 0x0U, "Ordinal_751[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_751(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x80070005ULL, false, 0x0U, "Ordinal_751[alt_flags_invalid]");
    // shell32!Ordinal_752
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_752(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0xCBU, "Ordinal_752[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_752(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0xCBU, "Ordinal_752[invalid_handle_scratch]");
    // shell32!Ordinal_754
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_754(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x80004005ULL, false, 0x0U, "Ordinal_754[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_754(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x80004005ULL, false, 0x0U, "Ordinal_754[calib_inv_h_sized32]");
    // shell32!Ordinal_755
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_755(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "Ordinal_755[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_755(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide)), 0x1ULL, false, 0x0U, "Ordinal_755[invalid_handle_scratch]");
    // shell32!Ordinal_758
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_758(FromBits<void**>(0ULL), FromBits<void*>(0ULL)), 0x80004003ULL, false, 0x0U, "Ordinal_758[null_zero]");
    // shell32!Ordinal_765
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_765(FromBits<std::uint32_t>(1ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(3U)), 0x80004005ULL, false, 0x0U, "Ordinal_765[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_765(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(3U)), 0x80004005ULL, false, 0x0U, "Ordinal_765[alt_flags_invalid]");
    // shell32!Ordinal_767
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_767(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(16ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004001ULL, false, 0x0U, "Ordinal_767[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_767(bank.SizedStruct<const void*>(0U, 32U), FromBits<std::uint32_t>(16ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(3U, 32U)), 0x80004001ULL, false, 0x0U, "Ordinal_767[calib_typed_sized32]");
    // shell32!Ordinal_778
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_778(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<void**>(3U)), 0x80004005ULL, false, 0x0U, "Ordinal_778[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_778(FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<const void*>(2U, 32U), bank.SizedStruct<void**>(3U, 32U)), 0x80004005ULL, false, 0x0U, "Ordinal_778[calib_typed_sized32]");
    // shell32!Ordinal_779
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_779(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x0ULL, false, 0x0U, "Ordinal_779[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_779(bank.SizedStruct<const std::uint16_t*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_779[calib_typed_sized32]");
    // shell32!Ordinal_782
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_782(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(1ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::uint16_t*>(4U), bank.Scratch<const std::uint16_t*>(5U), bank.Scratch<const std::uint16_t*>(6U), FromBits<std::int32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_782[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_782(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::uint16_t*>(4U), bank.Scratch<const std::uint16_t*>(5U), bank.Scratch<const std::uint16_t*>(6U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070057ULL, false, 0x582U, "Ordinal_782[alt_flags_invalid]");
    // shell32!Ordinal_810
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_810(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<char*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_810[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_810(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(3U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint16_t*>(5U), FromBits<std::uintptr_t>(0ULL)), 0x800703EEULL, false, 0x0U, "Ordinal_810[invalid_handle_scratch]");
}

TEST(Func_Cap3_Shell32, Group_04)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!Ordinal_811
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_811(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL)), 0x80070003ULL, false, 0x2U, "Ordinal_811[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_811(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070003ULL, false, 0x2U, "Ordinal_811[null_zero]");
    // shell32!Ordinal_813
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_813(FromBits<std::uint16_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_813[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_813(bank.Scratch<std::uint16_t*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_813[calib_typed_scratch]");
    // shell32!Ordinal_816
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_816(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "Ordinal_816[alt_flags_invalid]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_816(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "Ordinal_816[alt_flags_invalid]");
#endif
    // shell32!Ordinal_817
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_817(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.SizedStruct<const std::uint16_t*>(3U, 256U), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void**>(5U)), 0x80020008ULL, false, 0x0U, "Ordinal_817[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_817(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<const void*>(2U), bank.Scratch<const std::uint16_t*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<void**>(5U)), 0x80004002ULL, false, 0x0U, "Ordinal_817[alt_flags_1]");
    // shell32!Ordinal_825
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_825(FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(1U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "Ordinal_825[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_825(FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(3U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "Ordinal_825[alt_flags_1]");
    // shell32!Ordinal_831
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_831(bank.Scratch<void*>(0U), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_831[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_831(bank.Scratch<void*>(0U), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<const std::uint16_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_831[invalid_handle_scratch]");
    // shell32!Ordinal_833
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_833(FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_833[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_833(FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_833[calib_typed_sized32]");
    // shell32!Ordinal_840
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_840(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_840[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_840(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_840[invalid_handle_scratch]");
    // shell32!Ordinal_847
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_847(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void**>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "Ordinal_847[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_847(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void**>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<const void*>(4U, 32U), bank.SizedStruct<void**>(5U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_847[calib_typed_sized32]");
    // shell32!Ordinal_849
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_849(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "Ordinal_849[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_849(bank.Scratch<const void*>(0U), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "Ordinal_849[invalid_handle_scratch]");
    // shell32!Ordinal_853
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_853(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_853[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_853(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_853[alt_flags_1]");
    // shell32!Ordinal_859
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_859(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_859[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_859(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_859[calib_typed_sized32]");
    // shell32!Ordinal_860
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_860(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80070539ULL, false, 0x539U, "Ordinal_860[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_860(FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80070539ULL, false, 0x539U, "Ordinal_860[calib_typed_sized32]");
    // shell32!Ordinal_862
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_862(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x0U, "Ordinal_862[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_862(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x0U, "Ordinal_862[invalid_handle_scratch]");
    // shell32!Ordinal_864
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_864(FromBits<HICON>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(2U)), 0x8007057AULL, false, 0x57AU, "Ordinal_864[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_864(FromBits<HICON>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U)), 0x8007057AULL, false, 0x57AU, "Ordinal_864[alt_flags_invalid]");
    // shell32!Ordinal_865
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_865(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_865[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_865(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_865[null_zero]");
    // shell32!Ordinal_870
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_870(), 0x0ULL, false, 0x57U, "Ordinal_870[zero_arg_idempotent]");
    // shell32!Ordinal_871
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_871(), 0x0ULL, false, 0x57U, "Ordinal_871[zero_arg_idempotent]");
    // shell32!Ordinal_880
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_880(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80004002ULL, false, 0x0U, "Ordinal_880[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_880(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_880[null_zero]");
    // shell32!Ordinal_881
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_881(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "Ordinal_881[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_881(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void**>(4U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_881[calib_typed_sized32]");
    // shell32!Ordinal_882
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_882(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>()), 0x80070057ULL, false, 0x0U, "Ordinal_882[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_882(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>()), 0x80070057ULL, false, 0x0U, "Ordinal_882[invalid_handle_scratch]");
    // shell32!Ordinal_883
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_883(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint32_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_883[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_883(bank.SizedStruct<const std::uint16_t*>(0U, 32U), bank.Scratch<std::uint16_t*>(1U), bank.SizedStruct<std::uint32_t*>(2U, 32U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_883[calib_typed_sized32]");
    // shell32!Ordinal_884
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_884(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_884[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_884(FromBits<HWND>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_884[null_zero]");
    // shell32!Ordinal_885
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_885(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_885[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_885(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_885[null_zero]");
    // shell32!Ordinal_888
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_888(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_888[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_888(InvalidHwnd<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_888[invalid_handle_scratch]");
}

TEST(Func_Cap3_Shell32, Group_05)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!Ordinal_891
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_891(FromBits<void*>(0ULL)), 0x80004002ULL, false, 0x0U, "Ordinal_891[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_891(FromBits<void*>(0ULL)), 0x80004002ULL, false, 0x0U, "Ordinal_891[null_zero]");
#endif
    // shell32!Ordinal_893
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_893(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x8007007BULL, false, 0x578U, "Ordinal_893[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_893(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_893[null_zero]");
    // shell32!Ordinal_894
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_894(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_894[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_894(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_894[null_zero]");
#endif
    // shell32!Ordinal_899
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_899(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_899[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_899(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_899[alt_flags_invalid]");
    // shell32!Ordinal_904
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_904(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_904[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_904(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_904[alt_flags_invalid]");
    // shell32!Ordinal_905
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_905(FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_905[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_905(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_905[alt_flags_invalid]");
    // shell32!Ordinal_907
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_907(FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<std::int32_t*>(3U), bank.Scratch<void*>(4U)), { 0x0ULL, 0x80070057ULL, 0x80004005ULL }, "Ordinal_907[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_907(FromBits<std::int32_t>(1ULL), FromBits<std::size_t>(0ULL), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<std::int32_t*>(3U), bank.Scratch<void*>(4U)), { 0x0ULL, 0x80070057ULL, 0x80004005ULL }, "Ordinal_907[alt_flags_1]");
    // shell32!Ordinal_910
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_910(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const FILETIME*>(1U, 256U), bank.SizedStruct<const FILETIME*>(2U, 256U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_910[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_910(FromBits<std::uint32_t>(1ULL), bank.Scratch<const FILETIME*>(1U), bank.Scratch<const FILETIME*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_910[alt_flags_1]");
    // shell32!Ordinal_912
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_912(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<std::uint64_t*>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_912[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_912(FromBits<std::uint32_t>(1ULL), bank.Scratch<const std::uint16_t*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U), bank.Scratch<std::uint64_t*>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_912[alt_flags_1]");
    // shell32!Ordinal_916
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_916(bank.Scratch<std::uint64_t*>(0U)), { 0x0ULL, 0x8007007EULL }, "Ordinal_916[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_916(bank.Scratch<std::uint64_t*>(0U)), { 0x0ULL, 0x8007007EULL }, "Ordinal_916[invalid_handle_scratch]");
#endif
    // shell32!Ordinal_922
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_922(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_922[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_922(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_922[calib_typed_scratch]");
    // shell32!Ordinal_930
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_930(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_930[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_930(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_930[null_zero]");
    // shell32!Ordinal_932
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_932(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x80070057ULL, false, 0x0U, "Ordinal_932[sized_scratch_buf]");
    // shell32!Ordinal_933
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_933(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.SizedStruct<const std::uint16_t*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_933[sized_scratch_buf]");
    // shell32!Ordinal_939
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_939(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_939[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_939(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_939[alt_flags_invalid]");
    // shell32!Ordinal_2000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2000(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_2000[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2000(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_2000[alt_flags_invalid]");
    // shell32!Ordinal_2001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2001(), 0x0ULL, false, 0x0U, "Ordinal_2001[zero_arg_idempotent]");
    // shell32!Ordinal_2002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2002(), 0x0ULL, false, 0x0U, "Ordinal_2002[zero_arg_idempotent]");
    // shell32!AppCompat_RunDLLW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAppCompat_RunDLLW(FromBits<HWND>(0ULL), FromBits<HINSTANCE>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "AppCompat_RunDLLW[null_first_out_scratch]");
    // shell32!AssocCreateForClasses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocCreateForClasses(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "AssocCreateForClasses[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocCreateForClasses(bank.SizedStruct<const void*>(0U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(3U, 32U)), 0x80004002ULL, false, 0x0U, "AssocCreateForClasses[calib_typed_sized32]");
    // shell32!AssocGetDetailsOfPropKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocGetDetailsOfPropKey(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<std::int32_t*>(4U)), 0x80004005ULL, false, 0x0U, "AssocGetDetailsOfPropKey[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocGetDetailsOfPropKey(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<const void*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<std::int32_t*>(4U, 32U)), 0x80004005ULL, false, 0x0U, "AssocGetDetailsOfPropKey[calib_typed_sized32]");
    // shell32!CreateStorageItemFromPath_FullTrustCaller
    void* storageOut1 = nullptr;
    wchar_t badPath1[] = L"Z:\\__cbnt_nonexistent__\\missing.bin";
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_FullTrustCaller(badPath1, 0U, &kIUnknownIid, &storageOut1), "CreateStorageItemFromPath_FullTrustCaller[nonexistent]");
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_FullTrustCaller(badPath1, 1U, &kInvalidGuid, &storageOut1), "CreateStorageItemFromPath_FullTrustCaller[bad_iid]");
    // shell32!CreateStorageItemFromPath_FullTrustCaller_ForPackage
    void* storageOut2 = nullptr;
    wchar_t badPath2[] = L"Z:\\__cbnt_nonexistent__\\missing.bin";
    std::uint16_t badPkg2[4]{ 'C', 'b', 'n', 0U };
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(badPath2, 0U, badPkg2, &kIUnknownIid, &storageOut2), "CreateStorageItemFromPath_FullTrustCaller_ForPackage[nonexistent]");
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(badPath2, 1U, badPkg2, &kInvalidGuid, &storageOut2), "CreateStorageItemFromPath_FullTrustCaller_ForPackage[bad_iid]");
    // shell32!CreateStorageItemFromPath_PartialTrustCaller
    void* storageOut3 = nullptr;
    std::uint16_t badPkg3[4]{ 'C', 'b', 'n', 0U };
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_PartialTrustCaller(badPkg3, 0U, nullptr, &storageOut3), "CreateStorageItemFromPath_PartialTrustCaller[bad_path]");
    ExpectHrErr(API::InvokeCreateStorageItemFromPath_PartialTrustCaller(badPkg3, 0xFFFFFFFFU, nullptr, &storageOut3), "CreateStorageItemFromPath_PartialTrustCaller[bad_flags]");
    // shell32!DAD_AutoScroll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_AutoScroll(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U), bank.SizedStruct<const POINT*>(2U, 64U)), 0x0ULL, false, 0x0U, "DAD_AutoScroll[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_AutoScroll(InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<const POINT*>(0ULL)), 0x0ULL, false, 0x0U, "DAD_AutoScroll[calib_inv_h_zero]");
}

TEST(Func_Cap3_Shell32, Group_06)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!DAD_SetDragImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_SetDragImage(FromBits<void*>(1ULL), FromBits<POINT*>(0ULL)), 0x1ULL, false, 0x0U, "DAD_SetDragImage[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_SetDragImage(FromBits<void*>(0ULL), FromBits<POINT*>(0ULL)), 0x1ULL, false, 0x0U, "DAD_SetDragImage[calib_null_zero]");
    // shell32!DAD_ShowDragImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_ShowDragImage(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "DAD_ShowDragImage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDAD_ShowDragImage(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "DAD_ShowDragImage[alt_flags_invalid]");
    // shell32!DllCanUnloadNow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllCanUnloadNow(), 0x1ULL, false, 0x0U, "DllCanUnloadNow[zero_arg_idempotent]");
    // shell32!DllGetActivationFactory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetActivationFactory(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "DllGetActivationFactory[invalid_handle_scratch]");
    // shell32!DllGetVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetVersion(bank.Scratch<std::uint32_t*>(0U)), 0x80070057ULL, false, 0x0U, "DllGetVersion[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetVersion(FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "DllGetVersion[calib_null_zero]");
    // shell32!DllInstall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllInstall(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80004001ULL, false, 0x0U, "DllInstall[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllInstall(FromBits<std::int32_t>(1ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "DllInstall[null_ptr_flag1]");
    // shell32!DllRegisterServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllRegisterServer(), 0x0ULL, false, 0x0U, "DllRegisterServer[zero_arg_idempotent]");
    // shell32!DllUnregisterServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllUnregisterServer(), 0x0ULL, false, 0x0U, "DllUnregisterServer[zero_arg_idempotent]");
    // shell32!DoEnvironmentSubstW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDoEnvironmentSubstW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x10001ULL, false, 0x0U, "DoEnvironmentSubstW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDoEnvironmentSubstW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DoEnvironmentSubstW[invalid_handle_scratch]");
    // shell32!DragFinish
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragFinish(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DragFinish[calib_null_zero]");
    // shell32!DragQueryFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFile(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "DragQueryFile[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFile(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DragQueryFile[invalid_handle_scratch]");
    // shell32!DragQueryFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFileA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "DragQueryFileA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFileA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DragQueryFileA[invalid_handle_scratch]");
    // shell32!DragQueryFileAorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFileAorW(FromBits<HGLOBAL>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DragQueryFileAorW[null_zero]");
    // shell32!DragQueryFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFileW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "DragQueryFileW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryFileW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DragQueryFileW[invalid_handle_scratch]");
    // shell32!DragQueryPoint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryPoint(bank.Scratch<void*>(0U), bank.Scratch<POINT*>(1U)), 0x1ULL, false, 0x0U, "DragQueryPoint[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDragQueryPoint(FromBits<void*>(1ULL), FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x0U, "DragQueryPoint[arg0_one]");
    // shell32!DriveType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDriveType(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "DriveType[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDriveType(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "DriveType[alt_flags_invalid]");
    // shell32!DuplicateIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateIcon(FromBits<HINSTANCE>(0ULL), FromBits<HICON>(0ULL)), 0x0ULL, false, 0x57AU, "DuplicateIcon[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDuplicateIcon(InvalidHandle<HINSTANCE>(), InvalidHwnd<HICON>()), 0x0ULL, false, 0x57AU, "DuplicateIcon[calib_invalid_handle_scratch]");
    // shell32!ExtractIconA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconA(bank.LiveModule<HINSTANCE>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ExtractIconA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconA(InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ExtractIconA[invalid_handle_scratch]");
    // shell32!ExtractIconEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconEx(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ExtractIconEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconEx(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "ExtractIconEx[invalid_handle_scratch]");
    // shell32!ExtractIconExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconExA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<HICON*>(0ULL), FromBits<HICON*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ExtractIconExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconExA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<HICON*>(2U), bank.Scratch<HICON*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "ExtractIconExA[invalid_handle_scratch]");
    // shell32!ExtractIconW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconW(bank.LiveModule<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ExtractIconW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtractIconW(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ExtractIconW[invalid_handle_scratch]");
    // shell32!GetCurrentProcessExplicitAppUserModelID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentProcessExplicitAppUserModelID(bank.Scratch<wchar_t**>(0U)), 0x80004005ULL, false, 0x0U, "GetCurrentProcessExplicitAppUserModelID[calib_scratch_zero_len]");
    // shell32!GetFileNameFromBrowse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileNameFromBrowse(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetFileNameFromBrowse[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFileNameFromBrowse(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetFileNameFromBrowse[null_ptr_flag1]");
    // shell32!GetSystemPersistedStorageItemList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemPersistedStorageItemList(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(1U)), 0x80070057ULL, false, 0x3F0U, "GetSystemPersistedStorageItemList[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemPersistedStorageItemList(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint64_t*>(1U)), 0x80070057ULL, false, 0x3F0U, "GetSystemPersistedStorageItemList[alt_flags_invalid]");
    // shell32!ILClone
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILClone(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILClone[calib_null_zero]");
}

TEST(Func_Cap3_Shell32, Group_07)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!ILCloneFirst
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILCloneFirst(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILCloneFirst[calib_null_zero]");
    // shell32!ILCombine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILCombine(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILCombine[calib_null_zero]");
    // shell32!ILCreateFromPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILCreateFromPath(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILCreateFromPath[calib_null_zero]");
    // shell32!ILCreateFromPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILCreateFromPathA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x2U, "ILCreateFromPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILCreateFromPathA(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x2U, "ILCreateFromPathA[sized_scratch_buf]");
    // shell32!ILFindChild
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILFindChild(FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILFindChild[calib_null_zero]");
    // shell32!ILFindLastID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILFindLastID(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILFindLastID[calib_null_zero]");
    // shell32!ILGetNext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILGetNext(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "ILGetNext[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILGetNext(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "ILGetNext[calib_null_zero]");
    // shell32!ILGetSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILGetSize(bank.SizedStruct<const void*>(0U, 256U)), 0x102ULL, false, 0x0U, "ILGetSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILGetSize(bank.Scratch<const void*>(0U)), 0x2ULL, false, 0x0U, "ILGetSize[invalid_handle_scratch]");
    // shell32!ILIsParent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILIsParent(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ILIsParent[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILIsParent(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ILIsParent[invalid_handle_scratch]");
    // shell32!ILRemoveLastID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeILRemoveLastID(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ILRemoveLastID[calib_null_zero]");
    // shell32!InitNetworkAddressControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitNetworkAddressControl(), 0x1ULL, false, 0x0U, "InitNetworkAddressControl[zero_arg_idempotent]");
    // shell32!InternalExtractIconListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalExtractIconListA(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "InternalExtractIconListA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalExtractIconListA(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "InternalExtractIconListA[invalid_handle_scratch]");
    // shell32!InternalExtractIconListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalExtractIconListW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kSampleWide), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "InternalExtractIconListW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalExtractIconListW(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::int32_t*>(2U, 0ULL)), 0x0ULL, false, 0x0U, "InternalExtractIconListW[invalid_handle_scratch]");
    // shell32!IsDesktopExplorerProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDesktopExplorerProcess(), 0x0ULL, false, 0x0U, "IsDesktopExplorerProcess[calib_zero_arg]");
    // shell32!IsLFNDrive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDrive(FromPtr<const wchar_t*>(kEmptyWide)), 0x1ULL, false, 0x0U, "IsLFNDrive[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDrive(FromBits<const wchar_t*>(0ULL)), 0x1ULL, false, 0x0U, "IsLFNDrive[calib_null_zero]");
    // shell32!IsLFNDriveA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDriveA(FromPtr<const char*>(kEmptyAnsi)), 0x1ULL, false, 0x0U, "IsLFNDriveA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDriveA(FromBits<const char*>(0ULL)), 0x1ULL, false, 0x0U, "IsLFNDriveA[calib_null_zero]");
    // shell32!IsLFNDriveW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDriveW(FromPtr<const wchar_t*>(kEmptyWide)), 0x1ULL, false, 0x0U, "IsLFNDriveW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsLFNDriveW(FromBits<const wchar_t*>(0ULL)), 0x1ULL, false, 0x0U, "IsLFNDriveW[calib_null_zero]");
    // shell32!IsNetDrive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsNetDrive(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "IsNetDrive[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsNetDrive(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsNetDrive[calib_scalar_neg42]");
    // shell32!IsProcessAnExplorer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsProcessAnExplorer(), 0x0ULL, false, 0x0U, "IsProcessAnExplorer[calib_zero_arg]");
    // shell32!IsUserAnAdmin
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsUserAnAdmin(), { 0x0ULL, 0x1ULL }, "IsUserAnAdmin[calib_zero_arg]");
    // shell32!OpenRegStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenRegStream(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "OpenRegStream[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenRegStream(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "OpenRegStream[calib_invalid_handle_scratch]");
    // shell32!PathCleanupSpec
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCleanupSpec(FromBits<const wchar_t*>(0ULL), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "PathCleanupSpec[null_first_out_scratch]");
    // shell32!PathGetShortPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathGetShortPath(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "PathGetShortPath[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathGetShortPath(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x3U, "PathGetShortPath[calib_scratch_zero_len]");
    // shell32!PathIsSlowA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSlowA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSlowA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSlowA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSlowA[calib_null_zero]");
    // shell32!PathIsSlowW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSlowW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSlowW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSlowW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSlowW[calib_null_zero]");
}

TEST(Func_Cap3_Shell32, Group_08)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!PathMakeUniqueName
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeUniqueName(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "PathMakeUniqueName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeUniqueName(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathMakeUniqueName[invalid_handle_scratch]");
    // shell32!PathQualify
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathQualify(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x0U, "PathQualify[calib_scratch_zero_len]");
    // shell32!PathYetAnotherMakeUniqueName
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathYetAnotherMakeUniqueName(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide)), 0x1ULL, false, 0x0U, "PathYetAnotherMakeUniqueName[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathYetAnotherMakeUniqueName(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathYetAnotherMakeUniqueName[calib_null_zero]");
    // shell32!PifMgr_GetProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokePifMgr_GetProperties(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PifMgr_GetProperties[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePifMgr_GetProperties(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PifMgr_GetProperties[calib_invalid_handle_scratch]");
    // shell32!PifMgr_SetProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokePifMgr_SetProperties(FromBits<HANDLE>(0ULL), FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PifMgr_SetProperties[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePifMgr_SetProperties(InvalidHandle<HANDLE>(), FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PifMgr_SetProperties[calib_invalid_handle_zero]");
    // shell32!RealDriveType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealDriveType(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "RealDriveType[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealDriveType(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "RealDriveType[alt_flags_invalid]");
    // shell32!SHAddDefaultPropertiesByExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAddDefaultPropertiesByExt(FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070483ULL, false, 0x0U, "SHAddDefaultPropertiesByExt[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAddDefaultPropertiesByExt(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "SHAddDefaultPropertiesByExt[invalid_handle_scratch]");
    // shell32!SHAlloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAlloc(FromBits<std::size_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x8U, "SHAlloc[arg0_neg42]");
    // shell32!SHAssocEnumHandlersForProtocolByApplication
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAssocEnumHandlersForProtocolByApplication(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80070483ULL, false, 0x12AU, "SHAssocEnumHandlersForProtocolByApplication[invalid_handle_scratch]");
    // shell32!SHBindToParent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHBindToParent(bank.SizedStruct<const void*>(0U, 256U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U), bank.Scratch<void*>(3U)), 0x80004002ULL, false, 0x0U, "SHBindToParent[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHBindToParent(bank.Scratch<const void*>(0U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U), bank.Scratch<void*>(3U)), 0x80004002ULL, false, 0x0U, "SHBindToParent[invalid_handle_scratch]");
    // shell32!SHCoCreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstance(FromPtr<const wchar_t*>(kAlphaWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstance[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstance(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstance[invalid_handle_scratch]");
    // shell32!SHCoCreateInstanceWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstanceWorker(FromPtr<const wchar_t*>(kAlphaWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstanceWorker[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCoCreateInstanceWorker(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x800401F3ULL, false, 0x0U, "SHCoCreateInstanceWorker[invalid_handle_scratch]");
    // shell32!SHCreateAssociationRegistration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateAssociationRegistration(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "SHCreateAssociationRegistration[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateAssociationRegistration(InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(1U, 32U)), 0x80004002ULL, false, 0x0U, "SHCreateAssociationRegistration[calib_typed_sized32]");
    // shell32!SHCreateDataObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDataObject(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "SHCreateDataObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDataObject(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "SHCreateDataObject[calib_typed_scratch]");
    // shell32!SHCreateDefaultExtractIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDefaultExtractIcon(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "SHCreateDefaultExtractIcon[invalid_handle_scratch]");
    // shell32!SHCreateDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectory(bank.LiveWindow<HWND>(), FromPtr<const wchar_t*>(kSampleWide)), 0xA1ULL, false, 0xA1U, "SHCreateDirectory[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectory(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide)), 0xA1ULL, false, 0xA1U, "SHCreateDirectory[invalid_handle_scratch]");
    // shell32!SHCreateDirectoryExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectoryExA(bank.LiveWindow<HWND>(), FromPtr<const char*>(kSampleAnsi), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0xA1ULL, false, 0xA1U, "SHCreateDirectoryExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectoryExA(InvalidHwnd<HWND>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const SECURITY_ATTRIBUTES*>(2U)), 0xA1ULL, false, 0xA1U, "SHCreateDirectoryExA[invalid_handle_scratch]");
    // shell32!SHCreateDirectoryExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectoryExW(bank.LiveWindow<HWND>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<const SECURITY_ATTRIBUTES*>(0ULL)), 0xA1ULL, false, 0xA1U, "SHCreateDirectoryExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateDirectoryExW(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const SECURITY_ATTRIBUTES*>(2U)), 0xA1ULL, false, 0xA1U, "SHCreateDirectoryExW[invalid_handle_scratch]");
    // shell32!SHCreateFileExtractIconW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateFileExtractIconW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "SHCreateFileExtractIconW[sized_scratch_buf]");
    // shell32!SHCreateItemFromIDList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateItemFromIDList(bank.Scratch<const void*>(0U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "SHCreateItemFromIDList[invalid_handle_scratch]");
    // shell32!SHCreateItemInKnownFolder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateItemInKnownFolder(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80070002ULL, false, 0x3F0U, "SHCreateItemInKnownFolder[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateItemInKnownFolder(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80070002ULL, false, 0x3F0U, "SHCreateItemInKnownFolder[calib_typed_scratch]");
    // shell32!SHCreateProcessAsUserW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateProcessAsUserW(FromBits<void*>(0ULL)), 0x0ULL, false, 0x1U, "SHCreateProcessAsUserW[null_zero]");
    // shell32!SHCreateQueryCancelAutoPlayMoniker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateQueryCancelAutoPlayMoniker(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHCreateQueryCancelAutoPlayMoniker[calib_null_zero]");
    // shell32!SHCreateShellFolderView
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellFolderView(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "SHCreateShellFolderView[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellFolderView(bank.Scratch<const void*>(0U), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "SHCreateShellFolderView[calib_typed_scratch]");
    // shell32!SHCreateShellFolderViewEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellFolderViewEx(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x8000FFFFULL, false, 0x0U, "SHCreateShellFolderViewEx[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellFolderViewEx(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void**>(1U, 32U)), 0x8000FFFFULL, false, 0x0U, "SHCreateShellFolderViewEx[calib_typed_sized32]");
}

TEST(Func_Cap3_Shell32, Group_09)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!SHCreateShellItemArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellItemArray(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "SHCreateShellItemArray[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellItemArray(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "SHCreateShellItemArray[invalid_handle_scratch]");
    // shell32!SHCreateShellItemArrayFromIDLists
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellItemArrayFromIDLists(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "SHCreateShellItemArrayFromIDLists[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateShellItemArrayFromIDLists(FromBits<std::uint32_t>(1ULL), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x8007000EULL, false, 0x0U, "SHCreateShellItemArrayFromIDLists[alt_flags_1]");
    // shell32!SHDoDragDrop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDoDragDrop(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHDoDragDrop[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDoDragDrop(FromBits<HWND>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHDoDragDrop[null_zero]");
    // shell32!SHELL32_CDBurn_DriveSupportedForDataBurn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_DriveSupportedForDataBurn(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_DriveSupportedForDataBurn[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_DriveSupportedForDataBurn(bank.Scratch<const std::uint16_t*>(0U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_DriveSupportedForDataBurn[invalid_handle_scratch]");
    // shell32!SHELL32_CDBurn_Erase
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_Erase(FromBits<std::uint32_t>(1ULL)), 0x80004005ULL, false, 0x2U, "SHELL32_CDBurn_Erase[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_Erase(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80004005ULL, false, 0x0U, "SHELL32_CDBurn_Erase[alt_flags_invalid]");
    // shell32!SHELL32_CDBurn_GetCDInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetCDInfo(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x80070002ULL, false, 0x0U, "SHELL32_CDBurn_GetCDInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetCDInfo(bank.Scratch<const std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x80070002ULL, false, 0x0U, "SHELL32_CDBurn_GetCDInfo[invalid_handle_scratch]");
    // shell32!SHELL32_CDBurn_GetLiveFSDiscInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetLiveFSDiscInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::int32_t*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x80004005ULL, false, 0x2U, "SHELL32_CDBurn_GetLiveFSDiscInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetLiveFSDiscInfo(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::int32_t*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x80004005ULL, false, 0x0U, "SHELL32_CDBurn_GetLiveFSDiscInfo[alt_flags_invalid]");
    // shell32!SHELL32_CDBurn_GetTaskInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetTaskInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::int32_t*>(1U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<std::int32_t*>(3U), bank.Scratch<std::int32_t*>(4U)), 0x80004005ULL, false, 0x2U, "SHELL32_CDBurn_GetTaskInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_GetTaskInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(1U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<std::int32_t*>(3U), bank.Scratch<std::int32_t*>(4U)), 0x80004005ULL, false, 0x2U, "SHELL32_CDBurn_GetTaskInfo[invalid_handle_scratch]");
    // shell32!SHELL32_CDBurn_IsBlankDisc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsBlankDisc(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_IsBlankDisc[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsBlankDisc(bank.Scratch<const std::uint16_t*>(0U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_IsBlankDisc[invalid_handle_scratch]");
    // shell32!SHELL32_CDBurn_IsBlankDisc2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsBlankDisc2(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x2U, "SHELL32_CDBurn_IsBlankDisc2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsBlankDisc2(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_IsBlankDisc2[alt_flags_invalid]");
    // shell32!SHELL32_CDBurn_IsLiveFS
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsLiveFS(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x2U, "SHELL32_CDBurn_IsLiveFS[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_IsLiveFS(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_IsLiveFS[alt_flags_invalid]");
    // shell32!SHELL32_CDBurn_OnDeviceChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnDeviceChange(FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x36B7U, "SHELL32_CDBurn_OnDeviceChange[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnDeviceChange(FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_CDBurn_OnDeviceChange[invalid_handle_scratch]");
    // shell32!SHELL32_CDBurn_OnEject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnEject(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x80004005ULL, false, 0x2U, "SHELL32_CDBurn_OnEject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnEject(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070057ULL, false, 0x0U, "SHELL32_CDBurn_OnEject[alt_flags_invalid]");
    // shell32!SHELL32_CDBurn_OnMediaChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnMediaChange(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 256U)), 0x80004005ULL, false, 0x0U, "SHELL32_CDBurn_OnMediaChange[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CDBurn_OnMediaChange(FromBits<std::int32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL)), 0x80004005ULL, false, 0x0U, "SHELL32_CDBurn_OnMediaChange[calib_null_zero]");
    // shell32!SHELL32_CFillPropertiesTask_CreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CFillPropertiesTask_CreateInstance(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void**>(3U)), 0x80004001ULL, false, 0x0U, "SHELL32_CFillPropertiesTask_CreateInstance[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CFillPropertiesTask_CreateInstance(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void**>(3U, 32U)), 0x80004001ULL, false, 0x0U, "SHELL32_CFillPropertiesTask_CreateInstance[calib_typed_sized32]");
    // shell32!SHELL32_CLocationFolderUI_CreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CLocationFolderUI_CreateInstance(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHELL32_CLocationFolderUI_CreateInstance[null_zero]");
    // shell32!SHELL32_CMountPoint_DoAutorun
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CMountPoint_DoAutorun(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "SHELL32_CMountPoint_DoAutorun[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CMountPoint_DoAutorun(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_CMountPoint_DoAutorun[invalid_handle_scratch]");
    // shell32!SHELL32_CMountPoint_WantAutorunUI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CMountPoint_WantAutorunUI(bank.Scratch<const std::uint16_t*>(0U)), 0x0ULL, false, 0x0U, "SHELL32_CMountPoint_WantAutorunUI[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CMountPoint_WantAutorunUI(FromBits<const std::uint16_t*>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_CMountPoint_WantAutorunUI[null_zero]");
    // shell32!SHELL32_CMountPoint_WantAutorunUIGetReady
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHELL32_CMountPoint_WantAutorunUIGetReady(FromBits<std::int32_t>(1ULL)), { 0x7FFC60F6DF00ULL, 0x74B224C8ULL }, "SHELL32_CMountPoint_WantAutorunUIGetReady[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHELL32_CMountPoint_WantAutorunUIGetReady(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), { 0x7FFC60F6DF00ULL, 0x74B224C8ULL }, "SHELL32_CMountPoint_WantAutorunUIGetReady[alt_flags_invalid]");
    // shell32!SHELL32_CPL_CategoryIdArrayFromVariant
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_CategoryIdArrayFromVariant(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_CPL_CategoryIdArrayFromVariant[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_CategoryIdArrayFromVariant(bank.SizedStruct<const void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "SHELL32_CPL_CategoryIdArrayFromVariant[calib_typed_sized32]");
    // shell32!SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey(FromBits<const wchar_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL)), 0x0ULL, false, 0x57U, "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const std::uint16_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey[calib_typed_scratch]");
    // shell32!SHELL32_CPL_ModifyWowDisplayName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_ModifyWowDisplayName(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL)), 0x8007007AULL, false, 0x0U, "SHELL32_CPL_ModifyWowDisplayName[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CPL_ModifyWowDisplayName(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070057ULL, false, 0x0U, "SHELL32_CPL_ModifyWowDisplayName[alt_flags_invalid]");
    // shell32!SHELL32_CRecentDocsContextMenu_CreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CRecentDocsContextMenu_CreateInstance(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "SHELL32_CRecentDocsContextMenu_CreateInstance[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CRecentDocsContextMenu_CreateInstance(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80004002ULL, false, 0x0U, "SHELL32_CRecentDocsContextMenu_CreateInstance[calib_typed_sized32]");
    // shell32!SHELL32_CTransferConfirmation_CreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CTransferConfirmation_CreateInstance(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void**>(0ULL)), 0x80004003ULL, false, 0x0U, "SHELL32_CTransferConfirmation_CreateInstance[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CTransferConfirmation_CreateInstance(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "SHELL32_CTransferConfirmation_CreateInstance[calib_typed_scratch]");
    // shell32!SHELL32_CallFileCopyHooks
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CallFileCopyHooks(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x6ULL, false, 0x7FU, "SHELL32_CallFileCopyHooks[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CallFileCopyHooks(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x6ULL, false, 0x0U, "SHELL32_CallFileCopyHooks[null_ptr_flag1]");
}

TEST(Func_Cap3_Shell32, Group_10)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!SHELL32_CloseAutoplayPrompt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CloseAutoplayPrompt(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_CloseAutoplayPrompt[null_zero]");
    // shell32!SHELL32_CommandLineFromMsiDescriptor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CommandLineFromMsiDescriptor(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "SHELL32_CommandLineFromMsiDescriptor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CommandLineFromMsiDescriptor(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x57ULL, false, 0x0U, "SHELL32_CommandLineFromMsiDescriptor[invalid_handle_scratch]");
    // shell32!SHELL32_CopySecondaryTiles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CopySecondaryTiles(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_CopySecondaryTiles[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CopySecondaryTiles(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "SHELL32_CopySecondaryTiles[calib_typed_scratch]");
    // shell32!SHELL32_CreateConfirmationInterrupt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateConfirmationInterrupt(bank.Scratch<const void*>(0U), InvalidGuidPtr<const void*>(), bank.Scratch<void**>(2U)), 0x80004005ULL, false, 0x0U, "SHELL32_CreateConfirmationInterrupt[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateConfirmationInterrupt(bank.SizedStruct<const void*>(0U, 32U), InvalidGuidPtr<const void*>(), bank.SizedStruct<void**>(2U, 32U)), 0x80004005ULL, false, 0x0U, "SHELL32_CreateConfirmationInterrupt[calib_typed_sized32]");
    // shell32!SHELL32_CreateConflictInterrupt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateConflictInterrupt(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), InvalidGuidPtr<const void*>(), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "SHELL32_CreateConflictInterrupt[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateConflictInterrupt(bank.SizedStruct<const void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), InvalidGuidPtr<const void*>(), bank.SizedStruct<void**>(4U, 32U)), 0x80070057ULL, false, 0x0U, "SHELL32_CreateConflictInterrupt[calib_typed_sized32]");
    // shell32!SHELL32_CreateDefaultOperationDataProvider
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateDefaultOperationDataProvider(InvalidGuidPtr<void*>(), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "SHELL32_CreateDefaultOperationDataProvider[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateDefaultOperationDataProvider(InvalidGuidPtr<void*>(), bank.SizedStruct<void**>(1U, 32U)), 0x80004002ULL, false, 0x0U, "SHELL32_CreateDefaultOperationDataProvider[calib_typed_sized32]");
    // shell32!SHELL32_CreateQosRecorder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateQosRecorder(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80004001ULL, false, 0x0U, "SHELL32_CreateQosRecorder[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateQosRecorder(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80004001ULL, false, 0x0U, "SHELL32_CreateQosRecorder[calib_typed_sized32]");
    // shell32!SHELL32_CreateSharePointView
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateSharePointView(FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070003ULL, false, 0x3U, "SHELL32_CreateSharePointView[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_CreateSharePointView(bank.Scratch<wchar_t*>(0U), InvalidGuidPtr<void*>(), bank.Scratch<void**>(2U)), 0x80070003ULL, false, 0x3U, "SHELL32_CreateSharePointView[calib_typed_scratch]");
    // shell32!SHELL32_EncryptDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_EncryptDirectory(bank.SizedStruct<const std::uint16_t*>(0U, 256U)), 0x0ULL, false, 0x6U, "SHELL32_EncryptDirectory[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_EncryptDirectory(bank.Scratch<const std::uint16_t*>(0U)), 0x0ULL, false, 0x6U, "SHELL32_EncryptDirectory[invalid_handle_scratch]");
    // shell32!SHELL32_GetDPIAdjustedLogicalSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetDPIAdjustedLogicalSize(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_GetDPIAdjustedLogicalSize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetDPIAdjustedLogicalSize(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_GetDPIAdjustedLogicalSize[null_zero]");
    // shell32!SHELL32_GetDiskCleanupPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetDiskCleanupPath(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHELL32_GetDiskCleanupPath[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetDiskCleanupPath(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "SHELL32_GetDiskCleanupPath[null_ptr_flag1]");
    // shell32!SHELL32_GetRatingBucket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetRatingBucket(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_GetRatingBucket[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetRatingBucket(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_GetRatingBucket[calib_scratch_zero_len]");
    // shell32!SHELL32_GetSqmableFileName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetSqmableFileName(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_GetSqmableFileName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_GetSqmableFileName(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "SHELL32_GetSqmableFileName[calib_typed_scratch]");
    // shell32!SHELL32_IconCache_ExpandEnvAndSearchPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SHELL32_IconCache_ExpandEnvAndSearchPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SHELL32_IconCache_ExpandEnvAndSearchPath[null_zero]");
    // shell32!SHELL32_IsGetKeyboardLayoutPresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IsGetKeyboardLayoutPresent(), 0x1ULL, false, 0x0U, "SHELL32_IsGetKeyboardLayoutPresent[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IsGetKeyboardLayoutPresent(), 0x1ULL, false, 0x0U, "SHELL32_IsGetKeyboardLayoutPresent[zero_arg_idempotent_repeat]");
    // shell32!SHELL32_IsSystemUpgradeInProgress
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IsSystemUpgradeInProgress(), 0x0ULL, false, 0x0U, "SHELL32_IsSystemUpgradeInProgress[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IsSystemUpgradeInProgress(), 0x0ULL, false, 0x0U, "SHELL32_IsSystemUpgradeInProgress[zero_arg_idempotent_repeat]");
    // shell32!SHELL32_IsValidLinkInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_IsValidLinkInfo(FromBits<HLOCAL>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_IsValidLinkInfo[null_zero]");
    // shell32!SHELL32_LegacyEnumSpecialTasksByType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_LegacyEnumSpecialTasksByType(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "SHELL32_LegacyEnumSpecialTasksByType[alt_flags_invalid]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_LegacyEnumSpecialTasksByType(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "SHELL32_LegacyEnumSpecialTasksByType[alt_flags_invalid]");
#endif
    // shell32!SHELL32_NormalizeRating
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_NormalizeRating(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_NormalizeRating[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_NormalizeRating(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "SHELL32_NormalizeRating[calib_scratch_zero_len]");
    // shell32!SHELL32_NotifyLinkTrackingServiceOfMove
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_NotifyLinkTrackingServiceOfMove(InvalidHandle<HANDLE>(), FromBits<const wchar_t*>(0ULL), InvalidHandle<HANDLE>(), FromBits<const wchar_t*>(0ULL)), 0x8007007BULL, false, 0x0U, "SHELL32_NotifyLinkTrackingServiceOfMove[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_NotifyLinkTrackingServiceOfMove(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x8007007BULL, false, 0x0U, "SHELL32_NotifyLinkTrackingServiceOfMove[calib_invalid_handle_scratch]");
    // shell32!SHELL32_PifMgr_CloseProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_CloseProperties(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_PifMgr_CloseProperties[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_CloseProperties(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x12345678ULL, false, 0x0U, "SHELL32_PifMgr_CloseProperties[calib_invalid_handle_zero]");
    // shell32!SHELL32_PifMgr_GetProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_GetProperties(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SHELL32_PifMgr_GetProperties[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_GetProperties(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_PifMgr_GetProperties[calib_null_zero]");
    // shell32!SHELL32_PifMgr_SetProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_SetProperties(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SHELL32_PifMgr_SetProperties[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_PifMgr_SetProperties(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_PifMgr_SetProperties[calib_null_zero]");
    // shell32!SHELL32_Printjob_GetPidl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_Printjob_GetPidl(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3F0U, "SHELL32_Printjob_GetPidl[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_Printjob_GetPidl(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3F0U, "SHELL32_Printjob_GetPidl[null_zero]");
#endif
    // shell32!SHELL32_SHDuplicateEncryptionInfoFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHDuplicateEncryptionInfoFile(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 256U)), 0x57ULL, false, 0x0U, "SHELL32_SHDuplicateEncryptionInfoFile[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHDuplicateEncryptionInfoFile(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U)), 0x57ULL, false, 0x0U, "SHELL32_SHDuplicateEncryptionInfoFile[calib_typed_sized32]");
}

TEST(Func_Cap3_Shell32, Group_11)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!SHELL32_SHGetUserNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHGetUserNameW(bank.Scratch<std::uint16_t*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x7AU, "SHELL32_SHGetUserNameW[invalid_handle_scratch]");
    // shell32!SHELL32_SHIsVirtualDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHIsVirtualDevice(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "SHELL32_SHIsVirtualDevice[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHIsVirtualDevice(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "SHELL32_SHIsVirtualDevice[null_zero]");
    // shell32!SHELL32_SHLogILFromFSIL
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SHLogILFromFSIL(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SHELL32_SHLogILFromFSIL[null_zero]");
    // shell32!SHELL32_SendToMenu_InvokeTargetedCommand
    ExpectExactOutcome(API::InvokeSHELL32_SendToMenu_InvokeTargetedCommand(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHELL32_SendToMenu_InvokeTargetedCommand[null_zero]");
    ExpectHrErr(API::InvokeSHELL32_SendToMenu_InvokeTargetedCommand(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), "SHELL32_SendToMenu_InvokeTargetedCommand[empty_verb]");
    // shell32!SHELL32_SendToMenu_VerifyTargetedCommand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SendToMenu_VerifyTargetedCommand(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHELL32_SendToMenu_VerifyTargetedCommand[size_query_zero_buf]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHELL32_SendToMenu_VerifyTargetedCommand(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHELL32_SendToMenu_VerifyTargetedCommand[size_query_zero_buf]");
#endif
    // shell32!SHEnumerateUnreadMailAccountsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumerateUnreadMailAccountsW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(kScratchBytes)), 0x80070006ULL, false, 0x0U, "SHEnumerateUnreadMailAccountsW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumerateUnreadMailAccountsW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(16ULL)), 0x80070006ULL, false, 0x0U, "SHEnumerateUnreadMailAccountsW[calib_inv_h_sized32]");
    // shell32!SHFreeNameMappings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHFreeNameMappings(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "SHFreeNameMappings[null_zero]");
    // shell32!SHGetAttributesFromDataObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetAttributesFromDataObject(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "SHGetAttributesFromDataObject[calib_null_zero]");
    // shell32!SHGetDataFromIDListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDataFromIDListA(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetDataFromIDListA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDataFromIDListA(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x80070057ULL, false, 0x0U, "SHGetDataFromIDListA[calib_scratch_cap_256]");
    // shell32!SHGetDataFromIDListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDataFromIDListW(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetDataFromIDListW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDataFromIDListW(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(kScratchBytes)), 0x80070057ULL, false, 0x0U, "SHGetDataFromIDListW[calib_scratch_cap_256]");
    // shell32!SHGetDiskFreeSpaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3U, "SHGetDiskFreeSpaceA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceA(FromBits<const char*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x3U, "SHGetDiskFreeSpaceA[null_first_out_scratch]");
    // shell32!SHGetDiskFreeSpaceExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceExA(FromBits<const char*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL)), 0x0ULL, false, 0x3U, "SHGetDiskFreeSpaceExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceExA(FromBits<const char*>(0ULL), bank.Scratch<ULARGE_INTEGER*>(1U), bank.Scratch<ULARGE_INTEGER*>(2U), bank.Scratch<ULARGE_INTEGER*>(3U)), 0x0ULL, false, 0x3U, "SHGetDiskFreeSpaceExA[null_first_out_scratch]");
    // shell32!SHGetDiskFreeSpaceExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceExW(FromBits<const wchar_t*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL)), 0x1ULL, false, 0x0U, "SHGetDiskFreeSpaceExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetDiskFreeSpaceExW(FromBits<const wchar_t*>(0ULL), bank.Scratch<ULARGE_INTEGER*>(1U), bank.Scratch<ULARGE_INTEGER*>(2U), bank.Scratch<ULARGE_INTEGER*>(3U)), 0x1ULL, false, 0x0U, "SHGetDiskFreeSpaceExW[null_first_out_scratch]");
    // shell32!SHGetFileInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfo(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetFileInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfo(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetFileInfo[invalid_handle_scratch]");
    // shell32!SHGetFileInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfoA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetFileInfoA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfoA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetFileInfoA[invalid_handle_scratch]");
    // shell32!SHGetFileInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfoW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetFileInfoW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFileInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetFileInfoW[invalid_handle_scratch]");
    // shell32!SHGetFolderPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathA(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetFolderPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(4U)), 0x80070006ULL, false, 0x0U, "SHGetFolderPathA[invalid_handle_scratch]");
    // shell32!SHGetFolderPathAndSubDirA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathAndSubDirA(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetFolderPathAndSubDirA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathAndSubDirA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(5U)), 0x80070006ULL, false, 0x6U, "SHGetFolderPathAndSubDirA[invalid_handle_scratch]");
    // shell32!SHGetFolderPathAndSubDirW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathAndSubDirW(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetFolderPathAndSubDirW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathAndSubDirW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(5U)), 0x80070006ULL, false, 0x6U, "SHGetFolderPathAndSubDirW[invalid_handle_scratch]");
    // shell32!SHGetFolderPathEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathEx(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidHandle<HANDLE>(), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80070057ULL, false, 0x0U, "SHGetFolderPathEx[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathEx(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<HANDLE>(0ULL), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uint32_t>(1ULL)), 0x80070002ULL, false, 0x0U, "SHGetFolderPathEx[opt_null_out]");
    // shell32!SHGetFolderPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathW(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetFolderPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetFolderPathW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U)), 0x80070006ULL, false, 0x0U, "SHGetFolderPathW[invalid_handle_scratch]");
    // shell32!SHGetImageList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetImageList(FromBits<std::int32_t>(1ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "SHGetImageList[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetImageList(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "SHGetImageList[alt_flags_invalid]");
    // shell32!SHGetKnownFolderIDList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetKnownFolderIDList(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetKnownFolderIDList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetKnownFolderIDList(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), bank.Scratch<void*>(3U)), 0x80070002ULL, false, 0x3F0U, "SHGetKnownFolderIDList[calib_scratch_cap_256]");
    // shell32!SHGetKnownFolderPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetKnownFolderPath(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.Scratch<wchar_t**>(3U)), 0x80070006ULL, false, 0x6U, "SHGetKnownFolderPath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetKnownFolderPath(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), InvalidHandle<HANDLE>(), bank.Scratch<wchar_t**>(3U)), 0x80070006ULL, false, 0x6U, "SHGetKnownFolderPath[alt_flags_1]");
    // shell32!SHGetLocalizedName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetLocalizedName(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070002ULL, false, 0x2U, "SHGetLocalizedName[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetLocalizedName(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x80070057ULL, false, 0x0U, "SHGetLocalizedName[invalid_handle_scratch]");
}

TEST(Func_Cap3_Shell32, Group_12)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!SHGetNameFromIDList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNameFromIDList(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t**>(2U)), 0x80070057ULL, false, 0x0U, "SHGetNameFromIDList[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNameFromIDList(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t**>(2U)), 0x0ULL, false, 0x2U, "SHGetNameFromIDList[alt_flags_1]");
    // shell32!SHGetNewLinkInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfo(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfo(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfo[invalid_handle_scratch]");
    // shell32!SHGetNewLinkInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfoA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfoA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfoA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfoA[invalid_handle_scratch]");
    // shell32!SHGetNewLinkInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfoW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetNewLinkInfoW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), bank.Scratch<std::int32_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHGetNewLinkInfoW[invalid_handle_scratch]");
    // shell32!SHGetPathFromIDList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDList(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<char*>(1U)), 0x0ULL, false, 0x0U, "SHGetPathFromIDList[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDList(bank.Scratch<const void*>(0U), bank.Scratch<char*>(1U)), 0x1ULL, false, 0x3F0U, "SHGetPathFromIDList[invalid_handle_scratch]");
    // shell32!SHGetPathFromIDListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDListA(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<char*>(1U)), 0x0ULL, false, 0x0U, "SHGetPathFromIDListA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDListA(bank.Scratch<const void*>(0U), bank.Scratch<char*>(1U)), 0x1ULL, false, 0x0U, "SHGetPathFromIDListA[invalid_handle_scratch]");
    // shell32!SHGetPathFromIDListEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDListEx(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetPathFromIDListEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPathFromIDListEx(bank.Scratch<const void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetPathFromIDListEx[invalid_handle_scratch]");
    // shell32!SHGetPropertyStoreForWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPropertyStoreForWindow(InvalidHwnd<HWND>(), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 64U)), 0x80004002ULL, false, 0x578U, "SHGetPropertyStoreForWindow[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPropertyStoreForWindow(InvalidHwnd<HWND>(), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 32U)), 0x80004002ULL, false, 0x578U, "SHGetPropertyStoreForWindow[calib_inv_h_sized32]");
    // shell32!SHGetPropertyStoreFromIDList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPropertyStoreFromIDList(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "SHGetPropertyStoreFromIDList[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetPropertyStoreFromIDList(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(1ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "SHGetPropertyStoreFromIDList[alt_flags_1]");
    // shell32!SHGetSetFolderCustomSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSetFolderCustomSettings(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x80070005ULL, false, 0x5U, "SHGetSetFolderCustomSettings[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSetFolderCustomSettings(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070005ULL, false, 0x5U, "SHGetSetFolderCustomSettings[null_zero]");
    // shell32!SHGetSetSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSetSettings(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetSetSettings[calib_null_zero]");
    // shell32!SHGetSpecialFolderLocation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderLocation(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetSpecialFolderLocation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderLocation(InvalidHwnd<HWND>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 64U)), 0x80070057ULL, false, 0x0U, "SHGetSpecialFolderLocation[calib_inv_h_scratch]");
    // shell32!SHGetSpecialFolderPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderPathA(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "SHGetSpecialFolderPathA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderPathA(InvalidHwnd<HWND>(), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetSpecialFolderPathA[calib_inv_h_zero]");
    // shell32!SHGetSpecialFolderPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderPathW(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "SHGetSpecialFolderPathW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetSpecialFolderPathW(InvalidHwnd<HWND>(), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHGetSpecialFolderPathW[calib_inv_h_zero]");
    // shell32!SHGetStockIconInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetStockIconInfo(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x80070057ULL, false, 0x0U, "SHGetStockIconInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetStockIconInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetStockIconInfo[calib_null_zero]");
    // shell32!SHGetUnreadMailCountW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetUnreadMailCountW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<FILETIME*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(0ULL)), 0x80070006ULL, false, 0x0U, "SHGetUnreadMailCountW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetUnreadMailCountW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<FILETIME*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SHGetUnreadMailCountW[calib_invalid_handle_zero]");
    // shell32!SHHandleUpdateImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHHandleUpdateImage(bank.SizedStruct<const void*>(0U, 256U)), 0xFFFFFFFFULL, false, 0x0U, "SHHandleUpdateImage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHHandleUpdateImage(bank.Scratch<const void*>(0U)), 0xFFFFFFFFULL, false, 0x0U, "SHHandleUpdateImage[invalid_handle_scratch]");
    // shell32!SHILCreateFromPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHILCreateFromPath(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U)), 0x80070002ULL, false, 0x2U, "SHILCreateFromPath[sized_scratch_buf]");
    // shell32!SHLoadInProc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadInProc(InvalidGuidPtr<const GUID*>()), 0x80004001ULL, false, 0x0U, "SHLoadInProc[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadInProc(FromBits<const GUID*>(0ULL)), 0x80004001ULL, false, 0x0U, "SHLoadInProc[null_zero]");
    // shell32!SHLoadNonloadedIconOverlayIdentifiers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadNonloadedIconOverlayIdentifiers(), 0x0ULL, false, 0x0U, "SHLoadNonloadedIconOverlayIdentifiers[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadNonloadedIconOverlayIdentifiers(), 0x0ULL, false, 0x0U, "SHLoadNonloadedIconOverlayIdentifiers[zero_arg_idempotent_repeat]");
    // shell32!SHQueryUserNotificationState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryUserNotificationState(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHQueryUserNotificationState[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryUserNotificationState(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "SHQueryUserNotificationState[calib_scratch_zero_len]");
    // shell32!SHReplaceFromPropSheetExtArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHReplaceFromPropSheetExtArray(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x0U, "SHReplaceFromPropSheetExtArray[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHReplaceFromPropSheetExtArray(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(2U), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SHReplaceFromPropSheetExtArray[alt_flags_invalid]");
    // shell32!SHResolveLibrary
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHResolveLibrary(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHResolveLibrary[null_zero]");
    // shell32!SHShellFolderView_Message
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHShellFolderView_Message(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SHShellFolderView_Message[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHShellFolderView_Message(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SHShellFolderView_Message[null_zero]");
    // shell32!SHSimpleIDListFromPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSimpleIDListFromPath(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "SHSimpleIDListFromPath[invalid_handle_scratch]");
}

TEST(Func_Cap3_Shell32, Group_13)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shell32!SheGetDirA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSheGetDirA(FromBits<std::int32_t>(1ULL), bank.Scratch<char*>(1U)), 0x1ULL, false, 0x3U, "SheGetDirA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSheGetDirA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U)), 0x0ULL, false, 0x0U, "SheGetDirA[invalid_handle_scratch]");
    // shell32!ShellHookProc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHookProc(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "ShellHookProc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHookProc(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ShellHookProc[null_ptr_flag1]");
    // shell32!Shell_GetImageLists
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_GetImageLists(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "Shell_GetImageLists[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_GetImageLists(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "Shell_GetImageLists[null_zero]");
    // shell32!Shell_MergeMenus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_MergeMenus(InvalidHwnd<HMENU>(), InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "Shell_MergeMenus[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_MergeMenus(InvalidHwnd<HMENU>(), InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "Shell_MergeMenus[calib_inv_h_zero]");
    // shell32!Shell_NotifyIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIcon(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIcon[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIcon(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIcon[null_ptr_flag1]");
    // shell32!Shell_NotifyIconA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconA(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIconA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconA(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIconA[null_ptr_flag1]");
    // shell32!Shell_NotifyIconGetRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconGetRect(FromBits<const void*>(0ULL), FromBits<RECT*>(0ULL)), 0x80004003ULL, false, 0x0U, "Shell_NotifyIconGetRect[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconGetRect(FromBits<const void*>(0ULL), bank.Scratch<RECT*>(1U)), 0x80004003ULL, false, 0x0U, "Shell_NotifyIconGetRect[null_first_out_scratch]");
    // shell32!Shell_NotifyIconW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIconW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShell_NotifyIconW(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Shell_NotifyIconW[null_ptr_flag1]");
    // shell32!StgMakeUniqueName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgMakeUniqueName(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "StgMakeUniqueName[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStgMakeUniqueName(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x0U, "StgMakeUniqueName[alt_flags_1]");
    // shell32!Win32DeleteFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWin32DeleteFile(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x3U, "Win32DeleteFile[null_zero]");
}
