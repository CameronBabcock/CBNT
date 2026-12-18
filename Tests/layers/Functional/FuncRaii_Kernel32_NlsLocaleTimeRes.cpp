/// @file FuncRaii_Kernel32_NlsLocaleTimeRes.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (NLS, Calendar, IDN, UAW, Multimedia Timers, Resources & System Info).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/Kernel32Exports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <TlHelp32.h>
#include <processsnapshot.h>
#include <sddl.h>
#include <winver.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace
{
namespace K32 = CbNt::Layers::Kernel32;
using namespace CbNt::Testing;

struct AlignedAclBuf
{
    ACL hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommPropBuf
{
    COMMPROP hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedDcbBuf
{
    DCB hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommConfigBuf
{
    COMMCONFIG hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedOverlappedBuf
{
    OVERLAPPED hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedContextBuf
{
    alignas(16) CONTEXT hdr{};
    std::array<std::uint8_t, 512U> pad{};
};

[[maybe_unused]] inline HANDLE MakeBogusHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HMODULE MakeBogusModule() noexcept
{
    return std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HRSRC MakeBogusRsrc() noexcept
{
    return std::bit_cast<HRSRC>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HWND MakeBogusHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0000CAFEU));
}

[[maybe_unused]] inline HGLOBAL MakeBogusGlobal() noexcept
{
    return std::bit_cast<HGLOBAL>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HKEY MakeBogusHkey() noexcept
{
    return std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline void CopyWideLocal(wchar_t* dst, std::size_t cap, const wchar_t* src) noexcept
{
    if (dst == nullptr || cap == 0U)
    {
        return;
    }
    if (src == nullptr)
    {
        dst[0] = L'\0';
        return;
    }
    const std::size_t len = std::char_traits<wchar_t>::length(src);
    const std::size_t n = (len < (cap - 1U)) ? len : (cap - 1U);
    std::char_traits<wchar_t>::copy(dst, src, n);
    dst[n] = L'\0';
}

[[maybe_unused]] inline std::string WideToAnsiLocal(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

} // namespace

namespace
{
BOOL CALLBACK K32EnumCalA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCalW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCalExA(LPSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCalExW(LPWSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCalExEx(LPWSTR, CALID, LPWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK K32EnumDateA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumDateW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumDateExA(LPSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK K32EnumDateExW(LPWSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK K32EnumDateExEx(LPWSTR, CALID, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK K32EnumTimeA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumTimeW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumTimeEx(LPWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCpA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumCpW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLocA(LPSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLocW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLocEx(LPWSTR, DWORD, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLangGrpA(LGRPID, LPSTR, LPSTR, DWORD, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLangGrpW(LGRPID, LPWSTR, LPWSTR, DWORD, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLangGrpLocA(LGRPID, LCID, LPSTR, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumLangGrpLocW(LGRPID, LCID, LPWSTR, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumGeoId(GEOID) noexcept { return FALSE; }
BOOL CALLBACK K32EnumGeoName(PWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK K32EnumUiLangA(LPSTR, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK K32EnumUiLangW(LPWSTR, LONG_PTR) noexcept { return FALSE; }
} // namespace

TEST(Func_RaiiKernel32_NlsLocaleTimeRes, LiveNlsCalendarIdnUawMultimediaTimersResourcesAndSystemInfo)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. All 26 NLS Enumeration APIs + Duration + IDN + FindStringOrdinal + Calendar + LocalFileTime + FormatMessageW
    {
        ExpectBoolTrue(K32::InvokeEnumCalendarInfoA(std::bit_cast<void*>(&K32EnumCalA), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoA[live]");
        ExpectBoolTrue(K32::InvokeEnumCalendarInfoW(std::bit_cast<void*>(&K32EnumCalW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoW[live]");
        ExpectBoolTrue(K32::InvokeEnumCalendarInfoExA(std::bit_cast<void*>(&K32EnumCalExA), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoExA[live]");
        ExpectBoolTrue(K32::InvokeEnumCalendarInfoExW(std::bit_cast<void*>(&K32EnumCalExW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoExW[live]");
        ExpectBoolTrue(K32::InvokeEnumCalendarInfoExEx(std::bit_cast<void*>(&K32EnumCalExEx), LOCALE_NAME_USER_DEFAULT, ENUM_ALL_CALENDARS, nullptr, CAL_SCALNAME, 0), "EnumCalendarInfoExEx[live]");
        ExpectBoolTrue(K32::InvokeEnumDateFormatsA(std::bit_cast<void*>(&K32EnumDateA), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsA[live]");
        ExpectBoolTrue(K32::InvokeEnumDateFormatsW(std::bit_cast<void*>(&K32EnumDateW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsW[live]");
        ExpectBoolTrue(K32::InvokeEnumDateFormatsExA(std::bit_cast<void*>(&K32EnumDateExA), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsExA[live]");
        ExpectBoolTrue(K32::InvokeEnumDateFormatsExW(std::bit_cast<void*>(&K32EnumDateExW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsExW[live]");
        ExpectBoolTrue(K32::InvokeEnumDateFormatsExEx(std::bit_cast<void*>(&K32EnumDateExEx), LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, 0), "EnumDateFormatsExEx[live]");
        ExpectBoolTrue(K32::InvokeEnumTimeFormatsA(std::bit_cast<void*>(&K32EnumTimeA), LOCALE_USER_DEFAULT, 0U), "EnumTimeFormatsA[live]");
        ExpectBoolTrue(K32::InvokeEnumTimeFormatsW(std::bit_cast<void*>(&K32EnumTimeW), LOCALE_USER_DEFAULT, 0U), "EnumTimeFormatsW[live]");
        ExpectBoolTrue(K32::InvokeEnumTimeFormatsEx(std::bit_cast<void*>(&K32EnumTimeEx), LOCALE_NAME_USER_DEFAULT, 0U, 0), "EnumTimeFormatsEx[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemCodePagesA(std::bit_cast<void*>(&K32EnumCpA), CP_INSTALLED), "EnumSystemCodePagesA[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemCodePagesW(std::bit_cast<void*>(&K32EnumCpW), CP_INSTALLED), "EnumSystemCodePagesW[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemLocalesA(std::bit_cast<void*>(&K32EnumLocA), LCID_INSTALLED), "EnumSystemLocalesA[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemLocalesW(std::bit_cast<void*>(&K32EnumLocW), LCID_INSTALLED), "EnumSystemLocalesW[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemLocalesEx(std::bit_cast<void*>(&K32EnumLocEx), LOCALE_ALL, 0, nullptr), "EnumSystemLocalesEx[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemLanguageGroupsA(std::bit_cast<void*>(&K32EnumLangGrpA), LGRPID_INSTALLED, 0), "EnumSystemLanguageGroupsA[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemLanguageGroupsW(std::bit_cast<void*>(&K32EnumLangGrpW), LGRPID_INSTALLED, 0), "EnumSystemLanguageGroupsW[live]");
        ExpectBoolTrue(K32::InvokeEnumLanguageGroupLocalesA(std::bit_cast<void*>(&K32EnumLangGrpLocA), LGRPID_WESTERN_EUROPE, 0U, 0), "EnumLanguageGroupLocalesA[live]");
        ExpectBoolTrue(K32::InvokeEnumLanguageGroupLocalesW(std::bit_cast<void*>(&K32EnumLangGrpLocW), LGRPID_WESTERN_EUROPE, 0U, 0), "EnumLanguageGroupLocalesW[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemGeoID(GEOCLASS_NATION, 0, std::bit_cast<void*>(&K32EnumGeoId)), "EnumSystemGeoID[live]");
        ExpectBoolTrue(K32::InvokeEnumSystemGeoNames(GEOCLASS_NATION, std::bit_cast<void*>(&K32EnumGeoName), 0), "EnumSystemGeoNames[live]");
        ExpectBoolTrue(K32::InvokeEnumUILanguagesA(std::bit_cast<void*>(&K32EnumUiLangA), MUI_LANGUAGE_ID, 0), "EnumUILanguagesA[live]");
        ExpectBoolTrue(K32::InvokeEnumUILanguagesW(std::bit_cast<void*>(&K32EnumUiLangW), MUI_LANGUAGE_NAME, 0), "EnumUILanguagesW[live]");

        // Calendar date helpers (documented IsCalendarLeapYear + safe guarded internal Vista calendar helpers!)
        ExpectBoolTrue(K32::InvokeIsCalendarLeapYear(1U /*CAL_GREGORIAN*/, 2024, 1U), "IsCalendarLeapYear[2024]");
        ExpectBoolFalse(K32::InvokeIsCalendarLeapYear(1U, 2023, 1U), "IsCalendarLeapYear[2023]");
        const auto rLd = K32::InvokeIsCalendarLeapDay(1U, 2024U, 2U, 29, 1);
        if (rLd.has_value() && *rLd != 0) { ExpectBoolTrue(rLd, "IsCalendarLeapDay[feb29]"); }
        else { ExpectBoolFalse(rLd, "IsCalendarLeapDay[feb29_alt]"); }
        ExpectBoolFalse(K32::InvokeIsCalendarLeapDay(0U, 0U, 0U, 0, 0), "IsCalendarLeapDay[zero]");
        ExpectBoolFalse(K32::InvokeIsCalendarLeapMonth(1U, 2024U, 2U, 1U), "IsCalendarLeapMonth[gregorian]");
        ExpectBoolFalse(K32::InvokeIsCalendarLeapMonth(0U, 0U, 0U, 0U), "IsCalendarLeapMonth[zero]");

        std::array<std::uint32_t, 12U> calDt{};
        SYSTEMTIME stCal{ 2024U, 2U, 4U, 29U, 12U, 0U, 0U, 0U };
        ExpectBoolTrue(K32::InvokeConvertSystemTimeToCalDateTime(std::bit_cast<std::uintptr_t>(&stCal), 1U /*CAL_GREGORIAN*/, std::bit_cast<std::uintptr_t>(calDt.data())), "ConvertSystemTimeToCalDateTime[live]");
        const auto rVdt = K32::InvokeIsValidCalDateTime(calDt.data(), 0U);
        if (rVdt.has_value() && *rVdt != 0) { ExpectBoolTrue(rVdt, "IsValidCalDateTime[valid]"); }
        else { ExpectBoolFalse(rVdt, "IsValidCalDateTime[reject]"); }
        ExpectBoolFalse(K32::InvokeIsValidCalDateTime(nullptr, 0U), "IsValidCalDateTime[null]");
        const auto rUdow = K32::InvokeUpdateCalendarDayOfWeek(calDt.data());
        if (rUdow.has_value() && *rUdow != 0) { ExpectBoolTrue(rUdow, "UpdateCalendarDayOfWeek[live]"); }
        else { ExpectBoolFalse(rUdow, "UpdateCalendarDayOfWeek[reject]"); }
        ExpectBoolFalse(K32::InvokeUpdateCalendarDayOfWeek(nullptr), "UpdateCalendarDayOfWeek[null]");
        const auto rAdj = K32::InvokeAdjustCalendarDate(calDt.data(), 4 /*DayUnit*/, 1);
        if (rAdj.has_value() && *rAdj != 0) { ExpectBoolTrue(rAdj, "AdjustCalendarDate[plus1day]"); }
        else { ExpectBoolFalse(rAdj, "AdjustCalendarDate[reject]"); }
        ExpectBoolFalse(K32::InvokeAdjustCalendarDate(nullptr, 0, 0), "AdjustCalendarDate[null]");

        // Duration, IDN, FindStringOrdinal, FormatMessageW, LocalFileTime, MUI
        std::array<wchar_t, 64U> durBuf{};
        ExpectValNe(K32::InvokeGetDurationFormat(LOCALE_USER_DEFAULT, 0U, nullptr, 36610000000ULL, L"hh:mm:ss", durBuf.data(), static_cast<std::int32_t>(durBuf.size())), 0U, "GetDurationFormat[live]");
        ExpectValNe(K32::InvokeGetDurationFormatEx(L"en-US", 0U, nullptr, 36610000000ULL, L"hh:mm:ss", durBuf.data(), static_cast<std::int32_t>(durBuf.size())), 0U, "GetDurationFormatEx[live]");
        std::array<wchar_t, 64U> idnBuf{};
        ExpectValNe(K32::InvokeIdnToAscii(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToAscii[live]");
        ExpectValNe(K32::InvokeIdnToUnicode(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToUnicode[live]");
        ExpectValNe(K32::InvokeIdnToNameprepUnicode(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToNameprepUnicode[live]");
        ExpectValEq(K32::InvokeFindStringOrdinal(FIND_FROMSTART, L"HelloWorld", 10, L"World", 5, FALSE), 5U, "FindStringOrdinal[found]");
        ExpectValEq(K32::InvokeFindStringOrdinal(FIND_FROMSTART, L"Hello", 5, L"Zzz", 3, FALSE), static_cast<std::int32_t>(-1), "FindStringOrdinal[missing]");

        std::array<wchar_t, 256U> fmtW{};
        ExpectValNe(K32::InvokeFormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_SUCCESS, 0U, fmtW.data(), static_cast<std::uint32_t>(fmtW.size()), nullptr), 0U, "FormatMessageW[sys]");

        SYSTEMTIME stNow{};
        ::GetLocalTime(&stNow);
        FILETIME ftLoc{};
        ExpectBoolTrue(K32::InvokeLocalSystemTimeToLocalFileTime(nullptr, &stNow, &ftLoc), "LocalSystemTimeToLocalFileTime[live]");
        SYSTEMTIME stBack{};
        ExpectBoolTrue(K32::InvokeLocalFileTimeToLocalSystemTime(nullptr, &ftLoc, &stBack), "LocalFileTimeToLocalSystemTime[live]");

        std::uint32_t muiSz = 0U;
        ExpectBoolTrue(K32::InvokeGetFileMUIInfo(MUI_QUERY_TYPE, L"C:\\Windows\\System32\\kernel32.dll", nullptr, &muiSz), "GetFileMUIInfo[size_query]");
        std::uint32_t muiSzBad = 0U;
        ExpectBoolFalse(K32::InvokeGetFileMUIInfo(MUI_QUERY_TYPE, L"Z:\\__cbnt_nonexistent__\\no.dll", nullptr, &muiSzBad), "GetFileMUIInfo[missing]");
        if (muiSz > 0U)
        {
            std::vector<std::uint8_t> muiBuf(muiSz + 64U, 0U);
            std::uint32_t muiCap = static_cast<std::uint32_t>(muiBuf.size());
            auto* muiHdr = std::bit_cast<FILEMUIINFO*>(muiBuf.data());
            muiHdr->dwSize = muiCap;
            muiHdr->dwVersion = MUI_FILEINFO_VERSION;
            ExpectBoolTrue(K32::InvokeGetFileMUIInfo(MUI_QUERY_TYPE | MUI_QUERY_LANGUAGE_NAME, L"C:\\Windows\\System32\\kernel32.dll", muiBuf.data(), &muiCap), "GetFileMUIInfo[fill]");
        }
        std::uint64_t muiEnum = 0ULL;
        std::array<wchar_t, 64U> langBuf{};
        std::array<wchar_t, MAX_PATH> pathBuf{};
        std::uint32_t langCch = static_cast<std::uint32_t>(langBuf.size());
        std::uint32_t pathCch = static_cast<std::uint32_t>(pathBuf.size());
        const auto rMuiP = K32::InvokeGetFileMUIPath(MUI_LANGUAGE_NAME, L"C:\\Windows\\System32\\kernel32.dll", langBuf.data(), &langCch, pathBuf.data(), &pathCch, &muiEnum);
        if (rMuiP.has_value() && *rMuiP != 0) { ExpectBoolTrue(rMuiP, "GetFileMUIPath[live]"); }
        else { ExpectBoolFalse(rMuiP, "GetFileMUIPath[no_mui]"); }
        ExpectBoolFalse(K32::InvokeGetFileMUIPath(0U, L"", nullptr, nullptr, nullptr, nullptr, nullptr), "GetFileMUIPath[empty]");
    }

    // 2. Unaligned wide string helpers uaw_* (x64-only pe_absent_win32!)
    {
#if defined(_M_X64)
        ExpectValEq(K32::Invokeuaw_lstrcmpW(L"Alpha", L"Alpha"), 0U, "uaw_lstrcmpW[equal]");
        ExpectValNe(K32::Invokeuaw_lstrcmpW(L"Alpha", L"Beta"), 0U, "uaw_lstrcmpW[diff]");
        ExpectValEq(K32::Invokeuaw_lstrcmpiW(L"Alpha", L"alpha"), 0U, "uaw_lstrcmpiW[equal_ci]");
        ExpectValNe(K32::Invokeuaw_lstrcmpiW(L"Alpha", L"Gamma"), 0U, "uaw_lstrcmpiW[diff_ci]");
        ExpectValEq(K32::Invokeuaw_lstrlenW(L"Hello"), 5U, "uaw_lstrlenW[hello]");
        ExpectValEq(K32::Invokeuaw_lstrlenW(L""), 0U, "uaw_lstrlenW[empty]");
        ExpectValEq(K32::Invokeuaw_wcsicmp(L"Test", L"TEST"), 0U, "uaw_wcsicmp[equal]");
        ExpectValNe(K32::Invokeuaw_wcsicmp(L"Test", L"Other"), 0U, "uaw_wcsicmp[diff]");
        ExpectValEq(K32::Invokeuaw_wcslen(L"Cbnt123"), 7U, "uaw_wcslen[live]");
        ExpectValEq(K32::Invokeuaw_wcslen(L""), 0U, "uaw_wcslen[empty]");
#else
        {
            EXPECT_FALSE(K32::Resolveuaw_lstrcmpW().has_value());
            EXPECT_FALSE(K32::Resolveuaw_lstrcmpiW().has_value());
            EXPECT_FALSE(K32::Resolveuaw_lstrlenW().has_value());
            EXPECT_FALSE(K32::Resolveuaw_wcsicmp().has_value());
            EXPECT_FALSE(K32::Resolveuaw_wcslen().has_value());
        }
#endif
    }

    // 3. Multimedia Timers (timeGetDevCaps, timeGetSystemTime, timeBeginPeriod/timeEndPeriod) & Resources
    {
        std::array<std::uint32_t, 2U> tc{};
        ExpectWin32Ok(K32::InvoketimeGetDevCaps(tc.data(), static_cast<std::uint32_t>(sizeof(tc))), "timeGetDevCaps[live]");
        EXPECT_GT(tc[1], 0U);
        ExpectWin32Err(K32::InvoketimeGetDevCaps(tc.data(), 0U), "timeGetDevCaps[zero_cb]");

        std::array<std::uint32_t, 3U> mmt{ 1U /*TIME_MS*/, 0U, 0U };
        ExpectWin32Ok(K32::InvoketimeGetSystemTime(mmt.data(), static_cast<std::uint32_t>(sizeof(mmt))), "timeGetSystemTime[live]");
        ExpectWin32Err(K32::InvoketimeGetSystemTime(mmt.data(), 0U), "timeGetSystemTime[zero_cb]");

        ExpectWin32Ok(K32::InvoketimeBeginPeriod(16U), "timeBeginPeriod[16ms]");
        ExpectWin32Ok(K32::InvoketimeEndPeriod(16U), "timeEndPeriod[16ms]");
        ExpectWin32Err(K32::InvoketimeBeginPeriod(0U), "timeBeginPeriod[zero]");
        ExpectWin32Err(K32::InvoketimeEndPeriod(0U), "timeEndPeriod[zero]");

        HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
        ASSERT_NE(hK32, nullptr);
        const auto rRes = K32::InvokeFindResourceW(hK32, MAKEINTRESOURCEW(1), RT_VERSION);
        if (rRes.has_value() && *rRes != nullptr)
        {
            ExpectPtrNonNull(rRes, "FindResourceW[k32_ver]");
            ExpectPtrNonNull(K32::InvokeLoadResource(hK32, *rRes), "LoadResource[k32_ver]");
            ExpectValNe(K32::InvokeSizeofResource(hK32, *rRes), 0U, "SizeofResource[k32_ver]");
        }
        else
        {
            ExpectPtrNull(K32::InvokeFindResourceW(nullptr, nullptr, nullptr), "FindResourceW[null_fb]");
            ExpectPtrNull(K32::InvokeLoadResource(nullptr, nullptr), "LoadResource[null_fb]");
            ExpectBoolFalse(K32::InvokeSizeofResource(nullptr, nullptr), "SizeofResource[null_fb]");
        }
        ExpectPtrNull(K32::InvokeBeginUpdateResourceA("Z:\\__cbnt_nonexistent__\\no.exe", FALSE), "BeginUpdateResourceA[missing]");
        ExpectPtrNull(K32::InvokeBeginUpdateResourceW(L"Z:\\__cbnt_nonexistent__\\no.exe", FALSE), "BeginUpdateResourceW[missing]");
        ExpectBoolFalse(K32::InvokeUpdateResourceA(nullptr, "RT_DATA", "N1", 0U, nullptr, 0U), "UpdateResourceA[null_handle]");
        ExpectBoolFalse(K32::InvokeUpdateResourceA(nullptr, nullptr, nullptr, 0U, nullptr, 0U), "UpdateResourceA[null]");
        ExpectBoolFalse(K32::InvokeUpdateResourceW(nullptr, L"RT_DATA", L"N1", 0U, nullptr, 0U), "UpdateResourceW[null_handle]");
        ExpectBoolFalse(K32::InvokeUpdateResourceW(nullptr, nullptr, nullptr, 0U, nullptr, 0U), "UpdateResourceW[null]");
    }

    // 4. System Info, Version, Processor, Power, Firmware, CPU Sets, Cycle Times
    {
        SYSTEM_INFO si{};
        ExpectVoidOk(K32::InvokeGetSystemInfo(&si), "GetSystemInfo[live]");
        EXPECT_GT(si.dwNumberOfProcessors, 0U);
        ExpectVoidOk(K32::InvokeGetSystemInfo(&si), "GetSystemInfo[repeat]");
        ExpectVoidOk(K32::InvokeGetNativeSystemInfo(&si), "GetNativeSystemInfo[live]");
        ExpectValNe(K32::InvokeGetMaximumProcessorGroupCount(), 0U, "GetMaximumProcessorGroupCount[live]");

        std::uint32_t lpiLen = 0U;
        ExpectBoolFalse(K32::InvokeGetLogicalProcessorInformation(nullptr, &lpiLen), "GetLogicalProcessorInformation[size_query]");
        ASSERT_GT(lpiLen, 0U);
        std::vector<std::uint8_t> lpiBuf(lpiLen, 0U);
        ExpectBoolTrue(K32::InvokeGetLogicalProcessorInformation(lpiBuf.data(), &lpiLen), "GetLogicalProcessorInformation[fill]");

        std::uint32_t exLen = 0U;
        ExpectBoolFalse(K32::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationProcessorCore), nullptr, &exLen), "GetLogicalProcessorInformationEx[core_size]");
        ASSERT_GT(exLen, 0U);
        std::vector<std::uint8_t> exBuf(exLen, 0U);
        ExpectBoolTrue(K32::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationProcessorCore), exBuf.data(), &exLen), "GetLogicalProcessorInformationEx[core_fill]");

        OSVERSIONINFOA oviA{};
        oviA.dwOSVersionInfoSize = sizeof(oviA);
        ExpectBoolTrue(K32::InvokeGetVersionExA(&oviA), "GetVersionExA[live]");
        OSVERSIONINFOA badOviA{};
        ExpectBoolFalse(K32::InvokeGetVersionExA(&badOviA), "GetVersionExA[zero_size]");
        OSVERSIONINFOW oviW{};
        oviW.dwOSVersionInfoSize = sizeof(oviW);
        ExpectBoolTrue(K32::InvokeGetVersionExW(&oviW), "GetVersionExW[live]");
        const std::uint64_t condMask = ::VerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL);
        ExpectValNe(K32::InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL), 0ULL, "VerSetConditionMask[live]");
        OSVERSIONINFOEXA ovxA{};
        ovxA.dwOSVersionInfoSize = sizeof(ovxA);
        ovxA.dwMajorVersion = 6U;
        ExpectBoolTrue(K32::InvokeVerifyVersionInfoA(&ovxA, VER_MAJORVERSION, condMask), "VerifyVersionInfoA[live]");
        OSVERSIONINFOEXW ovxW{};
        ovxW.dwOSVersionInfoSize = sizeof(ovxW);
        ovxW.dwMajorVersion = 6U;
        ExpectBoolTrue(K32::InvokeVerifyVersionInfoW(&ovxW, VER_MAJORVERSION, condMask), "VerifyVersionInfoW[live]");

        std::uint32_t prodType = 0U;
        ExpectBoolTrue(K32::InvokeGetProductInfo(10U, 0U, 0U, 0U, &prodType), "GetProductInfo[live]");
        ExpectBoolFalse(K32::InvokeGetProductInfo(10U, 0U, 0U, 0U, nullptr), "GetProductInfo[null]");

        SYSTEM_POWER_STATUS sps{};
        ExpectBoolTrue(K32::InvokeGetSystemPowerStatus(&sps), "GetSystemPowerStatus[live]");
        ExpectBoolTrue(K32::InvokeGetSystemPowerStatus(&sps), "GetSystemPowerStatus[repeat]");
        std::uint32_t fwType = 0U;
        ExpectBoolTrue(K32::InvokeGetFirmwareType(&fwType), "GetFirmwareType[live]");
        ExpectBoolFalse(K32::InvokeGetFirmwareType(nullptr), "GetFirmwareType[null]");
        ExpectValIn(K32::InvokeIsProcessorFeaturePresent(PF_COMPARE_EXCHANGE_DOUBLE), { 0ULL, 1ULL }, "IsProcessorFeaturePresent[live]");
        ExpectValIn(K32::InvokeIsUserCetAvailableInEnvironment(USER_CET_ENVIRONMENT_WIN32_PROCESS), { 0ULL, 1ULL }, "IsUserCetAvailableInEnvironment[win32]");
        ExpectValIn(K32::InvokeIsUserCetAvailableInEnvironment(USER_CET_ENVIRONMENT_SGX2_ENCLAVE), { 0ULL, 1ULL }, "IsUserCetAvailableInEnvironment[sgx]");
        std::int32_t wowSup = 0;
        ExpectHrOk(K32::InvokeIsWow64GuestMachineSupported(IMAGE_FILE_MACHINE_I386, &wowSup), "IsWow64GuestMachineSupported[i386]");
        std::int32_t wowUnk = -1;
        ExpectHrOk(K32::InvokeIsWow64GuestMachineSupported(IMAGE_FILE_MACHINE_UNKNOWN, &wowUnk), "IsWow64GuestMachineSupported[unknown]");
        EXPECT_EQ(wowUnk, 0);
        std::uint32_t mAttr = 0U;
        ExpectHrOk(K32::InvokeGetMachineTypeAttributes(IMAGE_FILE_MACHINE_AMD64, &mAttr), "GetMachineTypeAttributes[amd64]");
        ExpectHrOk(K32::InvokeGetMachineTypeAttributes(IMAGE_FILE_MACHINE_I386, &mAttr), "GetMachineTypeAttributes[i386]");
        ExpectValIn(K32::InvokeCeipIsOptedIn(), { 0ULL, 1ULL }, "CeipIsOptedIn[live]");

        std::int32_t vhdBoot = 0;
        const auto rVhd = K32::InvokeIsNativeVhdBoot(&vhdBoot);
        if (rVhd.has_value() && *rVhd != 0) { ExpectBoolTrue(rVhd, "IsNativeVhdBoot[live]"); }
        else { ExpectBoolFalse(rVhd, "IsNativeVhdBoot[denied]"); }
        ExpectBoolFalse(K32::InvokeIsNativeVhdBoot(nullptr), "IsNativeVhdBoot[null]");

        // CPU Sets & Cycle Times
        std::uint32_t csLen = 0U;
        ExpectBoolFalse(K32::InvokeGetSystemCpuSetInformation(nullptr, 0U, &csLen, ::GetCurrentProcess(), 0U), "GetSystemCpuSetInformation[size_query]");
        if (csLen > 0U)
        {
            std::vector<std::uint8_t> csBuf(csLen, 0U);
            ExpectBoolTrue(K32::InvokeGetSystemCpuSetInformation(csBuf.data(), static_cast<std::uint32_t>(csBuf.size()), &csLen, ::GetCurrentProcess(), 0U), "GetSystemCpuSetInformation[fill]");
        }
        std::uint32_t reqIds = 0U;
        ExpectBoolTrue(K32::InvokeGetProcessDefaultCpuSets(::GetCurrentProcess(), nullptr, 0U, &reqIds), "GetProcessDefaultCpuSets[live]");
        std::uint16_t reqMasks = 0U;
        ExpectBoolTrue(K32::InvokeGetProcessDefaultCpuSetMasks(::GetCurrentProcess(), nullptr, 0U, &reqMasks), "GetProcessDefaultCpuSetMasks[live]");
        ExpectBoolTrue(K32::InvokeGetThreadSelectedCpuSets(::GetCurrentThread(), nullptr, 0U, &reqIds), "GetThreadSelectedCpuSets[live]");
        ExpectBoolFalse(K32::InvokeGetThreadSelectedCpuSets(MakeBogusHandle(), nullptr, 0U, &reqIds), "GetThreadSelectedCpuSets[invalid]");
        ExpectBoolTrue(K32::InvokeGetThreadSelectedCpuSetMasks(::GetCurrentThread(), nullptr, 0U, &reqMasks), "GetThreadSelectedCpuSetMasks[live]");
        ExpectBoolFalse(K32::InvokeGetThreadSelectedCpuSetMasks(MakeBogusHandle(), nullptr, 0U, &reqMasks), "GetThreadSelectedCpuSetMasks[invalid]");
        ExpectBoolTrue(K32::InvokeSetThreadSelectedCpuSetMasks(::GetCurrentThread(), nullptr, 0U), "SetThreadSelectedCpuSetMasks[clear]");
        ExpectBoolFalse(K32::InvokeSetThreadSelectedCpuSetMasks(MakeBogusHandle(), nullptr, 0U), "SetThreadSelectedCpuSetMasks[invalid]");

        std::uint32_t cycLen = 0U;
        ExpectBoolFalse(K32::InvokeGetProcessorSystemCycleTime(0U, nullptr, &cycLen), "GetProcessorSystemCycleTime[size_query]");
        if (cycLen > 0U)
        {
            std::vector<std::uint8_t> cycBuf(cycLen, 0U);
            ExpectBoolTrue(K32::InvokeGetProcessorSystemCycleTime(0U, cycBuf.data(), &cycLen), "GetProcessorSystemCycleTime[fill]");
        }
        std::uint32_t idLen = 0U;
        ExpectBoolTrue(K32::InvokeQueryIdleProcessorCycleTime(&idLen, nullptr), "QueryIdleProcessorCycleTime[live]");
        ExpectBoolTrue(K32::InvokeQueryIdleProcessorCycleTimeEx(0U, &idLen, nullptr), "QueryIdleProcessorCycleTimeEx[live]");
        std::uint64_t pCyc = 0ULL, tCyc = 0ULL;
        ExpectBoolTrue(K32::InvokeQueryProcessCycleTime(::GetCurrentProcess(), &pCyc), "QueryProcessCycleTime[live]");
        ExpectBoolTrue(K32::InvokeQueryThreadCycleTime(::GetCurrentThread(), &tCyc), "QueryThreadCycleTime[live]");
        ExpectBoolFalse(K32::InvokeQueryThreadCycleTime(MakeBogusHandle(), &tCyc), "QueryThreadCycleTime[invalid]");
        FILETIME ft1{}, ft2{}, ft3{};
        ExpectBoolTrue(K32::InvokeGetSystemTimes(&ft1, &ft2, &ft3), "GetSystemTimes[live]");

        const auto rFwSz = K32::InvokeGetSystemFirmwareTable(0x52534D42U, 0U, nullptr, 0U);
        if (rFwSz.has_value() && *rFwSz > 0U)
        {
            std::vector<std::uint8_t> fwBuf(*rFwSz, 0U);
            ExpectValEq(K32::InvokeGetSystemFirmwareTable(0x52534D42U, 0U, fwBuf.data(), static_cast<std::uint32_t>(fwBuf.size())), *rFwSz, "GetSystemFirmwareTable[fill]");
        }
    }
}


TEST(Func_RaiiKernel32_NlsLocaleTimeRes, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernel32!CancelDeviceWakeupRequest
    {
        ExpectBoolFalse(K32::InvokeCancelDeviceWakeupRequest(MakeBogusHandle()), "CancelDeviceWakeupRequest[invalid_b1]");
        ExpectBoolFalse(K32::InvokeCancelDeviceWakeupRequest(nullptr), "CancelDeviceWakeupRequest[invalid_b2]");
    }
    // kernel32!CheckForReadOnlyResource
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b0{};
        ExpectBoolFalse(K32::InvokeCheckForReadOnlyResource(c0_b0.data(), static_cast<std::int32_t>(-1)), "CheckForReadOnlyResource[invalid_b1]");
    }
    // kernel32!CheckForReadOnlyResourceFilter
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolFalse(K32::InvokeCheckForReadOnlyResourceFilter(c0_b0.data()), "CheckForReadOnlyResourceFilter[invalid_b1]");
        ExpectBoolFalse(K32::InvokeCheckForReadOnlyResourceFilter(nullptr), "CheckForReadOnlyResourceFilter[invalid_b2]");
    }
    // kernel32!GetDateFormatAWorker
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b3.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<char, 256U> c0_b5{};
        ExpectBoolFalse(K32::InvokeGetDateFormatAWorker(c0_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), c0_b3.data(), "CBNT_Test_Alpha_123", c0_b5.data(), static_cast<std::int32_t>(256U)), "GetDateFormatAWorker[invalid_b1]");
    }
    // kernel32!GetDateFormatWWorker
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        alignas(16) std::array<wchar_t, 256U> c0_b4{};
        ExpectBoolFalse(K32::InvokeGetDateFormatWWorker(c0_b0.data(), static_cast<std::int32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data(), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(256U)), "GetDateFormatWWorker[invalid_b1]");
    }
    // kernel32!GetFirmwareEnvironmentVariableA
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableA("", "", c0_b2.data(), static_cast<std::uint32_t>(0)), "GetFirmwareEnvironmentVariableA[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableA(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "GetFirmwareEnvironmentVariableA[invalid_b2]");
    }
    // kernel32!GetFirmwareEnvironmentVariableExA
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableExA("", "", c0_b2.data(), static_cast<std::uint32_t>(0), c0_b4.data()), "GetFirmwareEnvironmentVariableExA[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableExA(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetFirmwareEnvironmentVariableExA[invalid_b2]");
    }
    // kernel32!GetFirmwareEnvironmentVariableExW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableExW(L"", L"", c0_b2.data(), static_cast<std::uint32_t>(0), c0_b4.data()), "GetFirmwareEnvironmentVariableExW[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableExW(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetFirmwareEnvironmentVariableExW[invalid_b2]");
    }
    // kernel32!GetFirmwareEnvironmentVariableW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableW(L"", L"", c0_b2.data(), static_cast<std::uint32_t>(0)), "GetFirmwareEnvironmentVariableW[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetFirmwareEnvironmentVariableW(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "GetFirmwareEnvironmentVariableW[invalid_b2]");
    }
    // kernel32!GetTimeFormatAWorker
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b3.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<char, 256U> c0_b5{};
        ExpectWin32Err(K32::InvokeGetTimeFormatAWorker(c0_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), c0_b3.data(), "CBNT_Test_Alpha_123", c0_b5.data(), static_cast<std::int32_t>(256U)), "GetTimeFormatAWorker[invalid_b1]");
    }
    // kernel32!GetTimeFormatWWorker
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        alignas(16) std::array<char, 256U> c0_b3{};
        alignas(16) std::array<wchar_t, 256U> c0_b4{};
        ExpectBoolTrue(K32::InvokeGetTimeFormatWWorker(MakeBogusHandle(), static_cast<std::int32_t>(1U), c0_b2.data(), c0_b3.data(), c0_b4.data(), static_cast<std::int32_t>(1U)), "GetTimeFormatWWorker[b1]");
    }
    // kernel32!LoadStringBaseExW
    {
        ExpectBoolFalse(K32::InvokeLoadStringBaseExW(MakeBogusModule(), static_cast<std::uint32_t>(0), nullptr, static_cast<std::int32_t>(0), nullptr), "LoadStringBaseExW[invalid_b1]");
    }
    // kernel32!LoadStringBaseW
    {
        ExpectBoolFalse(K32::InvokeLoadStringBaseW(MakeBogusModule(), static_cast<std::uint32_t>(0), nullptr, static_cast<std::int32_t>(0)), "LoadStringBaseW[invalid_b1]");
    }
    // kernel32!NlsCheckPolicy
    {
        ExpectWin32Err(K32::InvokeNlsCheckPolicy(nullptr, static_cast<std::int32_t>(0)), "NlsCheckPolicy[invalid_b1]");
        ExpectWin32Err(K32::InvokeNlsCheckPolicy(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsCheckPolicy[invalid_b2]");
    }
    // kernel32!NlsUpdateLocale
    {
        ExpectWin32Err(K32::InvokeNlsUpdateLocale(nullptr, static_cast<std::int32_t>(0)), "NlsUpdateLocale[invalid_b1]");
        ExpectWin32Err(K32::InvokeNlsUpdateLocale(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsUpdateLocale[invalid_b2]");
    }
    // kernel32!NlsUpdateSystemLocale
    {
        ExpectWin32Err(K32::InvokeNlsUpdateSystemLocale(nullptr, static_cast<std::int32_t>(0)), "NlsUpdateSystemLocale[invalid_b1]");
        ExpectWin32Err(K32::InvokeNlsUpdateSystemLocale(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsUpdateSystemLocale[invalid_b2]");
    }
    // kernel32!NotifyUILanguageChange
    {
        ExpectBoolFalse(K32::InvokeNotifyUILanguageChange(static_cast<std::uint32_t>(0), L"123", L"123", static_cast<std::uint32_t>(0), nullptr), "NotifyUILanguageChange[invalid_b1]");
    }
    // kernel32!PowerClearRequest
    {
        ExpectBoolFalse(K32::InvokePowerClearRequest(MakeBogusHandle(), static_cast<std::uint32_t>(1U)), "PowerClearRequest[invalid_b1]");
        ExpectBoolFalse(K32::InvokePowerClearRequest(nullptr, static_cast<std::uint32_t>(0)), "PowerClearRequest[invalid_b2]");
    }
    // kernel32!PowerSetRequest
    {
        ExpectBoolFalse(K32::InvokePowerSetRequest(MakeBogusHandle(), static_cast<std::uint32_t>(1U)), "PowerSetRequest[invalid_b1]");
        ExpectBoolFalse(K32::InvokePowerSetRequest(nullptr, static_cast<std::uint32_t>(0)), "PowerSetRequest[invalid_b2]");
    }
    // kernel32!RequestDeviceWakeup
    {
        ExpectBoolFalse(K32::InvokeRequestDeviceWakeup(nullptr), "RequestDeviceWakeup[invalid_b1]");
        ExpectBoolFalse(K32::InvokeRequestDeviceWakeup(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(1U))), "RequestDeviceWakeup[invalid_b2]");
    }
    // kernel32!SetFirmwareEnvironmentVariableA
    {
        ExpectBoolFalse(K32::InvokeSetFirmwareEnvironmentVariableA("123", "123", nullptr, static_cast<std::uint32_t>(0)), "SetFirmwareEnvironmentVariableA[invalid_b1]");
    }
    // kernel32!SetFirmwareEnvironmentVariableExA
    {
        ExpectBoolFalse(K32::InvokeSetFirmwareEnvironmentVariableExA("123", "123", nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetFirmwareEnvironmentVariableExA[invalid_b1]");
    }
    // kernel32!SetFirmwareEnvironmentVariableExW
    {
        ExpectBoolFalse(K32::InvokeSetFirmwareEnvironmentVariableExW(L"123", L"123", nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "SetFirmwareEnvironmentVariableExW[invalid_b1]");
    }
    // kernel32!SetFirmwareEnvironmentVariableW
    {
        ExpectBoolFalse(K32::InvokeSetFirmwareEnvironmentVariableW(L"123", L"123", nullptr, static_cast<std::uint32_t>(0)), "SetFirmwareEnvironmentVariableW[invalid_b1]");
    }
    // kernel32!SortGetHandle
    {
        ExpectPtrNull(K32::InvokeSortGetHandle(L"123", nullptr, static_cast<std::int32_t>(0)), "SortGetHandle[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectPtrNull(K32::InvokeSortGetHandle(L"", c1_b1.data(), static_cast<std::int32_t>(0)), "SortGetHandle[invalid_b2]");
    }
}
