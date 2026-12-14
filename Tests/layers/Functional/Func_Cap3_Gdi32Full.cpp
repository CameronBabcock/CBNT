/// @file Func_Cap3_Gdi32Full.cpp
/// @brief Strongly-typed C++23 RAII and boundary functional verification for `gdi32full.dll`.
///        Migrates all remaining Tier-2-only, single-call, and Win32-gap exports into
///        direct non-arena functional coverage with exact outcome assertions.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "Layers/Gdi32FullExports.h"
#include "../../Common/Cap3Fixtures.h"
#include "../../Common/OutcomeAssertions.h"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

namespace
{
namespace API = CbNt::Layers::Gdi32Full;
using CbNt::Testing::ExpectBoolFlag;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectValEq;
using namespace CbNt::Testing::Cap3;
} // namespace

TEST(Func_Cap3_Gdi32Full, Group_01)
{
    RaiiBank bank;
    // gdi32full!Ordinal_1000
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(InvalidHandle<HANDLE>(), bank.LiveEvent<HANDLE>(), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_1000[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1000(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "Ordinal_1000[null_zero]");
    // gdi32full!Ordinal_1001
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::int32_t>(2ULL)), 0x0ULL, false, 0xC026200BU, "Ordinal_1001[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1001(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0xC026200BU, "Ordinal_1001[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1002
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1002(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x3E6U, "Ordinal_1002[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1002(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x3E6U, "Ordinal_1002[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1003
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1003(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x5U, "Ordinal_1003[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1003(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x5U, "Ordinal_1003[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1006
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1006(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7')), FromBits<std::uintptr_t>(2ULL)), 0x0ULL, false, 0x0U, "Ordinal_1006[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1006(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A')), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "Ordinal_1006[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1007
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1007(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<HRGN*>(2U, 64U), bank.SizedStruct<HRGN*>(3U, 64U), bank.SizedStruct<HRGN*>(4U, 64U), bank.SizedStruct<std::uint64_t*>(5U, 64U), bank.SizedStruct<std::uint32_t*>(6U, 64U), bank.SizedStruct<std::uint32_t*>(7U, 64U), bank.OutLen<std::uint32_t*>(8U, kScratchBytes)), 0x0ULL, false, 0x0U, "Ordinal_1007[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1007(InvalidHandle<HANDLE>(), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<HRGN*>(2U, 32U), bank.SizedStruct<HRGN*>(3U, 32U), bank.SizedStruct<HRGN*>(4U, 32U), bank.SizedStruct<std::uint64_t*>(5U, 32U), bank.SizedStruct<std::uint32_t*>(6U, 32U), bank.SizedStruct<std::uint32_t*>(7U, 32U), bank.OutLen<std::uint32_t*>(8U, 0ULL)), 0x0ULL, false, 0x0U, "Ordinal_1007[calib_inv_h_sized32]");
    // gdi32full!Ordinal_1009
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1009(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x5U, "Ordinal_1009[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1009(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x5U, "Ordinal_1009[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1010
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1010(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x5U, "Ordinal_1010[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1010(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x5U, "Ordinal_1010[calib_scalar_ch_a]");
    // gdi32full!Ordinal_1013
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1013(FromBits<std::int32_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x57U, "Ordinal_1013[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOrdinal_1013(FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "Ordinal_1013[calib_scalar_ch_a]");
    // gdi32full!AbortDocImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAbortDocImpl(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "AbortDocImpl[null_zero]");
    // gdi32full!AbortPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAbortPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "AbortPath[null_zero]");
    // gdi32full!AddFontMemResourceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontMemResourceEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AddFontMemResourceEx[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontMemResourceEx(FromBits<void*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "AddFontMemResourceEx[null_ptr_flag1]");
    // gdi32full!AddFontResourceExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontResourceExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "AddFontResourceExA[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontResourceExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddFontResourceExA[null_ptr_flag1]");
    // gdi32full!AddFontResourceExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontResourceExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddFontResourceExW[null_ptr_flag1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeAddFontResourceExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(2ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "AddFontResourceExW[null_ptr_flag2]");
    // gdi32full!Arc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArc(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Arc[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArc(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Arc[null_zero]");
    // gdi32full!ArcTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArcTo(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "ArcTo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeArcTo(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "ArcTo[null_zero]");
    // gdi32full!BeginPathImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginPathImpl(InvalidHandle<std::uintptr_t>()), 0x0ULL, false, 0x6U, "BeginPathImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeBeginPathImpl(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "BeginPathImpl[null_zero]");
    // gdi32full!CheckColorsInGamut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckColorsInGamut(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CheckColorsInGamut[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCheckColorsInGamut(InvalidHwnd<HDC>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CheckColorsInGamut[calib_invalid_handle_zero]");
    // gdi32full!ChoosePixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChoosePixelFormat(bank.LiveDc<HDC>(), bank.SizedStruct<const PIXELFORMATDESCRIPTOR*>(1U, 256U)), 0x2ULL, false, 0x57U, "ChoosePixelFormat[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChoosePixelFormat(InvalidHandle<HDC>(), bank.Scratch<const PIXELFORMATDESCRIPTOR*>(1U)), 0x0ULL, false, 0x6U, "ChoosePixelFormat[invalid_handle_scratch]");
    // gdi32full!Chord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChord(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Chord[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeChord(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Chord[null_zero]");
    // gdi32full!ClearBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearBitmapAttributes(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ClearBitmapAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearBitmapAttributes(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ClearBitmapAttributes[alt_flags_invalid]");
    // gdi32full!ClearBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearBrushAttributes(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "ClearBrushAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeClearBrushAttributes(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ClearBrushAttributes[alt_flags_invalid]");
    // gdi32full!CloseEnhMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseEnhMetaFile(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "CloseEnhMetaFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseEnhMetaFile(InvalidHwnd<HDC>()), 0x0ULL, false, 0x6U, "CloseEnhMetaFile[calib_inv_h_zero]");
    // gdi32full!CloseFigure
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseFigure(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "CloseFigure[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseFigure(InvalidHwnd<HDC>()), 0x0ULL, false, 0x6U, "CloseFigure[calib_inv_h_zero]");
    // gdi32full!CloseFigureImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseFigureImpl(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "CloseFigureImpl[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCloseFigureImpl(InvalidHwnd<std::uintptr_t>()), 0x0ULL, false, 0x6U, "CloseFigureImpl[calib_inv_h_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_02)
{
    RaiiBank bank;
    // gdi32full!ColorCorrectPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorCorrectPalette(FromBits<HDC>(0ULL), FromBits<HPALETTE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ColorCorrectPalette[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorCorrectPalette(InvalidHwnd<HDC>(), InvalidHwnd<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ColorCorrectPalette[calib_invalid_handle_scratch]");
    // gdi32full!ColorMatchToTarget
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorMatchToTarget(FromBits<HDC>(0ULL), FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "ColorMatchToTarget[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeColorMatchToTarget(InvalidHwnd<HDC>(), InvalidHwnd<HDC>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x57U, "ColorMatchToTarget[calib_inv_h_scratch]");
    // gdi32full!CombineTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCombineTransform(bank.Scratch<XFORM*>(0U), bank.SizedStruct<const XFORM*>(1U, 256U), bank.SizedStruct<const XFORM*>(2U, 256U)), 0x1ULL, false, 0x0U, "CombineTransform[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCombineTransform(bank.Scratch<XFORM*>(0U), bank.Scratch<const XFORM*>(1U), bank.Scratch<const XFORM*>(2U)), 0x1ULL, false, 0x0U, "CombineTransform[invalid_handle_scratch]");
    // gdi32full!CopyEnhMetaFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyEnhMetaFileA(FromBits<HENHMETAFILE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "CopyEnhMetaFileA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyEnhMetaFileA(InvalidHandle<HENHMETAFILE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "CopyEnhMetaFileA[calib_invalid_handle_scratch]");
    // gdi32full!CopyEnhMetaFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyEnhMetaFileW(FromBits<HENHMETAFILE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "CopyEnhMetaFileW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyEnhMetaFileW(InvalidHandle<HENHMETAFILE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "CopyEnhMetaFileW[calib_invalid_handle_scratch]");
    // gdi32full!CopyMetaFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMetaFileA(FromBits<HMETAFILE>(0ULL), FromBits<const char*>(0ULL)), 0x0ULL, false, 0x6U, "CopyMetaFileA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMetaFileA(InvalidHandle<HMETAFILE>(), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x6U, "CopyMetaFileA[calib_invalid_handle_scratch]");
    // gdi32full!CopyMetaFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMetaFileW(FromBits<HMETAFILE>(0ULL), FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x6U, "CopyMetaFileW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCopyMetaFileW(InvalidHandle<HMETAFILE>(), FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x6U, "CopyMetaFileW[calib_invalid_handle_scratch]");
    // gdi32full!CreateBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBitmap(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<const void*>(4U, 256U)), 0x85000FULL, false, 0x0U, "CreateBitmap[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateBitmap(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U)), 0x85000FULL, false, 0x0U, "CreateBitmap[invalid_handle_scratch]");
    // gdi32full!CreateColorSpaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateColorSpaceA(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CreateColorSpaceA[null_zero]");
    // gdi32full!CreateColorSpaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateColorSpaceW(FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "CreateColorSpaceW[null_zero]");
    // gdi32full!CreateCompatibleBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCompatibleBitmap(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x85000FULL, false, 0x0U, "CreateCompatibleBitmap[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCompatibleBitmap(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateCompatibleBitmap[invalid_handle_scratch]");
    // gdi32full!CreateCompatibleDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCompatibleDC(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "CreateCompatibleDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateCompatibleDC(FromBits<HDC>(1ULL)), 0x0ULL, false, 0x0U, "CreateCompatibleDC[arg0_one]");
    // gdi32full!CreateDCA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<const DEVMODEA*>(0ULL)), 0x0ULL, false, 0x709U, "CreateDCA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const DEVMODEA*>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCA[null_zero]");
    // gdi32full!CreateDCAImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCAImpl(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x709U, "CreateDCAImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCAImpl(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCAImpl[null_zero]");
    // gdi32full!CreateDCExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCExW(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<const void*>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCExW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCExW(FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const void*>(0ULL), FromBits<char>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCExW[null_zero]");
    // gdi32full!CreateDCW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<const DEVMODEW*>(0ULL)), 0x0ULL, false, 0x709U, "CreateDCW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDCW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const DEVMODEW*>(0ULL)), 0x0ULL, false, 0x0U, "CreateDCW[null_zero]");
    // gdi32full!CreateDIBPatternBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBPatternBrush(FromBits<HGLOBAL>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDIBPatternBrush[null_zero]");
    // gdi32full!CreateDIBPatternBrushPt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBPatternBrushPt(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDIBPatternBrushPt[null_zero]");
    // gdi32full!CreateDIBSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBSection(bank.LiveDc<HDC>(), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDIBSection[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBSection(FromBits<HDC>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDIBSection[null_zero]");
    // gdi32full!CreateDIBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBitmap(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateDIBitmap[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDIBitmap(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<const BITMAPINFO*>(4U), FromBits<std::uint32_t>(0ULL)), 0x85000FULL, false, 0x0U, "CreateDIBitmap[invalid_handle_scratch]");
    // gdi32full!CreateDPIScaledDIBSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDPIScaledDIBSection(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDPIScaledDIBSection[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDPIScaledDIBSection(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDPIScaledDIBSection[calib_invalid_handle_zero]");
    // gdi32full!CreateDiscardableBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDiscardableBitmap(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateDiscardableBitmap[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateDiscardableBitmap(InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "CreateDiscardableBitmap[calib_inv_h_scratch]");
    // gdi32full!CreateFontIndirectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFontIndirectA(FromBits<const LOGFONTA*>(0ULL)), 0x0ULL, false, 0x0U, "CreateFontIndirectA[null_zero]");
    // gdi32full!CreateFontIndirectExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFontIndirectExA(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "CreateFontIndirectExA[null_zero]");
    // gdi32full!CreateFontIndirectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFontIndirectW(FromBits<const LOGFONTW*>(0ULL)), 0x0ULL, false, 0x0U, "CreateFontIndirectW[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_03)
{
    RaiiBank bank;
    // gdi32full!CreateFontIndirectWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateFontIndirectWImpl(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "CreateFontIndirectWImpl[null_zero]");
    // gdi32full!CreateHatchBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateHatchBrush(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "CreateHatchBrush[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateHatchBrush(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateHatchBrush[arg0_neg42]");
    // gdi32full!CreateICA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateICA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<const DEVMODEA*>(0ULL)), 0x0ULL, false, 0x709U, "CreateICA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateICA(FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const char*>(0ULL), FromBits<const DEVMODEA*>(0ULL)), 0x0ULL, false, 0x0U, "CreateICA[null_zero]");
    // gdi32full!CreateICW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateICW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<const DEVMODEW*>(0ULL)), 0x0ULL, false, 0x709U, "CreateICW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateICW(FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<const DEVMODEW*>(0ULL)), 0x0ULL, false, 0x0U, "CreateICW[null_zero]");
    // gdi32full!CreatePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePalette(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x57U, "CreatePalette[null_zero]");
    // gdi32full!CreatePatternBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePatternBrush(InvalidHandle<HBITMAP>()), 0x0ULL, false, 0x0U, "CreatePatternBrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePatternBrush(FromBits<HBITMAP>(0ULL)), 0x0ULL, false, 0x0U, "CreatePatternBrush[null_zero]");
    // gdi32full!CreatePolyPolygonRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreatePolyPolygonRgn(FromBits<const POINT*>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreatePolyPolygonRgn[null_zero]");
    // gdi32full!CreateScalableFontResourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateScalableFontResourceA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x57U, "CreateScalableFontResourceA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateScalableFontResourceA(FromBits<std::uint32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x57U, "CreateScalableFontResourceA[invalid_handle_scratch]");
    // gdi32full!CreateScalableFontResourceWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateScalableFontResourceWImpl(FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateScalableFontResourceWImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateScalableFontResourceWImpl(FromBits<std::uint32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "CreateScalableFontResourceWImpl[null_zero]");
    // gdi32full!CreateScaledCompatibleBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateScaledCompatibleBitmap(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int16_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateScaledCompatibleBitmap[null_zero]");
    // gdi32full!CreateSessionMappedDIBSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSessionMappedDIBSection(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "CreateSessionMappedDIBSection[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeCreateSessionMappedDIBSection(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "CreateSessionMappedDIBSection[calib_invalid_handle_zero]");
    // gdi32full!DPtoLP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDPtoLP(FromBits<HDC>(0ULL), FromBits<POINT*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "DPtoLP[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDPtoLP(InvalidHwnd<HDC>(), bank.Scratch<POINT*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "DPtoLP[calib_invalid_handle_scratch]");
    // gdi32full!DeleteColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteColorSpace(FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "DeleteColorSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteColorSpace(InvalidHandle<HCOLORSPACE>()), 0x0ULL, false, 0x0U, "DeleteColorSpace[calib_invalid_handle_zero]");
    // gdi32full!DeleteDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteDC(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "DeleteDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeleteDC(InvalidHwnd<HDC>()), 0x0ULL, false, 0x6U, "DeleteDC[calib_inv_h_zero]");
    // gdi32full!DescribePixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDescribePixelFormat(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PIXELFORMATDESCRIPTOR*>(0ULL)), 0x24ULL, false, 0x57U, "DescribePixelFormat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDescribePixelFormat(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<PIXELFORMATDESCRIPTOR*>(3U)), 0x0ULL, false, 0x6U, "DescribePixelFormat[invalid_handle_scratch]");
    // gdi32full!DeviceCapabilitiesExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeviceCapabilitiesExA(FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<const void*>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "DeviceCapabilitiesExA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDeviceCapabilitiesExA(FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<const void*>(5U)), 0xFFFFFFFFULL, false, 0x0U, "DeviceCapabilitiesExA[invalid_handle_scratch]");
    // gdi32full!DrawEscape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawEscape(InvalidHwnd<HDC>(), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x6U, "DrawEscape[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDrawEscape(InvalidHwnd<HDC>(), FromBits<std::int32_t>(16ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x6U, "DrawEscape[calib_inv_h_sized32]");
    // gdi32full!DwmGetDirtyRgnImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDirtyRgnImpl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x32U, "DwmGetDirtyRgnImpl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeDwmGetDirtyRgnImpl(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x32U, "DwmGetDirtyRgnImpl[alt_flags_invalid]");
    // gdi32full!Ellipse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEllipse(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ellipse[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEllipse(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Ellipse[null_zero]");
    // gdi32full!EndDoc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDoc(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "EndDoc[null_zero]");
    // gdi32full!EndDocImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndDocImpl(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "EndDocImpl[null_zero]");
    // gdi32full!EndFormPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndFormPage(bank.Scratch<void*>(0U)), 0xFFFFFFFFULL, false, 0x6U, "EndFormPage[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndFormPage(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "EndFormPage[null_zero]");
    // gdi32full!EndPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndPage(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "EndPage[null_zero]");
    // gdi32full!EndPageImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndPageImpl(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "EndPageImpl[null_zero]");
    // gdi32full!EndPathImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndPathImpl(InvalidHandle<std::uintptr_t>()), 0x0ULL, false, 0x6U, "EndPathImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEndPathImpl(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EndPathImpl[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_04)
{
    RaiiBank bank;
    // gdi32full!EngComputeGlyphSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngComputeGlyphSet(FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "EngComputeGlyphSet[calib_scalar_ch_a]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngComputeGlyphSet(FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "EngComputeGlyphSet[calib_typed_alpha_cap256]");
    // gdi32full!EngCreateBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngCreateBitmap(FromBits<SIZEL>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "EngCreateBitmap[null_zero]");
    // gdi32full!EngCreatePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngCreatePalette(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EngCreatePalette[null_zero]");
    // gdi32full!EngDeletePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngDeletePalette(FromBits<HPALETTE>(0ULL)), 0x0ULL, false, 0x0U, "EngDeletePalette[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngDeletePalette(InvalidHwnd<HPALETTE>()), 0x0ULL, false, 0x0U, "EngDeletePalette[calib_invalid_handle_zero]");
    // gdi32full!EngDeleteSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngDeleteSurface(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "EngDeleteSurface[calib_null_zero]");
    // gdi32full!EngFindResource
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngFindResource(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL)), 0x0ULL, false, 0x714U, "EngFindResource[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngFindResource(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, kScratchBytes)), 0x0ULL, false, 0x714U, "EngFindResource[calib_inv_h_scratch]");
    // gdi32full!EngFreeModule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngFreeModule(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x7EU, "EngFreeModule[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngFreeModule(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x7EU, "EngFreeModule[calib_invalid_handle_zero]");
    // gdi32full!EngGetDriverName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngGetDriverName(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "EngGetDriverName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngGetDriverName(InvalidHandle<void*>()), 0x0ULL, false, 0x0U, "EngGetDriverName[calib_inv_h_zero]");
    // gdi32full!EngGetPrinterDataFileName
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngGetPrinterDataFileName(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "EngGetPrinterDataFileName[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngGetPrinterDataFileName(InvalidHandle<void*>()), 0x0ULL, false, 0x0U, "EngGetPrinterDataFileName[calib_inv_h_zero]");
    // gdi32full!EngLoadModule
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngLoadModule(bank.Scratch<wchar_t*>(0U)), 0x0ULL, false, 0x57U, "EngLoadModule[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngLoadModule(FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "EngLoadModule[null_zero]");
    // gdi32full!EngMultiByteToUnicodeN
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngMultiByteToUnicodeN(FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EngMultiByteToUnicodeN[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngMultiByteToUnicodeN(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<const char*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EngMultiByteToUnicodeN[invalid_handle_scratch]");
    // gdi32full!EngQueryEMFInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngQueryEMFInfo(InvalidHandle<void*>(), bank.SizedStruct<void*>(1U, 64U)), 0x0ULL, false, 0x0U, "EngQueryEMFInfo[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngQueryEMFInfo(InvalidHandle<void*>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "EngQueryEMFInfo[calib_inv_h_zero]");
    // gdi32full!EngQueryLocalTime
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngQueryLocalTime(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "EngQueryLocalTime[invalid_handle_scratch]");
    // gdi32full!EngUnicodeToMultiByteN
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngUnicodeToMultiByteN(FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), FromBits<wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EngUnicodeToMultiByteN[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEngUnicodeToMultiByteN(bank.Scratch<char*>(0U), FromBits<std::uint32_t>(0ULL), bank.OutLen<std::uint32_t*>(2U, 0ULL), bank.Scratch<wchar_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EngUnicodeToMultiByteN[invalid_handle_scratch]");
    // gdi32full!EnumEnhMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumEnhMetaFile(bank.LiveDc<HDC>(), FromBits<HENHMETAFILE>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x57U, "EnumEnhMetaFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumEnhMetaFile(InvalidHandle<HDC>(), FromBits<HENHMETAFILE>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<const RECT*>(4U)), 0x0ULL, false, 0x57U, "EnumEnhMetaFile[invalid_handle_scratch]");
    // gdi32full!EnumFontFamiliesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesA(bank.LiveDc<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "EnumFontFamiliesA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesA(InvalidHandle<HDC>(), FromPtr<const char*>(kEmptyAnsi), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesA[invalid_handle_scratch]");
    // gdi32full!EnumFontFamiliesExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesExA(InvalidHandle<HDC>(), bank.Scratch<LOGFONTA*>(1U), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesExA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesExA(InvalidHandle<HDC>(), bank.Scratch<LOGFONTA*>(1U), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesExA[invalid_handle_scratch]");
    // gdi32full!EnumFontFamiliesExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesExW(InvalidHandle<HDC>(), bank.Scratch<LOGFONTW*>(1U), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesExW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesExW(InvalidHandle<HDC>(), bank.Scratch<LOGFONTW*>(1U), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesExW[invalid_handle_scratch]");
    // gdi32full!EnumFontFamiliesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesW(bank.LiveDc<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "EnumFontFamiliesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontFamiliesW(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontFamiliesW[invalid_handle_scratch]");
    // gdi32full!EnumFontsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontsA(bank.LiveDc<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "EnumFontsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontsA(InvalidHandle<HDC>(), FromPtr<const char*>(kEmptyAnsi), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontsA[invalid_handle_scratch]");
    // gdi32full!EnumFontsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontsW(bank.LiveDc<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x1ULL, false, 0x0U, "EnumFontsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumFontsW(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x6U, "EnumFontsW[invalid_handle_scratch]");
    // gdi32full!EnumICMProfilesA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumICMProfilesA(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "EnumICMProfilesA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumICMProfilesA(InvalidHandle<HDC>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "EnumICMProfilesA[invalid_handle_scratch]");
    // gdi32full!EnumICMProfilesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumICMProfilesW(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "EnumICMProfilesW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumICMProfilesW(InvalidHandle<HDC>(), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "EnumICMProfilesW[invalid_handle_scratch]");
    // gdi32full!EnumMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumMetaFile(bank.LiveDc<HDC>(), FromBits<HMETAFILE>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumMetaFile[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumMetaFile(InvalidHandle<HDC>(), FromBits<HMETAFILE>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumMetaFile[invalid_handle_scratch]");
    // gdi32full!EnumObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumObjects(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumObjects[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEnumObjects(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x57U, "EnumObjects[invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_05)
{
    RaiiBank bank;
    // gdi32full!EscapeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeImpl(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "EscapeImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEscapeImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x6U, "EscapeImpl[invalid_handle_scratch]");
    // gdi32full!EudcLoadLinkW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEudcLoadLinkW(FromPtr<const wchar_t*>(kSampleWide), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EudcLoadLinkW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeEudcLoadLinkW(FromPtr<const wchar_t*>(kAlphaWide), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "EudcLoadLinkW[sized_scratch_buf]");
    // gdi32full!ExcludeClipRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExcludeClipRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExcludeClipRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExcludeClipRect(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExcludeClipRect[null_zero]");
    // gdi32full!ExtEscapeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtEscapeImpl(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x6U, "ExtEscapeImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtEscapeImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(5U)), 0x0ULL, false, 0x0U, "ExtEscapeImpl[invalid_handle_scratch]");
    // gdi32full!ExtFloodFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtFloodFill(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExtFloodFill[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtFloodFill(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExtFloodFill[calib_inv_h_scratch]");
    // gdi32full!ExtSelectClipRgnImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtSelectClipRgnImpl(InvalidHandle<HDC>(), InvalidHandle<HRGN>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExtSelectClipRgnImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtSelectClipRgnImpl(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ExtSelectClipRgnImpl[null_zero]");
    // gdi32full!ExtTextOutA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutA(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const RECT*>(4U, 64U), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 64U)), 0x0ULL, false, 0x6U, "ExtTextOutA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutA(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const RECT*>(4U, 32U), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 32U)), 0x0ULL, false, 0x6U, "ExtTextOutA[calib_inv_h_sized32]");
    // gdi32full!ExtTextOutAImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutAImpl(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::uint32_t>(0ULL), FromBits<const std::int32_t*>(0ULL)), 0x0ULL, false, 0x6U, "ExtTextOutAImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutAImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::int32_t*>(7U)), 0x0ULL, false, 0x6U, "ExtTextOutAImpl[invalid_handle_scratch]");
    // gdi32full!ExtTextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutW(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const RECT*>(4U, 64U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 64U)), 0x0ULL, false, 0x6U, "ExtTextOutW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutW(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const RECT*>(4U, 32U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<const std::int32_t*>(7U, 32U)), 0x0ULL, false, 0x6U, "ExtTextOutW[calib_inv_h_sized32]");
    // gdi32full!ExtTextOutWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutWImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(4U, 256U), bank.SizedStruct<const std::uint16_t*>(5U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const std::int32_t*>(7U, 256U)), 0x0ULL, false, 0x6U, "ExtTextOutWImpl[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeExtTextOutWImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<const std::uint16_t*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::int32_t*>(7U)), 0x0ULL, false, 0x6U, "ExtTextOutWImpl[invalid_handle_scratch]");
    // gdi32full!FillPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "FillPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "FillPath[null_zero]");
    // gdi32full!FillPathImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillPathImpl(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "FillPathImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillPathImpl(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "FillPathImpl[null_zero]");
    // gdi32full!FillRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL), FromBits<HBRUSH>(0ULL)), 0x0ULL, false, 0x0U, "FillRgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFillRgn(InvalidHwnd<HDC>(), InvalidHwnd<HRGN>(), InvalidHwnd<HBRUSH>()), 0x0ULL, false, 0x6U, "FillRgn[calib_inv_h_zero]");
    // gdi32full!FlattenPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlattenPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "FlattenPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFlattenPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "FlattenPath[null_zero]");
    // gdi32full!FloodFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFloodFill(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "FloodFill[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFloodFill(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "FloodFill[calib_inv_h_scratch]");
    // gdi32full!FontIsLinked
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFontIsLinked(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "FontIsLinked[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFontIsLinked(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "FontIsLinked[null_zero]");
    // gdi32full!FrameRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrameRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL), FromBits<HBRUSH>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "FrameRgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeFrameRgn(InvalidHwnd<HDC>(), InvalidHwnd<HRGN>(), InvalidHwnd<HBRUSH>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "FrameRgn[calib_inv_h_zero]");
    // gdi32full!GdiAddGlsBounds
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAddGlsBounds(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiAddGlsBounds[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAddGlsBounds(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiAddGlsBounds[calib_null_zero]");
    // gdi32full!GdiAddGlsRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAddGlsRecord(FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "GdiAddGlsRecord[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAddGlsRecord(FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GdiAddGlsRecord[calib_null_zero]");
    // gdi32full!GdiAlphaBlend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAlphaBlend(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GdiAlphaBlend[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiAlphaBlend(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "GdiAlphaBlend[calib_inv_h_zero]");
    // gdi32full!GdiArtificialDecrementDriver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiArtificialDecrementDriver(FromBits<void*>(0ULL), FromBits<char>(1ULL)), 0x0ULL, false, 0x0U, "GdiArtificialDecrementDriver[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiArtificialDecrementDriver(FromBits<void*>(0ULL), FromBits<char>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiArtificialDecrementDriver[alt_flags_invalid]");
    // gdi32full!GdiCleanCacheDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCleanCacheDC(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x6U, "GdiCleanCacheDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCleanCacheDC(FromBits<void*>(1ULL)), 0x0ULL, false, 0x6U, "GdiCleanCacheDC[arg0_one]");
    // gdi32full!GdiComment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiComment(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x1ULL, false, 0x0U, "GdiComment[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiComment(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const std::uint8_t*>(2U)), 0x1ULL, false, 0x0U, "GdiComment[calib_invalid_handle_scratch]");
    // gdi32full!GdiConsoleTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConsoleTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x78U, "GdiConsoleTextOut[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConsoleTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x78U, "GdiConsoleTextOut[invalid_handle_scratch]");
    // gdi32full!GdiConvertAndCheckDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertAndCheckDC(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "GdiConvertAndCheckDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertAndCheckDC(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "GdiConvertAndCheckDC[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_06)
{
    RaiiBank bank;
    // gdi32full!GdiConvertBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBitmap(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertBitmap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBitmap(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertBitmap[null_zero]");
    // gdi32full!GdiConvertBitmapV5
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBitmapV5(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertBitmapV5[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBitmapV5(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertBitmapV5[calib_typed_scratch]");
    // gdi32full!GdiConvertBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBrush(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertBrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertBrush(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertBrush[null_zero]");
    // gdi32full!GdiConvertDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertDC(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertDC(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertDC[null_zero]");
    // gdi32full!GdiConvertEnhMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertEnhMetaFile(FromBits<HENHMETAFILE>(1ULL)), 0x0ULL, false, 0x6U, "GdiConvertEnhMetaFile[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertEnhMetaFile(FromBits<HENHMETAFILE>(0ULL)), 0x0ULL, false, 0x6U, "GdiConvertEnhMetaFile[null_zero]");
    // gdi32full!GdiConvertFont
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertFont(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertFont[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertFont(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertFont[null_zero]");
    // gdi32full!GdiConvertMetaFilePict
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertMetaFilePict(FromBits<HGLOBAL>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertMetaFilePict[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertMetaFilePict(FromBits<HGLOBAL>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x6U, "GdiConvertMetaFilePict[arg0_neg42]");
    // gdi32full!GdiConvertPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertPalette(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertPalette[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertPalette(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertPalette[null_zero]");
    // gdi32full!GdiConvertRegion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertRegion(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiConvertRegion[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertRegion(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiConvertRegion[null_zero]");
    // gdi32full!GdiConvertToDevmodeW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertToDevmodeW(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "GdiConvertToDevmodeW[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiConvertToDevmodeW(bank.SizedStruct<const void*>(0U, 32U)), 0x0ULL, false, 0x0U, "GdiConvertToDevmodeW[calib_typed_sized32]");
    // gdi32full!GdiCreateLocalEnhMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCreateLocalEnhMetaFile(InvalidHandle<HBITMAP>()), 0x0ULL, false, 0x0U, "GdiCreateLocalEnhMetaFile[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCreateLocalEnhMetaFile(FromBits<HBITMAP>(0ULL)), 0x0ULL, false, 0x0U, "GdiCreateLocalEnhMetaFile[null_zero]");
    // gdi32full!GdiCreateLocalMetaFilePict
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCreateLocalMetaFilePict(InvalidHandle<HBITMAP>()), 0x0ULL, false, 0x0U, "GdiCreateLocalMetaFilePict[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCreateLocalMetaFilePict(FromBits<HBITMAP>(0ULL)), 0x0ULL, false, 0x0U, "GdiCreateLocalMetaFilePict[null_zero]");
    // gdi32full!GdiCurrentProcessSplWow64
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCurrentProcessSplWow64(), 0x0ULL, false, 0x0U, "GdiCurrentProcessSplWow64[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiCurrentProcessSplWow64(), 0x0ULL, false, 0x0U, "GdiCurrentProcessSplWow64[zero_arg_idempotent_repeat]");
    // gdi32full!GdiDeleteSpoolFileHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDeleteSpoolFileHandle(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "GdiDeleteSpoolFileHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDeleteSpoolFileHandle(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "GdiDeleteSpoolFileHandle[calib_invalid_handle_zero]");
    // gdi32full!GdiDisableUMPDSandboxing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDisableUMPDSandboxing(), 0x0ULL, false, 0x0U, "GdiDisableUMPDSandboxing[zero_arg_idempotent]");
    // gdi32full!GdiDllInitializeWrapper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDllInitializeWrapper(), 0x0ULL, false, 0x0U, "GdiDllInitializeWrapper[zero_arg_idempotent]");
    // gdi32full!GdiDrawStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDrawStream(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GdiDrawStream[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiDrawStream(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "GdiDrawStream[calib_invalid_handle_scratch]");
    // gdi32full!GdiEndDocEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEndDocEMF(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "GdiEndDocEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEndDocEMF(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "GdiEndDocEMF[calib_invalid_handle_zero]");
    // gdi32full!GdiEndPageEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEndPageEMF(FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEndPageEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEndPageEMF(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEndPageEMF[calib_invalid_handle_zero]");
    // gdi32full!GdiEntry1
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry1(FromBits<void*>(0ULL), FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry1[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry1(bank.SizedStruct<void*>(0U, 256U), InvalidHwnd<HDC>()), 0x0ULL, false, 0x0U, "GdiEntry1[calib_typed_scratch]");
    // gdi32full!GdiEntry10
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry10(FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry10[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry10(bank.SizedStruct<void*>(0U, 256U), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "GdiEntry10[calib_typed_scratch]");
    // gdi32full!GdiEntry11
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry11(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry11[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry11(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GdiEntry11[calib_typed_scratch]");
    // gdi32full!GdiEntry12
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry12(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry12[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry12(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GdiEntry12[calib_invalid_handle_scratch]");
    // gdi32full!GdiEntry14
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry14(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry14[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry14(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry14[calib_typed_scratch]");
    // gdi32full!GdiEntry15
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry15(FromBits<void*>(0ULL), FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry15[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry15(bank.Scratch<void*>(0U), InvalidHwnd<HDC>(), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GdiEntry15[calib_typed_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_07)
{
    RaiiBank bank;
    // gdi32full!GdiEntry16
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry16(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "GdiEntry16[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry16(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "GdiEntry16[calib_null_zero]");
    // gdi32full!GdiEntry2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<void*>(1ULL), FromBits<void*>(1ULL), FromBits<void*>(1ULL), FromBits<void*>(1ULL), bank.Scratch<void*>(6U), FromBits<void*>(1ULL), bank.Scratch<void*>(8U), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(10U)), 0x0ULL, false, 0x0U, "GdiEntry2[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry2(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), bank.Scratch<void*>(6U), FromBits<void*>(0ULL), bank.Scratch<void*>(8U), bank.Scratch<std::uint32_t*>(9U), bank.Scratch<void*>(10U)), 0x0ULL, false, 0x0U, "GdiEntry2[invalid_handle_scratch]");
    // gdi32full!GdiEntry3
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry3(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry3[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry3(bank.SizedStruct<void*>(0U, 256U)), 0x0ULL, false, 0x0U, "GdiEntry3[calib_typed_scratch]");
    // gdi32full!GdiEntry4
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry4(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry4[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry4(bank.Scratch<void*>(0U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "GdiEntry4[calib_typed_scratch]");
    // gdi32full!GdiEntry5
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry5(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry5[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry5(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GdiEntry5[calib_typed_scratch]");
    // gdi32full!GdiEntry6
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry6(FromBits<void*>(0ULL), FromBits<HWND>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry6[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry6(bank.Scratch<void*>(0U), InvalidHwnd<HWND>()), 0x0ULL, false, 0x0U, "GdiEntry6[calib_typed_scratch]");
    // gdi32full!GdiEntry7
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry7(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry7[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry7(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GdiEntry7[calib_typed_scratch]");
    // gdi32full!GdiEntry8
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry8(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry8[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry8(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GdiEntry8[calib_typed_scratch]");
    // gdi32full!GdiEntry9
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry9(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry9[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiEntry9(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void**>(0ULL), FromBits<HANDLE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiEntry9[calib_invalid_handle_zero]");
    // gdi32full!GdiFixUpHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiFixUpHandle(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "GdiFixUpHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiFixUpHandle(FromBits<HANDLE>(1ULL)), 0x1ULL, false, 0x0U, "GdiFixUpHandle[arg0_one]");
    // gdi32full!GdiFlush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiFlush(), 0x1ULL, false, 0x0U, "GdiFlush[calib_zero_arg_v2]");
    // gdi32full!GdiGetBatchLimit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetBatchLimit(), 0x14ULL, false, 0x0U, "GdiGetBatchLimit[calib_zero_arg]");
    // gdi32full!GdiGetCharDimensions
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetCharDimensions(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x8ULL, false, 0x0U, "GdiGetCharDimensions[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetCharDimensions(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x0ULL, false, 0x0U, "GdiGetCharDimensions[invalid_handle_scratch]");
    // gdi32full!GdiGetDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetDC(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x0U, "GdiGetDC[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetDC(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "GdiGetDC[calib_invalid_handle_zero]");
    // gdi32full!GdiGetDevmodeForPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetDevmodeForPage(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "GdiGetDevmodeForPage[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetDevmodeForPage(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiGetDevmodeForPage[calib_invalid_handle_zero]");
    // gdi32full!GdiGetLocalBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalBrush(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiGetLocalBrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalBrush(InvalidHwnd<HDC>()), 0xCAFEBABEULL, false, 0x0U, "GdiGetLocalBrush[calib_invalid_handle_zero]");
    // gdi32full!GdiGetLocalDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalDC(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiGetLocalDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalDC(InvalidHwnd<HDC>()), 0xCAFEBABEULL, false, 0x0U, "GdiGetLocalDC[calib_invalid_handle_zero]");
    // gdi32full!GdiGetLocalFont
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalFont(InvalidHandle<HDC>()), 0x12345678ULL, false, 0x0U, "GdiGetLocalFont[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetLocalFont(InvalidHwnd<HDC>()), 0xCAFEBABEULL, false, 0x0U, "GdiGetLocalFont[calib_invalid_handle_zero]");
    // gdi32full!GdiGetPageCount
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetPageCount(bank.LiveFile<HANDLE>()), 0x0ULL, false, 0x0U, "GdiGetPageCount[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetPageCount(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "GdiGetPageCount[calib_invalid_handle_zero]");
    // gdi32full!GdiGetPageHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetPageHandle(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "GdiGetPageHandle[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetPageHandle(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "GdiGetPageHandle[calib_invalid_handle_zero]");
    // gdi32full!GdiGetSpoolFileHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetSpoolFileHandle(bank.Scratch<wchar_t*>(0U), bank.Scratch<DEVMODEW*>(1U), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x709U, "GdiGetSpoolFileHandle[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGetSpoolFileHandle(FromBits<wchar_t*>(0ULL), FromBits<DEVMODEW*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "GdiGetSpoolFileHandle[null_zero]");
    // gdi32full!GdiGradientFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGradientFill(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GdiGradientFill[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiGradientFill(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GdiGradientFill[invalid_handle_scratch]");
    // gdi32full!GdiHandleBeingTracked
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiHandleBeingTracked(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiHandleBeingTracked[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiHandleBeingTracked(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "GdiHandleBeingTracked[calib_typed_scratch]");
    // gdi32full!GdiInitializeLanguagePack
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiInitializeLanguagePack(FromBits<std::uint32_t>(static_cast<std::uint64_t>('7'))), 0xFULL, false, 0x0U, "GdiInitializeLanguagePack[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiInitializeLanguagePack(FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0xFULL, false, 0x0U, "GdiInitializeLanguagePack[calib_scalar_ch_a]");
    // gdi32full!GdiIsMetaFileDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsMetaFileDC(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x6U, "GdiIsMetaFileDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsMetaFileDC(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GdiIsMetaFileDC[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_08)
{
    RaiiBank bank;
    // gdi32full!GdiIsMetaPrintDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsMetaPrintDC(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x6U, "GdiIsMetaPrintDC[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsMetaPrintDC(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "GdiIsMetaPrintDC[alt_flags_invalid]");
    // gdi32full!GdiIsPlayMetafileDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsPlayMetafileDC(InvalidHandle<std::uint32_t>()), 0x0ULL, false, 0x0U, "GdiIsPlayMetafileDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsPlayMetafileDC(FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiIsPlayMetafileDC[null_zero]");
    // gdi32full!GdiIsScreenDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsScreenDC(bank.LiveDc<HDC>()), 0x0ULL, false, 0x0U, "GdiIsScreenDC[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiIsScreenDC(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "GdiIsScreenDC[invalid_handle_scratch]");
    // gdi32full!GdiIsUMPDSandboxingEnabled
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGdiIsUMPDSandboxingEnabled(), { 0x0ULL, 0x1ULL }, "GdiIsUMPDSandboxingEnabled[zero_arg_idempotent]");
    // gdi32full!GdiPlayDCScript
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayDCScript(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiPlayDCScript[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayDCScript(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiPlayDCScript[calib_null_zero]");
    // gdi32full!GdiPlayEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayEMF(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<void*>(1ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x709U, "GdiPlayEMF[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayEMF(bank.Scratch<wchar_t*>(0U), bank.Scratch<void*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<void*>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x709U, "GdiPlayEMF[invalid_handle_scratch]");
    // gdi32full!GdiPlayJournal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayJournal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiPlayJournal[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayJournal(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiPlayJournal[calib_null_zero]");
    // gdi32full!GdiPlayPageEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayPageEMF(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "GdiPlayPageEMF[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayPageEMF(InvalidHandle<HANDLE>(), InvalidHandle<HANDLE>(), bank.Scratch<RECT*>(2U), bank.Scratch<RECT*>(3U), bank.Scratch<RECT*>(4U)), 0x0ULL, false, 0x0U, "GdiPlayPageEMF[calib_invalid_handle_scratch]");
    // gdi32full!GdiPlayPrivatePageEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayPrivatePageEMF(FromBits<HANDLE>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiPlayPrivatePageEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayPrivatePageEMF(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GdiPlayPrivatePageEMF[calib_invalid_handle_scratch]");
    // gdi32full!GdiPlayScript
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayScript(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiPlayScript[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiPlayScript(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiPlayScript[calib_null_zero]");
    // gdi32full!GdiProcessSetup
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiProcessSetup(), 0x0ULL, false, 0x0U, "GdiProcessSetup[zero_arg_idempotent]");
    // gdi32full!GdiRealizationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiRealizationInfo(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiRealizationInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiRealizationInfo(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiRealizationInfo[null_zero]");
    // gdi32full!GdiResetDCEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiResetDCEMF(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiResetDCEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiResetDCEMF(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GdiResetDCEMF[calib_invalid_handle_scratch]");
    // gdi32full!GdiSetAttrs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetAttrs(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "GdiSetAttrs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetAttrs(FromBits<void*>(1ULL)), 0x1ULL, false, 0x0U, "GdiSetAttrs[arg0_one]");
    // gdi32full!GdiSetBatchLimit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetBatchLimit(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "GdiSetBatchLimit[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetBatchLimit(FromBits<std::uint32_t>(0ULL)), 0x14ULL, false, 0x0U, "GdiSetBatchLimit[calib_null_zero]");
    // gdi32full!GdiSetPixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetPixelFormat(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiSetPixelFormat[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetPixelFormat(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiSetPixelFormat[null_zero]");
    // gdi32full!GdiSetServerAttr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetServerAttr(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiSetServerAttr[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSetServerAttr(InvalidHwnd<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiSetServerAttr[calib_invalid_handle_zero]");
    // gdi32full!GdiStartDocEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiStartDocEMF(FromBits<HANDLE>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GdiStartDocEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiStartDocEMF(InvalidHandle<HANDLE>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GdiStartDocEMF[calib_invalid_handle_scratch]");
    // gdi32full!GdiStartPageEMF
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiStartPageEMF(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "GdiStartPageEMF[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiStartPageEMF(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "GdiStartPageEMF[calib_invalid_handle_zero]");
    // gdi32full!GdiSwapBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSwapBuffers(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "GdiSwapBuffers[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiSwapBuffers(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GdiSwapBuffers[null_zero]");
    // gdi32full!GdiTrackHCreate
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeGdiTrackHCreate(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xFFFFFFFFFFFFFFFFULL, 0xFFFFFFFFULL }, "GdiTrackHCreate[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiTrackHCreate(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiTrackHCreate[calib_null_zero]");
    // gdi32full!GdiTransparentBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiTransparentBlt(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiTransparentBlt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiTransparentBlt(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GdiTransparentBlt[calib_invalid_handle_scratch]");
    // gdi32full!GdiValidateHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiValidateHandle(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "GdiValidateHandle[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGdiValidateHandle(InvalidHwnd<std::uintptr_t>()), 0x0ULL, false, 0x0U, "GdiValidateHandle[calib_inv_h_zero]");
    // gdi32full!GditGetCallerTLStorage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGditGetCallerTLStorage(), 0x0ULL, false, 0x0U, "GditGetCallerTLStorage[calib_zero_arg_v2]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGditGetCallerTLStorage(), 0x0ULL, false, 0x0U, "GditGetCallerTLStorage[zero_arg_idempotent_repeat]");
    // gdi32full!GditPopCallerInfo
    { const auto p1 = API::InvokeGditPopCallerInfo(); ASSERT_TRUE(p1.has_value()); EXPECT_GE(*p1, 0); EXPECT_LE(*p1, 64); }
    { const auto p2 = API::InvokeGditPopCallerInfo(); ASSERT_TRUE(p2.has_value()); EXPECT_GE(*p2, 0); EXPECT_LE(*p2, 64); }
}

TEST(Func_Cap3_Gdi32Full, Group_09)
{
    RaiiBank bank;
    // gdi32full!GditPushCallerInfo
    CbNt::Testing::ExpectValEq(API::InvokeGditPushCallerInfo(FromBits<void*>(0ULL)), 1ULL, "GditPushCallerInfo[null]");
    { const auto pop1 = API::InvokeGditPopCallerInfo(); ASSERT_TRUE(pop1.has_value()); EXPECT_GE(*pop1, 0); }
    CbNt::Testing::ExpectValEq(API::InvokeGditPushCallerInfo(bank.Scratch<void*>(0U)), 1ULL, "GditPushCallerInfo[scratch]");
    { const auto pop2 = API::InvokeGditPopCallerInfo(); ASSERT_TRUE(pop2.has_value()); EXPECT_GE(*pop2, 0); }
    // gdi32full!GetArcDirection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetArcDirection(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "GetArcDirection[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetArcDirection(InvalidHwnd<HDC>()), 0x0ULL, false, 0x0U, "GetArcDirection[calib_invalid_handle_zero]");
    // gdi32full!GetAspectRatioFilterEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAspectRatioFilterEx(InvalidHwnd<HDC>(), bank.OutLen<SIZE*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "GetAspectRatioFilterEx[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetAspectRatioFilterEx(InvalidHwnd<HDC>(), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "GetAspectRatioFilterEx[calib_invalid_handle_zero]");
    // gdi32full!GetBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapAttributes(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetBitmapAttributes[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapAttributes(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x1ULL, false, 0x0U, "GetBitmapAttributes[calib_scalar_neg42]");
    // gdi32full!GetBitmapBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapBits(InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetBitmapBits[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapBits(InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetBitmapBits[calib_invalid_handle_zero]");
    // gdi32full!GetBitmapDimensionEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapDimensionEx(InvalidHwnd<HBITMAP>(), bank.OutLen<SIZE*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "GetBitmapDimensionEx[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBitmapDimensionEx(InvalidHwnd<HBITMAP>(), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "GetBitmapDimensionEx[calib_invalid_handle_zero]");
    // gdi32full!GetBoundsRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBoundsRect(InvalidHwnd<HDC>(), bank.Scratch<RECT*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetBoundsRect[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBoundsRect(InvalidHwnd<HDC>(), FromBits<RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetBoundsRect[calib_invalid_handle_zero]");
    // gdi32full!GetBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBrushAttributes(FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "GetBrushAttributes[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBrushAttributes(FromBits<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x1ULL, false, 0x0U, "GetBrushAttributes[calib_scalar_neg42]");
    // gdi32full!GetBrushOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBrushOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 64U)), 0x0ULL, false, 0x57U, "GetBrushOrgEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetBrushOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 32U)), 0x0ULL, false, 0x57U, "GetBrushOrgEx[calib_inv_h_sized32]");
    // gdi32full!GetCharABCWidthsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsA(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ABC*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharABCWidthsA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsA(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<ABC*>(3U)), 0x0ULL, false, 0x6U, "GetCharABCWidthsA[invalid_handle_scratch]");
    // gdi32full!GetCharABCWidthsFloatA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsFloatA(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharABCWidthsFloatA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsFloatA(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "GetCharABCWidthsFloatA[invalid_handle_scratch]");
    // gdi32full!GetCharABCWidthsFloatW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsFloatW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x6U, "GetCharABCWidthsFloatW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsFloatW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharABCWidthsFloatW[calib_invalid_handle_zero]");
    // gdi32full!GetCharABCWidthsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<ABC*>(3U)), 0x0ULL, false, 0x6U, "GetCharABCWidthsW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharABCWidthsW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<ABC*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharABCWidthsW[calib_invalid_handle_zero]");
    // gdi32full!GetCharWidth32A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidth32A(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidth32A[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidth32A(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidth32A[invalid_handle_scratch]");
    // gdi32full!GetCharWidth32W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidth32W(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidth32W[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidth32W(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidth32W[calib_invalid_handle_zero]");
    // gdi32full!GetCharWidthA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthA(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidthA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthA(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidthA[invalid_handle_scratch]");
    // gdi32full!GetCharWidthFloatA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthFloatA(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<float*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidthFloatA[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthFloatA(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<float*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidthFloatA[invalid_handle_scratch]");
    // gdi32full!GetCharWidthFloatW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthFloatW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<float*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidthFloatW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthFloatW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<float*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidthFloatW[calib_invalid_handle_zero]");
    // gdi32full!GetCharWidthW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::int32_t*>(3U)), 0x0ULL, false, 0x57U, "GetCharWidthW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharWidthW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetCharWidthW[calib_invalid_handle_zero]");
    // gdi32full!GetCharacterPlacementA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharacterPlacementA(InvalidHwnd<HDC>(), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetCharacterPlacementA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharacterPlacementA(InvalidHwnd<HDC>(), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetCharacterPlacementA[calib_invalid_handle_zero]");
    // gdi32full!GetCharacterPlacementW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharacterPlacementW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetCharacterPlacementW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCharacterPlacementW(InvalidHwnd<HDC>(), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetCharacterPlacementW[calib_invalid_handle_zero]");
    // gdi32full!GetClipBox
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipBox(InvalidHwnd<HDC>(), bank.Scratch<RECT*>(1U)), 0x0ULL, false, 0x0U, "GetClipBox[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipBox(InvalidHwnd<HDC>(), FromBits<RECT*>(0ULL)), 0x0ULL, false, 0x0U, "GetClipBox[calib_invalid_handle_zero]");
    // gdi32full!GetClipBoxImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipBoxImpl(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetClipBoxImpl[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipBoxImpl(InvalidHwnd<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetClipBoxImpl[calib_invalid_handle_zero]");
    // gdi32full!GetClipRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipRgn(InvalidHwnd<HDC>(), InvalidHwnd<HRGN>()), 0xFFFFFFFFULL, false, 0x57U, "GetClipRgn[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetClipRgn(InvalidHwnd<HDC>(), FromBits<HRGN>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetClipRgn[calib_invalid_handle_zero]");
    // gdi32full!GetCodePage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCodePage(FromBits<HDC>(0ULL)), 0x4E4ULL, false, 0x57U, "GetCodePage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCodePage(InvalidHwnd<HDC>()), 0x4E4ULL, false, 0x57U, "GetCodePage[calib_inv_h_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_10)
{
    RaiiBank bank;
    // gdi32full!GetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetColorAdjustment(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "GetColorAdjustment[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetColorAdjustment(InvalidHwnd<HDC>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "GetColorAdjustment[calib_invalid_handle_zero]");
    // gdi32full!GetColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetColorSpace(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x57U, "GetColorSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetColorSpace(InvalidHwnd<HDC>()), 0x0ULL, false, 0x57U, "GetColorSpace[calib_inv_h_zero]");
    // gdi32full!GetCurrentPositionEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPositionEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 64U)), 0x0ULL, false, 0x57U, "GetCurrentPositionEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetCurrentPositionEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 32U)), 0x0ULL, false, 0x57U, "GetCurrentPositionEx[calib_inv_h_sized32]");
    // gdi32full!GetDCBrushColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCBrushColor(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetDCBrushColor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCBrushColor(InvalidHwnd<HDC>()), 0xFFFFFFFFULL, false, 0x57U, "GetDCBrushColor[calib_inv_h_zero]");
    // gdi32full!GetDCDpiScaleValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCDpiScaleValue(InvalidHwnd<HDC>()), 0x1ULL, false, 0x0U, "GetDCDpiScaleValue[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCDpiScaleValue(FromBits<HDC>(0ULL)), 0x1ULL, false, 0x0U, "GetDCDpiScaleValue[calib_null_zero]");
    // gdi32full!GetDCOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCOrgEx(InvalidHwnd<HDC>(), bank.Scratch<POINT*>(1U)), 0x0ULL, false, 0x0U, "GetDCOrgEx[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCOrgEx(InvalidHwnd<HDC>(), FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x0U, "GetDCOrgEx[calib_invalid_handle_zero]");
    // gdi32full!GetDCPenColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCPenColor(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetDCPenColor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDCPenColor(InvalidHwnd<HDC>()), 0xFFFFFFFFULL, false, 0x57U, "GetDCPenColor[calib_inv_h_zero]");
    // gdi32full!GetDIBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDIBits(InvalidHwnd<HDC>(), InvalidHwnd<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 64U), bank.SizedStruct<void*>(5U, 64U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetDIBits[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDIBits(InvalidHwnd<HDC>(), InvalidHwnd<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<void*>(4U, 32U), bank.SizedStruct<void*>(5U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetDIBits[calib_inv_h_sized32]");
    // gdi32full!GetDeviceGammaRamp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceGammaRamp(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x7EU, "GetDeviceGammaRamp[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetDeviceGammaRamp(InvalidHwnd<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "GetDeviceGammaRamp[calib_invalid_handle_zero]");
    // gdi32full!GetETM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetETM(InvalidHwnd<HDC>(), bank.OutLen<void*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "GetETM[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetETM(InvalidHwnd<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetETM[calib_invalid_handle_zero]");
    // gdi32full!GetEUDCTimeStamp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEUDCTimeStamp(), 0x0ULL, false, 0x0U, "GetEUDCTimeStamp[calib_zero_arg]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEUDCTimeStamp(), 0x0ULL, false, 0x0U, "GetEUDCTimeStamp[zero_arg_idempotent_repeat]");
    // gdi32full!GetEnhMetaFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileA(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x5U, "GetEnhMetaFileA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7BU, "GetEnhMetaFileA[calib_empty_str]");
    // gdi32full!GetEnhMetaFileDescriptionA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileDescriptionA(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(2U)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFileDescriptionA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileDescriptionA(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<char*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFileDescriptionA[calib_invalid_handle_zero]");
    // gdi32full!GetEnhMetaFileDescriptionW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileDescriptionW(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(2U)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFileDescriptionW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileDescriptionW(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFileDescriptionW[calib_invalid_handle_zero]");
    // gdi32full!GetEnhMetaFileHeader
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileHeader(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<ENHMETAHEADER*>(2U)), 0x0ULL, false, 0x6U, "GetEnhMetaFileHeader[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileHeader(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<ENHMETAHEADER*>(0ULL)), 0x0ULL, false, 0x6U, "GetEnhMetaFileHeader[calib_invalid_handle_zero]");
    // gdi32full!GetEnhMetaFilePaletteEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFilePaletteEntries(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<PALETTEENTRY*>(2U)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFilePaletteEntries[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFilePaletteEntries(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<PALETTEENTRY*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFilePaletteEntries[calib_invalid_handle_zero]");
    // gdi32full!GetEnhMetaFilePixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFilePixelFormat(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFilePixelFormat[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFilePixelFormat(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetEnhMetaFilePixelFormat[calib_invalid_handle_zero]");
    // gdi32full!GetEnhMetaFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileW(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x5U, "GetEnhMetaFileW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetEnhMetaFileW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x7BU, "GetEnhMetaFileW[calib_empty_str]");
    // gdi32full!GetFontAssocStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontAssocStatus(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetFontAssocStatus[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontAssocStatus(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42)))), 0x0ULL, false, 0x0U, "GetFontAssocStatus[calib_scalar_neg42]");
    // gdi32full!GetFontData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontData(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFontData[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontData(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFontData[calib_invalid_handle_zero]");
    // gdi32full!GetFontDataImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontDataImpl(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFontDataImpl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontDataImpl(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "GetFontDataImpl[calib_null_zero]");
    // gdi32full!GetFontFileData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFontFileData[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint64_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "GetFontFileData[calib_scratch_zero_len]");
    // gdi32full!GetFontFileInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontFileInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint64_t*>(4U)), 0x0ULL, false, 0x57U, "GetFontFileInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontFileInfo(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetFontFileInfo[calib_null_zero]");
    // gdi32full!GetFontRealizationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontRealizationInfo(InvalidHwnd<HDC>(), bank.SizedStruct<std::uint32_t*>(1U, 64U)), 0x0ULL, false, 0x0U, "GetFontRealizationInfo[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontRealizationInfo(InvalidHwnd<HDC>(), bank.SizedStruct<std::uint32_t*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetFontRealizationInfo[calib_inv_h_sized32]");
    // gdi32full!GetFontResourceInfoW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontResourceInfoW(bank.Scratch<wchar_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "GetFontResourceInfoW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetFontResourceInfoW(bank.Scratch<wchar_t*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "GetFontResourceInfoW[alt_flags_invalid]");
}

TEST(Func_Cap3_Gdi32Full, Group_11)
{
    RaiiBank bank;
    // gdi32full!GetGlyphOutlineWow
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGlyphOutlineWow(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<const void*>(6U)), 0xFFFFFFFFULL, false, 0x57U, "GetGlyphOutlineWow[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGlyphOutlineWow(bank.SizedStruct<void*>(0U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(5U, 32U), bank.SizedStruct<const void*>(6U, 32U)), 0xFFFFFFFFULL, false, 0x57U, "GetGlyphOutlineWow[calib_typed_sized32]");
    // gdi32full!GetGraphicsMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGraphicsMode(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GetGraphicsMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetGraphicsMode(InvalidHwnd<HDC>()), 0x0ULL, false, 0x0U, "GetGraphicsMode[calib_inv_h_zero]");
    // gdi32full!GetHFONT
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHFONT(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('7'))), 0x0ULL, false, 0x0U, "GetHFONT[calib_scalar_ch_7]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetHFONT(FromBits<std::uintptr_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "GetHFONT[calib_scalar_ch_a]");
    // gdi32full!GetICMProfileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetICMProfileA(InvalidHandle<HDC>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x57U, "GetICMProfileA[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetICMProfileA(InvalidHwnd<HDC>(), FromBits<std::uint32_t*>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x57U, "GetICMProfileA[calib_invalid_handle_zero]");
    // gdi32full!GetICMProfileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetICMProfileW(InvalidHandle<HDC>(), bank.OutLen<std::uint32_t*>(1U, 0ULL), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x57U, "GetICMProfileW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetICMProfileW(InvalidHwnd<HDC>(), FromBits<std::uint32_t*>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "GetICMProfileW[calib_invalid_handle_zero]");
    // gdi32full!GetLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLayout(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "GetLayout[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLayout(InvalidHwnd<HDC>()), 0xFFFFFFFFULL, false, 0x57U, "GetLayout[calib_inv_h_zero]");
    // gdi32full!GetLogColorSpaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogColorSpaceA(InvalidHandle<HCOLORSPACE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetLogColorSpaceA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogColorSpaceA(InvalidHandle<HCOLORSPACE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetLogColorSpaceA[calib_invalid_handle_zero]");
    // gdi32full!GetLogColorSpaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogColorSpaceW(InvalidHandle<HCOLORSPACE>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetLogColorSpaceW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetLogColorSpaceW(InvalidHandle<HCOLORSPACE>(), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x7AU, "GetLogColorSpaceW[calib_invalid_handle_zero]");
    // gdi32full!GetMetaFileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileA(FromPtr<const char*>(kAlphaAnsi)), 0x0ULL, false, 0x5U, "GetMetaFileA[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileA(FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x7BU, "GetMetaFileA[calib_empty_str]");
    // gdi32full!GetMetaFileBitsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileBitsEx(InvalidHandle<HMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "GetMetaFileBitsEx[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileBitsEx(InvalidHandle<HMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GetMetaFileBitsEx[calib_invalid_handle_zero]");
    // gdi32full!GetMetaFileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileW(FromPtr<const wchar_t*>(kAlphaWide)), 0x0ULL, false, 0x5U, "GetMetaFileW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetMetaFileW(FromPtr<const wchar_t*>(kEmptyWide)), 0x0ULL, false, 0x7BU, "GetMetaFileW[calib_empty_str]");
    // gdi32full!GetNearestColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNearestColor(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetNearestColor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNearestColor(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetNearestColor[calib_invalid_handle_zero]");
    // gdi32full!GetNearestPaletteIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNearestPaletteIndex(FromBits<HPALETTE>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetNearestPaletteIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetNearestPaletteIndex(InvalidHwnd<HPALETTE>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetNearestPaletteIndex[calib_invalid_handle_zero]");
    // gdi32full!GetObjectA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetObjectA(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetObjectA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetObjectA(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetObjectA[calib_invalid_handle_scratch]");
    // gdi32full!GetObjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetObjectW(FromBits<HANDLE>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetObjectW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetObjectW(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetObjectW[calib_invalid_handle_scratch]");
    // gdi32full!GetOutlineTextMetricsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOutlineTextMetricsW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x6U, "GetOutlineTextMetricsW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetOutlineTextMetricsW(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "GetOutlineTextMetricsW[calib_invalid_handle_zero]");
    // gdi32full!GetPaletteEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPaletteEntries(InvalidHwnd<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<PALETTEENTRY*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "GetPaletteEntries[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPaletteEntries(InvalidHwnd<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<PALETTEENTRY*>(0ULL)), 0x0ULL, false, 0x6U, "GetPaletteEntries[calib_invalid_handle_zero]");
    // gdi32full!GetPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPath(InvalidHwnd<HDC>(), bank.Scratch<POINT*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetPath[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPath(InvalidHwnd<HDC>(), FromBits<POINT*>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetPath[calib_invalid_handle_zero]");
    // gdi32full!GetPolyFillMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPolyFillMode(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GetPolyFillMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetPolyFillMode(InvalidHwnd<HDC>()), 0x0ULL, false, 0x0U, "GetPolyFillMode[calib_inv_h_zero]");
    // gdi32full!GetRandomRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRandomRgn(InvalidHwnd<HDC>(), InvalidHwnd<HRGN>(), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetRandomRgn[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetRandomRgn(InvalidHwnd<HDC>(), FromBits<HRGN>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetRandomRgn[calib_invalid_handle_zero]");
    // gdi32full!GetStretchBltMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStretchBltMode(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "GetStretchBltMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStretchBltMode(InvalidHwnd<HDC>()), 0x0ULL, false, 0x0U, "GetStretchBltMode[calib_inv_h_zero]");
    // gdi32full!GetStringBitmapA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringBitmapA(FromBits<std::uintptr_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStringBitmapA[calib_empty_str]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetStringBitmapA(FromBits<std::uintptr_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "GetStringBitmapA[calib_null_zero]");
    // gdi32full!GetTextAlign
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextAlign(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "GetTextAlign[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextAlign(InvalidHwnd<HDC>()), 0xFFFFFFFFULL, false, 0x0U, "GetTextAlign[calib_inv_h_zero]");
    // gdi32full!GetTextCharacterExtra
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextCharacterExtra(FromBits<HDC>(0ULL)), 0x80000000ULL, false, 0x0U, "GetTextCharacterExtra[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextCharacterExtra(InvalidHwnd<HDC>()), 0x80000000ULL, false, 0x0U, "GetTextCharacterExtra[calib_inv_h_zero]");
    // gdi32full!GetTextExtentExPointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentExPointW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.Scratch<std::int32_t*>(5U), bank.OutLen<SIZE*>(6U, 0ULL)), 0x1ULL, false, 0x0U, "GetTextExtentExPointW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentExPointW(InvalidHwnd<HDC>(), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "GetTextExtentExPointW[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_12)
{
    RaiiBank bank;
    // gdi32full!GetTextExtentExPointWPri
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentExPointWPri(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetTextExtentExPointWPri[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentExPointWPri(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetTextExtentExPointWPri[calib_scalar_neg42]");
    // gdi32full!GetTextExtentPoint32A
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPoint32A(InvalidHwnd<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 64U)), 0x0ULL, false, 0x57U, "GetTextExtentPoint32A[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPoint32A(InvalidHwnd<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 32U)), 0x0ULL, false, 0x57U, "GetTextExtentPoint32A[calib_inv_h_sized32]");
    // gdi32full!GetTextExtentPoint32W
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPoint32W(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 64U)), 0x0ULL, false, 0x6U, "GetTextExtentPoint32W[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPoint32W(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 32U)), 0x0ULL, false, 0x6U, "GetTextExtentPoint32W[calib_inv_h_sized32]");
    // gdi32full!GetTextExtentPointA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPointA(InvalidHwnd<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 64U)), 0x0ULL, false, 0x57U, "GetTextExtentPointA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPointA(InvalidHwnd<HDC>(), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 32U)), 0x0ULL, false, 0x57U, "GetTextExtentPointA[calib_inv_h_sized32]");
    // gdi32full!GetTextExtentPointW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPointW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 64U)), 0x0ULL, false, 0x6U, "GetTextExtentPointW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextExtentPointW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<SIZE*>(3U, 32U)), 0x0ULL, false, 0x6U, "GetTextExtentPointW[calib_inv_h_sized32]");
    // gdi32full!GetTextFaceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceA(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), bank.Scratch<char*>(2U)), 0x0ULL, false, 0x57U, "GetTextFaceA[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceA(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x0U, "GetTextFaceA[calib_invalid_handle_zero]");
    // gdi32full!GetTextFaceAliasW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceAliasW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetTextFaceAliasW[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceAliasW(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "GetTextFaceAliasW[calib_scalar_neg42]");
    // gdi32full!GetTextFaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceW(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), bank.Scratch<wchar_t*>(2U)), 0x0ULL, false, 0x57U, "GetTextFaceW[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextFaceW(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "GetTextFaceW[calib_invalid_handle_zero]");
    // gdi32full!GetTextMetricsA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsA(InvalidHwnd<HDC>(), bank.SizedStruct<TEXTMETRICA*>(1U, 64U)), 0x0ULL, false, 0x0U, "GetTextMetricsA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsA(InvalidHwnd<HDC>(), bank.SizedStruct<TEXTMETRICA*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetTextMetricsA[calib_inv_h_sized32]");
    // gdi32full!GetTextMetricsAImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsAImpl(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "GetTextMetricsAImpl[calib_typed_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsAImpl(bank.SizedStruct<void*>(0U, 32U), bank.SizedStruct<void*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetTextMetricsAImpl[calib_typed_sized32]");
    // gdi32full!GetTextMetricsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsW(InvalidHwnd<HDC>(), bank.SizedStruct<TEXTMETRICW*>(1U, 64U)), 0x0ULL, false, 0x0U, "GetTextMetricsW[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTextMetricsW(InvalidHwnd<HDC>(), bank.SizedStruct<TEXTMETRICW*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetTextMetricsW[calib_inv_h_sized32]");
    // gdi32full!GetTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTransform(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "GetTransform[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetTransform(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "GetTransform[calib_invalid_handle_zero]");
    // gdi32full!GetViewportExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetViewportExtEx(InvalidHwnd<HDC>(), bank.OutLen<SIZE*>(1U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetViewportExtEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetViewportExtEx(InvalidHwnd<HDC>(), bank.OutLen<SIZE*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "GetViewportExtEx[calib_inv_h_sized32]");
    // gdi32full!GetViewportOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetViewportOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 64U)), 0x0ULL, false, 0x0U, "GetViewportOrgEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetViewportOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetViewportOrgEx[calib_inv_h_sized32]");
    // gdi32full!GetWinMetaFileBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWinMetaFileBits(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>()), 0x0ULL, false, 0x57U, "GetWinMetaFileBits[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWinMetaFileBits(InvalidHandle<HENHMETAFILE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HDC>(0ULL)), 0x0ULL, false, 0x57U, "GetWinMetaFileBits[calib_invalid_handle_zero]");
    // gdi32full!GetWindowExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowExtEx(InvalidHwnd<HDC>(), bank.OutLen<SIZE*>(1U, kScratchBytes)), 0x0ULL, false, 0x0U, "GetWindowExtEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowExtEx(InvalidHwnd<HDC>(), bank.OutLen<SIZE*>(1U, 0ULL)), 0x0ULL, false, 0x0U, "GetWindowExtEx[calib_inv_h_sized32]");
    // gdi32full!GetWindowOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 64U)), 0x0ULL, false, 0x0U, "GetWindowOrgEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWindowOrgEx(InvalidHwnd<HDC>(), bank.SizedStruct<POINT*>(1U, 32U)), 0x0ULL, false, 0x0U, "GetWindowOrgEx[calib_inv_h_sized32]");
    // gdi32full!GetWorldTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWorldTransform(InvalidHwnd<HDC>(), bank.Scratch<XFORM*>(1U)), 0x0ULL, false, 0x0U, "GetWorldTransform[calib_invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeGetWorldTransform(InvalidHwnd<HDC>(), FromBits<XFORM*>(0ULL)), 0x0ULL, false, 0x0U, "GetWorldTransform[calib_invalid_handle_zero]");
    // gdi32full!IcmReleaseCachedColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIcmReleaseCachedColorSpace(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "IcmReleaseCachedColorSpace[null_zero]");
    // gdi32full!InternalDeleteDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalDeleteDC(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "InternalDeleteDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInternalDeleteDC(InvalidHwnd<HDC>()), 0x0ULL, false, 0x6U, "InternalDeleteDC[calib_inv_h_zero]");
    // gdi32full!IntersectClipRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntersectClipRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "IntersectClipRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntersectClipRect(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "IntersectClipRect[null_zero]");
    // gdi32full!IntersectClipRectImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntersectClipRectImpl(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "IntersectClipRectImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIntersectClipRectImpl(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "IntersectClipRectImpl[null_zero]");
    // gdi32full!InvertRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvertRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "InvertRgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeInvertRgn(InvalidHwnd<HDC>(), InvalidHwnd<HRGN>()), 0x0ULL, false, 0x6U, "InvertRgn[calib_inv_h_zero]");
    // gdi32full!IsValidEnhMetaRecord
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidEnhMetaRecord(FromBits<std::uintptr_t>(1ULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "IsValidEnhMetaRecord[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidEnhMetaRecord(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "IsValidEnhMetaRecord[alt_flags_invalid]");
    // gdi32full!IsValidEnhMetaRecordOffExt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidEnhMetaRecordOffExt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "IsValidEnhMetaRecordOffExt[calib_scratch_cap_256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeIsValidEnhMetaRecordOffExt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "IsValidEnhMetaRecordOffExt[calib_scratch_zero_len]");
}

TEST(Func_Cap3_Gdi32Full, Group_13)
{
    RaiiBank bank;
    // gdi32full!LPtoDP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLPtoDP(FromBits<HDC>(0ULL), FromBits<POINT*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "LPtoDP[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLPtoDP(InvalidHwnd<HDC>(), bank.Scratch<POINT*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "LPtoDP[calib_invalid_handle_scratch]");
    // gdi32full!LineDDA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLineDDA(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(1ULL)), 0x0ULL, false, 0x0U, "LineDDA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLineDDA(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "LineDDA[alt_flags_invalid]");
    // gdi32full!LineToImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLineToImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "LineToImpl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLineToImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "LineToImpl[invalid_handle_scratch]");
    // gdi32full!LpkExtTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkExtTextOut(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 64U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::int32_t*>(7U, 64U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "LpkExtTextOut[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkExtTextOut(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(4U, 32U), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), bank.SizedStruct<std::int32_t*>(7U, 32U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "LpkExtTextOut[calib_inv_h_sized32]");
    // gdi32full!LpkGetTextExtentExPoint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkGetTextExtentExPoint(FromBits<HDC>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LpkGetTextExtentExPoint[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkGetTextExtentExPoint(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(4U), bank.Scratch<std::int32_t*>(5U), bank.OutLen<void*>(6U, 0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "LpkGetTextExtentExPoint[calib_invalid_handle_scratch]");
    // gdi32full!LpkInitialize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkInitialize(FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "LpkInitialize[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkInitialize(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x1ULL, false, 0x0U, "LpkInitialize[alt_flags_invalid]");
    // gdi32full!LpkPSMTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkPSMTextOut(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LpkPSMTextOut[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkPSMTextOut(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LpkPSMTextOut[calib_invalid_handle_scratch]");
    // gdi32full!LpkPresent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkPresent(), 0x0ULL, false, 0x0U, "LpkPresent[zero_arg_idempotent]");
    // gdi32full!LpkTabbedTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkTabbedTextOut(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(6U, 64U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LpkTabbedTextOut[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkTabbedTextOut(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint32_t*>(6U, 32U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "LpkTabbedTextOut[calib_inv_h_sized32]");
    // gdi32full!LpkUseGDIWidthCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkUseGDIWidthCache(bank.LiveDc<HDC>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int16_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "LpkUseGDIWidthCache[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeLpkUseGDIWidthCache(InvalidHandle<HDC>(), bank.Scratch<char*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int16_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "LpkUseGDIWidthCache[invalid_handle_scratch]");
    // gdi32full!MF_DeleteObjectHelper
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMF_DeleteObjectHelper(FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "MF_DeleteObjectHelper[null_zero]");
    // gdi32full!MaskBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMaskBlt(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MaskBlt[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMaskBlt(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "MaskBlt[calib_inv_h_zero]");
    // gdi32full!MirrorRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMirrorRgn(FromBits<HWND>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "MirrorRgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMirrorRgn(InvalidHwnd<HWND>(), InvalidHwnd<HRGN>()), 0x0ULL, false, 0x0U, "MirrorRgn[calib_invalid_handle_scratch]");
    // gdi32full!ModerncoreCreateICW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModerncoreCreateICW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ModerncoreCreateICW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModerncoreCreateICW(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "ModerncoreCreateICW[alt_flags_invalid]");
    // gdi32full!ModerncoreDeleteDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModerncoreDeleteDC(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "ModerncoreDeleteDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModerncoreDeleteDC(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "ModerncoreDeleteDC[null_ptr_flag1]");
    // gdi32full!ModerncoreGdiInit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModerncoreGdiInit(), 0x0ULL, false, 0x0U, "ModerncoreGdiInit[zero_arg_idempotent]");
    // gdi32full!ModifyWorldTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModifyWorldTransform(InvalidHwnd<HDC>(), bank.SizedStruct<const XFORM*>(1U, 64U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ModifyWorldTransform[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeModifyWorldTransform(InvalidHwnd<HDC>(), bank.SizedStruct<const XFORM*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "ModifyWorldTransform[calib_inv_h_sized32]");
    // gdi32full!MoveToExImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMoveToExImpl(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 64U)), 0x0ULL, false, 0x6U, "MoveToExImpl[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeMoveToExImpl(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 32U)), 0x0ULL, false, 0x6U, "MoveToExImpl[calib_inv_h_sized32]");
    // gdi32full!NamedEscape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedEscape(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000002ULL, false, 0x0U, "NamedEscape[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNamedEscape(FromBits<std::uintptr_t>(0ULL), FromPtr<const wchar_t*>(kAlphaWide), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), bank.Scratch<void*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xC0000002ULL, false, 0x0U, "NamedEscape[sized_scratch_buf]");
    // gdi32full!NtGdiAbortDoc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAbortDoc(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAbortDoc[null_zero]");
    // gdi32full!NtGdiAbortPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAbortPath(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAbortPath[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAbortPath(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiAbortPath[null_ptr_flag1]");
    // gdi32full!NtGdiAddEmbFontToDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddEmbFontToDC(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddEmbFontToDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddEmbFontToDC(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddEmbFontToDC[null_zero]");
    // gdi32full!NtGdiAddFontMemResourceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddFontMemResourceEx(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontMemResourceEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddFontMemResourceEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontMemResourceEx[null_ptr_flag1]");
    // gdi32full!NtGdiAddFontResourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddFontResourceW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiAddFontResourceW[calib_nonexistent_path]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddFontResourceW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddFontResourceW[calib_null_zero]");
    // gdi32full!NtGdiAddRemoteFontToDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddRemoteFontToDC(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteFontToDC[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddRemoteFontToDC(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteFontToDC[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_14)
{
    RaiiBank bank;
    // gdi32full!NtGdiAddRemoteMMInstanceToDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddRemoteMMInstanceToDC(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteMMInstanceToDC[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAddRemoteMMInstanceToDC(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiAddRemoteMMInstanceToDC[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiAlphaBlend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAlphaBlend(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiAlphaBlend[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAlphaBlend(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiAlphaBlend[alt_flags_invalid]");
    // gdi32full!NtGdiAngleArc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAngleArc(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiAngleArc[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiAngleArc(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiAngleArc[alt_flags_invalid]");
    // gdi32full!NtGdiArcInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiArcInternal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiArcInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiArcInternal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiArcInternal[alt_flags_invalid]");
    // gdi32full!NtGdiBRUSHOBJ_DeleteRbrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_DeleteRbrush(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_DeleteRbrush[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_DeleteRbrush(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_DeleteRbrush[null_ptr_flag1]");
    // gdi32full!NtGdiBRUSHOBJ_hGetColorTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_hGetColorTransform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_hGetColorTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_hGetColorTransform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_hGetColorTransform[null_zero]");
    // gdi32full!NtGdiBRUSHOBJ_pvAllocRbrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvAllocRbrush[null_zero]");
    // gdi32full!NtGdiBRUSHOBJ_pvGetRbrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_pvGetRbrush(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvGetRbrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_pvGetRbrush(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_pvGetRbrush[null_zero]");
    // gdi32full!NtGdiBRUSHOBJ_ulGetBrushColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_ulGetBrushColor[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiBRUSHOBJ_ulGetBrushColor[null_zero]");
    // gdi32full!NtGdiBeginGdiRendering
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBeginGdiRendering(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiBeginGdiRendering[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBeginGdiRendering(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiBeginGdiRendering[alt_flags_invalid]");
    // gdi32full!NtGdiBitBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBitBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiBitBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiBitBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiBitBlt[alt_flags_invalid]");
    // gdi32full!NtGdiCLIPOBJ_bEnum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_bEnum(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_bEnum[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_bEnum(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_bEnum[invalid_handle_scratch]");
    // gdi32full!NtGdiCLIPOBJ_cEnumStart
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_cEnumStart(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiCLIPOBJ_cEnumStart[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_cEnumStart(FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiCLIPOBJ_cEnumStart[null_ptr_flag1]");
    // gdi32full!NtGdiCLIPOBJ_ppoGetPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_ppoGetPath(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_ppoGetPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCLIPOBJ_ppoGetPath(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCLIPOBJ_ppoGetPath[null_zero]");
    // gdi32full!NtGdiChangeGhostFont
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiChangeGhostFont(FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiChangeGhostFont[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiChangeGhostFont(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiChangeGhostFont[alt_flags_1]");
    // gdi32full!NtGdiCheckBitmapBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCheckBitmapBits(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiCheckBitmapBits[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCheckBitmapBits(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiCheckBitmapBits[alt_flags_invalid]");
    // gdi32full!NtGdiClearBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiClearBitmapAttributes(InvalidHandle<HBITMAP>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBitmapAttributes[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiClearBitmapAttributes(FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBitmapAttributes[null_zero]");
    // gdi32full!NtGdiClearBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiClearBrushAttributes(FromBits<HBRUSH>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBrushAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiClearBrushAttributes(FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiClearBrushAttributes[null_zero]");
    // gdi32full!NtGdiColorCorrectPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiColorCorrectPalette(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiColorCorrectPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiColorCorrectPalette(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiColorCorrectPalette[alt_flags_invalid]");
    // gdi32full!NtGdiCombineTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCombineTransform(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<const void*>(2U, 256U)), 0x1ULL, false, 0x0U, "NtGdiCombineTransform[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCombineTransform(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<const void*>(2U)), 0x1ULL, false, 0x0U, "NtGdiCombineTransform[invalid_handle_scratch]");
    // gdi32full!NtGdiComputeXformCoefficients
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiComputeXformCoefficients(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiComputeXformCoefficients[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiComputeXformCoefficients(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiComputeXformCoefficients[null_zero]");
    // gdi32full!NtGdiConfigureOPMProtectedOutput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiConfigureOPMProtectedOutput(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const void*>(3U, 256U)), 0xC01E050CULL, false, 0x0U, "NtGdiConfigureOPMProtectedOutput[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiConfigureOPMProtectedOutput(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), FromBits<std::size_t>(0ULL), bank.Scratch<const void*>(3U)), 0xC01E050CULL, false, 0x0U, "NtGdiConfigureOPMProtectedOutput[invalid_handle_scratch]");
    // gdi32full!NtGdiConvertMetafileRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiConvertMetafileRect(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiConvertMetafileRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiConvertMetafileRect(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiConvertMetafileRect[null_zero]");
    // gdi32full!NtGdiCreateBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmap(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateBitmap[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmap(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateBitmap[null_zero]");
    // gdi32full!NtGdiCreateBitmapFromDxSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmapFromDxSurface(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateBitmapFromDxSurface[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmapFromDxSurface(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateBitmapFromDxSurface[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_15)
{
    RaiiBank bank;
    // gdi32full!NtGdiCreateBitmapFromDxSurface2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmapFromDxSurface2(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateBitmapFromDxSurface2[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateBitmapFromDxSurface2(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateBitmapFromDxSurface2[null_zero]");
    // gdi32full!NtGdiCreateClientObj
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateClientObj(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateClientObj[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateClientObj(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateClientObj[alt_flags_invalid]");
    // gdi32full!NtGdiCreateColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateColorSpace(FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateColorSpace[null_zero]");
    // gdi32full!NtGdiCreateCompatibleBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateCompatibleBitmap(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateCompatibleBitmap[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateCompatibleBitmap(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateCompatibleBitmap[invalid_handle_scratch]");
    // gdi32full!NtGdiCreateCompatibleDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateCompatibleDC(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiCreateCompatibleDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateCompatibleDC(FromBits<HDC>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateCompatibleDC[arg0_one]");
    // gdi32full!NtGdiCreateDIBBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateDIBBrush(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBBrush[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateDIBBrush(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBBrush[alt_flags_invalid]");
    // gdi32full!NtGdiCreateDIBSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateDIBSection(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateDIBSection[null_zero]");
    // gdi32full!NtGdiCreateDIBitmapInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateDIBitmapInternal(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateDIBitmapInternal[null_zero]");
    // gdi32full!NtGdiCreateHatchBrushInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateHatchBrushInternal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateHatchBrushInternal[alt_flags_invalid]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateHatchBrushInternal(FromBits<std::uintptr_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(-42))), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateHatchBrushInternal[arg0_neg42]");
    // gdi32full!NtGdiCreateMetafileDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateMetafileDC(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiCreateMetafileDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateMetafileDC(FromBits<HDC>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateMetafileDC[arg0_one]");
    // gdi32full!NtGdiCreateOPMProtectedOutput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateOPMProtectedOutput(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "NtGdiCreateOPMProtectedOutput[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateOPMProtectedOutput(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC01E05E4ULL, false, 0x0U, "NtGdiCreateOPMProtectedOutput[null_zero]");
    // gdi32full!NtGdiCreateOPMProtectedOutputs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateOPMProtectedOutputs(FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), FromBits<void*>(0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiCreateOPMProtectedOutputs[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateOPMProtectedOutputs(bank.Scratch<const void*>(0U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.OutLen<std::uint32_t*>(3U, 0ULL), bank.Scratch<void*>(4U)), 0xC01E05E1ULL, false, 0x0U, "NtGdiCreateOPMProtectedOutputs[invalid_handle_scratch]");
    // gdi32full!NtGdiCreatePaletteInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreatePaletteInternal(FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePaletteInternal[null_zero]");
    // gdi32full!NtGdiCreatePatternBrushInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreatePatternBrushInternal(InvalidHandle<HBITMAP>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePatternBrushInternal[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreatePatternBrushInternal(FromBits<HBITMAP>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePatternBrushInternal[null_zero]");
    // gdi32full!NtGdiCreatePen
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreatePen(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePen[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreatePen(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreatePen[alt_flags_invalid]");
    // gdi32full!NtGdiCreateServerMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateServerMetaFile(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateServerMetaFile[null_zero]");
    // gdi32full!NtGdiCreateSessionMappedDIBSection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateSessionMappedDIBSection(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiCreateSessionMappedDIBSection[null_zero]");
    // gdi32full!NtGdiCreateSolidBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateSolidBrush(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiCreateSolidBrush[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiCreateSolidBrush(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiCreateSolidBrush[alt_flags_invalid]");
    // gdi32full!NtGdiD3dContextCreate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextCreate(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextCreate[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextCreate(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextCreate[alt_flags_invalid]");
    // gdi32full!NtGdiD3dContextDestroy
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextDestroy(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextDestroy[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextDestroy(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextDestroy[null_ptr_flag1]");
    // gdi32full!NtGdiD3dContextDestroyAll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextDestroyAll(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextDestroyAll[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dContextDestroyAll(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dContextDestroyAll[null_ptr_flag1]");
    // gdi32full!NtGdiD3dDrawPrimitives2
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dDrawPrimitives2(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dDrawPrimitives2[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dDrawPrimitives2(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiD3dDrawPrimitives2[alt_flags_invalid]");
    // gdi32full!NtGdiD3dValidateTextureStageState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dValidateTextureStageState(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiD3dValidateTextureStageState[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiD3dValidateTextureStageState(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiD3dValidateTextureStageState[alt_flags_invalid]");
    // gdi32full!NtGdiDDCCIGetCapabilitiesString
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetCapabilitiesString(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetCapabilitiesString[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetCapabilitiesString(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetCapabilitiesString[alt_flags_invalid]");
    // gdi32full!NtGdiDDCCIGetCapabilitiesStringLength
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetCapabilitiesStringLength(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetCapabilitiesStringLength[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetCapabilitiesStringLength(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetCapabilitiesStringLength[invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_16)
{
    RaiiBank bank;
    // gdi32full!NtGdiDDCCIGetTimingReport
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetTimingReport(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetTimingReport[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetTimingReport(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetTimingReport[invalid_handle_scratch]");
    // gdi32full!NtGdiDDCCIGetVCPFeature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetVCPFeature(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetVCPFeature[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCIGetVCPFeature(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCIGetVCPFeature[invalid_handle_scratch]");
    // gdi32full!NtGdiDDCCISaveCurrentSettings
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCISaveCurrentSettings(FromBits<std::uint32_t>(1ULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCISaveCurrentSettings[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCISaveCurrentSettings(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCISaveCurrentSettings[alt_flags_invalid]");
    // gdi32full!NtGdiDDCCISetVCPFeature
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCISetVCPFeature(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCISetVCPFeature[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDDCCISetVCPFeature(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDDCCISetVCPFeature[alt_flags_invalid]");
    // gdi32full!NtGdiDdAddAttachedSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAddAttachedSurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdAddAttachedSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAddAttachedSurface(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdAddAttachedSurface[alt_flags_invalid]");
    // gdi32full!NtGdiDdAlphaBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAlphaBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdAlphaBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAlphaBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdAlphaBlt[alt_flags_invalid]");
    // gdi32full!NtGdiDdAttachSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAttachSurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdAttachSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdAttachSurface(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdAttachSurface[alt_flags_invalid]");
    // gdi32full!NtGdiDdBeginMoCompFrame
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdBeginMoCompFrame(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdBeginMoCompFrame[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdBeginMoCompFrame(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdBeginMoCompFrame[alt_flags_invalid]");
    // gdi32full!NtGdiDdBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdBlt[alt_flags_invalid]");
    // gdi32full!NtGdiDdCanCreateD3DBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCanCreateD3DBuffer(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCanCreateD3DBuffer[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCanCreateD3DBuffer(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCanCreateD3DBuffer[alt_flags_invalid]");
    // gdi32full!NtGdiDdCanCreateSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCanCreateSurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCanCreateSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCanCreateSurface(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCanCreateSurface[alt_flags_invalid]");
    // gdi32full!NtGdiDdColorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdColorControl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdColorControl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdColorControl(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdColorControl[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateD3DBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateD3DBuffer(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateD3DBuffer[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateD3DBuffer(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateD3DBuffer[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateDirectDrawObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateDirectDrawObject(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateDirectDrawObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateDirectDrawObject(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateDirectDrawObject[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateFullscreenSprite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateFullscreenSprite(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U), bank.SizedStruct<HDC*>(3U, 256U)), 0xC000000DULL, false, 0x0U, "NtGdiDdCreateFullscreenSprite[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateFullscreenSprite(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<HDC*>(3U)), 0xC000000DULL, false, 0x0U, "NtGdiDdCreateFullscreenSprite[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDdCreateMoComp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateMoComp(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateMoComp[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateMoComp(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateMoComp[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurface(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurface[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateSurfaceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurfaceEx(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurfaceEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurfaceEx(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurfaceEx[alt_flags_invalid]");
    // gdi32full!NtGdiDdCreateSurfaceObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurfaceObject(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurfaceObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdCreateSurfaceObject(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdCreateSurfaceObject[alt_flags_invalid]");
    // gdi32full!NtGdiDdDeleteDirectDrawObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDeleteDirectDrawObject(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDeleteDirectDrawObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDeleteDirectDrawObject(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDeleteDirectDrawObject[null_ptr_flag1]");
    // gdi32full!NtGdiDdDeleteSurfaceObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDeleteSurfaceObject(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDeleteSurfaceObject[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDeleteSurfaceObject(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDeleteSurfaceObject[null_ptr_flag1]");
    // gdi32full!NtGdiDdDestroyD3DBuffer
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyD3DBuffer(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroyD3DBuffer[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyD3DBuffer(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroyD3DBuffer[null_ptr_flag1]");
    // gdi32full!NtGdiDdDestroyFullscreenSprite
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyFullscreenSprite(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U)), 0xC000000DULL, false, 0x0U, "NtGdiDdDestroyFullscreenSprite[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyFullscreenSprite(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 32U)), 0xC000000DULL, false, 0x0U, "NtGdiDdDestroyFullscreenSprite[calib_inv_h_sized32]");
    // gdi32full!NtGdiDdDestroyMoComp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyMoComp(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroyMoComp[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroyMoComp(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroyMoComp[null_ptr_flag1]");
    // gdi32full!NtGdiDdDestroySurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroySurface(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroySurface[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdDestroySurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdDestroySurface[null_ptr_flag1]");
}

TEST(Func_Cap3_Gdi32Full, Group_17)
{
    RaiiBank bank;
    // gdi32full!NtGdiDdEndMoCompFrame
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdEndMoCompFrame(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdEndMoCompFrame[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdEndMoCompFrame(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdEndMoCompFrame[alt_flags_invalid]");
    // gdi32full!NtGdiDdFlip
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdFlip(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdFlip[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdFlip(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdFlip[alt_flags_invalid]");
    // gdi32full!NtGdiDdFlipToGDISurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdFlipToGDISurface(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdFlipToGDISurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdFlipToGDISurface(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdFlipToGDISurface[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetAvailDriverMemory
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetAvailDriverMemory(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetAvailDriverMemory[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetAvailDriverMemory(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetAvailDriverMemory[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetBltStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetBltStatus(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetBltStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetBltStatus(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetBltStatus[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDC(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDC[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDC(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDC[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetDriverInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDriverInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDriverInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDriverInfo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDriverInfo[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetDriverState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDriverState(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDriverState[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDriverState(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDriverState[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetDxHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDxHandle(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDxHandle[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetDxHandle(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetDxHandle[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetFlipStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetFlipStatus(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetFlipStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetFlipStatus(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetFlipStatus[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetInternalMoCompInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetInternalMoCompInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetInternalMoCompInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetInternalMoCompInfo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetInternalMoCompInfo[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetMoCompBuffInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompBuffInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompBuffInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompBuffInfo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompBuffInfo[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetMoCompFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompFormats(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompFormats[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompFormats(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompFormats[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetMoCompGuids
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompGuids(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompGuids[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetMoCompGuids(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetMoCompGuids[alt_flags_invalid]");
    // gdi32full!NtGdiDdGetScanLine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetScanLine(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetScanLine[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdGetScanLine(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdGetScanLine[alt_flags_invalid]");
    // gdi32full!NtGdiDdLock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdLock(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdLock[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdLock(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdLock[null_ptr_flag1]");
    // gdi32full!NtGdiDdLockD3D
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdLockD3D(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdLockD3D[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdLockD3D(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdLockD3D[null_ptr_flag1]");
    // gdi32full!NtGdiDdNotifyFullscreenSpriteUpdate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0xC000000DULL, false, 0x0U, "NtGdiDdNotifyFullscreenSpriteUpdate[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0xC000000DULL, false, 0x0U, "NtGdiDdNotifyFullscreenSpriteUpdate[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDdQueryDirectDrawObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdQueryDirectDrawObject(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdQueryDirectDrawObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdQueryDirectDrawObject(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdQueryDirectDrawObject[alt_flags_invalid]");
    // gdi32full!NtGdiDdQueryMoCompStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdQueryMoCompStatus(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdQueryMoCompStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdQueryMoCompStatus(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdQueryMoCompStatus[alt_flags_invalid]");
    // gdi32full!NtGdiDdReenableDirectDrawObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdReenableDirectDrawObject(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdReenableDirectDrawObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdReenableDirectDrawObject(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdReenableDirectDrawObject[alt_flags_invalid]");
    // gdi32full!NtGdiDdReleaseDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdReleaseDC(FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdReleaseDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdReleaseDC(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdReleaseDC[null_ptr_flag1]");
    // gdi32full!NtGdiDdRenderMoComp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdRenderMoComp(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdRenderMoComp[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdRenderMoComp(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdRenderMoComp[alt_flags_invalid]");
    // gdi32full!NtGdiDdResetVisrgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdResetVisrgn(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdResetVisrgn[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdResetVisrgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdResetVisrgn[null_ptr_flag1]");
    // gdi32full!NtGdiDdSetColorKey
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetColorKey(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetColorKey[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetColorKey(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetColorKey[alt_flags_invalid]");
}

TEST(Func_Cap3_Gdi32Full, Group_18)
{
    RaiiBank bank;
    // gdi32full!NtGdiDdSetExclusiveMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetExclusiveMode(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetExclusiveMode[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetExclusiveMode(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetExclusiveMode[alt_flags_invalid]");
    // gdi32full!NtGdiDdSetGammaRamp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetGammaRamp(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetGammaRamp[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetGammaRamp(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetGammaRamp[alt_flags_invalid]");
    // gdi32full!NtGdiDdSetOverlayPosition
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetOverlayPosition(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetOverlayPosition[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdSetOverlayPosition(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdSetOverlayPosition[alt_flags_invalid]");
    // gdi32full!NtGdiDdUnattachSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnattachSurface(FromBits<HANDLE>(0ULL), FromBits<HANDLE>(0ULL)), 0xC0000001ULL, false, 0x0U, "NtGdiDdUnattachSurface[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnattachSurface(FromBits<HANDLE>(1ULL), FromBits<HANDLE>(0ULL)), 0xC0000001ULL, false, 0x0U, "NtGdiDdUnattachSurface[arg0_one]");
    // gdi32full!NtGdiDdUnlock
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnlock(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdUnlock[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnlock(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdUnlock[alt_flags_invalid]");
    // gdi32full!NtGdiDdUnlockD3D
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnlockD3D(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdUnlockD3D[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUnlockD3D(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdUnlockD3D[alt_flags_invalid]");
    // gdi32full!NtGdiDdUpdateOverlay
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUpdateOverlay(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdUpdateOverlay[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdUpdateOverlay(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDdUpdateOverlay[alt_flags_invalid]");
    // gdi32full!NtGdiDdWaitForVerticalBlank
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdWaitForVerticalBlank(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDdWaitForVerticalBlank[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDdWaitForVerticalBlank(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDdWaitForVerticalBlank[null_ptr_flag1]");
    // gdi32full!NtGdiDeleteClientObj
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteClientObj(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteClientObj[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteClientObj(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "NtGdiDeleteClientObj[calib_invalid_handle_zero]");
    // gdi32full!NtGdiDeleteColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteColorSpace(FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorSpace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteColorSpace(InvalidHandle<HCOLORSPACE>()), 0x0ULL, false, 0x0U, "NtGdiDeleteColorSpace[calib_invalid_handle_zero]");
    // gdi32full!NtGdiDeleteColorTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteColorTransform(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorTransform[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteColorTransform(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiDeleteColorTransform[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDeleteObjectApp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteObjectApp(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDeleteObjectApp[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDeleteObjectApp(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "NtGdiDeleteObjectApp[calib_inv_h_zero]");
    // gdi32full!NtGdiDescribePixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDescribePixelFormat(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "NtGdiDescribePixelFormat[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDescribePixelFormat(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiDescribePixelFormat[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDestroyOPMProtectedOutput
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDestroyOPMProtectedOutput(FromBits<void*>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiDestroyOPMProtectedOutput[null_zero]");
    // gdi32full!NtGdiDestroyPhysicalMonitor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDestroyPhysicalMonitor(FromBits<HANDLE>(0ULL)), 0xC01E058CULL, false, 0x0U, "NtGdiDestroyPhysicalMonitor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDestroyPhysicalMonitor(InvalidHandle<HANDLE>()), 0xC01E058CULL, false, 0x0U, "NtGdiDestroyPhysicalMonitor[calib_inv_h_zero]");
    // gdi32full!NtGdiDoBanding
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDoBanding(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x0U, "NtGdiDoBanding[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDoBanding(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiDoBanding[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDoPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDoPalette(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDoPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDoPalette(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDoPalette[alt_flags_invalid]");
    // gdi32full!NtGdiDrawEscape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDrawEscape(InvalidHwnd<HDC>(), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi)), 0x0ULL, false, 0x0U, "NtGdiDrawEscape[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDrawEscape(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi)), 0x0ULL, false, 0x0U, "NtGdiDrawEscape[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDrawStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDrawStream(InvalidHwnd<HDC>(), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<const void*>(2U, 256U)), 0x0ULL, false, 0x0U, "NtGdiDrawStream[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDrawStream(InvalidHwnd<HDC>(), FromBits<std::size_t>(0ULL), bank.Scratch<const void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiDrawStream[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiDvpAcquireNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpAcquireNotification(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpAcquireNotification[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpAcquireNotification(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpAcquireNotification[alt_flags_invalid]");
    // gdi32full!NtGdiDvpCanCreateVideoPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpCanCreateVideoPort(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpCanCreateVideoPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpCanCreateVideoPort(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpCanCreateVideoPort[alt_flags_invalid]");
    // gdi32full!NtGdiDvpColorControl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpColorControl(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpColorControl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpColorControl(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpColorControl[alt_flags_invalid]");
    // gdi32full!NtGdiDvpCreateVideoPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpCreateVideoPort(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpCreateVideoPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpCreateVideoPort(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpCreateVideoPort[alt_flags_invalid]");
    // gdi32full!NtGdiDvpDestroyVideoPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpDestroyVideoPort(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpDestroyVideoPort[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpDestroyVideoPort(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpDestroyVideoPort[null_ptr_flag1]");
    // gdi32full!NtGdiDvpFlipVideoPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpFlipVideoPort(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpFlipVideoPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpFlipVideoPort(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpFlipVideoPort[alt_flags_invalid]");
}

TEST(Func_Cap3_Gdi32Full, Group_19)
{
    RaiiBank bank;
    // gdi32full!NtGdiDvpGetVideoPortBandwidth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortBandwidth(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortBandwidth[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortBandwidth(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortBandwidth[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortConnectInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortConnectInfo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortConnectInfo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortConnectInfo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortConnectInfo[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortField
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortField(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortField[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortField(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortField[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortFlipStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortFlipStatus(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortFlipStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortFlipStatus(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortFlipStatus[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortInputFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortInputFormats(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortInputFormats[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortInputFormats(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortInputFormats[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortLine
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortLine(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortLine[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortLine(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortLine[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoPortOutputFormats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortOutputFormats(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortOutputFormats[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoPortOutputFormats(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoPortOutputFormats[alt_flags_invalid]");
    // gdi32full!NtGdiDvpGetVideoSignalStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoSignalStatus(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoSignalStatus[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpGetVideoSignalStatus(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpGetVideoSignalStatus[alt_flags_invalid]");
    // gdi32full!NtGdiDvpReleaseNotification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpReleaseNotification(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpReleaseNotification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpReleaseNotification(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpReleaseNotification[null_ptr_flag1]");
    // gdi32full!NtGdiDvpUpdateVideoPort
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpUpdateVideoPort(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpUpdateVideoPort[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpUpdateVideoPort(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDvpUpdateVideoPort[alt_flags_invalid]");
    // gdi32full!NtGdiDvpWaitForVideoPortSync
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpWaitForVideoPortSync(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpWaitForVideoPortSync[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDvpWaitForVideoPortSync(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDvpWaitForVideoPortSync[null_ptr_flag1]");
    // gdi32full!NtGdiDxgGenericThunk
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDxgGenericThunk(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiDxgGenericThunk[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiDxgGenericThunk(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiDxgGenericThunk[alt_flags_invalid]");
    // gdi32full!NtGdiEllipse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEllipse(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiEllipse[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEllipse(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiEllipse[alt_flags_invalid]");
    // gdi32full!NtGdiEnableEudc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnableEudc(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiEnableEudc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnableEudc(FromBits<std::uintptr_t>(1ULL)), 0x1ULL, false, 0x0U, "NtGdiEnableEudc[null_ptr_flag1]");
    // gdi32full!NtGdiEndDoc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEndDoc(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEndDoc[null_zero]");
    // gdi32full!NtGdiEndGdiRendering
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEndGdiRendering(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEndGdiRendering[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEndGdiRendering(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEndGdiRendering[invalid_handle_scratch]");
    // gdi32full!NtGdiEndPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEndPage(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEndPage[null_zero]");
    // gdi32full!NtGdiEngAlphaBlend
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngAlphaBlend(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiEngAlphaBlend[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngAlphaBlend(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAlphaBlend[null_zero]");
    // gdi32full!NtGdiEngAssociateSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngAssociateSurface(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAssociateSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngAssociateSurface(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngAssociateSurface[invalid_handle_scratch]");
    // gdi32full!NtGdiEngBitBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngBitBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngBitBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngBitBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngBitBlt[invalid_handle_scratch]");
    // gdi32full!NtGdiEngCheckAbort
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiEngCheckAbort(FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "NtGdiEngCheckAbort[null_zero]");
    // gdi32full!NtGdiEngComputeGlyphSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngComputeGlyphSet(FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngComputeGlyphSet[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngComputeGlyphSet(FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiEngComputeGlyphSet[alt_flags_invalid]");
    // gdi32full!NtGdiEngCopyBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngCopyBits(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiEngCopyBits[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngCopyBits(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngCopyBits[null_zero]");
    // gdi32full!NtGdiEngCreateClip
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngCreateClip(), 0x0ULL, false, 0x0U, "NtGdiEngCreateClip[zero_arg_idempotent]");
    // gdi32full!NtGdiEngDeleteClip
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiEngDeleteClip(FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiEngDeleteClip[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_20)
{
    RaiiBank bank;
    // gdi32full!NtGdiEngDeletePath
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiEngDeletePath(FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiEngDeletePath[null_zero]");
    // gdi32full!NtGdiEngEraseSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngEraseSurface(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngEraseSurface[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngEraseSurface(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngEraseSurface[invalid_handle_scratch]");
    // gdi32full!NtGdiEngFillPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngFillPath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngFillPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngFillPath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngFillPath[invalid_handle_scratch]");
    // gdi32full!NtGdiEngGradientFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngGradientFill(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngGradientFill[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngGradientFill(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngGradientFill[invalid_handle_scratch]");
    // gdi32full!NtGdiEngLineTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngLineTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngLineTo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngLineTo(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngLineTo[invalid_handle_scratch]");
    // gdi32full!NtGdiEngLockSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngLockSurface(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngLockSurface[null_zero]");
    // gdi32full!NtGdiEngMarkBandingSurface
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngMarkBandingSurface(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiEngMarkBandingSurface[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngMarkBandingSurface(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngMarkBandingSurface[null_zero]");
    // gdi32full!NtGdiEngPaint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngPaint(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPaint[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngPaint(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPaint[invalid_handle_scratch]");
    // gdi32full!NtGdiEngPlgBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngPlgBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPlgBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngPlgBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngPlgBlt[invalid_handle_scratch]");
    // gdi32full!NtGdiEngStretchBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStretchBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStretchBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBlt[invalid_handle_scratch]");
    // gdi32full!NtGdiEngStretchBltROP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStretchBltROP(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(11U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBltROP[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStretchBltROP(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(11U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStretchBltROP[invalid_handle_scratch]");
    // gdi32full!NtGdiEngStrokeAndFillPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStrokeAndFillPath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokeAndFillPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStrokeAndFillPath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokeAndFillPath[invalid_handle_scratch]");
    // gdi32full!NtGdiEngStrokePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStrokePath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokePath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngStrokePath(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngStrokePath[invalid_handle_scratch]");
    // gdi32full!NtGdiEngTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTextOut[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngTextOut(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTextOut[invalid_handle_scratch]");
    // gdi32full!NtGdiEngTransparentBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngTransparentBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTransparentBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEngTransparentBlt(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEngTransparentBlt[invalid_handle_scratch]");
    // gdi32full!NtGdiEngUnlockSurface
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiEngUnlockSurface(bank.Scratch<void*>(0U)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiEngUnlockSurface[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiEngUnlockSurface(FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiEngUnlockSurface[null_zero]");
    // gdi32full!NtGdiEnsureDpiDepDefaultGuiFontForPlateau
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(bank.SizedStruct<const void*>(0U, 256U)), 0x0ULL, false, 0x0U, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(bank.Scratch<const void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau[invalid_handle_scratch]");
    // gdi32full!NtGdiEnumFonts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnumFonts(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<const void*>(4U, 64U), bank.SizedStruct<void*>(5U, 64U), bank.SizedStruct<void*>(6U, 64U), bank.SizedStruct<void*>(7U, 64U)), 0x0ULL, false, 0x0U, "NtGdiEnumFonts[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnumFonts(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromPtr<const wchar_t*>(kSampleWide), bank.SizedStruct<const void*>(4U, 32U), bank.SizedStruct<void*>(5U, 32U), bank.SizedStruct<void*>(6U, 32U), bank.SizedStruct<void*>(7U, 32U)), 0x0ULL, false, 0x0U, "NtGdiEnumFonts[calib_inv_h_sized32]");
    // gdi32full!NtGdiEnumObjects
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnumObjects(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEnumObjects[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEnumObjects(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::intptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiEnumObjects[invalid_handle_scratch]");
    // gdi32full!NtGdiEudcLoadUnloadLink
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEudcLoadUnloadLink(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiEudcLoadUnloadLink[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiEudcLoadUnloadLink(FromBits<const wchar_t*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<const void*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiEudcLoadUnloadLink[null_ptr_flag1]");
    // gdi32full!NtGdiExtCreatePen
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtCreatePen(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreatePen[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtCreatePen(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreatePen[alt_flags_invalid]");
    // gdi32full!NtGdiExtCreateRegion
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtCreateRegion(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtCreateRegion[null_zero]");
    // gdi32full!NtGdiExtEscape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtEscape(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kSampleAnsi), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiExtEscape[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtEscape(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(7U)), 0x0ULL, false, 0x0U, "NtGdiExtEscape[invalid_handle_scratch]");
    // gdi32full!NtGdiExtFloodFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtFloodFill(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiExtFloodFill[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtFloodFill(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiExtFloodFill[alt_flags_invalid]");
    // gdi32full!NtGdiExtGetObjectW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtGetObjectW(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x0ULL, false, 0x0U, "NtGdiExtGetObjectW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtGetObjectW(InvalidHandle<HANDLE>(), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiExtGetObjectW[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_21)
{
    RaiiBank bank;
    // gdi32full!NtGdiExtTextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtTextOutW(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiExtTextOutW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiExtTextOutW(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiExtTextOutW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiFONTOBJ_cGetAllGlyphHandles
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetAllGlyphHandles[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetAllGlyphHandles[null_zero]");
    // gdi32full!NtGdiFONTOBJ_cGetGlyphs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_cGetGlyphs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetGlyphs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_cGetGlyphs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_cGetGlyphs[invalid_handle_scratch]");
    // gdi32full!NtGdiFONTOBJ_pQueryGlyphAttrs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pQueryGlyphAttrs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pQueryGlyphAttrs[invalid_handle_scratch]");
    // gdi32full!NtGdiFONTOBJ_pfdg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pfdg(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pfdg[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pfdg(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pfdg[null_zero]");
    // gdi32full!NtGdiFONTOBJ_pifi
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pifi(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pifi[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pifi(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pifi[null_zero]");
    // gdi32full!NtGdiFONTOBJ_pvTrueTypeFontFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pvTrueTypeFontFile[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pvTrueTypeFontFile[invalid_handle_scratch]");
    // gdi32full!NtGdiFONTOBJ_pxoGetXform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pxoGetXform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pxoGetXform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_pxoGetXform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_pxoGetXform[null_zero]");
    // gdi32full!NtGdiFONTOBJ_vGetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_vGetInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_vGetInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFONTOBJ_vGetInfo(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiFONTOBJ_vGetInfo[invalid_handle_scratch]");
    // gdi32full!NtGdiFillRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFillRgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiFillRgn[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFillRgn(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiFillRgn[alt_flags_invalid]");
    // gdi32full!NtGdiFlattenPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFlattenPath(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiFlattenPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFlattenPath(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiFlattenPath[alt_flags_invalid]");
    // gdi32full!NtGdiFlush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFlush(), 0x0ULL, false, 0x0U, "NtGdiFlush[zero_arg_idempotent]");
    // gdi32full!NtGdiFontIsLinked
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFontIsLinked(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiFontIsLinked[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFontIsLinked(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiFontIsLinked[null_zero]");
    // gdi32full!NtGdiForceUFIMapping
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiForceUFIMapping(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiForceUFIMapping[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiForceUFIMapping(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiForceUFIMapping[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiFrameRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFrameRgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiFrameRgn[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiFrameRgn(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiFrameRgn[alt_flags_invalid]");
    // gdi32full!NtGdiFullscreenControl
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiFullscreenControl(FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), bank.OutLen<std::uint32_t*>(4U, 0ULL)), { 0xC0000001ULL, 0xC0000002ULL }, "NtGdiFullscreenControl[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiFullscreenControl(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.OutLen<std::uint32_t*>(4U, 0ULL)), { 0xC0000001ULL, 0xC0000002ULL }, "NtGdiFullscreenControl[invalid_handle_scratch]");
    // gdi32full!NtGdiGetAndSetDCDword
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetAndSetDCDword(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetAndSetDCDword[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetAndSetDCDword(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetAndSetDCDword[alt_flags_invalid]");
    // gdi32full!NtGdiGetBitmapBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapBits(InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapBits[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapBits(InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapBits[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetBitmapDimension
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapDimension(InvalidHwnd<HBITMAP>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapDimension[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapDimension(InvalidHwnd<HBITMAP>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetBitmapDimension[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetBitmapDpiScaleValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapDpiScaleValue(FromBits<HANDLE>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetBitmapDpiScaleValue[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBitmapDpiScaleValue(FromBits<HANDLE>(1ULL)), 0x1ULL, false, 0x0U, "NtGdiGetBitmapDpiScaleValue[arg0_one]");
    // gdi32full!NtGdiGetBoundsRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBoundsRect(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetBoundsRect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetBoundsRect(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetBoundsRect[alt_flags_invalid]");
    // gdi32full!NtGdiGetCOPPCompatibleOPMInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCOPPCompatibleOPMInformation(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCOPPCompatibleOPMInformation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCOPPCompatibleOPMInformation(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCOPPCompatibleOPMInformation[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCertificate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificate(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(kScratchBytes)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificate[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificate(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificate[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCertificateByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateByHandle(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(kScratchBytes)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateByHandle[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateByHandle(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateByHandle[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCertificateSize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateSize(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificateSize[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateSize(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetCertificateSize[invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_22)
{
    RaiiBank bank;
    // gdi32full!NtGdiGetCertificateSizeByHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateSizeByHandle(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateSizeByHandle[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCertificateSizeByHandle(bank.Scratch<const void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetCertificateSizeByHandle[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCharABCWidthsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharABCWidthsW(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharABCWidthsW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharABCWidthsW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetCharABCWidthsW[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCharSet
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharSet(bank.LiveDc<HDC>()), 0x4E4ULL, false, 0x0U, "NtGdiGetCharSet[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharSet(InvalidHandle<HDC>()), 0x10000ULL, false, 0x0U, "NtGdiGetCharSet[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCharWidthInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharWidthInfo(bank.LiveDc<HDC>(), FromBits<std::uint64_t*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthInfo[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharWidthInfo(InvalidHandle<HDC>(), bank.Scratch<std::uint64_t*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthInfo[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCharWidthW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharWidthW(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharWidthW(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<const std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetCharWidthW[invalid_handle_scratch]");
    // gdi32full!NtGdiGetCharacterPlacementW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharacterPlacementW(bank.LiveDc<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharacterPlacementW[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetCharacterPlacementW(InvalidHandle<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(4U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetCharacterPlacementW[invalid_handle_scratch]");
    // gdi32full!NtGdiGetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetColorAdjustment(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetColorAdjustment[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetColorAdjustment(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetColorAdjustment[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetColorSpaceforBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetColorSpaceforBitmap(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetColorSpaceforBitmap[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetColorSpaceforBitmap(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetColorSpaceforBitmap[arg0_one]");
    // gdi32full!NtGdiGetDCDpiScaleValue
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCDpiScaleValue(InvalidHandle<HDC>()), 0x1ULL, false, 0x0U, "NtGdiGetDCDpiScaleValue[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCDpiScaleValue(FromBits<HDC>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetDCDpiScaleValue[null_zero]");
    // gdi32full!NtGdiGetDCDword
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCDword(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 64U)), 0x0ULL, false, 0x0U, "NtGdiGetDCDword[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCDword(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(2U, 32U)), 0x0ULL, false, 0x0U, "NtGdiGetDCDword[calib_inv_h_sized32]");
    // gdi32full!NtGdiGetDCPoint
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCPoint(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCPoint[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCPoint(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCPoint[alt_flags_invalid]");
    // gdi32full!NtGdiGetDCforBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCforBitmap(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCforBitmap[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDCforBitmap(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetDCforBitmap[alt_flags_invalid]");
    // gdi32full!NtGdiGetDIBitsInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDIBitsInternal(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::size_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDIBitsInternal[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDIBitsInternal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::size_t>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDIBitsInternal[alt_flags_1]");
    // gdi32full!NtGdiGetDeviceCapsAll
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDeviceCapsAll(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetDeviceCapsAll[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDeviceCapsAll(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetDeviceCapsAll[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetDeviceWidth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDeviceWidth(InvalidHandle<HDC>()), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetDeviceWidth[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDeviceWidth(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetDeviceWidth[null_zero]");
    // gdi32full!NtGdiGetDhpdev
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDhpdev(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDhpdev[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetDhpdev(FromBits<HANDLE>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetDhpdev[arg0_one]");
    // gdi32full!NtGdiGetETM
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetETM(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetETM[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetETM(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetETM[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetEmbUFI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEmbUFI(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), bank.SizedStruct<void*>(2U, 256U), FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<void*>(4U, 256U), bank.SizedStruct<void*>(5U, 256U), bank.SizedStruct<void*>(6U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetEmbUFI[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEmbUFI(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetEmbUFI[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetEmbedFonts
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEmbedFonts(), 0x0ULL, false, 0x0U, "NtGdiGetEmbedFonts[zero_arg_idempotent]");
    // gdi32full!NtGdiGetEntry
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEntry(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0xC0000001ULL, false, 0x0U, "NtGdiGetEntry[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEntry(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0xC0000001ULL, false, 0x0U, "NtGdiGetEntry[invalid_handle_scratch]");
    // gdi32full!NtGdiGetEudcTimeStampEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEudcTimeStampEx(FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetEudcTimeStampEx[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetEudcTimeStampEx(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetEudcTimeStampEx[alt_flags_invalid]");
    // gdi32full!NtGdiGetFontData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontData(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "NtGdiGetFontData[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontData(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "NtGdiGetFontData[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetFontFileData
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.Scratch<void*>(3U), FromBits<std::uintptr_t>(kScratchBytes)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileData[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontFileData(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uintptr_t>(0ULL)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileData[invalid_handle_scratch]");
    // gdi32full!NtGdiGetFontFileInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontFileInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(kScratchBytes), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileInfo[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontFileInfo(FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(4U)), 0x57ULL, false, 0x0U, "NtGdiGetFontFileInfo[invalid_handle_scratch]");
    // gdi32full!NtGdiGetFontResourceInfoInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontResourceInfoInternalW(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetFontResourceInfoInternalW[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontResourceInfoInternalW(FromPtr<const wchar_t*>(kNonexistentWide), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetFontResourceInfoInternalW[calib_nonexistent_path]");
}

TEST(Func_Cap3_Gdi32Full, Group_23)
{
    RaiiBank bank;
    // gdi32full!NtGdiGetFontUnicodeRanges
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontUnicodeRanges(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetFontUnicodeRanges[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetFontUnicodeRanges(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetFontUnicodeRanges[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetGlyphIndicesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphIndicesW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), bank.SizedStruct<std::uint16_t*>(3U, 256U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphIndicesW(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(3U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetGlyphIndicesWInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphIndicesWInternal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), InvalidHandle<HLOCAL>(), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesWInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphIndicesWInternal(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HLOCAL>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphIndicesWInternal[invalid_handle_scratch]");
    // gdi32full!NtGdiGetGlyphOutline
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphOutline(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<void*>(5U, 256U), bank.SizedStruct<const void*>(6U, 256U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphOutline[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetGlyphOutline(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<const void*>(6U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetGlyphOutline[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetKerningPairs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetKerningPairs(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetKerningPairs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetKerningPairs(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetKerningPairs[alt_flags_invalid]");
    // gdi32full!NtGdiGetLinkedUFIs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetLinkedUFIs(FromBits<std::uintptr_t>(1ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetLinkedUFIs[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetLinkedUFIs(FromBits<std::uintptr_t>(0ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetLinkedUFIs[invalid_handle_scratch]");
    // gdi32full!NtGdiGetMonitorID
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetMonitorID(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(kScratchBytes), bank.SizedStruct<void*>(2U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetMonitorID[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetMonitorID(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiGetMonitorID[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetNearestPaletteIndex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetNearestPaletteIndex(FromBits<HPALETTE>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetNearestPaletteIndex[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetNearestPaletteIndex(FromBits<HPALETTE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetNearestPaletteIndex[null_zero]");
    // gdi32full!NtGdiGetNumberOfPhysicalMonitors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetNumberOfPhysicalMonitors(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetNumberOfPhysicalMonitors[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiGetNumberOfPhysicalMonitors(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xC01E05E1ULL, 0xC0000005ULL }, "NtGdiGetNumberOfPhysicalMonitors[alt_flags_invalid]");
    // gdi32full!NtGdiGetOPMInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOPMInformation(bank.Scratch<void*>(0U), bank.SizedStruct<const void*>(1U, 256U), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetOPMInformation[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOPMInformation(bank.Scratch<void*>(0U), bank.Scratch<const void*>(1U), bank.Scratch<void*>(2U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetOPMInformation[invalid_handle_scratch]");
    // gdi32full!NtGdiGetOPMRandomNumber
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOPMRandomNumber(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0xC01E050CULL, false, 0x0U, "NtGdiGetOPMRandomNumber[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOPMRandomNumber(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0xC01E050CULL, false, 0x0U, "NtGdiGetOPMRandomNumber[null_zero]");
    // gdi32full!NtGdiGetObjectBitmapHandle
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetObjectBitmapHandle(InvalidHwnd<HBRUSH>(), bank.SizedStruct<void*>(1U, 256U)), 0xCAFEBABEULL, false, 0x0U, "NtGdiGetObjectBitmapHandle[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetObjectBitmapHandle(InvalidHwnd<HBRUSH>(), bank.Scratch<void*>(1U)), 0xCAFEBABEULL, false, 0x0U, "NtGdiGetObjectBitmapHandle[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetOutlineTextMetricsInternalW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOutlineTextMetricsInternalW(InvalidHwnd<HDC>(), FromBits<std::size_t>(kScratchBytes), bank.SizedStruct<void*>(2U, 256U), bank.SizedStruct<std::uint64_t*>(3U, 256U)), 0x0ULL, false, 0x6U, "NtGdiGetOutlineTextMetricsInternalW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetOutlineTextMetricsInternalW(InvalidHwnd<HDC>(), FromBits<std::size_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<std::uint64_t*>(3U)), 0x0ULL, false, 0x6U, "NtGdiGetOutlineTextMetricsInternalW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPath(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), bank.SizedStruct<std::uint8_t*>(2U, 256U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetPath[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPath(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetPath[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetPerBandInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPerBandInfo(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetPerBandInfo[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPerBandInfo(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetPerBandInfo[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetPhysicalMonitorDescription
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPhysicalMonitorDescription(FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtGdiGetPhysicalMonitorDescription[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPhysicalMonitorDescription(FromBits<std::uint32_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U)), 0xC000000DULL, false, 0x0U, "NtGdiGetPhysicalMonitorDescription[invalid_handle_scratch]");
    // gdi32full!NtGdiGetPhysicalMonitorFromTarget
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiGetPhysicalMonitorFromTarget(FromBits<LUID>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(2U)), { 0xC000000DULL, 0xC0000005ULL }, "NtGdiGetPhysicalMonitorFromTarget[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiGetPhysicalMonitorFromTarget(FromBits<LUID>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), { 0xC000000DULL, 0xC0000005ULL }, "NtGdiGetPhysicalMonitorFromTarget[invalid_handle_scratch]");
    // gdi32full!NtGdiGetPhysicalMonitors
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiGetPhysicalMonitors(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), { 0xC01E05E1ULL, 0xC0000005ULL }, "NtGdiGetPhysicalMonitors[alt_flags_1]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiGetPhysicalMonitors(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), { 0xC01E05E1ULL, 0xC0000005ULL }, "NtGdiGetPhysicalMonitors[alt_flags_invalid]");
    // gdi32full!NtGdiGetPixel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPixel(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetPixel[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetPixel(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetPixel[alt_flags_invalid]");
    // gdi32full!NtGdiGetRandomRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRandomRgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetRandomRgn[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRandomRgn(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetRandomRgn[alt_flags_invalid]");
    // gdi32full!NtGdiGetRasterizerCaps
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRasterizerCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0x1ULL, false, 0x0U, "NtGdiGetRasterizerCaps[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRasterizerCaps(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetRasterizerCaps[invalid_handle_scratch]");
    // gdi32full!NtGdiGetRealizationInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRealizationInfo(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetRealizationInfo[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetRealizationInfo(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiGetRealizationInfo[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetServerMetaFileBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetServerMetaFileBits(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetServerMetaFileBits[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetServerMetaFileBits(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U)), 0x0ULL, false, 0x0U, "NtGdiGetServerMetaFileBits[invalid_handle_scratch]");
    // gdi32full!NtGdiGetSpoolMessage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSpoolMessage(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiGetSpoolMessage[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSpoolMessage(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetSpoolMessage[invalid_handle_scratch]");
    // gdi32full!NtGdiGetStats
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetStats(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U), FromBits<std::uint32_t>(kScratchBytes)), 0xC0000022ULL, false, 0x0U, "NtGdiGetStats[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetStats(InvalidHandle<HANDLE>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), 0xC0000023ULL, false, 0x0U, "NtGdiGetStats[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_24)
{
    RaiiBank bank;
    // gdi32full!NtGdiGetStringBitmapW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetStringBitmapW(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 256U), FromBits<std::uintptr_t>(kScratchBytes), FromBits<std::uintptr_t>(kScratchBytes), bank.SizedStruct<void*>(4U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetStringBitmapW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetStringBitmapW(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiGetStringBitmapW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetSuggestedOPMProtectedOutputArraySize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(FromBits<const void*>(0ULL), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetSuggestedOPMProtectedOutputArraySize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSuggestedOPMProtectedOutputArraySize(bank.Scratch<const void*>(0U), bank.OutLen<std::uint32_t*>(1U, 0ULL)), 0xC01E05E1ULL, false, 0x0U, "NtGdiGetSuggestedOPMProtectedOutputArraySize[invalid_handle_scratch]");
    // gdi32full!NtGdiGetSystemPaletteUse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSystemPaletteUse(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiGetSystemPaletteUse[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetSystemPaletteUse(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetSystemPaletteUse[null_zero]");
    // gdi32full!NtGdiGetTextExtent
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextExtent(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::size_t>(kScratchBytes), bank.OutLen<void*>(3U, kScratchBytes), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextExtent[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextExtent(InvalidHwnd<HDC>(), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::size_t>(0ULL), bank.OutLen<void*>(3U, 0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiGetTextExtent[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetTextExtentExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextExtentExW(FromBits<std::uintptr_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(1U, 256U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(5U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextExtentExW[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextExtentExW(FromBits<std::uintptr_t>(0ULL), bank.Scratch<const std::uint16_t*>(1U), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<std::int32_t*>(5U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextExtentExW[invalid_handle_scratch]");
    // gdi32full!NtGdiGetTextFaceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextFaceW(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<wchar_t*>(2U, 256U), bank.SizedStruct<const void*>(3U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetTextFaceW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextFaceW(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), bank.Scratch<wchar_t*>(2U), bank.Scratch<const void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiGetTextFaceW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetTextMetricsW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextMetricsW(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), FromBits<std::uintptr_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiGetTextMetricsW[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTextMetricsW(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTextMetricsW[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTransform(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiGetTransform[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetTransform(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiGetTransform[alt_flags_invalid]");
    // gdi32full!NtGdiGetUFI
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetUFI(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), bank.SizedStruct<void*>(2U, 256U), bank.SizedStruct<void*>(3U, 256U), bank.SizedStruct<void*>(4U, 256U), bank.SizedStruct<void*>(5U, 256U)), 0x0ULL, false, 0x0U, "NtGdiGetUFI[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetUFI(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiGetUFI[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiGetUFIPathname
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetUFIPathname(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x0U, "NtGdiGetUFIPathname[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetUFIPathname(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<void*>(9U)), 0x0ULL, false, 0x0U, "NtGdiGetUFIPathname[invalid_handle_scratch]");
    // gdi32full!NtGdiGetWidthTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetWidthTable(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetWidthTable[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGetWidthTable(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), InvalidHandle<HLOCAL>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiGetWidthTable[invalid_handle_scratch]");
    // gdi32full!NtGdiGradientFill
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGradientFill(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(3U, 256U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiGradientFill[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiGradientFill(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "NtGdiGradientFill[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiHLSurfGetInformation
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHLSurfGetInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const void*>(2U, 256U), bank.SizedStruct<void*>(3U, 256U)), 0x0ULL, false, 0x57U, "NtGdiHLSurfGetInformation[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHLSurfGetInformation(InvalidHandle<HANDLE>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x57U, "NtGdiHLSurfGetInformation[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiHT_Get8BPPFormatPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHT_Get8BPPFormatPalette(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0xD8ULL, false, 0x0U, "NtGdiHT_Get8BPPFormatPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHT_Get8BPPFormatPalette(bank.Scratch<void*>(0U), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0xD8ULL, false, 0x0U, "NtGdiHT_Get8BPPFormatPalette[invalid_handle_scratch]");
    // gdi32full!NtGdiHT_Get8BPPMaskPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHT_Get8BPPMaskPalette(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::uint8_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL), FromBits<std::uint16_t>(1ULL)), 0x100ULL, false, 0x0U, "NtGdiHT_Get8BPPMaskPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHT_Get8BPPMaskPalette(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t>(0ULL)), 0xD8ULL, false, 0x0U, "NtGdiHT_Get8BPPMaskPalette[invalid_handle_scratch]");
    // gdi32full!NtGdiHfontCreate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiHfontCreate(FromBits<const void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiHfontCreate[null_zero]");
    // gdi32full!NtGdiIcmBrushInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiIcmBrushInfo(InvalidHwnd<HDC>(), InvalidHwnd<HBRUSH>(), bank.SizedStruct<void*>(2U, 256U), bank.SizedStruct<void*>(3U, 256U), bank.SizedStruct<void*>(4U, 256U), bank.SizedStruct<void*>(5U, 256U), bank.SizedStruct<void*>(6U, 256U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiIcmBrushInfo[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiIcmBrushInfo(InvalidHwnd<HDC>(), InvalidHwnd<HBRUSH>(), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<void*>(6U), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiIcmBrushInfo[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiInit
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiInit(), 0x1ULL, false, 0x0U, "NtGdiInit[zero_arg_idempotent]");
    // gdi32full!NtGdiInitSpool
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiInitSpool(), 0x0ULL, false, 0x0U, "NtGdiInitSpool[zero_arg_idempotent]");
    // gdi32full!NtGdiInvertRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiInvertRgn(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiInvertRgn[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiInvertRgn(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiInvertRgn[alt_flags_invalid]");
    // gdi32full!NtGdiLineTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiLineTo(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiLineTo[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiLineTo(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiLineTo[alt_flags_invalid]");
    // gdi32full!NtGdiMakeFontDir
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeFontDir(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(kScratchBytes), bank.SizedStruct<const void*>(3U, 256U), FromBits<std::size_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiMakeFontDir[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeFontDir(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U), FromBits<std::uintptr_t>(0ULL), bank.Scratch<const void*>(3U), FromBits<std::size_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeFontDir[invalid_handle_scratch]");
    // gdi32full!NtGdiMakeInfoDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeInfoDC(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeInfoDC[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeInfoDC(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeInfoDC[null_zero]");
    // gdi32full!NtGdiMakeObjectUnXferable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeObjectUnXferable(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiMakeObjectUnXferable[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeObjectUnXferable(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectUnXferable[null_zero]");
    // gdi32full!NtGdiMakeObjectXferable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeObjectXferable(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectXferable[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMakeObjectXferable(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMakeObjectXferable[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_25)
{
    RaiiBank bank;
    // gdi32full!NtGdiMaskBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMaskBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiMaskBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMaskBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiMaskBlt[alt_flags_invalid]");
    // gdi32full!NtGdiMirrorWindowOrg
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMirrorWindowOrg(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiMirrorWindowOrg[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMirrorWindowOrg(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMirrorWindowOrg[null_zero]");
    // gdi32full!NtGdiModifyWorldTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiModifyWorldTransform(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiModifyWorldTransform[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiModifyWorldTransform(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiModifyWorldTransform[alt_flags_invalid]");
    // gdi32full!NtGdiMonoBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMonoBitmap(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiMonoBitmap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiMonoBitmap(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiMonoBitmap[null_zero]");
    // gdi32full!NtGdiOffsetClipRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiOffsetClipRgn(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOffsetClipRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiOffsetClipRgn(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiOffsetClipRgn[null_zero]");
    // gdi32full!NtGdiPATHOBJ_bEnum
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPATHOBJ_bEnum(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnum[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPATHOBJ_bEnum(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnum[null_zero]");
    // gdi32full!NtGdiPATHOBJ_bEnumClipLines
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPATHOBJ_bEnumClipLines(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(kScratchBytes), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnumClipLines[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPATHOBJ_bEnumClipLines(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiPATHOBJ_bEnumClipLines[invalid_handle_scratch]");
    // gdi32full!NtGdiPATHOBJ_vEnumStart
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiPATHOBJ_vEnumStart(FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiPATHOBJ_vEnumStart[null_zero]");
    // gdi32full!NtGdiPATHOBJ_vEnumStartClipLines
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiPATHOBJ_vEnumStartClipLines(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiPATHOBJ_vEnumStartClipLines[null_zero]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiPATHOBJ_vEnumStartClipLines(FromBits<void*>(0ULL), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiPATHOBJ_vEnumStartClipLines[null_first_out_scratch]");
    // gdi32full!NtGdiPATHOBJ_vGetBounds
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiPATHOBJ_vGetBounds(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiPATHOBJ_vGetBounds[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiPATHOBJ_vGetBounds(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiPATHOBJ_vGetBounds[null_zero]");
    // gdi32full!NtGdiPlgBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPlgBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiPlgBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPlgBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiPlgBlt[alt_flags_invalid]");
    // gdi32full!NtGdiPolyDraw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyDraw(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 256U), bank.SizedStruct<const std::uint8_t*>(2U, 256U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyDraw[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyDraw(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), bank.Scratch<const std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyDraw[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiPolyPatBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyPatBlt(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 256U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiPolyPatBlt[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyPatBlt(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(2U), FromBits<std::uintptr_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiPolyPatBlt[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiPolyPolyDraw
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyPolyDraw(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyPolyDraw[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyPolyDraw(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiPolyPolyDraw[alt_flags_invalid]");
    // gdi32full!NtGdiPolyTextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyTextOutW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiPolyTextOutW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiPolyTextOutW(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiPolyTextOutW[alt_flags_invalid]");
    // gdi32full!NtGdiQueryFontAssocInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiQueryFontAssocInfo(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiQueryFontAssocInfo[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiQueryFontAssocInfo(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiQueryFontAssocInfo[null_zero]");
    // gdi32full!NtGdiRemoveFontMemResourceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveFontMemResourceEx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRemoveFontMemResourceEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveFontMemResourceEx(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "NtGdiRemoveFontMemResourceEx[calib_invalid_handle_zero]");
    // gdi32full!NtGdiRemoveFontResourceW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveFontResourceW(FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRemoveFontResourceW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveFontResourceW(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiRemoveFontResourceW[null_ptr_flag1]");
    // gdi32full!NtGdiRemoveMergeFont
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveMergeFont(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRemoveMergeFont[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRemoveMergeFont(InvalidHwnd<HDC>(), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRemoveMergeFont[calib_invalid_handle_zero]");
    // gdi32full!NtGdiResetDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiResetDC(FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x6U, "NtGdiResetDC[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiResetDC(FromBits<std::uintptr_t>(1ULL), FromBits<void*>(0ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiResetDC[null_ptr_flag1]");
    // gdi32full!NtGdiResizePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiResizePalette(FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiResizePalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiResizePalette(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiResizePalette[alt_flags_invalid]");
    // gdi32full!NtGdiRestoreDC
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRestoreDC(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRestoreDC[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRestoreDC(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiRestoreDC[invalid_handle_scratch]");
    // gdi32full!NtGdiRoundRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRoundRect(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "NtGdiRoundRect[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiRoundRect(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x6U, "NtGdiRoundRect[alt_flags_invalid]");
    // gdi32full!NtGdiSTROBJ_bEnum
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiSTROBJ_bEnum(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(2U)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiSTROBJ_bEnum[opt_null_out]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiSTROBJ_bEnum(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiSTROBJ_bEnum[invalid_handle_scratch]");
    // gdi32full!NtGdiSTROBJ_bEnumPositionsOnly
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiSTROBJ_bEnumPositionsOnly(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL), bank.Scratch<void*>(2U)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiSTROBJ_bEnumPositionsOnly[opt_null_out]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiSTROBJ_bEnumPositionsOnly(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U), bank.Scratch<void*>(2U)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiSTROBJ_bEnumPositionsOnly[invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_26)
{
    RaiiBank bank;
    // gdi32full!NtGdiSTROBJ_bGetAdvanceWidths
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSTROBJ_bGetAdvanceWidths(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_bGetAdvanceWidths[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSTROBJ_bGetAdvanceWidths(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_bGetAdvanceWidths[invalid_handle_scratch]");
    // gdi32full!NtGdiSTROBJ_dwGetCodePage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSTROBJ_dwGetCodePage(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_dwGetCodePage[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSTROBJ_dwGetCodePage(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSTROBJ_dwGetCodePage[null_zero]");
    // gdi32full!NtGdiSTROBJ_vEnumStart
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiSTROBJ_vEnumStart(FromBits<void*>(0ULL)), { 0xC000000DULL, 0xC0000002ULL }, "NtGdiSTROBJ_vEnumStart[null_zero]");
    // gdi32full!NtGdiScaleRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x0U, "NtGdiScaleRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiScaleRgn[null_zero]");
    // gdi32full!NtGdiScaleValues
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleValues(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U), bank.SizedStruct<void*>(2U, 256U)), 0x0ULL, false, 0x0U, "NtGdiScaleValues[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleValues(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "NtGdiScaleValues[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiScaleViewportExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleViewportExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(5U, 256U)), 0x0ULL, false, 0x0U, "NtGdiScaleViewportExtEx[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleViewportExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiScaleViewportExtEx[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiScaleWindowExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleWindowExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<void*>(5U, 256U)), 0x0ULL, false, 0x0U, "NtGdiScaleWindowExtEx[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiScaleWindowExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U)), 0x0ULL, false, 0x0U, "NtGdiScaleWindowExtEx[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiSelectBitmap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectBitmap(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiSelectBitmap[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectBitmap(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiSelectBitmap[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiSelectBrush
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectBrush(InvalidHandle<HDC>(), InvalidHandle<HBRUSH>()), 0x0ULL, false, 0x0U, "NtGdiSelectBrush[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectBrush(FromBits<HDC>(0ULL), FromBits<HBRUSH>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectBrush[null_zero]");
    // gdi32full!NtGdiSelectClipPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectClipPath(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectClipPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectClipPath(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectClipPath[null_zero]");
    // gdi32full!NtGdiSelectFont
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectFont(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 256U)), 0x0ULL, false, 0x0U, "NtGdiSelectFont[calib_invalid_handle_cap256]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectFont(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "NtGdiSelectFont[calib_invalid_handle_scratch]");
    // gdi32full!NtGdiSelectPen
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectPen(InvalidHandle<HDC>(), InvalidHandle<HPEN>()), 0x0ULL, false, 0x0U, "NtGdiSelectPen[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSelectPen(FromBits<HDC>(0ULL), FromBits<HPEN>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSelectPen[null_zero]");
    // gdi32full!NtGdiSetBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetBitmapAttributes(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetBitmapAttributes(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiSetBitmapAttributes[alt_flags_invalid]");
    // gdi32full!NtGdiSetBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetBrushAttributes(FromBits<HBRUSH>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetBrushAttributes(FromBits<HBRUSH>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetBrushAttributes[null_zero]");
    // gdi32full!NtGdiSetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetColorAdjustment(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorAdjustment[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetColorAdjustment(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorAdjustment[alt_flags_invalid]");
    // gdi32full!NtGdiSetColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetColorSpace(InvalidHandle<HDC>(), FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorSpace[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetColorSpace(FromBits<HDC>(0ULL), FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetColorSpace[null_zero]");
    // gdi32full!NtGdiSetDIBitsToDeviceInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetDIBitsToDeviceInternal(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetDIBitsToDeviceInternal[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetDIBitsToDeviceInternal(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiSetDIBitsToDeviceInternal[alt_flags_invalid]");
    // gdi32full!NtGdiSetFontEnumeration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetFontEnumeration(FromBits<std::uint32_t>(1ULL)), 0x12ULL, false, 0x0U, "NtGdiSetFontEnumeration[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetFontEnumeration(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x12ULL, false, 0x0U, "NtGdiSetFontEnumeration[alt_flags_invalid]");
    // gdi32full!NtGdiSetFontXform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetFontXform(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetFontXform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetFontXform(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetFontXform[null_zero]");
    // gdi32full!NtGdiSetIcmMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetIcmMode(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetIcmMode[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetIcmMode(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x0U, "NtGdiSetIcmMode[calib_inv_h_scratch]");
    // gdi32full!NtGdiSetLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetLayout(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetLayout[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetLayout(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetLayout[alt_flags_invalid]");
    // gdi32full!NtGdiSetMagicColors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetMagicColors(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetMagicColors[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetMagicColors(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetMagicColors[null_zero]");
    // gdi32full!NtGdiSetMetaRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetMetaRgn(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiSetMetaRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetMetaRgn(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetMetaRgn[null_zero]");
    // gdi32full!NtGdiSetOPMSigningKeyAndSequenceNumbers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(kScratchBytes)), 0xC01E05E4ULL, false, 0x0U, "NtGdiSetOPMSigningKeyAndSequenceNumbers[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetOPMSigningKeyAndSequenceNumbers(bank.Scratch<void*>(0U), FromBits<std::uintptr_t>(0ULL)), 0xC01E05E4ULL, false, 0x0U, "NtGdiSetOPMSigningKeyAndSequenceNumbers[invalid_handle_scratch]");
    // gdi32full!NtGdiSetPUMPDOBJ
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetPUMPDOBJ(FromBits<std::uint64_t*>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPUMPDOBJ[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_27)
{
    RaiiBank bank;
    // gdi32full!NtGdiSetPixel
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetPixel(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetPixel[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetPixel(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiSetPixel[alt_flags_invalid]");
    // gdi32full!NtGdiSetPixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetPixelFormat(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPixelFormat[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetPixelFormat(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetPixelFormat[null_zero]");
    // gdi32full!NtGdiSetRectRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetRectRgn(InvalidHandle<HRGN>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetRectRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetRectRgn(FromBits<HRGN>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetRectRgn[null_zero]");
    // gdi32full!NtGdiSetSizeDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetSizeDevice(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSizeDevice[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetSizeDevice(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSizeDevice[null_zero]");
    // gdi32full!NtGdiSetSystemPaletteUse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetSystemPaletteUse(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSystemPaletteUse[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetSystemPaletteUse(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetSystemPaletteUse[calib_invalid_handle_zero]");
    // gdi32full!NtGdiSetTextJustification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetTextJustification(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetTextJustification[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetTextJustification(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "NtGdiSetTextJustification[calib_invalid_handle_cap256]");
    // gdi32full!NtGdiSetUMPDSandboxState
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetUMPDSandboxState(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiSetUMPDSandboxState[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetUMPDSandboxState(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiSetUMPDSandboxState[alt_flags_invalid]");
    // gdi32full!NtGdiSetVirtualResolution
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetVirtualResolution(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetVirtualResolution[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSetVirtualResolution(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSetVirtualResolution[null_zero]");
    // gdi32full!NtGdiStartDoc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStartDoc(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStartDoc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStartDoc(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiStartDoc[null_ptr_flag1]");
    // gdi32full!NtGdiStartPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStartPage(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStartPage[null_zero]");
    // gdi32full!NtGdiStretchBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStretchBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiStretchBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStretchBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiStretchBlt[alt_flags_invalid]");
    // gdi32full!NtGdiStretchDIBitsInternal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStretchDIBitsInternal(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<void*>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiStretchDIBitsInternal[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStretchDIBitsInternal(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(9U), bank.Scratch<void*>(10U), FromBits<std::size_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::size_t>(0ULL), FromBits<std::uintptr_t>(0ULL), bank.Scratch<void*>(15U)), 0x0ULL, false, 0x0U, "NtGdiStretchDIBitsInternal[invalid_handle_scratch]");
    // gdi32full!NtGdiStrokeAndFillPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStrokeAndFillPath(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiStrokeAndFillPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStrokeAndFillPath(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiStrokeAndFillPath[alt_flags_invalid]");
    // gdi32full!NtGdiStrokePath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStrokePath(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiStrokePath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiStrokePath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiStrokePath[null_zero]");
    // gdi32full!NtGdiSwapBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSwapBuffers(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiSwapBuffers[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiSwapBuffers(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiSwapBuffers[null_zero]");
    // gdi32full!NtGdiTransformPoints
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiTransformPoints(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiTransformPoints[size_query_zero_buf]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiTransformPoints(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), bank.Scratch<void*>(3U), FromBits<std::uint32_t>(0ULL)), { 0x1ULL, 0x0ULL }, "NtGdiTransformPoints[invalid_handle_scratch]");
    // gdi32full!NtGdiTransparentBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiTransparentBlt(FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x57U, "NtGdiTransparentBlt[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiTransparentBlt(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x57U, "NtGdiTransparentBlt[alt_flags_invalid]");
    // gdi32full!NtGdiUMPDEngFreeUserMem
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUMPDEngFreeUserMem(FromBits<std::uintptr_t>(0ULL)), 0x1ULL, false, 0x0U, "NtGdiUMPDEngFreeUserMem[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUMPDEngFreeUserMem(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUMPDEngFreeUserMem[null_ptr_flag1]");
    // gdi32full!NtGdiUnloadPrinterDriver
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUnloadPrinterDriver(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiUnloadPrinterDriver[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUnloadPrinterDriver(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUnloadPrinterDriver[null_ptr_flag1]");
    // gdi32full!NtGdiUnmapMemFont
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiUnmapMemFont(FromBits<void*>(0ULL)), { 0x1ULL, 0x0ULL }, "NtGdiUnmapMemFont[null_zero]");
    // gdi32full!NtGdiUnrealizeObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUnrealizeObject(FromBits<HGDIOBJ>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUnrealizeObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUnrealizeObject(FromBits<HGDIOBJ>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiUnrealizeObject[null_zero]");
    // gdi32full!NtGdiUpdateColors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUpdateColors(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiUpdateColors[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUpdateColors(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiUpdateColors[alt_flags_invalid]");
    // gdi32full!NtGdiUpdateTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUpdateTransform(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "NtGdiUpdateTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiUpdateTransform(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiUpdateTransform[null_zero]");
    // gdi32full!NtGdiWidenPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiWidenPath(FromBits<std::uintptr_t>(1ULL)), 0x0ULL, false, 0x0U, "NtGdiWidenPath[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiWidenPath(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "NtGdiWidenPath[alt_flags_invalid]");
    // gdi32full!NtGdiXFORMOBJ_bApplyXform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXFORMOBJ_bApplyXform(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiXFORMOBJ_bApplyXform[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXFORMOBJ_bApplyXform(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(3U), bank.Scratch<void*>(4U)), 0x0ULL, false, 0x0U, "NtGdiXFORMOBJ_bApplyXform[invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_28)
{
    RaiiBank bank;
    // gdi32full!NtGdiXFORMOBJ_iGetXform
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiXFORMOBJ_iGetXform(bank.Scratch<void*>(0U), bank.Scratch<void*>(1U)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiXFORMOBJ_iGetXform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeNtGdiXFORMOBJ_iGetXform(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), { 0xFFFFFFFFULL, 0x0ULL }, "NtGdiXFORMOBJ_iGetXform[null_zero]");
    // gdi32full!NtGdiXLATEOBJ_cGetPalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_cGetPalette(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL), FromBits<std::uint32_t>(1ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_cGetPalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_cGetPalette(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_cGetPalette[invalid_handle_scratch]");
    // gdi32full!NtGdiXLATEOBJ_hGetColorTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_hGetColorTransform(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_hGetColorTransform[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_hGetColorTransform(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "NtGdiXLATEOBJ_hGetColorTransform[null_zero]");
    // gdi32full!NtGdiXLATEOBJ_iXlate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_iXlate(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(1ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXLATEOBJ_iXlate[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeNtGdiXLATEOBJ_iXlate(bank.Scratch<void*>(0U), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "NtGdiXLATEOBJ_iXlate[invalid_handle_scratch]");
    // gdi32full!OffsetClipRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetClipRgn(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "OffsetClipRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetClipRgn(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "OffsetClipRgn[null_zero]");
    // gdi32full!OffsetViewportOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetViewportOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<POINT*>(3U, 64U)), 0x0ULL, false, 0x6U, "OffsetViewportOrgEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetViewportOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<POINT*>(3U, 32U)), 0x0ULL, false, 0x6U, "OffsetViewportOrgEx[calib_inv_h_sized32]");
    // gdi32full!OffsetWindowOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetWindowOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<POINT*>(3U, 64U)), 0x0ULL, false, 0x6U, "OffsetWindowOrgEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeOffsetWindowOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<POINT*>(3U, 32U)), 0x0ULL, false, 0x6U, "OffsetWindowOrgEx[calib_inv_h_sized32]");
    // gdi32full!PaintRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintRgn(InvalidHandle<HDC>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x6U, "PaintRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePaintRgn(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x6U, "PaintRgn[null_zero]");
    // gdi32full!PathToRegion
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathToRegion(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "PathToRegion[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePathToRegion(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "PathToRegion[null_zero]");
    // gdi32full!Pie
    bank.ResetError();
    ExpectExactOutcome(API::InvokePie(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Pie[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePie(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "Pie[null_zero]");
    // gdi32full!PlayEnhMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlayEnhMetaFile(InvalidHwnd<HDC>(), InvalidHandle<HENHMETAFILE>(), bank.SizedStruct<const RECT*>(2U, 64U)), 0x0ULL, false, 0x6U, "PlayEnhMetaFile[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlayEnhMetaFile(InvalidHwnd<HDC>(), InvalidHandle<HENHMETAFILE>(), bank.SizedStruct<const RECT*>(2U, 32U)), 0x0ULL, false, 0x6U, "PlayEnhMetaFile[calib_inv_h_sized32]");
    // gdi32full!PlayMetaFile
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlayMetaFile(FromBits<HDC>(0ULL), FromBits<HMETAFILE>(0ULL)), 0x0ULL, false, 0x0U, "PlayMetaFile[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlayMetaFile(InvalidHwnd<HDC>(), InvalidHandle<HMETAFILE>()), 0x0ULL, false, 0x0U, "PlayMetaFile[calib_invalid_handle_scratch]");
    // gdi32full!PlgBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlgBlt(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "PlgBlt[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePlgBlt(InvalidHwnd<HDC>(), FromBits<const POINT*>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "PlgBlt[calib_inv_h_zero]");
    // gdi32full!PolyBezier
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezier(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyBezier[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezier(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyBezier[calib_inv_h_sized32]");
    // gdi32full!PolyBezierTo
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezierTo(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyBezierTo[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezierTo(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyBezierTo[calib_inv_h_sized32]");
    // gdi32full!PolyBezierToImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezierToImpl(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PolyBezierToImpl[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyBezierToImpl(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 32U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "PolyBezierToImpl[calib_inv_h_sized32]");
    // gdi32full!PolyDrawImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyDrawImpl(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U), bank.SizedStruct<const std::uint8_t*>(2U, 64U), FromBits<std::uint32_t>(kScratchBytes)), 0x0ULL, false, 0x6U, "PolyDrawImpl[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyDrawImpl(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 32U), bank.SizedStruct<const std::uint8_t*>(2U, 32U), FromBits<std::uint32_t>(16ULL)), 0x0ULL, false, 0x6U, "PolyDrawImpl[calib_inv_h_sized32]");
    // gdi32full!PolyPatBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPatBlt(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 64U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PolyPatBlt[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPatBlt(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<void*>(2U, 32U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "PolyPatBlt[calib_inv_h_sized32]");
    // gdi32full!PolyPolygon
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPolygon(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), bank.SizedStruct<const std::int32_t*>(2U, 64U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyPolygon[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPolygon(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), bank.SizedStruct<const std::int32_t*>(2U, 32U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyPolygon[calib_inv_h_sized32]");
    // gdi32full!PolyPolyline
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPolyline(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), bank.SizedStruct<const std::uint32_t*>(2U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyPolyline[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyPolyline(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), bank.SizedStruct<const std::uint32_t*>(2U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolyPolyline[calib_inv_h_sized32]");
    // gdi32full!PolyTextOutA
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyTextOutA(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "PolyTextOutA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyTextOutA(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "PolyTextOutA[calib_invalid_handle_scratch]");
    // gdi32full!PolyTextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyTextOutW(FromBits<HDC>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "PolyTextOutW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyTextOutW(InvalidHwnd<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "PolyTextOutW[calib_invalid_handle_scratch]");
    // gdi32full!Polygon
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolygon(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "Polygon[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolygon(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "Polygon[calib_inv_h_sized32]");
    // gdi32full!Polyline
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyline(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 64U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "Polyline[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolyline(InvalidHwnd<HDC>(), bank.SizedStruct<const POINT*>(1U, 32U), FromBits<std::int32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "Polyline[calib_inv_h_sized32]");
    // gdi32full!PolylineToImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolylineToImpl(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolylineToImpl[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePolylineToImpl(InvalidHwnd<HDC>(), bank.SizedStruct<const void*>(1U, 32U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "PolylineToImpl[calib_inv_h_sized32]");
}

TEST(Func_Cap3_Gdi32Full, Group_29)
{
    RaiiBank bank;
    // gdi32full!PtVisible
    bank.ResetError();
    ExpectExactOutcome(API::InvokePtVisible(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "PtVisible[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokePtVisible(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "PtVisible[null_zero]");
    // gdi32full!QueryFontAssocStatus
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFontAssocStatus(), 0x0ULL, false, 0x0U, "QueryFontAssocStatus[calib_zero_arg]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeQueryFontAssocStatus(), 0x0ULL, false, 0x0U, "QueryFontAssocStatus[zero_arg_idempotent_repeat]");
    // gdi32full!RealizePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealizePalette(InvalidHandle<HDC>()), 0xFFFFFFFFULL, false, 0x6U, "RealizePalette[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRealizePalette(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "RealizePalette[null_zero]");
    // gdi32full!RectVisible
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRectVisible(FromBits<HDC>(0ULL), FromBits<const RECT*>(0ULL)), 0x0ULL, false, 0x0U, "RectVisible[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRectVisible(InvalidHwnd<HDC>(), bank.Scratch<const RECT*>(1U)), 0xFFFFFFFFULL, false, 0x0U, "RectVisible[calib_invalid_handle_scratch]");
    // gdi32full!RemoveFontMemResourceEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontMemResourceEx(FromBits<HANDLE>(0ULL)), 0x0ULL, false, 0x57U, "RemoveFontMemResourceEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontMemResourceEx(InvalidHandle<HANDLE>()), 0x0ULL, false, 0x0U, "RemoveFontMemResourceEx[calib_invalid_handle_zero]");
    // gdi32full!RemoveFontResourceA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceA(FromBits<const char*>(0ULL)), 0x0ULL, false, 0x0U, "RemoveFontResourceA[null_zero]");
    // gdi32full!RemoveFontResourceExA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RemoveFontResourceExA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceExA(FromBits<const char*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "RemoveFontResourceExA[null_ptr_flag1]");
    // gdi32full!RemoveFontResourceExW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "RemoveFontResourceExW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceExW(FromBits<const wchar_t*>(0ULL), FromBits<std::uint32_t>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "RemoveFontResourceExW[null_ptr_flag1]");
    // gdi32full!RemoveFontResourceWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRemoveFontResourceWImpl(FromBits<const wchar_t*>(0ULL)), 0x0ULL, false, 0x0U, "RemoveFontResourceWImpl[null_zero]");
    // gdi32full!ResetDCA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetDCA(InvalidHwnd<HDC>(), bank.SizedStruct<const DEVMODEA*>(1U, 64U)), 0x0ULL, false, 0x0U, "ResetDCA[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetDCA(InvalidHwnd<HDC>(), bank.SizedStruct<const DEVMODEA*>(1U, 32U)), 0x0ULL, false, 0x0U, "ResetDCA[calib_inv_h_sized32]");
    // gdi32full!ResetDCWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResetDCWImpl(FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x6U, "ResetDCWImpl[null_zero]");
    // gdi32full!ResizePalette
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePalette(FromBits<HPALETTE>(1ULL), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "ResizePalette[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeResizePalette(FromBits<HPALETTE>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "ResizePalette[null_zero]");
    // gdi32full!RestoreDCImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRestoreDCImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x6U, "RestoreDCImpl[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRestoreDCImpl(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "RestoreDCImpl[invalid_handle_scratch]");
    // gdi32full!RoundRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoundRect(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "RoundRect[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeRoundRect(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "RoundRect[null_zero]");
    // gdi32full!SaveDCImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveDCImpl(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x6U, "SaveDCImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSaveDCImpl(FromBits<void*>(0ULL)), 0x0ULL, false, 0x6U, "SaveDCImpl[null_zero]");
    // gdi32full!ScaleViewportExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScaleViewportExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<SIZE*>(5U, 64U)), 0x0ULL, false, 0x6U, "ScaleViewportExtEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScaleViewportExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<SIZE*>(5U, 32U)), 0x0ULL, false, 0x6U, "ScaleViewportExtEx[calib_inv_h_sized32]");
    // gdi32full!ScaleWindowExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScaleWindowExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<SIZE*>(5U, 64U)), 0x0ULL, false, 0x6U, "ScaleWindowExtEx[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScaleWindowExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.SizedStruct<SIZE*>(5U, 32U)), 0x0ULL, false, 0x6U, "ScaleWindowExtEx[calib_inv_h_sized32]");
    // gdi32full!ScriptApplyDigitSubstitution
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptApplyDigitSubstitution(bank.SizedStruct<const void*>(0U, 256U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "ScriptApplyDigitSubstitution[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptApplyDigitSubstitution(bank.Scratch<const void*>(0U), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x0ULL, false, 0x0U, "ScriptApplyDigitSubstitution[invalid_handle_scratch]");
    // gdi32full!ScriptApplyLogicalWidth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptApplyLogicalWidth(bank.SizedStruct<const std::int32_t*>(0U, 256U), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(3U, 256U), bank.SizedStruct<const void*>(4U, 256U), bank.SizedStruct<const std::int32_t*>(5U, 256U), bank.SizedStruct<const void*>(6U, 256U), bank.Scratch<ABC*>(7U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptApplyLogicalWidth[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptApplyLogicalWidth(bank.Scratch<const std::int32_t*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<const std::int32_t*>(5U), bank.Scratch<const void*>(6U), bank.Scratch<ABC*>(7U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptApplyLogicalWidth[invalid_handle_scratch]");
    // gdi32full!ScriptBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptBreak(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptBreak(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(2U), bank.Scratch<void*>(3U)), 0x80004005ULL, false, 0x0U, "ScriptBreak[invalid_handle_scratch]");
    // gdi32full!ScriptCPtoX
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptCPtoX(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(4U, 256U), bank.SizedStruct<const void*>(5U, 256U), bank.SizedStruct<const std::int32_t*>(6U, 256U), bank.SizedStruct<const void*>(7U, 256U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptCPtoX[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptCPtoX(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(4U), bank.Scratch<const void*>(5U), bank.Scratch<const std::int32_t*>(6U), bank.Scratch<const void*>(7U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptCPtoX[invalid_handle_scratch]");
    // gdi32full!ScriptCacheGetHeight
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptCacheGetHeight(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<std::int32_t*>(2U)), 0x80004005ULL, false, 0x0U, "ScriptCacheGetHeight[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptCacheGetHeight(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptCacheGetHeight[null_zero]");
    // gdi32full!ScriptGetCMap
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetCMap(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<std::uint16_t*>(5U)), 0x80004005ULL, false, 0x0U, "ScriptGetCMap[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetCMap(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetCMap[null_zero]");
    // gdi32full!ScriptGetFontAlternateGlyphs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontAlternateGlyphs(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetFontAlternateGlyphs[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontAlternateGlyphs(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint16_t*>(8U), bank.Scratch<std::int32_t*>(9U)), 0x80070057ULL, false, 0x0U, "ScriptGetFontAlternateGlyphs[calib_invalid_handle_scratch]");
    // gdi32full!ScriptGetFontFeatureTags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontFeatureTags(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetFontFeatureTags[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontFeatureTags(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<std::int32_t*>(7U)), 0x80070057ULL, false, 0x0U, "ScriptGetFontFeatureTags[calib_invalid_handle_scratch]");
}

TEST(Func_Cap3_Gdi32Full, Group_30)
{
    RaiiBank bank;
    // gdi32full!ScriptGetFontLanguageTags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontLanguageTags(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetFontLanguageTags[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontLanguageTags(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(5U), bank.Scratch<std::int32_t*>(6U)), 0x80070057ULL, false, 0x0U, "ScriptGetFontLanguageTags[calib_invalid_handle_scratch]");
    // gdi32full!ScriptGetFontProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontProperties(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U)), 0x80004005ULL, false, 0x0U, "ScriptGetFontProperties[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontProperties(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetFontProperties[null_zero]");
    // gdi32full!ScriptGetFontScriptTags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontScriptTags(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetFontScriptTags[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetFontScriptTags(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), bank.Scratch<void*>(2U), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::int32_t*>(5U)), 0x80070057ULL, false, 0x0U, "ScriptGetFontScriptTags[calib_invalid_handle_scratch]");
    // gdi32full!ScriptGetGlyphABCWidth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetGlyphABCWidth(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::uint16_t>(0ULL), bank.Scratch<ABC*>(3U)), 0x80004005ULL, false, 0x0U, "ScriptGetGlyphABCWidth[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetGlyphABCWidth(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<ABC*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptGetGlyphABCWidth[null_zero]");
    // gdi32full!ScriptGetLogicalWidths
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetLogicalWidths(bank.SizedStruct<const void*>(0U, 256U), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::int32_t*>(3U, 256U), bank.SizedStruct<const std::uint16_t*>(4U, 256U), bank.SizedStruct<const void*>(5U, 256U), bank.Scratch<std::int32_t*>(6U)), 0x0ULL, false, 0x0U, "ScriptGetLogicalWidths[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetLogicalWidths(bank.Scratch<const void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::int32_t*>(3U), bank.Scratch<const std::uint16_t*>(4U), bank.Scratch<const void*>(5U), bank.Scratch<std::int32_t*>(6U)), 0x0ULL, false, 0x0U, "ScriptGetLogicalWidths[invalid_handle_scratch]");
    // gdi32full!ScriptGetProperties
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetProperties(bank.Scratch<void*>(0U), FromBits<std::int32_t*>(0ULL)), 0x0ULL, false, 0x0U, "ScriptGetProperties[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptGetProperties(bank.Scratch<void*>(0U), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "ScriptGetProperties[invalid_handle_scratch]");
    // gdi32full!ScriptIsComplex
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptIsComplex(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "ScriptIsComplex[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptIsComplex(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "ScriptIsComplex[invalid_handle_scratch]");
    // gdi32full!ScriptItemize
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptItemize(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptItemize[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptItemize(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::int32_t*>(6U)), 0x80070057ULL, false, 0x0U, "ScriptItemize[invalid_handle_scratch]");
    // gdi32full!ScriptItemizeOpenType
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptItemizeOpenType(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptItemizeOpenType[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptItemizeOpenType(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::uint32_t*>(6U), bank.Scratch<std::int32_t*>(7U)), 0x80070057ULL, false, 0x0U, "ScriptItemizeOpenType[invalid_handle_scratch]");
    // gdi32full!ScriptJustify
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptJustify(bank.SizedStruct<const void*>(0U, 256U), bank.SizedStruct<const std::int32_t*>(1U, 256U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0x80070057ULL, false, 0x0U, "ScriptJustify[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptJustify(bank.Scratch<const void*>(0U), bank.Scratch<const std::int32_t*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<std::int32_t*>(5U)), 0x80070057ULL, false, 0x0U, "ScriptJustify[invalid_handle_scratch]");
    // gdi32full!ScriptLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptLayout(FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint8_t*>(1U, 256U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x80070057ULL, false, 0x0U, "ScriptLayout[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptLayout(FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint8_t*>(1U), bank.Scratch<std::int32_t*>(2U), bank.Scratch<std::int32_t*>(3U)), 0x80070057ULL, false, 0x0U, "ScriptLayout[invalid_handle_scratch]");
    // gdi32full!ScriptPlace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptPlace(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL), FromBits<ABC*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptPlace[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptPlace(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), FromPtr<const std::uint16_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(4U), bank.Scratch<void*>(5U), bank.Scratch<std::int32_t*>(6U), bank.Scratch<std::uint64_t*>(7U), bank.Scratch<ABC*>(8U)), 0x0ULL, false, 0x0U, "ScriptPlace[calib_invalid_handle_scratch]");
    // gdi32full!ScriptPositionSingleGlyph
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptPositionSingleGlyph(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint64_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptPositionSingleGlyph[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptPositionSingleGlyph(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U), bank.SizedStruct<void*>(2U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint64_t>(0ULL), bank.SizedStruct<std::int32_t*>(10U, 64U), bank.SizedStruct<std::uint64_t*>(11U, 64U)), 0x80070057ULL, false, 0x0U, "ScriptPositionSingleGlyph[calib_inv_h_scratch]");
    // gdi32full!ScriptRecordDigitSubstitution
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptRecordDigitSubstitution(FromBits<std::uint32_t>(1ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "ScriptRecordDigitSubstitution[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptRecordDigitSubstitution(FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(1U)), 0x0ULL, false, 0x0U, "ScriptRecordDigitSubstitution[invalid_handle_scratch]");
    // gdi32full!ScriptShape
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptShape(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<std::uint16_t*>(0ULL), FromBits<void*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptShape[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptShape(InvalidHwnd<HDC>(), bank.Scratch<void*>(1U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<void*>(5U), bank.Scratch<std::uint16_t*>(6U), bank.Scratch<std::uint16_t*>(7U), bank.Scratch<void*>(8U), bank.Scratch<std::int32_t*>(9U)), 0x0ULL, false, 0x0U, "ScriptShape[calib_invalid_handle_scratch]");
    // gdi32full!ScriptStringAnalyse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringAnalyse(bank.LiveDc<HDC>(), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<void*>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringAnalyse[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringAnalyse(InvalidHandle<HDC>(), bank.Scratch<const void*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), InvalidHandle<std::int32_t>(), bank.Scratch<void*>(7U), bank.Scratch<void*>(8U), bank.Scratch<const std::int32_t*>(9U), bank.Scratch<void*>(10U), bank.Scratch<const std::uint8_t*>(11U), bank.Scratch<void*>(12U)), 0x80070057ULL, false, 0x0U, "ScriptStringAnalyse[invalid_handle_scratch]");
    // gdi32full!ScriptStringCPtoX
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringCPtoX(bank.Scratch<void*>(0U), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t>(1ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringCPtoX[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringCPtoX(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringCPtoX[calib_null_zero]");
    // gdi32full!ScriptStringFree
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringFree(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringFree[null_zero]");
    // gdi32full!ScriptStringGetLogicalWidths
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringGetLogicalWidths(bank.Scratch<void*>(0U), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringGetLogicalWidths[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringGetLogicalWidths(bank.Scratch<void*>(0U), bank.Scratch<std::int32_t*>(1U)), 0x0ULL, false, 0x0U, "ScriptStringGetLogicalWidths[invalid_handle_scratch]");
    // gdi32full!ScriptStringGetOrder
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringGetOrder(bank.Scratch<void*>(0U), FromBits<std::uint32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringGetOrder[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringGetOrder(bank.Scratch<void*>(0U), bank.Scratch<std::uint32_t*>(1U)), 0x80070057ULL, false, 0x0U, "ScriptStringGetOrder[invalid_handle_scratch]");
    // gdi32full!ScriptStringOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringOut(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.SizedStruct<const RECT*>(4U, 256U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringOut[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringOut(bank.Scratch<void*>(0U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const RECT*>(4U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringOut[invalid_handle_scratch]");
    // gdi32full!ScriptStringValidate
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringValidate(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "ScriptStringValidate[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringValidate(FromBits<void*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringValidate[calib_null_zero]");
    // gdi32full!ScriptStringXtoCP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptStringXtoCP(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t*>(0ULL), FromBits<std::int32_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptStringXtoCP[calib_null_zero]");
    // gdi32full!ScriptString_pLogAttr
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptString_pLogAttr(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "ScriptString_pLogAttr[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptString_pLogAttr(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ScriptString_pLogAttr[calib_null_zero]");
    // gdi32full!ScriptString_pSize
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeScriptString_pSize(FromBits<void*>(1ULL)), { 0x1A9ULL, 0x119ULL }, "ScriptString_pSize[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptString_pSize(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ScriptString_pSize[calib_null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_31)
{
    RaiiBank bank;
    // gdi32full!ScriptString_pcOutChars
    bank.ResetError();
    ExpectOutcomeOneOf(API::InvokeScriptString_pcOutChars(FromBits<void*>(1ULL)), { 0x199ULL, 0x109ULL }, "ScriptString_pcOutChars[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptString_pcOutChars(FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "ScriptString_pcOutChars[calib_null_zero]");
    // gdi32full!ScriptSubstituteSingleGlyph
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptSubstituteSingleGlyph(FromBits<HDC>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t>(0ULL), FromBits<std::uint16_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptSubstituteSingleGlyph[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptSubstituteSingleGlyph(InvalidHwnd<HDC>(), bank.SizedStruct<void*>(1U, 64U), bank.SizedStruct<void*>(2U, 64U), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint16_t>(0ULL), bank.Scratch<std::uint16_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptSubstituteSingleGlyph[calib_inv_h_scratch]");
    // gdi32full!ScriptTextOut
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptTextOut(bank.LiveDc<HDC>(), FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const RECT*>(0ULL), FromBits<const void*>(0ULL), FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<const std::uint16_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<const std::int32_t*>(0ULL), FromBits<const std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "ScriptTextOut[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptTextOut(InvalidHandle<HDC>(), bank.Scratch<void*>(1U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<const RECT*>(5U), bank.Scratch<const void*>(6U), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(9U), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::int32_t*>(11U), bank.Scratch<const std::int32_t*>(12U), bank.Scratch<const std::uint64_t*>(13U)), 0x80004005ULL, false, 0x0U, "ScriptTextOut[invalid_handle_scratch]");
    // gdi32full!ScriptXtoCP
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptXtoCP(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes), FromBits<std::int32_t>(0ULL), bank.SizedStruct<const std::uint16_t*>(3U, 256U), bank.SizedStruct<const void*>(4U, 256U), bank.SizedStruct<const std::int32_t*>(5U, 256U), bank.SizedStruct<const void*>(6U, 256U), bank.Scratch<std::int32_t*>(7U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptXtoCP[sized_scratch_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeScriptXtoCP(FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const std::uint16_t*>(3U), bank.Scratch<const void*>(4U), bank.Scratch<const std::int32_t*>(5U), bank.Scratch<const void*>(6U), bank.Scratch<std::int32_t*>(7U), bank.Scratch<std::int32_t*>(8U)), 0x80070057ULL, false, 0x0U, "ScriptXtoCP[invalid_handle_scratch]");
    // gdi32full!SelectBrushLocal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectBrushLocal(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SelectBrushLocal[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectBrushLocal(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SelectBrushLocal[calib_null_zero]");
    // gdi32full!SelectClipPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipPath(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SelectClipPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipPath(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SelectClipPath[null_zero]");
    // gdi32full!SelectClipPathImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipPathImpl(InvalidHandle<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SelectClipPathImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipPathImpl(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SelectClipPathImpl[null_zero]");
    // gdi32full!SelectClipRgnImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipRgnImpl(InvalidHandle<HDC>(), InvalidHandle<HRGN>()), 0x0ULL, false, 0x6U, "SelectClipRgnImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectClipRgnImpl(FromBits<HDC>(0ULL), FromBits<HRGN>(0ULL)), 0x0ULL, false, 0x6U, "SelectClipRgnImpl[null_zero]");
    // gdi32full!SelectFontLocal
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectFontLocal(FromBits<void*>(1ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SelectFontLocal[arg0_one]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSelectFontLocal(FromBits<void*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x0U, "SelectFontLocal[calib_null_zero]");
    // gdi32full!SetAbortProc
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAbortProc(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetAbortProc[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetAbortProc(FromBits<HDC>(0ULL), bank.Scratch<void*>(1U)), 0xFFFFFFFFULL, false, 0x6U, "SetAbortProc[null_first_out_scratch]");
    // gdi32full!SetArcDirection
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetArcDirection(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetArcDirection[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetArcDirection(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetArcDirection[null_zero]");
    // gdi32full!SetBitmapAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapAttributes(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "SetBitmapAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapAttributes(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SetBitmapAttributes[alt_flags_invalid]");
    // gdi32full!SetBitmapBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapBits(FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetBitmapBits[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapBits(InvalidHwnd<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetBitmapBits[calib_invalid_handle_zero]");
    // gdi32full!SetBitmapDimensionEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapDimensionEx(FromBits<HBITMAP>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "SetBitmapDimensionEx[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBitmapDimensionEx(InvalidHwnd<HBITMAP>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x0U, "SetBitmapDimensionEx[calib_invalid_handle_zero]");
    // gdi32full!SetBkModeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBkModeImpl(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetBkModeImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBkModeImpl(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetBkModeImpl[null_zero]");
    // gdi32full!SetBoundsRect
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBoundsRect(FromBits<HDC>(0ULL), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetBoundsRect[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBoundsRect(InvalidHwnd<HDC>(), FromBits<const RECT*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetBoundsRect[calib_invalid_handle_zero]");
    // gdi32full!SetBrushAttributes
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBrushAttributes(FromBits<std::uintptr_t>(1ULL), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "SetBrushAttributes[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBrushAttributes(FromBits<std::uintptr_t>(0xFFFFFFFFFFFFFFFFULL), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "SetBrushAttributes[alt_flags_invalid]");
    // gdi32full!SetBrushOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetBrushOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x6U, "SetBrushOrgEx[calib_inv_h_zero]");
    // gdi32full!SetColorAdjustment
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetColorAdjustment(InvalidHwnd<HDC>(), FromBits<const COLORADJUSTMENT*>(0ULL)), 0x0ULL, false, 0x6U, "SetColorAdjustment[calib_inv_h_zero]");
    // gdi32full!SetColorSpace
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetColorSpace(InvalidHandle<HDC>(), FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x6U, "SetColorSpace[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetColorSpace(FromBits<HDC>(0ULL), FromBits<HCOLORSPACE>(0ULL)), 0x0ULL, false, 0x6U, "SetColorSpace[null_zero]");
    // gdi32full!SetDCBrushColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDCBrushColor(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "SetDCBrushColor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDCBrushColor(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0xFFFFFFFFULL, false, 0x57U, "SetDCBrushColor[calib_inv_h_scratch]");
    // gdi32full!SetDCPenColor
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDCPenColor(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "SetDCPenColor[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDCPenColor(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0xFFFFFFFFULL, false, 0x57U, "SetDCPenColor[calib_inv_h_scratch]");
    // gdi32full!SetDIBColorTable
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBColorTable(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBColorTable[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBColorTable(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBColorTable[calib_invalid_handle_zero]");
    // gdi32full!SetDIBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBits(InvalidHwnd<HDC>(), InvalidHwnd<HBITMAP>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBits[calib_inv_h_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBits(InvalidHwnd<HDC>(), FromBits<HBITMAP>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBits[calib_invalid_handle_zero]");
    // gdi32full!SetDIBitsToDevice
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBitsToDevice(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBitsToDevice[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDIBitsToDevice(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetDIBitsToDevice[calib_invalid_handle_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_32)
{
    RaiiBank bank;
    // gdi32full!SetDeviceGammaRamp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDeviceGammaRamp(FromBits<HDC>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SetDeviceGammaRamp[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetDeviceGammaRamp(InvalidHwnd<HDC>(), FromBits<void*>(0ULL)), 0x0ULL, false, 0x57U, "SetDeviceGammaRamp[calib_invalid_handle_zero]");
    // gdi32full!SetEnhMetaFileBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetEnhMetaFileBits(FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0xDU, "SetEnhMetaFileBits[null_zero]");
    // gdi32full!SetFontEnumeration
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFontEnumeration(FromBits<std::uint32_t>(1ULL)), 0x12ULL, false, 0x0U, "SetFontEnumeration[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetFontEnumeration(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x12ULL, false, 0x0U, "SetFontEnumeration[alt_flags_invalid]");
    // gdi32full!SetGraphicsMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetGraphicsMode(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetGraphicsMode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetGraphicsMode(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x57U, "SetGraphicsMode[null_zero]");
    // gdi32full!SetICMModeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetICMModeImpl(FromBits<void*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetICMModeImpl[null_zero]");
    // gdi32full!SetICMProfileA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetICMProfileA(FromBits<HDC>(0ULL), FromBits<char*>(0ULL)), 0x0ULL, false, 0x57U, "SetICMProfileA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetICMProfileA(InvalidHwnd<HDC>(), FromBits<char*>(0ULL)), 0x0ULL, false, 0x57U, "SetICMProfileA[calib_invalid_handle_zero]");
    // gdi32full!SetICMProfileW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetICMProfileW(FromBits<HDC>(0ULL), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "SetICMProfileW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetICMProfileW(InvalidHwnd<HDC>(), FromBits<wchar_t*>(0ULL)), 0x0ULL, false, 0x57U, "SetICMProfileW[calib_invalid_handle_zero]");
    // gdi32full!SetLayout
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLayout(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetLayout[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLayout(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetLayout[null_zero]");
    // gdi32full!SetLayoutWidth
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLayoutWidth(FromBits<std::uintptr_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "SetLayoutWidth[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetLayoutWidth(InvalidHwnd<std::uintptr_t>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x0U, "SetLayoutWidth[calib_inv_h_zero]");
    // gdi32full!SetMapperFlags
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMapperFlags(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "SetMapperFlags[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMapperFlags(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x57U, "SetMapperFlags[null_zero]");
    // gdi32full!SetMetaFileBitsEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMetaFileBitsEx(FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL)), 0x0ULL, false, 0xDU, "SetMetaFileBitsEx[null_zero]");
    // gdi32full!SetMetaRgn
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMetaRgn(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "SetMetaRgn[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetMetaRgn(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "SetMetaRgn[null_zero]");
    // gdi32full!SetPaletteEntries
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPaletteEntries(FromBits<HPALETTE>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<const PALETTEENTRY*>(0ULL)), 0x0ULL, false, 0x0U, "SetPaletteEntries[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPaletteEntries(InvalidHwnd<HPALETTE>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.OutLen<const PALETTEENTRY*>(3U, 0ULL)), 0x0ULL, false, 0x0U, "SetPaletteEntries[calib_invalid_handle_scratch]");
    // gdi32full!SetPixelFormat
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPixelFormat(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<const PIXELFORMATDESCRIPTOR*>(0ULL)), 0x0ULL, false, 0x57U, "SetPixelFormat[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPixelFormat(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const PIXELFORMATDESCRIPTOR*>(0ULL)), 0x0ULL, false, 0x6U, "SetPixelFormat[null_zero]");
    // gdi32full!SetPixelV
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPixelV(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetPixelV[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPixelV(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(static_cast<std::uint64_t>('A'))), 0x0ULL, false, 0x6U, "SetPixelV[calib_inv_h_scratch]");
    // gdi32full!SetPolyFillMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPolyFillMode(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetPolyFillMode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPolyFillMode(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetPolyFillMode[null_zero]");
    // gdi32full!SetPolyFillModeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPolyFillModeImpl(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetPolyFillModeImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetPolyFillModeImpl(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetPolyFillModeImpl[null_zero]");
    // gdi32full!SetRelAbs
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetRelAbs(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetRelAbs[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetRelAbs(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetRelAbs[null_zero]");
    // gdi32full!SetStretchBltMode
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetStretchBltMode(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetStretchBltMode[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetStretchBltMode(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetStretchBltMode[null_zero]");
    // gdi32full!SetStretchBltModeImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetStretchBltModeImpl(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetStretchBltModeImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetStretchBltModeImpl(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x6U, "SetStretchBltModeImpl[null_zero]");
    // gdi32full!SetSystemPaletteUse
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSystemPaletteUse(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetSystemPaletteUse[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetSystemPaletteUse(InvalidHwnd<HDC>(), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "SetSystemPaletteUse[calib_invalid_handle_zero]");
    // gdi32full!SetTextAlign
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextAlign(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextAlign[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextAlign(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextAlign[null_zero]");
    // gdi32full!SetTextAlignImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextAlignImpl(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextAlignImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextAlignImpl(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextAlignImpl[null_zero]");
    // gdi32full!SetTextCharacterExtra
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextCharacterExtra(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL)), 0x80000000ULL, false, 0x57U, "SetTextCharacterExtra[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextCharacterExtra(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL)), 0x80000000ULL, false, 0x57U, "SetTextCharacterExtra[null_zero]");
    // gdi32full!SetTextColorImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextColorImpl(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextColorImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextColorImpl(FromBits<HDC>(0ULL), FromBits<std::uint32_t>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "SetTextColorImpl[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_33)
{
    RaiiBank bank;
    // gdi32full!SetTextJustification
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextJustification(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(kScratchBytes)), 0x0ULL, false, 0x0U, "SetTextJustification[calib_inv_h_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetTextJustification(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(16ULL)), 0x0ULL, false, 0x0U, "SetTextJustification[calib_inv_h_sized32]");
    // gdi32full!SetViewportExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetViewportExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x6U, "SetViewportExtEx[calib_inv_h_zero]");
    // gdi32full!SetViewportOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetViewportOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x6U, "SetViewportOrgEx[calib_inv_h_zero]");
    // gdi32full!SetVirtualResolution
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVirtualResolution(InvalidHandle<HDC>(), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetVirtualResolution[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetVirtualResolution(FromBits<HDC>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL), FromBits<std::uintptr_t>(0ULL)), 0x0ULL, false, 0x0U, "SetVirtualResolution[null_zero]");
    // gdi32full!SetWinMetaFileBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWinMetaFileBits(FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), bank.LiveDc<HDC>(), FromBits<const void*>(0ULL)), 0x0ULL, false, 0xDU, "SetWinMetaFileBits[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWinMetaFileBits(FromBits<std::uint32_t>(0ULL), FromBits<const std::uint8_t*>(0ULL), FromBits<HDC>(0ULL), FromBits<const void*>(0ULL)), 0x0ULL, false, 0xDU, "SetWinMetaFileBits[null_zero]");
    // gdi32full!SetWindowExtEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowExtEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<SIZE*>(0ULL)), 0x0ULL, false, 0x6U, "SetWindowExtEx[calib_inv_h_zero]");
    // gdi32full!SetWindowOrgEx
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWindowOrgEx(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<POINT*>(0ULL)), 0x0ULL, false, 0x6U, "SetWindowOrgEx[calib_inv_h_zero]");
    // gdi32full!SetWorldTransform
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSetWorldTransform(InvalidHwnd<HDC>(), FromBits<const XFORM*>(0ULL)), 0x0ULL, false, 0x6U, "SetWorldTransform[calib_inv_h_zero]");
    // gdi32full!StartDocA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartDocA(FromBits<HDC>(0ULL), FromBits<const DOCINFOA*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartDocA[null_zero]");
    // gdi32full!StartDocW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartDocW(FromBits<HDC>(0ULL), FromBits<const DOCINFOW*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartDocW[null_zero]");
    // gdi32full!StartDocWImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartDocWImpl(FromBits<void*>(0ULL), FromBits<const void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartDocWImpl[null_zero]");
    // gdi32full!StartFormPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartFormPage(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartFormPage[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartFormPage(InvalidHwnd<HDC>()), 0xFFFFFFFFULL, false, 0x6U, "StartFormPage[calib_inv_h_zero]");
    // gdi32full!StartPage
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartPage(FromBits<HDC>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartPage[null_zero]");
    // gdi32full!StartPageImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStartPageImpl(FromBits<void*>(0ULL)), 0xFFFFFFFFULL, false, 0x6U, "StartPageImpl[null_zero]");
    // gdi32full!StretchBlt
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchBlt(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "StretchBlt[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchBlt(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), InvalidHwnd<HDC>(), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::int32_t>(static_cast<std::uint64_t>('A')), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "StretchBlt[calib_inv_h_scratch]");
    // gdi32full!StretchDIBits
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchDIBits(bank.LiveDc<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const void*>(0ULL), FromBits<const BITMAPINFO*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "StretchDIBits[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchDIBits(InvalidHandle<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), bank.Scratch<const void*>(9U), bank.Scratch<const BITMAPINFO*>(10U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "StretchDIBits[invalid_handle_scratch]");
    // gdi32full!StretchDIBitsImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchDIBitsImpl(bank.LiveDc<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x1ULL, false, 0x0U, "StretchDIBitsImpl[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStretchDIBitsImpl(InvalidHandle<HDC>(), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL), bank.Scratch<void*>(9U), bank.Scratch<void*>(10U), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x6U, "StretchDIBitsImpl[invalid_handle_scratch]");
    // gdi32full!StrokeAndFillPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrokeAndFillPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "StrokeAndFillPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrokeAndFillPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "StrokeAndFillPath[null_zero]");
    // gdi32full!StrokePathImpl
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrokePathImpl(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "StrokePathImpl[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeStrokePathImpl(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "StrokePathImpl[null_zero]");
    // gdi32full!SwapBuffers
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwapBuffers(bank.LiveDc<HDC>()), 0x1ULL, false, 0x0U, "SwapBuffers[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeSwapBuffers(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "SwapBuffers[invalid_handle_scratch]");
    // gdi32full!TextOutA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTextOutA(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const char*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "TextOutA[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTextOutA(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const char*>(kEmptyAnsi), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "TextOutA[calib_invalid_handle_scratch]");
    // gdi32full!TextOutW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTextOutW(FromBits<HDC>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<const wchar_t*>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "TextOutW[null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTextOutW(InvalidHwnd<HDC>(), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "TextOutW[calib_invalid_handle_scratch]");
    // gdi32full!TraceLoggingGdiBatchInProcessing
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceLoggingGdiBatchInProcessing(FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x0U, "TraceLoggingGdiBatchInProcessing[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTraceLoggingGdiBatchInProcessing(FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "TraceLoggingGdiBatchInProcessing[alt_flags_invalid]");
    // gdi32full!TranslateCharsetInfo
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateCharsetInfo(FromBits<std::uint32_t*>(0ULL), FromBits<CHARSETINFO*>(0ULL), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x0U, "TranslateCharsetInfo[calib_null_zero]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeTranslateCharsetInfo(bank.Scratch<std::uint32_t*>(0U), bank.Scratch<CHARSETINFO*>(1U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x57U, "TranslateCharsetInfo[calib_typed_scratch]");
    // gdi32full!UnrealizeObject
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnrealizeObject(FromBits<HGDIOBJ>(1ULL)), 0x0ULL, false, 0x0U, "UnrealizeObject[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUnrealizeObject(FromBits<HGDIOBJ>(0ULL)), 0x0ULL, false, 0x0U, "UnrealizeObject[null_zero]");
}

TEST(Func_Cap3_Gdi32Full, Group_34)
{
    RaiiBank bank;
    // gdi32full!UpdateColors
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateColors(InvalidHandle<HDC>()), 0x0ULL, false, 0x0U, "UpdateColors[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateColors(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x0U, "UpdateColors[null_zero]");
    // gdi32full!UpdateICMRegKeyA
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateICMRegKeyA(FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x32U, "UpdateICMRegKeyA[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateICMRegKeyA(FromBits<std::uint32_t>(0ULL), bank.Scratch<char*>(1U), bank.Scratch<char*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "UpdateICMRegKeyA[invalid_handle_scratch]");
    // gdi32full!UpdateICMRegKeyW
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateICMRegKeyW(FromBits<std::uint32_t>(1ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(1ULL)), 0x0ULL, false, 0x32U, "UpdateICMRegKeyW[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUpdateICMRegKeyW(FromBits<std::uint32_t>(0ULL), bank.Scratch<wchar_t*>(1U), bank.Scratch<wchar_t*>(2U), FromBits<std::uint32_t>(0ULL)), 0x0ULL, false, 0x32U, "UpdateICMRegKeyW[invalid_handle_scratch]");
    // gdi32full!UspAllocCache
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUspAllocCache(FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "UspAllocCache[null_zero]");
    // gdi32full!UspAllocTemp
    bank.ResetError();
    ExpectExactOutcome(API::InvokeUspAllocTemp(FromBits<std::size_t>(0ULL), FromBits<std::uint64_t*>(0ULL)), 0x80070057ULL, false, 0x0U, "UspAllocTemp[null_zero]");
    // gdi32full!WidenPath
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWidenPath(InvalidHandle<HDC>()), 0x0ULL, false, 0x6U, "WidenPath[invalid_handle_scratch]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeWidenPath(FromBits<HDC>(0ULL)), 0x0ULL, false, 0x6U, "WidenPath[null_zero]");
    // gdi32full!XLATEOBJ_piVector
    bank.ResetError();
    ExpectExactOutcome(API::InvokeXLATEOBJ_piVector(bank.Scratch<void*>(0U)), 0x0ULL, false, 0x0U, "XLATEOBJ_piVector[invalid_handle_scratch]");
    // gdi32full!bInitSystemAndFontsDirectoriesW
    bank.ResetError();
    ExpectExactOutcome(API::InvokebInitSystemAndFontsDirectoriesW(bank.Scratch<char**>(0U), bank.Scratch<char**>(1U)), 0x1ULL, false, 0x0U, "bInitSystemAndFontsDirectoriesW[invalid_handle_scratch]");
    // gdi32full!bMakePathNameW
    bank.ResetError();
    ExpectExactOutcome(API::InvokebMakePathNameW(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), FromBits<std::uint32_t*>(0ULL)), 0x0ULL, false, 0x57U, "bMakePathNameW[opt_null_out]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokebMakePathNameW(bank.Scratch<wchar_t*>(0U), bank.Scratch<wchar_t*>(1U), bank.Scratch<void*>(2U), bank.Scratch<std::uint32_t*>(3U)), 0x0ULL, false, 0x57U, "bMakePathNameW[invalid_handle_scratch]");
    // gdi32full!cGetTTFFromFOT
    bank.ResetError();
    ExpectExactOutcome(API::InvokecGetTTFFromFOT(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(1ULL), bank.Scratch<char*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::int32_t>(1ULL)), 0x0ULL, false, 0x0U, "cGetTTFFromFOT[alt_flags_1]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokecGetTTFFromFOT(bank.Scratch<wchar_t*>(0U), FromBits<std::uint32_t>(0xFFFFFFFFFFFFFFFFULL), bank.Scratch<char*>(2U), bank.Scratch<std::uint32_t*>(3U), bank.Scratch<std::uint32_t*>(4U), bank.Scratch<std::uint32_t*>(5U), FromBits<std::int32_t>(0xFFFFFFFFFFFFFFFFULL)), 0x0ULL, false, 0x0U, "cGetTTFFromFOT[alt_flags_invalid]");
    // gdi32full!ftsWordBreak
    bank.ResetError();
    ExpectExactOutcome(API::InvokeftsWordBreak(FromPtr<const wchar_t*>(kSampleWide), FromBits<std::int32_t>(0ULL), FromBits<std::uint8_t*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ftsWordBreak[size_query_zero_buf]");
    bank.ResetError();
    ExpectExactOutcome(API::InvokeftsWordBreak(FromPtr<const wchar_t*>(kEmptyWide), FromBits<std::int32_t>(0ULL), bank.Scratch<std::uint8_t*>(2U), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x1ULL, false, 0x0U, "ftsWordBreak[invalid_handle_scratch]");
    // gdi32full!gdiPlaySpoolStream
    bank.ResetError();
    ExpectExactOutcome(API::InvokegdiPlaySpoolStream(FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<char*>(0ULL), FromBits<std::uint32_t>(0ULL), FromBits<std::uint32_t*>(0ULL), FromBits<void*>(0ULL)), 0x0ULL, false, 0x78U, "gdiPlaySpoolStream[null_zero]");
    // gdi32full!hdcCreateDCW
    bank.ResetError();
    ExpectExactOutcome(API::InvokehdcCreateDCW(FromBits<void*>(0ULL), FromBits<void*>(0ULL), FromBits<const void*>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL), FromBits<std::int32_t>(0ULL)), 0x0ULL, false, 0x0U, "hdcCreateDCW[null_zero]");
}
