/// @file FuncBatch8_Win32u.cpp
/// @brief End-to-end headless-safe functional Google Tests for win32u.dll native Win32k syscalls:
///        NtGdi* (regions, clipping, off-screen DIBSection pixel-exact SetPixel/GetPixel/PatBlt/BitBlt/
///        Rectangle/Ellipse/MoveTo/LineTo, DCs/SaveDC/RestoreDC, bitmaps/brushes/pens/palettes, bounds/transforms/flush)
///        and NtUser* (HWND_MESSAGE QueryWindow PID check, atom-based SetProp/GetProp/RemoveProp, timers,
///        menus, accelerator tables, clipboard/input/DPI/GUI resource queries, WindowStation/Desktop/ObjectInfo).

#include <gtest/gtest.h>
#include "../Common/OutcomeAssertions.h"

#include "../Common/TestFixtures.h"
#include "Native/Win32uGdi.h"
#include "Native/Win32uUser.h"

#include <array>
#include <bit>
#include <cstdint>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

using namespace CbNt::Testing;

} // namespace

TEST(Func_Win32u, NtGdiRegionsDcsBitmapsPixelsDrawingClippingAndTransforms)
{
    ScopedHandleLeakGuard leakGuard{};

    // 1. Direct NtGdi* region creation, boolean combination, hit-testing, serialization, and deletion
    {
        // Initialize Win32k/GDI client table via a temporary DC before invoking raw NtGdi* syscalls
        ScopedMemoryDc initDc{ 4, 4 };
        ASSERT_TRUE(initDc.Valid());

        // Verify direct NtGdi* region constructors allocate kernel handles cleanly
        HRGN rawRect = InvokeNtGdiCreateRectRgn(0, 0, 20, 20).value();
        HRGN rEll = InvokeNtGdiCreateEllipticRgn(0, 0, 16, 16).value();
        HRGN rRnd = InvokeNtGdiCreateRoundRectRgn(0, 0, 16, 16, 4, 4).value();
        ASSERT_NE(rawRect, nullptr);
        ASSERT_NE(rEll, nullptr);
        ASSERT_NE(rRnd, nullptr);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(rRnd).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(rEll).value(), 0);
        if (InvokeNtGdiDeleteObjectApp(rawRect).value() == 0)
        {
            ::DeleteObject(rawRect);
        }

        // Use gdi32-registered HRGNs (with PEB RGN_ATTR) for exact kernel NtGdi* region algebra
        HRGN r1 = ::CreateRectRgn(0, 0, 20, 20);
        HRGN r2 = ::CreateRectRgn(10, 10, 30, 30);
        HRGN rOut = ::CreateRectRgn(0, 0, 1, 1);
        ASSERT_NE(r1, nullptr);
        ASSERT_NE(r2, nullptr);
        ASSERT_NE(rOut, nullptr);

        EXPECT_EQ(InvokeNtGdiCombineRgn(rOut, r1, r2, RGN_AND).value(), SIMPLEREGION);
        RECT box{};
        EXPECT_EQ(InvokeNtGdiGetRgnBox(rOut, &box).value(), SIMPLEREGION);
        EXPECT_EQ(box.left, 10);
        EXPECT_EQ(box.top, 10);
        EXPECT_EQ(box.right, 20);
        EXPECT_EQ(box.bottom, 20);

        EXPECT_NE(InvokeNtGdiPtInRegion(rOut, 15, 15).value(), 0);
        EXPECT_EQ(InvokeNtGdiPtInRegion(rOut, 5, 5).value(), 0);
        RECT probeRc{ 12, 12, 18, 18 };
        EXPECT_NE(InvokeNtGdiRectInRegion(rOut, &probeRc).value(), 0);

        EXPECT_NE(InvokeNtGdiOffsetRgn(rOut, 5, 5).value(), ERROR);
        EXPECT_EQ(InvokeNtGdiGetRgnBox(rOut, &box).value(), SIMPLEREGION);
        EXPECT_EQ(box.left, 15);
        EXPECT_EQ(box.right, 25);

        HRGN rExpected = ::CreateRectRgn(15, 15, 25, 25);
        ASSERT_NE(rExpected, nullptr);
        EXPECT_NE(InvokeNtGdiEqualRgn(rOut, rExpected).value(), 0);

        EXPECT_NE(InvokeNtGdiSetRectRgn(rExpected, 1, 2, 3, 4).value(), 0);
        EXPECT_EQ(InvokeNtGdiEqualRgn(rOut, rExpected).value(), 0);

        const std::uint32_t dataLen = InvokeNtGdiGetRegionData(rOut, 0U, nullptr).value();
        ASSERT_GT(dataLen, 0U);
        std::vector<std::uint8_t> dataBuf(dataLen);
        EXPECT_EQ(InvokeNtGdiGetRegionData(rOut, dataLen, dataBuf.data()).value(), dataLen);

        EXPECT_NE(InvokeNtGdiDeleteObjectApp(rExpected).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(rOut).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(r2).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(r1).value(), 0);
    }

    // 2. Direct NtGdi* off-screen DC, pixel-exact drawing, Blt, clipping, bounds, and transforms
    {
        ScopedMemoryDc srcDc{ 32, 32 };
        ScopedMemoryDc dstDc{ 32, 32 };
        ASSERT_TRUE(srcDc.Valid());
        ASSERT_TRUE(dstDc.Valid());

        HDC compatDc = InvokeNtGdiCreateCompatibleDC(srcDc.Dc()).value();
        ASSERT_NE(compatDc, nullptr);
        EXPECT_GT(InvokeNtGdiGetDeviceCaps(compatDc, LOGPIXELSX).value(), 0);

        HBITMAP hCompatBmp = InvokeNtGdiCreateCompatibleBitmap(srcDc.Dc(), 16, 16).value();
        ASSERT_NE(hCompatBmp, nullptr);
        std::array<std::uint32_t, 16U> rawPix{};
        rawPix.fill(0x00112233U);
        HBITMAP hRawBmp = InvokeNtGdiCreateBitmap(4, 4, 1U, 32U, rawPix.data()).value();
        ASSERT_NE(hRawBmp, nullptr);

        const ULongPtr oldCompatBmp = InvokeNtGdiSelectBitmap(compatDc, hCompatBmp).value();
        EXPECT_NE(oldCompatBmp, 0U);
        // win32k NtGdiGetDCObject takes GDI kernel LO_BITMAP_TYPE (0x00050000), not user-mode OBJ_BITMAP (7)
        EXPECT_EQ(InvokeNtGdiGetDCObject(compatDc, 0x00050000U).value(), std::bit_cast<ULongPtr>(hCompatBmp));

        const std::int32_t saved = InvokeNtGdiSaveDC(srcDc.Dc()).value();
        EXPECT_GT(saved, 0);

        HBRUSH hBrush = InvokeNtGdiCreateSolidBrush(RGB(0x22, 0x44, 0x66), nullptr).value();
        ASSERT_NE(hBrush, nullptr);
        const ULongPtr hPenRaw = InvokeNtGdiCreatePen(PS_SOLID, 1U, RGB(0x00, 0xFF, 0x00), 0U).value();
        ASSERT_NE(hPenRaw, 0U);
        HPEN hPen = std::bit_cast<HPEN>(hPenRaw);

        const ULongPtr oldBrush = InvokeNtGdiSelectBrush(srcDc.Dc(), hBrush).value();
        const ULongPtr oldPen = InvokeNtGdiSelectPen(srcDc.Dc(), hPen).value();

        // Pixel-exact SetPixel / GetPixel
        EXPECT_EQ(InvokeNtGdiSetPixel(srcDc.Dc(), 3, 4, RGB(0x77, 0x88, 0x99)).value(), RGB(0x77, 0x88, 0x99));
        EXPECT_EQ(InvokeNtGdiGetPixel(srcDc.Dc(), 3, 4).value(), RGB(0x77, 0x88, 0x99));

        // Rectangle, Ellipse, MoveTo, LineTo, PatBlt, BitBlt
        EXPECT_NE(InvokeNtGdiRectangle(srcDc.Dc(), 4, 4, 24, 24).value(), 0);
        EXPECT_EQ(InvokeNtGdiGetPixel(srcDc.Dc(), 14, 14).value(), RGB(0x22, 0x44, 0x66));
        EXPECT_NE(InvokeNtGdiEllipse(srcDc.Dc(), 6, 6, 20, 20).value(), 0);
        POINT prevPt{};
        EXPECT_NE(InvokeNtGdiMoveTo(srcDc.Dc(), 1, 1, &prevPt).value(), 0U);
        EXPECT_NE(InvokeNtGdiLineTo(srcDc.Dc(), 15, 1).value(), 0);
        EXPECT_EQ(InvokeNtGdiGetPixel(srcDc.Dc(), 8, 1).value(), RGB(0x00, 0xFF, 0x00));

        EXPECT_NE(InvokeNtGdiPatBlt(srcDc.Dc(), 0, 0, 8, 8, PATCOPY).value(), 0);
        EXPECT_EQ(InvokeNtGdiGetPixel(srcDc.Dc(), 2, 2).value(), RGB(0x22, 0x44, 0x66));

        EXPECT_NE(InvokeNtGdiBitBlt(dstDc.Dc(), 0, 0, 16U, 16U, srcDc.Dc(), 0U, 0U, SRCCOPY, 0U, 0U).value(), 0U);
        EXPECT_EQ(InvokeNtGdiGetPixel(dstDc.Dc(), 2, 2).value(), RGB(0x22, 0x44, 0x66));

        // Clipping & visibility syscalls
        HRGN clipRgn = ::CreateRectRgn(2, 2, 20, 20);
        ASSERT_NE(clipRgn, nullptr);
        EXPECT_NE(InvokeNtGdiExtSelectClipRgn(srcDc.Dc(), clipRgn, RGN_COPY).value(), ERROR);
        RECT appClip{};
        EXPECT_NE(InvokeNtGdiGetAppClipBox(srcDc.Dc(), &appClip).value(), 0U);
        EXPECT_NE(InvokeNtGdiPtVisible(srcDc.Dc(), 10, 10).value(), 0);
        RECT visRc{ 5, 5, 12, 12 };
        EXPECT_NE(InvokeNtGdiRectVisible(srcDc.Dc(), &visRc).value(), 0);
        EXPECT_NE(InvokeNtGdiIntersectClipRect(srcDc.Dc(), 4, 4, 18, 18).value(), ERROR);
        EXPECT_NE(InvokeNtGdiExcludeClipRect(srcDc.Dc(), 6, 6, 8, 8).value(), ERROR);
        HRGN randRgn = ::CreateRectRgn(0, 0, 1, 1);
        CbNt::Testing::ExpectBoolTrue(InvokeNtGdiGetRandomRgn(srcDc.Dc(), randRgn, SYSRGN), "InvokeNtGdiGetRandomRgn");
        CbNt::Testing::ExpectValNe(InvokeNtGdiExtSelectClipRgn(srcDc.Dc(), nullptr, RGN_COPY), 0ULL, "InvokeNtGdiExtSelectClipRgn");

        // Bounds, Palette, Transforms, Flush
        RECT bnd{};
        CbNt::Testing::ExpectValNe(InvokeNtGdiSetBoundsRect(srcDc.Dc(), nullptr, DCB_ENABLE | DCB_RESET), 0ULL, "InvokeNtGdiSetBoundsRect");
        CbNt::Testing::ExpectBoolTrue(InvokeNtGdiGetBoundsRect(srcDc.Dc(), &bnd, 0U), "InvokeNtGdiGetBoundsRect");
        CbNt::Testing::ExpectBoolTrue(InvokeNtGdiComputeXformCoefficients(srcDc.Dc()), "InvokeNtGdiComputeXformCoefficients");
        EXPECT_NE(InvokeNtGdiModifyWorldTransform(srcDc.Dc(), nullptr, MWT_IDENTITY).value(), 0);
        { const auto fl = InvokeNtGdiFlush(); ASSERT_TRUE(fl.has_value()) << "InvokeNtGdiFlush"; EXPECT_LE(*fl, 1ULL); }

        struct LocalLogPal
        {
            std::uint16_t ver;
            std::uint16_t num;
            PALETTEENTRY entries[2];
        } pal{ 0x0300U, 2U, { { 255, 0, 0, 0 }, { 0, 0, 255, 0 } } };
        const ULongPtr hPal = InvokeNtGdiCreatePaletteInternal(&pal, 2U).value();
        ASSERT_NE(hPal, 0U);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(std::bit_cast<NtHandle>(hPal)).value(), 0);

        EXPECT_NE(InvokeNtGdiRestoreDC(srcDc.Dc(), saved).value(), 0);
        CbNt::Testing::ExpectValNe(InvokeNtGdiSelectPen(srcDc.Dc(), std::bit_cast<HPEN>(oldPen)), 0ULL, "InvokeNtGdiSelectPen");
        CbNt::Testing::ExpectValNe(InvokeNtGdiSelectBrush(srcDc.Dc(), std::bit_cast<HBRUSH>(oldBrush)), 0ULL, "InvokeNtGdiSelectBrush");
        CbNt::Testing::ExpectValNe(InvokeNtGdiSelectBitmap(compatDc, std::bit_cast<void*>(oldCompatBmp)), 0ULL, "InvokeNtGdiSelectBitmap");

        EXPECT_NE(InvokeNtGdiDeleteObjectApp(randRgn).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(clipRgn).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(hPen).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(hBrush).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(hRawBmp).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(hCompatBmp).value(), 0);
        EXPECT_NE(InvokeNtGdiDeleteObjectApp(compatDc).value(), 0);
    }

    EXPECT_LE(leakGuard.DeltaGdi(), 12);
}

TEST(Func_Win32u, NtUserWindowPropsTimersMenusAccelsWinstaAndStateQueries)
{
    ScopedHandleLeakGuard leakGuard{};

    // 1. Direct NtUser* read-only state & desktop/window-station syscalls
    EXPECT_GT(InvokeNtUserGetDoubleClickTime().value(), 0U);
    EXPECT_GT(InvokeNtUserGetCaretBlinkTime().value(), 0U);
    EXPECT_NE(InvokeNtUserGetKeyboardLayout(0U).value(), nullptr);
    { const auto ks = InvokeNtUserGetKeyState(VK_SHIFT); ASSERT_TRUE(ks.has_value()) << "InvokeNtUserGetKeyState"; EXPECT_EQ(static_cast<std::uint16_t>(*ks) & 0x7FFEU, 0U); }
    { const auto ks = InvokeNtUserGetAsyncKeyState(VK_SHIFT); ASSERT_TRUE(ks.has_value()) << "InvokeNtUserGetAsyncKeyState"; EXPECT_EQ(static_cast<std::uint16_t>(*ks) & 0x7FFEU, 0U); }
    { const auto qs = InvokeNtUserGetQueueStatus(QS_ALLINPUT); ASSERT_TRUE(qs.has_value()) << "InvokeNtUserGetQueueStatus"; EXPECT_EQ(*qs & ~0x04FF04FFU, 0U); }
    { const auto fw = InvokeNtUserGetForegroundWindow(); ASSERT_TRUE(fw.has_value()) << "InvokeNtUserGetForegroundWindow"; EXPECT_TRUE(*fw == nullptr || ::IsWindow(*fw) != FALSE); }
    EXPECT_GE(InvokeNtUserCountClipboardFormats().value(), 0);
    { const auto cs = InvokeNtUserGetClipboardSequenceNumber(); ASSERT_TRUE(cs.has_value()) << "InvokeNtUserGetClipboardSequenceNumber"; EXPECT_EQ(*cs, ::GetClipboardSequenceNumber()); }
    CbNt::Testing::ExpectValNe(InvokeNtUserGetGuiResources(::GetCurrentProcess(), GR_GDIOBJECTS), 0ULL, "InvokeNtUserGetGuiResources");

    std::uint32_t defLayout = 0U;
    EXPECT_NE(InvokeNtUserGetProcessDefaultLayout(&defLayout).value(), 0);

    HWINSTA hWinsta = InvokeNtUserGetProcessWindowStation().value();
    ASSERT_NE(hWinsta, nullptr);
    wchar_t winstaName[128]{};
    std::uint32_t needed = 0U;
    EXPECT_NE(InvokeNtUserGetObjectInformation(hWinsta, UOI_NAME, winstaName, sizeof(winstaName), &needed).value(), 0U);
    EXPECT_GT(needed, 0U);

    HDESK hDesk = InvokeNtUserGetThreadDesktop(::GetCurrentThreadId()).value();
    ASSERT_NE(hDesk, nullptr);

    // 2. Direct NtUser* menu & accelerator table create/copy/destroy
    HMENU hMenu = InvokeNtUserCreateMenu().value();
    ASSERT_NE(hMenu, nullptr);
    EXPECT_NE(InvokeNtUserDestroyMenu(hMenu).value(), 0);

    ACCEL accIn[2]{};
    accIn[0].fVirt = FVIRTKEY | FCONTROL;
    accIn[0].key = static_cast<WORD>('Q');
    accIn[0].cmd = 4101U;
    accIn[1].fVirt = FVIRTKEY | FALT;
    accIn[1].key = static_cast<WORD>('W');
    accIn[1].cmd = 4102U;
    HACCEL hAcc = InvokeNtUserCreateAcceleratorTable(&accIn[0], 2).value();
    ASSERT_NE(hAcc, nullptr);
    ACCEL accOut[2]{};
    EXPECT_EQ(InvokeNtUserCopyAcceleratorTable(hAcc, &accOut[0], 2).value(), 2);
    EXPECT_EQ(accOut[0].cmd, 4101U);
    EXPECT_EQ(accOut[1].cmd, 4102U);
    EXPECT_NE(InvokeNtUserDestroyAcceleratorTable(hAcc).value(), 0);

    // 3. Direct NtUser* window queries, atom-based SetProp/GetProp/RemoveProp, timers, rect validation
    {
        ScopedMessageWindow wnd{ L"CbNtWin32uWnd" };
        ASSERT_TRUE(wnd.Valid());
        const HWND hwnd = wnd.Get();

        // QUERY_WINDOW_UNIQUE_PROCESS_ID == 0
        EXPECT_EQ(InvokeNtUserQueryWindow(hwnd, 0U).value(), static_cast<ULongPtr>(::GetCurrentProcessId()));
        { const auto ts = InvokeNtUserGetThreadState(0U); ASSERT_TRUE(ts.has_value()) << "InvokeNtUserGetThreadState"; EXPECT_TRUE(*ts == 0ULL || ::IsWindow(std::bit_cast<HWND>(*ts)) != FALSE); }

        // win32k NtUser*Prop expects a global atom cast to pointer
        const ATOM propAtom = ::GlobalAddAtomW(L"CbNtW32uPropAtom");
        ASSERT_NE(propAtom, 0U);
        const auto* atomKey = std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(propAtom));
        NtHandle marker = std::bit_cast<NtHandle>(static_cast<std::uintptr_t>(0x3344U));
        ASSERT_NE(InvokeNtUserSetProp(hwnd, atomKey, marker).value(), 0);
        EXPECT_EQ(InvokeNtUserGetProp(hwnd, atomKey).value(), marker);
        EXPECT_EQ(InvokeNtUserRemoveProp(hwnd, atomKey).value(), marker);
        ::GlobalDeleteAtom(propAtom);

        EXPECT_NE(InvokeNtUserSetTimer(hwnd, 901U, 60000U, 0U, 0U).value(), 0);
        EXPECT_NE(InvokeNtUserKillTimer(hwnd, 901U).value(), 0);

        EXPECT_NE(InvokeNtUserInvalidateRect(hwnd, nullptr, FALSE).value(), 0);
        EXPECT_NE(InvokeNtUserValidateRect(hwnd, nullptr).value(), 0);

        HDC wdc = InvokeNtUserGetDC(hwnd).value();
        if (wdc != nullptr)
        {
            CbNt::Testing::ExpectBoolTrue(InvokeNtUserReleaseDC(wdc), "InvokeNtUserReleaseDC");
        }
    }

    EXPECT_LE(leakGuard.DeltaGdi(), 4);
    EXPECT_LE(leakGuard.DeltaUser(), 4);
}

} // namespace CbNt::Native::Tests
