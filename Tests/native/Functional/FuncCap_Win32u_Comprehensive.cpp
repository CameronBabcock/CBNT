/// @file FuncCap_Win32u_Comprehensive.cpp
/// @brief Comprehensive multi-flow capability tests for remaining win32u.dll exports:
///        NtGdi* paths, brushes, palettes, color spaces, DIB/bitmap bits, blts, arcs/polys,
///        text/font metrics, client objects, and Eng/DdQuery helpers; NtUser* headless paint,
///        menus, cursors, memory handles, window placement/defer/props/enum, keyboard/input/
///        clipboard/display/DPI/DWM queries; and all 54 Win32uExports.h non-syscall exports
///        (gDispatchTableValues, 7 Build-26340 ABI_Get_* accessors, and 46 retired tombstones).

#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/TestFixtures.h"
#include "../Common/TestHelpers.h"
#include "Native/Win32uComposition.h"
#include "Native/Win32uExports.h"
#include "Native/Win32uGdi.h"
#include "Native/Win32uUser.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

struct LocalUnicodeString
{
    std::uint16_t length;
    std::uint16_t maximumLength;
    wchar_t* buffer;
};

} // namespace

// ============================================================================
// 1. NtGdi* Paths, Brushes, Palettes, Bitmaps, Blts, Text/Font Metrics & Misc
// ============================================================================
TEST(Func_CapWin32u, NtGdiPathsBrushesBitmapsTextAndMetrics)
{
    ScopedMemoryDc dc{ 64, 64 };
    ScopedMemoryDc dc2{ 64, 64 };
    ASSERT_TRUE(dc.Valid());
    ASSERT_TRUE(dc2.Valid());

    // A. Complete Path pipeline (12 syscalls)
    EXPECT_NE(InvokeNtGdiBeginPath(dc.Dc()).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiMoveTo(dc.Dc(), 4, 4, nullptr).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiLineTo(dc.Dc(), 24, 4).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiLineTo(dc.Dc(), 24, 24).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiCloseFigure(dc.Dc()).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiEndPath(dc.Dc()).value_or(0), 0);

    const std::int32_t ptCnt = InvokeNtGdiGetPath(dc.Dc(), nullptr, nullptr, 0).value_or(-1);
    EXPECT_GE(ptCnt, 3);
    if (ptCnt > 0)
    {
        std::vector<POINT> pts(static_cast<std::size_t>(ptCnt));
        std::vector<std::uint8_t> types(static_cast<std::size_t>(ptCnt));
        EXPECT_EQ(InvokeNtGdiGetPath(dc.Dc(), pts.data(), types.data(), ptCnt).value_or(-1), ptCnt);
    }
    EXPECT_NE(InvokeNtGdiFlattenPath(dc.Dc()).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiWidenPath(dc.Dc()).value_or(0), 0);
    HRGN pathRgn = InvokeNtGdiPathToRegion(dc.Dc()).value_or(nullptr);
    ASSERT_NE(pathRgn, nullptr);
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(pathRgn).value_or(0), 0);

    // StrokePath, FillPath, StrokeAndFillPath, SelectClipPath, AbortPath
    auto buildRectPath = [&]()
    {
        EXPECT_NE(InvokeNtGdiBeginPath(dc.Dc()).value_or(0), 0);
        EXPECT_NE(InvokeNtGdiRectangle(dc.Dc(), 6, 6, 26, 26).value_or(0), 0);
        EXPECT_NE(InvokeNtGdiEndPath(dc.Dc()).value_or(0), 0);
    };
    buildRectPath();
    EXPECT_NE(InvokeNtGdiStrokePath(dc.Dc()).value_or(0), 0);
    buildRectPath();
    EXPECT_NE(InvokeNtGdiFillPath(dc.Dc()).value_or(0), 0);
    buildRectPath();
    EXPECT_NE(InvokeNtGdiStrokeAndFillPath(dc.Dc()).value_or(0), 0);
    buildRectPath();
    EXPECT_NE(InvokeNtGdiSelectClipPath(dc.Dc(), RGN_COPY).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiExtSelectClipRgn(dc.Dc(), nullptr, RGN_COPY).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiBeginPath(dc.Dc()).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiAbortPath(dc.Dc()).value_or(0), 0);

    // B. Brushes, Palettes, ColorSpaces, ClientObj, MetafileDC, BitmapBits
    HPALETTE htPal = InvokeNtGdiCreateHalftonePalette(dc.Dc()).value_or(nullptr);
    ASSERT_NE(htPal, nullptr);
    const std::uint32_t nearestIdx = InvokeNtGdiGetNearestPaletteIndex(htPal, RGB(255, 0, 0)).value_or(CLR_INVALID);
    EXPECT_NE(nearestIdx, CLR_INVALID);
    std::array<PALETTEENTRY, 4> palEntries{};
    EXPECT_GT(InvokeNtGdiDoPalette(htPal, 0U, 4U, palEntries.data(), 2U /*GdiPalGetEntries*/, 0).value_or(0U), 0U);
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(htPal).value_or(0), 0);

    EXPECT_NE(InvokeNtGdiGetNearestColor(dc.Dc(), RGB(16, 32, 48)).value_or(CLR_INVALID), CLR_INVALID);
    CbNt::Testing::ExpectValIn(InvokeNtGdiGetSystemPaletteUse(dc.Dc()), { 0ULL, 1ULL, 2ULL, 3ULL }, "InvokeNtGdiGetSystemPaletteUse");

    const ULongPtr hatchBr = InvokeNtGdiCreateHatchBrushInternal(HS_CROSS, RGB(0x40, 0x80, 0xC0), 0).value_or(0U);
    if (hatchBr != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HBRUSH>(hatchBr)).value_or(0), 0);
    }
    HBITMAP patBmp = InvokeNtGdiCreateCompatibleBitmap(dc.Dc(), 8, 8).value_or(nullptr);
    ASSERT_NE(patBmp, nullptr);
    std::array<std::uint8_t, 256> bmpBits{};
    const std::int32_t gotBits = InvokeNtGdiGetBitmapBits(patBmp, static_cast<std::int32_t>(bmpBits.size()), bmpBits.data()).value_or(0);
    EXPECT_GT(gotBits, 0);
    bmpBits[0] = 0x5AU;
    EXPECT_EQ(InvokeNtGdiSetBitmapBits(patBmp, static_cast<std::uint32_t>(gotBits), bmpBits.data()).value_or(0), gotBits);
    const ULongPtr patBr = InvokeNtGdiCreatePatternBrushInternal(patBmp, 0U, 0U).value_or(0U);
    if (patBr != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<HBRUSH>(patBr)).value_or(0), 0);
    }
    EXPECT_NE(InvokeNtGdiDeleteObjectApp(patBmp).value_or(0), 0);

    LOGCOLORSPACEW lcs{};
    lcs.lcsSignature = LCS_SIGNATURE;
    lcs.lcsVersion = 0x400U;
    lcs.lcsSize = sizeof(lcs);
    lcs.lcsCSType = LCS_sRGB;
    lcs.lcsIntent = LCS_GM_IMAGES;
    HCOLORSPACE hCs = InvokeNtGdiCreateColorSpace(&lcs).value_or(nullptr);
    if (hCs != nullptr)
    {
        EXPECT_NE(InvokeNtGdiDeleteColorSpace(hCs).value_or(0), 0);
    }

    const ULongPtr cliObj = InvokeNtGdiCreateClientObj(0x00060000U /*LO_METAFILE16_TYPE*/).value_or(0U);
    if (cliObj != 0U)
    {
        EXPECT_NE(InvokeNtGdiDeleteClientObj(std::bit_cast<NtHandle>(cliObj)).value_or(0U), 0U);
    }
    HDC mfDc = InvokeNtGdiCreateMetafileDC(dc.Dc()).value_or(nullptr);
    if (mfDc != nullptr)
    {
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(mfDc).value_or(0), 0);
    }

    // C. Drawing, Blts, Regions, Transforms, MiterLimit, ColorAdjustment, DC queries
    float miter = 0.0f;
    EXPECT_NE(InvokeNtGdiGetMiterLimit(dc.Dc(), &miter).value_or(0), 0);
    EXPECT_GT(miter, 0.0f);
    float oldMiter = 0.0f;
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiSetMiterLimit(dc.Dc(), 8.0f, &oldMiter), "InvokeNtGdiSetMiterLimit");
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiSetMiterLimit(dc.Dc(), miter, &oldMiter), "InvokeNtGdiSetMiterLimit");

    XFORM xf{};
    EXPECT_NE(InvokeNtGdiGetTransform(dc.Dc(), 0x0203U /*GdiWorldSpaceToPageSpace*/, &xf).value_or(0U), 0U);
    EXPECT_NE(InvokeNtGdiRoundRect(dc.Dc(), 4, 4, 28, 28, 6, 6).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiAngleArc(dc.Dc(), 16, 16, 8U, 0.0f, 90.0f).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiArcInternal(0U /*GdiTypeArc*/, dc.Dc(), 4U, 4U, 28U, 28U, 16U, 4U, 4U, 16U).value_or(0U), 0U);

    std::array<POINT, 3> pdPts = { POINT{ 2, 2 }, POINT{ 20, 2 }, POINT{ 20, 20 } };
    std::array<std::uint8_t, 3> pdTypes = { PT_MOVETO, PT_LINETO, PT_LINETO };
    EXPECT_NE(InvokeNtGdiPolyDraw(dc.Dc(), pdPts.data(), pdTypes.data(), 3).value_or(0), 0);

    HRGN opRgn = ::CreateRectRgn(2, 2, 18, 18);
    ASSERT_NE(opRgn, nullptr);
    HBRUSH fillBr = ::CreateSolidBrush(RGB(0x22, 0x44, 0x66));
    ASSERT_NE(fillBr, nullptr);
    EXPECT_NE(InvokeNtGdiFillRgn(dc.Dc(), opRgn, fillBr).value_or(0), 0);
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiFrameRgn(dc.Dc(), opRgn, fillBr, 1, 1), "InvokeNtGdiFrameRgn");
    EXPECT_NE(InvokeNtGdiInvertRgn(dc.Dc(), opRgn).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiOffsetClipRgn(dc.Dc(), 0, 0).value_or(ERROR), ERROR);
    ::DeleteObject(fillBr);
    ::DeleteObject(opRgn);

    EXPECT_NE(InvokeNtGdiStretchBlt(dc2.Dc(), 0U, 0U, 32U, 32U, dc.Dc(), 0U, 0U, 32U, 32U, SRCCOPY, 0U).value_or(0U), 0U);
    BLENDFUNCTION bf{ AC_SRC_OVER, 0, 255, 0 };
    std::uint32_t bfPacked = 0U;
    std::memcpy(&bfPacked, &bf, sizeof(bfPacked));
    EXPECT_NE(InvokeNtGdiAlphaBlend(dc2.Dc(), 0, 0, 16, 16, dc.Dc(), 0, 0, 16, 16, bfPacked, nullptr).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiTransparentBlt(dc2.Dc(), 0, 0, 16, 16, dc.Dc(), 0, 0, 16, 16, RGB(0, 0, 0)).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiMaskBlt(dc2.Dc(), 0U, 0U, 16U, 16U, dc.Dc(), 0U, 0U, nullptr, 0U, 0U, SRCCOPY, 0U).value_or(0U), 0U);
    std::array<POINT, 3> plgPts = { POINT{ 0, 0 }, POINT{ 16, 0 }, POINT{ 0, 16 } };
    EXPECT_NE(InvokeNtGdiPlgBlt(dc2.Dc(), plgPts.data(), dc.Dc(), 0U, 0U, 16U, 16U, nullptr, 0U, 0U, 0U).value_or(0U), 0U);
    CbNt::Testing::ExpectBoolFlag(InvokeNtGdiExtFloodFill(dc.Dc(), 8, 8, RGB(0, 0, 0), FLOODFILLSURFACE), "InvokeNtGdiExtFloodFill");

    std::array<TRIVERTEX, 2> verts{};
    verts[0] = { 0, 0, 0xFFFFU, 0U, 0U, 0xFFFFU };
    verts[1] = { 16, 16, 0U, 0U, 0xFFFFU, 0xFFFFU };
    GRADIENT_RECT gRect{ 0U, 1U };
    EXPECT_NE(InvokeNtGdiGradientFill(dc2.Dc(), verts.data(), 2U, &gRect, 1U, GRADIENT_FILL_RECT_H).value_or(0), 0);

    SIZE oldExt{};
    EXPECT_NE(InvokeNtGdiScaleViewportExtEx(dc.Dc(), 1, 1, 1, 1, &oldExt).value_or(0), 0);
    EXPECT_NE(InvokeNtGdiScaleWindowExtEx(dc.Dc(), 1, 1, 1, 1, &oldExt).value_or(0), 0);
    COLORADJUSTMENT ca{};
    ca.caSize = sizeof(ca);
    if (InvokeNtGdiGetColorAdjustment(dc.Dc(), &ca).value_or(0) != 0)
    {
        EXPECT_NE(InvokeNtGdiSetColorAdjustment(dc.Dc(), &ca).value_or(0), 0);
    }
    std::uint32_t dcDw = 0U;
    EXPECT_NE(InvokeNtGdiGetDCDword(dc.Dc(), 1U /*GASDDW_MAPMODE*/, &dcDw).value_or(0U), 0U);
    POINT dcPt{};
    EXPECT_NE(InvokeNtGdiGetDCPoint(dc.Dc(), 1U /*GdiGetViewPortOrg*/, &dcPt).value_or(0U), 0U);
    PIXELFORMATDESCRIPTOR pfd{};
    { const auto pf = InvokeNtGdiDescribePixelFormat(dc.Dc(), 1, sizeof(pfd), &pfd); ASSERT_TRUE(pf.has_value()) << "InvokeNtGdiDescribePixelFormat"; EXPECT_GE(*pf, 0); EXPECT_LT(*pf, 4096); }

    // D. Text & Font metrics syscalls (TMW_INTERNAL size = 68 bytes)
    std::array<std::uint8_t, 256> tmwBuf{};
    EXPECT_NE(InvokeNtGdiGetTextMetricsW(dc.Dc(), tmwBuf.data(), 68U).value_or(0U), 0U);
    SIZE txtSz{};
    EXPECT_NE(InvokeNtGdiGetTextExtent(dc.Dc(), L"CBNT", 4U, &txtSz, 0U).value_or(0U), 0U);
    EXPECT_GT(txtSz.cx, 0);
    std::int32_t fitCnt = 0;
    std::array<std::int32_t, 8> dxBuf{};
    EXPECT_NE(InvokeNtGdiGetTextExtentExW(dc.Dc(), L"CBNT", 4U, 200U, &fitCnt, dxBuf.data(), &txtSz, 0U).value_or(0U), 0U);
    EXPECT_EQ(fitCnt, 4);
    std::array<std::int32_t, 4> cwBuf{};
    EXPECT_NE(InvokeNtGdiGetCharWidthW(dc.Dc(), L'A', 4U, nullptr, 1U /*GCW_WIN3*/, cwBuf.data()).value_or(0U), 0U);
    std::array<ABC, 4> abcBuf{};
    CbNt::Testing::ExpectBoolTrue(InvokeNtGdiGetCharABCWidthsW(dc.Dc(), L'A', 4U, nullptr, 1U, abcBuf.data()), "InvokeNtGdiGetCharABCWidthsW");
    FONTSIGNATURE fsig{};
    { const auto cs = InvokeNtGdiGetTextCharsetInfo(dc.Dc(), &fsig, 0U); ASSERT_TRUE(cs.has_value()) << "InvokeNtGdiGetTextCharsetInfo"; EXPECT_GE(*cs, 0); EXPECT_LE(*cs, 255); }
    EXPECT_GT(InvokeNtGdiGetFontUnicodeRanges(dc.Dc(), nullptr).value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(InvokeNtGdiGetFontData(dc.Dc(), 0U, 0U, nullptr, 0U), 0xFFFFFFFFU, "InvokeNtGdiGetFontData");
    LARGE_INTEGER fontFileTime{};
    EXPECT_GT(InvokeNtGdiQueryFonts(nullptr, 0U, &fontFileTime).value_or(0U), 0U);

    // E. Safe misc GDI & DdQuery/Eng syscalls
    CbNt::Testing::ExpectBoolTrue(InvokeNtGdiInit(), "InvokeNtGdiInit");
    CbNt::Testing::ExpectValNe(InvokeNtGdiInit2(), 0ULL, "InvokeNtGdiInit2");
    CbNt::Testing::ExpectValNe(InvokeNtGdiDdQueryVisRgnUniqueness(), 0ULL, "InvokeNtGdiDdQueryVisRgnUniqueness");
    std::array<std::uint32_t, 4> engPalColors = { 0x000000U, 0xFF0000U, 0x00FF00U, 0x0000FFU };
    const ULongPtr engPal = InvokeNtGdiEngCreatePalette(1U /*PAL_INDEXED*/, 4U, engPalColors.data(), 0U, 0U, 0U).value_or(0U);
    if (engPal != 0U)
    {
        CbNt::Testing::ExpectBoolTrue(InvokeNtGdiEngDeletePalette(std::bit_cast<HPALETTE>(engPal)), "InvokeNtGdiEngDeletePalette");
    }
}

// ============================================================================
// 2. NtUser* Headless Window, Paint, Menus, Cursors, Input, Display & DWM
// ============================================================================
TEST(Func_CapWin32u, NtUserHeadlessWindowPaintMenusCursorsInputDisplayAndDwm)
{
    ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    HWND hwnd = msgWin.Get();

    // A. Paint, DC, Region, Window placement/position/defer/props/enum
    PAINTSTRUCT ps{};
    HDC paintDc = InvokeNtUserBeginPaint(hwnd, &ps).value_or(nullptr);
    if (paintDc != nullptr)
    {
        EXPECT_NE(InvokeNtUserEndPaint(hwnd, &ps).value_or(0), 0);
    }
    HDC wndDc = InvokeNtUserGetWindowDC(hwnd).value_or(nullptr);
    if (wndDc != nullptr)
    {
        EXPECT_NE(InvokeNtUserReleaseDC(wndDc).value_or(0), 0);
    }
    HDC dcEx = InvokeNtUserGetDCEx(hwnd, nullptr, DCX_CACHE).value_or(nullptr);
    if (dcEx != nullptr)
    {
        EXPECT_NE(InvokeNtUserReleaseDC(dcEx).value_or(0), 0);
    }
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserInvalidateRgn(hwnd, nullptr, 0), "InvokeNtUserInvalidateRgn");
    EXPECT_NE(InvokeNtUserRedrawWindow(hwnd, nullptr, nullptr, RDW_NOERASE).value_or(0), 0);
    HRGN wndRgn = ::CreateRectRgn(0, 0, 1, 1);
    ASSERT_NE(wndRgn, nullptr);
    CbNt::Testing::ExpectValIn(InvokeNtUserGetWindowRgnEx(hwnd, wndRgn, 0U), { 0ULL, 1ULL, 2ULL, 3ULL }, "InvokeNtUserGetWindowRgnEx");
    ::DeleteObject(wndRgn);

    CbNt::Testing::ExpectBoolFlag(InvokeNtUserShowWindow(hwnd, SW_HIDE), "InvokeNtUserShowWindow");
    EXPECT_NE(InvokeNtUserMoveWindow(hwnd, 0, 0, 16, 16, 0).value_or(0), 0);
    EXPECT_NE(InvokeNtUserSetWindowPos(hwnd, nullptr, 0, 0, 16, 16, SWP_NOACTIVATE | SWP_NOZORDER).value_or(0), 0);
    HDWP hdwp = InvokeNtUserBeginDeferWindowPos(1).value_or(nullptr);
    ASSERT_NE(hdwp, nullptr);
    const ULongPtr dwp2 = InvokeNtUserDeferWindowPosAndBand(hdwp, hwnd, nullptr, 0, 0, 16U, 16U, SWP_NOACTIVATE | SWP_NOZORDER, 0U, 0U).value_or(0U);
    EXPECT_NE(dwp2, 0U);
    if (dwp2 != 0U)
    {
        EXPECT_NE(InvokeNtUserEndDeferWindowPosEx(std::bit_cast<NtHandle>(dwp2), 0U).value_or(0), 0);
    }

    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    EXPECT_NE(InvokeNtUserGetWindowPlacement(hwnd, &wp).value_or(0), 0);
    EXPECT_NE(InvokeNtUserGetAncestor(hwnd, GA_ROOT).value_or(nullptr), nullptr);
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserIsTopLevelWindow(hwnd), "InvokeNtUserIsTopLevelWindow");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserIsChildWindowDpiMessageEnabled(hwnd), "InvokeNtUserIsChildWindowDpiMessageEnabled");
    std::array<wchar_t, 64> wndTxt{};
    CbNt::Testing::ExpectValNe(InvokeNtUserInternalGetWindowText(hwnd, wndTxt.data(), static_cast<std::int32_t>(wndTxt.size())), 0ULL, "InvokeNtUserInternalGetWindowText");
    TITLEBARINFO tbi{};
    tbi.cbSize = sizeof(tbi);
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetTitleBarInfo(hwnd, &tbi), "InvokeNtUserGetTitleBarInfo");
    std::uint32_t lwaKey = 0U, lwaFlags = 0U;
    std::uint8_t lwaAlpha = 0U;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetLayeredWindowAttributes(hwnd, &lwaKey, &lwaAlpha, &lwaFlags), "InvokeNtUserGetLayeredWindowAttributes");
    std::uint32_t affinity = 0U;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetWindowDisplayAffinity(hwnd, &affinity), "InvokeNtUserGetWindowDisplayAffinity");
    const ULongPtr hProc = InvokeNtUserGetWindowProcessHandle(hwnd, PROCESS_QUERY_LIMITED_INFORMATION).value_or(0U);
    if (hProc != 0U)
    {
        ::CloseHandle(std::bit_cast<HANDLE>(hProc));
    }

    // BuildPropList, BuildHwndList, BuildNameList, PostMessage, PeekMessage
    std::uint32_t propOut = 0U;
    CbNt::Testing::ExpectNtErr(InvokeNtUserBuildPropList(hwnd, 0U, &propOut, 0U), "InvokeNtUserBuildPropList");
    std::array<HWND, 16> hwndList{};
    std::uint32_t hwndNeeded = 0U;
    CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtUserBuildHwndList(nullptr, nullptr, 0, 0, ::GetCurrentThreadId(), static_cast<std::uint32_t>(hwndList.size()), hwndList.data(), &hwndNeeded), "InvokeNtUserBuildHwndList");
    HWINSTA winsta = InvokeNtUserGetProcessWindowStation().value_or(nullptr);
    if (winsta != nullptr)
    {
        std::array<std::uint8_t, 256> nameBuf{};
        std::uint32_t nameNeeded = 0U;
        CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtUserBuildNameList(winsta, nameBuf.size(), nameBuf.data(), &nameNeeded), "InvokeNtUserBuildNameList");
    }
    EXPECT_NE(InvokeNtUserPostMessage(hwnd, WM_APP + 0x22U, 0x1234U, 0x5678).value_or(0), 0);
    MSG peekMsg{};
    EXPECT_NE(InvokeNtUserPeekMessage(&peekMsg, hwnd, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(WM_APP + 0x22U)), std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(WM_APP + 0x22U)), PM_REMOVE, nullptr).value_or(0U), 0U);
    EXPECT_EQ(peekMsg.wParam, 0x1234U);

    // B. Popup menu, system menu, menu queries, empty cursor object, mem handle
    HMENU hPopup = InvokeNtUserCreatePopupMenu().value_or(nullptr);
    ASSERT_NE(hPopup, nullptr);
    { const auto mi = InvokeNtUserGetMenuIndex(hPopup, nullptr); ASSERT_TRUE(mi.has_value()) << "InvokeNtUserGetMenuIndex"; EXPECT_TRUE(*mi == 0xFFFFFFFFULL || *mi == static_cast<std::uintptr_t>(-1) || *mi < 4096ULL); }
    RECT miRc{};
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetMenuItemRect(hwnd, hPopup, 0U, &miRc), "InvokeNtUserGetMenuItemRect");
    CbNt::Testing::ExpectValEq(InvokeNtUserMenuItemFromPoint(hwnd, hPopup, POINT{ 0, 0 }), ~0ULL, "InvokeNtUserMenuItemFromPoint");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserHiliteMenuItem(hwnd, hPopup, 0U, MF_BYPOSITION | MF_UNHILITE), "InvokeNtUserHiliteMenuItem");
    EXPECT_NE(InvokeNtUserDestroyMenu(hPopup).value_or(0), 0);
    { const auto sm = InvokeNtUserGetSystemMenu(hwnd, 0); ASSERT_TRUE(sm.has_value()) << "InvokeNtUserGetSystemMenu"; EXPECT_TRUE(*sm == nullptr || ::IsMenu(*sm) != FALSE); }
    MENUBARINFO mbi{};
    mbi.cbSize = sizeof(mbi);
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetMenuBarInfo(hwnd, OBJID_MENU, 0, &mbi), "InvokeNtUserGetMenuBarInfo");

    const ULongPtr hCur = InvokeNtUserCreateEmptyCursorObject(0U).value_or(0U);
    if (hCur != 0U)
    {
        EXPECT_NE(InvokeNtUserDestroyCursor(std::bit_cast<NtHandle>(hCur), 0U).value_or(0), 0);
    }
    { const auto hc = InvokeNtUserGetCursor(); ASSERT_TRUE(hc.has_value()) << "InvokeNtUserGetCursor"; EXPECT_NE(std::bit_cast<std::uintptr_t>(*hc), static_cast<std::uintptr_t>(-1)); }
    CURSORINFO ci{};
    ci.cbSize = sizeof(ci);
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetCursorInfo(&ci), "InvokeNtUserGetCursorInfo");

    const std::array<std::uint8_t, 8> memPayload = { 'C', 'B', 'N', 'T', 1, 2, 3, 4 };
    const ULongPtr kMem = InvokeNtUserConvertMemHandle(memPayload.data(), static_cast<std::uint32_t>(memPayload.size())).value_or(0U);
    if (kMem != 0U)
    {
        std::array<std::uint8_t, 16> backBuf{};
        std::uint32_t backNeeded = 0U;
        const ULongPtr res = InvokeNtUserCreateLocalMemHandle(std::bit_cast<NtHandle>(kMem), backBuf.data(), static_cast<std::uint32_t>(backBuf.size()), &backNeeded).value_or(static_cast<ULongPtr>(-1));
        if (res == 0U)
        {
            EXPECT_EQ(backNeeded, memPayload.size());
            EXPECT_EQ(std::memcmp(backBuf.data(), memPayload.data(), memPayload.size()), 0);
        }
    }

    // C. Keyboard, Clipboard, RawInput, Pointer, Display, DPI, DWM, SystemParametersInfo
    std::array<std::uint8_t, 256> kbdState{};
    EXPECT_NE(InvokeNtUserGetKeyboardState(kbdState.data()).value_or(0), 0);
    std::array<HKL, 8> kls{};
    { const auto kl = InvokeNtUserGetKeyboardLayoutList(static_cast<std::int32_t>(kls.size()), kls.data()); ASSERT_TRUE(kl.has_value()) << "InvokeNtUserGetKeyboardLayoutList"; EXPECT_GE(*kl, 0); EXPECT_LE(*kl, static_cast<std::int32_t>(kls.size())); }
    HKL hkl = InvokeNtUserGetKeyboardLayout(0U).value_or(nullptr);
    if (hkl != nullptr)
    {
        EXPECT_NE(InvokeNtUserMapVirtualKeyEx('A', MAPVK_VK_TO_VSC, hkl, 0U).value_or(0U), 0U);
        EXPECT_NE(InvokeNtUserVkKeyScanEx(L'a', hkl, 0U).value_or(0U), 0U);
    }
    std::array<wchar_t, 16> klName{};
    LocalUnicodeString klUs{ 0U, static_cast<std::uint16_t>(klName.size() * sizeof(wchar_t)), klName.data() };
    EXPECT_NE(InvokeNtUserGetKeyboardLayoutName(std::bit_cast<wchar_t*>(&klUs)).value_or(0), 0);
    EXPECT_NE(klName[0], L'\0');
    std::array<wchar_t, 32> keyName{};
    CbNt::Testing::ExpectBoolTrue(InvokeNtUserGetKeyNameText(0x001E0001, keyName.data(), static_cast<std::int32_t>(keyName.size())), "InvokeNtUserGetKeyNameText");

    RECT clipRc{};
    EXPECT_NE(InvokeNtUserGetClipCursor(&clipRc).value_or(0), 0);
    { const auto mp = InvokeNtUserGetMessagePos(); ASSERT_TRUE(mp.has_value()) << "InvokeNtUserGetMessagePos"; EXPECT_EQ(*mp, ::GetMessagePos()); }
    POINT caretPt{};
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetCaretPos(&caretPt), "InvokeNtUserGetCaretPos");

    { const auto co = InvokeNtUserGetClipboardOwner(); ASSERT_TRUE(co.has_value()) << "InvokeNtUserGetClipboardOwner"; EXPECT_TRUE(*co == nullptr || ::IsWindow(*co) != FALSE); }
    { const auto ow = InvokeNtUserGetOpenClipboardWindow(); ASSERT_TRUE(ow.has_value()) << "InvokeNtUserGetOpenClipboardWindow"; EXPECT_TRUE(*ow == nullptr || ::IsWindow(*ow) != FALSE); }
    { const auto cf = InvokeNtUserEnumClipboardFormats(0U); ASSERT_TRUE(cf.has_value()) << "InvokeNtUserEnumClipboardFormats"; EXPECT_LE(*cf, 0xFFFFU); }
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserIsClipboardFormatAvailable(CF_UNICODETEXT), "InvokeNtUserIsClipboardFormatAvailable");

    std::uint32_t rawCnt = 0U;
    { const auto ri = InvokeNtUserGetRawInputDeviceList(nullptr, &rawCnt, sizeof(RAWINPUTDEVICELIST)); ASSERT_TRUE(ri.has_value()) << "InvokeNtUserGetRawInputDeviceList"; EXPECT_EQ(*ri, 0ULL); }
    std::uint32_t regRawCnt = 0U;
    { const auto rr = InvokeNtUserGetRegisteredRawInputDevices(nullptr, &regRawCnt, sizeof(RAWINPUTDEVICE)); ASSERT_TRUE(rr.has_value()) << "InvokeNtUserGetRegisteredRawInputDevices"; EXPECT_EQ(*rr, 0U); }
    std::uint32_t ptrCnt = 0U;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetPointerDevices(&ptrCnt, nullptr), "InvokeNtUserGetPointerDevices");

    std::uint32_t rotState = 0U;
    EXPECT_NE(InvokeNtUserGetAutoRotationState(&rotState).value_or(0), 0);
    std::uint32_t rotPref = 0U;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetDisplayAutoRotationPreferences(&rotPref), "InvokeNtUserGetDisplayAutoRotationPreferences");
    WinBool rotScr = 0;
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId(::GetCurrentProcessId(), &rotPref, &rotScr), "InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId");

    EXPECT_GT(InvokeNtUserGetSystemDpiForProcess(nullptr).value_or(0U), 0U);
    std::uint32_t beepEnabled = 0U;
    EXPECT_NE(InvokeNtUserSystemParametersInfo(SPI_GETBEEP, 0U, &beepEnabled, 0U).value_or(0), 0);
    NONCLIENTMETRICSW ncm{};
    ncm.cbSize = sizeof(ncm);
    EXPECT_NE(InvokeNtUserSystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0U, 96U).value_or(0), 0);

    CbNt::Testing::ExpectBoolFlag(InvokeNtUserDwmWindowNotificationsEnabled(0), "InvokeNtUserDwmWindowNotificationsEnabled");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserDwmGetRemoteSessionOcclusionState(), "InvokeNtUserDwmGetRemoteSessionOcclusionState");
    CbNt::Testing::ExpectStatusZeroOrNeg(InvokeNtUserDwmValidateWindow(hwnd, 0U), "InvokeNtUserDwmValidateWindow");
    CbNt::Testing::ExpectBoolFlag(InvokeNtIsOneCoreTransformMode(), "InvokeNtIsOneCoreTransformMode");
    CbNt::Testing::ExpectBoolFlag(InvokeNtUserValidateTimerCallback(0U), "InvokeNtUserValidateTimerCallback");
}

// ============================================================================
// 3. Win32uExports.h: gDispatchTableValues, 7 ABI_Get_* & 46 Tombstones
// ============================================================================
TEST(Func_CapWin32u, Win32uExportsDataAbiAccessorsAndTombstones)
{
    // A. Data export gDispatchTableValues
    const auto disp = ResolvegDispatchTableValues();
    ASSERT_TRUE(disp.has_value());
    EXPECT_NE(*disp, nullptr);

    // B. All 7 ABI_Get_* pure offset accessors: invoke EVERY present accessor live (5 present on Build 26100.6584+, all 7 on Build 26340+)!
    {
        alignas(16) std::array<std::uint8_t, 0x2500> fakeServerInfo{};
        const std::uint32_t fillPattern = 0x11223344U;
        for (std::size_t off = 0U; off + sizeof(fillPattern) <= fakeServerInfo.size(); off += sizeof(fillPattern))
        {
            std::memcpy(fakeServerInfo.data() + off, &fillPattern, sizeof(fillPattern));
        }
        const auto* base = fakeServerInfo.data();
        const auto baseAddr = std::bit_cast<std::uintptr_t>(base);
        const auto endAddr = baseAddr + fakeServerInfo.size();

        const std::uint32_t build = GetVerifiedWindowsBuildNumber();
        const std::uint32_t sentinelExtra = 0x11223344U;
        const std::uint32_t sentinelTopo = 0x55667788U;
        const std::uint64_t sentinelHwnd = 0x0000000000012340ULL;
        if (build >= 26340U)
        {
            std::memcpy(fakeServerInfo.data() + 0x150U, &sentinelExtra, sizeof(sentinelExtra));
            std::memcpy(fakeServerInfo.data() + 0x1D4CU, &sentinelTopo, sizeof(sentinelTopo));
            std::memcpy(fakeServerInfo.data() + 0x1DE0U, &sentinelHwnd, sizeof(sentinelHwnd));
        }

        // 5 accessors present on Build 26100.6584+ and Build 26340+:
        {
            const auto rFg = InvokeABI_Get_ForegroundWindow(base);
            ASSERT_TRUE(rFg.has_value());
            if (build >= 26340U) EXPECT_EQ(std::bit_cast<std::uintptr_t>(*rFg), static_cast<std::uintptr_t>(sentinelHwnd));
            else EXPECT_EQ(std::bit_cast<std::uintptr_t>(*rFg), static_cast<std::uintptr_t>(0x1122334411223344ULL));
        }
        {
            const auto rFn = InvokeABI_Get_apfnClientWorkerNtDll(base);
            ASSERT_TRUE(rFn.has_value());
            const auto addr = std::bit_cast<std::uintptr_t>(*rFn);
            EXPECT_GT(addr, baseAddr);
            EXPECT_LT(addr, endAddr);
            if (build >= 26340U) EXPECT_EQ(*rFn, base + 0x1D50U);
        }
        {
            const auto rExtra = InvokeABI_Get_cbwndExtraInternal(base);
            ASSERT_TRUE(rExtra.has_value());
            EXPECT_EQ(*rExtra, sentinelExtra);
        }
        {
            const auto rTopo = InvokeABI_Get_currentMonitorTopologyId(base);
            ASSERT_TRUE(rTopo.has_value());
            if (build >= 26340U) EXPECT_EQ(*rTopo, sentinelTopo);
            else EXPECT_EQ(*rTopo, fillPattern);
        }
        {
            const auto rTip = InvokeABI_Get_tooltipStrings(base);
            ASSERT_TRUE(rTip.has_value());
            const auto addr = std::bit_cast<std::uintptr_t>(*rTip);
            EXPECT_GT(addr, baseAddr);
            EXPECT_LT(addr, endAddr);
            if (build >= 26340U) EXPECT_EQ(*rTip, base + 0x1BB0U);
        }

        // 2 accessors introduced strictly in Build 26340+:
        if (const auto rDpi = InvokeABI_Get_DpiMetricsArray(base); rDpi.has_value())
        {
            const auto addr = std::bit_cast<std::uintptr_t>(*rDpi);
            EXPECT_GT(addr, baseAddr);
            EXPECT_LT(addr, endAddr);
            if (build >= 26340U) EXPECT_EQ(*rDpi, base + 0x1DE8U);
        }
        else
        {
            EXPECT_EQ(rDpi.error().code, NativeErrorCode::ExportNotFound);
        }
        if (const auto rOem = InvokeABI_Get_OemBitmapSetArray(base); rOem.has_value())
        {
            const auto addr = std::bit_cast<std::uintptr_t>(*rOem);
            EXPECT_GT(addr, baseAddr);
            EXPECT_LT(addr, endAddr);
            if (build >= 26340U) EXPECT_EQ(*rOem, base + 0x2388U);
        }
        else
        {
            EXPECT_EQ(rOem.error().code, NativeErrorCode::ExportNotFound);
        }
    }

    // C. All 46 Win32uExports.h retired tombstones: verify resolution without crashing
    std::uint32_t resolvedTombstones = 0U;
    auto checkTombstone = [&](const auto& res)
    {
        if (res.has_value() && *res != nullptr)
        {
            ++resolvedTombstones;
        }
    };
    checkTombstone(ResolveNtCompositionInputThread());
    checkTombstone(ResolveNtDCompositionGetMaterialProperty());
    checkTombstone(ResolveNtDCompositionSetMaterialProperty());
    checkTombstone(ResolveNtRIMRegisterForInput());
    checkTombstone(ResolveNtUserAllowForegroundActivation());
    checkTombstone(ResolveNtUserCallHwnd());
    checkTombstone(ResolveNtUserCallHwndLock());
    checkTombstone(ResolveNtUserCallHwndLockSafe());
    checkTombstone(ResolveNtUserCallHwndOpt());
    checkTombstone(ResolveNtUserCallHwndParam());
    checkTombstone(ResolveNtUserCallHwndParamLock());
    checkTombstone(ResolveNtUserCallHwndParamLockSafe());
    checkTombstone(ResolveNtUserCallHwndSafe());
    checkTombstone(ResolveNtUserCallNoParam());
    checkTombstone(ResolveNtUserCallOneParam());
    checkTombstone(ResolveNtUserCallTwoParam());
    checkTombstone(ResolveNtUserCanBrokerForceForeground());
    checkTombstone(ResolveNtUserCheckAccessForIntegrityLevel());
    checkTombstone(ResolveNtUserDeferredDesktopRotation());
    checkTombstone(ResolveNtUserDirectedYield());
    checkTombstone(ResolveNtUserEnablePerMonitorMenuScaling());
    checkTombstone(ResolveNtUserForceMaxTouchpadSensitivityForCurrentProcess());
    checkTombstone(ResolveNtUserGetAltTabInfo());
    checkTombstone(ResolveNtUserGetInternalWindowPos());
    checkTombstone(ResolveNtUserGetPrecisionTouchPadConfiguration());
    checkTombstone(ResolveNtUserGetSuppressedWindowActions());
    checkTombstone(ResolveNtUserGrantJobUIRestrictionException());
    checkTombstone(ResolveNtUserInitTask());
    checkTombstone(ResolveNtUserInitializePointerDeviceInjection());
    checkTombstone(ResolveNtUserInitializePointerDeviceInjectionEx());
    checkTombstone(ResolveNtUserInternalStartMoveSize());
    checkTombstone(ResolveNtUserIsQueueAttached());
    checkTombstone(ResolveNtUserPromotePrimaryPointerToDrag());
    checkTombstone(ResolveNtUserQuerySendMessage());
    checkTombstone(ResolveNtUserRegisterPrecisionTouchpadWindow());
    checkTombstone(ResolveNtUserRegisterShellPTPListener());
    checkTombstone(ResolveNtUserRegisterUserHungAppHandlers());
    checkTombstone(ResolveNtUserSetCursorContents());
    checkTombstone(ResolveNtUserSetFallbackForeground());
    checkTombstone(ResolveNtUserSetPrecisionTouchPadConfiguration());
    checkTombstone(ResolveNtUserSetWindowArrangement());
    checkTombstone(ResolveNtUserSuppressWindowActions());
    checkTombstone(ResolveNtUserWOWCleanup());
    checkTombstone(ResolveNtUserWOWModuleUnload());
    checkTombstone(ResolveNtUserWaitForMsgAndEvent());
    checkTombstone(ResolveNtUserYieldTask());

    EXPECT_GT(resolvedTombstones, 0U);
}

} // namespace CbNt::Native::Tests
