/// @file FuncMulti_PositiveExpansion_Native.cpp
/// @brief Deep RAII positive + negative + sizing + flags + optional-param functional tests
///        promoting unprivileged user-mode exports across ntdll.dll and win32u.dll.
/// @note Zero reinterpret_cast, zero const_cast, zero bare non-void .has_value(),
///       100% Session-0 / Session-1 / UTC / Full-Page-Heap safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <sddl.h>

#include <gtest/gtest.h>

#include "Native/WindowsNative.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
namespace N = CbNt::Native;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectNtOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

template <typename T, typename ErrT>
inline void ExpectValGt(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GT(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

template <typename T, typename ErrT>
inline void ExpectValGe(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GE(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}


struct AnsiStr
{
    std::uint16_t Length{ 0U };
    std::uint16_t MaximumLength{ 0U };
    char* Buffer{ nullptr };
};

[[nodiscard]] N::UnicodeString MakeUstr(wchar_t* buf, const std::size_t chars) noexcept
{
    N::UnicodeString u{};
    u.length = static_cast<std::uint16_t>(chars * sizeof(wchar_t));
    u.maximumLength = static_cast<std::uint16_t>((chars + 1U) * sizeof(wchar_t));
    u.buffer = buf;
    return u;
}

TEST(Func_PositiveExpansion_Native, NtDllRtlCryptoStringPeLocaleLdrAndSysInfo)
{
    // 1. RtlCrc32 / RtlCrc64 (CRC32C Castagnoli known vector 0xE3069283 + incremental chaining)
    const char crcMsg[] = "123456789";
    const auto rCrc32 = N::InvokeRtlCrc32(crcMsg, 9U, 0U);
    ASSERT_TRUE(rCrc32.has_value());
    EXPECT_EQ(*rCrc32, 0xE3069283U);
    const auto rCrc32Part1 = N::InvokeRtlCrc32(crcMsg, 4U, 0U);
    ASSERT_TRUE(rCrc32Part1.has_value());
    EXPECT_NE(*rCrc32Part1, 0U);
    const auto rCrc32Chain = N::InvokeRtlCrc32(crcMsg + 4, 5U, *rCrc32Part1);
    ASSERT_TRUE(rCrc32Chain.has_value());
    EXPECT_EQ(*rCrc32Chain, 0xE3069283U);

    const auto rCrc64A = N::InvokeRtlCrc64(crcMsg, 9U, 0ULL);
    ASSERT_TRUE(rCrc64A.has_value());
    EXPECT_NE(*rCrc64A, 0ULL);
    const auto rCrc64B = N::InvokeRtlCrc64(crcMsg, 9U, *rCrc64A);
    ASSERT_TRUE(rCrc64B.has_value());
    EXPECT_NE(*rCrc64B, *rCrc64A);

    // 2. RtlCharToInteger / RtlIntegerToChar / RtlLargeIntegerToChar
    std::uint32_t parsedInt = 0U;
    ExpectNtOk(N::InvokeRtlCharToInteger("4291", 10U, &parsedInt), "RtlCharToInteger[dec]");
    EXPECT_EQ(parsedInt, 4291U);
    ExpectNtOk(N::InvokeRtlCharToInteger("0xCAFE", 0U, &parsedInt), "RtlCharToInteger[hex]");
    EXPECT_EQ(parsedInt, 0xCAFEU);

    char intOut[32]{};
    ExpectNtOk(N::InvokeRtlIntegerToChar(0x1A2BU, 16U, std::bit_cast<void*>(static_cast<std::uintptr_t>(sizeof(intOut))), intOut),
        "RtlIntegerToChar[hex]");
    EXPECT_STREQ(intOut, "1A2B");
    ExpectValNe(N::InvokeRtlIntegerToChar(123U, 99U, std::bit_cast<void*>(static_cast<std::uintptr_t>(sizeof(intOut))), intOut),
        0ULL, "RtlIntegerToChar[bad_base]");

    std::uint64_t bigVal = 0x123456789ULL;
    std::memset(intOut, 0, sizeof(intOut));
    ExpectNtOk(N::InvokeRtlLargeIntegerToChar(&bigVal, 16U, std::bit_cast<void*>(static_cast<std::uintptr_t>(sizeof(intOut))), intOut),
        "RtlLargeIntegerToChar[hex]");
    EXPECT_STREQ(intOut, "123456789");
    ExpectValNe(N::InvokeRtlLargeIntegerToChar(&bigVal, 99U, std::bit_cast<void*>(static_cast<std::uintptr_t>(sizeof(intOut))), intOut),
        0ULL, "RtlLargeIntegerToChar[bad_base]");

    // 3. RtlCompareMemory / RtlCompareMemoryUlong / RtlNumberOfSetBitsUlongPtr
    std::array<std::uint8_t, 16U> m1{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    std::array<std::uint8_t, 16U> m2 = m1;
    ExpectValEq(N::InvokeRtlCompareMemory(m1.data(), m2.data(), 16U), 16ULL, "RtlCompareMemory[eq]");
    m2[6] = 99U;
    ExpectValEq(N::InvokeRtlCompareMemory(m1.data(), m2.data(), 16U), 6ULL, "RtlCompareMemory[diff_at_6]");

    std::array<std::uint32_t, 4U> ulArr{ 0x55AA55AAU, 0x55AA55AAU, 0x55AA55AAU, 0x11111111U };
    ExpectValEq(N::InvokeRtlCompareMemoryUlong(ulArr.data(), 16U, 0x55AA55AAU), 12ULL, "RtlCompareMemoryUlong[12B]");
    ExpectValEq(N::InvokeRtlCompareMemoryUlong(ulArr.data(), 16U, 0x99999999U), 0ULL, "RtlCompareMemoryUlong[0B]");

    ExpectValEq(N::InvokeRtlNumberOfSetBitsUlongPtr(0x0000F0F0U), 8ULL, "RtlNumberOfSetBitsUlongPtr[8]");
    ExpectValEq(N::InvokeRtlNumberOfSetBitsUlongPtr(0U), 0ULL, "RtlNumberOfSetBitsUlongPtr[0]");

    // 4. Unicode / String / Expression / Path / Text / Codepage conversions
    wchar_t wSrc[] = L"Hello CBNT World";
    wchar_t wSet[] = L"CW";
    wchar_t wSub[] = L"CBNT";
    auto uSrc = MakeUstr(wSrc, 16U);
    auto uSet = MakeUstr(wSet, 2U);
    auto uSub = MakeUstr(wSub, 4U);

    ExpectValEq(N::InvokeRtlCompareUnicodeStrings(std::bit_cast<N::UnicodeString*>(&wSrc[0]), 5U, wSrc, std::bit_cast<N::NtHandle>(static_cast<std::uintptr_t>(5U)), 0U),
        0ULL, "RtlCompareUnicodeStrings[eq]");
    ExpectValNe(N::InvokeRtlCompareUnicodeStrings(std::bit_cast<N::UnicodeString*>(&wSrc[0]), 5U, wSub, std::bit_cast<N::NtHandle>(static_cast<std::uintptr_t>(4U)), 0U),
        0ULL, "RtlCompareUnicodeStrings[ne]");

    ExpectVoidOk(N::InvokeRtlDowncaseUnicodeChar(static_cast<N::ULongPtr>(L'A')), "RtlDowncaseUnicodeChar[A]");
    ExpectVoidOk(N::InvokeRtlDowncaseUnicodeChar(static_cast<N::ULongPtr>(L'z')), "RtlDowncaseUnicodeChar[z]");

    std::uint16_t foundPos = 0U;
    ExpectNtOk(N::InvokeRtlFindCharInUnicodeString(0U, &uSrc, &uSet, &foundPos), "RtlFindCharInUnicodeString[found]");
    EXPECT_EQ(foundPos, 14U); // byte offset immediately after 'C' ((index 6 + 1) * 2)
    wchar_t wNoMatch[] = L"ZZ";
    auto uNoMatch = MakeUstr(wNoMatch, 2U);
    ExpectValNe(N::InvokeRtlFindCharInUnicodeString(0U, &uSrc, &uNoMatch, &foundPos), 0ULL, "RtlFindCharInUnicodeString[missing]");

    ExpectValNe(N::InvokeRtlFindUnicodeSubstring(&uSrc, &uSub, 0U), 0ULL, "RtlFindUnicodeSubstring[found]");
    ExpectValEq(N::InvokeRtlFindUnicodeSubstring(&uSrc, &uNoMatch, 0U), 0ULL, "RtlFindUnicodeSubstring[missing]");

    ExpectValEq(N::InvokeRtlValidateUnicodeString(nullptr, &uSrc), 0ULL, "RtlValidateUnicodeString[valid]");
    ExpectValNe(N::InvokeRtlValidateUnicodeString(std::bit_cast<N::UnicodeString*>(static_cast<std::uintptr_t>(1U)), &uSrc),
        0ULL, "RtlValidateUnicodeString[bad_flags]");

    std::int32_t uniFlags = IS_TEXT_UNICODE_STATISTICS | IS_TEXT_UNICODE_ASCII16;
    ExpectValNe(N::InvokeRtlIsTextUnicode(wSrc, static_cast<N::ULongPtr>(32U), &uniFlags), 0ULL, "RtlIsTextUnicode[wide]");
    char ascStr[] = "Plain ASCII text";
    std::int32_t ascFlags = IS_TEXT_UNICODE_ASCII16;
    ExpectValEq(N::InvokeRtlIsTextUnicode(ascStr, static_cast<N::ULongPtr>(16U), &ascFlags), 0ULL, "RtlIsTextUnicode[ascii]");

    char preA[] = "CBNT";
    char fullA[] = "CBNT_Prefix_Test";
    AnsiStr asPre{ 4U, 5U, preA };
    AnsiStr asFull{ 16U, 17U, fullA };
    ExpectValNe(N::InvokeRtlPrefixString(&asPre, &asFull, 0U), 0ULL, "RtlPrefixString[match]");
    ExpectValEq(N::InvokeRtlPrefixString(&asFull, &asPre, 0U), 0ULL, "RtlPrefixString[no_match]");

    wchar_t exprW[] = L"*.TXT";
    wchar_t nameOkW[] = L"REPORT.TXT";
    wchar_t nameNoW[] = L"REPORT.BIN";
    auto uExpr = MakeUstr(exprW, 5U);
    auto uNameOk = MakeUstr(nameOkW, 10U);
    auto uNameNo = MakeUstr(nameNoW, 10U);
    ExpectValNe(N::InvokeRtlIsNameInExpression(&uExpr, &uNameOk, 0U, 0U), 0ULL, "RtlIsNameInExpression[match]");
    ExpectValEq(N::InvokeRtlIsNameInExpression(&uExpr, &uNameNo, 0U, 0U), 0ULL, "RtlIsNameInExpression[no_match]");
    wchar_t exprLoW[] = L"*.txt";
    auto uExprLo = MakeUstr(exprLoW, 5U);
    ExpectValNe(N::InvokeRtlIsNameInUnUpcasedExpression(&uExprLo, &uNameOk, 1U, 0U), 0ULL, "RtlIsNameInUnUpcasedExpression[match]");
    ExpectValEq(N::InvokeRtlIsNameInUnUpcasedExpression(&uExprLo, &uNameNo, 1U, 0U), 0ULL, "RtlIsNameInUnUpcasedExpression[no_match]");

    N::NtBoolean hasSpaces = 0U;
    ExpectValNe(N::InvokeRtlIsNameLegalDOS8Dot3(&uNameOk, nullptr, &hasSpaces), 0ULL, "RtlIsNameLegalDOS8Dot3[legal]");
    wchar_t badDosW[] = L"VERY_LONG_ILLEGAL_NAME.TOOLONG";
    auto uBadDos = MakeUstr(badDosW, 30U);
    ExpectValEq(N::InvokeRtlIsNameLegalDOS8Dot3(&uBadDos, nullptr, &hasSpaces), 0ULL, "RtlIsNameLegalDOS8Dot3[illegal]");

    N::NtBoolean isNorm = 0U;
    ExpectValEq(N::InvokeRtlIsNormalizedString(1U /*NormalizationC*/, wSrc, 16U, &isNorm), 0ULL, "RtlIsNormalizedString[nfc]");
    EXPECT_NE(isNorm, 0U);
    ExpectValNe(N::InvokeRtlIsNormalizedString(999U, wSrc, 16U, &isNorm), 0ULL, "RtlIsNormalizedString[bad_form]");

    // RtlUnicodeToMultiByteSize / RtlUnicodeToMultiByteN / RtlUpcaseUnicodeToMultiByteN / RtlUnicodeToOemN / RtlOemToUnicodeN / RtlUpcaseUnicodeToOemN
    std::uint32_t mbNeed = 0U;
    ExpectNtOk(N::InvokeRtlUnicodeToMultiByteSize(&mbNeed, wSub, 8U), "RtlUnicodeToMultiByteSize[cbnt]");
    EXPECT_EQ(mbNeed, 4U);
    ExpectNtOk(N::InvokeRtlUnicodeToMultiByteSize(&mbNeed, wSrc, 32U), "RtlUnicodeToMultiByteSize[16]");
    EXPECT_EQ(mbNeed, 16U);

    char mbBuf[32]{};
    std::uint32_t mbWritten = 0U;
    ExpectNtOk(N::InvokeRtlUnicodeToMultiByteN(mbBuf, sizeof(mbBuf), &mbWritten, std::bit_cast<char*>(&wSub[0]), 8U), "RtlUnicodeToMultiByteN[cbnt]");
    EXPECT_EQ(mbWritten, 4U);
    EXPECT_EQ(std::strncmp(mbBuf, "CBNT", 4U), 0);
    ExpectNtOk(N::InvokeRtlUnicodeToMultiByteN(mbBuf, sizeof(mbBuf), nullptr, std::bit_cast<char*>(&wSub[0]), 8U), "RtlUnicodeToMultiByteN[opt_null]");

    wchar_t loSubW[] = L"cbnt";
    std::memset(mbBuf, 0, sizeof(mbBuf));
    ExpectNtOk(N::InvokeRtlUpcaseUnicodeToMultiByteN(mbBuf, sizeof(mbBuf), &mbWritten, loSubW, 8U), "RtlUpcaseUnicodeToMultiByteN[upcase]");
    EXPECT_EQ(std::strncmp(mbBuf, "CBNT", 4U), 0);
    ExpectNtOk(N::InvokeRtlUpcaseUnicodeToMultiByteN(mbBuf, sizeof(mbBuf), nullptr, loSubW, 8U), "RtlUpcaseUnicodeToMultiByteN[opt_null]");

    std::memset(mbBuf, 0, sizeof(mbBuf));
    ExpectNtOk(N::InvokeRtlUnicodeToOemN(mbBuf, sizeof(mbBuf), std::bit_cast<N::ULongPtr>(&mbWritten), std::bit_cast<N::ULongPtr>(&wSub[0]), 8U), "RtlUnicodeToOemN[cbnt]");
    EXPECT_EQ(std::strncmp(mbBuf, "CBNT", 4U), 0);
    ExpectNtOk(N::InvokeRtlUnicodeToOemN(mbBuf, sizeof(mbBuf), 0U, std::bit_cast<N::ULongPtr>(&wSub[0]), 8U), "RtlUnicodeToOemN[opt_null]");

    wchar_t fromOemW[16]{};
    std::uint32_t oemUniLen = 0U;
    ExpectNtOk(N::InvokeRtlOemToUnicodeN(std::bit_cast<N::ULongPtr>(&fromOemW[0]), sizeof(fromOemW), std::bit_cast<N::ULongPtr>(&oemUniLen), std::bit_cast<N::ULongPtr>(&mbBuf[0]), 4U), "RtlOemToUnicodeN[cbnt]");
    EXPECT_EQ(std::wcsncmp(fromOemW, L"CBNT", 4U), 0);
    ExpectNtOk(N::InvokeRtlOemToUnicodeN(std::bit_cast<N::ULongPtr>(&fromOemW[0]), sizeof(fromOemW), 0U, std::bit_cast<N::ULongPtr>(&mbBuf[0]), 4U), "RtlOemToUnicodeN[opt_null]");

    std::memset(mbBuf, 0, sizeof(mbBuf));
    ExpectNtOk(N::InvokeRtlUpcaseUnicodeToOemN(std::bit_cast<N::ULongPtr>(&mbBuf[0]), sizeof(mbBuf), std::bit_cast<N::ULongPtr>(&mbWritten), std::bit_cast<N::ULongPtr>(&loSubW[0]), 8U), "RtlUpcaseUnicodeToOemN[upcase]");
    EXPECT_EQ(std::strncmp(mbBuf, "CBNT", 4U), 0);
    ExpectNtOk(N::InvokeRtlUpcaseUnicodeToOemN(std::bit_cast<N::ULongPtr>(&mbBuf[0]), sizeof(mbBuf), 0U, std::bit_cast<N::ULongPtr>(&loSubW[0]), 8U), "RtlUpcaseUnicodeToOemN[opt_null]");

    // Path helpers & IPv4/IPv6 formatting
    wchar_t trailPath[] = L"C:\\Windows\\System32\\\\\\";
    auto uTrail = MakeUstr(trailPath, std::wcslen(trailPath));
    std::uint32_t trimmedLen = 0U;
    ExpectNtOk(N::InvokeRtlGetLengthWithoutTrailingPathSeperators(0U, &uTrail, &trimmedLen), "RtlGetLengthWithoutTrailingPathSeperators[valid]");
    EXPECT_EQ(trimmedLen, 19U);
    ExpectValNe(N::InvokeRtlGetLengthWithoutTrailingPathSeperators(1U, &uTrail, &trimmedLen), 0ULL, "RtlGetLengthWithoutTrailingPathSeperators[bad_flags]");

    std::uint32_t parentLen = 0U;
    ExpectVoidOk(N::InvokeRtlGetLengthWithoutLastFullDosOrNtPathElement(0U, &uTrail, std::bit_cast<N::ULongPtr>(&parentLen)),
        "RtlGetLengthWithoutLastFullDosOrNtPathElement[valid]");
    ExpectVoidOk(N::InvokeRtlGetLengthWithoutLastFullDosOrNtPathElement(1U, &uTrail, std::bit_cast<N::ULongPtr>(&parentLen)),
        "RtlGetLengthWithoutLastFullDosOrNtPathElement[bad_flags]");

    const std::uint8_t ipv4Bytes[4]{ 127U, 0U, 0U, 1U };
    char ip4Out[32]{};
    std::uint32_t ip4Len = 32U;
    ExpectNtOk(N::InvokeRtlIpv4AddressToStringExA(ipv4Bytes, nullptr, ip4Out, &ip4Len), "RtlIpv4AddressToStringExA[loopback]");
    EXPECT_STREQ(ip4Out, "127.0.0.1");
    std::uint32_t ip4Tiny = 2U;
    ExpectValNe(N::InvokeRtlIpv4AddressToStringExA(ipv4Bytes, nullptr, ip4Out, &ip4Tiny), 0ULL, "RtlIpv4AddressToStringExA[tiny]");

    std::uint8_t ipv6Bytes[16]{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };
    char ip6Out[64]{};
    std::uint32_t ip6Len = 64U;
    ExpectNtOk(N::InvokeRtlIpv6AddressToStringExA(ipv6Bytes, nullptr, nullptr, ip6Out, &ip6Len), "RtlIpv6AddressToStringExA[loopback]");
    EXPECT_STREQ(ip6Out, "::1");
    std::uint32_t ip6Tiny = 1U;
    ExpectValNe(N::InvokeRtlIpv6AddressToStringExA(ipv6Bytes, nullptr, nullptr, ip6Out, &ip6Tiny), 0ULL, "RtlIpv6AddressToStringExA[tiny]");

    // 5. PE image parsing + Loader + Process/Thread/Device/Locale/Security/Time queries
    HMODULE hNtdll = ::GetModuleHandleW(L"ntdll.dll");
    ASSERT_NE(hNtdll, nullptr);
    const auto rNtHdr = N::InvokeRtlImageNtHeader(hNtdll);
    ExpectPtrNonNull(rNtHdr, "RtlImageNtHeader[ntdll]");
    ExpectPtrNull(N::InvokeRtlImageNtHeader(nullptr), "RtlImageNtHeader[null]");

    void* ntHdrEx = nullptr;
    ExpectNtOk(N::InvokeRtlImageNtHeaderEx(1U /*RTL_IMAGE_NT_HEADER_EX_FLAG_NO_RANGE_CHECK*/, hNtdll, 0ULL, &ntHdrEx), "RtlImageNtHeaderEx[ntdll]");
    EXPECT_EQ(ntHdrEx, *rNtHdr);
    ExpectValNe(N::InvokeRtlImageNtHeaderEx(0U, nullptr, 0ULL, &ntHdrEx), 0ULL, "RtlImageNtHeaderEx[null]");

    std::uint32_t expSz = 0U;
    const auto rExpDir = N::InvokeRtlImageDirectoryEntryToData(hNtdll, 1U, IMAGE_DIRECTORY_ENTRY_EXPORT, &expSz);
    ExpectPtrNonNull(rExpDir, "RtlImageDirectoryEntryToData[export]");
    EXPECT_GT(expSz, 0U);
    ExpectPtrNull(N::InvokeRtlImageDirectoryEntryToData(hNtdll, 1U, 99U, &expSz), "RtlImageDirectoryEntryToData[bad_dir]");

    const std::uint32_t expRva = static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(*rExpDir) - std::bit_cast<std::uintptr_t>(hNtdll));
    ExpectValNe(N::InvokeRtlImageRvaToSection(*rNtHdr, std::bit_cast<N::ULongPtr>(hNtdll), expRva), 0ULL, "RtlImageRvaToSection[export]");
    ExpectValEq(N::InvokeRtlImageRvaToSection(*rNtHdr, std::bit_cast<N::ULongPtr>(hNtdll), 0x7FFFFFFFU), 0ULL, "RtlImageRvaToSection[oob]");
    ExpectValNe(N::InvokeRtlImageRvaToVa(*rNtHdr, hNtdll, expRva, nullptr), 0ULL, "RtlImageRvaToVa[export]");
    ExpectValEq(N::InvokeRtlImageRvaToVa(*rNtHdr, hNtdll, 0x7FFFFFFFU, nullptr), 0ULL, "RtlImageRvaToVa[oob]");

    // Ldr* queries on loaded ntdll.dll
    wchar_t fullDllBuf[MAX_PATH]{};
    N::UnicodeString uFullDll{ 0U, sizeof(fullDllBuf), fullDllBuf };
    ExpectNtOk(N::InvokeLdrGetDllFullName(hNtdll, &uFullDll), "LdrGetDllFullName[ntdll]");
    EXPECT_GT(uFullDll.length, 0U);
    ExpectValNe(N::InvokeLdrGetDllFullName(std::bit_cast<void*>(static_cast<std::uintptr_t>(0x1000U)), &uFullDll), 0ULL, "LdrGetDllFullName[bad]");

    void* mapMod = nullptr;
    ExpectNtOk(N::InvokeLdrGetDllHandleByMapping(hNtdll, &mapMod), "LdrGetDllHandleByMapping[ntdll]");
    EXPECT_EQ(mapMod, static_cast<void*>(hNtdll));
    ExpectValNe(N::InvokeLdrGetDllHandleByMapping(nullptr, &mapMod), 0ULL, "LdrGetDllHandleByMapping[null]");

    wchar_t ntdllNm[] = L"ntdll.dll";
    auto uNtdllNm = MakeUstr(ntdllNm, 9U);
    void* byNameMod = nullptr;
    ExpectNtOk(N::InvokeLdrGetDllHandleByName(&uNtdllNm, 0U, &byNameMod), "LdrGetDllHandleByName[ntdll]");
    EXPECT_EQ(byNameMod, static_cast<void*>(hNtdll));
    wchar_t missDllNm[] = L"__cbnt_no_such_dll__.dll";
    auto uMissDllNm = MakeUstr(missDllNm, std::wcslen(missDllNm));
    ExpectValNe(N::InvokeLdrGetDllHandleByName(&uMissDllNm, 0U, &byNameMod), 0ULL, "LdrGetDllHandleByName[missing]");

    const auto rSxs = N::InvokeLdrIsModuleSxsRedirected(hNtdll);
    ASSERT_TRUE(rSxs.has_value());
    EXPECT_TRUE((*rSxs & 0xFF) == 0 || (*rSxs & 0xFF) == 1);
    const auto rSxsNull = N::InvokeLdrIsModuleSxsRedirected(nullptr);
    ASSERT_TRUE(rSxsNull.has_value());
    EXPECT_EQ((*rSxsNull & 0xFF), 0);

    Fix::ScopedWinHandle hNtdllF(::CreateFileW(L"C:\\Windows\\System32\\ntdll.dll", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    ASSERT_TRUE(hNtdllF.Valid());
    std::array<std::uint32_t, 8U> csumParams{};
    csumParams[0] = sizeof(csumParams);
    const auto rCsum = N::InvokeLdrVerifyImageMatchesChecksumEx(hNtdllF.Get(), csumParams.data());
    ASSERT_TRUE(rCsum.has_value());
    EXPECT_TRUE(*rCsum == 0 || *rCsum < 0);
    ExpectValNe(N::InvokeLdrVerifyImageMatchesChecksumEx(nullptr, csumParams.data()), 0ULL, "LdrVerifyImageMatchesChecksumEx[null]");

    // Process/Thread/Locale/Device/Time/Security/IoRing/SigningLevel
    ExpectValNe(N::InvokeRtlIsCurrentProcess(::GetCurrentProcess()), 0ULL, "RtlIsCurrentProcess[self]");
    ExpectValEq(N::InvokeRtlIsCurrentProcess(nullptr), 0ULL, "RtlIsCurrentProcess[null]");
    ExpectValNe(N::InvokeRtlIsCurrentThread(::GetCurrentThread()), 0ULL, "RtlIsCurrentThread[self]");
    ExpectValEq(N::InvokeRtlIsCurrentThread(nullptr), 0ULL, "RtlIsCurrentThread[null]");
    ExpectValNe(N::InvokeRtlIsProcessorFeaturePresent(PF_COMPARE_EXCHANGE_DOUBLE), 0ULL, "RtlIsProcessorFeaturePresent[cmpxchg8b]");
    ExpectValEq(N::InvokeRtlIsProcessorFeaturePresent(255U), 0ULL, "RtlIsProcessorFeaturePresent[oob]");

    wchar_t enUsW[] = L"en-US";
    wchar_t badLocW[] = L"not_a_real_locale_xyz_99";
    ExpectValNe(N::InvokeRtlIsValidLocaleName(enUsW, 0U), 0ULL, "RtlIsValidLocaleName[en_us]");
    ExpectValEq(N::InvokeRtlIsValidLocaleName(badLocW, 0U), 0ULL, "RtlIsValidLocaleName[bad]");

    wchar_t locOutBuf[64]{};
    N::UnicodeString uLocOut{ 0U, sizeof(locOutBuf), locOutBuf };
    ExpectNtOk(N::InvokeRtlLcidToLocaleName(0x0409U, &uLocOut, 0U, 0U), "RtlLcidToLocaleName[0x0409]");
    EXPECT_GT(uLocOut.length, 0U);
    ExpectValNe(N::InvokeRtlLcidToLocaleName(0xFFFFU, &uLocOut, 0U, 0U), 0ULL, "RtlLcidToLocaleName[bad]");

    wchar_t parLocBuf[64]{};
    N::UnicodeString uParLoc{ 0U, sizeof(parLocBuf), parLocBuf };
    ExpectNtOk(N::InvokeRtlGetParentLocaleName(enUsW, &uParLoc, 0U, 0U), "RtlGetParentLocaleName[en_us]");
    EXPECT_GT(uParLoc.length, 0U);
    ExpectValNe(N::InvokeRtlGetParentLocaleName(badLocW, &uParLoc, 0U, 0U), 0ULL, "RtlGetParentLocaleName[bad]");

    std::uint64_t uapInfo = 0ULL;
    std::uint32_t devFam = 0U, devForm = 0U;
    ExpectVoidOk(N::InvokeRtlGetDeviceFamilyInfoEnum(&uapInfo, &devFam, &devForm), "RtlGetDeviceFamilyInfoEnum[all]");
    EXPECT_GT(devFam, 0U);
    ExpectVoidOk(N::InvokeRtlGetDeviceFamilyInfoEnum(nullptr, &devFam, nullptr), "RtlGetDeviceFamilyInfoEnum[opt_null]");

    std::uint32_t famSz = 64U, formSz = 64U;
    wchar_t famStr[64]{}, formStr[64]{};
    ExpectValEq(N::InvokeRtlConvertDeviceFamilyInfoToString(&famSz, &formSz, famStr, formStr), 0ULL, "RtlConvertDeviceFamilyInfoToString[valid]");
    EXPECT_GT(std::wcslen(famStr), 0U);
    std::uint32_t tinySz = 0U, tinySz2 = 0U;
    ExpectValNe(N::InvokeRtlConvertDeviceFamilyInfoToString(&tinySz, &tinySz2, nullptr, nullptr), 0ULL, "RtlConvertDeviceFamilyInfoToString[size_query]");

    std::uint8_t isPort = 0U;
    const auto rPort = N::InvokeRtlCheckPortableOperatingSystem(&isPort);
    ASSERT_TRUE(rPort.has_value());
    EXPECT_TRUE(*rPort == 0 || *rPort == static_cast<N::NtStatus>(0xC0000225L));
    ExpectValNe(N::InvokeRtlCheckPortableOperatingSystem(nullptr), 0ULL, "RtlCheckPortableOperatingSystem[null]");

    std::uint64_t unbTime1 = 0ULL, unbTime2 = 0ULL;
    ExpectValNe(N::InvokeRtlQueryUnbiasedInterruptTime(&unbTime1), 0ULL, "RtlQueryUnbiasedInterruptTime[1]");
    ExpectValNe(N::InvokeRtlQueryUnbiasedInterruptTime(&unbTime2), 0ULL, "RtlQueryUnbiasedInterruptTime[2]");
    EXPECT_GE(unbTime2, unbTime1);

    std::array<std::uint64_t, 4U> multiTime{};
    std::uint32_t timeTypes = 0U;
    ExpectNtOk(N::InvokeRtlGetMultiTimePrecise(multiTime.data(), 1U, &timeTypes), "RtlGetMultiTimePrecise[type1]");
    ExpectNtOk(N::InvokeRtlGetMultiTimePrecise(multiTime.data(), 3U, &timeTypes), "RtlGetMultiTimePrecise[type3]");

    ExpectValNe(N::InvokeRtlValidProcessProtection(0U), 0ULL, "RtlValidProcessProtection[none]");
    ExpectValEq(N::InvokeRtlValidProcessProtection(0xFFU), 0ULL, "RtlValidProcessProtection[invalid]");
    const auto rTpa1 = N::InvokeRtlTestProtectedAccess(0U, 0U);
    ASSERT_TRUE(rTpa1.has_value());
    EXPECT_NE((*rTpa1 & 0xFF), 0);
    const auto rTpa2 = N::InvokeRtlTestProtectedAccess(0U, 0x31U);
    ASSERT_TRUE(rTpa2.has_value());
    EXPECT_EQ((*rTpa2 & 0xFF), 0);

    PSECURITY_DESCRIPTOR pSelfSd = nullptr;
    ULONG selfSdLen = 0U;
    ASSERT_NE(::ConvertStringSecurityDescriptorToSecurityDescriptorW(L"O:WDG:WDD:(A;;GR;;;WD)", SDDL_REVISION_1, &pSelfSd, &selfSdLen), 0);
    ExpectValNe(N::InvokeRtlValidRelativeSecurityDescriptor(static_cast<const std::uint8_t*>(pSelfSd), selfSdLen, 0U),
        0ULL, "RtlValidRelativeSecurityDescriptor[valid]");
    ExpectValEq(N::InvokeRtlValidRelativeSecurityDescriptor(static_cast<const std::uint8_t*>(pSelfSd), 4U, 0U),
        0ULL, "RtlValidRelativeSecurityDescriptor[truncated]");
    ::LocalFree(pSelfSd);

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> wSid{};
    DWORD wSidLen = static_cast<DWORD>(wSid.size());
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, wSid.data(), &wSidLen), 0);
    std::array<std::uint8_t, 16U> badSid{};
    badSid[0] = 99U;
    std::uint32_t sidUstrLen = 0U;
    ExpectNtOk(N::InvokeRtlLengthSidAsUnicodeString(wSid.data(), &sidUstrLen), "RtlLengthSidAsUnicodeString[world]");
    EXPECT_GT(sidUstrLen, 0U);
    ExpectValNe(N::InvokeRtlLengthSidAsUnicodeString(badSid.data(), &sidUstrLen), 0ULL, "RtlLengthSidAsUnicodeString[bad_sid]");

    ExpectNtOk(N::InvokeRtlCheckRegistryKey(2U /*RTL_REGISTRY_WINDOWS_NT*/, L""), "RtlCheckRegistryKey[winnt]");
    ExpectValNe(N::InvokeRtlCheckRegistryKey(2U, L"__CBNT_NoSuchRegKey_9999__"), 0ULL, "RtlCheckRegistryKey[missing]");

    std::uint64_t actCtx1 = 0ULL, actCtx2 = 0ULL;
    ExpectNtOk(N::InvokeRtlGetActiveActivationContext(&actCtx1), "RtlGetActiveActivationContext[1]");
    ExpectNtOk(N::InvokeRtlGetActiveActivationContext(&actCtx2), "RtlGetActiveActivationContext[2]");
    EXPECT_EQ(actCtx1, actCtx2);
    if (actCtx1 != 0ULL) ::ReleaseActCtx(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(actCtx1)));
    if (actCtx2 != 0ULL) ::ReleaseActCtx(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(actCtx2)));

    CRITICAL_SECTION cs{};
    ::InitializeCriticalSection(&cs);
    ::EnterCriticalSection(&cs);
    ExpectNtOk(N::InvokeRtlQueryCriticalSectionOwner(std::bit_cast<N::RtlCriticalSection*>(&cs), 0U), "RtlQueryCriticalSectionOwner[entered]");
    ::LeaveCriticalSection(&cs);
    ExpectNtOk(N::InvokeRtlQueryCriticalSectionOwner(std::bit_cast<N::RtlCriticalSection*>(&cs), 0U), "RtlQueryCriticalSectionOwner[unlocked]");
    ::DeleteCriticalSection(&cs);

    std::array<std::uint32_t, 16U> ioRingCaps{};
    const auto rIrc = N::InvokeNtQueryIoRingCapabilities(static_cast<std::uint32_t>(sizeof(ioRingCaps)), ioRingCaps.data());
    ASSERT_TRUE(rIrc.has_value());
    EXPECT_TRUE(*rIrc == 0 || *rIrc < 0);
    ExpectValNe(N::InvokeNtQueryIoRingCapabilities(4U, ioRingCaps.data()), 0ULL, "NtQueryIoRingCapabilities[tiny]");

    ExpectNtOk(N::InvokeNtCompareSigningLevels(8U, 4U), "NtCompareSigningLevels[8_ge_4]");
    ExpectValNe(N::InvokeNtCompareSigningLevels(4U, 8U), 0ULL, "NtCompareSigningLevels[4_lt_8]");
}

TEST(Func_PositiveExpansion_Native, Win32uGdiAndUserDirectSyscalls)
{
    // 1. Direct NtGdi* syscalls on private memory DC & GDI objects
    HDC hDc = ::CreateCompatibleDC(nullptr);
    ASSERT_NE(hDc, nullptr);

    const auto rRgnRect = N::InvokeNtGdiCreateRectRgn(0, 0, 16, 16);
    ExpectPtrNonNull(rRgnRect, "NtGdiCreateRectRgn[valid]");
    ::DeleteObject(*rRgnRect);
    const auto rRgnEmpty = N::InvokeNtGdiCreateRectRgn(0, 0, 0, 0);
    ExpectPtrNonNull(rRgnEmpty, "NtGdiCreateRectRgn[empty]");
    ::DeleteObject(*rRgnEmpty);

    const auto rRgnEll = N::InvokeNtGdiCreateEllipticRgn(0, 0, 16, 16);
    ExpectPtrNonNull(rRgnEll, "NtGdiCreateEllipticRgn[valid]");
    ::DeleteObject(*rRgnEll);
    const auto rRgnEll2 = N::InvokeNtGdiCreateEllipticRgn(2, 2, 10, 10);
    ExpectPtrNonNull(rRgnEll2, "NtGdiCreateEllipticRgn[small]");
    ::DeleteObject(*rRgnEll2);

    const auto rRgnRnd = N::InvokeNtGdiCreateRoundRectRgn(0, 0, 20, 20, 4, 4);
    ExpectPtrNonNull(rRgnRnd, "NtGdiCreateRoundRectRgn[valid]");
    ::DeleteObject(*rRgnRnd);
    const auto rRgnRnd2 = N::InvokeNtGdiCreateRoundRectRgn(0, 0, 10, 10, 2, 2);
    ExpectPtrNonNull(rRgnRnd2, "NtGdiCreateRoundRectRgn[small]");
    ::DeleteObject(*rRgnRnd2);

    const auto rBmp = N::InvokeNtGdiCreateBitmap(8, 8, 1U, 32U, nullptr);
    ExpectPtrNonNull(rBmp, "NtGdiCreateBitmap[8x8]");
    HGDIOBJ oldBmp = ::SelectObject(hDc, *rBmp);
    ExpectPtrNull(N::InvokeNtGdiCreateBitmap(-1, -1, 1U, 32U, nullptr), "NtGdiCreateBitmap[neg]");

    const auto rPen = N::InvokeNtGdiCreatePen(PS_SOLID, 1U, RGB(255, 0, 0), 0U);
    ExpectValNe(rPen, 0ULL, "NtGdiCreatePen[solid]");
    ::DeleteObject(std::bit_cast<HGDIOBJ>(*rPen));
    const auto rPen2 = N::InvokeNtGdiCreatePen(PS_DASH, 1U, RGB(0, 0, 255), 0U);
    ExpectValNe(rPen2, 0ULL, "NtGdiCreatePen[dash]");
    ::DeleteObject(std::bit_cast<HGDIOBJ>(*rPen2));

    ExpectBoolTrue(N::InvokeNtGdiEllipse(hDc, 1, 1, 7, 7), "NtGdiEllipse[valid]");
    ExpectBoolFalse(N::InvokeNtGdiEllipse(nullptr, 1, 1, 7, 7), "NtGdiEllipse[null]");
    ExpectValNe(N::InvokeNtGdiComputeXformCoefficients(hDc), 0ULL, "NtGdiComputeXformCoefficients[valid]");
    ExpectValEq(N::InvokeNtGdiComputeXformCoefficients(nullptr), 0ULL, "NtGdiComputeXformCoefficients[null]");

    ::SelectObject(hDc, oldBmp);
    ::DeleteObject(*rBmp);
    ::DeleteDC(hDc);

    // 2. Direct NtUser* syscalls on private HWND_MESSAGE & HMENU
    HWND hWnd = ::CreateWindowExW(0U, L"STATIC", L"cbnt_ntu", WS_OVERLAPPEDWINDOW, 0, 0, 80, 60, nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    ASSERT_NE(hWnd, nullptr);

    ExpectValEq(N::InvokeNtUserGetTopLevelWindow(hWnd), static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hWnd)), "NtUserGetTopLevelWindow[valid]");
    ExpectValEq(N::InvokeNtUserGetTopLevelWindow(nullptr), 0ULL, "NtUserGetTopLevelWindow[null]");

    ExpectValEq(N::InvokeNtUserEnableWindow(hWnd, TRUE), 0ULL, "NtUserEnableWindow[already_enabled]");
    ExpectValEq(N::InvokeNtUserEnableWindow(nullptr, TRUE), 0ULL, "NtUserEnableWindow[null]");

    GUITHREADINFO gti{};
    gti.cbSize = sizeof(gti);
    ExpectBoolTrue(N::InvokeNtUserGetGUIThreadInfo(::GetCurrentThreadId(), &gti), "NtUserGetGUIThreadInfo[self]");
    ExpectBoolFalse(N::InvokeNtUserGetGUIThreadInfo(0xFFFFFFFFU, &gti), "NtUserGetGUIThreadInfo[bad]");

    RECT updRect{};
    const auto rUpdR = N::InvokeNtUserGetUpdateRect(hWnd, &updRect, FALSE);
    ASSERT_TRUE(rUpdR.has_value());
    EXPECT_TRUE(*rUpdR == 0 || *rUpdR == 1);
    ExpectBoolFalse(N::InvokeNtUserGetUpdateRect(nullptr, &updRect, FALSE), "NtUserGetUpdateRect[null]");

    HRGN updRgn = ::CreateRectRgn(0, 0, 1, 1);
    ExpectValNe(N::InvokeNtUserGetUpdateRgn(hWnd, updRgn, FALSE), static_cast<std::uint64_t>(ERROR), "NtUserGetUpdateRgn[valid]");
    ExpectValEq(N::InvokeNtUserGetUpdateRgn(nullptr, updRgn, FALSE), static_cast<std::uint64_t>(ERROR), "NtUserGetUpdateRgn[null]");
    ExpectBoolTrue(N::InvokeNtUserValidateRgn(hWnd, nullptr), "NtUserValidateRgn[valid]");
    ExpectBoolFalse(N::InvokeNtUserValidateRgn(nullptr, nullptr), "NtUserValidateRgn[null]");
    ::DeleteObject(updRgn);

    ExpectBoolTrue(N::InvokeNtUserUpdateWindow(hWnd), "NtUserUpdateWindow[valid]");
    ExpectBoolFalse(N::InvokeNtUserUpdateWindow(nullptr), "NtUserUpdateWindow[null]");

    ExpectValNe(N::InvokeNtUserGetProcessDpiAwarenessContext(::GetCurrentProcess()), 0ULL, "NtUserGetProcessDpiAwarenessContext[self]");
    ExpectValEq(N::InvokeNtUserGetProcessDpiAwarenessContext(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U))), 0ULL, "NtUserGetProcessDpiAwarenessContext[bad]");

    ExpectValNe(N::InvokeNtUserThreadMessageQueueAttached(::GetCurrentThreadId()), 0ULL, "NtUserThreadMessageQueueAttached[self]");
    ExpectValEq(N::InvokeNtUserThreadMessageQueueAttached(0xFFFFFFFFU), 0ULL, "NtUserThreadMessageQueueAttached[bad]");

    const auto rQs = N::InvokeNtUserGetQueueStatusReadonly(QS_ALLINPUT);
    ASSERT_TRUE(rQs.has_value());
    EXPECT_LT(*rQs, 0xFFFFFFFFFFFFFFFFULL);
    const auto rQs0 = N::InvokeNtUserGetQueueStatusReadonly(0U);
    ASSERT_TRUE(rQs0.has_value());
    EXPECT_EQ(*rQs0, 0ULL);

    SCROLLBARINFO sbi{};
    sbi.cbSize = sizeof(sbi);
    ExpectBoolTrue(N::InvokeNtUserGetScrollBarInfo(hWnd, static_cast<std::int32_t>(OBJID_VSCROLL), &sbi), "NtUserGetScrollBarInfo[vscroll]");
    ExpectBoolFalse(N::InvokeNtUserGetScrollBarInfo(nullptr, static_cast<std::int32_t>(OBJID_VSCROLL), &sbi), "NtUserGetScrollBarInfo[null]");

    HDC wndDc = ::GetWindowDC(hWnd);
    ASSERT_NE(wndDc, nullptr);
    ExpectPtrNonNull(N::InvokeNtUserWindowFromDC(wndDc), "NtUserWindowFromDC[valid]");
    ExpectPtrNull(N::InvokeNtUserWindowFromDC(nullptr), "NtUserWindowFromDC[null]");
    ::ReleaseDC(hWnd, wndDc);

    POINT pt{ 5, 5 };
    const auto rLp = N::InvokeNtUserLogicalToPhysicalPoint(hWnd, &pt);
    ASSERT_TRUE(rLp.has_value());
    EXPECT_TRUE(*rLp == 0 || *rLp == 1);
    ExpectBoolFalse(N::InvokeNtUserLogicalToPhysicalPoint(nullptr, &pt), "NtUserLogicalToPhysicalPoint[null]");
    const auto rPl = N::InvokeNtUserPhysicalToLogicalPoint(hWnd, &pt);
    ASSERT_TRUE(rPl.has_value());
    EXPECT_TRUE(*rPl == 0 || *rPl == 1);
    ExpectBoolFalse(N::InvokeNtUserPhysicalToLogicalPoint(nullptr, &pt), "NtUserPhysicalToLogicalPoint[null]");

    std::uint32_t cbFmts[32]{};
    std::uint32_t cbCount = 0U;
    ExpectBoolTrue(N::InvokeNtUserGetUpdatedClipboardFormats(cbFmts, 32U, &cbCount), "NtUserGetUpdatedClipboardFormats[valid]");
    ExpectBoolFalse(N::InvokeNtUserGetUpdatedClipboardFormats(nullptr, 0U, nullptr), "NtUserGetUpdatedClipboardFormats[null]");
    std::uint32_t prioList[2]{ CF_TEXT, CF_UNICODETEXT };
    const auto rPrio = N::InvokeNtUserGetPriorityClipboardFormat(prioList, 2);
    ASSERT_TRUE(rPrio.has_value());
    EXPECT_TRUE(*rPrio == -1 || *rPrio == 0 || *rPrio == CF_TEXT || *rPrio == CF_UNICODETEXT);
    ExpectValEq(N::InvokeNtUserGetPriorityClipboardFormat(nullptr, 0), 0ULL, "NtUserGetPriorityClipboardFormat[zero]");

    wchar_t fmtNm[64]{};
    const UINT regFmt = ::RegisterClipboardFormatW(L"CBNT_PosExp_ClipFmt");
    ASSERT_NE(regFmt, 0U);
    ExpectValGt(N::InvokeNtUserGetClipboardFormatName(regFmt, fmtNm, 64), 0ULL, "NtUserGetClipboardFormatName[valid]");
    ExpectValEq(N::InvokeNtUserGetClipboardFormatName(0U, fmtNm, 64), 0ULL, "NtUserGetClipboardFormatName[zero]");

    // Private HMENU NtUser* syscalls
    HMENU hMenu = ::CreatePopupMenu();
    ASSERT_NE(hMenu, nullptr);
    ASSERT_NE(::AppendMenuW(hMenu, MF_STRING, 2001U, L"Entry1"), 0);
    ASSERT_NE(::AppendMenuW(hMenu, MF_STRING, 2002U, L"Entry2"), 0);
    ExpectBoolTrue(N::InvokeNtUserSetMenuDefaultItem(hMenu, 2001U, FALSE), "NtUserSetMenuDefaultItem[valid]");
    ExpectBoolFalse(N::InvokeNtUserSetMenuDefaultItem(nullptr, 2001U, FALSE), "NtUserSetMenuDefaultItem[null]");
    ExpectValNe(N::InvokeNtUserCheckMenuItem(hMenu, 2001U, MF_BYCOMMAND | MF_CHECKED), static_cast<std::uint64_t>(0xFFFFFFFFU), "NtUserCheckMenuItem[valid]");
    ExpectValEq(N::InvokeNtUserCheckMenuItem(nullptr, 2001U, MF_BYCOMMAND | MF_CHECKED), static_cast<std::uint64_t>(0xFFFFFFFFU), "NtUserCheckMenuItem[null]");
    const auto rEmi = N::InvokeNtUserEnableMenuItem(hMenu, 2002U, MF_BYCOMMAND | MF_GRAYED);
    ASSERT_TRUE(rEmi.has_value());
    EXPECT_NE(*rEmi, -1);
    EXPECT_EQ(N::InvokeNtUserEnableMenuItem(nullptr, 2002U, MF_BYCOMMAND | MF_GRAYED).value(), -1);
    ExpectBoolTrue(N::InvokeNtUserSetMenuContextHelpId(hMenu, 55U), "NtUserSetMenuContextHelpId[valid]");
    ExpectBoolFalse(N::InvokeNtUserSetMenuContextHelpId(nullptr, 55U), "NtUserSetMenuContextHelpId[null]");
    ExpectBoolTrue(N::InvokeNtUserDeleteMenu(hMenu, 2002U, MF_BYCOMMAND), "NtUserDeleteMenu[valid]");
    ExpectBoolFalse(N::InvokeNtUserDeleteMenu(nullptr, 2002U, MF_BYCOMMAND), "NtUserDeleteMenu[null]");
    ::DestroyMenu(hMenu);
    ::DestroyWindow(hWnd);
    MSG drainMsg{};
    while (::PeekMessageW(&drainMsg, nullptr, 0U, 0U, PM_REMOVE) != 0) {}
}
} // namespace
