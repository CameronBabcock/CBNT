/// @file FuncRaii_Gdi32Full_DrawBitmapsRegions.cpp
/// @brief Hand-crafted C++23 RAII positive, negative-boundary, two-phase buffer-sizing,
///        distinct flags/enum, and optional-pointer functional verification for `gdi32full.dll`
///        bitmaps, DIB sections, palettes, brushes, regions, clipping, paths, vector drawing,
///        DC state/transforms, and handle/conversion helpers.
///        Zero `legacy slot-arena`, zero `legacy calibrated macros`, zero `Cap3Fixtures.h`,
///        zero `reinterpret_cast`/`const_cast`, zero GDI handle leaks, dual-arch x64 + Win32 safe.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Gdi32FullExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{
namespace GDI = CbNt::Layers::Gdi32Full;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

class ScopedGdiHandle final
{
public:
    explicit ScopedGdiHandle(HGDIOBJ h = nullptr) noexcept : m_h(h) {}
    ScopedGdiHandle(const ScopedGdiHandle&) = delete;
    ScopedGdiHandle& operator=(const ScopedGdiHandle&) = delete;
    ~ScopedGdiHandle() noexcept
    {
        if (m_h != nullptr)
        {
            ::DeleteObject(m_h);
        }
    }
    [[nodiscard]] HGDIOBJ Get() const noexcept { return m_h; }
    [[nodiscard]] HBITMAP AsBitmap() const noexcept { return static_cast<HBITMAP>(m_h); }
    [[nodiscard]] HBRUSH AsBrush() const noexcept { return static_cast<HBRUSH>(m_h); }
    [[nodiscard]] HRGN AsRgn() const noexcept { return static_cast<HRGN>(m_h); }
    [[nodiscard]] HPALETTE AsPalette() const noexcept { return static_cast<HPALETTE>(m_h); }
    [[nodiscard]] bool Valid() const noexcept { return m_h != nullptr; }

private:
    HGDIOBJ m_h{ nullptr };
};

class ScopedDcHandle final
{
public:
    explicit ScopedDcHandle(HDC dc = nullptr) noexcept : m_dc(dc) {}
    ScopedDcHandle(const ScopedDcHandle&) = delete;
    ScopedDcHandle& operator=(const ScopedDcHandle&) = delete;
    ~ScopedDcHandle() noexcept
    {
        if (m_dc != nullptr)
        {
            ::DeleteDC(m_dc);
        }
    }
    [[nodiscard]] HDC Get() const noexcept { return m_dc; }
    [[nodiscard]] bool Valid() const noexcept { return m_dc != nullptr; }
    void Release() noexcept { m_dc = nullptr; }

private:
    HDC m_dc{ nullptr };
};

class ScopedSelectGuard final
{
public:
    ScopedSelectGuard(HDC dc, HGDIOBJ obj) noexcept
        : m_dc(dc), m_prev((dc != nullptr && obj != nullptr) ? ::SelectObject(dc, obj) : nullptr)
    {
    }
    ScopedSelectGuard(const ScopedSelectGuard&) = delete;
    ScopedSelectGuard& operator=(const ScopedSelectGuard&) = delete;
    ~ScopedSelectGuard() noexcept
    {
        if (m_dc != nullptr && m_prev != nullptr && m_prev != HGDI_ERROR)
        {
            static_cast<void>(::SelectObject(m_dc, m_prev));
        }
    }
    [[nodiscard]] bool Valid() const noexcept { return m_prev != nullptr && m_prev != HGDI_ERROR; }

private:
    HDC m_dc{ nullptr };
    HGDIOBJ m_prev{ nullptr };
};

class ScopedTopWindow final
{
public:
    explicit ScopedTopWindow(const wchar_t* title) noexcept
        : m_hwnd(::CreateWindowExW(
              0U, L"STATIC", title, WS_OVERLAPPEDWINDOW, 0, 0, 80, 40, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr))
    {
    }
    ScopedTopWindow(const ScopedTopWindow&) = delete;
    ScopedTopWindow& operator=(const ScopedTopWindow&) = delete;
    ~ScopedTopWindow() noexcept
    {
        if (m_hwnd != nullptr)
        {
            ::DestroyWindow(m_hwnd);
        }
    }
    [[nodiscard]] HWND Get() const noexcept { return m_hwnd; }
    [[nodiscard]] bool Valid() const noexcept { return m_hwnd != nullptr; }

private:
    HWND m_hwnd{ nullptr };
};

struct LocalPolyPatBltEntry
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t cx;
    std::int32_t cy;
    HBRUSH hBrush;
};

struct LocalLogPalette4
{
    std::uint16_t palVersion;
    std::uint16_t palNumEntries;
    PALETTEENTRY palPalEntry[4];
};

struct LocalDibInfo8
{
    BITMAPINFOHEADER hdr;
    RGBQUAD colors[4];
};

[[nodiscard]] HDC InvalidGdiDc() noexcept
{
    return std::bit_cast<HDC>(static_cast<std::uintptr_t>(0x12345678U));
}

[[nodiscard]] HWND InvalidGdiHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
}

[[nodiscard]] HRGN InvalidGdiRgn() noexcept
{
    return std::bit_cast<HRGN>(static_cast<std::uintptr_t>(0xCAFEBABEU));
}

class ScopedScriptString final
{
public:
    ScopedScriptString() = default;
    ScopedScriptString(const ScopedScriptString&) = delete;
    ScopedScriptString& operator=(const ScopedScriptString&) = delete;
    ~ScopedScriptString() noexcept
    {
        if (m_ssa != nullptr)
        {
            const auto fn = GDI::ResolveScriptStringFree();
            if (fn.has_value() && *fn != nullptr)
            {
                static_cast<void>((*fn)(&m_ssa));
            }
        }
    }
    [[nodiscard]] void** Slot() noexcept { return &m_ssa; }
    [[nodiscard]] void* Get() const noexcept { return m_ssa; }

private:
    void* m_ssa{ nullptr };
};

class ScopedScriptCache final
{
public:
    ScopedScriptCache() = default;
    ScopedScriptCache(const ScopedScriptCache&) = delete;
    ScopedScriptCache& operator=(const ScopedScriptCache&) = delete;
    ~ScopedScriptCache() noexcept
    {
        if (m_sc != nullptr)
        {
            const auto fn = GDI::ResolveScriptFreeCache();
            if (fn.has_value() && *fn != nullptr)
            {
                static_cast<void>((*fn)(&m_sc));
            }
        }
    }
    [[nodiscard]] void** Slot() noexcept { return &m_sc; }

private:
    void* m_sc{ nullptr };
};

} // namespace

// ============================================================================
// 1. Bitmaps, DIB Sections, Color Tables, Brushes & Palettes RAII
// ============================================================================
TEST(Func_Raii_Gdi32Full_DrawBitmapsRegions, BitmapsDibSectionsBrushesAndPalettesRaii)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    const HDC kInvalidDc = InvalidGdiDc();

    // CreateCompatibleDC / InternalDeleteDC: live RAII round-trip + negative
    {
        const auto rDc = GDI::InvokeCreateCompatibleDC(nullptr);
        ExpectPtrNonNull(rDc, "CreateCompatibleDC[screen]");
        ScopedDcHandle tmpDc(rDc.value_or(nullptr));
        ASSERT_TRUE(tmpDc.Valid());

        ExpectBoolTrue(GDI::InvokeInternalDeleteDC(tmpDc.Get()), "InternalDeleteDC[live]");
        tmpDc.Release();
        ExpectBoolFalse(GDI::InvokeInternalDeleteDC(nullptr), "InternalDeleteDC[null]");
        ExpectBoolFalse(GDI::InvokeInternalDeleteDC(kInvalidDc), "InternalDeleteDC[invalid]");
        ExpectPtrNull(GDI::InvokeCreateCompatibleDC(kInvalidDc), "CreateCompatibleDC[invalid]");
    }

    // CreateDIBSection (8bpp) -> SelectObject -> SetDIBColorTable + SetDIBitsToDevice
    {
        LocalDibInfo8 dib8{};
        dib8.hdr.biSize = sizeof(BITMAPINFOHEADER);
        dib8.hdr.biWidth = 16;
        dib8.hdr.biHeight = -16;
        dib8.hdr.biPlanes = 1;
        dib8.hdr.biBitCount = 8;
        dib8.hdr.biCompression = BI_RGB;
        dib8.hdr.biClrUsed = 4;
        dib8.colors[0] = RGBQUAD{ 0U, 0U, 0U, 0U };
        dib8.colors[1] = RGBQUAD{ 255U, 0U, 0U, 0U };
        dib8.colors[2] = RGBQUAD{ 0U, 255U, 0U, 0U };
        dib8.colors[3] = RGBQUAD{ 0U, 0U, 255U, 0U };

        void* bits8 = nullptr;
        const auto* bmi8 = std::bit_cast<const BITMAPINFO*>(&dib8);
        const auto rDib = GDI::InvokeCreateDIBSection(dc.Dc(), bmi8, DIB_RGB_COLORS, &bits8, nullptr, 0U);
        ExpectPtrNonNull(rDib, "CreateDIBSection[8bpp]");
        ScopedGdiHandle hDib8(rDib.value_or(nullptr));
        ASSERT_TRUE(hDib8.Valid());
        EXPECT_NE(bits8, nullptr);

        ScopedDcHandle dc8(::CreateCompatibleDC(nullptr));
        ASSERT_TRUE(dc8.Valid());
        ScopedSelectGuard sel8(dc8.Get(), hDib8.Get());
        ASSERT_TRUE(sel8.Valid());

        const std::array<RGBQUAD, 4> newTbl{
            RGBQUAD{ 10U, 20U, 30U, 0U },
            RGBQUAD{ 40U, 50U, 60U, 0U },
            RGBQUAD{ 70U, 80U, 90U, 0U },
            RGBQUAD{ 100U, 110U, 120U, 0U },
        };
        ExpectValEq(GDI::InvokeSetDIBColorTable(dc8.Get(), 0U, 4U, newTbl.data()), 4ULL, "SetDIBColorTable[4_entries]");
        ExpectValEq(GDI::InvokeSetDIBColorTable(dc8.Get(), 0U, 0U, newTbl.data()), 0ULL, "SetDIBColorTable[zero_count]");
        ExpectValEq(GDI::InvokeSetDIBColorTable(nullptr, 0U, 4U, newTbl.data()), 0ULL, "SetDIBColorTable[null_dc]");

        // SetDIBitsToDevice: 4x4 32bpp pixel block onto live 64x64 ScopedMemoryDc + negative
        BITMAPINFO bmi32{};
        bmi32.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi32.bmiHeader.biWidth = 4;
        bmi32.bmiHeader.biHeight = -4;
        bmi32.bmiHeader.biPlanes = 1;
        bmi32.bmiHeader.biBitCount = 32;
        bmi32.bmiHeader.biCompression = BI_RGB;
        std::array<std::uint32_t, 16> px32{};
        px32.fill(0x00112233U);
        ExpectValEq(
            GDI::InvokeSetDIBitsToDevice(dc.Dc(), 0, 0, 4U, 4U, 0, 0, 0U, 4U, px32.data(), &bmi32, DIB_RGB_COLORS),
            4ULL,
            "SetDIBitsToDevice[4x4_32bpp]");
        ExpectValEq(
            GDI::InvokeSetDIBitsToDevice(nullptr, 0, 0, 4U, 4U, 0, 0, 0U, 4U, px32.data(), &bmi32, DIB_RGB_COLORS),
            0ULL,
            "SetDIBitsToDevice[null_dc]");

        // CreateDPIScaledDIBSection: live 16x16 32bpp DIB + negative invalid DC/null BMI
        BITMAPINFO bmiDpi{};
        bmiDpi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmiDpi.bmiHeader.biWidth = 16;
        bmiDpi.bmiHeader.biHeight = -16;
        bmiDpi.bmiHeader.biPlanes = 1;
        bmiDpi.bmiHeader.biBitCount = 32;
        bmiDpi.bmiHeader.biCompression = BI_RGB;
        void* dpiBits = nullptr;
        const auto rDpiDib = GDI::InvokeCreateDPIScaledDIBSection(dc.Dc(), &bmiDpi, DIB_RGB_COLORS, &dpiBits, nullptr, 0U, 0U);
        ExpectPtrNonNull(rDpiDib, "CreateDPIScaledDIBSection[live_16x16]");
        ScopedGdiHandle hDpiDib(rDpiDib.value_or(nullptr));
        ExpectPtrNull(
            GDI::InvokeCreateDPIScaledDIBSection(kInvalidDc, nullptr, DIB_RGB_COLORS, nullptr, nullptr, 0U, 0U),
            "CreateDPIScaledDIBSection[null_bmi]");

        // CreateSessionMappedDIBSection: negative boundaries (invalid DC / null BMI)
        ExpectBoolFalse(
            GDI::InvokeCreateSessionMappedDIBSection(nullptr, nullptr, 0U, nullptr, 0U),
            "CreateSessionMappedDIBSection[null]");
        ExpectBoolFalse(
            GDI::InvokeCreateSessionMappedDIBSection(kInvalidDc, nullptr, DIB_RGB_COLORS, nullptr, 0U),
            "CreateSessionMappedDIBSection[invalid_dc]");

        // CreateScaledCompatibleBitmap: negative null/invalid DC
        ExpectPtrNull(GDI::InvokeCreateScaledCompatibleBitmap(nullptr, 0, 0, 0), "CreateScaledCompatibleBitmap[null]");
        ExpectPtrNull(GDI::InvokeCreateScaledCompatibleBitmap(kInvalidDc, 16, 16, 1), "CreateScaledCompatibleBitmap[invalid]");
    }

    // CreateBitmap / CreateCompatibleBitmap / CreateDiscardableBitmap / Brushes / Palette RAII
    {
        const auto rBmp = GDI::InvokeCreateBitmap(8, 8, 1U, 1U, nullptr);
        ExpectPtrNonNull(rBmp, "CreateBitmap[8x8_1bpp]");
        ScopedGdiHandle bmpGuard(rBmp.value_or(nullptr));
        ASSERT_TRUE(bmpGuard.Valid());

        const auto rCb = GDI::InvokeCreateCompatibleBitmap(dc.Dc(), 16, 16);
        ExpectPtrNonNull(rCb, "CreateCompatibleBitmap[16x16]");
        ScopedGdiHandle cbGuard(rCb.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateCompatibleBitmap(kInvalidDc, 16, 16), "CreateCompatibleBitmap[invalid_dc]");

        const auto rDb = GDI::InvokeCreateDiscardableBitmap(dc.Dc(), 16, 16);
        ExpectPtrNonNull(rDb, "CreateDiscardableBitmap[16x16]");
        ScopedGdiHandle dbGuard(rDb.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateDiscardableBitmap(kInvalidDc, 16, 16), "CreateDiscardableBitmap[invalid_dc]");

        const auto rHatch = GDI::InvokeCreateHatchBrush(HS_CROSS, RGB(0, 128, 255));
        ExpectPtrNonNull(rHatch, "CreateHatchBrush[cross]");
        ScopedGdiHandle hatchGuard(rHatch.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateHatchBrush(99, 0U), "CreateHatchBrush[invalid_style]");

        const auto rPat = GDI::InvokeCreatePatternBrush(bmpGuard.AsBitmap());
        ExpectPtrNonNull(rPat, "CreatePatternBrush[live_bmp]");
        ScopedGdiHandle patGuard(rPat.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreatePatternBrush(nullptr), "CreatePatternBrush[null]");

        struct PackedDib4x4
        {
            BITMAPINFOHEADER hdr;
            std::uint32_t pixels[16];
        } packed{};
        packed.hdr.biSize = sizeof(BITMAPINFOHEADER);
        packed.hdr.biWidth = 4;
        packed.hdr.biHeight = 4;
        packed.hdr.biPlanes = 1;
        packed.hdr.biBitCount = 32;
        packed.hdr.biCompression = BI_RGB;
        const auto rDibPat = GDI::InvokeCreateDIBPatternBrushPt(&packed, DIB_RGB_COLORS);
        ExpectPtrNonNull(rDibPat, "CreateDIBPatternBrushPt[live_4x4]");
        ScopedGdiHandle dibPatGuard(rDibPat.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateDIBPatternBrushPt(nullptr, DIB_RGB_COLORS), "CreateDIBPatternBrushPt[null]");

        LocalLogPalette4 lp{};
        lp.palVersion = 0x0300U;
        lp.palNumEntries = 4U;
        lp.palPalEntry[0] = PALETTEENTRY{ 0U, 0U, 0U, 0U };
        lp.palPalEntry[1] = PALETTEENTRY{ 255U, 0U, 0U, 0U };
        lp.palPalEntry[2] = PALETTEENTRY{ 0U, 255U, 0U, 0U };
        lp.palPalEntry[3] = PALETTEENTRY{ 0U, 0U, 255U, 0U };
        const auto rPal = GDI::InvokeCreatePalette(&lp);
        ExpectPtrNonNull(rPal, "CreatePalette[4_entries]");
        ScopedGdiHandle palGuard(rPal.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreatePalette(nullptr), "CreatePalette[null]");

        // UnrealizeObject (live palette + null)
        ExpectBoolTrue(GDI::InvokeUnrealizeObject(palGuard.Get()), "UnrealizeObject[live_pal]");
        ExpectBoolFalse(GDI::InvokeUnrealizeObject(nullptr), "UnrealizeObject[null]");

        // SetSystemPaletteUse / UpdateColors: distinct SYSPAL_* flags + negative boundaries
        ExpectValEq(GDI::InvokeSetSystemPaletteUse(nullptr, SYSPAL_STATIC), 0ULL, "SetSystemPaletteUse[null_static]");
        ExpectValEq(GDI::InvokeSetSystemPaletteUse(kInvalidDc, SYSPAL_NOSTATIC), 0ULL, "SetSystemPaletteUse[invalid_nostatic]");
        ExpectBoolFalse(GDI::InvokeUpdateColors(nullptr), "UpdateColors[null]");
        ExpectBoolFalse(GDI::InvokeUpdateColors(kInvalidDc), "UpdateColors[invalid]");

        // GetBitmapAttributes / GetBrushAttributes (bit 23 check: 0 -> 0, 0x800000 -> 1)
        ExpectValEq(GDI::InvokeGetBitmapAttributes(0), 0ULL, "GetBitmapAttributes[0]");
        ExpectValEq(GDI::InvokeGetBitmapAttributes(0x00800000), 1ULL, "GetBitmapAttributes[bit23]");
        ExpectValEq(GDI::InvokeGetBrushAttributes(0), 0ULL, "GetBrushAttributes[0]");
        ExpectValEq(GDI::InvokeGetBrushAttributes(0x00800000), 1ULL, "GetBrushAttributes[bit23]");
        ExpectPtrNull(GDI::InvokeClearBitmapAttributes(0U, 0), "ClearBitmapAttributes[null]");
        ExpectValEq(GDI::InvokeClearBrushAttributes(0U, 0), 0ULL, "ClearBrushAttributes[null]");
    }
}

// ============================================================================
// 2. Regions, Clipping, Paths, Vector Drawing & DC Attributes/Transforms RAII
// ============================================================================
TEST(Func_Raii_Gdi32Full_DrawBitmapsRegions, RegionsClippingPathsDrawingAndTransformsRaii)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    const std::uintptr_t dcBits = std::bit_cast<std::uintptr_t>(dc.Dc());

    // CreatePolyPolygonRgn + two-phase GetRegionData + MirrorRgn
    {
        const std::array<POINT, 6> pts{
            POINT{ 0, 0 }, POINT{ 20, 0 }, POINT{ 20, 20 },
            POINT{ 30, 0 }, POINT{ 50, 0 }, POINT{ 50, 20 },
        };
        const std::array<std::int32_t, 2> counts{ 3, 3 };
        const auto rPpr1 = GDI::InvokeCreatePolyPolygonRgn(pts.data(), counts.data(), 2, ALTERNATE);
        ExpectPtrNonNull(rPpr1, "CreatePolyPolygonRgn[alternate]");
        ScopedGdiHandle rgnAlt(rPpr1.value_or(nullptr));
        const auto rPpr2 = GDI::InvokeCreatePolyPolygonRgn(pts.data(), counts.data(), 2, WINDING);
        ExpectPtrNonNull(rPpr2, "CreatePolyPolygonRgn[winding]");
        ScopedGdiHandle rgnWind(rPpr2.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreatePolyPolygonRgn(nullptr, nullptr, 0, ALTERNATE), "CreatePolyPolygonRgn[null]");

        // Two-phase GetRegionData on live HRGN
        const auto rSz = GDI::InvokeGetRegionData(rgnAlt.AsRgn(), 0U, nullptr);
        ASSERT_TRUE(rSz.has_value());
        EXPECT_GE(*rSz, sizeof(RGNDATAHEADER));
        std::vector<std::uint8_t> rgnBuf(static_cast<std::size_t>(*rSz), 0U);
        const auto rFill = GDI::InvokeGetRegionData(
            rgnAlt.AsRgn(), static_cast<std::uint32_t>(rgnBuf.size()), std::bit_cast<RGNDATA*>(rgnBuf.data()));
        ASSERT_TRUE(rFill.has_value());
        EXPECT_EQ(*rFill, *rSz);

        // MirrorRgn on live hidden overlapped window + live HRGN + negative
        ScopedTopWindow topWin(L"CbntMirrorRgnWnd");
        ASSERT_TRUE(topWin.Valid());
        ExpectBoolTrue(GDI::InvokeMirrorRgn(topWin.Get(), rgnAlt.AsRgn()), "MirrorRgn[live]");
        ExpectBoolFalse(GDI::InvokeMirrorRgn(nullptr, nullptr), "MirrorRgn[null]");
        ExpectBoolFalse(GDI::InvokeMirrorRgn(InvalidGdiHwnd(), InvalidGdiRgn()), "MirrorRgn[invalid]");

        // Clipping: ExtSelectClipRgnImpl, IntersectClipRectImpl, SelectClipRgnImpl, SetMetaRgn
        ExpectValNe(GDI::InvokeExtSelectClipRgnImpl(dc.Dc(), rgnAlt.AsRgn(), RGN_COPY), 0ULL, "ExtSelectClipRgnImpl[copy]");
        ExpectValNe(GDI::InvokeExtSelectClipRgnImpl(dc.Dc(), rgnWind.AsRgn(), RGN_AND), 0ULL, "ExtSelectClipRgnImpl[and]");
        ExpectValEq(GDI::InvokeExtSelectClipRgnImpl(nullptr, nullptr, RGN_COPY), 0ULL, "ExtSelectClipRgnImpl[null]");

        ExpectValNe(GDI::InvokeIntersectClipRectImpl(dc.Dc(), 0U, 0U, 40U, 40), 0ULL, "IntersectClipRectImpl[live]");
        ExpectValEq(GDI::InvokeIntersectClipRectImpl(nullptr, 0U, 0U, 40U, 40), 0ULL, "IntersectClipRectImpl[null]");

        ExpectValNe(GDI::InvokeSelectClipRgnImpl(dc.Dc(), rgnAlt.AsRgn()), 0ULL, "SelectClipRgnImpl[live]");
        ExpectValNe(GDI::InvokeSelectClipRgnImpl(dc.Dc(), nullptr), 0ULL, "SelectClipRgnImpl[clear_null]");
        ExpectValEq(GDI::InvokeSelectClipRgnImpl(nullptr, nullptr), 0ULL, "SelectClipRgnImpl[null_dc]");

        ExpectValNe(GDI::InvokeSetMetaRgn(dc.Dc()), 0ULL, "SetMetaRgn[live]");
        ExpectValEq(GDI::InvokeSetMetaRgn(nullptr), 0ULL, "SetMetaRgn[null]");
    }

    // Paths & Vector Drawing: BeginPathImpl, PolyBezierToImpl, PolylineToImpl, PolyDrawImpl,
    // CloseFigureImpl, EndPathImpl, SelectClipPathImpl, StrokePathImpl, AbortPath, Arc/ArcTo/Chord/Ellipse, PolyPatBlt
    {
        std::array<POINT, 3> bezPts{ POINT{ 10, 0 }, POINT{ 20, 10 }, POINT{ 30, 30 } };
        std::array<POINT, 3> linePts{ POINT{ 35, 30 }, POINT{ 45, 40 }, POINT{ 10, 40 } };
        std::array<POINT, 3> pdPts{ POINT{ 2, 2 }, POINT{ 12, 2 }, POINT{ 12, 12 } };
        const std::array<std::uint8_t, 3> pdTypes{ PT_MOVETO, PT_LINETO, PT_LINETO | PT_CLOSEFIGURE };

        ExpectBoolTrue(GDI::InvokeBeginPathImpl(dcBits), "BeginPathImpl[clip_path]");
        ASSERT_NE(::MoveToEx(dc.Dc(), 4, 4, nullptr), FALSE);
        ExpectBoolTrue(GDI::InvokePolyBezierToImpl(dc.Dc(), bezPts.data(), 3U), "PolyBezierToImpl[live]");
        ExpectBoolTrue(GDI::InvokePolylineToImpl(dc.Dc(), linePts.data(), 3U), "PolylineToImpl[live]");
        ExpectBoolTrue(GDI::InvokePolyDrawImpl(dc.Dc(), pdPts.data(), pdTypes.data(), 3U), "PolyDrawImpl[live]");
        ExpectBoolTrue(GDI::InvokeCloseFigureImpl(dcBits), "CloseFigureImpl[live]");
        ExpectBoolTrue(GDI::InvokeEndPathImpl(dcBits), "EndPathImpl[clip_path]");
        ExpectBoolTrue(GDI::InvokeSelectClipPathImpl(dcBits, RGN_COPY), "SelectClipPathImpl[copy]");

        // Second path for StrokePathImpl + third for AbortPath + negative checks
        ExpectBoolTrue(GDI::InvokeBeginPathImpl(dcBits), "BeginPathImpl[stroke_path]");
        ExpectBoolTrue(GDI::InvokePolyDrawImpl(dc.Dc(), pdPts.data(), pdTypes.data(), 3U), "PolyDrawImpl[stroke]");
        ExpectBoolTrue(GDI::InvokeEndPathImpl(dcBits), "EndPathImpl[stroke_path]");
        ExpectBoolTrue(GDI::InvokeStrokePathImpl(dc.Dc()), "StrokePathImpl[live]");

        ExpectBoolTrue(GDI::InvokeBeginPathImpl(dcBits), "BeginPathImpl[abort_path]");
        ExpectBoolTrue(GDI::InvokeAbortPath(dc.Dc()), "AbortPath[live]");

        ExpectBoolFalse(GDI::InvokePolyBezierToImpl(nullptr, bezPts.data(), 3U), "PolyBezierToImpl[null]");
        ExpectBoolFalse(GDI::InvokePolylineToImpl(nullptr, linePts.data(), 3U), "PolylineToImpl[null]");
        ExpectBoolFalse(GDI::InvokePolyDrawImpl(nullptr, pdPts.data(), pdTypes.data(), 3U), "PolyDrawImpl[null]");
        ExpectBoolFalse(GDI::InvokeSelectClipPathImpl(0U, RGN_AND), "SelectClipPathImpl[null]");
        ExpectBoolFalse(GDI::InvokeStrokePathImpl(nullptr), "StrokePathImpl[null]");
        ExpectBoolFalse(GDI::InvokeAbortPath(nullptr), "AbortPath[null]");

        // Reset clip region cleanly
        ExpectValNe(GDI::InvokeSelectClipRgnImpl(dc.Dc(), nullptr), 0ULL, "SelectClipRgnImpl[reset]");

        // Arc / ArcTo / Chord / Ellipse + PolyPatBlt
        ExpectBoolTrue(GDI::InvokeArc(dc.Dc(), 4, 4, 40, 40, 20, 4, 4, 20), "Arc[live]");
        ExpectBoolFalse(GDI::InvokeArc(nullptr, 4, 4, 40, 40, 20, 4, 4, 20), "Arc[null]");
        ExpectBoolTrue(GDI::InvokeArcTo(dc.Dc(), 4, 4, 40, 40, 20, 4, 4, 20), "ArcTo[live]");
        ExpectBoolFalse(GDI::InvokeArcTo(nullptr, 4, 4, 40, 40, 20, 4, 4, 20), "ArcTo[null]");
        ExpectBoolTrue(GDI::InvokeChord(dc.Dc(), 4, 4, 40, 40, 20, 4, 4, 20), "Chord[live]");
        ExpectBoolFalse(GDI::InvokeChord(nullptr, 4, 4, 40, 40, 20, 4, 4, 20), "Chord[null]");
        ExpectBoolTrue(GDI::InvokeEllipse(dc.Dc(), 8, 8, 48, 48), "Ellipse[live]");
        ExpectBoolFalse(GDI::InvokeEllipse(nullptr, 8, 8, 48, 48), "Ellipse[null]");

        LocalPolyPatBltEntry ppEntry{ 0, 0, 16, 16, static_cast<HBRUSH>(::GetStockObject(WHITE_BRUSH)) };
        ExpectBoolTrue(GDI::InvokePolyPatBlt(dc.Dc(), PATCOPY, &ppEntry, 1U, 0), "PolyPatBlt[live]");
        ExpectBoolFalse(GDI::InvokePolyPatBlt(nullptr, PATCOPY, &ppEntry, 1U, 0), "PolyPatBlt[null]");
    }

    // DC Modes, Text/Layout Attributes & Transforms
    {
        ExpectValNe(GDI::InvokeSetPolyFillModeImpl(dc.Dc(), WINDING), 0ULL, "SetPolyFillModeImpl[winding]");
        ExpectValEq(GDI::InvokeSetPolyFillModeImpl(dc.Dc(), ALTERNATE), static_cast<std::int32_t>(WINDING), "SetPolyFillModeImpl[alternate]");
        ExpectValEq(GDI::InvokeSetPolyFillModeImpl(nullptr, WINDING), 0ULL, "SetPolyFillModeImpl[null]");

        ExpectValNe(GDI::InvokeSetStretchBltModeImpl(dc.Dc(), HALFTONE), 0ULL, "SetStretchBltModeImpl[halftone]");
        ExpectValEq(GDI::InvokeSetStretchBltModeImpl(dc.Dc(), COLORONCOLOR), static_cast<std::int32_t>(HALFTONE), "SetStretchBltModeImpl[coloroncolor]");
        ExpectValEq(GDI::InvokeSetStretchBltModeImpl(nullptr, HALFTONE), 0ULL, "SetStretchBltModeImpl[null]");

        ExpectValEq(GDI::InvokeSetTextAlignImpl(dc.Dc(), TA_RIGHT), static_cast<std::uint64_t>(TA_LEFT), "SetTextAlignImpl[right]");
        ExpectValEq(GDI::InvokeSetTextAlignImpl(dc.Dc(), TA_LEFT), static_cast<std::uint64_t>(TA_RIGHT), "SetTextAlignImpl[left]");
        ExpectValIn(GDI::InvokeSetTextAlignImpl(nullptr, TA_LEFT), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetTextAlignImpl[null]");

        ExpectValNe(GDI::InvokeSetTextColorImpl(dc.Dc(), RGB(12, 34, 56)), -1, "SetTextColorImpl[rgb]");
        ExpectValEq(GDI::InvokeSetTextColorImpl(dc.Dc(), RGB(0, 0, 0)), static_cast<std::int32_t>(RGB(12, 34, 56)), "SetTextColorImpl[restore]");
        ExpectValEq(GDI::InvokeSetTextColorImpl(nullptr, 0U), -1, "SetTextColorImpl[null]");

        ExpectBoolTrue(GDI::InvokeSetTextJustification(dc.Dc(), 4, 2), "SetTextJustification[live]");
        ExpectBoolTrue(GDI::InvokeSetTextJustification(dc.Dc(), 0, 0), "SetTextJustification[reset]");
        ExpectBoolFalse(GDI::InvokeSetTextJustification(nullptr, 4, 2), "SetTextJustification[null]");

        ExpectValEq(GDI::InvokeSetMapperFlags(dc.Dc(), ASPECT_FILTERING), 0ULL, "SetMapperFlags[aspect]");
        ExpectValEq(GDI::InvokeSetMapperFlags(dc.Dc(), 0U), static_cast<std::uint64_t>(ASPECT_FILTERING), "SetMapperFlags[reset]");
        ExpectValEq(GDI::InvokeSetMapperFlags(nullptr, 0U), 0xFFFFFFFFULL, "SetMapperFlags[null]");

        ExpectValNe(GDI::InvokeSetRelAbs(dc.Dc(), RELATIVE), 0ULL, "SetRelAbs[relative]");
        ExpectValEq(GDI::InvokeSetRelAbs(dc.Dc(), ABSOLUTE), static_cast<std::int32_t>(RELATIVE), "SetRelAbs[absolute]");
        ExpectValEq(GDI::InvokeSetRelAbs(nullptr, ABSOLUTE), 0ULL, "SetRelAbs[null]");

        ExpectBoolTrue(GDI::InvokeSetVirtualResolution(dc.Dc(), 0U, 0U, 0U, 0U), "SetVirtualResolution[reset]");
        ExpectBoolFalse(GDI::InvokeSetVirtualResolution(nullptr, 0U, 0U, 0U, 0U), "SetVirtualResolution[null]");

        ExpectValEq(GDI::InvokeSetLayoutWidth(dcBits, 64U, 0U), 0ULL, "SetLayoutWidth[ltr]");
        ExpectValIn(GDI::InvokeSetLayoutWidth(0U, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "SetLayoutWidth[null]");

        XFORM xf{};
        ExpectBoolTrue(GDI::InvokeGetTransform(dc.Dc(), 0x204U /*XFORM_WORLD_TO_PAGE*/, &xf), "GetTransform[live]");
        ExpectBoolFalse(GDI::InvokeGetTransform(nullptr, 0x204U, &xf), "GetTransform[null]");

        XFORM xfId{ 1.0F, 0.0F, 0.0F, 1.0F, 0.0F, 0.0F };
        XFORM xfOut{};
        ExpectBoolTrue(GDI::InvokeCombineTransform(&xfOut, &xfId, &xfId), "CombineTransform[identity]");
        ExpectBoolFalse(GDI::InvokeCombineTransform(nullptr, &xfId, &xfId), "CombineTransform[null]");

        std::array<POINT, 2> dpPts{ POINT{ 10, 20 }, POINT{ 30, 40 } };
        ExpectBoolTrue(GDI::InvokeDPtoLP(dc.Dc(), dpPts.data(), 2), "DPtoLP[live]");
        ExpectBoolFalse(GDI::InvokeDPtoLP(nullptr, dpPts.data(), 2), "DPtoLP[null]");
    }
}

// ============================================================================
// 3. GDI Local Selectors, Handle Converters & Runtime Query Predicates
// ============================================================================
TEST(Func_Raii_Gdi32Full_DrawBitmapsRegions, GdiHandleConvertersAndPredicatesRaii)
{
    Fix::ScopedMemoryDc dc(32, 32);
    ASSERT_TRUE(dc.Valid());
    const HDC kInvalidDc = InvalidGdiDc();
    const HGDIOBJ stockBrush = ::GetStockObject(WHITE_BRUSH);
    const HGDIOBJ stockFont = ::GetStockObject(SYSTEM_FONT);

    // GdiSupportsFontChangeEvent: Win11 constant TRUE (1) stub
    ExpectBoolTrue(GDI::InvokeGdiSupportsFontChangeEvent(), "GdiSupportsFontChangeEvent[call1]");
    ExpectBoolTrue(GDI::InvokeGdiSupportsFontChangeEvent(), "GdiSupportsFontChangeEvent[call2]");

    // GdiIsUMPDSandboxingEnabled: idempotent boolean query
    const auto rUmpd1 = GDI::InvokeGdiIsUMPDSandboxingEnabled();
    const auto rUmpd2 = GDI::InvokeGdiIsUMPDSandboxingEnabled();
    ASSERT_TRUE(rUmpd1.has_value() && rUmpd2.has_value());
    EXPECT_EQ(*rUmpd1, *rUmpd2);

    // TraceLoggingGdiBatchInProcessing: idempotent repeat for distinct flag values
    const auto rTl1a = GDI::InvokeTraceLoggingGdiBatchInProcessing(0U);
    const auto rTl1b = GDI::InvokeTraceLoggingGdiBatchInProcessing(0U);
    ASSERT_TRUE(rTl1a.has_value() && rTl1b.has_value());
    EXPECT_EQ(*rTl1a, *rTl1b);

    // SelectBrushLocal / SelectFontLocal (identity returns arg2)
    ExpectValEq(
        GDI::InvokeSelectBrushLocal(dc.Dc(), stockBrush),
        static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(stockBrush)),
        "SelectBrushLocal[stock]");
    ExpectPtrNull(GDI::InvokeSelectBrushLocal(nullptr, nullptr), "SelectBrushLocal[null]");
    ExpectValEq(
        GDI::InvokeSelectFontLocal(dc.Dc(), stockFont),
        static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(stockFont)),
        "SelectFontLocal[stock]");
    ExpectPtrNull(GDI::InvokeSelectFontLocal(nullptr, nullptr), "SelectFontLocal[null]");

    // GdiCleanCacheDC / GdiConvertAndCheckDC / GdiConvert* / GdiGetLocal* / GdiFixUpHandle / GdiGetDC
    ExpectBoolTrue(GDI::InvokeGdiCleanCacheDC(dc.Dc()), "GdiCleanCacheDC[live_dc]");
    ExpectBoolFalse(GDI::InvokeGdiCleanCacheDC(nullptr), "GdiCleanCacheDC[null]");

    ExpectValEq(
        GDI::InvokeGdiConvertAndCheckDC(dc.Dc()),
        static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(dc.Dc())),
        "GdiConvertAndCheckDC[live_dc]");
    ExpectPtrNull(GDI::InvokeGdiConvertAndCheckDC(nullptr), "GdiConvertAndCheckDC[null]");

    const std::uint64_t dcVal = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(dc.Dc()));
    ExpectValEq(GDI::InvokeGdiConvertBitmap(dc.Dc()), dcVal, "GdiConvertBitmap[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertBitmap(nullptr), "GdiConvertBitmap[null]");
    ExpectValEq(GDI::InvokeGdiConvertBrush(dc.Dc()), dcVal, "GdiConvertBrush[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertBrush(nullptr), "GdiConvertBrush[null]");
    ExpectValEq(GDI::InvokeGdiConvertDC(dc.Dc()), dcVal, "GdiConvertDC[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertDC(nullptr), "GdiConvertDC[null]");
    ExpectValEq(GDI::InvokeGdiConvertFont(dc.Dc()), dcVal, "GdiConvertFont[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertFont(nullptr), "GdiConvertFont[null]");
    ExpectValEq(GDI::InvokeGdiConvertPalette(dc.Dc()), dcVal, "GdiConvertPalette[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertPalette(nullptr), "GdiConvertPalette[null]");
    ExpectValEq(GDI::InvokeGdiConvertRegion(dc.Dc()), dcVal, "GdiConvertRegion[identity]");
    ExpectPtrNull(GDI::InvokeGdiConvertRegion(nullptr), "GdiConvertRegion[null]");

    ExpectValEq(GDI::InvokeGdiGetLocalBrush(dc.Dc()), dcVal, "GdiGetLocalBrush[identity]");
    ExpectValEq(GDI::InvokeGdiGetLocalBrush(kInvalidDc), 0x12345678ULL, "GdiGetLocalBrush[invalid]");
    ExpectValEq(GDI::InvokeGdiGetLocalDC(dc.Dc()), dcVal, "GdiGetLocalDC[identity]");
    ExpectValEq(GDI::InvokeGdiGetLocalDC(kInvalidDc), 0x12345678ULL, "GdiGetLocalDC[invalid]");
    ExpectValEq(GDI::InvokeGdiGetLocalFont(dc.Dc()), dcVal, "GdiGetLocalFont[identity]");
    ExpectValEq(GDI::InvokeGdiGetLocalFont(kInvalidDc), 0x12345678ULL, "GdiGetLocalFont[invalid]");

    ExpectPtrNull(GDI::InvokeGdiFixUpHandle(nullptr), "GdiFixUpHandle[null]");
    ExpectValEq(GDI::InvokeGdiFixUpHandle(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(1U))), 1ULL, "GdiFixUpHandle[one]");

    ExpectPtrNull(GDI::InvokeGdiGetDC(nullptr), "GdiGetDC[null]");
    ExpectPtrNull(GDI::InvokeGdiGetDC(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U))), "GdiGetDC[invalid]");
}

// ============================================================================
// 4. TrueType Fonts, Two-Phase Glyph/Table/Face Queries, LPK & Uniscribe RAII
// ============================================================================
TEST(Func_Raii_Gdi32Full_DrawBitmapsRegions, FontsTextLpkAndUniscribeRaii)
{
    Fix::ScopedMemoryDc dc(96, 64);
    ASSERT_TRUE(dc.Valid());
    const HDC kInvalidDc = InvalidGdiDc();
    const std::uintptr_t dcBits = std::bit_cast<std::uintptr_t>(dc.Dc());

    // CreateFontIndirectW / WImpl / A / ExA (real TrueType Arial font -> RAII select + delete!)
    LOGFONTW lfW{};
    lfW.lfHeight = -16;
    lfW.lfWeight = FW_NORMAL;
    lfW.lfCharSet = DEFAULT_CHARSET;
    lfW.lfOutPrecision = OUT_TT_ONLY_PRECIS;
    std::memcpy(lfW.lfFaceName, L"Arial", sizeof(L"Arial"));

    const auto rFontW = GDI::InvokeCreateFontIndirectW(&lfW);
    ExpectPtrNonNull(rFontW, "CreateFontIndirectW[arial_tt]");
    ScopedGdiHandle ttFont(rFontW.value_or(nullptr));
    ASSERT_TRUE(ttFont.Valid());
    ExpectPtrNull(GDI::InvokeCreateFontIndirectW(nullptr), "CreateFontIndirectW[null]");

    {
        const auto rFontWImpl = GDI::InvokeCreateFontIndirectWImpl(&lfW);
        ExpectPtrNonNull(rFontWImpl, "CreateFontIndirectWImpl[arial_tt]");
        ScopedGdiHandle tmpFontImpl(rFontWImpl.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateFontIndirectWImpl(nullptr), "CreateFontIndirectWImpl[null]");

        LOGFONTA lfA{};
        lfA.lfHeight = -16;
        lfA.lfCharSet = DEFAULT_CHARSET;
        std::memcpy(lfA.lfFaceName, "Arial", sizeof("Arial"));
        const auto rFontA = GDI::InvokeCreateFontIndirectA(&lfA);
        ExpectPtrNonNull(rFontA, "CreateFontIndirectA[arial]");
        ScopedGdiHandle tmpFontA(rFontA.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateFontIndirectA(nullptr), "CreateFontIndirectA[null]");

        ENUMLOGFONTEXDVA elfA{};
        elfA.elfEnumLogfontEx.elfLogFont = lfA;
        const auto rFontExA = GDI::InvokeCreateFontIndirectExA(&elfA);
        ExpectPtrNonNull(rFontExA, "CreateFontIndirectExA[arial]");
        ScopedGdiHandle tmpFontExA(rFontExA.value_or(nullptr));
        ExpectPtrNull(GDI::InvokeCreateFontIndirectExA(nullptr), "CreateFontIndirectExA[null]");
    }

    ScopedSelectGuard selFont(dc.Dc(), ttFont.Get());
    ASSERT_TRUE(selFont.Valid());

    // GetHFONT: returns currently selected HFONT on live DC, 0 on invalid
    ExpectValEq(
        GDI::InvokeGetHFONT(dcBits),
        static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(ttFont.Get())),
        "GetHFONT[live_selected]");
    ExpectValEq(GDI::InvokeGetHFONT(0U), 0ULL, "GetHFONT[null]");

    // Two-phase GetFontDataImpl ('head' table = 0x64616568)
    {
        constexpr std::uint32_t kHeadTag = 0x64616568U;
        const auto rFdSz = GDI::InvokeGetFontDataImpl(dc.Dc(), kHeadTag, 0U, nullptr, 0U);
        ASSERT_TRUE(rFdSz.has_value());
        EXPECT_NE(*rFdSz, GDI_ERROR);
        EXPECT_GE(*rFdSz, 54U);
        std::vector<std::uint8_t> headTbl(static_cast<std::size_t>(*rFdSz), 0U);
        const auto rFdFill = GDI::InvokeGetFontDataImpl(
            dc.Dc(), kHeadTag, 0U, headTbl.data(), static_cast<std::uint32_t>(headTbl.size()));
        ASSERT_TRUE(rFdFill.has_value());
        EXPECT_EQ(*rFdFill, *rFdSz);
        ExpectValEq(GDI::InvokeGetFontDataImpl(nullptr, kHeadTag, 0U, nullptr, 0U), 0xFFFFFFFFULL, "GetFontDataImpl[null]");
    }

    // Two-phase GetGlyphOutlineWow (GGO_METRICS + GGO_BITMAP size query -> fill)
    {
        MAT2 mat2{};
        mat2.eM11.value = 1;
        mat2.eM22.value = 1;
        GLYPHMETRICS gm{};
        const auto rGoMet = GDI::InvokeGetGlyphOutlineWow(
            dc.Dc(), static_cast<std::uint32_t>('A'), GGO_METRICS, &gm, 0U, nullptr, &mat2);
        ASSERT_TRUE(rGoMet.has_value());
        EXPECT_NE(*rGoMet, GDI_ERROR);
        EXPECT_GT(gm.gmBlackBoxX + gm.gmCellIncX, 0U);
        const auto rGoSz = GDI::InvokeGetGlyphOutlineWow(dc.Dc(), static_cast<std::uint32_t>('A'), GGO_BITMAP, &gm, 0U, nullptr, &mat2);
        ASSERT_TRUE(rGoSz.has_value());
        EXPECT_NE(*rGoSz, GDI_ERROR);
        if (*rGoSz > 0U && *rGoSz < 65536U)
        {
            std::vector<std::uint8_t> glyphBits(static_cast<std::size_t>(*rGoSz), 0U);
            const auto rGoFill = GDI::InvokeGetGlyphOutlineWow(
                dc.Dc(), static_cast<std::uint32_t>('A'), GGO_BITMAP, &gm, static_cast<std::uint32_t>(glyphBits.size()), glyphBits.data(), &mat2);
            ASSERT_TRUE(rGoFill.has_value());
            EXPECT_EQ(*rGoFill, *rGoSz);
        }
        ExpectValEq(
            GDI::InvokeGetGlyphOutlineWow(nullptr, static_cast<std::uint32_t>('A'), GGO_METRICS, &gm, 0U, nullptr, &mat2),
            0xFFFFFFFFULL,
            "GetGlyphOutlineWow[null]");
    }

    // Two-phase GetTextFaceAliasW + GetTextMetricsAImpl + GetTextExtentExPointW / WPri
    {
        const auto rFaceLen = GDI::InvokeGetTextFaceAliasW(dcBits, 0U, 0U);
        ASSERT_TRUE(rFaceLen.has_value());
        EXPECT_GT(*rFaceLen, 0);
        std::vector<wchar_t> faceBuf(static_cast<std::size_t>(*rFaceLen) + 4U, L'\0');
        const auto rFaceFill = GDI::InvokeGetTextFaceAliasW(
            dcBits, faceBuf.size(), std::bit_cast<std::uintptr_t>(faceBuf.data()));
        ASSERT_TRUE(rFaceFill.has_value());
        EXPECT_EQ(*rFaceFill, *rFaceLen);
        ExpectValEq(GDI::InvokeGetTextFaceAliasW(0U, 0U, 0U), 0ULL, "GetTextFaceAliasW[null]");

        TEXTMETRICA tmA{};
        ExpectBoolTrue(GDI::InvokeGetTextMetricsAImpl(dc.Dc(), &tmA), "GetTextMetricsAImpl[live]");
        EXPECT_GT(tmA.tmHeight, 0);
        ExpectBoolFalse(GDI::InvokeGetTextMetricsAImpl(nullptr, &tmA), "GetTextMetricsAImpl[null]");

        std::int32_t fitCnt = 0;
        std::array<std::int32_t, 8> dxArr{};
        SIZE extSz{};
        ExpectBoolTrue(
            GDI::InvokeGetTextExtentExPointW(dc.Dc(), L"CBNT", 4, 200, &fitCnt, dxArr.data(), &extSz),
            "GetTextExtentExPointW[with_dx]");
        EXPECT_EQ(fitCnt, 4);
        EXPECT_GT(extSz.cx, 0);
        ExpectBoolTrue(
            GDI::InvokeGetTextExtentExPointW(dc.Dc(), L"CBNT", 4, 200, nullptr, nullptr, &extSz),
            "GetTextExtentExPointW[null_opt]");
        ExpectBoolFalse(
            GDI::InvokeGetTextExtentExPointW(nullptr, L"CBNT", 4, 200, &fitCnt, dxArr.data(), &extSz),
            "GetTextExtentExPointW[null_dc]");

        ExpectBoolFalse(GDI::InvokeGetTextExtentExPointWPri(0U, 0U, 0U, 0U, 0U, 0U, 0U), "GetTextExtentExPointWPri[null]");
        ExpectBoolFalse(
            GDI::InvokeGetTextExtentExPointWPri(static_cast<std::uintptr_t>(-42), 0U, 0U, 0U, 0U, 0U, 0U),
            "GetTextExtentExPointWPri[invalid]");
    }

    // GetCharacterPlacementA / W (distinct GCP_* flags + buffer fill + negative)
    {
        std::array<char, 16> outStrA{};
        std::array<std::int32_t, 16> outDxA{};
        GCP_RESULTSA gcpA{};
        gcpA.lStructSize = sizeof(gcpA);
        gcpA.lpOutString = outStrA.data();
        gcpA.lpDx = outDxA.data();
        gcpA.nGlyphs = 16U;
        ExpectValNe(GDI::InvokeGetCharacterPlacementA(dc.Dc(), "CBNT", 4, 0, &gcpA, 0U), 0ULL, "GetCharacterPlacementA[default]");
        ExpectValNe(GDI::InvokeGetCharacterPlacementA(dc.Dc(), "CBNT", 4, 0, &gcpA, GCP_USEKERNING), 0ULL, "GetCharacterPlacementA[kerning]");
        ExpectValEq(GDI::InvokeGetCharacterPlacementA(nullptr, "CBNT", 4, 0, &gcpA, 0U), 0ULL, "GetCharacterPlacementA[null]");

        std::array<wchar_t, 16> outStrW{};
        std::array<std::int32_t, 16> outDxW{};
        GCP_RESULTSW gcpW{};
        gcpW.lStructSize = sizeof(gcpW);
        gcpW.lpOutString = outStrW.data();
        gcpW.lpDx = outDxW.data();
        gcpW.nGlyphs = 16U;
        ExpectValNe(GDI::InvokeGetCharacterPlacementW(dc.Dc(), L"CBNT", 4, 0, &gcpW, 0U), 0ULL, "GetCharacterPlacementW[default]");
        ExpectValNe(GDI::InvokeGetCharacterPlacementW(dc.Dc(), L"CBNT", 4, 0, &gcpW, GCP_USEKERNING), 0ULL, "GetCharacterPlacementW[kerning]");
        ExpectValEq(GDI::InvokeGetCharacterPlacementW(nullptr, L"CBNT", 4, 0, &gcpW, 0U), 0ULL, "GetCharacterPlacementW[null]");
    }

    // PolyTextOutA / W + TranslateCharsetInfo + Font queries/resources + Eng MB/Unicode conversion
    {
        POLYTEXTA ptA{};
        ptA.x = 2;
        ptA.y = 2;
        ptA.n = 4U;
        ptA.lpstr = "CBNT";
        ExpectBoolTrue(GDI::InvokePolyTextOutA(dc.Dc(), &ptA, 1), "PolyTextOutA[live]");
        ExpectBoolFalse(GDI::InvokePolyTextOutA(nullptr, &ptA, 1), "PolyTextOutA[null]");

        POLYTEXTW ptW{};
        ptW.x = 2;
        ptW.y = 20;
        ptW.n = 4U;
        ptW.lpstr = L"CBNT";
        ExpectBoolTrue(GDI::InvokePolyTextOutW(dc.Dc(), &ptW, 1), "PolyTextOutW[live]");
        ExpectBoolFalse(GDI::InvokePolyTextOutW(nullptr, &ptW, 1), "PolyTextOutW[null]");

        CHARSETINFO csi{};
        ExpectBoolTrue(
            GDI::InvokeTranslateCharsetInfo(
                std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(ANSI_CHARSET)), &csi, TCI_SRCCHARSET),
            "TranslateCharsetInfo[ansi_charset]");
        EXPECT_EQ(csi.ciACP, 1252U);
        ExpectBoolTrue(
            GDI::InvokeTranslateCharsetInfo(
                std::bit_cast<std::uint32_t*>(static_cast<std::uintptr_t>(1252U)), &csi, TCI_SRCCODEPAGE),
            "TranslateCharsetInfo[cp1252]");
        ExpectBoolFalse(GDI::InvokeTranslateCharsetInfo(nullptr, nullptr, TCI_SRCCHARSET), "TranslateCharsetInfo[null]");

        // EngMultiByteToUnicodeN & EngUnicodeToMultiByteN live round-trip + zero-cap
        std::array<wchar_t, 16> uniOut{};
        std::uint32_t uniBytes = 0U;
        ExpectVoidOk(
            GDI::InvokeEngMultiByteToUnicodeN(uniOut.data(), static_cast<std::uint32_t>(uniOut.size() * sizeof(wchar_t)), &uniBytes, "CBNT", 4U),
            "EngMultiByteToUnicodeN[live]");
        EXPECT_EQ(uniBytes, 8U);
        EXPECT_EQ(uniOut[0], L'C');
        ExpectVoidOk(
            GDI::InvokeEngMultiByteToUnicodeN(nullptr, 0U, &uniBytes, "CBNT", 4U),
            "EngMultiByteToUnicodeN[zero_cap]");

        std::array<char, 16> mbOut{};
        std::uint32_t mbBytes = 0U;
        ExpectVoidOk(
            GDI::InvokeEngUnicodeToMultiByteN(mbOut.data(), static_cast<std::uint32_t>(mbOut.size()), &mbBytes, uniOut.data(), 8U),
            "EngUnicodeToMultiByteN[live]");
        EXPECT_EQ(mbBytes, 4U);
        EXPECT_EQ(mbOut[0], 'C');
        ExpectVoidOk(
            GDI::InvokeEngUnicodeToMultiByteN(nullptr, 0U, &mbBytes, uniOut.data(), 8U),
            "EngUnicodeToMultiByteN[zero_cap]");

        // EUDC / FontAssoc / FontFile / RealizationInfo / StringBitmap / FontResource boundaries
        const auto rEudc1 = GDI::InvokeGetEUDCTimeStamp();
        const auto rEudc2 = GDI::InvokeGetEUDCTimeStamp();
        ASSERT_TRUE(rEudc1.has_value() && rEudc2.has_value());
        EXPECT_EQ(*rEudc1, *rEudc2);

        ExpectValEq(GDI::InvokeGetFontAssocStatus(0U), 0ULL, "GetFontAssocStatus[0]");
        ExpectValEq(GDI::InvokeGetFontAssocStatus(static_cast<std::uintptr_t>(-42)), 0ULL, "GetFontAssocStatus[neg42]");

        const auto rQfa1 = GDI::InvokeQueryFontAssocStatus();
        const auto rQfa2 = GDI::InvokeQueryFontAssocStatus();
        ASSERT_TRUE(rQfa1.has_value() && rQfa2.has_value());
        EXPECT_EQ(*rQfa1, *rQfa2);

        std::array<std::uint8_t, 64> tmpBytes{};
        std::uint64_t outQ = 0ULL;
        ExpectBoolFalse(GDI::InvokeGetFontFileData(0U, 0U, 0ULL, nullptr, 0U), "GetFontFileData[null]");
        ExpectBoolFalse(GDI::InvokeGetFontFileData(0xFFFFFFFFU, 0U, 0ULL, tmpBytes.data(), 64U), "GetFontFileData[invalid]");
        ExpectBoolFalse(GDI::InvokeGetFontFileInfo(0U, 0U, 0U, 0U, nullptr), "GetFontFileInfo[null]");
        ExpectBoolFalse(GDI::InvokeGetFontFileInfo(0U, 0U, 0U, 64U, &outQ), "GetFontFileInfo[zero_id]");

        std::array<std::uint32_t, 16> friBuf{};
        friBuf[0] = 20U;
        ExpectBoolFalse(GDI::InvokeGetFontRealizationInfo(kInvalidDc, friBuf.data()), "GetFontRealizationInfo[invalid]");
        ExpectBoolFalse(GDI::InvokeGetFontRealizationInfo(nullptr, nullptr), "GetFontRealizationInfo[null]");
        ExpectBoolFalse(GDI::InvokeGdiRealizationInfo(kInvalidDc, 0U), "GdiRealizationInfo[invalid]");
        ExpectBoolFalse(GDI::InvokeGdiRealizationInfo(nullptr, 0U), "GdiRealizationInfo[null]");

        ExpectBoolFalse(GDI::InvokeGetETM(kInvalidDc, nullptr), "GetETM[invalid_null]");
        ExpectBoolFalse(GDI::InvokeGetETM(nullptr, tmpBytes.data()), "GetETM[null_dc]");
        ExpectValEq(GDI::InvokeGetStringBitmapA(0U, "", 0U, 0U, 0U), 0ULL, "GetStringBitmapA[empty]");
        ExpectValEq(GDI::InvokeGetStringBitmapA(0U, nullptr, 0U, 0U, 0U), 0ULL, "GetStringBitmapA[null]");

        std::uint32_t numFonts = 0U;
        ExpectPtrNull(GDI::InvokeAddFontMemResourceEx(tmpBytes.data(), 16U, nullptr, &numFonts), "AddFontMemResourceEx[invalid_bytes]");
        ExpectPtrNull(GDI::InvokeAddFontMemResourceEx(nullptr, 0U, nullptr, nullptr), "AddFontMemResourceEx[null]");
        ExpectBoolFalse(GDI::InvokeRemoveFontMemResourceEx(nullptr), "RemoveFontMemResourceEx[null]");
        ExpectBoolFalse(GDI::InvokeRemoveFontMemResourceEx(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U))), "RemoveFontMemResourceEx[invalid]");

        ExpectValEq(GDI::InvokeAddFontResourceExA("Z:\\__cbnt_missing__\\x.ttf", FR_PRIVATE, nullptr), 0ULL, "AddFontResourceExA[missing]");
        ExpectValEq(GDI::InvokeAddFontResourceExA("", FR_NOT_ENUM, nullptr), 0ULL, "AddFontResourceExA[empty]");
        ExpectValEq(GDI::InvokeAddFontResourceExW(L"Z:\\__cbnt_missing__\\x.ttf", FR_PRIVATE, nullptr), 0ULL, "AddFontResourceExW[missing]");
        ExpectValEq(GDI::InvokeAddFontResourceExW(L"", FR_NOT_ENUM, nullptr), 0ULL, "AddFontResourceExW[empty]");
        ExpectBoolFalse(GDI::InvokeRemoveFontResourceA("Z:\\__cbnt_missing__\\x.ttf"), "RemoveFontResourceA[missing]");
        ExpectBoolFalse(GDI::InvokeRemoveFontResourceA(""), "RemoveFontResourceA[empty]");

        std::array<wchar_t, 64> friName{};
        std::uint32_t friCb = 64U;
        ExpectBoolFalse(GDI::InvokeGetFontResourceInfoW(friName.data(), &friCb, tmpBytes.data(), 1), "GetFontResourceInfoW[empty_1]");
        ExpectBoolFalse(GDI::InvokeGetFontResourceInfoW(friName.data(), &friCb, tmpBytes.data(), -1), "GetFontResourceInfoW[empty_neg1]");

        // LPK & ftsWordBreak
        std::array<std::int32_t, 16> lpkDx{};
        RECT lpkRc{ 0, 0, 64, 32 };
        ExpectBoolFalse(GDI::InvokeLpkExtTextOut(kInvalidDc, 0, 0, 0, &lpkRc, L"123", 3U, lpkDx.data(), 0), "LpkExtTextOut[invalid_dc]");
        ExpectBoolFalse(GDI::InvokeLpkExtTextOut(nullptr, 0, 0, 0, nullptr, nullptr, 0U, nullptr, 0), "LpkExtTextOut[null]");

        ExpectBoolFalse(GDI::InvokeLpkGetTextExtentExPoint(nullptr, nullptr, 0, 0, nullptr, nullptr, nullptr, 0, 0), "LpkGetTextExtentExPoint[null]");
        SIZE lpkSz{};
        std::int32_t lpkFit = 0;
        ExpectBoolTrue(GDI::InvokeLpkGetTextExtentExPoint(dc.Dc(), L"CBNT", 4, 200, &lpkFit, lpkDx.data(), &lpkSz, 0, 0), "LpkGetTextExtentExPoint[live]");

        ExpectBoolFalse(GDI::InvokeLpkPSMTextOut(nullptr, 0, 0, nullptr, 0, 0), "LpkPSMTextOut[null]");
        ExpectBoolFalse(GDI::InvokeLpkPSMTextOut(kInvalidDc, 0, 0, L"", 0, 0), "LpkPSMTextOut[invalid]");

        std::array<std::uint32_t, 16> lpkTab{};
        ExpectValEq(GDI::InvokeLpkTabbedTextOut(kInvalidDc, 0, 0, 0U, 0, 0, lpkTab.data(), 0, 0, 0, 0, 0), 0ULL, "LpkTabbedTextOut[invalid]");
        ExpectValEq(GDI::InvokeLpkTabbedTextOut(nullptr, 0, 0, 0U, 0, 0, nullptr, 0, 0, 0, 0, 0), 0ULL, "LpkTabbedTextOut[null]");

        std::array<char, 256> widthCacheBuf{};
        ExpectBoolTrue(GDI::InvokeLpkUseGDIWidthCache(dc.Dc(), widthCacheBuf.data(), 256, 0, 0), "LpkUseGDIWidthCache[live]");
        ExpectBoolFalse(GDI::InvokeLpkUseGDIWidthCache(kInvalidDc, widthCacheBuf.data(), 0, 0, 0), "LpkUseGDIWidthCache[invalid]");

        std::array<std::uint8_t, 32> wbOut{};
        ExpectBoolTrue(GDI::InvokeftsWordBreak(L"123", 0, nullptr, 0, 0), "ftsWordBreak[zero_len_null]");
        ExpectBoolTrue(GDI::InvokeftsWordBreak(L"", 0, wbOut.data(), 0, 0), "ftsWordBreak[empty_buf]");
    }

    // Live Uniscribe RAII: ScriptStringAnalyse -> ScriptString_pSize & ScriptString_pcOutChars -> ScriptStringFree!
    {
        ScopedScriptString ssa;
        constexpr std::uint32_t kSsaGlyphsFallback = 0x000000A0U; // SSA_GLYPHS | SSA_FALLBACK
        ExpectHrOk(
            GDI::InvokeScriptStringAnalyse(
                dc.Dc(), L"CBNT", 4, 16, -1, kSsaGlyphsFallback, 0, nullptr, nullptr, nullptr, nullptr, nullptr, ssa.Slot()),
            "ScriptStringAnalyse[live_cbnt]");
        ASSERT_NE(ssa.Get(), nullptr);

        const auto rPSize = GDI::InvokeScriptString_pSize(ssa.Get());
        ExpectPtrNonNull(rPSize, "ScriptString_pSize[live]");
        if (rPSize.has_value() && *rPSize != nullptr)
        {
            SIZE measured{};
            std::memcpy(&measured, *rPSize, sizeof(measured));
            EXPECT_GT(measured.cx, 0);
            EXPECT_GT(measured.cy, 0);
        }
        ExpectPtrNull(GDI::InvokeScriptString_pSize(nullptr), "ScriptString_pSize[null]");

        const auto rPOut = GDI::InvokeScriptString_pcOutChars(ssa.Get());
        ExpectPtrNonNull(rPOut, "ScriptString_pcOutChars[live]");
        if (rPOut.has_value() && *rPOut != nullptr)
        {
            EXPECT_EQ(**rPOut, 4);
        }
        ExpectPtrNull(GDI::InvokeScriptString_pcOutChars(nullptr), "ScriptString_pcOutChars[null]");

        ExpectHrErr(
            GDI::InvokeScriptStringAnalyse(
                nullptr, nullptr, 0, 0, -1, 0U, 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
            "ScriptStringAnalyse[null]");

        // ScriptGetCMap & ScriptShape (live ScopedScriptCache -> ScriptFreeCache RAII) + OpenType single-glyph boundaries
        ScopedScriptCache sc;
        std::array<std::uint16_t, 16> glyphs{};
        std::array<std::uint16_t, 16> logClust{};
        std::array<std::uint16_t, 16> visAttrs{};
        std::uint32_t saZero = 0U;
        std::int32_t cGlyphs = 0;

        ExpectHrOk(GDI::InvokeScriptGetCMap(dc.Dc(), sc.Slot(), L"CBNT", 4, 0U, glyphs.data()), "ScriptGetCMap[live]");
        ExpectHrErr(GDI::InvokeScriptGetCMap(nullptr, nullptr, nullptr, 0, 0U, nullptr), "ScriptGetCMap[null]");

        ExpectHrOk(
            GDI::InvokeScriptShape(dc.Dc(), sc.Slot(), L"CBNT", 4, 16, &saZero, glyphs.data(), logClust.data(), visAttrs.data(), &cGlyphs),
            "ScriptShape[live]");
        EXPECT_GT(cGlyphs, 0);
        ExpectHrErr(
            GDI::InvokeScriptShape(nullptr, nullptr, nullptr, 0, 0, nullptr, nullptr, nullptr, nullptr, nullptr),
            "ScriptShape[null]");

        ScopedScriptCache emptySc;
        std::array<std::uint16_t, 8> altGlyphs{};
        std::int32_t cAlts = 0;
        ExpectHrErr(
            GDI::InvokeScriptGetFontAlternateGlyphs(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0U, 0, nullptr, nullptr),
            "ScriptGetFontAlternateGlyphs[null]");
        ExpectHrErr(
            GDI::InvokeScriptGetFontAlternateGlyphs(kInvalidDc, emptySc.Slot(), &saZero, 0U, 0U, 0U, 0U, 8, altGlyphs.data(), &cAlts),
            "ScriptGetFontAlternateGlyphs[invalid]");

        std::int32_t outAdv = 0;
        std::uint64_t outGoff = 0ULL;
        ExpectHrErr(
            GDI::InvokeScriptPositionSingleGlyph(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0, 0U, 0, 0ULL, nullptr, nullptr),
            "ScriptPositionSingleGlyph[null]");
        ExpectHrErr(
            GDI::InvokeScriptPositionSingleGlyph(kInvalidDc, emptySc.Slot(), &saZero, 0U, 0U, 0U, 0, 0U, 0, 0ULL, &outAdv, &outGoff),
            "ScriptPositionSingleGlyph[invalid]");

        std::uint16_t outSub = 0U;
        ExpectHrErr(
            GDI::InvokeScriptSubstituteSingleGlyph(nullptr, nullptr, nullptr, 0U, 0U, 0U, 0, 0U, nullptr),
            "ScriptSubstituteSingleGlyph[null]");
        ExpectHrErr(
            GDI::InvokeScriptSubstituteSingleGlyph(kInvalidDc, emptySc.Slot(), &saZero, 0U, 0U, 0U, 0, 0U, &outSub),
            "ScriptSubstituteSingleGlyph[invalid]");

        ExpectHrErr(GDI::InvokeUspAllocCache(0U, nullptr), "UspAllocCache[null]");
        ExpectHrErr(GDI::InvokeUspAllocTemp(0U, nullptr), "UspAllocTemp[null]");
    }
}
