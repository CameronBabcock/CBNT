/// @file FuncCap_Gdi32Full_User32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining gdi32full.dll exports
///        (Uniscribe Script* complex-text shaping pipeline, DIB/Palette/ColorSpace/MetaFile/
///        EnhMetaFile/Font/Glyph/Poly/Arc/FloodFill/Gdi* internal helpers) and user32.dll
///        exports (headless HWND_MESSAGE window/class/prop/defer-pos/enum/draw/menu/icon/
///        cursor/caret/clipboard-query/display-query/keyboard/char APIs).

#include <gtest/gtest.h>

#include <Layers/Gdi32FullExports.h>
#include <Layers/User32Exports.h>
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
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace GDI = CbNt::Layers::Gdi32Full;
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

struct LocalScriptState
{
    std::uint16_t bits;
};

struct LocalScriptAnalysis
{
    std::uint16_t flags;
    LocalScriptState state;
};

struct LocalScriptItem
{
    std::int32_t iCharPos;
    LocalScriptAnalysis a;
};

struct LocalScriptControl
{
    std::uint32_t uDefaultLanguageAndFlags;
};

struct LocalScriptDigitSubstitute
{
    std::uint32_t nationalDigitLanguage : 16;
    std::uint32_t traditionalDigitLanguage : 16;
    std::uint32_t digitSubstitute : 8;
    std::uint32_t dwReserved;
};

struct LocalScriptVisAttr
{
    std::uint16_t bits;
};

struct LocalScriptLogAttr
{
    std::uint8_t bits;
};

struct LocalScriptFontProperties
{
    std::int32_t cBytes;
    std::uint16_t wgBlank;
    std::uint16_t wgDefault;
    std::uint16_t wgInvalid;
    std::uint16_t wgKashida;
    std::int32_t iKashidaWidth;
};

struct LocalGcpResultsA
{
    std::uint32_t lStructSize;
    char* lpOutString;
    std::uint32_t* lpOrder;
    std::int32_t* lpDx;
    std::int32_t* lpCaretPos;
    char* lpClass;
    std::uint16_t* lpGlyphs;
    std::uint32_t nGlyphs;
    std::int32_t nMaxFit;
};

struct LocalGcpResultsW
{
    std::uint32_t lStructSize;
    wchar_t* lpOutString;
    std::uint32_t* lpOrder;
    std::int32_t* lpDx;
    std::int32_t* lpCaretPos;
    char* lpClass;
    std::uint16_t* lpGlyphs;
    std::uint32_t nGlyphs;
    std::int32_t nMaxFit;
};

void CALLBACK CountLineDdaProc(std::int32_t /*x*/, std::int32_t /*y*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
}

std::int32_t CALLBACK CountFontCallbackA(const void* /*lf*/, const void* /*tm*/, std::uint32_t /*type*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t CALLBACK CountFontCallbackW(const void* /*lf*/, const void* /*tm*/, std::uint32_t /*type*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t CALLBACK CountObjCallback(void* /*obj*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 4U) ? 1 : 0;
}

std::int32_t CALLBACK CountEmfCallback(HDC hdc, void* htbl, const void* rec, std::int32_t nObj, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    if (hdc != nullptr && htbl != nullptr && rec != nullptr && nObj > 0)
    {
        static_cast<void>(GDI::InvokePlayEnhMetaFileRecord(hdc, htbl, rec, static_cast<std::uint32_t>(nObj)));
    }
    return 1;
}

std::int32_t CALLBACK CountWmfCallback(HDC hdc, void* htbl, void* rec, std::int32_t nObj, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    if (hdc != nullptr && htbl != nullptr && rec != nullptr)
    {
        static_cast<void>(GDI::InvokePlayMetaFileRecord(hdc, htbl, rec, static_cast<std::uint32_t>(nObj)));
    }
    return 1;
}

std::int32_t CALLBACK CountHwndCallback(HWND /*hwnd*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountNameCallbackA(char* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK CountNameCallbackW(wchar_t* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return (*cnt < 8U) ? 1 : 0;
}

std::int32_t CALLBACK PropEnumProcA(HWND /*hwnd*/, const char* /*str*/, HANDLE /*data*/)
{
    return 1;
}

std::int32_t CALLBACK PropEnumProcW(HWND /*hwnd*/, const wchar_t* /*str*/, HANDLE /*data*/)
{
    return 1;
}

std::int32_t CALLBACK PropEnumProcExA(HWND /*hwnd*/, char* /*str*/, HANDLE /*data*/, std::uintptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 1;
}

} // namespace

// ============================================================================
// 1. Gdi32Full: Uniscribe Complex-Script Shaping Pipeline (Script* — 30+ exports!)
// ============================================================================
TEST(Func_CapGdi32Full, UniscribeScriptPipelineFullCapabilities)
{
    Fix::ScopedMemoryDc dc(128, 32);
    ASSERT_TRUE(dc.Valid());

    // ScriptGetProperties + ScriptIsComplex + ScriptRecordDigitSubstitution + ScriptApplyDigitSubstitution
    const void* pScriptProps = nullptr;
    std::int32_t numScripts = 0;
    ASSERT_EQ(GDI::InvokeScriptGetProperties(&pScriptProps, &numScripts).value_or(-1), 0);
    EXPECT_GT(numScripts, 10);
    EXPECT_NE(pScriptProps, nullptr);

    const wchar_t text[] = L"Hello CBNT 2026";
    constexpr std::int32_t kLen = 15;
    static_cast<void>(GDI::InvokeScriptIsComplex(text, kLen, 1U /*SIC_COMPLEX*/));

    LocalScriptDigitSubstitute sds{};
    EXPECT_EQ(GDI::InvokeScriptRecordDigitSubstitution(LOCALE_USER_DEFAULT, &sds).value_or(-1), 0);
    LocalScriptControl sc{};
    LocalScriptState ss{};
    EXPECT_EQ(GDI::InvokeScriptApplyDigitSubstitution(&sds, &sc, &ss).value_or(-1), 0);

    // ScriptItemize + ScriptItemizeOpenType + ScriptLayout + ScriptBreak
    std::array<LocalScriptItem, 16> items{};
    std::int32_t cItems = 0;
    ASSERT_EQ(GDI::InvokeScriptItemize(text, kLen, 15, &sc, &ss, items.data(), &cItems).value_or(-1), 0);
    ASSERT_GE(cItems, 1);

    std::array<LocalScriptItem, 16> otItems{};
    std::array<std::uint32_t, 16> scriptTags{};
    std::int32_t cOtItems = 0;
    ASSERT_EQ(GDI::InvokeScriptItemizeOpenType(text, kLen, 15, &sc, &ss, otItems.data(), scriptTags.data(), &cOtItems).value_or(-1), 0);
    EXPECT_GE(cOtItems, 1);

    std::array<std::uint8_t, 2> levels = { 0U, 1U };
    std::array<std::int32_t, 2> visToLog{};
    std::array<std::int32_t, 2> logToVis{};
    EXPECT_EQ(GDI::InvokeScriptLayout(2, levels.data(), visToLog.data(), logToVis.data()).value_or(-1), 0);

    std::array<LocalScriptLogAttr, 16> logAttrs{};
    EXPECT_EQ(GDI::InvokeScriptBreak(text, kLen, &items[0].a, logAttrs.data()).value_or(-1), 0);

    // ScriptShape + ScriptPlace + ScriptGetLogicalWidths + ScriptApplyLogicalWidth + ScriptCPtoX + ScriptXtoCP + ScriptJustify + ScriptTextOut
    void* scriptCache = nullptr;
    std::array<std::uint16_t, 32> glyphs{};
    std::array<std::uint16_t, 32> logClust{};
    std::array<LocalScriptVisAttr, 32> sva{};
    std::int32_t cGlyphs = 0;
    ASSERT_EQ(GDI::InvokeScriptShape(dc.Dc(), &scriptCache, text, kLen, 32, &items[0].a, glyphs.data(), logClust.data(), sva.data(), &cGlyphs).value_or(-1), 0);
    ASSERT_GT(cGlyphs, 0);

    std::array<std::int32_t, 32> advances{};
    std::array<std::uint64_t, 32> goffsets{};
    ABC runAbc{};
    ASSERT_EQ(GDI::InvokeScriptPlace(dc.Dc(), &scriptCache, glyphs.data(), cGlyphs, sva.data(), &items[0].a, advances.data(), goffsets.data(), &runAbc).value_or(-1), 0);

    std::array<std::int32_t, 32> logWidths{};
    EXPECT_EQ(GDI::InvokeScriptGetLogicalWidths(&items[0].a, kLen, cGlyphs, advances.data(), logClust.data(), sva.data(), logWidths.data()).value_or(-1), 0);
    std::array<std::int32_t, 32> justified{};
    EXPECT_EQ(GDI::InvokeScriptJustify(sva.data(), advances.data(), cGlyphs, 10, 2, justified.data()).value_or(-1), 0);
    ABC adjAbc{};
    EXPECT_EQ(GDI::InvokeScriptApplyLogicalWidth(logWidths.data(), kLen, cGlyphs, logClust.data(), sva.data(), advances.data(), &items[0].a, &adjAbc, justified.data()).value_or(-1), 0);

    std::int32_t xPos = -1;
    EXPECT_EQ(GDI::InvokeScriptCPtoX(3, 0, kLen, cGlyphs, logClust.data(), sva.data(), advances.data(), &items[0].a, &xPos).value_or(-1), 0);
    EXPECT_GE(xPos, 0);
    std::int32_t cpOut = -1;
    std::int32_t trailingOut = -1;
    EXPECT_EQ(GDI::InvokeScriptXtoCP(xPos, kLen, cGlyphs, logClust.data(), sva.data(), advances.data(), &items[0].a, &cpOut, &trailingOut).value_or(-1), 0);
    EXPECT_EQ(cpOut, 3);

    EXPECT_EQ(GDI::InvokeScriptTextOut(dc.Dc(), &scriptCache, 0, 0, 0U, nullptr, &items[0].a, nullptr, 0, glyphs.data(), cGlyphs, advances.data(), nullptr, goffsets.data()).value_or(-1), 0);

    // Cache & font queries: ScriptCacheGetHeight, ScriptGetCMap, ScriptGetFontProperties, ScriptGetGlyphABCWidth, ScriptGetFontScriptTags/LanguageTags/FeatureTags
    std::int32_t tmHeight = 0;
    EXPECT_EQ(GDI::InvokeScriptCacheGetHeight(dc.Dc(), &scriptCache, &tmHeight).value_or(-1), 0);
    EXPECT_GT(tmHeight, 0);
    std::array<std::uint16_t, 16> cmapGlyphs{};
    EXPECT_EQ(GDI::InvokeScriptGetCMap(dc.Dc(), &scriptCache, text, 5, 0U, cmapGlyphs.data()).value_or(-1), 0);
    LocalScriptFontProperties sfp{};
    sfp.cBytes = sizeof(sfp);
    EXPECT_EQ(GDI::InvokeScriptGetFontProperties(dc.Dc(), &scriptCache, &sfp).value_or(-1), 0);
    ABC gAbc{};
    EXPECT_EQ(GDI::InvokeScriptGetGlyphABCWidth(dc.Dc(), &scriptCache, glyphs[0], &gAbc).value_or(-1), 0);

    std::array<std::uint32_t, 16> fScriptTags{};
    std::int32_t cTags = 0;
    static_cast<void>(GDI::InvokeScriptGetFontScriptTags(dc.Dc(), &scriptCache, &otItems[0].a, 16, fScriptTags.data(), &cTags));
    std::array<std::uint32_t, 16> fLangTags{};
    static_cast<void>(GDI::InvokeScriptGetFontLanguageTags(dc.Dc(), &scriptCache, &otItems[0].a, scriptTags[0], 16, fLangTags.data(), &cTags));
    std::array<std::uint32_t, 16> fFeatTags{};
    static_cast<void>(GDI::InvokeScriptGetFontFeatureTags(dc.Dc(), &scriptCache, &otItems[0].a, scriptTags[0], 0x20746664U, 16, fFeatTags.data(), &cTags));
    EXPECT_EQ(GDI::InvokeScriptFreeCache(&scriptCache).value_or(-1), 0);

    // High-level ScriptString* pipeline (10 exports!)
    void* ssa = nullptr;
    ASSERT_EQ(GDI::InvokeScriptStringAnalyse(dc.Dc(), text, kLen, kLen * 2, -1, 0x000000C0U /*SSA_GLYPHS | SSA_BREAK*/, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &ssa).value_or(-1), 0);
    ASSERT_NE(ssa, nullptr);
    EXPECT_EQ(GDI::InvokeScriptStringValidate(ssa).value_or(-1), 0);
    const auto* pSz = static_cast<const SIZE*>(GDI::InvokeScriptString_pSize(ssa).value_or(nullptr));
    ASSERT_NE(pSz, nullptr);
    EXPECT_GT(pSz->cx, 0);
    EXPECT_NE(GDI::InvokeScriptString_pLogAttr(ssa).value_or(nullptr), nullptr);
    EXPECT_NE(GDI::InvokeScriptString_pcOutChars(ssa).value_or(nullptr), nullptr);
    std::array<std::int32_t, 16> ssWidths{};
    EXPECT_EQ(GDI::InvokeScriptStringGetLogicalWidths(ssa, ssWidths.data()).value_or(-1), 0);
    std::array<std::uint32_t, 16> ssOrder{};
    EXPECT_EQ(GDI::InvokeScriptStringGetOrder(ssa, ssOrder.data()).value_or(-1), 0);
    std::int32_t ssX = -1;
    EXPECT_EQ(GDI::InvokeScriptStringCPtoX(ssa, 2, 0, &ssX).value_or(-1), 0);
    std::int32_t ssCp = -1, ssTr = -1;
    EXPECT_EQ(GDI::InvokeScriptStringXtoCP(ssa, ssX, &ssCp, &ssTr).value_or(-1), 0);
    EXPECT_EQ(GDI::InvokeScriptStringOut(ssa, 0, 0, 0U, nullptr, 0, 0, 0).value_or(-1), 0);
    EXPECT_EQ(GDI::InvokeScriptStringFree(&ssa).value_or(-1), 0);
}

// ============================================================================
// 2. Gdi32Full: Drawing, Poly, DIB, Palette, MetaFile, EnhMetaFile, Fonts & Impl
// ============================================================================
TEST(Func_CapGdi32Full, DrawingDibPaletteMetaFilesFontsAndInternalHelpers)
{
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    Fix::ScopedMemoryDc dc2(64, 64);
    ASSERT_TRUE(dc2.Valid());

    // A. DC properties, Colors, Transform, Arc/Poly/FloodFill, Impl wrappers
    EXPECT_NE(GDI::InvokeSetDCBrushColor(dc.Dc(), RGB(0x20, 0x40, 0x60)).value_or(CLR_INVALID), CLR_INVALID);
    EXPECT_EQ(GDI::InvokeGetDCBrushColor(dc.Dc()).value_or(CLR_INVALID), RGB(0x20, 0x40, 0x60));
    EXPECT_NE(GDI::InvokeSetDCPenColor(dc.Dc(), RGB(0x80, 0x10, 0x30)).value_or(CLR_INVALID), CLR_INVALID);
    EXPECT_EQ(GDI::InvokeGetDCPenColor(dc.Dc()).value_or(CLR_INVALID), RGB(0x80, 0x10, 0x30));
    EXPECT_NE(GDI::InvokeSetArcDirection(dc.Dc(), AD_CLOCKWISE).value_or(0), 0);
    EXPECT_EQ(GDI::InvokeGetArcDirection(dc.Dc()).value_or(0), AD_CLOCKWISE);
    SIZE ar{};
    EXPECT_NE(GDI::InvokeGetAspectRatioFilterEx(dc.Dc(), &ar).value_or(0), 0);
    EXPECT_GT(GDI::InvokeGetCodePage(dc.Dc()).value_or(0U), 0U);
    static_cast<void>(GDI::InvokeGetDCDpiScaleValue(dc.Dc()));
    COLORADJUSTMENT ca{};
    ca.caSize = sizeof(ca);
    if (GDI::InvokeGetColorAdjustment(dc.Dc(), &ca).value_or(0) != 0)
    {
        EXPECT_NE(GDI::InvokeSetColorAdjustment(dc.Dc(), &ca).value_or(0), 0);
    }

    // ArcTo, AngleArc, PolyBezier, PolyBezierTo, PolyPolyline, FloodFill, ExtFloodFill, PlgBlt, MaskBlt
    EXPECT_NE(GDI::InvokeMoveToExImpl(dc.Dc(), 4, 4U, nullptr).value_or(0), 0);
    EXPECT_NE(GDI::InvokeLineToImpl(dc.Dc(), 20, 20).value_or(0), 0);
    EXPECT_NE(GDI::InvokeRectangleImpl(dc.Dc(), 2, 2, 30, 30).value_or(0), 0);
    EXPECT_NE(GDI::InvokeArcTo(dc.Dc(), 2, 2, 30, 30, 16, 2, 2, 16).value_or(0), 0);
    EXPECT_NE(GDI::InvokeAngleArc(dc.Dc(), 20, 20, 8U, 0.0f, 90.0f).value_or(0), 0);
    std::array<POINT, 4> bzPts = { POINT{ 2, 2 }, POINT{ 10, 2 }, POINT{ 20, 20 }, POINT{ 30, 20 } };
    EXPECT_NE(GDI::InvokePolyBezier(dc.Dc(), bzPts.data(), 4U).value_or(0), 0);
    EXPECT_NE(GDI::InvokePolyBezierTo(dc.Dc(), &bzPts[1], 3U).value_or(0), 0);
    std::array<std::uint32_t, 2> polyCnts = { 2U, 2U };
    EXPECT_NE(GDI::InvokePolyPolyline(dc.Dc(), bzPts.data(), polyCnts.data(), 2U).value_or(0), 0);
    static_cast<void>(GDI::InvokeFloodFill(dc.Dc(), 5, 5, RGB(0x80, 0x10, 0x30)));
    static_cast<void>(GDI::InvokeExtFloodFill(dc.Dc(), 5, 5, RGB(0x80, 0x10, 0x30), FLOODFILLBORDER));

    std::array<POINT, 3> plgPts = { POINT{ 0, 0 }, POINT{ 32, 0 }, POINT{ 0, 32 } };
    EXPECT_NE(GDI::InvokePlgBlt(dc2.Dc(), plgPts.data(), dc.Dc(), 0, 0, 32, 32, nullptr, 0, 0).value_or(0), 0);
    EXPECT_NE(GDI::InvokeMaskBlt(dc2.Dc(), 0, 0, 32, 32, dc.Dc(), 0, 0, nullptr, 0, 0, SRCCOPY).value_or(0), 0);

    // Impl path/save/restore/clip/bkmode
    const auto saved = GDI::InvokeSaveDCImpl(dc.Dc()).value_or(0);
    EXPECT_GT(saved, 0);
    EXPECT_NE(GDI::InvokeSetBkModeImpl(dc.Dc(), TRANSPARENT).value_or(0), 0);
    EXPECT_NE(GDI::InvokeBeginPathImpl(std::bit_cast<std::uintptr_t>(dc.Dc())).value_or(0), 0);
    EXPECT_NE(GDI::InvokeRectangleImpl(dc.Dc(), 4, 4, 16, 16).value_or(0), 0);
    EXPECT_NE(GDI::InvokeCloseFigureImpl(std::bit_cast<std::uintptr_t>(dc.Dc())).value_or(0), 0);
    EXPECT_NE(GDI::InvokeEndPathImpl(std::bit_cast<std::uintptr_t>(dc.Dc())).value_or(0), 0);
    EXPECT_NE(GDI::InvokeFillPathImpl(dc.Dc()).value_or(0), 0);
    RECT clipRc{};
    static_cast<void>(GDI::InvokeGetClipBoxImpl(dc.Dc(), &clipRc));
    EXPECT_NE(GDI::InvokeRestoreDCImpl(dc.Dc(), saved).value_or(0), 0);

    // B. Palette, ColorSpace, DIBitmap, DiscardableBitmap, PolyPolygonRgn, CreateIC
    HPALETTE hHtPal = GDI::InvokeCreateHalftonePalette(dc.Dc()).value_or(nullptr);
    ASSERT_NE(hHtPal, nullptr);
    ::DeleteObject(hHtPal);

    LOGCOLORSPACEW lcs{};
    lcs.lcsSignature = LCS_SIGNATURE;
    lcs.lcsVersion = 0x400U;
    lcs.lcsSize = sizeof(lcs);
    lcs.lcsCSType = LCS_sRGB;
    lcs.lcsIntent = LCS_GM_IMAGES;
    HCOLORSPACE hCs = GDI::InvokeCreateColorSpaceW(&lcs).value_or(nullptr);
    if (hCs != nullptr)
    {
        EXPECT_NE(GDI::InvokeDeleteColorSpace(hCs).value_or(0), 0);
    }
    static_cast<void>(GDI::InvokeGetColorSpace(dc.Dc()));

    HBITMAP hDisc = GDI::InvokeCreateDiscardableBitmap(dc.Dc(), 8, 8).value_or(nullptr);
    ASSERT_NE(hDisc, nullptr);
    ::DeleteObject(hDisc);

    std::array<POINT, 6> ppPts = { POINT{ 0, 0 }, POINT{ 10, 0 }, POINT{ 10, 10 }, POINT{ 20, 20 }, POINT{ 30, 20 }, POINT{ 30, 30 } };
    std::array<std::int32_t, 2> ppCnts = { 3, 3 };
    HRGN hPpRgn = GDI::InvokeCreatePolyPolygonRgn(ppPts.data(), ppCnts.data(), 2, WINDING).value_or(nullptr);
    ASSERT_NE(hPpRgn, nullptr);
    ::DeleteObject(hPpRgn);

    HDC hIc = GDI::InvokeCreateICW(L"DISPLAY", nullptr, nullptr, nullptr).value_or(nullptr);
    if (hIc != nullptr)
    {
        ::DeleteDC(hIc);
    }
    HDC hIcA = GDI::InvokeCreateICA("DISPLAY", nullptr, nullptr, nullptr).value_or(nullptr);
    if (hIcA != nullptr)
    {
        ::DeleteDC(hIcA);
    }

    // C. Char widths, Text extents, Character placement, Font/Object enumeration
    std::array<std::int32_t, 4> cwA{};
    EXPECT_NE(GDI::InvokeGetCharWidthA(dc.Dc(), 'A', 'D', cwA.data()).value_or(0), 0);
    EXPECT_NE(GDI::InvokeGetCharWidth32A(dc.Dc(), 'A', 'D', cwA.data()).value_or(0), 0);
    EXPECT_NE(GDI::InvokeGetCharWidthW(dc.Dc(), L'A', L'D', cwA.data()).value_or(0), 0);
    std::array<float, 4> cwf{};
    EXPECT_NE(GDI::InvokeGetCharWidthFloatA(dc.Dc(), 'A', 'D', cwf.data()).value_or(0), 0);
    EXPECT_NE(GDI::InvokeGetCharWidthFloatW(dc.Dc(), L'A', L'D', cwf.data()).value_or(0), 0);
    std::array<ABCFLOAT, 4> abcf{};
    static_cast<void>(GDI::InvokeGetCharABCWidthsFloatA(dc.Dc(), 'A', 'D', abcf.data()));
    static_cast<void>(GDI::InvokeGetCharABCWidthsFloatW(dc.Dc(), L'A', L'D', abcf.data()));
    SIZE teA{};
    EXPECT_NE(GDI::InvokeGetTextExtentPointA(dc.Dc(), "CBNT", 4, &teA).value_or(0), 0);
    EXPECT_GT(teA.cx, 0);
    SIZE teW{};
    EXPECT_NE(GDI::InvokeGetTextExtentPointW(dc.Dc(), L"CBNT", 4, &teW).value_or(0), 0);
    EXPECT_EQ(teW.cx, teA.cx);

    std::array<char, 16> gcpOutA{};
    std::array<std::uint32_t, 16> gcpOrdA{};
    std::array<std::int32_t, 16> gcpDxA{};
    LocalGcpResultsA gcpA{};
    gcpA.lStructSize = sizeof(gcpA);
    gcpA.lpOutString = gcpOutA.data();
    gcpA.lpOrder = gcpOrdA.data();
    gcpA.lpDx = gcpDxA.data();
    gcpA.nGlyphs = 16U;
    EXPECT_NE(GDI::InvokeGetCharacterPlacementA(dc.Dc(), "Hello", 5, 0, &gcpA, 0U).value_or(0U), 0U);
    EXPECT_GT(gcpDxA[0], 0);
    std::array<wchar_t, 16> gcpOutW{};
    std::array<std::uint32_t, 16> gcpOrdW{};
    std::array<std::int32_t, 16> gcpDxW{};
    LocalGcpResultsW gcpW{};
    gcpW.lStructSize = sizeof(gcpW);
    gcpW.lpOutString = gcpOutW.data();
    gcpW.lpOrder = gcpOrdW.data();
    gcpW.lpDx = gcpDxW.data();
    gcpW.nGlyphs = 16U;
    EXPECT_NE(GDI::InvokeGetCharacterPlacementW(dc.Dc(), L"Hello", 5, 0, &gcpW, 0U).value_or(0U), 0U);
    EXPECT_GT(gcpDxW[0], 0);

    std::uint32_t fCntA = 0U;
    static_cast<void>(GDI::InvokeEnumFontFamiliesA(dc.Dc(), nullptr, std::bit_cast<void*>(&CountFontCallbackA), std::bit_cast<std::intptr_t>(&fCntA)));
    EXPECT_GT(fCntA, 0U);
    std::uint32_t fCntW = 0U;
    static_cast<void>(GDI::InvokeEnumFontFamiliesW(dc.Dc(), nullptr, std::bit_cast<void*>(&CountFontCallbackW), std::bit_cast<std::intptr_t>(&fCntW)));
    EXPECT_GT(fCntW, 0U);
    std::uint32_t oCnt = 0U;
    static_cast<void>(GDI::InvokeEnumObjects(dc.Dc(), OBJ_PEN, std::bit_cast<void*>(&CountObjCallback), std::bit_cast<std::intptr_t>(&oCnt)));
    EXPECT_GT(oCnt, 0U);

    // D. MetaFile (WMF) & Enhanced MetaFile (EMF) record, enum, play, copy, delete
    HDC hWmfDc = GDI::InvokeCreateMetaFileW(nullptr).value_or(nullptr);
    if (hWmfDc != nullptr)
    {
        EXPECT_NE(GDI::InvokeRectangleImpl(hWmfDc, 0, 0, 16, 16).value_or(0), 0);
        HMETAFILE hWmf = GDI::InvokeCloseMetaFile(hWmfDc).value_or(nullptr);
        ASSERT_NE(hWmf, nullptr);
        HMETAFILE hWmfCopy = GDI::InvokeCopyMetaFileW(hWmf, nullptr).value_or(nullptr);
        if (hWmfCopy != nullptr)
        {
            EXPECT_NE(GDI::InvokePlayMetaFile(dc.Dc(), hWmfCopy).value_or(0), 0);
            std::uint32_t wmfRecs = 0U;
            static_cast<void>(GDI::InvokeEnumMetaFile(dc.Dc(), hWmfCopy, std::bit_cast<void*>(&CountWmfCallback), std::bit_cast<std::intptr_t>(&wmfRecs)));
            EXPECT_GT(wmfRecs, 0U);
            EXPECT_NE(GDI::InvokeDeleteMetaFile(hWmfCopy).value_or(0), 0);
        }
        EXPECT_NE(GDI::InvokeDeleteMetaFile(hWmf).value_or(0), 0);
    }

    RECT emfRc{ 0, 0, 1000, 1000 };
    HDC hEmfDc = GDI::InvokeCreateEnhMetaFileA(dc.Dc(), nullptr, &emfRc, "CBNT\0Test\0").value_or(nullptr);
    if (hEmfDc != nullptr)
    {
        const std::uint8_t commentBytes[4] = { 0x43, 0x42, 0x4E, 0x54 };
        static_cast<void>(GDI::InvokeGdiComment(hEmfDc, 4U, commentBytes));
        EXPECT_NE(GDI::InvokeRectangleImpl(hEmfDc, 0, 0, 20, 20).value_or(0), 0);
        HENHMETAFILE hEmf = ::CloseEnhMetaFile(hEmfDc);
        ASSERT_NE(hEmf, nullptr);
        std::array<char, 64> emfDesc{};
        EXPECT_GT(GDI::InvokeGetEnhMetaFileDescriptionA(hEmf, 64U, emfDesc.data()).value_or(0U), 0U);
        EXPECT_GT(GDI::InvokeGetWinMetaFileBits(hEmf, 0U, nullptr, MM_ANISOTROPIC, dc.Dc()).value_or(0U), 0U);
        std::uint32_t emfRecs = 0U;
        RECT playRc{ 0, 0, 32, 32 };
        EXPECT_NE(GDI::InvokeEnumEnhMetaFile(dc.Dc(), hEmf, std::bit_cast<void*>(&CountEmfCallback), &emfRecs, &playRc).value_or(0), 0);
        EXPECT_GT(emfRecs, 0U);
        HENHMETAFILE hEmfCopy = GDI::InvokeCopyEnhMetaFileA(hEmf, nullptr).value_or(nullptr);
        if (hEmfCopy != nullptr) ::DeleteEnhMetaFile(hEmfCopy);
        ::DeleteEnhMetaFile(hEmf);
    }

    // E. Safe internal Gdi* helpers (GdiQueryTable returns nullptr on modern Win10/11 due to user-mode handle table hardening)
    EXPECT_TRUE(GDI::InvokeGdiQueryTable().has_value());
    EXPECT_NE(GDI::InvokeGdiValidateHandle(std::bit_cast<std::uintptr_t>(dc.Dc())).value_or(0), 0);
    EXPECT_EQ(GDI::InvokeGdiIsMetaFileDC(dc.Dc()).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeGdiIsScreenDC(dc.Dc()).value_or(1U), 0U);
    static_cast<void>(GDI::InvokeGdiIsUMPDSandboxingEnabled());
    static_cast<void>(GDI::InvokeAnyLinkedFonts());
    static_cast<void>(GDI::InvokeFontIsLinked(dc.Dc()));
    std::int32_t charCy = 0;
    EXPECT_GT(GDI::InvokeGdiGetCharDimensions(dc.Dc(), nullptr, &charCy).value_or(0), 0);
    EXPECT_GT(charCy, 0);
    std::uint32_t ddaPts = 0U;
    EXPECT_NE(GDI::InvokeLineDDA(0, 0, 8, 8, std::bit_cast<void*>(&CountLineDdaProc), std::bit_cast<std::intptr_t>(&ddaPts)).value_or(0), 0);
    EXPECT_GE(ddaPts, 8U);
    EXPECT_TRUE(GDI::InvokeLpkPresent().has_value());
}

// ============================================================================
// 3. User32: Headless HWND_MESSAGE, DeferWindowPos, Draw, Menu, Enum, Display, Char
// ============================================================================
TEST(Func_CapUser32, HeadlessWindowDeferPosDrawMenuEnumDisplayAndCharApis)
{
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    HWND hwnd = msgWin.Get();

    // A. Window & Class & Property & DeferWindowPos & Message queries
#if defined(_WIN64)
    EXPECT_NE(U32::InvokeGetClassLongPtrW(hwnd, GCLP_WNDPROC).value_or(0U), 0U);
    EXPECT_NE(U32::InvokeGetClassLongPtrA(hwnd, GCLP_WNDPROC).value_or(0U), 0U);
#else
    static_cast<void>(U32::ResolveGetClassLongPtrW());
    static_cast<void>(U32::ResolveGetClassLongPtrA());
    EXPECT_NE(U32::InvokeGetClassLongW(hwnd, GCL_WNDPROC).value_or(0U), 0U);
    EXPECT_NE(U32::InvokeGetClassLongA(hwnd, GCL_WNDPROC).value_or(0U), 0U);
#endif
    static_cast<void>(U32::InvokeGetClassLongW(hwnd, GCL_STYLE));
    static_cast<void>(U32::InvokeGetClassLongA(hwnd, GCL_STYLE));
    static_cast<void>(U32::InvokeGetClassWord(hwnd, GCW_ATOM));

    EXPECT_NE(::SetPropW(hwnd, L"CbntProp1", std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U))), 0);
    std::uint32_t propCnt = 0U;
    static_cast<void>(U32::InvokeEnumPropsA(hwnd, std::bit_cast<void*>(&PropEnumProcA)));
    static_cast<void>(U32::InvokeEnumPropsW(hwnd, std::bit_cast<void*>(&PropEnumProcW)));
    static_cast<void>(U32::InvokeEnumPropsExA(hwnd, std::bit_cast<void*>(&PropEnumProcExA), std::bit_cast<std::uintptr_t>(&propCnt)));
    EXPECT_GE(propCnt, 1U);
    ::RemovePropW(hwnd, L"CbntProp1");

    HDWP hdwp = U32::InvokeBeginDeferWindowPos(1).value_or(nullptr);
    if (hdwp != nullptr)
    {
        HDWP hdwp2 = U32::InvokeDeferWindowPos(hdwp, hwnd, nullptr, 0, 0, 10, 10, SWP_NOZORDER | SWP_NOACTIVATE).value_or(nullptr);
        if (hdwp2 != nullptr)
        {
            EXPECT_NE(U32::InvokeEndDeferWindowPos(hdwp2).value_or(0), 0);
        }
    }

    EXPECT_NE(U32::InvokeEnableWindow(hwnd, 0).value_or(-1), -1);
    EXPECT_NE(U32::InvokeEnableWindow(hwnd, 1).value_or(-1), -1);
    EXPECT_EQ(U32::InvokeCallWindowProcW(std::bit_cast<void*>(&::DefWindowProcW), hwnd, WM_NULL, 0U, 0).value_or(1), 0);
    EXPECT_EQ(U32::InvokeCallWindowProcA(std::bit_cast<void*>(&::DefWindowProcA), hwnd, WM_NULL, 0U, 0).value_or(1), 0);
    EXPECT_EQ(U32::InvokeDefWindowProcA(hwnd, WM_NULL, 0U, 0).value_or(1), 0);
    MSG nullMsg{};
    nullMsg.hwnd = hwnd;
    nullMsg.message = WM_NULL;
    EXPECT_EQ(U32::InvokeDispatchMessageA(&nullMsg).value_or(1), 0);

    // FindWindow* + EnumWindows + EnumThreadWindows + EnumChildWindows + EnumWindowStations + EnumDesktops
    static_cast<void>(U32::InvokeFindWindowA("NonExistentCbntClass", nullptr));
    static_cast<void>(U32::InvokeFindWindowW(L"NonExistentCbntClass", nullptr));
    static_cast<void>(U32::InvokeFindWindowExA(HWND_MESSAGE, nullptr, nullptr, nullptr));
    static_cast<void>(U32::InvokeFindWindowExW(HWND_MESSAGE, nullptr, nullptr, nullptr));

    std::uint32_t winCnt = 0U;
    static_cast<void>(U32::InvokeEnumWindows(std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&winCnt)));
    std::uint32_t thWinCnt = 0U;
    static_cast<void>(U32::InvokeEnumThreadWindows(::GetCurrentThreadId(), std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&thWinCnt)));
    std::uint32_t chWinCnt = 0U;
    static_cast<void>(U32::InvokeEnumChildWindows(hwnd, std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&chWinCnt)));
    std::uint32_t wsCntA = 0U;
    static_cast<void>(U32::InvokeEnumWindowStationsA(std::bit_cast<void*>(&CountNameCallbackA), std::bit_cast<std::intptr_t>(&wsCntA)));
    std::uint32_t wsCntW = 0U;
    static_cast<void>(U32::InvokeEnumWindowStationsW(std::bit_cast<void*>(&CountNameCallbackW), std::bit_cast<std::intptr_t>(&wsCntW)));
    if (HWINSTA hWs = ::GetProcessWindowStation(); hWs != nullptr)
    {
        std::uint32_t dkA = 0U, dkW = 0U;
        static_cast<void>(U32::InvokeEnumDesktopsA(hWs, std::bit_cast<void*>(&CountNameCallbackA), std::bit_cast<std::intptr_t>(&dkA)));
        static_cast<void>(U32::InvokeEnumDesktopsW(hWs, std::bit_cast<void*>(&CountNameCallbackW), std::bit_cast<std::intptr_t>(&dkW)));
    }
    if (HDESK hDk = ::GetThreadDesktop(::GetCurrentThreadId()); hDk != nullptr)
    {
        std::uint32_t dkW = 0U;
        static_cast<void>(U32::InvokeEnumDesktopWindows(hDk, std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&dkW)));
    }

    // B. Drawing on offscreen ScopedMemoryDc (DrawFocusRect, DrawFrameControl, DrawIcon/Ex, DrawStateA/W, DrawTextExA)
    Fix::ScopedMemoryDc dc(64, 64);
    ASSERT_TRUE(dc.Valid());
    RECT drc{ 2, 2, 48, 24 };
    EXPECT_NE(U32::InvokeDrawFocusRect(dc.Dc(), &drc).value_or(0), 0);
    EXPECT_NE(U32::InvokeDrawFrameControl(dc.Dc(), &drc, DFC_BUTTON, DFCS_BUTTONPUSH).value_or(0), 0);
    char dtStrA[] = "CBNT";
    EXPECT_GT(U32::InvokeDrawTextExA(dc.Dc(), dtStrA, 4, &drc, DT_LEFT | DT_SINGLELINE, nullptr).value_or(0), 0);
    EXPECT_NE(U32::InvokeDrawStateA(dc.Dc(), nullptr, nullptr, std::bit_cast<std::intptr_t>(&dtStrA[0]), 4U, 2, 2, 40, 20, DST_TEXT | DSS_NORMAL).value_or(0), 0);
    wchar_t dtStrW[] = L"CBNT";
    EXPECT_NE(U32::InvokeDrawStateW(dc.Dc(), nullptr, nullptr, std::bit_cast<std::intptr_t>(&dtStrW[0]), 4U, 2, 2, 40, 20, DST_TEXT | DSS_NORMAL).value_or(0), 0);

    std::array<std::uint8_t, 32> andMask{};
    andMask.fill(0xFFU);
    std::array<std::uint8_t, 32> xorMask{};
    HCURSOR hCur = U32::InvokeCreateCursor(::GetModuleHandleW(nullptr), 0, 0, 16, 16, andMask.data(), xorMask.data()).value_or(nullptr);
    ASSERT_NE(hCur, nullptr);
    EXPECT_NE(U32::InvokeDrawIcon(dc.Dc(), 0, 0, hCur).value_or(0), 0);
    EXPECT_NE(U32::InvokeDrawIconEx(dc.Dc(), 16, 0, hCur, 16, 16, 0U, nullptr, DI_NORMAL).value_or(0), 0);
    HANDLE hCopied = U32::InvokeCopyImage(hCur, IMAGE_CURSOR, 16, 16, 0U).value_or(nullptr);
    if (hCopied != nullptr)
    {
        EXPECT_NE(U32::InvokeDestroyCursor(static_cast<HCURSOR>(hCopied)).value_or(0), 0);
    }
    EXPECT_NE(U32::InvokeDestroyCursor(hCur).value_or(0), 0);

    // C. Menu manipulation & queries
    HMENU hMenu = ::CreatePopupMenu();
    ASSERT_NE(hMenu, nullptr);
    EXPECT_NE(::AppendMenuA(hMenu, MF_STRING, 101U, "Item1"), 0);
    EXPECT_NE(::AppendMenuA(hMenu, MF_STRING, 102U, "Item2"), 0);
    EXPECT_NE(U32::InvokeCheckMenuRadioItem(hMenu, 101U, 102U, 101U, MF_BYCOMMAND).value_or(0), 0);
    EXPECT_NE(U32::InvokeChangeMenuA(hMenu, 102U, "Item2Mod", 102U, MF_CHANGE | MF_BYCOMMAND).value_or(0), 0);
    EXPECT_NE(U32::InvokeChangeMenuW(hMenu, 102U, L"Item2Wide", 102U, MF_CHANGE | MF_BYCOMMAND).value_or(0), 0);
    std::array<char, 64> mStrA{};
    EXPECT_GT(U32::InvokeGetMenuStringA(hMenu, 101U, mStrA.data(), 64, MF_BYCOMMAND).value_or(0), 0);
    EXPECT_STREQ(mStrA.data(), "Item1");
    MENUITEMINFOA mii{};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_STATE;
    EXPECT_NE(U32::InvokeGetMenuItemInfoA(hMenu, 101U, 0, &mii).value_or(0), 0);
    MENUINFO mi{};
    mi.cbSize = sizeof(mi);
    mi.fMask = MIM_STYLE;
    EXPECT_NE(U32::InvokeGetMenuInfo(hMenu, &mi).value_or(0), 0);
    EXPECT_GT(U32::InvokeGetMenuCheckMarkDimensions().value_or(0), 0);
    static_cast<void>(U32::InvokeGetMenuDefaultItem(hMenu, 0U, 0U));
    static_cast<void>(U32::InvokeGetMenuContextHelpId(hMenu));
    ::DestroyMenu(hMenu);

    // D. Char/Oem conversion, Popup geometry, System/Display/Clipboard/Input read-only queries
    const char* s1 = "ABC";
    EXPECT_EQ(U32::InvokeCharNextExA(CP_ACP, s1, 0U).value_or(nullptr), s1 + 1);
    EXPECT_EQ(U32::InvokeCharPrevExA(CP_ACP, s1, s1 + 1, 0U).value_or(nullptr), s1);
    std::array<char, 16> oemBuf{};
    EXPECT_NE(U32::InvokeCharToOemBuffA("Hello", oemBuf.data(), 5U).value_or(0), 0);
    EXPECT_NE(U32::InvokeCharToOemBuffW(L"Hello", oemBuf.data(), 5U).value_or(0), 0);

    POINT anchor{ 100, 100 };
    SIZE popSz{ 80, 40 };
    RECT popOut{};
    EXPECT_NE(U32::InvokeCalculatePopupWindowPosition(&anchor, &popSz, TPM_LEFTALIGN | TPM_TOPALIGN, nullptr, &popOut).value_or(0), 0);

    EXPECT_GT(U32::InvokeGetDialogBaseUnits().value_or(0), 0);
    static_cast<void>(U32::InvokeGetAsyncKeyState(VK_SHIFT));
    static_cast<void>(U32::InvokeGetClipboardSequenceNumber());
    static_cast<void>(U32::InvokeGetClipboardOwner());
    static_cast<void>(U32::InvokeGetOpenClipboardWindow());
    static_cast<void>(U32::InvokeGetClipboardViewer());
    static_cast<void>(U32::InvokeGetCapture());
    static_cast<void>(U32::InvokeGetCursor());
    static_cast<void>(U32::InvokeGetMessageExtraInfo());
    POINT pt{};
    static_cast<void>(U32::InvokeGetPhysicalCursorPos(&pt));
    static_cast<void>(U32::InvokeGetCaretPos(&pt));
    RECT clipCur{};
    static_cast<void>(U32::InvokeGetClipCursor(&clipCur));
    CURSORINFO curInfo{};
    curInfo.cbSize = sizeof(curInfo);
    static_cast<void>(U32::InvokeGetCursorInfo(&curInfo));
    std::uint32_t autoRot = 0U;
    static_cast<void>(U32::InvokeGetAutoRotationState(&autoRot));
    std::uint32_t numPaths = 0U, numModes = 0U;
    static_cast<void>(U32::InvokeGetDisplayConfigBufferSizes(QDC_ALL_PATHS, &numPaths, &numModes));
    DISPLAY_DEVICEA ddA{};
    ddA.cb = sizeof(ddA);
    static_cast<void>(U32::InvokeEnumDisplayDevicesA(nullptr, 0U, &ddA, 0U));
    DEVMODEA dmA{};
    dmA.dmSize = sizeof(dmA);
    static_cast<void>(U32::InvokeEnumDisplaySettingsA(nullptr, ENUM_CURRENT_SETTINGS, &dmA));
    static_cast<void>(U32::InvokeEnumDisplaySettingsExA(nullptr, ENUM_CURRENT_SETTINGS, &dmA, 0U));
    DEVMODEW dmW{};
    dmW.dmSize = sizeof(dmW);
    static_cast<void>(U32::InvokeEnumDisplaySettingsExW(nullptr, ENUM_CURRENT_SETTINGS, &dmW, 0U));
    HMONITOR hMon = ::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    if (hMon != nullptr)
    {
        MONITORINFO miA{};
        miA.cbSize = sizeof(miA);
        EXPECT_NE(U32::InvokeGetMonitorInfoA(hMon, &miA).value_or(0), 0);
        MONITORINFO miW{};
        miW.cbSize = sizeof(miW);
        EXPECT_NE(U32::InvokeGetMonitorInfoW(hMon, &miW).value_or(0), 0);
    }
    EXPECT_NE(U32::InvokeGetDpiAwarenessContextForProcess(::GetCurrentProcess()).value_or(nullptr), nullptr);
    EXPECT_NE(U32::InvokeAddClipboardFormatListener(hwnd).value_or(0), 0);
    EXPECT_NE(U32::InvokeRemoveClipboardFormatListener(hwnd).value_or(0), 0);
    std::uint32_t ptrDevCnt = 0U;
    static_cast<void>(U32::InvokeGetPointerDevices(&ptrDevCnt, nullptr));
    EXPECT_NE(U32::InvokeMB_GetString(0U /*IDOK*/).value_or(0U), 0U);
    EXPECT_TRUE(U32::InvokeIsWinEventHookInstalled(EVENT_OBJECT_CREATE).has_value());
}
