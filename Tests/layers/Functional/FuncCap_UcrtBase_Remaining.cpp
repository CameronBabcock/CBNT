/// @file FuncCap_UcrtBase_Remaining.cpp
/// @brief Comprehensive multi-flow capability tests for all remaining callable ucrtbase.dll
///        exports: all 36 __stdio_common_v* / _o___stdio_common_v* formatters and scanners,
///        all missed _o_* math/heap/drive/case/strerror/resetstkoflw exports, all 3 data
///        exports (_mbcasemap, _wctype, __dcrt_initial_narrow_environment), all 18 headless
///        pushback console-buffer exports (_ungetch/_getch/_ungetwch/_getwch/_kbhit + _o_*),
///        all 16 redirected-stdin readers, and 11 --child-exec abort/assert/purecall/GS/cexit probes.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/UcrtBaseExports.h>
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
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace UCRT = CbNt::Layers::UcrtBase;
namespace Fix = CbNt::Testing;

constexpr std::uint64_t kStdioLegacyOpt = 0ULL;
constexpr std::uint64_t kStdioSnprintfOpt = 0x00000002ULL; // _CRT_INTERNAL_PRINTF_STANDARD_SNPRINTF_BEHAVIOR

// Variadic adapters bridging real va_list (char* on MSVC x86/x64) into __stdio_common_v* pointers
std::int32_t CallStrPrintf(UCRT::TFn_stdio_common_vsprintf fn, std::uint64_t opt, char* buf, std::size_t sz, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, buf, sz, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallStrNPrintfS(UCRT::TFn_stdio_common_vsnprintf_s fn, std::uint64_t opt, char* buf, std::size_t sz, std::size_t maxCnt, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, buf, sz, maxCnt, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallStrScanf(UCRT::TFn_stdio_common_vsscanf fn, std::uint64_t opt, const char* src, std::size_t sz, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, src, sz, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallWStrPrintf(UCRT::TFn_stdio_common_vswprintf fn, std::uint64_t opt, wchar_t* buf, std::size_t sz, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, buf, sz, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallWStrNPrintfS(UCRT::TFn_stdio_common_vsnwprintf_s fn, std::uint64_t opt, wchar_t* buf, std::size_t sz, std::size_t maxCnt, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, buf, sz, maxCnt, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallWStrScanf(UCRT::TFn_stdio_common_vswscanf fn, std::uint64_t opt, const wchar_t* src, std::size_t sz, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, src, sz, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallFilePrintf(UCRT::TFn_stdio_common_vfprintf fn, std::uint64_t opt, FILE* stream, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, stream, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallFileScanf(UCRT::TFn_stdio_common_vfscanf fn, std::uint64_t opt, FILE* stream, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, stream, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallWFilePrintf(UCRT::TFn_stdio_common_vfwprintf fn, std::uint64_t opt, FILE* stream, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, stream, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

std::int32_t CallWFileScanf(UCRT::TFn_stdio_common_vfwscanf fn, std::uint64_t opt, FILE* stream, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const std::int32_t r = fn(opt, stream, fmt, nullptr, ap);
    va_end(ap);
    return r;
}

bool SuppressChildDialogs() noexcept
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const auto before = UCRT::Invoke_set_abort_behavior(0U, 0U);
    const auto previous = UCRT::Invoke_set_abort_behavior(0U, 3U);
    const auto current = UCRT::Invoke_set_abort_behavior(0U, 0U);
    if (!before || !previous || !current || *previous != *before || *current != (*before & ~3U))
    {
        return false;
    }
    return true;
}

// ============================================================================
// Registered --child-exec workers for UCRT stdin readers & termination/abort paths
// ============================================================================

int ChildUcrtStdinReaders()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    Fix::ScopedTempDir td(L"cbnt_ucrt_stdin");
    if (!td.Valid())
    {
        return 10;
    }

    // 1. Narrow stdin readers: getchar, _fgetchar, _o_getchar, _o__fgetchar, gets, gets_s, _o_gets, _o_gets_s
    const std::wstring narrowPathW = td.ChildPath(L"stdin_narrow.txt");
    std::string narrowPathA(narrowPathW.size(), '\0');
    for (std::size_t i = 0U; i < narrowPathW.size(); ++i)
    {
        narrowPathA[i] = static_cast<char>(narrowPathW[i]);
    }

    FILE* wf = nullptr;
    if (UCRT::Invokefopen_s(&wf, narrowPathA.c_str(), "wb").value_or(1) != 0 || wf == nullptr)
    {
        return 11;
    }
    const char* narrowData = "ABCDline1\nline2\nline3\nline4\n";
    childVerify.VerifyNe(UCRT::Invokefwrite(narrowData, 1U, std::strlen(narrowData), wf), 0ULL, "Invokefwrite");
    childVerify.VerifyEq(UCRT::Invokefclose(wf), 0ULL, "Invokefclose");

    FILE* stdinStream = UCRT::Invoke_acrt_iob_func(0U).value_or(nullptr);
    if (stdinStream == nullptr)
    {
        return 12;
    }
    FILE* reopened = nullptr;
    if (UCRT::Invokefreopen_s(&reopened, narrowPathA.c_str(), "rb", stdinStream).value_or(1) != 0 || reopened == nullptr)
    {
        return 13;
    }

    childVerify.VerifyEq(UCRT::Invokegetchar(), static_cast<std::uint64_t>('A'), "getchar");
    childVerify.VerifyEq(UCRT::Invoke_fgetchar(), static_cast<std::uint64_t>('B'), "_fgetchar");
    childVerify.VerifyEq(UCRT::Invoke_o_getchar(), static_cast<std::uint64_t>('C'), "_o_getchar");
    childVerify.VerifyEq(UCRT::Invoke_o_fgetchar(), static_cast<std::uint64_t>('D'), "_o__fgetchar");

    std::array<char, 32> lineBuf{};
    if (UCRT::Invokegets(lineBuf.data()).value_or(nullptr) == nullptr || std::strcmp(lineBuf.data(), "line1") != 0) return 24;
    if (UCRT::Invokegets_s(lineBuf.data(), lineBuf.size()).value_or(nullptr) == nullptr || std::strcmp(lineBuf.data(), "line2") != 0) return 25;
    {
        const auto rOGets = UCRT::Invoke_o_gets(lineBuf.data());
        childVerify.VerifyNonNull(rOGets, "_o_gets[line3]");
        childVerify.VerifyCond(rOGets.has_value() && *rOGets == lineBuf.data() && std::strcmp(lineBuf.data(), "line3") == 0, "_o_gets[line3_text]");
    }
    if (UCRT::Invoke_o_gets_s(lineBuf.data(), lineBuf.size()).value_or(nullptr) == nullptr || std::strcmp(lineBuf.data(), "line4") != 0) return 27;
    childVerify.VerifyNull(UCRT::Invoke_o_gets(lineBuf.data()), "_o_gets[eof_null]");

    // 2. Wide stdin readers: getwchar, _fgetwchar, _o_getwchar, _o__fgetwchar, _getws, _getws_s, _o__getws, _o__getws_s
    const std::wstring widePathW = td.ChildPath(L"stdin_wide.txt");
    FILE* wf2 = nullptr;
    if (UCRT::Invoke_wfopen_s(&wf2, widePathW.c_str(), L"w").value_or(1) != 0 || wf2 == nullptr)
    {
        return 30;
    }
    const char* wideAsciiData = "WXYZwline1\nwline2\nwline3\nwline4\n";
    childVerify.VerifyNe(UCRT::Invokefwrite(wideAsciiData, 1U, std::strlen(wideAsciiData), wf2), 0ULL, "Invokefwrite");
    childVerify.VerifyEq(UCRT::Invokefclose(wf2), 0ULL, "Invokefclose");

    FILE* reopenedW = nullptr;
    if (UCRT::Invoke_wfreopen_s(&reopenedW, widePathW.c_str(), L"r", stdinStream).value_or(1) != 0 || reopenedW == nullptr)
    {
        return 31;
    }

    childVerify.VerifyEq(UCRT::Invokegetwchar(), static_cast<std::uint64_t>(L'W'), "getwchar");
    childVerify.VerifyEq(UCRT::Invoke_fgetwchar(), static_cast<std::uint64_t>(L'X'), "_fgetwchar");
    childVerify.VerifyEq(UCRT::Invoke_o_getwchar(), static_cast<std::uint64_t>(L'Y'), "_o_getwchar");
    childVerify.VerifyEq(UCRT::Invoke_o_fgetwchar(), static_cast<std::uint64_t>(L'Z'), "_o__fgetwchar");

    std::array<wchar_t, 32> wlineBuf{};
    {
        const auto rGetws = UCRT::Invoke_getws(wlineBuf.data());
        childVerify.VerifyNonNull(rGetws, "_getws[wline1]");
        childVerify.VerifyCond(rGetws.has_value() && *rGetws == wlineBuf.data() && std::wcscmp(wlineBuf.data(), L"wline1") == 0, "_getws[wline1_text]");
    }
    if (UCRT::Invoke_getws_s(wlineBuf.data(), wlineBuf.size()).value_or(nullptr) == nullptr || std::wcscmp(wlineBuf.data(), L"wline2") != 0) return 37;
    {
        const auto rOGetws = UCRT::Invoke_o_getws(wlineBuf.data());
        childVerify.VerifyNonNull(rOGetws, "_o__getws[wline3]");
        childVerify.VerifyCond(rOGetws.has_value() && *rOGetws == wlineBuf.data() && std::wcscmp(wlineBuf.data(), L"wline3") == 0, "_o__getws[wline3_text]");
    }
    if (UCRT::Invoke_o_getws_s(wlineBuf.data(), wlineBuf.size()).value_or(nullptr) == nullptr || std::wcscmp(wlineBuf.data(), L"wline4") != 0) return 39;
    childVerify.VerifyNull(UCRT::Invoke_getws(wlineBuf.data()), "_getws[eof_null]");
    childVerify.VerifyNull(UCRT::Invoke_o_getws(wlineBuf.data()), "_o__getws[eof_null]");

    return childVerify.ExitCode();
}

int ChildUcrtAssert()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_assert("cbnt_assert_probe", "FuncCap_UcrtBase_Remaining.cpp", 1U));
    return 0;
}

int ChildUcrtWAssert()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_wassert(L"cbnt_wassert_probe", L"FuncCap_UcrtBase_Remaining.cpp", 1U));
    return 0;
}

int ChildUcrtPurecall()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    const auto rPc = UCRT::Invoke_purecall();
    return (rPc.has_value() && *rPc == 0) ? 99 : 0;
}

int ChildUcrtOPurecall()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    const auto rOPc = UCRT::Invoke_o_purecall();
    return (rOPc.has_value() && *rOPc == 0) ? 99 : 0;
}

int ChildUcrtOTerminate()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_o_terminate());
    return 0;
}

int ChildUcrtStdTerminate()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_std_terminate());
    return 0;
}

int ChildUcrtUnexpected()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invokeunexpected());
    return 0;
}

int ChildUcrtReportGsFailure()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_report_gsfailure(0xDEADBEEFU));
    return 0;
}

int ChildUcrtInvalidParamNoreturn()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_invalid_parameter_noinfo_noreturn());
    return 0;
}

int ChildUcrtOInvalidParamNoreturn()
{
    if (!SuppressChildDialogs())
    {
        return 121;
    }
    static_cast<void>(UCRT::Invoke_o_invalid_parameter_noinfo_noreturn());
    return 0;
}

int ChildUcrtOCexit()
{
    CbNt::Testing::ChildOutcomeTracker cexitVerify;
    cexitVerify.VerifyVoid(UCRT::Invoke_o_cexit(), "_o__cexit");
    ::ExitProcess(static_cast<UINT>(cexitVerify.ExitCode()));
}

const Fix::ChildSpecRegistrar g_regStdin("ucrt_cap_stdin_readers", &ChildUcrtStdinReaders);
const Fix::ChildSpecRegistrar g_regAssert("ucrt_cap_assert", &ChildUcrtAssert);
const Fix::ChildSpecRegistrar g_regWAssert("ucrt_cap_wassert", &ChildUcrtWAssert);
const Fix::ChildSpecRegistrar g_regPurecall("ucrt_cap_purecall", &ChildUcrtPurecall);
const Fix::ChildSpecRegistrar g_regOPurecall("ucrt_cap_o_purecall", &ChildUcrtOPurecall);
const Fix::ChildSpecRegistrar g_regOTerm("ucrt_cap_o_terminate", &ChildUcrtOTerminate);
const Fix::ChildSpecRegistrar g_regStdTerm("ucrt_cap_std_terminate", &ChildUcrtStdTerminate);
const Fix::ChildSpecRegistrar g_regUnexp("ucrt_cap_unexpected", &ChildUcrtUnexpected);
const Fix::ChildSpecRegistrar g_regGsFail("ucrt_cap_gsfailure", &ChildUcrtReportGsFailure);
const Fix::ChildSpecRegistrar g_regInvParam("ucrt_cap_invparam_noreturn", &ChildUcrtInvalidParamNoreturn);
const Fix::ChildSpecRegistrar g_regOInvParam("ucrt_cap_o_invparam_noreturn", &ChildUcrtOInvalidParamNoreturn);
const Fix::ChildSpecRegistrar g_regOCexit("ucrt_cap_o_cexit", &ChildUcrtOCexit);

} // namespace

// ============================================================================
// 1. All 36 __stdio_common_v* & _o___stdio_common_v* Formatters and Scanners
// ============================================================================
TEST(Func_CapUcrtBase, StdioCommonAll36FormattersAndScanners)
{
    // A. Narrow string formatters & scanners (base + _o_ twins = 10 exports)
    std::array<char, 128> nbuf{};

    const auto fnVsprintf = UCRT::Resolve_stdio_common_vsprintf();
    ASSERT_TRUE(fnVsprintf.has_value());
    EXPECT_EQ(CallStrPrintf(*fnVsprintf, kStdioSnprintfOpt, nbuf.data(), nbuf.size(), "v=%d:%s", 42, "ok"), 7);
    EXPECT_STREQ(nbuf.data(), "v=42:ok");

    const auto fnOVsprintf = UCRT::Resolve_o_stdio_common_vsprintf();
    ASSERT_TRUE(fnOVsprintf.has_value());
    EXPECT_EQ(CallStrPrintf(*fnOVsprintf, kStdioSnprintfOpt, nbuf.data(), nbuf.size(), "o=%d:%s", 99, "go"), 7);
    EXPECT_STREQ(nbuf.data(), "o=99:go");

    const auto fnVsprintfP = UCRT::Resolve_stdio_common_vsprintf_p();
    ASSERT_TRUE(fnVsprintfP.has_value());
    EXPECT_EQ(CallStrPrintf(*fnVsprintfP, kStdioLegacyOpt, nbuf.data(), nbuf.size(), "%2$s=%1$d", 7, "pos"), 5);
    EXPECT_STREQ(nbuf.data(), "pos=7");

    const auto fnOVsprintfP = UCRT::Resolve_o_stdio_common_vsprintf_p();
    ASSERT_TRUE(fnOVsprintfP.has_value());
    EXPECT_EQ(CallStrPrintf(*fnOVsprintfP, kStdioLegacyOpt, nbuf.data(), nbuf.size(), "%2$s=%1$d", 8, "ord"), 5);
    EXPECT_STREQ(nbuf.data(), "ord=8");

    const auto fnVsprintfS = UCRT::Resolve_stdio_common_vsprintf_s();
    ASSERT_TRUE(fnVsprintfS.has_value());
    EXPECT_EQ(CallStrPrintf(*fnVsprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), "safe=%u", 123U), 8);
    EXPECT_STREQ(nbuf.data(), "safe=123");

    const auto fnOVsprintfS = UCRT::Resolve_o_stdio_common_vsprintf_s();
    ASSERT_TRUE(fnOVsprintfS.has_value());
    EXPECT_EQ(CallStrPrintf(*fnOVsprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), "osafe=%u", 456U), 9);
    EXPECT_STREQ(nbuf.data(), "osafe=456");

    const auto fnVsnprintfS = UCRT::Resolve_stdio_common_vsnprintf_s();
    ASSERT_TRUE(fnVsnprintfS.has_value());
    EXPECT_EQ(CallStrNPrintfS(*fnVsnprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), 32U, "full=%d", 9999), 9);
    EXPECT_STREQ(nbuf.data(), "full=9999");
    EXPECT_EQ(CallStrNPrintfS(*fnVsnprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), 6U, "trunc=%d", 9999), -1);
    EXPECT_STREQ(nbuf.data(), "trunc=");

    const auto fnOVsnprintfS = UCRT::Resolve_o_stdio_common_vsnprintf_s();
    ASSERT_TRUE(fnOVsnprintfS.has_value());
    EXPECT_EQ(CallStrNPrintfS(*fnOVsnprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), 32U, "ofull=%d", 8888), 10);
    EXPECT_STREQ(nbuf.data(), "ofull=8888");
    EXPECT_EQ(CallStrNPrintfS(*fnOVsnprintfS, kStdioLegacyOpt, nbuf.data(), nbuf.size(), 5U, "otrun=%d", 8888), -1);
    EXPECT_STREQ(nbuf.data(), "otrun");

    const auto fnVsscanf = UCRT::Resolve_stdio_common_vsscanf();
    ASSERT_TRUE(fnVsscanf.has_value());
    int a1 = 0;
    int a2 = 0;
    EXPECT_EQ(CallStrScanf(*fnVsscanf, kStdioLegacyOpt, "101 202", 7U, "%d %d", &a1, &a2), 2);
    EXPECT_EQ(a1, 101);
    EXPECT_EQ(a2, 202);

    const auto fnOVsscanf = UCRT::Resolve_o_stdio_common_vsscanf();
    ASSERT_TRUE(fnOVsscanf.has_value());
    int b1 = 0;
    int b2 = 0;
    EXPECT_EQ(CallStrScanf(*fnOVsscanf, kStdioLegacyOpt, "303 404", 7U, "%d %d", &b1, &b2), 2);
    EXPECT_EQ(b1, 303);
    EXPECT_EQ(b2, 404);

    // B. Wide string formatters & scanners (base + _o_ twins = 10 exports)
    std::array<wchar_t, 128> wbuf{};

    const auto fnVswprintf = UCRT::Resolve_stdio_common_vswprintf();
    ASSERT_TRUE(fnVswprintf.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnVswprintf, kStdioSnprintfOpt, wbuf.data(), wbuf.size(), L"w=%d:%ls", 11, L"hi"), 7);
    EXPECT_STREQ(wbuf.data(), L"w=11:hi");

    const auto fnOVswprintf = UCRT::Resolve_o_stdio_common_vswprintf();
    ASSERT_TRUE(fnOVswprintf.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnOVswprintf, kStdioSnprintfOpt, wbuf.data(), wbuf.size(), L"ow=%d:%ls", 22, L"ok"), 8);
    EXPECT_STREQ(wbuf.data(), L"ow=22:ok");

    const auto fnVswprintfP = UCRT::Resolve_stdio_common_vswprintf_p();
    ASSERT_TRUE(fnVswprintfP.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnVswprintfP, kStdioLegacyOpt, wbuf.data(), wbuf.size(), L"%2$ls=%1$d", 3, L"wp"), 4);
    EXPECT_STREQ(wbuf.data(), L"wp=3");

    const auto fnOVswprintfP = UCRT::Resolve_o_stdio_common_vswprintf_p();
    ASSERT_TRUE(fnOVswprintfP.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnOVswprintfP, kStdioLegacyOpt, wbuf.data(), wbuf.size(), L"%2$ls=%1$d", 4, L"ow"), 4);
    EXPECT_STREQ(wbuf.data(), L"ow=4");

    const auto fnVswprintfS = UCRT::Resolve_stdio_common_vswprintf_s();
    ASSERT_TRUE(fnVswprintfS.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnVswprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), L"ws=%u", 77U), 5);
    EXPECT_STREQ(wbuf.data(), L"ws=77");

    const auto fnOVswprintfS = UCRT::Resolve_o_stdio_common_vswprintf_s();
    ASSERT_TRUE(fnOVswprintfS.has_value());
    EXPECT_EQ(CallWStrPrintf(*fnOVswprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), L"ows=%u", 88U), 6);
    EXPECT_STREQ(wbuf.data(), L"ows=88");

    const auto fnVsnwprintfS = UCRT::Resolve_stdio_common_vsnwprintf_s();
    ASSERT_TRUE(fnVsnwprintfS.has_value());
    EXPECT_EQ(CallWStrNPrintfS(*fnVsnwprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), 32U, L"wfull=%d", 555), 9);
    EXPECT_STREQ(wbuf.data(), L"wfull=555");
    EXPECT_EQ(CallWStrNPrintfS(*fnVsnwprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), 4U, L"wtrn=%d", 555), -1);
    EXPECT_STREQ(wbuf.data(), L"wtrn");

    const auto fnOVsnwprintfS = UCRT::Resolve_o_stdio_common_vsnwprintf_s();
    ASSERT_TRUE(fnOVsnwprintfS.has_value());
    EXPECT_EQ(CallWStrNPrintfS(*fnOVsnwprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), 32U, L"owfull=%d", 666), 10);
    EXPECT_STREQ(wbuf.data(), L"owfull=666");
    EXPECT_EQ(CallWStrNPrintfS(*fnOVsnwprintfS, kStdioLegacyOpt, wbuf.data(), wbuf.size(), 5U, L"owtrn=%d", 666), -1);
    EXPECT_STREQ(wbuf.data(), L"owtrn");

    const auto fnVswscanf = UCRT::Resolve_stdio_common_vswscanf();
    ASSERT_TRUE(fnVswscanf.has_value());
    int wa = 0;
    EXPECT_EQ(CallWStrScanf(*fnVswscanf, kStdioLegacyOpt, L"512", 3U, L"%d", &wa), 1);
    EXPECT_EQ(wa, 512);

    const auto fnOVswscanf = UCRT::Resolve_o_stdio_common_vswscanf();
    ASSERT_TRUE(fnOVswscanf.has_value());
    int wb = 0;
    EXPECT_EQ(CallWStrScanf(*fnOVswscanf, kStdioLegacyOpt, L"1024", 4U, L"%d", &wb), 1);
    EXPECT_EQ(wb, 1024);

    // C. Narrow & wide FILE* stream formatters & scanners (base + _o_ twins = 16 exports)
    Fix::ScopedTempDir td(L"cbnt_stdio_common");
    ASSERT_TRUE(td.Valid());
    const std::wstring nfPathW = td.ChildPath(L"narrow_stream.txt");
    std::string nfPathA(nfPathW.size(), '\0');
    for (std::size_t i = 0U; i < nfPathW.size(); ++i)
    {
        nfPathA[i] = static_cast<char>(nfPathW[i]);
    }
    FILE* fp = nullptr;
    ASSERT_EQ(UCRT::Invokefopen_s(&fp, nfPathA.c_str(), "w+b").value_or(1), 0);
    ASSERT_NE(fp, nullptr);

    const auto fnVfprintf = UCRT::Resolve_stdio_common_vfprintf();
    const auto fnOVfprintf = UCRT::Resolve_o_stdio_common_vfprintf();
    const auto fnVfprintfP = UCRT::Resolve_stdio_common_vfprintf_p();
    const auto fnOVfprintfP = UCRT::Resolve_o_stdio_common_vfprintf_p();
    const auto fnVfprintfS = UCRT::Resolve_stdio_common_vfprintf_s();
    const auto fnOVfprintfS = UCRT::Resolve_o_stdio_common_vfprintf_s();
    const auto fnVfscanf = UCRT::Resolve_stdio_common_vfscanf();
    const auto fnOVfscanf = UCRT::Resolve_o_stdio_common_vfscanf();
    ASSERT_TRUE(fnVfprintf && fnOVfprintf && fnVfprintfP && fnOVfprintfP && fnVfprintfS && fnOVfprintfS && fnVfscanf && fnOVfscanf);

    EXPECT_GT(CallFilePrintf(*fnVfprintf, kStdioLegacyOpt, fp, "%d ", 10), 0);
    EXPECT_GT(CallFilePrintf(*fnOVfprintf, kStdioLegacyOpt, fp, "%d ", 20), 0);
    EXPECT_GT(CallFilePrintf(*fnVfprintfP, kStdioLegacyOpt, fp, "%1$d ", 30), 0);
    EXPECT_GT(CallFilePrintf(*fnOVfprintfP, kStdioLegacyOpt, fp, "%1$d ", 40), 0);
    EXPECT_GT(CallFilePrintf(*fnVfprintfS, kStdioLegacyOpt, fp, "%d ", 50), 0);
    EXPECT_GT(CallFilePrintf(*fnOVfprintfS, kStdioLegacyOpt, fp, "%d\n", 60), 0);
    EXPECT_TRUE(UCRT::Invokerewind(fp).has_value());

    int v1 = 0;
    int v2 = 0;
    int v3 = 0;
    int v4 = 0;
    int v5 = 0;
    int v6 = 0;
    EXPECT_EQ(CallFileScanf(*fnVfscanf, kStdioLegacyOpt, fp, "%d %d %d", &v1, &v2, &v3), 3);
    EXPECT_EQ(CallFileScanf(*fnOVfscanf, kStdioLegacyOpt, fp, "%d %d %d", &v4, &v5, &v6), 3);
    EXPECT_EQ(v1, 10);
    EXPECT_EQ(v2, 20);
    EXPECT_EQ(v3, 30);
    EXPECT_EQ(v4, 40);
    EXPECT_EQ(v5, 50);
    EXPECT_EQ(v6, 60);
    EXPECT_EQ(UCRT::Invokefclose(fp).value_or(-1), 0);

    // Wide FILE* stream
    const std::wstring wfPathW = td.ChildPath(L"wide_stream.txt");
    FILE* wfp = nullptr;
    ASSERT_EQ(UCRT::Invoke_wfopen_s(&wfp, wfPathW.c_str(), L"w+").value_or(1), 0);
    ASSERT_NE(wfp, nullptr);

    const auto fnVfwprintf = UCRT::Resolve_stdio_common_vfwprintf();
    const auto fnOVfwprintf = UCRT::Resolve_o_stdio_common_vfwprintf();
    const auto fnVfwprintfP = UCRT::Resolve_stdio_common_vfwprintf_p();
    const auto fnOVfwprintfP = UCRT::Resolve_o_stdio_common_vfwprintf_p();
    const auto fnVfwprintfS = UCRT::Resolve_stdio_common_vfwprintf_s();
    const auto fnOVfwprintfS = UCRT::Resolve_o_stdio_common_vfwprintf_s();
    const auto fnVfwscanf = UCRT::Resolve_stdio_common_vfwscanf();
    const auto fnOVfwscanf = UCRT::Resolve_o_stdio_common_vfwscanf();
    ASSERT_TRUE(fnVfwprintf && fnOVfwprintf && fnVfwprintfP && fnOVfwprintfP && fnVfwprintfS && fnOVfwprintfS && fnVfwscanf && fnOVfwscanf);

    EXPECT_GT(CallWFilePrintf(*fnVfwprintf, kStdioLegacyOpt, wfp, L"%d ", 100), 0);
    EXPECT_GT(CallWFilePrintf(*fnOVfwprintf, kStdioLegacyOpt, wfp, L"%d ", 200), 0);
    EXPECT_GT(CallWFilePrintf(*fnVfwprintfP, kStdioLegacyOpt, wfp, L"%1$d ", 300), 0);
    EXPECT_GT(CallWFilePrintf(*fnOVfwprintfP, kStdioLegacyOpt, wfp, L"%1$d ", 400), 0);
    EXPECT_GT(CallWFilePrintf(*fnVfwprintfS, kStdioLegacyOpt, wfp, L"%d ", 500), 0);
    EXPECT_GT(CallWFilePrintf(*fnOVfwprintfS, kStdioLegacyOpt, wfp, L"%d\n", 600), 0);
    EXPECT_TRUE(UCRT::Invokerewind(wfp).has_value());

    int w1 = 0;
    int w2 = 0;
    int w3 = 0;
    int w4 = 0;
    int w5 = 0;
    int w6 = 0;
    EXPECT_EQ(CallWFileScanf(*fnVfwscanf, kStdioLegacyOpt, wfp, L"%d %d %d", &w1, &w2, &w3), 3);
    EXPECT_EQ(CallWFileScanf(*fnOVfwscanf, kStdioLegacyOpt, wfp, L"%d %d %d", &w4, &w5, &w6), 3);
    EXPECT_EQ(w1, 100);
    EXPECT_EQ(w2, 200);
    EXPECT_EQ(w3, 300);
    EXPECT_EQ(w4, 400);
    EXPECT_EQ(w5, 500);
    EXPECT_EQ(w6, 600);
    EXPECT_EQ(UCRT::Invokefclose(wfp).value_or(-1), 0);
}

// ============================================================================
// 2. Missed Math/Heap/Drive/Case/Strerror/PushbackConio/Stack & Data Exports
// ============================================================================
TEST(Func_CapUcrtBase, RemainingLocalMathHeapConioPushbackAndDataExports)
{
    // Drive queries
    EXPECT_GE(UCRT::Invoke_o_getdrive().value_or(0), 1);
    EXPECT_NE(UCRT::Invoke_o_getdrives().value_or(0U), 0U);

    // Math _o__ twins
    EXPECT_NEAR(UCRT::Invoke_o_hypot(3.0, 4.0).value_or(0.0), 5.0, 1e-12);
    double ldOut = 0.0;
    EXPECT_EQ(UCRT::Invoke_o_ldexp(&ldOut, 1.5, 3).value_or(0), -1);
    EXPECT_DOUBLE_EQ(ldOut, 12.0);
    EXPECT_DOUBLE_EQ(UCRT::Invoke_o_logb(8.0).value_or(0.0), 3.0);
    if (const auto rLogbf = UCRT::Invoke_o_logbf(16.0f); rLogbf.has_value())
    {
        EXPECT_FLOAT_EQ(*rLogbf, 4.0f);
    }
    else
    {
#if defined(_WIN64)
        ADD_FAILURE() << "_o_logbf must exist on x64";
#endif
    }
    EXPECT_GT(UCRT::Invoke_o_nextafter(1.0, 2.0).value_or(0.0), 1.0);
    if (const auto rNextf = UCRT::Invoke_o_nextafterf(1.0f, 2.0f); rNextf.has_value())
    {
        EXPECT_GT(*rNextf, 1.0f);
    }
    else
    {
#if defined(_WIN64)
        ADD_FAILURE() << "_o_nextafterf must exist on x64";
#endif
    }

    // Case conversion _o__ twins
    EXPECT_EQ(UCRT::Invoke_o_tolower('Z').value_or(0), 'z');
    EXPECT_EQ(UCRT::Invoke_o_toupper('a').value_or(0), 'A');

    // Heap _o__realloc_base + _o__free_base round-trip
    void* p = UCRT::Invoke_o_malloc_base(32U).value_or(nullptr);
    ASSERT_NE(p, nullptr);
    std::memset(p, 0x3C, 32U);
    void* p2 = UCRT::Invoke_o_realloc_base(p, 96U).value_or(nullptr);
    ASSERT_NE(p2, nullptr);
    EXPECT_EQ(static_cast<const std::uint8_t*>(p2)[0], 0x3CU);
    EXPECT_EQ(static_cast<const std::uint8_t*>(p2)[31], 0x3CU);
    EXPECT_TRUE(UCRT::Invoke_o_free_base(p2).has_value());

    // Error string formatters (_o__strerror, _o__strerror_s, __wcserror, __wcserror_s)
    EXPECT_EQ(UCRT::Invoke_set_errno(2 /*ENOENT*/).value_or(-1), 0);
    const char* sErr = UCRT::Invoke_o_strerror("cbnt").value_or(nullptr);
    ASSERT_NE(sErr, nullptr);
    EXPECT_NE(std::strstr(sErr, "cbnt"), nullptr);
    std::array<char, 128> errBufA{};
    EXPECT_EQ(UCRT::Invoke_o_strerror_s(errBufA.data(), errBufA.size(), "cbnt").value_or(-1), 0);
    EXPECT_NE(std::strstr(errBufA.data(), "cbnt"), nullptr);

    const wchar_t* wErr = UCRT::Invoke_wcserror(L"cbnt").value_or(nullptr);
    ASSERT_NE(wErr, nullptr);
    EXPECT_NE(std::wcsstr(wErr, L"cbnt"), nullptr);
    std::array<wchar_t, 128> errBufW{};
    EXPECT_EQ(UCRT::Invoke_wcserror_s(errBufW.data(), errBufW.size(), L"cbnt").value_or(-1), 0);
    EXPECT_NE(std::wcsstr(errBufW.data(), L"cbnt"), nullptr);

    // Runtime helpers (_IsExceptionObjectToBeDestroyed, __initialize_lconv_for_unsigned_char, _resetstkoflw, _o__resetstkoflw)
    EXPECT_EQ(UCRT::Invoke_IsExceptionObjectToBeDestroyed(nullptr).value_or(-1), 1);
    EXPECT_EQ(UCRT::Invoke_initialize_lconv_for_unsigned_char().value_or(-1), 0);
    EXPECT_NE(UCRT::Invoke_resetstkoflw().value_or(0), 0);
    EXPECT_NE(UCRT::Invoke_o_resetstkoflw().value_or(0), 0);

    // Data exports live resolution & non-null table inspection
    const auto mbMap = UCRT::Resolve_mbcasemapAddress();
    ASSERT_TRUE(mbMap.has_value());
    EXPECT_NE(*mbMap, nullptr);

    const auto wct = UCRT::Resolve_wctypeAddress();
    ASSERT_TRUE(wct.has_value());
    ASSERT_NE(*wct, nullptr);
    const auto* wctWords = static_cast<const std::uint16_t*>(*wct);
    EXPECT_NE(wctWords[static_cast<std::size_t>('A') + 1U], 0U);

    const auto initEnv = UCRT::Resolve_dcrt_initial_narrow_environmentAddress();
    ASSERT_TRUE(initEnv.has_value());
    EXPECT_NE(*initEnv, nullptr);

    // Headless console single-character pushback buffer (18 exports — never blocks CONIN$)
    EXPECT_EQ(UCRT::Invoke_ungetch('A').value_or(-1), 'A');
    EXPECT_NE(UCRT::Invoke_kbhit().value_or(0), 0);
    EXPECT_EQ(UCRT::Invoke_getch_nolock().value_or(-1), 'A');

    EXPECT_EQ(UCRT::Invoke_ungetch_nolock('B').value_or(-1), 'B');
    EXPECT_EQ(UCRT::Invoke_getch().value_or(-1), 'B');

    EXPECT_EQ(UCRT::Invoke_ungetwch(static_cast<std::uint16_t>(L'C')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'C'));
    EXPECT_EQ(UCRT::Invoke_getwch_nolock().value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'C'));

    EXPECT_EQ(UCRT::Invoke_ungetwch_nolock(static_cast<std::uint16_t>(L'D')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'D'));
    EXPECT_EQ(UCRT::Invoke_getwch().value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'D'));

    // _o_ twins of pushback console-buffer exports
    EXPECT_EQ(UCRT::Invoke_o_ungetch('E').value_or(-1), 'E');
    EXPECT_NE(UCRT::Invoke_o_kbhit().value_or(0), 0);
    EXPECT_EQ(UCRT::Invoke_o_getch_nolock().value_or(-1), 'E');

    EXPECT_EQ(UCRT::Invoke_o_ungetch_nolock('F').value_or(-1), 'F');
    EXPECT_EQ(UCRT::Invoke_o_getch().value_or(-1), 'F');

    EXPECT_EQ(UCRT::Invoke_o_ungetwch(static_cast<std::uint16_t>(L'G')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'G'));
    EXPECT_EQ(UCRT::Invoke_o_getwch_nolock().value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'G'));

    EXPECT_EQ(UCRT::Invoke_o_ungetwch_nolock(static_cast<std::uint16_t>(L'H')).value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'H'));
    EXPECT_EQ(UCRT::Invoke_o_getwch().value_or(std::uint16_t{ 0 }), static_cast<std::uint16_t>(L'H'));
}

// ============================================================================
// 3. Isolated Subprocess Tests: Stdin Readers (16) + Termination/Abort/GS (11)
// ============================================================================
TEST(Func_CapUcrtBase, ChildIsolatedStdinReadersAndTerminationHandlers)
{
    const auto rStdin = Fix::RunSelfChildProbe("ucrt_cap_stdin_readers", 12000U);
    EXPECT_TRUE(rStdin.launched);
    EXPECT_FALSE(rStdin.timedOut);
    EXPECT_EQ(rStdin.exitCode, 0U);

    const auto rOCexit = Fix::RunSelfChildProbe("ucrt_cap_o_cexit", 8000U);
    EXPECT_TRUE(rOCexit.launched);
    EXPECT_FALSE(rOCexit.timedOut);
    EXPECT_EQ(rOCexit.exitCode, 0U);

    const std::array<const char*, 10> fatalSpecs = {
        "ucrt_cap_assert",
        "ucrt_cap_wassert",
        "ucrt_cap_purecall",
        "ucrt_cap_o_purecall",
        "ucrt_cap_o_terminate",
        "ucrt_cap_std_terminate",
        "ucrt_cap_unexpected",
        "ucrt_cap_gsfailure",
        "ucrt_cap_invparam_noreturn",
        "ucrt_cap_o_invparam_noreturn"
    };
    for (const char* spec : fatalSpecs)
    {
        const auto res = Fix::RunSelfChildProbe(spec, 8000U);
        EXPECT_TRUE(res.launched) << spec;
        EXPECT_FALSE(res.timedOut) << spec;
        EXPECT_NE(res.exitCode, 121U) << "CRT setup failed";
        EXPECT_NE(res.exitCode, 0U) << spec;
    }
}
