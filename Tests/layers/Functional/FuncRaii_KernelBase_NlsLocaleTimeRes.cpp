/// @file FuncRaii_KernelBase_NlsLocaleTimeRes.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (NLS, Calendar, Time, Resources, Timers & Processor Info).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/KernelBaseExports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <evntrace.h>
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
namespace KB = CbNt::Layers::KernelBase;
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
BOOL CALLBACK KbEnumCalExEx(LPWSTR, CALID, LPWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK KbEnumCalExW(LPWSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK KbEnumCalW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumDateExEx(LPWSTR, CALID, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK KbEnumDateExW(LPWSTR, CALID) noexcept { return FALSE; }
BOOL CALLBACK KbEnumDateW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumTimeEx(LPWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK KbEnumTimeW(LPWSTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumGeoId(GEOID) noexcept { return FALSE; }
BOOL CALLBACK KbEnumGeoName(PWSTR, LPARAM) noexcept { return FALSE; }
BOOL CALLBACK KbEnumSysLangGrpW(LGRPID, LPWSTR, LPWSTR, DWORD, LONG_PTR) noexcept { return FALSE; }
BOOL CALLBACK KbEnumUiLangW(LPWSTR, LONG_PTR) noexcept { return FALSE; }
void CALLBACK KbTimerQueueCb(void*, BOOLEAN) noexcept {}
} // namespace

TEST(Func_RaiiKernelBase_NlsLocaleTimeRes, LiveProcessorSystemNlsTimeResourcesAndTimers)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. GetLogicalProcessorInformationEx (unowned ambiguous fix: two-phase buffer-sizing + 2 enum values!) & GetLogicalProcessorInformation
    {
        std::uint32_t reqLen = 0U;
        ::SetLastError(0U);
        ExpectBoolFalse(KB::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationProcessorCore), nullptr, &reqLen), "GetLogicalProcessorInformationEx[core_size_query]");
        EXPECT_EQ(::GetLastError(), static_cast<DWORD>(ERROR_INSUFFICIENT_BUFFER));
        ASSERT_GT(reqLen, 0U);
        std::vector<std::uint8_t> infoBuf(reqLen, 0U);
        ExpectBoolTrue(KB::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationProcessorCore), infoBuf.data(), &reqLen), "GetLogicalProcessorInformationEx[core_fill]");

        std::uint32_t grpLen = 0U;
        ExpectBoolFalse(KB::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationGroup), nullptr, &grpLen), "GetLogicalProcessorInformationEx[group_size_query]");
        ASSERT_GT(grpLen, 0U);
        std::vector<std::uint8_t> grpBuf(grpLen, 0U);
        ExpectBoolTrue(KB::InvokeGetLogicalProcessorInformationEx(static_cast<std::uint32_t>(RelationGroup), grpBuf.data(), &grpLen), "GetLogicalProcessorInformationEx[group_fill]");

        std::uint32_t lpiLen = 0U;
        ExpectBoolFalse(KB::InvokeGetLogicalProcessorInformation(nullptr, &lpiLen), "GetLogicalProcessorInformation[size_query]");
        ASSERT_GT(lpiLen, 0U);
        std::vector<std::uint8_t> lpiBuf(lpiLen, 0U);
        ExpectBoolTrue(KB::InvokeGetLogicalProcessorInformation(lpiBuf.data(), &lpiLen), "GetLogicalProcessorInformation[fill]");
    }

    // 2. System, Version, CPU Sets, Cycle Times, Firmware, Hardware Flags
    {
        SYSTEM_INFO si{};
        ExpectVoidOk(KB::InvokeGetNativeSystemInfo(&si), "GetNativeSystemInfo[live]");
        EXPECT_GT(si.dwNumberOfProcessors, 0U);

        ExpectValNe(KB::InvokeGetVersion(), 0U, "GetVersion[live]");
        OSVERSIONINFOA oviA{};
        oviA.dwOSVersionInfoSize = sizeof(oviA);
        ExpectBoolTrue(KB::InvokeGetVersionExA(&oviA), "GetVersionExA[live]");
        OSVERSIONINFOA badOviA{};
        ExpectBoolFalse(KB::InvokeGetVersionExA(&badOviA), "GetVersionExA[zero_size]");
        OSVERSIONINFOW oviW{};
        oviW.dwOSVersionInfoSize = sizeof(oviW);
        ExpectBoolTrue(KB::InvokeGetVersionExW(&oviW), "GetVersionExW[live]");
        OSVERSIONINFOW badOviW{};
        ExpectBoolFalse(KB::InvokeGetVersionExW(&badOviW), "GetVersionExW[zero_size]");

        ExpectValNe(KB::InvokeVerSetConditionMask(0ULL, VER_MAJORVERSION, VER_GREATER_EQUAL), 0ULL, "VerSetConditionMask[live]");
        std::uint32_t prodType = 0U;
        ExpectBoolTrue(KB::InvokeGetProductInfo(10U, 0U, 0U, 0U, &prodType), "GetProductInfo[live]");

        std::int32_t mfgMode = 0;
        ExpectBoolTrue(KB::InvokeGetOsManufacturingMode(&mfgMode), "GetOsManufacturingMode[live]");
        ExpectBoolFalse(KB::InvokeGetOsManufacturingMode(nullptr), "GetOsManufacturingMode[null]");
        std::uint32_t safeMode = 0U;
        ExpectBoolTrue(KB::InvokeGetOsSafeBootMode(&safeMode), "GetOsSafeBootMode[live]");
        std::uint32_t safeMode2 = 0U;
        ExpectBoolTrue(KB::InvokeGetOsSafeBootMode(&safeMode2), "GetOsSafeBootMode[repeat]");
        EXPECT_EQ(safeMode2, safeMode);

        ExpectValIn(KB::InvokeIsProcessorFeaturePresent(PF_COMPARE_EXCHANGE_DOUBLE), { 0ULL, 1ULL }, "IsProcessorFeaturePresent[live]");
        ExpectValIn(KB::InvokeIsUserCetAvailableInEnvironment(USER_CET_ENVIRONMENT_WIN32_PROCESS), { 0ULL, 1ULL }, "IsUserCetAvailableInEnvironment[win32]");
        ExpectValIn(KB::InvokeIsUserCetAvailableInEnvironment(USER_CET_ENVIRONMENT_SGX2_ENCLAVE), { 0ULL, 1ULL }, "IsUserCetAvailableInEnvironment[sgx]");

        std::int32_t wowSup = 0;
        ExpectHrOk(KB::InvokeIsWow64GuestMachineSupported(IMAGE_FILE_MACHINE_I386, &wowSup), "IsWow64GuestMachineSupported[i386]");
        std::int32_t wowUnk = -1;
        ExpectHrOk(KB::InvokeIsWow64GuestMachineSupported(IMAGE_FILE_MACHINE_UNKNOWN, &wowUnk), "IsWow64GuestMachineSupported[unknown]");
        EXPECT_EQ(wowUnk, 0);

        std::uint32_t machAttr = 0U;
        ExpectHrOk(KB::InvokeGetMachineTypeAttributes(IMAGE_FILE_MACHINE_AMD64, &machAttr), "GetMachineTypeAttributes[amd64]");
        ExpectHrOk(KB::InvokeGetMachineTypeAttributes(IMAGE_FILE_MACHINE_I386, &machAttr), "GetMachineTypeAttributes[i386]");

        ExpectValIn(KB::InvokeIsInternetESCEnabled(), { 0ULL, 1ULL }, "IsInternetESCEnabled[live]");
        ExpectValIn(KB::InvokeCeipIsOptedIn(), { 0ULL, 1ULL }, "CeipIsOptedIn[live]");
        ExpectValNe(KB::InvokeWTSGetServiceSessionId(), 0xFFFFFFFEU, "WTSGetServiceSessionId[live]");
        const auto rWtsCont = KB::InvokeWTSIsServerContainer();
        ASSERT_TRUE(rWtsCont.has_value());
        EXPECT_LE(*rWtsCont, 1U);

        // CPU Sets & Cycle Times
        std::uint32_t cpuSetLen = 0U;
        ExpectBoolFalse(KB::InvokeGetSystemCpuSetInformation(nullptr, 0U, &cpuSetLen, ::GetCurrentProcess(), 0U), "GetSystemCpuSetInformation[size_query]");
        if (cpuSetLen > 0U)
        {
            std::vector<std::uint8_t> csBuf(cpuSetLen, 0U);
            ExpectBoolTrue(KB::InvokeGetSystemCpuSetInformation(csBuf.data(), static_cast<std::uint32_t>(csBuf.size()), &cpuSetLen, ::GetCurrentProcess(), 0U), "GetSystemCpuSetInformation[fill]");
        }

        std::uint32_t reqIds = 0U;
        ExpectBoolTrue(KB::InvokeGetProcessDefaultCpuSets(::GetCurrentProcess(), nullptr, 0U, &reqIds), "GetProcessDefaultCpuSets[live]");
        std::uint16_t reqMaskCnt = 0U;
        ExpectBoolTrue(KB::InvokeGetProcessDefaultCpuSetMasks(::GetCurrentProcess(), nullptr, 0U, &reqMaskCnt), "GetProcessDefaultCpuSetMasks[live]");
        ExpectBoolTrue(KB::InvokeGetThreadSelectedCpuSets(::GetCurrentThread(), nullptr, 0U, &reqIds), "GetThreadSelectedCpuSets[live]");
        ExpectBoolFalse(KB::InvokeGetThreadSelectedCpuSets(MakeBogusHandle(), nullptr, 0U, &reqIds), "GetThreadSelectedCpuSets[invalid]");
        ExpectBoolTrue(KB::InvokeGetThreadSelectedCpuSetMasks(::GetCurrentThread(), nullptr, 0U, &reqMaskCnt), "GetThreadSelectedCpuSetMasks[live]");
        ExpectBoolFalse(KB::InvokeGetThreadSelectedCpuSetMasks(MakeBogusHandle(), nullptr, 0U, &reqMaskCnt), "GetThreadSelectedCpuSetMasks[invalid]");
        ExpectBoolTrue(KB::InvokeSetThreadSelectedCpuSetMasks(::GetCurrentThread(), nullptr, 0U), "SetThreadSelectedCpuSetMasks[clear]");
        ExpectBoolFalse(KB::InvokeSetThreadSelectedCpuSetMasks(MakeBogusHandle(), nullptr, 0U), "SetThreadSelectedCpuSetMasks[invalid]");

        std::uint32_t cycLen = 0U;
        ExpectBoolFalse(KB::InvokeGetProcessorSystemCycleTime(0U, nullptr, &cycLen), "GetProcessorSystemCycleTime[size_query]");
        if (cycLen > 0U)
        {
            std::vector<std::uint8_t> cycBuf(cycLen, 0U);
            ExpectBoolTrue(KB::InvokeGetProcessorSystemCycleTime(0U, cycBuf.data(), &cycLen), "GetProcessorSystemCycleTime[fill]");
        }

        std::uint32_t idleLen = 0U;
        ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTime(&idleLen, nullptr), "QueryIdleProcessorCycleTime[size_query]");
        std::vector<std::uint64_t> idleBuf((idleLen / sizeof(std::uint64_t)) + 4U, 0ULL);
        idleLen = static_cast<std::uint32_t>(idleBuf.size() * sizeof(std::uint64_t));
        ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTime(&idleLen, idleBuf.data()), "QueryIdleProcessorCycleTime[fill]");

        std::uint32_t idleExLen = 0U;
        ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleExLen, nullptr), "QueryIdleProcessorCycleTimeEx[size_query]");
        std::vector<std::uint64_t> idleExBuf((idleExLen / sizeof(std::uint64_t)) + 4U, 0ULL);
        idleExLen = static_cast<std::uint32_t>(idleExBuf.size() * sizeof(std::uint64_t));
        ExpectBoolTrue(KB::InvokeQueryIdleProcessorCycleTimeEx(0U, &idleExLen, idleExBuf.data()), "QueryIdleProcessorCycleTimeEx[fill]");

        std::uint64_t procCyc = 0ULL, thCyc = 0ULL;
        ExpectBoolTrue(KB::InvokeQueryProcessCycleTime(::GetCurrentProcess(), &procCyc), "QueryProcessCycleTime[live]");
        ExpectBoolTrue(KB::InvokeQueryThreadCycleTime(::GetCurrentThread(), &thCyc), "QueryThreadCycleTime[live]");
        ExpectBoolFalse(KB::InvokeQueryThreadCycleTime(MakeBogusHandle(), &thCyc), "QueryThreadCycleTime[invalid]");

        FILETIME ft1{}, ft2{}, ft3{}, ft4{};
        ExpectBoolTrue(KB::InvokeGetSystemTimes(&ft1, &ft2, &ft3), "GetSystemTimes[live]");
        ExpectBoolTrue(KB::InvokeGetProcessTimes(::GetCurrentProcess(), &ft1, &ft2, &ft3, &ft4), "GetProcessTimes[live]");
        ExpectBoolTrue(KB::InvokeGetThreadTimes(::GetCurrentThread(), &ft1, &ft2, &ft3, &ft4), "GetThreadTimes[live]");
        ExpectBoolFalse(KB::InvokeGetThreadTimes(MakeBogusHandle(), &ft1, &ft2, &ft3, &ft4), "GetThreadTimes[invalid]");
        ExpectValNe(KB::InvokeGetProcessVersion(::GetCurrentProcessId()), 0U, "GetProcessVersion[self]");

        // GetSystemFirmwareTable (RSMB = 0x52534D42)
        const auto rRsmbSz = KB::InvokeGetSystemFirmwareTable(0x52534D42U, 0U, nullptr, 0U);
        if (rRsmbSz.has_value() && *rRsmbSz > 0U)
        {
            std::vector<std::uint8_t> rsmbBuf(*rRsmbSz, 0U);
            ExpectValEq(KB::InvokeGetSystemFirmwareTable(0x52534D42U, 0U, rsmbBuf.data(), static_cast<std::uint32_t>(rsmbBuf.size())), *rRsmbSz, "GetSystemFirmwareTable[fill]");
        }

        // QueryAuxiliaryCounterFrequency (may return E_NOTIMPL on VM without TSC aux counter; nullptr always E_INVALIDARG/E_POINTER)
        std::uint64_t auxFreq = 0ULL;
        const auto rAux = KB::InvokeQueryAuxiliaryCounterFrequency(&auxFreq);
        if (rAux.has_value() && *rAux >= 0) { ExpectHrOk(rAux, "QueryAuxiliaryCounterFrequency[live]"); }
        else { ExpectHrErr(rAux, "QueryAuxiliaryCounterFrequency[unsupported]"); }
        ExpectHrErr(KB::InvokeQueryAuxiliaryCounterFrequency(nullptr), "QueryAuxiliaryCounterFrequency[null]");
    }

    // 3. NLS Enums, Duration, IDN, InternetTime, FormatMessageA, DynamicTZ
    {
        ExpectBoolTrue(KB::InvokeEnumCalendarInfoW(std::bit_cast<void*>(&KbEnumCalW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoW[live]");
        ExpectBoolTrue(KB::InvokeEnumCalendarInfoExW(std::bit_cast<void*>(&KbEnumCalExW), LOCALE_USER_DEFAULT, ENUM_ALL_CALENDARS, CAL_SCALNAME), "EnumCalendarInfoExW[live]");
        ExpectBoolTrue(KB::InvokeEnumCalendarInfoExEx(std::bit_cast<void*>(&KbEnumCalExEx), LOCALE_NAME_USER_DEFAULT, ENUM_ALL_CALENDARS, nullptr, CAL_SCALNAME, 0), "EnumCalendarInfoExEx[live]");
        ExpectBoolTrue(KB::InvokeEnumDateFormatsW(std::bit_cast<void*>(&KbEnumDateW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsW[short]");
        ExpectBoolTrue(KB::InvokeEnumDateFormatsExW(std::bit_cast<void*>(&KbEnumDateExW), LOCALE_USER_DEFAULT, DATE_SHORTDATE), "EnumDateFormatsExW[short]");
        ExpectBoolTrue(KB::InvokeEnumDateFormatsExEx(std::bit_cast<void*>(&KbEnumDateExEx), LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, 0), "EnumDateFormatsExEx[short]");
        ExpectBoolTrue(KB::InvokeEnumTimeFormatsW(std::bit_cast<void*>(&KbEnumTimeW), LOCALE_USER_DEFAULT, 0U), "EnumTimeFormatsW[live]");
        ExpectBoolTrue(KB::InvokeEnumTimeFormatsEx(std::bit_cast<void*>(&KbEnumTimeEx), LOCALE_NAME_USER_DEFAULT, 0U, 0), "EnumTimeFormatsEx[live]");
        ExpectBoolTrue(KB::InvokeEnumSystemGeoID(GEOCLASS_NATION, 0, std::bit_cast<void*>(&KbEnumGeoId)), "EnumSystemGeoID[nation]");
        ExpectBoolTrue(KB::InvokeEnumSystemGeoNames(GEOCLASS_NATION, std::bit_cast<void*>(&KbEnumGeoName), 0), "EnumSystemGeoNames[nation]");
        ExpectBoolTrue(KB::InvokeEnumSystemLanguageGroupsW(std::bit_cast<void*>(&KbEnumSysLangGrpW), LGRPID_INSTALLED, 0), "EnumSystemLanguageGroupsW[installed]");
        ExpectBoolTrue(KB::InvokeEnumUILanguagesW(std::bit_cast<void*>(&KbEnumUiLangW), MUI_LANGUAGE_NAME, 0), "EnumUILanguagesW[name]");

        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
        ExpectWin32Ok(KB::InvokeEnumDynamicTimeZoneInformation(0U, &dtzi), "EnumDynamicTimeZoneInformation[idx0]");
        CopyWideLocal(dtzi.TimeZoneKeyName, 128U, L"Pacific Standard Time");
        std::uint32_t firstYr = 0U, lastYr = 0U;
        const auto rEffYr = KB::InvokeGetDynamicTimeZoneInformationEffectiveYears(&dtzi, &firstYr, &lastYr);
        if (rEffYr.has_value() && *rEffYr == ERROR_SUCCESS)
        {
            ExpectWin32Ok(rEffYr, "GetDynamicTimeZoneInformationEffectiveYears[pst]");
        }
        else
        {
            ExpectWin32Err(rEffYr, "GetDynamicTimeZoneInformationEffectiveYears[no_dyn]");
        }
        ExpectWin32Err(KB::InvokeGetDynamicTimeZoneInformationEffectiveYears(nullptr, &firstYr, &lastYr), "GetDynamicTimeZoneInformationEffectiveYears[null]");

        std::array<wchar_t, 64U> durBuf{};
        ExpectValNe(KB::InvokeGetDurationFormatEx(L"en-US", 0U, nullptr, 36610000000ULL, L"hh:mm:ss", durBuf.data(), static_cast<std::int32_t>(durBuf.size())), 0U, "GetDurationFormatEx[live]");

        std::array<wchar_t, 64U> idnBuf{};
        ExpectValNe(KB::InvokeIdnToAscii(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToAscii[live]");
        ExpectValNe(KB::InvokeIdnToUnicode(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToUnicode[live]");
        ExpectValNe(KB::InvokeIdnToNameprepUnicode(0U, L"example.com", -1, idnBuf.data(), static_cast<std::int32_t>(idnBuf.size())), 0U, "IdnToNameprepUnicode[live]");

        SYSTEMTIME stFixed{ 2025U, 1U, 3U, 15U, 12U, 30U, 0U, 0U };
        std::array<char, 64U> itA{};
        std::array<wchar_t, 64U> itW{};
        ExpectBoolTrue(KB::InvokeInternetTimeFromSystemTimeA(&stFixed, 0U /*INTERNET_RFC1123_FORMAT*/, itA.data(), static_cast<std::uint32_t>(itA.size())), "InternetTimeFromSystemTimeA[live]");
        ExpectBoolTrue(KB::InvokeInternetTimeFromSystemTimeW(&stFixed, 0U, itW.data(), static_cast<std::uint32_t>(itW.size() * sizeof(wchar_t))), "InternetTimeFromSystemTimeW[live]");

        std::array<char, 256U> fmtA{};
        ExpectValNe(KB::InvokeFormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_SUCCESS, 0U, fmtA.data(), static_cast<std::uint32_t>(fmtA.size()), nullptr), 0U, "FormatMessageA[sys]");
    }

    // 4. Resources (LoadResource, SizeofResource, LoadStringA/W/BaseExW) & Timers
    {
        HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
        ASSERT_NE(hK32, nullptr);
        HRSRC hVerRes = ::FindResourceW(hK32, MAKEINTRESOURCEW(1), RT_VERSION);
        if (hVerRes != nullptr)
        {
            ExpectPtrNonNull(KB::InvokeLoadResource(hK32, hVerRes), "LoadResource[k32_ver]");
            ExpectValNe(KB::InvokeSizeofResource(hK32, hVerRes), 0U, "SizeofResource[k32_ver]");
        }
        ExpectPtrNull(KB::InvokeLoadResource(nullptr, nullptr), "LoadResource[null]");
        ExpectBoolFalse(KB::InvokeSizeofResource(nullptr, nullptr), "SizeofResource[null]");

        std::array<char, 128U> lsA{};
        std::array<wchar_t, 128U> lsW{};
        ExpectBoolFalse(KB::InvokeLoadStringA(nullptr, 0xFFFFU, lsA.data(), static_cast<std::int32_t>(lsA.size())), "LoadStringA[missing]");
        // kernelbase!LoadStringA unconditionally writes a NUL terminator to lpBuffer[0] on miss;
        // pass a valid non-null buffer with a second missing string ID.
        ExpectBoolFalse(KB::InvokeLoadStringA(nullptr, 0xFFFEU, lsA.data(), static_cast<std::int32_t>(lsA.size())), "LoadStringA[missing_alt]");
        ExpectBoolFalse(KB::InvokeLoadStringW(nullptr, 0xFFFFU, lsW.data(), static_cast<std::int32_t>(lsW.size())), "LoadStringW[missing]");
        ExpectBoolFalse(KB::InvokeLoadStringW(nullptr, 0U, nullptr, 0), "LoadStringW[null]");
        void* lsBasePtr = nullptr;
        ExpectBoolFalse(KB::InvokeLoadStringBaseExW(hK32, 0xFFFFU, &lsBasePtr, 0, nullptr), "LoadStringBaseExW[missing]");

        // WaitableTimer + TimerQueue lifecycle
        const std::wstring tmName = L"Local\\CbntKbTimer_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rTm = KB::InvokeCreateWaitableTimerExW(nullptr, tmName.c_str(), CREATE_WAITABLE_TIMER_MANUAL_RESET, TIMER_ALL_ACCESS);
        ExpectPtrNonNull(rTm, "CreateWaitableTimerExW[live]");
        ScopedWinHandle hTm(rTm.value_or(nullptr));
        if (hTm.Valid())
        {
            const auto rOpenTm = KB::InvokeOpenWaitableTimerW(TIMER_ALL_ACCESS, FALSE, tmName.c_str());
            ExpectPtrNonNull(rOpenTm, "OpenWaitableTimerW[live]");
            if (rOpenTm.has_value() && *rOpenTm != nullptr) { ::CloseHandle(*rOpenTm); }

            LARGE_INTEGER due{};
            due.QuadPart = -10000LL; // 1 ms relative
            ExpectBoolTrue(KB::InvokeSetWaitableTimer(hTm.Get(), &due, 0, nullptr, nullptr, FALSE), "SetWaitableTimer[live]");
            ExpectBoolTrue(KB::InvokeSetWaitableTimerEx(hTm.Get(), &due, 0, nullptr, nullptr, nullptr, 0U), "SetWaitableTimerEx[live]");
        }

        HANDLE hTq = ::CreateTimerQueue();
        ASSERT_NE(hTq, nullptr);
        HANDLE hTqt = nullptr;
        ASSERT_NE(::CreateTimerQueueTimer(&hTqt, hTq, &KbTimerQueueCb, nullptr, 60000U, 0U, WT_EXECUTEDEFAULT), 0);
        ExpectBoolTrue(KB::InvokeChangeTimerQueueTimer(hTq, hTqt, 120000U, 0U), "ChangeTimerQueueTimer[live]");
        ExpectBoolTrue(KB::InvokeDeleteTimerQueueTimer(hTq, hTqt, INVALID_HANDLE_VALUE), "DeleteTimerQueueTimer[live]");
        ExpectBoolTrue(KB::InvokeDeleteTimerQueueEx(hTq, INVALID_HANDLE_VALUE), "DeleteTimerQueueEx[live]");

        HANDLE hTq2 = ::CreateTimerQueue();
        ASSERT_NE(hTq2, nullptr);
        ExpectBoolTrue(KB::InvokeDeleteTimerQueue(hTq2), "DeleteTimerQueue[live]");
    }
}


TEST(Func_RaiiKernelBase_NlsLocaleTimeRes, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernelbase!ConvertAuxiliaryCounterToPerformanceCounter
    {
        ExpectHrErr(KB::InvokeConvertAuxiliaryCounterToPerformanceCounter(static_cast<std::uint64_t>(0), nullptr, nullptr), "ConvertAuxiliaryCounterToPerformanceCounter[invalid_b1]");
    }
    // kernelbase!ConvertPerformanceCounterToAuxiliaryCounter
    {
        ExpectHrErr(KB::InvokeConvertPerformanceCounterToAuxiliaryCounter(static_cast<std::uint64_t>(0), nullptr, nullptr), "ConvertPerformanceCounterToAuxiliaryCounter[invalid_b1]");
    }
    // kernelbase!GetCalendar
    {
        ExpectBoolFalse(KB::InvokeGetCalendar(MakeBogusHandle(), static_cast<std::uint32_t>(256U)), "GetCalendar[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetCalendar(MakeBogusHandle(), static_cast<std::uint32_t>(0)), "GetCalendar[invalid_b2]");
    }
    // kernelbase!GetStringTableEntry
    {
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectBoolFalse(KB::InvokeGetStringTableEntry(static_cast<std::uint32_t>(-1), c0_b1.data(), static_cast<std::size_t>(0), static_cast<std::int32_t>(-1)), "GetStringTableEntry[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetStringTableEntry(static_cast<std::uint32_t>(0), c1_b1.data(), static_cast<std::size_t>(256U), static_cast<std::int32_t>(0)), "GetStringTableEntry[invalid_b2]");
    }
    // kernelbase!GetUserInfo
    {
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectBoolFalse(KB::InvokeGetUserInfo(nullptr, nullptr, c0_b2.data(), static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0)), "GetUserInfo[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetUserInfo(nullptr, nullptr, nullptr, static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0)), "GetUserInfo[invalid_b2]");
    }
    // kernelbase!GetUserInfoWord
    {
        alignas(16) std::array<std::int16_t, 256U> c0_b2{};
        c0_b2[0] = static_cast<std::int16_t>(64U);
        ExpectBoolFalse(KB::InvokeGetUserInfoWord(MakeBogusHandle(), static_cast<std::uintptr_t>(0), c0_b2.data()), "GetUserInfoWord[invalid_b1]");
        alignas(16) std::array<std::int16_t, 256U> c1_b2{};
        c1_b2[0] = static_cast<std::int16_t>(32U);
        ExpectBoolFalse(KB::InvokeGetUserInfoWord(MakeBogusHandle(), static_cast<std::uintptr_t>(0), c1_b2.data()), "GetUserInfoWord[invalid_b2]");
    }
    // kernelbase!GetUserOverrideString
    {
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        ExpectBoolFalse(KB::InvokeGetUserOverrideString(MakeBogusHandle(), static_cast<std::uintptr_t>(0), nullptr, c0_b3.data(), static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0)), "GetUserOverrideString[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        ExpectBoolFalse(KB::InvokeGetUserOverrideString(MakeBogusHandle(), static_cast<std::uintptr_t>(0), MakeBogusHandle(), c1_b3.data(), static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0)), "GetUserOverrideString[invalid_b2]");
    }
    // kernelbase!GetUserOverrideWord
    {
        alignas(16) std::array<std::int16_t, 256U> c0_b3{};
        c0_b3[0] = static_cast<std::int16_t>(64U);
        ExpectBoolFalse(KB::InvokeGetUserOverrideWord(MakeBogusHandle(), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c0_b3.data()), "GetUserOverrideWord[invalid_b1]");
        alignas(16) std::array<std::int16_t, 256U> c1_b3{};
        c1_b3[0] = static_cast<std::int16_t>(32U);
        ExpectBoolFalse(KB::InvokeGetUserOverrideWord(MakeBogusHandle(), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c1_b3.data()), "GetUserOverrideWord[invalid_b2]");
    }
    // kernelbase!NlsCheckPolicy
    {
        ExpectWin32Err(KB::InvokeNlsCheckPolicy(nullptr, static_cast<std::int32_t>(0)), "NlsCheckPolicy[invalid_b1]");
        ExpectWin32Err(KB::InvokeNlsCheckPolicy(L"CBNT_Test_Alpha_123", static_cast<std::int32_t>(0)), "NlsCheckPolicy[invalid_b2]");
    }
    // kernelbase!PerfDecrementULongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfDecrementULongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfDecrementULongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfDecrementULongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfDecrementULongCounterValue[invalid_b2]");
    }
    // kernelbase!PerfDecrementULongLongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfDecrementULongLongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfDecrementULongLongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfDecrementULongLongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfDecrementULongLongCounterValue[invalid_b2]");
    }
    // kernelbase!PerfDeleteInstance
    {
        ExpectWin32Err(KB::InvokePerfDeleteInstance(nullptr, nullptr), "PerfDeleteInstance[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfDeleteInstance(MakeBogusHandle(), nullptr), "PerfDeleteInstance[invalid_b2]");
    }
    // kernelbase!PerfIncrementULongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfIncrementULongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfIncrementULongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfIncrementULongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfIncrementULongCounterValue[invalid_b2]");
    }
    // kernelbase!PerfIncrementULongLongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfIncrementULongLongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfIncrementULongLongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfIncrementULongLongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfIncrementULongLongCounterValue[invalid_b2]");
    }
    // kernelbase!PerfQueryInstance
    {
        ExpectPtrNull(KB::InvokePerfQueryInstance(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "PerfQueryInstance[invalid_b1]");
        ExpectPtrNull(KB::InvokePerfQueryInstance(MakeBogusHandle(), nullptr, nullptr, static_cast<std::uint32_t>(0)), "PerfQueryInstance[invalid_b2]");
    }
    // kernelbase!PerfSetCounterRefValue
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokePerfSetCounterRefValue(nullptr, c0_b1.data(), static_cast<std::uint32_t>(16U), c0_b3.data()), "PerfSetCounterRefValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfSetCounterRefValue(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "PerfSetCounterRefValue[invalid_b2]");
    }
    // kernelbase!PerfSetCounterSetInfo
    {
        ExpectWin32Err(KB::InvokePerfSetCounterSetInfo(nullptr, nullptr, static_cast<std::uint32_t>(0)), "PerfSetCounterSetInfo[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokePerfSetCounterSetInfo(MakeBogusHandle(), c1_b1.data(), static_cast<std::uint32_t>(0)), "PerfSetCounterSetInfo[invalid_b2]");
    }
    // kernelbase!PerfSetULongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfSetULongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfSetULongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfSetULongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0)), "PerfSetULongCounterValue[invalid_b2]");
    }
    // kernelbase!PerfSetULongLongCounterValue
    {
        ExpectWin32Err(KB::InvokePerfSetULongLongCounterValue(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfSetULongLongCounterValue[invalid_b1]");
        ExpectWin32Err(KB::InvokePerfSetULongLongCounterValue(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint64_t>(0)), "PerfSetULongLongCounterValue[invalid_b2]");
    }
    // kernelbase!_GetMUIStringFromCache
    {
        ExpectWin32Err(KB::Invoke_GetMUIStringFromCache(nullptr, nullptr, static_cast<std::int32_t>(0), nullptr, static_cast<std::uint32_t>(0), nullptr), "_GetMUIStringFromCache[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b5{};
        ExpectWin32Err(KB::Invoke_GetMUIStringFromCache(MakeBogusHandle(), L"", static_cast<std::int32_t>(0), c1_b3.data(), static_cast<std::uint32_t>(0), c1_b5.data()), "_GetMUIStringFromCache[invalid_b2]");
    }
    // kernelbase!_OpenMuiStringCache
    {
        ExpectWin32Err(KB::Invoke_OpenMuiStringCache(nullptr, L"123", L"123", static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr), "_OpenMuiStringCache[invalid_b1]");
        alignas(16) std::array<HKEY, 64U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        ExpectWin32Err(KB::Invoke_OpenMuiStringCache(c1_b0.data(), L"", L"", static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), c1_b5.data()), "_OpenMuiStringCache[invalid_b2]");
    }
}
