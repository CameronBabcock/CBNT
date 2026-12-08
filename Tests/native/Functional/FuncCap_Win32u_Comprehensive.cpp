/// @file FuncCap_Win32u_Comprehensive.cpp
/// @brief Comprehensive multi-flow capability tests for remaining win32u.dll exports:
///        NtGdi* paths, brushes, palettes, color spaces, DIB/bitmap bits, blts, arcs/polys,
///        text/font metrics, client objects, and Eng/DdQuery helpers; NtUser* headless paint,
///        menus, cursors, memory handles, window placement/defer/props/enum, keyboard/input/
///        clipboard/display/DPI/DWM queries; and all 54 Win32uExports.h non-syscall exports
///        (gDispatchTableValues, 7 Build-26340 ABI_Get_* accessors, and 46 retired tombstones).

#include <gtest/gtest.h>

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
    static_cast<void>(InvokeNtGdiGetSystemPaletteUse(dc.Dc()));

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
    EXPECT_TRUE(InvokeNtGdiSetMiterLimit(dc.Dc(), 8.0f, &oldMiter).has_value());
    EXPECT_TRUE(InvokeNtGdiSetMiterLimit(dc.Dc(), miter, &oldMiter).has_value());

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
    EXPECT_TRUE(InvokeNtGdiFrameRgn(dc.Dc(), opRgn, fillBr, 1, 1).has_value());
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
    static_cast<void>(InvokeNtGdiExtFloodFill(dc.Dc(), 8, 8, RGB(0, 0, 0), FLOODFILLSURFACE));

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
    static_cast<void>(InvokeNtGdiDescribePixelFormat(dc.Dc(), 1, sizeof(pfd), &pfd));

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
    static_cast<void>(InvokeNtGdiGetCharABCWidthsW(dc.Dc(), L'A', 4U, nullptr, 1U, abcBuf.data()));
    FONTSIGNATURE fsig{};
    static_cast<void>(InvokeNtGdiGetTextCharsetInfo(dc.Dc(), &fsig, 0U));
    EXPECT_GT(InvokeNtGdiGetFontUnicodeRanges(dc.Dc(), nullptr).value_or(0U), 0U);
    static_cast<void>(InvokeNtGdiGetFontData(dc.Dc(), 0U, 0U, nullptr, 0U));
    LARGE_INTEGER fontFileTime{};
    EXPECT_GT(InvokeNtGdiQueryFonts(nullptr, 0U, &fontFileTime).value_or(0U), 0U);

    // E. Safe misc GDI & DdQuery/Eng syscalls
    EXPECT_TRUE(InvokeNtGdiInit().has_value());
    EXPECT_TRUE(InvokeNtGdiInit2().has_value());
    EXPECT_TRUE(InvokeNtGdiDdQueryVisRgnUniqueness().has_value());
    std::array<std::uint32_t, 4> engPalColors = { 0x000000U, 0xFF0000U, 0x00FF00U, 0x0000FFU };
    const ULongPtr engPal = InvokeNtGdiEngCreatePalette(1U /*PAL_INDEXED*/, 4U, engPalColors.data(), 0U, 0U, 0U).value_or(0U);
    if (engPal != 0U)
    {
        static_cast<void>(InvokeNtGdiEngDeletePalette(std::bit_cast<HPALETTE>(engPal)));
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
    static_cast<void>(InvokeNtUserInvalidateRgn(hwnd, nullptr, 0));
    EXPECT_NE(InvokeNtUserRedrawWindow(hwnd, nullptr, nullptr, RDW_NOERASE).value_or(0), 0);
    HRGN wndRgn = ::CreateRectRgn(0, 0, 1, 1);
    ASSERT_NE(wndRgn, nullptr);
    static_cast<void>(InvokeNtUserGetWindowRgnEx(hwnd, wndRgn, 0U));
    ::DeleteObject(wndRgn);

    EXPECT_TRUE(InvokeNtUserShowWindow(hwnd, SW_HIDE).has_value());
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
    EXPECT_TRUE(InvokeNtUserIsTopLevelWindow(hwnd).has_value());
    EXPECT_TRUE(InvokeNtUserIsChildWindowDpiMessageEnabled(hwnd).has_value());
    std::array<wchar_t, 64> wndTxt{};
    static_cast<void>(InvokeNtUserInternalGetWindowText(hwnd, wndTxt.data(), static_cast<std::int32_t>(wndTxt.size())));
    TITLEBARINFO tbi{};
    tbi.cbSize = sizeof(tbi);
    static_cast<void>(InvokeNtUserGetTitleBarInfo(hwnd, &tbi));
    std::uint32_t lwaKey = 0U, lwaFlags = 0U;
    std::uint8_t lwaAlpha = 0U;
    static_cast<void>(InvokeNtUserGetLayeredWindowAttributes(hwnd, &lwaKey, &lwaAlpha, &lwaFlags));
    std::uint32_t affinity = 0U;
    EXPECT_TRUE(InvokeNtUserGetWindowDisplayAffinity(hwnd, &affinity).has_value());
    const ULongPtr hProc = InvokeNtUserGetWindowProcessHandle(hwnd, PROCESS_QUERY_LIMITED_INFORMATION).value_or(0U);
    if (hProc != 0U)
    {
        ::CloseHandle(std::bit_cast<HANDLE>(hProc));
    }

    // BuildPropList, BuildHwndList, BuildNameList, PostMessage, PeekMessage
    std::uint32_t propOut = 0U;
    static_cast<void>(InvokeNtUserBuildPropList(hwnd, 0U, &propOut, 0U));
    std::array<HWND, 16> hwndList{};
    std::uint32_t hwndNeeded = 0U;
    static_cast<void>(InvokeNtUserBuildHwndList(nullptr, nullptr, 0, 0, ::GetCurrentThreadId(), static_cast<std::uint32_t>(hwndList.size()), hwndList.data(), &hwndNeeded));
    HWINSTA winsta = InvokeNtUserGetProcessWindowStation().value_or(nullptr);
    if (winsta != nullptr)
    {
        std::array<std::uint8_t, 256> nameBuf{};
        std::uint32_t nameNeeded = 0U;
        static_cast<void>(InvokeNtUserBuildNameList(winsta, nameBuf.size(), nameBuf.data(), &nameNeeded));
    }
    EXPECT_NE(InvokeNtUserPostMessage(hwnd, WM_APP + 0x22U, 0x1234U, 0x5678).value_or(0), 0);
    MSG peekMsg{};
    EXPECT_NE(InvokeNtUserPeekMessage(&peekMsg, hwnd, std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(WM_APP + 0x22U)), std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(WM_APP + 0x22U)), PM_REMOVE, nullptr).value_or(0U), 0U);
    EXPECT_EQ(peekMsg.wParam, 0x1234U);

    // B. Popup menu, system menu, menu queries, empty cursor object, mem handle
    HMENU hPopup = InvokeNtUserCreatePopupMenu().value_or(nullptr);
    ASSERT_NE(hPopup, nullptr);
    EXPECT_TRUE(InvokeNtUserGetMenuIndex(hPopup, nullptr).has_value());
    RECT miRc{};
    static_cast<void>(InvokeNtUserGetMenuItemRect(hwnd, hPopup, 0U, &miRc));
    static_cast<void>(InvokeNtUserMenuItemFromPoint(hwnd, hPopup, POINT{ 0, 0 }));
    static_cast<void>(InvokeNtUserHiliteMenuItem(hwnd, hPopup, 0U, MF_BYPOSITION | MF_UNHILITE));
    EXPECT_NE(InvokeNtUserDestroyMenu(hPopup).value_or(0), 0);
    static_cast<void>(InvokeNtUserGetSystemMenu(hwnd, 0));
    MENUBARINFO mbi{};
    mbi.cbSize = sizeof(mbi);
    static_cast<void>(InvokeNtUserGetMenuBarInfo(hwnd, OBJID_MENU, 0, &mbi));

    const ULongPtr hCur = InvokeNtUserCreateEmptyCursorObject(0U).value_or(0U);
    if (hCur != 0U)
    {
        EXPECT_NE(InvokeNtUserDestroyCursor(std::bit_cast<NtHandle>(hCur), 0U).value_or(0), 0);
    }
    static_cast<void>(InvokeNtUserGetCursor());
    CURSORINFO ci{};
    ci.cbSize = sizeof(ci);
    static_cast<void>(InvokeNtUserGetCursorInfo(&ci));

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
    EXPECT_TRUE(InvokeNtUserGetKeyboardLayoutList(static_cast<std::int32_t>(kls.size()), kls.data()).has_value());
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
    static_cast<void>(InvokeNtUserGetKeyNameText(0x001E0001, keyName.data(), static_cast<std::int32_t>(keyName.size())));

    RECT clipRc{};
    EXPECT_NE(InvokeNtUserGetClipCursor(&clipRc).value_or(0), 0);
    EXPECT_TRUE(InvokeNtUserGetMessagePos().has_value());
    POINT caretPt{};
    static_cast<void>(InvokeNtUserGetCaretPos(&caretPt));

    EXPECT_TRUE(InvokeNtUserGetClipboardOwner().has_value());
    EXPECT_TRUE(InvokeNtUserGetOpenClipboardWindow().has_value());
    EXPECT_TRUE(InvokeNtUserEnumClipboardFormats(0U).has_value());
    EXPECT_TRUE(InvokeNtUserIsClipboardFormatAvailable(CF_UNICODETEXT).has_value());

    std::uint32_t rawCnt = 0U;
    static_cast<void>(InvokeNtUserGetRawInputDeviceList(nullptr, &rawCnt, sizeof(RAWINPUTDEVICELIST)));
    std::uint32_t regRawCnt = 0U;
    static_cast<void>(InvokeNtUserGetRegisteredRawInputDevices(nullptr, &regRawCnt, sizeof(RAWINPUTDEVICE)));
    std::uint32_t ptrCnt = 0U;
    static_cast<void>(InvokeNtUserGetPointerDevices(&ptrCnt, nullptr));

    std::uint32_t rotState = 0U;
    EXPECT_NE(InvokeNtUserGetAutoRotationState(&rotState).value_or(0), 0);
    std::uint32_t rotPref = 0U;
    static_cast<void>(InvokeNtUserGetDisplayAutoRotationPreferences(&rotPref));
    WinBool rotScr = 0;
    static_cast<void>(InvokeNtUserGetDisplayAutoRotationPreferencesByProcessId(::GetCurrentProcessId(), &rotPref, &rotScr));

    EXPECT_GT(InvokeNtUserGetSystemDpiForProcess(nullptr).value_or(0U), 0U);
    std::uint32_t beepEnabled = 0U;
    EXPECT_NE(InvokeNtUserSystemParametersInfo(SPI_GETBEEP, 0U, &beepEnabled, 0U).value_or(0), 0);
    NONCLIENTMETRICSW ncm{};
    ncm.cbSize = sizeof(ncm);
    EXPECT_NE(InvokeNtUserSystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0U, 96U).value_or(0), 0);

    EXPECT_TRUE(InvokeNtUserDwmWindowNotificationsEnabled(0).has_value());
    EXPECT_TRUE(InvokeNtUserDwmGetRemoteSessionOcclusionState().has_value());
    EXPECT_TRUE(InvokeNtUserDwmValidateWindow(hwnd, 0U).has_value());
    EXPECT_TRUE(InvokeNtIsOneCoreTransformMode().has_value());
    EXPECT_TRUE(InvokeNtUserValidateTimerCallback(0U).has_value());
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

    // B. 7 Build-26340 ABI_Get_* pure offset accessors
    const std::uint32_t build = GetVerifiedWindowsBuildNumber();
    if (build >= 26340U)
    {
        alignas(16) std::array<std::uint8_t, 0x2500> fakeServerInfo{};
        const auto* base = fakeServerInfo.data();
        const std::uint32_t sentinelExtra = 0x11223344U;
        const std::uint32_t sentinelTopo = 0x55667788U;
        const std::uint64_t sentinelHwnd = 0x0000000000012340ULL;
        std::memcpy(fakeServerInfo.data() + 0x150U, &sentinelExtra, sizeof(sentinelExtra));
        std::memcpy(fakeServerInfo.data() + 0x1D4CU, &sentinelTopo, sizeof(sentinelTopo));
        std::memcpy(fakeServerInfo.data() + 0x1DE0U, &sentinelHwnd, sizeof(sentinelHwnd));

        EXPECT_EQ(InvokeABI_Get_DpiMetricsArray(base).value_or(nullptr), base + 0x1DE8U);
        EXPECT_EQ(std::bit_cast<std::uintptr_t>(InvokeABI_Get_ForegroundWindow(base).value_or(nullptr)), static_cast<std::uintptr_t>(sentinelHwnd));
        EXPECT_EQ(InvokeABI_Get_OemBitmapSetArray(base).value_or(nullptr), base + 0x2388U);
        EXPECT_EQ(InvokeABI_Get_apfnClientWorkerNtDll(base).value_or(nullptr), base + 0x1D50U);
        EXPECT_EQ(InvokeABI_Get_cbwndExtraInternal(base).value_or(0U), sentinelExtra);
        EXPECT_EQ(InvokeABI_Get_currentMonitorTopologyId(base).value_or(0U), sentinelTopo);
        EXPECT_EQ(InvokeABI_Get_tooltipStrings(base).value_or(nullptr), base + 0x1BB0U);
    }
    else
    {
        static_cast<void>(ResolveABI_Get_DpiMetricsArray());
        static_cast<void>(ResolveABI_Get_ForegroundWindow());
        static_cast<void>(ResolveABI_Get_OemBitmapSetArray());
        static_cast<void>(ResolveABI_Get_apfnClientWorkerNtDll());
        static_cast<void>(ResolveABI_Get_cbwndExtraInternal());
        static_cast<void>(ResolveABI_Get_currentMonitorTopologyId());
        static_cast<void>(ResolveABI_Get_tooltipStrings());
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
