/// @file Func_Cap3_User32.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `user32.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/User32Exports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::User32;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_User32, Group_01)
{
    RaiiBank bank;
    // user32!Ordinal_1502
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1502(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x5U, "Ordinal_1502[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1502(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x5U, "Ordinal_1502[calib_inv_h_sized32]");
    // user32!Ordinal_1550
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1550(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(1U, 256U), bank.SizedStruct<std::uint64_t*>(2U, 256U)), 0x0ULL, false, 0x578U, "Ordinal_1550[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1550(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint64_t*>(1U, 32U), bank.SizedStruct<std::uint64_t*>(2U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_1550[calib_typed_sized32]");
    // user32!Ordinal_1551
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1551(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL)), 0x0ULL, false, 0x57U, "Ordinal_1551[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1551(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_1551[calib_scalar_ch_a]");
    // user32!Ordinal_1552
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1552(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x578U, "Ordinal_1552[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1552(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_1552[calib_typed_sized32]");
    // user32!Ordinal_1554
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1554(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_1554[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1554(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_1554[alt_flags_invalid]");
    // user32!Ordinal_2001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2001(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2001[calib_typed_scratch]");
    // user32!Ordinal_2002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2002(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2002[calib_typed_scratch]");
    // user32!Ordinal_2005
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2005(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "Ordinal_2005[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2005(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2005[null_zero]");
    // user32!Ordinal_2010
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2010(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "Ordinal_2010[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2010(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(2U, 32U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "Ordinal_2010[calib_inv_h_sized32]");
    // user32!Ordinal_2506
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2506(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x5U, "Ordinal_2506[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2506(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x5U, "Ordinal_2506[calib_inv_h_sized32]");
    // user32!Ordinal_2507
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2507(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_2507[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2507(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x0U, "Ordinal_2507[calib_scalar_ch_a]");
    // user32!Ordinal_2508
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2508(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x0ULL, false, 0x57U, "Ordinal_2508[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2508(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_2508[calib_scalar_ch_a]");
    // user32!Ordinal_2509
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2509(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x5U, "Ordinal_2509[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2509(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x5U, "Ordinal_2509[calib_typed_sized32]");
    // user32!Ordinal_2510
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2510(FromBits<std::uint64_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2510[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2510(FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2510[calib_scalar_ch_a]");
    // user32!Ordinal_2511
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2511(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2511[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2511(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2511[null_zero]");
    // user32!Ordinal_2512
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2512(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_2512[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2512(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_2512[invalid_handle_scratch]");
    // user32!Ordinal_2513
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2513(FromBits<std::uint32_t>(1ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x57U, "Ordinal_2513[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2513(FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2513[null_zero]");
    // user32!Ordinal_2514
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2514(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2514[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2514(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2514[calib_scalar_ch_a]");
    // user32!Ordinal_2515
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2515(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2515[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2515(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2515[calib_scalar_ch_a]");
    // user32!Ordinal_2516
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2516(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x0ULL, false, 0x5U, "Ordinal_2516[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2516(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2516[calib_typed_scratch]");
    // user32!Ordinal_2517
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2517(FromBits<HANDLE>(0ULL)), 0x3ULL, false, 0x0U, "Ordinal_2517[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2517(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_2517[arg0_one]");
    // user32!Ordinal_2519
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2519(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2519[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2519(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x57U, "Ordinal_2519[calib_scalar_ch_7]");
    // user32!Ordinal_2522
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2522(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "Ordinal_2522[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2522(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2522[null_zero]");
    // user32!Ordinal_2523
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2523(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2523[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2523(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2523[calib_typed_sized32]");
    // user32!Ordinal_2525
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2525(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2525[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2525(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2525[calib_inv_h_sized32]");
}

TEST(Func_Cap3_User32, Group_02)
{
    RaiiBank bank;
    // user32!Ordinal_2526
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2526(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x57U, "Ordinal_2526[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2526(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x57U, "Ordinal_2526[alt_flags_invalid]");
    // user32!Ordinal_2527
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2527(InvalidHwnd<HDESK>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_2527[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2527(InvalidHwnd<HDESK>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_2527[calib_inv_h_sized32]");
    // user32!Ordinal_2529
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2529(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "Ordinal_2529[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2529(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2529[null_zero]");
    // user32!Ordinal_2530
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2530(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x5B4U, "Ordinal_2530[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2530(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(16ULL)), 0x0ULL, false, 0x5B4U, "Ordinal_2530[opt_null_out]");
    // user32!Ordinal_2531
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2531(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(2U, 64U), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "Ordinal_2531[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2531(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<const void*>(2U, 32U), FromBits<std::uintptr_t>(16ULL)), 0x0ULL, false, 0x57U, "Ordinal_2531[calib_inv_h_sized32]");
    // user32!Ordinal_2532
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2532(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_2532[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2532(FromBits<HANDLE>(1ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "Ordinal_2532[arg0_one]");
    // user32!Ordinal_2534
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2534(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x5U, "Ordinal_2534[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2534(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x5U, "Ordinal_2534[calib_inv_h_sized32]");
    // user32!Ordinal_2537
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2537(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2537[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2537(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2537[null_zero]");
    // user32!Ordinal_2538
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2538(bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "Ordinal_2538[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2538(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2538[null_zero]");
    // user32!Ordinal_2539
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2539(FromBits<std::uint16_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_2539[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2539(FromBits<std::uint16_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_2539[calib_scalar_ch_a]");
    // user32!Ordinal_2540
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2540(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "Ordinal_2540[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2540(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2540[null_zero]");
    // user32!Ordinal_2541
    ExpectValEq(API::InvokeOrdinal_2541(0U), 0ULL, "Ordinal_2541[zero]");
    { const auto qs = API::InvokeOrdinal_2541(0xFFFFU); ASSERT_TRUE(qs.has_value()); EXPECT_EQ((static_cast<std::uint64_t>(*qs) & ~0xFFFFFFFFULL), 0ULL); }
    // user32!Ordinal_2545
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2545(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "Ordinal_2545[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2545(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2545[calib_typed_sized32]");
    // user32!Ordinal_2546
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2546(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x0U, "Ordinal_2546[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2546(FromBits<std::uintptr_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "Ordinal_2546[calib_typed_alpha_cap256]");
    // user32!Ordinal_2550
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2550(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "Ordinal_2550[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2550(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_2550[calib_typed_sized32]");
    // user32!Ordinal_2553
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2553(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(3U, 256U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HKL>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2553[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2553(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(3U), bank.Scratch<wchar_t*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HKL>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2553[invalid_handle_scratch]");
    // user32!Ordinal_2554
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2554(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x57U, "Ordinal_2554[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2554(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_2554[calib_scalar_ch_a]");
    // user32!Ordinal_2555
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2555(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFULL, false, 0x0U, "Ordinal_2555[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2555(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFULL, false, 0x0U, "Ordinal_2555[calib_typed_alpha_cap256]");
    // user32!Ordinal_2556
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2556(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2556[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2556(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2556[null_zero]");
    // user32!Ordinal_2557
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2557(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_2557[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2557(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2557[calib_typed_sized32]");
    // user32!Ordinal_2558
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2558(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "Ordinal_2558[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2558(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2558[calib_typed_sized32]");
    // user32!Ordinal_2559
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2559(InvalidHwnd<HWND>(), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x578U, "Ordinal_2559[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2559(InvalidHwnd<HWND>(), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2559[calib_inv_h_sized32]");
    // user32!Ordinal_2566
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2566(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL), FromBits<char>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2566[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2566(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<char>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2566[calib_scalar_ch_a]");
    // user32!Ordinal_2567
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2567(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2567[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2567(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2567[calib_scalar_ch_a]");
    // user32!Ordinal_2568
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2568(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "Ordinal_2568[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2568(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2568[null_zero]");
}

TEST(Func_Cap3_User32, Group_03)
{
    RaiiBank bank;
    // user32!Ordinal_2569
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2569(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "Ordinal_2569[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2569(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2569[null_zero]");
    // user32!Ordinal_2570
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2570(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x0ULL, false, 0x57U, "Ordinal_2570[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2570(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5A4U, "Ordinal_2570[calib_scalar_ch_a]");
    // user32!Ordinal_2572
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2572(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x578U, "Ordinal_2572[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2572(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2572[calib_typed_sized32]");
    // user32!Ordinal_2573
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2573(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x57U, "Ordinal_2573[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2573(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "Ordinal_2573[calib_scalar_ch_a]");
    // user32!Ordinal_2574
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2574(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x57U, "Ordinal_2574[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2574(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "Ordinal_2574[calib_scalar_ch_a]");
    // user32!Ordinal_2575
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2575(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_2575[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2575(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "Ordinal_2575[alt_flags_invalid]");
    // user32!Ordinal_2576
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2576(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x5U, "Ordinal_2576[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2576(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2576[null_zero]");
    // user32!Ordinal_2578
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2578(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2578[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2578(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2578[null_zero]");
    // user32!Ordinal_2579
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2579(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x578U, "Ordinal_2579[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2579(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2579[calib_inv_h_sized32]");
    // user32!Ordinal_2581
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2581(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "Ordinal_2581[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2581(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "Ordinal_2581[invalid_handle_scratch]");
    // user32!Ordinal_2582
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2582(bank.LiveWindow<HWND>()), 0x2ULL, false, 0x0U, "Ordinal_2582[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2582(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "Ordinal_2582[invalid_handle_scratch]");
    // user32!Ordinal_2584
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2584(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2584[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2584(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2584[null_zero]");
    // user32!Ordinal_2585
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2585(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2585[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2585(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x578U, "Ordinal_2585[calib_inv_h_scratch]");
    // user32!Ordinal_2586
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2586(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_2586[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2586(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_2586[calib_typed_sized32]");
    // user32!Ordinal_2588
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2588(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "Ordinal_2588[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2588(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2588[null_zero]");
    // user32!Ordinal_2589
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2589(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "Ordinal_2589[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2589(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2589[calib_typed_sized32]");
    // user32!Ordinal_2590
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2590(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_2590[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2590(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_2590[calib_typed_sized32]");
    // user32!Ordinal_2591
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2591(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x57U, "Ordinal_2591[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2591(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_2591[calib_scalar_ch_a]");
    // user32!Ordinal_2592
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2592(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "Ordinal_2592[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2592(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2592[null_zero]");
    // user32!Ordinal_2593
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2593(FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "Ordinal_2593[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2593(FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.SizedStruct<void*>(4U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_2593[calib_typed_sized32]");
    // user32!Ordinal_2594
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2594(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL), FromBits<std::uint32_t>(2ULL), FromBits<std::uint32_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x1ULL, false, 0x0U, "Ordinal_2594[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2594(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_2594[calib_scalar_ch_a]");
    // user32!Ordinal_2595
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2595(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL), FromBits<std::uintptr_t>(2ULL)), 0x1ULL, false, 0x0U, "Ordinal_2595[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2595(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_2595[calib_scalar_ch_a]");
    // user32!Ordinal_2600
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2600(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_2600[null_zero]");
    // user32!Ordinal_2606
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2606(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_2606[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2606(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_2606[calib_scalar_ch_a]");
    // user32!Ordinal_2608
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2608(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "Ordinal_2608[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2608(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x0U, "Ordinal_2608[calib_typed_scratch]");
}

TEST(Func_Cap3_User32, Group_04)
{
    RaiiBank bank;
    // user32!Ordinal_2609
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2609(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "Ordinal_2609[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2609(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_2609[calib_typed_sized32]");
    // user32!Ordinal_2610
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2610(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_2610[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2610(bank.SizedStruct<const void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_2610[calib_typed_sized32]");
    // user32!Ordinal_2611
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2611(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2611[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2611(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2611[null_zero]");
    // user32!Ordinal_2612
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2612(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "Ordinal_2612[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2612(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2612[null_zero]");
    // user32!Ordinal_2614
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2614(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x1ULL, false, 0x578U, "Ordinal_2614[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2614(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x1ULL, false, 0x578U, "Ordinal_2614[calib_inv_h_sized32]");
    // user32!Ordinal_2615
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2615(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2615[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2615(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2615[null_zero]");
    // user32!Ordinal_2616
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2616(bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "Ordinal_2616[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2616(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2616[null_zero]");
    // user32!Ordinal_2617
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2617(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2617[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2617(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2617[null_zero]");
    // user32!Ordinal_2618
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2618(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U), FromBits<std::uint32_t>(0ULL)), 0xC0262337ULL, false, 0x0U, "Ordinal_2618[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2618(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), FromBits<std::uint32_t>(0ULL)), 0xC0262337ULL, false, 0x0U, "Ordinal_2618[calib_typed_sized32]");
    // user32!Ordinal_2619
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2619(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "Ordinal_2619[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2619(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U)), 0x57ULL, false, 0x0U, "Ordinal_2619[calib_typed_sized32]");
    // user32!Ordinal_2620
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2620(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::uintptr_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0xC0262337ULL, false, 0x57U, "Ordinal_2620[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2620(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<const void*>(3U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(5U)), 0xC0262337ULL, false, 0x57U, "Ordinal_2620[invalid_handle_scratch]");
    // user32!Ordinal_2621
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2621(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2621[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2621(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2621[null_zero]");
    // user32!Ordinal_2627
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2627(bank.LiveWindow<HWND>(), bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "Ordinal_2627[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2627(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2627[null_zero]");
    // user32!Ordinal_2633
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2633(InvalidHwnd<HWND>(), bank.SizedStruct<const void*>(1U, 64U), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x57U, "Ordinal_2633[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2633(InvalidHwnd<HWND>(), bank.SizedStruct<const void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2633[calib_inv_h_sized32]");
    // user32!Ordinal_2634
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2634(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x1ULL, false, 0x0U, "Ordinal_2634[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2634(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x1ULL, false, 0x0U, "Ordinal_2634[calib_scalar_ch_a]");
    // user32!Ordinal_2635
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2635(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2635[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2635(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2635[null_zero]");
    // user32!Ordinal_2636
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2636(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x578U, "Ordinal_2636[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2636(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_2636[calib_scalar_ch_a]");
    // user32!Ordinal_2637
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2637(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2637[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2637(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "Ordinal_2637[calib_typed_sized32]");
    // user32!Ordinal_2638
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2638(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2638[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2638(bank.SizedStruct<const void*>(0U, 32U), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2638[calib_typed_sized32]");
    // user32!Ordinal_2639
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2639(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_2639[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2639(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_2639[calib_scalar_ch_a]");
    // user32!Ordinal_2640
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2640(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_2640[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2640(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_2640[null_zero]");
    // user32!Ordinal_2641
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2641(bank.Scratch<void*>(0U), FromBits<const void*>(1ULL), bank.Scratch<void*>(2U), FromBits<const void*>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_2641[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2641(FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_2641[null_zero]");
    // user32!Ordinal_2642
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2642(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2642[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2642(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2642[invalid_handle_scratch]");
    // user32!Ordinal_2643
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2643(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2643[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2643(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2643[null_zero]");
    // user32!Ordinal_2644
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2644(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2644[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2644(FromBits<HWND>(1ULL)), 0x0ULL, false, 0x578U, "Ordinal_2644[arg0_one]");
}

TEST(Func_Cap3_User32, Group_05)
{
    RaiiBank bank;
    // user32!Ordinal_2645
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2645(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x80004005ULL, false, 0x0U, "Ordinal_2645[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2645(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x80004005ULL, false, 0x0U, "Ordinal_2645[calib_scalar_ch_a]");
    // user32!Ordinal_2647
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2647(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "Ordinal_2647[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2647(bank.SizedStruct<const void*>(0U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "Ordinal_2647[calib_typed_sized32]");
    // user32!Ordinal_2648
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2648(bank.Scratch<const void*>(0U)), 0x1ULL, false, 0x0U, "Ordinal_2648[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2648(bank.SizedStruct<const void*>(0U, 32U)), 0x1ULL, false, 0x0U, "Ordinal_2648[calib_typed_sized32]");
    // user32!Ordinal_2649
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2649(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2649[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2649(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2649[null_zero]");
    // user32!Ordinal_2650
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2650(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(kScratchBytes), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "Ordinal_2650[calib_typed_alpha_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2650(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(16ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "Ordinal_2650[calib_typed_scratch]");
    // user32!Ordinal_2651
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2651(FromBits<std::uint16_t>(0ULL), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x57U, "Ordinal_2651[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2651(FromBits<std::uint16_t>(0ULL), bank.SizedStruct<const void*>(1U, 32U)), 0x0ULL, false, 0x57U, "Ordinal_2651[calib_typed_sized32]");
    // user32!Ordinal_2652
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2652(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x5B5U, "Ordinal_2652[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2652(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x5B5U, "Ordinal_2652[calib_typed_sized32]");
    // user32!Ordinal_2653
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2653(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0xE8U, "Ordinal_2653[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2653(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0xE8U, "Ordinal_2653[calib_typed_sized32]");
    // user32!Ordinal_2656
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2656(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_2656[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2656(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2656[null_zero]");
    // user32!Ordinal_2657
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2657(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_2657[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2657(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "Ordinal_2657[alt_flags_invalid]");
    // user32!Ordinal_2658
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2658(InvalidHandle<void*>(), bank.SizedStruct<const void*>(1U, 64U)), 0x0ULL, false, 0x5U, "Ordinal_2658[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2658(InvalidHandle<void*>(), bank.SizedStruct<const void*>(1U, 32U)), 0x0ULL, false, 0x5U, "Ordinal_2658[calib_inv_h_sized32]");
    // user32!Ordinal_2659
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2659(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_2659[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2659(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_2659[alt_flags_invalid]");
    // user32!Ordinal_2661
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2661(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "Ordinal_2661[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2661(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2661[null_zero]");
    // user32!Ordinal_2669
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2669(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2669[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2669(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x578U, "Ordinal_2669[invalid_handle_scratch]");
    // user32!Ordinal_2670
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2670(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "Ordinal_2670[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2670(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2670[null_zero]");
    // user32!Ordinal_2700
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2700(), 0x100008ULL, false, 0x0U, "Ordinal_2700[zero_arg_idempotent]");
    // user32!Ordinal_2703
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2703(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2703[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2703(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2703[null_zero]");
    // user32!Ordinal_2704
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2704(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_2704[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2704(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2704[null_zero]");
    // user32!Ordinal_2705
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2705(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2705[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2705(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2705[null_zero]");
    // user32!Ordinal_2706
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2706(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2706[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2706(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2706[null_zero]");
    // user32!Ordinal_2707
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2707(bank.LiveWindow<HWND>()), 0x60ULL, false, 0x0U, "Ordinal_2707[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2707(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x57U, "Ordinal_2707[null_zero]");
    // user32!Ordinal_2708
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2708(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "Ordinal_2708[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2708(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "Ordinal_2708[alt_flags_invalid]");
    // user32!Ordinal_2709
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2709(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_2709[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2709(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2709[null_zero]");
    // user32!Ordinal_2710
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2710(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "Ordinal_2710[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2710(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "Ordinal_2710[null_zero]");
    // user32!Ordinal_2715
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2715(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x578U, "Ordinal_2715[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2715(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2715[calib_inv_h_sized32]");
}

TEST(Func_Cap3_User32, Group_06)
{
    RaiiBank bank;
    // user32!Ordinal_2716
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2716(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x578U, "Ordinal_2716[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2716(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2716[calib_inv_h_sized32]");
    // user32!Ordinal_2805
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2805(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(2U, 64U)), 0x0ULL, false, 0x578U, "Ordinal_2805[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2805(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<const void*>(2U, 32U)), 0x0ULL, false, 0x578U, "Ordinal_2805[calib_inv_h_sized32]");
    // user32!Ordinal_2808
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2808(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "Ordinal_2808[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2808(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_2808[alt_flags_invalid]");
    // user32!Ordinal_2809
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2809(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_2809[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_2809(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_2809[calib_scalar_ch_a]");
    // user32!ActivateKeyboardLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeActivateKeyboardLayout(FromBits<HKL>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4090409ULL, false, 0x0U, "ActivateKeyboardLayout[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeActivateKeyboardLayout(FromBits<HKL>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x4090409ULL, false, 0x0U, "ActivateKeyboardLayout[null_zero]");
    // user32!AddClipboardFormatListener
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddClipboardFormatListener(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "AddClipboardFormatListener[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddClipboardFormatListener(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "AddClipboardFormatListener[calib_invalid_handle_zero]");
    // user32!AddVisualIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddVisualIdentifier(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x3E6U, "AddVisualIdentifier[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddVisualIdentifier(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x6U, "AddVisualIdentifier[calib_invalid_handle_scratch]");
    // user32!AdjustWindowRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRect(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "AdjustWindowRect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRect(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "AdjustWindowRect[invalid_handle_scratch]");
    // user32!AdjustWindowRectEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRectEx(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "AdjustWindowRectEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRectEx(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "AdjustWindowRectEx[invalid_handle_scratch]");
    // user32!AdjustWindowRectExForDpi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRectExForDpi(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "AdjustWindowRectExForDpi[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAdjustWindowRectExForDpi(bank.Scratch<RECT*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "AdjustWindowRectExForDpi[invalid_handle_scratch]");
    // user32!AlignRects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAlignRects(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL)), 0x1ULL, false, 0x0U, "AlignRects[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAlignRects(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<char>(0ULL)), 0x1ULL, false, 0x0U, "AlignRects[calib_typed_sized32]");
    // user32!AllowSetForegroundWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllowSetForegroundWindow(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "AllowSetForegroundWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAllowSetForegroundWindow(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "AllowSetForegroundWindow[null_ptr_flag1]");
    // user32!AnimateWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAnimateWindow(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "AnimateWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAnimateWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "AnimateWindow[null_zero]");
    // user32!ApplyWindowAction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplyWindowAction(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "ApplyWindowAction[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeApplyWindowAction(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "ApplyWindowAction[calib_invalid_handle_scratch]");
    // user32!AreDpiAwarenessContextsEqual
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreDpiAwarenessContextsEqual(InvalidHandle<DPI_AWARENESS_CONTEXT>(), FromBits<DPI_AWARENESS_CONTEXT>(0ULL)), 0x0ULL, false, 0x57U, "AreDpiAwarenessContextsEqual[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAreDpiAwarenessContextsEqual(InvalidHandle<DPI_AWARENESS_CONTEXT>(), InvalidHandle<DPI_AWARENESS_CONTEXT>()), 0x0ULL, false, 0x57U, "AreDpiAwarenessContextsEqual[calib_invalid_handle_scratch]");
    // user32!ArrangeIconicWindows
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArrangeIconicWindows(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "ArrangeIconicWindows[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArrangeIconicWindows(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "ArrangeIconicWindows[null_zero]");
    // user32!AttachThreadInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAttachThreadInput(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "AttachThreadInput[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAttachThreadInput(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "AttachThreadInput[alt_flags_invalid]");
    // user32!BringWindowToTop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBringWindowToTop(bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "BringWindowToTop[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBringWindowToTop(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "BringWindowToTop[null_zero]");
    // user32!BuildReasonArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildReasonArray(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "BuildReasonArray[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBuildReasonArray(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "BuildReasonArray[invalid_handle_scratch]");
    // user32!CalcMenuBar
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCalcMenuBar(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "CalcMenuBar[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCalcMenuBar(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x578U, "CalcMenuBar[calib_invalid_handle_scratch]");
    // user32!CalculatePopupWindowPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCalculatePopupWindowPosition(bank.Scratch<const POINT*>(0U), bank.Scratch<const SIZE*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<RECT*>(3U), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x57U, "CalculatePopupWindowPosition[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCalculatePopupWindowPosition(FromBits<const POINT*>(0ULL), FromBits<const SIZE*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x57U, "CalculatePopupWindowPosition[calib_null_zero]");
    // user32!CallMsgFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilter(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "CallMsgFilter[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilter(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CallMsgFilter[invalid_handle_scratch]");
    // user32!CallMsgFilterA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilterA(bank.Scratch<MSG*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "CallMsgFilterA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilterA(bank.Scratch<MSG*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CallMsgFilterA[invalid_handle_scratch]");
    // user32!CallMsgFilterW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilterW(bank.Scratch<MSG*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "CallMsgFilterW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallMsgFilterW(bank.Scratch<MSG*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CallMsgFilterW[invalid_handle_scratch]");
    // user32!CallWindowProcA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallWindowProcA(FromBits<void*>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CallWindowProcA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallWindowProcA(FromBits<void*>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CallWindowProcA[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_07)
{
    RaiiBank bank;
    // user32!CallWindowProcW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallWindowProcW(FromBits<void*>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CallWindowProcW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCallWindowProcW(FromBits<void*>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CallWindowProcW[invalid_handle_scratch]");
    // user32!ChangeClipboardChain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeClipboardChain(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "ChangeClipboardChain[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeClipboardChain(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "ChangeClipboardChain[calib_invalid_handle_scratch]");
    // user32!ChangeMenuA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeMenuA(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "ChangeMenuA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeMenuA(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "ChangeMenuA[calib_invalid_handle_scratch]");
    // user32!ChangeMenuW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeMenuW(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "ChangeMenuW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeMenuW(InvalidHwnd<HMENU>(), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x579U, "ChangeMenuW[calib_invalid_handle_scratch]");
    // user32!ChangeWindowMessageFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeWindowMessageFilter(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "ChangeWindowMessageFilter[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeWindowMessageFilter(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ChangeWindowMessageFilter[alt_flags_invalid]");
    // user32!ChangeWindowMessageFilterEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeWindowMessageFilterEx(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x578U, "ChangeWindowMessageFilterEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChangeWindowMessageFilterEx(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x578U, "ChangeWindowMessageFilterEx[calib_invalid_handle_scratch]");
    // user32!CheckBannedOneCoreTransformApi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckBannedOneCoreTransformApi(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "CheckBannedOneCoreTransformApi[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckBannedOneCoreTransformApi(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "CheckBannedOneCoreTransformApi[calib_scalar_neg42]");
    // user32!CheckDBCSEnabledExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckDBCSEnabledExt(), 0x0ULL, false, 0x0U, "CheckDBCSEnabledExt[calib_zero_arg]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckDBCSEnabledExt(), 0x0ULL, false, 0x0U, "CheckDBCSEnabledExt[zero_arg_idempotent_repeat]");
    // user32!CheckProcessForClipboardAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckProcessForClipboardAccess(FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "CheckProcessForClipboardAccess[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckProcessForClipboardAccess(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x57U, "CheckProcessForClipboardAccess[invalid_handle_scratch]");
    // user32!CheckProcessSession
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckProcessSession(FromBits<void*>(1ULL)), 0x0ULL, false, 0x5U, "CheckProcessSession[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckProcessSession(FromBits<void*>(0ULL)), 0x0ULL, false, 0x5U, "CheckProcessSession[calib_null_zero]");
    // user32!CheckWindowThreadDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckWindowThreadDesktop(InvalidHwnd<HWND>(), InvalidHandle<HANDLE>()), 0x0ULL, false, 0x578U, "CheckWindowThreadDesktop[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckWindowThreadDesktop(InvalidHwnd<HWND>(), FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x578U, "CheckWindowThreadDesktop[calib_invalid_handle_zero]");
    // user32!CliImmSetHotKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCliImmSetHotKey(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HKL>(1ULL)), 0x0ULL, false, 0x57U, "CliImmSetHotKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCliImmSetHotKey(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HKL>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "CliImmSetHotKey[alt_flags_invalid]");
    // user32!ClientThreadSetup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClientThreadSetup(), 0x0ULL, false, 0x0U, "ClientThreadSetup[zero_arg_idempotent]");
    // user32!CloseDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseDesktop(FromBits<HDESK>(0ULL)), 0x0ULL, false, 0x6U, "CloseDesktop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseDesktop(InvalidHwnd<HDESK>()), 0x0ULL, false, 0x6U, "CloseDesktop[calib_invalid_handle_zero]");
    // user32!CloseGestureInfoHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseGestureInfoHandle(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CloseGestureInfoHandle[null_zero]");
    // user32!CloseTouchInputHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseTouchInputHandle(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CloseTouchInputHandle[null_zero]");
    // user32!CloseWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "CloseWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "CloseWindow[calib_invalid_handle_zero]");
    // user32!ConsoleControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConsoleControl(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0xC000000DULL, false, 0x0U, "ConsoleControl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConsoleControl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0xC000000DULL, false, 0x0U, "ConsoleControl[invalid_handle_scratch]");
    // user32!ControlMagnification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlMagnification(FromBits<std::uintptr_t>(0ULL), InvalidHwnd<HWND>()), 0x0ULL, false, 0x57U, "ControlMagnification[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeControlMagnification(FromBits<std::uintptr_t>(0ULL), FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "ControlMagnification[null_zero]");
    // user32!ConvertToInterceptWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertToInterceptWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x57U, "ConvertToInterceptWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeConvertToInterceptWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "ConvertToInterceptWindow[null_zero]");
    // user32!CopyAcceleratorTableA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyAcceleratorTableA(FromBits<HACCEL>(0ULL), FromBits<ACCEL*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57BU, "CopyAcceleratorTableA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyAcceleratorTableA(InvalidHwnd<HACCEL>(), bank.Scratch<ACCEL*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57BU, "CopyAcceleratorTableA[calib_invalid_handle_scratch]");
    // user32!CopyAcceleratorTableW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyAcceleratorTableW(FromBits<HACCEL>(0ULL), FromBits<ACCEL*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57BU, "CopyAcceleratorTableW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyAcceleratorTableW(InvalidHwnd<HACCEL>(), bank.Scratch<ACCEL*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57BU, "CopyAcceleratorTableW[calib_invalid_handle_scratch]");
    // user32!CopyIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyIcon(FromBits<HICON>(1ULL)), 0x0ULL, false, 0x57AU, "CopyIcon[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyIcon(FromBits<HICON>(0ULL)), 0x0ULL, false, 0x57AU, "CopyIcon[null_zero]");
    // user32!CopyImage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyImage(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57AU, "CopyImage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyImage(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "CopyImage[invalid_handle_scratch]");
    // user32!CreateAcceleratorTableA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateAcceleratorTableA(FromBits<ACCEL*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateAcceleratorTableA[null_zero]");
}

TEST(Func_Cap3_User32, Group_08)
{
    RaiiBank bank;
    // user32!CreateAcceleratorTableW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateAcceleratorTableW(FromBits<ACCEL*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateAcceleratorTableW[null_zero]");
    // user32!CreateCaret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCaret(FromBits<HWND>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateCaret[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCaret(InvalidHwnd<HWND>(), InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateCaret[calib_invalid_handle_scratch]");
    // user32!CreateCursor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCursor(bank.LiveModule<HINSTANCE>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "CreateCursor[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCursor(FromBits<HINSTANCE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "CreateCursor[null_zero]");
    // user32!CreateDCompositionHwndTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCompositionHwndTarget(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCompositionHwndTarget[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCompositionHwndTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCompositionHwndTarget[null_zero]");
    // user32!CreateDesktopA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopA[null_ptr_flag1]");
    // user32!CreateDesktopExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<DEVMODEA*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopExA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<DEVMODEA*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopExA[null_ptr_flag1]");
    // user32!CreateDesktopExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<DEVMODEW*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopExW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<DEVMODEW*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopExW[null_ptr_flag1]");
    // user32!CreateDesktopW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<DEVMODEW*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDesktopW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<DEVMODEW*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<SECURITY_ATTRIBUTES*>(0ULL)), 0x0ULL, false, 0x6U, "CreateDesktopW[null_ptr_flag1]");
    // user32!CreateIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIcon(bank.LiveModule<HINSTANCE>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateIcon[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIcon(FromBits<HINSTANCE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateIcon[null_zero]");
    // user32!CreateIconFromResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIconFromResource(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateIconFromResource[null_zero]");
    // user32!CreateIconFromResourceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateIconFromResourceEx(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateIconFromResourceEx[null_zero]");
    // user32!CreateMDIWindowA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMDIWindowA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateMDIWindowA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMDIWindowA(FromPtr<const char*>(kNonexistentAnsi), FromPtr<const char*>(kNonexistentAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateMDIWindowA[calib_nonexistent_path]");
    // user32!CreateMDIWindowW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMDIWindowW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateMDIWindowW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateMDIWindowW(FromPtr<const wchar_t*>(kNonexistentWide), FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HWND>(), InvalidHandle<HINSTANCE>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "CreateMDIWindowW[calib_nonexistent_path]");
    // user32!CreateSyntheticPointerDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSyntheticPointerDevice(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "CreateSyntheticPointerDevice[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSyntheticPointerDevice(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "CreateSyntheticPointerDevice[alt_flags_1]");
    // user32!CreateSyntheticPointerDevice2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSyntheticPointerDevice2(FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "CreateSyntheticPointerDevice2[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSyntheticPointerDevice2(FromBits<void*>(1ULL)), 0x0ULL, false, 0x32U, "CreateSyntheticPointerDevice2[arg0_one]");
    // user32!CreateSystemThreads
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSystemThreads(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CreateSystemThreads[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSystemThreads(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "CreateSystemThreads[alt_flags_invalid]");
    // user32!CreateWindowInBand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWindowInBand(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.LiveWindow<HWND>(), bank.LiveMenu<HMENU>(), bank.LiveModule<HMODULE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57FU, "CreateWindowInBand[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWindowInBand(FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HWND>(0ULL), FromBits<HMENU>(0ULL), FromBits<HMODULE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateWindowInBand[null_zero]");
    // user32!CreateWindowInBandEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWindowInBandEx(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.LiveWindow<HWND>(), bank.LiveMenu<HMENU>(), bank.LiveModule<HMODULE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57FU, "CreateWindowInBandEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateWindowInBandEx(FromBits<std::uint32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HWND>(0ULL), FromBits<HMENU>(0ULL), FromBits<HMODULE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateWindowInBandEx[null_zero]");
    // user32!CtxInitUser32
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCtxInitUser32(), 0x1ULL, false, 0x0U, "CtxInitUser32[zero_arg_idempotent]");
    // user32!DdeAbandonTransaction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAbandonTransaction(FromBits<std::uint32_t>(1ULL), FromBits<HCONV>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "DdeAbandonTransaction[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAbandonTransaction(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HCONV>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeAbandonTransaction[alt_flags_invalid]");
    // user32!DdeAccessData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAccessData(FromBits<HDDEDATA>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes)), 0x0ULL, false, 0x0U, "DdeAccessData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAccessData(FromBits<HDDEDATA>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "DdeAccessData[invalid_handle_scratch]");
    // user32!DdeAddData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAddData(FromBits<HDDEDATA>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "DdeAddData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeAddData(FromBits<HDDEDATA>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeAddData[invalid_handle_scratch]");
    // user32!DdeClientTransaction
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeClientTransaction(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(kScratchBytes), FromBits<HCONV>(0ULL), FromBits<HSZ>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U)), 0x0ULL, false, 0x0U, "DdeClientTransaction[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeClientTransaction(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<HCONV>(0ULL), FromBits<HSZ>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(7U)), 0x0ULL, false, 0x0U, "DdeClientTransaction[invalid_handle_scratch]");
    // user32!DdeCmpStringHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCmpStringHandles(FromBits<HSZ>(1ULL), FromBits<HSZ>(1ULL)), 0x0ULL, false, 0x0U, "DdeCmpStringHandles[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCmpStringHandles(FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeCmpStringHandles[alt_flags_invalid]");
    // user32!DdeConnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeConnect(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<HSZ>(0ULL), bank.SizedStruct<const CONVCONTEXT*>(3U, 256U)), 0x0ULL, false, 0x0U, "DdeConnect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeConnect(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<const CONVCONTEXT*>(3U)), 0x0ULL, false, 0x0U, "DdeConnect[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_09)
{
    RaiiBank bank;
    // user32!DdeConnectList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeConnectList(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<HSZ>(0ULL), FromBits<HCONVLIST>(0ULL), bank.SizedStruct<const CONVCONTEXT*>(4U, 256U)), 0x0ULL, false, 0x0U, "DdeConnectList[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeConnectList(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<HSZ>(0ULL), FromBits<HCONVLIST>(0ULL), bank.Scratch<const CONVCONTEXT*>(4U)), 0x0ULL, false, 0x0U, "DdeConnectList[invalid_handle_scratch]");
    // user32!DdeCreateDataHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCreateDataHandle(FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeCreateDataHandle[null_zero]");
    // user32!DdeCreateStringHandleA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCreateStringHandleA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeCreateStringHandleA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCreateStringHandleA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeCreateStringHandleA[invalid_handle_scratch]");
    // user32!DdeCreateStringHandleW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCreateStringHandleW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeCreateStringHandleW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeCreateStringHandleW(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeCreateStringHandleW[invalid_handle_scratch]");
    // user32!DdeDisconnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeDisconnect(FromBits<HCONV>(0ULL)), 0x0ULL, false, 0x0U, "DdeDisconnect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeDisconnect(FromBits<HCONV>(1ULL)), 0x0ULL, false, 0x0U, "DdeDisconnect[null_ptr_flag1]");
    // user32!DdeEnableCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeEnableCallback(FromBits<std::uint32_t>(0ULL), FromBits<HCONV>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeEnableCallback[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeEnableCallback(FromBits<std::uint32_t>(1ULL), FromBits<HCONV>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "DdeEnableCallback[null_ptr_flag1]");
    // user32!DdeFreeDataHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeFreeDataHandle(FromBits<HDDEDATA>(0ULL)), 0x0ULL, false, 0x0U, "DdeFreeDataHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeFreeDataHandle(FromBits<HDDEDATA>(1ULL)), 0x0ULL, false, 0x0U, "DdeFreeDataHandle[null_ptr_flag1]");
    // user32!DdeGetData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetData(FromBits<HDDEDATA>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "DdeGetData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetData(FromBits<HDDEDATA>(0ULL), bank.Scratch<std::uint8_t*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeGetData[invalid_handle_scratch]");
    // user32!DdeGetLastError
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetLastError(FromBits<std::uint32_t>(1ULL)), 0x4006ULL, false, 0x0U, "DdeGetLastError[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetLastError(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4006ULL, false, 0x0U, "DdeGetLastError[alt_flags_invalid]");
    // user32!DdeGetQualityOfService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetQualityOfService(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "DdeGetQualityOfService[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeGetQualityOfService(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "DdeGetQualityOfService[alt_flags_invalid]");
    // user32!DdeImpersonateClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeImpersonateClient(FromBits<HCONV>(1ULL)), 0x0ULL, false, 0x0U, "DdeImpersonateClient[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeImpersonateClient(FromBits<HCONV>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeImpersonateClient[alt_flags_invalid]");
    // user32!DdeInitializeA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeInitializeA(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4006ULL, false, 0x0U, "DdeInitializeA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeInitializeA(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4006ULL, false, 0x0U, "DdeInitializeA[alt_flags_invalid]");
    // user32!DdeInitializeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeInitializeW(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x4006ULL, false, 0x0U, "DdeInitializeW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeInitializeW(bank.Scratch<std::uint32_t*>(0U), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x4006ULL, false, 0x0U, "DdeInitializeW[alt_flags_invalid]");
    // user32!DdeKeepStringHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeKeepStringHandle(FromBits<std::uint32_t>(1ULL), FromBits<HSZ>(1ULL)), 0x0ULL, false, 0x0U, "DdeKeepStringHandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeKeepStringHandle(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeKeepStringHandle[alt_flags_invalid]");
    // user32!DdeNameService
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeNameService(FromBits<std::uint32_t>(1ULL), FromBits<HSZ>(1ULL), FromBits<HSZ>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "DdeNameService[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeNameService(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeNameService[alt_flags_invalid]");
    // user32!DdePostAdvise
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdePostAdvise(FromBits<std::uint32_t>(1ULL), FromBits<HSZ>(1ULL), FromBits<HSZ>(1ULL)), 0x0ULL, false, 0x0U, "DdePostAdvise[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdePostAdvise(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL), FromBits<HSZ>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdePostAdvise[alt_flags_invalid]");
    // user32!DdeQueryConvInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryConvInfo(FromBits<HCONV>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U)), 0x0ULL, false, 0x0U, "DdeQueryConvInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryConvInfo(FromBits<HCONV>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U)), 0x0ULL, false, 0x0U, "DdeQueryConvInfo[invalid_handle_scratch]");
    // user32!DdeQueryNextServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryNextServer(FromBits<HCONVLIST>(1ULL), FromBits<HCONV>(1ULL)), 0x0ULL, false, 0x0U, "DdeQueryNextServer[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryNextServer(FromBits<HCONVLIST>(0xFFFFFFFFFFFFFFFFULL), FromBits<HCONV>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeQueryNextServer[alt_flags_invalid]");
    // user32!DdeQueryStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryStringA(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeQueryStringA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryStringA(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeQueryStringA[invalid_handle_scratch]");
    // user32!DdeQueryStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryStringW(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeQueryStringW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeQueryStringW(FromBits<std::uint32_t>(0ULL), FromBits<HSZ>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DdeQueryStringW[invalid_handle_scratch]");
    // user32!DdeReconnect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeReconnect(FromBits<HCONV>(1ULL)), 0x0ULL, false, 0x0U, "DdeReconnect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeReconnect(FromBits<HCONV>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeReconnect[alt_flags_invalid]");
    // user32!DdeSetUserHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeSetUserHandle(FromBits<HCONV>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "DdeSetUserHandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeSetUserHandle(FromBits<HCONV>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeSetUserHandle[alt_flags_invalid]");
    // user32!DdeUnaccessData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeUnaccessData(FromBits<HDDEDATA>(1ULL)), 0x0ULL, false, 0x0U, "DdeUnaccessData[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDdeUnaccessData(FromBits<HDDEDATA>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DdeUnaccessData[alt_flags_invalid]");
    // user32!DefDlgProcA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefDlgProcA(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DefDlgProcA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefDlgProcA(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefDlgProcA[invalid_handle_scratch]");
    // user32!DefDlgProcW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefDlgProcW(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DefDlgProcW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefDlgProcW(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefDlgProcW[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_10)
{
    RaiiBank bank;
    // user32!DefMDIChildProcA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefMDIChildProcA(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x5A5U, "DefMDIChildProcA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefMDIChildProcA(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefMDIChildProcA[invalid_handle_scratch]");
    // user32!DefMDIChildProcW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefMDIChildProcW(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x5A5U, "DefMDIChildProcW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefMDIChildProcW(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefMDIChildProcW[invalid_handle_scratch]");
    // user32!DefRawInputProc
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDefRawInputProc(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "DefRawInputProc[sized_scratch_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeDefRawInputProc(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "DefRawInputProc[invalid_handle_scratch]");
    // user32!DefWindowProcA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefWindowProcA(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DefWindowProcA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefWindowProcA(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefWindowProcA[invalid_handle_scratch]");
    // user32!DefWindowProcW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefWindowProcW(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "DefWindowProcW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDefWindowProcW(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DefWindowProcW[invalid_handle_scratch]");
    // user32!DeferWindowPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeferWindowPos(FromBits<HDWP>(0ULL), FromBits<HWND>(0ULL), FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57DU, "DeferWindowPos[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeferWindowPos(InvalidHwnd<HDWP>(), InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57DU, "DeferWindowPos[calib_invalid_handle_scratch]");
    // user32!DeferWindowPosAndBand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeferWindowPosAndBand(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57DU, "DeferWindowPosAndBand[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeferWindowPosAndBand(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x3ECU, "DeferWindowPosAndBand[alt_flags_invalid]");
    // user32!DelegateInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelegateInput(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "DelegateInput[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDelegateInput(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "DelegateInput[invalid_handle_scratch]");
    // user32!DeregisterShellHookWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeregisterShellHookWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "DeregisterShellHookWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeregisterShellHookWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "DeregisterShellHookWindow[calib_invalid_handle_zero]");
    // user32!DestroyCaret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDestroyCaret(), 0x0ULL, false, 0x5U, "DestroyCaret[zero_arg_idempotent]");
    // user32!DestroyDCompositionHwndTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDestroyDCompositionHwndTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1FU, "DestroyDCompositionHwndTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDestroyDCompositionHwndTarget(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x1FU, "DestroyDCompositionHwndTarget[calib_inv_h_zero]");
    // user32!DestroySyntheticPointerDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDestroySyntheticPointerDevice(FromBits<HSYNTHETICPOINTERDEVICE>(0ULL)), 0x0ULL, false, 0x6U, "DestroySyntheticPointerDevice[null_zero]");
    // user32!DisplayConfigGetDeviceInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayConfigGetDeviceInfo(bank.Scratch<void*>(0U)), 0x1FULL, false, 0x57U, "DisplayConfigGetDeviceInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayConfigGetDeviceInfo(FromBits<void*>(1ULL)), 0x1FULL, false, 0x3E6U, "DisplayConfigGetDeviceInfo[arg0_one]");
    // user32!DisplayConfigSetDeviceInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayConfigSetDeviceInfo(bank.Scratch<void*>(0U)), 0x7AULL, false, 0x0U, "DisplayConfigSetDeviceInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayConfigSetDeviceInfo(FromBits<void*>(1ULL)), 0x1FULL, false, 0x3E6U, "DisplayConfigSetDeviceInfo[arg0_one]");
    // user32!DisplayExitWindowsWarnings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayExitWindowsWarnings(FromBits<std::int16_t>(0ULL)), 0x1ULL, false, 0x0U, "DisplayExitWindowsWarnings[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDisplayExitWindowsWarnings(FromBits<std::int16_t>(1ULL)), 0x1ULL, false, 0x0U, "DisplayExitWindowsWarnings[null_ptr_flag1]");
    // user32!DlgDirListA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListA(FromBits<HWND>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListA(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListA[calib_invalid_handle_scratch]");
    // user32!DlgDirListComboBoxA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListComboBoxA(FromBits<HWND>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListComboBoxA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListComboBoxA(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListComboBoxA[calib_invalid_handle_scratch]");
    // user32!DlgDirListComboBoxW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListComboBoxW(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListComboBoxW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListComboBoxW(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListComboBoxW[calib_invalid_handle_scratch]");
    // user32!DlgDirListW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListW(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirListW(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirListW[calib_invalid_handle_scratch]");
    // user32!DlgDirSelectComboBoxExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectComboBoxExA(FromBits<HWND>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirSelectComboBoxExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectComboBoxExA(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirSelectComboBoxExA[calib_invalid_handle_scratch]");
    // user32!DlgDirSelectComboBoxExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectComboBoxExW(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirSelectComboBoxExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectComboBoxExW(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "DlgDirSelectComboBoxExW[calib_invalid_handle_scratch]");
    // user32!DlgDirSelectExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectExA(FromBits<HWND>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x58DU, "DlgDirSelectExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectExA(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x58DU, "DlgDirSelectExA[calib_invalid_handle_scratch]");
    // user32!DlgDirSelectExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectExW(FromBits<HWND>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x58DU, "DlgDirSelectExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDlgDirSelectExW(InvalidHwnd<HWND>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x58DU, "DlgDirSelectExW[calib_invalid_handle_scratch]");
    // user32!DrawAnimatedRects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawAnimatedRects(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x3E6U, "DrawAnimatedRects[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawAnimatedRects(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(2U), bank.Scratch<const RECT*>(3U)), 0x0ULL, false, 0x578U, "DrawAnimatedRects[calib_invalid_handle_scratch]");
    // user32!DrawCaption
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaption(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x3E6U, "DrawCaption[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaption(InvalidHwnd<HWND>(), InvalidHandle<HDC>(), bank.Scratch<const RECT*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DrawCaption[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_11)
{
    RaiiBank bank;
    // user32!DrawCaptionTempA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaptionTempA(FromBits<std::uintptr_t>(0ULL), bank.LiveDc<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawCaptionTempA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaptionTempA(FromBits<std::uintptr_t>(0ULL), InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "DrawCaptionTempA[invalid_handle_scratch]");
    // user32!DrawCaptionTempW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaptionTempW(FromBits<std::uintptr_t>(0ULL), bank.LiveDc<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawCaptionTempW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawCaptionTempW(FromBits<std::uintptr_t>(0ULL), InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<wchar_t*>(5U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "DrawCaptionTempW[invalid_handle_scratch]");
    // user32!DrawEdge
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawEdge(InvalidHwnd<HDC>(), bank.SizedStruct<RECT*>(1U, 64U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawEdge[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawEdge(InvalidHwnd<HDC>(), bank.SizedStruct<RECT*>(1U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawEdge[calib_inv_h_sized32]");
    // user32!DrawFocusRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFocusRect(bank.LiveDc<HDC>(), bank.SizedStruct<const RECT*>(1U, 256U)), 0x0ULL, false, 0x0U, "DrawFocusRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFocusRect(InvalidHandle<HDC>(), bank.Scratch<const RECT*>(1U)), 0x0ULL, false, 0x0U, "DrawFocusRect[invalid_handle_scratch]");
    // user32!DrawFrame
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFrame(bank.LiveDc<HDC>(), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawFrame[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFrame(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x6U, "DrawFrame[alt_flags_1]");
    // user32!DrawFrameControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFrameControl(bank.LiveDc<HDC>(), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawFrameControl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawFrameControl(InvalidHandle<HDC>(), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "DrawFrameControl[alt_flags_1]");
    // user32!DrawIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawIcon(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HICON>(0ULL)), 0x0ULL, false, 0x57AU, "DrawIcon[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawIcon(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HICON>(0ULL)), 0x0ULL, false, 0x6U, "DrawIcon[invalid_handle_scratch]");
    // user32!DrawIconEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawIconEx(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HICON>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57AU, "DrawIconEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawIconEx(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HICON>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "DrawIconEx[invalid_handle_scratch]");
    // user32!DrawMenuBarTemp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawMenuBarTemp(bank.LiveWindow<HWND>(), bank.LiveDc<HDC>(), FromBits<void*>(0ULL), bank.LiveMenu<HMENU>(), FromBits<HFONT>(0ULL)), 0x0ULL, false, 0x0U, "DrawMenuBarTemp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawMenuBarTemp(InvalidHwnd<HWND>(), InvalidHandle<HDC>(), bank.Scratch<void*>(2U), InvalidHandle<HMENU>(), FromBits<HFONT>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "DrawMenuBarTemp[invalid_handle_scratch]");
    // user32!DrawStateA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawStateA(bank.LiveDc<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawStateA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawStateA(InvalidHandle<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawStateA[invalid_handle_scratch]");
    // user32!DrawStateW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawStateW(bank.LiveDc<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawStateW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawStateW(InvalidHandle<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "DrawStateW[invalid_handle_scratch]");
    // user32!DrawTextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextA(bank.LiveDc<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawTextA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextA(InvalidHandle<HDC>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<RECT*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "DrawTextA[invalid_handle_scratch]");
    // user32!DrawTextExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextExA(bank.LiveDc<HDC>(), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DrawTextExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextExA(InvalidHandle<HDC>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<RECT*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "DrawTextExA[invalid_handle_scratch]");
    // user32!DrawTextExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextExW(FromBits<HDC>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "DrawTextExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextExW(InvalidHwnd<HDC>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL), bank.Scratch<RECT*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x57U, "DrawTextExW[calib_invalid_handle_scratch]");
    // user32!DrawTextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextW(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<RECT*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawTextW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawTextW(FromBits<HDC>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "DrawTextW[null_zero]");
    // user32!DwmGetDxRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDxRgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "DwmGetDxRgn[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDxRgn(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "DwmGetDxRgn[alt_flags_invalid]");
    // user32!DwmGetDxSharedSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDxSharedSurface(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x0ULL, false, 0x578U, "DwmGetDxSharedSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDxSharedSurface(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(1U), bank.Scratch<std::uint64_t*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint64_t*>(5U)), 0x0ULL, false, 0x578U, "DwmGetDxSharedSurface[invalid_handle_scratch]");
    // user32!DwmGetRemoteSessionOcclusionEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetRemoteSessionOcclusionEvent(), 0x0ULL, false, 0x5U, "DwmGetRemoteSessionOcclusionEvent[zero_arg_idempotent]");
    // user32!DwmGetRemoteSessionOcclusionState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetRemoteSessionOcclusionState(), 0x0ULL, false, 0x0U, "DwmGetRemoteSessionOcclusionState[zero_arg_idempotent]");
    // user32!DwmKernelStartup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmKernelStartup(), 0x0ULL, false, 0x5U, "DwmKernelStartup[zero_arg_idempotent]");
    // user32!DwmLockScreenUpdates
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmLockScreenUpdates(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "DwmLockScreenUpdates[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmLockScreenUpdates(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "DwmLockScreenUpdates[null_ptr_flag1]");
    // user32!DwmValidateWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmValidateWindow(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "DwmValidateWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmValidateWindow(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "DwmValidateWindow[invalid_handle_scratch]");
    // user32!DwmWindowNotificationsEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmWindowNotificationsEnabled(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x5U, "DwmWindowNotificationsEnabled[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmWindowNotificationsEnabled(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x5U, "DwmWindowNotificationsEnabled[null_ptr_flag1]");
    // user32!EnableMouseInPointer
    ExpectBoolFlag(API::InvokeEnableMouseInPointer(0), "EnableMouseInPointer[disable_1]");
    ExpectBoolFlag(API::InvokeEnableMouseInPointer(0), "EnableMouseInPointer[disable_2]");
    // user32!EnableNonClientDpiScaling
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableNonClientDpiScaling(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "EnableNonClientDpiScaling[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableNonClientDpiScaling(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "EnableNonClientDpiScaling[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_12)
{
    RaiiBank bank;
    // user32!EnableSessionForMMCSS
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableSessionForMMCSS(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnableSessionForMMCSS[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableSessionForMMCSS(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "EnableSessionForMMCSS[null_ptr_flag1]");
    // user32!EnableWindowShellWindowManagementBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableWindowShellWindowManagementBehavior(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "EnableWindowShellWindowManagementBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableWindowShellWindowManagementBehavior(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "EnableWindowShellWindowManagementBehavior[calib_invalid_handle_zero]");
    // user32!EndDeferWindowPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDeferWindowPos(FromBits<HDWP>(1ULL)), 0x0ULL, false, 0x57DU, "EndDeferWindowPos[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDeferWindowPos(FromBits<HDWP>(0ULL)), 0x0ULL, false, 0x57DU, "EndDeferWindowPos[null_zero]");
    // user32!EndDeferWindowPosEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDeferWindowPosEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57DU, "EndDeferWindowPosEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDeferWindowPosEx(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57DU, "EndDeferWindowPosEx[alt_flags_invalid]");
    // user32!EndDialog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDialog(FromBits<HWND>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "EndDialog[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDialog(InvalidHwnd<HWND>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "EndDialog[calib_invalid_handle_zero]");
    // user32!EndMenu
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndMenu(), 0x1ULL, false, 0x0U, "EndMenu[zero_arg_idempotent]");
    // user32!EndTask
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndTask(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "EndTask[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndTask(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "EndTask[null_ptr_flag1]");
    // user32!EnterReaderModeHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterReaderModeHelper(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x578U, "EnterReaderModeHelper[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnterReaderModeHelper(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x578U, "EnterReaderModeHelper[arg0_one]");
    // user32!EnumChildWindows
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumChildWindows(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumChildWindows[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumChildWindows(InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x578U, "EnumChildWindows[alt_flags_1]");
    // user32!EnumDesktopWindows
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopWindows(FromBits<HDESK>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x6U, "EnumDesktopWindows[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopWindows(FromBits<HDESK>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "EnumDesktopWindows[alt_flags_invalid]");
    // user32!EnumDesktopsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopsA(FromBits<HWINSTA>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x6U, "EnumDesktopsA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopsA(FromBits<HWINSTA>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "EnumDesktopsA[alt_flags_invalid]");
    // user32!EnumDesktopsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopsW(FromBits<HWINSTA>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x6U, "EnumDesktopsW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDesktopsW(FromBits<HWINSTA>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "EnumDesktopsW[alt_flags_invalid]");
    // user32!EnumDisplayDevicesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayDevicesA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<DISPLAY_DEVICEA*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplayDevicesA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayDevicesA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), bank.Scratch<DISPLAY_DEVICEA*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "EnumDisplayDevicesA[alt_flags_1]");
    // user32!EnumDisplayDevicesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayDevicesW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<DISPLAY_DEVICEW*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplayDevicesW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayDevicesW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<DISPLAY_DEVICEW*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "EnumDisplayDevicesW[alt_flags_1]");
    // user32!EnumDisplayMonitors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayMonitors(bank.LiveDc<HDC>(), FromBits<const RECT*>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplayMonitors[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplayMonitors(bank.LiveDc<HDC>(), bank.SizedStruct<const RECT*>(1U, 256U), bank.Scratch<void*>(2U), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplayMonitors[sized_scratch_buf]");
    // user32!EnumDisplaySettingsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsA[alt_flags_1]");
    // user32!EnumDisplaySettingsExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsExA(FromPtr<const char*>(kAlphaAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<DEVMODEA*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsExA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsExA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(1ULL), bank.Scratch<DEVMODEA*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsExA[alt_flags_1]");
    // user32!EnumDisplaySettingsExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsExW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<DEVMODEW*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsExW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<DEVMODEW*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsExW[alt_flags_1]");
    // user32!EnumDisplaySettingsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsW(FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<DEVMODEW*>(2U)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumDisplaySettingsW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(1ULL), bank.Scratch<DEVMODEW*>(2U)), 0x0ULL, false, 0x0U, "EnumDisplaySettingsW[alt_flags_1]");
    // user32!EnumPropsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsA(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "EnumPropsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsA(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x578U, "EnumPropsA[invalid_handle_scratch]");
    // user32!EnumPropsExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsExA(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "EnumPropsExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsExA(InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x578U, "EnumPropsExA[invalid_handle_scratch]");
    // user32!EnumPropsExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsExW(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "EnumPropsExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsExW(InvalidHwnd<HWND>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x578U, "EnumPropsExW[invalid_handle_scratch]");
    // user32!EnumPropsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsW(bank.LiveWindow<HWND>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "EnumPropsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumPropsW(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x578U, "EnumPropsW[invalid_handle_scratch]");
    // user32!EnumThreadWindows
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumThreadWindows(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x1ULL, false, 0x57U, "EnumThreadWindows[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumThreadWindows(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x57U, "EnumThreadWindows[alt_flags_invalid]");
    // user32!EvaluateProximityToPolygon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEvaluateProximityToPolygon(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const POINT*>(1U, 256U), bank.SizedStruct<const TOUCH_HIT_TESTING_INPUT*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0xA0U, "EvaluateProximityToPolygon[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEvaluateProximityToPolygon(FromBits<std::uint32_t>(0ULL), bank.Scratch<const POINT*>(1U), bank.Scratch<const TOUCH_HIT_TESTING_INPUT*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0xA0U, "EvaluateProximityToPolygon[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_13)
{
    RaiiBank bank;
    // user32!EvaluateProximityToRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEvaluateProximityToRect(bank.SizedStruct<const RECT*>(0U, 256U), bank.SizedStruct<const TOUCH_HIT_TESTING_INPUT*>(1U, 256U), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "EvaluateProximityToRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEvaluateProximityToRect(bank.Scratch<const RECT*>(0U), bank.Scratch<const TOUCH_HIT_TESTING_INPUT*>(1U), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "EvaluateProximityToRect[invalid_handle_scratch]");
    // user32!FillRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillRect(bank.LiveDc<HDC>(), bank.SizedStruct<const RECT*>(1U, 256U), FromBits<HBRUSH>(0ULL)), 0x1ULL, false, 0x0U, "FillRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillRect(InvalidHandle<HDC>(), bank.Scratch<const RECT*>(1U), FromBits<HBRUSH>(1ULL)), 0x0ULL, false, 0x6U, "FillRect[alt_flags_1]");
    // user32!FindWindowA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindWindowA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "FindWindowA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindWindowA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7BU, "FindWindowA[invalid_handle_scratch]");
    // user32!FindWindowW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindWindowW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x0U, "FindWindowW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFindWindowW(FromPtr<const wchar_t*>(kEmptyWide), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x7BU, "FindWindowW[invalid_handle_scratch]");
    // user32!FlashWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlashWindow(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "FlashWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlashWindow(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "FlashWindow[null_ptr_flag1]");
    // user32!FlashWindowEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlashWindowEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "FlashWindowEx[null_zero]");
    // user32!FrameRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrameRect(bank.LiveDc<HDC>(), bank.SizedStruct<const RECT*>(1U, 256U), FromBits<HBRUSH>(0ULL)), 0x0ULL, false, 0x0U, "FrameRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrameRect(InvalidHandle<HDC>(), bank.Scratch<const RECT*>(1U), FromBits<HBRUSH>(0ULL)), 0x0ULL, false, 0x0U, "FrameRect[invalid_handle_scratch]");
    // user32!FreeDDElParam
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeDDElParam(FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "FreeDDElParam[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreeDDElParam(FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x1ULL, false, 0x0U, "FreeDDElParam[null_ptr_flag1]");
    // user32!FrostCrashedWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrostCrashedWindow(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "FrostCrashedWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrostCrashedWindow(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "FrostCrashedWindow[calib_invalid_handle_scratch]");
    // user32!GetActiveWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetActiveWindow(), 0x0ULL, false, 0x0U, "GetActiveWindow[calib_zero_arg_v2]");
    // user32!GetAltTabInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfo(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfo[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfo(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfo[calib_invalid_handle_scratch]");
    // user32!GetAltTabInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfoA(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<ALTTABINFO*>(0ULL), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfoA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfoA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<ALTTABINFO*>(2U), bank.Scratch<char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfoA[calib_invalid_handle_scratch]");
    // user32!GetAltTabInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfoW(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<ALTTABINFO*>(0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfoW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAltTabInfoW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), bank.Scratch<ALTTABINFO*>(2U), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetAltTabInfoW[calib_invalid_handle_scratch]");
    // user32!GetAppCompatFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppCompatFlags(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetAppCompatFlags[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppCompatFlags(InvalidHandle<void*>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetAppCompatFlags[calib_invalid_handle_zero]");
    // user32!GetAppCompatFlags2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppCompatFlags2(FromBits<std::uint16_t>(0ULL)), 0x0ULL, false, 0x0U, "GetAppCompatFlags2[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAppCompatFlags2(FromBits<std::uint16_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetAppCompatFlags2[calib_scalar_neg42]");
    // user32!GetAutoRotationState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAutoRotationState(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetAutoRotationState[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAutoRotationState(bank.Scratch<std::uint32_t*>(0U)), 0x1ULL, false, 0x0U, "GetAutoRotationState[calib_scratch_zero_len]");
    // user32!GetAwarenessFromDpiAwarenessContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAwarenessFromDpiAwarenessContext(InvalidHandle<DPI_AWARENESS_CONTEXT>()), 0xFFFFFFFFULL, false, 0x57U, "GetAwarenessFromDpiAwarenessContext[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAwarenessFromDpiAwarenessContext(FromBits<DPI_AWARENESS_CONTEXT>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetAwarenessFromDpiAwarenessContext[calib_null_zero]");
    // user32!GetCIMSSM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCIMSSM(FromBits<void*>(1ULL)), 0x0ULL, false, 0x3E6U, "GetCIMSSM[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCIMSSM(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetCIMSSM[calib_NullOrEmpty]");
    // user32!GetCapture
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCapture(), 0x0ULL, false, 0x0U, "GetCapture[calib_zero_arg_v2]");
    // user32!GetCaretPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCaretPos(FromBits<POINT*>(1ULL)), 0x0ULL, false, 0x3E6U, "GetCaretPos[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCaretPos(bank.Scratch<POINT*>(0U)), 0x1ULL, false, 0x0U, "GetCaretPos[calib_NullOrEmpty]");
    // user32!GetClassLongPtrA
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClassLongPtrA(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetClassLongPtrA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClassLongPtrA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetClassLongPtrA[calib_invalid_handle_zero]");
#else
    { const auto missing = API::ResolveGetClassLongPtrA(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // user32!GetClassLongPtrW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClassLongPtrW(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetClassLongPtrW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClassLongPtrW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetClassLongPtrW[calib_invalid_handle_zero]");
#else
    { const auto missing = API::ResolveGetClassLongPtrW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // user32!GetClipCursor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipCursor(FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetClipCursor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipCursor(bank.Scratch<RECT*>(0U)), 0x1ULL, false, 0x0U, "GetClipCursor[calib_NullOrEmpty]");
    // user32!GetClipboardAccessToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipboardAccessToken(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "GetClipboardAccessToken[calib_null_zero]");
    // user32!GetClipboardData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipboardData(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x58AU, "GetClipboardData[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipboardData(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x58AU, "GetClipboardData[calib_scalar_neg42]");
}

TEST(Func_Cap3_User32, Group_14)
{
    RaiiBank bank;
    // user32!GetClipboardFormatNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipboardFormatNameA(FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetClipboardFormatNameA[calib_null_zero]");
    // user32!GetClipboardMetadata
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipboardMetadata(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetClipboardMetadata[calib_null_zero]");
    // user32!GetCurrentInputMessageSource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentInputMessageSource(FromBits<void*>(1ULL)), 0x0ULL, false, 0x3E6U, "GetCurrentInputMessageSource[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentInputMessageSource(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetCurrentInputMessageSource[calib_null_zero]");
    // user32!GetCursorFrameInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCursorFrameInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57AU, "GetCursorFrameInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCursorFrameInfo(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x716U, "GetCursorFrameInfo[calib_NullOrEmpty]");
    // user32!GetCursorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCursorInfo(FromBits<CURSORINFO*>(0ULL)), 0x0ULL, false, 0x5U, "GetCursorInfo[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCursorInfo(bank.Scratch<CURSORINFO*>(0U)), 0x0ULL, false, 0x0U, "GetCursorInfo[calib_NullOrEmpty]");
    // user32!GetDCompositionHwndBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCompositionHwndBitmap(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x578U, "GetDCompositionHwndBitmap[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCompositionHwndBitmap(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetDCompositionHwndBitmap[calib_invalid_handle_zero]");
    // user32!GetDesktopID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDesktopID(InvalidHwnd<HDESK>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x5U, "GetDesktopID[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDesktopID(InvalidHwnd<HDESK>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x5U, "GetDesktopID[calib_invalid_handle_zero]");
    // user32!GetDialogControlDpiChangeBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDialogControlDpiChangeBehavior(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "GetDialogControlDpiChangeBehavior[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDialogControlDpiChangeBehavior(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "GetDialogControlDpiChangeBehavior[calib_null_zero]");
    // user32!GetDialogDpiChangeBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDialogDpiChangeBehavior(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "GetDialogDpiChangeBehavior[calib_invalid_handle_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDialogDpiChangeBehavior(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "GetDialogDpiChangeBehavior[calib_null_zero]");
    // user32!GetDisplayAutoRotationPreferences
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDisplayAutoRotationPreferences(FromBits<std::uint32_t*>(1ULL)), 0x0ULL, false, 0x57U, "GetDisplayAutoRotationPreferences[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDisplayAutoRotationPreferences(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetDisplayAutoRotationPreferences[calib_NullOrEmpty]");
    // user32!GetDpiForMonitorInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDpiForMonitorInternal(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x6U, "GetDpiForMonitorInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDpiForMonitorInternal(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x6U, "GetDpiForMonitorInternal[calib_null_zero]");
    // user32!GetDpiFromDpiAwarenessContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDpiFromDpiAwarenessContext(InvalidHandle<DPI_AWARENESS_CONTEXT>()), 0x0ULL, false, 0x57U, "GetDpiFromDpiAwarenessContext[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDpiFromDpiAwarenessContext(FromBits<DPI_AWARENESS_CONTEXT>(0ULL)), 0x0ULL, false, 0x57U, "GetDpiFromDpiAwarenessContext[calib_null_zero]");
    // user32!GetExtendedPointerDeviceProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtendedPointerDeviceProperty(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x6U, "GetExtendedPointerDeviceProperty[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetExtendedPointerDeviceProperty(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "GetExtendedPointerDeviceProperty[calib_invalid_handle_zero]");
    // user32!GetFocus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFocus(), 0x0ULL, false, 0x0U, "GetFocus[calib_zero_arg_v2]");
    // user32!GetGestureConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureConfig(InvalidHandle<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<GESTURECONFIG*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetGestureConfig[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureConfig(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<GESTURECONFIG*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetGestureConfig[calib_invalid_handle_scratch]");
    // user32!GetGestureExtraArgs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureExtraArgs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U)), 0x0ULL, false, 0xE8U, "GetGestureExtraArgs[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureExtraArgs(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0xE8U, "GetGestureExtraArgs[calib_null_zero]");
    // user32!GetGestureInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureInfo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetGestureInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGestureInfo(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetGestureInfo[calib_null_zero]");
    // user32!GetGuiResources
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGuiResources(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "GetGuiResources[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGuiResources(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetGuiResources[invalid_handle_scratch]");
    // user32!GetIconInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfo(InvalidHandle<HICON>(), bank.Scratch<ICONINFO*>(1U)), 0x0ULL, false, 0x57AU, "GetIconInfo[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfo(InvalidHwnd<HICON>(), bank.Scratch<ICONINFO*>(1U)), 0x0ULL, false, 0x57AU, "GetIconInfo[calib_invalid_handle_scratch]");
    // user32!GetIconInfoExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfoExA(InvalidHandle<HICON>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetIconInfoExA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfoExA(InvalidHwnd<HICON>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x57U, "GetIconInfoExA[calib_inv_h_scratch]");
    // user32!GetIconInfoExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfoExW(InvalidHandle<HICON>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetIconInfoExW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetIconInfoExW(InvalidHwnd<HICON>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x57U, "GetIconInfoExW[calib_inv_h_scratch]");
    // user32!GetInputLocaleInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInputLocaleInfo(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetInputLocaleInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInputLocaleInfo(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetInputLocaleInfo[calib_null_zero]");
    // user32!GetInputState
    ExpectBoolFlag(API::InvokeGetInputState(), "GetInputState[call1]");
    ExpectBoolFlag(API::InvokeGetInputState(), "GetInputState[call2]");
    // user32!GetInternalWindowPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInternalWindowPos(InvalidHandle<HWND>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "GetInternalWindowPos[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetInternalWindowPos(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x578U, "GetInternalWindowPos[calib_invalid_handle_scratch]");
    // user32!GetKeyNameTextA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyNameTextA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "GetKeyNameTextA[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyNameTextA(FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetKeyNameTextA[calib_scratch_zero_len]");
}

TEST(Func_Cap3_User32, Group_15)
{
    RaiiBank bank;
    // user32!GetKeyNameTextW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyNameTextW(FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetKeyNameTextW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyNameTextW(FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "GetKeyNameTextW[calib_scratch_cap_256]");
    // user32!GetKeyState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyState(InvalidHandle<std::int32_t>()), 0x0ULL, false, 0x0U, "GetKeyState[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyState(InvalidHandle<std::int32_t>()), 0x0ULL, false, 0x0U, "GetKeyState[invalid_handle_scratch]");
    // user32!GetKeyboardLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardLayout(FromBits<std::uint32_t>(0ULL)), 0x4090409ULL, false, 0x0U, "GetKeyboardLayout[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardLayout(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetKeyboardLayout[calib_scalar_neg42]");
    // user32!GetKeyboardLayoutNameA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardLayoutNameA(bank.Scratch<char*>(0U)), 0x1ULL, false, 0x0U, "GetKeyboardLayoutNameA[calib_scratch_zero_len]");
    // user32!GetKeyboardLayoutNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardLayoutNameW(FromBits<wchar_t*>(1ULL)), 0x0ULL, false, 0x3E6U, "GetKeyboardLayoutNameW[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardLayoutNameW(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetKeyboardLayoutNameW[calib_null_zero]");
    // user32!GetKeyboardState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardState(FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetKeyboardState[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardState(bank.Scratch<std::uint8_t*>(0U)), 0x1ULL, false, 0x0U, "GetKeyboardState[calib_scratch_zero_len]");
    // user32!GetKeyboardType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardType(FromBits<std::int32_t>(0ULL)), 0x4ULL, false, 0x0U, "GetKeyboardType[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetKeyboardType(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetKeyboardType[calib_scalar_neg42]");
    // user32!GetLastInputInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLastInputInfo(bank.Scratch<LASTINPUTINFO*>(0U)), 0x0ULL, false, 0x57U, "GetLastInputInfo[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLastInputInfo(bank.SizedStruct<LASTINPUTINFO*>(0U, 32U)), 0x0ULL, false, 0x57U, "GetLastInputInfo[calib_typed_sized32]");
    // user32!GetMagnificationDesktopColorEffect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopColorEffect(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x15U, "GetMagnificationDesktopColorEffect[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopColorEffect(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x15U, "GetMagnificationDesktopColorEffect[calib_scalar_neg42]");
    // user32!GetMagnificationDesktopMagnification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopMagnification(FromBits<std::uint64_t*>(0ULL), bank.OutLen<std::int32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x0ULL, false, 0x15U, "GetMagnificationDesktopMagnification[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopMagnification(FromBits<std::uint64_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x15U, "GetMagnificationDesktopMagnification[calib_null_zero]");
    // user32!GetMagnificationDesktopSamplingMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopSamplingMode(bank.OutLen<std::uint32_t*>(0U, 0ULL)), 0x0ULL, false, 0x15U, "GetMagnificationDesktopSamplingMode[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationDesktopSamplingMode(FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x15U, "GetMagnificationDesktopSamplingMode[calib_null_zero]");
    // user32!GetMagnificationLensCtxInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationLensCtxInformation(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "GetMagnificationLensCtxInformation[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMagnificationLensCtxInformation(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetMagnificationLensCtxInformation[calib_invalid_handle_zero]");
    // user32!GetMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMessageA(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "GetMessageA[null_ptr_invalid_flag]");
    // user32!GetMessageExtraInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMessageExtraInfo(), 0x0ULL, false, 0x0U, "GetMessageExtraInfo[zero_arg_idempotent]");
    // user32!GetMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMessageW(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "GetMessageW[null_ptr_invalid_flag]");
    // user32!GetMonitorInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMonitorInfoA(InvalidHwnd<HMONITOR>(), bank.SizedStruct<MONITORINFO*>(1U, 256U)), 0x0ULL, false, 0x5B5U, "GetMonitorInfoA[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMonitorInfoA(InvalidHwnd<HMONITOR>(), bank.Scratch<MONITORINFO*>(1U)), 0x0ULL, false, 0x5B5U, "GetMonitorInfoA[calib_invalid_handle_scratch]");
    // user32!GetMonitorInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMonitorInfoW(InvalidHwnd<HMONITOR>(), bank.SizedStruct<MONITORINFO*>(1U, 256U)), 0x0ULL, false, 0x5B5U, "GetMonitorInfoW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMonitorInfoW(InvalidHwnd<HMONITOR>(), bank.Scratch<MONITORINFO*>(1U)), 0x0ULL, false, 0x5B5U, "GetMonitorInfoW[calib_invalid_handle_scratch]");
    // user32!GetMouseMovePointsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMouseMovePointsEx(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetMouseMovePointsEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMouseMovePointsEx(FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetMouseMovePointsEx[calib_scratch_cap_256]");
    // user32!GetPointerCursorId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerCursorId(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0x0ULL, false, 0x57U, "GetPointerCursorId[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerCursorId(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerCursorId[calib_null_zero]");
    // user32!GetPointerDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDevice(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "GetPointerDevice[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDevice(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerDevice[calib_invalid_handle_zero]");
    // user32!GetPointerDeviceCursors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceCursors(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "GetPointerDeviceCursors[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceCursors(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerDeviceCursors[calib_invalid_handle_zero]");
    // user32!GetPointerDeviceInputSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceInputSpace(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "GetPointerDeviceInputSpace[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceInputSpace(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GetPointerDeviceInputSpace[calib_invalid_handle_zero]");
    // user32!GetPointerDeviceOrientation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceOrientation(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x6U, "GetPointerDeviceOrientation[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceOrientation(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GetPointerDeviceOrientation[calib_invalid_handle_zero]");
    // user32!GetPointerDeviceProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceProperties(InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "GetPointerDeviceProperties[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceProperties(InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerDeviceProperties[calib_invalid_handle_zero]");
    // user32!GetPointerDeviceRects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceRects(InvalidHandle<HANDLE>(), bank.Scratch<RECT*>(1U), bank.Scratch<RECT*>(2U)), 0x0ULL, false, 0x57U, "GetPointerDeviceRects[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDeviceRects(InvalidHandle<HANDLE>(), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerDeviceRects[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_16)
{
    RaiiBank bank;
    // user32!GetPointerDevices
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDevices(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerDevices[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerDevices(bank.OutLen<std::uint32_t*>(0U, kScratchBytes), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x3BC3U, "GetPointerDevices[calib_scratch_cap_256]");
    // user32!GetPointerFrameArrivalTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameArrivalTimes(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint64_t*>(2U)), 0x0ULL, false, 0x32U, "GetPointerFrameArrivalTimes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameArrivalTimes(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerFrameArrivalTimes[calib_null_zero]");
    // user32!GetPointerFrameInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerFrameInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFrameInfo[calib_null_zero]");
    // user32!GetPointerFrameInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<POINTER_INFO*>(3U)), 0x0ULL, false, 0x57U, "GetPointerFrameInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFrameInfoHistory[calib_null_zero]");
    // user32!GetPointerFramePenInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFramePenInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_PEN_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerFramePenInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFramePenInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_PEN_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFramePenInfo[calib_null_zero]");
    // user32!GetPointerFramePenInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFramePenInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<POINTER_PEN_INFO*>(3U)), 0x0ULL, false, 0x57U, "GetPointerFramePenInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFramePenInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_PEN_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFramePenInfoHistory[calib_null_zero]");
    // user32!GetPointerFrameTimes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTimes(FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFrameTimes[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTimes(FromBits<std::uint16_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "GetPointerFrameTimes[calib_scratch_cap_256]");
    // user32!GetPointerFrameTouchInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_TOUCH_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerFrameTouchInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFrameTouchInfo[calib_null_zero]");
    // user32!GetPointerFrameTouchInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<POINTER_TOUCH_INFO*>(3U)), 0x0ULL, false, 0x57U, "GetPointerFrameTouchInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerFrameTouchInfoHistory[calib_null_zero]");
    // user32!GetPointerFrameTouchpadInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchpadInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerFrameTouchpadInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchpadInfo(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<POINTER_TOUCH_INFO*>(2U)), 0x0ULL, false, 0x32U, "GetPointerFrameTouchpadInfo[calib_scratch_cap_256]");
    // user32!GetPointerFrameTouchpadInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchpadInfoHistory(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerFrameTouchpadInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerFrameTouchpadInfoHistory(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerFrameTouchpadInfoHistory[calib_scalar_neg42]");
    // user32!GetPointerInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<POINTER_INFO*>(1U)), 0x0ULL, false, 0x57U, "GetPointerInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInfo(FromBits<std::uint32_t>(0ULL), FromBits<POINTER_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerInfo[calib_null_zero]");
    // user32!GetPointerInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerInfoHistory[calib_null_zero]");
    // user32!GetPointerInputTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInputTransform(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerInputTransform[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerInputTransform(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x57U, "GetPointerInputTransform[calib_scratch_cap_256]");
    // user32!GetPointerPenInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerPenInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<POINTER_PEN_INFO*>(1U)), 0x0ULL, false, 0x57U, "GetPointerPenInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerPenInfo(FromBits<std::uint32_t>(0ULL), FromBits<POINTER_PEN_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerPenInfo[calib_null_zero]");
    // user32!GetPointerPenInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerPenInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_PEN_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerPenInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerPenInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_PEN_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerPenInfoHistory[calib_null_zero]");
    // user32!GetPointerTouchInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<POINTER_TOUCH_INFO*>(1U)), 0x0ULL, false, 0x57U, "GetPointerTouchInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchInfo(FromBits<std::uint32_t>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerTouchInfo[calib_null_zero]");
    // user32!GetPointerTouchInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<POINTER_TOUCH_INFO*>(2U)), 0x0ULL, false, 0x57U, "GetPointerTouchInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x57U, "GetPointerTouchInfoHistory[calib_null_zero]");
    // user32!GetPointerTouchpadInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchpadInfo(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x32U, "GetPointerTouchpadInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchpadInfo(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerTouchpadInfo[calib_null_zero]");
    // user32!GetPointerTouchpadInfoHistory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchpadInfoHistory(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<POINTER_TOUCH_INFO*>(0ULL)), 0x0ULL, false, 0x32U, "GetPointerTouchpadInfoHistory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerTouchpadInfoHistory(FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(1U, kScratchBytes), bank.Scratch<POINTER_TOUCH_INFO*>(2U)), 0x0ULL, false, 0x32U, "GetPointerTouchpadInfoHistory[calib_scratch_cap_256]");
    // user32!GetPointerType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerType(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "GetPointerType[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPointerType(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetPointerType[calib_NullOrEmpty]");
    // user32!GetPriorityClipboardFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPriorityClipboardFormat(bank.Scratch<std::uint32_t*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "GetPriorityClipboardFormat[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPriorityClipboardFormat(FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetPriorityClipboardFormat[calib_null_zero]");
    // user32!GetProcessDpiAwarenessInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDpiAwarenessInternal(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(1U)), 0x1ULL, false, 0x0U, "GetProcessDpiAwarenessInternal[calib_scratch_zero_len]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessDpiAwarenessInternal(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::int32_t*>(1U, 32U)), 0x1ULL, false, 0x0U, "GetProcessDpiAwarenessInternal[calib_typed_sized32]");
    // user32!GetProcessUIContextInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessUIContextInformation(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetProcessUIContextInformation[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetProcessUIContextInformation(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetProcessUIContextInformation[invalid_handle_scratch]");
    // user32!GetQueueStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetQueueStatus(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x3ECU, "GetQueueStatus[alt_flags_invalid]");
}

TEST(Func_Cap3_User32, Group_17)
{
    RaiiBank bank;
    // user32!GetRawInputBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputBuffer(bank.Scratch<void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputBuffer[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputBuffer(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputBuffer[calib_null_zero]");
    // user32!GetRawInputData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputData(InvalidHandle<HRAWINPUT>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputData[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputData(InvalidHwnd<HRAWINPUT>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputData[calib_invalid_handle_scratch]");
    // user32!GetRawInputDeviceInfoA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceInfoA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetRawInputDeviceInfoA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceInfoA(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x3E6U, "GetRawInputDeviceInfoA[calib_invalid_handle_zero]");
    // user32!GetRawInputDeviceInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceInfoW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetRawInputDeviceInfoW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceInfoW(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x3E6U, "GetRawInputDeviceInfoW[calib_invalid_handle_zero]");
    // user32!GetRawInputDeviceList
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceList(FromBits<RAWINPUTDEVICELIST*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputDeviceList[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawInputDeviceList(bank.Scratch<RAWINPUTDEVICELIST*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0xFFFFFFFFULL, false, 0x57U, "GetRawInputDeviceList[calib_scratch_cap_256]");
    // user32!GetRawPointerDeviceData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawPointerDeviceData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::int32_t*>(4U, 0ULL)), 0x0ULL, false, 0x57U, "GetRawPointerDeviceData[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRawPointerDeviceData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetRawPointerDeviceData[calib_null_zero]");
    // user32!GetRegisteredRawInputDevices
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRegisteredRawInputDevices(FromBits<RAWINPUTDEVICE*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetRegisteredRawInputDevices[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRegisteredRawInputDevices(bank.Scratch<RAWINPUTDEVICE*>(0U), bank.Scratch<std::uint32_t*>(1U), FromBits<std::uint32_t>(kScratchBytes)), 0xFFFFFFFFULL, false, 0x57U, "GetRegisteredRawInputDevices[calib_scratch_cap_256]");
    // user32!GetSendMessageReceiver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSendMessageReceiver(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSendMessageReceiver[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSendMessageReceiver(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "GetSendMessageReceiver[null_ptr_flag1]");
    // user32!GetSysColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSysColor(FromBits<std::int32_t>(0ULL)), 0xC8C8C8ULL, false, 0x0U, "GetSysColor[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSysColor(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x57U, "GetSysColor[calib_scalar_neg42]");
    // user32!GetSysColorBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSysColorBrush(FromBits<std::int32_t>(0ULL)), 0x100054ULL, false, 0x0U, "GetSysColorBrush[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSysColorBrush(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetSysColorBrush[calib_scalar_neg42]");
    // user32!GetSystemDpiForProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemDpiForProcess(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x57U, "GetSystemDpiForProcess[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemDpiForProcess(FromBits<HANDLE>(0ULL)), 0x60ULL, false, 0x0U, "GetSystemDpiForProcess[null_zero]");
    // user32!GetSystemMetricsForDpi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetricsForDpi(FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x300ULL, false, 0x0U, "GetSystemMetricsForDpi[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetSystemMetricsForDpi(FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetSystemMetricsForDpi[calib_NullOrEmpty]");
    // user32!GetTabbedTextExtentA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTabbedTextExtentA(bank.LiveDc<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetTabbedTextExtentA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTabbedTextExtentA(FromBits<HDC>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetTabbedTextExtentA[null_zero]");
    // user32!GetTabbedTextExtentW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTabbedTextExtentW(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::int32_t*>(4U)), 0x0ULL, false, 0x0U, "GetTabbedTextExtentW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTabbedTextExtentW(InvalidHwnd<HDC>(), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetTabbedTextExtentW[calib_invalid_handle_zero]");
    // user32!GetThreadDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDesktop(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetThreadDesktop[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDesktop(FromBits<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetThreadDesktop[calib_scalar_neg42]");
    // user32!GetThreadDpiHostingBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDpiHostingBehavior(), 0x0ULL, false, 0x0U, "GetThreadDpiHostingBehavior[calib_ZeroArgQuery]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetThreadDpiHostingBehavior(), 0x0ULL, false, 0x0U, "GetThreadDpiHostingBehavior[zero_arg_idempotent_repeat]");
    // user32!GetTopLevelWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTopLevelWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "GetTopLevelWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTopLevelWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "GetTopLevelWindow[calib_invalid_handle_zero]");
    // user32!GetTouchInputInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTouchInputInfo(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetTouchInputInfo[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTouchInputInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x57U, "GetTouchInputInfo[calib_scratch_cap_256]");
    // user32!GetUnpredictedMessagePos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUnpredictedMessagePos(), 0x0ULL, false, 0x0U, "GetUnpredictedMessagePos[calib_ZeroArgQuery]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUnpredictedMessagePos(), 0x0ULL, false, 0x0U, "GetUnpredictedMessagePos[zero_arg_idempotent_repeat]");
    // user32!GetUpdatedClipboardFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUpdatedClipboardFormats(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0x1ULL, false, 0x0U, "GetUpdatedClipboardFormats[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUpdatedClipboardFormats(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "GetUpdatedClipboardFormats[calib_null_zero]");
    // user32!GetUserObjectInformationA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectInformationA(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x0U, "GetUserObjectInformationA[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectInformationA(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetUserObjectInformationA[calib_invalid_handle_zero]");
    // user32!GetUserObjectInformationW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectInformationW(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x0U, "GetUserObjectInformationW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectInformationW(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetUserObjectInformationW[calib_invalid_handle_zero]");
    // user32!GetUserObjectSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectSecurity(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 64U), bank.SizedStruct<void*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(4U, kScratchBytes)), 0x0ULL, false, 0x6U, "GetUserObjectSecurity[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetUserObjectSecurity(InvalidHandle<HANDLE>(), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), 0x0ULL, false, 0x6U, "GetUserObjectSecurity[calib_inv_h_sized32]");
    // user32!GetWinStationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWinStationInfo(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetWinStationInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWinStationInfo(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetWinStationInfo[calib_scalar_neg42]");
    // user32!GetWindowBand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowBand(InvalidHandle<void*>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x578U, "GetWindowBand[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowBand(InvalidHandle<void*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetWindowBand[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_18)
{
    RaiiBank bank;
    // user32!GetWindowCompositionAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowCompositionAttribute(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x57U, "GetWindowCompositionAttribute[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowCompositionAttribute(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetWindowCompositionAttribute[calib_invalid_handle_zero]");
    // user32!GetWindowCompositionInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowCompositionInfo(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetWindowCompositionInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowCompositionInfo(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "GetWindowCompositionInfo[calib_invalid_handle_zero]");
    // user32!GetWindowDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowDC(InvalidHandle<HWND>()), 0x0ULL, false, 0x578U, "GetWindowDC[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowDC(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "GetWindowDC[calib_invalid_handle_zero]");
    // user32!GetWindowLongPtrW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowLongPtrW(InvalidHandle<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetWindowLongPtrW[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowLongPtrW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetWindowLongPtrW[calib_invalid_handle_zero]");
#else
    { const auto missing = API::ResolveGetWindowLongPtrW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // user32!GetWindowMinimizeRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowMinimizeRect(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x578U, "GetWindowMinimizeRect[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowMinimizeRect(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "GetWindowMinimizeRect[calib_invalid_handle_zero]");
    // user32!GetWindowModuleFileName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowModuleFileName(InvalidHandle<HWND>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetWindowModuleFileName[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowModuleFileName(InvalidHwnd<HWND>(), bank.OutLen<char*>(1U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "GetWindowModuleFileName[calib_invalid_handle_scratch]");
    // user32!GhostWindowFromHungWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGhostWindowFromHungWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "GhostWindowFromHungWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGhostWindowFromHungWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "GhostWindowFromHungWindow[null_zero]");
    // user32!GrayStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGrayStringA(bank.LiveDc<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GrayStringA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGrayStringA(InvalidHandle<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GrayStringA[invalid_handle_scratch]");
    // user32!GrayStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGrayStringW(bank.LiveDc<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GrayStringW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGrayStringW(InvalidHandle<HDC>(), FromBits<HBRUSH>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GrayStringW[invalid_handle_scratch]");
    // user32!HandleDelegatedInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHandleDelegatedInput(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "HandleDelegatedInput[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHandleDelegatedInput(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "HandleDelegatedInput[null_zero]");
    // user32!HideCaret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHideCaret(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "HideCaret[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHideCaret(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "HideCaret[null_zero]");
    // user32!HungWindowFromGhostWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHungWindowFromGhostWindow(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "HungWindowFromGhostWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHungWindowFromGhostWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "HungWindowFromGhostWindow[null_zero]");
    // user32!IMPGetIMEA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPGetIMEA(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPGetIMEA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPGetIMEA(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "IMPGetIMEA[calib_invalid_handle_scratch]");
    // user32!IMPGetIMEW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPGetIMEW(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPGetIMEW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPGetIMEW(InvalidHwnd<HWND>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "IMPGetIMEW[calib_invalid_handle_scratch]");
    // user32!IMPQueryIMEA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPQueryIMEA(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "IMPQueryIMEA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPQueryIMEA(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "IMPQueryIMEA[arg0_one]");
    // user32!IMPQueryIMEW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPQueryIMEW(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "IMPQueryIMEW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPQueryIMEW(FromBits<void*>(1ULL)), 0x0ULL, false, 0x0U, "IMPQueryIMEW[arg0_one]");
    // user32!IMPSetIMEA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPSetIMEA(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPSetIMEA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPSetIMEA(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPSetIMEA[calib_invalid_handle_zero]");
    // user32!IMPSetIMEW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPSetIMEW(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPSetIMEW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIMPSetIMEW(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "IMPSetIMEW[calib_invalid_handle_zero]");
    // user32!ImpersonateDdeClientWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateDdeClientWindow(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "ImpersonateDdeClientWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeImpersonateDdeClientWindow(FromBits<HWND>(0ULL), FromBits<HWND>(1ULL)), 0x0ULL, false, 0x578U, "ImpersonateDdeClientWindow[null_first_out_flag1]");
    // user32!InSendMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInSendMessage(), 0x0ULL, false, 0x0U, "InSendMessage[zero_arg_idempotent]");
    // user32!InSendMessageEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInSendMessageEx(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "InSendMessageEx[null_zero]");
    // user32!InheritWindowMonitor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInheritWindowMonitor(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "InheritWindowMonitor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInheritWindowMonitor(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "InheritWindowMonitor[calib_invalid_handle_scratch]");
    // user32!InitDManipHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitDManipHook(), 0x0ULL, false, 0x7EU, "InitDManipHook[zero_arg_idempotent]");
    // user32!InitializeGenericHidInjection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeGenericHidInjection(FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x5U, "InitializeGenericHidInjection[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeGenericHidInjection(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x5U, "InitializeGenericHidInjection[invalid_handle_scratch]");
    // user32!InitializeInputDeviceInjection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeInputDeviceInjection(FromBits<std::size_t>(kScratchBytes), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const void*>(2U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(6U)), 0x0ULL, false, 0x5U, "InitializeInputDeviceInjection[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeInputDeviceInjection(FromBits<std::size_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<const void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint64_t*>(6U)), 0x0ULL, false, 0x5U, "InitializeInputDeviceInjection[invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_19)
{
    RaiiBank bank;
    // user32!InitializePointerDeviceInjection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializePointerDeviceInjection(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<HMONITOR>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(4U)), 0x0ULL, false, 0x5U, "InitializePointerDeviceInjection[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializePointerDeviceInjection(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HMONITOR>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(4U)), 0x0ULL, false, 0x5U, "InitializePointerDeviceInjection[invalid_handle_scratch]");
    // user32!InitializePointerDeviceInjectionEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializePointerDeviceInjectionEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), FromBits<HMONITOR>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x5U, "InitializePointerDeviceInjectionEx[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializePointerDeviceInjectionEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HMONITOR>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<HANDLE*>(5U)), 0x0ULL, false, 0x5U, "InitializePointerDeviceInjectionEx[invalid_handle_scratch]");
    // user32!InitializeTouchInjection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeTouchInjection(FromBits<std::uint32_t>(kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "InitializeTouchInjection[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInitializeTouchInjection(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "InitializeTouchInjection[alt_flags_1]");
    // user32!InjectDeviceInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectDeviceInput(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectDeviceInput[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectDeviceInput(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectDeviceInput[calib_invalid_handle_scratch]");
    // user32!InjectGenericHidInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectGenericHidInput(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectGenericHidInput[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectGenericHidInput(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectGenericHidInput[calib_invalid_handle_scratch]");
    // user32!InjectKeyboardInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectKeyboardInput(nullptr, 1U), 0x0ULL, false, 0x57U, "InjectKeyboardInput[null_count1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectKeyboardInput(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectKeyboardInput[invalid_handle_scratch]");
    // user32!InjectMouseInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectMouseInput(nullptr, 1U), 0x0ULL, false, 0x57U, "InjectMouseInput[null_count1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectMouseInput(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectMouseInput[invalid_handle_scratch]");
    // user32!InjectPointerInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectPointerInput(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectPointerInput[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectPointerInput(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectPointerInput[calib_invalid_handle_scratch]");
    // user32!InjectSyntheticPointerInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectSyntheticPointerInput(nullptr, bank.SizedStruct<const void*>(1U, 256U), 1U), 0x0ULL, false, 0x6U, "InjectSyntheticPointerInput[null_handle_count1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectSyntheticPointerInput(bank.Scratch<HSYNTHETICPOINTERDEVICE>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "InjectSyntheticPointerInput[invalid_handle_scratch]");
    // user32!InjectTouchInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectTouchInput(257U, bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x57U, "InjectTouchInput[exceeds_max_count]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInjectTouchInput(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x57U, "InjectTouchInput[invalid_handle_scratch]");
    // user32!InternalGetWindowIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowIcon(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "InternalGetWindowIcon[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowIcon(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x578U, "InternalGetWindowIcon[calib_inv_h_scratch]");
    // user32!InvertRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvertRect(bank.LiveDc<HDC>(), bank.SizedStruct<const RECT*>(1U, 256U)), 0x1ULL, false, 0x0U, "InvertRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvertRect(InvalidHandle<HDC>(), bank.Scratch<const RECT*>(1U)), 0x0ULL, false, 0x6U, "InvertRect[invalid_handle_scratch]");
    // user32!IsDialogMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessage(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x0U, "IsDialogMessage[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessage(InvalidHwnd<HWND>(), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "IsDialogMessage[calib_inv_h_sized32]");
    // user32!IsDialogMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessageA(InvalidHwnd<HWND>(), bank.SizedStruct<MSG*>(1U, 64U)), 0x0ULL, false, 0x0U, "IsDialogMessageA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessageA(InvalidHwnd<HWND>(), bank.SizedStruct<MSG*>(1U, 32U)), 0x0ULL, false, 0x0U, "IsDialogMessageA[calib_inv_h_sized32]");
    // user32!IsDialogMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessageW(InvalidHwnd<HWND>(), bank.Scratch<MSG*>(1U)), 0x0ULL, false, 0x0U, "IsDialogMessageW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsDialogMessageW(InvalidHwnd<HWND>(), FromBits<MSG*>(0ULL)), 0x0ULL, false, 0x0U, "IsDialogMessageW[calib_invalid_handle_zero]");
    // user32!IsImmersiveProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsImmersiveProcess(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x57U, "IsImmersiveProcess[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsImmersiveProcess(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "IsImmersiveProcess[null_zero]");
    // user32!IsInDesktopWindowBand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsInDesktopWindowBand(FromBits<void*>(1ULL)), 0x0ULL, false, 0x578U, "IsInDesktopWindowBand[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsInDesktopWindowBand(FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "IsInDesktopWindowBand[calib_null_zero]");
    // user32!IsInterceptWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsInterceptWindow(InvalidHandle<HWND>(), bank.OutLen<std::int32_t*>(1U, 0ULL)), 0x0ULL, false, 0x578U, "IsInterceptWindow[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsInterceptWindow(InvalidHwnd<HWND>(), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x578U, "IsInterceptWindow[calib_invalid_handle_scratch]");
    // user32!IsMouseInPointerEnabled
    { const auto m1 = API::InvokeIsMouseInPointerEnabled(); const auto m2 = API::InvokeIsMouseInPointerEnabled(); ASSERT_TRUE(m1.has_value()); ASSERT_TRUE(m2.has_value()); EXPECT_EQ(*m1, *m2); }
    // user32!IsOneCoreTransformMode
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsOneCoreTransformMode(), { 0x0ULL, 0x1ULL }, "IsOneCoreTransformMode[calib_zero_arg]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeIsOneCoreTransformMode(), { 0x0ULL, 0x1ULL }, "IsOneCoreTransformMode[zero_arg_idempotent_repeat]");
    // user32!IsServerSideWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsServerSideWindow(FromBits<void*>(1ULL)), 0x0ULL, false, 0x578U, "IsServerSideWindow[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsServerSideWindow(FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "IsServerSideWindow[calib_null_zero]");
    // user32!IsThreadTSFEventAware
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsThreadTSFEventAware(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "IsThreadTSFEventAware[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsThreadTSFEventAware(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "IsThreadTSFEventAware[calib_scalar_neg42]");
    // user32!IsWindowDisplayChangeSuppressed
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWindowDisplayChangeSuppressed(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "IsWindowDisplayChangeSuppressed[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWindowDisplayChangeSuppressed(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "IsWindowDisplayChangeSuppressed[calib_invalid_handle_zero]");
    // user32!IsWindowInDestroy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWindowInDestroy(FromBits<void*>(0ULL)), 0x0ULL, false, 0x578U, "IsWindowInDestroy[null_zero]");
    // user32!IsWindowRedirectedForPrint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWindowRedirectedForPrint(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "IsWindowRedirectedForPrint[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsWindowRedirectedForPrint(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "IsWindowRedirectedForPrint[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_20)
{
    RaiiBank bank;
    // user32!KillTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeKillTimer(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "KillTimer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeKillTimer(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "KillTimer[null_ptr_flag1]");
    // user32!LoadAcceleratorsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAcceleratorsA(FromBits<HINSTANCE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x714U, "LoadAcceleratorsA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAcceleratorsA(InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x714U, "LoadAcceleratorsA[calib_invalid_handle_scratch]");
    // user32!LoadAcceleratorsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAcceleratorsW(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "LoadAcceleratorsW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadAcceleratorsW(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x714U, "LoadAcceleratorsW[calib_invalid_handle_scratch]");
    // user32!LoadBitmapA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadBitmapA(InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x714U, "LoadBitmapA[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadBitmapA(InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x714U, "LoadBitmapA[calib_invalid_handle_scratch]");
    // user32!LoadBitmapW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadBitmapW(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "LoadBitmapW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadBitmapW(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x714U, "LoadBitmapW[calib_invalid_handle_scratch]");
    // user32!LoadCursorFromFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadCursorFromFileA(FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x3EEU, "LoadCursorFromFileA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadCursorFromFileA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x2U, "LoadCursorFromFileA[invalid_handle_scratch]");
    // user32!LoadCursorFromFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadCursorFromFileW(FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x3EEU, "LoadCursorFromFileW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadCursorFromFileW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x2U, "LoadCursorFromFileW[invalid_handle_scratch]");
    // user32!LoadLocalFonts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadLocalFonts(), 0x1ULL, false, 0x0U, "LoadLocalFonts[zero_arg_idempotent]");
    // user32!LoadMenuA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuA(FromBits<HINSTANCE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x714U, "LoadMenuA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuA(InvalidHandle<HINSTANCE>(), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x714U, "LoadMenuA[calib_inv_h_scratch]");
    // user32!LoadMenuIndirectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuIndirectA(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x0U, "LoadMenuIndirectA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuIndirectA(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "LoadMenuIndirectA[invalid_handle_scratch]");
    // user32!LoadMenuIndirectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuIndirectW(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x0U, "LoadMenuIndirectW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuIndirectW(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "LoadMenuIndirectW[invalid_handle_scratch]");
    // user32!LoadMenuW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuW(FromBits<HINSTANCE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x714U, "LoadMenuW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadMenuW(InvalidHandle<HINSTANCE>(), FromPtr<const wchar_t*>(kSampleWide)), 0x0ULL, false, 0x714U, "LoadMenuW[calib_inv_h_scratch]");
    // user32!LoadRemoteFonts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadRemoteFonts(), 0x1ULL, false, 0x0U, "LoadRemoteFonts[zero_arg_idempotent]");
    // user32!LoadStringA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringA(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<char*>(2U, 256U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "LoadStringA[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringA(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x714U, "LoadStringA[calib_invalid_handle_scratch]");
    // user32!LoadStringW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringW(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<wchar_t*>(2U, 256U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x714U, "LoadStringW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLoadStringW(InvalidHandle<HINSTANCE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x714U, "LoadStringW[calib_invalid_handle_scratch]");
    // user32!LogicalToPhysicalPointForPerMonitorDPI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogicalToPhysicalPointForPerMonitorDPI(InvalidHandle<HWND>(), bank.Scratch<POINT*>(1U)), 0x0ULL, false, 0x578U, "LogicalToPhysicalPointForPerMonitorDPI[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLogicalToPhysicalPointForPerMonitorDPI(InvalidHwnd<HWND>(), bank.Scratch<POINT*>(1U)), 0x0ULL, false, 0x578U, "LogicalToPhysicalPointForPerMonitorDPI[calib_invalid_handle_scratch]");
    // user32!LookupIconIdFromDirectory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupIconIdFromDirectory(bank.Scratch<std::uint8_t*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LookupIconIdFromDirectory[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupIconIdFromDirectory(FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LookupIconIdFromDirectory[calib_null_zero]");
    // user32!LookupIconIdFromDirectoryEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupIconIdFromDirectoryEx(bank.Scratch<std::uint8_t*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "LookupIconIdFromDirectoryEx[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLookupIconIdFromDirectoryEx(FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "LookupIconIdFromDirectoryEx[calib_null_zero]");
    // user32!MBToWCSEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMBToWCSEx(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "MBToWCSEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMBToWCSEx(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "MBToWCSEx[invalid_handle_scratch]");
    // user32!MBToWCSExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMBToWCSExt(bank.Scratch<char*>(0U), FromBits<std::int32_t>(kScratchBytes), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "MBToWCSExt[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMBToWCSExt(bank.Scratch<char*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "MBToWCSExt[invalid_handle_scratch]");
    // user32!MB_GetString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMB_GetString(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "MB_GetString[alt_flags_invalid]");
    // user32!MITGetCursorUpdateHandle
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeMITGetCursorUpdateHandle(), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "MITGetCursorUpdateHandle[zero_arg_idempotent]");
    // user32!MakeThreadTSFEventAware
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMakeThreadTSFEventAware(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "MakeThreadTSFEventAware[alt_flags_1]");
    // user32!MapDialogRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapDialogRect(FromBits<HWND>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x578U, "MapDialogRect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapDialogRect(InvalidHwnd<HWND>(), bank.Scratch<RECT*>(1U)), 0x0ULL, false, 0x578U, "MapDialogRect[calib_invalid_handle_scratch]");
    // user32!MapPointsByVisualIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapPointsByVisualIdentifier(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "MapPointsByVisualIdentifier[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapPointsByVisualIdentifier(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void*>(4U)), 0x1ULL, false, 0x0U, "MapPointsByVisualIdentifier[calib_typed_scratch]");
}

TEST(Func_Cap3_User32, Group_21)
{
    RaiiBank bank;
    // user32!MapVirtualKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyA(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "MapVirtualKeyA[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyA(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x76ULL, false, 0x0U, "MapVirtualKeyA[calib_scalar_ch_a]");
    // user32!MapVirtualKeyExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyExW(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HKL>(1ULL)), 0x1BULL, false, 0x0U, "MapVirtualKeyExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyExW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HKL>(0ULL)), 0x0ULL, false, 0x0U, "MapVirtualKeyExW[calib_NullOrEmpty]");
    // user32!MapVirtualKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyW(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "MapVirtualKeyW[calib_NullOrEmpty]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVirtualKeyW(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x76ULL, false, 0x0U, "MapVirtualKeyW[calib_scalar_ch_a]");
    // user32!MapVisualRelativePoints
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVisualRelativePoints(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "MapVisualRelativePoints[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMapVisualRelativePoints(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<const void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "MapVisualRelativePoints[calib_typed_alpha_cap256]");
    // user32!MenuWindowProcA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMenuWindowProcA(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "MenuWindowProcA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMenuWindowProcA(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "MenuWindowProcA[alt_flags_invalid]");
    // user32!MenuWindowProcW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMenuWindowProcW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "MenuWindowProcW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMenuWindowProcW(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "MenuWindowProcW[alt_flags_invalid]");
    // user32!MonitorFromRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonitorFromRect(bank.SizedStruct<const RECT*>(0U, 256U), FromBits<std::uint32_t>(0ULL)), 0x10001ULL, false, 0x0U, "MonitorFromRect[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMonitorFromRect(bank.Scratch<const RECT*>(0U), FromBits<std::uint32_t>(1ULL)), 0x10001ULL, false, 0x0U, "MonitorFromRect[alt_flags_1]");
    // user32!NotifyOverlayWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyOverlayWindow(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NotifyOverlayWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyOverlayWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "NotifyOverlayWindow[null_zero]");
    // user32!NotifyWinEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyWinEvent(FromBits<std::uint32_t>(0ULL), bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NotifyWinEvent[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNotifyWinEvent(FromBits<std::uint32_t>(0ULL), InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NotifyWinEvent[invalid_handle_scratch]");
    // user32!OpenIcon
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenIcon(bank.LiveWindow<HWND>()), 0x1ULL, false, 0x0U, "OpenIcon[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenIcon(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "OpenIcon[null_zero]");
    // user32!OpenThreadDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadDesktop(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "OpenThreadDesktop[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOpenThreadDesktop(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "OpenThreadDesktop[invalid_handle_scratch]");
    // user32!PackDDElParam
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackDDElParam(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x10001ULL, false, 0x0U, "PackDDElParam[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokePackDDElParam(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "PackDDElParam[alt_flags_invalid]");
    // user32!PackTouchHitTestingProximityEvaluation
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackTouchHitTestingProximityEvaluation(bank.SizedStruct<const TOUCH_HIT_TESTING_INPUT*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U)), 0x10000000ULL, false, 0x0U, "PackTouchHitTestingProximityEvaluation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePackTouchHitTestingProximityEvaluation(bank.Scratch<const TOUCH_HIT_TESTING_INPUT*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "PackTouchHitTestingProximityEvaluation[invalid_handle_scratch]");
    // user32!PaintDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintDesktop(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "PaintDesktop[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintDesktop(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "PaintDesktop[null_zero]");
    // user32!PaintMenuBar
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintMenuBar(FromBits<HWND>(0ULL), FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "PaintMenuBar[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintMenuBar(InvalidHwnd<HWND>(), InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "PaintMenuBar[calib_invalid_handle_scratch]");
    // user32!PaintMonitor
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintMonitor(FromBits<HANDLE>(0ULL), FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "PaintMonitor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintMonitor(InvalidHandle<HANDLE>(), InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "PaintMonitor[calib_invalid_handle_scratch]");
    // user32!PeekMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekMessageA(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PeekMessageA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekMessageA(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "PeekMessageA[null_ptr_flag1]");
    // user32!PeekMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekMessageW(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PeekMessageW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePeekMessageW(FromBits<MSG*>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "PeekMessageW[null_ptr_flag1]");
    // user32!PhysicalToLogicalPointForPerMonitorDPI
    bank.ResetError();
    ExpectExactOutcome(API::InvokePhysicalToLogicalPointForPerMonitorDPI(InvalidHandle<HWND>(), bank.Scratch<POINT*>(1U)), 0x0ULL, false, 0x578U, "PhysicalToLogicalPointForPerMonitorDPI[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePhysicalToLogicalPointForPerMonitorDPI(InvalidHwnd<HWND>(), bank.Scratch<POINT*>(1U)), 0x0ULL, false, 0x578U, "PhysicalToLogicalPointForPerMonitorDPI[calib_invalid_handle_scratch]");
    // user32!PostMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostMessageA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "PostMessageA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostMessageA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x487U, "PostMessageA[null_ptr_flag1]");
    // user32!PostMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostMessageW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "PostMessageW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostMessageW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x487U, "PostMessageW[null_ptr_flag1]");
    // user32!PostQuitMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostQuitMessage(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PostQuitMessage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostQuitMessage(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "PostQuitMessage[null_ptr_flag1]");
    // user32!PostThreadMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostThreadMessageA(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x5A4U, "PostThreadMessageA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostThreadMessageA(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "PostThreadMessageA[alt_flags_invalid]");
    // user32!PostThreadMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostThreadMessageW(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x5A4U, "PostThreadMessageW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePostThreadMessageW(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "PostThreadMessageW[alt_flags_invalid]");
    // user32!PrintWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrintWindow(FromBits<HWND>(0ULL), FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "PrintWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrintWindow(InvalidHwnd<HWND>(), InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "PrintWindow[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_22)
{
    RaiiBank bank;
    // user32!PrivateExtractIconExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivateExtractIconExA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PrivateExtractIconExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivateExtractIconExA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "PrivateExtractIconExA[invalid_handle_scratch]");
    // user32!PrivateExtractIconsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivateExtractIconsA(FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HICON*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "PrivateExtractIconsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivateExtractIconsA(FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<HICON*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "PrivateExtractIconsA[invalid_handle_scratch]");
    // user32!PrivateRegisterICSProc
    bank.ResetError();
    ExpectExactOutcome(API::InvokePrivateRegisterICSProc(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "PrivateRegisterICSProc[calib_null_zero]");
    // user32!QueryBSDRWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryBSDRWindow(), 0x0ULL, false, 0x0U, "QueryBSDRWindow[calib_zero_arg]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryBSDRWindow(), 0x0ULL, false, 0x0U, "QueryBSDRWindow[zero_arg_idempotent_repeat]");
    // user32!QueryDisplayConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDisplayConfig(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x57ULL, false, 0x0U, "QueryDisplayConfig[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryDisplayConfig(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x57ULL, false, 0x0U, "QueryDisplayConfig[calib_scratch_zero_len]");
    // user32!RIMAddInputObserver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMAddInputObserver(InvalidHandle<std::uintptr_t>(), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RIMAddInputObserver[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMAddInputObserver(InvalidHandle<std::uintptr_t>(), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(7U)), 0xC000000DULL, false, 0x0U, "RIMAddInputObserver[calib_invalid_handle_scratch]");
    // user32!RIMAreSiblingDevices
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMAreSiblingDevices(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0xC0000022ULL, false, 0x0U, "RIMAreSiblingDevices[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMAreSiblingDevices(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U)), 0xC0000022ULL, false, 0x0U, "RIMAreSiblingDevices[calib_invalid_handle_scratch]");
    // user32!RIMDeviceIoControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMDeviceIoControl(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(3U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<void*>(5U, 64U), FromBits<std::uint32_t>(kScratchBytes), bank.OutLen<std::uint32_t*>(7U, kScratchBytes), FromBits<std::int32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMDeviceIoControl[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMDeviceIoControl(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(3U, 32U), FromBits<std::uint32_t>(16ULL), bank.SizedStruct<void*>(5U, 32U), FromBits<std::uint32_t>(16ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<std::int32_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMDeviceIoControl[calib_inv_h_sized32]");
    // user32!RIMEnableMonitorMappingForDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMEnableMonitorMappingForDevice(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMEnableMonitorMappingForDevice[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMEnableMonitorMappingForDevice(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMEnableMonitorMappingForDevice[calib_invalid_handle_scratch]");
    // user32!RIMFreeInputBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMFreeInputBuffer(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RIMFreeInputBuffer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMFreeInputBuffer(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "RIMFreeInputBuffer[calib_invalid_handle_scratch]");
    // user32!RIMGetDevicePreparsedData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePreparsedData(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePreparsedData[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePreparsedData(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U), bank.Scratch<const void*>(3U)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePreparsedData[calib_invalid_handle_scratch]");
    // user32!RIMGetDevicePreparsedDataLockfree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePreparsedDataLockfree(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePreparsedDataLockfree[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePreparsedDataLockfree(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), bank.Scratch<const void*>(2U)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePreparsedDataLockfree[calib_invalid_handle_scratch]");
    // user32!RIMGetDeviceProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDeviceProperties(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMGetDeviceProperties[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDeviceProperties(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<const void*>(2U)), 0xC0000008ULL, false, 0x0U, "RIMGetDeviceProperties[calib_invalid_handle_scratch]");
    // user32!RIMGetDevicePropertiesLockfree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePropertiesLockfree(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePropertiesLockfree[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetDevicePropertiesLockfree(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U)), 0xC0000008ULL, false, 0x0U, "RIMGetDevicePropertiesLockfree[calib_invalid_handle_scratch]");
    // user32!RIMGetPhysicalDeviceRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetPhysicalDeviceRect(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0xC0000022ULL, false, 0x0U, "RIMGetPhysicalDeviceRect[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetPhysicalDeviceRect(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U)), 0xC0000022ULL, false, 0x0U, "RIMGetPhysicalDeviceRect[calib_invalid_handle_scratch]");
    // user32!RIMGetSourceProcessId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetSourceProcessId(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<void*>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMGetSourceProcessId[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMGetSourceProcessId(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<void*>(2U)), 0xC0000008ULL, false, 0x0U, "RIMGetSourceProcessId[invalid_handle_scratch]");
    // user32!RIMObserveNextInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMObserveNextInput(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMObserveNextInput[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMObserveNextInput(FromBits<HANDLE>(1ULL)), 0xC0000008ULL, false, 0x0U, "RIMObserveNextInput[arg0_one]");
    // user32!RIMOnAsyncPnpWorkNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnAsyncPnpWorkNotification(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnAsyncPnpWorkNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnAsyncPnpWorkNotification(FromBits<HANDLE>(1ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnAsyncPnpWorkNotification[arg0_one]");
    // user32!RIMOnPnpNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnPnpNotification(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnPnpNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnPnpNotification(FromBits<HANDLE>(1ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnPnpNotification[arg0_one]");
    // user32!RIMOnTimerNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnTimerNotification(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnTimerNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMOnTimerNotification(FromBits<HANDLE>(1ULL)), 0xC0000008ULL, false, 0x0U, "RIMOnTimerNotification[arg0_one]");
    // user32!RIMQueryDevicePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMQueryDevicePath(bank.SizedStruct<const std::uint32_t*>(0U, 256U), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "RIMQueryDevicePath[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMQueryDevicePath(bank.Scratch<const std::uint32_t*>(0U), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "RIMQueryDevicePath[invalid_handle_scratch]");
    // user32!RIMReadInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMReadInput(InvalidHandle<HANDLE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMReadInput[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMReadInput(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<void*>(5U), FromBits<std::uintptr_t>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMReadInput[calib_invalid_handle_scratch]");
    // user32!RIMRegisterForInputEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMRegisterForInputEx(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000022ULL, false, 0x0U, "RIMRegisterForInputEx[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeRIMRegisterForInputEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), { 0xC0000022ULL, 0xC0000005ULL }, "RIMRegisterForInputEx[null_ptr_flag1]");
    // user32!RIMRemoveInputObserver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMRemoveInputObserver(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMRemoveInputObserver[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMRemoveInputObserver(InvalidHandle<HANDLE>()), 0xC0000008ULL, false, 0x0U, "RIMRemoveInputObserver[calib_invalid_handle_zero]");
    // user32!RIMSetExtendedDeviceProperty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMSetExtendedDeviceProperty(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RIMSetExtendedDeviceProperty[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMSetExtendedDeviceProperty(InvalidHandle<HANDLE>(), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL)), 0xC000000DULL, false, 0x0U, "RIMSetExtendedDeviceProperty[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_23)
{
    RaiiBank bank;
    // user32!RIMSetTestModeStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMSetTestModeStatus(InvalidHandle<std::uintptr_t>()), 0xC0000022ULL, false, 0x0U, "RIMSetTestModeStatus[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMSetTestModeStatus(FromBits<std::uintptr_t>(0ULL)), 0xC0000022ULL, false, 0x0U, "RIMSetTestModeStatus[null_zero]");
    // user32!RIMUnregisterForInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMUnregisterForInput(FromBits<HANDLE>(0ULL)), 0xC0000008ULL, false, 0x0U, "RIMUnregisterForInput[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMUnregisterForInput(InvalidHandle<HANDLE>()), 0xC0000008ULL, false, 0x0U, "RIMUnregisterForInput[calib_invalid_handle_zero]");
    // user32!RIMUpdateInputObserverRegistration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMUpdateInputObserverRegistration(FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0xC000000DULL, false, 0x0U, "RIMUpdateInputObserverRegistration[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRIMUpdateInputObserverRegistration(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(3U)), 0xC000000DULL, false, 0x0U, "RIMUpdateInputObserverRegistration[calib_invalid_handle_scratch]");
    // user32!RaiseLowerShellWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRaiseLowerShellWindow(FromBits<HWND>(0ULL), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x578U, "RaiseLowerShellWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRaiseLowerShellWindow(InvalidHwnd<HWND>(), FromBits<std::uint8_t>(0ULL)), 0x0ULL, false, 0x578U, "RaiseLowerShellWindow[calib_invalid_handle_zero]");
    // user32!RealGetWindowClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealGetWindowClass(InvalidHandle<HWND>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RealGetWindowClass[calib_InvalidHandle]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealGetWindowClass(InvalidHwnd<HWND>(), bank.Scratch<char*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RealGetWindowClass[calib_invalid_handle_scratch]");
    // user32!ReasonCodeNeedsBugID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReasonCodeNeedsBugID(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ReasonCodeNeedsBugID[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReasonCodeNeedsBugID(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "ReasonCodeNeedsBugID[alt_flags_invalid]");
    // user32!ReasonCodeNeedsComment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReasonCodeNeedsComment(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ReasonCodeNeedsComment[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReasonCodeNeedsComment(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "ReasonCodeNeedsComment[alt_flags_invalid]");
    // user32!RegisterBSDRWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterBSDRWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "RegisterBSDRWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterBSDRWindow(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterBSDRWindow[calib_invalid_handle_zero]");
    // user32!RegisterClipboardFormatA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterClipboardFormatA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "RegisterClipboardFormatA[null_zero]");
    // user32!RegisterCloakedNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterCloakedNotification(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterCloakedNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterCloakedNotification(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterCloakedNotification[calib_invalid_handle_zero]");
    // user32!RegisterDManipHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDManipHook(), 0x0ULL, false, 0x5U, "RegisterDManipHook[zero_arg_idempotent]");
    // user32!RegisterDeviceNotificationA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDeviceNotificationA(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "RegisterDeviceNotificationA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDeviceNotificationA(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "RegisterDeviceNotificationA[null_ptr_flag1]");
    // user32!RegisterDeviceNotificationW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDeviceNotificationW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "RegisterDeviceNotificationW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterDeviceNotificationW(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "RegisterDeviceNotificationW[null_ptr_flag1]");
    // user32!RegisterErrorReportingDialog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterErrorReportingDialog(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterErrorReportingDialog[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterErrorReportingDialog(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterErrorReportingDialog[calib_invalid_handle_zero]");
    // user32!RegisterForCustomDockTargets
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterForCustomDockTargets(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "RegisterForCustomDockTargets[null_zero]");
    // user32!RegisterForTooltipDismissNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterForTooltipDismissNotification(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterForTooltipDismissNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterForTooltipDismissNotification(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterForTooltipDismissNotification[calib_invalid_handle_zero]");
    // user32!RegisterFrostWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterFrostWindow(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "RegisterFrostWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterFrostWindow(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x5U, "RegisterFrostWindow[calib_invalid_handle_scratch]");
    // user32!RegisterGhostWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterGhostWindow(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "RegisterGhostWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterGhostWindow(InvalidHwnd<HWND>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x5U, "RegisterGhostWindow[calib_invalid_handle_scratch]");
    // user32!RegisterLogonProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterLogonProcess(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2000000U, "RegisterLogonProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterLogonProcess(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x2000000U, "RegisterLogonProcess[null_ptr_flag1]");
    // user32!RegisterMessagePumpHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterMessagePumpHook(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "RegisterMessagePumpHook[null_zero]");
    // user32!RegisterPointerDeviceNotifications
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerDeviceNotifications(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterPointerDeviceNotifications[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerDeviceNotifications(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterPointerDeviceNotifications[calib_invalid_handle_zero]");
    // user32!RegisterPointerInputTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerInputTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterPointerInputTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerInputTarget(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterPointerInputTarget[calib_invalid_handle_zero]");
    // user32!RegisterPointerInputTargetEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerInputTargetEx(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x32U, "RegisterPointerInputTargetEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPointerInputTargetEx(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x32U, "RegisterPointerInputTargetEx[calib_invalid_handle_zero]");
    // user32!RegisterPowerSettingNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPowerSettingNotification(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x43BU, "RegisterPowerSettingNotification[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterPowerSettingNotification(FromBits<HANDLE>(0ULL), FromBits<const GUID*>(0ULL), FromBits<std::uint32_t>(2ULL)), 0x0ULL, false, 0x57U, "RegisterPowerSettingNotification[null_ptr_flag2]");
    // user32!RegisterRawInputDevices
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterRawInputDevices(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "RegisterRawInputDevices[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterRawInputDevices(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "RegisterRawInputDevices[null_ptr_flag1]");
}

TEST(Func_Cap3_User32, Group_24)
{
    RaiiBank bank;
    // user32!RegisterServicesProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterServicesProcess(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "RegisterServicesProcess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterServicesProcess(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x5U, "RegisterServicesProcess[null_ptr_flag1]");
    // user32!RegisterSessionPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterSessionPort(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x529U, "RegisterSessionPort[null_zero]");
    // user32!RegisterShellHookWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterShellHookWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "RegisterShellHookWindow[null_zero]");
    // user32!RegisterSuspendResumeNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterSuspendResumeNotification(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "RegisterSuspendResumeNotification[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterSuspendResumeNotification(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "RegisterSuspendResumeNotification[null_ptr_invalid_flag]");
    // user32!RegisterSystemThread
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterSystemThread(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "RegisterSystemThread[null_zero]");
    // user32!RegisterTasklist
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTasklist(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTasklist[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTasklist(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "RegisterTasklist[calib_invalid_handle_zero]");
    // user32!RegisterTouchHitTestingWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchHitTestingWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchHitTestingWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchHitTestingWindow(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchHitTestingWindow[calib_invalid_handle_zero]");
    // user32!RegisterTouchWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchWindow(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchWindow(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchWindow[calib_invalid_handle_zero]");
    // user32!RegisterTouchpadCapableWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchpadCapableWindow(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchpadCapableWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterTouchpadCapableWindow(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "RegisterTouchpadCapableWindow[calib_invalid_handle_zero]");
    // user32!RegisterWindowMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRegisterWindowMessageA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x57U, "RegisterWindowMessageA[null_zero]");
    // user32!ReleaseCapture
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseCapture(), 0x1ULL, false, 0x0U, "ReleaseCapture[zero_arg_idempotent]");
    // user32!ReleaseDwmHitTestWaiters
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseDwmHitTestWaiters(), 0x1ULL, false, 0x0U, "ReleaseDwmHitTestWaiters[zero_arg_idempotent]");
    // user32!RemoveClipboardFormatListener
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveClipboardFormatListener(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "RemoveClipboardFormatListener[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveClipboardFormatListener(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "RemoveClipboardFormatListener[calib_invalid_handle_zero]");
    // user32!RemoveInjectionDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveInjectionDevice(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "RemoveInjectionDevice[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveInjectionDevice(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x6U, "RemoveInjectionDevice[calib_invalid_handle_zero]");
    // user32!RemoveThreadTSFEventAwareness
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveThreadTSFEventAwareness(FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "RemoveThreadTSFEventAwareness[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveThreadTSFEventAwareness(FromBits<std::int32_t>(1ULL)), 0x1ULL, false, 0x0U, "RemoveThreadTSFEventAwareness[null_ptr_flag1]");
    // user32!ReplyMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReplyMessage(FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ReplyMessage[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReplyMessage(FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ReplyMessage[alt_flags_invalid]");
    // user32!ReportInertia
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportInertia(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "ReportInertia[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReportInertia(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ReportInertia[alt_flags_invalid]");
    // user32!ResolveDesktopForWOW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDesktopForWOW(bank.Scratch<void*>(0U)), 0xC0000001ULL, false, 0x0U, "ResolveDesktopForWOW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResolveDesktopForWOW(FromBits<void*>(1ULL)), 0xC0000001ULL, false, 0x0U, "ResolveDesktopForWOW[arg0_one]");
    // user32!ReuseDDElParam
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReuseDDElParam(FromBits<std::intptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x10001ULL, false, 0x0U, "ReuseDDElParam[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeReuseDDElParam(FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "ReuseDDElParam[alt_flags_invalid]");
    // user32!ScrollChildren
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollChildren(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x5A7U, "ScrollChildren[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollChildren(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "ScrollChildren[null_zero]");
    // user32!ScrollDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollDC(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(3U), bank.Scratch<const RECT*>(4U), InvalidHandle<HRGN>(), bank.Scratch<RECT*>(6U)), 0x1ULL, false, 0x0U, "ScrollDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollDC(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL), FromBits<HRGN>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "ScrollDC[null_zero]");
    // user32!ScrollWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollWindow(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x578U, "ScrollWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollWindow(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(3U), bank.Scratch<const RECT*>(4U)), 0x0ULL, false, 0x578U, "ScrollWindow[calib_invalid_handle_scratch]");
    // user32!ScrollWindowEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollWindowEx(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const RECT*>(0ULL), InvalidHwnd<HRGN>(), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "ScrollWindowEx[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScrollWindowEx(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const RECT*>(3U), bank.Scratch<const RECT*>(4U), InvalidHwnd<HRGN>(), bank.Scratch<RECT*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "ScrollWindowEx[calib_invalid_handle_scratch]");
    // user32!SendIMEMessageExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendIMEMessageExA(bank.LiveWindow<HWND>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SendIMEMessageExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendIMEMessageExA(FromBits<HWND>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SendIMEMessageExA[null_zero]");
    // user32!SendIMEMessageExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendIMEMessageExW(bank.LiveWindow<HWND>(), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SendIMEMessageExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendIMEMessageExW(FromBits<HWND>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SendIMEMessageExW[null_zero]");
}

TEST(Func_Cap3_User32, Group_25)
{
    RaiiBank bank;
    // user32!SendMessageCallbackA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageCallbackA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageCallbackA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageCallbackA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "SendMessageCallbackA[null_ptr_flag1]");
    // user32!SendMessageCallbackW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageCallbackW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageCallbackW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageCallbackW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "SendMessageCallbackW[null_ptr_flag1]");
    // user32!SendMessageTimeoutA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageTimeoutA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageTimeoutA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageTimeoutA(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageTimeoutA[null_ptr_flag1]");
    // user32!SendMessageTimeoutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageTimeoutW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageTimeoutW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendMessageTimeoutW(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::intptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t*>(0ULL)), 0x0ULL, false, 0x578U, "SendMessageTimeoutW[null_ptr_flag1]");
    // user32!SendNotifyMessageA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendNotifyMessageA(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "SendNotifyMessageA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendNotifyMessageA(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SendNotifyMessageA[invalid_handle_scratch]");
    // user32!SendNotifyMessageW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendNotifyMessageW(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "SendNotifyMessageW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSendNotifyMessageW(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SendNotifyMessageW[invalid_handle_scratch]");
    // user32!SetActiveWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetActiveWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "SetActiveWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetActiveWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "SetActiveWindow[calib_invalid_handle_zero]");
    // user32!SetAdditionalForegroundBoostProcesses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAdditionalForegroundBoostProcesses(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x57U, "SetAdditionalForegroundBoostProcesses[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAdditionalForegroundBoostProcesses(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL)), 0x0ULL, false, 0x578U, "SetAdditionalForegroundBoostProcesses[invalid_handle_scratch]");
    // user32!SetCapture
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCapture(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "SetCapture[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCapture(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "SetCapture[calib_invalid_handle_zero]");
    // user32!SetCaretPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCaretPos(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x5U, "SetCaretPos[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCaretPos(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x5U, "SetCaretPos[null_ptr_flag1]");
    // user32!SetClassLongPtrA
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetClassLongPtrA(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetClassLongPtrA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetClassLongPtrA(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetClassLongPtrA[calib_inv_h_zero]");
#else
    { const auto missing = API::ResolveSetClassLongPtrA(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // user32!SetClassLongPtrW
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetClassLongPtrW(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetClassLongPtrW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetClassLongPtrW(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetClassLongPtrW[calib_inv_h_zero]");
#else
    { const auto missing = API::ResolveSetClassLongPtrW(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // user32!SetCoalescableTimer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCoalescableTimer(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "SetCoalescableTimer[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCoalescableTimer(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x578U, "SetCoalescableTimer[alt_flags_1]");
    // user32!SetCoreWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCoreWindow(FromBits<HWND>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SetCoreWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCoreWindow(InvalidHwnd<HWND>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SetCoreWindow[calib_invalid_handle_zero]");
    // user32!SetCoveredWindowStates
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetCoveredWindowStates(FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "SetCoveredWindowStates[null_zero]");
    // user32!SetDebugErrorLevel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDebugErrorLevel(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "SetDebugErrorLevel[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDebugErrorLevel(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SetDebugErrorLevel[alt_flags_invalid]");
    // user32!SetDesktopColorTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDesktopColorTransform(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetDesktopColorTransform[null_zero]");
    // user32!SetDialogControlDpiChangeBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDialogControlDpiChangeBehavior(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetDialogControlDpiChangeBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDialogControlDpiChangeBehavior(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetDialogControlDpiChangeBehavior[calib_invalid_handle_zero]");
    // user32!SetDialogDpiChangeBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDialogDpiChangeBehavior(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetDialogDpiChangeBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDialogDpiChangeBehavior(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetDialogDpiChangeBehavior[calib_invalid_handle_zero]");
    // user32!SetDisplayAutoRotationPreferences
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDisplayAutoRotationPreferences(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "SetDisplayAutoRotationPreferences[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDisplayAutoRotationPreferences(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "SetDisplayAutoRotationPreferences[alt_flags_invalid]");
    // user32!SetDisplayConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDisplayConfig(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL)), 0x57ULL, false, 0x0U, "SetDisplayConfig[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDisplayConfig(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x57ULL, false, 0x0U, "SetDisplayConfig[invalid_handle_scratch]");
    // user32!SetFeatureReportResponse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFeatureReportResponse(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFeatureReportResponse[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFeatureReportResponse(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetFeatureReportResponse[calib_invalid_handle_zero]");
    // user32!SetFocus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFocus(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "SetFocus[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFocus(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "SetFocus[calib_invalid_handle_zero]");
    // user32!SetForegroundRedirectionForActivationObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetForegroundRedirectionForActivationObject(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "SetForegroundRedirectionForActivationObject[null_zero]");
    // user32!SetForegroundWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetForegroundWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "SetForegroundWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetForegroundWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "SetForegroundWindow[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_26)
{
    RaiiBank bank;
    // user32!SetGestureConfig
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetGestureConfig(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetGestureConfig[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetGestureConfig(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetGestureConfig[calib_invalid_handle_zero]");
    // user32!SetInternalWindowPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetInternalWindowPos(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetInternalWindowPos[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetInternalWindowPos(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetInternalWindowPos[null_zero]");
    // user32!SetKeyboardState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKeyboardState(FromBits<std::uint8_t*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetKeyboardState[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetKeyboardState(FromBits<std::uint8_t*>(1ULL)), 0x0ULL, false, 0x3E6U, "SetKeyboardState[arg0_one]");
    // user32!SetLastErrorEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLastErrorEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x1U, "SetLastErrorEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLastErrorEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0xFFFFFFFFU, "SetLastErrorEx[alt_flags_invalid]");
    // user32!SetMagnificationDesktopColorEffect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMagnificationDesktopColorEffect(FromBits<void*>(0ULL)), 0x0ULL, false, 0x15U, "SetMagnificationDesktopColorEffect[null_zero]");
    // user32!SetMagnificationDesktopMagnifierOffsetsDWMUpdated
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMagnificationDesktopMagnifierOffsetsDWMUpdated(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetMagnificationDesktopMagnifierOffsetsDWMUpdated[null_zero]");
    // user32!SetMagnificationDesktopSamplingMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMagnificationDesktopSamplingMode(FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x15U, "SetMagnificationDesktopSamplingMode[null_zero]");
    // user32!SetMagnificationLensCtxInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMagnificationLensCtxInformation(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x15U, "SetMagnificationLensCtxInformation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMagnificationLensCtxInformation(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "SetMagnificationLensCtxInformation[calib_invalid_handle_zero]");
    // user32!SetMaxTouchpadSensitivity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMaxTouchpadSensitivity(FromBits<std::int32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "SetMaxTouchpadSensitivity[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMaxTouchpadSensitivity(FromBits<std::int32_t>(16ULL)), 0x1ULL, false, 0x0U, "SetMaxTouchpadSensitivity[opt_null_out]");
    // user32!SetMenuItemBitmaps
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMenuItemBitmaps(InvalidHandle<HMENU>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HBITMAP>(), InvalidHandle<HBITMAP>()), 0x0ULL, false, 0x57U, "SetMenuItemBitmaps[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMenuItemBitmaps(FromBits<HMENU>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HBITMAP>(0ULL), FromBits<HBITMAP>(0ULL)), 0x0ULL, false, 0x579U, "SetMenuItemBitmaps[null_zero]");
    // user32!SetMessageExtraInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMessageExtraInfo(FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetMessageExtraInfo[null_zero]");
    // user32!SetMessageQueue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMessageQueue(FromBits<std::int32_t>(kScratchBytes)), 0x1ULL, false, 0x0U, "SetMessageQueue[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMessageQueue(FromBits<std::int32_t>(16ULL)), 0x1ULL, false, 0x0U, "SetMessageQueue[opt_null_out]");
    // user32!SetMirrorRendering
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMirrorRendering(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetMirrorRendering[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMirrorRendering(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetMirrorRendering[null_zero]");
    // user32!SetPointerDeviceInputSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPointerDeviceInputSpace(FromBits<HANDLE>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "SetPointerDeviceInputSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPointerDeviceInputSpace(InvalidHandle<HANDLE>(), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "SetPointerDeviceInputSpace[calib_invalid_handle_zero]");
    // user32!SetProcessDpiAwarenessContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessDpiAwarenessContext(FromBits<DPI_AWARENESS_CONTEXT>(0ULL)), 0x0ULL, false, 0x5U, "SetProcessDpiAwarenessContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessDpiAwarenessContext(FromBits<DPI_AWARENESS_CONTEXT>(1ULL)), 0x0ULL, false, 0x5U, "SetProcessDpiAwarenessContext[null_ptr_flag1]");
    // user32!SetProcessLaunchForegroundPolicy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessLaunchForegroundPolicy(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "SetProcessLaunchForegroundPolicy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessLaunchForegroundPolicy(FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "SetProcessLaunchForegroundPolicy[null_ptr_flag1]");
    // user32!SetProcessWindowStation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessWindowStation(FromBits<HWINSTA>(0ULL)), 0x0ULL, false, 0x6U, "SetProcessWindowStation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProcessWindowStation(FromBits<HWINSTA>(1ULL)), 0x0ULL, false, 0x6U, "SetProcessWindowStation[null_ptr_flag1]");
    // user32!SetProgmanWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProgmanWindow(FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "SetProgmanWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetProgmanWindow(FromBits<HWND>(1ULL)), 0x0ULL, false, 0x578U, "SetProgmanWindow[arg0_one]");
    // user32!SetRectEmpty
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetRectEmpty(FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "SetRectEmpty[calib_null_zero]");
    // user32!SetShellWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetShellWindow(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x578U, "SetShellWindow[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetShellWindow(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x578U, "SetShellWindow[alt_flags_invalid]");
    // user32!SetShellWindowEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetShellWindowEx(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "SetShellWindowEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetShellWindowEx(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetShellWindowEx[null_zero]");
    // user32!SetSystemMenu
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSystemMenu(FromBits<HWND>(0ULL), FromBits<HMENU>(0ULL)), 0x0ULL, false, 0x578U, "SetSystemMenu[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSystemMenu(InvalidHwnd<HWND>(), InvalidHwnd<HMENU>()), 0x0ULL, false, 0x578U, "SetSystemMenu[calib_invalid_handle_scratch]");
    // user32!SetTaskmanWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTaskmanWindow(FromBits<HWND>(0ULL)), 0x1ULL, false, 0x0U, "SetTaskmanWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTaskmanWindow(FromBits<HWND>(1ULL)), 0x0ULL, false, 0x578U, "SetTaskmanWindow[arg0_one]");
    // user32!SetThreadCursorCreationScaling
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadCursorCreationScaling(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetThreadCursorCreationScaling[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadCursorCreationScaling(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "SetThreadCursorCreationScaling[null_ptr_invalid_flag]");
    // user32!SetThreadDesktop
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadDesktop(FromBits<HDESK>(0ULL)), 0x0ULL, false, 0x6U, "SetThreadDesktop[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadDesktop(FromBits<HDESK>(1ULL)), 0x0ULL, false, 0x6U, "SetThreadDesktop[null_ptr_flag1]");
}

TEST(Func_Cap3_User32, Group_27)
{
    RaiiBank bank;
    // user32!SetThreadDpiHostingBehavior
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadDpiHostingBehavior(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetThreadDpiHostingBehavior[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetThreadDpiHostingBehavior(FromBits<std::uint32_t>(2ULL)), 0xFFFFFFFFULL, false, 0x57U, "SetThreadDpiHostingBehavior[null_ptr_flag2]");
    // user32!SetUserObjectCapability
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetUserObjectCapability(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetUserObjectCapability[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetUserObjectCapability(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetUserObjectCapability[calib_invalid_handle_zero]");
    // user32!SetUserObjectInformationA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetUserObjectInformationA(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0xC0000002ULL }, "SetUserObjectInformationA[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetUserObjectInformationA(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0xC0000002ULL }, "SetUserObjectInformationA[calib_invalid_handle_zero]");
    // user32!SetUserObjectInformationW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetUserObjectInformationW(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0xC0000002ULL }, "SetUserObjectInformationW[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetUserObjectInformationW(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), { 0x0ULL, 0xC0000002ULL }, "SetUserObjectInformationW[calib_invalid_handle_zero]");
    // user32!SetWinEventHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWinEventHook(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HMODULE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x593U, "SetWinEventHook[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWinEventHook(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HMODULE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x593U, "SetWinEventHook[null_ptr_flag1]");
    // user32!SetWindowBand
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowBand(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowBand[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowBand(InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowBand[calib_invalid_handle_scratch]");
    // user32!SetWindowCompositionAttribute
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowCompositionAttribute(FromBits<HWND>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetWindowCompositionAttribute[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowCompositionAttribute(InvalidHwnd<HWND>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x3E6U, "SetWindowCompositionAttribute[calib_invalid_handle_zero]");
    // user32!SetWindowCompositionTransition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowCompositionTransition(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowCompositionTransition[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowCompositionTransition(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(kScratchBytes), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowCompositionTransition[calib_inv_h_scratch]");
    // user32!SetWindowDisplayAffinity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowDisplayAffinity(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowDisplayAffinity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowDisplayAffinity(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowDisplayAffinity[calib_invalid_handle_zero]");
    // user32!SetWindowFeedbackSetting
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowFeedbackSetting(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowFeedbackSetting[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowFeedbackSetting(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowFeedbackSetting[calib_invalid_handle_zero]");
    // user32!SetWindowMessageCapability
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowMessageCapability(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowMessageCapability[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowMessageCapability(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowMessageCapability[calib_invalid_handle_zero]");
    // user32!SetWindowRgnEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowRgnEx(InvalidHwnd<void*>(), InvalidHwnd<void*>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowRgnEx[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowRgnEx(InvalidHandle<void*>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "SetWindowRgnEx[calib_invalid_handle_zero]");
    // user32!SetWindowStationUser
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowStationUser(FromBits<HWINSTA>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetWindowStationUser[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowStationUser(InvalidHwnd<HWINSTA>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetWindowStationUser[calib_invalid_handle_zero]");
    // user32!SetWindowsHookA
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetWindowsHookA(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "SetWindowsHookA[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetWindowsHookA(FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "SetWindowsHookA[null_ptr_flag1]");
    // user32!SetWindowsHookExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExA(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HINSTANCE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExA(FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HINSTANCE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExA[null_ptr_flag1]");
    // user32!SetWindowsHookExAW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExAW(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HMODULE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExAW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExAW(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HMODULE>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExAW[null_ptr_flag1]");
    // user32!SetWindowsHookExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExW(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<HINSTANCE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowsHookExW(FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<HINSTANCE>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "SetWindowsHookExW[null_ptr_flag1]");
    // user32!SetWindowsHookW
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetWindowsHookW(FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "SetWindowsHookW[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeSetWindowsHookW(FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "SetWindowsHookW[null_ptr_flag1]");
    // user32!ShellForegroundBoostProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellForegroundBoostProcess(InvalidHandle<HANDLE>(), bank.LiveWindow<HWND>()), 0x0ULL, false, 0x6U, "ShellForegroundBoostProcess[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellForegroundBoostProcess(InvalidHandle<HANDLE>(), InvalidHwnd<HWND>()), 0x0ULL, false, 0x6U, "ShellForegroundBoostProcess[invalid_handle_scratch]");
    // user32!ShellHandwritingDelegateInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingDelegateInput(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "ShellHandwritingDelegateInput[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingDelegateInput(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ShellHandwritingDelegateInput[alt_flags_invalid]");
    // user32!ShellHandwritingHandleDelegatedInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingHandleDelegatedInput(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "ShellHandwritingHandleDelegatedInput[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingHandleDelegatedInput(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ShellHandwritingHandleDelegatedInput[alt_flags_invalid]");
    // user32!ShellHandwritingUndelegateInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingUndelegateInput(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x57U, "ShellHandwritingUndelegateInput[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellHandwritingUndelegateInput(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "ShellHandwritingUndelegateInput[alt_flags_invalid]");
    // user32!ShellMigrateWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellMigrateWindow(FromBits<HWND>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "ShellMigrateWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellMigrateWindow(InvalidHwnd<HWND>(), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "ShellMigrateWindow[calib_invalid_handle_scratch]");
    // user32!ShellRegisterHotKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "ShellRegisterHotKey[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellRegisterHotKey(FromBits<HWND>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "ShellRegisterHotKey[null_ptr_flag1]");
    // user32!ShellSetWindowPos
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellSetWindowPos(FromBits<HWND>(0ULL), FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "ShellSetWindowPos[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShellSetWindowPos(InvalidHwnd<HWND>(), InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x5U, "ShellSetWindowPos[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_User32, Group_28)
{
    RaiiBank bank;
    // user32!ShowCaret
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowCaret(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x5U, "ShowCaret[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowCaret(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x5U, "ShowCaret[null_zero]");
    // user32!ShowOwnedPopups
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowOwnedPopups(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ShowOwnedPopups[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowOwnedPopups(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "ShowOwnedPopups[null_zero]");
    // user32!ShowStartGlass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowStartGlass(FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "ShowStartGlass[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeShowStartGlass(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "ShowStartGlass[null_ptr_flag1]");
    // user32!SignalRedirectionStartComplete
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSignalRedirectionStartComplete(), 0x0ULL, false, 0x0U, "SignalRedirectionStartComplete[zero_arg_idempotent]");
    // user32!SkipPointerFrameMessages
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSkipPointerFrameMessages(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x5U, "SkipPointerFrameMessages[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSkipPointerFrameMessages(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "SkipPointerFrameMessages[alt_flags_invalid]");
    // user32!SuppressWindowDisplayChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSuppressWindowDisplayChange(bank.LiveWindow<HWND>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "SuppressWindowDisplayChange[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSuppressWindowDisplayChange(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x5U, "SuppressWindowDisplayChange[null_zero]");
    // user32!SwitchToThisWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwitchToThisWindow(bank.LiveWindow<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SwitchToThisWindow[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwitchToThisWindow(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x578U, "SwitchToThisWindow[null_zero]");
    // user32!TabbedTextOutA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTabbedTextOutA(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "TabbedTextOutA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTabbedTextOutA(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::int32_t*>(6U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "TabbedTextOutA[invalid_handle_scratch]");
    // user32!TabbedTextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTabbedTextOutW(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::int32_t*>(6U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "TabbedTextOutW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTabbedTextOutW(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "TabbedTextOutW[null_zero]");
    // user32!TrackMouseEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrackMouseEvent(bank.Scratch<TRACKMOUSEEVENT*>(0U)), 0x0ULL, false, 0x57U, "TrackMouseEvent[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTrackMouseEvent(FromBits<TRACKMOUSEEVENT*>(1ULL)), 0x0ULL, false, 0x3E6U, "TrackMouseEvent[arg0_one]");
    // user32!TranslateAccelerator
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAccelerator(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x0U, "TranslateAccelerator[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAccelerator(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "TranslateAccelerator[calib_inv_h_sized32]");
    // user32!TranslateAcceleratorA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAcceleratorA(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<MSG*>(2U, 64U)), 0x0ULL, false, 0x0U, "TranslateAcceleratorA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAcceleratorA(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<MSG*>(2U, 32U)), 0x0ULL, false, 0x0U, "TranslateAcceleratorA[calib_inv_h_sized32]");
    // user32!TranslateAcceleratorW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAcceleratorW(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<MSG*>(2U, 64U)), 0x0ULL, false, 0x0U, "TranslateAcceleratorW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateAcceleratorW(InvalidHwnd<HWND>(), InvalidHwnd<HACCEL>(), bank.SizedStruct<MSG*>(2U, 32U)), 0x0ULL, false, 0x0U, "TranslateAcceleratorW[calib_inv_h_sized32]");
    // user32!TranslateMDISysAccel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateMDISysAccel(InvalidHwnd<HWND>(), bank.SizedStruct<MSG*>(1U, 64U)), 0x0ULL, false, 0x0U, "TranslateMDISysAccel[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateMDISysAccel(InvalidHwnd<HWND>(), bank.SizedStruct<MSG*>(1U, 32U)), 0x0ULL, false, 0x0U, "TranslateMDISysAccel[calib_inv_h_sized32]");
    // user32!TranslateMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateMessage(bank.Scratch<const MSG*>(0U)), 0x0ULL, false, 0x0U, "TranslateMessage[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateMessage(bank.SizedStruct<const MSG*>(0U, 32U)), 0x0ULL, false, 0x0U, "TranslateMessage[calib_typed_sized32]");
    // user32!UndelegateInput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUndelegateInput(bank.LiveWindow<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "UndelegateInput[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUndelegateInput(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "UndelegateInput[null_zero]");
    // user32!UnhookWinEvent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnhookWinEvent(FromBits<HWINEVENTHOOK>(0ULL)), 0x0ULL, false, 0x6U, "UnhookWinEvent[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnhookWinEvent(InvalidHwnd<HWINEVENTHOOK>()), 0x0ULL, false, 0x6U, "UnhookWinEvent[calib_invalid_handle_zero]");
    // user32!UnloadKeyboardLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnloadKeyboardLayout(FromBits<HKL>(0ULL)), 0x0ULL, false, 0x0U, "UnloadKeyboardLayout[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnloadKeyboardLayout(InvalidHandle<HKL>()), 0x0ULL, false, 0x0U, "UnloadKeyboardLayout[calib_invalid_handle_zero]");
    // user32!UnlockWindowStation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnlockWindowStation(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x6U, "UnlockWindowStation[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnlockWindowStation(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x6U, "UnlockWindowStation[arg0_one]");
    // user32!UnpackDDElParam
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnpackDDElParam(FromBits<std::uint32_t>(1ULL), FromBits<std::intptr_t>(1ULL), bank.Scratch<std::uintptr_t*>(2U), bank.Scratch<std::uintptr_t*>(3U)), 0x1ULL, false, 0x0U, "UnpackDDElParam[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnpackDDElParam(FromBits<std::uint32_t>(0ULL), FromBits<std::intptr_t>(0ULL), bank.Scratch<std::uintptr_t*>(2U), bank.Scratch<std::uintptr_t*>(3U)), 0x1ULL, false, 0x0U, "UnpackDDElParam[invalid_handle_scratch]");
    // user32!UnregisterMessagePumpHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterMessagePumpHook(), 0x0ULL, false, 0x0U, "UnregisterMessagePumpHook[zero_arg_idempotent]");
    // user32!UnregisterPointerInputTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterPointerInputTarget(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "UnregisterPointerInputTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterPointerInputTarget(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "UnregisterPointerInputTarget[calib_invalid_handle_zero]");
    // user32!UnregisterPointerInputTargetEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterPointerInputTargetEx(FromBits<HWND>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "UnregisterPointerInputTargetEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterPointerInputTargetEx(InvalidHwnd<HWND>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "UnregisterPointerInputTargetEx[calib_invalid_handle_zero]");
    // user32!UnregisterSessionPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterSessionPort(), 0x0ULL, false, 0x5U, "UnregisterSessionPort[zero_arg_idempotent]");
    // user32!UnregisterTouchWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterTouchWindow(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x578U, "UnregisterTouchWindow[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterTouchWindow(InvalidHwnd<HWND>()), 0x0ULL, false, 0x578U, "UnregisterTouchWindow[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_User32, Group_29)
{
    RaiiBank bank;
    // user32!UnregisterUserApiHook
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnregisterUserApiHook(), 0x0ULL, false, 0x5U, "UnregisterUserApiHook[zero_arg_idempotent]");
    // user32!UpdateDefaultDesktopThumbnail
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateDefaultDesktopThumbnail(FromBits<HWND>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "UpdateDefaultDesktopThumbnail[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateDefaultDesktopThumbnail(InvalidHwnd<HWND>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(kScratchBytes), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x578U, "UpdateDefaultDesktopThumbnail[calib_inv_h_scratch]");
    // user32!UpdateLayeredWindow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateLayeredWindow(InvalidHwnd<HWND>(), InvalidHwnd<HDC>(), FromBits<POINT*>(0ULL), FromBits<SIZE*>(0ULL), InvalidHwnd<HDC>(), FromBits<POINT*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "UpdateLayeredWindow[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateLayeredWindow(InvalidHwnd<HWND>(), InvalidHwnd<HDC>(), bank.Scratch<POINT*>(2U), bank.OutLen<SIZE*>(3U, 0ULL), InvalidHwnd<HDC>(), bank.Scratch<POINT*>(5U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(7U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x578U, "UpdateLayeredWindow[calib_invalid_handle_scratch]");
    // user32!UpdateLayeredWindowIndirect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateLayeredWindowIndirect(FromBits<HWND>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "UpdateLayeredWindowIndirect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateLayeredWindowIndirect(InvalidHwnd<HWND>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x57U, "UpdateLayeredWindowIndirect[calib_invalid_handle_scratch]");
    // user32!UpdateWindowInputSinkHints
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateWindowInputSinkHints(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "UpdateWindowInputSinkHints[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateWindowInputSinkHints(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "UpdateWindowInputSinkHints[invalid_handle_scratch]");
    // user32!UserHandleGrantAccess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUserHandleGrantAccess(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "UserHandleGrantAccess[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUserHandleGrantAccess(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "UserHandleGrantAccess[calib_invalid_handle_scratch]");
    // user32!UserRealizePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUserRealizePalette(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "UserRealizePalette[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUserRealizePalette(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "UserRealizePalette[null_zero]");
    // user32!VRipOutput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVRipOutput(), 0x0ULL, false, 0x0U, "VRipOutput[zero_arg_idempotent]");
    // user32!VTagOutput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVTagOutput(), 0x0ULL, false, 0x0U, "VTagOutput[zero_arg_idempotent]");
    // user32!VkKeyScanA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanA(FromBits<char>(1ULL)), 0x241ULL, false, 0x0U, "VkKeyScanA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanA(FromBits<char>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFULL, false, 0x0U, "VkKeyScanA[alt_flags_invalid]");
    // user32!VkKeyScanExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanExA(FromBits<char>(1ULL), FromBits<HKL>(1ULL)), 0x241ULL, false, 0x0U, "VkKeyScanExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanExA(FromBits<char>(0xFFFFFFFFFFFFFFFFULL), FromBits<HKL>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFULL, false, 0x57U, "VkKeyScanExA[alt_flags_invalid]");
    // user32!VkKeyScanExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanExW(FromBits<wchar_t>(1ULL), FromBits<HKL>(1ULL)), 0x241ULL, false, 0x0U, "VkKeyScanExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanExW(FromBits<wchar_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<HKL>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFULL, false, 0x0U, "VkKeyScanExW[alt_flags_invalid]");
    // user32!VkKeyScanW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanW(FromBits<wchar_t>(1ULL)), 0x241ULL, false, 0x0U, "VkKeyScanW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeVkKeyScanW(FromBits<wchar_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFULL, false, 0x0U, "VkKeyScanW[alt_flags_invalid]");
    // user32!WCSToMBEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWCSToMBEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "WCSToMBEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWCSToMBEx(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "WCSToMBEx[invalid_handle_scratch]");
    // user32!WINNLSEnableIME
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSEnableIME(FromBits<HWND>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "WINNLSEnableIME[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSEnableIME(InvalidHwnd<HWND>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "WINNLSEnableIME[calib_invalid_handle_zero]");
    // user32!WINNLSGetEnableStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSGetEnableStatus(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "WINNLSGetEnableStatus[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSGetEnableStatus(InvalidHwnd<HWND>()), 0x0ULL, false, 0x0U, "WINNLSGetEnableStatus[calib_invalid_handle_zero]");
    // user32!WINNLSGetIMEHotkey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSGetIMEHotkey(bank.LiveWindow<HWND>()), 0x0ULL, false, 0x0U, "WINNLSGetIMEHotkey[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWINNLSGetIMEHotkey(FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "WINNLSGetIMEHotkey[null_zero]");
    // user32!wvsprintfA
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvsprintfA(bank.Scratch<char*>(0U), FromPtr<const char*>(kAlphaAnsi), bank.Scratch<char*>(2U)), 0x13ULL, false, 0x0U, "wvsprintfA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvsprintfA(bank.Scratch<char*>(0U), FromPtr<const char*>(kNonexistentAnsi), bank.Scratch<char*>(2U)), 0x21ULL, false, 0x0U, "wvsprintfA[opt_null_out]");
    // user32!wvsprintfW
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvsprintfW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<char*>(2U)), 0x13ULL, false, 0x0U, "wvsprintfW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokewvsprintfW(bank.Scratch<wchar_t*>(0U), FromPtr<const wchar_t*>(kNonexistentWide), bank.Scratch<char*>(2U)), 0x21ULL, false, 0x0U, "wvsprintfW[opt_null_out]");
}
