/// @file FuncRaii_User32_InputRawClipDpi.cpp
/// @brief Hand-crafted C++23 RAII positive, negative-boundary, two-phase buffer-sizing,
///        distinct flags/enum, and optional-pointer functional verification for `user32.dll`
///        raw input, keyboard/mouse, clipboard, icons, desktop/WinSta security, DPI, display
///        config, and system-query exports (including closing all cross-host ambiguous queries).
///        Zero `legacy slot-arena`, zero `legacy calibrated macros`, zero `reinterpret_cast`/
///        `const_cast`, zero handle leaks, dual-arch x64 + Win32 & Session-0 safe.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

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
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace
{
namespace U32 = CbNt::Layers::User32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtErr;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValIn;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

struct LocalInputMessageSource
{
    std::int32_t deviceType;
    std::int32_t originId;
};

#pragma pack(push, 2)
struct LocalGrpIconDirEntry
{
    std::uint8_t bWidth;
    std::uint8_t bHeight;
    std::uint8_t bColorCount;
    std::uint8_t bReserved;
    std::uint16_t wPlanes;
    std::uint16_t wBitCount;
    std::uint32_t dwBytesInRes;
    std::uint16_t nID;
};

struct LocalGrpIconDir
{
    std::uint16_t idReserved;
    std::uint16_t idType;
    std::uint16_t idCount;
    LocalGrpIconDirEntry entry;
};
#pragma pack(pop)

struct LocalDisplayConfigDeviceInfoHeader
{
    std::uint32_t type;
    std::uint32_t size;
    LUID adapterId;
    std::uint32_t id;
};

[[nodiscard]] HWND InvalidInputHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0xCAFEBABEU));
}

[[nodiscard]] HANDLE InvalidInputHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));
}

class ScopedTopHwnd final
{
  public:
    explicit ScopedTopHwnd(const wchar_t* title) noexcept
        : hwnd_(::CreateWindowExW(
              0U, L"STATIC", title, WS_OVERLAPPEDWINDOW, 0, 0, 64, 32, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr))
    {
    }
    ~ScopedTopHwnd() noexcept
    {
        if (hwnd_ != nullptr)
        {
            ::DestroyWindow(hwnd_);
        }
    }
    ScopedTopHwnd(const ScopedTopHwnd&) = delete;
    ScopedTopHwnd& operator=(const ScopedTopHwnd&) = delete;

    [[nodiscard]] HWND Get() const noexcept { return hwnd_; }
    [[nodiscard]] bool Valid() const noexcept { return hwnd_ != nullptr; }

  private:
    HWND hwnd_{ nullptr };
};

class ScopedGdiObj final
{
  public:
    explicit ScopedGdiObj(HGDIOBJ obj) noexcept : obj_(obj) {}
    ~ScopedGdiObj() noexcept
    {
        if (obj_ != nullptr)
        {
            ::DeleteObject(obj_);
        }
    }
    ScopedGdiObj(const ScopedGdiObj&) = delete;
    ScopedGdiObj& operator=(const ScopedGdiObj&) = delete;

  private:
    HGDIOBJ obj_{ nullptr };
};

} // namespace

// ============================================================================
// 1. Raw Input, Keyboard, Mouse, Clipboard & Icon Directory RAII + Two-Phase Sizing
// ============================================================================
TEST(Func_Raii_User32_InputRawClipDpi, RawInputKeyboardClipboardAndIconsRaii)
{
    Fix::ScopedMessageWindow msgWin(L"CbntRaiiInputWnd");
    ASSERT_TRUE(msgWin.Valid());
    const HWND kInvalidHwnd = InvalidInputHwnd();
    const HANDLE kInvalidH = InvalidInputHandle();

    // GetRawInputDeviceList: genuine two-phase size query -> allocated fill + negative bad cbSize
    {
        std::uint32_t cbNeeded = 0U;
        ExpectValEq(
            U32::InvokeGetRawInputDeviceList(nullptr, &cbNeeded, static_cast<std::uint32_t>(sizeof(RAWINPUTDEVICELIST))),
            0ULL,
            "GetRawInputDeviceList[size_query]");
        std::vector<RAWINPUTDEVICELIST> devBuf(cbNeeded > 0U ? static_cast<std::size_t>(cbNeeded) + 4U : 4U);
        std::uint32_t devCap = static_cast<std::uint32_t>(devBuf.size());
        const auto rFill = U32::InvokeGetRawInputDeviceList(
            devBuf.data(), &devCap, static_cast<std::uint32_t>(sizeof(RAWINPUTDEVICELIST)));
        ASSERT_TRUE(rFill.has_value());
        EXPECT_NE(*rFill, 0xFFFFFFFFU);

        // If any raw input device is enumerated, run genuine two-phase GetRawInputDeviceInfoA/W on it!
        if (*rFill > 0U && devBuf[0].hDevice != nullptr)
        {
            const HANDLE hDev = devBuf[0].hDevice;
            std::uint32_t nameCchA = 0U;
            const auto rInfoA0 = U32::InvokeGetRawInputDeviceInfoA(hDev, RIDI_DEVICENAME, nullptr, &nameCchA);
            ASSERT_TRUE(rInfoA0.has_value());
            if (*rInfoA0 == 0U && nameCchA > 0U && nameCchA < 4096U)
            {
                std::vector<char> nameBufA(static_cast<std::size_t>(nameCchA) + 2U, '\0');
                std::uint32_t cchCapA = static_cast<std::uint32_t>(nameBufA.size());
                const auto rInfoAFill = U32::InvokeGetRawInputDeviceInfoA(hDev, RIDI_DEVICENAME, nameBufA.data(), &cchCapA);
                ASSERT_TRUE(rInfoAFill.has_value());
                EXPECT_NE(*rInfoAFill, 0xFFFFFFFFU);
            }

            std::uint32_t nameCchW = 0U;
            const auto rInfoW0 = U32::InvokeGetRawInputDeviceInfoW(hDev, RIDI_DEVICENAME, nullptr, &nameCchW);
            ASSERT_TRUE(rInfoW0.has_value());
            if (*rInfoW0 == 0U && nameCchW > 0U && nameCchW < 4096U)
            {
                std::vector<wchar_t> nameBufW(static_cast<std::size_t>(nameCchW) + 2U, L'\0');
                std::uint32_t cchCapW = static_cast<std::uint32_t>(nameBufW.size());
                const auto rInfoWFill = U32::InvokeGetRawInputDeviceInfoW(hDev, RIDI_DEVICENAME, nameBufW.data(), &cchCapW);
                ASSERT_TRUE(rInfoWFill.has_value());
                EXPECT_NE(*rInfoWFill, 0xFFFFFFFFU);
            }

            RID_DEVICE_INFO rdi{};
            rdi.cbSize = sizeof(rdi);
            std::uint32_t rdiSz = static_cast<std::uint32_t>(sizeof(rdi));
            const auto rDiA = U32::InvokeGetRawInputDeviceInfoA(hDev, RIDI_DEVICEINFO, &rdi, &rdiSz);
            ASSERT_TRUE(rDiA.has_value());
            EXPECT_NE(*rDiA, 0xFFFFFFFFU);
            rdiSz = static_cast<std::uint32_t>(sizeof(rdi));
            const auto rDiW = U32::InvokeGetRawInputDeviceInfoW(hDev, RIDI_DEVICEINFO, &rdi, &rdiSz);
            ASSERT_TRUE(rDiW.has_value());
            EXPECT_NE(*rDiW, 0xFFFFFFFFU);
        }

        // Negative invalid-handle boundaries for GetRawInputDeviceInfoA/W & GetRawInputDeviceList
        std::uint32_t badSz = 0U;
        ExpectValEq(U32::InvokeGetRawInputDeviceList(nullptr, &badSz, 0U), 0xFFFFFFFFULL, "GetRawInputDeviceList[bad_cbsize]");
        ExpectValEq(U32::InvokeGetRawInputDeviceInfoA(kInvalidH, RIDI_DEVICENAME, nullptr, &badSz), 0xFFFFFFFFULL, "GetRawInputDeviceInfoA[invalid]");
        ExpectValEq(U32::InvokeGetRawInputDeviceInfoA(nullptr, RIDI_DEVICEINFO, nullptr, &badSz), 0xFFFFFFFFULL, "GetRawInputDeviceInfoA[null]");
        ExpectValEq(U32::InvokeGetRawInputDeviceInfoW(kInvalidH, RIDI_DEVICENAME, nullptr, &badSz), 0xFFFFFFFFULL, "GetRawInputDeviceInfoW[invalid]");
        ExpectValEq(U32::InvokeGetRawInputDeviceInfoW(nullptr, RIDI_DEVICEINFO, nullptr, &badSz), 0xFFFFFFFFULL, "GetRawInputDeviceInfoW[null]");
    }

    // GetRegisteredRawInputDevices: two-phase size query + fill + negative bad cbSize
    {
        std::uint32_t reqCount = 0U;
        const auto rReg0 = U32::InvokeGetRegisteredRawInputDevices(
            nullptr, &reqCount, static_cast<std::uint32_t>(sizeof(RAWINPUTDEVICE)));
        ASSERT_TRUE(rReg0.has_value());
        EXPECT_NE(*rReg0, 0xFFFFFFFFU);
        std::vector<RAWINPUTDEVICE> regBuf(reqCount > 0U ? static_cast<std::size_t>(reqCount) + 2U : 2U);
        std::uint32_t regCap = static_cast<std::uint32_t>(regBuf.size());
        const auto rReg1 = U32::InvokeGetRegisteredRawInputDevices(
            regBuf.data(), &regCap, static_cast<std::uint32_t>(sizeof(RAWINPUTDEVICE)));
        ASSERT_TRUE(rReg1.has_value());
        EXPECT_NE(*rReg1, 0xFFFFFFFFU);
        ExpectValEq(
            U32::InvokeGetRegisteredRawInputDevices(nullptr, &reqCount, 0U),
            0xFFFFFFFFULL,
            "GetRegisteredRawInputDevices[bad_cbsize]");
    }

    // GetRawInputBuffer, GetRawInputData, DefRawInputProc, GetRawPointerDeviceData
    {
        std::uint32_t cbRawBuf = 0U;
        const auto rRib0 = U32::InvokeGetRawInputBuffer(nullptr, &cbRawBuf, static_cast<std::uint32_t>(sizeof(RAWINPUTHEADER)));
        ASSERT_TRUE(rRib0.has_value());
        EXPECT_NE(*rRib0, 0xFFFFFFFFU);
        ExpectValEq(U32::InvokeGetRawInputBuffer(nullptr, &cbRawBuf, 0U), 0xFFFFFFFFULL, "GetRawInputBuffer[bad_hdr_sz]");

        std::uint32_t cbRid = 0U;
        ExpectValEq(
            U32::InvokeGetRawInputData(nullptr, RID_INPUT, nullptr, &cbRid, static_cast<std::uint32_t>(sizeof(RAWINPUTHEADER))),
            0xFFFFFFFFULL,
            "GetRawInputData[null_rid_input]");
        ExpectValEq(
            U32::InvokeGetRawInputData(std::bit_cast<HRAWINPUT>(kInvalidH), RID_HEADER, nullptr, &cbRid, 0U),
            0xFFFFFFFFULL,
            "GetRawInputData[invalid_hdr]");

        ExpectValEq(
            U32::InvokeDefRawInputProc(nullptr, 0, static_cast<std::uint32_t>(sizeof(RAWINPUTHEADER))),
            0ULL,
            "DefRawInputProc[zero_count]");
        ExpectValIn(
            U32::InvokeDefRawInputProc(nullptr, 0, 0U),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "DefRawInputProc[bad_hdr_sz]");

        std::int32_t propVal = 0;
        ExpectBoolFalse(U32::InvokeGetRawPointerDeviceData(0U, 0U, 0U, nullptr, nullptr), "GetRawPointerDeviceData[zero]");
        ExpectBoolFalse(U32::InvokeGetRawPointerDeviceData(1U, 1U, 1U, nullptr, &propVal), "GetRawPointerDeviceData[invalid]");
    }

    // Keyboard & Mouse: ActivateKeyboardLayout (restore!), GetKeyState, GetKeyNameTextA, GetKeyboardState,
    // GetLastInputInfo, GetInputState, GetMouseMovePointsEx, GetUnpredictedMessagePos, GetCurrentInputMessageSource, GetCIMSSM
    {
        const HKL curHkl = ::GetKeyboardLayout(0U);
        ASSERT_NE(curHkl, nullptr);
        ExpectPtrNonNull(U32::InvokeActivateKeyboardLayout(curHkl, 0U), "ActivateKeyboardLayout[current_0]");
        ExpectPtrNonNull(U32::InvokeActivateKeyboardLayout(curHkl, KLF_SETFORPROCESS), "ActivateKeyboardLayout[current_proc]");

        const auto rKsA = U32::InvokeGetKeyState('A');
        ASSERT_TRUE(rKsA.has_value());
        EXPECT_EQ(*rKsA, ::GetKeyState('A'));
        ExpectValEq(U32::InvokeGetKeyState(-1), 0ULL, "GetKeyState[invalid_neg1]");

        const std::uint32_t scanA = ::MapVirtualKeyA('A', MAPVK_VK_TO_VSC);
        const std::int32_t lParamA = static_cast<std::int32_t>(scanA << 16U);
        std::array<char, 64> keyNameA{};
        const auto rKn0 = U32::InvokeGetKeyNameTextA(lParamA, keyNameA.data(), 0);
        ExpectValEq(rKn0, 0ULL, "GetKeyNameTextA[cap0]");
        const auto rKnFill = U32::InvokeGetKeyNameTextA(lParamA, keyNameA.data(), static_cast<std::int32_t>(keyNameA.size()));
        ASSERT_TRUE(rKnFill.has_value());
        EXPECT_GT(*rKnFill, 0);
        ExpectValEq(U32::InvokeGetKeyNameTextA(0, keyNameA.data(), 64), 0ULL, "GetKeyNameTextA[zero_lparam]");

        std::array<std::uint8_t, 256> kbdState{};
        ExpectBoolTrue(U32::InvokeGetKeyboardState(kbdState.data()), "GetKeyboardState[valid]");
        ExpectBoolFalse(U32::InvokeGetKeyboardState(nullptr), "GetKeyboardState[null]");

        LASTINPUTINFO lii{};
        lii.cbSize = sizeof(lii);
        ExpectBoolTrue(U32::InvokeGetLastInputInfo(&lii), "GetLastInputInfo[valid]");
        LASTINPUTINFO badLii{};
        ExpectBoolFalse(U32::InvokeGetLastInputInfo(&badLii), "GetLastInputInfo[zero_cbsize]");

        const auto rIs1 = U32::InvokeGetInputState();
        const auto rIs2 = U32::InvokeGetInputState();
        ASSERT_TRUE(rIs1.has_value() && rIs2.has_value());
        EXPECT_EQ(*rIs1, *rIs2);

        MOUSEMOVEPOINT mpIn{};
        std::array<MOUSEMOVEPOINT, 8> mpOut{};
        ExpectValIn(
            U32::InvokeGetMouseMovePointsEx(0U, &mpIn, mpOut.data(), 8, GMMP_USE_DISPLAY_POINTS),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "GetMouseMovePointsEx[bad_cbsize]");
        ExpectValIn(
            U32::InvokeGetMouseMovePointsEx(static_cast<std::uint32_t>(sizeof(MOUSEMOVEPOINT)), nullptr, mpOut.data(), 8, GMMP_USE_HIGH_RESOLUTION_POINTS),
            { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL },
            "GetMouseMovePointsEx[null_pt]");

        const auto rUmp1 = U32::InvokeGetUnpredictedMessagePos();
        const auto rUmp2 = U32::InvokeGetUnpredictedMessagePos();
        ASSERT_TRUE(rUmp1.has_value() && rUmp2.has_value());
        EXPECT_EQ(*rUmp1, *rUmp2);

        LocalInputMessageSource ims{};
        {
            const auto rIms = U32::InvokeGetCurrentInputMessageSource(&ims);
            ASSERT_TRUE(rIms.has_value());
            EXPECT_TRUE(*rIms == 0 || *rIms == 1);
        }
        ExpectBoolFalse(U32::InvokeGetCurrentInputMessageSource(nullptr), "GetCurrentInputMessageSource[null]");

        LocalInputMessageSource cimssm{};
        {
            const auto rCim = U32::InvokeGetCIMSSM(&cimssm);
            ASSERT_TRUE(rCim.has_value());
            EXPECT_TRUE(*rCim == 0 || *rCim == 1);
        }
        ExpectBoolFalse(U32::InvokeGetCIMSSM(nullptr), "GetCIMSSM[null]");
    }

    // Clipboard: GetUpdatedClipboardFormats (two-phase!), GetPriorityClipboardFormat, GetClipboardData, ChangeClipboardChain
    {
        std::uint32_t fmtCount = 0U;
        const auto rFmt0 = U32::InvokeGetUpdatedClipboardFormats(nullptr, 0U, &fmtCount);
        ASSERT_TRUE(rFmt0.has_value());
        EXPECT_TRUE(*rFmt0 == 0 || *rFmt0 == 1);
        std::vector<std::uint32_t> fmtBuf(fmtCount > 0U ? static_cast<std::size_t>(fmtCount) + 4U : 4U, 0U);
        std::uint32_t fmtOut = 0U;
        ExpectBoolTrue(
            U32::InvokeGetUpdatedClipboardFormats(fmtBuf.data(), static_cast<std::uint32_t>(fmtBuf.size()), &fmtOut),
            "GetUpdatedClipboardFormats[fill]");
        ExpectBoolFalse(
            U32::InvokeGetUpdatedClipboardFormats(nullptr, 0U, nullptr),
            "GetUpdatedClipboardFormats[null_count_out]");

        std::array<std::uint32_t, 2> prioList{ CF_UNICODETEXT, CF_TEXT };
        const auto rPrio = U32::InvokeGetPriorityClipboardFormat(prioList.data(), 2);
        ASSERT_TRUE(rPrio.has_value());
        EXPECT_TRUE(*rPrio == 0 || *rPrio == -1 || *rPrio == static_cast<std::int32_t>(CF_UNICODETEXT) || *rPrio == static_cast<std::int32_t>(CF_TEXT));
        ExpectValEq(U32::InvokeGetPriorityClipboardFormat(prioList.data(), 0), 0ULL, "GetPriorityClipboardFormat[zero_count]");

        // Clipboard not opened -> GetClipboardData returns nullptr cleanly without touching clipboard
        ExpectPtrNull(U32::InvokeGetClipboardData(CF_TEXT), "GetClipboardData[unopened_text]");
        ExpectPtrNull(U32::InvokeGetClipboardData(0U), "GetClipboardData[unopened_zero]");

        // ChangeClipboardChain: negative null/invalid HWND (does not disturb real clipboard chain)
        ExpectBoolFalse(U32::InvokeChangeClipboardChain(nullptr, nullptr), "ChangeClipboardChain[null]");
        ExpectBoolFalse(U32::InvokeChangeClipboardChain(kInvalidHwnd, msgWin.Get()), "ChangeClipboardChain[invalid]");
    }

    // Icons: GetIconInfoExA (live ScopedIcon + clean bitmap deletion!), LookupIconIdFromDirectory / Ex, GetCursorFrameInfo
    {
        Fix::ScopedIcon icon;
        ASSERT_TRUE(icon.Valid());
        ICONINFOEXA iie{};
        iie.cbSize = sizeof(iie);
        ExpectBoolTrue(U32::InvokeGetIconInfoExA(icon.Get(), &iie), "GetIconInfoExA[live_icon]");
        ScopedGdiObj maskGuard(iie.hbmMask);
        ScopedGdiObj colorGuard(iie.hbmColor);

        ICONINFOEXA badIie{};
        ExpectBoolFalse(U32::InvokeGetIconInfoExA(icon.Get(), &badIie), "GetIconInfoExA[zero_cbsize]");
        ExpectBoolFalse(U32::InvokeGetIconInfoExA(nullptr, &iie), "GetIconInfoExA[null_icon]");

        LocalGrpIconDir grpDir{};
        grpDir.idReserved = 0U;
        grpDir.idType = 1U; // RT_ICON
        grpDir.idCount = 1U;
        grpDir.entry.bWidth = 16U;
        grpDir.entry.bHeight = 16U;
        grpDir.entry.wPlanes = 1U;
        grpDir.entry.wBitCount = 32U;
        grpDir.entry.dwBytesInRes = 1024U;
        grpDir.entry.nID = 7U;
        auto* grpBytes = std::bit_cast<std::uint8_t*>(&grpDir);
        ExpectValEq(U32::InvokeLookupIconIdFromDirectory(grpBytes, 1), 7ULL, "LookupIconIdFromDirectory[valid_id7]");
        ExpectValEq(U32::InvokeLookupIconIdFromDirectory(nullptr, 1), 0ULL, "LookupIconIdFromDirectory[null]");

        ExpectValEq(
            U32::InvokeLookupIconIdFromDirectoryEx(grpBytes, 1, 16, 16, LR_DEFAULTCOLOR),
            7ULL,
            "LookupIconIdFromDirectoryEx[valid_16x16]");
        ExpectValEq(
            U32::InvokeLookupIconIdFromDirectoryEx(grpBytes, 1, 32, 32, LR_MONOCHROME),
            7ULL,
            "LookupIconIdFromDirectoryEx[valid_32x32_mono]");
        ExpectValEq(
            U32::InvokeLookupIconIdFromDirectoryEx(nullptr, 1, 16, 16, 0U),
            0ULL,
            "LookupIconIdFromDirectoryEx[null]");

        std::uint32_t jiffies = 0U;
        std::uint32_t steps = 0U;
        ExpectValEq(
            U32::InvokeGetCursorFrameInfo(0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&jiffies), std::bit_cast<std::uintptr_t>(&steps)),
            0ULL,
            "GetCursorFrameInfo[null_0]");
        ExpectValEq(
            U32::InvokeGetCursorFrameInfo(0U, 0U, 1U, std::bit_cast<std::uintptr_t>(&jiffies), std::bit_cast<std::uintptr_t>(&steps)),
            0ULL,
            "GetCursorFrameInfo[null_1]");
    }
}

// ============================================================================
// 2. Desktop/WinSta Security, Two-Phase UserObject Queries, DPI, DisplayConfig & Queries
// ============================================================================
TEST(Func_Raii_User32_InputRawClipDpi, DesktopSecurityDpiDisplayConfigAndQueriesRaii)
{
    Fix::ScopedMessageWindow msgWin(L"CbntRaiiDpiWnd");
    ASSERT_TRUE(msgWin.Valid());
    const HANDLE kInvalidH = InvalidInputHandle();

    // GetThreadDesktop + CloseDesktop (negative) + GetUserObjectInformationA/W (two-phase!) +
    // GetUserObjectSecurity (two-phase!) + SetUserObjectInformationA/W (UOI_TIMERPROC_EXCEPTION_SUPPRESSION = 7!)
    {
        const auto rDesk = U32::InvokeGetThreadDesktop(::GetCurrentThreadId());
        ExpectPtrNonNull(rDesk, "GetThreadDesktop[current_tid]");
        const HDESK hDesk = rDesk.value_or(nullptr);
        ASSERT_NE(hDesk, nullptr);
        ExpectPtrNull(U32::InvokeGetThreadDesktop(0U), "GetThreadDesktop[tid_0]");

        ExpectBoolFalse(U32::InvokeCloseDesktop(nullptr), "CloseDesktop[null]");
        ExpectBoolFalse(U32::InvokeCloseDesktop(std::bit_cast<HDESK>(kInvalidH)), "CloseDesktop[invalid]");

        // Two-phase GetUserObjectInformationA (UOI_NAME)
        std::uint32_t cbNeedA = 0U;
        ExpectBoolFalse(U32::InvokeGetUserObjectInformationA(hDesk, UOI_NAME, nullptr, 0U, &cbNeedA), "GetUserObjectInformationA[size_query]");
        EXPECT_GT(cbNeedA, 0U);
        std::vector<char> deskNameA(static_cast<std::size_t>(cbNeedA) + 4U, '\0');
        std::uint32_t cbGotA = 0U;
        ExpectBoolTrue(
            U32::InvokeGetUserObjectInformationA(hDesk, UOI_NAME, deskNameA.data(), static_cast<std::uint32_t>(deskNameA.size()), &cbGotA),
            "GetUserObjectInformationA[fill_name]");
        EXPECT_GT(cbGotA, 0U);
        ExpectBoolFalse(U32::InvokeGetUserObjectInformationA(kInvalidH, UOI_NAME, deskNameA.data(), 32U, &cbGotA), "GetUserObjectInformationA[invalid]");

        // Two-phase GetUserObjectInformationW (UOI_NAME + UOI_TYPE distinct nIndex!)
        std::uint32_t cbNeedW = 0U;
        ExpectBoolFalse(U32::InvokeGetUserObjectInformationW(hDesk, UOI_NAME, nullptr, 0U, &cbNeedW), "GetUserObjectInformationW[size_query]");
        EXPECT_GT(cbNeedW, 0U);
        std::vector<wchar_t> deskNameW((static_cast<std::size_t>(cbNeedW) / sizeof(wchar_t)) + 4U, L'\0');
        std::uint32_t cbGotW = 0U;
        ExpectBoolTrue(
            U32::InvokeGetUserObjectInformationW(hDesk, UOI_NAME, deskNameW.data(), static_cast<std::uint32_t>(deskNameW.size() * sizeof(wchar_t)), &cbGotW),
            "GetUserObjectInformationW[fill_name]");
        std::array<wchar_t, 64> deskTypeW{};
        ExpectBoolTrue(
            U32::InvokeGetUserObjectInformationW(hDesk, UOI_TYPE, deskTypeW.data(), static_cast<std::uint32_t>(deskTypeW.size() * sizeof(wchar_t)), &cbGotW),
            "GetUserObjectInformationW[fill_type]");
        ExpectBoolFalse(U32::InvokeGetUserObjectInformationW(kInvalidH, UOI_NAME, deskNameW.data(), 32U, &cbGotW), "GetUserObjectInformationW[invalid]");

        // Two-phase GetUserObjectSecurity (OWNER_SECURITY_INFORMATION)
        SECURITY_INFORMATION si = OWNER_SECURITY_INFORMATION;
        std::uint32_t cbSecNeed = 0U;
        const auto rSec0 = U32::InvokeGetUserObjectSecurity(hDesk, &si, nullptr, 0U, &cbSecNeed);
        ASSERT_TRUE(rSec0.has_value());
        if (*rSec0 == 0 && cbSecNeed > 0U && cbSecNeed < 65536U)
        {
            std::vector<std::uint8_t> sdBuf(static_cast<std::size_t>(cbSecNeed), 0U);
            std::uint32_t cbSecGot = 0U;
            ExpectBoolTrue(
                U32::InvokeGetUserObjectSecurity(hDesk, &si, sdBuf.data(), static_cast<std::uint32_t>(sdBuf.size()), &cbSecGot),
                "GetUserObjectSecurity[fill_sd]");
        }
        ExpectBoolFalse(U32::InvokeGetUserObjectSecurity(kInvalidH, &si, nullptr, 0U, &cbSecNeed), "GetUserObjectSecurity[invalid]");

        // SetUserObjectInformationA/W: UOI_TIMERPROC_EXCEPTION_SUPPRESSION (7) on invalid handle -> guaranteed FALSE (0)!
        std::uint32_t timerSuppress = 0U;
        ExpectBoolFalse(
            U32::InvokeSetUserObjectInformationA(nullptr, 7, &timerSuppress, static_cast<std::uint32_t>(sizeof(timerSuppress))),
            "SetUserObjectInformationA[null_uoi7]");
        ExpectBoolFalse(
            U32::InvokeSetUserObjectInformationA(kInvalidH, 7, &timerSuppress, static_cast<std::uint32_t>(sizeof(timerSuppress))),
            "SetUserObjectInformationA[invalid_uoi7]");
        ExpectBoolFalse(
            U32::InvokeSetUserObjectInformationW(nullptr, 7, &timerSuppress, static_cast<std::uint32_t>(sizeof(timerSuppress))),
            "SetUserObjectInformationW[null_uoi7]");
        ExpectBoolFalse(
            U32::InvokeSetUserObjectInformationW(kInvalidH, 7, &timerSuppress, static_cast<std::uint32_t>(sizeof(timerSuppress))),
            "SetUserObjectInformationW[invalid_uoi7]");

        // GetDesktopID: valid desktop + invalid handle
        std::uint64_t deskId = 0ULL;
        const auto rDid = U32::InvokeGetDesktopID(hDesk, &deskId);
        ASSERT_TRUE(rDid.has_value());
        EXPECT_TRUE(*rDid == 0U || *rDid == 1U);
        ExpectBoolFalse(U32::InvokeGetDesktopID(std::bit_cast<HDESK>(kInvalidH), &deskId), "GetDesktopID[invalid]");
        ExpectBoolFalse(U32::InvokeGetDesktopID(std::bit_cast<HDESK>(kInvalidH), nullptr), "GetDesktopID[invalid_null]");
    }

    // DPI & Per-Monitor Coordinates & Display Auto-Rotation & DisplayConfig
    {
        std::int32_t dpiAware = -1;
        ExpectBoolTrue(U32::InvokeGetProcessDpiAwarenessInternal(0U, &dpiAware), "GetProcessDpiAwarenessInternal[self]");
        ExpectBoolFalse(
            U32::InvokeGetProcessDpiAwarenessInternal(std::bit_cast<std::uintptr_t>(kInvalidH), &dpiAware),
            "GetProcessDpiAwarenessInternal[invalid_proc]");

        EXPECT_EQ(U32::InvokeGetDpiFromDpiAwarenessContext(DPI_AWARENESS_CONTEXT_UNAWARE).value_or(0U), 96U);
        ExpectValEq(U32::InvokeGetDpiFromDpiAwarenessContext(nullptr), 0ULL, "GetDpiFromDpiAwarenessContext[null]");

        std::uint32_t dpiX = 0U;
        std::uint32_t dpiY = 0U;
        const HMONITOR hMon = ::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
        if (hMon != nullptr)
        {
            const auto rMonDpi = U32::InvokeGetDpiForMonitorInternal(hMon, 0U /*MDT_EFFECTIVE_DPI*/, &dpiX, &dpiY);
            ASSERT_TRUE(rMonDpi.has_value());
            if (*rMonDpi != 0)
            {
                EXPECT_GT(dpiX, 0U);
                EXPECT_GT(dpiY, 0U);
            }
        }
        ExpectBoolFalse(U32::InvokeGetDpiForMonitorInternal(nullptr, 0U, &dpiX, &dpiY), "GetDpiForMonitorInternal[null]");
        ExpectBoolFalse(U32::InvokeGetDpiForMonitorInternal(kInvalidH, 1U, &dpiX, &dpiY), "GetDpiForMonitorInternal[invalid]");

        const auto rHost1 = U32::InvokeGetThreadDpiHostingBehavior();
        const auto rHost2 = U32::InvokeGetThreadDpiHostingBehavior();
        ASSERT_TRUE(rHost1.has_value() && rHost2.has_value());
        EXPECT_EQ(*rHost1, *rHost2);

        std::uint32_t orientPref = 0U;
        ExpectBoolTrue(U32::InvokeGetDisplayAutoRotationPreferences(&orientPref), "GetDisplayAutoRotationPreferences[valid]");
        ExpectBoolFalse(U32::InvokeGetDisplayAutoRotationPreferences(nullptr), "GetDisplayAutoRotationPreferences[null]");

        ScopedTopHwnd topDpi(L"CbntDpiTop");
        ASSERT_TRUE(topDpi.Valid());
        const HWND kInvalidHwnd = InvalidInputHwnd();
        POINT lpPt{ 10, 20 };
        ExpectBoolTrue(U32::InvokeLogicalToPhysicalPointForPerMonitorDPI(topDpi.Get(), &lpPt), "LogicalToPhysicalPointForPerMonitorDPI[live]");
        ExpectBoolTrue(U32::InvokeLogicalToPhysicalPointForPerMonitorDPI(nullptr, &lpPt), "LogicalToPhysicalPointForPerMonitorDPI[desktop_null_hwnd]");
        ExpectBoolFalse(U32::InvokeLogicalToPhysicalPointForPerMonitorDPI(kInvalidHwnd, &lpPt), "LogicalToPhysicalPointForPerMonitorDPI[invalid_hwnd]");
        ExpectBoolFalse(U32::InvokeLogicalToPhysicalPointForPerMonitorDPI(nullptr, nullptr), "LogicalToPhysicalPointForPerMonitorDPI[null_pt]");
        ExpectBoolTrue(U32::InvokePhysicalToLogicalPointForPerMonitorDPI(topDpi.Get(), &lpPt), "PhysicalToLogicalPointForPerMonitorDPI[live]");
        ExpectBoolTrue(U32::InvokePhysicalToLogicalPointForPerMonitorDPI(nullptr, &lpPt), "PhysicalToLogicalPointForPerMonitorDPI[desktop_null_hwnd]");
        ExpectBoolFalse(U32::InvokePhysicalToLogicalPointForPerMonitorDPI(kInvalidHwnd, &lpPt), "PhysicalToLogicalPointForPerMonitorDPI[invalid_hwnd]");
        ExpectBoolFalse(U32::InvokePhysicalToLogicalPointForPerMonitorDPI(nullptr, nullptr), "PhysicalToLogicalPointForPerMonitorDPI[null_pt]");

        // QueryDisplayConfig: two-phase with GetDisplayConfigBufferSizes + negative invalid flags
        std::uint32_t nPaths = 0U;
        std::uint32_t nModes = 0U;
        if (::GetDisplayConfigBufferSizes(QDC_ALL_PATHS, &nPaths, &nModes) == ERROR_SUCCESS && nPaths > 0U && nModes > 0U)
        {
            std::vector<DISPLAYCONFIG_PATH_INFO> paths(nPaths);
            std::vector<DISPLAYCONFIG_MODE_INFO> modes(nModes);
            const auto rQdc = U32::InvokeQueryDisplayConfig(QDC_ALL_PATHS, &nPaths, paths.data(), &nModes, modes.data(), nullptr);
            ASSERT_TRUE(rQdc.has_value());
            EXPECT_TRUE(*rQdc == ERROR_SUCCESS || *rQdc == ERROR_INSUFFICIENT_BUFFER || *rQdc == ERROR_GEN_FAILURE);
        }
        ExpectValEq(U32::InvokeQueryDisplayConfig(0U, nullptr, nullptr, nullptr, nullptr, nullptr), ERROR_INVALID_PARAMETER, "QueryDisplayConfig[zero_flags]");
        ExpectValIn(
            U32::InvokeQueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, nullptr, nullptr, nullptr, nullptr, nullptr),
            { static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), static_cast<std::uint64_t>(ERROR_ACCESS_DENIED) },
            "QueryDisplayConfig[null_ptrs]");

        LocalDisplayConfigDeviceInfoHeader dcHdr{};
        dcHdr.type = 0U;
        dcHdr.size = static_cast<std::uint32_t>(sizeof(dcHdr));
        ExpectValNe(U32::InvokeDisplayConfigGetDeviceInfo(&dcHdr), 0ULL, "DisplayConfigGetDeviceInfo[zero_hdr]");
        ExpectValNe(U32::InvokeDisplayConfigGetDeviceInfo(nullptr), 0ULL, "DisplayConfigGetDeviceInfo[null]");
        ExpectValNe(U32::InvokeDisplayConfigSetDeviceInfo(&dcHdr), 0ULL, "DisplayConfigSetDeviceInfo[zero_hdr]");
        ExpectValNe(U32::InvokeDisplayConfigSetDeviceInfo(nullptr), 0ULL, "DisplayConfigSetDeviceInfo[null]");
    }

    // Cross-host query closure + MBToWCSExt + BuildReasonArray/DestroyReasons + EvaluateProximityToRect + AppCompat/Session/Ordinals
    {
        const auto rAny1 = U32::InvokeAnyPopup();
        const auto rAny2 = U32::InvokeAnyPopup();
        ASSERT_TRUE(rAny1.has_value() && rAny2.has_value());
        EXPECT_EQ(*rAny1, *rAny2);

        const auto rDpi1 = U32::InvokeIsProcessDPIAware();
        const auto rDpi2 = U32::InvokeIsProcessDPIAware();
        ASSERT_TRUE(rDpi1.has_value() && rDpi2.has_value());
        EXPECT_EQ(*rDpi1, *rDpi2);

        const auto rComp1 = U32::InvokeIsThreadDesktopComposited();
        const auto rComp2 = U32::InvokeIsThreadDesktopComposited();
        ASSERT_TRUE(rComp1.has_value() && rComp2.has_value());
        EXPECT_EQ(*rComp1, *rComp2);

        ExpectValEq(U32::InvokeCallNextHookEx(nullptr, 0, 0U, 0), 0ULL, "CallNextHookEx[null_0]");

        // Ordinal_2548 (GetPrecisionTouchPadConfiguration), Ordinal_2549 (SetPrecisionTouchPadConfiguration), Ordinal_2597 (SetCITInfo)
        ExpectBoolFalse(U32::InvokeOrdinal_2548(nullptr), "Ordinal_2548[null]");
        ExpectBoolFalse(U32::InvokeOrdinal_2549(nullptr), "Ordinal_2549[null]");
        ExpectNtErr(U32::InvokeOrdinal_2597(0U, 0U), "Ordinal_2597[zero]");

        // MBToWCSExt
        char sampleMb[] = "CBNT";
        std::array<wchar_t, 16> outW{};
        wchar_t* outWPtr = outW.data();
        const auto rMb1 = U32::InvokeMBToWCSExt(sampleMb, 4, &outWPtr, 16, 0);
        ASSERT_TRUE(rMb1.has_value());
        EXPECT_EQ(*rMb1, 4U);
        ExpectValEq(U32::InvokeMBToWCSExt(sampleMb, 0, &outWPtr, 0, 0), 0ULL, "MBToWCSExt[zero_len]");

        // BuildReasonArray -> DestroyReasons RAII round-trip (zero heap leak!)
        std::array<std::uintptr_t, 8> reasonArr{};
        ExpectBoolTrue(U32::InvokeBuildReasonArray(reasonArr.data(), 1, 1), "BuildReasonArray[all]");
        EXPECT_NE(reasonArr[0], 0U);
        ExpectValNe(U32::InvokeDestroyReasons(reasonArr.data()), 0ULL, "DestroyReasons[after_build]");
        EXPECT_EQ(reasonArr[0], 0U);
        reasonArr.fill(0U);
        ExpectBoolTrue(U32::InvokeBuildReasonArray(reasonArr.data(), 0, 0), "BuildReasonArray[none]");
        EXPECT_NE(reasonArr[0], 0U);
        ExpectValNe(U32::InvokeDestroyReasons(reasonArr.data()), 0ULL, "DestroyReasons[after_none]");
        EXPECT_EQ(reasonArr[0], 0U);

        // EvaluateProximityToRect: real rect + TOUCH_HIT_TESTING_INPUT -> TRUE
        const RECT ctrlRc{ 0, 0, 100, 100 };
        TOUCH_HIT_TESTING_INPUT thtIn{};
        thtIn.pointerId = 1U;
        thtIn.point = POINT{ 50, 50 };
        thtIn.boundingBox = RECT{ 45, 45, 55, 55 };
        thtIn.nonOccludedBoundingBox = thtIn.boundingBox;
        thtIn.orientation = 0U;
        TOUCH_HIT_TESTING_PROXIMITY_EVALUATION thtOut{};
        ExpectBoolTrue(U32::InvokeEvaluateProximityToRect(&ctrlRc, &thtIn, &thtOut), "EvaluateProximityToRect[inside]");
        const RECT farRc{ 500, 500, 600, 600 };
        ExpectBoolTrue(U32::InvokeEvaluateProximityToRect(&farRc, &thtIn, &thtOut), "EvaluateProximityToRect[outside]");

        // AppCompat, Session, DBCS, OneCore, TSF, WinStationInfo, InputLocaleInfo
        ExpectValEq(U32::InvokeGetAppCompatFlags(nullptr, 0U), 0ULL, "GetAppCompatFlags[null_0]");
        ExpectValEq(U32::InvokeGetAppCompatFlags(nullptr, 1U), 0ULL, "GetAppCompatFlags[null_1]");
        ExpectValEq(U32::InvokeGetAppCompatFlags2(0U), 0ULL, "GetAppCompatFlags2[0]");
        ExpectValEq(U32::InvokeGetAppCompatFlags2(0x0400U), 0ULL, "GetAppCompatFlags2[0x400]");

        ExpectBoolFalse(U32::InvokeCheckProcessSession(nullptr), "CheckProcessSession[null]");
        ExpectBoolFalse(U32::InvokeCheckProcessSession(kInvalidH), "CheckProcessSession[invalid]");

        const auto rDbcs1 = U32::InvokeCheckDBCSEnabledExt();
        const auto rDbcs2 = U32::InvokeCheckDBCSEnabledExt();
        ASSERT_TRUE(rDbcs1.has_value() && rDbcs2.has_value());
        EXPECT_EQ(*rDbcs1, *rDbcs2);

        ExpectVoidOk(U32::InvokeCheckBannedOneCoreTransformApi(0U), "CheckBannedOneCoreTransformApi[0]");
        ExpectVoidOk(U32::InvokeCheckBannedOneCoreTransformApi(1U), "CheckBannedOneCoreTransformApi[1]");

        const auto rMip1 = U32::InvokeIsMouseInPointerEnabled();
        const auto rMip2 = U32::InvokeIsMouseInPointerEnabled();
        ASSERT_TRUE(rMip1.has_value() && rMip2.has_value());
        EXPECT_EQ(*rMip1, *rMip2);

        const auto rOct1 = U32::InvokeIsOneCoreTransformMode();
        const auto rOct2 = U32::InvokeIsOneCoreTransformMode();
        ASSERT_TRUE(rOct1.has_value() && rOct2.has_value());
        EXPECT_EQ(*rOct1, *rOct2);

        const auto rTsf1 = U32::InvokeIsThreadTSFEventAware(0);
        const auto rTsf2 = U32::InvokeIsThreadTSFEventAware(0);
        ASSERT_TRUE(rTsf1.has_value() && rTsf2.has_value());
        EXPECT_EQ(*rTsf1, *rTsf2);

        ExpectBoolFalse(U32::InvokeGetWinStationInfo(0U), "GetWinStationInfo[null]");
        ExpectBoolFalse(U32::InvokeGetWinStationInfo(static_cast<std::uintptr_t>(-42)), "GetWinStationInfo[neg42]");

        std::array<std::uint8_t, 64> locInfo{};
        ExpectBoolFalse(U32::InvokeGetInputLocaleInfo(0U, nullptr), "GetInputLocaleInfo[0_null]");
        ExpectBoolFalse(U32::InvokeGetInputLocaleInfo(1U, locInfo.data()), "GetInputLocaleInfo[1_buf]");
    }
}
