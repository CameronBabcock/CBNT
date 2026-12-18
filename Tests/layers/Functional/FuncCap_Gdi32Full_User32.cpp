/// @file FuncCap_Gdi32Full_User32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining gdi32full.dll exports
///        (Uniscribe Script* complex-text shaping pipeline, DIB/Palette/ColorSpace/MetaFile/
///        EnhMetaFile/Font/Glyph/Poly/Arc/FloodFill/Gdi* internal helpers) and user32.dll
///        exports (headless HWND_MESSAGE window/class/prop/defer-pos/enum/draw/menu/icon/
///        cursor/caret/clipboard-query/display-query/keyboard/char APIs).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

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
        ::CbNt::Testing::ExpectBoolTrue(GDI::InvokePlayEnhMetaFileRecord(hdc, htbl, rec, static_cast<std::uint32_t>(nObj)), "PlayEnhMetaFileRecord");
    }
    return 1;
}

std::int32_t CALLBACK CountWmfCallback(HDC hdc, LPHANDLETABLE htbl, LPMETARECORD rec, std::int32_t nObj, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    if (hdc != nullptr && htbl != nullptr && rec != nullptr)
    {
        ::CbNt::Testing::ExpectBoolTrue(GDI::InvokePlayMetaFileRecord(hdc, htbl, rec, static_cast<std::uint32_t>(nObj)), "PlayMetaFileRecord");
    }
    return 1;
}

std::int32_t CALLBACK CountHwndCallback(HWND /*hwnd*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 1;
}

std::int32_t CALLBACK CountNameCallbackA(char* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 1;
}

std::int32_t CALLBACK CountNameCallbackW(wchar_t* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 1;
}

std::int32_t CALLBACK StopHwndCallback(HWND /*hwnd*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 0;
}

std::int32_t CALLBACK StopNameCallbackA(char* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 0;
}

std::int32_t CALLBACK StopNameCallbackW(wchar_t* /*name*/, std::intptr_t lp)
{
    auto* cnt = std::bit_cast<std::uint32_t*>(lp);
    if (cnt != nullptr) ++(*cnt);
    return 0;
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
    const void** pScriptProps = nullptr;
    std::int32_t numScripts = 0;
    ASSERT_EQ(GDI::InvokeScriptGetProperties(&pScriptProps, &numScripts).value_or(-1), 0);
    EXPECT_GT(numScripts, 10);
    EXPECT_NE(pScriptProps, nullptr);

    const wchar_t text[] = L"Hello CBNT 2026";
    constexpr std::int32_t kLen = 15;
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeScriptIsComplex(text, kLen, 1U /*SIC_COMPLEX*/), "InvokeScriptIsComplex");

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
    CbNt::Testing::ExpectValEq(GDI::InvokeScriptGetFontScriptTags(dc.Dc(), &scriptCache, &otItems[0].a, 16, fScriptTags.data(), &cTags), 0ULL, "InvokeScriptGetFontScriptTags");
    std::array<std::uint32_t, 16> fLangTags{};
    CbNt::Testing::ExpectValEq(GDI::InvokeScriptGetFontLanguageTags(dc.Dc(), &scriptCache, &otItems[0].a, scriptTags[0], 16, fLangTags.data(), &cTags), 0ULL, "InvokeScriptGetFontLanguageTags");
    std::array<std::uint32_t, 16> fFeatTags{};
    CbNt::Testing::ExpectValEq(GDI::InvokeScriptGetFontFeatureTags(dc.Dc(), &scriptCache, &otItems[0].a, scriptTags[0], 0x20746664U, 16, fFeatTags.data(), &cTags), 0ULL, "InvokeScriptGetFontFeatureTags");
    EXPECT_EQ(GDI::InvokeScriptFreeCache(&scriptCache).value_or(-1), 0);

    // High-level ScriptString* pipeline (10 exports!)
    void* ssa = nullptr;
    ASSERT_EQ(GDI::InvokeScriptStringAnalyse(dc.Dc(), text, kLen, kLen * 2, -1, 0x000000C0U /*SSA_GLYPHS | SSA_BREAK*/, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &ssa).value_or(-1), 0);
    ASSERT_NE(ssa, nullptr);
    EXPECT_EQ(GDI::InvokeScriptStringValidate(ssa).value_or(-1), 0);
    const auto rSsSize = GDI::InvokeScriptString_pSize(ssa);
    CbNt::Testing::ExpectPtrNonNull(rSsSize, "InvokeScriptString_pSize");
    const auto* pSz = static_cast<const SIZE*>(rSsSize.value_or(nullptr));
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
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGetDCDpiScaleValue(dc.Dc()), "InvokeGetDCDpiScaleValue");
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
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeFloodFill(dc.Dc(), 5, 5, RGB(0x80, 0x10, 0x30)), "InvokeFloodFill");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeExtFloodFill(dc.Dc(), 5, 5, RGB(0x80, 0x10, 0x30), FLOODFILLBORDER), "InvokeExtFloodFill");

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
    CbNt::Testing::ExpectValNe(GDI::InvokeGetClipBoxImpl(dc.Dc(), &clipRc), 0ULL, "InvokeGetClipBoxImpl");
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
    CbNt::Testing::ExpectValNe(GDI::InvokeGetColorSpace(dc.Dc()), 0ULL, "InvokeGetColorSpace");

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
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGetCharABCWidthsFloatA(dc.Dc(), 'A', 'D', abcf.data()), "InvokeGetCharABCWidthsFloatA");
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeGetCharABCWidthsFloatW(dc.Dc(), L'A', L'D', abcf.data()), "InvokeGetCharABCWidthsFloatW");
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
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumFontFamiliesA(dc.Dc(), nullptr, std::bit_cast<void*>(&CountFontCallbackA), std::bit_cast<std::intptr_t>(&fCntA)), 0ULL, "InvokeEnumFontFamiliesA");
    EXPECT_GT(fCntA, 0U);
    std::uint32_t fCntW = 0U;
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumFontFamiliesW(dc.Dc(), nullptr, std::bit_cast<void*>(&CountFontCallbackW), std::bit_cast<std::intptr_t>(&fCntW)), 0ULL, "InvokeEnumFontFamiliesW");
    EXPECT_GT(fCntW, 0U);
    std::uint32_t oCnt = 0U;
    CbNt::Testing::ExpectValEq(GDI::InvokeEnumObjects(dc.Dc(), OBJ_PEN, std::bit_cast<void*>(&CountObjCallback), std::bit_cast<std::intptr_t>(&oCnt)), 0ULL, "InvokeEnumObjects");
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
            CbNt::Testing::ExpectBoolTrue(GDI::InvokeEnumMetaFile(dc.Dc(), hWmfCopy, std::bit_cast<void*>(&CountWmfCallback), std::bit_cast<std::intptr_t>(&wmfRecs)), "InvokeEnumMetaFile");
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
        CbNt::Testing::ExpectBoolTrue(GDI::InvokeGdiComment(hEmfDc, 4U, commentBytes), "InvokeGdiComment");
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
        EXPECT_NE(hEmfCopy, nullptr);
        if (hEmfCopy != nullptr) ::DeleteEnhMetaFile(hEmfCopy);
        ::DeleteEnhMetaFile(hEmf);
    }

    // E. Safe internal Gdi* helpers (GdiQueryTable returns nullptr on modern Win10/11 due to user-mode handle table hardening)
    CbNt::Testing::ExpectPtrNull(GDI::InvokeGdiQueryTable(), "InvokeGdiQueryTable");
    EXPECT_NE(GDI::InvokeGdiValidateHandle(std::bit_cast<std::uintptr_t>(dc.Dc())).value_or(0), 0);
    EXPECT_EQ(GDI::InvokeGdiIsMetaFileDC(dc.Dc()).value_or(1), 0);
    EXPECT_EQ(GDI::InvokeGdiIsScreenDC(dc.Dc()).value_or(1U), 0U);
    {
        const auto rUmpd1 = GDI::InvokeGdiIsUMPDSandboxingEnabled();
        const auto rUmpd2 = GDI::InvokeGdiIsUMPDSandboxingEnabled();
        ASSERT_TRUE(rUmpd1.has_value() && rUmpd2.has_value());
        EXPECT_EQ(*rUmpd1, *rUmpd2);
    }
    CbNt::Testing::ExpectBoolTrue(GDI::InvokeAnyLinkedFonts(), "InvokeAnyLinkedFonts");
    CbNt::Testing::ExpectValEq(GDI::InvokeFontIsLinked(dc.Dc()), 0ULL, "InvokeFontIsLinked");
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
    CbNt::Testing::ExpectValEq(U32::InvokeGetClassLongW(hwnd, GCL_STYLE), 0ULL, "InvokeGetClassLongW");
    CbNt::Testing::ExpectValEq(U32::InvokeGetClassLongA(hwnd, GCL_STYLE), 0ULL, "InvokeGetClassLongA");
    CbNt::Testing::ExpectValNe(U32::InvokeGetClassWord(hwnd, GCW_ATOM), 0ULL, "InvokeGetClassWord");

    EXPECT_NE(::SetPropW(hwnd, L"CbntProp1", std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x0FADE004U))), 0);
    std::uint32_t propCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumPropsA(hwnd, std::bit_cast<void*>(&PropEnumProcA)), "InvokeEnumPropsA");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumPropsW(hwnd, std::bit_cast<void*>(&PropEnumProcW)), "InvokeEnumPropsW");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumPropsExA(hwnd, std::bit_cast<void*>(&PropEnumProcExA), std::bit_cast<std::uintptr_t>(&propCnt)), "InvokeEnumPropsExA");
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
    CbNt::Testing::ExpectPtrNull(U32::InvokeFindWindowA("NonExistentCbntClass", nullptr), "InvokeFindWindowA");
    CbNt::Testing::ExpectPtrNull(U32::InvokeFindWindowW(L"NonExistentCbntClass", nullptr), "InvokeFindWindowW");
    CbNt::Testing::ExpectValNe(U32::InvokeFindWindowExA(HWND_MESSAGE, nullptr, nullptr, nullptr), 0ULL, "InvokeFindWindowExA");
    CbNt::Testing::ExpectValNe(U32::InvokeFindWindowExW(HWND_MESSAGE, nullptr, nullptr, nullptr), 0ULL, "InvokeFindWindowExW");

    std::uint32_t winCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindows(std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&winCnt)), "InvokeEnumWindows");
    // user32!EnumWindows dispatches lpEnumFunc via CFG icall without a null check; exercise early-stop callback instead.
    std::uint32_t winStopCnt = 0U;
    if (winCnt > 0U)
    {
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumWindows(std::bit_cast<void*>(&StopHwndCallback), std::bit_cast<std::intptr_t>(&winStopCnt)), "InvokeEnumWindows[early_stop]");
        EXPECT_EQ(winStopCnt, 1U);
    }
    else
    {
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindows(std::bit_cast<void*>(&StopHwndCallback), std::bit_cast<std::intptr_t>(&winStopCnt)), "InvokeEnumWindows[early_stop_empty]");
        EXPECT_EQ(winStopCnt, 0U);
    }
    std::uint32_t thWinCnt = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumThreadWindows(::GetCurrentThreadId(), std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&thWinCnt)), "InvokeEnumThreadWindows");
    // user32!EnumChildWindows returns FALSE when BuildHwndList returns <= 1 (no children); verify both empty and live-child paths.
    std::uint32_t chEmptyCnt = 0U;
    CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumChildWindows(hwnd, std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&chEmptyCnt)), "InvokeEnumChildWindows[empty]");
    EXPECT_EQ(chEmptyCnt, 0U);
    if (HWND hChild = ::CreateWindowExW(0U, L"STATIC", L"CbntChild", WS_CHILD, 0, 0, 8, 8, hwnd, nullptr, nullptr, nullptr); hChild != nullptr)
    {
        std::uint32_t chWinCnt = 0U;
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumChildWindows(hwnd, std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&chWinCnt)), "InvokeEnumChildWindows[live_child]");
        EXPECT_EQ(chWinCnt, 1U);
        ::DestroyWindow(hChild);
    }
    std::uint32_t wsCntA = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindowStationsA(std::bit_cast<void*>(&CountNameCallbackA), std::bit_cast<std::intptr_t>(&wsCntA)), "InvokeEnumWindowStationsA");
    std::uint32_t wsStopCntA = 0U;
    if (wsCntA > 0U)
    {
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumWindowStationsA(std::bit_cast<void*>(&StopNameCallbackA), std::bit_cast<std::intptr_t>(&wsStopCntA)), "InvokeEnumWindowStationsA[early_stop]");
        EXPECT_EQ(wsStopCntA, 1U);
    }
    else
    {
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindowStationsA(std::bit_cast<void*>(&StopNameCallbackA), std::bit_cast<std::intptr_t>(&wsStopCntA)), "InvokeEnumWindowStationsA[early_stop_empty]");
        EXPECT_EQ(wsStopCntA, 0U);
    }
    std::uint32_t wsCntW = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindowStationsW(std::bit_cast<void*>(&CountNameCallbackW), std::bit_cast<std::intptr_t>(&wsCntW)), "InvokeEnumWindowStationsW");
    std::uint32_t wsStopCntW = 0U;
    if (wsCntW > 0U)
    {
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumWindowStationsW(std::bit_cast<void*>(&StopNameCallbackW), std::bit_cast<std::intptr_t>(&wsStopCntW)), "InvokeEnumWindowStationsW[early_stop]");
        EXPECT_EQ(wsStopCntW, 1U);
    }
    else
    {
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumWindowStationsW(std::bit_cast<void*>(&StopNameCallbackW), std::bit_cast<std::intptr_t>(&wsStopCntW)), "InvokeEnumWindowStationsW[early_stop_empty]");
        EXPECT_EQ(wsStopCntW, 0U);
    }
    if (HWINSTA hWs = ::GetProcessWindowStation(); hWs != nullptr)
    {
        // Session-0 service window stations may deny WINSTA_ENUMDESKTOPS (FALSE + ERROR_ACCESS_DENIED); Session-1 returns TRUE + dk > 0.
        std::uint32_t dkA = 0U, dkW = 0U;
        ::SetLastError(0U);
        const auto rDkA = U32::InvokeEnumDesktopsA(hWs, std::bit_cast<void*>(&CountNameCallbackA), std::bit_cast<std::intptr_t>(&dkA));
        ASSERT_TRUE(rDkA.has_value()) << "InvokeEnumDesktopsA";
        if (*rDkA != 0) { EXPECT_GT(dkA, 0U); } else { EXPECT_EQ(dkA, 0U); EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_ACCESS_DENIED)); }
        ::SetLastError(0U);
        const auto rDkW = U32::InvokeEnumDesktopsW(hWs, std::bit_cast<void*>(&CountNameCallbackW), std::bit_cast<std::intptr_t>(&dkW));
        ASSERT_TRUE(rDkW.has_value()) << "InvokeEnumDesktopsW";
        if (*rDkW != 0) { EXPECT_GT(dkW, 0U); } else { EXPECT_EQ(dkW, 0U); EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_ACCESS_DENIED)); }
    }
    if (HDESK hDk = ::GetThreadDesktop(::GetCurrentThreadId()); hDk != nullptr)
    {
        std::uint32_t dkW = 0U;
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumDesktopWindows(hDk, std::bit_cast<void*>(&CountHwndCallback), std::bit_cast<std::intptr_t>(&dkW)), "InvokeEnumDesktopWindows");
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
    CbNt::Testing::ExpectValIn(U32::InvokeGetMenuDefaultItem(hMenu, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeGetMenuDefaultItem");
    CbNt::Testing::ExpectValEq(U32::InvokeGetMenuContextHelpId(hMenu), 0ULL, "InvokeGetMenuContextHelpId");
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
    CbNt::Testing::ExpectValEq(U32::InvokeGetAsyncKeyState(VK_SHIFT), 0ULL, "InvokeGetAsyncKeyState");
    {
        const auto rSeq1 = U32::InvokeGetClipboardSequenceNumber();
        const auto rSeq2 = U32::InvokeGetClipboardSequenceNumber();
        ASSERT_TRUE(rSeq1.has_value() && rSeq2.has_value());
        EXPECT_LE(*rSeq1, *rSeq2);
        const auto rOwn1 = U32::InvokeGetClipboardOwner();
        const auto rOwn2 = U32::InvokeGetClipboardOwner();
        ASSERT_TRUE(rOwn1.has_value() && rOwn2.has_value());
        EXPECT_EQ(*rOwn1, *rOwn2);
        const auto rOpen1 = U32::InvokeGetOpenClipboardWindow();
        const auto rOpen2 = U32::InvokeGetOpenClipboardWindow();
        ASSERT_TRUE(rOpen1.has_value() && rOpen2.has_value());
        EXPECT_EQ(*rOpen1, *rOpen2);
        const auto rView1 = U32::InvokeGetClipboardViewer();
        const auto rView2 = U32::InvokeGetClipboardViewer();
        ASSERT_TRUE(rView1.has_value() && rView2.has_value());
        EXPECT_EQ(*rView1, *rView2);
    }
    CbNt::Testing::ExpectPtrNull(U32::InvokeGetCapture(), "InvokeGetCapture");
    CbNt::Testing::ExpectPtrNonNull(U32::InvokeGetCursor(), "InvokeGetCursor");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeGetMessageExtraInfo(), "InvokeGetMessageExtraInfo");
    POINT pt{};
    CbNt::Testing::ExpectBoolFlag(U32::InvokeGetPhysicalCursorPos(&pt), "InvokeGetPhysicalCursorPos");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeGetPhysicalCursorPos(nullptr), "InvokeGetPhysicalCursorPos[null]");
    CbNt::Testing::ExpectBoolTrue(U32::InvokeGetCaretPos(&pt), "InvokeGetCaretPos");
    RECT clipCur{};
    CbNt::Testing::ExpectBoolTrue(U32::InvokeGetClipCursor(&clipCur), "InvokeGetClipCursor");
    CURSORINFO curInfo{};
    curInfo.cbSize = sizeof(curInfo);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeGetCursorInfo(&curInfo), "InvokeGetCursorInfo");
    CURSORINFO badCurInfo{};
    CbNt::Testing::ExpectBoolFalse(U32::InvokeGetCursorInfo(&badCurInfo), "InvokeGetCursorInfo[zero_cbsize]");
    std::uint32_t autoRot = 0U;
    CbNt::Testing::ExpectBoolTrue(U32::InvokeGetAutoRotationState(&autoRot), "InvokeGetAutoRotationState");
    std::uint32_t numPaths = 0U, numModes = 0U;
    CbNt::Testing::ExpectValEq(U32::InvokeGetDisplayConfigBufferSizes(QDC_ALL_PATHS, &numPaths, &numModes), 0ULL, "InvokeGetDisplayConfigBufferSizes");
    DISPLAY_DEVICEA ddA{};
    ddA.cb = sizeof(ddA);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplayDevicesA(nullptr, 0U, &ddA, 0U), "InvokeEnumDisplayDevicesA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplayDevicesA(nullptr, 9999U, &ddA, 0U), "InvokeEnumDisplayDevicesA[oob_dev]");
    DEVMODEA dmA{};
    dmA.dmSize = sizeof(dmA);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplaySettingsA(nullptr, ENUM_CURRENT_SETTINGS, &dmA), "InvokeEnumDisplaySettingsA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplaySettingsA("\\\\.\\DISPLAY_CBNT_NO_SUCH_99", ENUM_CURRENT_SETTINGS, &dmA), "InvokeEnumDisplaySettingsA[invalid_dev]");
    CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplaySettingsExA(nullptr, ENUM_CURRENT_SETTINGS, &dmA, 0U), "InvokeEnumDisplaySettingsExA");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplaySettingsExA("\\\\.\\DISPLAY_CBNT_NO_SUCH_99", ENUM_CURRENT_SETTINGS, &dmA, 0U), "InvokeEnumDisplaySettingsExA[invalid_dev]");
    DEVMODEW dmW{};
    dmW.dmSize = sizeof(dmW);
    CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplaySettingsExW(nullptr, ENUM_CURRENT_SETTINGS, &dmW, 0U), "InvokeEnumDisplaySettingsExW");
    CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplaySettingsExW(L"\\\\.\\DISPLAY_CBNT_NO_SUCH_99", ENUM_CURRENT_SETTINGS, &dmW, 0U), "InvokeEnumDisplaySettingsExW[invalid_dev]");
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
    CbNt::Testing::ExpectBoolTrue(U32::InvokeGetPointerDevices(&ptrDevCnt, nullptr), "InvokeGetPointerDevices");
    EXPECT_NE(U32::InvokeMB_GetString(0U /*IDOK*/).value_or(0U), 0U);
    {
        const auto rWeh = U32::InvokeIsWinEventHookInstalled(EVENT_OBJECT_CREATE);
        ASSERT_TRUE(rWeh.has_value()) << "InvokeIsWinEventHookInstalled";
        EXPECT_EQ(*rWeh, ::IsWinEventHookInstalled(EVENT_OBJECT_CREATE));
    }
}
