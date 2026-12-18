/// @file FuncCap_ShlwApi_Shell32.cpp
/// @brief Comprehensive multi-flow capability tests for remaining shlwapi.dll exports
///        (all Path*A/W, Str*A/W, Url*A/W, ParseURL, Assoc*, SHReg*/SH*Key/Value/Enum,
///        SHOpenRegStream*, SHCreateStreamOnFile*, IStream_*, IUnknown_*, SHAllocShared*,
///        SHFormatDateTime*, SHLoadIndirectString, GUIDFromStringW, QISearch, ThreadRef,
///        wnsprintf/wvnsprintf) and shell32.dll exports (DoEnvironmentSubst, Drive/LFN,
///        PIDL/IL*, SHBind*, SHCreateItem*/ShellItemArray/DataObject/StdEnumFmtEtc,
///        ExtractIcon*/DuplicateIcon, FindExecutable*, Path*, SHCreateDirectory*, Win32DeleteFile,
///        Shell_MergeMenus, and Str* forwarder parity).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/Ole32Exports.h>
#include <Layers/Shell32Exports.h>
#include <Layers/ShlwApiExports.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace SHL = CbNt::Layers::ShlwApi;
namespace SH32 = CbNt::Layers::Shell32;
namespace OLE = CbNt::Layers::Ole32;
namespace Fix = CbNt::Testing;

void ReleaseCom(void* p) noexcept
{
    if (p != nullptr)
    {
        static_cast<IUnknown*>(p)->Release();
    }
}

std::int32_t CallWvnsprintfA(char* dst, std::int32_t cch, const char* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const auto r = SHL::InvokewvnsprintfA(dst, cch, fmt, ap).value_or(-1);
    va_end(ap);
    return r;
}

std::int32_t CallWvnsprintfW(wchar_t* dst, std::int32_t cch, const wchar_t* fmt, ...)
{
    va_list ap{};
    va_start(ap, fmt);
    const auto r = SHL::InvokewvnsprintfW(dst, cch, fmt, ap).value_or(-1);
    va_end(ap);
    return r;
}

struct LocalParsedUrlA
{
    std::uint32_t cbSize;
    const char* pszProtocol;
    std::uint32_t cchProtocol;
    const char* pszSuffix;
    std::uint32_t cchSuffix;
    std::uint32_t nScheme;
};

struct LocalParsedUrlW
{
    std::uint32_t cbSize;
    const wchar_t* pszProtocol;
    std::uint32_t cchProtocol;
    const wchar_t* pszSuffix;
    std::uint32_t cchSuffix;
    std::uint32_t nScheme;
};

struct LocalStrRet
{
    std::uint32_t uType; // 2 = STRRET_CSTR
    union
    {
        wchar_t* pOleStr;
        std::uint32_t uOffset;
        char cStr[260];
    };
};

struct LocalDllVersionInfo
{
    std::uint32_t cbSize;
    std::uint32_t dwMajorVersion;
    std::uint32_t dwMinorVersion;
    std::uint32_t dwBuildNumber;
    std::uint32_t dwPlatformID;
};

struct LocalQiTab
{
    const GUID* piid;
    std::uint32_t dwOffset;
};

struct DummyComObj final : public IUnknown
{
    std::uint32_t refs{ 1U };
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override
    {
        static const LocalQiTab qit[2] = { { &IID_IUnknown, 0U }, { nullptr, 0U } };
        return SHL::InvokeQISearch(this, qit, &riid, ppv).value_or(E_FAIL);
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
};

struct ScopedComMta
{
    bool needUninit{ false };
    bool ok{ false };
    ScopedComMta() noexcept
    {
        const auto rCoInit = OLE::InvokeCoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (rCoInit.has_value() && (*rCoInit == S_OK || *rCoInit == S_FALSE))
        {
            needUninit = true;
            ok = true;
        }
        else if (rCoInit.has_value() && *rCoInit == static_cast<std::int32_t>(RPC_E_CHANGED_MODE))
        {
            ok = true;
        }
    }
    ~ScopedComMta() noexcept
    {
        if (needUninit)
        {
            CbNt::Testing::ExpectVoidOk(OLE::InvokeCoUninitialize(), "Ole32::CoUninitialize");
        }
    }
};

} // namespace

// ============================================================================
// 1. ShlwApi: Pure Path*, Str*, Url*, ParseURL*, Format/Conv & Utilities
// ============================================================================
TEST(Func_CapShlwApi, PathStringUrlFormattingAndCoreUtilities)
{
    // A. Version / Platform / Char / GUID / Encoding / Formatting
    LocalDllVersionInfo dvi{};
    dvi.cbSize = sizeof(dvi);
    EXPECT_EQ(SHL::InvokeDllGetVersion(std::bit_cast<std::uint32_t*>(&dvi)).value_or(-1), 0);
    EXPECT_GE(dvi.dwMajorVersion, 6U);
    EXPECT_GT(SHL::InvokeWhichPlatform().value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(SHL::InvokeIsInternetESCEnabled(), 0ULL, "InvokeIsInternetESCEnabled");
    CbNt::Testing::ExpectValEq(SHL::InvokeSHIsLowMemoryMachine(0U), 0ULL, "InvokeSHIsLowMemoryMachine");

    EXPECT_NE(SHL::InvokeIsCharSpaceA(' ').value_or(0), 0);
    EXPECT_EQ(SHL::InvokeIsCharSpaceA('A').value_or(1), 0);
    EXPECT_NE(SHL::InvokeIsCharSpaceW(L'\t').value_or(0), 0);
    EXPECT_NE(SHL::InvokeIntlStrEqWorkerA(0, "Alpha", "ALPHA", 5).value_or(0), 0);
    EXPECT_NE(SHL::InvokeIntlStrEqWorkerW(1, L"Beta", L"Beta", 4).value_or(0), 0);

    wchar_t guidStrW[] = L"{00000000-0000-0000-C000-000000000046}";
    GUID parsedGuid{};
    EXPECT_NE(SHL::InvokeGUIDFromStringW(guidStrW, &parsedGuid).value_or(0), 0);
    EXPECT_EQ(std::memcmp(&parsedGuid, &IID_IUnknown, sizeof(GUID)), 0);

    std::array<char, 64> langBuf{};
    std::uint32_t langLen = 64U;
    CbNt::Testing::ExpectValEq(SHL::InvokeGetAcceptLanguagesA(langBuf.data(), &langLen), 0ULL, "InvokeGetAcceptLanguagesA");

    std::array<char, 64> convA{};
    std::array<wchar_t, 64> convW{};
    EXPECT_GT(SHL::InvokeSHAnsiToAnsi("hello", convA.data(), 64).value_or(0), 0);
    EXPECT_STREQ(convA.data(), "hello");
    EXPECT_GT(SHL::InvokeSHAnsiToUnicode("hello", convW.data(), 64).value_or(0), 0);
    EXPECT_STREQ(convW.data(), L"hello");
    EXPECT_GT(SHL::InvokeSHUnicodeToAnsi(L"world", convA.data(), 64).value_or(0), 0);
    EXPECT_STREQ(convA.data(), "world");
    EXPECT_GT(SHL::InvokeSHUnicodeToAnsiCP(CP_UTF8, L"utf8", convA.data(), 64U).value_or(0), 0);
    EXPECT_STREQ(convA.data(), "utf8");
    EXPECT_GT(SHL::InvokeSHUnicodeToUnicode(L"wide", convW.data(), 64).value_or(0), 0);
    EXPECT_STREQ(convW.data(), L"wide");

    char mnemA[] = "&File";
    EXPECT_EQ(SHL::InvokeSHStripMneumonicA(mnemA).value_or('\0'), 'F');
    EXPECT_STREQ(mnemA, "File");
    wchar_t mnemW[] = L"&Edit";
    EXPECT_EQ(SHL::InvokeSHStripMneumonicW(mnemW).value_or(L'\0'), L'E');
    EXPECT_STREQ(mnemW, L"Edit");

    FILETIME ftNow{};
    ::GetSystemTimeAsFileTime(&ftNow);
    std::uint32_t dtFlags = 0x00000001U /*FDTF_SHORTTIME*/;
    std::array<char, 128> dtA{};
    EXPECT_GT(SHL::InvokeSHFormatDateTimeA(&ftNow, &dtFlags, dtA.data(), 128U).value_or(0), 0);
    std::array<wchar_t, 128> dtW{};
    EXPECT_GT(SHL::InvokeSHFormatDateTimeW(&ftNow, &dtFlags, dtW.data(), 128U).value_or(0), 0);

    std::array<wchar_t, 128> indW{};
    EXPECT_EQ(SHL::InvokeSHLoadIndirectString(L"PlainText", indW.data(), 128U, nullptr).value_or(-1), 0);
    EXPECT_STREQ(indW.data(), L"PlainText");

    // wnsprintfA/W + wvnsprintfA/W
    std::array<char, 64> fmtA{};
    EXPECT_EQ(SHL::InvokewnsprintfA(fmtA.data(), 64, "n=%d", 42).value_or(-1), 4);
    EXPECT_STREQ(fmtA.data(), "n=42");
    EXPECT_EQ(CallWvnsprintfA(fmtA.data(), 64, "v=%s", "ok"), 4);
    EXPECT_STREQ(fmtA.data(), "v=ok");

    std::array<wchar_t, 64> fmtW{};
    EXPECT_EQ(SHL::InvokewnsprintfW(fmtW.data(), 64, L"w=%d", 99).value_or(-1), 4);
    EXPECT_STREQ(fmtW.data(), L"w=99");
    EXPECT_EQ(CallWvnsprintfW(fmtW.data(), 64, L"wv=%ls", L"hi"), 5);
    EXPECT_STREQ(fmtW.data(), L"wv=hi");

    // B. Remaining Path*A/W APIs
    std::array<char, 16> rootA{};
    EXPECT_STREQ(SHL::InvokePathBuildRootA(rootA.data(), 2).value_or(nullptr), "C:\\");
    std::array<wchar_t, 16> rootW{};
    EXPECT_STREQ(SHL::InvokePathBuildRootW(rootW.data(), 2).value_or(nullptr), L"C:\\");

    std::array<char, 64> compA{};
    EXPECT_NE(SHL::InvokePathCompactPathExA(compA.data(), "C:\\Windows\\System32\\ntdll.dll", 18U, 0U).value_or(0), 0);
    std::array<wchar_t, 64> compW{};
    EXPECT_NE(SHL::InvokePathCompactPathExW(compW.data(), L"C:\\Windows\\System32\\ntdll.dll", 18U, 0U).value_or(0), 0);
    Fix::ScopedMemoryDc dc(16, 16);
    if (dc.Valid())
    {
        std::array<char, 64> dcPA = { "C:\\Windows\\System32\\ntdll.dll" };
        CbNt::Testing::ExpectBoolTrue(SHL::InvokePathCompactPathA(dc.Dc(), dcPA.data(), 40U), "InvokePathCompactPathA");
        std::array<wchar_t, 64> dcPW = { L"C:\\Windows\\System32\\ntdll.dll" };
        CbNt::Testing::ExpectBoolTrue(SHL::InvokePathCompactPathW(dc.Dc(), dcPW.data(), 40U), "InvokePathCompactPathW");
    }

    EXPECT_NE(SHL::InvokePathFindNextComponentA("C:\\foo\\bar").value_or(nullptr), nullptr);
    const char* suffixes[2] = { ".exe", ".dll" };
    EXPECT_STREQ(SHL::InvokePathFindSuffixArrayA("ntdll.dll", suffixes, 2).value_or(nullptr), ".dll");
    EXPECT_STREQ(SHL::InvokePathGetArgsA("app.exe /flag").value_or(nullptr), "/flag");
    EXPECT_NE(SHL::InvokePathGetCharTypeA('a').value_or(0U), 0U);
    EXPECT_NE(SHL::InvokePathGetCharTypeW(L'a').value_or(0U), 0U);
    EXPECT_EQ(SHL::InvokePathGetDriveNumberA("D:\\temp").value_or(-1), 3);
    EXPECT_NE(SHL::InvokePathIsFileSpecA("file.txt").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsLFNFileSpecA("long_file_name.txt").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsLFNFileSpecW(L"long_file_name.txt").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsNetworkPathA("\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsNetworkPathW(L"\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsPrefixA("C:\\Windows", "C:\\Windows\\System32").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsRelativeA("sub\\file.txt").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsRootA("C:\\").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsSameRootA("C:\\a", "C:\\b").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsUNCA("\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsUNCServerA("\\\\srv").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsUNCServerW(L"\\\\srv").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsUNCServerShareA("\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsUNCServerShareW(L"\\\\srv\\share").value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsURLA("https://example.com").value_or(0), 0);
    EXPECT_EQ(SHL::InvokePathMatchSpecExA("test.cpp", "*.cpp;*.h", 0x00000001U /*PMSF_MULTIPLE*/).value_or(-1), 0);

    std::array<char, 64> pBufA = { "HELLO" };
    EXPECT_NE(SHL::InvokePathMakePrettyA(pBufA.data()).value_or(0), 0);
    std::array<wchar_t, 64> pBufW = { L"HELLO" };
    EXPECT_NE(SHL::InvokePathMakePrettyW(pBufW.data()).value_or(0), 0);

    std::array<char, 64> icoA = { "shell32.dll,3" };
    EXPECT_EQ(SHL::InvokePathParseIconLocationA(icoA.data()).value_or(-1), 3);
    std::array<wchar_t, 64> icoW = { L"shell32.dll,5" };
    EXPECT_EQ(SHL::InvokePathParseIconLocationW(icoW.data()).value_or(-1), 5);

    std::array<char, 64> qA = { "C:\\my folder\\a.txt" };
    EXPECT_NE(SHL::InvokePathQuoteSpacesA(qA.data()).value_or(0), 0);
    EXPECT_NE(SHL::InvokePathUnquoteSpacesA(qA.data()).value_or(0), 0);

    std::array<char, 128> relA{};
    EXPECT_NE(SHL::InvokePathRelativePathToA(relA.data(), "C:\\a\\b", FILE_ATTRIBUTE_DIRECTORY, "C:\\a\\c\\d.txt", FILE_ATTRIBUTE_NORMAL).value_or(0), 0);

    std::array<char, 64> mutA = { "  C:\\dir\\file[1].txt arg  " };
    EXPECT_TRUE(SHL::InvokePathRemoveBlanksA(mutA.data()).has_value());
    EXPECT_TRUE(SHL::InvokePathRemoveArgsA(mutA.data()).has_value());
    EXPECT_NE(SHL::InvokePathRenameExtensionA(mutA.data(), ".log").value_or(0), 0);
    EXPECT_TRUE(SHL::InvokePathRemoveExtensionA(mutA.data()).has_value());
    EXPECT_TRUE(SHL::InvokePathUndecorateA(mutA.data()).has_value());
    EXPECT_NE(SHL::InvokePathRemoveFileSpecA(mutA.data()).value_or(0), 0);
    EXPECT_NE(SHL::InvokePathRemoveBackslashA(mutA.data()).value_or(nullptr), nullptr);
    EXPECT_NE(SHL::InvokePathSkipRootA("C:\\dir\\f.txt").value_or(nullptr), nullptr);
    std::array<char, 64> stpA = { "C:\\dir\\sub\\f.txt" };
    EXPECT_TRUE(SHL::InvokePathStripPathA(stpA.data()).has_value());
    EXPECT_STREQ(stpA.data(), "f.txt");
    std::array<char, 64> strtA = { "C:\\dir\\sub\\f.txt" };
    EXPECT_NE(SHL::InvokePathStripToRootA(strtA.data()).value_or(0), 0);
    EXPECT_STREQ(strtA.data(), "C:\\");
    std::array<wchar_t, 64> undecW = { L"C:\\dir\\name[2]" };
    EXPECT_TRUE(SHL::InvokePathUndecorateW(undecW.data()).has_value());

    std::array<char, MAX_PATH> qualA{};
    EXPECT_NE(SHL::InvokePathSearchAndQualifyA("test.txt", qualA.data(), MAX_PATH).value_or(0), 0);
    std::array<wchar_t, MAX_PATH> qualW{};
    EXPECT_NE(SHL::InvokePathSearchAndQualifyW(L"test.txt", qualW.data(), MAX_PATH).value_or(0), 0);
    std::array<char, MAX_PATH> unexA{};
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathUnExpandEnvStringsA("C:\\Windows\\System32", unexA.data(), MAX_PATH), "InvokePathUnExpandEnvStringsA");
    std::array<wchar_t, MAX_PATH> unexW{};
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathUnExpandEnvStringsW(L"C:\\Windows\\System32", unexW.data(), MAX_PATH), "InvokePathUnExpandEnvStringsW");
    std::array<char, MAX_PATH> fopA = { "ntdll.dll" };
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathFindOnPathA(fopA.data(), nullptr), "InvokePathFindOnPathA");
    std::array<wchar_t, MAX_PATH> fopW = { L"ntdll.dll" };
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathFindOnPathW(fopW.data(), nullptr), "InvokePathFindOnPathW");

    Fix::ScopedTempDir td(L"cbnt_shl_dir");
    ASSERT_TRUE(td.Valid());
    const std::wstring tdW = td.Path();
    std::string tdA(tdW.size(), '\0');
    for (std::size_t i = 0U; i < tdW.size(); ++i) tdA[i] = static_cast<char>(tdW[i]);
    EXPECT_NE(SHL::InvokePathIsDirectoryEmptyA(tdA.c_str()).value_or(0), 0);
    EXPECT_NE(SHL::InvokePathIsDirectoryEmptyW(tdW.c_str()).value_or(0), 0);
    std::uint32_t pfAttr = 0U;
    std::wstring mutTdW = tdW;
    EXPECT_NE(SHL::InvokePathFileExistsAndAttributesW(mutTdW.data(), &pfAttr).value_or(0U), 0U);
    EXPECT_EQ(SHL::InvokePathIsSystemFolderA(tdA.c_str(), 0U).value_or(1), 0);
    EXPECT_EQ(SHL::InvokePathIsSystemFolderW(tdW.c_str(), 0U).value_or(1), 0);
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathIsContentTypeA("file.txt", "text/plain"), "InvokePathIsContentTypeA");
    CbNt::Testing::ExpectBoolTrue(SHL::InvokePathIsContentTypeW(L"file.txt", L"text/plain"), "InvokePathIsContentTypeW");

    // C. Remaining Str*A/W APIs
    EXPECT_EQ(SHL::InvokeStrCSpnA("abcdef", "de").value_or(-1), 3);
    EXPECT_EQ(SHL::InvokeStrCSpnIA("abcdef", "DE").value_or(-1), 3);
    EXPECT_EQ(SHL::InvokeStrCSpnIW(L"abcdef", L"DE").value_or(-1), 3);
    EXPECT_EQ(SHL::InvokeStrSpnA("aaabbb", "a").value_or(-1), 3);
    EXPECT_STREQ(SHL::InvokeStrPBrkA("hello world", "ow").value_or(nullptr), "o world");

    std::array<char, 32> catA = { "ab" };
    EXPECT_STREQ(SHL::InvokeStrCatBuffA(catA.data(), "cd", 32).value_or(nullptr), "abcd");
    EXPECT_STREQ(SHL::InvokeStrNCatA(catA.data(), "efgh", 3).value_or(nullptr), "abcdef");
    std::array<wchar_t, 32> catW{};
    EXPECT_STREQ(SHL::InvokeStrCpyW(catW.data(), L"hi").value_or(nullptr), L"hi");
    EXPECT_STREQ(SHL::InvokeStrCatW(catW.data(), L"!").value_or(nullptr), L"hi!");
    EXPECT_STREQ(SHL::InvokeStrNCatW(catW.data(), L"1234", 3).value_or(nullptr), L"hi!12");
    EXPECT_EQ(SHL::InvokeStrCatChainW(catW.data(), 32U, 5U, L"Z").value_or(0U), 6U);

    EXPECT_STREQ(SHL::InvokeStrChrA("abcabc", 'b').value_or(nullptr), "bcabc");
    EXPECT_STREQ(SHL::InvokeStrChrIA("abcABC", 'B').value_or(nullptr), "bcABC");
    EXPECT_STREQ(SHL::InvokeStrChrNW(L"abcdef", L'c', 5U).value_or(nullptr), L"cdef");
    EXPECT_STREQ(SHL::InvokeStrChrNIW(L"abcdef", L'C', 5U).value_or(nullptr), L"cdef");
    EXPECT_STREQ(SHL::InvokeStrRChrA("abcabc", nullptr, 'b').value_or(nullptr), "bc");
    EXPECT_STREQ(SHL::InvokeStrRChrIA("abcABC", nullptr, 'b').value_or(nullptr), "BC");
    EXPECT_STREQ(SHL::InvokeStrStrA("hello world", "world").value_or(nullptr), "world");
    EXPECT_STREQ(SHL::InvokeStrStrIA("hello WORLD", "world").value_or(nullptr), "WORLD");
    EXPECT_STREQ(SHL::InvokeStrRStrIA("abABab", nullptr, "ab").value_or(nullptr), "ab");
    EXPECT_STREQ(SHL::InvokeStrRStrIW(L"abABab", nullptr, L"ab").value_or(nullptr), L"ab");

    EXPECT_EQ(SHL::InvokeStrCmpCA("abc", "abc").value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpCW(L"abc", L"abc").value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpICA("abc", "ABC").value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpICW(L"abc", L"ABC").value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpNCA("abcX", "abcY", 3).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpNCW(L"abcX", L"abcY", 3).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpNICA("abcX", "ABCY", 3).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeStrCmpNICW(L"abcX", L"ABCY", 3).value_or(1), 0);
    EXPECT_NE(SHL::InvokeStrIsIntlEqualA(0, "abc", "ABC", 3).value_or(0), 0);
    EXPECT_NE(SHL::InvokeStrIsIntlEqualW(0, L"abc", L"ABC", 3).value_or(0), 0);

    std::array<char, 64> szBufA{};
    EXPECT_NE(SHL::InvokeStrFormatByteSizeA(2048U, szBufA.data(), 64U).value_or(nullptr), nullptr);
    EXPECT_NE(SHL::InvokeStrFormatKBSizeA(4096LL, szBufA.data(), 64U).value_or(nullptr), nullptr);
    EXPECT_GT(SHL::InvokeStrFromTimeIntervalA(szBufA.data(), 64U, 65000U, 2).value_or(0), 0);

    std::int32_t i32 = 0;
    EXPECT_NE(SHL::InvokeStrToIntExA("0x2A", 1U /*STIF_SUPPORT_HEX*/, &i32).value_or(0), 0);
    EXPECT_EQ(i32, 42);
    std::int64_t i64 = 0;
    EXPECT_NE(SHL::InvokeStrToInt64ExA("10000000000", 0U, &i64).value_or(0), 0);
    EXPECT_EQ(i64, 10000000000LL);

    // StrRetToBufA/W + StrRetToStrA/W
    LocalStrRet sr{};
    sr.uType = 2U /*STRRET_CSTR*/;
    constexpr char kStrRetVal[] = "cbnt_strret";
    std::memcpy(sr.cStr, kStrRetVal, sizeof(kStrRetVal));
    std::array<char, 64> srBufA{};
    EXPECT_EQ(SHL::InvokeStrRetToBufA(&sr, nullptr, srBufA.data(), 64U).value_or(-1), 0);
    EXPECT_STREQ(srBufA.data(), "cbnt_strret");
    std::array<wchar_t, 64> srBufW{};
    EXPECT_EQ(SHL::InvokeStrRetToBufW(&sr, nullptr, srBufW.data(), 64U).value_or(-1), 0);
    EXPECT_STREQ(srBufW.data(), L"cbnt_strret");
    char* srAllocA = nullptr;
    EXPECT_EQ(SHL::InvokeStrRetToStrA(&sr, nullptr, &srAllocA).value_or(-1), 0);
    if (srAllocA != nullptr) { EXPECT_STREQ(srAllocA, "cbnt_strret"); ::CoTaskMemFree(srAllocA); }
    wchar_t* srAllocW = nullptr;
    EXPECT_EQ(SHL::InvokeStrRetToStrW(&sr, nullptr, &srAllocW).value_or(-1), 0);
    if (srAllocW != nullptr) { EXPECT_STREQ(srAllocW, L"cbnt_strret"); ::CoTaskMemFree(srAllocW); }

    // D. Remaining Url*A/W & ParseURLA/W APIs
    LocalParsedUrlA puA{};
    puA.cbSize = sizeof(puA);
    EXPECT_EQ(SHL::InvokeParseURLA("https://example.com/a", &puA).value_or(-1), 0);
    LocalParsedUrlW puW{};
    puW.cbSize = sizeof(puW);
    EXPECT_EQ(SHL::InvokeParseURLW(L"https://example.com/a", &puW).value_or(-1), 0);

    std::array<char, 256> uOutA{};
    std::uint32_t uLenA = 256U;
    EXPECT_EQ(SHL::InvokeUrlApplySchemeA("example.com", uOutA.data(), &uLenA, 0x00000001U /*URL_APPLY_DEFAULT*/).value_or(-1), 0);
    std::array<wchar_t, 256> uOutW{};
    std::uint32_t uLenW = 256U;
    EXPECT_EQ(SHL::InvokeUrlApplySchemeW(L"example.com", uOutW.data(), &uLenW, 0x00000001U).value_or(-1), 0);

    uLenA = 256U;
    EXPECT_EQ(SHL::InvokeUrlCreateFromPathA("C:\\Windows\\win.ini", uOutA.data(), &uLenA, 0U).value_or(-1), 0);
    std::array<char, 256> pFromU{};
    std::uint32_t pfLen = 256U;
    EXPECT_EQ(SHL::InvokePathCreateFromUrlA(uOutA.data(), pFromU.data(), &pfLen, 0U).value_or(-1), 0);
    wchar_t* pFromUAlloc = nullptr;
    const auto rFromUAlloc = SHL::InvokePathCreateFromUrlAlloc(L"file:///C:/Windows/win.ini", &pFromUAlloc, 0U);
    if (rFromUAlloc.has_value() && *rFromUAlloc == 0 && pFromUAlloc != nullptr)
    {
        ::LocalFree(pFromUAlloc);
    }

    uLenA = 256U;
    EXPECT_EQ(SHL::InvokeUrlEscapeA("https://example.com/a b", uOutA.data(), &uLenA, 0U).value_or(-1), 0);
    std::array<char, 256> unescA{};
    std::uint32_t unescLen = 256U;
    EXPECT_EQ(SHL::InvokeUrlUnescapeA(uOutA.data(), unescA.data(), &unescLen, 0U).value_or(-1), 0);
    EXPECT_STREQ(unescA.data(), "https://example.com/a b");

    EXPECT_EQ(SHL::InvokeUrlFixupW(L"http:/example.com", uOutW.data(), 256U).value_or(-1), 0);
    EXPECT_STREQ(SHL::InvokeUrlGetLocationA("https://example.com/p#sec1").value_or(nullptr), "#sec1");
    uLenA = 256U;
    EXPECT_EQ(SHL::InvokeUrlGetPartA("https://example.com/p", uOutA.data(), &uLenA, 2U /*URL_PART_HOSTNAME*/, 0U).value_or(-1), 0);
    EXPECT_STREQ(uOutA.data(), "example.com");
    std::array<std::uint8_t, 8> uHash{};
    EXPECT_EQ(SHL::InvokeUrlHashA("https://example.com", uHash.data(), 8U).value_or(-1), 0);
    EXPECT_NE(SHL::InvokeUrlIsA("https://example.com", 0U /*URLIS_URL*/).value_or(0), 0);
    EXPECT_EQ(SHL::InvokeUrlIsNoHistoryA("https://example.com").value_or(1), 0);
    EXPECT_NE(SHL::InvokeUrlIsOpaqueA("mailto:a@b.com").value_or(0), 0);
}

// ============================================================================
// 2. ShlwApi: Registry, Streams, SharedMem, COM Helpers, Assoc, Palette, ThreadRef
// ============================================================================
TEST(Func_CapShlwApi, RegistryStreamsSharedMemAssocComAndPaletteHelpers)
{
    ScopedComMta com;
    ASSERT_TRUE(com.ok);

    // A. Temporary HKCU SH* registry CRUD + SHOpenRegStream* + SHReg*
    const std::wstring regSubW = L"Software\\CBNT_ShlReg_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(::GetTickCount64());
    std::string regSubA(regSubW.size(), '\0');
    for (std::size_t i = 0U; i < regSubW.size(); ++i) regSubA[i] = static_cast<char>(regSubW[i]);
    HKEY hRoot = nullptr;
    ASSERT_EQ(::RegCreateKeyExW(HKEY_CURRENT_USER, regSubW.c_str(), 0U, nullptr, 0U, KEY_ALL_ACCESS, nullptr, &hRoot, nullptr), ERROR_SUCCESS);

    const char valA[] = "cbnt_val";
    EXPECT_EQ(SHL::InvokeSHSetValueA(hRoot, "Sub1", "v1", REG_SZ, valA, static_cast<std::uint32_t>(sizeof(valA))).value_or(1), 0);
    std::array<char, 64> gotA{};
    std::uint32_t gotType = 0U;
    std::uint32_t gotSz = 64U;
    EXPECT_EQ(SHL::InvokeSHGetValueA(hRoot, "Sub1", "v1", &gotType, gotA.data(), &gotSz).value_or(1), 0);
    EXPECT_STREQ(gotA.data(), "cbnt_val");

    gotSz = 64U;
    EXPECT_EQ(SHL::InvokeSHRegGetValueA(hRoot, "Sub1", "v1", 0x0000FFFFU /*RRF_RT_ANY*/, &gotType, gotA.data(), &gotSz).value_or(1), 0);
    std::array<wchar_t, 64> gotW{};
    std::uint32_t gotSzW = 128U;
    EXPECT_EQ(SHL::InvokeSHRegGetValueW(hRoot, L"Sub1", L"v1", 0x0000FFFFU, &gotType, gotW.data(), &gotSzW).value_or(1), 0);

    std::uint32_t cSub = 0U, maxSub = 0U, cVal = 0U, maxVal = 0U;
    EXPECT_EQ(SHL::InvokeSHQueryInfoKeyA(hRoot, &cSub, &maxSub, &cVal, &maxVal).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeSHQueryInfoKeyW(hRoot, &cSub, &maxSub, &cVal, &maxVal).value_or(1), 0);
    std::array<char, 64> ekA{};
    std::uint32_t ekLen = 64U;
    EXPECT_EQ(SHL::InvokeSHEnumKeyExA(hRoot, 0U, ekA.data(), &ekLen).value_or(1), 0);
    std::array<wchar_t, 64> ekW{};
    ekLen = 64U;
    EXPECT_EQ(SHL::InvokeSHEnumKeyExW(hRoot, 0U, ekW.data(), &ekLen).value_or(1), 0);

    HKEY hDup = SHL::InvokeSHRegDuplicateHKey(hRoot).value_or(nullptr);
    ASSERT_NE(hDup, nullptr);
    EXPECT_EQ(SHL::InvokeSHCopyKeyA(hRoot, "Sub1", hDup, 0U).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeSHCopyKeyW(hRoot, L"Sub1", hDup, 0U).value_or(1), 0);
    gotSz = 64U;
    EXPECT_EQ(SHL::InvokeSHQueryValueExA(hRoot, "v1", nullptr, &gotType, gotA.data(), &gotSz).value_or(1), 0);
    std::array<char, 64> evNameA{};
    std::uint32_t evNameLen = 64U;
    gotSz = 64U;
    EXPECT_EQ(SHL::InvokeSHEnumValueA(hRoot, 0U, evNameA.data(), &evNameLen, &gotType, gotA.data(), &gotSz).value_or(1), 0);
    std::array<wchar_t, 64> evNameW{};
    evNameLen = 64U;
    gotSzW = 128U;
    EXPECT_EQ(SHL::InvokeSHEnumValueW(hRoot, 0U, evNameW.data(), &evNameLen, &gotType, gotW.data(), &gotSzW).value_or(1), 0);

    EXPECT_EQ(SHL::InvokeSHRegSetPathA(hRoot, "Sub1", "pA", "C:\\Windows", 0U).value_or(1), 0);
    std::array<char, MAX_PATH> regPathA{};
    EXPECT_EQ(SHL::InvokeSHRegGetPathA(hRoot, "Sub1", "pA", regPathA.data(), 0U).value_or(1), 0);
    EXPECT_EQ(SHL::InvokeSHRegSetPathW(hRoot, L"Sub1", L"pW", L"C:\\Windows", 0U).value_or(1), 0);
    std::array<wchar_t, MAX_PATH> regPathW{};
    EXPECT_EQ(SHL::InvokeSHRegGetPathW(hRoot, L"Sub1", L"pW", regPathW.data(), 0U).value_or(1), 0);
    CbNt::Testing::ExpectValNe(SHL::InvokeSHRegGetIntW(hRoot, L"missing", 77), 0ULL, "InvokeSHRegGetIntW");

    // SHOpenRegStreamA/W + SHOpenRegStream2A/W
    const auto rRs1 = SHL::InvokeSHOpenRegStream2A(hRoot, "Sub1", "s1", STGM_READWRITE);
    CbNt::Testing::ExpectPtrNonNull(rRs1, "SHOpenRegStream2A");
    if (rRs1.has_value() && *rRs1 != nullptr) ReleaseCom(*rRs1);
    const auto rRs2 = SHL::InvokeSHOpenRegStream2W(hRoot, L"Sub1", L"s2", STGM_READWRITE);
    CbNt::Testing::ExpectPtrNonNull(rRs2, "SHOpenRegStream2W");
    if (rRs2.has_value() && *rRs2 != nullptr) ReleaseCom(*rRs2);
    const auto rRs3 = SHL::InvokeSHOpenRegStreamA(hRoot, "Sub1", "s3", STGM_READWRITE);
    CbNt::Testing::ExpectPtrNonNull(rRs3, "SHOpenRegStreamA");
    if (rRs3.has_value() && *rRs3 != nullptr) ReleaseCom(*rRs3);
    const auto rRs4 = SHL::InvokeSHOpenRegStreamW(hRoot, L"Sub1", L"s4", STGM_READWRITE);
    CbNt::Testing::ExpectPtrNonNull(rRs4, "SHOpenRegStreamW");
    if (rRs4.has_value() && *rRs4 != nullptr) ReleaseCom(*rRs4);

    // SHReg USKey CRUD (A/W)
    void* hUs = nullptr;
    const auto rUsCreate = SHL::InvokeSHRegCreateUSKeyA(regSubA.c_str(), KEY_ALL_ACCESS, nullptr, &hUs, 0x00000002U /*SHREGSET_FORCE_HKCU*/);
    if (rUsCreate.has_value() && *rUsCreate == 0 && hUs != nullptr)
    {
        EXPECT_EQ(SHL::InvokeSHRegWriteUSValueA(hUs, "usv", REG_SZ, valA, static_cast<std::uint32_t>(sizeof(valA)), 0x00000002U).value_or(1), 0);
        gotSz = 64U;
        EXPECT_EQ(SHL::InvokeSHRegQueryUSValueA(hUs, "usv", &gotType, gotA.data(), &gotSz, 0, nullptr, 0U).value_or(1), 0);
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegQueryInfoUSKeyA(hUs, &cSub, &maxSub, &cVal, &maxVal, 0U /*SHREGENUM_DEFAULT*/), 0ULL, "InvokeSHRegQueryInfoUSKeyA");
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegQueryInfoUSKeyW(hUs, &cSub, &maxSub, &cVal, &maxVal, 0U), 0ULL, "InvokeSHRegQueryInfoUSKeyW");
        ekLen = 64U;
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegEnumUSKeyA(hUs, 0U, ekA.data(), &ekLen, 0U), 0ULL, "InvokeSHRegEnumUSKeyA");
        ekLen = 64U;
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegEnumUSKeyW(hUs, 0U, ekW.data(), &ekLen, 0U), 0ULL, "InvokeSHRegEnumUSKeyW");
        evNameLen = 64U;
        gotSz = 64U;
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegEnumUSValueA(hUs, 0U, evNameA.data(), &evNameLen, &gotType, gotA.data(), &gotSz, 0U), 0ULL, "InvokeSHRegEnumUSValueA");
        evNameLen = 64U;
        gotSzW = 128U;
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegEnumUSValueW(hUs, 0U, evNameW.data(), &evNameLen, &gotType, gotW.data(), &gotSzW, 0U), 0ULL, "InvokeSHRegEnumUSValueW");
        EXPECT_EQ(SHL::InvokeSHRegDeleteUSValueA(hUs, "usv", 0x00000001U /*SHREGDEL_HKCU*/).value_or(1), 0);
        CbNt::Testing::ExpectValEq(SHL::InvokeSHRegCloseUSKey(hUs), 0ULL, "InvokeSHRegCloseUSKey");
    }
    EXPECT_EQ(SHL::InvokeSHRegGetBoolUSValueA(regSubA.c_str(), "nope", 0, 1).value_or(0), 1);
    EXPECT_EQ(SHL::InvokeSHRegGetBoolUSValueW(regSubW.c_str(), L"nope", 0, 1).value_or(0), 1);
    EXPECT_EQ(SHL::InvokeSHRegGetBoolValueFromHKCUHKLM(regSubW.c_str(), L"nope", 1).value_or(0), 1);

    EXPECT_EQ(SHL::InvokeSHDeleteValueA(hRoot, "Sub1", "v1").value_or(1), 0);
    EXPECT_EQ(SHL::InvokeSHDeleteKeyA(hRoot, "Sub1").value_or(1), 0);
    ::RegCloseKey(hDup);
    ::RegCloseKey(hRoot);
    static_cast<void>(::RegDeleteTreeW(HKEY_CURRENT_USER, regSubW.c_str()));

    // B. File Streams + IStream_WriteStr / IStream_ReadStr
    Fix::ScopedTempDir td(L"cbnt_shl_stm");
    ASSERT_TRUE(td.Valid());
    const std::wstring sfW = td.ChildPath(L"s1.bin");
    std::string sfA(sfW.size(), '\0');
    for (std::size_t i = 0U; i < sfW.size(); ++i) sfA[i] = static_cast<char>(sfW[i]);

    void* pStmW = nullptr;
    ASSERT_EQ(SHL::InvokeSHCreateStreamOnFileEx(sfW.c_str(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, FILE_ATTRIBUTE_NORMAL, 1, nullptr, &pStmW).value_or(-1), 0);
    ASSERT_EQ(SHL::InvokeIStream_WriteStr(pStmW, L"CBNT-Stream-Str").value_or(-1), 0);
    LARGE_INTEGER zPos{};
    static_cast<IStream*>(pStmW)->Seek(zPos, STREAM_SEEK_SET, nullptr);
    wchar_t* readBackW = nullptr;
    ASSERT_EQ(SHL::InvokeIStream_ReadStr(pStmW, &readBackW).value_or(-1), 0);
    ASSERT_NE(readBackW, nullptr);
    EXPECT_STREQ(readBackW, L"CBNT-Stream-Str");
    ::CoTaskMemFree(readBackW);
    ReleaseCom(pStmW);

    void* pStmA = nullptr;
    ASSERT_EQ(SHL::InvokeSHCreateStreamOnFileA(sfA.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, &pStmA).value_or(-1), 0);
    ReleaseCom(pStmA);
    void* pStmW2 = nullptr;
    ASSERT_EQ(SHL::InvokeSHCreateStreamOnFileW(sfW.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, &pStmW2).value_or(-1), 0);
    ReleaseCom(pStmW2);

    // C. SHAllocShared / SHLockShared / SHUnlockShared / SHFreeShared
    const std::array<std::uint8_t, 16> shData = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    const DWORD pid = ::GetCurrentProcessId();
    HANDLE hShared = SHL::InvokeSHAllocShared(shData.data(), 16U, pid).value_or(nullptr);
    ASSERT_NE(hShared, nullptr);
    void* pLocked = SHL::InvokeSHLockShared(hShared, pid).value_or(nullptr);
    ASSERT_NE(pLocked, nullptr);
    EXPECT_EQ(std::memcmp(pLocked, shData.data(), 16U), 0);
    EXPECT_NE(SHL::InvokeSHUnlockShared(pLocked).value_or(0), 0);
    EXPECT_NE(SHL::InvokeSHFreeShared(hShared, pid).value_or(0), 0);

    // D. QISearch, IUnknown_Set, IUnknown_AtomicRelease, ThreadRef, Assoc*, Palette, Menu, WorkerWindow
    DummyComObj dummy;
    void* pUnk = nullptr;
    EXPECT_EQ(dummy.QueryInterface(IID_IUnknown, &pUnk), S_OK);
    EXPECT_EQ(pUnk, &dummy);
    void* pHeld = nullptr;
    EXPECT_TRUE(SHL::InvokeIUnknown_Set(&pHeld, &dummy).has_value());
    EXPECT_EQ(pHeld, &dummy);
    EXPECT_TRUE(SHL::InvokeIUnknown_AtomicRelease(&pHeld).has_value());
    EXPECT_EQ(pHeld, nullptr);
    dummy.Release();

    std::int32_t thRefCnt = 0;
    void* pThRef = nullptr;
    ASSERT_EQ(SHL::InvokeSHCreateThreadRef(&thRefCnt, &pThRef).value_or(-1), 0);
    EXPECT_EQ(SHL::InvokeSHSetThreadRef(pThRef).value_or(-1), 0);
    void* pGotThRef = nullptr;
    EXPECT_EQ(SHL::InvokeSHGetThreadRef(&pGotThRef).value_or(-1), 0);
    ReleaseCom(pGotThRef);
    EXPECT_EQ(SHL::InvokeSHSetThreadRef(nullptr).value_or(-1), 0);
    ReleaseCom(pThRef);

    std::uint32_t pType = 0U, pFlag = 0U;
    wchar_t* pTypeStr = nullptr;
    const auto rPerc = SHL::InvokeAssocGetPerceivedType(L".txt", &pType, &pFlag, &pTypeStr);
    if (rPerc.has_value() && *rPerc == 0 && pTypeStr != nullptr)
    {
        ::CoTaskMemFree(pTypeStr);
    }
    std::array<char, 260> assocA{};
    std::uint32_t assocLen = 260U;
    CbNt::Testing::ExpectValEq(SHL::InvokeAssocQueryStringA(0U, 2U /*ASSOCSTR_EXECUTABLE*/, ".txt", nullptr, assocA.data(), &assocLen), 0ULL, "InvokeAssocQueryStringA");
    HKEY hkAssoc = nullptr;
    const auto rAssocKey = SHL::InvokeAssocQueryKeyW(0U, 1U /*ASSOCKEY_SHELLEXECCLASS*/, L".txt", nullptr, &hkAssoc);
    if (rAssocKey.has_value() && *rAssocKey == 0 && hkAssoc != nullptr)
    {
        std::array<wchar_t, 260> assocByKeyW{};
        std::uint32_t abkLen = 260U;
        CbNt::Testing::ExpectValEq(SHL::InvokeAssocQueryStringByKeyW(0U, 3U /*ASSOCSTR_FRIENDLYDOCNAME*/, hkAssoc, nullptr, assocByKeyW.data(), &abkLen), 0ULL, "InvokeAssocQueryStringByKeyW");
        ::RegCloseKey(hkAssoc);
    }

    HPALETTE hPal = SHL::InvokeSHCreateShellPalette(nullptr).value_or(nullptr);
    if (hPal != nullptr)
    {
        ::DeleteObject(hPal);
    }
    std::array<std::uint8_t, 32768> cmap{};
    EXPECT_EQ(SHL::InvokeSHGetInverseCMAP(cmap.data(), static_cast<std::uint32_t>(cmap.size())).value_or(-1), 0);

    HMENU hMenu = ::CreateMenu();
    if (hMenu != nullptr)
    {
        ::AppendMenuW(hMenu, MF_STRING, 1001U, L"Item");
        EXPECT_EQ(SHL::InvokeGetMenuPosFromID(hMenu, 1001U).value_or(-1), 0);
        ::DestroyMenu(hMenu);
    }
    HWND hWork = SHL::InvokeSHCreateWorkerWindowW(nullptr, HWND_MESSAGE, 0U, 0U, nullptr, 0U).value_or(nullptr);
    if (hWork != nullptr)
    {
        EXPECT_EQ(SHL::InvokeSHIsChildOrSelf(hWork, hWork).value_or(-1), 0 /*S_OK*/);
        ::DestroyWindow(hWork);
    }
}

// ============================================================================
// 3. Shell32: PIDLs, ShellItems, KnownFolders, Icons, Paths, EnvSubst, Menus, Str*
// ============================================================================
TEST(Func_CapShell32, PidlsShellItemsIconsPathsEnvSubstMenusAndStrParity)
{
    ScopedComMta com;
    ASSERT_TRUE(com.ok);

    // A. Version, Process Queries, EnvSubst, Drive/LFN, CLSID, Alloc
    LocalDllVersionInfo dvi{};
    dvi.cbSize = sizeof(dvi);
    EXPECT_EQ(SH32::InvokeDllGetVersion(std::bit_cast<std::uint32_t*>(&dvi)).value_or(-1), 0);
    EXPECT_GE(dvi.dwMajorVersion, 10U);
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDllCanUnloadNow(), "InvokeDllCanUnloadNow");
    EXPECT_EQ(SH32::InvokeIsDesktopExplorerProcess().value_or(1), 0);
    EXPECT_EQ(SH32::InvokeIsProcessAnExplorer().value_or(1), 0);

    std::array<char, 260> envA = { "%SystemRoot%\\System32" };
    EXPECT_NE(SH32::InvokeDoEnvironmentSubstA(envA.data(), 260U).value_or(0U), 0U);
    std::array<wchar_t, 260> envW = { L"%SystemRoot%\\System32" };
    EXPECT_NE(SH32::InvokeDoEnvironmentSubstW(envW.data(), 260U).value_or(0U), 0U);

    EXPECT_GT(SH32::InvokeDriveType(2).value_or(0), 0);
    EXPECT_GT(SH32::InvokeRealDriveType(2, 0).value_or(0), 0);
    EXPECT_NE(SH32::InvokeIsLFNDrive(L"C:\\").value_or(0), 0);
    EXPECT_NE(SH32::InvokeIsLFNDriveA("C:\\").value_or(0), 0);
    EXPECT_NE(SH32::InvokeIsLFNDriveW(L"C:\\").value_or(0), 0);
    CbNt::Testing::ExpectValEq(SH32::InvokeIsNetDrive(2), 0ULL, "InvokeIsNetDrive");

    GUID shClsid{};
    EXPECT_EQ(SH32::InvokeSHCLSIDFromString(L"{00000000-0000-0000-C000-000000000046}", &shClsid).value_or(-1), 0);
    EXPECT_EQ(std::memcmp(&shClsid, &IID_IUnknown, sizeof(GUID)), 0);

    void* pShMem = SH32::InvokeSHAlloc(64U).value_or(nullptr);
    ASSERT_NE(pShMem, nullptr);
    ::CoTaskMemFree(pShMem);

    wchar_t* appUserModelId = nullptr;
    const auto rAumid = SH32::InvokeGetCurrentProcessExplicitAppUserModelID(&appUserModelId);
    if (rAumid.has_value() && *rAumid == 0 && appUserModelId != nullptr)
    {
        ::CoTaskMemFree(appUserModelId);
    }

    // ReadCabinetState returns FALSE when HKCU\...\Explorer\CabinetState\Settings does not exist yet on a clean VM,
    // while still populating defaults (cLength == 12, nVersion == 2).
    std::array<std::uint8_t, 64> cabState{};
    const auto rCab = SH32::InvokeReadCabinetState(cabState.data(), 64);
    ASSERT_TRUE(rCab.has_value());
    EXPECT_TRUE(*rCab == 0 || *rCab == 1);
    EXPECT_EQ(cabState[0], 12U);
    EXPECT_EQ(cabState[2], 2U);

    // B. Temp Directory + SHCreateDirectory* + Win32DeleteFile + PIDL + ShellItem + Stream
    Fix::ScopedTempDir td(L"cbnt_sh32");
    ASSERT_TRUE(td.Valid());
    const std::wstring subDirW = td.ChildPath(L"sh_sub_w");
    EXPECT_EQ(SH32::InvokeSHCreateDirectory(nullptr, subDirW.c_str()).value_or(-1), 0);
    const std::wstring subDirA_W = td.ChildPath(L"sh_sub_a");
    std::string subDirA(subDirA_W.size(), '\0');
    for (std::size_t i = 0U; i < subDirA_W.size(); ++i) subDirA[i] = static_cast<char>(subDirA_W[i]);
    EXPECT_EQ(SH32::InvokeSHCreateDirectoryExA(nullptr, subDirA.c_str(), nullptr).value_or(-1), 0);

    Fix::ScopedTempFile tf(td, L"del_me.txt", "bye");
    ASSERT_TRUE(tf.Valid());
    EXPECT_NE(SH32::InvokeWin32DeleteFile(tf.Path().c_str()).value_or(0), 0);

    // Path helpers
    std::array<wchar_t, MAX_PATH> pqBuf{};
    const std::size_t copyLen = td.Path().size() < (MAX_PATH - 1U) ? td.Path().size() : (MAX_PATH - 1U);
    std::memcpy(pqBuf.data(), td.Path().c_str(), copyLen * sizeof(wchar_t));
    pqBuf[copyLen] = L'\0';
    EXPECT_TRUE(SH32::InvokePathQualify(pqBuf.data()).has_value());
    EXPECT_TRUE(SH32::InvokePathGetShortPath(pqBuf.data()).has_value());
    EXPECT_EQ(SH32::InvokePathIsSlowW(td.Path().c_str(), FILE_ATTRIBUTE_DIRECTORY).value_or(1), 0);
    EXPECT_EQ(SH32::InvokePathIsSlowA(subDirA.c_str(), FILE_ATTRIBUTE_DIRECTORY).value_or(1), 0);

    // PIDL create, stream save/load, ShellItem, BindToParent, ShellItemArray, DataObject
    void* pidl = SH32::InvokeILCreateFromPath(td.Path().c_str()).value_or(nullptr);
    ASSERT_NE(pidl, nullptr);

    void* pStm = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pStm).value_or(-1), 0);
    EXPECT_EQ(SH32::InvokeILSaveToStream(pStm, pidl).value_or(-1), 0);
    LARGE_INTEGER z{};
    static_cast<IStream*>(pStm)->Seek(z, STREAM_SEEK_SET, nullptr);
    void* pidlLoaded = nullptr;
    EXPECT_EQ(SH32::InvokeILLoadFromStreamEx(pStm, &pidlLoaded).value_or(-1), 0);
    if (pidlLoaded != nullptr) ::CoTaskMemFree(pidlLoaded);
    ReleaseCom(pStm);

    void* pParentFolder = nullptr;
    void* pidlChild = nullptr;
    const auto rBindPar = SH32::InvokeSHBindToParent(pidl, &IID_IUnknown, &pParentFolder, &pidlChild);
    if (rBindPar.has_value() && *rBindPar == 0 && pParentFolder != nullptr)
    {
        ReleaseCom(pParentFolder);
    }
    void* pShellItem = nullptr;
    const auto rShItem = SH32::InvokeSHCreateShellItem(nullptr, nullptr, pidl, &pShellItem);
    if (rShItem.has_value() && *rShItem == 0 && pShellItem != nullptr)
    {
        void* pArr = nullptr;
        const auto rArrItem = SH32::InvokeSHCreateShellItemArrayFromShellItem(pShellItem, &IID_IUnknown, &pArr);
        if (rArrItem.has_value() && *rArrItem == 0 && pArr != nullptr)
        {
            ReleaseCom(pArr);
        }
        ReleaseCom(pShellItem);
    }
    const void* pidlList[1] = { pidl };
    void* pArrId = nullptr;
    const auto rArrIds = SH32::InvokeSHCreateShellItemArrayFromIDLists(1U, pidlList, &pArrId);
    if (rArrIds.has_value() && *rArrIds == 0 && pArrId != nullptr)
    {
        ReleaseCom(pArrId);
    }
    const auto rSpecPidl = SH32::InvokeSHCloneSpecialIDList(nullptr, 0x0024 /*CSIDL_WINDOWS*/, 0);
    if (rSpecPidl.has_value() && *rSpecPidl != nullptr) ::CoTaskMemFree(*rSpecPidl);
    ::CoTaskMemFree(pidl);

    // KnownFolder item (FOLDERID_Windows = {F38BF404-1D43-42F2-9305-67DE0B28FC23})
    GUID kfidWin = { 0xF38BF404U, 0x1D43U, 0x42F2U, { 0x93U, 0x05U, 0x67U, 0xDEU, 0x0BU, 0x28U, 0xFCU, 0x23U } };
    void* pWinItem = nullptr;
    const auto rWinItem = SH32::InvokeSHCreateItemInKnownFolder(&kfidWin, 0U, nullptr, &IID_IUnknown, &pWinItem);
    if (rWinItem.has_value() && *rWinItem == 0 && pWinItem != nullptr)
    {
        ReleaseCom(pWinItem);
    }

    // COM factory helpers
    void* pEnumFmt = nullptr;
    FORMATETC fe{};
    fe.cfFormat = CF_TEXT;
    fe.dwAspect = DVASPECT_CONTENT;
    fe.lindex = -1;
    fe.tymed = TYMED_HGLOBAL;
    const auto rEnumFmt = SH32::InvokeSHCreateStdEnumFmtEtc(1U, &fe, &pEnumFmt);
    if (rEnumFmt.has_value() && *rEnumFmt == 0 && pEnumFmt != nullptr)
    {
        ReleaseCom(pEnumFmt);
    }
    void* pDefIco = nullptr;
    const auto rDefIco = SH32::InvokeSHCreateDefaultExtractIcon(&IID_IUnknown, &pDefIco);
    if (rDefIco.has_value() && *rDefIco == 0 && pDefIco != nullptr)
    {
        ReleaseCom(pDefIco);
    }
    void* pFileIco = nullptr;
    const auto rFileIco = SH32::InvokeSHCreateFileExtractIconW(L"test.txt", FILE_ATTRIBUTE_NORMAL, &IID_IUnknown, &pFileIco);
    if (rFileIco.has_value() && *rFileIco == 0 && pFileIco != nullptr)
    {
        ReleaseCom(pFileIco);
    }
    void* pAutoPlayMk = nullptr;
    const auto rAutoPlayMk = SH32::InvokeSHCreateQueryCancelAutoPlayMoniker(&pAutoPlayMk);
    if (rAutoPlayMk.has_value() && *rAutoPlayMk == 0 && pAutoPlayMk != nullptr)
    {
        ReleaseCom(pAutoPlayMk);
    }
    void* pAssocReg = nullptr;
    const auto rAssocReg = SH32::InvokeSHCreateAssociationRegistration(&IID_IUnknown, &pAssocReg);
    if (rAssocReg.has_value() && *rAssocReg == 0 && pAssocReg != nullptr)
    {
        ReleaseCom(pAssocReg);
    }
    void* pAssocEnum = nullptr;
    const auto rAssocEnum = SH32::InvokeSHAssocEnumHandlers(L".txt", 0U, &pAssocEnum);
    if (rAssocEnum.has_value() && *rAssocEnum == 0 && pAssocEnum != nullptr)
    {
        ReleaseCom(pAssocEnum);
    }

    // C. Icon Extraction & Duplication (on shell32.dll itself)
    std::array<char, MAX_PATH> sysA{};
    const auto slA = ::GetSystemDirectoryA(sysA.data(), MAX_PATH);
    std::array<wchar_t, MAX_PATH> sysW{};
    const auto slW = ::GetSystemDirectoryW(sysW.data(), MAX_PATH);
    const std::string sh32A = std::string(sysA.data(), slA) + "\\shell32.dll";
    const std::wstring sh32W = std::wstring(sysW.data(), slW) + L"\\shell32.dll";

    EXPECT_GT(SH32::InvokeExtractIconExA(sh32A.c_str(), -1, nullptr, nullptr, 0U).value_or(0U), 0U);
    EXPECT_GT(SH32::InvokeExtractIconExW(sh32W.c_str(), -1, nullptr, nullptr, 0U).value_or(0U), 0U);
    HICON hIco1 = SH32::InvokeExtractIconW(::GetModuleHandleW(nullptr), sh32W.c_str(), 0U).value_or(nullptr);
    if (hIco1 != nullptr && std::bit_cast<std::uintptr_t>(hIco1) > 1U)
    {
        HICON hDup = SH32::InvokeDuplicateIcon(nullptr, hIco1).value_or(nullptr);
        if (hDup != nullptr) ::DestroyIcon(hDup);
        ::DestroyIcon(hIco1);
    }
    HICON hLg = nullptr;
    HICON hSm = nullptr;
    const auto rDefExtIco = SH32::InvokeSHDefExtractIconW(sh32W.c_str(), 0, 0U, &hLg, &hSm, 0x00100020U);
    if (rDefExtIco.has_value() && *rDefExtIco == 0)
    {
        if (hLg != nullptr) ::DestroyIcon(hLg);
        if (hSm != nullptr) ::DestroyIcon(hSm);
    }
    CbNt::Testing::ExpectValEq(SH32::InvokeShell_GetCachedImageIndexW(sh32W.c_str(), 0, 0U), 0ULL, "InvokeShell_GetCachedImageIndexW");
    CbNt::Testing::ExpectValEq(SH32::InvokeShell_GetCachedImageIndexA(sh32A.c_str(), 0, 0U), 0ULL, "InvokeShell_GetCachedImageIndexA");

    // Menu merge & DragAcceptFiles on HWND_MESSAGE
    HMENU m1 = ::CreateMenu();
    HMENU m2 = ::CreateMenu();
    if (m1 != nullptr && m2 != nullptr)
    {
        ::AppendMenuW(m2, MF_STRING, 10U, L"Sub");
        CbNt::Testing::ExpectValNe(SH32::InvokeShell_MergeMenus(m1, m2, 0U, 100U, 200U, 0U), 0ULL, "InvokeShell_MergeMenus");
    }
    if (m1 != nullptr) ::DestroyMenu(m1);
    if (m2 != nullptr) ::DestroyMenu(m2);
    Fix::ScopedMessageWindow msgWin;
    if (msgWin.Valid())
    {
        EXPECT_TRUE(SH32::InvokeDragAcceptFiles(msgWin.Get(), 1).has_value());
        EXPECT_TRUE(SH32::InvokeDragAcceptFiles(msgWin.Get(), 0).has_value());
    }

    // D. Shell32 Str* forwarder parity (16 exports)
    EXPECT_STREQ(SH32::InvokeStrChrA("hello", 'l').value_or(nullptr), "llo");
    EXPECT_STREQ(SH32::InvokeStrChrIA("hello", 'L').value_or(nullptr), "llo");
    EXPECT_STREQ(SH32::InvokeStrChrW(L"hello", L'l').value_or(nullptr), L"llo");
    EXPECT_STREQ(SH32::InvokeStrChrIW(L"hello", L'L').value_or(nullptr), L"llo");
    EXPECT_EQ(SH32::InvokeStrCmpNA("abcX", "abcY", 3).value_or(1), 0);
    EXPECT_EQ(SH32::InvokeStrCmpNIA("abcX", "ABCY", 3).value_or(1), 0);
    EXPECT_EQ(SH32::InvokeStrCmpNW(L"abcX", L"abcY", 3).value_or(1), 0);
    EXPECT_EQ(SH32::InvokeStrCmpNIW(L"abcX", L"ABCY", 3).value_or(1), 0);
    EXPECT_STREQ(SH32::InvokeStrRChrA("ababa", nullptr, 'b').value_or(nullptr), "ba");
    EXPECT_STREQ(SH32::InvokeStrRChrIA("abABa", nullptr, 'b').value_or(nullptr), "Ba");
    EXPECT_STREQ(SH32::InvokeStrRChrW(L"ababa", nullptr, L'b').value_or(nullptr), L"ba");
    EXPECT_STREQ(SH32::InvokeStrRChrIW(L"abABa", nullptr, L'b').value_or(nullptr), L"Ba");
    EXPECT_STREQ(SH32::InvokeStrStrA("hello world", "world").value_or(nullptr), "world");
    EXPECT_STREQ(SH32::InvokeStrStrIA("hello WORLD", "world").value_or(nullptr), "WORLD");
    EXPECT_STREQ(SH32::InvokeStrStrW(L"hello world", L"world").value_or(nullptr), L"world");
    EXPECT_STREQ(SH32::InvokeStrStrIW(L"hello WORLD", L"world").value_or(nullptr), L"WORLD");
    EXPECT_STREQ(SH32::InvokeStrRStrIA("abABab", nullptr, "ab").value_or(nullptr), "ab");
    EXPECT_STREQ(SH32::InvokeStrRStrIW(L"abABab", nullptr, L"ab").value_or(nullptr), L"ab");
}
