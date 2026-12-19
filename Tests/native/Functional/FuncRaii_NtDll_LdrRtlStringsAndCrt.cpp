/// @file FuncRaii_NtDll_LdrRtlStringsAndCrt.cpp
/// @brief Strongly-typed C++23 RAII functional tests for ntdll.dll Ldr* loader/resource APIs,
///        Rtl* string/path/locale/NLS/MUI/bitmap routines, CRT string/memory/numeric routines,
///        and all 9 ntdll PE data exports.
/// @note Zero legacy slot-arena, zero legacy calibrated macros, zero Cap3Fixtures,
///       zero reinterpret_cast/const_cast, 100% Session-0/Session-1/Win32/x64/FPH safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/SubsystemFixtures.h"
#include "../Common/TestFixtures.h"
#include "../Common/TestHelpers.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <string_view>
#include <vector>

namespace CbNt::Native::Tests
{
namespace
{

namespace NT = CbNt::Native;
namespace Fix = CbNt::Testing;

using Fix::ExpectBoolFalse;
using Fix::ExpectBoolTrue;
using Fix::ExpectLowByteFalse;
using Fix::ExpectLowByteTrue;
using Fix::ExpectNtErr;
using Fix::ExpectNtOk;
using Fix::ExpectPtrNonNull;
using Fix::ExpectPtrNull;
using Fix::ExpectValEq;
using Fix::ExpectVoidOk;

struct RestrictedCallGuard
{
    Fix::ScopedRestrictedThreadToken token;
    template <typename T>
    [[nodiscard]] T End(T&& value) noexcept
    {
        ::RevertToSelf();
        return std::forward<T>(value);
    }
};

[[nodiscard]] inline NT::NtHandle BogusNtHandle() noexcept
{
    return std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(0x12345678ULL));
}

inline void __stdcall EnumModulesCounterCb(const void* /*ldrEntry*/, void* ctx, NT::NtBoolean* stop) noexcept
{
    if (ctx != nullptr)
    {
        static_cast<std::atomic<std::uint32_t>*>(ctx)->fetch_add(1U, std::memory_order_relaxed);
    }
    if (stop != nullptr)
    {
        *stop = 0U;
    }
}

// ============================================================================
// 1. All d0 + d1 Ldr* Loader, Module, Resource, DelayLoad, and IFEO APIs
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, LdrModuleEnumerationLookupAndPaths)
{
    void* const hNtdll = static_cast<void*>(::GetModuleHandleW(L"ntdll.dll"));
    void* const hKernel32 = static_cast<void*>(::GetModuleHandleW(L"kernel32.dll"));
    ASSERT_NE(hNtdll, nullptr);
    ASSERT_NE(hKernel32, nullptr);

    // LdrEnumerateLoadedModules: positive live count + invalid flags negative
    {
        std::atomic<std::uint32_t> modCount{ 0U };
        ExpectNtOk(
            NT::InvokeLdrEnumerateLoadedModules(
                nullptr, std::bit_cast<void*>(&EnumModulesCounterCb), &modCount),
            "LdrEnumerateLoadedModules_live");
        EXPECT_GT(modCount.load(std::memory_order_relaxed), 1U);
        ExpectNtErr(
            NT::InvokeLdrEnumerateLoadedModules(
                std::bit_cast<NT::NtHandle>(static_cast<std::uintptr_t>(1U)),
                std::bit_cast<void*>(&EnumModulesCounterCb), &modCount),
            "LdrEnumerateLoadedModules_bad_flags");
    }

    // LdrFindEntryForAddress: real ntdll base positive + null negative
    {
        void* entryPtr = nullptr;
        ExpectNtOk(NT::InvokeLdrFindEntryForAddress(hNtdll, &entryPtr), "LdrFindEntryForAddress_ntdll");
        EXPECT_NE(entryPtr, nullptr);
        ExpectNtErr(NT::InvokeLdrFindEntryForAddress(nullptr, &entryPtr), "LdrFindEntryForAddress_null_addr");
    }

    // LdrGetDllHandle / LdrGetDllHandleEx: real ntdll.dll positive + nonexistent negative
    {
        wchar_t ntdllName[] = L"ntdll.dll";
        NT::UnicodeString ntdllUs = NT::MakeUnicodeString(ntdllName);
        void* modOut = nullptr;
        ExpectNtOk(NT::InvokeLdrGetDllHandle(nullptr, nullptr, &ntdllUs, &modOut), "LdrGetDllHandle_ntdll");
        EXPECT_EQ(modOut, hNtdll);

        wchar_t missingName[] = L"cbnt_nonexistent_mod_9999.dll";
        NT::UnicodeString missingUs = NT::MakeUnicodeString(missingName);
        void* missingOut = nullptr;
        ExpectNtErr(NT::InvokeLdrGetDllHandle(nullptr, nullptr, &missingUs, &missingOut), "LdrGetDllHandle_missing");

        constexpr std::uint32_t kLdrGetDllHandleExUnchangedRefcount = 0x00000001U;
        void* exOut = nullptr;
        ExpectNtOk(
            NT::InvokeLdrGetDllHandleEx(kLdrGetDllHandleExUnchangedRefcount, nullptr, 0U, &ntdllUs, &exOut),
            "LdrGetDllHandleEx_ntdll_unchanged_ref");
        EXPECT_EQ(exOut, hNtdll);
        ExpectNtErr(
            NT::InvokeLdrGetDllHandleEx(kLdrGetDllHandleExUnchangedRefcount, nullptr, 0U, &missingUs, &exOut),
            "LdrGetDllHandleEx_missing");
    }

    // LdrGetProcedureAddress: real NtClose positive + missing export negative
    {
        char procName[] = "NtClose";
        NT::AnsiString procAs{};
        ExpectVoidOk(NT::InvokeRtlInitAnsiString(&procAs, procName), "LdrGetProc_init_ansi");
        void* fnPtr = nullptr;
        ExpectNtOk(NT::InvokeLdrGetProcedureAddress(hNtdll, &procAs, 0U, &fnPtr), "LdrGetProcedureAddress_NtClose");
        EXPECT_NE(fnPtr, nullptr);

        char badProc[] = "CbNt_NoSuchExport_9999";
        NT::AnsiString badAs{};
        ExpectVoidOk(NT::InvokeRtlInitAnsiString(&badAs, badProc), "LdrGetProc_init_bad_ansi");
        ExpectNtErr(NT::InvokeLdrGetProcedureAddress(hNtdll, &badAs, 0U, &fnPtr), "LdrGetProcedureAddress_missing");
    }

    // LdrGetDllPath: void wrapper with real empty module name + clean RtlReleasePath
    {
        wchar_t emptyMod[] = L"";
        const wchar_t* dllPathOut = nullptr;
        const wchar_t* searchPathOut = nullptr;
        ExpectVoidOk(
            NT::InvokeLdrGetDllPath(
                emptyMod, 0U, std::bit_cast<NT::ULongPtr>(&dllPathOut), std::bit_cast<NT::ULongPtr>(&searchPathOut)),
            "LdrGetDllPath_default");
        if (dllPathOut != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlReleasePath(dllPathOut), "LdrGetDllPath_release_dll");
        }
        if (searchPathOut != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlReleasePath(searchPathOut), "LdrGetDllPath_release_search");
        }
    }

    // LdrQueryProcessModuleInformation: two-phase buffer sizing (0U -> retLen -> vector fill)
    {
        std::uint32_t retLen = 0U;
        ExpectNtErr(NT::InvokeLdrQueryProcessModuleInformation(nullptr, 0U, &retLen), "LdrQueryProcessModuleInformation_size_query");
        EXPECT_GT(retLen, 0U);

        std::vector<std::uint8_t> modBuf(static_cast<std::size_t>(retLen) + 4096U, 0U);
        std::uint32_t actualLen = 0U;
        ExpectNtOk(
            NT::InvokeLdrQueryProcessModuleInformation(modBuf.data(), static_cast<std::uint32_t>(modBuf.size()), &actualLen),
            "LdrQueryProcessModuleInformation_fill");
        EXPECT_GT(actualLen, 0U);
    }

    // LdrGetFileNameFromLoadAsDataTable / LdrQueryModuleServiceTags / LdrQueryOptionalDelayLoadedAPI / LdrResolveDelayLoadsFromDll
    {
        void* outName = nullptr;
        ExpectNtErr(NT::InvokeLdrGetFileNameFromLoadAsDataTable(0U, nullptr), "LdrGetFileNameFromLoadAsDataTable_zero");
        ExpectNtErr(NT::InvokeLdrGetFileNameFromLoadAsDataTable(std::bit_cast<NT::ULongPtr>(hNtdll), &outName), "LdrGetFileNameFromLoadAsDataTable_not_datatable");

        std::array<std::uint32_t, 8> tagBuf{};
        std::uint32_t tagSize = static_cast<std::uint32_t>(tagBuf.size());
        ExpectNtErr(
            NT::InvokeLdrQueryModuleServiceTags(nullptr, std::bit_cast<NT::ULongPtr>(tagBuf.data()), &tagSize),
            "LdrQueryModuleServiceTags_null_mod");
        ExpectNtErr(
            NT::InvokeLdrQueryModuleServiceTags(BogusNtHandle(), std::bit_cast<NT::ULongPtr>(tagBuf.data()), &tagSize),
            "LdrQueryModuleServiceTags_bad_mod");

        char fakeDll[] = "cbnt_none_delay.dll";
        ExpectNtErr(NT::InvokeLdrQueryOptionalDelayLoadedAPI(hKernel32, fakeDll, "NoSuchProc", 0U), "LdrQueryOptionalDelayLoadedAPI_missing_dll");
        ExpectNtErr(NT::InvokeLdrQueryOptionalDelayLoadedAPI(nullptr, nullptr, nullptr, 1U), "LdrQueryOptionalDelayLoadedAPI_bad_flags");

        ExpectNtErr(NT::InvokeLdrResolveDelayLoadsFromDll(nullptr, "cbnt_none.dll", 0U), "LdrResolveDelayLoadsFromDll_null");
        ExpectNtErr(NT::InvokeLdrResolveDelayLoadsFromDll(hKernel32, "cbnt_none.dll", 1U), "LdrResolveDelayLoadsFromDll_bad_flags");
    }

    // LdrQueryImageFileExecutionOptions / Ex: nonexistent executable IFEO two-phase boundaries
    {
        wchar_t fakeExe[] = L"cbnt_nonexistent_ifeo_9999.exe";
        NT::UnicodeString exeUs = NT::MakeUnicodeString(fakeExe);
        std::array<std::uint8_t, 64> ifeoBuf{};
        std::uint32_t retLen = 0U;
        ExpectNtErr(
            NT::InvokeLdrQueryImageFileExecutionOptions(&exeUs, L"GlobalFlag", REG_DWORD, nullptr, 0U, &retLen),
            "LdrQueryImageFileExecutionOptions_missing_zero");
        ExpectNtErr(
            NT::InvokeLdrQueryImageFileExecutionOptions(&exeUs, L"GlobalFlag", REG_DWORD, ifeoBuf.data(), ifeoBuf.size(), &retLen),
            "LdrQueryImageFileExecutionOptions_missing_buf");

        ExpectNtErr(
            NT::InvokeLdrQueryImageFileExecutionOptionsEx(&exeUs, L"GlobalFlag", REG_DWORD, nullptr, 0U, &retLen, 0U),
            "LdrQueryImageFileExecutionOptionsEx_missing_native");
        ExpectNtErr(
            NT::InvokeLdrQueryImageFileExecutionOptionsEx(&exeUs, L"GlobalFlag", REG_DWORD, ifeoBuf.data(), static_cast<std::uint32_t>(ifeoBuf.size()), &retLen, 1U),
            "LdrQueryImageFileExecutionOptionsEx_missing_wow64");
    }
}

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, LdrResourceLookupAndAlternateResourceApis)
{
    void* const hKernel32 = static_cast<void*>(::GetModuleHandleW(L"kernel32.dll"));
    ASSERT_NE(hKernel32, nullptr);

    // LdrFindResource_U / LdrFindResourceDirectory_U / LdrFindResourceEx_U: real RT_VERSION (16) lookup on kernel32.dll + negative
    {
        // LDR_RESOURCE_INFO = { Type, Name, Language } (3 x ULONG_PTR)
        std::array<NT::ULongPtr, 3> resInfo{ 16U /*RT_VERSION*/, 1U, 0U };
        void* dataEntry = nullptr;
        ExpectNtOk(
            NT::InvokeLdrFindResource_U(
                hKernel32, resInfo.data(),
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(3U)), &dataEntry),
            "LdrFindResource_U_kernel32_version");
        EXPECT_NE(dataEntry, nullptr);
        ExpectNtErr(
            NT::InvokeLdrFindResource_U(nullptr, resInfo.data(), std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(3U)), &dataEntry),
            "LdrFindResource_U_null_mod");

        void* dirEntry = nullptr;
        ExpectNtOk(
            NT::InvokeLdrFindResourceDirectory_U(
                hKernel32, resInfo.data(),
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(1U)), &dirEntry),
            "LdrFindResourceDirectory_U_kernel32_type");
        EXPECT_NE(dirEntry, nullptr);
        ExpectNtErr(
            NT::InvokeLdrFindResourceDirectory_U(nullptr, resInfo.data(), std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(1U)), &dirEntry),
            "LdrFindResourceDirectory_U_null_mod");

        void* exEntry = nullptr;
        ExpectNtOk(
            NT::InvokeLdrFindResourceEx_U(0U, hKernel32, resInfo.data(), 3U, &exEntry),
            "LdrFindResourceEx_U_kernel32_version");
        EXPECT_NE(exEntry, nullptr);
        ExpectNtErr(
            NT::InvokeLdrFindResourceEx_U(1U, nullptr, resInfo.data(), 3U, &exEntry),
            "LdrFindResourceEx_U_null_mod");
    }

    // LdrRscIsTypeExist: RT_VERSION (16) on kernel32.dll + bad flags/handle
    {
        std::uint32_t existsOut = 0U;
        ExpectNtErr(NT::InvokeLdrRscIsTypeExist(nullptr, nullptr, 0U, &existsOut), "LdrRscIsTypeExist_null_mod");
        ExpectNtErr(
            NT::InvokeLdrRscIsTypeExist(BogusNtHandle(), std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(16U)), 1U, &existsOut),
            "LdrRscIsTypeExist_bad_mod");
    }

    // LdrRes* & LdrpRes* & LdrLoadAlternateResourceModule* boundaries
    {
        std::array<NT::ULongPtr, 3> resInfo{ 16U, 1U, 0U };
        void* outPtr = nullptr;
        NT::SizeT outSz = 0U;
        ExpectNtErr(NT::InvokeLdrResFindResource(nullptr, resInfo.data(), 3U, 0U, &outPtr, &outSz, nullptr, nullptr, 0U), "LdrResFindResource_null");
        ExpectNtErr(NT::InvokeLdrResFindResourceDirectory(nullptr, resInfo.data(), 1U, &outPtr, nullptr, nullptr, 0U), "LdrResFindResourceDirectory_null");
        ExpectNtErr(NT::InvokeLdrResGetRCConfig(nullptr, 0U, &outPtr, 0U, 0U), "LdrResGetRCConfig_null");
        ExpectNtErr(NT::InvokeLdrResRelease(nullptr, nullptr, 0U), "LdrResRelease_null");
        ExpectNtErr(NT::InvokeLdrResSearchResource(nullptr, resInfo.data(), 3U, 0U, &outPtr, &outSz, nullptr, nullptr), "LdrResSearchResource_null");
        ExpectNtErr(NT::InvokeLdrpResGetMappingSize(nullptr, &outSz, 0U, 0U), "LdrpResGetMappingSize_null");
        ExpectNtErr(NT::InvokeLdrpResGetResourceDirectory(nullptr, 0U, 0U, &outPtr, nullptr), "LdrpResGetResourceDirectory_null");

        ExpectNtErr(NT::InvokeLdrLoadAlternateResourceModule(nullptr, nullptr, nullptr, nullptr), "LdrLoadAlternateResourceModule_null");
        ExpectNtErr(NT::InvokeLdrLoadAlternateResourceModuleEx(nullptr, 0U, nullptr, nullptr, nullptr), "LdrLoadAlternateResourceModuleEx_null");
    }
}

// ============================================================================
// 2. Rtl* String, Path, UTF8, GUID, IP, Bitmap, and Time Routines
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, RtlStringsPathsUtf8GuidIpAndTime)
{
    // Non-owned ambiguous void Rtl*: RtlInitAnsiString, RtlInitUnicodeString, RtlSecondsSince1970ToTime
    {
        NT::AnsiString a1{};
        NT::AnsiString a2{};
        ExpectVoidOk(NT::InvokeRtlInitAnsiString(&a1, "AlphaBeta"), "RtlInitAnsiString_live");
        EXPECT_EQ(a1.length, 9U);
        EXPECT_EQ(a1.maximumLength, 10U);
        ExpectVoidOk(NT::InvokeRtlInitAnsiString(&a2, "alphabeta"), "RtlInitAnsiString_lower");
        EXPECT_EQ(a2.length, 9U);

        // RtlCompareString & RtlEqualString (case-sensitive vs case-insensitive)
        ExpectValEq(NT::InvokeRtlCompareString(&a1, &a2, 1U), 0ULL, "RtlCompareString_ci_equal");
        EXPECT_LT(NT::InvokeRtlCompareString(&a1, &a2, 0U).value_or(0), 0);
        ExpectLowByteTrue(NT::InvokeRtlEqualString(&a1, &a2, 1U), "RtlEqualString_ci_true");
        ExpectLowByteFalse(NT::InvokeRtlEqualString(&a1, &a2, 0U), "RtlEqualString_cs_false");

        NT::UnicodeString u1{};
        ExpectVoidOk(NT::InvokeRtlInitUnicodeString(&u1, L"CbNtRaiiString"), "RtlInitUnicodeString_live");
        EXPECT_EQ(u1.length, 28U);
        EXPECT_EQ(u1.maximumLength, 30U);

        // RtlDuplicateUnicodeString: flags=3 (allocate + NUL-terminate) -> clean RtlFreeUnicodeString
        NT::UnicodeString dupUs{};
        ExpectNtOk(
            NT::InvokeRtlDuplicateUnicodeString(
                std::bit_cast<NT::UnicodeString*>(static_cast<std::uintptr_t>(3U)), &u1, &dupUs),
            "RtlDuplicateUnicodeString_live");
        EXPECT_EQ(dupUs.length, u1.length);
        ASSERT_NE(dupUs.buffer, nullptr);
        EXPECT_STREQ(dupUs.buffer, L"CbNtRaiiString");
        ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&dupUs), "RtlDuplicateUnicodeString_free");

        // RtlSecondsSince1970ToTime: Unix epoch 0 == Windows FILETIME 116444736000000000ULL
        LARGE_INTEGER winTime{};
        ExpectVoidOk(NT::InvokeRtlSecondsSince1970ToTime(0U, &winTime), "RtlSecondsSince1970ToTime_epoch");
        EXPECT_EQ(winTime.QuadPart, 116444736000000000LL);
        LARGE_INTEGER winTimePlus = {};
        ExpectVoidOk(NT::InvokeRtlSecondsSince1970ToTime(86400U, &winTimePlus), "RtlSecondsSince1970ToTime_day1");
        EXPECT_EQ(winTimePlus.QuadPart - winTime.QuadPart, 864000000000LL);
    }

    // RtlUpcaseUnicodeChar / RtlUTF8ToUnicodeN / RtlUnicodeToUTF8N / RtlNormalizeString
    {
        ExpectValEq(NT::InvokeRtlUpcaseUnicodeChar(L'a'), static_cast<std::uint64_t>(L'A'), "RtlUpcaseUnicodeChar_lower");
        ExpectValEq(NT::InvokeRtlUpcaseUnicodeChar(L'Z'), static_cast<std::uint64_t>(L'Z'), "RtlUpcaseUnicodeChar_upper");

        const char utf8Src[] = "Hello-CBNT";
        std::uint32_t actualBytes = 0U;
        ExpectNtOk(
            NT::InvokeRtlUTF8ToUnicodeN(nullptr, 0U, &actualBytes, utf8Src, 10U),
            "RtlUTF8ToUnicodeN_size_query");
        EXPECT_EQ(actualBytes, 20U);

        std::vector<wchar_t> wideOut(16U, L'\0');
        ExpectNtOk(
            NT::InvokeRtlUTF8ToUnicodeN(
                wideOut.data(), static_cast<std::uint32_t>(wideOut.size() * sizeof(wchar_t)),
                &actualBytes, utf8Src, 10U),
            "RtlUTF8ToUnicodeN_fill");
        EXPECT_EQ(actualBytes, 20U);
        EXPECT_EQ(std::wstring_view(wideOut.data(), 10U), L"Hello-CBNT");

        std::uint32_t utf8Bytes = 0U;
        ExpectNtOk(
            NT::InvokeRtlUnicodeToUTF8N(nullptr, 0U, &utf8Bytes, wideOut.data(), 20U),
            "RtlUnicodeToUTF8N_size_query");
        EXPECT_EQ(utf8Bytes, 10U);
        std::vector<char> utf8Out(16U, '\0');
        ExpectNtOk(
            NT::InvokeRtlUnicodeToUTF8N(
                utf8Out.data(), static_cast<std::uint32_t>(utf8Out.size()),
                &utf8Bytes, wideOut.data(), 20U),
            "RtlUnicodeToUTF8N_fill");
        EXPECT_EQ(utf8Bytes, 10U);
        EXPECT_EQ(std::string_view(utf8Out.data(), 10U), "Hello-CBNT");

        // RtlNormalizeString: NormalizationC = 1U
        const wchar_t normSrc[] = L"CBNT";
        std::int32_t normLen = 0;
        ExpectNtOk(NT::InvokeRtlNormalizeString(1U, normSrc, 4, nullptr, &normLen), "RtlNormalizeString_size_query");
        EXPECT_GE(normLen, 4);
        std::vector<wchar_t> normBuf(static_cast<std::size_t>(normLen) + 4U, L'\0');
        std::int32_t normCap = static_cast<std::int32_t>(normBuf.size());
        ExpectNtOk(NT::InvokeRtlNormalizeString(1U, normSrc, 4, normBuf.data(), &normCap), "RtlNormalizeString_fill");
        EXPECT_EQ(normCap, 4);
    }

    // RtlStringFromGUIDEx / RtlConvertSidToUnicodeString / RtlIpv4AddressToStringExW / RtlIpv6AddressToStringExW
    {
        GUID g{ 0x12345678U, 0x9ABCU, 0xDEF0U, { 0x12U, 0x34U, 0x56U, 0x78U, 0x9AU, 0xBCU, 0xDEU, 0xF0U } };
        NT::UnicodeString guidUs{};
        ExpectNtOk(NT::InvokeRtlStringFromGUIDEx(&g, &guidUs, 1U), "RtlStringFromGUIDEx_alloc");
        EXPECT_EQ(guidUs.length, 76U);
        ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&guidUs), "RtlStringFromGUIDEx_free");

        Fix::ScopedSecurityDescriptor sd;
        ASSERT_TRUE(sd.Valid());
        NT::UnicodeString sidUs{};
        ExpectNtOk(NT::InvokeRtlConvertSidToUnicodeString(&sidUs, sd.UserSid(), 1U), "RtlConvertSidToUnicodeString_alloc");
        EXPECT_GT(sidUs.length, 4U);
        ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&sidUs), "RtlConvertSidToUnicodeString_free");

        std::array<std::uint8_t, 4> ip4{ 127U, 0U, 0U, 1U };
        std::array<wchar_t, 32> ip4Str{};
        std::uint32_t ip4Len = static_cast<std::uint32_t>(ip4Str.size());
        ExpectNtOk(
            NT::InvokeRtlIpv4AddressToStringExW(ip4.data(), nullptr, ip4Str.data(), &ip4Len),
            "RtlIpv4AddressToStringExW_loopback");
        EXPECT_STREQ(ip4Str.data(), L"127.0.0.1");

        std::array<std::uint8_t, 16> ip6{};
        ip6[15] = 1U;
        std::array<wchar_t, 64> ip6Str{};
        std::uint32_t ip6Len = static_cast<std::uint32_t>(ip6Str.size());
        ExpectNtOk(
            NT::InvokeRtlIpv6AddressToStringExW(ip6.data(), nullptr, nullptr, ip6Str.data(), &ip6Len),
            "RtlIpv6AddressToStringExW_loopback");
        EXPECT_STREQ(ip6Str.data(), L"::1");
    }

    // Path / SearchPath / Isolation / AppContainer / TokenNamedObjectPath / LoadString
    {
        wchar_t drivePath[] = L"C:\\Windows\\System32\\ntdll.dll";
        ExpectValEq(NT::InvokeRtlDetermineDosPathNameType_U(drivePath), 2ULL /*RtlPathTypeDriveAbsolute*/, "RtlDetermineDosPathNameType_U_drive");

        // RtlNtPathNameToDosPathName: real RTL_UNICODE_STRING_BUFFER on \??\C:\Windows + negative
        struct RtlUstrBuf
        {
            NT::UnicodeString String;
            struct
            {
                std::uint8_t* Buffer;
                NT::SizeT Size;
                std::uint8_t* StaticBuffer;
                NT::SizeT StaticSize;
                NT::SizeT ReservedForAllocatedSize;
                void* ReservedForIMalloc;
            } ByteBuffer;
            std::uint8_t MinimumStaticBufferForTerminalNul[2];
        };
        wchar_t pathStorage[128] = L"\\??\\C:\\Windows";
        RtlUstrBuf pathBuf{};
        pathBuf.String.length = 28U;
        pathBuf.String.maximumLength = sizeof(pathStorage);
        pathBuf.String.buffer = pathStorage;
        pathBuf.ByteBuffer.Buffer = std::bit_cast<std::uint8_t*>(&pathStorage[0]);
        pathBuf.ByteBuffer.Size = sizeof(pathStorage);
        pathBuf.ByteBuffer.StaticBuffer = std::bit_cast<std::uint8_t*>(&pathStorage[0]);
        pathBuf.ByteBuffer.StaticSize = sizeof(pathStorage);
        std::uint32_t disp = 0U;
        ExpectNtOk(NT::InvokeRtlNtPathNameToDosPathName(0U, &pathBuf, &disp, nullptr), "RtlNtPathNameToDosPathName_live");
        ExpectNtErr(NT::InvokeRtlNtPathNameToDosPathName(0U, nullptr, nullptr, nullptr), "RtlNtPathNameToDosPathName_null");
        ExpectNtErr(NT::InvokeRtlNtPathNameToDosPathName(0xFFFFFFFFU, &pathBuf, &disp, nullptr), "RtlNtPathNameToDosPathName_bad_flags");

        // RtlDosSearchPath_Ustr & RtlDosApplyFileIsolationRedirection_Ustr: negative parameter boundaries
        NT::UnicodeString emptyUs{};
        std::array<std::uint8_t, 64> scratch{};
        ExpectNtErr(
            NT::InvokeRtlDosSearchPath_Ustr(nullptr, &emptyUs, &emptyUs, nullptr, scratch.data(), nullptr, nullptr, nullptr, nullptr),
            "RtlDosSearchPath_Ustr_null_flags");
        ExpectNtErr(
            NT::InvokeRtlDosSearchPath_Ustr(
                std::bit_cast<NT::ObjectAttributes*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)),
                &emptyUs, &emptyUs, nullptr, scratch.data(), nullptr, nullptr, nullptr, nullptr),
            "RtlDosSearchPath_Ustr_bad_flags");

        ExpectNtErr(
            NT::InvokeRtlDosApplyFileIsolationRedirection_Ustr(
                nullptr, &emptyUs, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
            "RtlDosApplyFileIsolationRedirection_Ustr_null");
        ExpectNtErr(
            NT::InvokeRtlDosApplyFileIsolationRedirection_Ustr(
                std::bit_cast<const void*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)),
                &emptyUs, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr),
            "RtlDosApplyFileIsolationRedirection_Ustr_bad_flags");

        // RtlGetAppContainerNamedObjectPath & RtlGetTokenNamedObjectPath & RtlLoadString
        Fix::ScopedProcessToken procTok(TOKEN_QUERY);
        ASSERT_TRUE(procTok.Valid());
        NT::UnicodeString acPath{};
        ExpectNtOk(
            NT::InvokeRtlGetAppContainerNamedObjectPath(nullptr, nullptr, nullptr, &acPath),
            "RtlGetAppContainerNamedObjectPath_current_proc");
        if (acPath.buffer != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&acPath), "RtlGetAppContainerNamedObjectPath_free");
        }
        ExpectNtErr(
            NT::InvokeRtlGetAppContainerNamedObjectPath(nullptr, nullptr, nullptr, nullptr),
            "RtlGetAppContainerNamedObjectPath_null_out");
        ExpectNtErr(
            NT::InvokeRtlGetAppContainerNamedObjectPath(BogusNtHandle(), nullptr, nullptr, &acPath),
            "RtlGetAppContainerNamedObjectPath_bad_token");

        NT::UnicodeString tokPath{};
        ExpectVoidOk(NT::InvokeRtlGetTokenNamedObjectPath(procTok.Get(), nullptr, &tokPath), "RtlGetTokenNamedObjectPath_live");
        if (tokPath.buffer != nullptr)
        {
            ExpectVoidOk(NT::InvokeRtlFreeUnicodeString(&tokPath), "RtlGetTokenNamedObjectPath_free");
        }
        NT::UnicodeString tokBad{};
        ExpectVoidOk(NT::InvokeRtlGetTokenNamedObjectPath(BogusNtHandle(), nullptr, &tokBad), "RtlGetTokenNamedObjectPath_bad_handle");

        ExpectNtErr(NT::InvokeRtlLoadString(nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr), "RtlLoadString_null");
    }
}

// ============================================================================
// 3. Locale, NLS, CodePage, MUI, Rtlp* MUI Helpers, and Bitmaps
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, LocaleNlsCodePageMuiAndBitmaps)
{
    // RtlGetLocaleFileMappingAddress: real positive + null negative
    {
        void* mapBase = nullptr;
        NT::LocaleId defLcid = 0U;
        LARGE_INTEGER casingSz{};
        ExpectNtOk(
            NT::InvokeRtlGetLocaleFileMappingAddress(&mapBase, &defLcid, &casingSz),
            "RtlGetLocaleFileMappingAddress_live");
        EXPECT_NE(mapBase, nullptr);
        EXPECT_NE(defLcid, 0U);
        ExpectNtErr(
            NT::InvokeRtlGetLocaleFileMappingAddress(nullptr, nullptr, nullptr),
            "RtlGetLocaleFileMappingAddress_null_out");
    }

    // RtlInitNlsTables / RtlUnicodeToCustomCPN / RtlUpcaseUnicodeToCustomCPN / RtlConvertLCIDToString
    {
        ExpectVoidOk(NT::InvokeRtlInitNlsTables(nullptr, nullptr, nullptr, nullptr), "RtlInitNlsTables_null_safe");

        alignas(16) std::array<std::uint16_t, 64> cpTbl{};
        ExpectVoidOk(NT::InvokeRtlInitCodePageTable(nullptr, cpTbl.data()), "CustomCP_init_utf8_table");
        EXPECT_EQ(cpTbl[0], 65001U);

        wchar_t srcW[] = L"abc";
        std::array<char, 16> dstA{};
        std::uint32_t outBytes = 0U;
        ExpectNtOk(
            NT::InvokeRtlUnicodeToCustomCPN(
                cpTbl.data(), dstA.data(), static_cast<NT::ULongPtr>(dstA.size()),
                &outBytes, std::bit_cast<const std::uint32_t*>(&srcW[0]), 6U),
            "RtlUnicodeToCustomCPN_utf8");
        EXPECT_EQ(outBytes, 3U);
        ExpectNtOk(
            NT::InvokeRtlUnicodeToCustomCPN(
                cpTbl.data(), dstA.data(), 0U, &outBytes, std::bit_cast<const std::uint32_t*>(&srcW[0]), 0U),
            "RtlUnicodeToCustomCPN_zero_src");

        std::uint32_t upBytes = 0U;
        ExpectNtOk(
            NT::InvokeRtlUpcaseUnicodeToCustomCPN(
                cpTbl.data(), 0U, 0U, &upBytes, std::bit_cast<NT::ULongPtr>(&srcW[0]), 0U),
            "RtlUpcaseUnicodeToCustomCPN_zero_len");
        ExpectNtOk(
            NT::InvokeRtlUpcaseUnicodeToCustomCPN(
                cpTbl.data(), 0U, 0U, &upBytes, 0U, 0U),
            "RtlUpcaseUnicodeToCustomCPN_empty");

        // RtlConvertLCIDToString: LCID 0x0409 (en-US) -> base 16 -> "00000409" (or small buf STATUS_BUFFER_OVERFLOW)
        std::array<wchar_t, 32> lcidBuf{};
        ExpectNtOk(
            NT::InvokeRtlConvertLCIDToString(
                0x0409U, 16U,
                std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(8U)),
                lcidBuf.data(),
                std::bit_cast<wchar_t*>(static_cast<std::uintptr_t>(lcidBuf.size()))),
            "RtlConvertLCIDToString_en_us_hex");
        ExpectNtErr(
            NT::InvokeRtlConvertLCIDToString(0x0409U, 16U, nullptr, lcidBuf.data(), nullptr),
            "RtlConvertLCIDToString_zero_cap");
    }

    // Preferred UI Languages & MUI Path & Language Info
    {
        constexpr std::uint32_t kMuiLanguageName = 0x00000008U;
        constexpr std::uint32_t kMuiLanguageId = 0x00000004U;

        // RtlGetProcessPreferredUILanguages: size query (0U) + vector fill + invalid flags
        std::uint32_t numLangs = 0U;
        std::uint32_t bufChars = 0U;
        ExpectNtOk(
            NT::InvokeRtlGetProcessPreferredUILanguages(kMuiLanguageName, &numLangs, nullptr, &bufChars),
            "RtlGetProcessPreferredUILanguages_size_query");
        std::vector<wchar_t> langBuf(static_cast<std::size_t>(bufChars) + 16U, L'\0');
        std::uint32_t capChars = static_cast<std::uint32_t>(langBuf.size());
        ExpectNtOk(
            NT::InvokeRtlGetProcessPreferredUILanguages(
                kMuiLanguageName, &numLangs, std::bit_cast<std::uint32_t*>(langBuf.data()), &capChars),
            "RtlGetProcessPreferredUILanguages_fill");
        ExpectNtErr(
            NT::InvokeRtlGetProcessPreferredUILanguages(0xFFFFFFFFU, &numLangs, nullptr, &bufChars),
            "RtlGetProcessPreferredUILanguages_bad_flags");

        // RtlGetSystemPreferredUILanguages: size query + vector fill + invalid flags
        numLangs = 0U;
        bufChars = 0U;
        ExpectNtOk(
            NT::InvokeRtlGetSystemPreferredUILanguages(kMuiLanguageName, nullptr, &numLangs, nullptr, &bufChars),
            "RtlGetSystemPreferredUILanguages_size_query");
        EXPECT_GT(bufChars, 0U);
        std::vector<wchar_t> sysLangBuf(static_cast<std::size_t>(bufChars) + 16U, L'\0');
        capChars = static_cast<std::uint32_t>(sysLangBuf.size());
        ExpectNtOk(
            NT::InvokeRtlGetSystemPreferredUILanguages(
                kMuiLanguageName, nullptr, &numLangs, std::bit_cast<std::uint32_t*>(sysLangBuf.data()), &capChars),
            "RtlGetSystemPreferredUILanguages_fill");
        ExpectNtErr(
            NT::InvokeRtlGetSystemPreferredUILanguages(0xFFFFFFFFU, nullptr, &numLangs, nullptr, &bufChars),
            "RtlGetSystemPreferredUILanguages_bad_flags");

        // RtlGetThreadPreferredUILanguages: size query + vector fill + invalid flags
        numLangs = 0U;
        bufChars = 0U;
        ExpectNtOk(
            NT::InvokeRtlGetThreadPreferredUILanguages(
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(kMuiLanguageName)),
                &numLangs, nullptr, &bufChars),
            "RtlGetThreadPreferredUILanguages_size_query");
        std::vector<wchar_t> thrLangBuf(static_cast<std::size_t>(bufChars) + 16U, L'\0');
        capChars = static_cast<std::uint32_t>(thrLangBuf.size());
        ExpectNtOk(
            NT::InvokeRtlGetThreadPreferredUILanguages(
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(kMuiLanguageName)),
                &numLangs, std::bit_cast<std::uint32_t*>(thrLangBuf.data()), &capChars),
            "RtlGetThreadPreferredUILanguages_fill");
        ExpectNtErr(
            NT::InvokeRtlGetThreadPreferredUILanguages(
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)),
                &numLangs, nullptr, &bufChars),
            "RtlGetThreadPreferredUILanguages_bad_flags");

        // RtlGetUserPreferredUILanguages: size query + vector fill + invalid flags
        numLangs = 0U;
        bufChars = 0U;
        ExpectNtOk(
            NT::InvokeRtlGetUserPreferredUILanguages(kMuiLanguageName, nullptr, &numLangs, nullptr, &bufChars),
            "RtlGetUserPreferredUILanguages_size_query");
        std::vector<wchar_t> usrLangBuf(static_cast<std::size_t>(bufChars) + 16U, L'\0');
        capChars = static_cast<std::uint32_t>(usrLangBuf.size());
        ExpectNtOk(
            NT::InvokeRtlGetUserPreferredUILanguages(
                kMuiLanguageName, nullptr, &numLangs, std::bit_cast<std::uint32_t*>(usrLangBuf.data()), &capChars),
            "RtlGetUserPreferredUILanguages_fill");
        ExpectNtErr(
            NT::InvokeRtlGetUserPreferredUILanguages(0xFFFFFFFFU, nullptr, &numLangs, nullptr, &bufChars),
            "RtlGetUserPreferredUILanguages_bad_flags");

        // RtlGetThreadLangIdByIndex / RtlGetUILanguageInfo / RtlGetFileMUIPath
        std::uint16_t langIdOut = 0U;
        ExpectNtErr(NT::InvokeRtlGetThreadLangIdByIndex(0U, 0U, &langIdOut, nullptr), "RtlGetThreadLangIdByIndex_null_out");
        ExpectNtErr(NT::InvokeRtlGetThreadLangIdByIndex(0xFFFFU, 1U, &langIdOut, &numLangs), "RtlGetThreadLangIdByIndex_oob");

        std::array<wchar_t, 7> enUs{ L'e', L'n', L'-', L'U', L'S', L'\0', L'\0' };
        std::uint32_t attrs = 0U;
        std::uint32_t fbLen = 0U;
        ExpectNtOk(
            NT::InvokeRtlGetUILanguageInfo(kMuiLanguageName, enUs.data(), nullptr, &fbLen, &attrs),
            "RtlGetUILanguageInfo_en_us_size");
        ExpectNtErr(
            NT::InvokeRtlGetUILanguageInfo(kMuiLanguageId, nullptr, nullptr, nullptr, nullptr),
            "RtlGetUILanguageInfo_null_lang");

        std::uint32_t langLen = 0U;
        std::uint32_t pathLen = 0U;
        std::uint64_t enumCtx = 0ULL;
        ExpectNtErr(
            NT::InvokeRtlGetFileMUIPath(nullptr, nullptr, nullptr, &langLen, nullptr, &pathLen, &enumCtx),
            "RtlGetFileMUIPath_null_path");
        ExpectNtErr(
            NT::InvokeRtlGetFileMUIPath(
                std::bit_cast<const wchar_t*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)),
                L"C:\\Windows\\System32\\ntdll.dll", nullptr, &langLen, nullptr, &pathLen, &enumCtx),
            "RtlGetFileMUIPath_bad_flags");
    }

    // All 18 d1 Rtlp* MUI / Locale / BufferSize helpers (proven safe patterns)
    {
        std::uint16_t sysLang = 0U;
        ExpectNtOk(NT::InvokeRtlpGetSystemDefaultUILanguage(&sysLang, nullptr), "RtlpGetSystemDefaultUILanguage_live");
        EXPECT_NE(sysLang, 0U);

        std::array<wchar_t, 64> muiBuf{};
        std::uint32_t muiZeroChars = 0U;
        ExpectNtErr(NT::InvokeRtlpGetUserOrMachineUILanguage4NLS(nullptr, muiBuf.data(), &muiZeroChars), "RtlpGetUserOrMachineUILanguage4NLS_zero_len");
        std::uint32_t muiBufChars = static_cast<std::uint32_t>(muiBuf.size());
        ExpectNtOk(NT::InvokeRtlpGetUserOrMachineUILanguage4NLS(nullptr, muiBuf.data(), &muiBufChars), "RtlpGetUserOrMachineUILanguage4NLS_live");
        EXPECT_GT(muiBufChars, 0U);

        ExpectNtErr(NT::InvokeRtlpApplyLengthFunction(0U, 0U, nullptr, 0U), "RtlpApplyLengthFunction_null");
        ExpectNtErr(NT::InvokeRtlpEnsureBufferSize(0U, nullptr, 0U), "RtlpEnsureBufferSize_null");
        ExpectNtErr(NT::InvokeRtlpConvertCultureNamesToLCIDs(nullptr, nullptr), "RtlpConvertCultureNamesToLCIDs_null");
        ExpectNtErr(NT::InvokeRtlpConvertLCIDsToCultureNames(nullptr, nullptr), "RtlpConvertLCIDsToCultureNames_null");
        ExpectNtErr(NT::InvokeRtlpGetLCIDFromLangInfoNode(nullptr, nullptr, nullptr), "RtlpGetLCIDFromLangInfoNode_null");
        ExpectNtErr(NT::InvokeRtlpGetNameFromLangInfoNode(nullptr, nullptr, nullptr), "RtlpGetNameFromLangInfoNode_null");
        ExpectNtErr(NT::InvokeRtlpIsQualifiedLanguage(nullptr, nullptr, 0U), "RtlpIsQualifiedLanguage_null");
        ExpectNtErr(NT::InvokeRtlpLoadMachineUIByPolicy(0U, nullptr, nullptr), "RtlpLoadMachineUIByPolicy_null");
        ExpectNtErr(NT::InvokeRtlpLoadUserUIByPolicy(0U, nullptr, nullptr), "RtlpLoadUserUIByPolicy_null");
        ExpectNtErr(NT::InvokeRtlpInitializeLangRegistryInfo(nullptr), "RtlpInitializeLangRegistryInfo_null");
        ExpectNtErr(NT::InvokeRtlpMuiFreeLangRegistryInfo(nullptr), "RtlpMuiFreeLangRegistryInfo_null");
        ExpectNtErr(NT::InvokeRtlpMuiRegLoadRegistryInfo(nullptr, 0U), "RtlpMuiRegLoadRegistryInfo_null");
        ExpectNtErr(NT::InvokeRtlpMuiRegFreeRegistryInfo(nullptr, 0U), "RtlpMuiRegFreeRegistryInfo_null");
        ExpectNtErr(NT::InvokeRtlpRefreshCachedUILanguage(nullptr, 0U), "RtlpRefreshCachedUILanguage_null");

        ExpectNtErr(RestrictedCallGuard().End(NT::InvokeRtlpSetInstallLanguage(0U, L"en-US")), "RtlpSetInstallLanguage_restricted");
        NT::NtHandle uiH1 = nullptr;
        NT::NtHandle uiH2 = nullptr;
        ExpectNtErr(RestrictedCallGuard().End(NT::InvokeRtlpSetPreferredUILanguages(nullptr, &uiH1, &uiH2)), "RtlpSetPreferredUILanguages_restricted");
    }

    // Bitmaps & Bit-Search: RtlSetBits, RtlClearBits, RtlFindClearBitsAndSet, RtlFindClearRuns,
    // RtlFindNextForwardRunClear, RtlFindLastBackwardRunClear, RtlNumberOfClearBitsInRange,
    // RtlFindClearBitsEx (x64-only), RtlFindLeastSignificantBit, RtlFindMostSignificantBit
    {
        std::array<std::uint32_t, 2> bmStorage{ 0U, 0U };
        NT::RtlBitmap bm{};
        ExpectVoidOk(NT::InvokeRtlInitializeBitMap(&bm, bmStorage.data(), 64U), "Bitmap_init");

        // RtlSetBits & RtlClearBits (non-owned ambiguous void Rtl*)
        ExpectVoidOk(NT::InvokeRtlSetBits(&bm, 4U, 8U), "RtlSetBits_range_4_12");
        EXPECT_EQ(bmStorage[0], 0x00000FF0U);
        ExpectVoidOk(NT::InvokeRtlClearBits(&bm, 4U, 4U), "RtlClearBits_range_4_8");
        EXPECT_EQ(bmStorage[0], 0x00000F00U);

        // RtlNumberOfClearBitsInRange: bits [0..16) have bits [8..12) set -> 12 clear bits
        ExpectValEq(NT::InvokeRtlNumberOfClearBitsInRange(&bm, 0U, 16U), 12ULL, "RtlNumberOfClearBitsInRange_partial");
        ExpectValEq(NT::InvokeRtlNumberOfClearBitsInRange(&bm, 8U, 4U), 0ULL, "RtlNumberOfClearBitsInRange_allset");

        // RtlFindClearRuns: 2 clear runs ([0..8) and [12..64))
        std::array<std::uint32_t, 8> runArr{};
        ExpectValEq(NT::InvokeRtlFindClearRuns(&bm, std::bit_cast<NT::ULongPtr>(runArr.data()), 4U, 0U), 2ULL, "RtlFindClearRuns_two_runs");
        ExpectValEq(NT::InvokeRtlFindClearRuns(&bm, std::bit_cast<NT::ULongPtr>(runArr.data()), 1U, 1U), 1ULL, "RtlFindClearRuns_longest");

        // RtlFindNextForwardRunClear & RtlFindLastBackwardRunClear
        std::uint32_t startIdx = 0U;
        ExpectValEq(NT::InvokeRtlFindNextForwardRunClear(&bm, 0U, &startIdx), 8ULL, "RtlFindNextForwardRunClear_first");
        EXPECT_EQ(startIdx, 0U);
        ExpectValEq(NT::InvokeRtlFindNextForwardRunClear(&bm, 8U, &startIdx), 52ULL, "RtlFindNextForwardRunClear_second");
        EXPECT_EQ(startIdx, 12U);

        std::uint32_t backStart = 0U;
        ExpectValEq(NT::InvokeRtlFindLastBackwardRunClear(&bm, 63U, &backStart), 52ULL, "RtlFindLastBackwardRunClear_tail");
        EXPECT_EQ(backStart, 12U);
        ExpectValEq(NT::InvokeRtlFindLastBackwardRunClear(&bm, 11U, &backStart), 8ULL, "RtlFindLastBackwardRunClear_head");
        EXPECT_EQ(backStart, 0U);

        // RtlFindClearBitsAndSet: finds 4 clear bits at index 0 and sets them
        ExpectValEq(NT::InvokeRtlFindClearBitsAndSet(&bm, 4U, 0U), 0ULL, "RtlFindClearBitsAndSet_first4");
        EXPECT_EQ(bmStorage[0] & 0xFU, 0xFU);

        // RtlFindClearBitsEx (x64-only export; ExportNotFound allowed on Win32)
        struct RtlBitmapEx
        {
            std::uint64_t SizeOfBitMap;
            std::uint64_t* Buffer;
        };
        std::array<std::uint64_t, 2> bmExBuf{ 0x00000000000000FFULL, 0ULL };
        RtlBitmapEx bmEx{ 128ULL, bmExBuf.data() };
        const auto rEx1 = NT::InvokeRtlFindClearBitsEx(&bmEx, 8U, 0U);
        if (rEx1.has_value())
        {
            EXPECT_EQ(*rEx1, 8U);
        }
        else
        {
            EXPECT_EQ(rEx1.error().code, NT::NativeErrorCode::ExportNotFound);
        }
        const auto rEx2 = NT::InvokeRtlFindClearBitsEx(&bmEx, 256U, 0U);
        if (rEx2.has_value())
        {
            EXPECT_EQ(*rEx2, 0xFFFFFFFFU);
        }
        else
        {
            EXPECT_EQ(rEx2.error().code, NT::NativeErrorCode::ExportNotFound);
        }

        // RtlFindLeastSignificantBit & RtlFindMostSignificantBit
        ExpectValEq(NT::InvokeRtlFindLeastSignificantBit(0x0000000000010080ULL), 7ULL, "RtlFindLeastSignificantBit_bit7");
        ExpectValEq(NT::InvokeRtlFindMostSignificantBit(0x0000000000010080ULL), 16ULL, "RtlFindMostSignificantBit_bit16");
    }
}

// ============================================================================
// 1. Memory and ANSI String CRT Exports
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, MemoryAndAnsiStringCrt)
{
    // _memccpy, _memicmp, memchr, memcmp, memcpy, memcpy_s, memset
    {
        const char src[] = "Alpha:Beta";
        std::array<char, 16> dst{};
        const auto rCpy = NT::Invoke_memccpy(dst.data(), src, ':', dst.size());
        ASSERT_TRUE(rCpy.has_value());
        EXPECT_NE(*rCpy, nullptr);
        EXPECT_EQ(std::memcmp(dst.data(), "Alpha:", 6U), 0);

        ExpectValEq(NT::Invoke_memicmp("CbNtTest", "cbnttest", 8U), 0ULL, "_memicmp_equal_ci");
        ExpectPtrNonNull(NT::Invokememchr(src, ':', 10U), "memchr_found");
        ExpectPtrNull(NT::Invokememchr(src, 'Z', 10U), "memchr_absent");
        ExpectValEq(NT::Invokememcmp("ABCD", "ABCD", 4U), 0ULL, "memcmp_equal");

        std::array<char, 16> mBuf{};
        ExpectPtrNonNull(NT::Invokememset(mBuf.data(), 'X', 8U), "memset_fill");
        EXPECT_EQ(mBuf[0], 'X');
        EXPECT_EQ(mBuf[7], 'X');
        ExpectPtrNonNull(NT::Invokememcpy(mBuf.data(), "1234", 4U), "memcpy_live");
        EXPECT_EQ(std::memcmp(mBuf.data(), "1234XXXX", 8U), 0);

        ExpectValEq(NT::Invokememcpy_s(mBuf.data(), mBuf.size(), "5678", 4U), 0ULL, "memcpy_s_ok");
        EXPECT_EQ(std::memcmp(mBuf.data(), "5678XXXX", 8U), 0);
        ExpectValEq(NT::Invokememcpy_s(mBuf.data(), 2U, "5678", 4U), 34ULL /*ERANGE*/, "memcpy_s_erange");
    }

    // ANSI comparison, search, length, span, case conversion, and secure *_s
    {
        ExpectValEq(NT::Invoke_strcmpi("Hello", "HELLO"), 0ULL, "_strcmpi_equal");
        ExpectValEq(NT::Invoke_stricmp("World", "world"), 0ULL, "_stricmp_equal");
        ExpectValEq(NT::Invoke_strnicmp("PrefixOne", "PREFIXTwo", 6U), 0ULL, "_strnicmp_prefix");
        ExpectValEq(NT::Invokestrcmp("CbNt", "CbNt"), 0ULL, "strcmp_equal");
        ExpectValEq(NT::Invokestrncmp("CbNtOne", "CbNtTwo", 4U), 0ULL, "strncmp_prefix");

        char sCase[] = "MiXeD123";
        ExpectValEq(NT::Invoke_strlwr_s(sCase, sizeof(sCase)), 0ULL, "_strlwr_s_ok");
        EXPECT_STREQ(sCase, "mixed123");
        ExpectValEq(NT::Invoke_strlwr_s(nullptr, 0U), 22ULL /*EINVAL*/, "_strlwr_s_null");

        ExpectPtrNonNull(NT::Invoke_strupr(sCase), "_strupr_live");
        EXPECT_STREQ(sCase, "MIXED123");
        char sUp2[] = "lower";
        ExpectValEq(NT::Invoke_strupr_s(sUp2, sizeof(sUp2)), 0ULL, "_strupr_s_ok");
        EXPECT_STREQ(sUp2, "LOWER");
        ExpectValEq(NT::Invoke_strupr_s(nullptr, 0U), 22ULL, "_strupr_s_null");

        char sSet[] = "abcdef";
        ExpectValEq(NT::Invoke_strnset_s(sSet, sizeof(sSet), 'z', 3U), 0ULL, "_strnset_s_ok");
        EXPECT_STREQ(sSet, "zzzdef");
        ExpectValEq(NT::Invoke_strset_s(sSet, sizeof(sSet), 'q'), 0ULL, "_strset_s_ok");
        EXPECT_STREQ(sSet, "qqqqqq");

        std::array<char, 32> catBuf{};
        ExpectValEq(NT::Invokestrcpy_s(catBuf.data(), catBuf.size(), "Base"), 0ULL, "strcpy_s_ok");
        ExpectValEq(NT::Invokestrcat_s(catBuf.data(), catBuf.size(), "_Tail"), 0ULL, "strcat_s_ok");
        EXPECT_STREQ(catBuf.data(), "Base_Tail");
        ExpectValEq(NT::Invokestrcpy_s(nullptr, 0U, "x"), 22ULL, "strcpy_s_null");
        ExpectValEq(NT::Invokestrcat_s(nullptr, 0U, "x"), 22ULL, "strcat_s_null");

        std::array<char, 32> nBuf{};
        ExpectPtrNonNull(NT::Invokestrncpy(nBuf.data(), "HelloWorld", 5U), "strncpy_live");
        nBuf[5] = '\0';
        ExpectPtrNonNull(NT::Invokestrncat(nBuf.data(), "_More", 5U), "strncat_live");
        EXPECT_STREQ(nBuf.data(), "Hello_More");

        std::array<char, 32> nsBuf{};
        ExpectValEq(NT::Invokestrncpy_s(nsBuf.data(), nsBuf.size(), "AlphaBeta", 5U), 0ULL, "strncpy_s_ok");
        ExpectValEq(NT::Invokestrncat_s(nsBuf.data(), nsBuf.size(), "12345", 3U), 0ULL, "strncat_s_ok");
        EXPECT_STREQ(nsBuf.data(), "Alpha123");

        char scanBuf[] = "abc123def";
        ExpectValEq(NT::Invokestrlen(scanBuf), 9ULL, "strlen_live");
        ExpectValEq(NT::Invokestrnlen(scanBuf, 5U), 5ULL, "strnlen_bounded");
        ExpectPtrNonNull(NT::Invokestrchr(scanBuf, '1'), "strchr_found");
        ExpectPtrNonNull(NT::Invokestrrchr(scanBuf, 'd'), "strrchr_found");
        ExpectValEq(NT::Invokestrspn(scanBuf, "abc"), 3ULL, "strspn_prefix");
        ExpectValEq(NT::Invokestrcspn(scanBuf, "0123456789"), 3ULL, "strcspn_digits");
        ExpectPtrNonNull(NT::Invokestrpbrk(scanBuf, "23"), "strpbrk_found");

        char tokBuf[] = "one,two,three";
        char* tokCtx = nullptr;
        const auto t1 = NT::Invokestrtok_s(tokBuf, ",", &tokCtx);
        ASSERT_TRUE(t1.has_value() && *t1 != nullptr);
        EXPECT_STREQ(*t1, "one");
        const auto t2 = NT::Invokestrtok_s(nullptr, ",", &tokCtx);
        ASSERT_TRUE(t2.has_value() && *t2 != nullptr);
        EXPECT_STREQ(*t2, "two");
    }
}

// ============================================================================
// 2. Wide String, Character Classification, and Numeric Conversion CRT Exports
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, WideStringCharClassAndNumericCrt)
{
    // Wide strings & secure wide *_s
    {
        wchar_t wCase[] = L"MiXeD";
        ExpectPtrNonNull(NT::Invoke_wcslwr(wCase), "_wcslwr_live");
        EXPECT_STREQ(wCase, L"mixed");
        ExpectValEq(NT::Invoke_wcsupr_s(wCase, 6U), 0ULL, "_wcsupr_s_ok");
        EXPECT_STREQ(wCase, L"MIXED");
        ExpectValEq(NT::Invoke_wcslwr_s(wCase, 6U), 0ULL, "_wcslwr_s_ok");
        EXPECT_STREQ(wCase, L"mixed");
        ExpectValEq(NT::Invoke_wcsnicmp(L"CbNtOne", L"CBNTTwo", 4U), 0ULL, "_wcsnicmp_prefix");

        wchar_t wSet[] = L"abcdef";
        ExpectValEq(NT::Invoke_wcsnset_s(wSet, 7U, L'x', 2U), 0ULL, "_wcsnset_s_ok");
        EXPECT_STREQ(wSet, L"xxcdef");
        ExpectValEq(NT::Invoke_wcsset_s(wSet, 7U, L'y'), 0ULL, "_wcsset_s_ok");
        EXPECT_STREQ(wSet, L"yyyyyy");

        std::array<wchar_t, 32> wBuf{};
        ExpectValEq(NT::Invokewcscpy_s(wBuf.data(), wBuf.size(), L"Wide"), 0ULL, "wcscpy_s_ok");
        ExpectValEq(NT::Invokewcscat_s(wBuf.data(), wBuf.size(), L"_Str"), 0ULL, "wcscat_s_ok");
        EXPECT_STREQ(wBuf.data(), L"Wide_Str");
        ExpectValEq(NT::Invokewcscmp(wBuf.data(), L"Wide_Str"), 0ULL, "wcscmp_equal");
        ExpectValEq(NT::Invokewcsncmp(wBuf.data(), L"Wide_Other", 5U), 0ULL, "wcsncmp_prefix");

        std::array<wchar_t, 32> wnBuf{};
        ExpectPtrNonNull(NT::Invokewcsncpy(wnBuf.data(), L"AlphaBeta", 5U), "wcsncpy_live");
        wnBuf[5] = L'\0';
        EXPECT_STREQ(wnBuf.data(), L"Alpha");

        std::array<wchar_t, 32> wnsBuf{};
        ExpectValEq(NT::Invokewcsncpy_s(wnsBuf.data(), wnsBuf.size(), L"GammaDelta", 5U), 0ULL, "wcsncpy_s_ok");
        ExpectValEq(NT::Invokewcsncat_s(wnsBuf.data(), wnsBuf.size(), L"9876", 2U), 0ULL, "wcsncat_s_ok");
        EXPECT_STREQ(wnsBuf.data(), L"Gamma98");

        wchar_t wScan[] = L"abc456xyz";
        wchar_t wCtrlLetters[] = L"abc";
        wchar_t wCtrlDigits[] = L"0123456789";
        ExpectValEq(NT::Invokewcslen(wScan), 9ULL, "wcslen_live");
        ExpectValEq(NT::Invokewcsnlen(wScan, 4U), 4ULL, "wcsnlen_bounded");
        ExpectPtrNonNull(NT::Invokewcschr(wScan, L'4'), "wcschr_found");
        ExpectPtrNonNull(NT::Invokewcsrchr(wScan, L'y'), "wcsrchr_found");
        ExpectValEq(NT::Invokewcsspn(wScan, wCtrlLetters), 3ULL, "wcsspn_prefix");
        ExpectValEq(NT::Invokewcscspn(wScan, wCtrlDigits), 3ULL, "wcscspn_digits");
        ExpectPtrNonNull(NT::Invokewcspbrk(wScan, wCtrlDigits), "wcspbrk_found");

        wchar_t wTokBuf[] = L"red;blue";
        wchar_t wDelim[] = L";";
        wchar_t* wTokCtx = nullptr;
        const auto wt1 = NT::Invokewcstok_s(wTokBuf, wDelim, &wTokCtx);
        ASSERT_TRUE(wt1.has_value() && *wt1 != nullptr);
        EXPECT_STREQ(*wt1, L"red");

        std::array<char, 16> mbOut{};
        ExpectValEq(NT::Invokewcstombs(mbOut.data(), L"CBNT", mbOut.size()), 4ULL, "wcstombs_live");
        EXPECT_STREQ(mbOut.data(), "CBNT");
    }

    // Numeric conversions & abs/labs
    {
        ExpectValEq(NT::Invokeabs(-42), 42ULL, "abs_neg42");
        ExpectValEq(NT::Invokelabs(-99), 99ULL, "labs_neg99");
        ExpectValEq(NT::Invokeatoi("12345"), 12345ULL, "atoi_live");
        ExpectValEq(NT::Invokeatol("67890"), 67890ULL, "atol_live");

        char* aEnd = nullptr;
        ExpectValEq(NT::Invokestrtol("0x2A", &aEnd, 16), 42ULL, "strtol_hex");
        ExpectValEq(NT::Invokestrtoul("255", &aEnd, 10), 255ULL, "strtoul_dec");

        wchar_t* wEnd = nullptr;
        ExpectValEq(NT::Invokewcstol(L"123", &wEnd, 10), 123ULL, "wcstol_dec");
        ExpectValEq(NT::Invokewcstoul(L"FF", &wEnd, 16), 255ULL, "wcstoul_hex");
        ExpectValEq(NT::Invoke_wcstoi64(L"10000000000", &wEnd, 10), 10000000000ULL, "_wcstoi64_live");
        ExpectValEq(NT::Invoke_wcstoui64(L"20000000000", &wEnd, 10), 20000000000ULL, "_wcstoui64_live");
    }

    // Character classification & case transforms (ANSI + wide)
    {
        ExpectBoolTrue(NT::Invokeisalnum('A'), "isalnum_A");
        ExpectBoolTrue(NT::Invokeisalpha('z'), "isalpha_z");
        ExpectBoolTrue(NT::Invokeiscntrl('\n'), "iscntrl_nl");
        ExpectBoolTrue(NT::Invokeisdigit('7'), "isdigit_7");
        ExpectBoolTrue(NT::Invokeisgraph('#'), "isgraph_hash");
        ExpectBoolTrue(NT::Invokeislower('m'), "islower_m");
        ExpectBoolTrue(NT::Invokeisprint(' '), "isprint_space");
        ExpectBoolTrue(NT::Invokeispunct('!'), "ispunct_bang");
        ExpectBoolTrue(NT::Invokeisspace('\t'), "isspace_tab");
        ExpectBoolTrue(NT::Invokeisupper('Q'), "isupper_Q");
        ExpectBoolTrue(NT::Invokeisxdigit('F'), "isxdigit_F");

        ExpectBoolTrue(NT::Invokeiswalnum(static_cast<std::uint16_t>(L'9')), "iswalnum_9");
        ExpectBoolTrue(NT::Invokeiswalpha(static_cast<std::uint16_t>(L'B')), "iswalpha_B");
        ExpectBoolTrue(NT::Invokeiswascii(static_cast<std::uint16_t>(L'A')), "iswascii_A");
        ExpectBoolTrue(NT::Invokeiswctype(static_cast<std::uint16_t>(L'5'), static_cast<std::uint16_t>(_DIGIT)), "iswctype_digit");
        ExpectBoolTrue(NT::Invokeiswdigit(static_cast<std::uint16_t>(L'4')), "iswdigit_4");
        ExpectBoolTrue(NT::Invokeiswgraph(static_cast<std::uint16_t>(L'@')), "iswgraph_at");
        ExpectBoolTrue(NT::Invokeiswlower(static_cast<std::uint16_t>(L'k')), "iswlower_k");
        ExpectBoolTrue(NT::Invokeiswprint(static_cast<std::uint16_t>(L' ')), "iswprint_space");
        ExpectBoolTrue(NT::Invokeiswspace(static_cast<std::uint16_t>(L'\r')), "iswspace_cr");
        ExpectBoolTrue(NT::Invokeiswxdigit(static_cast<std::uint16_t>(L'a')), "iswxdigit_a");

        ExpectValEq(NT::Invoketolower('G'), static_cast<std::uint64_t>('g'), "tolower_G");
        ExpectValEq(NT::Invoketoupper('g'), static_cast<std::uint64_t>('G'), "toupper_g");
        ExpectValEq(NT::Invoketowlower(static_cast<std::uint16_t>(L'M')), static_cast<std::uint64_t>(L'm'), "towlower_M");
        ExpectValEq(NT::Invoketowupper(static_cast<std::uint16_t>(L'm')), static_cast<std::uint64_t>(L'M'), "towupper_m");

        // Negative false checks for character classification
        ExpectBoolFalse(NT::Invokeisdigit('A'), "isdigit_A_false");
        ExpectBoolFalse(NT::Invokeiswascii(static_cast<std::uint16_t>(0x0100U)), "iswascii_nonascii_false");

        // Underscore CRT char predicates & ASCII masking (__isascii, __iscsym, __iscsymf, __toascii)
        ExpectValEq(NT::Invoke_isascii('A'), 1ULL, "__isascii[A]");
        ExpectValEq(NT::Invoke_isascii(0x7F), 1ULL, "__isascii[0x7F]");
        ExpectValEq(NT::Invoke_isascii(0x80), 0ULL, "__isascii[0x80_neg]");
        ExpectValEq(NT::Invoke_isascii(-1), 0ULL, "__isascii[eof_neg]");

        ExpectValEq(NT::Invoke_iscsym('_'), 1ULL, "__iscsym[underscore]");
        ExpectValEq(NT::Invoke_iscsym('7'), 1ULL, "__iscsym[digit_7]");
        ExpectValEq(NT::Invoke_iscsym(' '), 0ULL, "__iscsym[space_neg]");

        ExpectValEq(NT::Invoke_iscsymf('A'), 1ULL, "__iscsymf[A]");
        ExpectValEq(NT::Invoke_iscsymf('_'), 1ULL, "__iscsymf[underscore]");
        ExpectValEq(NT::Invoke_iscsymf('5'), 0ULL, "__iscsymf[digit_5_neg]");

        ExpectValEq(NT::Invoke_toascii(0xC1), static_cast<std::uint64_t>('A'), "__toascii[0xC1]");
        ExpectValEq(NT::Invoke_toascii('Z'), static_cast<std::uint64_t>('Z'), "__toascii[Z]");
        ExpectValEq(NT::Invoke_toascii(0x80), 0ULL, "__toascii[0x80_zero]");

        // ABI exception/alignment helpers (__C_specific_handler, __misaligned_access)
#if defined(_M_X64)
        {
            EXCEPTION_RECORD sehRec{};
            sehRec.ExceptionCode = 0xE0CB0002U;
            alignas(16) CONTEXT sehCtx{};
            std::uint32_t emptyScope[4]{ 0U, 0U, 0U, 0U };
            DISPATCHER_CONTEXT dispCtx{};
            dispCtx.ImageBase = std::bit_cast<DWORD64>(::GetModuleHandleW(nullptr));
            dispCtx.ControlPc = dispCtx.ImageBase + 0x1000U;
            dispCtx.HandlerData = emptyScope;
            ExpectValEq(
                NT::Invoke_C_specific_handler(&sehRec, emptyScope, &sehCtx, &dispCtx),
                NT::ExceptionDisposition::ExceptionContinueSearch,
                "__C_specific_handler[dispatch]");
            sehRec.ExceptionFlags = 0x00000002U; // EXCEPTION_UNWINDING
            ExpectValEq(
                NT::Invoke_C_specific_handler(&sehRec, emptyScope, &sehCtx, &dispCtx),
                NT::ExceptionDisposition::ExceptionContinueSearch,
                "__C_specific_handler[unwind]");
        }
#endif
        {
            const auto rMis1 = NT::Invoke_misaligned_access(0U, 0U);
            if (rMis1.has_value())
            {
                ExpectVoidOk(rMis1, "__misaligned_access[zero]");
                ExpectVoidOk(NT::Invoke_misaligned_access(1U, 2U), "__misaligned_access[nonzero]");
            }
            else
            {
                EXPECT_EQ(rMis1.error().code, NT::NativeErrorCode::ExportNotFound);
            }
        }
    }
}

// ============================================================================
// 3. All 9 ntdll.dll PE Data Exports (second independent live verification)
// ============================================================================

TEST(Func_Raii_NtDll_LdrRtlStringsAndCrt, AllNineNtDllDataExports)
{
    const auto cp = NT::ResolveNlsAnsiCodePage();
    ASSERT_TRUE(cp.has_value() && *cp != nullptr);
    EXPECT_EQ(**cp, ::GetACP());

    const auto mb = NT::ResolveNlsMbCodePageTag();
    ASSERT_TRUE(mb.has_value() && *mb != nullptr);
    EXPECT_LE(**mb, 1U);

    const auto oem = NT::ResolveNlsMbOemCodePageTag();
    ASSERT_TRUE(oem.has_value() && *oem != nullptr);
    EXPECT_LE(**oem, 1U);

    const auto flt = NT::Resolve_fltused();
    ASSERT_TRUE(flt.has_value() && *flt != nullptr);
    EXPECT_EQ(**flt, 0);

    const auto freezeBias = NT::ResolveRtlpFreezeTimeBias();
    ASSERT_TRUE(freezeBias.has_value() && *freezeBias != nullptr);

    const auto initBlock = NT::ResolveLdrSystemDllInitBlock();
    ASSERT_TRUE(initBlock.has_value() && *initBlock != nullptr);

    // x64-only data exports (ExportNotFound allowed on SysWOW64 Win32)
    const auto ntdllName = NT::ResolveRtlNtdllName();
    if (ntdllName.has_value())
    {
        ASSERT_NE(*ntdllName, nullptr);
        ASSERT_NE(**ntdllName, nullptr);
        EXPECT_STREQ(**ntdllName, L"ntdll.dll");
    }
    else
    {
        EXPECT_EQ(ntdllName.error().code, NT::NativeErrorCode::ExportNotFound);
    }

    const auto invFuncTbl = NT::ResolveKiUserInvertedFunctionTable();
    if (invFuncTbl.has_value())
    {
        EXPECT_NE(*invFuncTbl, nullptr);
    }
    else
    {
        EXPECT_EQ(invFuncTbl.error().code, NT::NativeErrorCode::ExportNotFound);
    }

    const auto scpCfg = NT::ResolveRtlpScpCfgNtdllExports();
    if (scpCfg.has_value())
    {
        EXPECT_NE(*scpCfg, nullptr);
    }
    else
    {
        EXPECT_EQ(scpCfg.error().code, NT::NativeErrorCode::ExportNotFound);
    }
}
} // namespace
} // namespace CbNt::Native::Tests
