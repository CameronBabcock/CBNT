/// @file Func_Cap3_ComBase.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `combase.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/ComBaseExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::ComBase;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_ComBase, Group_01)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!Ordinal_1
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1(), 0x0ULL, false, 0x0U, "Ordinal_1[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1(), 0x0ULL, false, 0x0U, "Ordinal_1[zero_arg_idempotent]");
#endif
    // combase!Ordinal_63
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_63(FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x80004005ULL, false, 0x0U, "Ordinal_63[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_63(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x80004005ULL, false, 0x0U, "Ordinal_63[calib_typed_sized32]");
    // combase!Ordinal_64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_64(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_64[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_64(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_64[calib_typed_sized32]");
    // combase!Ordinal_65
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_65(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "Ordinal_65[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_65(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void*>(2U, 32U), bank.SizedStruct<void**>(3U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_65[calib_typed_sized32]");
    // combase!Ordinal_66
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_66(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_66[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_66(bank.SizedStruct<std::uint32_t*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_66[calib_typed_sized32]");
    // combase!Ordinal_67
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_67(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_67[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_67(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_67[calib_scalar_ch_a]");
    // combase!Ordinal_68
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_68(FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_68[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_68(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "Ordinal_68[alt_flags_invalid]");
    // combase!Ordinal_79
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_79(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_79[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_79(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<void**>(2U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_79[calib_typed_sized32]");
    // combase!Ordinal_80
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_80(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_80[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_80(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_80[null_zero]");
    // combase!Ordinal_81
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_81(bank.Scratch<void*>(0U)), 0x80070057ULL, false, 0x0U, "Ordinal_81[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_81(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_81[null_zero]");
    // combase!Ordinal_90
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_90(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_90[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_90(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_90[calib_typed_sized32]");
    // combase!Ordinal_97
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(), 0x0ULL, false, 0x0U, "Ordinal_97[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_97(), 0x0ULL, false, 0x0U, "Ordinal_97[zero_arg_idempotent]");
#endif
    // combase!Ordinal_100
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_100(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_100[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_100(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_100[alt_flags_invalid]");
    // combase!Ordinal_110
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_110(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_110[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_110(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_110[null_zero]");
    // combase!Ordinal_111
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_111(), 0x0ULL, false, 0x0U, "Ordinal_111[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_111(), 0x0ULL, false, 0x0U, "Ordinal_111[zero_arg_idempotent]");
#endif
    // combase!Ordinal_122
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_122(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_122[invalid_handle_scratch]");
    // combase!Ordinal_128
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_128[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_128(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_128[alt_flags_invalid]");
    // combase!Ordinal_130
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_130(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_130[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_130(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_130[alt_flags_invalid]");
    // combase!Ordinal_133
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_133(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "Ordinal_133[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_133(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "Ordinal_133[calib_scalar_ch_a]");
    // combase!Ordinal_135
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_135(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_135[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_135(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_135[invalid_handle_scratch]");
#endif
    // combase!Ordinal_137
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_137(), 0x0ULL, false, 0x0U, "Ordinal_137[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_137(), 0x0ULL, false, 0x0U, "Ordinal_137[zero_arg_idempotent]");
#endif
    // combase!Ordinal_138
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_138(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_138[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_138(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_138[calib_typed_sized32]");
    // combase!Ordinal_140
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_140(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "Ordinal_140[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_140(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_140[calib_typed_sized32]");
    // combase!Ordinal_142
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_142(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_142[alt_flags_1]");
#endif
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_142(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_142[alt_flags_invalid]");
#endif
    // combase!Ordinal_145
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(), 0x0ULL, false, 0x0U, "Ordinal_145[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_145(), 0x0ULL, false, 0x0U, "Ordinal_145[zero_arg_idempotent]");
#endif
}

TEST(Func_Cap3_ComBase, Group_02)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!Ordinal_146
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_146(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_146[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_146(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_146[null_zero]");
    // combase!Ordinal_147
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_147(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_147[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_147(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_147[alt_flags_invalid]");
    // combase!Ordinal_148
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_148(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(1ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "Ordinal_148[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_148(bank.Scratch<void*>(0U), FromBits<std::uint64_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "Ordinal_148[alt_flags_invalid]");
    // combase!Ordinal_149
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_149(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_149[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_149(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_149[alt_flags_invalid]");
    // combase!Ordinal_150
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_150(), 0x0ULL, false, 0x0U, "Ordinal_150[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_150(), 0x0ULL, false, 0x0U, "Ordinal_150[zero_arg_idempotent]");
#endif
    // combase!Ordinal_151
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_151(), 0x0ULL, false, 0x0U, "Ordinal_151[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_151(), 0x0ULL, false, 0x0U, "Ordinal_151[zero_arg_idempotent]");
#endif
    // combase!Ordinal_152
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_152(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_152[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_152(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_152[alt_flags_invalid]");
    // combase!Ordinal_153
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_153(FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80004002ULL, false, 0x0U, "Ordinal_153[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_153(FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(4U, 32U)), 0x80004002ULL, false, 0x0U, "Ordinal_153[calib_typed_sized32]");
    // combase!Ordinal_154
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_154(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "Ordinal_154[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_154(InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(5U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_154[calib_typed_sized32]");
    // combase!Ordinal_156
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_156(FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_156[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_156(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "Ordinal_156[alt_flags_invalid]");
    // combase!Ordinal_157
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_157(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_157[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_157(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_157[calib_typed_sized32]");
    // combase!Ordinal_159
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x57U, "Ordinal_159[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_159(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(4U)), 0x80070057ULL, false, 0x57U, "Ordinal_159[alt_flags_invalid]");
    // combase!Ordinal_160
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_160(bank.Scratch<void**>(0U)), { 0x80040154ULL, 0x80070057ULL }, "Ordinal_160[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_160(bank.SizedStruct<void**>(0U, 32U)), { 0x80040154ULL, 0x80070057ULL }, "Ordinal_160[calib_typed_sized32]");
    // combase!Ordinal_162
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_162(), 0x80010106ULL, false, 0x0U, "Ordinal_162[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_162(), 0x80010106ULL, false, 0x0U, "Ordinal_162[zero_arg_idempotent]");
#endif
    // combase!Ordinal_166
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_166(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_166[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_166(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_166[null_zero]");
#endif
    // combase!Ordinal_168
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_168(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_168[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_168(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_168[invalid_handle_scratch]");
#endif
    // combase!Ordinal_169
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_169(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<wchar_t*>(3U), bank.Scratch<wchar_t*>(4U)), 0x80070057ULL, false, 0x0U, "Ordinal_169[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_169(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_169[null_zero]");
    // combase!Ordinal_170
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_170(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U)), 0x80070057ULL, false, 0x0U, "Ordinal_170[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_170(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "Ordinal_170[null_zero]");
    // combase!Ordinal_172
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_172(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), 0x80010111ULL, false, 0x0U, "Ordinal_172[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_172(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U)), 0x80010111ULL, false, 0x0U, "Ordinal_172[invalid_handle_scratch]");
    // combase!Ordinal_173
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_173(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_173[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_173(bank.SizedStruct<std::uint32_t*>(0U, 32U), bank.SizedStruct<std::uint64_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_173[calib_typed_sized32]");
    // combase!Ordinal_174
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_174(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U)), 0x80010111ULL, false, 0x0U, "Ordinal_174[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_174(FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(1U)), 0x80010111ULL, false, 0x0U, "Ordinal_174[invalid_handle_scratch]");
    // combase!Ordinal_175
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_175(bank.Scratch<std::uint32_t*>(0U), bank.SizedStruct<std::uint64_t*>(1U, 256U)), 0x0ULL, false, 0x0U, "Ordinal_175[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_175(bank.SizedStruct<std::uint32_t*>(0U, 32U), bank.SizedStruct<std::uint64_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_175[calib_typed_sized32]");
    // combase!Ordinal_176
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_176(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_176[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_176(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "Ordinal_176[alt_flags_invalid]");
    // combase!Ordinal_178
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_178(), 0x0ULL, false, 0x0U, "Ordinal_178[zero_arg_idempotent]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_178(), 0x0ULL, false, 0x0U, "Ordinal_178[zero_arg_idempotent]");
#endif
    // combase!Ordinal_179
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_179(FromBits<std::int32_t>(1ULL)), 0x800401F1ULL, false, 0x0U, "Ordinal_179[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_179(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x800401F1ULL, false, 0x0U, "Ordinal_179[alt_flags_invalid]");
}

TEST(Func_Cap3_ComBase, Group_03)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!Ordinal_180
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_180(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "Ordinal_180[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_180(bank.SizedStruct<void*>(0U, 32U)), 0x0ULL, false, 0x0U, "Ordinal_180[calib_typed_sized32]");
    // combase!Ordinal_181
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_181(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "Ordinal_181[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_181(bank.SizedStruct<void*>(0U, 32U)), 0x1ULL, false, 0x0U, "Ordinal_181[calib_typed_sized32]");
    // combase!Ordinal_184
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_184(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_184[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_184(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_184[invalid_handle_scratch]");
#endif
    // combase!Ordinal_185
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_185(bank.SizedStruct<std::uint8_t*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "Ordinal_185[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_185(bank.SizedStruct<std::uint8_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x10ULL, false, 0x6U, "Ordinal_185[calib_typed_sized32]");
    // combase!Ordinal_186
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_186(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_186[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_186(FromBits<std::uint8_t*>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_186[arg0_one]");
    // combase!Ordinal_188
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_188(FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "Ordinal_188[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_188(FromBits<std::uint8_t*>(1ULL), FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "Ordinal_188[arg0_one]");
    // combase!Ordinal_189
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_189(bank.Scratch<std::uint8_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "Ordinal_189[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_189(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_189[null_zero]");
    // combase!Ordinal_190
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_190(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_190[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_190(FromBits<std::uint8_t*>(1ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_190[arg0_one]");
    // combase!Ordinal_192
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_192(bank.Scratch<std::uint8_t*>(0U), bank.Scratch<void*>(1U)), 0x1ULL, false, 0x0U, "Ordinal_192[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_192(FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "Ordinal_192[null_zero]");
    // combase!Ordinal_193
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_193(bank.SizedStruct<std::uint8_t*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "Ordinal_193[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_193(bank.SizedStruct<std::uint8_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x10ULL, false, 0x6U, "Ordinal_193[calib_typed_sized32]");
    // combase!Ordinal_194
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_194(FromBits<std::uint8_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_194[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_194(FromBits<std::uint8_t*>(1ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_194[arg0_one]");
    // combase!Ordinal_196
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_196(FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "Ordinal_196[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_196(FromBits<std::uint8_t*>(1ULL), FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "Ordinal_196[arg0_one]");
    // combase!Ordinal_197
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_197(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), 0x10ULL, false, 0x0U, "Ordinal_197[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_197(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_197[null_zero]");
    // combase!Ordinal_198
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_198(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_198[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_198(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_198[null_zero]");
#endif
    // combase!Ordinal_200
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_200(FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_200[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_200(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_200[invalid_handle_scratch]");
    // combase!Ordinal_201
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_201(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x8ULL, false, 0x0U, "Ordinal_201[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_201(bank.SizedStruct<std::uint32_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0xCULL, false, 0x0U, "Ordinal_201[calib_typed_sized32]");
    // combase!Ordinal_202
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_202(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_202[null_zero]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_202(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_202[null_zero]");
#endif
    // combase!Ordinal_204
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_204(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "Ordinal_204[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_204(FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_204[null_zero]");
    // combase!Ordinal_221
#if defined(_M_X64)
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_221(bank.Scratch<std::uint32_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), { 0x10ULL, 0x8001011EULL }, "Ordinal_221[calib_typed_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeOrdinal_221(bank.SizedStruct<std::uint32_t*>(0U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), { 0x18ULL, 0x8001011EULL }, "Ordinal_221[calib_typed_sized32]");
#endif
    // combase!Ordinal_226
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_226(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x36B7U, "Ordinal_226[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_226(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x1ULL, false, 0x0U, "Ordinal_226[invalid_handle_scratch]");
    // combase!Ordinal_227
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_227(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void**>(5U)), 0x80070057ULL, false, 0x0U, "Ordinal_227[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_227(bank.Scratch<wchar_t*>(0U), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), bank.SizedStruct<void*>(4U, 32U), bank.SizedStruct<void**>(5U, 32U)), 0x80070057ULL, false, 0x0U, "Ordinal_227[calib_typed_sized32]");
    // combase!CLSIDFromProgID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromProgID(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgID[null_zero]");
    // combase!CLSIDFromProgIDEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromProgIDEx(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CLSIDFromProgIDEx[null_zero]");
    // combase!CLSIDFromString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromString(FromPtr<const wchar_t*>(kEmptyWide), InvalidGuidPtr<GUID*>()), 0x800401F3ULL, false, 0x0U, "CLSIDFromString[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCLSIDFromString(FromBits<const wchar_t*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CLSIDFromString[calib_null_zero]");
    // combase!CStdAsyncStubBuffer_AddRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdAsyncStubBuffer_AddRef[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdAsyncStubBuffer_AddRef[invalid_handle_scratch]");
#endif
}

TEST(Func_Cap3_ComBase, Group_04)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!CStdAsyncStubBuffer_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdAsyncStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdAsyncStubBuffer_QueryInterface[invalid_handle_scratch]");
    // combase!CStdStubBuffer2_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer2_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer2_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer2_QueryInterface[invalid_handle_scratch]");
    // combase!CStdStubBuffer_AddRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdStubBuffer_AddRef[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_AddRef(bank.Scratch<void*>(0U)), 0x1ULL, false, 0x0U, "CStdStubBuffer_AddRef[invalid_handle_scratch]");
#endif
    // combase!CStdStubBuffer_DebugServerQueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerQueryInterface(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x800401FDULL, false, 0x0U, "CStdStubBuffer_DebugServerQueryInterface[invalid_handle_scratch]");
#if defined(_M_IX86)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerQueryInterface(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x800401FDULL, false, 0x0U, "CStdStubBuffer_DebugServerQueryInterface[invalid_handle_scratch]");
#endif
    // combase!CStdStubBuffer_DebugServerRelease
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_DebugServerRelease(FromBits<void*>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "CStdStubBuffer_DebugServerRelease[null_first_out_scratch]");
    // combase!CStdStubBuffer_QueryInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCStdStubBuffer_QueryInterface(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "CStdStubBuffer_QueryInterface[invalid_handle_scratch]");
    // combase!CoAddComDependencyOnPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAddComDependencyOnPackage(FromBits<const wchar_t*>(0ULL)), 0x80004001ULL, false, 0x0U, "CoAddComDependencyOnPackage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoAddComDependencyOnPackage(FromPtr<const wchar_t*>(kAlphaWide)), 0x80004001ULL, false, 0x0U, "CoAddComDependencyOnPackage[calib_typed_alpha_cap256]");
    // combase!CoCancelCall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCancelCall(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7')), FromBits<std::uint32_t>(2ULL)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCancelCall(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(1ULL)), 0x8001011EULL, false, 0x0U, "CoCancelCall[calib_scalar_ch_a]");
    // combase!CoCopyProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCopyProxy(bank.Scratch<void*>(0U), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCopyProxy(FromBits<void*>(1ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCopyProxy[arg0_one]");
    // combase!CoCreateErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateErrorInfo(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCreateErrorInfo[calib_null_zero]");
    // combase!CoCreateInstance
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstance(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void*>(4U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstance(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void*>(4U)), 0x80040154ULL, false, 0x36B7U, "CoCreateInstance[invalid_handle_scratch]");
    // combase!CoCreateInstanceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceEx(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceEx(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidHandle<std::uint32_t>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceEx[sized_scratch_buf]");
    // combase!CoCreateInstanceExFromPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceExFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceExFromPackage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceExFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceExFromPackage[invalid_handle_scratch]");
    // combase!CoCreateInstanceFromApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromApp(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromApp(InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(1U), InvalidHandle<std::uint32_t>(), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U)), 0x80070057ULL, false, 0x0U, "CoCreateInstanceFromApp[sized_scratch_buf]");
    // combase!CoCreateInstanceFromPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), bank.Scratch<void**>(5U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceFromPackage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoCreateInstanceFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<void**>(5U)), 0x80004001ULL, false, 0x0U, "CoCreateInstanceFromPackage[invalid_handle_scratch]");
    // combase!CoDecodeProxy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDecodeProxy(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDecodeProxy(FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x80070057ULL, false, 0x0U, "CoDecodeProxy[calib_typed_sized32]");
    // combase!CoDisconnectContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectContext(FromBits<std::uint32_t>(0ULL)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoDisconnectContext(FromBits<std::uint32_t>(1ULL)), 0x80004021ULL, false, 0x0U, "CoDisconnectContext[null_ptr_flag1]");
    // combase!CoFileTimeNow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeNow(FromBits<FILETIME*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoFileTimeNow[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFileTimeNow(bank.Scratch<FILETIME*>(0U)), 0x0ULL, false, 0x0U, "CoFileTimeNow[calib_typed_scratch]");
    // combase!CoFreeUnusedLibraries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFreeUnusedLibraries(), 0x0ULL, false, 0x0U, "CoFreeUnusedLibraries[zero_arg_idempotent]");
    // combase!CoFreeUnusedLibrariesEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFreeUnusedLibrariesEx(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CoFreeUnusedLibrariesEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoFreeUnusedLibrariesEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "CoFreeUnusedLibrariesEx[null_ptr_flag1]");
    // combase!CoGetApartmentType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetApartmentType(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "CoGetApartmentType[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetApartmentType(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetApartmentType[null_zero]");
    // combase!CoGetCallContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallContext(InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetCallContext[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallContext(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U)), 0x80010117ULL, false, 0x7EU, "CoGetCallContext[invalid_handle_scratch]");
    // combase!CoGetCallState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallState(FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallState(FromBits<std::uint32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "CoGetCallState[calib_typed_sized32]");
    // combase!CoGetCallerTID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallerTID(FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetCallerTID[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCallerTID(bank.Scratch<std::uint32_t*>(0U)), 0x0ULL, false, 0x0U, "CoGetCallerTID[calib_typed_scratch]");
    // combase!CoGetCancelObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCancelObject(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(2U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCancelObject(FromBits<std::uint32_t>(0ULL), InvalidGuidPtr<const GUID*>(), bank.SizedStruct<void**>(2U, 32U)), 0x8001011EULL, false, 0x0U, "CoGetCancelObject[calib_typed_sized32]");
}

TEST(Func_Cap3_ComBase, Group_05)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!CoGetClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObject(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), InvalidGuidPtr<const GUID*>(), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetClassObject[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObject(InvalidGuidPtr<const GUID*>(), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(4U)), 0x80040154ULL, false, 0x36B7U, "CoGetClassObject[alt_flags_1]");
    // combase!CoGetClassObjectFromPackage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObjectFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void**>(4U)), 0x80004001ULL, false, 0x0U, "CoGetClassObjectFromPackage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassObjectFromPackage(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void**>(4U)), 0x80004001ULL, false, 0x0U, "CoGetClassObjectFromPackage[invalid_handle_scratch]");
    // combase!CoGetClassVersion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassVersion(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetClassVersion(bank.SizedStruct<void*>(0U, 256U), bank.SizedStruct<std::uint32_t*>(1U, 256U), bank.SizedStruct<std::uint32_t*>(2U, 256U)), 0x80070057ULL, false, 0x0U, "CoGetClassVersion[calib_typed_scratch]");
    // combase!CoGetCurrentLogicalThreadId
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetCurrentLogicalThreadId(FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetCurrentLogicalThreadId[calib_null_zero]");
    // combase!CoGetInstanceFromFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInstanceFromFile(FromBits<void*>(0ULL), InvalidGuidPtr<GUID*>(), FromBits<void*>(0ULL), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetInstanceFromFile(bank.Scratch<void*>(0U), InvalidGuidPtr<GUID*>(), bank.Scratch<void*>(2U), InvalidHandle<std::uint32_t>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U)), 0x80070057ULL, false, 0x0U, "CoGetInstanceFromFile[invalid_handle_scratch]");
    // combase!CoGetMalloc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMalloc(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetMalloc(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x80070057ULL, false, 0x0U, "CoGetMalloc[invalid_handle_scratch]");
    // combase!CoGetObjectContext
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCoGetObjectContext(InvalidGuidPtr<const GUID*>(), bank.Scratch<void**>(1U)), { 0x80004002ULL, 0x80070057ULL }, "CoGetObjectContext[invalid_handle_scratch]");
    // combase!CoGetPSClsid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetPSClsid(FromBits<const GUID*>(0ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetPSClsid(FromBits<const GUID*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetPSClsid[arg0_one]");
    // combase!CoGetProcessIdentifier
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetProcessIdentifier(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "CoGetProcessIdentifier[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetProcessIdentifier(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetProcessIdentifier[null_zero]");
    // combase!CoGetStdMarshalEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetStdMarshalEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetStdMarshalEx(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x80070057ULL, false, 0x0U, "CoGetStdMarshalEx[calib_typed_scratch]");
    // combase!CoGetSystemSecurityPermissions
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetSystemSecurityPermissions(FromBits<std::int32_t>(0ULL), FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetSystemSecurityPermissions[null_zero]");
    // combase!CoGetTreatAsClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetTreatAsClass(FromBits<const GUID*>(1ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoGetTreatAsClass(FromBits<const GUID*>(2ULL), FromBits<GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoGetTreatAsClass[arg0_two]");
    // combase!CoImpersonateClient
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoImpersonateClient(), 0x80010117ULL, false, 0x0U, "CoImpersonateClient[zero_arg_idempotent]");
    // combase!CoInitializeSecurity
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInitializeSecurity(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInitializeSecurity(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInitializeSecurity[null_ptr_flag1]");
    // combase!CoInvalidateRemoteMachineBindings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInvalidateRemoteMachineBindings(FromBits<wchar_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoInvalidateRemoteMachineBindings(bank.Scratch<wchar_t*>(0U)), 0x80013ULL, false, 0x0U, "CoInvalidateRemoteMachineBindings[calib_typed_scratch]");
    // combase!CoIsHandlerConnected
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsHandlerConnected(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CoIsHandlerConnected[calib_null_zero]");
    // combase!CoIsOle1Class
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsOle1Class(FromBits<const GUID*>(0ULL)), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoIsOle1Class(InvalidGuidPtr<const GUID*>()), 0x0ULL, false, 0x0U, "CoIsOle1Class[calib_scratch_zero_len]");
    // combase!CoMarshalHresult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalHresult(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalHresult[null_zero]");
    // combase!CoMarshalInterThreadInterfaceInStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalInterThreadInterfaceInStream(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalInterThreadInterfaceInStream[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoMarshalInterThreadInterfaceInStream(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoMarshalInterThreadInterfaceInStream[null_zero]");
    // combase!CoPopServiceDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPopServiceDomain(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CoPopServiceDomain[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPopServiceDomain(bank.Scratch<void**>(0U)), 0x8004E004ULL, false, 0x0U, "CoPopServiceDomain[calib_typed_scratch]");
    // combase!CoPushServiceDomain
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoPushServiceDomain(FromBits<std::uintptr_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoPushServiceDomain[calib_typed_scratch]");
    // combase!CoQueryClientBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryClientBlanket(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<wchar_t**>(2U), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t*>(0ULL)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryClientBlanket(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<wchar_t**>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U)), 0x80010117ULL, false, 0x0U, "CoQueryClientBlanket[invalid_handle_scratch]");
    // combase!CoQueryProxyBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoQueryProxyBlanket(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t**>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoQueryProxyBlanket[calib_null_zero]");
    // combase!CoReactivateObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReactivateObject(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReactivateObject(FromBits<void*>(2ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReactivateObject[arg0_two]");
    // combase!CoRegisterActivationFilter
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterActivationFilter(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterActivationFilter[null_zero]");
}

TEST(Func_Cap3_ComBase, Group_06)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!CoRegisterClassObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterClassObject(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterClassObject(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterClassObject[null_ptr_flag1]");
    // combase!CoRegisterConsoleHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterConsoleHandles(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterConsoleHandles[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterConsoleHandles(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0x80070057ULL, false, 0x0U, "CoRegisterConsoleHandles[null_first_out_flag1]");
    // combase!CoRegisterDeviceCatalog
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterDeviceCatalog(FromBits<const wchar_t*>(0ULL), bank.Scratch<void*>(1U)), 0x80070002ULL, false, 0x0U, "CoRegisterDeviceCatalog[null_first_out_scratch]");
    // combase!CoRegisterInitializeSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterInitializeSpy(FromBits<void*>(0ULL), FromBits<ULARGE_INTEGER*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterInitializeSpy(FromBits<void*>(0ULL), bank.Scratch<ULARGE_INTEGER*>(1U)), 0x80070057ULL, false, 0x0U, "CoRegisterInitializeSpy[null_first_out_scratch]");
    // combase!CoRegisterMallocSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterMallocSpy(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterMallocSpy[null_zero]");
    // combase!CoRegisterPSClsid
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterPSClsid(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x3F0U, "CoRegisterPSClsid[null_zero]");
    // combase!CoRegisterRacActivationToken
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterRacActivationToken(FromBits<void*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterRacActivationToken[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterRacActivationToken(FromBits<void*>(0ULL), bank.Scratch<std::uint64_t*>(1U)), 0x80070057ULL, false, 0x0U, "CoRegisterRacActivationToken[null_first_out_scratch]");
    // combase!CoRegisterSurrogate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRegisterSurrogate(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRegisterSurrogate[null_zero]");
    // combase!CoReleaseMarshalData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoReleaseMarshalData(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoReleaseMarshalData[calib_null_zero]");
    // combase!CoResumeClassObjects
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeCoResumeClassObjects(), { 0x0ULL, 0x800706C6ULL }, "CoResumeClassObjects[calib_zero_arg_v2]");
    // combase!CoRetireServer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRetireServer(bank.Scratch<void*>(0U)), 0x80070057ULL, false, 0x0U, "CoRetireServer[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRetireServer(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoRetireServer[null_zero]");
    // combase!CoRevertToSelf
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRevertToSelf(), 0x80010117ULL, false, 0x0U, "CoRevertToSelf[zero_arg_idempotent]");
    // combase!CoRevokeMallocSpy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoRevokeMallocSpy(), 0x800401FBULL, false, 0x0U, "CoRevokeMallocSpy[zero_arg_idempotent]");
    // combase!CoSetCancelObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSetCancelObject(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CoSetCancelObject[calib_null_zero]");
    // combase!CoSetProxyBlanket
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSetProxyBlanket(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "CoSetProxyBlanket[calib_null_zero]");
    // combase!CoSuspendClassObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoSuspendClassObjects(), 0x0ULL, false, 0x0U, "CoSuspendClassObjects[zero_arg_idempotent]");
    // combase!CoTestCancel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTestCancel(), 0x80010117ULL, false, 0x7EU, "CoTestCancel[zero_arg_idempotent]");
    // combase!CoTreatAsClass
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTreatAsClass(FromBits<const GUID*>(1ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoTreatAsClass(FromBits<const GUID*>(0ULL), FromBits<const GUID*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoTreatAsClass[calib_null_zero]");
    // combase!CoUnloadingWOW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnloadingWOW(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnloadingWOW(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "CoUnloadingWOW[calib_scalar_ch_a]");
    // combase!CoUnmarshalHresult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalHresult(bank.Scratch<void*>(0U), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoUnmarshalHresult(FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoUnmarshalHresult[null_zero]");
    // combase!CoVrfGetThreadState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoVrfGetThreadState(bank.Scratch<std::uint64_t*>(0U)), 0x0ULL, false, 0x0U, "CoVrfGetThreadState[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoVrfGetThreadState(FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoVrfGetThreadState[null_zero]");
    // combase!CoWaitForMultipleHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleHandles(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleHandles(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<HANDLE*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleHandles[null_ptr_flag1]");
    // combase!CoWaitForMultipleObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleObjects(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<const HANDLE*>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCoWaitForMultipleObjects(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const HANDLE*>(0ULL), bank.Scratch<std::uint32_t*>(4U)), 0x80070057ULL, false, 0x0U, "CoWaitForMultipleObjects[null_first_out_scratch]");
    // combase!CreateErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateErrorInfo(FromBits<void**>(0ULL)), 0x80070057ULL, false, 0x0U, "CreateErrorInfo[null_zero]");
    // combase!DcomChannelSetHResult
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDcomChannelSetHResult(FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "DcomChannelSetHResult[calib_null_zero]");
}

TEST(Func_Cap3_ComBase, Group_07)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!DllGetActivationFactory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDllGetActivationFactory(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "DllGetActivationFactory[invalid_handle_scratch]");
    // combase!EnableHookObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableHookObject(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnableHookObject(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t*>(0ULL)), 0x8000FFFFULL, false, 0x0U, "EnableHookObject[null_ptr_flag1]");
    // combase!FreePropVariantArray
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreePropVariantArray(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "FreePropVariantArray[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreePropVariantArray(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "FreePropVariantArray[null_ptr_flag1]");
    // combase!FreePropVariantArrayWorker
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreePropVariantArrayWorker(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "FreePropVariantArrayWorker[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFreePropVariantArrayWorker(FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "FreePropVariantArrayWorker[null_ptr_flag1]");
    // combase!GetCatalogHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCatalogHelper(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x80004002ULL, false, 0x0U, "GetCatalogHelper[invalid_handle_scratch]");
    // combase!GetHGlobalFromStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHGlobalFromStream(FromBits<void*>(1ULL), FromBits<HGLOBAL*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetHGlobalFromStream[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHGlobalFromStream(FromBits<void*>(0ULL), FromBits<HGLOBAL*>(0ULL)), 0x80070057ULL, false, 0x0U, "GetHGlobalFromStream[calib_null_zero]");
    // combase!GetHookInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHookInterface(FromBits<void**>(0ULL)), 0x80004002ULL, false, 0x0U, "GetHookInterface[null_zero]");
    // combase!HkOleRegisterObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHkOleRegisterObject(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeHkOleRegisterObject(FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x80004002ULL, false, 0x0U, "HkOleRegisterObject[null_ptr_flag1]");
    // combase!InternalCCGetClassInformationForDde
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCCGetClassInformationForDde(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "InternalCCGetClassInformationForDde[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCCGetClassInformationForDde(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "InternalCCGetClassInformationForDde[invalid_handle_scratch]");
    // combase!InternalCMLSendReceive
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCMLSendReceive(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x80004021ULL, false, 0x0U, "InternalCMLSendReceive[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCMLSendReceive(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<std::uint32_t*>(2U), bank.Scratch<void*>(3U)), 0x80004021ULL, false, 0x0U, "InternalCMLSendReceive[invalid_handle_scratch]");
    // combase!InternalCStdIdentityGetIProxyManager
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCStdIdentityGetIProxyManager(FromBits<void*>(1ULL)), 0x1ULL, false, 0x0U, "InternalCStdIdentityGetIProxyManager[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCStdIdentityGetIProxyManager(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "InternalCStdIdentityGetIProxyManager[calib_null_zero]");
    // combase!InternalCStdIdentityUpdateFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCStdIdentityUpdateFlags(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "InternalCStdIdentityUpdateFlags[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCStdIdentityUpdateFlags(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "InternalCStdIdentityUpdateFlags[alt_flags_invalid]");
    // combase!InternalCallerIsAppContainer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCallerIsAppContainer(bank.Scratch<std::int32_t*>(0U)), 0x80010117ULL, false, 0x0U, "InternalCallerIsAppContainer[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCallerIsAppContainer(FromBits<std::int32_t*>(1ULL)), 0x80010117ULL, false, 0x0U, "InternalCallerIsAppContainer[arg0_one]");
    // combase!InternalCanMakeOutCall
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCanMakeOutCall(FromBits<std::int32_t>(1ULL)), 0x80004021ULL, false, 0x0U, "InternalCanMakeOutCall[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCanMakeOutCall(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x80004021ULL, false, 0x0U, "InternalCanMakeOutCall[alt_flags_invalid]");
    // combase!InternalCanMakeOutCall2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCanMakeOutCall2(FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "InternalCanMakeOutCall2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCanMakeOutCall2(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "InternalCanMakeOutCall2[alt_flags_invalid]");
    // combase!InternalCoIsSurrogateProcess
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCoIsSurrogateProcess(), 0x0ULL, false, 0x0U, "InternalCoIsSurrogateProcess[zero_arg_idempotent]");
    // combase!InternalCoUnregisterDisconnectCallback
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCoUnregisterDisconnectCallback(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "InternalCoUnregisterDisconnectCallback[null_zero]");
    // combase!InternalCompleteObjRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCompleteObjRef(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<std::int32_t*>(3U)), 0x80004021ULL, false, 0x0U, "InternalCompleteObjRef[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCompleteObjRef(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x80004021ULL, false, 0x0U, "InternalCompleteObjRef[invalid_handle_scratch]");
    // combase!InternalCreateIdentityHandler
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalCreateIdentityHandler(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void**>(2U)), 0x80004002ULL, false, 0x0U, "InternalCreateIdentityHandler[invalid_handle_scratch]");
    // combase!InternalFillLocalOXIDInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalFillLocalOXIDInfo(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U)), 0x80004021ULL, false, 0x0U, "InternalFillLocalOXIDInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalFillLocalOXIDInfo(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U)), 0x80004021ULL, false, 0x0U, "InternalFillLocalOXIDInfo[invalid_handle_scratch]");
    // combase!InternalFreeObjRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalFreeObjRef(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "InternalFreeObjRef[calib_null_zero]");
    // combase!InternalGetWindowPropInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowPropInterface(InvalidHwnd<void*>(), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80004021ULL, false, 0x0U, "InternalGetWindowPropInterface[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowPropInterface(InvalidHandle<void*>(), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x80004021ULL, false, 0x0U, "InternalGetWindowPropInterface[calib_invalid_handle_scratch]");
    // combase!InternalGetWindowPropInterface2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowPropInterface2(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const void*>(3U, 256U), bank.Scratch<void**>(4U), bank.Scratch<std::int32_t*>(5U)), 0x80070057ULL, false, 0x0U, "InternalGetWindowPropInterface2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalGetWindowPropInterface2(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<void**>(4U), bank.Scratch<std::int32_t*>(5U)), 0x80070057ULL, false, 0x0U, "InternalGetWindowPropInterface2[invalid_handle_scratch]");
    // combase!InternalIrotEnumRunning
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotEnumRunning(bank.Scratch<void**>(0U)), 0x80004001ULL, false, 0x0U, "InternalIrotEnumRunning[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotEnumRunning(FromBits<void**>(0ULL)), 0x80004001ULL, false, 0x0U, "InternalIrotEnumRunning[null_zero]");
    // combase!InternalIrotEnumRunning2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotEnumRunning2(FromBits<void**>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80080003ULL, false, 0x0U, "InternalIrotEnumRunning2[null_zero]");
}

TEST(Func_Cap3_ComBase, Group_08)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!InternalIrotGetObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject[invalid_handle_scratch]");
    // combase!InternalIrotGetObject2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject2(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U), FromBits<std::int32_t>(1ULL)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject2(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U), FromBits<std::int32_t>(0ULL)), 0x80004001ULL, false, 0x0U, "InternalIrotGetObject2[invalid_handle_scratch]");
    // combase!InternalIrotGetObject3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject3(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::int32_t>(1ULL)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetObject3[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetObject3(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U), bank.Scratch<std::int32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::int32_t>(0ULL)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetObject3[invalid_handle_scratch]");
    // combase!InternalIrotGetTimeOfLastChange
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetTimeOfLastChange(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x80004001ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetTimeOfLastChange(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x80004001ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange[arg0_one]");
    // combase!InternalIrotGetTimeOfLastChange2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetTimeOfLastChange2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotGetTimeOfLastChange2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x800401E3ULL, false, 0x0U, "InternalIrotGetTimeOfLastChange2[invalid_handle_scratch]");
    // combase!InternalIrotIsRunning
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotIsRunning(bank.Scratch<void*>(0U)), 0x80004001ULL, false, 0x0U, "InternalIrotIsRunning[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotIsRunning(FromBits<void*>(1ULL)), 0x80004001ULL, false, 0x0U, "InternalIrotIsRunning[arg0_one]");
    // combase!InternalIrotIsRunning2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotIsRunning2(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "InternalIrotIsRunning2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotIsRunning2(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "InternalIrotIsRunning2[invalid_handle_scratch]");
    // combase!InternalIrotNoteChangeTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotNoteChangeTime(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const void*>(1U, 256U)), 0x80070057ULL, false, 0x0U, "InternalIrotNoteChangeTime[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotNoteChangeTime(bank.Scratch<const void*>(0U), bank.Scratch<const void*>(1U)), 0x80070057ULL, false, 0x0U, "InternalIrotNoteChangeTime[invalid_handle_scratch]");
    // combase!InternalIrotRegister
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotRegister(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x80080003ULL, false, 0x0U, "InternalIrotRegister[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotRegister(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x80080003ULL, false, 0x0U, "InternalIrotRegister[null_ptr_flag1]");
    // combase!InternalIrotRevoke
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotRevoke(FromBits<void*>(0ULL), FromBits<void**>(0ULL), FromBits<void**>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80080003ULL, false, 0x0U, "InternalIrotRevoke[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalIrotRevoke(FromBits<void*>(0ULL), bank.Scratch<void**>(1U), bank.Scratch<void**>(2U), bank.Scratch<std::int32_t*>(3U)), 0x80080003ULL, false, 0x0U, "InternalIrotRevoke[null_first_out_scratch]");
    // combase!InternalMarshalObjRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalMarshalObjRef(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x80004021ULL, false, 0x0U, "InternalMarshalObjRef[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalMarshalObjRef(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x80004021ULL, false, 0x0U, "InternalMarshalObjRef[invalid_handle_scratch]");
    // combase!InternalOle1ClassFromCLSID2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalOle1ClassFromCLSID2(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "InternalOle1ClassFromCLSID2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalOle1ClassFromCLSID2(bank.Scratch<void*>(0U), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "InternalOle1ClassFromCLSID2[invalid_handle_scratch]");
    // combase!InternalRegOpenClassKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRegOpenClassKey(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void**>(2U)), 0x80040154ULL, false, 0x0U, "InternalRegOpenClassKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRegOpenClassKey(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<void**>(2U)), 0x80040154ULL, false, 0x0U, "InternalRegOpenClassKey[alt_flags_invalid]");
    // combase!InternalRegisterWindowPropInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRegisterWindowPropInterface(InvalidHwnd<void*>(), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80004021ULL, false, 0x0U, "InternalRegisterWindowPropInterface[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRegisterWindowPropInterface(InvalidHandle<void*>(), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint64_t*>(4U)), 0x80004021ULL, false, 0x0U, "InternalRegisterWindowPropInterface[calib_invalid_handle_scratch]");
    // combase!InternalReleaseMarshalObjRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalReleaseMarshalObjRef(FromBits<void*>(0ULL)), 0x80004021ULL, false, 0x0U, "InternalReleaseMarshalObjRef[calib_null_zero]");
    // combase!InternalRevokeWindowPropInterface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRevokeWindowPropInterface(InvalidHwnd<void*>(), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<void*>(), bank.SizedStruct<std::uint32_t*>(3U, 64U), bank.SizedStruct<std::uint32_t*>(4U, 64U)), 0x80070057ULL, false, 0x0U, "InternalRevokeWindowPropInterface[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalRevokeWindowPropInterface(InvalidHwnd<void*>(), FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), InvalidGuidPtr<void*>(), bank.SizedStruct<std::uint32_t*>(3U, 32U), bank.SizedStruct<std::uint32_t*>(4U, 32U)), 0x80070057ULL, false, 0x0U, "InternalRevokeWindowPropInterface[calib_inv_h_sized32]");
    // combase!InternalStubInvoke
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalStubInvoke(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t*>(0ULL)), 0x80004021ULL, false, 0x0U, "InternalStubInvoke[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalStubInvoke(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<std::uint32_t*>(5U)), 0x80004021ULL, false, 0x0U, "InternalStubInvoke[invalid_handle_scratch]");
    // combase!InternalUnmarshalObjRef
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalUnmarshalObjRef(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U), FromBits<std::int32_t>(1ULL)), 0x80004021ULL, false, 0x0U, "InternalUnmarshalObjRef[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalUnmarshalObjRef(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U), FromBits<std::int32_t>(0ULL)), 0x80004021ULL, false, 0x0U, "InternalUnmarshalObjRef[invalid_handle_scratch]");
    // combase!IsErrorPropagationEnabled
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsErrorPropagationEnabled(), 0x0ULL, false, 0x0U, "IsErrorPropagationEnabled[zero_arg_idempotent]");
    // combase!PropVariantCopy
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropVariantCopy(FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x80070057ULL, false, 0x0U, "PropVariantCopy[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePropVariantCopy(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "PropVariantCopy[calib_typed_scratch]");
    // combase!ReleaseFuncDescs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseFuncDescs(FromBits<std::uint16_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "ReleaseFuncDescs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeReleaseFuncDescs(FromBits<std::uint16_t>(0ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ReleaseFuncDescs[null_first_out_flag1]");
    // combase!RoCaptureErrorContext
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoCaptureErrorContext(FromBits<std::uint32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "RoCaptureErrorContext[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoCaptureErrorContext(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x80070057ULL, false, 0x0U, "RoCaptureErrorContext[calib_scalar_ch_7]");
    // combase!RoFreeParameterizedTypeExtra
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoFreeParameterizedTypeExtra(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RoFreeParameterizedTypeExtra[calib_null_zero]");
    // combase!RoGetActivatableClassRegistration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetActivatableClassRegistration(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U)), 0x80070057ULL, false, 0x0U, "RoGetActivatableClassRegistration[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetActivatableClassRegistration(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void**>(1U, 32U)), 0x80070057ULL, false, 0x0U, "RoGetActivatableClassRegistration[calib_typed_sized32]");
    // combase!RoGetAgileReference
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetAgileReference(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), InvalidGuidPtr<const GUID*>(), bank.Scratch<void*>(2U), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "RoGetAgileReference[alt_flags_invalid]");
}

TEST(Func_Cap3_ComBase, Group_09)
{
    RaiiBank bank;
    ScopedComInit comGuard;
    // combase!RoGetMatchingRestrictedErrorInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetMatchingRestrictedErrorInfo(FromBits<std::int32_t>(1ULL), bank.Scratch<void**>(1U)), 0x8000FFFFULL, false, 0x0U, "RoGetMatchingRestrictedErrorInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetMatchingRestrictedErrorInfo(FromBits<std::int32_t>(0ULL), bank.Scratch<void**>(1U)), 0x8000FFFFULL, false, 0x0U, "RoGetMatchingRestrictedErrorInfo[calib_typed_scratch]");
    // combase!RoGetParameterizedTypeInstanceIID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetParameterizedTypeInstanceIID(FromBits<std::uint32_t>(0ULL), bank.Scratch<const wchar_t**>(1U), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void**>(4U)), 0x8000FFFFULL, false, 0x0U, "RoGetParameterizedTypeInstanceIID[invalid_handle_scratch]");
    // combase!RoGetServerActivatableClasses
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetServerActivatableClasses(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U), bank.OutLen<std::uint32_t*>(2U, kScratchBytes)), 0x80070057ULL, false, 0x0U, "RoGetServerActivatableClasses[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoGetServerActivatableClasses(bank.Scratch<void*>(0U), bank.Scratch<void**>(1U), bank.OutLen<std::uint32_t*>(2U, 0ULL)), 0x80070057ULL, false, 0x0U, "RoGetServerActivatableClasses[invalid_handle_scratch]");
    // combase!RoParameterizedTypeExtraGetTypeSignature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoParameterizedTypeExtraGetTypeSignature(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "RoParameterizedTypeExtraGetTypeSignature[invalid_handle_scratch]");
    // combase!RoRegisterActivationFactories
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoRegisterActivationFactories(FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void**>(3U)), 0x80070057ULL, false, 0x0U, "RoRegisterActivationFactories[null_first_out_scratch]");
    // combase!RoResolveRestrictedErrorInfoReference
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoResolveRestrictedErrorInfoReference(FromPtr<const wchar_t*>(kAlphaWide), bank.Scratch<void**>(1U)), 0x80070002ULL, false, 0x2U, "RoResolveRestrictedErrorInfoReference[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoResolveRestrictedErrorInfoReference(FromPtr<const wchar_t*>(kEmptyWide), bank.Scratch<void**>(1U)), 0x80070006ULL, false, 0x6U, "RoResolveRestrictedErrorInfoReference[invalid_handle_scratch]");
    // combase!RoRevokeActivationFactories
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoRevokeActivationFactories(FromBits<void*>(0ULL)), 0x800401FBULL, false, 0x0U, "RoRevokeActivationFactories[null_zero]");
    // combase!RoSetErrorReportingFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoSetErrorReportingFlags(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0x80070057ULL, false, 0x0U, "RoSetErrorReportingFlags[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoSetErrorReportingFlags(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x80070057ULL, false, 0x0U, "RoSetErrorReportingFlags[calib_scalar_ch_a]");
    // combase!StringFromCLSID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromCLSID(InvalidGuidPtr<const GUID*>(), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "StringFromCLSID[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromCLSID(FromBits<const GUID*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "StringFromCLSID[calib_null_zero]");
    // combase!StringFromGUID2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromGUID2(FromBits<const GUID*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "StringFromGUID2[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromGUID2(InvalidGuidPtr<const GUID*>(), bank.Scratch<wchar_t*>(1U), FromBits<std::int32_t>(kScratchBytes)), 0x27ULL, false, 0x0U, "StringFromGUID2[calib_scratch_cap_256]");
    // combase!StringFromIID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromIID(InvalidGuidPtr<const GUID*>(), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "StringFromIID[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStringFromIID(FromBits<const GUID*>(0ULL), FromBits<wchar_t**>(0ULL)), 0x80070057ULL, false, 0x0U, "StringFromIID[calib_null_zero]");
    // combase!UpdateProcessTracing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcessTracing(FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateProcessTracing(FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "UpdateProcessTracing[null_zero]");
    // combase!WdtpInterfacePointer_UserFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree[null_zero]");
    // combase!WdtpInterfacePointer_UserFree64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree64(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserFree64(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserFree64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserFree64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // combase!WdtpInterfacePointer_UserMarshal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal(FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal[calib_null_zero]");
    // combase!WdtpInterfacePointer_UserMarshal64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserMarshal64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserMarshal64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserMarshal64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // combase!WdtpInterfacePointer_UserSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize(FromBits<std::uintptr_t>(0ULL), InvalidHandle<std::uint8_t>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize[null_zero]");
    // combase!WdtpInterfacePointer_UserSize64
#if defined(_M_X64)
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize64[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWdtpInterfacePointer_UserSize64(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "WdtpInterfacePointer_UserSize64[calib_null_zero]");
#else
    { const auto missing = API::ResolveWdtpInterfacePointer_UserSize64(); ASSERT_FALSE(missing); EXPECT_EQ(missing.error().code, CbNt::LoadErrorCode::ExportNotFound); }
#endif
    // combase!WindowsInspectString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWindowsInspectString(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<std::uintptr_t*>(5U)), 0x0ULL, false, 0x0U, "WindowsInspectString[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWindowsInspectString(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uintptr_t*>(5U)), 0x80070057ULL, false, 0x0U, "WindowsInspectString[alt_flags_1]");
    // combase!WindowsInspectString2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWindowsInspectString2(FromBits<std::uint64_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, kScratchBytes), bank.Scratch<std::uint64_t*>(5U)), 0x0ULL, false, 0x0U, "WindowsInspectString2[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWindowsInspectString2(FromBits<std::uint64_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL), bank.Scratch<std::uint64_t*>(5U)), 0x80070057ULL, false, 0x0U, "WindowsInspectString2[alt_flags_1]");
}
