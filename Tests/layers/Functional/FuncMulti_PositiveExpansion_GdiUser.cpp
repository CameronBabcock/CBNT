/// @file FuncMulti_PositiveExpansion_GdiUser.cpp
/// @brief Deep RAII positive + negative + sizing + flags + optional-param + A/W parity
///        functional tests promoting unprivileged user-mode exports across
///        gdi32full.dll and user32.dll (100% private memory DC / DIB / region /
///        custom window class / HWND_MESSAGE / HMENU; zero GDI/USER handle leaks).
/// @note Zero reinterpret_cast, zero const_cast, zero bare non-void .has_value(),
///       100% Session-0 / Session-1 / UTC / Full-Page-Heap / x64 + Win32 safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Layers/Gdi32FullExports.h"
#include "Layers/User32Exports.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
namespace G32 = CbNt::Layers::Gdi32Full;
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

template <typename T, typename ErrT>
inline void ExpectValGt(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GT(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

template <typename T, typename ErrT>
inline void ExpectValGe(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GE(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}


struct ScopedDc final
{
    HDC h{ nullptr };
    explicit ScopedDc(HDC v = nullptr) noexcept : h(v) {}
    ScopedDc(const ScopedDc&) = delete;
    ScopedDc& operator=(const ScopedDc&) = delete;
    ~ScopedDc() noexcept
    {
        if (h != nullptr)
        {
            ::DeleteDC(h);
        }
    }
};

struct ScopedGdiObj final
{
    HGDIOBJ h{ nullptr };
    explicit ScopedGdiObj(HGDIOBJ v = nullptr) noexcept : h(v) {}
    ScopedGdiObj(const ScopedGdiObj&) = delete;
    ScopedGdiObj& operator=(const ScopedGdiObj&) = delete;
    ~ScopedGdiObj() noexcept
    {
        if (h != nullptr)
        {
            ::DeleteObject(h);
        }
    }
};

struct ScopedHwnd final
{
    HWND h{ nullptr };
    explicit ScopedHwnd(HWND v = nullptr) noexcept : h(v) {}
    ScopedHwnd(const ScopedHwnd&) = delete;
    ScopedHwnd& operator=(const ScopedHwnd&) = delete;
    ~ScopedHwnd() noexcept
    {
        if (h != nullptr)
        {
            ::DestroyWindow(h);
        }
    }
};

struct ScopedMenu final
{
    HMENU h{ nullptr };
    explicit ScopedMenu(HMENU v = nullptr) noexcept : h(v) {}
    ScopedMenu(const ScopedMenu&) = delete;
    ScopedMenu& operator=(const ScopedMenu&) = delete;
    ~ScopedMenu() noexcept
    {
        if (h != nullptr)
        {
            ::DestroyMenu(h);
        }
    }
};

TEST(Func_PositiveExpansion_GdiUser, Gdi32FullTextGlyphMetricsPathRegionAndClip)
{
    // 1. Private memory DC + 8bpp DIB section (for DIBColorTable) + TrueType font (Arial / Segoe UI fallback)
    ScopedDc memDc(::CreateCompatibleDC(nullptr));
    ASSERT_NE(memDc.h, nullptr);

    struct LocalBmi8
    {
        BITMAPINFOHEADER hdr{};
        RGBQUAD colors[4]{};
    };
    LocalBmi8 bmi8{};
    bmi8.hdr.biSize = sizeof(BITMAPINFOHEADER);
    bmi8.hdr.biWidth = 16;
    bmi8.hdr.biHeight = -16;
    bmi8.hdr.biPlanes = 1;
    bmi8.hdr.biBitCount = 8;
    bmi8.hdr.biCompression = BI_RGB;
    bmi8.hdr.biClrUsed = 4;
    bmi8.colors[0] = { 0, 0, 0, 0 };
    bmi8.colors[1] = { 255, 0, 0, 0 };
    bmi8.colors[2] = { 0, 255, 0, 0 };
    bmi8.colors[3] = { 0, 0, 255, 0 };
    void* dibBits = nullptr;
    ScopedGdiObj dib(::CreateDIBSection(memDc.h, std::bit_cast<const BITMAPINFO*>(&bmi8), DIB_RGB_COLORS, &dibBits, nullptr, 0U));
    ASSERT_NE(dib.h, nullptr);
    HGDIOBJ oldBmp = ::SelectObject(memDc.h, dib.h);

    LOGFONTW lf{};
    lf.lfHeight = -16;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    ::wcscpy_s(lf.lfFaceName, L"Segoe UI");
    ScopedGdiObj font(::CreateFontIndirectW(&lf));
    ASSERT_NE(font.h, nullptr);
    HGDIOBJ oldFont = ::SelectObject(memDc.h, font.h);

    // Text charset, extents, glyph indices, glyph outlines, kerning pairs, font unicode ranges, ABC/widths
    ExpectValGe(G32::InvokeGetTextCharset(memDc.h), 0ULL, "G32::GetTextCharset[valid]");
    ExpectValEq(G32::InvokeGetTextCharset(nullptr), static_cast<std::uint64_t>(DEFAULT_CHARSET), "G32::GetTextCharset[null]");

    FONTSIGNATURE fsig{};
    ExpectValNe(G32::InvokeGetTextCharsetInfo(memDc.h, &fsig, 0U), static_cast<std::uint64_t>(DEFAULT_CHARSET), "G32::GetTextCharsetInfo[valid]");
    ExpectValEq(G32::InvokeGetTextCharsetInfo(nullptr, nullptr, 0U), static_cast<std::uint64_t>(DEFAULT_CHARSET), "G32::GetTextCharsetInfo[null]");

    std::int32_t nFit = 0;
    std::array<std::int32_t, 8U> dxArr{};
    SIZE textSz{};
    ExpectBoolTrue(G32::InvokeGetTextExtentExPointA(memDc.h, "CBNT", 4, 500, &nFit, dxArr.data(), &textSz),
        "G32::GetTextExtentExPointA[valid]");
    EXPECT_EQ(nFit, 4);
    EXPECT_GT(textSz.cx, 0);
    ExpectBoolFalse(G32::InvokeGetTextExtentExPointA(nullptr, "CBNT", 4, 500, &nFit, dxArr.data(), &textSz),
        "G32::GetTextExtentExPointA[null]");

    std::array<std::uint16_t, 4U> glyphIdx{};
    ExpectValEq(G32::InvokeGetGlyphIndicesA(memDc.h, "ABCD", 4, glyphIdx.data(), 0U), 4ULL, "G32::GetGlyphIndicesA[valid]");
    ExpectValEq(G32::InvokeGetGlyphIndicesA(nullptr, "ABCD", 4, glyphIdx.data(), 0U), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphIndicesA[null]");
    ExpectValEq(G32::InvokeGetGlyphIndicesW(memDc.h, L"ABCD", 4, glyphIdx.data(), 0U), 4ULL, "G32::GetGlyphIndicesW[valid]");
    ExpectValEq(G32::InvokeGetGlyphIndicesW(nullptr, L"ABCD", 4, glyphIdx.data(), 0U), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphIndicesW[null]");

    SIZE glyphSz{};
    ExpectBoolTrue(G32::InvokeGetTextExtentPointI(memDc.h, glyphIdx.data(), 4, &glyphSz), "G32::GetTextExtentPointI[valid]");
    EXPECT_GT(glyphSz.cx, 0);
    ExpectBoolFalse(G32::InvokeGetTextExtentPointI(nullptr, glyphIdx.data(), 4, &glyphSz), "G32::GetTextExtentPointI[null]");

    ExpectBoolTrue(G32::InvokeGetTextExtentExPointI(memDc.h, glyphIdx.data(), 4, 500, &nFit, dxArr.data(), &glyphSz),
        "G32::GetTextExtentExPointI[valid]");
    ExpectBoolFalse(G32::InvokeGetTextExtentExPointI(nullptr, glyphIdx.data(), 4, 500, &nFit, dxArr.data(), &glyphSz),
        "G32::GetTextExtentExPointI[null]");

    ExpectValNe(G32::InvokeGetFontLanguageInfo(memDc.h), static_cast<std::uint64_t>(GCP_ERROR), "G32::GetFontLanguageInfo[valid]");
    ExpectValEq(G32::InvokeGetFontLanguageInfo(nullptr), static_cast<std::uint64_t>(GCP_ERROR), "G32::GetFontLanguageInfo[null]");

    const auto rGurSz = G32::InvokeGetFontUnicodeRanges(memDc.h, nullptr);
    ExpectValGt(rGurSz, 0ULL, "G32::GetFontUnicodeRanges[size]");
    std::vector<std::uint8_t> gurBuf(*rGurSz);
    ExpectValGt(G32::InvokeGetFontUnicodeRanges(memDc.h, std::bit_cast<GLYPHSET*>(gurBuf.data())), 0ULL, "G32::GetFontUnicodeRanges[fill]");
    ExpectValEq(G32::InvokeGetFontUnicodeRanges(nullptr, nullptr), 0ULL, "G32::GetFontUnicodeRanges[null]");

    GLYPHMETRICS gm{};
    MAT2 matIdent{};
    matIdent.eM11.value = 1;
    matIdent.eM22.value = 1;
    ExpectValNe(G32::InvokeGetGlyphOutlineA(memDc.h, 'A', GGO_METRICS, &gm, 0U, nullptr, &matIdent), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphOutlineA[metrics]");
    ExpectValEq(G32::InvokeGetGlyphOutlineA(nullptr, 'A', GGO_METRICS, &gm, 0U, nullptr, &matIdent), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphOutlineA[null]");
    ExpectValNe(G32::InvokeGetGlyphOutlineW(memDc.h, L'A', GGO_METRICS, &gm, 0U, nullptr, &matIdent), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphOutlineW[metrics]");
    ExpectValEq(G32::InvokeGetGlyphOutlineW(nullptr, L'A', GGO_METRICS, &gm, 0U, nullptr, &matIdent), static_cast<std::uint64_t>(GDI_ERROR), "G32::GetGlyphOutlineW[null]");

    const auto rKpA = G32::InvokeGetKerningPairsA(memDc.h, 0U, nullptr);
    ASSERT_TRUE(rKpA.has_value());
    EXPECT_LT(*rKpA, 1000000U);
    ExpectValEq(G32::InvokeGetKerningPairsA(nullptr, 0U, nullptr), 0ULL, "G32::GetKerningPairsA[null]");
    const auto rKpW = G32::InvokeGetKerningPairsW(memDc.h, 0U, nullptr);
    ASSERT_TRUE(rKpW.has_value());
    EXPECT_LT(*rKpW, 1000000U);
    ExpectValEq(G32::InvokeGetKerningPairsW(nullptr, 0U, nullptr), 0ULL, "G32::GetKerningPairsW[null]");

    const auto rOtmSz = G32::InvokeGetOutlineTextMetricsA(memDc.h, 0U, nullptr);
    ExpectValGt(rOtmSz, 0ULL, "G32::GetOutlineTextMetricsA[size]");
    std::vector<std::uint8_t> otmBuf(*rOtmSz);
    ExpectValGt(G32::InvokeGetOutlineTextMetricsA(memDc.h, *rOtmSz, otmBuf.data()), 0ULL, "G32::GetOutlineTextMetricsA[fill]");
    ExpectValEq(G32::InvokeGetOutlineTextMetricsA(nullptr, 0U, nullptr), 0ULL, "G32::GetOutlineTextMetricsA[null]");

    RASTERIZER_STATUS rstat{};
    ExpectBoolTrue(G32::InvokeGetRasterizerCaps(&rstat, sizeof(rstat)), "G32::GetRasterizerCaps[valid]");
    EXPECT_EQ(rstat.nSize, static_cast<short>(sizeof(rstat)));
    ExpectBoolFalse(G32::InvokeGetRasterizerCaps(nullptr, 0U), "G32::GetRasterizerCaps[null]");

    std::array<ABC, 4U> abcArr{};
    ExpectBoolTrue(G32::InvokeGetCharABCWidthsI(memDc.h, 0U, 4U, glyphIdx.data(), abcArr.data()), "G32::GetCharABCWidthsI[valid]");
    ExpectBoolFalse(G32::InvokeGetCharABCWidthsI(nullptr, 0U, 4U, glyphIdx.data(), abcArr.data()), "G32::GetCharABCWidthsI[null]");
    std::array<ABCFLOAT, 4U> abcfArr{};
    ExpectBoolTrue(G32::InvokeGetCharABCWidthsFloatI(memDc.h, 0U, 4U, glyphIdx.data(), abcfArr.data()), "G32::GetCharABCWidthsFloatI[valid]");
    ExpectBoolFalse(G32::InvokeGetCharABCWidthsFloatI(nullptr, 0U, 4U, glyphIdx.data(), abcfArr.data()), "G32::GetCharABCWidthsFloatI[null]");
    std::array<std::int32_t, 4U> widthArr{};
    ExpectBoolTrue(G32::InvokeGetCharWidthI(memDc.h, 0U, 4U, glyphIdx.data(), widthArr.data()), "G32::GetCharWidthI[valid]");
    ExpectBoolFalse(G32::InvokeGetCharWidthI(nullptr, 0U, 4U, glyphIdx.data(), widthArr.data()), "G32::GetCharWidthI[null]");

    // DC state, DIB color table, palette, pixel format, CancelDC, FixBrushOrgEx, Eng* UTF conversions
    float miterLim = 0.0F;
    ExpectBoolTrue(G32::InvokeGetMiterLimit(memDc.h, &miterLim), "G32::GetMiterLimit[valid]");
    EXPECT_GT(miterLim, 0.0F);
    ExpectBoolFalse(G32::InvokeGetMiterLimit(nullptr, &miterLim), "G32::GetMiterLimit[null]");

    ExpectValEq(G32::InvokeGetRelAbs(memDc.h, 0U), 1ULL, "G32::GetRelAbs[valid]");
    ExpectValEq(G32::InvokeGetRelAbs(nullptr, 0U), 0ULL, "G32::GetRelAbs[null]");

    ScopedGdiObj metaRgn(::CreateRectRgn(0, 0, 1, 1));
    ExpectValGe(G32::InvokeGetMetaRgn(memDc.h, static_cast<HRGN>(metaRgn.h)), 0ULL, "G32::GetMetaRgn[valid]");
    EXPECT_EQ(G32::InvokeGetMetaRgn(nullptr, static_cast<HRGN>(metaRgn.h)).value(), -1);

    ExpectValEq(G32::InvokeGetPixelFormat(memDc.h), 0ULL, "G32::GetPixelFormat[memdc]");
    ExpectValEq(G32::InvokeGetPixelFormat(nullptr), 0ULL, "G32::GetPixelFormat[null]");
    PIXELFORMATDESCRIPTOR pfd{};
    const auto rPfd = G32::InvokeGdiDescribePixelFormat(memDc.h, 1, sizeof(pfd), &pfd);
    ASSERT_TRUE(rPfd.has_value());
    EXPECT_GE(*rPfd, 0);
    ExpectValEq(G32::InvokeGdiDescribePixelFormat(nullptr, 1, sizeof(pfd), &pfd), 0ULL, "G32::GdiDescribePixelFormat[null]");

    std::array<RGBQUAD, 4U> gotColors{};
    ExpectValEq(G32::InvokeGetDIBColorTable(memDc.h, 0U, 4U, gotColors.data()), 4ULL, "G32::GetDIBColorTable[4]");
    EXPECT_EQ(gotColors[1].rgbBlue, 255U);
    ExpectValEq(G32::InvokeGetDIBColorTable(nullptr, 0U, 4U, gotColors.data()), 0ULL, "G32::GetDIBColorTable[null]");

    ExpectValGe(G32::InvokeGetSystemPaletteEntries(memDc.h, 0U, 0U, nullptr), 0ULL, "G32::GetSystemPaletteEntries[valid]");
    ExpectValEq(G32::InvokeGetSystemPaletteEntries(nullptr, 0U, 0U, nullptr), 0ULL, "G32::GetSystemPaletteEntries[null]");
    ExpectValGe(G32::InvokeGetSystemPaletteUse(memDc.h), 0ULL, "G32::GetSystemPaletteUse[valid]");
    ExpectValEq(G32::InvokeGetSystemPaletteUse(nullptr), static_cast<std::uint64_t>(SYSPAL_ERROR), "G32::GetSystemPaletteUse[null]");

    struct LocalLogPal2
    {
        WORD palVersion{ 0x0300U };
        WORD palNumEntries{ 2U };
        PALETTEENTRY entries[2]{ { 10, 20, 30, PC_RESERVED }, { 40, 50, 60, PC_RESERVED } };
    };
    LocalLogPal2 lp2{};
    ScopedGdiObj animPal(::CreatePalette(std::bit_cast<const LOGPALETTE*>(&lp2)));
    ASSERT_NE(animPal.h, nullptr);
    PALETTEENTRY newEnt{ 70, 80, 90, PC_RESERVED };
    ExpectBoolTrue(G32::InvokeAnimatePalette(static_cast<HPALETTE>(animPal.h), 0U, 1U, &newEnt), "G32::AnimatePalette[valid]");
    ExpectBoolFalse(G32::InvokeAnimatePalette(nullptr, 0U, 1U, &newEnt), "G32::AnimatePalette[null]");

    ExpectBoolTrue(G32::InvokeCancelDC(memDc.h), "G32::CancelDC[valid]");
    ExpectBoolFalse(G32::InvokeCancelDC(nullptr), "G32::CancelDC[null]");
    POINT oldOrg{};
    ExpectValGe(G32::InvokeFixBrushOrgEx(memDc.h, 0, 0, &oldOrg), 0ULL, "G32::FixBrushOrgEx[valid]");
    ExpectValEq(G32::InvokeFixBrushOrgEx(nullptr, 0, 0, nullptr), 0ULL, "G32::FixBrushOrgEx[null]");

    char mbSrc[] = "CBNT";
    wchar_t wcDst[16]{};
    ExpectValGt(G32::InvokeEngMultiByteToWideChar(CP_UTF8, wcDst, sizeof(wcDst), mbSrc, 4), 0ULL, "G32::EngMultiByteToWideChar[valid]");
    EXPECT_EQ(std::wcsncmp(wcDst, L"CBNT", 4U), 0);
    ExpectValEq(G32::InvokeEngMultiByteToWideChar(0xFFFFU, wcDst, sizeof(wcDst), mbSrc, 4), 0ULL, "G32::EngMultiByteToWideChar[bad_cp]");
    char mbDst[16]{};
    ExpectValGt(G32::InvokeEngWideCharToMultiByte(CP_UTF8, wcDst, 8, mbDst, sizeof(mbDst)), 0ULL, "G32::EngWideCharToMultiByte[valid]");
    EXPECT_EQ(std::strncmp(mbDst, "CBNT", 4U), 0);
    ExpectValEq(G32::InvokeEngWideCharToMultiByte(0xFFFFU, wcDst, 8, mbDst, sizeof(mbDst)), 0ULL, "G32::EngWideCharToMultiByte[bad_cp]");

    // 2. Direct NtGdi* path / region / clip / drawing wrappers in gdi32full.dll
    ExpectValGt(G32::InvokeNtGdiSaveDC(memDc.h), 0ULL, "G32::NtGdiSaveDC[valid]");
    ExpectValEq(G32::InvokeNtGdiSaveDC(nullptr), 0ULL, "G32::NtGdiSaveDC[null]");

    ExpectBoolTrue(G32::InvokeNtGdiBeginPath(memDc.h), "G32::NtGdiBeginPath[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiBeginPath(nullptr), "G32::NtGdiBeginPath[null]");
    POINT prevPt{};
    ExpectValNe(G32::InvokeNtGdiMoveTo(memDc.h, 1, 1, &prevPt), 0ULL, "G32::NtGdiMoveTo[valid]");
    ExpectValEq(G32::InvokeNtGdiMoveTo(nullptr, 1, 1, nullptr), 0ULL, "G32::NtGdiMoveTo[null]");
    ExpectBoolTrue(G32::InvokeNtGdiRectangle(memDc.h, 1, 1, 8, 8), "G32::NtGdiRectangle[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiRectangle(nullptr, 1, 1, 8, 8), "G32::NtGdiRectangle[null]");
    ExpectBoolTrue(G32::InvokeNtGdiCloseFigure(memDc.h), "G32::NtGdiCloseFigure[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiCloseFigure(nullptr), "G32::NtGdiCloseFigure[null]");
    ExpectBoolTrue(G32::InvokeNtGdiEndPath(memDc.h), "G32::NtGdiEndPath[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiEndPath(nullptr), "G32::NtGdiEndPath[null]");

    const auto rPathRgn = G32::InvokeNtGdiPathToRegion(memDc.h);
    ExpectPtrNonNull(rPathRgn, "G32::NtGdiPathToRegion[valid]");
    ScopedGdiObj pathRgn(*rPathRgn);
    ExpectPtrNull(G32::InvokeNtGdiPathToRegion(nullptr), "G32::NtGdiPathToRegion[null]");

    // Rebuild path for FillPath
    ASSERT_NE(::BeginPath(memDc.h), 0);
    ASSERT_NE(::Rectangle(memDc.h, 2, 2, 6, 6), 0);
    ASSERT_NE(::EndPath(memDc.h), 0);
    ExpectBoolTrue(G32::InvokeNtGdiFillPath(memDc.h), "G32::NtGdiFillPath[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiFillPath(nullptr), "G32::NtGdiFillPath[null]");

    ScopedGdiObj r1(::CreateRectRgn(0, 0, 10, 10));
    ScopedGdiObj r2(::CreateRectRgn(5, 5, 15, 15));
    ScopedGdiObj rDst(::CreateRectRgn(0, 0, 1, 1));
    ExpectValEq(G32::InvokeNtGdiCombineRgn(static_cast<HRGN>(rDst.h), static_cast<HRGN>(r1.h), static_cast<HRGN>(r2.h), RGN_AND),
        static_cast<std::uint64_t>(SIMPLEREGION), "G32::NtGdiCombineRgn[and]");
    ExpectValEq(G32::InvokeNtGdiCombineRgn(nullptr, static_cast<HRGN>(r1.h), static_cast<HRGN>(r2.h), RGN_AND),
        static_cast<std::uint64_t>(ERROR), "G32::NtGdiCombineRgn[null]");
    ExpectBoolTrue(G32::InvokeNtGdiEqualRgn(static_cast<HRGN>(r1.h), static_cast<HRGN>(r1.h)), "G32::NtGdiEqualRgn[same]");
    ExpectBoolFalse(G32::InvokeNtGdiEqualRgn(static_cast<HRGN>(r1.h), static_cast<HRGN>(r2.h)), "G32::NtGdiEqualRgn[diff]");
    ExpectValEq(G32::InvokeNtGdiOffsetRgn(static_cast<HRGN>(rDst.h), 2, 3), static_cast<std::uint64_t>(SIMPLEREGION), "G32::NtGdiOffsetRgn[valid]");
    ExpectValEq(G32::InvokeNtGdiOffsetRgn(nullptr, 2, 3), static_cast<std::uint64_t>(ERROR), "G32::NtGdiOffsetRgn[null]");
    ExpectBoolTrue(G32::InvokeNtGdiPtInRegion(static_cast<HRGN>(r1.h), 5, 5), "G32::NtGdiPtInRegion[inside]");
    ExpectBoolFalse(G32::InvokeNtGdiPtInRegion(static_cast<HRGN>(r1.h), 99, 99), "G32::NtGdiPtInRegion[outside]");
    RECT probeRect{ 2, 2, 6, 6 };
    RECT outRect{ 50, 50, 60, 60 };
    ExpectBoolTrue(G32::InvokeNtGdiRectInRegion(static_cast<HRGN>(r1.h), &probeRect), "G32::NtGdiRectInRegion[inside]");
    ExpectBoolFalse(G32::InvokeNtGdiRectInRegion(static_cast<HRGN>(r1.h), &outRect), "G32::NtGdiRectInRegion[outside]");

    RECT rbox{};
    ExpectValEq(G32::InvokeNtGdiGetRgnBox(static_cast<HRGN>(r1.h), &rbox), static_cast<std::uint64_t>(SIMPLEREGION), "G32::NtGdiGetRgnBox[valid]");
    EXPECT_EQ(rbox.right, 10);
    ExpectValEq(G32::InvokeNtGdiGetRgnBox(nullptr, &rbox), static_cast<std::uint64_t>(ERROR), "G32::NtGdiGetRgnBox[null]");
    const auto rRdSz = G32::InvokeNtGdiGetRegionData(static_cast<HRGN>(r1.h), 0U, nullptr);
    ExpectValGt(rRdSz, 0ULL, "G32::NtGdiGetRegionData[size]");
    std::vector<std::uint8_t> rdBuf(*rRdSz);
    ExpectValEq(G32::InvokeNtGdiGetRegionData(static_cast<HRGN>(r1.h), *rRdSz, rdBuf.data()), static_cast<std::uint64_t>(*rRdSz), "G32::NtGdiGetRegionData[fill]");

    ExpectValGt(G32::InvokeNtGdiGetDeviceCaps(memDc.h, LOGPIXELSX), 0ULL, "G32::NtGdiGetDeviceCaps[dpi]");
    ExpectValEq(G32::InvokeNtGdiGetDeviceCaps(nullptr, LOGPIXELSX), 0ULL, "G32::NtGdiGetDeviceCaps[null]");
    ExpectValNe(G32::InvokeNtGdiGetDCObject(memDc.h, 0x000A0000U /*LO_FONT_TYPE*/), 0ULL, "G32::NtGdiGetDCObject[font]");
    ExpectValEq(G32::InvokeNtGdiGetDCObject(nullptr, 0x000A0000U), 0ULL, "G32::NtGdiGetDCObject[null]");
    ExpectValNe(G32::InvokeNtGdiGetNearestColor(memDc.h, RGB(0, 255, 0)), static_cast<std::uint64_t>(CLR_INVALID), "G32::NtGdiGetNearestColor[valid]");
    ExpectValEq(G32::InvokeNtGdiGetNearestColor(nullptr, RGB(0, 255, 0)), static_cast<std::uint64_t>(CLR_INVALID), "G32::NtGdiGetNearestColor[null]");
    ExpectValNe(G32::InvokeNtGdiGetTextCharsetInfo(memDc.h, &fsig, 0U), static_cast<std::uint64_t>(DEFAULT_CHARSET), "G32::NtGdiGetTextCharsetInfo[valid]");
    ExpectValEq(G32::InvokeNtGdiGetTextCharsetInfo(nullptr, nullptr, 0U), static_cast<std::uint64_t>(DEFAULT_CHARSET), "G32::NtGdiGetTextCharsetInfo[null]");
    float ntMiter = 0.0F;
    ExpectBoolTrue(G32::InvokeNtGdiGetMiterLimit(memDc.h, &ntMiter), "G32::NtGdiGetMiterLimit[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiGetMiterLimit(nullptr, &ntMiter), "G32::NtGdiGetMiterLimit[null]");

    ExpectBoolTrue(G32::InvokeNtGdiPatBlt(memDc.h, 0U, 0U, 8U, 8, BLACKNESS), "G32::NtGdiPatBlt[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiPatBlt(nullptr, 0U, 0U, 8U, 8, BLACKNESS), "G32::NtGdiPatBlt[null]");
    ExpectValNe(G32::InvokeNtGdiIntersectClipRect(memDc.h, 0U, 0U, 12U, 12), static_cast<std::uint64_t>(ERROR), "G32::NtGdiIntersectClipRect[valid]");
    ExpectValEq(G32::InvokeNtGdiIntersectClipRect(nullptr, 0U, 0U, 12U, 12), static_cast<std::uint64_t>(ERROR), "G32::NtGdiIntersectClipRect[null]");
    ExpectValNe(G32::InvokeNtGdiExcludeClipRect(memDc.h, 0, 0, 2, 2), static_cast<std::uint64_t>(ERROR), "G32::NtGdiExcludeClipRect[valid]");
    ExpectValEq(G32::InvokeNtGdiExcludeClipRect(nullptr, 0, 0, 2, 2), static_cast<std::uint64_t>(ERROR), "G32::NtGdiExcludeClipRect[null]");
    ExpectValNe(G32::InvokeNtGdiExtSelectClipRgn(memDc.h, static_cast<HRGN>(r1.h), RGN_COPY), static_cast<std::uint64_t>(ERROR), "G32::NtGdiExtSelectClipRgn[valid]");
    ExpectValEq(G32::InvokeNtGdiExtSelectClipRgn(nullptr, static_cast<HRGN>(r1.h), RGN_COPY), static_cast<std::uint64_t>(ERROR), "G32::NtGdiExtSelectClipRgn[null]");
    RECT clipBox{};
    ExpectValNe(G32::InvokeNtGdiGetAppClipBox(memDc.h, &clipBox), static_cast<std::uint64_t>(ERROR), "G32::NtGdiGetAppClipBox[valid]");
    ExpectValEq(G32::InvokeNtGdiGetAppClipBox(nullptr, &clipBox), static_cast<std::uint64_t>(ERROR), "G32::NtGdiGetAppClipBox[null]");
    ExpectBoolTrue(G32::InvokeNtGdiCancelDC(memDc.h), "G32::NtGdiCancelDC[valid]");
    ExpectBoolFalse(G32::InvokeNtGdiCancelDC(nullptr), "G32::NtGdiCancelDC[null]");
    ExpectBoolTrue(G32::InvokeNtGdiPtVisible(memDc.h, 4, 4), "G32::NtGdiPtVisible[in]");
    ExpectBoolFalse(G32::InvokeNtGdiPtVisible(memDc.h, 99, 99), "G32::NtGdiPtVisible[out]");
    ExpectBoolTrue(G32::InvokeNtGdiRectVisible(memDc.h, &probeRect), "G32::NtGdiRectVisible[in]");
    ExpectBoolFalse(G32::InvokeNtGdiRectVisible(memDc.h, &outRect), "G32::NtGdiRectVisible[out]");

    ::RestoreDC(memDc.h, -1);
    ::SelectObject(memDc.h, oldFont);
    ::SelectObject(memDc.h, oldBmp);
}

TEST(Func_PositiveExpansion_GdiUser, User32PrivateWindowClassMenuKeyboardAndDpi)
{
    struct QueueDrainGuard
    {
        ~QueueDrainGuard() noexcept
        {
            MSG m{};
            while (::PeekMessageW(&m, nullptr, 0U, 0U, PM_REMOVE) != 0) {}
        }
    } drainQueue;

    // 1. Register a 100% private window class with extra class & window bytes so mutating longs/words affects nothing else!
    const std::wstring clsName = L"CBNT_PosExp_PrivateCls_" + std::to_wstring(::GetCurrentProcessId());
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ::DefWindowProcW;
    wc.hInstance = ::GetModuleHandleW(nullptr);
    wc.lpszClassName = clsName.c_str();
    wc.cbClsExtra = 16;
    wc.cbWndExtra = 16;
    const ATOM clsAtom = ::RegisterClassExW(&wc);
    ASSERT_NE(clsAtom, 0U);
    struct UnregGuard
    {
        const wchar_t* name;
        HINSTANCE inst;
        ~UnregGuard() noexcept { ::UnregisterClassW(name, inst); }
    } unreg{ clsName.c_str(), wc.hInstance };

    ScopedHwnd wnd(::CreateWindowExW(0U, clsName.c_str(), L"CBNT_PrivateTitle", WS_OVERLAPPEDWINDOW | WS_VSCROLL | WS_HSCROLL, 10, 20, 120, 80, nullptr, nullptr, wc.hInstance, nullptr));
    ASSERT_NE(wnd.h, nullptr);
    ScopedHwnd child(::CreateWindowExW(0U, clsName.c_str(), L"CBNT_Child", WS_CHILD, 0, 0, 40, 30, wnd.h, nullptr, wc.hInstance, nullptr));
    ASSERT_NE(child.h, nullptr);

    // Window queries & mutators
    WINDOWINFO wi{};
    wi.cbSize = sizeof(wi);
    ExpectBoolTrue(U32::InvokeGetWindowInfo(wnd.h, &wi), "U32::GetWindowInfo[valid]");
    ExpectBoolFalse(U32::InvokeGetWindowInfo(nullptr, &wi), "U32::GetWindowInfo[null]");

    ExpectValEq(U32::InvokeSetWindowLongA(wnd.h, 0, 0x13572468), 0ULL, "U32::SetWindowLongA[extra0]");
    ExpectValEq(U32::InvokeGetWindowLongA(wnd.h, 0), 0x13572468ULL, "U32::GetWindowLongA[extra0]");
    ExpectValEq(U32::InvokeGetWindowLongA(nullptr, 0), 0ULL, "U32::GetWindowLongA[null]");
    ExpectValEq(U32::InvokeSetWindowLongA(nullptr, 0, 1), 0ULL, "U32::SetWindowLongA[null]");

    if constexpr (sizeof(void*) == 8U)
    {
        ExpectValEq(U32::InvokeSetWindowLongPtrA(wnd.h, 8, static_cast<std::intptr_t>(0x112233445566LL)), 0ULL, "U32::SetWindowLongPtrA[extra8]");
        ExpectValEq(U32::InvokeGetWindowLongPtrA(wnd.h, 8), 0x112233445566ULL, "U32::GetWindowLongPtrA[extra8]");
        ExpectValEq(U32::InvokeGetWindowLongPtrA(nullptr, 8), 0ULL, "U32::GetWindowLongPtrA[null]");
        ExpectValEq(U32::InvokeSetWindowLongPtrA(nullptr, 8, 1), 0ULL, "U32::SetWindowLongPtrA[null]");
    }

    ExpectValEq(U32::InvokeSetWindowWord(wnd.h, 4, 0xBEEFU), 0ULL, "U32::SetWindowWord[extra4]");
    ExpectValEq(U32::InvokeGetWindowWord(wnd.h, 4), 0xBEEFULL, "U32::GetWindowWord[extra4]");
    ExpectValEq(U32::InvokeGetWindowWord(nullptr, 4), 0ULL, "U32::GetWindowWord[null]");
    ExpectValEq(U32::InvokeSetWindowWord(nullptr, 4, 1U), 0ULL, "U32::SetWindowWord[null]");

    ExpectValEq(U32::InvokeSetClassLongA(wnd.h, 0, 0x22446688), 0ULL, "U32::SetClassLongA[extra0]");
    ExpectValEq(U32::InvokeSetClassLongW(wnd.h, 0, 0x33557799), 0x22446688ULL, "U32::SetClassLongW[extra0]");
    ExpectValEq(U32::InvokeSetClassLongA(nullptr, 0, 0), 0ULL, "U32::SetClassLongA[null]");
    ExpectValEq(U32::InvokeSetClassLongW(nullptr, 0, 0), 0ULL, "U32::SetClassLongW[null]");
    ExpectValEq(U32::InvokeSetClassWord(wnd.h, 4, 0xCAFEU), 0ULL, "U32::SetClassWord[extra4]");
    ExpectValEq(U32::InvokeSetClassWord(nullptr, 4, 0U), 0ULL, "U32::SetClassWord[null]");

    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    ExpectBoolTrue(U32::InvokeGetWindowPlacement(wnd.h, &wp), "U32::GetWindowPlacement[valid]");
    ExpectBoolFalse(U32::InvokeGetWindowPlacement(nullptr, &wp), "U32::GetWindowPlacement[null]");
    ExpectBoolTrue(U32::InvokeSetWindowPlacement(wnd.h, &wp), "U32::SetWindowPlacement[valid]");
    ExpectBoolFalse(U32::InvokeSetWindowPlacement(nullptr, &wp), "U32::SetWindowPlacement[null]");

    char modFileA[MAX_PATH]{};
    wchar_t modFileW[MAX_PATH]{};
    ExpectValGt(U32::InvokeGetWindowModuleFileNameA(wnd.h, modFileA, MAX_PATH), 0ULL, "U32::GetWindowModuleFileNameA[valid]");
    ExpectValEq(U32::InvokeGetWindowModuleFileNameA(nullptr, modFileA, MAX_PATH), 0ULL, "U32::GetWindowModuleFileNameA[null]");
    ExpectValGt(U32::InvokeGetWindowModuleFileNameW(wnd.h, modFileW, MAX_PATH), 0ULL, "U32::GetWindowModuleFileNameW[valid]");
    ExpectValEq(U32::InvokeGetWindowModuleFileNameW(nullptr, modFileW, MAX_PATH), 0ULL, "U32::GetWindowModuleFileNameW[null]");

    const auto rDpiCtx = U32::InvokeGetWindowDpiAwarenessContext(wnd.h);
    ExpectPtrNonNull(rDpiCtx, "U32::GetWindowDpiAwarenessContext[valid]");
    ExpectBoolTrue(U32::InvokeIsValidDpiAwarenessContext(*rDpiCtx), "U32::IsValidDpiAwarenessContext[valid]");
    ExpectBoolFalse(U32::InvokeIsValidDpiAwarenessContext(nullptr), "U32::IsValidDpiAwarenessContext[null]");
    ExpectPtrNull(U32::InvokeGetWindowDpiAwarenessContext(nullptr), "U32::GetWindowDpiAwarenessContext[null]");

    const auto rOldDpi = U32::InvokeSetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ExpectPtrNonNull(rOldDpi, "U32::SetThreadDpiAwarenessContext[pmv2]");
    ExpectPtrNonNull(U32::InvokeSetThreadDpiAwarenessContext(*rOldDpi), "U32::SetThreadDpiAwarenessContext[restore]");

    ExpectValNe(U32::InvokeGetWindowDpiHostingBehavior(wnd.h), static_cast<std::uint64_t>(static_cast<std::uint32_t>(DPI_HOSTING_BEHAVIOR_INVALID)), "U32::GetWindowDpiHostingBehavior[valid]");
    ExpectValEq(U32::InvokeGetWindowDpiHostingBehavior(nullptr), static_cast<std::uint64_t>(static_cast<std::uint32_t>(DPI_HOSTING_BEHAVIOR_INVALID)), "U32::GetWindowDpiHostingBehavior[null]");

    // On Win11 (Feature_ResponsiblePid enabled), GetWindowProcessHandle opens the window's process via OpenProcess;
    // on Server 2025 (Feature_ResponsiblePid disabled), it delegates directly to NtUserGetWindowProcessHandle which denies non-UIAccess callers.
    ::SetLastError(ERROR_SUCCESS);
    const auto rWProc = U32::InvokeGetWindowProcessHandle(wnd.h, PROCESS_QUERY_LIMITED_INFORMATION);
    ASSERT_TRUE(rWProc.has_value());
    if (*rWProc != nullptr)
    {
        EXPECT_EQ(::GetProcessId(*rWProc), ::GetCurrentProcessId());
        ::CloseHandle(*rWProc);
    }
    else
    {
        const std::uint32_t gle = ::GetLastError();
        EXPECT_TRUE(gle == ERROR_ACCESS_DENIED || gle == ERROR_PRIVILEGE_NOT_HELD || gle == ERROR_INVALID_PARAMETER || gle == ERROR_NOT_SUPPORTED) << "gle=" << gle;
    }
    ExpectPtrNull(U32::InvokeGetWindowProcessHandle(nullptr, PROCESS_QUERY_LIMITED_INFORMATION), "U32::GetWindowProcessHandle[null]");

    // Window regions, DC, positioning, repainting, visibility, state predicates
    HRGN wndRgn = ::CreateRectRgn(0, 0, 100, 60); // owned by window on success!
    ExpectValNe(U32::InvokeSetWindowRgn(wnd.h, wndRgn, FALSE), 0ULL, "U32::SetWindowRgn[valid]");
    ExpectValEq(U32::InvokeSetWindowRgn(nullptr, nullptr, FALSE), 0ULL, "U32::SetWindowRgn[null]");
    ScopedGdiObj outRgn(::CreateRectRgn(0, 0, 1, 1));
    ExpectValEq(U32::InvokeGetWindowRgn(wnd.h, static_cast<HRGN>(outRgn.h)), static_cast<std::uint64_t>(SIMPLEREGION), "U32::GetWindowRgn[valid]");
    ExpectValEq(U32::InvokeGetWindowRgn(nullptr, static_cast<HRGN>(outRgn.h)), static_cast<std::uint64_t>(ERROR), "U32::GetWindowRgn[null]");
    RECT wrBox{};
    ExpectValEq(U32::InvokeGetWindowRgnBox(wnd.h, &wrBox), static_cast<std::uint64_t>(SIMPLEREGION), "U32::GetWindowRgnBox[valid]");
    ExpectValEq(U32::InvokeGetWindowRgnBox(nullptr, &wrBox), static_cast<std::uint64_t>(ERROR), "U32::GetWindowRgnBox[null]");
    ExpectValGe(U32::InvokeGetWindowRgnEx(wnd.h, static_cast<HRGN>(outRgn.h), 0U), 0ULL, "U32::GetWindowRgnEx[valid]");
    ExpectValEq(U32::InvokeGetWindowRgnEx(nullptr, static_cast<HRGN>(outRgn.h), 0U), static_cast<std::uint64_t>(ERROR), "U32::GetWindowRgnEx[null]");

    const auto rWdc = U32::InvokeGetWindowDC(wnd.h);
    ExpectPtrNonNull(rWdc, "U32::GetWindowDC[valid]");
    ExpectPtrNonNull(U32::InvokeWindowFromDC(*rWdc), "U32::WindowFromDC[valid]");
    ExpectPtrNull(U32::InvokeWindowFromDC(nullptr), "U32::WindowFromDC[null]");
    ExpectValEq(U32::InvokeReleaseDC(wnd.h, *rWdc), 1ULL, "U32::ReleaseDC[valid]");
    ExpectValEq(U32::InvokeReleaseDC(nullptr, nullptr), 0ULL, "U32::ReleaseDC[null]");

    std::uint32_t aff = 99U;
    ExpectBoolTrue(U32::InvokeGetWindowDisplayAffinity(wnd.h, &aff), "U32::GetWindowDisplayAffinity[valid]");
    ExpectBoolFalse(U32::InvokeGetWindowDisplayAffinity(nullptr, &aff), "U32::GetWindowDisplayAffinity[null]");
    std::uint32_t fbCfg = 0U, fbSz = sizeof(fbCfg);
    const auto rFb = U32::InvokeGetWindowFeedbackSetting(wnd.h, FEEDBACK_TOUCH_CONTACTVISUALIZATION, 0U, &fbSz, &fbCfg);
    ASSERT_TRUE(rFb.has_value());
    EXPECT_TRUE(*rFb == 0 || *rFb == 1);
    ExpectBoolFalse(U32::InvokeGetWindowFeedbackSetting(nullptr, FEEDBACK_TOUCH_CONTACTVISUALIZATION, 0U, &fbSz, &fbCfg), "U32::GetWindowFeedbackSetting[null]");

    ExpectBoolTrue(U32::InvokeSetWindowPos(wnd.h, nullptr, 15, 25, 130, 90, SWP_NOZORDER | SWP_NOACTIVATE), "U32::SetWindowPos[valid]");
    ExpectBoolFalse(U32::InvokeSetWindowPos(nullptr, nullptr, 0, 0, 10, 10, 0U), "U32::SetWindowPos[null]");
    ExpectBoolTrue(U32::InvokeMoveWindow(wnd.h, 12, 22, 125, 85, FALSE), "U32::MoveWindow[valid]");
    ExpectBoolFalse(U32::InvokeMoveWindow(nullptr, 0, 0, 10, 10, FALSE), "U32::MoveWindow[null]");
    ExpectBoolTrue(U32::InvokeSetWindowContextHelpId(wnd.h, 42U), "U32::SetWindowContextHelpId[valid]");
    ExpectBoolFalse(U32::InvokeSetWindowContextHelpId(nullptr, 42U), "U32::SetWindowContextHelpId[null]");

    RECT subInvRect{ 0, 0, 10, 10 };
    ExpectBoolTrue(U32::InvokeInvalidateRect(wnd.h, &subInvRect, TRUE), "U32::InvalidateRect[rect_erase]");
    ExpectBoolTrue(U32::InvokeInvalidateRect(wnd.h, nullptr, FALSE), "U32::InvalidateRect[null_rect]");
    HWND deadWnd = ::CreateWindowExW(0U, clsName.c_str(), L"dead", 0U, 0, 0, 1, 1, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    ASSERT_NE(deadWnd, nullptr);
    ::DestroyWindow(deadWnd);
    const auto rInvDead = U32::InvokeInvalidateRect(deadWnd, &subInvRect, FALSE);
    ASSERT_TRUE(rInvDead.has_value());
    EXPECT_TRUE(*rInvDead == 0 || *rInvDead == 1);
    ExpectBoolTrue(U32::InvokeInvalidateRgn(wnd.h, nullptr, FALSE), "U32::InvalidateRgn[valid]");
    ExpectBoolFalse(U32::InvokeInvalidateRgn(nullptr, nullptr, FALSE), "U32::InvalidateRgn[null]");
    ExpectBoolTrue(U32::InvokeValidateRect(wnd.h, nullptr), "U32::ValidateRect[valid]");
    ExpectBoolFalse(U32::InvokeValidateRect(std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x7FFF1234U)), nullptr), "U32::ValidateRect[bad]");
    ExpectBoolTrue(U32::InvokeValidateRgn(wnd.h, nullptr), "U32::ValidateRgn[valid]");
    ExpectBoolFalse(U32::InvokeValidateRgn(nullptr, nullptr), "U32::ValidateRgn[null]");
    ExpectBoolTrue(U32::InvokeUpdateWindow(wnd.h), "U32::UpdateWindow[valid]");
    ExpectBoolFalse(U32::InvokeUpdateWindow(nullptr), "U32::UpdateWindow[null]");
    ExpectBoolTrue(U32::InvokeRedrawWindow(wnd.h, nullptr, nullptr, RDW_NOERASE | RDW_NOFRAME), "U32::RedrawWindow[valid]");
    ExpectBoolFalse(U32::InvokeRedrawWindow(std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x7FFF1234U)), nullptr, nullptr, 0U), "U32::RedrawWindow[bad]");
    const auto rSwShow = U32::InvokeShowWindow(wnd.h, SW_SHOWNA);
    ASSERT_TRUE(rSwShow.has_value());
    EXPECT_GE(*rSwShow, 0);
    ExpectValNe(U32::InvokeShowWindow(wnd.h, SW_HIDE), 0ULL, "U32::ShowWindow[hide_was_visible]");
    ExpectBoolFalse(U32::InvokeShowWindow(nullptr, SW_HIDE), "U32::ShowWindow[null]");
    ExpectBoolTrue(U32::InvokeShowWindowAsync(wnd.h, SW_HIDE), "U32::ShowWindowAsync[hide]");
    ExpectBoolFalse(U32::InvokeShowWindowAsync(nullptr, SW_HIDE), "U32::ShowWindowAsync[null]");

    ExpectBoolTrue(U32::InvokeIsChild(wnd.h, child.h), "U32::IsChild[true]");
    ExpectBoolFalse(U32::InvokeIsChild(child.h, wnd.h), "U32::IsChild[false]");
    ExpectBoolFalse(U32::InvokeIsIconic(wnd.h), "U32::IsIconic[false]");
    ExpectBoolFalse(U32::InvokeIsIconic(nullptr), "U32::IsIconic[null]");
    ExpectBoolFalse(U32::InvokeIsZoomed(wnd.h), "U32::IsZoomed[false]");
    ExpectBoolFalse(U32::InvokeIsZoomed(nullptr), "U32::IsZoomed[null]");
    ExpectBoolTrue(U32::InvokeIsTopLevelWindow(wnd.h), "U32::IsTopLevelWindow[top]");
    ExpectBoolFalse(U32::InvokeIsTopLevelWindow(child.h), "U32::IsTopLevelWindow[child]");
    MSG peekMsg{};
    ::PeekMessageW(&peekMsg, nullptr, 0U, 0U, PM_NOREMOVE);
    ExpectBoolFalse(U32::InvokeIsHungAppWindow(wnd.h), "U32::IsHungAppWindow[valid]");
    ExpectBoolFalse(U32::InvokeIsHungAppWindow(nullptr), "U32::IsHungAppWindow[null]");
    ExpectBoolFalse(U32::InvokeIsWindowArranged(wnd.h), "U32::IsWindowArranged[valid]");
    ExpectBoolFalse(U32::InvokeIsWindowArranged(nullptr), "U32::IsWindowArranged[null]");
    ExpectBoolTrue(U32::InvokeIsGUIThread(FALSE), "U32::IsGUIThread[false_conv]");
    ExpectBoolTrue(U32::InvokeIsGUIThread(TRUE), "U32::IsGUIThread[true_conv]");
    ExpectValNe(U32::InvokeIsThreadMessageQueueAttached(::GetCurrentThreadId()), 0ULL, "U32::IsThreadMessageQueueAttached[self]");
    ExpectValEq(U32::InvokeIsThreadMessageQueueAttached(0xFFFFFFFFU), 0ULL, "U32::IsThreadMessageQueueAttached[bad]");
    ExpectBoolFalse(U32::InvokeIsClipboardFormatAvailable(0xF00DU), "U32::IsClipboardFormatAvailable[bogus]");
    ExpectBoolFalse(U32::InvokeIsClipboardFormatAvailable(0U), "U32::IsClipboardFormatAvailable[zero]");
    std::uint32_t touchFlags = 0U;
    ExpectBoolFalse(U32::InvokeIsTouchWindow(wnd.h, &touchFlags), "U32::IsTouchWindow[false]");
    ExpectBoolFalse(U32::InvokeIsTouchWindow(nullptr, &touchFlags), "U32::IsTouchWindow[null]");

    char rClsA[128]{};
    wchar_t rClsW[128]{};
    ExpectValGt(U32::InvokeRealGetWindowClassA(wnd.h, rClsA, 128U), 0ULL, "U32::RealGetWindowClassA[valid]");
    ExpectValEq(U32::InvokeRealGetWindowClassA(nullptr, rClsA, 128U), 0ULL, "U32::RealGetWindowClassA[null]");
    ExpectValGt(U32::InvokeRealGetWindowClassW(wnd.h, rClsW, 128U), 0ULL, "U32::RealGetWindowClassW[valid]");
    ExpectValEq(U32::InvokeRealGetWindowClassW(nullptr, rClsW, 128U), 0ULL, "U32::RealGetWindowClassW[null]");
    wchar_t iText[64]{};
    ExpectValGt(U32::InvokeInternalGetWindowText(wnd.h, iText, 64), 0ULL, "U32::InternalGetWindowText[valid]");
    EXPECT_STREQ(iText, L"CBNT_PrivateTitle");
    ExpectValEq(U32::InvokeInternalGetWindowText(nullptr, iText, 64), 0ULL, "U32::InternalGetWindowText[null]");

    ExpectPtrNonNull(U32::InvokeMonitorFromWindow(wnd.h, MONITOR_DEFAULTTOPRIMARY), "U32::MonitorFromWindow[primary]");
    ExpectPtrNull(U32::InvokeMonitorFromWindow(nullptr, MONITOR_DEFAULTTONULL), "U32::MonitorFromWindow[null]");
    POINT ptLog{ 10, 10 };
    const auto rL2P = U32::InvokeLogicalToPhysicalPoint(wnd.h, &ptLog);
    ASSERT_TRUE(rL2P.has_value());
    EXPECT_TRUE(*rL2P == 0 || *rL2P == 1);
    ExpectBoolFalse(U32::InvokeLogicalToPhysicalPoint(nullptr, &ptLog), "U32::LogicalToPhysicalPoint[null]");
    const auto rP2L = U32::InvokePhysicalToLogicalPoint(wnd.h, &ptLog);
    ASSERT_TRUE(rP2L.has_value());
    EXPECT_TRUE(*rP2L == 0 || *rP2L == 1);
    ExpectBoolFalse(U32::InvokePhysicalToLogicalPoint(nullptr, &ptLog), "U32::PhysicalToLogicalPoint[null]");

    // Scrollbar + SetParent
    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_POS;
    si.nMin = 0;
    si.nMax = 100;
    si.nPos = 25;
    ExpectValEq(U32::InvokeSetScrollInfo(wnd.h, SB_VERT, &si, FALSE), 25ULL, "U32::SetScrollInfo[valid]");
    ExpectValEq(U32::InvokeSetScrollInfo(nullptr, SB_VERT, &si, FALSE), 0ULL, "U32::SetScrollInfo[null]");
    ExpectValIn(U32::InvokeSetScrollPos(wnd.h, SB_VERT, 50, FALSE), { 25ULL, 50ULL }, "U32::SetScrollPos[valid]");
    EXPECT_EQ(::GetScrollPos(wnd.h, SB_VERT), 50);
    ExpectValEq(U32::InvokeSetScrollPos(nullptr, SB_VERT, 50, FALSE), 0ULL, "U32::SetScrollPos[null]");
    ExpectBoolTrue(U32::InvokeSetScrollRange(wnd.h, SB_HORZ, 0, 200, FALSE), "U32::SetScrollRange[valid]");
    ExpectBoolFalse(U32::InvokeSetScrollRange(nullptr, SB_HORZ, 0, 200, FALSE), "U32::SetScrollRange[null]");
    ExpectPtrNonNull(U32::InvokeSetParent(child.h, wnd.h), "U32::SetParent[same]");
    ExpectPtrNull(U32::InvokeSetParent(nullptr, wnd.h), "U32::SetParent[null]");

    // Keyboard & OEM conversions
    ExpectValNe(U32::InvokeOemKeyScan('A'), static_cast<std::uint64_t>(0xFFFFFFFFU), "U32::OemKeyScan[A]");
    ExpectValNe(U32::InvokeOemKeyScan('0'), static_cast<std::uint64_t>(0xFFFFFFFFU), "U32::OemKeyScan[0]");

    HKL hkl = ::GetKeyboardLayout(0U);
    ExpectValGt(U32::InvokeMapVirtualKeyExA('A', MAPVK_VK_TO_VSC, hkl), 0ULL, "U32::MapVirtualKeyExA[A]");
    ExpectValEq(U32::InvokeMapVirtualKeyExA(0U, MAPVK_VK_TO_VSC, hkl), 0ULL, "U32::MapVirtualKeyExA[0]");
    std::array<std::uint8_t, 256U> kbdState{};
    std::uint16_t asciiOut[2]{};
    ExpectValGe(U32::InvokeToAscii('A', 0U, kbdState.data(), asciiOut, 0U), 0ULL, "U32::ToAscii[A]");
    ExpectValEq(U32::InvokeToAscii(0U, 0U, kbdState.data(), asciiOut, 0U), 0ULL, "U32::ToAscii[0]");
    ExpectValGe(U32::InvokeToAsciiEx('A', 0U, kbdState.data(), asciiOut, 0U, hkl), 0ULL, "U32::ToAsciiEx[A]");
    ExpectValEq(U32::InvokeToAsciiEx(0U, 0U, kbdState.data(), asciiOut, 0U, hkl), 0ULL, "U32::ToAsciiEx[0]");
    wchar_t uniOut[8]{};
    ExpectValGe(U32::InvokeToUnicode('A', 0U, kbdState.data(), uniOut, 8, 0U), 0ULL, "U32::ToUnicode[A]");
    ExpectValEq(U32::InvokeToUnicode(0U, 0U, kbdState.data(), uniOut, 8, 0U), 0ULL, "U32::ToUnicode[0]");
    ExpectValGe(U32::InvokeToUnicodeEx('A', 0U, kbdState.data(), uniOut, 8, 0U, hkl), 0ULL, "U32::ToUnicodeEx[A]");
    ExpectValEq(U32::InvokeToUnicodeEx(0U, 0U, kbdState.data(), uniOut, 8, 0U, hkl), 0ULL, "U32::ToUnicodeEx[0]");

    // Private Menu operations + Standard Cursor/Icon/Image loaders + Token interactive check
    ScopedMenu menu(::CreateMenu());
    ASSERT_NE(menu.h, nullptr);
    ExpectBoolTrue(U32::InvokeInsertMenuA(menu.h, 0U, MF_BYPOSITION | MF_STRING, 1001U, "Item1"), "U32::InsertMenuA[item1]");
    ExpectBoolFalse(U32::InvokeInsertMenuA(nullptr, 0U, MF_BYPOSITION | MF_STRING, 1001U, "Item1"), "U32::InsertMenuA[null]");

    MENUITEMINFOA mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_STRING;
    mii.wID = 1002U;
    char item2Str[] = "Item2";
    mii.dwTypeData = item2Str;
    ExpectBoolTrue(U32::InvokeInsertMenuItemA(menu.h, 1U, TRUE, &mii), "U32::InsertMenuItemA[item2]");
    ExpectBoolFalse(U32::InvokeInsertMenuItemA(nullptr, 1U, TRUE, &mii), "U32::InsertMenuItemA[null]");
    ExpectBoolTrue(U32::InvokeModifyMenuA(menu.h, 1001U, MF_BYCOMMAND | MF_STRING, 1001U, "Item1Mod"), "U32::ModifyMenuA[valid]");
    ExpectBoolFalse(U32::InvokeModifyMenuA(nullptr, 1001U, MF_BYCOMMAND | MF_STRING, 1001U, "Item1Mod"), "U32::ModifyMenuA[null]");
    ExpectBoolTrue(U32::InvokeSetMenuDefaultItem(menu.h, 1001U, FALSE), "U32::SetMenuDefaultItem[valid]");
    ExpectBoolFalse(U32::InvokeSetMenuDefaultItem(nullptr, 1001U, FALSE), "U32::SetMenuDefaultItem[null]");
    ExpectBoolTrue(U32::InvokeSetMenuContextHelpId(menu.h, 77U), "U32::SetMenuContextHelpId[valid]");
    ExpectBoolFalse(U32::InvokeSetMenuContextHelpId(nullptr, 77U), "U32::SetMenuContextHelpId[null]");
    MENUINFO mi{};
    mi.cbSize = sizeof(mi);
    mi.fMask = MIM_HELPID;
    mi.dwContextHelpID = 88U;
    ExpectBoolTrue(U32::InvokeSetMenuInfo(menu.h, &mi), "U32::SetMenuInfo[valid]");
    ExpectBoolFalse(U32::InvokeSetMenuInfo(nullptr, &mi), "U32::SetMenuInfo[null]");
    char item2Mod[] = "Item2Mod";
    mii.dwTypeData = item2Mod;
    ExpectBoolTrue(U32::InvokeSetMenuItemInfoA(menu.h, 1002U, FALSE, &mii), "U32::SetMenuItemInfoA[valid]");
    ExpectBoolFalse(U32::InvokeSetMenuItemInfoA(nullptr, 1002U, FALSE, &mii), "U32::SetMenuItemInfoA[null]");
    ExpectBoolTrue(U32::InvokeHiliteMenuItem(wnd.h, menu.h, 1001U, MF_BYCOMMAND | MF_UNHILITE), "U32::HiliteMenuItem[valid]");
    ExpectBoolFalse(U32::InvokeHiliteMenuItem(nullptr, nullptr, 0U, 0U), "U32::HiliteMenuItem[null]");

    ExpectPtrNonNull(U32::InvokeLoadCursorA(nullptr, MAKEINTRESOURCEA(32512)), "U32::LoadCursorA[arrow]");
    ExpectPtrNull(U32::InvokeLoadCursorA(nullptr, "__cbnt_no_cur__"), "U32::LoadCursorA[missing]");
    ExpectPtrNonNull(U32::InvokeLoadCursorW(nullptr, MAKEINTRESOURCEW(32512)), "U32::LoadCursorW[arrow]");
    ExpectPtrNull(U32::InvokeLoadCursorW(nullptr, L"__cbnt_no_cur__"), "U32::LoadCursorW[missing]");
    ExpectPtrNonNull(U32::InvokeLoadIconA(nullptr, MAKEINTRESOURCEA(32512)), "U32::LoadIconA[app]");
    ExpectPtrNull(U32::InvokeLoadIconA(nullptr, "__cbnt_no_ico__"), "U32::LoadIconA[missing]");
    ExpectPtrNonNull(U32::InvokeLoadIconW(nullptr, MAKEINTRESOURCEW(32512)), "U32::LoadIconW[app]");
    ExpectPtrNull(U32::InvokeLoadIconW(nullptr, L"__cbnt_no_ico__"), "U32::LoadIconW[missing]");
    ExpectPtrNonNull(U32::InvokeLoadImageA(nullptr, MAKEINTRESOURCEA(32512), IMAGE_ICON, 0, 0, LR_SHARED | LR_DEFAULTSIZE), "U32::LoadImageA[shared_ico]");
    ExpectPtrNull(U32::InvokeLoadImageA(nullptr, "__cbnt_no_img__", IMAGE_ICON, 0, 0, 0U), "U32::LoadImageA[missing]");
    ExpectPtrNonNull(U32::InvokeLoadImageW(nullptr, MAKEINTRESOURCEW(32512), IMAGE_ICON, 0, 0, LR_SHARED | LR_DEFAULTSIZE), "U32::LoadImageW[shared_ico]");
    ExpectPtrNull(U32::InvokeLoadImageW(nullptr, L"__cbnt_no_img__", IMAGE_ICON, 0, 0, 0U), "U32::LoadImageW[missing]");

    HANDLE rawTok = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &rawTok), 0);
    Fix::ScopedWinHandle tokH(rawTok);
    TOKEN_STATISTICS stats{};
    DWORD written = 0U;
    ASSERT_NE(::GetTokenInformation(tokH.Get(), TokenStatistics, &stats, sizeof(stats), &written), FALSE);
    ASSERT_EQ(written, sizeof(stats));
    std::uint64_t interOut = 0ULL;
    const auto rInter = U32::Invoke_UserTestTokenForInteractive(tokH.Get(), &interOut);
    ASSERT_TRUE(rInter.has_value());
    EXPECT_EQ(interOut, std::bit_cast<std::uint64_t>(stats.AuthenticationId));
    DWORD session = MAXDWORD;
    ASSERT_NE(::ProcessIdToSessionId(::GetCurrentProcessId(), &session), FALSE);
    const auto status = static_cast<std::uint32_t>(*rInter);
    if (session == 0U)
    {
        EXPECT_EQ(status, 0xC0000022U); // STATUS_ACCESS_DENIED
    }
    else
    {
        // An interactive session can also run under a different logon.
        EXPECT_TRUE(status == 0U || status == 0xC0000022U);
    }
    interOut = 42U;
    const auto invalid = U32::Invoke_UserTestTokenForInteractive(nullptr, &interOut);
    ASSERT_TRUE(invalid.has_value());
    EXPECT_EQ(static_cast<std::uint32_t>(*invalid), 0xC0000008U); // STATUS_INVALID_HANDLE
    EXPECT_EQ(interOut, 42U);
}

// Determine whether the session's ANSI conversion tables are populated using
// the reverse API and a distinct input. A missing table translates every
// printable byte to NUL, not just the first byte. Wide conversions use NLS.
void CheckOemTables(bool& populated)
{
    DWORD session = MAXDWORD;
    ASSERT_NE(::ProcessIdToSessionId(::GetCurrentProcessId(), &session), FALSE);
    std::array<char, 96> printable{};
    std::array<char, 96> toAnsi{};
    std::array<char, 96> toOem{};
    toAnsi.fill('!');
    toOem.fill('!');
    for (std::size_t i = 0; i < printable.size() - 1; ++i)
    {
        printable[i] = static_cast<char>(32U + i);
    }
    ASSERT_NE(::CharToOemA(printable.data(), toOem.data()), FALSE);
    ASSERT_NE(::OemToCharA(printable.data(), toAnsi.data()), FALSE);
    ASSERT_EQ(toOem, toAnsi);
    populated = toOem == printable;
    if (!populated)
    {
        ASSERT_EQ(session, 0U);
        const std::array<char, 96> nul{};
        ASSERT_EQ(toOem, nul);
    }
}

TEST(Func_Arguments_Oem, StringAndCountedConversions)
{
    bool populated = false;
    ASSERT_NO_FATAL_FAILURE(CheckOemTables(populated));
    constexpr std::array<char, 6> ascii{ 'C', 'B', '\0', 'N', 'T', '\0' };
    constexpr std::array<wchar_t, 6> wide{ L'C', L'B', L'\0', L'N', L'T', L'\0' };
    for (const bool counted : { false, true })
    {
        SCOPED_TRACE(counted);
        std::array<char, 16> toAnsi{};
        std::array<char, 16> toOem{};
        std::array<char, 16> fromWide{};
        std::array<wchar_t, 16> toWide{};
        toAnsi.fill('#');
        toOem.fill('#');
        fromWide.fill('#');
        toWide.fill(L'#');
        if (counted)
        {
            ExpectValEq(U32::InvokeOemToCharBuffA(ascii.data(), toAnsi.data(), 5U), 1U, "OemToCharBuffA");
            ExpectValEq(U32::InvokeCharToOemBuffA(ascii.data(), toOem.data(), 5U), 1U, "CharToOemBuffA");
            ExpectValEq(U32::InvokeOemToCharBuffW(ascii.data(), toWide.data(), 5U), 1U, "OemToCharBuffW");
            ExpectValEq(U32::InvokeCharToOemBuffW(wide.data(), fromWide.data(), 5U), 1U, "CharToOemBuffW");
        }
        else
        {
            ExpectValEq(U32::InvokeOemToCharA(ascii.data(), toAnsi.data()), 1U, "OemToCharA");
            ExpectValEq(U32::InvokeCharToOemA(ascii.data(), toOem.data()), 1U, "CharToOemA");
            ExpectValEq(U32::InvokeOemToCharW(ascii.data(), toWide.data()), 1U, "OemToCharW");
            ExpectValEq(U32::InvokeCharToOemW(wide.data(), fromWide.data()), 1U, "CharToOemW");
        }
        const std::size_t changed = counted ? 5U : 3U;
        for (std::size_t i = 0; i < toAnsi.size(); ++i)
        {
            SCOPED_TRACE(i);
            const char expected = i < changed ? (populated ? ascii[i] : '\0') : '#';
            EXPECT_EQ(toAnsi[i], expected);
            EXPECT_EQ(toOem[i], expected);
            EXPECT_EQ(fromWide[i], i < changed ? ascii[i] : '#');
            EXPECT_EQ(toWide[i], i < changed ? wide[i] : L'#');
        }
    }
}

TEST(Func_Arguments_Oem, InvalidPointersAndLength)
{
    std::array<char, 16> out{};
    std::array<wchar_t, 16> wide{};
    out.fill('#');
    wide.fill(L'#');
    const auto before = out;
    const auto beforeWide = wide;
    ExpectValEq(U32::InvokeOemToCharA(nullptr, out.data()), 0U, "missing OEM string");
    ExpectValEq(U32::InvokeOemToCharA("CBNT", nullptr), 0U, "missing ANSI string");
    ExpectValEq(U32::InvokeCharToOemA(nullptr, out.data()), 0U, "missing ANSI string");
    ExpectValEq(U32::InvokeCharToOemA("CBNT", nullptr), 0U, "missing OEM string");
    ExpectValEq(U32::InvokeOemToCharW(nullptr, wide.data()), 0U, "missing OEM string");
    ExpectValEq(U32::InvokeOemToCharW("CBNT", nullptr), 0U, "missing wide string");
    ExpectValEq(U32::InvokeCharToOemW(nullptr, out.data()), 0U, "missing wide string");
    ExpectValEq(U32::InvokeCharToOemW(L"CBNT", nullptr), 0U, "missing OEM string");
    ExpectValEq(U32::InvokeOemToCharBuffA(nullptr, out.data(), 4U), 0U, "missing OEM bytes");
    ExpectValEq(U32::InvokeOemToCharBuffA("CBNT", nullptr, 4U), 0U, "missing ANSI bytes");
    ExpectValEq(U32::InvokeCharToOemBuffA(nullptr, out.data(), 4U), 0U, "missing ANSI bytes");
    ExpectValEq(U32::InvokeCharToOemBuffA("CBNT", nullptr, 4U), 0U, "missing OEM bytes");
    ExpectValEq(U32::InvokeOemToCharBuffW(nullptr, wide.data(), 4U), 0U, "missing OEM bytes");
    ExpectValEq(U32::InvokeOemToCharBuffW("CBNT", nullptr, 4U), 0U, "missing wide output");
    ExpectValEq(U32::InvokeCharToOemBuffW(nullptr, out.data(), 4U), 0U, "missing wide input");
    ExpectValEq(U32::InvokeCharToOemBuffW(L"CBNT", nullptr, 4U), 0U, "missing OEM bytes");
    ExpectValEq(U32::InvokeOemToCharBuffA("CBNT", out.data(), 0U), 1U, "zero count");
    ExpectValEq(U32::InvokeCharToOemBuffA("CBNT", out.data(), 0U), 1U, "zero count");
    ::SetLastError(ERROR_SUCCESS);
    const auto emptyIn = U32::InvokeOemToCharBuffW("CBNT", wide.data(), 0U);
    const DWORD inputError = ::GetLastError();
    ExpectValEq(emptyIn, 0U, "zero input count");
    EXPECT_EQ(inputError, ERROR_INVALID_PARAMETER);
    ::SetLastError(ERROR_SUCCESS);
    const auto emptyOut = U32::InvokeCharToOemBuffW(L"CBNT", out.data(), 0U);
    const DWORD outputError = ::GetLastError();
    ExpectValEq(emptyOut, 1U, "zero output count");
    EXPECT_EQ(outputError, ERROR_INVALID_PARAMETER);
    EXPECT_EQ(out, before);
    EXPECT_EQ(wide, beforeWide);
}

TEST(Func_Arguments_Oem, OverlappingWideBuffer)
{
    std::array<wchar_t, 8> region{ L'C', L'B', L'N', L'T' };
    const auto before = region;
    auto* bytes = std::bit_cast<char*>(region.data());
    // Prime the lazy resolvers before setting the sentinel, including in a
    // filtered run. Calling GetProcAddress may alter the thread's last error.
    ASSERT_TRUE(U32::ResolveOemToCharW() && U32::ResolveCharToOemW());
    ASSERT_TRUE(U32::ResolveOemToCharBuffW() && U32::ResolveCharToOemBuffW());
    auto check = [&](auto convert)
    {
        constexpr DWORD sentinel = 0x1ABC;
        ::SetLastError(sentinel);
        const auto result = convert();
        const DWORD error = ::GetLastError();
        ExpectValEq(result, 0U, "overlapping wide buffer");
        EXPECT_EQ(error, sentinel);
        EXPECT_EQ(region, before);
    };
    check([&] { return U32::InvokeOemToCharW(bytes, region.data()); });
    check([&] { return U32::InvokeCharToOemW(region.data(), bytes); });
    check([&] { return U32::InvokeOemToCharBuffW(bytes, region.data(), 1U); });
    check([&] { return U32::InvokeCharToOemBuffW(region.data(), bytes, 1U); });
}
} // namespace
