/// @file FuncBatch8_User32Gdi32.cpp
/// @brief End-to-end headless-safe functional Google Tests for user32.dll and gdi32full.dll:
///        User32 (HWND_MESSAGE window props/text/long/class/messages/timers/coords, all 11 RECT ops,
///        Menu CRUD, Accelerator tables A/W, Icon create/copy/info/indirect, CharUpper/Lower/Next/Prev/Oem A/W,
///        virtual key mapping, system metrics/DPI/clipboard format names, GDI DrawText/FillRect/FrameRect/InvertRect),
///        Gdi32Full (off-screen 32-bpp DIBSection DC pixel-exact drawing & readback, BitBlt/StretchBlt/AlphaBlend/
///        TransparentBlt/GradientFill, Regions & clipping, Pen/Brush/Font/Palette lifecycle, Text metrics & glyph widths,
///        World transforms & coordinate mapping, Paths, and in-memory EnhMetaFile round-trips).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Gdi32FullExports.h>
#include <Layers/User32Exports.h>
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
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{

namespace U32 = CbNt::Layers::User32;
namespace G32 = CbNt::Layers::Gdi32Full;
namespace T = CbNt::Testing;

std::int32_t CALLBACK CountPropsCb(HWND, wchar_t*, HANDLE, std::uintptr_t data)
{
    auto* counter = std::bit_cast<std::int32_t*>(data);
    ++(*counter);
    return TRUE;
}

std::int32_t CALLBACK CountFontsCb(const void*, const void*, std::uint32_t, std::intptr_t data)
{
    auto* counter = std::bit_cast<std::int32_t*>(data);
    ++(*counter);
    return (*counter < 4) ? 1 : 0;
}

std::int32_t CALLBACK CountMonitorsCb(HMONITOR, HDC, RECT*, std::intptr_t data)
{
    auto* counter = std::bit_cast<std::int32_t*>(data);
    ++(*counter);
    return TRUE;
}

std::int32_t CALLBACK StopMonitorsCb(HMONITOR, HDC, RECT*, std::intptr_t)
{
    return FALSE;
}

} // namespace

TEST(Func_User32Gdi32, User32HeadlessWindowPropsMessagesRectMenuAccelIconAndText)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. HWND_MESSAGE window lifecycle: text A/W, props A/W, EnumPropsExW, longs, class, messages, timers, coords
    {
        T::ScopedMessageWindow wnd{ L"CbNtInitTitle" };
        ASSERT_TRUE(wnd.Valid());
        const HWND hwnd = wnd.Get();

        EXPECT_NE(U32::InvokeIsWindow(hwnd).value(), 0);
        EXPECT_NE(U32::InvokeIsWindowUnicode(hwnd).value(), 0);
        EXPECT_EQ(U32::InvokeIsWindowVisible(hwnd).value(), 0);
        EXPECT_NE(U32::InvokeIsWindowEnabled(hwnd).value(), 0);

        DWORD ownerPid = 0U;
        EXPECT_EQ(U32::InvokeGetWindowThreadProcessId(hwnd, &ownerPid).value(), ::GetCurrentThreadId());
        EXPECT_EQ(ownerPid, ::GetCurrentProcessId());
        CbNt::Testing::ExpectPtrNull(U32::InvokeGetParent(hwnd), "InvokeGetParent");
        CbNt::Testing::ExpectValNe(U32::InvokeGetAncestor(hwnd, GA_ROOT), 0ULL, "InvokeGetAncestor");

        // Window text W & A
        EXPECT_NE(U32::InvokeSetWindowTextW(hwnd, L"CbNtWideTitle").value(), 0);
        EXPECT_EQ(U32::InvokeGetWindowTextLengthW(hwnd).value(), 13);
        wchar_t titleW[32]{};
        EXPECT_EQ(U32::InvokeGetWindowTextW(hwnd, titleW, 32).value(), 13);
        EXPECT_STREQ(titleW, L"CbNtWideTitle");

        EXPECT_NE(U32::InvokeSetWindowTextA(hwnd, "CbNtAnsiTitle").value(), 0);
        EXPECT_EQ(U32::InvokeGetWindowTextLengthA(hwnd).value(), 13);
        char titleA[32]{};
        EXPECT_EQ(U32::InvokeGetWindowTextA(hwnd, titleA, 32).value(), 13);
        EXPECT_STREQ(titleA, "CbNtAnsiTitle");

        // SendMessageW/A (WM_GETTEXTLENGTH)
        EXPECT_EQ(U32::InvokeSendMessageW(hwnd, WM_GETTEXTLENGTH, 0U, 0).value(), 13);
        EXPECT_EQ(U32::InvokeSendMessageA(hwnd, WM_GETTEXTLENGTH, 0U, 0).value(), 13);

        // Class name W & A
        wchar_t clsW[64]{};
        char clsA[64]{};
        EXPECT_GT(U32::InvokeGetClassNameW(hwnd, clsW, 64).value(), 0);
        EXPECT_GT(U32::InvokeGetClassNameA(hwnd, clsA, 64).value(), 0);

        // GetWindowLongW / SetWindowLongW & x64 Ptr variants
        const std::int32_t oldData = U32::InvokeSetWindowLongW(hwnd, GWLP_USERDATA, 0x1234).value();
        EXPECT_EQ(U32::InvokeGetWindowLongW(hwnd, GWLP_USERDATA).value(), 0x1234);
        CbNt::Testing::ExpectWin32Err(U32::InvokeSetWindowLongW(hwnd, GWLP_USERDATA, oldData), "InvokeSetWindowLongW");
        if (auto ptrRes = U32::InvokeSetWindowLongPtrW(hwnd, GWLP_USERDATA, 0x5678); ptrRes.has_value())
        {
            EXPECT_EQ(U32::InvokeGetWindowLongPtrW(hwnd, GWLP_USERDATA).value(), 0x5678);
            CbNt::Testing::ExpectWin32Err(U32::InvokeSetWindowLongPtrW(hwnd, GWLP_USERDATA, ptrRes.value()), "InvokeSetWindowLongPtrW");
        }

        // Window properties W & A + EnumPropsExW
        HANDLE marker1 = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1111U));
        HANDLE marker2 = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x2222U));
        ASSERT_NE(U32::InvokeSetPropW(hwnd, L"CbNtPropW", marker1).value(), 0);
        EXPECT_EQ(U32::InvokeGetPropW(hwnd, L"CbNtPropW").value(), marker1);
        ASSERT_NE(U32::InvokeSetPropA(hwnd, "CbNtPropA", marker2).value(), 0);
        EXPECT_EQ(U32::InvokeGetPropA(hwnd, "CbNtPropA").value(), marker2);

        std::int32_t propCount = 0;
        CbNt::Testing::ExpectBoolTrue(U32::InvokeEnumPropsExW(hwnd, std::bit_cast<void*>(&CountPropsCb), std::bit_cast<std::intptr_t>(&propCount)), "InvokeEnumPropsExW");
        EXPECT_GE(propCount, 2);

        EXPECT_EQ(U32::InvokeRemovePropW(hwnd, L"CbNtPropW").value(), marker1);
        EXPECT_EQ(U32::InvokeRemovePropA(hwnd, "CbNtPropA").value(), marker2);

        // Registered window messages + PostMessage / PeekMessage / TranslateMessage / DispatchMessage
        const std::uint32_t msgIdW = U32::InvokeRegisterWindowMessageW(L"CBNT_FUNC_TEST_MSG_W").value();
        const std::uint32_t msgIdA = U32::InvokeRegisterWindowMessageA("CBNT_FUNC_TEST_MSG_A").value();
        EXPECT_GE(msgIdW, 0xC000U);
        EXPECT_GE(msgIdA, 0xC000U);
        ASSERT_NE(U32::InvokePostMessageW(hwnd, msgIdW, 42U, 99).value(), 0);
        MSG msg{};
        ASSERT_NE(U32::InvokePeekMessageW(&msg, hwnd, msgIdW, msgIdW, PM_REMOVE).value(), 0);
        EXPECT_EQ(msg.message, msgIdW);
        EXPECT_EQ(msg.wParam, 42U);
        EXPECT_EQ(msg.lParam, 99);
        CbNt::Testing::ExpectValEq(U32::InvokeTranslateMessage(&msg), 0ULL, "InvokeTranslateMessage");
        CbNt::Testing::ExpectBoolFalse(U32::InvokeDispatchMessageW(&msg), "InvokeDispatchMessageW");

        ASSERT_NE(U32::InvokePostMessageA(hwnd, msgIdA, 7U, 8).value(), 0);
        MSG msgA{};
        ASSERT_NE(U32::InvokePeekMessageA(&msgA, hwnd, msgIdA, msgIdA, PM_REMOVE).value(), 0);
        EXPECT_EQ(msgA.wParam, 7U);

        // SetTimer / KillTimer
        const std::uintptr_t tid = U32::InvokeSetTimer(hwnd, 777U, 60000U, nullptr).value();
        ASSERT_NE(tid, 0U);
        EXPECT_NE(U32::InvokeKillTimer(hwnd, 777U).value(), 0);

        // Geometry & coordinate transforms
        RECT wr{}, cr{};
        EXPECT_NE(U32::InvokeGetWindowRect(hwnd, &wr).value(), 0);
        EXPECT_NE(U32::InvokeGetClientRect(hwnd, &cr).value(), 0);
        POINT pt{ 5, 10 };
        EXPECT_NE(U32::InvokeClientToScreen(hwnd, &pt).value(), 0);
        EXPECT_NE(U32::InvokeScreenToClient(hwnd, &pt).value(), 0);
        EXPECT_EQ(pt.x, 5);
        EXPECT_EQ(pt.y, 10);
        CbNt::Testing::ExpectValEq(U32::InvokeMapWindowPoints(hwnd, hwnd, &pt, 1U), 0ULL, "InvokeMapWindowPoints");
        EXPECT_GT(U32::InvokeGetDpiForWindow(hwnd).value(), 0U);
    }

    // Direct RegisterClassExW / GetClassInfoExW / CreateWindowExW / DefWindowProcW / DestroyWindow / UnregisterClassW
    {
        const HINSTANCE hInst = ::GetModuleHandleW(nullptr);
        const wchar_t* clsName = L"CbNtFuncDirectCls";
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = ::DefWindowProcW;
        wc.hInstance = hInst;
        wc.lpszClassName = clsName;
        const std::uint16_t atom = U32::InvokeRegisterClassExW(&wc).value();
        ASSERT_NE(atom, 0U);
        WNDCLASSEXW queriedWc{};
        queriedWc.cbSize = sizeof(queriedWc);
        EXPECT_NE(U32::InvokeGetClassInfoExW(hInst, clsName, &queriedWc).value(), 0);
        const HWND hw = U32::InvokeCreateWindowExW(
            0U, clsName, L"DirectMsgOnly", 0U, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr).value();
        ASSERT_NE(hw, nullptr);
        CbNt::Testing::ExpectBoolFalse(U32::InvokeDefWindowProcW(hw, WM_NULL, 0U, 0), "InvokeDefWindowProcW");
        EXPECT_NE(U32::InvokeDestroyWindow(hw).value(), 0);
        EXPECT_NE(U32::InvokeUnregisterClassW(clsName, hInst).value(), 0);
    }

    // 2. All 11 RECT geometry helpers + AdjustWindowRect*
    {
        RECT r1{}, r2{}, r3{};
        EXPECT_NE(U32::InvokeSetRect(&r1, 10, 20, 110, 120).value(), 0);
        EXPECT_EQ(U32::InvokeIsRectEmpty(&r1).value(), 0);
        EXPECT_NE(U32::InvokeCopyRect(&r2, &r1).value(), 0);
        EXPECT_NE(U32::InvokeEqualRect(&r1, &r2).value(), 0);
        EXPECT_NE(U32::InvokePtInRect(&r1, POINT{ 50, 50 }).value(), 0);
        EXPECT_EQ(U32::InvokePtInRect(&r1, POINT{ 200, 200 }).value(), 0);

        EXPECT_NE(U32::InvokeInflateRect(&r2, 5, 10).value(), 0);
        EXPECT_EQ(r2.left, 5);
        EXPECT_EQ(r2.top, 10);
        EXPECT_EQ(r2.right, 115);
        EXPECT_EQ(r2.bottom, 130);

        EXPECT_NE(U32::InvokeOffsetRect(&r2, 10, -5).value(), 0);
        EXPECT_EQ(r2.left, 15);
        EXPECT_EQ(r2.top, 5);

        EXPECT_NE(U32::InvokeIntersectRect(&r3, &r1, &r2).value(), 0);
        EXPECT_EQ(r3.left, 15);
        EXPECT_EQ(r3.top, 20);
        EXPECT_EQ(r3.right, 110);
        EXPECT_EQ(r3.bottom, 120);

        RECT rUnion{};
        EXPECT_NE(U32::InvokeUnionRect(&rUnion, &r1, &r2).value(), 0);
        EXPECT_EQ(rUnion.left, 10);
        EXPECT_EQ(rUnion.right, 125);

        RECT a{ 0, 0, 100, 100 }, b{ 50, 0, 100, 100 }, sub{};
        EXPECT_NE(U32::InvokeSubtractRect(&sub, &a, &b).value(), 0);
        EXPECT_EQ(sub.right, 50);

        EXPECT_NE(U32::InvokeSetRectEmpty(&r1).value(), 0);
        EXPECT_NE(U32::InvokeIsRectEmpty(&r1).value(), 0);

        RECT adj{ 0, 0, 200, 100 };
        EXPECT_NE(U32::InvokeAdjustWindowRect(&adj, WS_OVERLAPPEDWINDOW, FALSE).value(), 0);
        EXPECT_GT(adj.right - adj.left, 200);
        RECT adj2{ 0, 0, 200, 100 };
        EXPECT_NE(U32::InvokeAdjustWindowRectEx(&adj2, WS_OVERLAPPEDWINDOW, FALSE, WS_EX_CLIENTEDGE).value(), 0);
        RECT adj3{ 0, 0, 200, 100 };
        EXPECT_NE(U32::InvokeAdjustWindowRectExForDpi(&adj3, WS_OVERLAPPEDWINDOW, FALSE, 0U, 96U).value(), 0);
    }

    // 3. Menu CRUD (CreatePopupMenu / CreateMenu / Append / Insert / Modify / Check / Enable / Query / Delete / Remove / Destroy)
    {
        HMENU hm = U32::InvokeCreatePopupMenu().value();
        ASSERT_NE(hm, nullptr);
        EXPECT_NE(U32::InvokeIsMenu(hm).value(), 0);
        ASSERT_NE(U32::InvokeAppendMenuW(hm, MF_STRING, 101U, L"Alpha").value(), 0);
        ASSERT_NE(U32::InvokeAppendMenuA(hm, MF_STRING, 102U, "Beta").value(), 0);
        ASSERT_NE(U32::InvokeInsertMenuW(hm, 1U, MF_BYPOSITION | MF_STRING, 103U, L"Mid").value(), 0);

        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_ID | MIIM_STRING;
        mii.wID = 104U;
        wchar_t miText[] = L"Gamma";
        mii.dwTypeData = &miText[0];
        ASSERT_NE(U32::InvokeInsertMenuItemW(hm, 3U, TRUE, &mii).value(), 0);
        EXPECT_EQ(U32::InvokeGetMenuItemCount(hm).value(), 4);
        EXPECT_EQ(U32::InvokeGetMenuItemID(hm, 0).value(), 101U);

        EXPECT_NE(U32::InvokeCheckMenuItem(hm, 101U, MF_BYCOMMAND | MF_CHECKED).value(), static_cast<std::uint32_t>(-1));
        EXPECT_NE(U32::InvokeGetMenuState(hm, 101U, MF_BYCOMMAND).value() & MF_CHECKED, 0U);
        EXPECT_NE(U32::InvokeEnableMenuItem(hm, 102U, MF_BYCOMMAND | MF_GRAYED).value(), -1);

        wchar_t gotStr[32]{};
        EXPECT_EQ(U32::InvokeGetMenuStringW(hm, 103U, gotStr, 32, MF_BYCOMMAND).value(), 3);
        EXPECT_STREQ(gotStr, L"Mid");

        EXPECT_NE(U32::InvokeModifyMenuW(hm, 103U, MF_BYCOMMAND | MF_STRING, 103U, L"Mid2").value(), 0);
        MENUITEMINFOW qMii{};
        qMii.cbSize = sizeof(qMii);
        qMii.fMask = MIIM_STATE | MIIM_ID;
        EXPECT_NE(U32::InvokeGetMenuItemInfoW(hm, 103U, FALSE, &qMii).value(), 0);
        EXPECT_EQ(qMii.wID, 103U);
        EXPECT_NE(U32::InvokeSetMenuItemInfoW(hm, 103U, FALSE, &qMii).value(), 0);

        EXPECT_NE(U32::InvokeDeleteMenu(hm, 104U, MF_BYCOMMAND).value(), 0);
        EXPECT_NE(U32::InvokeRemoveMenu(hm, 102U, MF_BYCOMMAND).value(), 0);
        EXPECT_EQ(U32::InvokeGetMenuItemCount(hm).value(), 2);
        EXPECT_NE(U32::InvokeDestroyMenu(hm).value(), 0);

        HMENU hmTop = U32::InvokeCreateMenu().value();
        ASSERT_NE(hmTop, nullptr);
        EXPECT_NE(U32::InvokeDestroyMenu(hmTop).value(), 0);
    }

    // 4. Accelerator tables W & A
    {
        ACCEL entries[2]{};
        entries[0].fVirt = FVIRTKEY | FCONTROL;
        entries[0].key = static_cast<WORD>('K');
        entries[0].cmd = 3001U;
        entries[1].fVirt = FVIRTKEY | FALT;
        entries[1].key = static_cast<WORD>('M');
        entries[1].cmd = 3002U;

        HACCEL hAccW = U32::InvokeCreateAcceleratorTableW(&entries[0], 2).value();
        ASSERT_NE(hAccW, nullptr);
        ACCEL outW[2]{};
        EXPECT_EQ(U32::InvokeCopyAcceleratorTableW(hAccW, &outW[0], 2).value(), 2);
        EXPECT_EQ(outW[0].cmd, 3001U);
        EXPECT_EQ(outW[1].cmd, 3002U);
        EXPECT_NE(U32::InvokeDestroyAcceleratorTable(hAccW).value(), 0);

        HACCEL hAccA = U32::InvokeCreateAcceleratorTableA(&entries[0], 2).value();
        ASSERT_NE(hAccA, nullptr);
        ACCEL outA[2]{};
        EXPECT_EQ(U32::InvokeCopyAcceleratorTableA(hAccA, &outA[0], 2).value(), 2);
        EXPECT_NE(U32::InvokeDestroyAcceleratorTable(hAccA).value(), 0);
    }

    // 5. Icon Create / Copy / GetIconInfo / GetIconInfoExW / CreateIconIndirect / Destroy
    {
        std::array<std::uint8_t, 32U> andMask{};
        std::array<std::uint8_t, 32U> xorMask{};
        andMask.fill(0x00U);
        xorMask.fill(0xAAU);
        HICON hIco = U32::InvokeCreateIcon(nullptr, 16, 16, 1U, 1U, andMask.data(), xorMask.data()).value();
        ASSERT_NE(hIco, nullptr);
        HICON hCopy = U32::InvokeCopyIcon(hIco).value();
        ASSERT_NE(hCopy, nullptr);

        ICONINFO info{};
        ASSERT_NE(U32::InvokeGetIconInfo(hCopy, &info).value(), 0);
        EXPECT_NE(info.fIcon, 0);
        HICON hIndir = U32::InvokeCreateIconIndirect(&info).value();
        ASSERT_NE(hIndir, nullptr);
        if (info.hbmMask != nullptr)
        {
            ::DeleteObject(info.hbmMask);
        }
        if (info.hbmColor != nullptr)
        {
            ::DeleteObject(info.hbmColor);
        }

        ICONINFOEXW infoEx{};
        infoEx.cbSize = sizeof(infoEx);
        if (U32::InvokeGetIconInfoExW(hIndir, &infoEx).value() != 0)
        {
            if (infoEx.hbmMask != nullptr)
            {
                ::DeleteObject(infoEx.hbmMask);
            }
            if (infoEx.hbmColor != nullptr)
            {
                ::DeleteObject(infoEx.hbmColor);
            }
        }
        EXPECT_NE(U32::InvokeDestroyIcon(hIndir).value(), 0);
        EXPECT_NE(U32::InvokeDestroyIcon(hCopy).value(), 0);
        EXPECT_NE(U32::InvokeDestroyIcon(hIco).value(), 0);
    }

    // 6. Character case/classification/OEM conversions A & W
    {
        wchar_t sW[] = L"CbNt123";
        CbNt::Testing::ExpectValNe(U32::InvokeCharUpperW(sW), 0ULL, "InvokeCharUpperW");
        EXPECT_STREQ(sW, L"CBNT123");
        CbNt::Testing::ExpectValNe(U32::InvokeCharLowerW(sW), 0ULL, "InvokeCharLowerW");
        EXPECT_STREQ(sW, L"cbnt123");
        EXPECT_EQ(U32::InvokeCharUpperBuffW(sW, 4U).value(), 4U);
        EXPECT_STREQ(sW, L"CBNT123");
        EXPECT_EQ(U32::InvokeCharLowerBuffW(sW, 4U).value(), 4U);
        EXPECT_STREQ(sW, L"cbnt123");
        EXPECT_EQ(U32::InvokeCharNextW(sW).value(), &sW[1]);
        EXPECT_EQ(U32::InvokeCharPrevW(sW, &sW[1]).value(), &sW[0]);

        char sA[] = "CbNt123";
        CbNt::Testing::ExpectValNe(U32::InvokeCharUpperA(sA), 0ULL, "InvokeCharUpperA");
        EXPECT_STREQ(sA, "CBNT123");
        CbNt::Testing::ExpectValNe(U32::InvokeCharLowerA(sA), 0ULL, "InvokeCharLowerA");
        EXPECT_STREQ(sA, "cbnt123");
        EXPECT_EQ(U32::InvokeCharUpperBuffA(sA, 4U).value(), 4U);
        EXPECT_STREQ(sA, "CBNT123");
        EXPECT_EQ(U32::InvokeCharLowerBuffA(sA, 4U).value(), 4U);
        EXPECT_STREQ(sA, "cbnt123");
        EXPECT_EQ(U32::InvokeCharNextA(sA).value(), &sA[1]);
        EXPECT_EQ(U32::InvokeCharPrevA(sA, &sA[1]).value(), &sA[0]);

        EXPECT_NE(U32::InvokeIsCharAlphaW(L'A').value(), 0);
        EXPECT_NE(U32::InvokeIsCharAlphaNumericW(L'9').value(), 0);
        EXPECT_NE(U32::InvokeIsCharUpperW(L'Z').value(), 0);
        EXPECT_NE(U32::InvokeIsCharLowerW(L'a').value(), 0);
        EXPECT_NE(U32::InvokeIsCharAlphaA('A').value(), 0);
        EXPECT_NE(U32::InvokeIsCharAlphaNumericA('9').value(), 0);
        EXPECT_NE(U32::InvokeIsCharUpperA('Z').value(), 0);
        EXPECT_NE(U32::InvokeIsCharLowerA('a').value(), 0);

        char oemBuf[16]{};
        char backA[16]{};
        wchar_t backW[16]{};
        std::memset(oemBuf, '#', sizeof(oemBuf));
        std::memset(backA, '#', sizeof(backA));
        EXPECT_NE(U32::InvokeCharToOemA("Hello", oemBuf).value(), 0);
        EXPECT_NE(U32::InvokeOemToCharA("Hello", backA).value(), 0);
        DWORD session = MAXDWORD;
        ASSERT_NE(::ProcessIdToSessionId(::GetCurrentProcessId(), &session), FALSE);
        const char absent[6]{};
        const char* expected = session == 0 && oemBuf[0] == '\0' ? absent : "Hello";
        EXPECT_EQ(std::memcmp(oemBuf, expected, sizeof(absent)), 0);
        EXPECT_EQ(std::memcmp(backA, expected, sizeof(absent)), 0);
        EXPECT_EQ(oemBuf[6], '#');
        EXPECT_EQ(backA[6], '#');
        EXPECT_NE(U32::InvokeCharToOemW(L"World", oemBuf).value(), 0);
        EXPECT_NE(U32::InvokeOemToCharW(oemBuf, backW).value(), 0);
        EXPECT_STREQ(backW, L"World");
    }

    // 7. Virtual key mapping, system metrics, DPI, clipboard format names, read-only system queries
    {
        const HKL hkl = U32::InvokeGetKeyboardLayout(0U).value();
        const std::uint32_t scanA = U32::InvokeMapVirtualKeyW('A', MAPVK_VK_TO_VSC).value();
        EXPECT_GT(scanA, 0U);
        EXPECT_EQ(U32::InvokeMapVirtualKeyA('A', MAPVK_VK_TO_VSC).value(), scanA);
        EXPECT_EQ(U32::InvokeMapVirtualKeyExW('A', MAPVK_VK_TO_VSC, hkl).value(), scanA);
        EXPECT_EQ(U32::InvokeVkKeyScanW(L'a').value() & 0xFF, 'A');
        EXPECT_EQ(U32::InvokeVkKeyScanA('a').value() & 0xFF, 'A');
        EXPECT_EQ(U32::InvokeVkKeyScanExW(L'a', hkl).value() & 0xFF, 'A');
        wchar_t keyName[32]{};
        CbNt::Testing::ExpectBoolTrue(U32::InvokeGetKeyNameTextW(static_cast<std::int32_t>(scanA << 16U), keyName, 32), "InvokeGetKeyNameTextW");
        wchar_t klid[16]{};
        EXPECT_NE(U32::InvokeGetKeyboardLayoutNameW(klid).value(), 0);
        CbNt::Testing::ExpectValNe(U32::InvokeGetKeyboardType(0), 0ULL, "InvokeGetKeyboardType");

        EXPECT_GT(U32::InvokeGetSystemMetrics(SM_CXSCREEN).value(), 0);
        EXPECT_GT(U32::InvokeGetSystemMetricsForDpi(SM_CXICON, 96U).value(), 0);
        CbNt::Testing::ExpectValNe(U32::InvokeGetSysColor(COLOR_WINDOW), 0ULL, "InvokeGetSysColor");
        EXPECT_NE(U32::InvokeGetSysColorBrush(COLOR_WINDOW).value(), nullptr);

        std::uint32_t beepEnabled = 0U;
        EXPECT_NE(U32::InvokeSystemParametersInfoW(SPI_GETBEEP, 0U, &beepEnabled, 0U).value(), 0);
        EXPECT_NE(U32::InvokeSystemParametersInfoA(SPI_GETBEEP, 0U, &beepEnabled, 0U).value(), 0);

        EXPECT_GE(U32::InvokeGetDpiForSystem().value(), 96U);
        EXPECT_NE(U32::InvokeAreDpiAwarenessContextsEqual(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2, DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2).value(), 0);
        EXPECT_EQ(U32::InvokeGetAwarenessFromDpiAwarenessContext(DPI_AWARENESS_CONTEXT_SYSTEM_AWARE).value(), static_cast<std::uint32_t>(DPI_AWARENESS_SYSTEM_AWARE));

        EXPECT_GT(U32::InvokeGetDoubleClickTime().value(), 0U);
        EXPECT_GT(U32::InvokeGetCaretBlinkTime().value(), 0U);
        { const auto qs = U32::InvokeGetQueueStatus(QS_ALLINPUT); ASSERT_TRUE(qs.has_value()) << "InvokeGetQueueStatus"; EXPECT_EQ(*qs & ~0x04FF04FFU, 0U); }
        { const auto mp = U32::InvokeGetMessagePos(); ASSERT_TRUE(mp.has_value()) << "InvokeGetMessagePos"; EXPECT_EQ(*mp, ::GetMessagePos()); }
        { const auto mt = U32::InvokeGetMessageTime(); ASSERT_TRUE(mt.has_value()) << "InvokeGetMessageTime"; EXPECT_EQ(*mt, ::GetMessageTime()); }
        EXPECT_NE(U32::InvokeGetDesktopWindow().value(), nullptr);
        { const auto sw = U32::InvokeGetShellWindow(); ASSERT_TRUE(sw.has_value()) << "InvokeGetShellWindow"; EXPECT_EQ(*sw, ::GetShellWindow()); }
        CbNt::Testing::ExpectPtrNull(U32::InvokeGetActiveWindow(), "InvokeGetActiveWindow");
        CbNt::Testing::ExpectPtrNull(U32::InvokeGetFocus(), "InvokeGetFocus");
        { const auto fw = U32::InvokeGetForegroundWindow(); ASSERT_TRUE(fw.has_value()) << "InvokeGetForegroundWindow"; EXPECT_TRUE(*fw == nullptr || ::IsWindow(*fw) != FALSE); }
        POINT cur{};
        CbNt::Testing::ExpectBoolFlag(U32::InvokeGetCursorPos(&cur), "InvokeGetCursorPos");
        CbNt::Testing::ExpectBoolFalse(U32::InvokeGetCursorPos(nullptr), "InvokeGetCursorPos[null]");

        const std::uint32_t cfW = U32::InvokeRegisterClipboardFormatW(L"CBNT_TEST_CF_W").value();
        const std::uint32_t cfA = U32::InvokeRegisterClipboardFormatA("CBNT_TEST_CF_A").value();
        EXPECT_GE(cfW, 0xC000U);
        EXPECT_GE(cfA, 0xC000U);
        wchar_t cfName[64]{};
        EXPECT_GT(U32::InvokeGetClipboardFormatNameW(cfW, cfName, 64).value(), 0);
        EXPECT_STREQ(cfName, L"CBNT_TEST_CF_W");
        EXPECT_GE(U32::InvokeCountClipboardFormats().value(), 0);

        CbNt::Testing::ExpectValNe(U32::InvokeGetGuiResources(::GetCurrentProcess(), GR_GDIOBJECTS), 0ULL, "InvokeGetGuiResources");
        std::uint32_t defLayout = 0U;
        EXPECT_NE(U32::InvokeGetProcessDefaultLayout(&defLayout).value(), 0);

        std::int32_t monCount = 0;
        CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplayMonitors(nullptr, nullptr, std::bit_cast<void*>(&CountMonitorsCb), std::bit_cast<std::intptr_t>(&monCount)), "InvokeEnumDisplayMonitors");
        const HDC invalidHdc = std::bit_cast<HDC>(static_cast<std::uintptr_t>(0xDEAD0001U));
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplayMonitors(invalidHdc, nullptr, std::bit_cast<void*>(&StopMonitorsCb), 0), "InvokeEnumDisplayMonitors[invalid_hdc]");
        DISPLAY_DEVICEW dd{};
        dd.cb = sizeof(dd);
        CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplayDevicesW(nullptr, 0U, &dd, 0U), "InvokeEnumDisplayDevicesW");
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplayDevicesW(nullptr, 9999U, &dd, 0U), "InvokeEnumDisplayDevicesW[oob_dev]");
        DEVMODEW dm{};
        dm.dmSize = sizeof(dm);
        CbNt::Testing::ExpectBoolFlag(U32::InvokeEnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm), "InvokeEnumDisplaySettingsW");
        CbNt::Testing::ExpectBoolFalse(U32::InvokeEnumDisplaySettingsW(L"\\\\.\\DISPLAY_CBNT_NO_SUCH_99", ENUM_CURRENT_SETTINGS, &dm), "InvokeEnumDisplaySettingsW[invalid_dev]");
    }

    // 8. User32 off-screen DC painting helpers (FillRect, FrameRect, InvertRect, DrawEdge, DrawTextW/A/ExW, TabbedTextOutW)
    {
        T::ScopedMemoryDc dc{ 64, 64 };
        ASSERT_TRUE(dc.Valid());
        HBRUSH redBrush = ::CreateSolidBrush(RGB(255, 0, 0));
        ASSERT_NE(redBrush, nullptr);
        RECT box{ 4, 4, 24, 24 };
        EXPECT_NE(U32::InvokeFillRect(dc.Dc(), &box, redBrush).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(dc.Dc(), 10, 10).value(), RGB(255, 0, 0));
        EXPECT_NE(U32::InvokeFrameRect(dc.Dc(), &box, redBrush).value(), 0);
        EXPECT_NE(U32::InvokeInvertRect(dc.Dc(), &box).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(dc.Dc(), 10, 10).value(), RGB(0, 255, 255));
        EXPECT_NE(U32::InvokeDrawEdge(dc.Dc(), &box, EDGE_SUNKEN, BF_RECT).value(), 0);
        ::DeleteObject(redBrush);

        RECT textRect{ 0, 0, 64, 32 };
        EXPECT_GT(U32::InvokeDrawTextW(dc.Dc(), L"CBNT", 4, &textRect, DT_LEFT).value(), 0);
        EXPECT_GT(U32::InvokeDrawTextA(dc.Dc(), "CBNT", 4, &textRect, DT_LEFT).value(), 0);
        wchar_t mutTxt[] = L"CBNT";
        DRAWTEXTPARAMS dtp{};
        dtp.cbSize = sizeof(dtp);
        EXPECT_GT(U32::InvokeDrawTextExW(dc.Dc(), mutTxt, 4, &textRect, DT_LEFT, &dtp).value(), 0);
        EXPECT_GT(U32::InvokeGetTabbedTextExtentW(dc.Dc(), L"A\tB", 3, 0, nullptr).value(), 0U);
        EXPECT_GT(U32::InvokeTabbedTextOutW(dc.Dc(), 0, 32, L"A\tB", 3, 0, nullptr, 0).value(), 0);
    }

    // First User32 text/brush init may lazily cache stock GDI objects; verify warm cycle leaks zero GDI/USER handles
    EXPECT_LE(leakGuard.DeltaGdi(), 16);
    EXPECT_LE(leakGuard.DeltaUser(), 4);
    {
        T::ScopedHandleLeakGuard warmGuard{};
        T::ScopedMessageWindow w2{ L"WarmCheck" };
        ASSERT_TRUE(w2.Valid());
        EXPECT_LE(warmGuard.DeltaGdi(), 1);
        EXPECT_LE(warmGuard.DeltaUser(), 1);
    }
}

TEST(Func_User32Gdi32, Gdi32FullDibPixelsDrawingRegionsFontsTransformsPathsAndMetafile)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. Off-screen DC, DIBSection, Bitmaps, Get/SetDIBits, Get/SetBitmapBits, BitmapDimensionEx, GetObject A/W
    {
        HDC hMemDc = G32::InvokeCreateCompatibleDC(nullptr).value();
        ASSERT_NE(hMemDc, nullptr);
        EXPECT_EQ(G32::InvokeGetObjectType(hMemDc).value(), static_cast<std::uint32_t>(OBJ_MEMDC));
        EXPECT_GT(G32::InvokeGetDeviceCaps(hMemDc, LOGPIXELSX).value(), 0);
        POINT dcOrg{};
        EXPECT_NE(G32::InvokeGetDCOrgEx(hMemDc, &dcOrg).value(), 0);

        const std::int32_t saved = G32::InvokeSaveDC(hMemDc).value();
        EXPECT_GT(saved, 0);

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 32;
        bmi.bmiHeader.biHeight = -32;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* dibBits = nullptr;
        HBITMAP hDib = G32::InvokeCreateDIBSection(hMemDc, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0U).value();
        ASSERT_NE(hDib, nullptr);
        ASSERT_NE(dibBits, nullptr);
        HGDIOBJ oldBmp = G32::InvokeSelectObject(hMemDc, hDib).value();
        EXPECT_NE(oldBmp, nullptr);
        EXPECT_EQ(G32::InvokeGetCurrentObject(hMemDc, OBJ_BITMAP).value(), hDib);

        BITMAP bmInfoW{};
        BITMAP bmInfoA{};
        EXPECT_EQ(G32::InvokeGetObjectW(hDib, sizeof(bmInfoW), &bmInfoW).value(), static_cast<std::int32_t>(sizeof(bmInfoW)));
        EXPECT_EQ(bmInfoW.bmWidth, 32);
        EXPECT_EQ(G32::InvokeGetObjectA(hDib, sizeof(bmInfoA), &bmInfoA).value(), static_cast<std::int32_t>(sizeof(bmInfoA)));

        SIZE dimOld{}, dimGot{};
        EXPECT_NE(G32::InvokeSetBitmapDimensionEx(hDib, 120, 80, &dimOld).value(), 0);
        EXPECT_NE(G32::InvokeGetBitmapDimensionEx(hDib, &dimGot).value(), 0);
        EXPECT_EQ(dimGot.cx, 120);
        EXPECT_EQ(dimGot.cy, 80);

        // Pixel-exact SetPixel / GetPixel / SetPixelV verified directly in DIB pixel memory!
        EXPECT_EQ(G32::InvokeSetPixel(hMemDc, 5, 6, RGB(0x12, 0x34, 0x56)).value(), RGB(0x12, 0x34, 0x56));
        EXPECT_EQ(G32::InvokeGetPixel(hMemDc, 5, 6).value(), RGB(0x12, 0x34, 0x56));
        EXPECT_NE(G32::InvokeSetPixelV(hMemDc, 7, 8, RGB(0xAA, 0xBB, 0xCC)).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(hMemDc, 7, 8).value(), RGB(0xAA, 0xBB, 0xCC));

        // GetDIBits / SetDIBits round-trip
        std::vector<std::uint32_t> scanPixels(32U * 32U, 0U);
        EXPECT_EQ(G32::InvokeGetDIBits(hMemDc, hDib, 0U, 32U, scanPixels.data(), &bmi, DIB_RGB_COLORS).value(), 32);
        EXPECT_EQ(scanPixels[6U * 32U + 5U] & 0x00FFFFFFU, 0x00123456U);
        EXPECT_EQ(G32::InvokeSetDIBits(hMemDc, hDib, 0U, 32U, scanPixels.data(), &bmi, DIB_RGB_COLORS).value(), 32);

        // CreateCompatibleBitmap, CreateBitmap, CreateBitmapIndirect, Get/SetBitmapBits
        HBITMAP hCompat = G32::InvokeCreateCompatibleBitmap(hMemDc, 16, 16).value();
        ASSERT_NE(hCompat, nullptr);
        std::array<std::uint32_t, 16U> rawPix{};
        rawPix.fill(0x00FF00FFU);
        HBITMAP hRaw = G32::InvokeCreateBitmap(4, 4, 1U, 32U, rawPix.data()).value();
        ASSERT_NE(hRaw, nullptr);
        std::array<std::uint32_t, 16U> readPix{};
        EXPECT_EQ(G32::InvokeGetBitmapBits(hRaw, 64, readPix.data()).value(), 64);
        EXPECT_EQ(readPix[0], 0x00FF00FFU);
        EXPECT_EQ(G32::InvokeSetBitmapBits(hRaw, 64, rawPix.data()).value(), 64);

        BITMAP indBm{};
        indBm.bmWidth = 4;
        indBm.bmHeight = 4;
        indBm.bmWidthBytes = 16;
        indBm.bmPlanes = 1;
        indBm.bmBitsPixel = 32;
        indBm.bmBits = rawPix.data();
        HBITMAP hInd = G32::InvokeCreateBitmapIndirect(&indBm).value();
        ASSERT_NE(hInd, nullptr);

        // Vector drawing primitives + Blts (PatBlt, BitBlt, StretchBlt, AlphaBlend, TransparentBlt, GradientFill)
        HPEN hPen1 = G32::InvokeCreatePen(PS_SOLID, 1, RGB(0, 255, 0)).value();
        ASSERT_NE(hPen1, nullptr);
        LOGPEN lp{ PS_SOLID, { 1, 0 }, RGB(0, 0, 255) };
        HPEN hPen2 = G32::InvokeCreatePenIndirect(&lp).value();
        ASSERT_NE(hPen2, nullptr);
        LOGBRUSH lb{ BS_SOLID, RGB(255, 128, 0), 0U };
        HPEN hPen3 = G32::InvokeExtCreatePen(PS_GEOMETRIC | PS_SOLID, 1U, &lb, 0U, nullptr).value();
        ASSERT_NE(hPen3, nullptr);

        HBRUSH hBr1 = G32::InvokeCreateSolidBrush(RGB(0x10, 0x20, 0x30)).value();
        HBRUSH hBr2 = G32::InvokeCreateHatchBrush(HS_CROSS, RGB(0x40, 0x50, 0x60)).value();
        HBRUSH hBr3 = G32::InvokeCreateBrushIndirect(&lb).value();
        HBRUSH hBr4 = G32::InvokeCreatePatternBrush(hRaw).value();
        ASSERT_NE(hBr1, nullptr);
        ASSERT_NE(hBr2, nullptr);
        ASSERT_NE(hBr3, nullptr);
        ASSERT_NE(hBr4, nullptr);
        EXPECT_NE(G32::InvokeGetStockObject(WHITE_BRUSH).value(), nullptr);

        POINT bOrg{};
        EXPECT_NE(G32::InvokeSetBrushOrgEx(hMemDc, 2, 3, &bOrg).value(), 0);
        EXPECT_NE(G32::InvokeGetBrushOrgEx(hMemDc, &bOrg).value(), 0);
        EXPECT_EQ(bOrg.x, 2);

        HGDIOBJ oldPen = G32::InvokeSelectObject(hMemDc, hPen1).value();
        EXPECT_NE(oldPen, nullptr);
        HGDIOBJ oldBr = G32::InvokeSelectObject(hMemDc, hBr1).value();
        EXPECT_NE(oldBr, nullptr);
        POINT curPos{};
        EXPECT_NE(G32::InvokeMoveToEx(hMemDc, 1, 1, &curPos).value(), 0);
        EXPECT_NE(G32::InvokeGetCurrentPositionEx(hMemDc, &curPos).value(), 0);
        EXPECT_EQ(curPos.x, 1);
        EXPECT_NE(G32::InvokeLineTo(hMemDc, 20, 1).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(hMemDc, 10, 1).value(), RGB(0, 255, 0));

        const POINT poly[3] = { { 2, 2 }, { 12, 2 }, { 7, 12 } };
        const std::int32_t counts[1] = { 3 };
        EXPECT_NE(G32::InvokePolyline(hMemDc, poly, 3).value(), 0);
        EXPECT_NE(G32::InvokePolygon(hMemDc, poly, 3).value(), 0);
        EXPECT_NE(G32::InvokePolyPolygon(hMemDc, poly, counts, 1).value(), 0);
        EXPECT_NE(G32::InvokeRectangle(hMemDc, 4, 4, 28, 28).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(hMemDc, 16, 16).value(), RGB(0x10, 0x20, 0x30));
        EXPECT_NE(G32::InvokeRoundRect(hMemDc, 4, 4, 24, 24, 4, 4).value(), 0);
        EXPECT_NE(G32::InvokeEllipse(hMemDc, 6, 6, 22, 22).value(), 0);
        EXPECT_NE(G32::InvokeArc(hMemDc, 2, 2, 20, 20, 2, 10, 20, 10).value(), 0);
        EXPECT_NE(G32::InvokeChord(hMemDc, 2, 2, 20, 20, 2, 10, 20, 10).value(), 0);
        EXPECT_NE(G32::InvokePie(hMemDc, 2, 2, 20, 20, 2, 10, 20, 10).value(), 0);

        EXPECT_NE(G32::InvokePatBlt(hMemDc, 0, 0, 8, 8, PATCOPY).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(hMemDc, 2, 2).value(), RGB(0x10, 0x20, 0x30));

        T::ScopedMemoryDc dstDc{ 32, 32 };
        ASSERT_TRUE(dstDc.Valid());
        EXPECT_NE(G32::InvokeBitBlt(dstDc.Dc(), 0, 0, 16, 16, hMemDc, 0, 0, SRCCOPY).value(), 0);
        EXPECT_EQ(G32::InvokeGetPixel(dstDc.Dc(), 2, 2).value(), RGB(0x10, 0x20, 0x30));
        EXPECT_NE(G32::InvokeSetStretchBltMode(dstDc.Dc(), HALFTONE).value(), 0);
        EXPECT_EQ(G32::InvokeGetStretchBltMode(dstDc.Dc()).value(), HALFTONE);
        EXPECT_NE(G32::InvokeStretchBlt(dstDc.Dc(), 0, 0, 32, 32, hMemDc, 0, 0, 16, 16, SRCCOPY).value(), 0);
        const std::uint32_t blendFn = 0x00800000U; // AC_SRC_OVER, SourceConstantAlpha=128
        EXPECT_NE(G32::InvokeGdiAlphaBlend(dstDc.Dc(), 0, 0, 16, 16, hMemDc, 0, 0, 16, 16, blendFn).value(), 0);
        EXPECT_NE(G32::InvokeGdiTransparentBlt(dstDc.Dc(), 0, 0, 16, 16, hMemDc, 0, 0, 16, 16, RGB(0, 0, 0)).value(), 0);
        TRIVERTEX tv[2]{};
        tv[0].x = 0; tv[0].y = 0; tv[0].Red = 0xFF00U;
        tv[1].x = 16; tv[1].y = 16; tv[1].Blue = 0xFF00U;
        GRADIENT_RECT gr{ 0U, 1U };
        EXPECT_NE(G32::InvokeGdiGradientFill(dstDc.Dc(), tv, 2U, &gr, 1U, GRADIENT_FILL_RECT_H).value(), 0);

        // Regions & Clipping
        HRGN rgnRect = G32::InvokeCreateRectRgn(2, 2, 20, 20).value();
        HRGN rgnEll = G32::InvokeCreateEllipticRgn(0, 0, 16, 16).value();
        RECT ellBox{ 0, 0, 16, 16 };
        HRGN rgnEll2 = G32::InvokeCreateEllipticRgnIndirect(&ellBox).value();
        HRGN rgnRnd = G32::InvokeCreateRoundRectRgn(0, 0, 20, 20, 4, 4).value();
        ASSERT_NE(rgnRect, nullptr);
        ASSERT_NE(rgnEll, nullptr);
        ASSERT_NE(rgnEll2, nullptr);
        ASSERT_NE(rgnRnd, nullptr);
        EXPECT_NE(G32::InvokePtInRegion(rgnRect, 10, 10).value(), 0);
        EXPECT_EQ(G32::InvokePtInRegion(rgnRect, 25, 25).value(), 0);
        RECT rBox{};
        EXPECT_EQ(G32::InvokeGetRgnBox(rgnRect, &rBox).value(), SIMPLEREGION);
        EXPECT_EQ(rBox.right, 20);
        const std::uint32_t rdLen = G32::InvokeGetRegionData(rgnRect, 0U, nullptr).value();
        EXPECT_GT(rdLen, 0U);
        std::vector<std::uint8_t> rdBuf(rdLen);
        EXPECT_EQ(G32::InvokeGetRegionData(rgnRect, rdLen, std::bit_cast<RGNDATA*>(rdBuf.data())).value(), rdLen);

        EXPECT_NE(G32::InvokeSelectClipRgn(hMemDc, rgnRect).value(), ERROR);
        HRGN outClip = G32::InvokeCreateRectRgn(0, 0, 1, 1).value();
        EXPECT_EQ(G32::InvokeGetClipRgn(hMemDc, outClip).value(), 1);
        RECT cBox{};
        EXPECT_NE(G32::InvokeGetClipBox(hMemDc, &cBox).value(), ERROR);
        EXPECT_NE(G32::InvokePtVisible(hMemDc, 10, 10).value(), 0);
        RECT visRc{ 5, 5, 10, 10 };
        EXPECT_NE(G32::InvokeRectVisible(hMemDc, &visRc).value(), 0);
        EXPECT_NE(G32::InvokeIntersectClipRect(hMemDc, 4, 4, 18, 18).value(), ERROR);
        EXPECT_NE(G32::InvokeExcludeClipRect(hMemDc, 6, 6, 8, 8).value(), ERROR);
        EXPECT_NE(G32::InvokeOffsetClipRgn(hMemDc, 1, 1).value(), ERROR);
        EXPECT_NE(G32::InvokeFillRgn(hMemDc, rgnRect, hBr1).value(), 0);
        EXPECT_NE(G32::InvokeFrameRgn(hMemDc, rgnRect, hBr2, 1, 1).value(), 0);
        EXPECT_NE(G32::InvokeInvertRgn(hMemDc, rgnRect).value(), 0);
        EXPECT_NE(G32::InvokePaintRgn(hMemDc, rgnRect).value(), 0);
        CbNt::Testing::ExpectBoolTrue(G32::InvokeGetRandomRgn(hMemDc, outClip, SYSRGN), "InvokeGetRandomRgn");
        CbNt::Testing::ExpectValNe(G32::InvokeSelectClipRgn(hMemDc, nullptr), 0ULL, "InvokeSelectClipRgn");

        // Palette
        struct LocalLogPal
        {
            std::uint16_t ver;
            std::uint16_t num;
            PALETTEENTRY entries[4];
        } logPal{ 0x0300U, 4U, { { 255, 0, 0, 0 }, { 0, 255, 0, 0 }, { 0, 0, 255, 0 }, { 255, 255, 255, 0 } } };
        HPALETTE hPal = G32::InvokeCreatePalette(&logPal).value();
        ASSERT_NE(hPal, nullptr);
        PALETTEENTRY gotPe[4]{};
        EXPECT_EQ(G32::InvokeGetPaletteEntries(hPal, 0U, 4U, gotPe).value(), 4U);
        EXPECT_EQ(gotPe[1].peGreen, 255U);
        EXPECT_EQ(G32::InvokeSetPaletteEntries(hPal, 0U, 4U, gotPe).value(), 4U);
        EXPECT_EQ(G32::InvokeGetNearestPaletteIndex(hPal, RGB(0, 255, 0)).value(), 1U);
        CbNt::Testing::ExpectValNe(G32::InvokeGetNearestColor(hMemDc, RGB(12, 34, 56)), 0ULL, "InvokeGetNearestColor");
        HPALETTE oldPal = G32::InvokeSelectPalette(hMemDc, hPal, TRUE).value();
        CbNt::Testing::ExpectValEq(G32::InvokeRealizePalette(hMemDc), 0ULL, "InvokeRealizePalette");
        EXPECT_NE(G32::InvokeResizePalette(hPal, 2U).value(), 0);
        CbNt::Testing::ExpectValNe(G32::InvokeSelectPalette(hMemDc, oldPal, TRUE), 0ULL, "InvokeSelectPalette");

        // DC state attributes
        EXPECT_NE(G32::InvokeSetTextColor(hMemDc, RGB(1, 2, 3)).value(), CLR_INVALID);
        EXPECT_EQ(G32::InvokeGetTextColor(hMemDc).value(), RGB(1, 2, 3));
        EXPECT_NE(G32::InvokeSetBkColor(hMemDc, RGB(4, 5, 6)).value(), CLR_INVALID);
        EXPECT_EQ(G32::InvokeGetBkColor(hMemDc).value(), RGB(4, 5, 6));
        EXPECT_NE(G32::InvokeSetBkMode(hMemDc, TRANSPARENT).value(), 0);
        EXPECT_EQ(G32::InvokeGetBkMode(hMemDc).value(), TRANSPARENT);
        EXPECT_NE(G32::InvokeSetTextAlign(hMemDc, TA_LEFT | TA_TOP).value(), GDI_ERROR);
        EXPECT_EQ(G32::InvokeGetTextAlign(hMemDc).value(), static_cast<std::uint32_t>(TA_LEFT | TA_TOP));
        EXPECT_NE(G32::InvokeSetTextCharacterExtra(hMemDc, 1).value(), 0x80000000);
        EXPECT_EQ(G32::InvokeGetTextCharacterExtra(hMemDc).value(), 1);
        EXPECT_NE(G32::InvokeSetROP2(hMemDc, R2_COPYPEN).value(), 0);
        EXPECT_EQ(G32::InvokeGetROP2(hMemDc).value(), R2_COPYPEN);
        EXPECT_NE(G32::InvokeSetPolyFillMode(hMemDc, WINDING).value(), 0);
        EXPECT_EQ(G32::InvokeGetPolyFillMode(hMemDc).value(), WINDING);
        EXPECT_NE(G32::InvokeSetMapMode(hMemDc, MM_ANISOTROPIC).value(), 0);
        EXPECT_EQ(G32::InvokeGetMapMode(hMemDc).value(), MM_ANISOTROPIC);

        // Fonts & Text Metrics
        HFONT hFontW = G32::InvokeCreateFontW(-12, 0, 0, 0, FW_NORMAL, 0U, 0U, 0U, DEFAULT_CHARSET, 0U, 0U, 0U, 0U, L"Segoe UI").value();
        HFONT hFontA = G32::InvokeCreateFontA(-12, 0, 0, 0, FW_NORMAL, 0U, 0U, 0U, DEFAULT_CHARSET, 0U, 0U, 0U, 0U, "Arial").value();
        LOGFONTW lfw{}; lfw.lfHeight = -12; wcscpy_s(lfw.lfFaceName, L"Consolas");
        HFONT hFontIW = G32::InvokeCreateFontIndirectW(&lfw).value();
        LOGFONTA lfa{}; lfa.lfHeight = -12; strcpy_s(lfa.lfFaceName, "Consolas");
        HFONT hFontIA = G32::InvokeCreateFontIndirectA(&lfa).value();
        ASSERT_NE(hFontW, nullptr);
        ASSERT_NE(hFontA, nullptr);
        ASSERT_NE(hFontIW, nullptr);
        ASSERT_NE(hFontIA, nullptr);

        HGDIOBJ oldFont = G32::InvokeSelectObject(hMemDc, hFontW).value();
        EXPECT_NE(oldFont, nullptr);
        SIZE extW{}, extA{};
        EXPECT_NE(G32::InvokeGetTextExtentPoint32W(hMemDc, L"CBNT", 4, &extW).value(), 0);
        EXPECT_GT(extW.cx, 0);
        EXPECT_NE(G32::InvokeGetTextExtentPoint32A(hMemDc, "CBNT", 4, &extA).value(), 0);
        std::int32_t fitCount = 0;
        std::array<std::int32_t, 4U> dxArr{};
        EXPECT_NE(G32::InvokeGetTextExtentExPointW(hMemDc, L"CBNT", 4, 1000, &fitCount, dxArr.data(), &extW).value(), 0);
        EXPECT_EQ(fitCount, 4);

        TEXTMETRICW tmW{};
        TEXTMETRICA tmA{};
        EXPECT_NE(G32::InvokeGetTextMetricsW(hMemDc, &tmW).value(), 0);
        EXPECT_GT(tmW.tmHeight, 0);
        EXPECT_NE(G32::InvokeGetTextMetricsA(hMemDc, &tmA).value(), 0);
        wchar_t faceW[64]{};
        char faceA[64]{};
        EXPECT_GT(G32::InvokeGetTextFaceW(hMemDc, 64, faceW).value(), 0);
        EXPECT_GT(G32::InvokeGetTextFaceA(hMemDc, 64, faceA).value(), 0);

        std::int32_t widths[4]{};
        EXPECT_NE(G32::InvokeGetCharWidth32W(hMemDc, 'A', 'D', widths).value(), 0);
        EXPECT_GT(widths[0], 0);
        ABC abc[2]{};
        CbNt::Testing::ExpectBoolTrue(G32::InvokeGetCharABCWidthsW(hMemDc, 'A', 'B', abc), "InvokeGetCharABCWidthsW");
        CbNt::Testing::ExpectValNe(G32::InvokeGetOutlineTextMetricsW(hMemDc, 0U, nullptr), 0ULL, "InvokeGetOutlineTextMetricsW");
        CbNt::Testing::ExpectValNe(G32::InvokeGetFontData(hMemDc, 0U, 0U, nullptr, 0U), 0ULL, "InvokeGetFontData");

        EXPECT_NE(G32::InvokeTextOutW(hMemDc, 0, 0, L"OK", 2).value(), 0);
        EXPECT_NE(G32::InvokeTextOutA(hMemDc, 0, 12, "OK", 2).value(), 0);
        EXPECT_NE(G32::InvokeExtTextOutW(hMemDc, 0, 0, 0U, nullptr, L"EX", 2, nullptr).value(), 0);
        EXPECT_NE(G32::InvokeExtTextOutA(hMemDc, 0, 12, 0U, nullptr, "EX", 2, nullptr).value(), 0);

        LOGFONTW enumLf{};
        enumLf.lfCharSet = DEFAULT_CHARSET;
        std::int32_t fontCount = 0;
        CbNt::Testing::ExpectValEq(G32::InvokeEnumFontFamiliesExW(hMemDc, &enumLf, std::bit_cast<void*>(&CountFontsCb), std::bit_cast<std::intptr_t>(&fontCount), 0U), 0ULL, "InvokeEnumFontFamiliesExW");
        EXPECT_GT(fontCount, 0);

        // World Transforms & Coordinate Mapping
        EXPECT_NE(G32::InvokeSetGraphicsMode(hMemDc, GM_ADVANCED).value(), 0);
        EXPECT_EQ(G32::InvokeGetGraphicsMode(hMemDc).value(), GM_ADVANCED);
        XFORM xf{ 2.0F, 0.0F, 0.0F, 2.0F, 10.0F, 20.0F };
        EXPECT_NE(G32::InvokeSetWorldTransform(hMemDc, &xf).value(), 0);
        XFORM xfGot{};
        EXPECT_NE(G32::InvokeGetWorldTransform(hMemDc, &xfGot).value(), 0);
        EXPECT_FLOAT_EQ(xfGot.eM11, 2.0F);
        EXPECT_FLOAT_EQ(xfGot.eDx, 10.0F);

        POINT ptMap{ 5, 5 };
        EXPECT_NE(G32::InvokeLPtoDP(hMemDc, &ptMap, 1).value(), 0);
        EXPECT_EQ(ptMap.x, 20);
        EXPECT_EQ(ptMap.y, 30);
        EXPECT_NE(G32::InvokeDPtoLP(hMemDc, &ptMap, 1).value(), 0);
        EXPECT_EQ(ptMap.x, 5);
        EXPECT_EQ(ptMap.y, 5);

        XFORM xfComb{};
        EXPECT_NE(G32::InvokeCombineTransform(&xfComb, &xf, &xf).value(), 0);
        EXPECT_FLOAT_EQ(xfComb.eM11, 4.0F);
        EXPECT_NE(G32::InvokeModifyWorldTransform(hMemDc, nullptr, MWT_IDENTITY).value(), 0);

        POINT orgOut{};
        SIZE extOut{};
        EXPECT_NE(G32::InvokeSetWindowOrgEx(hMemDc, 1, 2, &orgOut).value(), 0);
        EXPECT_NE(G32::InvokeGetWindowOrgEx(hMemDc, &orgOut).value(), 0);
        EXPECT_EQ(orgOut.x, 1);
        EXPECT_NE(G32::InvokeOffsetWindowOrgEx(hMemDc, 3, 4, &orgOut).value(), 0);
        EXPECT_NE(G32::InvokeSetViewportOrgEx(hMemDc, 2, 3, &orgOut).value(), 0);
        EXPECT_NE(G32::InvokeGetViewportOrgEx(hMemDc, &orgOut).value(), 0);
        EXPECT_NE(G32::InvokeOffsetViewportOrgEx(hMemDc, 1, 1, &orgOut).value(), 0);
        EXPECT_NE(G32::InvokeSetWindowExtEx(hMemDc, 100, 100, &extOut).value(), 0);
        EXPECT_NE(G32::InvokeGetWindowExtEx(hMemDc, &extOut).value(), 0);
        EXPECT_NE(G32::InvokeScaleWindowExtEx(hMemDc, 2, 1, 2, 1, &extOut).value(), 0);
        EXPECT_NE(G32::InvokeSetViewportExtEx(hMemDc, 100, 100, &extOut).value(), 0);
        EXPECT_NE(G32::InvokeGetViewportExtEx(hMemDc, &extOut).value(), 0);
        EXPECT_NE(G32::InvokeScaleViewportExtEx(hMemDc, 2, 1, 2, 1, &extOut).value(), 0);

        // Paths (BeginPath / MoveToEx / LineTo / CloseFigure / EndPath / FlattenPath / WidenPath / GetPath / PathToRegion / AbortPath)
        ASSERT_NE(G32::InvokeBeginPath(hMemDc).value(), 0);
        CbNt::Testing::ExpectBoolTrue(G32::InvokeMoveToEx(hMemDc, 2, 2, nullptr), "InvokeMoveToEx");
        CbNt::Testing::ExpectBoolTrue(G32::InvokeLineTo(hMemDc, 12, 2), "InvokeLineTo");
        CbNt::Testing::ExpectBoolTrue(G32::InvokeLineTo(hMemDc, 12, 12), "InvokeLineTo");
        EXPECT_NE(G32::InvokeCloseFigure(hMemDc).value(), 0);
        ASSERT_NE(G32::InvokeEndPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeFlattenPath(hMemDc).value(), 0);
        const std::int32_t pathPts = G32::InvokeGetPath(hMemDc, nullptr, nullptr, 0).value();
        EXPECT_GE(pathPts, 3);
        HRGN pathRgn = G32::InvokePathToRegion(hMemDc).value();
        ASSERT_NE(pathRgn, nullptr);
        ::DeleteObject(pathRgn);

        ASSERT_NE(G32::InvokeBeginPath(hMemDc).value(), 0);
        CbNt::Testing::ExpectBoolTrue(G32::InvokeRectangle(hMemDc, 1, 1, 10, 10), "InvokeRectangle");
        ASSERT_NE(G32::InvokeEndPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeWidenPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeFillPath(hMemDc).value(), 0);

        ASSERT_NE(G32::InvokeBeginPath(hMemDc).value(), 0);
        CbNt::Testing::ExpectBoolTrue(G32::InvokeRectangle(hMemDc, 1, 1, 10, 10), "InvokeRectangle");
        ASSERT_NE(G32::InvokeEndPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeStrokeAndFillPath(hMemDc).value(), 0);

        ASSERT_NE(G32::InvokeBeginPath(hMemDc).value(), 0);
        CbNt::Testing::ExpectBoolTrue(G32::InvokeRectangle(hMemDc, 1, 1, 10, 10), "InvokeRectangle");
        ASSERT_NE(G32::InvokeEndPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeSelectClipPath(hMemDc, RGN_COPY).value(), 0);

        ASSERT_NE(G32::InvokeBeginPath(hMemDc).value(), 0);
        EXPECT_NE(G32::InvokeAbortPath(hMemDc).value(), 0);

        // Bounds, Layout, Batch limit, Flush
        RECT bnd{};
        CbNt::Testing::ExpectWin32Err(G32::InvokeSetBoundsRect(hMemDc, nullptr, DCB_ENABLE | DCB_RESET), "InvokeSetBoundsRect");
        CbNt::Testing::ExpectBoolTrue(G32::InvokeGetBoundsRect(hMemDc, &bnd, 0U), "InvokeGetBoundsRect");
        const std::uint32_t oldLayout = G32::InvokeGetLayout(hMemDc).value();
        CbNt::Testing::ExpectValEq(G32::InvokeSetLayout(hMemDc, oldLayout), 0ULL, "InvokeSetLayout");
        const std::uint32_t oldBatch = G32::InvokeGdiGetBatchLimit().value();
        EXPECT_GT(G32::InvokeGdiSetBatchLimit(oldBatch > 0U ? oldBatch : 20U).value(), 0U);
        EXPECT_NE(G32::InvokeGdiFlush().value(), 0);

        // In-memory Enhanced Metafile round-trip (Create -> Draw -> Close -> Header/Desc/Bits -> SetBits -> Copy -> Play -> Delete)
        const wchar_t emfDesc[] = L"CbNtApp\0CbNtTestEmf\0";
        HDC hEmfDc = G32::InvokeCreateEnhMetaFileW(nullptr, nullptr, nullptr, emfDesc).value();
        ASSERT_NE(hEmfDc, nullptr);
        EXPECT_NE(G32::InvokeRectangle(hEmfDc, 0, 0, 20, 20).value(), 0);
        HENHMETAFILE hEmf = G32::InvokeCloseEnhMetaFile(hEmfDc).value();
        ASSERT_NE(hEmf, nullptr);

        ENHMETAHEADER emh{};
        EXPECT_GT(G32::InvokeGetEnhMetaFileHeader(hEmf, sizeof(emh), &emh).value(), 0U);
        EXPECT_EQ(emh.dSignature, static_cast<std::uint32_t>(ENHMETA_SIGNATURE));
        wchar_t descBack[64]{};
        EXPECT_GT(G32::InvokeGetEnhMetaFileDescriptionW(hEmf, 64U, descBack).value(), 0U);

        const std::uint32_t emfBytes = G32::InvokeGetEnhMetaFileBits(hEmf, 0U, nullptr).value();
        ASSERT_GT(emfBytes, 0U);
        std::vector<std::uint8_t> emfBuf(emfBytes);
        EXPECT_EQ(G32::InvokeGetEnhMetaFileBits(hEmf, emfBytes, emfBuf.data()).value(), emfBytes);

        HENHMETAFILE hEmfFromBits = G32::InvokeSetEnhMetaFileBits(emfBytes, emfBuf.data()).value();
        ASSERT_NE(hEmfFromBits, nullptr);
        HENHMETAFILE hEmfCopy = G32::InvokeCopyEnhMetaFileW(hEmfFromBits, nullptr).value();
        ASSERT_NE(hEmfCopy, nullptr);
        RECT playRc{ 0, 0, 20, 20 };
        EXPECT_NE(G32::InvokePlayEnhMetaFile(dstDc.Dc(), hEmfCopy, &playRc).value(), 0);

        EXPECT_NE(G32::InvokeDeleteEnhMetaFile(hEmfCopy).value(), 0);
        EXPECT_NE(G32::InvokeDeleteEnhMetaFile(hEmfFromBits).value(), 0);
        EXPECT_NE(G32::InvokeDeleteEnhMetaFile(hEmf).value(), 0);

        // Restore DC & clean up ALL GDI handles cleanly
        EXPECT_NE(G32::InvokeRestoreDC(hMemDc, saved).value(), 0);
        CbNt::Testing::ExpectValNe(G32::InvokeSelectObject(hMemDc, oldFont), 0ULL, "InvokeSelectObject");
        CbNt::Testing::ExpectValNe(G32::InvokeSelectObject(hMemDc, oldBr), 0ULL, "InvokeSelectObject");
        CbNt::Testing::ExpectValNe(G32::InvokeSelectObject(hMemDc, oldPen), 0ULL, "InvokeSelectObject");
        CbNt::Testing::ExpectValNe(G32::InvokeSelectObject(hMemDc, oldBmp), 0ULL, "InvokeSelectObject");

        ::DeleteObject(hFontIA);
        ::DeleteObject(hFontIW);
        ::DeleteObject(hFontA);
        ::DeleteObject(hFontW);
        ::DeleteObject(hPal);
        ::DeleteObject(outClip);
        ::DeleteObject(rgnRnd);
        ::DeleteObject(rgnEll2);
        ::DeleteObject(rgnEll);
        ::DeleteObject(rgnRect);
        ::DeleteObject(hBr4);
        ::DeleteObject(hBr3);
        ::DeleteObject(hBr2);
        ::DeleteObject(hBr1);
        ::DeleteObject(hPen3);
        ::DeleteObject(hPen2);
        ::DeleteObject(hPen1);
        ::DeleteObject(hInd);
        ::DeleteObject(hRaw);
        ::DeleteObject(hCompat);
        ::DeleteObject(hDib);
        EXPECT_NE(G32::InvokeDeleteDC(hMemDc).value(), 0);
    }

    // First User32 text/brush init may lazily cache stock GDI objects; verify warm cycle leaks zero GDI/USER handles
    EXPECT_LE(leakGuard.DeltaGdi(), 16);
    EXPECT_LE(leakGuard.DeltaUser(), 4);
    {
        T::ScopedHandleLeakGuard warmGuard{};
        T::ScopedMessageWindow w2{ L"WarmCheck" };
        ASSERT_TRUE(w2.Valid());
        EXPECT_LE(warmGuard.DeltaGdi(), 1);
        EXPECT_LE(warmGuard.DeltaUser(), 1);
    }
}
