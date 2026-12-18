/// @file FuncRaii_UcrtBase_CoreAndStrings.cpp
/// @brief Strongly-typed C++23 RAII functional coverage for `ucrtbase.dll` math, bit-ops,
///        IEEE-754 scaling, time/date/timezone, CRT buffered & low-level file I/O, path &
///        DLL helpers, data exports, and child-isolated EH/NLG/setjmp/system-time boundaries.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <Layers/UcrtBaseExports.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <fcntl.h>
#include <io.h>
#include <locale.h>
#include <string>
#include <vector>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ChildOutcomeTracker;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

// ============================================================================
// RAII Helpers (zero locale, CRT fd, or DLL leaks)
// ============================================================================

class ScopedCrtLocale final
{
public:
    explicit ScopedCrtLocale(const char* name = "C") noexcept
        : m_loc(::_create_locale(LC_ALL, name))
    {
    }

    ScopedCrtLocale(const ScopedCrtLocale&) = delete;
    ScopedCrtLocale& operator=(const ScopedCrtLocale&) = delete;

    ~ScopedCrtLocale() noexcept
    {
        if (m_loc != nullptr)
        {
            ::_free_locale(m_loc);
        }
    }

    [[nodiscard]] _locale_t Get() const noexcept { return m_loc; }
    [[nodiscard]] bool Valid() const noexcept { return m_loc != nullptr; }

private:
    _locale_t m_loc{ nullptr };
};

class ScopedCrtFd final
{
public:
    explicit ScopedCrtFd(std::int32_t fd) noexcept : m_fd(fd) {}
    ScopedCrtFd(const ScopedCrtFd&) = delete;
    ScopedCrtFd& operator=(const ScopedCrtFd&) = delete;

    ~ScopedCrtFd() noexcept
    {
        if (m_fd >= 0)
        {
            ::_close(m_fd);
        }
    }

    [[nodiscard]] std::int32_t Get() const noexcept { return m_fd; }
    [[nodiscard]] bool Valid() const noexcept { return m_fd >= 0; }

private:
    std::int32_t m_fd{ -1 };
};

void* __cdecl UndNameAlloc(std::size_t bytes)
{
    return std::malloc(bytes);
}

void __cdecl UndNameFree(void* ptr)
{
    std::free(ptr);
}

std::tm MakeUtc2026Tm() noexcept
{
    std::tm tmVal{};
    tmVal.tm_year = 126; // 2026
    tmVal.tm_mon = 0;    // Jan
    tmVal.tm_mday = 15;
    tmVal.tm_hour = 12;
    tmVal.tm_min = 30;
    tmVal.tm_sec = 45;
    tmVal.tm_wday = 4;
    tmVal.tm_yday = 14;
    return tmVal;
}

// ============================================================================
// Child-isolated worker for EH/NLG/setjmp/FP-filter/stack-reset/setsystime
// ============================================================================

int ChildRunUcrtEhSetjmpAndRestrictedApis()
{
    Fix::ScopedRestrictedThreadToken restricted;
    ChildOutcomeTracker v;
    v.VerifyCond(restricted.Active(), "ScopedRestrictedThreadToken[ucrt]");

    // D0: __intrinsic_setjmp (>= 2 live flows on both x64 and Win32)
    alignas(16) std::array<std::uint8_t, 256U> jb1{};
    alignas(16) std::array<std::uint8_t, 256U> jb2{};
    v.VerifyEq(UCRT::Invoke_intrinsic_setjmp(jb1.data(), nullptr), 0, "__intrinsic_setjmp[jb1]");
    v.VerifyEq(UCRT::Invoke_intrinsic_setjmp(jb2.data(), nullptr), 0, "__intrinsic_setjmp[jb2]");

    // D0 + X64ONLY: __intrinsic_setjmpex (>= 2 live flows on x64; ExportNotFound on Win32)
#if defined(_M_X64)
    alignas(16) std::array<std::uint8_t, 256U> jbEx1{};
    alignas(16) std::array<std::uint8_t, 256U> jbEx2{};
    v.VerifyEq(UCRT::Invoke_intrinsic_setjmpex(jbEx1.data(), nullptr), 0, "__intrinsic_setjmpex[jb1]");
    v.VerifyEq(UCRT::Invoke_intrinsic_setjmpex(jbEx2.data(), nullptr), 0, "__intrinsic_setjmpex[jb2]");

    // X64ONLY: __NLG_Dispatch2 & __NLG_Return2
    std::array<std::uint8_t, 64> nlgTarget{};
    std::array<std::uint8_t, 64> nlgFrame{};
    v.VerifyVoid(UCRT::Invoke_NLG_Dispatch2(nlgTarget.data(), nlgFrame.data(), 0U), "__NLG_Dispatch2[c0]");
    v.VerifyVoid(UCRT::Invoke_NLG_Dispatch2(nlgTarget.data(), nlgFrame.data(), 1U), "__NLG_Dispatch2[c1]");
    v.VerifyVoid(UCRT::Invoke_NLG_Return2(), "__NLG_Return2[idempotent]");
#else
    const auto rJmpEx = UCRT::Resolve_intrinsic_setjmpex();
    v.VerifyCond(!rJmpEx.has_value() && rJmpEx.error().code == CbNt::LoadErrorCode::ExportNotFound, "__intrinsic_setjmpex[x86_not_found]");
    const auto rNlgD = UCRT::Resolve_NLG_Dispatch2();
    v.VerifyCond(!rNlgD.has_value() && rNlgD.error().code == CbNt::LoadErrorCode::ExportNotFound, "__NLG_Dispatch2[x86_not_found]");
    const auto rNlgR = UCRT::Resolve_NLG_Return2();
    v.VerifyCond(!rNlgR.has_value() && rNlgR.error().code == CbNt::LoadErrorCode::ExportNotFound, "__NLG_Return2[x86_not_found]");
#endif

    // EH / RTTI / lconv / fpieee / stack guard reset
    alignas(8) std::array<std::uint8_t, 128> ehRec{};
    v.VerifyEq(UCRT::Invoke_IsExceptionObjectToBeDestroyed(ehRec.data()), 1, "_IsExceptionObjectToBeDestroyed[zero_rec]");
    v.VerifyEq(UCRT::Invoke_CxxDetectRethrow(nullptr), 0, "__CxxDetectRethrow[null]");
    v.VerifyVoid(UCRT::Invoke_DestructExceptionObject(ehRec.data(), 0U), "__DestructExceptionObject[zero]");
    v.VerifyNull(UCRT::Invoke_RTCastToVoid(nullptr), "__RTCastToVoid[null]");
    v.VerifyEq(UCRT::Invoke_initialize_lconv_for_unsigned_char(), 0, "__initialize_lconv_for_unsigned_char");

    alignas(8) std::array<std::uint8_t, 128> fpExc{};
    v.VerifyEq(UCRT::Invoke_fpieee_flt(0U, fpExc.data(), nullptr), 0, "_fpieee_flt[non_fp_exc]");

    v.VerifyEq(UCRT::Invoke_resetstkoflw(), 1, "_resetstkoflw[live]");
    v.VerifyEq(UCRT::Invoke_o_resetstkoflw(), 1, "_o__resetstkoflw[live]");

    // _setsystime / _o__setsystime under Low-IL with zeroed invalid tm -> ERROR_INVALID_PARAMETER (0x57)
    std::tm invalidTm{};
    v.VerifyWin32Err(UCRT::Invoke_setsystime(&invalidTm, 0U), "_setsystime[invalid_tm]");
    v.VerifyWin32Err(UCRT::Invoke_o_setsystime(&invalidTm, 0U), "_o__setsystime[invalid_tm]");

    // __unDName / __unDNameEx live demangle into stack buffer + null boundary
    std::array<char, 128> undBuf{};
    const auto und1 = UCRT::Invoke_unDName(
        undBuf.data(), "?CbntUcrtSym@@YAHXZ", static_cast<std::int32_t>(undBuf.size()),
        std::bit_cast<void*>(&UndNameAlloc), std::bit_cast<void*>(&UndNameFree), 0U);
    v.VerifyCond(und1.has_value() && *und1 != nullptr && std::strstr(*und1, "CbntUcrtSym") != nullptr, "__unDName[live]");
    v.VerifyNull(UCRT::Invoke_unDName(nullptr, nullptr, 0, nullptr, nullptr, 0U), "__unDName[null]");

    std::array<char, 128> undBufEx{};
    const auto und2 = UCRT::Invoke_unDNameEx(
        undBufEx.data(), "?CbntUcrtSym@@YAHXZ", static_cast<std::int32_t>(undBufEx.size()),
        std::bit_cast<void*>(&UndNameAlloc), std::bit_cast<void*>(&UndNameFree), nullptr, 0U);
    v.VerifyCond(und2.has_value() && *und2 != nullptr && std::strstr(*und2, "CbntUcrtSym") != nullptr, "__unDNameEx[live]");
    v.VerifyNull(UCRT::Invoke_unDNameEx(nullptr, nullptr, 0, nullptr, nullptr, nullptr, 0U), "__unDNameEx[null]");

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar kRegUcrtEhSetjmp(
    "raii_ucrt_eh_setjmp_sys",
    &ChildRunUcrtEhSetjmpAndRestrictedApis);

template <std::size_t N>
void CopyAsciiToU8(std::array<std::uint8_t, N>& dst, const char* src) noexcept
{
    dst.fill(0U);
    std::size_t i = 0U;
    while (src[i] != '\0' && (i + 1U) < N)
    {
        dst[i] = static_cast<std::uint8_t>(src[i]);
        ++i;
    }
    dst[i] = 0U;
}

template <std::size_t N>
void CopyAsciiToChar(std::array<char, N>& dst, const char* src) noexcept
{
    dst.fill('\0');
    std::size_t i = 0U;
    while (src[i] != '\0' && (i + 1U) < N)
    {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

template <std::size_t N>
void CopyWide(std::array<wchar_t, N>& dst, const wchar_t* src) noexcept
{
    dst.fill(L'\0');
    std::size_t i = 0U;
    while (src[i] != L'\0' && (i + 1U) < N)
    {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = L'\0';
}

} // namespace

// ============================================================================
// 1. Math, Bit-Ops, Bessel Functions, IEEE-754 Scaling, Rand & Swab
// ============================================================================
TEST(Func_Raii_UcrtBase, MathBitOpsBesselAndIeeeScaling)
{
    // Exact integer & byte/bit intrinsics
    ExpectValEq(UCRT::Invoke_abs64(-123456789012LL), 123456789012LL, "_abs64[neg]");
    ExpectValEq(UCRT::Invokeimaxabs(-9876543210LL), 9876543210LL, "imaxabs[neg]");
    ExpectValEq(UCRT::Invokelabs(-4242), 4242, "labs[neg]");

    ExpectValEq(UCRT::Invoke_byteswap_ushort(0x1234U), 0x3412U, "_byteswap_ushort[live]");
    ExpectValEq(UCRT::Invoke_byteswap_ulong(0x12345678U), 0x78563412U, "_byteswap_ulong[live]");
    ExpectValEq(UCRT::Invoke_byteswap_uint64(0x0123456789ABCDEFULL), 0xEFCDAB8967452301ULL, "_byteswap_uint64[live]");

    ExpectValEq(UCRT::Invoke_rotl(0x80000001U, 1), 0x00000003U, "_rotl[live]");
    ExpectValEq(UCRT::Invoke_rotr(0x00000003U, 1), 0x80000001U, "_rotr[live]");
    ExpectValEq(UCRT::Invoke_lrotl(0x80000001U, 1), 0x00000003U, "_lrotl[live]");
    ExpectValEq(UCRT::Invoke_lrotr(0x00000003U, 1), 0x80000001U, "_lrotr[live]");
    ExpectValEq(UCRT::Invoke_rotl64(0x8000000000000001ULL, 1), 0x0000000000000003ULL, "_rotl64[live]");
    ExpectValEq(UCRT::Invoke_rotr64(0x0000000000000003ULL, 1), 0x8000000000000001ULL, "_rotr64[live]");

    // Bessel functions (_j0/_j1/_y0/_y1 + _o_* variants)
    const auto rJ0 = UCRT::Invoke_j0(1.0);
    ASSERT_TRUE(rJ0.has_value());
    EXPECT_NEAR(*rJ0, 0.7651976865579666, 1e-6);

    const auto rJ1 = UCRT::Invoke_j1(1.0);
    ASSERT_TRUE(rJ1.has_value());
    EXPECT_NEAR(*rJ1, 0.44005058574493355, 1e-6);

    const auto rY0 = UCRT::Invoke_y0(1.0);
    ASSERT_TRUE(rY0.has_value());
    EXPECT_NEAR(*rY0, 0.08825696421567696, 1e-6);

    const auto rY1 = UCRT::Invoke_y1(1.0);
    ASSERT_TRUE(rY1.has_value());
    EXPECT_NEAR(*rY1, -0.7812128213002887, 1e-6);

    const auto rOJ0 = UCRT::Invoke_o_j0(0.5);
    ASSERT_TRUE(rOJ0.has_value());
    EXPECT_NEAR(*rOJ0, 0.9384698072408129, 1e-6);

    const auto rOJ1 = UCRT::Invoke_o_j1(0.5);
    ASSERT_TRUE(rOJ1.has_value());
    EXPECT_NEAR(*rOJ1, 0.24226845767487384, 1e-6);

    const auto rOY0 = UCRT::Invoke_o_y0(1.0);
    ASSERT_TRUE(rOY0.has_value());
    EXPECT_NEAR(*rOY0, 0.08825696421567696, 1e-6);

    const auto rOY1 = UCRT::Invoke_o_y1(1.0);
    ASSERT_TRUE(rOY1.has_value());
    EXPECT_NEAR(*rOY1, -0.7812128213002887, 1e-6);

    // IEEE-754 internal fraction/scaling helpers (_d_int/_dscale/_fd_int/_fdscale/_ld_int/_ldscale + _o_*)
    double dVal = 3.5;
    ExpectValNe(UCRT::Invoke_d_int(&dVal, 0), static_cast<std::int16_t>(0), "_d_int[3.5]");
    EXPECT_DOUBLE_EQ(dVal, 3.0);
    ExpectValNe(UCRT::Invoke_dscale(&dVal, 2), static_cast<std::int16_t>(0), "_dscale[3.0*4]");
    EXPECT_DOUBLE_EQ(dVal, 12.0);

    float fVal = 3.5F;
    ExpectValNe(UCRT::Invoke_fd_int(&fVal, 0), static_cast<std::int16_t>(0), "_fd_int[3.5f]");
    EXPECT_FLOAT_EQ(fVal, 3.0F);
    ExpectValNe(UCRT::Invoke_fdscale(&fVal, 2), static_cast<std::int16_t>(0), "_fdscale[3.0f*4]");
    EXPECT_FLOAT_EQ(fVal, 12.0F);

    double ldVal = 5.5;
    ExpectValNe(UCRT::Invoke_ld_int(&ldVal, 0), static_cast<std::int16_t>(0), "_ld_int[5.5]");
    EXPECT_DOUBLE_EQ(ldVal, 5.0);
    ExpectValNe(UCRT::Invoke_ldscale(&ldVal, 1), static_cast<std::int16_t>(0), "_ldscale[5.0*2]");
    EXPECT_DOUBLE_EQ(ldVal, 10.0);

    double odVal = 7.25;
    ExpectValNe(UCRT::Invoke_o_d_int(&odVal, 0), static_cast<std::int16_t>(0), "_o__d_int[7.25]");
    EXPECT_DOUBLE_EQ(odVal, 7.0);
    ExpectValNe(UCRT::Invoke_o_dscale(&odVal, 1), static_cast<std::int16_t>(0), "_o__dscale[7.0*2]");
    EXPECT_DOUBLE_EQ(odVal, 14.0);

    float ofVal = 7.25F;
    ExpectValNe(UCRT::Invoke_o_fd_int(&ofVal, 0), static_cast<std::int16_t>(0), "_o__fd_int[7.25f]");
    EXPECT_FLOAT_EQ(ofVal, 7.0F);
    ExpectValNe(UCRT::Invoke_o_fdscale(&ofVal, 1), static_cast<std::int16_t>(0), "_o__fdscale[7.0f*2]");
    EXPECT_FLOAT_EQ(ofVal, 14.0F);

    double oldVal = 9.5;
    ExpectValNe(UCRT::Invoke_o_ld_int(&oldVal, 0), static_cast<std::int16_t>(0), "_o__ld_int[9.5]");
    EXPECT_DOUBLE_EQ(oldVal, 9.0);
    ExpectValNe(UCRT::Invoke_o_ldscale(&oldVal, 1), static_cast<std::int16_t>(0), "_o__ldscale[9.0*2]");
    EXPECT_DOUBLE_EQ(oldVal, 18.0);

    // Cryptographic rand_s & byte-pair _swab / _o__swab
    std::uint32_t rndVal = 0U;
    ExpectValEq(UCRT::Invoke_o_rand_s(&rndVal), 0, "_o_rand_s[live]");

    std::array<char, 8> swSrc{ 'A', 'B', 'C', 'D', '\0' };
    std::array<char, 8> swDst{};
    ExpectVoidOk(UCRT::Invoke_swab(swSrc.data(), swDst.data(), 4), "_swab[4]");
    EXPECT_EQ(swDst[0], 'B');
    EXPECT_EQ(swDst[1], 'A');
    EXPECT_EQ(swDst[2], 'D');
    EXPECT_EQ(swDst[3], 'C');
    std::array<char, 8> swDst2{};
    ExpectVoidOk(UCRT::Invoke_o_swab(swSrc.data(), swDst2.data(), 4), "_o__swab[4]");
    EXPECT_EQ(swDst2[0], 'B');
    EXPECT_EQ(swDst2[1], 'A');
}

// ============================================================================
// 2. Time, Date, Timezone, DiskFree & CRT Global State Getters
// ============================================================================
TEST(Func_Raii_UcrtBase, TimeDateTimezoneAndCrtGetters)
{
    ScopedCrtLocale locC("C");
    ASSERT_TRUE(locC.Valid());

    std::tm tmRef = MakeUtc2026Tm();
    const std::int32_t t32 = 1700000000;
    const std::int64_t t64 = 1768480245LL;

    // Formatting: _Strftime / _Wcsftime / strftime / wcsftime + _o_* & _l variants
    std::array<char, 64> fmtA{};
    ExpectValEq(UCRT::Invoke_Strftime(fmtA.data(), fmtA.size(), "%Y", &tmRef, nullptr), 4U, "_Strftime[live]");
    EXPECT_STREQ(fmtA.data(), "2026");
    ExpectValEq(UCRT::Invoke_Strftime(fmtA.data(), 2U, "%Y-%m-%d", &tmRef, nullptr), 0U, "_Strftime[small]");

    ExpectValEq(UCRT::Invoke_o_Strftime(fmtA.data(), fmtA.size(), "%Y", &tmRef, nullptr), 4U, "_o__Strftime[live]");
    ExpectValEq(UCRT::Invokestrftime(fmtA.data(), fmtA.size(), "%Y", &tmRef), 4U, "strftime[live]");
    ExpectValEq(UCRT::Invoke_o_strftime(fmtA.data(), fmtA.size(), "%Y", &tmRef), 4U, "_o_strftime[live]");
    ExpectValEq(UCRT::Invoke_o_strftime_l(fmtA.data(), fmtA.size(), "%Y", &tmRef, locC.Get()), 4U, "_o__strftime_l[live]");

    std::array<wchar_t, 64> fmtW{};
    ExpectValEq(UCRT::Invoke_Wcsftime(fmtW.data(), fmtW.size(), L"%Y", &tmRef, nullptr), 4U, "_Wcsftime[live]");
    EXPECT_STREQ(fmtW.data(), L"2026");
    ExpectValEq(UCRT::Invoke_Wcsftime(fmtW.data(), 2U, L"%Y-%m-%d", &tmRef, nullptr), 0U, "_Wcsftime[small]");

    ExpectValEq(UCRT::Invoke_o_Wcsftime(fmtW.data(), fmtW.size(), L"%Y", &tmRef, nullptr), 4U, "_o__Wcsftime[live]");
    ExpectValEq(UCRT::Invokewcsftime(fmtW.data(), fmtW.size(), L"%Y", &tmRef), 4U, "wcsftime[live]");
    ExpectValEq(UCRT::Invoke_o_wcsftime(fmtW.data(), fmtW.size(), L"%Y", &tmRef), 4U, "_o_wcsftime[live]");
    ExpectValEq(UCRT::Invoke_o_wcsftime_l(fmtW.data(), fmtW.size(), L"%Y", &tmRef, locC.Get()), 4U, "_o__wcsftime_l[live]");

    // gmtime / localtime / mktime / mkgmtime / ctime / asctime (32 & 64 + _o_*)
    std::tm outTm{};
    ExpectValEq(UCRT::Invoke_gmtime32_s(&outTm, &t32), 0, "_gmtime32_s[live]");
    ExpectValEq(UCRT::Invoke_gmtime64_s(&outTm, &t64), 0, "_gmtime64_s[live]");
    ExpectValEq(UCRT::Invoke_localtime32_s(&outTm, &t32), 0, "_localtime32_s[live]");
    ExpectValEq(UCRT::Invoke_localtime64_s(&outTm, &t64), 0, "_localtime64_s[live]");

    ExpectValEq(UCRT::Invoke_o_gmtime32_s(&outTm, &t32), 0, "_o__gmtime32_s[live]");
    ExpectValEq(UCRT::Invoke_o_gmtime64_s(&outTm, &t64), 0, "_o__gmtime64_s[live]");
    ExpectValEq(UCRT::Invoke_o_localtime32_s(&outTm, &t32), 0, "_o__localtime32_s[live]");
    ExpectValEq(UCRT::Invoke_o_localtime64_s(&outTm, &t64), 0, "_o__localtime64_s[live]");

    std::tm mkTm = MakeUtc2026Tm();
    ExpectValNe(UCRT::Invoke_o_mkgmtime32(&mkTm), -1, "_o__mkgmtime32[live]");
    mkTm = MakeUtc2026Tm();
    ExpectValNe(UCRT::Invoke_o_mkgmtime64(&mkTm), -1LL, "_o__mkgmtime64[live]");
    mkTm = MakeUtc2026Tm();
    ExpectValNe(UCRT::Invoke_o_mktime32(&mkTm), -1, "_o__mktime32[live]");
    mkTm = MakeUtc2026Tm();
    ExpectValNe(UCRT::Invoke_o_mktime64(&mkTm), -1LL, "_o__mktime64[live]");

    std::array<char, 64> ctimeA{};
    std::array<wchar_t, 64> ctimeW{};
    ExpectValEq(UCRT::Invoke_o_ctime32_s(ctimeA.data(), ctimeA.size(), &t32), 0, "_o__ctime32_s[live]");
    ExpectValEq(UCRT::Invoke_o_ctime64_s(ctimeA.data(), ctimeA.size(), &t64), 0, "_o__ctime64_s[live]");
    ExpectValEq(UCRT::Invoke_o_wctime32_s(ctimeW.data(), ctimeW.size(), &t32), 0, "_o__wctime32_s[live]");
    ExpectValEq(UCRT::Invoke_o_wctime64_s(ctimeW.data(), ctimeW.size(), &t64), 0, "_o__wctime64_s[live]");

    ExpectPtrNonNull(UCRT::Invoke_o_asctime(&tmRef), "_o_asctime[live]");
    ExpectValEq(UCRT::Invoke_o_asctime_s(ctimeA.data(), ctimeA.size(), &tmRef), 0, "_o_asctime_s[live]");
    ExpectPtrNonNull(UCRT::Invoke_o_wasctime(&tmRef), "_o__wasctime[live]");
    ExpectValEq(UCRT::Invoke_o_wasctime_s(ctimeW.data(), ctimeW.size(), &tmRef), 0, "_o__wasctime_s[live]");

    // ftime & timespec_get (32 & 64 + _o_*)
    alignas(8) std::array<std::uint8_t, 64> timeBuf{};
    ExpectVoidOk(UCRT::Invoke_o_ftime32(timeBuf.data()), "_o__ftime32[live]");
    ExpectValEq(UCRT::Invoke_o_ftime32_s(timeBuf.data()), 0, "_o__ftime32_s[live]");
    ExpectVoidOk(UCRT::Invoke_o_ftime64(timeBuf.data()), "_o__ftime64[live]");
    ExpectValEq(UCRT::Invoke_o_ftime64_s(timeBuf.data()), 0, "_o__ftime64_s[live]");

    ExpectValEq(UCRT::Invoke_timespec32_get(timeBuf.data(), 1 /*TIME_UTC*/), 1, "_timespec32_get[utc]");
    ExpectValEq(UCRT::Invoke_timespec32_get(timeBuf.data(), -1), 0, "_timespec32_get[invalid]");
    ExpectValEq(UCRT::Invoke_timespec64_get(timeBuf.data(), 1), 1, "_timespec64_get[utc]");
    ExpectValEq(UCRT::Invoke_timespec64_get(timeBuf.data(), -1), 0, "_timespec64_get[invalid]");
    ExpectValEq(UCRT::Invoke_o_timespec32_get(timeBuf.data(), 1), 1, "_o__timespec32_get[utc]");
    ExpectValEq(UCRT::Invoke_o_timespec64_get(timeBuf.data(), 1), 1, "_o__timespec64_get[utc]");

    // strdate / strtime (A & W + _o_*)
    std::array<char, 32> dtA{};
    std::array<wchar_t, 32> dtW{};
    ExpectValEq(UCRT::Invoke_strdate_s(dtA.data(), dtA.size()), 0, "_strdate_s[live]");
    ExpectValEq(UCRT::Invoke_strtime_s(dtA.data(), dtA.size()), 0, "_strtime_s[live]");
    ExpectValEq(UCRT::Invoke_wstrdate_s(dtW.data(), dtW.size()), 0, "_wstrdate_s[live]");
    ExpectValEq(UCRT::Invoke_wstrtime_s(dtW.data(), dtW.size()), 0, "_wstrtime_s[live]");
    ExpectValEq(UCRT::Invoke_o_strdate_s(dtA.data(), dtA.size()), 0, "_o__strdate_s[live]");
    ExpectValEq(UCRT::Invoke_o_strtime_s(dtA.data(), dtA.size()), 0, "_o__strtime_s[live]");
    ExpectValEq(UCRT::Invoke_o_wstrdate_s(dtW.data(), dtW.size()), 0, "_o__wstrdate_s[live]");
    ExpectValEq(UCRT::Invoke_o_wstrtime_s(dtW.data(), dtW.size()), 0, "_o__wstrtime_s[live]");

    // Timezone & CRT state getters (two-phase _get_tzname + _o__get_* + _getdiskfree)
    std::size_t tzReqLen = 0U;
    ExpectValEq(UCRT::Invoke_get_tzname(&tzReqLen, nullptr, 0U, 0), 0, "_get_tzname[size_query]");
    ASSERT_GT(tzReqLen, 0U);
    std::array<char, 128> tzBuf{};
    std::size_t tzActual = 0U;
    ExpectValEq(UCRT::Invoke_get_tzname(&tzActual, tzBuf.data(), tzBuf.size(), 0), 0, "_get_tzname[fill]");
    ExpectValEq(UCRT::Invoke_o_get_tzname(&tzActual, tzBuf.data(), tzBuf.size(), 0), 0, "_o__get_tzname[fill]");

    std::int32_t outI32 = 0;
    std::uint32_t outU32 = 0U;
    ExpectValEq(UCRT::Invoke_o_get_daylight(&outI32), 0, "_o__get_daylight[live]");
    ExpectValEq(UCRT::Invoke_o_get_doserrno(&outU32), 0, "_o__get_doserrno[live]");
    ExpectValEq(UCRT::Invoke_o_get_dstbias(&outI32), 0, "_o__get_dstbias[live]");
    ExpectValEq(UCRT::Invoke_o_get_errno(&outI32), 0, "_o__get_errno[live]");
    ExpectValEq(UCRT::Invoke_o_get_fmode(&outI32), 0, "_o__get_fmode[live]");
    ExpectValEq(UCRT::Invoke_o_get_timezone(&outI32), 0, "_o__get_timezone[live]");

    alignas(8) std::array<std::uint8_t, 32> dfBuf{};
    ExpectValEq(UCRT::Invoke_getdiskfree(0U, dfBuf.data()), 0U, "_getdiskfree[cur_drive]");
    ExpectValNe(UCRT::Invoke_getdiskfree(99U, dfBuf.data()), 0U, "_getdiskfree[bad_drive]");
    ExpectValEq(UCRT::Invoke_o_getdiskfree(0U, dfBuf.data()), 0U, "_o__getdiskfree[cur_drive]");
}

// ============================================================================
// 3. Live RAII File I/O, Low-Level FD, Path, DLL Load & Data Exports
// ============================================================================
TEST(Func_Raii_UcrtBase, FileIoLowLevelFdPathsDllsAndDataExports)
{
    Fix::ScopedTempDir td(L"cbnt_raii_ucrt_io");
    ASSERT_TRUE(td.Valid());

    // A. Buffered FILE* stream tests (vbuf outlives ScopedCrtFile!)
    {
        std::array<char, 512> vbuf{};
        Fix::ScopedCrtFile sf(td, L"stream_a.dat", "HelloWorld123456", L"w+b");
        ASSERT_TRUE(sf.Valid());
        FILE* fp = sf.Stream();

        ExpectValEq(UCRT::Invoke_o_setvbuf(fp, vbuf.data(), _IOFBF, vbuf.size()), 0, "_o_setvbuf[iofbf]");
        ExpectValNe(UCRT::Invoke_o_fileno(fp), -1, "_o__fileno[live]");

        const char payload[] = "RAII_UCRT_STREAM";
        ExpectValEq(UCRT::Invoke_fwrite_nolock(payload, 1U, 16U, fp), 16U, "_fwrite_nolock[16]");
        ExpectValEq(UCRT::Invoke_o_fwrite_nolock(payload, 1U, 16U, fp), 16U, "_o__fwrite_nolock[16]");
        ExpectValEq(UCRT::Invoke_o_fwrite(payload, 1U, 16U, fp), 16U, "_o_fwrite[16]");
        ExpectValNe(UCRT::Invoke_o_fputs("LINE\n", fp), EOF, "_o_fputs[live]");
        ExpectValEq(UCRT::Invoke_putc_nolock('Z', fp), 'Z', "_putc_nolock[Z]");
        ExpectValEq(UCRT::Invoke_o_putc_nolock('Y', fp), 'Y', "_o__putc_nolock[Y]");

        ExpectValEq(UCRT::Invoke_fseek_nolock(fp, 0, SEEK_SET), 0, "_fseek_nolock[0]");
        ExpectValEq(UCRT::Invoke_fseeki64_nolock(fp, 0LL, SEEK_SET), 0, "_fseeki64_nolock[0]");
        ExpectValEq(UCRT::Invoke_o_fseek_nolock(fp, 0, SEEK_SET), 0, "_o__fseek_nolock[0]");
        ExpectValEq(UCRT::Invoke_o_fseeki64(fp, 0LL, SEEK_SET), 0, "_o__fseeki64[0]");
        ExpectValEq(UCRT::Invoke_o_fseeki64_nolock(fp, 0LL, SEEK_SET), 0, "_o__fseeki64_nolock[0]");
        ExpectValEq(UCRT::Invoke_o_fseek(fp, 0, SEEK_SET), 0, "_o_fseek[0]");

        std::int64_t fpos = -1LL;
        ExpectValEq(UCRT::Invoke_o_fgetpos(fp, &fpos), 0, "_o_fgetpos[0]");
        EXPECT_EQ(fpos, 0LL);

        std::array<char, 32> rbuf{};
        ExpectValEq(UCRT::Invoke_fread_nolock(rbuf.data(), 1U, 8U, fp), 8U, "_fread_nolock[8]");
        ExpectValEq(UCRT::Invoke_fread_nolock_s(rbuf.data(), rbuf.size(), 1U, 8U, fp), 8U, "_fread_nolock_s[8]");
        ExpectValEq(UCRT::Invoke_o_fread_nolock(rbuf.data(), 1U, 8U, fp), 8U, "_o__fread_nolock[8]");
        ExpectValEq(UCRT::Invoke_o_fread_nolock_s(rbuf.data(), rbuf.size(), 1U, 8U, fp), 8U, "_o__fread_nolock_s[8]");
        ExpectValEq(UCRT::Invoke_o_fread(rbuf.data(), 1U, 8U, fp), 8U, "_o_fread[8]");
        ExpectValEq(UCRT::Invoke_o_fread_s(rbuf.data(), rbuf.size(), 1U, 8U, fp), 8U, "_o_fread_s[8]");
        ExpectValEq(UCRT::Invokefread_s(rbuf.data(), rbuf.size(), 1U, 4U, fp), 4U, "fread_s[4]");

        ExpectValNe(UCRT::Invoke_o_getc_nolock(fp), EOF, "_o__getc_nolock[live]");
        ExpectValEq(UCRT::Invoke_ungetc_nolock('Q', fp), 'Q', "_ungetc_nolock[Q]");
        ExpectValEq(UCRT::Invoke_o_getc_nolock(fp), 'Q', "_o__getc_nolock[Q]");
        ExpectValEq(UCRT::Invoke_o_ungetc_nolock('R', fp), 'R', "_o__ungetc_nolock[R]");

        std::array<char, 64> lineBuf{};
        ExpectPtrNonNull(UCRT::Invoke_o_fgets(lineBuf.data(), static_cast<std::int32_t>(lineBuf.size()), fp), "_o_fgets[live]");
        ExpectValNe(UCRT::Invoke_o_feof(fp), 0, "_o_feof[at_eof]");
        ExpectValEq(UCRT::Invoke_o_fseek(fp, 0, SEEK_SET), 0, "_o_fseek[clear_eof]");
        ExpectValEq(UCRT::Invoke_o_feof(fp), 0, "_o_feof[after_rewind]");
        ExpectValEq(UCRT::Invoke_o_ferror(fp), 0, "_o_ferror[0]");

        char** pBase = nullptr;
        char** pPtr = nullptr;
        std::int32_t* pCnt = nullptr;
        ExpectValEq(UCRT::Invoke_get_stream_buffer_pointers(fp, &pBase, &pPtr, &pCnt), 0, "_get_stream_buffer_pointers[live]");
        ExpectValEq(UCRT::Invoke_o_get_stream_buffer_pointers(fp, &pBase, &pPtr, &pCnt), 0, "_o__get_stream_buffer_pointers[live]");
    }

    // B. Wide FILE* stream tests (putwc/ungetwc/fputws/fgetws)
    {
        Fix::ScopedCrtFile wsf(td, L"stream_w.txt", "", L"w+");
        ASSERT_TRUE(wsf.Valid());
        FILE* wfp = wsf.Stream();
        ExpectValNe(UCRT::Invoke_o_fputws(L"WideLine\n", wfp), -1, "_o_fputws[live]");
        ExpectValEq(UCRT::Invoke_putwc_nolock(L'A', wfp), static_cast<std::uint16_t>(L'A'), "_putwc_nolock[A]");
        ExpectValEq(UCRT::Invoke_o_putwc_nolock(L'B', wfp), static_cast<std::uint16_t>(L'B'), "_o__putwc_nolock[B]");
        ExpectValEq(UCRT::Invoke_o_fseek(wfp, 0, SEEK_SET), 0, "_o_fseek[wide_0]");
        ExpectValEq(UCRT::Invoke_ungetwc_nolock(L'X', wfp), static_cast<std::uint16_t>(L'X'), "_ungetwc_nolock[X]");
        std::array<wchar_t, 64> wline{};
        ExpectPtrNonNull(UCRT::Invoke_o_fgetws(wline.data(), static_cast<std::int32_t>(wline.size()), wfp), "_o_fgetws[live]");
        ExpectValEq(UCRT::Invoke_o_fseek(wfp, 0, SEEK_SET), 0, "_o_fseek[wide_rewind]");
        ExpectValEq(UCRT::Invoke_o_ungetwc_nolock(L'Y', wfp), static_cast<std::uint16_t>(L'Y'), "_o__ungetwc_nolock[Y]");
    }

    // C. Low-level _open_osfhandle / _o__open_osfhandle / _isatty / _lseek / _read / _write / _fstat*
    {
        const std::wstring rawPath = td.ChildPath(L"osf_probe.bin");
        HANDLE hRaw = ::CreateFileW(rawPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        ASSERT_NE(hRaw, INVALID_HANDLE_VALUE);
        const auto fdRes = UCRT::Invoke_open_osfhandle(std::bit_cast<std::intptr_t>(hRaw), _O_RDWR | _O_BINARY);
        ASSERT_TRUE(fdRes.has_value());
        ASSERT_GE(*fdRes, 0);
        ScopedCrtFd scopedFd(*fdRes); // owns both fd and hRaw

        const char bytes[8] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };
        ExpectValEq(UCRT::Invoke_o_write(scopedFd.Get(), bytes, 8U), 8, "_o__write[8]");
        ExpectValEq(UCRT::Invoke_o_lseek(scopedFd.Get(), 0, SEEK_SET), 0, "_o__lseek[0]");
        ExpectValEq(UCRT::Invoke_o_lseeki64(scopedFd.Get(), 0LL, SEEK_SET), 0LL, "_o__lseeki64[0]");

        std::array<char, 8> readBack{};
        ExpectValEq(UCRT::Invoke_o_read(scopedFd.Get(), readBack.data(), 8U), 8, "_o__read[8]");
        EXPECT_EQ(std::memcmp(readBack.data(), bytes, 8U), 0);

        ExpectValEq(UCRT::Invoke_isatty(scopedFd.Get()), 0, "_isatty[file]");
        ExpectValEq(UCRT::Invoke_o_isatty(scopedFd.Get()), 0, "_o__isatty[file]");

        alignas(8) std::array<std::uint8_t, 128> stBuf{};
        ExpectValEq(UCRT::Invoke_o_fstat32(scopedFd.Get(), stBuf.data()), 0, "_o__fstat32[live]");
        ExpectValEq(UCRT::Invoke_o_fstat32i64(scopedFd.Get(), stBuf.data()), 0, "_o__fstat32i64[live]");
        ExpectValEq(UCRT::Invoke_o_fstat64(scopedFd.Get(), stBuf.data()), 0, "_o__fstat64[live]");
        ExpectValEq(UCRT::Invoke_o_fstat64i32(scopedFd.Get(), stBuf.data()), 0, "_o__fstat64i32[live]");

        // Second handle for _o__open_osfhandle
        const std::wstring rawPath2 = td.ChildPath(L"osf_probe2.bin");
        HANDLE hRaw2 = ::CreateFileW(rawPath2.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        ASSERT_NE(hRaw2, INVALID_HANDLE_VALUE);
        const auto fdRes2 = UCRT::Invoke_o_open_osfhandle(std::bit_cast<std::intptr_t>(hRaw2), _O_RDWR | _O_BINARY);
        ASSERT_TRUE(fdRes2.has_value());
        ASSERT_GE(*fdRes2, 0);
        ScopedCrtFd scopedFd2(*fdRes2);
        ExpectValEq(UCRT::Invoke_o_isatty(scopedFd2.Get()), 0, "_o__isatty[file2]");

        // Negative boundary on invalid OS handle
        ExpectValEq(UCRT::Invoke_open_osfhandle(std::bit_cast<std::intptr_t>(INVALID_HANDLE_VALUE), 0), -1, "_open_osfhandle[invalid]");
        ExpectValEq(UCRT::Invoke_o_open_osfhandle(std::bit_cast<std::intptr_t>(INVALID_HANDLE_VALUE), 0), -1, "_o__open_osfhandle[invalid]");
    }

    // D. Path manipulation: _makepath / _splitpath / _fullpath / _mktemp (+ W & _o_* & _s)
    {
        std::array<char, MAX_PATH> pathA{};
        ExpectVoidOk(UCRT::Invoke_makepath(pathA.data(), "C", "\\temp\\", "demo", ".txt"), "_makepath[live]");
        EXPECT_STREQ(pathA.data(), "C:\\temp\\demo.txt");
        ExpectVoidOk(UCRT::Invoke_o_makepath(pathA.data(), "C", "\\temp\\", "demo", ".txt"), "_o__makepath[live]");
        ExpectValEq(UCRT::Invoke_o_makepath_s(pathA.data(), pathA.size(), "C", "\\temp\\", "demo", ".txt"), 0, "_o__makepath_s[live]");

        std::array<char, 8> drvA{};
        std::array<char, 64> dirA{};
        std::array<char, 64> fnA{};
        std::array<char, 16> extA{};
        ExpectVoidOk(UCRT::Invoke_splitpath(pathA.data(), drvA.data(), dirA.data(), fnA.data(), extA.data()), "_splitpath[live]");
        EXPECT_STREQ(fnA.data(), "demo");
        ExpectValEq(UCRT::Invoke_splitpath_s(pathA.data(), drvA.data(), drvA.size(), dirA.data(), dirA.size(), fnA.data(), fnA.size(), extA.data(), extA.size()), 0, "_splitpath_s[live]");
        ExpectVoidOk(UCRT::Invoke_o_splitpath(pathA.data(), drvA.data(), dirA.data(), fnA.data(), extA.data()), "_o__splitpath[live]");
        ExpectValEq(UCRT::Invoke_o_splitpath_s(pathA.data(), drvA.data(), drvA.size(), dirA.data(), dirA.size(), fnA.data(), fnA.size(), extA.data(), extA.size()), 0, "_o__splitpath_s[live]");

        std::array<wchar_t, MAX_PATH> pathW{};
        ExpectVoidOk(UCRT::Invoke_wmakepath(pathW.data(), L"C", L"\\temp\\", L"demo", L".txt"), "_wmakepath[live]");
        EXPECT_STREQ(pathW.data(), L"C:\\temp\\demo.txt");
        ExpectVoidOk(UCRT::Invoke_o_wmakepath(pathW.data(), L"C", L"\\temp\\", L"demo", L".txt"), "_o__wmakepath[live]");
        ExpectValEq(UCRT::Invoke_o_wmakepath_s(pathW.data(), pathW.size(), L"C", L"\\temp\\", L"demo", L".txt"), 0, "_o__wmakepath_s[live]");

        std::array<wchar_t, 8> drvW{};
        std::array<wchar_t, 64> dirW{};
        std::array<wchar_t, 64> fnW{};
        std::array<wchar_t, 16> extW{};
        ExpectVoidOk(UCRT::Invoke_wsplitpath(pathW.data(), drvW.data(), dirW.data(), fnW.data(), extW.data()), "_wsplitpath[live]");
        EXPECT_STREQ(fnW.data(), L"demo");
        ExpectVoidOk(UCRT::Invoke_o_wsplitpath(pathW.data(), drvW.data(), dirW.data(), fnW.data(), extW.data()), "_o__wsplitpath[live]");
        ExpectValEq(UCRT::Invoke_o_wsplitpath_s(pathW.data(), drvW.data(), drvW.size(), dirW.data(), dirW.size(), fnW.data(), fnW.size(), extW.data(), extW.size()), 0, "_o__wsplitpath_s[live]");

        std::array<char, MAX_PATH> fullA{};
        ExpectPtrNonNull(UCRT::Invoke_o_fullpath(fullA.data(), ".", fullA.size()), "_o__fullpath[dot]");
        std::array<wchar_t, MAX_PATH> fullW{};
        ExpectPtrNonNull(UCRT::Invoke_o_wfullpath(fullW.data(), L".", fullW.size()), "_o__wfullpath[dot]");

        std::string tmpA1 = "cbntAXXXXXX";
        ExpectPtrNonNull(UCRT::Invoke_o_mktemp(tmpA1.data()), "_o__mktemp[live]");
        std::string tmpA2 = "cbntBXXXXXX";
        ExpectValEq(UCRT::Invoke_o_mktemp_s(tmpA2.data(), tmpA2.size() + 1U), 0, "_o__mktemp_s[live]");

        std::wstring tmpW1 = L"cbntWXXXXXX";
        ExpectPtrNonNull(UCRT::Invoke_o_wmktemp(tmpW1.data()), "_o__wmktemp[live]");
        std::wstring tmpW2 = L"cbntZXXXXXX";
        ExpectValEq(UCRT::Invoke_o_wmktemp_s(tmpW2.data(), tmpW2.size() + 1U), 0, "_o__wmktemp_s[live]");
    }

    // E. Dynamic DLL load/lookup/unload (_loaddll/_getdllprocaddr/_unloaddll + _o_* variants)
    {
        std::array<char, 32> dllName{ 'k', 'e', 'r', 'n', 'e', 'l', '3', '2', '.', 'd', 'l', 'l', '\0' };
        std::array<char, 32> procName{ 'G', 'e', 't', 'C', 'u', 'r', 'r', 'e', 'n', 't', 'P', 'r', 'o', 'c', 'e', 's', 's', 'I', 'd', '\0' };

        const auto hMod1 = UCRT::Invoke_loaddll(dllName.data());
        ASSERT_TRUE(hMod1.has_value());
        ASSERT_NE(*hMod1, 0);
        ExpectPtrNonNull(UCRT::Invoke_getdllprocaddr(*hMod1, procName.data(), -1), "_getdllprocaddr[live]");
        ExpectValEq(UCRT::Invoke_unloaddll(*hMod1), 0, "_unloaddll[live]");
        ExpectValNe(UCRT::Invoke_unloaddll(0), 0, "_unloaddll[zero]");

        const auto hMod2 = UCRT::Invoke_o_loaddll(dllName.data());
        ASSERT_TRUE(hMod2.has_value());
        ASSERT_NE(*hMod2, 0);
        ExpectPtrNonNull(UCRT::Invoke_o_getdllprocaddr(*hMod2, procName.data(), -1), "_o__getdllprocaddr[live]");
        ExpectValEq(UCRT::Invoke_o_unloaddll(*hMod2), 0, "_o__unloaddll[live]");
        ExpectValNe(UCRT::Invoke_o_unloaddll(0), 0, "_o__unloaddll[zero]");
    }

    // F. CRT Data Exports (Resolve*Data + Resolve*Address)
    {
        const auto dEnv = UCRT::Resolve_dcrt_initial_narrow_environmentData();
        ASSERT_TRUE(dEnv.has_value());
        EXPECT_NE(*dEnv, nullptr);
        const auto aEnv = UCRT::Resolve_dcrt_initial_narrow_environmentAddress();
        ASSERT_TRUE(aEnv.has_value());
        EXPECT_EQ(*aEnv, *dEnv);

        const auto dMbc = UCRT::Resolve_mbcasemapData();
        ASSERT_TRUE(dMbc.has_value());
        EXPECT_NE(*dMbc, nullptr);
        const auto aMbc = UCRT::Resolve_mbcasemapAddress();
        ASSERT_TRUE(aMbc.has_value());
        EXPECT_EQ(*aMbc, *dMbc);

        const auto dWct = UCRT::Resolve_wctypeData();
        ASSERT_TRUE(dWct.has_value());
        EXPECT_NE(*dWct, nullptr);
        const auto aWct = UCRT::Resolve_wctypeAddress();
        ASSERT_TRUE(aWct.has_value());
        EXPECT_EQ(*aWct, *dWct);
    }
}

// ============================================================================
// 4. Child-Isolated EH, NLG, setjmp/setjmpex, FP Filter & System Time Boundary
// ============================================================================
TEST(Func_Raii_UcrtBase, ChildIsolatedEhSetjmpAndRestrictedApis)
{
    const auto res = Fix::RunSelfChildProbe("raii_ucrt_eh_setjmp_sys", 15000U);
    ASSERT_TRUE(res.launched) << "launchErr=" << res.launchError;
    ASSERT_FALSE(res.timedOut);
    EXPECT_EQ(res.exitCode, 0U) << res.output;
}

// ============================================================================
// 1. Narrow & Wide Strings, Memory, Case Conversion, Collation & Error Strings
// ============================================================================
TEST(Func_Raii_UcrtBase, NarrowWideMemoryCollationAndErrors)
{
    ScopedCrtLocale locC("C");
    ASSERT_TRUE(locC.Valid());

    // Bounded counts & memory comparisons/copies
    ExpectValEq(UCRT::Invoke_strncnt("hello", 3U), 3U, "__strncnt[3]");
    ExpectValEq(UCRT::Invoke_strncnt("hi", 10U), 2U, "__strncnt[10]");
    ExpectValEq(UCRT::Invoke_wcsncnt(L"hello", 3U), 3U, "__wcsncnt[3]");
    ExpectValEq(UCRT::Invoke_wcsncnt(L"hi", 10U), 2U, "__wcsncnt[10]");
    ExpectValEq(UCRT::Invokewcsnlen(L"hello", 3U), 3U, "wcsnlen[3]");

    std::array<char, 16> memDst{};
    ExpectPtrNonNull(UCRT::Invoke_memccpy(memDst.data(), "ab:cd", ':', 5U), "_memccpy[hit]");
    ExpectPtrNull(UCRT::Invoke_memccpy(memDst.data(), "abcd", ':', 4U), "_memccpy[miss]");
    ExpectValEq(UCRT::Invoke_memicmp("AbCd", "aBcD", 4U), 0, "_memicmp[eq]");
    ExpectValEq(UCRT::Invoke_memicmp_l("AbCd", "aBcD", 4U, locC.Get()), 0, "_memicmp_l[eq]");
    ExpectValEq(UCRT::Invoke_o_memicmp("AbCd", "aBcD", 4U), 0, "_o__memicmp[eq]");
    ExpectValEq(UCRT::Invoke_o_memicmp_l("AbCd", "aBcD", 4U, locC.Get()), 0, "_o__memicmp_l[eq]");

    // Narrow string comparisons, collation, search, span, copy, cat, case, set & transform
    ExpectValEq(UCRT::Invokestrcoll("alpha", "alpha"), 0, "strcoll[eq]");
    ExpectValEq(UCRT::Invoke_o_strcoll("alpha", "alpha"), 0, "_o_strcoll[eq]");
    ExpectValEq(UCRT::Invoke_o_strcoll_l("alpha", "alpha", locC.Get()), 0, "_o__strcoll_l[eq]");
    ExpectValEq(UCRT::Invoke_stricoll("Alpha", "alpha"), 0, "_stricoll[eq]");
    ExpectValEq(UCRT::Invoke_o_stricoll("Alpha", "alpha"), 0, "_o__stricoll[eq]");
    ExpectValEq(UCRT::Invoke_o_stricoll_l("Alpha", "alpha", locC.Get()), 0, "_o__stricoll_l[eq]");
    ExpectValEq(UCRT::Invoke_o_stricmp("Alpha", "alpha"), 0, "_o__stricmp[eq]");
    ExpectValEq(UCRT::Invoke_o_stricmp_l("Alpha", "alpha", locC.Get()), 0, "_o__stricmp_l[eq]");

    ExpectValEq(UCRT::Invoke_strncoll("alpha1", "alpha2", 5U), 0, "_strncoll[5]");
    ExpectValEq(UCRT::Invoke_strncoll_l("alpha1", "alpha2", 5U, locC.Get()), 0, "_strncoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_strncoll("alpha1", "alpha2", 5U), 0, "_o__strncoll[5]");
    ExpectValEq(UCRT::Invoke_o_strncoll_l("alpha1", "alpha2", 5U, locC.Get()), 0, "_o__strncoll_l[5]");
    ExpectValEq(UCRT::Invoke_strnicmp("Alpha1", "alpha2", 5U), 0, "_strnicmp[5]");
    ExpectValEq(UCRT::Invoke_strnicmp_l("Alpha1", "alpha2", 5U, locC.Get()), 0, "_strnicmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_strnicmp("Alpha1", "alpha2", 5U), 0, "_o__strnicmp[5]");
    ExpectValEq(UCRT::Invoke_o_strnicmp_l("Alpha1", "alpha2", 5U, locC.Get()), 0, "_o__strnicmp_l[5]");
    ExpectValEq(UCRT::Invoke_strnicoll("Alpha1", "alpha2", 5U), 0, "_strnicoll[5]");
    ExpectValEq(UCRT::Invoke_strnicoll_l("Alpha1", "alpha2", 5U, locC.Get()), 0, "_strnicoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_strnicoll("Alpha1", "alpha2", 5U), 0, "_o__strnicoll[5]");
    ExpectValEq(UCRT::Invoke_o_strnicoll_l("Alpha1", "alpha2", 5U, locC.Get()), 0, "_o__strnicoll_l[5]");

    ExpectValEq(UCRT::Invokestrcspn("abcdef", "de"), 3U, "strcspn[3]");
    ExpectValEq(UCRT::Invokestrspn("aaabbb", "a"), 3U, "strspn[3]");
    ExpectPtrNonNull(UCRT::Invokestrpbrk("abcdef", "df"), "strpbrk[hit]");
    ExpectPtrNull(UCRT::Invokestrpbrk("abcdef", "xz"), "strpbrk[miss]");

    std::array<char, 64> bufA{};
    CopyAsciiToChar(bufA, "hi");
    ExpectPtrNonNull(UCRT::Invokestrncat(bufA.data(), "there", 3U), "strncat[3]");
    EXPECT_STREQ(bufA.data(), "hithe");
    CopyAsciiToChar(bufA, "hi");
    ExpectValEq(UCRT::Invokestrncat_s(bufA.data(), bufA.size(), "there", 3U), 0, "strncat_s[3]");
    CopyAsciiToChar(bufA, "hi");
    ExpectValEq(UCRT::Invoke_o_strncat_s(bufA.data(), bufA.size(), "there", 3U), 0, "_o_strncat_s[3]");

    ExpectPtrNonNull(UCRT::Invokestrncpy(bufA.data(), "world", 5U), "strncpy[5]");
    ExpectValEq(UCRT::Invokestrncpy_s(bufA.data(), bufA.size(), "world", 5U), 0, "strncpy_s[5]");
    ExpectValEq(UCRT::Invoke_o_strncpy_s(bufA.data(), bufA.size(), "world", 5U), 0, "_o_strncpy_s[5]");

    CopyAsciiToChar(bufA, "AbCd");
    ExpectValEq(UCRT::Invoke_strlwr_s(bufA.data(), bufA.size()), 0, "_strlwr_s[live]");
    EXPECT_STREQ(bufA.data(), "abcd");
    ExpectValEq(UCRT::Invoke_strupr_s(bufA.data(), bufA.size()), 0, "_strupr_s[live]");
    EXPECT_STREQ(bufA.data(), "ABCD");
    ExpectValEq(UCRT::Invoke_o_strlwr_s(bufA.data(), bufA.size()), 0, "_o__strlwr_s[live]");
    ExpectValEq(UCRT::Invoke_o_strlwr_s_l(bufA.data(), bufA.size(), locC.Get()), 0, "_o__strlwr_s_l[live]");
    ExpectValEq(UCRT::Invoke_o_strupr_s(bufA.data(), bufA.size()), 0, "_o__strupr_s[live]");
    ExpectValEq(UCRT::Invoke_o_strupr_s_l(bufA.data(), bufA.size(), locC.Get()), 0, "_o__strupr_s_l[live]");

    CopyAsciiToChar(bufA, "abcdef");
    ExpectValEq(UCRT::Invoke_strnset_s(bufA.data(), bufA.size(), 'x', 3U), 0, "_strnset_s[3]");
    EXPECT_STREQ(bufA.data(), "xxxdef");
    ExpectValEq(UCRT::Invoke_strset_s(bufA.data(), bufA.size(), 'y'), 0, "_strset_s[y]");
    EXPECT_STREQ(bufA.data(), "yyyyyy");
    CopyAsciiToChar(bufA, "abcdef");
    ExpectValEq(UCRT::Invoke_o_strnset_s(bufA.data(), bufA.size(), 'x', 3U), 0, "_o__strnset_s[3]");
    ExpectValEq(UCRT::Invoke_o_strset_s(bufA.data(), bufA.size(), 'z'), 0, "_o__strset_s[z]");

    // Two-phase strxfrm & _o__strxfrm_l
    const auto xfReqA = UCRT::Invokestrxfrm(nullptr, "hello", 0U);
    ASSERT_TRUE(xfReqA.has_value());
    EXPECT_EQ(*xfReqA, 5U);
    std::vector<char> xfBufA(*xfReqA + 1U, '\0');
    ExpectValEq(UCRT::Invokestrxfrm(xfBufA.data(), "hello", xfBufA.size()), 5U, "strxfrm[fill]");
    ExpectValEq(UCRT::Invoke_o_strxfrm_l(xfBufA.data(), "hello", xfBufA.size(), locC.Get()), 5U, "_o__strxfrm_l[fill]");

    // Error-string formatters (A & W + _o_*)
    std::array<char, 128> errA{};
    std::array<wchar_t, 128> errW{};
    ExpectValEq(UCRT::Invokestrerror_s(errA.data(), errA.size(), 2), 0, "strerror_s[ENOENT]");
    ExpectValEq(UCRT::Invoke_strerror_s(errA.data(), errA.size(), "prefix"), 0, "_strerror_s[prefix]");
    ExpectValEq(UCRT::Invoke_o_strerror_s_Ord1676(errA.data(), errA.size(), 2), 0, "_o_strerror_s[ENOENT]");
    ExpectValEq(UCRT::Invoke_wcserror_s_Ord1904(errW.data(), errW.size(), 2), 0, "_wcserror_s[ENOENT]");
    ExpectValEq(UCRT::Invoke_o_wcserror_s(errW.data(), errW.size(), 2), 0, "_o__wcserror_s[ENOENT]");

    // Wide string comparisons, collation, search, span, copy, cat, case, set, mem & transform
    ExpectValEq(UCRT::Invokewcscoll(L"alpha", L"alpha"), 0, "wcscoll[eq]");
    ExpectValEq(UCRT::Invoke_o_wcscoll(L"alpha", L"alpha"), 0, "_o_wcscoll[eq]");
    ExpectValEq(UCRT::Invoke_o_wcscoll_l(L"alpha", L"alpha", locC.Get()), 0, "_o__wcscoll_l[eq]");
    ExpectValEq(UCRT::Invoke_wcsicoll(L"Alpha", L"alpha"), 0, "_wcsicoll[eq]");
    ExpectValEq(UCRT::Invoke_o_wcsicoll(L"Alpha", L"alpha"), 0, "_o__wcsicoll[eq]");
    ExpectValEq(UCRT::Invoke_o_wcsicoll_l(L"Alpha", L"alpha", locC.Get()), 0, "_o__wcsicoll_l[eq]");
    ExpectValEq(UCRT::Invoke_o_wcsicmp(L"Alpha", L"alpha"), 0, "_o__wcsicmp[eq]");
    ExpectValEq(UCRT::Invoke_o_wcsicmp_l(L"Alpha", L"alpha", locC.Get()), 0, "_o__wcsicmp_l[eq]");

    ExpectValEq(UCRT::Invokewcsncmp(L"alpha1", L"alpha2", 5U), 0, "wcsncmp[5]");
    ExpectValEq(UCRT::Invoke_wcsncoll(L"alpha1", L"alpha2", 5U), 0, "_wcsncoll[5]");
    ExpectValEq(UCRT::Invoke_wcsncoll_l(L"alpha1", L"alpha2", 5U, locC.Get()), 0, "_wcsncoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_wcsncoll(L"alpha1", L"alpha2", 5U), 0, "_o__wcsncoll[5]");
    ExpectValEq(UCRT::Invoke_o_wcsncoll_l(L"alpha1", L"alpha2", 5U, locC.Get()), 0, "_o__wcsncoll_l[5]");
    ExpectValEq(UCRT::Invoke_wcsnicmp(L"Alpha1", L"alpha2", 5U), 0, "_wcsnicmp[5]");
    ExpectValEq(UCRT::Invoke_wcsnicmp_l(L"Alpha1", L"alpha2", 5U, locC.Get()), 0, "_wcsnicmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_wcsnicmp(L"Alpha1", L"alpha2", 5U), 0, "_o__wcsnicmp[5]");
    ExpectValEq(UCRT::Invoke_o_wcsnicmp_l(L"Alpha1", L"alpha2", 5U, locC.Get()), 0, "_o__wcsnicmp_l[5]");
    ExpectValEq(UCRT::Invoke_wcsnicoll(L"Alpha1", L"alpha2", 5U), 0, "_wcsnicoll[5]");
    ExpectValEq(UCRT::Invoke_wcsnicoll_l(L"Alpha1", L"alpha2", 5U, locC.Get()), 0, "_wcsnicoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_wcsnicoll(L"Alpha1", L"alpha2", 5U), 0, "_o__wcsnicoll[5]");
    ExpectValEq(UCRT::Invoke_o_wcsnicoll_l(L"Alpha1", L"alpha2", 5U, locC.Get()), 0, "_o__wcsnicoll_l[5]");

    ExpectPtrNonNull(UCRT::Invokewcschr(L"abcdef", L'd'), "wcschr[hit]");
    ExpectPtrNonNull(UCRT::Invokewcsrchr(L"abcbef", L'b'), "wcsrchr[hit]");
    ExpectPtrNonNull(UCRT::Invokewcspbrk(L"abcdef", L"df"), "wcspbrk[hit]");
    ExpectValEq(UCRT::Invokewcscspn(L"abcdef", L"de"), 3U, "wcscspn[3]");
    ExpectValEq(UCRT::Invokewcsspn(L"aaabbb", L"a"), 3U, "wcsspn[3]");

    std::array<wchar_t, 64> bufW{};
    CopyWide(bufW, L"hi");
    ExpectValEq(UCRT::Invoke_o_wcscat_s(bufW.data(), bufW.size(), L"!"), 0, "_o_wcscat_s[live]");
    CopyWide(bufW, L"hi");
    ExpectValEq(UCRT::Invokewcsncat_s(bufW.data(), bufW.size(), L"there", 3U), 0, "wcsncat_s[3]");
    CopyWide(bufW, L"hi");
    ExpectValEq(UCRT::Invoke_o_wcsncat_s(bufW.data(), bufW.size(), L"there", 3U), 0, "_o_wcsncat_s[3]");

    ExpectPtrNonNull(UCRT::Invokewcsncpy(bufW.data(), L"world", 5U), "wcsncpy[5]");
    ExpectValEq(UCRT::Invokewcsncpy_s(bufW.data(), bufW.size(), L"world", 5U), 0, "wcsncpy_s[5]");
    ExpectValEq(UCRT::Invoke_o_wcsncpy_s(bufW.data(), bufW.size(), L"world", 5U), 0, "_o_wcsncpy_s[5]");

    CopyWide(bufW, L"AbCd");
    ExpectValEq(UCRT::Invoke_wcslwr_s(bufW.data(), bufW.size()), 0, "_wcslwr_s[live]");
    ExpectValEq(UCRT::Invoke_wcsupr_s(bufW.data(), bufW.size()), 0, "_wcsupr_s[live]");
    ExpectValEq(UCRT::Invoke_o_wcslwr_s(bufW.data(), bufW.size()), 0, "_o__wcslwr_s[live]");
    ExpectValEq(UCRT::Invoke_o_wcslwr_s_l(bufW.data(), bufW.size(), locC.Get()), 0, "_o__wcslwr_s_l[live]");
    ExpectValEq(UCRT::Invoke_o_wcsupr_s(bufW.data(), bufW.size()), 0, "_o__wcsupr_s[live]");
    ExpectValEq(UCRT::Invoke_o_wcsupr_s_l(bufW.data(), bufW.size(), locC.Get()), 0, "_o__wcsupr_s_l[live]");

    CopyWide(bufW, L"abcdef");
    ExpectValEq(UCRT::Invoke_wcsnset_s(bufW.data(), bufW.size(), L'x', 3U), 0, "_wcsnset_s[3]");
    ExpectValEq(UCRT::Invoke_wcsset_s(bufW.data(), bufW.size(), L'y'), 0, "_wcsset_s[y]");
    CopyWide(bufW, L"abcdef");
    ExpectValEq(UCRT::Invoke_o_wcsnset_s(bufW.data(), bufW.size(), L'x', 3U), 0, "_o__wcsnset_s[3]");
    ExpectValEq(UCRT::Invoke_o_wcsset_s(bufW.data(), bufW.size(), L'z'), 0, "_o__wcsset_s[z]");

    std::array<wchar_t, 16> wmemDst{};
    ExpectValEq(UCRT::Invokewmemcpy_s(wmemDst.data(), wmemDst.size(), L"hello", 6U), 0, "wmemcpy_s[6]");
    ExpectValEq(UCRT::Invokewmemmove_s(wmemDst.data() + 1U, wmemDst.size() - 1U, wmemDst.data(), 5U), 0, "wmemmove_s[5]");
    ExpectValEq(UCRT::Invoke_o_wmemcpy_s(wmemDst.data(), wmemDst.size(), L"hello", 6U), 0, "_o_wmemcpy_s[6]");
    ExpectValEq(UCRT::Invoke_o_wmemmove_s(wmemDst.data() + 1U, wmemDst.size() - 1U, wmemDst.data(), 5U), 0, "_o_wmemmove_s[5]");

    // Two-phase wcsxfrm & _o__wcsxfrm_l
    const auto xfReqW = UCRT::Invokewcsxfrm(nullptr, L"hello", 0U);
    ASSERT_TRUE(xfReqW.has_value());
    EXPECT_EQ(*xfReqW, 5U);
    std::vector<wchar_t> xfBufW(*xfReqW + 1U, L'\0');
    ExpectValEq(UCRT::Invokewcsxfrm(xfBufW.data(), L"hello", xfBufW.size()), 5U, "wcsxfrm[fill]");
    ExpectValEq(UCRT::Invoke_o_wcsxfrm_l(xfBufW.data(), L"hello", xfBufW.size(), locC.Get()), 5U, "_o__wcsxfrm_l[fill]");
}

// ============================================================================
// 2. Multibyte, Wide, UTF-16 & UTF-32 Conversions (Standard, _l & _o_*)
// ============================================================================
TEST(Func_Raii_UcrtBase, MultibyteWideAndUtfConversions)
{
    ScopedCrtLocale locC("C");
    ASSERT_TRUE(locC.Valid());

    std::uint64_t mbState = 0ULL;
    std::array<char, 64> mbOut{};
    std::array<wchar_t, 64> wcOut{};
    std::size_t convLen = 0U;
    std::int32_t i32Conv = 0;
    int intConv = 0;

    // Single-char multibyte & UTF-16/UTF-32 conversions
    ExpectValEq(UCRT::Invokemblen("A", 1U), 1, "mblen[A]");
    ExpectValEq(UCRT::Invoke_o_mblen("A", 1U), 1, "_o_mblen[A]");
    ExpectValEq(UCRT::Invoke_mblen_l("A", 1U, locC.Get()), 1, "_mblen_l[A]");
    ExpectValEq(UCRT::Invoke_o_mblen_l("A", 1U, locC.Get()), 1, "_o__mblen_l[A]");

    mbState = 0ULL;
    ExpectValEq(UCRT::Invokembrlen("A", 1U, &mbState), 1U, "mbrlen[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_mbrlen("A", 1U, &mbState), 1U, "_o_mbrlen[A]");

    char16_t c16 = 0;
    char32_t c32 = 0;
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokembrtoc16(&c16, "A", 1U, &mbState), 1U, "mbrtoc16[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_mbrtoc16(&c16, "A", 1U, &mbState), 1U, "_o_mbrtoc16[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokembrtoc32(&c32, "A", 1U, &mbState), 1U, "mbrtoc32[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_mbrtoc32(&c32, "A", 1U, &mbState), 1U, "_o_mbrtoc32[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokec16rtomb(mbOut.data(), u'A', &mbState), 1U, "c16rtomb[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokec32rtomb(mbOut.data(), U'A', &mbState), 1U, "c32rtomb[A]");

    wchar_t wcSingle = L'\0';
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokembrtowc(&wcSingle, "A", 1U, &mbState), 1U, "mbrtowc[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_mbrtowc(&wcSingle, "A", 1U, &mbState), 1U, "_o_mbrtowc[A]");
    ExpectValEq(UCRT::Invokembtowc(&wcSingle, "A", 1U), 1, "mbtowc[A]");
    ExpectValEq(UCRT::Invoke_o_mbtowc(&wcSingle, "A", 1U), 1, "_o_mbtowc[A]");
    ExpectValEq(UCRT::Invoke_mbtowc_l(&wcSingle, "A", 1U, locC.Get()), 1, "_mbtowc_l[A]");
    ExpectValEq(UCRT::Invoke_o_mbtowc_l(&wcSingle, "A", 1U, locC.Get()), 1, "_o__mbtowc_l[A]");

    mbState = 0ULL;
    ExpectValEq(UCRT::Invokewcrtomb(mbOut.data(), L'A', &mbState), 1U, "wcrtomb[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_wcrtomb(mbOut.data(), L'A', &mbState), 1U, "_o_wcrtomb[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invokewcrtomb_s(&convLen, mbOut.data(), mbOut.size(), L'A', &mbState), 0, "wcrtomb_s[A]");
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_wcrtomb_s(&convLen, mbOut.data(), mbOut.size(), L'A', &mbState), 0, "_o_wcrtomb_s[A]");

    ExpectValEq(UCRT::Invokewctomb(mbOut.data(), L'A'), 1, "wctomb[A]");
    ExpectValEq(UCRT::Invoke_o_wctomb(mbOut.data(), L'A'), 1, "_o_wctomb[A]");
    ExpectValEq(UCRT::Invokewctomb_s(&i32Conv, mbOut.data(), mbOut.size(), L'A'), 0, "wctomb_s[A]");
    ExpectValEq(UCRT::Invoke_o_wctomb_s(&i32Conv, mbOut.data(), mbOut.size(), L'A'), 0, "_o_wctomb_s[A]");
    ExpectValEq(UCRT::Invoke_wctomb_s_l(&intConv, mbOut.data(), mbOut.size(), L'A', locC.Get()), 0, "_wctomb_s_l[A]");
    ExpectValEq(UCRT::Invoke_o_wctomb_s_l(&intConv, mbOut.data(), mbOut.size(), L'A', locC.Get()), 0, "_o__wctomb_s_l[A]");

    // String conversions + two-phase sizing (mbstowcs / wcstombs / mbsrtowcs / wcsrtombs + _l / _o_*)
    const auto mbReqLen = UCRT::Invokembstowcs(nullptr, "hello", 0U);
    ASSERT_TRUE(mbReqLen.has_value());
    EXPECT_EQ(*mbReqLen, 5U);
    std::vector<wchar_t> mbToW(*mbReqLen + 1U, L'\0');
    ExpectValEq(UCRT::Invokembstowcs(mbToW.data(), "hello", mbToW.size()), 5U, "mbstowcs[fill]");
    ExpectValEq(UCRT::Invoke_o_mbstowcs(mbToW.data(), "hello", mbToW.size()), 5U, "_o_mbstowcs[fill]");
    ExpectValEq(UCRT::Invoke_mbstowcs_l(mbToW.data(), "hello", mbToW.size(), locC.Get()), 5U, "_mbstowcs_l[fill]");
    ExpectValEq(UCRT::Invoke_o_mbstowcs_l(mbToW.data(), "hello", mbToW.size(), locC.Get()), 5U, "_o__mbstowcs_l[fill]");

    ExpectValEq(UCRT::Invokembstowcs_s(&convLen, wcOut.data(), wcOut.size(), "hello", 5U), 0, "mbstowcs_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbstowcs_s(&convLen, wcOut.data(), wcOut.size(), "hello", 5U), 0, "_o_mbstowcs_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbstowcs_s_l(&convLen, wcOut.data(), wcOut.size(), "hello", 5U, locC.Get()), 0, "_o__mbstowcs_s_l[live]");

    const char* mbsPtr = "hello";
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_mbsrtowcs_s(&convLen, wcOut.data(), wcOut.size(), &mbsPtr, 5U, &mbState), 0, "_o_mbsrtowcs_s[live]");

    const auto wcReqLen = UCRT::Invokewcstombs(nullptr, L"hello", 0U);
    ASSERT_TRUE(wcReqLen.has_value());
    EXPECT_EQ(*wcReqLen, 5U);
    std::vector<char> wToMb(*wcReqLen + 1U, '\0');
    ExpectValEq(UCRT::Invokewcstombs(wToMb.data(), L"hello", wToMb.size()), 5U, "wcstombs[fill]");
    ExpectValEq(UCRT::Invoke_o_wcstombs(wToMb.data(), L"hello", wToMb.size()), 5U, "_o_wcstombs[fill]");
    ExpectValEq(UCRT::Invoke_wcstombs_l(wToMb.data(), L"hello", wToMb.size(), locC.Get()), 5U, "_wcstombs_l[fill]");
    ExpectValEq(UCRT::Invoke_o_wcstombs_l(wToMb.data(), L"hello", wToMb.size(), locC.Get()), 5U, "_o__wcstombs_l[fill]");

    ExpectValEq(UCRT::Invokewcstombs_s(&convLen, mbOut.data(), mbOut.size(), L"hello", 5U), 0, "wcstombs_s[live]");
    ExpectValEq(UCRT::Invoke_o_wcstombs_s(&convLen, mbOut.data(), mbOut.size(), L"hello", 5U), 0, "_o_wcstombs_s[live]");
    ExpectValEq(UCRT::Invoke_o_wcstombs_s_l(&convLen, mbOut.data(), mbOut.size(), L"hello", 5U, locC.Get()), 0, "_o__wcstombs_s_l[live]");

    std::array<wchar_t, 16> wcsSrcArr{ L'h', L'e', L'l', L'l', L'o', L'\0' };
    void* wcsSrcPtr = wcsSrcArr.data();
    mbState = 0ULL;
    ExpectValEq(UCRT::Invoke_o_wcsrtombs_s(&convLen, mbOut.data(), mbOut.size(), &wcsSrcPtr, 5U, &mbState), 0, "_o_wcsrtombs_s[live]");

    ExpectValEq(UCRT::Invoke_mbstrlen("hello"), 5U, "_mbstrlen[5]");
    ExpectValEq(UCRT::Invoke_o_mbstrlen("hello"), 5U, "_o__mbstrlen[5]");
    ExpectValEq(UCRT::Invoke_mbstrnlen("hello", 3U), 3U, "_mbstrnlen[3]");
    ExpectValEq(UCRT::Invoke_o_mbstrnlen("hello", 3U), 3U, "_o__mbstrnlen[3]");
    ExpectValEq(UCRT::Invoke_o_mbstrnlen_l("hello", 3U, locC.Get()), 3U, "_o__mbstrnlen_l[3]");
}

// ============================================================================
// 3. MBCS (`_mbs*` & `_o__mbs*`, Standard and Locale `_l` Variants)
// ============================================================================
TEST(Func_Raii_UcrtBase, MbcsDirectAndOneCoreLocaleSuite)
{
    ScopedCrtLocale locC("C");
    ASSERT_TRUE(locC.Valid());

    std::array<std::uint8_t, 64> s1{};
    std::array<std::uint8_t, 64> s2{};
    std::array<std::uint8_t, 64> sMix{};
    std::array<std::uint8_t, 64> ctrl{};
    std::array<std::uint8_t, 64> dst{};
    CopyAsciiToU8(s1, "alpha1");
    CopyAsciiToU8(s2, "alpha2");
    CopyAsciiToU8(sMix, "Alpha1");
    CopyAsciiToU8(ctrl, "lp");

    // Lead/trail/byte-type/length/nextc/dec/copy
    ExpectValEq(UCRT::Invoke_ismbslead(s1.data(), s1.data()), 0, "_ismbslead[ascii]");
    ExpectValEq(UCRT::Invoke_ismbstrail(s1.data(), s1.data()), 0, "_ismbstrail[ascii]");
    ExpectValEq(UCRT::Invoke_o_ismbslead(s1.data(), s1.data()), 0, "_o__ismbslead[ascii]");
    ExpectValEq(UCRT::Invoke_o_ismbstrail(s1.data(), s1.data()), 0, "_o__ismbstrail[ascii]");

    ExpectValEq(UCRT::Invoke_mbsbtype(s1.data(), 0U), 0, "_mbsbtype[single]");
    ExpectValEq(UCRT::Invoke_o_mbsbtype(s1.data(), 0U), 0, "_o__mbsbtype[single]");
    ExpectValEq(UCRT::Invoke_mbclen(s1.data()), 1U, "_mbclen[1]");
    ExpectValEq(UCRT::Invoke_o_mbclen(s1.data()), 1U, "_o__mbclen[1]");
    ExpectValEq(UCRT::Invoke_mbsnextc(s1.data()), static_cast<std::uint32_t>('a'), "_mbsnextc[a]");
    ExpectValEq(UCRT::Invoke_o_mbsnextc(s1.data()), static_cast<std::uint32_t>('a'), "_o__mbsnextc[a]");
    ExpectPtrNonNull(UCRT::Invoke_o_mbsdec_l(s1.data(), s1.data() + 2U, locC.Get()), "_o__mbsdec_l[live]");

    dst.fill(0U);
    ExpectVoidOk(UCRT::Invoke_mbccpy(dst.data(), s1.data()), "_mbccpy[live]");
    EXPECT_EQ(dst[0], static_cast<std::uint8_t>('a'));
    dst.fill(0U);
    ExpectVoidOk(UCRT::Invoke_o_mbccpy(dst.data(), s1.data()), "_o__mbccpy[live]");
    std::int32_t copied32 = 0;
    int copiedInt = 0;
    ExpectValEq(UCRT::Invoke_o_mbccpy_s(dst.data(), dst.size(), &copied32, s1.data()), 0, "_o__mbccpy_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbccpy_s_l(dst.data(), dst.size(), &copiedInt, s1.data(), locC.Get()), 0, "_o__mbccpy_s_l[live]");

    // Length & count
    ExpectValEq(UCRT::Invoke_mbslen(s1.data()), 6U, "_mbslen[6]");
    ExpectValEq(UCRT::Invoke_o_mbslen(s1.data()), 6U, "_o__mbslen[6]");
    ExpectValEq(UCRT::Invoke_mbsnlen(s1.data(), 4U), 4U, "_mbsnlen[4]");
    ExpectValEq(UCRT::Invoke_o_mbsnlen(s1.data(), 4U), 4U, "_o__mbsnlen[4]");
    ExpectValEq(UCRT::Invoke_mbsnbcnt(s1.data(), 3U), 3U, "_mbsnbcnt[3]");
    ExpectValEq(UCRT::Invoke_mbsnbcnt_l(s1.data(), 3U, locC.Get()), 3U, "_mbsnbcnt_l[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcnt(s1.data(), 3U), 3U, "_o__mbsnbcnt[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcnt_l(s1.data(), 3U, locC.Get()), 3U, "_o__mbsnbcnt_l[3]");
    ExpectValEq(UCRT::Invoke_mbsnccnt(s1.data(), 3U), 3U, "_mbsnccnt[3]");
    ExpectValEq(UCRT::Invoke_mbsnccnt_l(s1.data(), 3U, locC.Get()), 3U, "_mbsnccnt_l[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnccnt(s1.data(), 3U), 3U, "_o__mbsnccnt[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnccnt_l(s1.data(), 3U, locC.Get()), 3U, "_o__mbsnccnt_l[3]");

    // Comparisons & collations (full, n-char, nb-byte, case-insensitive, _l & _o_*)
    ExpectValEq(UCRT::Invoke_mbscmp(s1.data(), s1.data()), 0, "_mbscmp[eq]");
    ExpectValEq(UCRT::Invoke_o_mbscmp(s1.data(), s1.data()), 0, "_o__mbscmp[eq]");
    ExpectValEq(UCRT::Invoke_mbscoll(s1.data(), s1.data()), 0, "_mbscoll[eq]");
    ExpectValEq(UCRT::Invoke_o_mbscoll(s1.data(), s1.data()), 0, "_o__mbscoll[eq]");
    ExpectValEq(UCRT::Invoke_mbsicmp(s1.data(), sMix.data()), 0, "_mbsicmp[eq]");
    ExpectValEq(UCRT::Invoke_o_mbsicmp(s1.data(), sMix.data()), 0, "_o__mbsicmp[eq]");
    ExpectValEq(UCRT::Invoke_mbsicoll(s1.data(), sMix.data()), 0, "_mbsicoll[eq]");
    ExpectValEq(UCRT::Invoke_o_mbsicoll(s1.data(), sMix.data()), 0, "_o__mbsicoll[eq]");

    ExpectValEq(UCRT::Invoke_mbsnbcmp(s1.data(), s2.data(), 5U), 0, "_mbsnbcmp[5]");
    ExpectValEq(UCRT::Invoke_mbsnbcmp_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnbcmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcmp(s1.data(), s2.data(), 5U), 0, "_o__mbsnbcmp[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcmp_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnbcmp_l[5]");

    ExpectValEq(UCRT::Invoke_mbsnbcoll(s1.data(), s2.data(), 5U), 0, "_mbsnbcoll[5]");
    ExpectValEq(UCRT::Invoke_mbsnbcoll_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnbcoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcoll(s1.data(), s2.data(), 5U), 0, "_o__mbsnbcoll[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcoll_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnbcoll_l[5]");

    ExpectValEq(UCRT::Invoke_mbsnbicmp(sMix.data(), s2.data(), 5U), 0, "_mbsnbicmp[5]");
    ExpectValEq(UCRT::Invoke_mbsnbicmp_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnbicmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbicmp(sMix.data(), s2.data(), 5U), 0, "_o__mbsnbicmp[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbicmp_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnbicmp_l[5]");

    ExpectValEq(UCRT::Invoke_mbsnbicoll(sMix.data(), s2.data(), 5U), 0, "_mbsnbicoll[5]");
    ExpectValEq(UCRT::Invoke_mbsnbicoll_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnbicoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbicoll(sMix.data(), s2.data(), 5U), 0, "_o__mbsnbicoll[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnbicoll_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnbicoll_l[5]");

    ExpectValEq(UCRT::Invoke_mbsncmp(s1.data(), s2.data(), 5U), 0, "_mbsncmp[5]");
    ExpectValEq(UCRT::Invoke_mbsncmp_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_mbsncmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsncmp(s1.data(), s2.data(), 5U), 0, "_o__mbsncmp[5]");
    ExpectValEq(UCRT::Invoke_o_mbsncmp_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsncmp_l[5]");

    ExpectValEq(UCRT::Invoke_mbsncoll(s1.data(), s2.data(), 5U), 0, "_mbsncoll[5]");
    ExpectValEq(UCRT::Invoke_mbsncoll_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_mbsncoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsncoll(s1.data(), s2.data(), 5U), 0, "_o__mbsncoll[5]");
    ExpectValEq(UCRT::Invoke_o_mbsncoll_l(s1.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsncoll_l[5]");

    ExpectValEq(UCRT::Invoke_mbsnicmp(sMix.data(), s2.data(), 5U), 0, "_mbsnicmp[5]");
    ExpectValEq(UCRT::Invoke_mbsnicmp_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnicmp_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnicmp(sMix.data(), s2.data(), 5U), 0, "_o__mbsnicmp[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnicmp_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnicmp_l[5]");

    ExpectValEq(UCRT::Invoke_mbsnicoll(sMix.data(), s2.data(), 5U), 0, "_mbsnicoll[5]");
    ExpectValEq(UCRT::Invoke_mbsnicoll_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_mbsnicoll_l[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnicoll(sMix.data(), s2.data(), 5U), 0, "_o__mbsnicoll[5]");
    ExpectValEq(UCRT::Invoke_o_mbsnicoll_l(sMix.data(), s2.data(), 5U, locC.Get()), 0, "_o__mbsnicoll_l[5]");

    // Search & span
    ExpectValEq(UCRT::Invoke_mbscspn(s1.data(), ctrl.data()), 1U, "_mbscspn[1]");
    ExpectValEq(UCRT::Invoke_o_mbscspn(s1.data(), ctrl.data()), 1U, "_o__mbscspn[1]");
    ExpectPtrNonNull(UCRT::Invoke_mbspbrk(s1.data(), ctrl.data()), "_mbspbrk[hit]");
    ExpectPtrNonNull(UCRT::Invoke_o_mbspbrk(s1.data(), ctrl.data()), "_o__mbspbrk[hit]");

    std::array<std::uint8_t, 16> spanSet{};
    CopyAsciiToU8(spanSet, "al");
    ExpectValEq(UCRT::Invoke_mbsspn(s1.data(), spanSet.data()), 2U, "_mbsspn[2]");
    ExpectValEq(UCRT::Invoke_o_mbsspn(s1.data(), spanSet.data()), 2U, "_o__mbsspn[2]");
    ExpectPtrNonNull(UCRT::Invoke_mbsspnp(s1.data(), spanSet.data()), "_mbsspnp[hit]");
    ExpectPtrNonNull(UCRT::Invoke_o_mbsspnp(s1.data(), spanSet.data()), "_o__mbsspnp[hit]");

    // Copy, cat, case conversion & set (_s, _l, _o_*)
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbscat_s(dst.data(), dst.size(), s1.data()), 0, "_o__mbscat_s[live]");
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbscat_s_l(dst.data(), dst.size(), s1.data(), locC.Get()), 0, "_o__mbscat_s_l[live]");
    ExpectValEq(UCRT::Invoke_o_mbscpy_s(dst.data(), dst.size(), s1.data()), 0, "_o__mbscpy_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbscpy_s_l(dst.data(), dst.size(), s1.data(), locC.Get()), 0, "_o__mbscpy_s_l[live]");

    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_mbsnbcat_s(dst.data(), dst.size(), s1.data(), 3U), 0, "_mbsnbcat_s[3]");
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbsnbcat_s(dst.data(), dst.size(), s1.data(), 3U), 0, "_o__mbsnbcat_s[3]");
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbsnbcat_s_l(dst.data(), dst.size(), s1.data(), 3U, locC.Get()), 0, "_o__mbsnbcat_s_l[3]");

    ExpectValEq(UCRT::Invoke_mbsnbcpy_s(dst.data(), dst.size(), s1.data(), 4U), 0, "_mbsnbcpy_s[4]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcpy_s(dst.data(), dst.size(), s1.data(), 4U), 0, "_o__mbsnbcpy_s[4]");
    ExpectValEq(UCRT::Invoke_o_mbsnbcpy_s_l(dst.data(), dst.size(), s1.data(), 4U, locC.Get()), 0, "_o__mbsnbcpy_s_l[4]");

    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_mbsncat_s(dst.data(), dst.size(), s1.data(), 3U), 0, "_mbsncat_s[3]");
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbsncat_s(dst.data(), dst.size(), s1.data(), 3U), 0, "_o__mbsncat_s[3]");
    CopyAsciiToU8(dst, "hi");
    ExpectValEq(UCRT::Invoke_o_mbsncat_s_l(dst.data(), dst.size(), s1.data(), 3U, locC.Get()), 0, "_o__mbsncat_s_l[3]");

    ExpectValEq(UCRT::Invoke_mbsncpy_s(dst.data(), dst.size(), s1.data(), 4U), 0, "_mbsncpy_s[4]");
    ExpectValEq(UCRT::Invoke_o_mbsncpy_s(dst.data(), dst.size(), s1.data(), 4U), 0, "_o__mbsncpy_s[4]");
    ExpectValEq(UCRT::Invoke_o_mbsncpy_s_l(dst.data(), dst.size(), s1.data(), 4U, locC.Get()), 0, "_o__mbsncpy_s_l[4]");

    CopyAsciiToU8(dst, "AbCd");
    ExpectValEq(UCRT::Invoke_mbslwr_s(dst.data(), dst.size()), 0, "_mbslwr_s[live]");
    ExpectValEq(UCRT::Invoke_mbslwr_s_l(dst.data(), dst.size(), locC.Get()), 0, "_mbslwr_s_l[live]");
    ExpectValEq(UCRT::Invoke_mbsupr_s(dst.data(), dst.size()), 0, "_mbsupr_s[live]");
    ExpectValEq(UCRT::Invoke_mbsupr_s_l(dst.data(), dst.size(), locC.Get()), 0, "_mbsupr_s_l[live]");
    ExpectValEq(UCRT::Invoke_o_mbslwr_s(dst.data(), dst.size()), 0, "_o__mbslwr_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbslwr_s_l(dst.data(), dst.size(), locC.Get()), 0, "_o__mbslwr_s_l[live]");
    ExpectValEq(UCRT::Invoke_o_mbsupr_s(dst.data(), dst.size()), 0, "_o__mbsupr_s[live]");
    ExpectValEq(UCRT::Invoke_o_mbsupr_s_l(dst.data(), dst.size(), locC.Get()), 0, "_o__mbsupr_s_l[live]");

    CopyAsciiToU8(dst, "abcdef");
    ExpectValEq(UCRT::Invoke_mbsnbset_s(dst.data(), dst.size(), 'x', 3U), 0, "_mbsnbset_s[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnbset_s(dst.data(), dst.size(), 'y', 3U), 0, "_o__mbsnbset_s[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnbset_s_l(dst.data(), dst.size(), 'z', 3U, locC.Get()), 0, "_o__mbsnbset_s_l[3]");

    CopyAsciiToU8(dst, "abcdef");
    ExpectValEq(UCRT::Invoke_mbsnset_s(dst.data(), dst.size(), 'x', 3U), 0, "_mbsnset_s[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnset_s(dst.data(), dst.size(), 'y', 3U), 0, "_o__mbsnset_s[3]");
    ExpectValEq(UCRT::Invoke_o_mbsnset_s_l(dst.data(), dst.size(), 'z', 3U, locC.Get()), 0, "_o__mbsnset_s_l[3]");

    CopyAsciiToU8(dst, "abcdef");
    ExpectValEq(UCRT::Invoke_mbsset_s(dst.data(), dst.size(), 'a'), 0, "_mbsset_s[a]");
    ExpectValEq(UCRT::Invoke_o_mbsset_s(dst.data(), dst.size(), 'b'), 0, "_o__mbsset_s[b]");
    ExpectValEq(UCRT::Invoke_o_mbsset_s_l(dst.data(), dst.size(), 'c', locC.Get()), 0, "_o__mbsset_s_l[c]");
}
