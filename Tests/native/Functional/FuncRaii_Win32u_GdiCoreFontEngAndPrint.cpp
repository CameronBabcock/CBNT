/// @file FuncRaii_Win32u_GdiCoreFontEngAndPrint.cpp
/// @brief Strongly-typed C++23 RAII functional tests for win32u.dll GDI DC, Drawing, Blt, Path,
///        Clip, Region, Transform, Bitmap, DIB, Brush, Pen, Palette, ColorSpace, ICM, Surface,
///        DPI, Font, Text, Glyph, UFI, EUDC, Printing/Spool, OPM Cert, and NtGdiEng*/*OBJ_* syscalls.
/// @note Zero legacy slot-arena, zero legacy calibrated macros, zero Cap3Fixtures,
///       zero reinterpret_cast/const_cast, 100% Session-0/Session-1/Win32/x64/FPH safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using Fix::ExpectBoolFalse;
using Fix::ExpectBoolTrue;
using Fix::ExpectNtErr;
using Fix::ExpectPtrNonNull;
using Fix::ExpectPtrNull;
using Fix::ExpectValEq;
using Fix::ExpectValNe;
using Fix::ExpectVoidOk;
using Fix::ExpectWin32Err;

[[nodiscard]] inline HDC BogusHdc() noexcept
{
    return std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HBITMAP BogusHbitmap() noexcept
{
    return std::bit_cast<HBITMAP>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HRGN BogusHrgn() noexcept
{
    return std::bit_cast<HRGN>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HBRUSH BogusHbrush() noexcept
{
    return std::bit_cast<HBRUSH>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HPALETTE BogusHpal() noexcept
{
    return std::bit_cast<HPALETTE>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline HCOLORSPACE BogusHcs() noexcept
{
    return std::bit_cast<HCOLORSPACE>(static_cast<std::uintptr_t>(0x12345678ULL));
}

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
}

// ============================================================================
// 1. Drawing, Blt, Path, Clip, Region, Bounds, and MiterLimit GDI Syscalls
// ============================================================================

TEST(Func_Raii_Win32u_GdiCoreFontEngAndPrint, DrawingBltPathClipRegionAndMiterLimit)
{
    Fix::ScopedMemoryDc dc(32, 32);
    Fix::ScopedMemoryDc srcDc(32, 32);
    ASSERT_TRUE(dc.Valid());
    ASSERT_TRUE(srcDc.Valid());
    const HDC badDc = BogusHdc();

    // NtGdiFlush (returns 0 on user-mode flush call)
    ExpectValEq(NT::InvokeNtGdiFlush(), 0ULL, "NtGdiFlush_live");

    // NtGdiSetMiterLimit: invalid/null DC deterministic negative boundaries
    // (win32kfull!NtGdiSetMiterLimit reads limit bits from RDX while header passes float in XMM1,
    //  so invalid/null DC boundaries are 100% deterministic across x64 & Win32 without touching headers.)
    {
        float oldMiter = 0.0f;
        ExpectBoolFalse(NT::InvokeNtGdiSetMiterLimit(badDc, 8.0f, &oldMiter), "NtGdiSetMiterLimit_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetMiterLimit(nullptr, 8.0f, &oldMiter), "NtGdiSetMiterLimit_null_dc");
    }

    // Blt family: NtGdiBitBlt, NtGdiStretchBlt, NtGdiPatBlt, NtGdiTransparentBlt, NtGdiMaskBlt, NtGdiPlgBlt
    {
        srcDc.Pixels()[0] = 0x00112233U;
        ExpectBoolTrue(
            NT::InvokeNtGdiBitBlt(dc.Dc(), 0, 0, 8U, 8U, srcDc.Dc(), 0U, 0U, SRCCOPY, 0U, 0U),
            "NtGdiBitBlt_live");
        ExpectBoolTrue(
            NT::InvokeNtGdiStretchBlt(dc.Dc(), 0U, 0U, 16U, 16U, srcDc.Dc(), 0U, 0U, 8U, 8U, SRCCOPY, 0U),
            "NtGdiStretchBlt_live");
        ExpectBoolTrue(NT::InvokeNtGdiPatBlt(dc.Dc(), 0, 0, 8, 8, PATCOPY), "NtGdiPatBlt_live");
        ExpectBoolTrue(
            NT::InvokeNtGdiTransparentBlt(dc.Dc(), 0, 0, 8, 8, srcDc.Dc(), 0, 0, 8, 8, RGB(255, 0, 255)),
            "NtGdiTransparentBlt_live");
        ExpectBoolTrue(
            NT::InvokeNtGdiMaskBlt(dc.Dc(), 0U, 0U, 8U, 8U, srcDc.Dc(), 0U, 0U, nullptr, 0U, 0U, MAKEROP4(SRCCOPY, SRCCOPY), 0U),
            "NtGdiMaskBlt_live");

        std::array<POINT, 3> plgPts{ POINT{ 0, 0 }, POINT{ 8, 0 }, POINT{ 0, 8 } };
        ExpectBoolTrue(
            NT::InvokeNtGdiPlgBlt(dc.Dc(), plgPts.data(), srcDc.Dc(), 0U, 0U, 8U, 8U, nullptr, 0U, 0U, 0U),
            "NtGdiPlgBlt_live");
    }

    // Vector drawing: NtGdiRoundRect, NtGdiArcInternal, NtGdiPolyDraw, NtGdiPolyPolyDraw
    {
        ExpectBoolTrue(NT::InvokeNtGdiRoundRect(dc.Dc(), 2, 2, 20, 20, 4, 4), "NtGdiRoundRect_live");
        ExpectBoolTrue(NT::InvokeNtGdiArcInternal(0U /*GdiArc*/, dc.Dc(), 2U, 2U, 20U, 20U, 2U, 10U, 20U, 10U), "NtGdiArcInternal_live");

        std::array<POINT, 3> pts{ POINT{ 1, 1 }, POINT{ 10, 1 }, POINT{ 10, 10 } };
        std::array<std::uint8_t, 3> types{ PT_MOVETO, PT_LINETO, PT_LINETO };
        ExpectBoolTrue(NT::InvokeNtGdiPolyDraw(dc.Dc(), pts.data(), types.data(), 3), "NtGdiPolyDraw_live");

        std::array<std::uint32_t, 1> counts{ 3U };
        ExpectBoolTrue(
            NT::InvokeNtGdiPolyPolyDraw(dc.Dc(), pts.data(), std::bit_cast<NT::ULongPtr>(counts.data()), 1U, 1U /*I_POLYPOLYGON*/),
            "NtGdiPolyPolyDraw_polygon");
        ExpectBoolFalse(
            NT::InvokeNtGdiPolyPolyDraw(badDc, pts.data(), std::bit_cast<NT::ULongPtr>(counts.data()), 1U, 1U),
            "NtGdiPolyPolyDraw_bad_dc");
    }

    // Path lifecycle: CloseFigure, FlattenPath, WidenPath, StrokePath, PathToRegion, SelectClipPath, AbortPath
    {
        ASSERT_NE(::BeginPath(dc.Dc()), 0);
        ASSERT_NE(::MoveToEx(dc.Dc(), 2, 2, nullptr), 0);
        ASSERT_NE(::LineTo(dc.Dc(), 20, 2), 0);
        ASSERT_NE(::LineTo(dc.Dc(), 20, 20), 0);
        ExpectBoolTrue(NT::InvokeNtGdiCloseFigure(dc.Dc()), "NtGdiCloseFigure_live");
        ASSERT_NE(::EndPath(dc.Dc()), 0);
        ExpectBoolTrue(NT::InvokeNtGdiFlattenPath(dc.Dc()), "NtGdiFlattenPath_live");
        ExpectBoolTrue(NT::InvokeNtGdiWidenPath(dc.Dc()), "NtGdiWidenPath_live");
        ExpectBoolTrue(NT::InvokeNtGdiStrokePath(dc.Dc()), "NtGdiStrokePath_live");

        ASSERT_NE(::BeginPath(dc.Dc()), 0);
        ASSERT_NE(::Rectangle(dc.Dc(), 4, 4, 24, 24), 0);
        ASSERT_NE(::EndPath(dc.Dc()), 0);
        const auto rPathRgn = NT::InvokeNtGdiPathToRegion(dc.Dc());
        ASSERT_TRUE(rPathRgn.has_value() && *rPathRgn != nullptr);
        Fix::ScopedGdiObject ownedPathRgn(*rPathRgn);

        ASSERT_NE(::BeginPath(dc.Dc()), 0);
        ASSERT_NE(::Rectangle(dc.Dc(), 0, 0, 32, 32), 0);
        ASSERT_NE(::EndPath(dc.Dc()), 0);
        ExpectBoolTrue(NT::InvokeNtGdiSelectClipPath(dc.Dc(), RGN_COPY), "NtGdiSelectClipPath_live");

        ASSERT_NE(::BeginPath(dc.Dc()), 0);
        ExpectBoolTrue(NT::InvokeNtGdiAbortPath(dc.Dc()), "NtGdiAbortPath_live");
    }

    // Clip, Region, Visibility, and BoundsRect
    {
        Fix::ScopedGdiObject rgn(::CreateRectRgn(0, 0, 16, 16));
        ASSERT_TRUE(static_cast<bool>(rgn));
        Fix::ScopedGdiObject brush(::CreateSolidBrush(RGB(0x20, 0x40, 0x60)));
        ASSERT_TRUE(static_cast<bool>(brush));

        ExpectBoolTrue(NT::InvokeNtGdiSetRectRgn(static_cast<HRGN>(rgn.Get()), 2, 2, 20, 20), "NtGdiSetRectRgn_live");
        ExpectBoolTrue(NT::InvokeNtGdiFrameRgn(dc.Dc(), static_cast<HRGN>(rgn.Get()), static_cast<HBRUSH>(brush.Get()), 1, 1), "NtGdiFrameRgn_live");
        ExpectBoolTrue(NT::InvokeNtGdiInvertRgn(dc.Dc(), static_cast<HRGN>(rgn.Get())), "NtGdiInvertRgn_live");

        // NtGdiExtCreateRegion: real RGNDATA from GetRegionData + null negative
        const DWORD rgnBytes = ::GetRegionData(static_cast<HRGN>(rgn.Get()), 0U, nullptr);
        ASSERT_GT(rgnBytes, 0U);
        std::vector<std::uint8_t> rgnData(rgnBytes, 0U);
        ASSERT_EQ(::GetRegionData(static_cast<HRGN>(rgn.Get()), rgnBytes, std::bit_cast<LPRGNDATA>(rgnData.data())), rgnBytes);
        const auto rExtRgn = NT::InvokeNtGdiExtCreateRegion(nullptr, rgnBytes, rgnData.data());
        ASSERT_TRUE(rExtRgn.has_value() && *rExtRgn != nullptr);
        Fix::ScopedGdiObject ownedExtRgn(*rExtRgn);
        ExpectPtrNull(NT::InvokeNtGdiExtCreateRegion(nullptr, 0U, nullptr), "NtGdiExtCreateRegion_null");

        ExpectValNe(NT::InvokeNtGdiExcludeClipRect(dc.Dc(), 0, 0, 4, 4), 0ULL, "NtGdiExcludeClipRect_live");
        ExpectValNe(NT::InvokeNtGdiIntersectClipRect(dc.Dc(), 0, 0, 32, 32), 0ULL, "NtGdiIntersectClipRect_live");
        ExpectValNe(NT::InvokeNtGdiOffsetClipRgn(dc.Dc(), 0, 0), 0ULL, "NtGdiOffsetClipRgn_live");

        RECT clipRc{};
        ExpectValNe(NT::InvokeNtGdiGetAppClipBox(dc.Dc(), &clipRc), 0ULL, "NtGdiGetAppClipBox_live");
        ExpectValNe(NT::InvokeNtGdiGetRandomRgn(dc.Dc(), static_cast<HRGN>(rgn.Get()), SYSRGN), -1, "NtGdiGetRandomRgn_sysrgn");

        ExpectBoolTrue(NT::InvokeNtGdiPtVisible(dc.Dc(), 10, 10), "NtGdiPtVisible_inside");
        RECT visRc{ 8, 8, 16, 16 };
        ExpectBoolTrue(NT::InvokeNtGdiRectVisible(dc.Dc(), &visRc), "NtGdiRectVisible_inside");

        RECT bndRc{ 0, 0, 16, 16 };
        ExpectValNe(NT::InvokeNtGdiSetBoundsRect(dc.Dc(), &bndRc, DCB_ENABLE | DCB_ACCUMULATE), 0ULL, "NtGdiSetBoundsRect_live");
        RECT outBnd{};
        ExpectValNe(NT::InvokeNtGdiGetBoundsRect(dc.Dc(), &outBnd, 0U), 0ULL, "NtGdiGetBoundsRect_live");
    }
}

// ============================================================================
// 2. Transforms, Layout, Bitmaps, DIBs, Brushes, Pens, and DC Queries
// ============================================================================

TEST(Func_Raii_Win32u_GdiCoreFontEngAndPrint, TransformsBitmapsDibsBrushesAndDcQueries)
{
    Fix::ScopedMemoryDc dc(32, 32);
    ASSERT_TRUE(dc.Valid());
    const HDC badDc = BogusHdc();

    // Transforms, Scaling, Layout, MirrorWindowOrg, VirtualResolution
    {
        ASSERT_NE(::SetGraphicsMode(dc.Dc(), GM_ADVANCED), 0);
        XFORM xf{ 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
        ExpectBoolTrue(NT::InvokeNtGdiModifyWorldTransform(dc.Dc(), &xf, MWT_IDENTITY), "NtGdiModifyWorldTransform_identity");
        XFORM outXf{};
        ExpectBoolTrue(NT::InvokeNtGdiGetTransform(dc.Dc(), 0x0203U /*GdiWorldSpaceToPageSpace*/, &outXf), "NtGdiGetTransform_world");

        std::array<POINT, 2> inPts{ POINT{ 4, 8 }, POINT{ 12, 16 } };
        std::array<POINT, 2> outPts{};
        ExpectBoolTrue(
            NT::InvokeNtGdiTransformPoints(dc.Dc(), inPts.data(), outPts.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(2U)), 0U),
            "NtGdiTransformPoints_live");
        ExpectBoolFalse(
            NT::InvokeNtGdiTransformPoints(badDc, inPts.data(), outPts.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(2U)), 0U),
            "NtGdiTransformPoints_bad_dc");

        ExpectBoolTrue(NT::InvokeNtGdiUpdateTransform(dc.Dc()), "NtGdiUpdateTransform_live");
        ExpectBoolFalse(NT::InvokeNtGdiUpdateTransform(badDc), "NtGdiUpdateTransform_bad_dc");

        ASSERT_NE(::SetMapMode(dc.Dc(), MM_ANISOTROPIC), 0);
        SIZE prevExt{};
        ExpectBoolTrue(NT::InvokeNtGdiScaleViewportExtEx(dc.Dc(), 1, 1, 1, 1, &prevExt), "NtGdiScaleViewportExtEx_live");
        ExpectBoolTrue(NT::InvokeNtGdiScaleWindowExtEx(dc.Dc(), 1, 1, 1, 1, &prevExt), "NtGdiScaleWindowExtEx_live");

        Fix::ScopedGdiObject scRgn(::CreateRectRgn(0, 0, 8, 8));
        ASSERT_TRUE(static_cast<bool>(scRgn));
        ExpectBoolFalse(NT::InvokeNtGdiScaleRgn(badDc, static_cast<HRGN>(scRgn.Get())), "NtGdiScaleRgn_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiScaleRgn(nullptr, BogusHrgn()), "NtGdiScaleRgn_null");

        std::array<std::int32_t, 4> scVals{ 10, 20, 30, 40 };
        ExpectBoolFalse(NT::InvokeNtGdiScaleValues(badDc, scVals.data(), std::bit_cast<void*>(static_cast<std::uintptr_t>(4U))), "NtGdiScaleValues_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiScaleValues(nullptr, nullptr, nullptr), "NtGdiScaleValues_null");

        ExpectBoolTrue(NT::InvokeNtGdiSetVirtualResolution(dc.Dc(), 0U, 0U, 0U, 0U), "NtGdiSetVirtualResolution_reset");
        ExpectBoolFalse(NT::InvokeNtGdiSetVirtualResolution(badDc, 96U, 96U, 96U, 96U), "NtGdiSetVirtualResolution_bad_dc");

        ExpectValEq(NT::InvokeNtGdiSetLayout(dc.Dc(), static_cast<NT::ULongPtr>(-1), 0U), 0ULL, "NtGdiSetLayout_ltr");
        ExpectValEq(NT::InvokeNtGdiSetLayout(badDc, static_cast<NT::ULongPtr>(-1), 0U), 0xFFFFFFFFULL, "NtGdiSetLayout_bad_dc");

        ExpectBoolTrue(NT::InvokeNtGdiMirrorWindowOrg(dc.Dc()), "NtGdiMirrorWindowOrg_live");
        ExpectBoolFalse(NT::InvokeNtGdiMirrorWindowOrg(badDc), "NtGdiMirrorWindowOrg_bad_dc");
    }

    // Bitmap & DIB queries/creators
    {
        std::vector<std::uint8_t> bmpBits(32U * 32U * 4U, 0x5AU);
        ExpectValNe(
            NT::InvokeNtGdiSetBitmapBits(dc.Bitmap(), static_cast<std::uint32_t>(bmpBits.size()), bmpBits.data()),
            0ULL, "NtGdiSetBitmapBits_live");
        std::vector<std::uint8_t> readBack(32U * 32U * 4U, 0U);
        ExpectValEq(
            NT::InvokeNtGdiGetBitmapBits(dc.Bitmap(), static_cast<std::int32_t>(readBack.size()), readBack.data()),
            static_cast<std::uint64_t>(readBack.size()), "NtGdiGetBitmapBits_live");

        SIZE oldDim{};
        ExpectBoolTrue(NT::InvokeNtGdiSetBitmapDimension(dc.Bitmap(), 100U, 100U, &oldDim), "NtGdiSetBitmapDimension_live");
        ExpectBoolFalse(NT::InvokeNtGdiSetBitmapDimension(BogusHbitmap(), 100U, 100U, &oldDim), "NtGdiSetBitmapDimension_bad");
        SIZE curDim{};
        ExpectBoolTrue(NT::InvokeNtGdiGetBitmapDimension(dc.Bitmap(), &curDim), "NtGdiGetBitmapDimension_live");
        EXPECT_EQ(curDim.cx, 100);
        ExpectBoolFalse(NT::InvokeNtGdiGetBitmapDimension(BogusHbitmap(), &curDim), "NtGdiGetBitmapDimension_bad");

        ExpectValEq(NT::InvokeNtGdiGetBitmapDpiScaleValue(dc.Bitmap()), 1ULL, "NtGdiGetBitmapDpiScaleValue_live");
        ExpectValEq(NT::InvokeNtGdiGetBitmapDpiScaleValue(nullptr), 1ULL, "NtGdiGetBitmapDpiScaleValue_null_default");

        ExpectValEq(NT::InvokeNtGdiGetDCDpiScaleValue(dc.Dc()), 1ULL, "NtGdiGetDCDpiScaleValue_live");
        ExpectValEq(NT::InvokeNtGdiGetDCDpiScaleValue(badDc), 1ULL, "NtGdiGetDCDpiScaleValue_bad_default");

        const auto devW = NT::InvokeNtGdiGetDeviceWidth(dc.Dc());
        ASSERT_TRUE(devW.has_value());
        EXPECT_GT(*devW, 0U);
        EXPECT_NE(*devW, 0xFFFFFFFFULL);
        ExpectValEq(NT::InvokeNtGdiGetDeviceWidth(badDc), 0xFFFFFFFFULL, "NtGdiGetDeviceWidth_bad_dc");

        std::array<std::uint32_t, 64> devCaps{};
        ExpectBoolTrue(NT::InvokeNtGdiGetDeviceCapsAll(dc.Dc(), devCaps.data()), "NtGdiGetDeviceCapsAll_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetDeviceCapsAll(badDc, devCaps.data()), "NtGdiGetDeviceCapsAll_bad_dc");

        std::uint32_t dcDw = 0U;
        ExpectBoolTrue(NT::InvokeNtGdiGetDCDword(dc.Dc(), 1U, &dcDw), "NtGdiGetDCDword_live");
        std::uint32_t prevDw = 0U;
        ExpectBoolTrue(NT::InvokeNtGdiGetAndSetDCDword(dc.Dc(), 9U /*GdiGetSetArcDirection*/, AD_COUNTERCLOCKWISE, &prevDw), "NtGdiGetAndSetDCDword_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetAndSetDCDword(badDc, 9U, AD_COUNTERCLOCKWISE, &prevDw), "NtGdiGetAndSetDCDword_bad_dc");

        // win32k NtGdiGetDCObject expects kernel LO_BITMAP_TYPE (0x00050000), not user OBJ_BITMAP (7)
        ExpectValEq(NT::InvokeNtGdiGetDCObject(dc.Dc(), 0x00050000U), std::bit_cast<NT::ULongPtr>(dc.Bitmap()), "NtGdiGetDCObject_bitmap");
        POINT dcPt{};
        ExpectBoolTrue(NT::InvokeNtGdiGetDCPoint(dc.Dc(), 1U /*GdiGetViewPortOrg*/, &dcPt), "NtGdiGetDCPoint_live");

        ExpectPtrNonNull(NT::InvokeNtGdiGetDCforBitmap(dc.Bitmap()), "NtGdiGetDCforBitmap_live");
        ExpectPtrNull(NT::InvokeNtGdiGetDCforBitmap(BogusHbitmap()), "NtGdiGetDCforBitmap_bad");

        ExpectPtrNull(NT::InvokeNtGdiGetColorSpaceforBitmap(BogusHbitmap()), "NtGdiGetColorSpaceforBitmap_bad");
        ExpectPtrNull(NT::InvokeNtGdiGetColorSpaceforBitmap(nullptr), "NtGdiGetColorSpaceforBitmap_null");

        Fix::ScopedGdiObject patBrush(::CreatePatternBrush(dc.Bitmap()));
        ASSERT_TRUE(static_cast<bool>(patBrush));
        std::uint32_t objUsage = 0U;
        ExpectPtrNonNull(
            NT::InvokeNtGdiGetObjectBitmapHandle(static_cast<HBRUSH>(patBrush.Get()), &objUsage),
            "NtGdiGetObjectBitmapHandle_pattern");
        ExpectPtrNull(NT::InvokeNtGdiGetObjectBitmapHandle(nullptr, &objUsage), "NtGdiGetObjectBitmapHandle_null");

        ExpectBoolFalse(NT::InvokeNtGdiMonoBitmap(dc.Bitmap()), "NtGdiMonoBitmap_32bpp_false");
        ExpectBoolFalse(NT::InvokeNtGdiMonoBitmap(nullptr), "NtGdiMonoBitmap_null");

        BITMAP bmpInfo{};
        ExpectValEq(NT::InvokeNtGdiExtGetObjectW(dc.Bitmap(), sizeof(bmpInfo), &bmpInfo), sizeof(bmpInfo), "NtGdiExtGetObjectW_bitmap");
        ExpectValEq(NT::InvokeNtGdiExtGetObjectW(BogusHbitmap(), sizeof(bmpInfo), &bmpInfo), 0ULL, "NtGdiExtGetObjectW_bad");

        // DIBits / CreateDIB* / CreateHatchBrush / CreatePatternBrush / ExtCreatePen / BrushOrg / Attributes
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 32;
        bmi.bmiHeader.biHeight = -32;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        ExpectValEq(
            NT::InvokeNtGdiGetDIBitsInternal(dc.Dc(), dc.Bitmap(), 0U, 32U, readBack.data(), &bmi, DIB_RGB_COLORS, static_cast<std::uint32_t>(readBack.size()), static_cast<std::uint32_t>(sizeof(bmi))),
            32ULL, "NtGdiGetDIBitsInternal_live");
        ExpectValEq(
            NT::InvokeNtGdiGetDIBitsInternal(badDc, BogusHbitmap(), 0U, 0U, nullptr, nullptr, 0U, 0U, 0U),
            0ULL, "NtGdiGetDIBitsInternal_bad");

        ExpectValEq(
            NT::InvokeNtGdiSetDIBitsToDeviceInternal(
                dc.Dc(), 0U, 0U, 32U, 32U, 0U, 0U, 0U, 32U, 0U,
                nullptr, 0U, 0U, 0U, 0, nullptr),
            0ULL, "NtGdiSetDIBitsToDeviceInternal_null_bits");
        ExpectValEq(
            NT::InvokeNtGdiSetDIBitsToDeviceInternal(badDc, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, nullptr, 0U, 0U, 0U, 0, nullptr),
            0ULL, "NtGdiSetDIBitsToDeviceInternal_bad_dc");

        // NtGdiStretchDIBitsInternal enforces exact cjMaxInfo == cjBitmapSize(pbmi, DIB_RGB_COLORS) == sizeof(BITMAPINFOHEADER) (40) for 32bpp BI_RGB
        BITMAPINFO stretchBmi{};
        stretchBmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        stretchBmi.bmiHeader.biWidth = 32;
        stretchBmi.bmiHeader.biHeight = -32;
        stretchBmi.bmiHeader.biPlanes = 1;
        stretchBmi.bmiHeader.biBitCount = 32;
        stretchBmi.bmiHeader.biCompression = BI_RGB;
        ExpectValEq(
            NT::InvokeNtGdiStretchDIBitsInternal(
                dc.Dc(), 0, 0, 8, 8, 0, 0, 8, 8, readBack.data(), &stretchBmi, DIB_RGB_COLORS, SRCCOPY,
                sizeof(BITMAPINFOHEADER), static_cast<NT::ULongPtr>(readBack.size()), nullptr),
            8ULL, "NtGdiStretchDIBitsInternal_live");
        ExpectValEq(
            NT::InvokeNtGdiStretchDIBitsInternal(badDc, 0, 0, 0, 0, 0, 0, 0, 0, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr),
            0ULL, "NtGdiStretchDIBitsInternal_bad_dc");

        ExpectPtrNull(NT::InvokeNtGdiCreateDIBBrush(nullptr, 0U, 0U, 0, 0, nullptr), "NtGdiCreateDIBBrush_null");
        ExpectPtrNull(NT::InvokeNtGdiCreateDIBSection(badDc, nullptr, nullptr, nullptr, 0U, 0U, 0U, nullptr, nullptr), "NtGdiCreateDIBSection_bad");
        ExpectPtrNull(NT::InvokeNtGdiCreateDIBitmapInternal(badDc, 0, 0, 0U, nullptr, nullptr, 0U, nullptr, 0U, 0U, nullptr), "NtGdiCreateDIBitmapInternal_bad");

        const auto rHatch = NT::InvokeNtGdiCreateHatchBrushInternal(HS_CROSS, RGB(0, 128, 255), 0);
        ASSERT_TRUE(rHatch.has_value() && *rHatch != 0U);
        Fix::ScopedGdiObject ownedHatch(std::bit_cast<HGDIOBJ>(*rHatch));

        const auto rPat2 = NT::InvokeNtGdiCreatePatternBrushInternal(dc.Bitmap(), 0U, 0U);
        ASSERT_TRUE(rPat2.has_value() && *rPat2 != 0U);
        Fix::ScopedGdiObject ownedPat2(std::bit_cast<HGDIOBJ>(*rPat2));

        const auto rPen = NT::InvokeNtGdiExtCreatePen(PS_SOLID, 1U, BS_SOLID, nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U, 0U);
        ASSERT_TRUE(rPen.has_value() && *rPen != 0U);
        Fix::ScopedGdiObject ownedPen(std::bit_cast<HGDIOBJ>(*rPen));
        ExpectPtrNull(NT::InvokeNtGdiExtCreatePen(0xFFFFFFFFU, 0U, 0xFFU, nullptr, 0U, nullptr, 999U, nullptr, 0U, 0U, 0U), "NtGdiExtCreatePen_invalid");

        POINT oldOrg{};
        ExpectBoolTrue(NT::InvokeNtGdiSetBrushOrg(dc.Dc(), 4U, 4U, &oldOrg), "NtGdiSetBrushOrg_live");
        ExpectBoolFalse(NT::InvokeNtGdiSetBrushOrg(badDc, 4U, 4U, &oldOrg), "NtGdiSetBrushOrg_bad_dc");

        ExpectPtrNull(NT::InvokeNtGdiSetBrushAttributes(BogusHbrush(), 0U), "NtGdiSetBrushAttributes_bad");
        ExpectPtrNull(NT::InvokeNtGdiSetBrushAttributes(nullptr, 1U), "NtGdiSetBrushAttributes_null");
        ExpectPtrNull(NT::InvokeNtGdiClearBrushAttributes(BogusHbrush(), 0U), "NtGdiClearBrushAttributes_bad");
        ExpectPtrNull(NT::InvokeNtGdiClearBrushAttributes(nullptr, 1U), "NtGdiClearBrushAttributes_null");

        ExpectPtrNull(NT::InvokeNtGdiSetBitmapAttributes(0U, 0U), "NtGdiSetBitmapAttributes_null");
        ExpectPtrNull(NT::InvokeNtGdiSetBitmapAttributes(0x12345678U, 1U), "NtGdiSetBitmapAttributes_bad");
        ExpectPtrNull(NT::InvokeNtGdiClearBitmapAttributes(0U, 0U), "NtGdiClearBitmapAttributes_null");
        ExpectPtrNull(NT::InvokeNtGdiClearBitmapAttributes(0x12345678U, 1U), "NtGdiClearBitmapAttributes_bad");

        // NtGdiUnrealizeObject handles HPALETTE in kernel (brushes are handled in user-mode gdi32full)
        LOGPALETTE palDesc{};
        palDesc.palVersion = 0x0300U;
        palDesc.palNumEntries = 1U;
        Fix::ScopedGdiObject unrealPal(::CreatePalette(&palDesc));
        ASSERT_TRUE(static_cast<bool>(unrealPal));
        ExpectBoolTrue(NT::InvokeNtGdiUnrealizeObject(unrealPal.Get()), "NtGdiUnrealizeObject_palette");
        ExpectBoolFalse(NT::InvokeNtGdiUnrealizeObject(nullptr), "NtGdiUnrealizeObject_null");

        ExpectBoolFalse(NT::InvokeNtGdiSetMagicColors(badDc, 0U, 0U), "NtGdiSetMagicColors_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetMagicColors(nullptr, 1U, 1U), "NtGdiSetMagicColors_null");
    }
}

// ============================================================================
// 3. Palette, ColorSpace, ICM, PixelFormat, Metafile, Surface, and DPI
// ============================================================================

TEST(Func_Raii_Win32u_GdiCoreFontEngAndPrint, PaletteColorSpaceIcmMetafileSurfaceAndDpi)
{
    Fix::ScopedMemoryDc dc(32, 32);
    ASSERT_TRUE(dc.Valid());
    const HDC badDc = BogusHdc();

    // Palette lifecycle: NtGdiCreatePaletteInternal, NtGdiDoPalette, NtGdiResizePalette, Nearest*, SystemPaletteUse, UpdateColors
    {
        struct LocalLogPal
        {
            WORD palVersion;
            WORD palNumEntries;
            PALETTEENTRY entries[2];
        };
        LocalLogPal lp{};
        lp.palVersion = 0x0300U;
        lp.palNumEntries = 2U;
        lp.entries[0] = PALETTEENTRY{ 0U, 0U, 0U, 0U };
        lp.entries[1] = PALETTEENTRY{ 255U, 255U, 255U, 0U };
        const auto rPal = NT::InvokeNtGdiCreatePaletteInternal(&lp, 2U);
        ASSERT_TRUE(rPal.has_value() && *rPal != 0U);
        Fix::ScopedGdiObject ownedPal(std::bit_cast<HGDIOBJ>(*rPal));
        const HPALETTE hPal = static_cast<HPALETTE>(ownedPal.Get());

        std::array<PALETTEENTRY, 2> outPe{};
        ExpectValEq(
            NT::InvokeNtGdiDoPalette(hPal, 0U, 2U, outPe.data(), 2U /*GdiPalGetEntries*/, 0),
            2ULL, "NtGdiDoPalette_get_entries");
        ExpectBoolTrue(NT::InvokeNtGdiResizePalette(hPal, 4U), "NtGdiResizePalette_grow");
        ExpectBoolFalse(NT::InvokeNtGdiResizePalette(BogusHpal(), 4U), "NtGdiResizePalette_bad");

        const auto nearCol = NT::InvokeNtGdiGetNearestColor(dc.Dc(), RGB(16, 32, 48));
        ASSERT_TRUE(nearCol.has_value());
        EXPECT_NE(*nearCol, static_cast<NT::ULongPtr>(CLR_INVALID));
        EXPECT_EQ(*nearCol & 0xFF000000U, 0U);
        ExpectValEq(NT::InvokeNtGdiGetNearestPaletteIndex(hPal, RGB(0, 0, 0)), 0ULL, "NtGdiGetNearestPaletteIndex_black");
        ExpectValEq(NT::InvokeNtGdiGetSystemPaletteUse(badDc), 0ULL, "NtGdiGetSystemPaletteUse_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiUpdateColors(badDc), "NtGdiUpdateColors_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiUpdateColors(nullptr), "NtGdiUpdateColors_null");
    }

    // ColorSpace & ICM
    {
        LOGCOLORSPACEW lcs{};
        lcs.lcsSignature = LCS_SIGNATURE;
        lcs.lcsVersion = 0x400U;
        lcs.lcsSize = sizeof(lcs);
        lcs.lcsCSType = LCS_sRGB;
        lcs.lcsIntent = LCS_GM_BUSINESS;
        const auto rCs = NT::InvokeNtGdiCreateColorSpace(&lcs);
        ASSERT_TRUE(rCs.has_value() && *rCs != nullptr);
        const HCOLORSPACE hCs = *rCs;
        ExpectPtrNull(NT::InvokeNtGdiSetColorSpace(badDc, hCs), "NtGdiSetColorSpace_bad_dc");
        ExpectPtrNull(NT::InvokeNtGdiSetColorSpace(nullptr, BogusHcs()), "NtGdiSetColorSpace_null");
        ExpectBoolTrue(NT::InvokeNtGdiDeleteColorSpace(hCs), "NtGdiDeleteColorSpace_live");

        COLORADJUSTMENT ca{};
        ca.caSize = sizeof(ca);
        ExpectBoolTrue(NT::InvokeNtGdiGetColorAdjustment(dc.Dc(), &ca), "NtGdiGetColorAdjustment_live");
        ExpectBoolTrue(NT::InvokeNtGdiSetColorAdjustment(dc.Dc(), &ca), "NtGdiSetColorAdjustment_live");

        ExpectPtrNull(NT::InvokeNtGdiCreateColorTransform(badDc, nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U), "NtGdiCreateColorTransform_bad");
        ExpectPtrNull(NT::InvokeNtGdiCreateColorTransform(nullptr, nullptr, nullptr, 1U, nullptr, 0U, nullptr, 0U), "NtGdiCreateColorTransform_null");
        ExpectBoolFalse(NT::InvokeNtGdiDeleteColorTransform(badDc, nullptr), "NtGdiDeleteColorTransform_bad");
        ExpectBoolFalse(NT::InvokeNtGdiDeleteColorTransform(nullptr, nullptr), "NtGdiDeleteColorTransform_null");

        std::array<PALETTEENTRY, 2> ccPe{};
        ExpectBoolFalse(NT::InvokeNtGdiColorCorrectPalette(badDc, BogusHpal(), 0U, 2U, ccPe.data(), 0U), "NtGdiColorCorrectPalette_bad");
        ExpectBoolFalse(NT::InvokeNtGdiColorCorrectPalette(nullptr, nullptr, 0U, 0U, nullptr, 0U), "NtGdiColorCorrectPalette_null");

        ExpectValEq(NT::InvokeNtGdiSetIcmMode(badDc, 0U, 0U), 0ULL, "NtGdiSetIcmMode_bad");
        ExpectValEq(NT::InvokeNtGdiSetIcmMode(nullptr, 1U, 1U), 0ULL, "NtGdiSetIcmMode_null");

        std::array<std::uint8_t, 64> icmBuf{};
        ExpectBoolFalse(NT::InvokeNtGdiIcmBrushInfo(badDc, BogusHbrush(), icmBuf.data(), nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiIcmBrushInfo_bad");
        ExpectBoolFalse(NT::InvokeNtGdiIcmBrushInfo(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 1U), "NtGdiIcmBrushInfo_null");

        ExpectBoolFalse(NT::InvokeNtGdiCheckBitmapBits(badDc, nullptr, nullptr, 0U, 0U, 0U, 0U, nullptr), "NtGdiCheckBitmapBits_bad");
        ExpectBoolFalse(NT::InvokeNtGdiCheckBitmapBits(nullptr, nullptr, nullptr, 1U, 1U, 1U, 1U, nullptr), "NtGdiCheckBitmapBits_null");
    }

    // PixelFormat, DC lifecycle, Metafile, DX Surface, HLSurf, Fullscreen, DPI, EnumObjects
    {
        PIXELFORMATDESCRIPTOR pfd{};
        ExpectValEq(NT::InvokeNtGdiDescribePixelFormat(badDc, 1, static_cast<std::uint32_t>(sizeof(pfd)), &pfd), 0ULL, "NtGdiDescribePixelFormat_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetPixelFormat(badDc, 1U), "NtGdiSetPixelFormat_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetPixelFormat(nullptr, 0U), "NtGdiSetPixelFormat_null");
        ExpectBoolFalse(NT::InvokeNtGdiSwapBuffers(badDc), "NtGdiSwapBuffers_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSwapBuffers(nullptr), "NtGdiSwapBuffers_null");

        const auto openedDc = NT::InvokeNtGdiOpenDCW(nullptr, nullptr, 0U, 0U, nullptr, 0U, 0U, nullptr, nullptr);
        ASSERT_TRUE(openedDc.has_value());
        EXPECT_NE(*openedDc, 0U);
        if (*openedDc != 0U)
        {
            EXPECT_NE(::DeleteDC(std::bit_cast<HDC>(*openedDc)), 0);
        }
        ExpectPtrNull(NT::InvokeNtGdiOpenDCW(nullptr, nullptr, 0xFFFFFFFFU, 0xFFFFFFFFU, nullptr, 0U, 0U, nullptr, nullptr), "NtGdiOpenDCW_bad_type");
        ExpectBoolFalse(NT::InvokeNtGdiResetDC(badDc, nullptr, nullptr, nullptr, nullptr), "NtGdiResetDC_bad");
        ExpectBoolFalse(NT::InvokeNtGdiResetDC(nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiResetDC_null");
        ExpectBoolFalse(NT::InvokeNtGdiMakeInfoDC(badDc, 1), "NtGdiMakeInfoDC_bad");
        ExpectBoolFalse(NT::InvokeNtGdiMakeInfoDC(nullptr, 0), "NtGdiMakeInfoDC_null");
        ExpectBoolFalse(NT::InvokeNtGdiSetSizeDevice(badDc, 32U, 32U), "NtGdiSetSizeDevice_bad");
        ExpectBoolFalse(NT::InvokeNtGdiSetSizeDevice(nullptr, 0U, 0U), "NtGdiSetSizeDevice_null");
        ExpectBoolFalse(NT::InvokeNtGdiMakeObjectXferable(badDc, 0U), "NtGdiMakeObjectXferable_bad");
        ExpectBoolFalse(NT::InvokeNtGdiMakeObjectXferable(nullptr, 1U), "NtGdiMakeObjectXferable_null");
        ExpectBoolFalse(NT::InvokeNtGdiMakeObjectUnXferable(badDc), "NtGdiMakeObjectUnXferable_bad");
        ExpectBoolFalse(NT::InvokeNtGdiMakeObjectUnXferable(nullptr), "NtGdiMakeObjectUnXferable_null");

        std::array<std::uint8_t, 64> mfBuf{};
        ExpectPtrNull(NT::InvokeNtGdiCreateServerMetaFile(0U, 0U, nullptr, 0U, 0U, 0U), "NtGdiCreateServerMetaFile_null");
        ExpectPtrNull(NT::InvokeNtGdiCreateServerMetaFile(1U, 16U, mfBuf.data(), 16U, 0U, 0U), "NtGdiCreateServerMetaFile_invalid");
        ExpectValEq(NT::InvokeNtGdiGetServerMetaFileBits(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), 0ULL, "NtGdiGetServerMetaFileBits_null");
        ExpectValEq(NT::InvokeNtGdiGetServerMetaFileBits(0x12345678U, 16U, mfBuf.data(), nullptr, nullptr, nullptr, nullptr), 0ULL, "NtGdiGetServerMetaFileBits_bad");
        ExpectBoolFalse(NT::InvokeNtGdiConvertMetafileRect(badDc, 0U), "NtGdiConvertMetafileRect_bad");
        ExpectBoolFalse(NT::InvokeNtGdiConvertMetafileRect(nullptr, 0U), "NtGdiConvertMetafileRect_null");

        ExpectPtrNull(NT::InvokeNtGdiCreateBitmapFromDxSurface(badDc, 0U, 0U, 0U, nullptr), "NtGdiCreateBitmapFromDxSurface_bad");
        ExpectPtrNull(NT::InvokeNtGdiCreateBitmapFromDxSurface(nullptr, 1U, 1U, 0U, mfBuf.data()), "NtGdiCreateBitmapFromDxSurface_null");
        ExpectPtrNull(NT::InvokeNtGdiCreateBitmapFromDxSurface2(badDc, 0U, 0U, 0U, 0U, 0, nullptr), "NtGdiCreateBitmapFromDxSurface2_bad");
        ExpectPtrNull(NT::InvokeNtGdiCreateBitmapFromDxSurface2(nullptr, 1U, 1U, 0U, 0U, 0, mfBuf.data()), "NtGdiCreateBitmapFromDxSurface2_null");
        ExpectPtrNull(NT::InvokeNtGdiCreateSessionMappedDIBSection(badDc, 0U, nullptr, nullptr, 0U, 0U, 0U, nullptr), "NtGdiCreateSessionMappedDIBSection_bad");
        ExpectPtrNull(NT::InvokeNtGdiCreateSessionMappedDIBSection(nullptr, 0U, nullptr, nullptr, 0U, 0U, 1U, nullptr), "NtGdiCreateSessionMappedDIBSection_null");

        ExpectBoolFalse(NT::InvokeNtGdiBeginGdiRendering(0U, 0U, 0U), "NtGdiBeginGdiRendering_zero");
        ExpectBoolFalse(NT::InvokeNtGdiBeginGdiRendering(0x12345678U, 1U, 0U), "NtGdiBeginGdiRendering_bad");
        ExpectBoolFalse(NT::InvokeNtGdiEndGdiRendering(0U, 0U, nullptr, 0U), "NtGdiEndGdiRendering_zero");
        ExpectBoolFalse(NT::InvokeNtGdiEndGdiRendering(1U, 0x12345678U, mfBuf.data(), 0U), "NtGdiEndGdiRendering_bad");
        ExpectBoolFalse(NT::InvokeNtGdiDrawStream(badDc, 0U, nullptr), "NtGdiDrawStream_bad");
        ExpectBoolFalse(NT::InvokeNtGdiDrawStream(nullptr, 16U, mfBuf.data()), "NtGdiDrawStream_null");

        ExpectBoolFalse(NT::InvokeNtGdiHLSurfGetInformation(nullptr, 0U, nullptr, nullptr), "NtGdiHLSurfGetInformation_null");
        ExpectBoolFalse(NT::InvokeNtGdiHLSurfGetInformation(BogusHbitmap(), 1U, mfBuf.data(), mfBuf.data()), "NtGdiHLSurfGetInformation_bad");
        ExpectBoolFalse(NT::InvokeNtGdiHLSurfSetInformation(nullptr, 0U, nullptr, 0U), "NtGdiHLSurfSetInformation_null");
        ExpectBoolFalse(NT::InvokeNtGdiHLSurfSetInformation(BogusHbitmap(), 1U, mfBuf.data(), 16U), "NtGdiHLSurfSetInformation_bad");

        std::uint32_t fsOut = 0U;
        ExpectNtErr(NT::InvokeNtGdiFullscreenControl(0U, nullptr, 0U, nullptr, &fsOut), "NtGdiFullscreenControl_null");
        ExpectNtErr(NT::InvokeNtGdiFullscreenControl(1U, mfBuf.data(), 16U, mfBuf.data(), &fsOut), "NtGdiFullscreenControl_denied");

        HDC outSpriteDc = nullptr;
        ExpectNtErr(NT::InvokeNtGdiDdCreateFullscreenSprite(nullptr, 0U, nullptr, nullptr), "NtGdiDdCreateFullscreenSprite_null");
        ExpectNtErr(NT::InvokeNtGdiDdCreateFullscreenSprite(badDc, 0U, mfBuf.data(), &outSpriteDc), "NtGdiDdCreateFullscreenSprite_bad");
        ExpectNtErr(NT::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(nullptr, nullptr), "NtGdiDdNotifyFullscreenSpriteUpdate_null");
        ExpectNtErr(NT::InvokeNtGdiDdNotifyFullscreenSpriteUpdate(badDc, mfBuf.data()), "NtGdiDdNotifyFullscreenSpriteUpdate_bad");

        ExpectPtrNull(NT::InvokeNtGdiGetDhpdev(nullptr), "NtGdiGetDhpdev_null");
        ExpectPtrNull(NT::InvokeNtGdiGetDhpdev(BogusHbitmap()), "NtGdiGetDhpdev_bad");

        std::array<std::uint8_t, 64> entryBuf{};
        ExpectNtErr(NT::InvokeNtGdiGetEntry(0U, nullptr), "NtGdiGetEntry_null");
        ExpectNtErr(NT::InvokeNtGdiGetEntry(0xFFFFFFFFU, entryBuf.data()), "NtGdiGetEntry_bad");

        // NtGdiGetCurrentDpiInfo (retired-only ambiguous -> strict negative on invalid monitor & null!)
        std::array<std::uint8_t, 128> dpiBuf{};
        ExpectNtErr(NT::InvokeNtGdiGetCurrentDpiInfo(0U, nullptr), "NtGdiGetCurrentDpiInfo_null");
        ExpectNtErr(NT::InvokeNtGdiGetCurrentDpiInfo(0x12345678U, dpiBuf.data()), "NtGdiGetCurrentDpiInfo_bad_monitor");

        ExpectValEq(NT::InvokeNtGdiEnumObjects(badDc, OBJ_PEN, nullptr, 0), 0ULL, "NtGdiEnumObjects_bad_dc");
        ExpectValEq(NT::InvokeNtGdiEnumObjects(nullptr, OBJ_BRUSH, nullptr, 0), 0ULL, "NtGdiEnumObjects_null");
    }
}

// ============================================================================
// 1. Font, Text, Glyph, Metrics, UFI, and EUDC GDI Syscalls
// ============================================================================

TEST(Func_Raii_Win32u_GdiCoreFontEngAndPrint, FontTextGlyphMetricsUfiAndEudc)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    const HDC badDc = BogusHdc();

    Fix::ScopedGdiObject ttFont(::CreateFontW(
        -16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_TT_ONLY_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial"));
    ASSERT_TRUE(static_cast<bool>(ttFont));
    HGDIOBJ const prevFont = ::SelectObject(dc.Dc(), ttFont.Get());

    // Text metrics, extent, face, charset, rasterizer caps, text justification
    {
        std::array<std::uint8_t, 128> tmwBuf{};
        ExpectBoolTrue(NT::InvokeNtGdiGetTextMetricsW(dc.Dc(), tmwBuf.data(), 68U), "NtGdiGetTextMetricsW_live");

        SIZE txtSz{};
        ExpectBoolTrue(NT::InvokeNtGdiGetTextExtent(dc.Dc(), L"CBNT", 4U, &txtSz, 0U), "NtGdiGetTextExtent_live");
        EXPECT_GT(txtSz.cx, 0);

        std::int32_t fitCnt = 0;
        std::array<std::int32_t, 4> dxBuf{};
        ExpectBoolTrue(
            NT::InvokeNtGdiGetTextExtentExW(dc.Dc(), L"CBNT", 4U, 200U, &fitCnt, dxBuf.data(), &txtSz, 0U),
            "NtGdiGetTextExtentExW_live");
        EXPECT_EQ(fitCnt, 4);

        // NtGdiGetTextFaceW: two-phase sizing (0 -> count -> vector fill) + negative
        const auto faceReq = NT::InvokeNtGdiGetTextFaceW(dc.Dc(), nullptr, nullptr, nullptr);
        ASSERT_TRUE(faceReq.has_value());
        EXPECT_GT(*faceReq, 0U);
        std::vector<wchar_t> faceBuf(static_cast<std::size_t>(*faceReq) + 4U, L'\0');
        const auto faceGot = NT::InvokeNtGdiGetTextFaceW(
            dc.Dc(), std::bit_cast<const void*>(static_cast<std::uintptr_t>(faceBuf.size())), faceBuf.data(), nullptr);
        ASSERT_TRUE(faceGot.has_value());
        EXPECT_GT(*faceGot, 0U);
        ExpectValEq(NT::InvokeNtGdiGetTextFaceW(badDc, nullptr, nullptr, nullptr), 0ULL, "NtGdiGetTextFaceW_bad_dc");

        // NtGdiGetCharSet: live DC returns valid charset (not 0x10000), bogus DC returns 0x10000
        ExpectValNe(NT::InvokeNtGdiGetCharSet(dc.Dc()), 0x10000ULL, "NtGdiGetCharSet_live");
        ExpectValEq(NT::InvokeNtGdiGetCharSet(badDc), 0x10000ULL, "NtGdiGetCharSet_bad_dc");

        FONTSIGNATURE fsig{};
        const auto csRes = NT::InvokeNtGdiGetTextCharsetInfo(dc.Dc(), &fsig, 0U);
        ASSERT_TRUE(csRes.has_value());
        EXPECT_GE(*csRes, 0);
        EXPECT_LE(*csRes, 255);

        RASTERIZER_STATUS rast{};
        rast.nSize = sizeof(rast);
        ExpectBoolTrue(NT::InvokeNtGdiGetRasterizerCaps(&rast, static_cast<std::uint32_t>(sizeof(rast))), "NtGdiGetRasterizerCaps_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetRasterizerCaps(nullptr, 0U), "NtGdiGetRasterizerCaps_null");

        ExpectBoolTrue(NT::InvokeNtGdiSetTextJustification(dc.Dc(), 0, 0), "NtGdiSetTextJustification_live");
        ExpectBoolFalse(NT::InvokeNtGdiSetTextJustification(badDc, 4, 2), "NtGdiSetTextJustification_bad_dc");
    }

    // Character widths, ABC widths, Unicode ranges, Glyph indices, Outline metrics, RealizationInfo, Placement
    {
        std::array<std::int32_t, 4> cwBuf{};
        ExpectBoolTrue(NT::InvokeNtGdiGetCharWidthW(dc.Dc(), L'A', 4U, nullptr, 1U, cwBuf.data()), "NtGdiGetCharWidthW_live");

        std::array<ABC, 4> abcBuf{};
        ExpectBoolTrue(NT::InvokeNtGdiGetCharABCWidthsW(dc.Dc(), L'A', 4U, nullptr, 1U, abcBuf.data()), "NtGdiGetCharABCWidthsW_live");

        std::array<std::uint64_t, 4> cwInfo{};
        ExpectBoolTrue(NT::InvokeNtGdiGetCharWidthInfo(dc.Dc(), cwInfo.data()), "NtGdiGetCharWidthInfo_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetCharWidthInfo(badDc, cwInfo.data()), "NtGdiGetCharWidthInfo_bad_dc");

        // NtGdiGetFontUnicodeRanges: two-phase size query + vector fill
        const auto uniReq = NT::InvokeNtGdiGetFontUnicodeRanges(dc.Dc(), nullptr);
        ASSERT_TRUE(uniReq.has_value());
        EXPECT_GT(*uniReq, 0U);
        std::vector<std::uint8_t> glyphSet(*uniReq, 0U);
        const auto uniFill = NT::InvokeNtGdiGetFontUnicodeRanges(dc.Dc(), glyphSet.data());
        ASSERT_TRUE(uniFill.has_value());
        EXPECT_EQ(*uniFill, *uniReq);

        // NtGdiGetFontData: TrueType font returns > 0 bytes (or GDI_ERROR on bogus DC)
        const auto fdReq = NT::InvokeNtGdiGetFontData(dc.Dc(), 0U, 0U, nullptr, 0U);
        ASSERT_TRUE(fdReq.has_value());
        EXPECT_NE(*fdReq, 0xFFFFFFFFU);
        ExpectValEq(NT::InvokeNtGdiGetFontData(badDc, 0U, 0U, nullptr, 0U), 0xFFFFFFFFULL, "NtGdiGetFontData_bad_dc");

        // NtGdiGetGlyphIndicesW & NtGdiGetGlyphIndicesWInternal
        std::array<std::uint16_t, 4> giOut{};
        ExpectValEq(NT::InvokeNtGdiGetGlyphIndicesW(dc.Dc(), L"ABCD", 4, giOut.data(), 0U), 4ULL, "NtGdiGetGlyphIndicesW_live");
        ExpectValEq(NT::InvokeNtGdiGetGlyphIndicesW(badDc, L"ABCD", 4, giOut.data(), 0U), 0xFFFFFFFFULL, "NtGdiGetGlyphIndicesW_bad_dc");

        ExpectValEq(
            NT::InvokeNtGdiGetGlyphIndicesWInternal(dc.Dc(), L"ABCD", std::bit_cast<void*>(static_cast<std::uintptr_t>(4U)), giOut.data(), 0U, 0U),
            4ULL, "NtGdiGetGlyphIndicesWInternal_live");
        ExpectValEq(
            NT::InvokeNtGdiGetGlyphIndicesWInternal(badDc, L"ABCD", std::bit_cast<void*>(static_cast<std::uintptr_t>(4U)), giOut.data(), 0U, 0U),
            0xFFFFFFFFULL, "NtGdiGetGlyphIndicesWInternal_bad_dc");

        // NtGdiGetGlyphOutline: metrics query (GGO_METRICS = 0) + bad DC
        GLYPHMETRICS gm{};
        MAT2 mat2{};
        mat2.eM11.value = 1;
        mat2.eM22.value = 1;
        const auto glyphSz = NT::InvokeNtGdiGetGlyphOutline(dc.Dc(), L'A', GGO_METRICS, std::bit_cast<NT::ULongPtr>(&gm), 0U, nullptr, &mat2, 0U);
        ASSERT_TRUE(glyphSz.has_value());
        EXPECT_NE(*glyphSz, static_cast<NT::ULongPtr>(GDI_ERROR));
        EXPECT_GT(gm.gmBlackBoxX, 0U);
        ExpectValEq(
            NT::InvokeNtGdiGetGlyphOutline(badDc, L'A', GGO_METRICS, std::bit_cast<NT::ULongPtr>(&gm), 0U, nullptr, &mat2, 0U),
            0xFFFFFFFFULL, "NtGdiGetGlyphOutline_bad_dc");

        // NtGdiGetOutlineTextMetricsInternalW: two-phase sizing + bad DC
        std::uint64_t otmDiff = 0ULL;
        const auto otmReq = NT::InvokeNtGdiGetOutlineTextMetricsInternalW(dc.Dc(), 0U, nullptr, &otmDiff);
        ASSERT_TRUE(otmReq.has_value());
        EXPECT_GT(*otmReq, 0U);
        std::vector<std::uint8_t> otmBuf(static_cast<std::size_t>(*otmReq), 0U);
        ExpectValNe(
            NT::InvokeNtGdiGetOutlineTextMetricsInternalW(dc.Dc(), otmBuf.size(), otmBuf.data(), &otmDiff),
            0ULL, "NtGdiGetOutlineTextMetricsInternalW_fill");
        ExpectValEq(
            NT::InvokeNtGdiGetOutlineTextMetricsInternalW(badDc, 0U, nullptr, &otmDiff),
            0ULL, "NtGdiGetOutlineTextMetricsInternalW_bad_dc");

        // NtGdiGetRealizationInfo (win32kfull accepts cbSize == 16, 24, or 0x32C) & NtGdiGetCharacterPlacementW & NtGdiGetKerningPairs
        std::array<std::uint32_t, 6> realInfo{};
        realInfo[0] = 16U;
        ExpectBoolTrue(NT::InvokeNtGdiGetRealizationInfo(dc.Dc(), realInfo.data()), "NtGdiGetRealizationInfo_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetRealizationInfo(badDc, realInfo.data()), "NtGdiGetRealizationInfo_bad_dc");

        std::array<wchar_t, 16> gcpOutStr{};
        std::array<int, 16> gcpDx{};
        std::array<wchar_t, 16> gcpGlyphs{};
        GCP_RESULTSW gcp{};
        gcp.lStructSize = sizeof(gcp);
        gcp.lpOutString = gcpOutStr.data();
        gcp.lpDx = gcpDx.data();
        gcp.lpGlyphs = gcpGlyphs.data();
        gcp.nGlyphs = static_cast<UINT>(gcpGlyphs.size());
        ExpectValNe(NT::InvokeNtGdiGetCharacterPlacementW(dc.Dc(), L"Test", 4, 0, &gcp, 0U), 0ULL, "NtGdiGetCharacterPlacementW_live");
        ExpectValEq(NT::InvokeNtGdiGetCharacterPlacementW(badDc, L"Test", 4, 0, &gcp, 0U), 0ULL, "NtGdiGetCharacterPlacementW_bad_dc");

        ExpectValEq(NT::InvokeNtGdiGetKerningPairs(badDc, 0U, nullptr), 0ULL, "NtGdiGetKerningPairs_bad_dc");
        ExpectValEq(NT::InvokeNtGdiGetKerningPairs(nullptr, 0U, nullptr), 0ULL, "NtGdiGetKerningPairs_null");

        // NtGdiSelectFont & NtGdiHfontCreate
        const auto selPrev = NT::InvokeNtGdiSelectFont(dc.Dc(), ttFont.Get());
        ASSERT_TRUE(selPrev.has_value() && *selPrev != 0U);
        ExpectPtrNull(NT::InvokeNtGdiSelectFont(badDc, ttFont.Get()), "NtGdiSelectFont_bad_dc");

        ExpectPtrNull(NT::InvokeNtGdiHfontCreate(nullptr, 0U, 0U, 0U, nullptr), "NtGdiHfontCreate_null");
        ExpectPtrNull(NT::InvokeNtGdiHfontCreate(nullptr, 1U, 1U, 1U, nullptr), "NtGdiHfontCreate_null_nonzero_len");

        // NtGdiGetUFI / NtGdiGetUFIPathname / NtGdiGetEmbUFI / NtGdiGetLinkedUFIs / NtGdiSetLinkedUFIs
        std::array<std::uint32_t, 4> ufi{};
        std::uint32_t cjDv = 0U;
        std::uint32_t ufiBaseCs = 0U;
        std::uint32_t ufiFlags = 0U;
        ExpectBoolTrue(NT::InvokeNtGdiGetUFI(dc.Dc(), ufi.data(), nullptr, &cjDv, &ufiBaseCs, &ufiFlags), "NtGdiGetUFI_live");
        ExpectBoolFalse(NT::InvokeNtGdiGetUFI(badDc, ufi.data(), nullptr, &cjDv, &ufiBaseCs, &ufiFlags), "NtGdiGetUFI_bad_dc");

        std::array<std::uint32_t, 4> bogusUfi{ 0xDEAD0001U, 0xBEEF0002U, 0U, 0U };
        std::uint32_t ufiPathChars = 0U;
        std::array<wchar_t, 260> ufiPathBuf{};
        std::uint32_t ufiNumFiles = 0U;
        std::uint32_t ufiSign = 0U;
        std::uint32_t ufiRetry = 0U;
        std::uint32_t ufiOutFlags = 0U;
        ExpectBoolFalse(NT::InvokeNtGdiGetUFIPathname(nullptr, nullptr, nullptr, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiGetUFIPathname_null");
        ExpectBoolFalse(
            NT::InvokeNtGdiGetUFIPathname(
                bogusUfi.data(), &ufiPathChars, ufiPathBuf.data(), &ufiNumFiles, 0U,
                &ufiSign, &ufiRetry, &ufiOutFlags, nullptr, nullptr),
            "NtGdiGetUFIPathname_bogus");

        std::uint64_t ufiCs = 0ULL;
        ExpectBoolFalse(NT::InvokeNtGdiGetEmbUFI(badDc, ufi.data(), nullptr, 0U, &ufiCs, &ufiFlags, nullptr), "NtGdiGetEmbUFI_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiGetEmbUFI(nullptr, nullptr, nullptr, 0U, nullptr, nullptr, nullptr), "NtGdiGetEmbUFI_null");

        ExpectValEq(NT::InvokeNtGdiGetLinkedUFIs(dc.Dc(), nullptr, 0U), 0ULL, "NtGdiGetLinkedUFIs_live_dc");
        ExpectValEq(NT::InvokeNtGdiGetLinkedUFIs(badDc, ufi.data(), 0U), 0xFFFFFFFFULL, "NtGdiGetLinkedUFIs_bad_dc");

        ExpectBoolFalse(NT::InvokeNtGdiSetLinkedUFIs(badDc, nullptr, 1U), "NtGdiSetLinkedUFIs_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetLinkedUFIs(nullptr, nullptr, 0xFFFFFFFFU), "NtGdiSetLinkedUFIs_null");

        // Remaining Font / EUDC / FontFile / StringBitmap / FontXform boundaries
        std::uint64_t embFontId = 0ULL;
        ExpectBoolFalse(NT::InvokeNtGdiAddEmbFontToDC(badDc, &embFontId), "NtGdiAddEmbFontToDC_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiAddEmbFontToDC(nullptr, nullptr), "NtGdiAddEmbFontToDC_null");

        std::uint32_t numFonts = 0U;
        ExpectPtrNull(NT::InvokeNtGdiAddFontMemResourceEx(nullptr, 0U, nullptr, &numFonts, nullptr), "NtGdiAddFontMemResourceEx_null");
        ExpectValEq(NT::InvokeNtGdiAddFontResourceW(L"", 0U, 0U, 0U, 0U, nullptr), 0ULL, "NtGdiAddFontResourceW_empty");

        ExpectBoolFalse(NT::InvokeNtGdiAddRemoteFontToDC(badDc, 0U, 0U, nullptr), "NtGdiAddRemoteFontToDC_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiAddRemoteFontToDC(nullptr, 0U, 0U, nullptr), "NtGdiAddRemoteFontToDC_null");
        ExpectBoolFalse(NT::InvokeNtGdiAddRemoteMMInstanceToDC(badDc, nullptr, 0U), "NtGdiAddRemoteMMInstanceToDC_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiAddRemoteMMInstanceToDC(nullptr, nullptr, 0U), "NtGdiAddRemoteMMInstanceToDC_null");

        ExpectBoolFalse(NT::InvokeNtGdiChangeGhostFont(0U, 0), "NtGdiChangeGhostFont_zero");
        ExpectBoolFalse(NT::InvokeNtGdiChangeGhostFont(0x12345678U, 1), "NtGdiChangeGhostFont_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(nullptr), "NtGdiEnsureDpiDepDefaultGuiFontForPlateau_null");
        ExpectBoolFalse(NT::InvokeNtGdiEnsureDpiDepDefaultGuiFontForPlateau(std::bit_cast<const void*>(static_cast<std::uintptr_t>(0xFFFFFFFFU))), "NtGdiEnsureDpiDepDefaultGuiFontForPlateau_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEnumFonts(badDc, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiEnumFonts_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiEnumFonts(nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiEnumFonts_null");

        ExpectBoolFalse(NT::InvokeNtGdiEudcLoadUnloadLink(nullptr, 0U, nullptr, 0U, 0U, 0U, 0U), "NtGdiEudcLoadUnloadLink_null");
        ExpectBoolFalse(NT::InvokeNtGdiEudcLoadUnloadLink(L"", 0U, nullptr, 0U, 1U, 0U, 1U), "NtGdiEudcLoadUnloadLink_empty");

        ExpectBoolFalse(NT::InvokeNtGdiFontIsLinked(badDc), "NtGdiFontIsLinked_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiFontIsLinked(nullptr), "NtGdiFontIsLinked_null");

        std::array<std::uint8_t, 64> etmBuf{};
        ExpectBoolFalse(NT::InvokeNtGdiGetETM(badDc, etmBuf.data()), "NtGdiGetETM_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiGetETM(nullptr, nullptr), "NtGdiGetETM_null");

        ExpectValNe(NT::InvokeNtGdiGetEudcTimeStampEx(0U, 0U, 0U), 0ULL, "NtGdiGetEudcTimeStampEx_live");
        ExpectValEq(NT::InvokeNtGdiGetEudcTimeStampEx(1U, 1U, 1U), 0ULL, "NtGdiGetEudcTimeStampEx_bad");

        // NtGdiGetFontFileData & NtGdiGetFontFileInfo return ERROR_INVALID_PARAMETER (0x57) on invalid UFI/file index
        std::uint64_t ffOffset = 0ULL;
        ExpectWin32Err(NT::InvokeNtGdiGetFontFileData(0U, 0U, &ffOffset, etmBuf.data(), etmBuf.size()), "NtGdiGetFontFileData_zero");
        ExpectWin32Err(NT::InvokeNtGdiGetFontFileData(1U, 1U, &ffOffset, etmBuf.data(), 0U), "NtGdiGetFontFileData_bad");
        std::uint64_t ffSizeNeeded = 0ULL;
        ExpectWin32Err(NT::InvokeNtGdiGetFontFileInfo(0U, 0U, etmBuf.data(), etmBuf.size(), &ffSizeNeeded), "NtGdiGetFontFileInfo_zero");
        ExpectWin32Err(NT::InvokeNtGdiGetFontFileInfo(1U, 1U, etmBuf.data(), 0U, &ffSizeNeeded), "NtGdiGetFontFileInfo_bad");

        std::uint32_t friLen = 0U;
        ExpectBoolFalse(NT::InvokeNtGdiGetFontResourceInfoInternalW(nullptr, 0U, 0U, 0U, &friLen, nullptr, 0U), "NtGdiGetFontResourceInfoInternalW_null");
        ExpectBoolFalse(NT::InvokeNtGdiGetFontResourceInfoInternalW(L"", 0U, 0U, 0U, &friLen, etmBuf.data(), 1U), "NtGdiGetFontResourceInfoInternalW_empty");

        ExpectValEq(NT::InvokeNtGdiGetStringBitmapW(badDc, L"A", 1U, 0U, nullptr), 0ULL, "NtGdiGetStringBitmapW_bad_dc");
        ExpectValEq(NT::InvokeNtGdiGetStringBitmapW(nullptr, nullptr, 0U, 0U, nullptr), 0ULL, "NtGdiGetStringBitmapW_null");

        ExpectBoolFalse(NT::InvokeNtGdiMakeFontDir(0U, nullptr, 0U, nullptr, 0U), "NtGdiMakeFontDir_null");
        ExpectBoolFalse(NT::InvokeNtGdiMakeFontDir(1U, etmBuf.data(), 16U, L"", 0U), "NtGdiMakeFontDir_empty");

        ExpectValEq(NT::InvokeNtGdiQueryFontAssocInfo(badDc), 0ULL, "NtGdiQueryFontAssocInfo_bad_dc");
        ExpectValEq(NT::InvokeNtGdiQueryFontAssocInfo(nullptr), 0ULL, "NtGdiQueryFontAssocInfo_null");

        ExpectBoolFalse(NT::InvokeNtGdiSetFontXform(badDc, 0U, 0U), "NtGdiSetFontXform_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiSetFontXform(nullptr, 1U, 1U), "NtGdiSetFontXform_null");
    }

    ::SelectObject(dc.Dc(), prevFont);
}

// ============================================================================
// 2. Printing/Spool/Escape, OPM Certificates, and NtGdiEng* / *OBJ_* Syscalls
// ============================================================================

TEST(Func_Raii_Win32u_GdiCoreFontEngAndPrint, PrintSpoolCertificatesEngAndDriverObjects)
{
    const HDC badDc = BogusHdc();
    const NT::NtHandle badH = BogusNtHandle();
    std::array<std::uint8_t, 128> buf{};

    Fix::ScopedMemoryDc printDc(16, 16);
    ASSERT_TRUE(printDc.Valid());

    // Printing, Doc, Page, Banding, Escape, Spool, UMPD, Certificates
    {
        ExpectValEq(NT::InvokeNtGdiAbortDoc(badDc), 0ULL, "NtGdiAbortDoc_bad_dc");
        ExpectValEq(NT::InvokeNtGdiEndDoc(badDc), 0ULL, "NtGdiEndDoc_bad_dc");
        ExpectValEq(NT::InvokeNtGdiEndDoc(nullptr), 0ULL, "NtGdiEndDoc_null");
        ExpectValEq(NT::InvokeNtGdiEndPage(badDc), 0ULL, "NtGdiEndPage_bad_dc");
        ExpectValEq(NT::InvokeNtGdiEndPage(nullptr), 0ULL, "NtGdiEndPage_null");
        ExpectValEq(NT::InvokeNtGdiStartDoc(badDc, nullptr, nullptr, 0), 0ULL, "NtGdiStartDoc_bad_dc");
        ExpectValEq(NT::InvokeNtGdiStartDoc(nullptr, nullptr, nullptr, 0), 0ULL, "NtGdiStartDoc_null");

        POINT bandPt{};
        std::uint32_t bandOut = 0U;
        ExpectBoolFalse(NT::InvokeNtGdiDoBanding(badDc, 0, &bandPt, &bandOut), "NtGdiDoBanding_bad_dc");
        ExpectBoolFalse(NT::InvokeNtGdiDoBanding(nullptr, 1, &bandPt, &bandOut), "NtGdiDoBanding_null");
        ExpectValEq(NT::InvokeNtGdiGetPerBandInfo(printDc.Dc(), nullptr), 0xFFFFFFFFULL, "NtGdiGetPerBandInfo_null_out");
        ExpectValEq(NT::InvokeNtGdiGetPerBandInfo(badDc, buf.data()), 0ULL, "NtGdiGetPerBandInfo_bad_dc");

        ExpectValEq(NT::InvokeNtGdiDrawEscape(badDc, 0, 0, nullptr), 0ULL, "NtGdiDrawEscape_bad_dc");
        ExpectValEq(NT::InvokeNtGdiDrawEscape(nullptr, 1, 0, nullptr), 0ULL, "NtGdiDrawEscape_null");
        ExpectValEq(NT::InvokeNtGdiExtEscape(printDc.Dc(), nullptr, 0U, nullptr, 0U, nullptr, 0U, nullptr), 0ULL, "NtGdiExtEscape_zero_esc");
        ExpectValEq(NT::InvokeNtGdiExtEscape(badDc, buf.data(), 0U, buf.data(), 0U, buf.data(), 0U, buf.data()), 0xFFFFFFFFULL, "NtGdiExtEscape_bad_dc");

        std::uint32_t spRes = 0U;
        ExpectValEq(NT::InvokeNtGdiGetSpoolMessage(nullptr, 0U, nullptr, 0U), 0ULL, "NtGdiGetSpoolMessage_null");
        ExpectValEq(NT::InvokeNtGdiGetSpoolMessage(buf.data(), 1U, &spRes, 16U), 0ULL, "NtGdiGetSpoolMessage_invalid");
        ExpectNtErr(NT::InvokeNtGdiGetStats(nullptr, 0, 0, nullptr, 0U), "NtGdiGetStats_null");
        ExpectNtErr(NT::InvokeNtGdiGetStats(badH, 1, 0, buf.data(), 16U), "NtGdiGetStats_bad_spool");

        std::uint64_t pumpd = 0ULL;
        ExpectBoolFalse(NT::InvokeNtGdiSetPUMPDOBJ(&pumpd, 0U, nullptr, nullptr), "NtGdiSetPUMPDOBJ_zero");
        ExpectBoolFalse(NT::InvokeNtGdiSetUMPDSandboxState(0U), "NtGdiSetUMPDSandboxState_zero");
        ExpectBoolFalse(NT::InvokeNtGdiSetUMPDSandboxState(1U), "NtGdiSetUMPDSandboxState_one");
        ExpectBoolTrue(NT::InvokeNtGdiUMPDEngFreeUserMem(0U), "NtGdiUMPDEngFreeUserMem_zero");
        ExpectBoolFalse(NT::InvokeNtGdiUMPDEngFreeUserMem(0x12345678U), "NtGdiUMPDEngFreeUserMem_bad");
        ExpectBoolFalse(NT::InvokeNtGdiUnloadPrinterDriver(nullptr, 0U), "NtGdiUnloadPrinterDriver_null");
        ExpectBoolFalse(NT::InvokeNtGdiUnloadPrinterDriver(L"CbNtNoDriver", 24U), "NtGdiUnloadPrinterDriver_missing");

        // OPM Certificate syscalls return STATUS_GRAPHICS_OPM_* (negative NTSTATUS)
        wchar_t fakeDev[] = L"\\Device\\CbNtNoMonitor";
        NT::UnicodeString devUs = NT::MakeUnicodeString(fakeDev);
        ExpectNtErr(NT::InvokeNtGdiGetCertificate(nullptr, 0U, nullptr, 0U), "NtGdiGetCertificate_null");
        ExpectNtErr(NT::InvokeNtGdiGetCertificate(&devUs, 1U, buf.data(), buf.size()), "NtGdiGetCertificate_missing");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateByHandle(nullptr, 0U, nullptr, 0U), "NtGdiGetCertificateByHandle_null");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateByHandle(&devUs, 1U, buf.data(), buf.size()), "NtGdiGetCertificateByHandle_bad");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateSize(nullptr, 0U, nullptr), "NtGdiGetCertificateSize_null");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateSize(&devUs, 1U, buf.data()), "NtGdiGetCertificateSize_missing");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateSizeByHandle(nullptr, 0U, nullptr), "NtGdiGetCertificateSizeByHandle_null");
        ExpectNtErr(NT::InvokeNtGdiGetCertificateSizeByHandle(&devUs, 1U, buf.data()), "NtGdiGetCertificateSizeByHandle_bad");
    }

    // NtGdiEng* (with live NtGdiEngCreatePalette + NtGdiEngDeletePalette round-trip!)
    {
        std::array<std::uint32_t, 4> engColors{ 0x000000U, 0xFF0000U, 0x00FF00U, 0x0000FFU };
        const auto engPal = NT::InvokeNtGdiEngCreatePalette(1U /*PAL_INDEXED*/, 4U, engColors.data(), 0U, 0U, 0U);
        ASSERT_TRUE(engPal.has_value() && *engPal != 0U);
        ExpectBoolTrue(NT::InvokeNtGdiEngDeletePalette(std::bit_cast<HPALETTE>(*engPal)), "NtGdiEngDeletePalette_live");

        RECT rc{ 0, 0, 8, 8 };
        POINT pt{ 0, 0 };
        ExpectBoolFalse(NT::InvokeNtGdiEngAlphaBlend(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "NtGdiEngAlphaBlend_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngAlphaBlend(buf.data(), buf.data(), nullptr, nullptr, &rc, &rc, nullptr), "NtGdiEngAlphaBlend_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngAssociateSurface(nullptr, nullptr, 0U), "NtGdiEngAssociateSurface_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngAssociateSurface(badH, badH, 1U), "NtGdiEngAssociateSurface_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngBitBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngBitBlt_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngBitBlt(buf.data(), buf.data(), nullptr, nullptr, nullptr, &rc, &pt, nullptr, nullptr, nullptr, 0xCCCCU), "NtGdiEngBitBlt_bad");

        ExpectPtrNull(NT::InvokeNtGdiEngComputeGlyphSet(0, 0, 0), "NtGdiEngComputeGlyphSet_zero");
        ExpectPtrNull(NT::InvokeNtGdiEngComputeGlyphSet(1252, 32, 0), "NtGdiEngComputeGlyphSet_zero_chars");

        ExpectBoolFalse(NT::InvokeNtGdiEngEraseSurface(nullptr, nullptr, 0U), "NtGdiEngEraseSurface_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngEraseSurface(buf.data(), &rc, 0U), "NtGdiEngEraseSurface_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngLineTo(nullptr, nullptr, nullptr, 0, 0, 0, 0, nullptr, 0U), "NtGdiEngLineTo_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngLineTo(buf.data(), nullptr, nullptr, 0, 0, 8, 8, &rc, 0U), "NtGdiEngLineTo_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngMarkBandingSurface(nullptr), "NtGdiEngMarkBandingSurface_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngMarkBandingSurface(badH), "NtGdiEngMarkBandingSurface_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngPaint(nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngPaint_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngPaint(buf.data(), nullptr, nullptr, &pt, 0U), "NtGdiEngPaint_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngPlgBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngPlgBlt_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngPlgBlt(buf.data(), buf.data(), nullptr, nullptr, nullptr, nullptr, &pt, nullptr, &rc, &pt, 1U), "NtGdiEngPlgBlt_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngStretchBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngStretchBlt_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngStretchBlt(buf.data(), buf.data(), nullptr, nullptr, nullptr, nullptr, &pt, &rc, &rc, nullptr, 1U), "NtGdiEngStretchBlt_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngStretchBltROP(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "NtGdiEngStretchBltROP_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngStretchBltROP(buf.data(), buf.data(), nullptr, nullptr, nullptr, nullptr, &pt, &rc, &rc, nullptr, 1U, nullptr, 0xCCCCU), "NtGdiEngStretchBltROP_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngStrokePath(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngStrokePath_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngStrokePath(buf.data(), nullptr, nullptr, nullptr, nullptr, &pt, nullptr, 0U), "NtGdiEngStrokePath_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngTextOut(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U), "NtGdiEngTextOut_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngTextOut(buf.data(), nullptr, nullptr, nullptr, &rc, &rc, nullptr, nullptr, &pt, 0U), "NtGdiEngTextOut_bad");

        ExpectBoolFalse(NT::InvokeNtGdiEngTransparentBlt(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U), "NtGdiEngTransparentBlt_null");
        ExpectBoolFalse(NT::InvokeNtGdiEngTransparentBlt(buf.data(), buf.data(), nullptr, nullptr, &rc, &rc, 0U, 0U), "NtGdiEngTransparentBlt_bad");

        ExpectNtErr(NT::InvokeNtGdiEngUnlockSurface(nullptr), "NtGdiEngUnlockSurface_null");
        ExpectNtErr(NT::InvokeNtGdiEngUnlockSurface(buf.data()), "NtGdiEngUnlockSurface_bad");
    }

    // Kernel Driver Object wrappers: BRUSHOBJ, CLIPOBJ, FONTOBJ, PATHOBJ, STROBJ, XFORMOBJ, XLATEOBJ
    {
        std::uint32_t outU32 = 0U;
        ExpectValEq(NT::InvokeNtGdiBRUSHOBJ_DeleteRbrush(0U, 0U), 0ULL, "NtGdiBRUSHOBJ_DeleteRbrush_zero");
        ExpectValEq(NT::InvokeNtGdiBRUSHOBJ_DeleteRbrush(0x12345678U, 0U), 0ULL, "NtGdiBRUSHOBJ_DeleteRbrush_bad");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_hGetColorTransform(nullptr), "NtGdiBRUSHOBJ_hGetColorTransform_null");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_hGetColorTransform(buf.data()), "NtGdiBRUSHOBJ_hGetColorTransform_bad");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(nullptr, 0U), "NtGdiBRUSHOBJ_pvAllocRbrush_null");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_pvAllocRbrush(buf.data(), 16U), "NtGdiBRUSHOBJ_pvAllocRbrush_bad");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_pvGetRbrush(nullptr), "NtGdiBRUSHOBJ_pvGetRbrush_null");
        ExpectPtrNull(NT::InvokeNtGdiBRUSHOBJ_pvGetRbrush(buf.data()), "NtGdiBRUSHOBJ_pvGetRbrush_bad");
        ExpectValEq(NT::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(nullptr), 0ULL, "NtGdiBRUSHOBJ_ulGetBrushColor_null");
        ExpectValEq(NT::InvokeNtGdiBRUSHOBJ_ulGetBrushColor(buf.data()), 0ULL, "NtGdiBRUSHOBJ_ulGetBrushColor_bad");

        ExpectBoolFalse(NT::InvokeNtGdiCLIPOBJ_bEnum(nullptr, 0U, nullptr), "NtGdiCLIPOBJ_bEnum_null");
        ExpectBoolFalse(NT::InvokeNtGdiCLIPOBJ_bEnum(buf.data(), 16U, &outU32), "NtGdiCLIPOBJ_bEnum_bad");
        ExpectPtrNull(NT::InvokeNtGdiCLIPOBJ_ppoGetPath(nullptr), "NtGdiCLIPOBJ_ppoGetPath_null");
        ExpectPtrNull(NT::InvokeNtGdiCLIPOBJ_ppoGetPath(buf.data()), "NtGdiCLIPOBJ_ppoGetPath_bad");

        ExpectValEq(NT::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(nullptr, nullptr), 0ULL, "NtGdiFONTOBJ_cGetAllGlyphHandles_null");
        ExpectValEq(NT::InvokeNtGdiFONTOBJ_cGetAllGlyphHandles(buf.data(), buf.data()), 0ULL, "NtGdiFONTOBJ_cGetAllGlyphHandles_bad");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(nullptr, 0U), "NtGdiFONTOBJ_pQueryGlyphAttrs_null");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pQueryGlyphAttrs(buf.data(), 1U), "NtGdiFONTOBJ_pQueryGlyphAttrs_bad");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pfdg(nullptr), "NtGdiFONTOBJ_pfdg_null");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pfdg(buf.data()), "NtGdiFONTOBJ_pfdg_bad");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pifi(nullptr), "NtGdiFONTOBJ_pifi_null");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pifi(buf.data()), "NtGdiFONTOBJ_pifi_bad");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(nullptr, nullptr), "NtGdiFONTOBJ_pvTrueTypeFontFile_null");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pvTrueTypeFontFile(buf.data(), &outU32), "NtGdiFONTOBJ_pvTrueTypeFontFile_bad");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pxoGetXform(nullptr), "NtGdiFONTOBJ_pxoGetXform_null");
        ExpectPtrNull(NT::InvokeNtGdiFONTOBJ_pxoGetXform(buf.data()), "NtGdiFONTOBJ_pxoGetXform_bad");
        ExpectVoidOk(NT::InvokeNtGdiFONTOBJ_vGetInfo(nullptr, 0U, nullptr), "NtGdiFONTOBJ_vGetInfo_null");
        ExpectVoidOk(NT::InvokeNtGdiFONTOBJ_vGetInfo(buf.data(), 16U, buf.data()), "NtGdiFONTOBJ_vGetInfo_bad");

        ExpectBoolFalse(NT::InvokeNtGdiPATHOBJ_bEnum(nullptr, nullptr), "NtGdiPATHOBJ_bEnum_null");
        ExpectBoolFalse(NT::InvokeNtGdiPATHOBJ_bEnum(buf.data(), buf.data()), "NtGdiPATHOBJ_bEnum_bad");
        ExpectBoolFalse(NT::InvokeNtGdiPATHOBJ_bEnumClipLines(nullptr, 0U, nullptr), "NtGdiPATHOBJ_bEnumClipLines_null");
        ExpectBoolFalse(NT::InvokeNtGdiPATHOBJ_bEnumClipLines(buf.data(), 16U, buf.data()), "NtGdiPATHOBJ_bEnumClipLines_bad");
        ExpectNtErr(NT::InvokeNtGdiPATHOBJ_vGetBounds(nullptr, nullptr), "NtGdiPATHOBJ_vGetBounds_null");
        ExpectNtErr(NT::InvokeNtGdiPATHOBJ_vGetBounds(buf.data(), buf.data()), "NtGdiPATHOBJ_vGetBounds_bad");

        void* gposOut = nullptr;
        ExpectValEq(NT::InvokeNtGdiSTROBJ_bEnum(nullptr, nullptr, nullptr), 0xFFFFFFFFULL, "NtGdiSTROBJ_bEnum_null");
        ExpectValEq(NT::InvokeNtGdiSTROBJ_bEnum(buf.data(), &outU32, &gposOut), 0xFFFFFFFFULL, "NtGdiSTROBJ_bEnum_bad");
        ExpectValEq(NT::InvokeNtGdiSTROBJ_bEnumPositionsOnly(nullptr, nullptr, nullptr), 0xFFFFFFFFULL, "NtGdiSTROBJ_bEnumPositionsOnly_null");
        ExpectValEq(NT::InvokeNtGdiSTROBJ_bEnumPositionsOnly(buf.data(), &outU32, &gposOut), 0xFFFFFFFFULL, "NtGdiSTROBJ_bEnumPositionsOnly_bad");
        ExpectBoolFalse(NT::InvokeNtGdiSTROBJ_bGetAdvanceWidths(nullptr, 0U, 0U, nullptr), "NtGdiSTROBJ_bGetAdvanceWidths_null");
        ExpectBoolFalse(NT::InvokeNtGdiSTROBJ_bGetAdvanceWidths(buf.data(), 0U, 1U, buf.data()), "NtGdiSTROBJ_bGetAdvanceWidths_bad");
        ExpectValEq(NT::InvokeNtGdiSTROBJ_dwGetCodePage(nullptr), 0ULL, "NtGdiSTROBJ_dwGetCodePage_null");
        ExpectValEq(NT::InvokeNtGdiSTROBJ_dwGetCodePage(buf.data()), 0ULL, "NtGdiSTROBJ_dwGetCodePage_bad");

        ExpectBoolFalse(NT::InvokeNtGdiXFORMOBJ_bApplyXform(nullptr, 0U, 0U, nullptr, nullptr), "NtGdiXFORMOBJ_bApplyXform_null");
        ExpectBoolFalse(NT::InvokeNtGdiXFORMOBJ_bApplyXform(buf.data(), 1U, 1U, buf.data(), buf.data()), "NtGdiXFORMOBJ_bApplyXform_bad");
        ExpectValEq(NT::InvokeNtGdiXFORMOBJ_iGetXform(nullptr, nullptr), 0xFFFFFFFFULL, "NtGdiXFORMOBJ_iGetXform_null");
        ExpectValEq(NT::InvokeNtGdiXFORMOBJ_iGetXform(buf.data(), buf.data()), 0xFFFFFFFFULL, "NtGdiXFORMOBJ_iGetXform_bad");

        ExpectValEq(NT::InvokeNtGdiXLATEOBJ_cGetPalette(nullptr, 0U, 0U, nullptr), 0ULL, "NtGdiXLATEOBJ_cGetPalette_null");
        ExpectValEq(NT::InvokeNtGdiXLATEOBJ_cGetPalette(buf.data(), 1U, 4U, &outU32), 0ULL, "NtGdiXLATEOBJ_cGetPalette_bad");
        ExpectPtrNull(NT::InvokeNtGdiXLATEOBJ_hGetColorTransform(nullptr), "NtGdiXLATEOBJ_hGetColorTransform_null");
        ExpectPtrNull(NT::InvokeNtGdiXLATEOBJ_hGetColorTransform(buf.data()), "NtGdiXLATEOBJ_hGetColorTransform_bad");
        ExpectValEq(NT::InvokeNtGdiXLATEOBJ_iXlate(nullptr, 0U), 0xFFFFFFFFULL, "NtGdiXLATEOBJ_iXlate_null");
        ExpectValEq(NT::InvokeNtGdiXLATEOBJ_iXlate(buf.data(), 0U), 0xFFFFFFFFULL, "NtGdiXLATEOBJ_iXlate_bad");
    }
}
} // namespace
} // namespace CbNt::Native::Tests
