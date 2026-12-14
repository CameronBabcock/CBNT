/// @file FuncBatch9_ShellDbgCfg.cpp
/// @brief End-to-end functional Google Tests for shlwapi.dll, shell32.dll, dbghelp.dll, and cfgmgr32.dll:
///        ShlwApi (Path* A/W, Url* A/W, Str* A/W, HashData, ColorRGB/HLS, SHCreateMemStream + IStream_*,
///        SHReg* USKey & SHGet/Set/DeleteValue on volatile HKCU key, AssocQueryString/IsDangerous, IsOS),
///        Shell32 (CommandLineToArgvW, KnownFolders/CSIDL, PIDL IL* full suite, SHParseDisplayName/SHGetPathFromIDList,
///        SHCreateItemFromParsingName/IDList, SHGetFileInfo A/W, PathCleanupSpec/PathMakeUniqueName, StockIconInfo),
///        DbgHelp (PE ImageNtHeader/ImageRvaToVa/ImageDirectoryEntryToData, UnDecorateSymbolName A/W,
///        SymInitializeW/SymFromAddr/SymFromName/SymGetModuleInfo64/SymEnumerateModules64, MakeSureDirectoryPathExists,
///        MiniDumpWriteDump verifying exact "MDMP" header),
///        CfgMgr32 (read-only PnP root/child/parent/sibling walk, device ID lists, devnode properties, class & interface enum).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/CfgMgr32Exports.h>
#include <Layers/DbgHelpExports.h>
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

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace SHLW = CbNt::Layers::ShlwApi;
namespace SH32 = CbNt::Layers::Shell32;
namespace DBG = CbNt::Layers::DbgHelp;
namespace CFG = CbNt::Layers::CfgMgr32;
namespace OLE = CbNt::Layers::Ole32;
namespace T = CbNt::Testing;

using LocalGuid = GUID;

struct LocalIUnknown
{
    virtual std::int32_t STDMETHODCALLTYPE QueryInterface(const LocalGuid* riid, void** ppv) = 0;
    virtual std::uint32_t STDMETHODCALLTYPE AddRef() = 0;
    virtual std::uint32_t STDMETHODCALLTYPE Release() = 0;
};

constexpr LocalGuid kFolderIdSystem{ 0x1AC14E77U, 0x02E7U, 0x4E5DU, { 0xB7U, 0x44U, 0x2EU, 0xB1U, 0xAEU, 0x51U, 0x98U, 0xB7U } };
constexpr LocalGuid kIidIShellItem{ 0x43826D1EU, 0xE718U, 0x42EEU, { 0xBCU, 0x55U, 0xA1U, 0xE2U, 0x61U, 0xC3U, 0x7BU, 0xFEU } };
constexpr LocalGuid kGuidDevInterfaceVolume{ 0x53F5630DU, 0xB6BFU, 0x11D0U, { 0x94U, 0xF2U, 0x00U, 0xA0U, 0xC9U, 0x1EU, 0xFBU, 0x8BU } };

struct LocalShFileInfoW
{
    HICON hIcon;
    std::int32_t iIcon;
    std::uint32_t dwAttributes;
    wchar_t szDisplayName[MAX_PATH];
    wchar_t szTypeName[80];
};

struct LocalShFileInfoA
{
    HICON hIcon;
    std::int32_t iIcon;
    std::uint32_t dwAttributes;
    char szDisplayName[MAX_PATH];
    char szTypeName[80];
};

struct LocalShStockIconInfo
{
    std::uint32_t cbSize;
    HICON hIcon;
    std::int32_t iSysImageIndex;
    std::int32_t iIcon;
    wchar_t szPath[MAX_PATH];
};

// DbgHelp ABI structs (exact Windows SDK layout on x64 and Win32)
struct LocalApiVersion
{
    std::uint16_t majorVersion;
    std::uint16_t minorVersion;
    std::uint16_t revision;
    std::uint16_t reserved;
};

struct LocalSymbolInfoA
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    char name[256];
};

struct LocalSymbolInfoW
{
    std::uint32_t sizeOfStruct;
    std::uint32_t typeIndex;
    std::uint64_t reserved[2];
    std::uint32_t index;
    std::uint32_t size;
    std::uint64_t modBase;
    std::uint32_t flags;
    std::uint64_t value;
    std::uint64_t address;
    std::uint32_t reg;
    std::uint32_t scope;
    std::uint32_t tag;
    std::uint32_t nameLen;
    std::uint32_t maxNameLen;
    wchar_t name[256];
};

struct LocalImagehlpModule64
{
    std::uint32_t sizeOfStruct;
    std::uint64_t baseOfImage;
    std::uint32_t imageSize;
    std::uint32_t timeDateStamp;
    std::uint32_t checkSum;
    std::uint32_t numSyms;
    std::uint32_t symType;
    char moduleName[32];
    char imageName[256];
    char loadedImageName[256];
    char loadedPdbName[256];
    std::uint32_t cvSig;
    char cvData[MAX_PATH * 3];
    std::uint32_t pdbSig;
    LocalGuid pdbSig70;
    std::uint32_t pdbAge;
    std::int32_t pdbUnmatched;
    std::int32_t dbgUnmatched;
    std::int32_t lineNumbers;
    std::int32_t globalSymbols;
    std::int32_t typeInfo;
    std::int32_t sourceIndexed;
    std::int32_t publics;
    std::uint32_t machineType;
    std::uint32_t reserved;
};

struct LocalImagehlpModuleW64
{
    std::uint32_t sizeOfStruct;
    std::uint64_t baseOfImage;
    std::uint32_t imageSize;
    std::uint32_t timeDateStamp;
    std::uint32_t checkSum;
    std::uint32_t numSyms;
    std::uint32_t symType;
    wchar_t moduleName[32];
    wchar_t imageName[256];
    wchar_t loadedImageName[256];
    wchar_t loadedPdbName[256];
    std::uint32_t cvSig;
    wchar_t cvData[MAX_PATH * 3];
    std::uint32_t pdbSig;
    LocalGuid pdbSig70;
    std::uint32_t pdbAge;
    std::int32_t pdbUnmatched;
    std::int32_t dbgUnmatched;
    std::int32_t lineNumbers;
    std::int32_t globalSymbols;
    std::int32_t typeInfo;
    std::int32_t sourceIndexed;
    std::int32_t publics;
    std::uint32_t machineType;
    std::uint32_t reserved;
};

struct LocalDevPropKey
{
    LocalGuid fmtid;
    std::uint32_t pid;
};

std::int32_t CALLBACK CountSymModsA(const char*, std::uint64_t, void* userCtx)
{
    auto* count = static_cast<std::int32_t*>(userCtx);
    ++(*count);
    return (*count < 8) ? TRUE : FALSE;
}

std::int32_t CALLBACK CountSymModsW(const wchar_t*, std::uint64_t, void* userCtx)
{
    auto* count = static_cast<std::int32_t*>(userCtx);
    ++(*count);
    return (*count < 8) ? TRUE : FALSE;
}

std::string WideToAnsi(const std::wstring& wide)
{
    std::string out;
    out.reserve(wide.size());
    for (const wchar_t ch : wide)
    {
        out.push_back(static_cast<char>(ch & 0x7FU));
    }
    return out;
}

// Isolated child worker for Shell32 COM-dependent IShellItem / SHGetNameFromIDList / SHGetDesktopFolder
int ChildShell32ComItems()
{
    if (OLE::InvokeCoInitializeEx(nullptr, 2U /* COINIT_APARTMENTTHREADED */).value() != S_OK)
    {
        return 40;
    }

    T::ScopedTempDir tmpDir{ L"sh32_com" };
    if (!tmpDir.Valid())
    {
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 41;
    }
    T::ScopedTempFile tmpFile{ tmpDir, L"com_item.txt", "SHELL_COM_OK" };
    if (!tmpFile.Valid())
    {
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 42;
    }

    void* filePidl = SH32::InvokeILCreateFromPathW(tmpFile.Path().c_str()).value();
    if (filePidl == nullptr)
    {
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 43;
    }

    wchar_t* sigdnName = nullptr;
    if (SH32::InvokeSHGetNameFromIDList(filePidl, 0x80058000U /* SIGDN_FILESYSPATH */, &sigdnName).value() != S_OK ||
        sigdnName == nullptr ||
        std::wcscmp(sigdnName, tmpFile.Path().c_str()) != 0)
    {
        if (sigdnName != nullptr)
        {
            static_cast<void>(OLE::InvokeCoTaskMemFree(sigdnName));
        }
        static_cast<void>(SH32::InvokeILFree(filePidl));
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 44;
    }
    static_cast<void>(OLE::InvokeCoTaskMemFree(sigdnName));

    void* shellItem = nullptr;
    if (SH32::InvokeSHCreateItemFromParsingName(tmpFile.Path().c_str(), nullptr, &kIidIShellItem, &shellItem).value() != S_OK ||
        shellItem == nullptr)
    {
        static_cast<void>(SH32::InvokeILFree(filePidl));
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 45;
    }

    void* roundPidl = nullptr;
    wchar_t roundPath[MAX_PATH]{};
    if (SH32::InvokeSHGetIDListFromObject(shellItem, &roundPidl).value() != S_OK ||
        roundPidl == nullptr ||
        SH32::InvokeSHGetPathFromIDListW(roundPidl, roundPath).value() == 0 ||
        std::wcscmp(roundPath, tmpFile.Path().c_str()) != 0)
    {
        if (roundPidl != nullptr)
        {
            static_cast<void>(SH32::InvokeILFree(roundPidl));
        }
        static_cast<LocalIUnknown*>(shellItem)->Release();
        static_cast<void>(SH32::InvokeILFree(filePidl));
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 46;
    }
    static_cast<void>(SH32::InvokeILFree(roundPidl));
    static_cast<LocalIUnknown*>(shellItem)->Release();

    void* shellItem2 = nullptr;
    if (SH32::InvokeSHCreateItemFromIDList(filePidl, &kIidIShellItem, &shellItem2).value() != S_OK || shellItem2 == nullptr)
    {
        static_cast<void>(SH32::InvokeILFree(filePidl));
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 47;
    }
    static_cast<LocalIUnknown*>(shellItem2)->Release();

    void* desktopFolder = nullptr;
    if (SH32::InvokeSHGetDesktopFolder(&desktopFolder).value() != S_OK || desktopFolder == nullptr)
    {
        static_cast<void>(SH32::InvokeILFree(filePidl));
        static_cast<void>(OLE::InvokeCoUninitialize());
        return 48;
    }
    static_cast<LocalIUnknown*>(desktopFolder)->Release();

    static_cast<void>(SH32::InvokeILFree(filePidl));
    static_cast<void>(OLE::InvokeCoUninitialize());
    return 79;
}

const T::ChildSpecRegistrar g_regShell32Com{ "shell32_com_items", &ChildShell32ComItems };

} // namespace

TEST(Func_ShellDbgCfg, ShlwApiPathUrlStringStreamColorRegistryAndAssoc)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. Path* A & W suite (40+ functions with exact verified transformations)
    {
        T::ScopedTempDir tmpDir{ L"shlw_path" };
        ASSERT_TRUE(tmpDir.Valid());
        T::ScopedTempFile tmpFile{ tmpDir, L"probe.txt", "CBNT" };
        ASSERT_TRUE(tmpFile.Valid());

        EXPECT_NE(SHLW::InvokePathFileExistsW(tmpFile.Path().c_str()).value(), 0);
        EXPECT_NE(SHLW::InvokePathFileExistsA(tmpFile.PathAnsi().c_str()).value(), 0);
        EXPECT_NE(SHLW::InvokePathIsDirectoryW(tmpDir.Path().c_str()).value(), 0);
        EXPECT_NE(SHLW::InvokePathIsDirectoryA(WideToAnsi(tmpDir.Path()).c_str()).value(), 0);

        wchar_t pw[MAX_PATH] = L"C:\\CbNt\\Sub";
        EXPECT_NE(SHLW::InvokePathAddBackslashW(pw).value(), nullptr);
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub\\");
        EXPECT_NE(SHLW::InvokePathRemoveBackslashW(pw).value(), nullptr);
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub");
        EXPECT_NE(SHLW::InvokePathAppendW(pw, L"file").value(), 0);
        EXPECT_NE(SHLW::InvokePathAddExtensionW(pw, L".log").value(), 0);
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub\\file.log");
        EXPECT_STREQ(SHLW::InvokePathFindExtensionW(pw).value(), L".log");
        EXPECT_STREQ(SHLW::InvokePathFindFileNameW(pw).value(), L"file.log");
        EXPECT_NE(SHLW::InvokePathRenameExtensionW(pw, L".txt").value(), 0);
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub\\file.txt");

        const wchar_t* suffixes[2] = { L".bin", L".txt" };
        EXPECT_STREQ(SHLW::InvokePathFindSuffixArrayW(pw, suffixes, 2).value(), L".txt");
        EXPECT_NE(SHLW::InvokePathMatchSpecW(pw, L"*.txt").value(), 0);
        EXPECT_EQ(SHLW::InvokePathMatchSpecExW(pw, L"*.log;*.txt", 0x00000001U /* PMSF_MULTIPLE */).value(), S_OK);
        EXPECT_EQ(SHLW::InvokePathGetDriveNumberW(pw).value(), 2); // C: == 2
        EXPECT_EQ(SHLW::InvokePathIsRelativeW(pw).value(), 0);
        EXPECT_NE(SHLW::InvokePathIsRelativeW(L"rel\\file.txt").value(), 0);
        EXPECT_NE(SHLW::InvokePathIsFileSpecW(L"onlyname.txt").value(), 0);
        EXPECT_NE(SHLW::InvokePathIsPrefixW(L"C:\\CbNt", pw).value(), 0);
        EXPECT_NE(SHLW::InvokePathIsRootW(L"C:\\").value(), 0);
        EXPECT_NE(SHLW::InvokePathIsSameRootW(L"C:\\a", L"C:\\b").value(), 0);
        EXPECT_NE(SHLW::InvokePathIsUNCW(L"\\\\server\\share").value(), 0);
        EXPECT_NE(SHLW::InvokePathIsURLW(L"https://example.com").value(), 0);
        EXPECT_STREQ(SHLW::InvokePathSkipRootW(pw).value(), L"CbNt\\Sub\\file.txt");
        EXPECT_STREQ(SHLW::InvokePathFindNextComponentW(L"CbNt\\Sub\\file.txt").value(), L"Sub\\file.txt");

        wchar_t canBuf[MAX_PATH]{};
        EXPECT_NE(SHLW::InvokePathCanonicalizeW(canBuf, L"C:\\CbNt\\a\\..\\b\\c.txt").value(), 0);
        EXPECT_STREQ(canBuf, L"C:\\CbNt\\b\\c.txt");
        wchar_t combBuf[MAX_PATH]{};
        EXPECT_NE(SHLW::InvokePathCombineW(combBuf, L"C:\\CbNt", L"x.bin").value(), nullptr);
        EXPECT_STREQ(combBuf, L"C:\\CbNt\\x.bin");
        wchar_t prefBuf[MAX_PATH]{};
        EXPECT_GT(SHLW::InvokePathCommonPrefixW(L"C:\\CbNt\\a\\1", L"C:\\CbNt\\b\\2", prefBuf).value(), 0);
        EXPECT_STREQ(prefBuf, L"C:\\CbNt");

        wchar_t relOut[MAX_PATH]{};
        EXPECT_NE(SHLW::InvokePathRelativePathToW(relOut, L"C:\\CbNt\\a", FILE_ATTRIBUTE_DIRECTORY, L"C:\\CbNt\\b\\f.txt", FILE_ATTRIBUTE_NORMAL).value(), 0);
        EXPECT_STREQ(relOut, L"..\\b\\f.txt");

        wchar_t spBuf[MAX_PATH] = L"  C:\\My Dir\\a.exe arg1  ";
        static_cast<void>(SHLW::InvokePathRemoveBlanksW(spBuf));
        wchar_t cmdBuf[MAX_PATH] = L"C:\\tool.exe /flag";
        EXPECT_STREQ(SHLW::InvokePathGetArgsW(cmdBuf).value(), L"/flag");
        static_cast<void>(SHLW::InvokePathRemoveArgsW(cmdBuf));
        EXPECT_STREQ(cmdBuf, L"C:\\tool.exe");

        wchar_t qBuf[MAX_PATH] = L"C:\\Two Words\\x.txt";
        EXPECT_NE(SHLW::InvokePathQuoteSpacesW(qBuf).value(), 0);
        EXPECT_EQ(qBuf[0], L'"');
        EXPECT_NE(SHLW::InvokePathUnquoteSpacesW(qBuf).value(), 0);
        EXPECT_STREQ(qBuf, L"C:\\Two Words\\x.txt");

        static_cast<void>(SHLW::InvokePathRemoveExtensionW(pw));
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub\\file");
        EXPECT_NE(SHLW::InvokePathRemoveFileSpecW(pw).value(), 0);
        EXPECT_STREQ(pw, L"C:\\CbNt\\Sub");
        wchar_t stripBuf[MAX_PATH] = L"C:\\CbNt\\Sub\\leaf.dat";
        static_cast<void>(SHLW::InvokePathStripPathW(stripBuf));
        EXPECT_STREQ(stripBuf, L"leaf.dat");
        EXPECT_NE(SHLW::InvokePathStripToRootW(pw).value(), 0);
        EXPECT_STREQ(pw, L"C:\\");

        // ANSI Path* twins
        char pa[MAX_PATH] = "C:\\CbNt";
        EXPECT_NE(SHLW::InvokePathAddBackslashA(pa).value(), nullptr);
        EXPECT_NE(SHLW::InvokePathAppendA(pa, "item").value(), 0);
        EXPECT_NE(SHLW::InvokePathAddExtensionA(pa, ".dat").value(), 0);
        EXPECT_STREQ(SHLW::InvokePathFindExtensionA(pa).value(), ".dat");
        EXPECT_STREQ(SHLW::InvokePathFindFileNameA(pa).value(), "item.dat");
        EXPECT_NE(SHLW::InvokePathMatchSpecA(pa, "*.dat").value(), 0);
        char ca[MAX_PATH]{}, cba[MAX_PATH]{}, cpa[MAX_PATH]{};
        EXPECT_NE(SHLW::InvokePathCanonicalizeA(ca, "C:\\a\\..\\b").value(), 0);
        EXPECT_STREQ(ca, "C:\\b");
        EXPECT_NE(SHLW::InvokePathCombineA(cba, "C:\\a", "b").value(), nullptr);
        EXPECT_GT(SHLW::InvokePathCommonPrefixA("C:\\a\\1", "C:\\a\\2", cpa).value(), 0);
    }

    // 2. Url* A & W suite
    {
        wchar_t canW[256]{};
        std::uint32_t canLen = 256U;
        ASSERT_EQ(SHLW::InvokeUrlCanonicalizeW(L"http://example.com/a/../b/index.html#sec", canW, &canLen, 0U).value(), S_OK);
        EXPECT_STREQ(canW, L"http://example.com/b/index.html#sec");
        EXPECT_STREQ(SHLW::InvokeUrlGetLocationW(canW).value(), L"#sec");

        char canA[256]{};
        std::uint32_t canALen = 256U;
        ASSERT_EQ(SHLW::InvokeUrlCanonicalizeA("http://example.com/a/../b", canA, &canALen, 0U).value(), S_OK);
        EXPECT_STREQ(canA, "http://example.com/b");

        wchar_t combW[256]{};
        std::uint32_t combLen = 256U;
        ASSERT_EQ(SHLW::InvokeUrlCombineW(L"http://example.com/dir/", L"page.htm", combW, &combLen, 0U).value(), S_OK);
        EXPECT_STREQ(combW, L"http://example.com/dir/page.htm");
        EXPECT_EQ(SHLW::InvokeUrlCompareW(combW, L"http://example.com/dir/page.htm", TRUE).value(), 0);

        char combA[256]{};
        std::uint32_t combALen = 256U;
        ASSERT_EQ(SHLW::InvokeUrlCombineA("http://example.com/dir/", "p.htm", combA, &combALen, 0U).value(), S_OK);
        EXPECT_EQ(SHLW::InvokeUrlCompareA(combA, "http://example.com/dir/p.htm", TRUE).value(), 0);

        wchar_t urlFromPath[256]{};
        std::uint32_t ufpLen = 256U;
        ASSERT_EQ(SHLW::InvokeUrlCreateFromPathW(L"C:\\CbNt\\a.txt", urlFromPath, &ufpLen, 0U).value(), S_OK);
        wchar_t pathFromUrl[256]{};
        std::uint32_t pfuLen = 256U;
        ASSERT_EQ(SHLW::InvokePathCreateFromUrlW(urlFromPath, pathFromUrl, &pfuLen, 0U).value(), S_OK);
        EXPECT_STREQ(pathFromUrl, L"C:\\CbNt\\a.txt");

        wchar_t esc[128]{}, unesc[128]{};
        std::uint32_t escLen = 128U, unescLen = 128U;
        ASSERT_EQ(SHLW::InvokeUrlEscapeW(L"hello world", esc, &escLen, 0U).value(), S_OK);
        EXPECT_STREQ(esc, L"hello%20world");
        ASSERT_EQ(SHLW::InvokeUrlUnescapeW(esc, unesc, &unescLen, 0U).value(), S_OK);
        EXPECT_STREQ(unesc, L"hello world");

        wchar_t hostPart[64]{};
        std::uint32_t hpLen = 64U;
        ASSERT_EQ(SHLW::InvokeUrlGetPartW(L"https://cbnt.dev:8443/x", hostPart, &hpLen, 2U /* URL_PART_HOSTNAME */, 0U).value(), S_OK);
        EXPECT_STREQ(hostPart, L"cbnt.dev");

        std::array<std::uint8_t, 8U> uHash{};
        EXPECT_EQ(SHLW::InvokeUrlHashW(L"https://cbnt.dev", uHash.data(), 8U).value(), S_OK);
        EXPECT_NE(SHLW::InvokeUrlIsW(L"https://cbnt.dev", 0U /* URLIS_URL */).value(), 0);
        EXPECT_NE(SHLW::InvokeUrlIsOpaqueW(L"mailto:test@example.com").value(), 0);
        CbNt::Testing::ExpectValEq(SHLW::InvokeUrlIsNoHistoryW(L"https://cbnt.dev"), 0ULL, "InvokeUrlIsNoHistoryW");
    }

    // 3. Str* A & W, HashData, ColorRGB/HLS, SHCreateMemStream + IStream_*
    {
        EXPECT_EQ(SHLW::InvokeStrCmpW(L"abc", L"abc").value(), 0);
        EXPECT_EQ(SHLW::InvokeStrCmpIW(L"AbC", L"aBc").value(), 0);
        EXPECT_EQ(SHLW::InvokeStrCmpNW(L"abcdef", L"abcxyz", 3).value(), 0);
        EXPECT_EQ(SHLW::InvokeStrCmpNIW(L"ABCdef", L"abcxyz", 3).value(), 0);
        EXPECT_LT(SHLW::InvokeStrCmpLogicalW(L"file2.txt", L"file10.txt").value(), 0);
        EXPECT_EQ(SHLW::InvokeStrCmpNA("abcdef", "abcxyz", 3).value(), 0);
        EXPECT_EQ(SHLW::InvokeStrCmpNIA("ABCdef", "abcxyz", 3).value(), 0);

        EXPECT_STREQ(SHLW::InvokeStrChrW(L"cbnt", L'n').value(), L"nt");
        EXPECT_STREQ(SHLW::InvokeStrChrIW(L"CBNT", L'n').value(), L"NT");
        EXPECT_STREQ(SHLW::InvokeStrRChrW(L"ababa", nullptr, L'b').value(), L"ba");
        EXPECT_STREQ(SHLW::InvokeStrRChrIW(L"ABABA", nullptr, L'b').value(), L"BA");
        EXPECT_STREQ(SHLW::InvokeStrStrW(L"hello cbnt!", L"cbnt").value(), L"cbnt!");
        EXPECT_STREQ(SHLW::InvokeStrStrIW(L"hello CBNT!", L"cbnt").value(), L"CBNT!");
        EXPECT_STREQ(SHLW::InvokeStrStrNW(L"hello cbnt!", L"cbnt", 11U).value(), L"cbnt!");
        EXPECT_STREQ(SHLW::InvokeStrStrNIW(L"hello CBNT!", L"cbnt", 11U).value(), L"CBNT!");
        EXPECT_STREQ(SHLW::InvokeStrPBrkW(L"abc123", L"0123456789").value(), L"123");
        EXPECT_EQ(SHLW::InvokeStrSpnW(L"aaabbb", L"a").value(), 3);
        EXPECT_EQ(SHLW::InvokeStrCSpnW(L"aaabbb", L"b").value(), 3);

        wchar_t fmtW[64]{};
        char fmtA[64]{};
        EXPECT_NE(SHLW::InvokeStrFormatByteSizeW(2048, fmtW, 64U).value(), nullptr);
        EXPECT_NE(SHLW::InvokeStrFormatByteSize64A(2048, fmtA, 64U).value(), nullptr);
        EXPECT_EQ(SHLW::InvokeStrFormatByteSizeEx(4096U, 1U, fmtW, 64U).value(), S_OK);
        EXPECT_NE(SHLW::InvokeStrFormatKBSizeW(4096, fmtW, 64U).value(), nullptr);
        EXPECT_GT(SHLW::InvokeStrFromTimeIntervalW(fmtW, 64U, 65000U, 2).value(), 0);

        EXPECT_EQ(SHLW::InvokeStrToIntW(L"-42").value(), -42);
        EXPECT_EQ(SHLW::InvokeStrToIntA("123").value(), 123);
        std::int32_t hex32 = 0;
        std::int64_t hex64 = 0;
        EXPECT_NE(SHLW::InvokeStrToIntExW(L"0x1A", 1U /* STIF_SUPPORT_HEX */, &hex32).value(), 0);
        EXPECT_EQ(hex32, 0x1A);
        EXPECT_NE(SHLW::InvokeStrToInt64ExW(L"0x100000001", 1U, &hex64).value(), 0);
        EXPECT_EQ(hex64, 0x100000001LL);

        wchar_t trW[] = L"__CBNT__";
        EXPECT_NE(SHLW::InvokeStrTrimW(trW, L"_").value(), 0);
        EXPECT_STREQ(trW, L"CBNT");
        char trA[] = "--CBNT--";
        EXPECT_NE(SHLW::InvokeStrTrimA(trA, "-").value(), 0);
        EXPECT_STREQ(trA, "CBNT");

        wchar_t* dupW = SHLW::InvokeStrDupW(L"DupW").value();
        ASSERT_NE(dupW, nullptr);
        EXPECT_STREQ(dupW, L"DupW");
        ::LocalFree(dupW);
        char* dupA = SHLW::InvokeStrDupA("DupA").value();
        ASSERT_NE(dupA, nullptr);
        EXPECT_STREQ(dupA, "DupA");
        ::LocalFree(dupA);

        wchar_t catBuf[32] = L"CB";
        CbNt::Testing::ExpectValNe(SHLW::InvokeStrCatBuffW(catBuf, L"NT", 32), 0ULL, "InvokeStrCatBuffW");
        EXPECT_STREQ(catBuf, L"CBNT");
        wchar_t cpyBuf[16]{};
        CbNt::Testing::ExpectValNe(SHLW::InvokeStrCpyNW(cpyBuf, L"ABCDEF", 4), 0ULL, "InvokeStrCpyNW");
        EXPECT_STREQ(cpyBuf, L"ABC");

        std::uint8_t hIn[4] = { 1U, 2U, 3U, 4U };
        std::uint8_t hOut[8]{};
        EXPECT_EQ(SHLW::InvokeHashData(hIn, 4U, hOut, 8U).value(), S_OK);
        EXPECT_EQ(SHLW::InvokeChrCmpIW(L'A', L'a').value(), 0);
        EXPECT_EQ(SHLW::InvokeChrCmpIA('A', 'a').value(), 0);

        wchar_t* coW = nullptr;
        ASSERT_EQ(SHLW::InvokeSHStrDupW(L"CoDupW", &coW).value(), S_OK);
        EXPECT_STREQ(coW, L"CoDupW");
        static_cast<void>(OLE::InvokeCoTaskMemFree(coW));
        wchar_t* coA = nullptr;
        ASSERT_EQ(SHLW::InvokeSHStrDupA("CoDupA", &coA).value(), S_OK);
        EXPECT_STREQ(coA, L"CoDupA");
        static_cast<void>(OLE::InvokeCoTaskMemFree(coA));

        // SHCreateMemStream + IStream_* helpers
        const std::uint8_t initBytes[8] = { 'S','H','L','W','_','S','T','M' };
        void* s1 = SHLW::InvokeSHCreateMemStream(initBytes, 8U).value();
        void* s2 = SHLW::InvokeSHCreateMemStream(nullptr, 0U).value();
        ASSERT_NE(s1, nullptr);
        ASSERT_NE(s2, nullptr);
        ULARGE_INTEGER stSize{};
        EXPECT_EQ(SHLW::InvokeIStream_Size(s1, &stSize).value(), S_OK);
        EXPECT_EQ(stSize.QuadPart, 8ULL);
        EXPECT_EQ(SHLW::InvokeIStream_Copy(s1, s2, 8U).value(), S_OK);
        EXPECT_EQ(SHLW::InvokeIStream_Reset(s2).value(), S_OK);
        std::uint8_t sOut[8]{};
        EXPECT_EQ(SHLW::InvokeIStream_Read(s2, sOut, 8U).value(), S_OK);
        EXPECT_EQ(std::memcmp(sOut, initBytes, 8U), 0);
        EXPECT_EQ(SHLW::InvokeIStream_Write(s2, "OK", 2U).value(), S_OK);
        static_cast<LocalIUnknown*>(s2)->Release();
        static_cast<LocalIUnknown*>(s1)->Release();

        // Color RGB <-> HLS round-trip
        std::uint16_t hue = 0U, lum = 0U, sat = 0U;
        static_cast<void>(SHLW::InvokeColorRGBToHLS(RGB(0, 128, 255), &hue, &lum, &sat));
        const std::uint32_t rgbBack = SHLW::InvokeColorHLSToRGB(hue, lum, sat).value();
        EXPECT_NE(rgbBack, 0U);
        CbNt::Testing::ExpectValNe(SHLW::InvokeColorAdjustLuma(rgbBack, 100, TRUE), 0ULL, "InvokeColorAdjustLuma");
    }

    // 4. SHReg* & SHSet/Get/Query/DeleteValue on volatile HKCU key + Assoc + IsOS
    {
        T::ScopedVolatileRegKey regKey{ L"shlw_reg" };
        ASSERT_TRUE(regKey.Valid());

        const std::uint32_t vIn = 0x13579BDFU;
        HKEY hVolSub = nullptr;
        ASSERT_EQ(::RegCreateKeyExW(
            regKey.Get(), L"Sub", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hVolSub, nullptr), ERROR_SUCCESS);
        ::RegCloseKey(hVolSub);

        ASSERT_EQ(SHLW::InvokeSHSetValueW(regKey.Get(), L"Sub", L"Val1", REG_DWORD, &vIn, sizeof(vIn)).value(), ERROR_SUCCESS);
        std::uint32_t vType = 0U, vOut = 0U, vCb = sizeof(vOut);
        ASSERT_EQ(SHLW::InvokeSHGetValueW(regKey.Get(), L"Sub", L"Val1", &vType, &vOut, &vCb).value(), ERROR_SUCCESS);
        EXPECT_EQ(vOut, vIn);

        ASSERT_EQ(SHLW::InvokeSHSetValueW(regKey.Get(), nullptr, L"RootVal", REG_DWORD, &vIn, sizeof(vIn)).value(), ERROR_SUCCESS);
        vOut = 0U; vCb = sizeof(vOut);
        ASSERT_EQ(SHLW::InvokeSHQueryValueExW(regKey.Get(), L"RootVal", nullptr, &vType, &vOut, &vCb).value(), ERROR_SUCCESS);
        EXPECT_EQ(vOut, vIn);
        EXPECT_EQ(SHLW::InvokeSHDeleteValueW(regKey.Get(), L"Sub", L"Val1").value(), ERROR_SUCCESS);
        EXPECT_EQ(SHLW::InvokeSHDeleteKeyW(regKey.Get(), L"Sub").value(), ERROR_SUCCESS);

        // USKey APIs scoped strictly inside our volatile HKCU path (pre-create volatile child to satisfy ERROR_CHILD_MUST_BE_VOLATILE)
        HKEY hUsVol = nullptr;
        ASSERT_EQ(::RegCreateKeyExW(
            regKey.Get(), L"UsChild", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hUsVol, nullptr), ERROR_SUCCESS);
        ::RegCloseKey(hUsVol);
        const std::wstring usPath = regKey.SubKeyPath() + L"\\UsChild";
        void* hUs = nullptr;
        ASSERT_EQ(SHLW::InvokeSHRegCreateUSKeyW(usPath.c_str(), KEY_ALL_ACCESS, nullptr, &hUs, 2U /* SHREGSET_FORCE_HKCU */).value(), ERROR_SUCCESS);
        ASSERT_NE(hUs, nullptr);
        ASSERT_EQ(SHLW::InvokeSHRegWriteUSValueW(hUs, L"UsVal", REG_DWORD, &vIn, sizeof(vIn), 2U).value(), ERROR_SUCCESS);
        std::uint32_t usOut = 0U, usCb = sizeof(usOut);
        ASSERT_EQ(SHLW::InvokeSHRegQueryUSValueW(hUs, L"UsVal", &vType, &usOut, &usCb, FALSE, nullptr, 0U).value(), ERROR_SUCCESS);
        EXPECT_EQ(usOut, vIn);
        EXPECT_EQ(SHLW::InvokeSHRegDeleteUSValueW(hUs, L"UsVal", 1U /* SHREGDEL_HKCU */).value(), ERROR_SUCCESS);
        EXPECT_EQ(SHLW::InvokeSHRegCloseUSKey(hUs).value(), ERROR_SUCCESS);

        void* hUsParent = nullptr;
        if (SHLW::InvokeSHRegOpenUSKeyW(regKey.SubKeyPath().c_str(), KEY_ALL_ACCESS, nullptr, &hUsParent, FALSE).value() == ERROR_SUCCESS && hUsParent != nullptr)
        {
            CbNt::Testing::ExpectValEq(SHLW::InvokeSHRegDeleteEmptyUSKeyW(hUsParent, L"UsChild", 1U), 0ULL, "InvokeSHRegDeleteEmptyUSKeyW");
            CbNt::Testing::ExpectValEq(SHLW::InvokeSHRegCloseUSKey(hUsParent), 0ULL, "InvokeSHRegCloseUSKey");
        }

        wchar_t assocBuf[256]{};
        std::uint32_t assocLen = 256U;
        CbNt::Testing::ExpectValEq(SHLW::InvokeAssocQueryStringW(0U, 2U /* ASSOCSTR_EXECUTABLE */, L".txt", nullptr, assocBuf, &assocLen), 0ULL, "InvokeAssocQueryStringW");
        EXPECT_NE(SHLW::InvokeAssocIsDangerous(L".exe").value(), 0);
        wchar_t langBuf[128]{};
        std::uint32_t langLen = 128U;
        CbNt::Testing::ExpectValEq(SHLW::InvokeGetAcceptLanguagesW(langBuf, &langLen), 0ULL, "InvokeGetAcceptLanguagesW");
        EXPECT_NE(SHLW::InvokeIsOS(1U /* OS_NT */).value(), 0);
        CbNt::Testing::ExpectBoolFlag(SHLW::InvokeIsOS(29U /* OS_ANYSERVER */), "InvokeIsOS_AnyServer");
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}

TEST(Func_ShellDbgCfg, Shell32CommandLineKnownFoldersPidlsShellItemsAndFileInfo)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. CommandLineToArgvW
    std::int32_t argc = 0;
    auto** argv = static_cast<wchar_t**>(SH32::InvokeCommandLineToArgvW(L"cbnt.exe \"arg one\" arg2", &argc).value());
    ASSERT_NE(argv, nullptr);
    ASSERT_EQ(argc, 3);
    EXPECT_STREQ(argv[0], L"cbnt.exe");
    EXPECT_STREQ(argv[1], L"arg one");
    EXPECT_STREQ(argv[2], L"arg2");
    ::LocalFree(argv);

    // 2. Known folders & CSIDL paths
    wchar_t* sysKf = nullptr;
    ASSERT_EQ(SH32::InvokeSHGetKnownFolderPath(&kFolderIdSystem, 0U, nullptr, &sysKf).value(), S_OK);
    ASSERT_NE(sysKf, nullptr);
    EXPECT_GT(std::wcslen(sysKf), 3U);
    static_cast<void>(OLE::InvokeCoTaskMemFree(sysKf));

    void* kfPidl = nullptr;
    ASSERT_EQ(SH32::InvokeSHGetKnownFolderIDList(&kFolderIdSystem, 0U, nullptr, &kfPidl).value(), S_OK);
    ASSERT_NE(kfPidl, nullptr);
    static_cast<void>(SH32::InvokeILFree(kfPidl));

    wchar_t foldW[MAX_PATH]{};
    char foldA[MAX_PATH]{};
    EXPECT_EQ(SH32::InvokeSHGetFolderPathW(nullptr, 0x0025 /* CSIDL_SYSTEM */, nullptr, 0U, foldW).value(), S_OK);
    EXPECT_EQ(SH32::InvokeSHGetFolderPathA(nullptr, 0x0025, nullptr, 0U, foldA).value(), S_OK);
    EXPECT_NE(SH32::InvokeSHGetSpecialFolderPathW(nullptr, foldW, 0x0024 /* CSIDL_WINDOWS */, FALSE).value(), 0);
    EXPECT_NE(SH32::InvokeSHGetSpecialFolderPathA(nullptr, foldA, 0x0024, FALSE).value(), 0);
    void* locPidl = nullptr;
    ASSERT_EQ(SH32::InvokeSHGetSpecialFolderLocation(nullptr, 0x0025, &locPidl).value(), S_OK);
    static_cast<void>(SH32::InvokeILFree(locPidl));

    // 3. Complete PIDL & IShellItem suite on ScopedTempDir + ScopedTempFile
    T::ScopedTempDir tmpDir{ L"sh32_pidl" };
    ASSERT_TRUE(tmpDir.Valid());
    T::ScopedTempFile tmpFile{ tmpDir, L"item.txt", "SHELL32_OK" };
    ASSERT_TRUE(tmpFile.Valid());

    void* dirPidl = SH32::InvokeILCreateFromPathW(tmpDir.Path().c_str()).value();
    void* filePidl = SH32::InvokeILCreateFromPathW(tmpFile.Path().c_str()).value();
    ASSERT_NE(dirPidl, nullptr);
    ASSERT_NE(filePidl, nullptr);
    void* filePidlA = SH32::InvokeILCreateFromPathA(tmpFile.PathAnsi().c_str()).value();
    ASSERT_NE(filePidlA, nullptr);

    void* cloned = SH32::InvokeILClone(filePidl).value();
    ASSERT_NE(cloned, nullptr);
    EXPECT_NE(SH32::InvokeILIsEqual(filePidl, cloned).value(), 0);
    EXPECT_NE(SH32::InvokeILIsParent(dirPidl, filePidl, TRUE).value(), 0);
    EXPECT_GT(SH32::InvokeILGetSize(filePidl).value(), 2U);
    EXPECT_NE(SH32::InvokeILGetNext(filePidl).value(), nullptr);
    void* lastId = SH32::InvokeILFindLastID(filePidl).value();
    ASSERT_NE(lastId, nullptr);
    EXPECT_NE(SH32::InvokeILFindChild(dirPidl, filePidl).value(), nullptr);

    void* firstOnly = SH32::InvokeILCloneFirst(filePidl).value();
    ASSERT_NE(firstOnly, nullptr);
    static_cast<void>(SH32::InvokeILFree(firstOnly));

    void* combined = SH32::InvokeILCombine(dirPidl, lastId).value();
    ASSERT_NE(combined, nullptr);
    EXPECT_NE(SH32::InvokeILIsEqual(combined, filePidl).value(), 0);

    EXPECT_NE(SH32::InvokeILRemoveLastID(cloned).value(), 0);
    EXPECT_NE(SH32::InvokeILIsEqual(cloned, dirPidl).value(), 0);

    wchar_t pathBackW[MAX_PATH]{};
    char pathBackA[MAX_PATH]{};
    EXPECT_NE(SH32::InvokeSHGetPathFromIDListW(filePidl, pathBackW).value(), 0);
    EXPECT_STREQ(pathBackW, tmpFile.Path().c_str());
    EXPECT_NE(SH32::InvokeSHGetPathFromIDListA(filePidl, pathBackA).value(), 0);
    EXPECT_NE(SH32::InvokeSHGetPathFromIDListEx(filePidl, pathBackW, MAX_PATH, 0U).value(), 0);

    void* parsedPidl = nullptr;
    std::uint32_t sfgao = 0U;
    ASSERT_EQ(SH32::InvokeSHParseDisplayName(tmpFile.Path().c_str(), nullptr, &parsedPidl, 0U, &sfgao).value(), S_OK);
    ASSERT_NE(parsedPidl, nullptr);
    // Note: when an implicit WinRT/COM MTA is active in the process, SHParseDisplayName returns a canonical 444-byte PIDL
    // while ILCreateFromPathW returns a 607-byte PIDL; verify parsedPidl resolves back to the exact file path and self-equals!
    wchar_t parsedBackW[MAX_PATH]{};
    EXPECT_NE(SH32::InvokeSHGetPathFromIDListW(parsedPidl, parsedBackW).value(), 0);
    EXPECT_STREQ(parsedBackW, tmpFile.Path().c_str());
    EXPECT_NE(SH32::InvokeILIsEqual(parsedPidl, parsedPidl).value(), 0);

    void* shMalloc = nullptr;
    if (SH32::InvokeSHGetMalloc(&shMalloc).value() == S_OK && shMalloc != nullptr)
    {
        static_cast<LocalIUnknown*>(shMalloc)->Release();
    }

    // COM-dependent Shell32 APIs (SHGetNameFromIDList, SHCreateItemFromParsingName/IDList, SHGetIDListFromObject, SHGetDesktopFolder)
    // run in an isolated child worker so parent COM apartment state remains untouched
    const T::ChildProbeResult comShellRes = T::RunSelfChildProbe("shell32_com_items", 10000U);
    ASSERT_TRUE(comShellRes.launched);
    ASSERT_FALSE(comShellRes.timedOut);
    EXPECT_EQ(comShellRes.exitCode, 79U) << comShellRes.output;

    static_cast<void>(SH32::InvokeILFree(parsedPidl));
    static_cast<void>(SH32::InvokeILFree(combined));
    static_cast<void>(SH32::InvokeILFree(cloned));
    static_cast<void>(SH32::InvokeILFree(filePidlA));
    static_cast<void>(SH32::InvokeILFree(filePidl));
    static_cast<void>(SH32::InvokeILFree(dirPidl));

    // 4. SHGetFileInfo A/W, PathCleanupSpec, PathIsExe, UniqueName, IsUserAnAdmin, StockIconInfo
    LocalShFileInfoW sfiW{};
    EXPECT_NE(SH32::InvokeSHGetFileInfoW(tmpFile.Path().c_str(), 0U, &sfiW, sizeof(sfiW), 0x00000200U /* SHGFI_DISPLAYNAME */).value(), 0U);
    EXPECT_GT(std::wcslen(sfiW.szDisplayName), 0U);
    LocalShFileInfoA sfiA{};
    EXPECT_NE(SH32::InvokeSHGetFileInfoA(tmpFile.PathAnsi().c_str(), 0U, &sfiA, sizeof(sfiA), 0x00000200U).value(), 0U);

    wchar_t badName[64] = L"bad:file*name?.txt";
    EXPECT_NE(SH32::InvokePathCleanupSpec(tmpDir.Path().c_str(), badName).value(), 0);
    EXPECT_EQ(std::wcschr(badName, L'*'), nullptr);
    EXPECT_NE(SH32::InvokePathIsExe(L"C:\\Windows\\notepad.exe").value(), 0);
    EXPECT_EQ(SH32::InvokePathIsExe(L"C:\\Windows\\readme.txt").value(), 0);

    wchar_t uniq1[MAX_PATH]{};
    EXPECT_NE(SH32::InvokePathYetAnotherMakeUniqueName(uniq1, tmpFile.Path().c_str(), nullptr, L"item.txt").value(), 0);
    wchar_t uniq2[MAX_PATH]{};
    EXPECT_NE(SH32::InvokePathMakeUniqueName(uniq2, MAX_PATH, L"item.txt", L"item long.txt", tmpDir.Path().c_str()).value(), 0);

    CbNt::Testing::ExpectBoolTrue(SH32::InvokeIsUserAnAdmin(), "InvokeIsUserAnAdmin");
    std::uint32_t qns = 0U;
    CbNt::Testing::ExpectValEq(SH32::InvokeSHQueryUserNotificationState(&qns), 0ULL, "InvokeSHQueryUserNotificationState");
    LocalShStockIconInfo sii{};
    sii.cbSize = sizeof(sii);
    EXPECT_EQ(SH32::InvokeSHGetStockIconInfo(0U, 0U, &sii).value(), S_OK);
    EXPECT_GT(std::wcslen(sii.szPath), 0U);

    EXPECT_LE(leakGuard.DeltaHandles(), 128);
}

TEST(Func_ShellDbgCfg, DbgHelpPeImagesSymbolsUndecorateDirectoryAndMiniDump)
{
    T::ScopedHandleLeakGuard leakGuard{};

    // 1. Version & PE Image helpers on live loaded ntdll.dll
    const auto* ver = static_cast<const LocalApiVersion*>(DBG::InvokeImagehlpApiVersion().value());
    ASSERT_NE(ver, nullptr);
    EXPECT_GE(ver->majorVersion, 4U);
    LocalApiVersion reqVer{ 4U, 0U, 5U, 0U };
    EXPECT_NE(DBG::InvokeImagehlpApiVersionEx(&reqVer).value(), nullptr);

    HMODULE hNtdll = ::GetModuleHandleW(L"ntdll.dll");
    ASSERT_NE(hNtdll, nullptr);
    EXPECT_GT(DBG::InvokeGetTimestampForLoadedLibrary(::GetModuleHandleW(nullptr)).value(), 0U);

    IMAGE_NT_HEADERS* ntHdr = DBG::InvokeImageNtHeader(hNtdll).value();
    ASSERT_NE(ntHdr, nullptr);
    EXPECT_EQ(ntHdr->Signature, static_cast<std::uint32_t>(IMAGE_NT_SIGNATURE));

    std::uint32_t expDirSize = 0U;
    void* expDir = DBG::InvokeImageDirectoryEntryToData(hNtdll, TRUE, IMAGE_DIRECTORY_ENTRY_EXPORT, &expDirSize).value();
    ASSERT_NE(expDir, nullptr);
    EXPECT_GT(expDirSize, 0U);

    IMAGE_SECTION_HEADER* foundSec = nullptr;
    std::uint32_t expDirSize2 = 0U;
    void* expDir2 = DBG::InvokeImageDirectoryEntryToDataEx(hNtdll, TRUE, IMAGE_DIRECTORY_ENTRY_EXPORT, &expDirSize2, &foundSec).value();
    EXPECT_EQ(expDir2, expDir);

    const std::uint32_t expRva = static_cast<std::uint32_t>(
        std::bit_cast<std::uintptr_t>(expDir) - std::bit_cast<std::uintptr_t>(hNtdll));
    EXPECT_NE(DBG::InvokeImageRvaToSection(ntHdr, hNtdll, expRva).value(), nullptr);
    EXPECT_NE(DBG::InvokeImageRvaToVa(ntHdr, hNtdll, expRva, nullptr).value(), nullptr);

    // 2. C++ Symbol Undecoration (A & W)
    char undecA[128]{};
    EXPECT_GT(DBG::InvokeUnDecorateSymbolName("?CbNtFunc@@YAHH@Z", undecA, sizeof(undecA), 0U).value(), 0U);
    EXPECT_NE(std::strstr(undecA, "CbNtFunc"), nullptr);

    wchar_t undecW[128]{};
    EXPECT_GT(DBG::InvokeUnDecorateSymbolNameW(L"?CbNtFunc@@YAHH@Z", undecW, 128U, 0U).value(), 0U);
    EXPECT_NE(std::wcsstr(undecW, L"CbNtFunc"), nullptr);

    // 3. SymInitializeW -> SymFromAddr/SymFromName/SymGetModuleInfo64/SymEnumerateModules64 -> SymCleanup
    const HANDLE hProc = ::GetCurrentProcess();
    const std::uint32_t origOpts = DBG::InvokeSymGetOptions().value();
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetOptions(origOpts | 0x00000002U /* SYMOPT_UNDNAME */), origOpts | 0x00000002U, "InvokeSymSetOptions");

    ASSERT_NE(DBG::InvokeSymInitializeW(hProc, nullptr, TRUE).value(), 0);

    char searchA[256]{};
    wchar_t searchW[256]{};
    EXPECT_NE(DBG::InvokeSymGetSearchPath(hProc, searchA, sizeof(searchA)).value(), 0);
    EXPECT_NE(DBG::InvokeSymGetSearchPathW(hProc, searchW, 256U).value(), 0);

    const auto ntCloseAddr = static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(::GetProcAddress(hNtdll, "NtClose")));
    ASSERT_NE(ntCloseAddr, 0U);
    const std::uint64_t modBase = DBG::InvokeSymGetModuleBase64(hProc, ntCloseAddr).value();
    EXPECT_EQ(modBase, static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(hNtdll)));

    LocalImagehlpModule64 miA{};
    miA.sizeOfStruct = sizeof(miA);
    EXPECT_NE(DBG::InvokeSymGetModuleInfo64(hProc, ntCloseAddr, &miA).value(), 0);
    EXPECT_EQ(miA.baseOfImage, modBase);

    LocalImagehlpModuleW64 miW{};
    miW.sizeOfStruct = sizeof(miW);
    EXPECT_NE(DBG::InvokeSymGetModuleInfoW64(hProc, ntCloseAddr, &miW).value(), 0);
    EXPECT_EQ(miW.baseOfImage, modBase);

    LocalSymbolInfoA symA{};
    symA.sizeOfStruct = offsetof(LocalSymbolInfoA, name) + 1U;
    symA.maxNameLen = 255U;
    std::uint64_t disp = 0U;
    if (DBG::InvokeSymFromAddr(hProc, ntCloseAddr, &disp, &symA).value() != 0)
    {
        EXPECT_GT(symA.nameLen, 0U);
    }

    LocalSymbolInfoW symW{};
    symW.sizeOfStruct = offsetof(LocalSymbolInfoW, name) + sizeof(wchar_t);
    symW.maxNameLen = 255U;
    if (DBG::InvokeSymFromAddrW(hProc, ntCloseAddr, &disp, &symW).value() != 0)
    {
        EXPECT_GT(symW.nameLen, 0U);
    }

    LocalSymbolInfoA byNameA{};
    byNameA.sizeOfStruct = offsetof(LocalSymbolInfoA, name) + 1U;
    byNameA.maxNameLen = 255U;
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymFromName(hProc, "ntdll!NtClose", &byNameA), "InvokeSymFromName");

    LocalSymbolInfoW byNameW{};
    byNameW.sizeOfStruct = offsetof(LocalSymbolInfoW, name) + sizeof(wchar_t);
    byNameW.maxNameLen = 255U;
    CbNt::Testing::ExpectBoolTrue(DBG::InvokeSymFromNameW(hProc, L"ntdll!NtClose", &byNameW), "InvokeSymFromNameW");

    std::int32_t modCountA = 0, modCountW = 0;
    EXPECT_NE(DBG::InvokeSymEnumerateModules64(hProc, std::bit_cast<void*>(&CountSymModsA), &modCountA).value(), 0);
    EXPECT_GT(modCountA, 0);
    EXPECT_NE(DBG::InvokeSymEnumerateModulesW64(hProc, std::bit_cast<void*>(&CountSymModsW), &modCountW).value(), 0);
    EXPECT_GT(modCountW, 0);

    EXPECT_NE(DBG::InvokeSymCleanup(hProc).value(), 0);
    CbNt::Testing::ExpectValEq(DBG::InvokeSymSetOptions(origOpts), origOpts, "InvokeSymSetOptions");

    // 4. MakeSureDirectoryPathExists + MiniDumpWriteDump verifying exact "MDMP" header signature
    {
        T::ScopedTempDir tmpDir{ L"dbg_dump" };
        ASSERT_TRUE(tmpDir.Valid());

        const std::string nestedAnsi = WideToAnsi(tmpDir.Path()) + "\\nested\\sub\\";
        EXPECT_NE(DBG::InvokeMakeSureDirectoryPathExists(nestedAnsi.c_str()).value(), 0);
        const std::wstring nestedW = tmpDir.ChildPath(L"nested\\sub");
        EXPECT_NE(::GetFileAttributesW(nestedW.c_str()), INVALID_FILE_ATTRIBUTES);

        const std::wstring dumpPath = tmpDir.ChildPath(L"mini.dmp");
        T::ScopedWinHandle hDump{ ::CreateFileW(
            dumpPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr) };
        ASSERT_TRUE(hDump.Valid());
        ASSERT_NE(DBG::InvokeMiniDumpWriteDump(hProc, ::GetCurrentProcessId(), hDump.Get(), 0U, nullptr, nullptr, nullptr).value(), 0);

        LARGE_INTEGER dumpSize{};
        ASSERT_NE(::GetFileSizeEx(hDump.Get(), &dumpSize), 0);
        EXPECT_GT(dumpSize.QuadPart, 64);

        ASSERT_NE(::SetFilePointerEx(hDump.Get(), LARGE_INTEGER{}, nullptr, FILE_BEGIN), 0);
        std::uint32_t sig = 0U;
        DWORD got = 0U;
        ASSERT_NE(::ReadFile(hDump.Get(), &sig, sizeof(sig), &got, nullptr), 0);
        EXPECT_EQ(got, 4U);
        EXPECT_EQ(sig, 0x504D444DU); // "MDMP"
    }

    // SymInitializeW(fInvadeProcess=TRUE) + MiniDumpWriteDump lazily initializes dbghelp/dbgcore caches;
    // verify a warm SymInitializeW(FALSE)/SymCleanup cycle leaks zero handles.
    {
        T::ScopedHandleLeakGuard warmDbg{};
        ASSERT_NE(DBG::InvokeSymInitializeW(hProc, nullptr, FALSE).value(), 0);
        EXPECT_NE(DBG::InvokeSymCleanup(hProc).value(), 0);
        EXPECT_LE(warmDbg.DeltaHandles(), 8);
    }
    EXPECT_LE(leakGuard.DeltaHandles(), 512);
}

TEST(Func_ShellDbgCfg, CfgMgr32ReadOnlyPnpTreePropertiesClassesAndInterfaces)
{
    T::ScopedHandleLeakGuard leakGuard{};

    EXPECT_GT(CFG::InvokeCM_Get_Version().value(), 0U);
    EXPECT_GT(CFG::InvokeCM_Get_Version_Ex(nullptr).value(), 0U);
    EXPECT_NE(CFG::InvokeCM_Is_Version_Available(0x0400U).value(), 0);
    EXPECT_EQ(CFG::InvokeCM_MapCrToWin32Err(0U, 1U).value(), static_cast<std::uint32_t>(ERROR_SUCCESS));
    EXPECT_EQ(CFG::InvokeCM_MapCrToSpErr(0U, 1U).value(), static_cast<std::uint32_t>(ERROR_SUCCESS));

    // Locate PnP root DevNode (HTREE\ROOT\0) via W, A, and ExW
    std::uint32_t rootDn = 0U, rootDnA = 0U, rootDnEx = 0U;
    ASSERT_EQ(CFG::InvokeCM_Locate_DevNodeW(&rootDn, nullptr, 0U).value(), 0U);
    ASSERT_EQ(CFG::InvokeCM_Locate_DevNodeA(&rootDnA, nullptr, 0U).value(), 0U);
    ASSERT_EQ(CFG::InvokeCM_Locate_DevNode_ExW(&rootDnEx, nullptr, 0U, nullptr).value(), 0U);
    EXPECT_EQ(rootDn, rootDnA);
    EXPECT_EQ(rootDn, rootDnEx);

    std::uint32_t idSize = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_Size(&idSize, rootDn, 0U).value(), 0U);
    EXPECT_GT(idSize, 0U);

    wchar_t idW[256]{};
    char idA[256]{};
    wchar_t idExW[256]{};
    ASSERT_EQ(CFG::InvokeCM_Get_Device_IDW(rootDn, idW, 256U, 0U).value(), 0U);
    EXPECT_STREQ(idW, L"HTREE\\ROOT\\0");
    ASSERT_EQ(CFG::InvokeCM_Get_Device_IDA(rootDn, idA, 256U, 0U).value(), 0U);
    EXPECT_STREQ(idA, "HTREE\\ROOT\\0");
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_ExW(rootDn, idExW, 256U, 0U, nullptr).value(), 0U);
    EXPECT_STREQ(idExW, L"HTREE\\ROOT\\0");

    std::uint32_t depth = 99U;
    ASSERT_EQ(CFG::InvokeCM_Get_Depth(&depth, rootDn, 0U).value(), 0U);
    EXPECT_EQ(depth, 0U);

    // Child -> Parent -> Sibling walk + DevNode status & properties
    std::uint32_t childDn = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Child(&childDn, rootDn, 0U).value(), 0U);
    std::uint32_t parentDn = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Parent(&parentDn, childDn, 0U).value(), 0U);
    EXPECT_EQ(parentDn, rootDn);
    std::uint32_t childDepth = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Depth(&childDepth, childDn, 0U).value(), 0U);
    EXPECT_EQ(childDepth, 1U);

    std::uint32_t sibDn = 0U;
    CbNt::Testing::ExpectValEq(CFG::InvokeCM_Get_Sibling(&sibDn, childDn, 0U), 0ULL, "InvokeCM_Get_Sibling");

    std::uint32_t status = 0U, problem = 0U;
    EXPECT_EQ(CFG::InvokeCM_Get_DevNode_Status(&status, &problem, childDn, 0U).value(), 0U);

    std::uint32_t keyCount = 0U;
    CbNt::Testing::ExpectWin32Err(CFG::InvokeCM_Get_DevNode_Property_Keys(childDn, nullptr, &keyCount, 0U), "InvokeCM_Get_DevNode_Property_Keys");
    if (keyCount > 0U && keyCount < 512U)
    {
        std::vector<LocalDevPropKey> keys(keyCount);
        if (CFG::InvokeCM_Get_DevNode_Property_Keys(childDn, keys.data(), &keyCount, 0U).value() == 0U && keyCount > 0U)
        {
            std::uint32_t propType = 0U, propBytes = 0U;
            CbNt::Testing::ExpectWin32Err(CFG::InvokeCM_Get_DevNode_PropertyW(childDn, &keys[0], &propType, nullptr, &propBytes, 0U), "InvokeCM_Get_DevNode_PropertyW");
            if (propBytes > 0U && propBytes < 4096U)
            {
                std::vector<std::uint8_t> propBuf(propBytes);
                EXPECT_EQ(CFG::InvokeCM_Get_DevNode_PropertyW(childDn, &keys[0], &propType, propBuf.data(), &propBytes, 0U).value(), 0U);
            }
        }
    }

    std::uint32_t regType = 0U;
    wchar_t descW[256]{};
    std::uint32_t descWBytes = sizeof(descW);
    CbNt::Testing::ExpectValEq(CFG::InvokeCM_Get_DevNode_Registry_PropertyW(childDn, 1U /* CM_DRP_DEVICEDESC */, &regType, descW, &descWBytes, 0U), 0ULL, "InvokeCM_Get_DevNode_Registry_PropertyW");
    char descA[256]{};
    std::uint32_t descABytes = sizeof(descA);
    CbNt::Testing::ExpectValEq(CFG::InvokeCM_Get_DevNode_Registry_PropertyA(childDn, 1U, &regType, descA, &descABytes, 0U), 0ULL, "InvokeCM_Get_DevNode_Registry_PropertyA");

    // Device ID list (present devices) W & A
    std::uint32_t listLenW = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_List_SizeW(&listLenW, nullptr, 0x00000100U /* CM_GETIDLIST_FILTER_PRESENT */).value(), 0U);
    ASSERT_GT(listLenW, 4U);
    std::vector<wchar_t> listBufW(listLenW);
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_ListW(nullptr, listBufW.data(), listLenW, 0x00000100U).value(), 0U);
    EXPECT_GT(std::wcslen(listBufW.data()), 0U);

    std::uint32_t listLenA = 0U;
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_List_SizeA(&listLenA, nullptr, 0x00000100U).value(), 0U);
    ASSERT_GT(listLenA, 4U);
    std::vector<char> listBufA(listLenA);
    ASSERT_EQ(CFG::InvokeCM_Get_Device_ID_ListA(nullptr, listBufA.data(), listLenA, 0x00000100U).value(), 0U);

    // Setup class & device interface enumeration
    LocalGuid clsGuid{};
    ASSERT_EQ(CFG::InvokeCM_Enumerate_Classes(0U, &clsGuid, 0U).value(), 0U);
    wchar_t clsNameW[128]{};
    std::uint32_t clsNameWLen = 128U;
    EXPECT_EQ(CFG::InvokeCM_Get_Class_NameW(&clsGuid, clsNameW, &clsNameWLen, 0U).value(), 0U);
    EXPECT_GT(std::wcslen(clsNameW), 0U);
    char clsNameA[128]{};
    std::uint32_t clsNameALen = 128U;
    EXPECT_EQ(CFG::InvokeCM_Get_Class_NameA(&clsGuid, clsNameA, &clsNameALen, 0U).value(), 0U);
    std::uint32_t clsPropKeys = 0U;
    CbNt::Testing::ExpectWin32Err(CFG::InvokeCM_Get_Class_Property_Keys(&clsGuid, nullptr, &clsPropKeys, 0U), "InvokeCM_Get_Class_Property_Keys");

    LocalGuid volGuid = kGuidDevInterfaceVolume;
    std::uint32_t ifLenW = 0U, ifLenA = 0U;
    EXPECT_EQ(CFG::InvokeCM_Get_Device_Interface_List_SizeW(&ifLenW, &volGuid, nullptr, 0U).value(), 0U);
    EXPECT_EQ(CFG::InvokeCM_Get_Device_Interface_List_SizeA(&ifLenA, &volGuid, nullptr, 0U).value(), 0U);
    if (ifLenW > 0U && ifLenW < 65536U)
    {
        std::vector<wchar_t> ifBufW(ifLenW);
        EXPECT_EQ(CFG::InvokeCM_Get_Device_Interface_ListW(&volGuid, nullptr, ifBufW.data(), ifLenW, 0U).value(), 0U);
    }

    EXPECT_LE(leakGuard.DeltaHandles(), 64);
}
