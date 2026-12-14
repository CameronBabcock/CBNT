/// @file Func_Cap3_ShlwApi.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `shlwapi.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/ShlwApiExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::ShlwApi;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_ShlwApi, Group_01)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_3(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x12U, "Ordinal_3[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_3(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_3[null_zero]");
    // shlwapi!Ordinal_4
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_4(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x12U, "Ordinal_4[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_4(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_4[null_zero]");
    // shlwapi!Ordinal_5
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_5(bank.Scratch<char*>(0U), bank.Scratch<const char**>(1U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x12U, "Ordinal_5[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_5(bank.Scratch<char*>(0U), bank.Scratch<const char**>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_5[invalid_handle_scratch]");
    // shlwapi!Ordinal_6
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_6(bank.Scratch<wchar_t*>(0U), bank.Scratch<const wchar_t**>(1U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x12U, "Ordinal_6[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_6(bank.Scratch<wchar_t*>(0U), bank.Scratch<const wchar_t**>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_6[invalid_handle_scratch]");
    // shlwapi!Ordinal_11
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_11(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_11[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_11(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_11[invalid_handle_scratch]");
    // shlwapi!Ordinal_21
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_21(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_21[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_21(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_21[alt_flags_invalid]");
    // shlwapi!Ordinal_22
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_22(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_22[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_22(FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_22[null_zero]");
    // shlwapi!Ordinal_23
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_23(bank.Scratch<const void*>(0U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_23[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_23(bank.SizedStruct<const void*>(0U, 32U), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_23[calib_typed_sized32]");
    // shlwapi!Ordinal_24
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_24(bank.Scratch<const void*>(0U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_24[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_24(bank.SizedStruct<const void*>(0U, 32U), bank.Scratch<std::uint16_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_24[calib_typed_sized32]");
    // shlwapi!Ordinal_25
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_25(FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_25[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_25(FromBits<wchar_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_25[calib_scalar_ch_7]");
    // shlwapi!Ordinal_26
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_26(FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_26[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_26(FromBits<wchar_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_26[calib_scalar_ch_7]");
    // shlwapi!Ordinal_27
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_27(FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_27[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_27(FromBits<wchar_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_27[calib_scalar_ch_7]");
    // shlwapi!Ordinal_28
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_28(FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_28[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_28(FromBits<wchar_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_28[calib_scalar_ch_7]");
    // shlwapi!Ordinal_30
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_30(FromBits<std::int16_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_30[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_30(FromBits<std::int16_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_30[calib_scalar_ch_a]");
    // shlwapi!Ordinal_31
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_31(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_31[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_31(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_31[calib_scalar_ch_a]");
    // shlwapi!Ordinal_32
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_32(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_32[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_32(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_32[calib_scalar_ch_a]");
    // shlwapi!Ordinal_33
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_33(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_33[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_33(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_33[calib_scalar_ch_a]");
    // shlwapi!Ordinal_34
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_34(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_34[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_34(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x0U, "Ordinal_34[calib_scalar_ch_a]");
    // shlwapi!Ordinal_35
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_35(bank.Scratch<std::uint16_t*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<std::uint16_t*>(2U)), 0x1ULL, false, 0x0U, "Ordinal_35[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_35(FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_35[null_zero]");
    // shlwapi!Ordinal_36
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_36(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_36[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_36(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x579U, "Ordinal_36[calib_inv_h_scratch]");
    // shlwapi!Ordinal_37
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_37(FromBits<void*>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_37[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_37(FromBits<void*>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_37[invalid_handle_scratch]");
    // shlwapi!Ordinal_38
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_38(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_38[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_38(FromBits<wchar_t*>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_38[arg0_one]");
    // shlwapi!Ordinal_39
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_39(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_39[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_39(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x100ULL, false, 0x0U, "Ordinal_39[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_40
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_40(FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7915648EAULL, 0x6EF4CEULL }, "Ordinal_40[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_40(FromPtr<const wchar_t*>(kAlphaWide)), { 0x7FF791564A3AULL, 0x6EF5FEULL }, "Ordinal_40[sized_scratch_buf]");
    // shlwapi!Ordinal_41
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_41(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), { 0x7FF7915648E8ULL, 0x6EF4CCULL }, "Ordinal_41[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_41(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), { 0x7FF7915648DCULL, 0x6EF4C4ULL }, "Ordinal_41[invalid_handle_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_02)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_42
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_42(FromBits<const wchar_t*>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_42[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_42(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U)), 0x1ULL, false, 0x0U, "Ordinal_42[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_43
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_43(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_43[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_43(FromBits<wchar_t*>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_43[arg0_one]");
    // shlwapi!Ordinal_44
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_44(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_44[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_44(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x100ULL, false, 0x0U, "Ordinal_44[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_45
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_45(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_45[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_45(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x3ECU, "Ordinal_45[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_46
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_46(InvalidHwnd<HACCEL>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57BU, "Ordinal_46[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_46(InvalidHwnd<HACCEL>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x57BU, "Ordinal_46[calib_inv_h_sized32]");
    // shlwapi!Ordinal_47
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_47(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "Ordinal_47[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_47(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_47[invalid_handle_scratch]");
    // shlwapi!Ordinal_48
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_48(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x709U, "Ordinal_48[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_48(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x709U, "Ordinal_48[invalid_handle_scratch]");
    // shlwapi!Ordinal_49
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_49(bank.LiveModule<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x715U, "Ordinal_49[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_49(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_49[invalid_handle_scratch]");
    // shlwapi!Ordinal_50
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_50(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x3U, "Ordinal_50[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_50(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_50[null_zero]");
    // shlwapi!Ordinal_52
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_52(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveFile<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "Ordinal_52[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_52(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "Ordinal_52[invalid_handle_scratch]");
    // shlwapi!Ordinal_53
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_53(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_53[null_zero]");
    // shlwapi!Ordinal_54
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_54(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x709U, "Ordinal_54[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_54(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x709U, "Ordinal_54[invalid_handle_scratch]");
    // shlwapi!Ordinal_65
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_65(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "Ordinal_65[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_65(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "Ordinal_65[null_zero]");
    // shlwapi!Ordinal_66
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_66(FromBits<HMODULE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_66[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_66(InvalidHandle<HMODULE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_66[calib_inv_h_scratch]");
    // shlwapi!Ordinal_72
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_72(FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_72[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_72(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "Ordinal_72[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_74
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_74(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x578U, "Ordinal_74[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_74(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x578U, "Ordinal_74[calib_inv_h_sized32]");
    // shlwapi!Ordinal_75
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_75(FromPtr<const wchar_t*>(kEmptyWide)), 0xFFFFFFFFULL, false, 0x3U, "Ordinal_75[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_75(FromBits<const wchar_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x3U, "Ordinal_75[null_zero]");
    // shlwapi!Ordinal_76
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_76(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U)), 0x21ULL, false, 0x0U, "Ordinal_76[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_76(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(16ULL), bank.Scratch<wchar_t*>(2U), bank.Scratch<void*>(3U)), 0x22ULL, false, 0x0U, "Ordinal_76[calib_typed_scratch]");
    // shlwapi!Ordinal_77
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_77(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x3ECU, "Ordinal_77[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_77(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x3ECU, "Ordinal_77[null_zero]");
    // shlwapi!Ordinal_78
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_78(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_78[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_78(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_78[calib_inv_h_sized32]");
    // shlwapi!Ordinal_79
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_79(bank.Scratch<void*>(0U), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x578U, "Ordinal_79[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_79(bank.Scratch<void*>(0U), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_79[alt_flags_invalid]");
    // shlwapi!Ordinal_80
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_80(InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x7EU, "Ordinal_80[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_80(InvalidHandle<HMODULE>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x7EU, "Ordinal_80[calib_inv_h_sized32]");
    // shlwapi!Ordinal_81
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_81(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x14ULL, false, 0x0U, "Ordinal_81[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_81(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x13ULL, false, 0x0U, "Ordinal_81[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_82
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_82(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2U, "Ordinal_82[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_82(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "Ordinal_82[invalid_handle_scratch]");
    // shlwapi!Ordinal_83
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_83(FromBits<const wchar_t*>(0ULL)), { 0x7FF791530000ULL, 0x6C0000ULL }, "Ordinal_83[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_83(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x7EU, "Ordinal_83[calib_typed_alpha_cap256]");
}

TEST(Func_Cap3_ShlwApi, Group_03)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_84
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_84(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x0U, "Ordinal_84[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_84(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_84[calib_inv_h_sized32]");
    // shlwapi!Ordinal_85
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_85(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), { 0x0ULL, 0x7BULL }, "Ordinal_85[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_85(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x5U, "Ordinal_85[invalid_handle_scratch]");
    // shlwapi!Ordinal_86
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_86(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(kScratchBytes)), 0x13ULL, false, 0x2U, "Ordinal_86[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_86(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(16ULL)), 0x3ULL, false, 0x2U, "Ordinal_86[calib_typed_scratch]");
    // shlwapi!Ordinal_87
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_87(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_87[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_87(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x578U, "Ordinal_87[calib_inv_h_scratch]");
    // shlwapi!Ordinal_88
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_88(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<std::uint16_t*>(4U)), 0x0ULL, false, 0x3ECU, "Ordinal_88[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_88(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(16ULL), bank.Scratch<std::uint16_t*>(4U)), 0x0ULL, false, 0x3ECU, "Ordinal_88[calib_typed_scratch]");
    // shlwapi!Ordinal_89
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_89(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(3U)), 0x1ULL, false, 0x3U, "Ordinal_89[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_89(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(3U)), 0xFFFFULL, false, 0x3U, "Ordinal_89[alt_flags_invalid]");
    // shlwapi!Ordinal_90
    { const auto reqLen = API::InvokeOrdinal_90(0U, nullptr); ASSERT_TRUE(reqLen.has_value()); EXPECT_GT(*reqLen, 0U); }
    { std::array<wchar_t, 264U> tmpDir{}; const auto filled = API::InvokeOrdinal_90(260U, tmpDir.data()); ASSERT_TRUE(filled.has_value()); EXPECT_GT(*filled, 0U); EXPECT_LT(*filled, 260U); EXPECT_NE(tmpDir[0], L'\0'); }
    // shlwapi!Ordinal_91
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_91(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U)), 0x1ULL, false, 0x0U, "Ordinal_91[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_91(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x6U, "Ordinal_91[calib_inv_h_scratch]");
    // shlwapi!Ordinal_92
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_92(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_92[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_92(InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x0U, "Ordinal_92[calib_inv_h_scratch]");
    // shlwapi!Ordinal_93
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_93(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x0U, "Ordinal_93[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_93(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_93[calib_inv_h_sized32]");
    // shlwapi!Ordinal_94
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_94(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x585U, "Ordinal_94[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_94(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_94[null_zero]");
    // shlwapi!Ordinal_95
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_95(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x578U, "Ordinal_95[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_95(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x578U, "Ordinal_95[calib_inv_h_sized32]");
    // shlwapi!Ordinal_96
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_96(bank.LiveWindow<HWND>()), 0xBULL, false, 0x0U, "Ordinal_96[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_96(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_96[null_zero]");
    // shlwapi!Ordinal_97
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xBULL, false, 0x0U, "Ordinal_97[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0xAULL, false, 0x0U, "Ordinal_97[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_98
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_98(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_98[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_98(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x579U, "Ordinal_98[calib_inv_h_scratch]");
    // shlwapi!Ordinal_99
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_99(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x0U, "Ordinal_99[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_99(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_99[calib_inv_h_sized32]");
    // shlwapi!Ordinal_100
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_100(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_100[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_100(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_100[calib_inv_h_scratch]");
    // shlwapi!Ordinal_101
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_101(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x716U, "Ordinal_101[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_101(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_101[calib_inv_h_scratch]");
    // shlwapi!Ordinal_102
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_102(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x716U, "Ordinal_102[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_102(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_102[calib_inv_h_scratch]");
    // shlwapi!Ordinal_103
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_103(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x715U, "Ordinal_103[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_103(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_103[calib_inv_h_scratch]");
    // shlwapi!Ordinal_104
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_104(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x716U, "Ordinal_104[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_104(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_104[calib_inv_h_scratch]");
    // shlwapi!Ordinal_105
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_105(FromPtr<const wchar_t*>(kSampleWide), bank.LiveFile<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_105[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_105(FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_105[invalid_handle_scratch]");
    // shlwapi!Ordinal_106
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_106(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_106[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_106(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "Ordinal_106[calib_inv_h_scratch]");
    // shlwapi!Ordinal_107
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_107(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "Ordinal_107[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_107(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x714U, "Ordinal_107[calib_inv_h_sized32]");
    // shlwapi!Ordinal_109
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_109(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_109[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_109(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x579U, "Ordinal_109[calib_inv_h_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_04)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_110
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_110(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::int32_t*>(3U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_110[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_110(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::int32_t*>(3U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_110[calib_inv_h_sized32]");
    // shlwapi!Ordinal_111
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_111(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 64U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_111[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_111(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(16ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_111[calib_inv_h_sized32]");
    // shlwapi!Ordinal_112
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_112(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_112[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_112(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_112[invalid_handle_scratch]");
    // shlwapi!Ordinal_113
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_113(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), { 0x0ULL, 0x1ULL }, "Ordinal_113[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_113(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "Ordinal_113[invalid_handle_scratch]");
    // shlwapi!Ordinal_114
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_114(FromBits<const char*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_114[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_114(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<wchar_t*>(1U)), 0x1ULL, false, 0x0U, "Ordinal_114[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_115
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_115(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "Ordinal_115[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_115(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_115[invalid_handle_scratch]");
    // shlwapi!Ordinal_116
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_116(FromBits<void*>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_116[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_116(bank.Scratch<void*>(0U), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_116[invalid_handle_scratch]");
    // shlwapi!Ordinal_117
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_117(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_117[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_117(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_117[invalid_handle_scratch]");
    // shlwapi!Ordinal_118
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_118(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x5A4U, "Ordinal_118[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_118(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "Ordinal_118[alt_flags_invalid]");
    // shlwapi!Ordinal_120
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_120(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 64U), bank.SizedStruct<HKEY*>(7U, 64U), bank.SizedStruct<std::uint32_t*>(8U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_120[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_120(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(6U, 32U), bank.SizedStruct<HKEY*>(7U, 32U), bank.SizedStruct<std::uint32_t*>(8U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_120[calib_inv_h_sized32]");
    // shlwapi!Ordinal_121
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_121(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x57ULL, false, 0x0U, "Ordinal_121[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_121(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "Ordinal_121[calib_inv_h_scratch]");
    // shlwapi!Ordinal_123
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_123(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), bank.SizedStruct<void*>(7U, 64U)), 0x57ULL, false, 0x0U, "Ordinal_123[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_123(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.Scratch<wchar_t*>(5U), bank.OutLen<std::uint32_t*>(6U, 0ULL), bank.SizedStruct<void*>(7U, 32U)), 0x57ULL, false, 0x0U, "Ordinal_123[calib_inv_h_sized32]");
    // shlwapi!Ordinal_124
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_124(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<HKEY*>(2U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_124[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_124(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<HKEY*>(2U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_124[calib_inv_h_sized32]");
    // shlwapi!Ordinal_125
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_125(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_125[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_125(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<HKEY*>(4U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_125[calib_inv_h_sized32]");
    // shlwapi!Ordinal_126
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_126(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.SizedStruct<std::uint32_t*>(2U, 64U), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint32_t*>(6U, 64U), bank.SizedStruct<std::uint32_t*>(7U, 64U), bank.SizedStruct<std::uint32_t*>(8U, 64U), bank.SizedStruct<std::uint32_t*>(9U, 64U), bank.SizedStruct<std::uint32_t*>(10U, 64U), bank.SizedStruct<void*>(11U, 64U)), 0x57ULL, false, 0x0U, "Ordinal_126[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_126(InvalidHandle<HKEY>(), bank.Scratch<wchar_t*>(1U), bank.SizedStruct<std::uint32_t*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint32_t*>(6U, 32U), bank.SizedStruct<std::uint32_t*>(7U, 32U), bank.SizedStruct<std::uint32_t*>(8U, 32U), bank.SizedStruct<std::uint32_t*>(9U, 32U), bank.SizedStruct<std::uint32_t*>(10U, 32U), bank.SizedStruct<void*>(11U, 32U)), 0x57ULL, false, 0x0U, "Ordinal_126[calib_inv_h_sized32]");
    // shlwapi!Ordinal_127
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_127(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::int32_t*>(3U, kScratchBytes)), 0x6ULL, false, 0x0U, "Ordinal_127[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_127(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::int32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "Ordinal_127[calib_inv_h_sized32]");
    // shlwapi!Ordinal_128
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<std::uint32_t*>(2U, 64U), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint8_t*>(4U, 64U), bank.OutLen<std::uint32_t*>(5U, kScratchBytes)), 0x57ULL, false, 0x0U, "Ordinal_128[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<std::uint32_t*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<std::uint8_t*>(4U, 32U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x57ULL, false, 0x0U, "Ordinal_128[calib_inv_h_sized32]");
    // shlwapi!Ordinal_130
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_130(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(4U, 64U), FromBits<std::uint32_t>(kScratchBytes)), 0x6ULL, false, 0x0U, "Ordinal_130[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_130(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(4U, 32U), FromBits<std::uint32_t>(16ULL)), 0x6ULL, false, 0x0U, "Ordinal_130[calib_inv_h_sized32]");
    // shlwapi!Ordinal_131
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_131(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x57U, "Ordinal_131[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_131(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_131[invalid_handle_scratch]");
    // shlwapi!Ordinal_132
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_132(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_132[invalid_handle_scratch]");
    // shlwapi!Ordinal_133
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_133(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_133[invalid_handle_scratch]");
    // shlwapi!Ordinal_134
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_134(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_134[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_134(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "Ordinal_134[calib_inv_h_scratch]");
    // shlwapi!Ordinal_135
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_135(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x58DU, "Ordinal_135[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_135(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_135[invalid_handle_scratch]");
    // shlwapi!Ordinal_136
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_136(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_136[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_136(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_136[invalid_handle_scratch]");
    // shlwapi!Ordinal_137
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_137(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x7BU, "Ordinal_137[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_137(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_137[null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_05)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_138
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_138(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_138[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_138(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x578U, "Ordinal_138[calib_inv_h_scratch]");
    // shlwapi!Ordinal_139
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_139(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(3U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_139[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_139(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(3U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_139[calib_inv_h_sized32]");
    // shlwapi!Ordinal_140
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_140(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_140[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_140(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kSampleWide), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x578U, "Ordinal_140[calib_inv_h_scratch]");
    // shlwapi!Ordinal_141
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_141(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x585U, "Ordinal_141[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_141(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_141[null_zero]");
    // shlwapi!Ordinal_142
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_142(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), bank.LiveModule<HINSTANCE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_142[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_142(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7EU, "Ordinal_142[invalid_handle_scratch]");
    // shlwapi!Ordinal_143
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_143(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x1ULL, false, 0x578U, "Ordinal_143[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_143(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x578U, "Ordinal_143[calib_inv_h_scratch]");
    // shlwapi!Ordinal_144
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_144(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_144[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_144(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_144[invalid_handle_scratch]");
    // shlwapi!Ordinal_145
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_145[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_145[invalid_handle_scratch]");
    // shlwapi!Ordinal_146
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_146(FromBits<HWND>(0ULL), FromBits<HACCEL>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_146[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_146(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x0U, "Ordinal_146[calib_inv_h_scratch]");
    // shlwapi!Ordinal_147
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_147(FromBits<const wchar_t*>(0ULL), FromBits<HINSTANCE>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_147[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_147(FromPtr<const wchar_t*>(kAlphaWide), InvalidHandle<HINSTANCE>()), 0x0ULL, false, 0x583U, "Ordinal_147[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_148
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_148(FromBits<wchar_t>(0ULL)), 0x332ULL, false, 0x0U, "Ordinal_148[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_148(FromBits<wchar_t>(static_cast<std::uint64_t>('7'))), 0x37ULL, false, 0x0U, "Ordinal_148[calib_scalar_ch_7]");
    // shlwapi!Ordinal_149
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_149(bank.LiveWindow<HWND>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_149[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_149(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_149[invalid_handle_scratch]");
    // shlwapi!Ordinal_150
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_150(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(2U)), 0x13ULL, false, 0x0U, "Ordinal_150[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_150(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<char*>(2U)), 0x21ULL, false, 0x0U, "Ordinal_150[opt_null_out]");
    // shlwapi!Ordinal_159
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_159[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x3ECU, "Ordinal_159[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_160
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_160(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_160[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_160(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_160[invalid_handle_scratch]");
    // shlwapi!Ordinal_162
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_162(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_162[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_162(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0xFFULL, false, 0x0U, "Ordinal_162[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_165
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_165(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x585U, "Ordinal_165[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_165(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_165[null_zero]");
    // shlwapi!Ordinal_167
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_167(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "Ordinal_167[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_167(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_167[null_zero]");
    // shlwapi!Ordinal_170
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_170(FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_170[null_zero]");
    // shlwapi!Ordinal_173
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_173(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_173[null_zero]");
    // shlwapi!Ordinal_177
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_177(bank.LiveModule<HINSTANCE>(), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x715U, "Ordinal_177[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_177(FromBits<HINSTANCE>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x714U, "Ordinal_177[null_zero]");
    // shlwapi!Ordinal_178
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_178(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_178[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_178(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_178[null_zero]");
    // shlwapi!Ordinal_179
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_179(InvalidHandle<HMENU>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFEULL, false, 0x579U, "Ordinal_179[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_179(FromBits<HMENU>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFEULL, false, 0x579U, "Ordinal_179[null_zero]");
    // shlwapi!Ordinal_180
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_180(InvalidHandle<HMENU>()), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_180[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_180(FromBits<HMENU>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_180[null_zero]");
    // shlwapi!Ordinal_181
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_181(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_181[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_181(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_181[null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_06)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_182
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_182(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_182[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_182(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0xFFFFFFFFULL, false, 0x579U, "Ordinal_182[calib_inv_h_scratch]");
    // shlwapi!Ordinal_183
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_183(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_183[invalid_handle_scratch]");
    // shlwapi!Ordinal_192
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_192(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_192[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_192(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_192[null_zero]");
    // shlwapi!Ordinal_194
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_194(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_194[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_194(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_194[invalid_handle_scratch]");
    // shlwapi!Ordinal_197
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_197(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_197[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_197(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_197[calib_inv_h_sized32]");
    // shlwapi!Ordinal_198
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_198(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_198[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_198(bank.SizedStruct<std::uint32_t*>(0U, 32U), bank.SizedStruct<std::uint32_t*>(1U, 32U), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_198[calib_typed_sized32]");
    // shlwapi!Ordinal_200
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_200(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint64_t*>(2U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), FromBits<std::uintptr_t>(0ULL)), 0x80040104ULL, false, 0x0U, "Ordinal_200[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_200(bank.SizedStruct<void*>(0U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint64_t*>(2U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x80040104ULL, false, 0x0U, "Ordinal_200[calib_typed_sized32]");
    // shlwapi!Ordinal_201
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_201(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x80040104ULL, false, 0x0U, "Ordinal_201[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_201(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x80040104ULL, false, 0x0U, "Ordinal_201[invalid_handle_scratch]");
    // shlwapi!Ordinal_202
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_202(bank.SizedStruct<std::uint64_t*>(0U, 256U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x80040104ULL, false, 0x0U, "Ordinal_202[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_202(bank.SizedStruct<std::uint64_t*>(0U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x80040104ULL, false, 0x0U, "Ordinal_202[calib_typed_sized32]");
    // shlwapi!Ordinal_205
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_205(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<void*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_205[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_205(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_205[calib_inv_h_sized32]");
    // shlwapi!Ordinal_206
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_206(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<void*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U)), 0x6ULL, false, 0x0U, "Ordinal_206[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_206(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U)), 0x6ULL, false, 0x0U, "Ordinal_206[calib_inv_h_sized32]");
    // shlwapi!Ordinal_208
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_208(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_208[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_208(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_208[calib_typed_sized32]");
    // shlwapi!Ordinal_209
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_209(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_209[null_zero]");
    // shlwapi!Ordinal_210
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_210(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<wchar_t*>(2U)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_210[alt_flags_invalid]");
    // shlwapi!Ordinal_211
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_211(bank.Scratch<std::int32_t*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_211[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_211(bank.Scratch<std::int32_t*>(0U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_211[alt_flags_invalid]");
    // shlwapi!Ordinal_216
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_216(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<wchar_t*>(2U), FromBits<std::size_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "Ordinal_216[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_216(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), bank.Scratch<wchar_t*>(2U), FromBits<std::size_t>(16ULL)), 0x4ULL, false, 0x0U, "Ordinal_216[calib_typed_scratch]");
    // shlwapi!Ordinal_221
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_221(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_221[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_221(FromBits<HWND>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_221[arg0_one]");
    // shlwapi!Ordinal_228
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_228(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x2U, "Ordinal_228[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_228(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x2U, "Ordinal_228[invalid_handle_scratch]");
    // shlwapi!Ordinal_229
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_229(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_229[calib_typed_scratch]");
    // shlwapi!Ordinal_230
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_230(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x2U, "Ordinal_230[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_230(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::int32_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x2U, "Ordinal_230[invalid_handle_scratch]");
    // shlwapi!Ordinal_231
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_231(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_231[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_231(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_231[null_zero]");
    // shlwapi!Ordinal_232
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_232(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x2U, "Ordinal_232[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_232(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::int32_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(8U)), 0x80070057ULL, false, 0x2U, "Ordinal_232[invalid_handle_scratch]");
    // shlwapi!Ordinal_233
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_233(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(8U)), 0x80070057ULL, false, 0x0U, "Ordinal_233[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_233(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_233[null_zero]");
    // shlwapi!Ordinal_234
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_234(FromBits<std::int64_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_234[null_zero]");
    // shlwapi!Ordinal_235
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_235(FromBits<std::int64_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_235[null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_07)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_237
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_237(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x57U, "Ordinal_237[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_237(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_237[invalid_handle_scratch]");
    // shlwapi!Ordinal_238
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_238(InvalidHandle<HINSTANCE>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_238[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_238(InvalidHandle<HINSTANCE>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_238[calib_inv_h_sized32]");
    // shlwapi!Ordinal_239
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_239(InvalidHandle<HINSTANCE>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_239[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_239(InvalidHandle<HINSTANCE>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_239[calib_inv_h_sized32]");
    // shlwapi!Ordinal_240
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_240(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_240[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_240(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_240[invalid_handle_scratch]");
    // shlwapi!Ordinal_257
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_257(FromBits<std::intptr_t>(1ULL), InvalidHwnd<HWND>(), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), InvalidHandle<HMENU>(), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_257[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_257(FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL), InvalidHwnd<HWND>(), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidHandle<HMENU>(), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "Ordinal_257[alt_flags_invalid]");
    // shlwapi!Ordinal_266
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_266(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::int32_t*>(5U, 256U)), 0x0ULL, false, 0x0U, "Ordinal_266[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_266(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint32_t*>(3U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::int32_t*>(5U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_266[calib_typed_sized32]");
    // shlwapi!Ordinal_267
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_267(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(3U, 256U)), 0x80004002ULL, false, 0x0U, "Ordinal_267[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_267(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(3U, 32U)), 0x80004002ULL, false, 0x0U, "Ordinal_267[calib_typed_sized32]");
    // shlwapi!Ordinal_269
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_269(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_269[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_269(FromPtr<const char*>(kSampleAnsi), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_269[calib_typed_scratch]");
    // shlwapi!Ordinal_271
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_271(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "Ordinal_271[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_271(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_271[null_zero]");
    // shlwapi!Ordinal_279
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_279(bank.LiveWindow<HWND>(), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_279[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_279(FromBits<HWND>(0ULL), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_279[null_zero]");
    // shlwapi!Ordinal_285
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_285(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004002ULL, false, 0x0U, "Ordinal_285[null_zero]");
    // shlwapi!Ordinal_287
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_287(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004002ULL, false, 0x0U, "Ordinal_287[null_zero]");
    // shlwapi!Ordinal_288
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_288(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004002ULL, false, 0x0U, "Ordinal_288[null_zero]");
    // shlwapi!Ordinal_289
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_289(FromPtr<const wchar_t*>(kSampleWide), bank.LiveModule<HMODULE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x490U, "Ordinal_289[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_289(FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HMODULE>(), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_289[invalid_handle_scratch]");
    // shlwapi!Ordinal_291
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_291(bank.LiveWindow<HWND>(), bank.LiveModule<HINSTANCE>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0xFFFFFFFFULL, false, 0x715U, "Ordinal_291[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_291(InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0xFFFFFFFFULL, false, 0x714U, "Ordinal_291[invalid_handle_scratch]");
    // shlwapi!Ordinal_292
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_292(bank.LiveWindow<HWND>(), bank.LiveModule<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0xFFFFFFFFULL, false, 0x715U, "Ordinal_292[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_292(InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0xFFFFFFFFULL, false, 0x714U, "Ordinal_292[invalid_handle_scratch]");
    // shlwapi!Ordinal_294
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_294(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x5U, "Ordinal_294[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_294(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x2U, "Ordinal_294[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_295
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_295(FromBits<wchar_t*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const std::uint16_t*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_295[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_295(bank.Scratch<wchar_t*>(0U), bank.Scratch<const std::uint16_t*>(1U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const std::uint16_t*>(3U)), 0x0ULL, false, 0x5U, "Ordinal_295[invalid_handle_scratch]");
    // shlwapi!Ordinal_298
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_298(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x0U, "Ordinal_298[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_298(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x5U, "Ordinal_298[invalid_handle_scratch]");
    // shlwapi!Ordinal_299
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_299(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 64U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 64U)), 0x0ULL, false, 0x6U, "Ordinal_299[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_299(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 32U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 32U)), 0x0ULL, false, 0x6U, "Ordinal_299[calib_inv_h_sized32]");
    // shlwapi!Ordinal_301
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_301(InvalidHwnd<HDC>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes), bank.SizedStruct<void*>(3U, 64U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(5U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_301[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_301(InvalidHwnd<HDC>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(16ULL), bank.SizedStruct<void*>(3U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(5U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_301[calib_inv_h_sized32]");
    // shlwapi!Ordinal_302
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_302(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "Ordinal_302[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_302(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_302[calib_inv_h_scratch]");
    // shlwapi!Ordinal_303
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_303(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(3U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_303[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_303(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(3U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_303[calib_inv_h_sized32]");
    // shlwapi!Ordinal_306
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_306(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "Ordinal_306[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_306(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(16ULL)), 0x4ULL, false, 0x0U, "Ordinal_306[calib_typed_scratch]");
    // shlwapi!Ordinal_307
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_307(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "Ordinal_307[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_307(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "Ordinal_307[invalid_handle_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_08)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_308
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_308(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_308[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_308(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "Ordinal_308[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_309
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_309(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x7EU, "Ordinal_309[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_309(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "Ordinal_309[invalid_handle_scratch]");
    // shlwapi!Ordinal_310
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_310(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(kScratchBytes)), 0x15ULL, false, 0x0U, "Ordinal_310[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_310(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(16ULL)), 0x4ULL, false, 0x0U, "Ordinal_310[calib_typed_scratch]");
    // shlwapi!Ordinal_311
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_311(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "Ordinal_311[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_311(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x57U, "Ordinal_311[calib_typed_scratch]");
    // shlwapi!Ordinal_312
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_312(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x57U, "Ordinal_312[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_312(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x5U, "Ordinal_312[invalid_handle_scratch]");
    // shlwapi!Ordinal_313
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_313(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_313[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_313(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_313[null_zero]");
    // shlwapi!Ordinal_314
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_314(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x57U, "Ordinal_314[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_314(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_314[invalid_handle_scratch]");
    // shlwapi!Ordinal_315
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_315(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x583U, "Ordinal_315[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_315(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x583U, "Ordinal_315[calib_inv_h_sized32]");
    // shlwapi!Ordinal_318
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_318(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_318[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_318(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "Ordinal_318[calib_typed_sized32]");
    // shlwapi!Ordinal_319
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_319(InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x578U, "Ordinal_319[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_319(InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_319[calib_inv_h_zero]");
    // shlwapi!Ordinal_331
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_331(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_331[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_331(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_331[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_332
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_332(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_332[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_332(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_332[invalid_handle_scratch]");
    // shlwapi!Ordinal_334
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_334(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<wchar_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_334[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_334(bank.Scratch<const void*>(0U), bank.Scratch<wchar_t*>(1U)), 0x1ULL, false, 0x0U, "Ordinal_334[invalid_handle_scratch]");
    // shlwapi!Ordinal_335
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_335(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x5U, "Ordinal_335[invalid_handle_scratch]");
    // shlwapi!Ordinal_336
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_336(bank.Scratch<void*>(0U)), 0x57ULL, false, 0x0U, "Ordinal_336[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_336(FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "Ordinal_336[null_zero]");
    // shlwapi!Ordinal_339
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_339(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<const void*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "Ordinal_339[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_339(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<const void*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x57U, "Ordinal_339[calib_typed_scratch]");
    // shlwapi!Ordinal_340
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_340(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_340[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_340(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x59EU, "Ordinal_340[alt_flags_invalid]");
    // shlwapi!Ordinal_342
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_342(bank.SizedStruct<std::int64_t*>(0U, 256U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x100ULL, false, 0x0U, "Ordinal_342[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_342(bank.SizedStruct<std::int64_t*>(0U, 32U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x20ULL, false, 0x0U, "Ordinal_342[calib_typed_sized32]");
    // shlwapi!Ordinal_344
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_344(InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(5U)), 0x80070002ULL, false, 0x0U, "Ordinal_344[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_344(InvalidGuidPtr<const GUID*>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HKEY*>(5U)), 0x80070002ULL, false, 0x0U, "Ordinal_344[calib_typed_scratch]");
    // shlwapi!Ordinal_347
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_347(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "Ordinal_347[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_347(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide)), 0x6ULL, false, 0x0U, "Ordinal_347[calib_inv_h_scratch]");
    // shlwapi!Ordinal_348
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_348(bank.Scratch<wchar_t*>(0U), bank.Scratch<char*>(1U), bank.SizedStruct<const std::uint16_t*>(2U, 256U), bank.Scratch<char*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x3U, "Ordinal_348[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_348(bank.Scratch<wchar_t*>(0U), bank.Scratch<char*>(1U), bank.SizedStruct<const std::uint16_t*>(2U, 32U), bank.Scratch<char*>(3U), bank.SizedStruct<std::uint32_t*>(4U, 32U)), 0x0ULL, false, 0x3U, "Ordinal_348[calib_typed_sized32]");
    // shlwapi!Ordinal_349
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_349(bank.Scratch<char*>(0U), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x3U, "Ordinal_349[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_349(bank.Scratch<char*>(0U), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x3U, "Ordinal_349[calib_typed_scratch]");
    // shlwapi!Ordinal_350
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_350(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x2U, "Ordinal_350[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_350(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x2U, "Ordinal_350[calib_typed_scratch]");
    // shlwapi!Ordinal_351
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_351(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "Ordinal_351[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_351(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x7AU, "Ordinal_351[calib_typed_scratch]");
    // shlwapi!Ordinal_352
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_352(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0xDU, "Ordinal_352[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_352(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0xDU, "Ordinal_352[calib_typed_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_09)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_355
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_355(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_355[null_zero]");
    // shlwapi!Ordinal_359
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_359(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_359[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_359(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x2U, "Ordinal_359[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_360
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_360(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x91U, "Ordinal_360[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_360(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "Ordinal_360[invalid_handle_scratch]");
    // shlwapi!Ordinal_361
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_361(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_361[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_361(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_361[null_zero]");
    // shlwapi!Ordinal_363
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_363(bank.LiveWindow<HWND>(), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x80004005ULL, false, 0x0U, "Ordinal_363[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_363(FromBits<HWND>(0ULL), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const char*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_363[null_zero]");
    // shlwapi!Ordinal_364
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_364(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), FromBits<std::size_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "Ordinal_364[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_364(FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(1U), FromBits<std::size_t>(16ULL)), 0x1ULL, false, 0x0U, "Ordinal_364[calib_typed_scratch]");
    // shlwapi!Ordinal_365
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_365(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_365[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_365(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_365[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_366
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_366(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<std::uint32_t*>(5U, 64U), bank.SizedStruct<std::uint8_t*>(6U, 64U), bank.OutLen<std::uint32_t*>(7U, kScratchBytes)), 0x57ULL, false, 0x0U, "Ordinal_366[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_366(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<std::uint32_t*>(5U, 32U), bank.SizedStruct<std::uint8_t*>(6U, 32U), bank.OutLen<std::uint32_t*>(7U, 0ULL)), 0x57ULL, false, 0x0U, "Ordinal_366[calib_inv_h_sized32]");
    // shlwapi!Ordinal_367
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_367(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x1ULL, false, 0x0U, "Ordinal_367[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_367(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x5U, "Ordinal_367[invalid_handle_scratch]");
    // shlwapi!Ordinal_368
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_368(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x18U, "Ordinal_368[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_368(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(16ULL), FromPtr<const wchar_t*>(kNonexistentWide)), 0x0ULL, false, 0x18U, "Ordinal_368[calib_typed_scratch]");
    // shlwapi!Ordinal_369
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_369(FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_369[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_369(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), InvalidHandle<std::int32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(6U), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(8U), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_369[invalid_handle_scratch]");
    // shlwapi!Ordinal_370
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_370(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_370[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_370(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_370[null_zero]");
    // shlwapi!Ordinal_371
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_371(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4006ULL, false, 0x0U, "Ordinal_371[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_371(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4006ULL, false, 0x0U, "Ordinal_371[alt_flags_invalid]");
    // shlwapi!Ordinal_372
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_372(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_372[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_372(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_372[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_373
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_373(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_373[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_373(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_373[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_380
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_380(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_380[invalid_handle_scratch]");
    // shlwapi!Ordinal_381
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_381(bank.LiveRegKey<HKEY>(), bank.LiveRegKey<HKEY>()), 0x80070057ULL, false, 0x0U, "Ordinal_381[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_381(FromBits<HKEY>(0ULL), FromBits<HKEY>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_381[null_zero]");
    // shlwapi!Ordinal_384
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_384(InvalidHwnd<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_384[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_384(FromBits<HWND>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_384[arg0_one]");
    // shlwapi!Ordinal_389
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_389(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_389[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_389(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_389[null_zero]");
    // shlwapi!Ordinal_391
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_391(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "Ordinal_391[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_391(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(16ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "Ordinal_391[calib_typed_scratch]");
    // shlwapi!Ordinal_392
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_392(bank.LiveWindow<HWND>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x58CU, "Ordinal_392[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_392(FromBits<HWND>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_392[null_zero]");
    // shlwapi!Ordinal_393
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_393(InvalidHandle<HINSTANCE>(), bank.Scratch<const void*>(1U), InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_393[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_393(InvalidHandle<HINSTANCE>(), bank.Scratch<const void*>(1U), InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x578U, "Ordinal_393[alt_flags_invalid]");
    // shlwapi!Ordinal_394
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_394(FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.SizedStruct<const void*>(3U, 256U)), 0x0ULL, false, 0x0U, "Ordinal_394[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_394(FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x0U, "Ordinal_394[invalid_handle_scratch]");
    // shlwapi!Ordinal_395
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_395(bank.LiveWindow<HWND>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_395[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_395(FromBits<HWND>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_395[null_zero]");
    // shlwapi!Ordinal_397
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_397(bank.LiveWindow<HWND>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_397[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_397(InvalidHwnd<HWND>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_397[invalid_handle_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_10)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_399
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_399(FromBits<std::uint8_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_399[null_zero]");
    // shlwapi!Ordinal_400
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_400(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_400[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_400(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_400[null_zero]");
    // shlwapi!Ordinal_401
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_401(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_401[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_401(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_401[null_zero]");
    // shlwapi!Ordinal_402
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_402(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_402[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_402(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_402[null_zero]");
    // shlwapi!Ordinal_403
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_403(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_403[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_403(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_403[null_zero]");
    // shlwapi!Ordinal_407
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_407(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 256U)), 0x80070057ULL, false, 0x0U, "Ordinal_407[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_407(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<HKEY*>(3U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_407[calib_typed_sized32]");
    // shlwapi!Ordinal_408
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_408(FromBits<std::uint32_t>(0ULL), bank.LiveRegKey<HKEY>(), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_408[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_408(FromBits<std::uint32_t>(0ULL), FromBits<HKEY>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_408[null_zero]");
    // shlwapi!Ordinal_409
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_409(FromBits<char>(0ULL), bank.LiveRegKey<HKEY>(), FromBits<const std::uint16_t*>(0ULL)), 0x80070483ULL, false, 0x0U, "Ordinal_409[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_409(FromBits<char>(0ULL), InvalidHandle<HKEY>(), bank.Scratch<const std::uint16_t*>(2U)), 0x80070483ULL, false, 0x0U, "Ordinal_409[invalid_handle_scratch]");
    // shlwapi!Ordinal_410
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_410(FromBits<char>(0ULL), bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi)), 0x80070483ULL, false, 0x0U, "Ordinal_410[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_410(FromBits<char>(0ULL), InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi)), 0x80070483ULL, false, 0x57U, "Ordinal_410[invalid_handle_scratch]");
    // shlwapi!Ordinal_413
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_413(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_413[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_413(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_413[calib_scalar_ch_a]");
    // shlwapi!Ordinal_419
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_419(), 0x0ULL, false, 0x0U, "Ordinal_419[zero_arg_idempotent]");
    // shlwapi!Ordinal_425
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_425(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_425[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_425(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_425[null_zero]");
    // shlwapi!Ordinal_426
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_426(InvalidHandle<HMENU>()), 0x0ULL, false, 0x579U, "Ordinal_426[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_426(FromBits<HMENU>(0ULL)), 0x0ULL, false, 0x579U, "Ordinal_426[null_zero]");
    // shlwapi!Ordinal_427
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_427(bank.LiveMenu<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.LiveWindow<HWND>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_427[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_427(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), bank.Scratch<const void*>(6U)), 0x0ULL, false, 0x579U, "Ordinal_427[invalid_handle_scratch]");
    // shlwapi!Ordinal_428
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_428(bank.LiveMenu<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_428[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_428(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x579U, "Ordinal_428[invalid_handle_scratch]");
    // shlwapi!Ordinal_434
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_434(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_434[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_434(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uintptr_t*>(6U)), 0x0ULL, false, 0x578U, "Ordinal_434[invalid_handle_scratch]");
    // shlwapi!Ordinal_435
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_435(FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_435[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_435(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U)), 0x800401F3ULL, false, 0x0U, "Ordinal_435[invalid_handle_scratch]");
    // shlwapi!Ordinal_436
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_436(FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_436[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_436(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U)), 0x800401F3ULL, false, 0x0U, "Ordinal_436[invalid_handle_scratch]");
    // shlwapi!Ordinal_438
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_438(FromBits<std::uintptr_t>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_438[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_438(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(2U), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_438[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_439
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_439(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_439[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_439(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_439[calib_inv_h_scratch]");
    // shlwapi!Ordinal_442
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_442(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0xCBU, "Ordinal_442[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_442(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0xCBU, "Ordinal_442[calib_typed_scratch]");
    // shlwapi!Ordinal_443
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_443(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xBULL, false, 0x0U, "Ordinal_443[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_443(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0xAULL, false, 0x0U, "Ordinal_443[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_444
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_444(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xBULL, false, 0x0U, "Ordinal_444[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_444(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0xAULL, false, 0x0U, "Ordinal_444[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_445
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_445(bank.Scratch<char*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x3U, "Ordinal_445[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_445(bank.Scratch<char*>(0U), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x0ULL, false, 0x3U, "Ordinal_445[calib_typed_sized32]");
    // shlwapi!Ordinal_450
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_450(bank.OutLen<std::size_t*>(0U, 0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_450[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_450(FromBits<std::size_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_450[null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_11)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_451
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_451(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_451[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_451(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_451[calib_typed_scratch]");
    // shlwapi!Ordinal_452
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_452(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "Ordinal_452[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_452(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_452[null_zero]");
    // shlwapi!Ordinal_453
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_453(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_453[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_453(bank.Scratch<char*>(0U)), 0x0ULL, false, 0x57U, "Ordinal_453[calib_typed_scratch]");
    // shlwapi!Ordinal_454
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_454(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x57U, "Ordinal_454[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_454(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_454[null_zero]");
    // shlwapi!Ordinal_455
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_455(FromBits<std::uint8_t>(static_cast<std::uint64_t>('7')), FromBits<std::int16_t>(2ULL)), 0x0ULL, false, 0x0U, "Ordinal_455[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_455(FromBits<std::uint8_t>(static_cast<std::uint64_t>('A')), FromBits<std::int16_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_455[calib_scalar_ch_a]");
    // shlwapi!Ordinal_456
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_456(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7')), FromBits<std::int16_t>(2ULL)), 0x0ULL, false, 0x0U, "Ordinal_456[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_456(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A')), FromBits<std::int16_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_456[calib_scalar_ch_a]");
    // shlwapi!Ordinal_457
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_457(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_457[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_457(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_457[null_zero]");
    // shlwapi!Ordinal_458
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_458(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3U, "Ordinal_458[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_458(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_458[null_zero]");
    // shlwapi!Ordinal_459
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_459(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "Ordinal_459[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_459(FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(16ULL)), 0x4ULL, false, 0x0U, "Ordinal_459[calib_typed_scratch]");
    // shlwapi!Ordinal_460
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_460(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "Ordinal_460[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_460(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t*>(1U), FromBits<std::size_t>(16ULL)), 0x4ULL, false, 0x0U, "Ordinal_460[calib_typed_scratch]");
    // shlwapi!Ordinal_463
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_463(InvalidHandle<HANDLE>(), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_463[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_463(InvalidHandle<HANDLE>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_463[invalid_handle_scratch]");
    // shlwapi!Ordinal_464
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_464(FromBits<HANDLE>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_464[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_464(InvalidHandle<HANDLE>(), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_464[calib_inv_h_scratch]");
    // shlwapi!Ordinal_465
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_465(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_465[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_465(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_465[calib_typed_scratch]");
    // shlwapi!Ordinal_466
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_466(InvalidHandle<HANDLE>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_466[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_466(FromBits<HANDLE>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_466[null_zero]");
    // shlwapi!Ordinal_468
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_468(bank.LiveWindow<HWND>(), bank.LiveRegKey<HKEY>(), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x80004005ULL, false, 0x0U, "Ordinal_468[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_468(InvalidHwnd<HWND>(), InvalidHandle<HKEY>(), FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x80004005ULL, false, 0x0U, "Ordinal_468[invalid_handle_scratch]");
    // shlwapi!Ordinal_469
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_469(bank.LiveWindow<HWND>(), bank.LiveRegKey<HKEY>(), bank.Scratch<char*>(2U)), 0x80004005ULL, false, 0x0U, "Ordinal_469[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_469(FromBits<HWND>(0ULL), FromBits<HKEY>(0ULL), bank.Scratch<char*>(2U)), 0x80004005ULL, false, 0x0U, "Ordinal_469[opt_null_out]");
    // shlwapi!Ordinal_471
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_471(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x80070006ULL, false, 0x0U, "Ordinal_471[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_471(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 64U), bank.SizedStruct<void**>(4U, 64U)), 0x80070006ULL, false, 0x0U, "Ordinal_471[calib_inv_h_scratch]");
    // shlwapi!Ordinal_472
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_472(bank.Scratch<const std::uint16_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(4U)), 0x80070005ULL, false, 0x5U, "Ordinal_472[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_472(bank.Scratch<const std::uint16_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(4U)), 0x80070005ULL, false, 0x5U, "Ordinal_472[invalid_handle_scratch]");
    // shlwapi!Ordinal_476
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_476(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_476[null_zero]");
    // shlwapi!Ordinal_477
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_477(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "Ordinal_477[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_477(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80004002ULL, false, 0x0U, "Ordinal_477[calib_typed_sized32]");
    // shlwapi!Ordinal_478
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_478(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_478[null_zero]");
    // shlwapi!Ordinal_479
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_479(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_479[null_zero]");
    // shlwapi!Ordinal_481
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_481(FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_481[null_zero]");
    // shlwapi!Ordinal_484
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_484(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_484[null_zero]");
    // shlwapi!Ordinal_485
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_485(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x37ULL, false, 0x0U, "Ordinal_485[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_485(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x41ULL, false, 0x0U, "Ordinal_485[calib_scalar_ch_a]");
}

TEST(Func_Cap3_ShlwApi, Group_12)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_486
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_486(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U)), 0x0ULL, false, 0x0U, "Ordinal_486[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_486(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 32U), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<std::uint32_t*>(4U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_486[calib_typed_sized32]");
    // shlwapi!Ordinal_491
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_491(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_491[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_491(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_491[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_494
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_494(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_494[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_494(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_494[null_zero]");
    // shlwapi!Ordinal_495
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_495(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x80070057ULL, false, 0x0U, "Ordinal_495[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_495(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_495[null_zero]");
    // shlwapi!Ordinal_496
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_496(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_496[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_496(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_496[opt_null_out]");
    // shlwapi!Ordinal_497
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_497(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_497[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_497(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_497[null_zero]");
    // shlwapi!Ordinal_499
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_499(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_499[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_499(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_499[null_zero]");
    // shlwapi!Ordinal_500
#if defined(_M_X64)
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_500(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), { 0x0ULL, 0x80070057ULL }, "Ordinal_500[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_500(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), { 0x0ULL, 0x80070057ULL }, "Ordinal_500[null_zero]");
#endif
    // shlwapi!Ordinal_502
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_502(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_502[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_502(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x0U, "Ordinal_502[calib_typed_alpha_cap256]");
#endif
    // shlwapi!Ordinal_505
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_505(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_505[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_505(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_505[null_zero]");
    // shlwapi!Ordinal_506
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_506(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_506[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_506(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_506[null_zero]");
    // shlwapi!Ordinal_507
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_507(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_507[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_507(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_507[opt_null_out]");
    // shlwapi!Ordinal_508
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_508(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_508[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_508(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_508[null_zero]");
    // shlwapi!Ordinal_509
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_509(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_509[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_509(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_509[null_zero]");
#endif
    // shlwapi!Ordinal_511
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_511(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x3U, "Ordinal_511[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_511(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(2U, 32U)), 0x0ULL, false, 0x3U, "Ordinal_511[calib_typed_sized32]");
    // shlwapi!Ordinal_514
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_514(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_514[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_514(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_514[null_zero]");
#endif
    // shlwapi!Ordinal_516
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_516(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x8007F00DULL, false, 0x0U, "Ordinal_516[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_516(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x8007F00DULL, false, 0x0U, "Ordinal_516[calib_typed_scratch]");
    // shlwapi!Ordinal_517
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_517(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x8007F00DULL, false, 0x0U, "Ordinal_517[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_517(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(4U), FromBits<std::uint32_t>(0ULL)), 0x8007F00DULL, false, 0x0U, "Ordinal_517[invalid_handle_scratch]");
    // shlwapi!Ordinal_518
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_518(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x8007F00DULL, false, 0x0U, "Ordinal_518[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_518(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x8007F00DULL, false, 0x0U, "Ordinal_518[invalid_handle_scratch]");
    // shlwapi!Ordinal_519
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_519(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x8007F00DULL, false, 0x0U, "Ordinal_519[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_519(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x8007F00DULL, false, 0x0U, "Ordinal_519[calib_typed_scratch]");
    // shlwapi!Ordinal_520
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_520(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_520[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_520(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_520[null_zero]");
    // shlwapi!Ordinal_521
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_521(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_521[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_521(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_521[null_zero]");
    // shlwapi!Ordinal_522
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_522(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_522[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_522(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_522[null_zero]");
    // shlwapi!Ordinal_523
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_523(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_523[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_523(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_523[null_zero]");
    // shlwapi!Ordinal_524
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_524(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_524[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_524(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_524[null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_13)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_525
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_525(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_525[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_525(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_525[null_zero]");
    // shlwapi!Ordinal_526
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_526(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_526[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_526(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_526[null_zero]");
    // shlwapi!Ordinal_527
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_527(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_527[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_527(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_527[null_zero]");
    // shlwapi!Ordinal_528
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_528(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int16_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_528[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_528(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int16_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_528[null_zero]");
    // shlwapi!Ordinal_529
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_529(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_529[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_529(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_529[opt_null_out]");
    // shlwapi!Ordinal_530
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_530(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_530[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_530(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_530[null_zero]");
    // shlwapi!Ordinal_531
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_531(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_531[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_531(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_531[opt_null_out]");
    // shlwapi!Ordinal_532
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_532(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_532[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_532(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_532[null_zero]");
    // shlwapi!Ordinal_533
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_533(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_533[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_533(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_533[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_534
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_534(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_534[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_534(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_534[opt_null_out]");
    // shlwapi!Ordinal_535
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_535(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide)), 0x80070057ULL, false, 0x0U, "Ordinal_535[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_535(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_535[null_zero]");
    // shlwapi!Ordinal_536
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_536(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_536[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_536(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_536[null_zero]");
#endif
    // shlwapi!Ordinal_537
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_537(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x57ULL, false, 0x0U, "Ordinal_537[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_537(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x57ULL, false, 0x0U, "Ordinal_537[calib_typed_sized32]");
    // shlwapi!Ordinal_539
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_539(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_539[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_539(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004001ULL, false, 0x0U, "Ordinal_539[null_zero]");
#endif
    // shlwapi!Ordinal_543
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_543(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x7E1U, "Ordinal_543[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_543(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_543[null_zero]");
    // shlwapi!Ordinal_545
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_545(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_545[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_545(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_545[null_zero]");
#endif
    // shlwapi!Ordinal_561
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_561(FromPtr<const wchar_t*>(kSampleWide)), 0x1807ULL, false, 0x490U, "Ordinal_561[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_561(FromPtr<const wchar_t*>(kEmptyWide)), 0x1806ULL, false, 0x0U, "Ordinal_561[invalid_handle_scratch]");
    // shlwapi!Ordinal_571
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_571(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_571[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_571(FromBits<HWND>(0ULL), FromBits<void*>(0ULL), FromBits<std::int64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_571[null_zero]");
    // shlwapi!Ordinal_576
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_576(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x80070006ULL, false, 0x0U, "Ordinal_576[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_576(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 64U), bank.SizedStruct<void**>(5U, 64U)), 0x80070006ULL, false, 0x0U, "Ordinal_576[calib_inv_h_scratch]");
    // shlwapi!Ordinal_577
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_577(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_577[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_577(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_577[opt_null_out]");
    // shlwapi!Ordinal_578
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_578(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint64_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_578[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_578(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint64_t>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_578[null_zero]");
    // shlwapi!Ordinal_581
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_581(bank.SizedStruct<std::int32_t*>(0U, 256U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::int32_t*>(2U, 256U)), 0x1ULL, false, 0x0U, "Ordinal_581[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_581(bank.SizedStruct<std::int32_t*>(0U, 32U), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::int32_t*>(2U, 32U)), 0x1ULL, false, 0x0U, "Ordinal_581[calib_typed_sized32]");
    // shlwapi!Ordinal_611
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_611(FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_611[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_611(FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_611[null_zero]");
#endif
    // shlwapi!Ordinal_613
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_613(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_613[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_613(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_613[null_zero]");
    // shlwapi!Ordinal_627
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_627(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.SizedStruct<std::int64_t*>(3U, 256U)), 0x80070002ULL, false, 0x2U, "Ordinal_627[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_627(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<std::int64_t*>(3U, 256U)), 0x80070002ULL, false, 0x2U, "Ordinal_627[calib_typed_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_14)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!Ordinal_628
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_628(InvalidHandle<HMODULE>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(3U)), 0x80070714ULL, false, 0x714U, "Ordinal_628[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_628(InvalidHandle<HMODULE>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void**>(3U, 64U)), 0x80070714ULL, false, 0x714U, "Ordinal_628[calib_inv_h_scratch]");
    // shlwapi!Ordinal_632
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_632(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_632[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_632(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_632[calib_scalar_ch_7]");
    // shlwapi!Ordinal_635
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_635(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_635[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_635(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_635[calib_typed_alpha_cap256]");
    // shlwapi!Ordinal_637
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_637(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_637[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_637(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_637[null_zero]");
    // shlwapi!Ordinal_638
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_638(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_638[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_638(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "Ordinal_638[null_zero]");
#endif
    // shlwapi!Ordinal_643
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_643(FromBits<const std::uint16_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_643[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_643(bank.SizedStruct<const std::uint16_t*>(0U, 256U), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0xCBU, "Ordinal_643[calib_typed_scratch]");
    // shlwapi!Ordinal_646
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_646(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(6U)), 0x80070003ULL, false, 0x3U, "Ordinal_646[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_646(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(6U)), 0x80070057ULL, false, 0x57U, "Ordinal_646[alt_flags_invalid]");
    // shlwapi!Ordinal_647
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_647(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(6U)), 0x80070003ULL, false, 0x3U, "Ordinal_647[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_647(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(6U)), 0x80070057ULL, false, 0x0U, "Ordinal_647[alt_flags_invalid]");
    // shlwapi!Ordinal_648
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_648(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_648[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_648(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "Ordinal_648[invalid_handle_scratch]");
    // shlwapi!AssocGetPerceivedType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocGetPerceivedType(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<wchar_t**>(3U)), 0x80070002ULL, false, 0x0U, "AssocGetPerceivedType[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocGetPerceivedType(FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<wchar_t**>(3U, 32U)), 0x80070002ULL, false, 0x0U, "AssocGetPerceivedType[calib_typed_sized32]");
    // shlwapi!AssocIsDangerous
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocIsDangerous(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x490U, "AssocIsDangerous[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocIsDangerous(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "AssocIsDangerous[null_zero]");
    // shlwapi!AssocQueryKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryKeyA(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uint32_t>(), FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<HKEY*>(4U)), 0x80070057ULL, false, 0x0U, "AssocQueryKeyA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryKeyA(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::uint32_t>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<HKEY*>(4U)), 0x80070057ULL, false, 0x57U, "AssocQueryKeyA[alt_flags_1]");
    // shlwapi!AssocQueryKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryKeyW(FromBits<std::uint32_t>(0ULL), InvalidHandle<std::uint32_t>(), FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<HKEY*>(4U)), 0x80070057ULL, false, 0x0U, "AssocQueryKeyW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryKeyW(FromBits<std::uint32_t>(1ULL), InvalidHandle<std::uint32_t>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<HKEY*>(4U)), 0x80070057ULL, false, 0x0U, "AssocQueryKeyW[alt_flags_1]");
    // shlwapi!AssocQueryStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringA(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x80070057ULL, false, 0x0U, "AssocQueryStringA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringA(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x80070057ULL, false, 0x57U, "AssocQueryStringA[invalid_handle_scratch]");
    // shlwapi!AssocQueryStringByKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringByKeyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x80070057ULL, false, 0x0U, "AssocQueryStringByKeyW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringByKeyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "AssocQueryStringByKeyW[calib_null_zero]");
    // shlwapi!AssocQueryStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x80070057ULL, false, 0x0U, "AssocQueryStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAssocQueryStringW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x80070057ULL, false, 0x0U, "AssocQueryStringW[invalid_handle_scratch]");
    // shlwapi!ChrCmpIA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChrCmpIA(FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "ChrCmpIA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChrCmpIA(FromBits<std::uint16_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint16_t>(0ULL)), 0x1ULL, false, 0x0U, "ChrCmpIA[calib_scalar_neg42]");
    // shlwapi!ChrCmpIW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChrCmpIW(FromBits<wchar_t>(0ULL), FromBits<wchar_t>(0ULL)), 0x0ULL, false, 0x0U, "ChrCmpIW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChrCmpIW(FromBits<wchar_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<wchar_t>(0ULL)), 0x1ULL, false, 0x0U, "ChrCmpIW[calib_scalar_neg42]");
    // shlwapi!ColorAdjustLuma
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorAdjustLuma(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL), FromBits<std::int32_t>(2ULL)), 0x37ULL, false, 0x0U, "ColorAdjustLuma[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorAdjustLuma(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x42ULL, false, 0x0U, "ColorAdjustLuma[calib_scalar_ch_a]");
    // shlwapi!ColorHLSToRGB
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorHLSToRGB(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint16_t>(2ULL), FromBits<std::uint16_t>(2ULL)), 0x20202ULL, false, 0x0U, "ColorHLSToRGB[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorHLSToRGB(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x10101ULL, false, 0x0U, "ColorHLSToRGB[calib_scalar_ch_a]");
    // shlwapi!ColorRGBToHLS
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorRGBToHLS(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x0U, "ColorRGBToHLS[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorRGBToHLS(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(1U), bank.Scratch<std::uint16_t*>(2U), bank.Scratch<std::uint16_t*>(3U)), 0x0ULL, false, 0x0U, "ColorRGBToHLS[invalid_handle_scratch]");
    // shlwapi!ConnectToConnectionPoint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConnectToConnectionPoint(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x80004005ULL, false, 0x0U, "ConnectToConnectionPoint[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConnectToConnectionPoint(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void**>(0ULL)), 0x80004005ULL, false, 0x0U, "ConnectToConnectionPoint[null_zero]");
    // shlwapi!DelayLoadFailureHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelayLoadFailureHook(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DelayLoadFailureHook[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelayLoadFailureHook(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DelayLoadFailureHook[null_ptr_flag1]");
    // shlwapi!DllGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetClassObject(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL), bank.Scratch<void**>(2U)), 0x80040111ULL, false, 0x0U, "DllGetClassObject[null_first_out_scratch]");
    // shlwapi!DllGetVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetVersion(bank.Scratch<std::uint32_t*>(0U)), 0x80070057ULL, false, 0x0U, "DllGetVersion[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetVersion(FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "DllGetVersion[calib_null_zero]");
}

TEST(Func_Cap3_ShlwApi, Group_15)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!GUIDFromStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGUIDFromStringW(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GUIDFromStringW[invalid_handle_scratch]");
    // shlwapi!GetAcceptLanguagesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAcceptLanguagesA(FromBits<char*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetAcceptLanguagesA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAcceptLanguagesA(bank.Scratch<char*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetAcceptLanguagesA[calib_scratch_cap_256]");
    // shlwapi!GetAcceptLanguagesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAcceptLanguagesW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetAcceptLanguagesW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAcceptLanguagesW(bank.Scratch<wchar_t*>(0U), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetAcceptLanguagesW[calib_scratch_cap_256]");
    // shlwapi!GetMenuPosFromID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMenuPosFromID(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "GetMenuPosFromID[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMenuPosFromID(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x579U, "GetMenuPosFromID[calib_invalid_handle_zero]");
    // shlwapi!IUnknown_AtomicRelease
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIUnknown_AtomicRelease(FromBits<void**>(0ULL)), 0x0ULL, false, 0x0U, "IUnknown_AtomicRelease[null_zero]");
    // shlwapi!IUnknown_Exec
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIUnknown_Exec(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "IUnknown_Exec[calib_null_zero]");
    // shlwapi!IUnknown_QueryStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIUnknown_QueryStatus(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x80004005ULL, false, 0x0U, "IUnknown_QueryStatus[calib_null_zero]");
    // shlwapi!IUnknown_SetSite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIUnknown_SetSite(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80004005ULL, false, 0x0U, "IUnknown_SetSite[calib_null_zero]");
    // shlwapi!IntlStrEqWorkerA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntlStrEqWorkerA(FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "IntlStrEqWorkerA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntlStrEqWorkerA(FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "IntlStrEqWorkerA[calib_null_zero]");
    // shlwapi!IntlStrEqWorkerW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntlStrEqWorkerW(FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "IntlStrEqWorkerW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntlStrEqWorkerW(FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "IntlStrEqWorkerW[calib_null_zero]");
    // shlwapi!MLLoadLibraryA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMLLoadLibraryA(FromBits<const char*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MLLoadLibraryA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMLLoadLibraryA(FromBits<const char*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "MLLoadLibraryA[null_ptr_flag1]");
    // shlwapi!MLLoadLibraryW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMLLoadLibraryW(FromBits<const wchar_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "MLLoadLibraryW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMLLoadLibraryW(FromBits<const wchar_t*>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "MLLoadLibraryW[null_ptr_flag1]");
    // shlwapi!ParseURLA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "ParseURLA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLA(FromBits<const char*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ParseURLA[calib_null_zero]");
    // shlwapi!ParseURLW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "ParseURLW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeParseURLW(FromBits<const wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ParseURLW[calib_null_zero]");
    // shlwapi!PathBuildRootA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathBuildRootA(FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathBuildRootA[calib_null_zero]");
    // shlwapi!PathCompactPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathA(InvalidHwnd<HDC>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "PathCompactPathA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathA(InvalidHwnd<HDC>(), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "PathCompactPathA[calib_invalid_handle_zero]");
    // shlwapi!PathCompactPathExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathExA(bank.Scratch<char*>(0U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathCompactPathExA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathExA(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathCompactPathExA[calib_null_zero]");
    // shlwapi!PathCompactPathExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathExW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathCompactPathExW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathExW(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathCompactPathExW[calib_null_zero]");
    // shlwapi!PathCompactPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathW(InvalidHwnd<HDC>(), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "PathCompactPathW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCompactPathW(InvalidHwnd<HDC>(), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "PathCompactPathW[calib_invalid_handle_zero]");
    // shlwapi!PathCreateFromUrlAlloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCreateFromUrlAlloc(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t**>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCreateFromUrlAlloc[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathCreateFromUrlAlloc(FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<wchar_t**>(1U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "PathCreateFromUrlAlloc[calib_sample_str]");
    // shlwapi!PathFileExistsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x3U, "PathFileExistsA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathFileExistsA[calib_null_zero]");
    // shlwapi!PathFileExistsAndAttributesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsAndAttributesW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3U, "PathFileExistsAndAttributesW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsAndAttributesW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathFileExistsAndAttributesW[calib_null_zero]");
    // shlwapi!PathFileExistsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "PathFileExistsW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFileExistsW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathFileExistsW[calib_null_zero]");
    // shlwapi!PathFindOnPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindOnPathA(FromBits<char*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "PathFindOnPathA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindOnPathA(bank.Scratch<char*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "PathFindOnPathA[calib_scratch_zero_len]");
    // shlwapi!PathFindOnPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindOnPathW(FromBits<wchar_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "PathFindOnPathW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindOnPathW(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "PathFindOnPathW[calib_scratch_zero_len]");
}

TEST(Func_Cap3_ShlwApi, Group_16)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!PathFindSuffixArrayA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindSuffixArrayA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathFindSuffixArrayA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindSuffixArrayA(FromBits<const char*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathFindSuffixArrayA[calib_null_zero]");
    // shlwapi!PathFindSuffixArrayW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindSuffixArrayW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathFindSuffixArrayW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathFindSuffixArrayW(FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathFindSuffixArrayW[calib_null_zero]");
    // shlwapi!PathIsContentTypeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsContentTypeA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "PathIsContentTypeA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsContentTypeA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsContentTypeA[calib_null_zero]");
    // shlwapi!PathIsContentTypeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsContentTypeW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathIsContentTypeW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsContentTypeW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsContentTypeW[calib_null_zero]");
    // shlwapi!PathIsDirectoryA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x3U, "PathIsDirectoryA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsDirectoryA[calib_null_zero]");
    // shlwapi!PathIsDirectoryEmptyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryEmptyA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "PathIsDirectoryEmptyA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryEmptyA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsDirectoryEmptyA[calib_null_zero]");
    // shlwapi!PathIsDirectoryEmptyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryEmptyW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathIsDirectoryEmptyW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryEmptyW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsDirectoryEmptyW[calib_null_zero]");
    // shlwapi!PathIsDirectoryW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x3U, "PathIsDirectoryW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsDirectoryW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsDirectoryW[calib_null_zero]");
    // shlwapi!PathIsNetworkPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsNetworkPathA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "PathIsNetworkPathA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsNetworkPathA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsNetworkPathA[calib_null_zero]");
    // shlwapi!PathIsNetworkPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsNetworkPathW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathIsNetworkPathW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsNetworkPathW(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathIsNetworkPathW[calib_null_zero]");
    // shlwapi!PathIsSystemFolderA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSystemFolderA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSystemFolderA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSystemFolderA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSystemFolderA[calib_null_zero]");
    // shlwapi!PathIsSystemFolderW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSystemFolderW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSystemFolderW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathIsSystemFolderW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathIsSystemFolderW[calib_null_zero]");
    // shlwapi!PathMakePrettyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakePrettyA(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "PathMakePrettyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakePrettyA(bank.Scratch<char*>(0U)), 0x1ULL, false, 0x57U, "PathMakePrettyA[calib_scratch_zero_len]");
    // shlwapi!PathMakePrettyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakePrettyW(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathMakePrettyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakePrettyW(bank.Scratch<wchar_t*>(0U)), 0x1ULL, false, 0x57U, "PathMakePrettyW[calib_scratch_zero_len]");
    // shlwapi!PathMakeSystemFolderA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeSystemFolderA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x3U, "PathMakeSystemFolderA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeSystemFolderA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "PathMakeSystemFolderA[invalid_handle_scratch]");
    // shlwapi!PathMakeSystemFolderW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeSystemFolderW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3U, "PathMakeSystemFolderW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathMakeSystemFolderW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathMakeSystemFolderW[invalid_handle_scratch]");
    // shlwapi!PathSearchAndQualifyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyA[calib_null_zero]");
    // shlwapi!PathSearchAndQualifyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSearchAndQualifyW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathSearchAndQualifyW[calib_null_zero]");
    // shlwapi!PathSetDlgItemPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSetDlgItemPathA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x578U, "PathSetDlgItemPathA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSetDlgItemPathA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x578U, "PathSetDlgItemPathA[calib_invalid_handle_zero]");
    // shlwapi!PathSetDlgItemPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSetDlgItemPathW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x578U, "PathSetDlgItemPathW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathSetDlgItemPathW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x578U, "PathSetDlgItemPathW[calib_invalid_handle_zero]");
    // shlwapi!PathUnExpandEnvStringsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsA(FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsA(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsA[calib_null_zero]");
    // shlwapi!PathUnExpandEnvStringsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnExpandEnvStringsW(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PathUnExpandEnvStringsW[calib_null_zero]");
    // shlwapi!PathUndecorateA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUndecorateA(FromBits<char*>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "PathUndecorateA[arg0_neg42]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUndecorateA(FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "PathUndecorateA[calib_null_zero]");
    // shlwapi!PathUndecorateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUndecorateW(FromBits<wchar_t*>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "PathUndecorateW[arg0_neg42]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUndecorateW(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "PathUndecorateW[calib_null_zero]");
    // shlwapi!PathUnmakeSystemFolderA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnmakeSystemFolderA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "PathUnmakeSystemFolderA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnmakeSystemFolderA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "PathUnmakeSystemFolderA[invalid_handle_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_17)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!PathUnmakeSystemFolderW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnmakeSystemFolderW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "PathUnmakeSystemFolderW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathUnmakeSystemFolderW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x0U, "PathUnmakeSystemFolderW[invalid_handle_scratch]");
    // shlwapi!QISearch
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQISearch(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80004003ULL, false, 0x0U, "QISearch[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQISearch(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80004002ULL, false, 0x0U, "QISearch[invalid_handle_scratch]");
    // shlwapi!SHAnsiToAnsi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAnsiToAnsi(FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHAnsiToAnsi[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAnsiToAnsi(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "SHAnsiToAnsi[calib_typed_alpha_cap256]");
    // shlwapi!SHAnsiToUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAnsiToUnicode(FromBits<const char*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHAnsiToUnicode[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAnsiToUnicode(FromPtr<const char*>(kAlphaAnsi), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x14ULL, false, 0x0U, "SHAnsiToUnicode[calib_typed_alpha_cap256]");
    // shlwapi!SHAutoComplete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAutoComplete(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x80070057ULL, false, 0x36B7U, "SHAutoComplete[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHAutoComplete(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "SHAutoComplete[null_zero]");
    // shlwapi!SHCopyKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCopyKeyA(InvalidHandle<HKEY>(), FromBits<const char*>(0ULL), InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHCopyKeyA[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCopyKeyA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHCopyKeyA[calib_invalid_handle_scratch]");
    // shlwapi!SHCopyKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCopyKeyW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHCopyKeyW[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCopyKeyW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHCopyKeyW[calib_invalid_handle_scratch]");
    // shlwapi!SHCreateStreamOnFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHCreateStreamOnFileA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x80070003ULL, false, 0x3U, "SHCreateStreamOnFileA[invalid_handle_scratch]");
    // shlwapi!SHCreateStreamOnFileEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileEx(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHCreateStreamOnFileEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileEx(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x80070003ULL, false, 0x3U, "SHCreateStreamOnFileEx[invalid_handle_scratch]");
    // shlwapi!SHCreateStreamOnFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHCreateStreamOnFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateStreamOnFileW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(2U)), 0x80070003ULL, false, 0x3U, "SHCreateStreamOnFileW[invalid_handle_scratch]");
    // shlwapi!SHCreateThreadRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateThreadRef(FromBits<std::int32_t*>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHCreateThreadRef[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateThreadRef(FromBits<std::int32_t*>(0ULL), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "SHCreateThreadRef[null_first_out_scratch]");
    // shlwapi!SHCreateWorkerWindowW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateWorkerWindowW(FromBits<void*>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), InvalidHandle<HMENU>(), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "SHCreateWorkerWindowW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHCreateWorkerWindowW(FromBits<void*>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidHandle<HMENU>(), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "SHCreateWorkerWindowW[alt_flags_invalid]");
    // shlwapi!SHDeleteKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteKeyA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "SHDeleteKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteKeyA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "SHDeleteKeyA[calib_invalid_handle_scratch]");
    // shlwapi!SHDeleteKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteKeyW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHDeleteKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteKeyW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "SHDeleteKeyW[calib_invalid_handle_scratch]");
    // shlwapi!SHDeleteValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL)), 0x6ULL, false, 0x0U, "SHDeleteValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x6ULL, false, 0x0U, "SHDeleteValueA[calib_invalid_handle_scratch]");
    // shlwapi!SHDeleteValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHDeleteValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHDeleteValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x6ULL, false, 0x0U, "SHDeleteValueW[calib_invalid_handle_scratch]");
    // shlwapi!SHEnumKeyExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x6ULL, false, 0x0U, "SHEnumKeyExA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumKeyExA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "SHEnumKeyExA[calib_inv_h_sized32]");
    // shlwapi!SHEnumKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x6ULL, false, 0x0U, "SHEnumKeyExW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumKeyExW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x6ULL, false, 0x0U, "SHEnumKeyExW[calib_inv_h_sized32]");
    // shlwapi!SHEnumValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<void*>(5U, 64U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x6ULL, false, 0x0U, "SHEnumValueA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumValueA(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<void*>(5U, 32U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x6ULL, false, 0x0U, "SHEnumValueA[calib_inv_h_sized32]");
    // shlwapi!SHEnumValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.SizedStruct<std::uint32_t*>(4U, 64U), bank.SizedStruct<void*>(5U, 64U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes)), 0x6ULL, false, 0x0U, "SHEnumValueW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHEnumValueW(InvalidHandle<HKEY>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.SizedStruct<std::uint32_t*>(4U, 32U), bank.SizedStruct<void*>(5U, 32U), bank.OutLen<std::uint32_t*>(6U, 0ULL)), 0x6ULL, false, 0x0U, "SHEnumValueW[calib_inv_h_sized32]");
    // shlwapi!SHGetInverseCMAP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetInverseCMAP(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80004003ULL, false, 0x0U, "SHGetInverseCMAP[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetInverseCMAP(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(kScratchBytes)), 0x80070057ULL, false, 0x0U, "SHGetInverseCMAP[calib_scratch_cap_256]");
    // shlwapi!SHGetThreadRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetThreadRef(bank.Scratch<void**>(0U)), 0x80004002ULL, false, 0x0U, "SHGetThreadRef[invalid_handle_scratch]");
    // shlwapi!SHGetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x6ULL, false, 0x0U, "SHGetValueA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetValueA(InvalidHandle<HKEY>(), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHGetValueA[calib_invalid_handle_zero]");
    // shlwapi!SHGetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x6ULL, false, 0x0U, "SHGetValueW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetValueW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHGetValueW[calib_invalid_handle_zero]");
    // shlwapi!SHGetViewStatePropertyBag
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetViewStatePropertyBag(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "SHGetViewStatePropertyBag[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHGetViewStatePropertyBag(bank.Scratch<const void*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "SHGetViewStatePropertyBag[calib_nonexistent_path]");
}

TEST(Func_Cap3_ShlwApi, Group_18)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!SHIsChildOrSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHIsChildOrSelf(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x0U, "SHIsChildOrSelf[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHIsChildOrSelf(InvalidHwnd<HWND>(), FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "SHIsChildOrSelf[calib_invalid_handle_zero]");
    // shlwapi!SHIsLowMemoryMachine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHIsLowMemoryMachine(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHIsLowMemoryMachine[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHIsLowMemoryMachine(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "SHIsLowMemoryMachine[calib_scalar_neg42]");
    // shlwapi!SHLoadIndirectString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLoadIndirectString(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "SHLoadIndirectString[calib_null_zero]");
    // shlwapi!SHLockShared
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLockShared(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHLockShared[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHLockShared(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "SHLockShared[null_ptr_flag1]");
    // shlwapi!SHMessageBoxCheckA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHMessageBoxCheckA(FromBits<HWND>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "SHMessageBoxCheckA[null_ptr_invalid_flag]");
    // shlwapi!SHMessageBoxCheckW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHMessageBoxCheckW(FromBits<HWND>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "SHMessageBoxCheckW[null_ptr_invalid_flag]");
    // shlwapi!SHOpenRegStream2A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHOpenRegStream2A(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHOpenRegStream2A[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHOpenRegStream2A(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHOpenRegStream2A[calib_invalid_handle_scratch]");
    // shlwapi!SHOpenRegStream2W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHOpenRegStream2W(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHOpenRegStream2W[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHOpenRegStream2W(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHOpenRegStream2W[calib_invalid_handle_scratch]");
    // shlwapi!SHOpenRegStreamA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHOpenRegStreamA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL)), { 0x7FFC72F99128ULL, 0x76CF6208ULL }, "SHOpenRegStreamA[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHOpenRegStreamA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL)), { 0x7FFC72F99128ULL, 0x76CF6208ULL }, "SHOpenRegStreamA[invalid_handle_scratch]");
    // shlwapi!SHOpenRegStreamW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHOpenRegStreamW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL)), { 0x7FFC72F99128ULL, 0x76CF6208ULL }, "SHOpenRegStreamW[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHOpenRegStreamW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL)), { 0x7FFC72F99128ULL, 0x76CF6208ULL }, "SHOpenRegStreamW[invalid_handle_scratch]");
    // shlwapi!SHPinDllOfCLSID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHPinDllOfCLSID(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "SHPinDllOfCLSID[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHPinDllOfCLSID(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "SHPinDllOfCLSID[calib_typed_sized32]");
    // shlwapi!SHPropertyBag_WriteBSTR
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHPropertyBag_WriteBSTR(FromBits<void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHPropertyBag_WriteBSTR[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHPropertyBag_WriteBSTR(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "SHPropertyBag_WriteBSTR[calib_null_zero]");
    // shlwapi!SHQueryInfoKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryInfoKeyA(InvalidHandle<HKEY>(), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "SHQueryInfoKeyA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryInfoKeyA(InvalidHandle<HKEY>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHQueryInfoKeyA[calib_invalid_handle_zero]");
    // shlwapi!SHQueryInfoKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryInfoKeyW(InvalidHandle<HKEY>(), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x6ULL, false, 0x0U, "SHQueryInfoKeyW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryInfoKeyW(InvalidHandle<HKEY>(), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHQueryInfoKeyW[calib_invalid_handle_zero]");
    // shlwapi!SHQueryValueExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryValueExA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x6ULL, false, 0x0U, "SHQueryValueExA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryValueExA(InvalidHandle<HKEY>(), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHQueryValueExA[calib_invalid_handle_zero]");
    // shlwapi!SHQueryValueExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryValueExW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.OutLen<std::uint32_t*>(5U, 0ULL)), 0x6ULL, false, 0x0U, "SHQueryValueExW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHQueryValueExW(InvalidHandle<HKEY>(), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x6ULL, false, 0x0U, "SHQueryValueExW[calib_invalid_handle_zero]");
    // shlwapi!SHRegCreateUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyA[invalid_handle_scratch]");
    // shlwapi!SHRegCreateUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegCreateUSKeyW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegCreateUSKeyW[invalid_handle_scratch]");
    // shlwapi!SHRegDeleteEmptyUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteEmptyUSKeyA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteEmptyUSKeyA[null_ptr_flag1]");
    // shlwapi!SHRegDeleteEmptyUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteEmptyUSKeyW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteEmptyUSKeyW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteEmptyUSKeyW[null_ptr_flag1]");
    // shlwapi!SHRegDeleteUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteUSValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x57U, "SHRegDeleteUSValueA[null_ptr_flag1]");
    // shlwapi!SHRegDeleteUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteUSValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDeleteUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SHRegDeleteUSValueW[null_ptr_flag1]");
    // shlwapi!SHRegDuplicateHKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDuplicateHKey(FromBits<HKEY>(0ULL)), 0x0ULL, false, 0x0U, "SHRegDuplicateHKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegDuplicateHKey(FromBits<HKEY>(1ULL)), 0x0ULL, false, 0x0U, "SHRegDuplicateHKey[arg0_one]");
    // shlwapi!SHRegEnumUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyA[calib_typed_scratch]");
    // shlwapi!SHRegEnumUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSKeyW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSKeyW[calib_typed_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_19)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!SHRegEnumUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueA(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueA[calib_typed_scratch]");
    // shlwapi!SHRegEnumUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, kScratchBytes), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegEnumUSValueW(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<std::uint32_t*>(4U), bank.SizedStruct<void*>(5U, 256U), bank.OutLen<std::uint32_t*>(6U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegEnumUSValueW[calib_typed_scratch]");
    // shlwapi!SHRegGetBoolUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SHRegGetBoolUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueA[calib_typed_alpha_cap256]");
    // shlwapi!SHRegGetBoolUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolUSValueW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolUSValueW[calib_typed_alpha_cap256]");
    // shlwapi!SHRegGetBoolValueFromHKCUHKLM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolValueFromHKCUHKLM(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolValueFromHKCUHKLM[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetBoolValueFromHKCUHKLM(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetBoolValueFromHKCUHKLM[calib_typed_alpha_cap256]");
    // shlwapi!SHRegGetIntW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetIntW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetIntW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetIntW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHRegGetIntW[calib_invalid_handle_scratch]");
    // shlwapi!SHRegGetPathA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetPathA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegGetPathA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetPathA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHRegGetPathA[calib_invalid_handle_scratch]");
    // shlwapi!SHRegGetPathW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetPathW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegGetPathW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetPathW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHRegGetPathW[calib_invalid_handle_scratch]");
    // shlwapi!SHRegGetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "SHRegGetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x57ULL, false, 0x0U, "SHRegGetValueA[calib_invalid_handle_scratch]");
    // shlwapi!SHRegGetValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetValueW(FromBits<HKEY>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x57ULL, false, 0x0U, "SHRegGetValueW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegGetValueW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x57ULL, false, 0x0U, "SHRegGetValueW[calib_invalid_handle_scratch]");
    // shlwapi!SHRegOpenUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyA(FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyA[invalid_handle_scratch]");
    // shlwapi!SHRegOpenUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyW(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegOpenUSKeyW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegOpenUSKeyW[invalid_handle_scratch]");
    // shlwapi!SHRegQueryInfoUSKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyA(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyA(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyA[calib_typed_alpha_cap256]");
    // shlwapi!SHRegQueryInfoUSKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyW(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryInfoUSKeyW(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes), bank.Scratch<std::uint32_t*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryInfoUSKeyW[calib_typed_alpha_cap256]");
    // shlwapi!SHRegQueryUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueA(FromBits<void*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegQueryUSValueA[calib_typed_alpha_cap256]");
    // shlwapi!SHRegQueryUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueW(FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegQueryUSValueW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegQueryUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<std::uint32_t*>(2U), bank.SizedStruct<void*>(3U, 256U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SHRegQueryUSValueW[calib_typed_alpha_cap256]");
    // shlwapi!SHRegSetPathA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHRegSetPathA(bank.LiveRegKey<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x6ULL }, "SHRegSetPathA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetPathA(InvalidHandle<HKEY>(), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHRegSetPathA[calib_inv_h_scratch]");
    // shlwapi!SHRegSetPathW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSHRegSetPathW(bank.LiveRegKey<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0x6ULL }, "SHRegSetPathW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetPathW(InvalidHandle<HKEY>(), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHRegSetPathW[calib_inv_h_scratch]");
    // shlwapi!SHRegSetUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x57U, "SHRegSetUSValueA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueA(FromPtr<const char*>(kAlphaAnsi), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueA[calib_typed_alpha_cap256]");
    // shlwapi!SHRegSetUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegSetUSValueW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegSetUSValueW[calib_typed_alpha_cap256]");
    // shlwapi!SHRegWriteUSValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueA[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueA(bank.Scratch<void*>(0U), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueA[calib_typed_scratch]");
    // shlwapi!SHRegWriteUSValueW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueW[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegWriteUSValueW(bank.Scratch<void*>(0U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uint32_t>(16ULL), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SHRegWriteUSValueW[calib_typed_scratch]");
    // shlwapi!SHRegisterValidateTemplate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegisterValidateTemplate(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SHRegisterValidateTemplate[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRegisterValidateTemplate(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "SHRegisterValidateTemplate[null_ptr_flag1]");
    // shlwapi!SHReleaseThreadRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHReleaseThreadRef(), 0x1ULL, false, 0x0U, "SHReleaseThreadRef[zero_arg_idempotent]");
    // shlwapi!SHRunIndirectRegClientCommand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRunIndirectRegClientCommand(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x80070002ULL, false, 0x0U, "SHRunIndirectRegClientCommand[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHRunIndirectRegClientCommand(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x80070002ULL, false, 0x0U, "SHRunIndirectRegClientCommand[invalid_handle_scratch]");
}

TEST(Func_Cap3_ShlwApi, Group_20)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // shlwapi!SHSendMessageBroadcastA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSendMessageBroadcastA(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "SHSendMessageBroadcastA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSendMessageBroadcastA(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x0U, "SHSendMessageBroadcastA[null_ptr_flag1]");
    // shlwapi!SHSendMessageBroadcastW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSendMessageBroadcastW(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "SHSendMessageBroadcastW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSendMessageBroadcastW(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x0U, "SHSendMessageBroadcastW[null_ptr_flag1]");
    // shlwapi!SHSetValueA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSetValueA(FromBits<HKEY>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHSetValueA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSetValueA(InvalidHandle<HKEY>(), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x6ULL, false, 0x0U, "SHSetValueA[calib_invalid_handle_scratch]");
    // shlwapi!SHSkipJunction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSkipJunction(FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>()), 0x0ULL, false, 0x0U, "SHSkipJunction[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHSkipJunction(FromBits<void*>(0ULL), FromBits<const GUID*>(0ULL)), 0x0ULL, false, 0x0U, "SHSkipJunction[calib_null_zero]");
    // shlwapi!SHUnicodeToAnsi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToAnsi(FromBits<const wchar_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHUnicodeToAnsi[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToAnsi(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x14ULL, false, 0x0U, "SHUnicodeToAnsi[calib_typed_alpha_cap256]");
    // shlwapi!SHUnicodeToAnsiCP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToAnsiCP(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<char*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "SHUnicodeToAnsiCP[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToAnsiCP(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.Scratch<char*>(2U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "SHUnicodeToAnsiCP[calib_sample_str]");
    // shlwapi!SHUnicodeToUnicode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToUnicode(FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SHUnicodeToUnicode[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSHUnicodeToUnicode(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x14ULL, false, 0x0U, "SHUnicodeToUnicode[calib_typed_alpha_cap256]");
    // shlwapi!StrFormatByteSize64A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatByteSize64A(FromBits<std::int64_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFormatByteSize64A[null_zero]");
    // shlwapi!StrFormatByteSizeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatByteSizeA(FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFormatByteSizeA[calib_null_zero]");
    // shlwapi!StrFormatByteSizeEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatByteSizeEx(FromBits<std::uint64_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "StrFormatByteSizeEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatByteSizeEx(FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x80070057ULL, false, 0x0U, "StrFormatByteSizeEx[calib_scratch_cap_256]");
    // shlwapi!StrFormatByteSizeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatByteSizeW(FromBits<std::int64_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFormatByteSizeW[calib_null_zero]");
    // shlwapi!StrFormatKBSizeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatKBSizeA(FromBits<std::int64_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFormatKBSizeA[null_zero]");
    // shlwapi!StrFormatKBSizeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFormatKBSizeW(FromBits<std::int64_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFormatKBSizeW[calib_null_zero]");
    // shlwapi!StrFromTimeIntervalA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFromTimeIntervalA(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFromTimeIntervalA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFromTimeIntervalA(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFromTimeIntervalA[calib_scratch_cap_256]");
    // shlwapi!StrFromTimeIntervalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFromTimeIntervalW(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFromTimeIntervalW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrFromTimeIntervalW(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrFromTimeIntervalW[calib_scratch_cap_256]");
    // shlwapi!StrNCatA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrNCatA(FromBits<char*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrNCatA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrNCatA(FromBits<char*>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrNCatA[calib_null_zero]");
    // shlwapi!StrNCatW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrNCatW(FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrNCatW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrNCatW(FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StrNCatW[calib_null_zero]");
    // shlwapi!StrRetToBufA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToBufA(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x80004005ULL, false, 0x0U, "StrRetToBufA[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToBufA(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "StrRetToBufA[calib_scratch_zero_len]");
    // shlwapi!StrRetToBufW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToBufW(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x80004005ULL, false, 0x0U, "StrRetToBufW[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToBufW(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x80004005ULL, false, 0x0U, "StrRetToBufW[calib_scratch_zero_len]");
    // shlwapi!StrRetToStrA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToStrA(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "StrRetToStrA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToStrA(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "StrRetToStrA[calib_scratch_zero_len]");
    // shlwapi!StrRetToStrW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToStrW(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<wchar_t**>(2U)), 0x80004005ULL, false, 0x0U, "StrRetToStrW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrRetToStrW(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t**>(2U)), 0x80004005ULL, false, 0x0U, "StrRetToStrW[calib_scratch_zero_len]");
    // shlwapi!UrlFixupW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUrlFixupW(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "UrlFixupW[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUrlFixupW(FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<wchar_t*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "UrlFixupW[calib_nonexistent_path]");
    // shlwapi!WhichPlatform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWhichPlatform(), 0x2ULL, false, 0x0U, "WhichPlatform[zero_arg_idempotent]");
    // shlwapi!wvnsprintfA
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvnsprintfA(FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<char*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "wvnsprintfA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvnsprintfA(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<char*>(3U)), 0xFFFFFFFFULL, false, 0x0U, "wvnsprintfA[invalid_handle_scratch]");
    // shlwapi!wvnsprintfW
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvnsprintfW(FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<char*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "wvnsprintfW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvnsprintfW(bank.Scratch<wchar_t*>(0U), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<char*>(3U)), 0xFFFFFFFFULL, false, 0x0U, "wvnsprintfW[invalid_handle_scratch]");
}
