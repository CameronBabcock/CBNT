/// @file FuncRaii_ShellShlwApi_ShlwApi_Named.cpp
/// @brief Strongly-typed C++23 RAII functional tests for all 165 named shlwapi.dll exports:
///        live file associations, color HLS/RGB, path & URL utilities, STRRET & formatting,
///        COM/QISearch/IStream file & registry streams, volatile HKCU SHReg*/HUSKEY round-trips,
///        SHCreateThreadRef/SHCreateWorkerWindowW, and Win32/HRESULT boundaries on x64 & Win32.

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>
#include <shlobj.h>
#include <shlwapi.h>

#include "Layers/ShlwApiExports.h"
#include "../../Common/OutcomeAssertions.h"
#include "../../Common/SubsystemFixtures.h"
#include "../../Common/TestFixtures.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

namespace
{
namespace SHLW = CbNt::Layers::ShlwApi;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrErr;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

void CopyAnsiZ(char* dst, std::size_t dstCount, const char* src) noexcept
{
    if (dst == nullptr || dstCount == 0U)
    {
        return;
    }
    const std::size_t len = (src != nullptr) ? std::char_traits<char>::length(src) : 0U;
    const std::size_t n = (len < dstCount - 1U) ? len : (dstCount - 1U);
    if (n > 0U)
    {
        std::char_traits<char>::copy(dst, src, n);
    }
    dst[n] = '\0';
}

void CopyWideZ(wchar_t* dst, std::size_t dstCount, const wchar_t* src) noexcept
{
    if (dst == nullptr || dstCount == 0U)
    {
        return;
    }
    const std::size_t len = (src != nullptr) ? std::char_traits<wchar_t>::length(src) : 0U;
    const std::size_t n = (len < dstCount - 1U) ? len : (dstCount - 1U);
    if (n > 0U)
    {
        std::char_traits<wchar_t>::copy(dst, src, n);
    }
    dst[n] = L'\0';
}

constexpr GUID kShlwBogusIid{ 0x51A2B3C4U, 0x1122U, 0x4433U, { 0x91U, 0x82U, 0x73U, 0x64U, 0x55U, 0x46U, 0x37U, 0x28U } };
constexpr GUID kShlwIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

std::string NarrowAscii(const std::wstring& w)
{
    std::string out;
    out.reserve(w.size());
    for (const wchar_t ch : w)
    {
        out.push_back(static_cast<char>(ch & 0x7FU));
    }
    return out;
}

class ScopedShlwComSta final
{
public:
    ScopedShlwComSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_shouldUninit = (hr == S_OK || hr == S_FALSE);
        m_ok = (m_shouldUninit || hr == RPC_E_CHANGED_MODE);
    }
    ScopedShlwComSta(const ScopedShlwComSta&) = delete;
    ScopedShlwComSta& operator=(const ScopedShlwComSta&) = delete;
    ~ScopedShlwComSta() noexcept
    {
        if (m_shouldUninit)
        {
            ::CoUninitialize();
        }
    }
    [[nodiscard]] bool Ok() const noexcept { return m_ok; }

private:
    bool m_shouldUninit{ false };
    bool m_ok{ false };
};

class ScopedShlwComPtr final
{
public:
    explicit ScopedShlwComPtr(void* p = nullptr) noexcept : m_ptr(p) {}
    ScopedShlwComPtr(const ScopedShlwComPtr&) = delete;
    ScopedShlwComPtr& operator=(const ScopedShlwComPtr&) = delete;
    ~ScopedShlwComPtr() noexcept { Reset(); }

    void Reset(void* p = nullptr) noexcept
    {
        if (m_ptr != nullptr)
        {
            static_cast<IUnknown*>(m_ptr)->Release();
        }
        m_ptr = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_ptr; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_ptr;
    }

private:
    void* m_ptr{ nullptr };
};

class ScopedUSKey final
{
public:
    ScopedUSKey() noexcept = default;
    ScopedUSKey(const ScopedUSKey&) = delete;
    ScopedUSKey& operator=(const ScopedUSKey&) = delete;
    ~ScopedUSKey() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_key != nullptr)
        {
            if (const auto closeFn = SHLW::ResolveSHRegCloseUSKey(); closeFn.has_value())
            {
                static_cast<void>((*closeFn)(m_key));
            }
            m_key = nullptr;
        }
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_key; }
    [[nodiscard]] HANDLE* Put() noexcept
    {
        Reset();
        return &m_key;
    }

private:
    HANDLE m_key{ nullptr };
};

class ScopedRegHKey final
{
public:
    explicit ScopedRegHKey(HKEY k = nullptr) noexcept : m_key(k) {}
    ScopedRegHKey(const ScopedRegHKey&) = delete;
    ScopedRegHKey& operator=(const ScopedRegHKey&) = delete;
    ~ScopedRegHKey() noexcept { Reset(); }

    void Reset(HKEY k = nullptr) noexcept
    {
        if (m_key != nullptr)
        {
            static_cast<void>(::RegCloseKey(m_key));
        }
        m_key = k;
    }

    [[nodiscard]] HKEY Get() const noexcept { return m_key; }
    [[nodiscard]] HKEY* Put() noexcept
    {
        Reset();
        return &m_key;
    }

private:
    HKEY m_key{ nullptr };
};

class ScopedTempHkcuKey final
{
public:
    explicit ScopedTempHkcuKey(const wchar_t* tag)
    {
        m_subKey = L"Software\\CBNT_Raii_ShlwApi_";
        m_subKey += tag;
        m_subKey += L"_";
        m_subKey += std::to_wstring(::GetCurrentProcessId());
        m_subKey += L"_";
        m_subKey += std::to_wstring(Fix::NextFixtureSequence());
        const LSTATUS st = ::RegCreateKeyExW(
            HKEY_CURRENT_USER,
            m_subKey.c_str(),
            0U,
            nullptr,
            0U,
            KEY_ALL_ACCESS,
            nullptr,
            &m_key,
            nullptr);
        if (st != ERROR_SUCCESS)
        {
            m_key = nullptr;
        }
    }
    ScopedTempHkcuKey(const ScopedTempHkcuKey&) = delete;
    ScopedTempHkcuKey& operator=(const ScopedTempHkcuKey&) = delete;
    ~ScopedTempHkcuKey() noexcept
    {
        if (m_key != nullptr)
        {
            static_cast<void>(::RegCloseKey(m_key));
            m_key = nullptr;
        }
        if (!m_subKey.empty())
        {
            static_cast<void>(::RegDeleteTreeW(HKEY_CURRENT_USER, m_subKey.c_str()));
        }
    }

    [[nodiscard]] bool Valid() const noexcept { return m_key != nullptr; }
    [[nodiscard]] HKEY Get() const noexcept { return m_key; }
    [[nodiscard]] const std::wstring& SubKeyPath() const noexcept { return m_subKey; }

private:
    std::wstring m_subKey;
    HKEY m_key{ nullptr };
};

class ScopedMenu final
{
public:
    ScopedMenu() noexcept : m_menu(::CreatePopupMenu()) {}
    ScopedMenu(const ScopedMenu&) = delete;
    ScopedMenu& operator=(const ScopedMenu&) = delete;
    ~ScopedMenu() noexcept
    {
        if (m_menu != nullptr)
        {
            static_cast<void>(::DestroyMenu(m_menu));
        }
    }
    [[nodiscard]] HMENU Get() const noexcept { return m_menu; }

private:
    HMENU m_menu{ nullptr };
};

class ScopedWorkerWnd final
{
public:
    explicit ScopedWorkerWnd(HWND h = nullptr) noexcept : m_hwnd(h) {}
    ScopedWorkerWnd(const ScopedWorkerWnd&) = delete;
    ScopedWorkerWnd& operator=(const ScopedWorkerWnd&) = delete;
    ~ScopedWorkerWnd() noexcept
    {
        if (m_hwnd != nullptr)
        {
            static_cast<void>(::DestroyWindow(m_hwnd));
        }
    }
    [[nodiscard]] HWND Get() const noexcept { return m_hwnd; }

private:
    HWND m_hwnd{ nullptr };
};

struct LocalQiObject final : public IUnknown
{
    ULONG refCount{ 1U };

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override
    {
        if (ppv == nullptr)
        {
            return E_POINTER;
        }
        if (std::memcmp(&riid, &kShlwIidIUnknown, sizeof(GUID)) == 0)
        {
            *ppv = static_cast<IUnknown*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount; }
    ULONG STDMETHODCALLTYPE Release() override { return refCount > 0U ? --refCount : 0U; }
};

} // namespace

TEST(Func_Raii_ShellShlwApi, ShlwApiAssocColorPathUrlAndStringFormattingRaii)
{
    ScopedShlwComSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"shlw_path");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring tempDirW = tempDir.Path();
    const std::string tempDirA = NarrowAscii(tempDirW);
    Fix::ScopedTempFile tempFile(tempDir, L"sample_data.txt", "shlwapi-raii");
    ASSERT_TRUE(tempFile.Valid());
    const std::wstring tempFileW = tempFile.Path();
    const std::string tempFileA = NarrowAscii(tempFileW);

    // AssocGetPerceivedType, AssocIsDangerous, AssocQueryKeyA/W, AssocQueryStringA/W, AssocQueryStringByKeyW
    PERCEIVED pType = PERCEIVED_TYPE_UNKNOWN;
    PERCEIVEDFLAG pFlag = 0U;
    wchar_t* pszType = nullptr;
    ExpectHrOk(SHLW::InvokeAssocGetPerceivedType(L".txt", &pType, &pFlag, &pszType), "AssocGetPerceivedType[txt]");
    if (pszType != nullptr)
    {
        ::CoTaskMemFree(pszType);
    }
    ExpectBoolTrue(SHLW::InvokeAssocIsDangerous(L".exe"), "AssocIsDangerous[exe]");
    ExpectBoolFalse(SHLW::InvokeAssocIsDangerous(L".txt"), "AssocIsDangerous[txt]");

    ScopedRegHKey assocKeyA;
    ExpectHrOk(SHLW::InvokeAssocQueryKeyA(ASSOCF_NONE, ASSOCKEY_CLASS, ".txt", nullptr, assocKeyA.Put()), "AssocQueryKeyA[txt]");
    ScopedRegHKey assocKeyBad;
    // IQueryAssociations::GetKey unconditionally returns E_INVALIDARG (0x80070057) for any ASSOCKEY outside 1..4.
    ExpectHrErr(SHLW::InvokeAssocQueryKeyA(ASSOCF_NONE, 999U, ".txt", nullptr, assocKeyBad.Put()), "AssocQueryKeyA[invalid_key]");
    EXPECT_EQ(assocKeyBad.Get(), nullptr);

    ScopedRegHKey assocKeyW;
    ExpectHrOk(SHLW::InvokeAssocQueryKeyW(ASSOCF_NONE, ASSOCKEY_CLASS, L".txt", nullptr, assocKeyW.Put()), "AssocQueryKeyW[txt]");
    ASSERT_NE(assocKeyW.Get(), nullptr);

    std::uint32_t assocLenA = 0U;
    ExpectHrOk(SHLW::InvokeAssocQueryStringA(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, ".txt", nullptr, nullptr, &assocLenA), "AssocQueryStringA[size_query]");
    std::vector<char> assocBufA(assocLenA + 4U, '\0');
    ExpectHrOk(SHLW::InvokeAssocQueryStringA(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, ".txt", nullptr, assocBufA.data(), &assocLenA), "AssocQueryStringA[fill]");

    std::uint32_t assocLenW = 0U;
    ExpectHrOk(SHLW::InvokeAssocQueryStringW(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, L".txt", nullptr, nullptr, &assocLenW), "AssocQueryStringW[size_query]");
    std::vector<wchar_t> assocBufW(assocLenW + 4U, L'\0');
    ExpectHrOk(SHLW::InvokeAssocQueryStringW(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, L".txt", nullptr, assocBufW.data(), &assocLenW), "AssocQueryStringW[fill]");

    std::uint32_t byKeyLen = 0U;
    ExpectHrOk(SHLW::InvokeAssocQueryStringByKeyW(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, assocKeyW.Get(), nullptr, nullptr, &byKeyLen), "AssocQueryStringByKeyW[size_query]");
    std::vector<wchar_t> byKeyBuf(byKeyLen + 4U, L'\0');
    ExpectHrOk(SHLW::InvokeAssocQueryStringByKeyW(ASSOCF_NONE, ASSOCSTR_FRIENDLYDOCNAME, assocKeyW.Get(), nullptr, byKeyBuf.data(), &byKeyLen), "AssocQueryStringByKeyW[fill]");

    // ChrCmpIA/W, IntlStrEqWorkerA/W, ColorRGBToHLS, ColorHLSToRGB, ColorAdjustLuma
    ExpectValEq(SHLW::InvokeChrCmpIA(static_cast<std::uint16_t>('a'), static_cast<std::uint16_t>('A')), 0ULL, "ChrCmpIA[a_A]");
    ExpectValEq(SHLW::InvokeChrCmpIW(L'a', L'A'), 0ULL, "ChrCmpIW[a_A]");
    ExpectBoolTrue(SHLW::InvokeIntlStrEqWorkerA(FALSE, "HelloWorld", "helloWORLD", 10), "IntlStrEqWorkerA[ci_match]");
    ExpectBoolTrue(SHLW::InvokeIntlStrEqWorkerW(FALSE, L"HelloWorld", L"helloWORLD", 10), "IntlStrEqWorkerW[ci_match]");

    std::uint16_t hue = 0U, lum = 0U, sat = 0U;
    ExpectVoidOk(SHLW::InvokeColorRGBToHLS(RGB(64, 128, 192), &hue, &lum, &sat), "ColorRGBToHLS[live]");
    const auto rgbBack = SHLW::InvokeColorHLSToRGB(hue, lum, sat);
    EXPECT_TRUE(rgbBack.has_value() && *rgbBack != 0U);
    ExpectValNe(SHLW::InvokeColorAdjustLuma(RGB(64, 128, 192), 100, TRUE), 0ULL, "ColorAdjustLuma[brighten]");

    // ParseURLA/W, PathCreateFromUrlAlloc, UrlFixupW, GetAcceptLanguagesA/W, GUIDFromStringW
    PARSEDURLA puA{};
    puA.cbSize = static_cast<DWORD>(sizeof(puA));
    ExpectHrOk(SHLW::InvokeParseURLA("https://example.com/path", &puA), "ParseURLA[https]");
    PARSEDURLW puW{};
    puW.cbSize = static_cast<DWORD>(sizeof(puW));
    ExpectHrOk(SHLW::InvokeParseURLW(L"https://example.com/path", &puW), "ParseURLW[https]");

    wchar_t* urlPathAlloc = nullptr;
    ExpectHrOk(SHLW::InvokePathCreateFromUrlAlloc(L"file:///C:/Windows/notepad.exe", &urlPathAlloc, 0U), "PathCreateFromUrlAlloc[live]");
    if (urlPathAlloc != nullptr)
    {
        EXPECT_NE(urlPathAlloc[0], L'\0');
        ::LocalFree(urlPathAlloc);
    }

    std::array<wchar_t, 128U> fixedUrl{};
    ExpectHrOk(SHLW::InvokeUrlFixupW(L"htp://example.com", fixedUrl.data(), static_cast<std::uint32_t>(fixedUrl.size())), "UrlFixupW[live]");

    std::array<char, 128U> langBufA{};
    std::uint32_t langLenA = static_cast<std::uint32_t>(langBufA.size());
    ExpectHrOk(SHLW::InvokeGetAcceptLanguagesA(langBufA.data(), &langLenA), "GetAcceptLanguagesA[live]");
    std::array<wchar_t, 128U> langBufW{};
    std::uint32_t langLenW = static_cast<std::uint32_t>(langBufW.size());
    ExpectHrOk(SHLW::InvokeGetAcceptLanguagesW(langBufW.data(), &langLenW), "GetAcceptLanguagesW[live]");

    std::array<wchar_t, 64U> guidStrW{};
    CopyWideZ(guidStrW.data(), guidStrW.size(), L"{00000000-0000-0000-C000-000000000046}");
    GUID parsedGuid{};
    ExpectBoolTrue(SHLW::InvokeGUIDFromStringW(guidStrW.data(), &parsedGuid), "GUIDFromStringW[iunk]");
    EXPECT_EQ(std::memcmp(&parsedGuid, &kShlwIidIUnknown, sizeof(GUID)), 0);

    // Path* utilities (BuildRoot, CompactPath/Ex, FileExists/AndAttributes, FindOnPath, FindSuffixArray, IsContentType, IsDirectory/Empty, IsNetworkPath, MakePretty, SystemFolder, SearchAndQualify, SetDlgItemPath, UnExpandEnvStrings, Undecorate)
    std::array<char, MAX_PATH> pBufA{};
    std::array<wchar_t, MAX_PATH> pBufW{};
    ExpectPtrNonNull(SHLW::InvokePathBuildRootA(pBufA.data(), 2 /* C: */), "PathBuildRootA[C]");
    EXPECT_EQ(std::strcmp(pBufA.data(), "C:\\"), 0);

    CopyAnsiZ(pBufA.data(), pBufA.size(), "C:\\Windows\\System32\\drivers\\etc\\hosts");
    ExpectBoolTrue(SHLW::InvokePathCompactPathA(nullptr, pBufA.data(), 120U), "PathCompactPathA[live]");
    CopyWideZ(pBufW.data(), pBufW.size(), L"C:\\Windows\\System32\\drivers\\etc\\hosts");
    ExpectBoolTrue(SHLW::InvokePathCompactPathW(nullptr, pBufW.data(), 120U), "PathCompactPathW[live]");

    std::array<char, 32U> compactOutA{};
    ExpectBoolTrue(SHLW::InvokePathCompactPathExA(compactOutA.data(), "C:\\Windows\\System32\\kernel32.dll", 20U, 0U), "PathCompactPathExA[20]");
    ExpectBoolFalse(SHLW::InvokePathCompactPathExA(nullptr, "C:\\Windows\\System32\\kernel32.dll", 0U, 0U), "PathCompactPathExA[zero]");

    std::array<wchar_t, 32U> compactOutW{};
    ExpectBoolTrue(SHLW::InvokePathCompactPathExW(compactOutW.data(), L"C:\\Windows\\System32\\kernel32.dll", 20U, 0U), "PathCompactPathExW[20]");
    ExpectBoolFalse(SHLW::InvokePathCompactPathExW(nullptr, L"C:\\Windows\\System32\\kernel32.dll", 0U, 0U), "PathCompactPathExW[zero]");

    ExpectBoolTrue(SHLW::InvokePathFileExistsA(tempFileA.c_str()), "PathFileExistsA[live]");
    ExpectBoolTrue(SHLW::InvokePathFileExistsW(tempFileW.c_str()), "PathFileExistsW[live]");
    std::array<wchar_t, MAX_PATH> existsAttrW{};
    CopyWideZ(existsAttrW.data(), existsAttrW.size(), tempFileW.c_str());
    std::uint32_t fileAttrs = 0U;
    ExpectValEq(SHLW::InvokePathFileExistsAndAttributesW(existsAttrW.data(), &fileAttrs), 1ULL, "PathFileExistsAndAttributesW[live]");

    CopyAnsiZ(pBufA.data(), pBufA.size(), "kernel32.dll");
    ExpectBoolTrue(SHLW::InvokePathFindOnPathA(pBufA.data(), nullptr), "PathFindOnPathA[kernel32]");
    CopyWideZ(pBufW.data(), pBufW.size(), L"kernel32.dll");
    ExpectBoolTrue(SHLW::InvokePathFindOnPathW(pBufW.data(), nullptr), "PathFindOnPathW[kernel32]");

    const char* suffixesA[2]{ ".bin", ".txt" };
    ExpectPtrNonNull(SHLW::InvokePathFindSuffixArrayA("readme.txt", suffixesA, 2), "PathFindSuffixArrayA[match]");
    ExpectPtrNull(SHLW::InvokePathFindSuffixArrayA("readme.txt", suffixesA, 0), "PathFindSuffixArrayA[zero]");
    const wchar_t* suffixesW[2]{ L".bin", L".txt" };
    ExpectPtrNonNull(SHLW::InvokePathFindSuffixArrayW(L"readme.txt", suffixesW, 2), "PathFindSuffixArrayW[match]");
    ExpectPtrNull(SHLW::InvokePathFindSuffixArrayW(L"readme.txt", suffixesW, 0), "PathFindSuffixArrayW[zero]");

    ExpectBoolTrue(SHLW::InvokePathIsContentTypeA("sample.txt", "text/plain"), "PathIsContentTypeA[txt]");
    ExpectBoolTrue(SHLW::InvokePathIsContentTypeW(L"sample.txt", L"text/plain"), "PathIsContentTypeW[txt]");
    ExpectValNe(SHLW::InvokePathIsDirectoryA(tempDirA.c_str()), 0ULL, "PathIsDirectoryA[live]");
    ExpectValNe(SHLW::InvokePathIsDirectoryW(tempDirW.c_str()), 0ULL, "PathIsDirectoryW[live]");

    const std::wstring emptySubW = tempDirW + L"\\empty_sub";
    const std::string emptySubA = NarrowAscii(emptySubW);
    ASSERT_NE(::CreateDirectoryW(emptySubW.c_str(), nullptr), FALSE);
    ExpectBoolTrue(SHLW::InvokePathIsDirectoryEmptyA(emptySubA.c_str()), "PathIsDirectoryEmptyA[empty]");
    ExpectBoolTrue(SHLW::InvokePathIsDirectoryEmptyW(emptySubW.c_str()), "PathIsDirectoryEmptyW[empty]");

    ExpectBoolTrue(SHLW::InvokePathIsNetworkPathA("\\\\server\\share"), "PathIsNetworkPathA[unc]");
    ExpectBoolTrue(SHLW::InvokePathIsNetworkPathW(L"\\\\server\\share"), "PathIsNetworkPathW[unc]");

    CopyAnsiZ(pBufA.data(), pBufA.size(), "HELLO.TXT");
    ExpectBoolTrue(SHLW::InvokePathMakePrettyA(pBufA.data()), "PathMakePrettyA[upper]");
    CopyWideZ(pBufW.data(), pBufW.size(), L"HELLO.TXT");
    ExpectBoolTrue(SHLW::InvokePathMakePrettyW(pBufW.data()), "PathMakePrettyW[upper]");

    ExpectBoolTrue(SHLW::InvokePathMakeSystemFolderA(emptySubA.c_str()), "PathMakeSystemFolderA[live]");
    ExpectBoolTrue(SHLW::InvokePathIsSystemFolderA(emptySubA.c_str(), 0U), "PathIsSystemFolderA[live]");
    ExpectBoolTrue(SHLW::InvokePathUnmakeSystemFolderA(emptySubA.c_str()), "PathUnmakeSystemFolderA[live]");

    ExpectBoolTrue(SHLW::InvokePathMakeSystemFolderW(emptySubW.c_str()), "PathMakeSystemFolderW[live]");
    ExpectBoolTrue(SHLW::InvokePathIsSystemFolderW(emptySubW.c_str(), 0U), "PathIsSystemFolderW[live]");
    ExpectBoolTrue(SHLW::InvokePathUnmakeSystemFolderW(emptySubW.c_str()), "PathUnmakeSystemFolderW[live]");

    pBufA.fill('\0');
    ExpectBoolTrue(SHLW::InvokePathSearchAndQualifyA("C:\\Windows", pBufA.data(), static_cast<std::uint32_t>(pBufA.size())), "PathSearchAndQualifyA[live]");
    ExpectBoolFalse(SHLW::InvokePathSearchAndQualifyA("C:\\Windows", pBufA.data(), 0U), "PathSearchAndQualifyA[zero]");
    pBufW.fill(L'\0');
    ExpectBoolTrue(SHLW::InvokePathSearchAndQualifyW(L"C:\\Windows", pBufW.data(), static_cast<std::uint32_t>(pBufW.size())), "PathSearchAndQualifyW[live]");
    ExpectBoolFalse(SHLW::InvokePathSearchAndQualifyW(L"C:\\Windows", pBufW.data(), 0U), "PathSearchAndQualifyW[zero]");

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    ExpectVoidOk(SHLW::InvokePathSetDlgItemPathA(win.Get(), 999, "C:\\Windows"), "PathSetDlgItemPathA[no_ctrl]");
    ExpectVoidOk(SHLW::InvokePathSetDlgItemPathA(nullptr, 0, nullptr), "PathSetDlgItemPathA[null]");
    ExpectVoidOk(SHLW::InvokePathSetDlgItemPathW(win.Get(), 999, L"C:\\Windows"), "PathSetDlgItemPathW[no_ctrl]");
    ExpectVoidOk(SHLW::InvokePathSetDlgItemPathW(nullptr, 0, nullptr), "PathSetDlgItemPathW[null]");

    pBufA.fill('\0');
    ExpectBoolTrue(SHLW::InvokePathUnExpandEnvStringsA("C:\\Windows\\System32", pBufA.data(), static_cast<std::uint32_t>(pBufA.size())), "PathUnExpandEnvStringsA[live]");
    ExpectBoolFalse(SHLW::InvokePathUnExpandEnvStringsA("C:\\Windows\\System32", pBufA.data(), 0U), "PathUnExpandEnvStringsA[zero]");
    pBufW.fill(L'\0');
    ExpectBoolTrue(SHLW::InvokePathUnExpandEnvStringsW(L"C:\\Windows\\System32", pBufW.data(), static_cast<std::uint32_t>(pBufW.size())), "PathUnExpandEnvStringsW[live]");
    ExpectBoolFalse(SHLW::InvokePathUnExpandEnvStringsW(L"C:\\Windows\\System32", pBufW.data(), 0U), "PathUnExpandEnvStringsW[zero]");

    CopyAnsiZ(pBufA.data(), pBufA.size(), "file[2].txt");
    ExpectVoidOk(SHLW::InvokePathUndecorateA(pBufA.data()), "PathUndecorateA[live]");
    EXPECT_EQ(std::strcmp(pBufA.data(), "file.txt"), 0);
    CopyWideZ(pBufW.data(), pBufW.size(), L"file[2].txt");
    ExpectVoidOk(SHLW::InvokePathUndecorateW(pBufW.data()), "PathUndecorateW[live]");
    EXPECT_EQ(std::wcscmp(pBufW.data(), L"file.txt"), 0);

    // String conversions, formatting, StrNCat, StrRetToBuf/Str, wvnsprintfA/W
    std::array<char, 64U> cvtA{};
    std::array<wchar_t, 64U> cvtW{};
    ExpectValEq(SHLW::InvokeSHAnsiToAnsi("hello", cvtA.data(), static_cast<std::int32_t>(cvtA.size())), 6ULL, "SHAnsiToAnsi[live]");
    ExpectValEq(SHLW::InvokeSHAnsiToUnicode("hello", cvtW.data(), static_cast<std::int32_t>(cvtW.size())), 6ULL, "SHAnsiToUnicode[live]");
    ExpectValEq(SHLW::InvokeSHUnicodeToAnsi(L"hello", cvtA.data(), static_cast<std::int32_t>(cvtA.size())), 6ULL, "SHUnicodeToAnsi[live]");
    ExpectValEq(SHLW::InvokeSHUnicodeToAnsiCP(CP_UTF8, L"hello", cvtA.data(), cvtA.size()), 6ULL, "SHUnicodeToAnsiCP[utf8]");
    ExpectValEq(SHLW::InvokeSHUnicodeToAnsiCP(CP_ACP, L"hello", cvtA.data(), 0U), 0ULL, "SHUnicodeToAnsiCP[zero]");
    ExpectValEq(SHLW::InvokeSHUnicodeToUnicode(L"hello", cvtW.data(), static_cast<std::int32_t>(cvtW.size())), 6ULL, "SHUnicodeToUnicode[live]");

    ExpectPtrNonNull(SHLW::InvokeStrFormatByteSizeA(2048U, cvtA.data(), static_cast<std::uint32_t>(cvtA.size())), "StrFormatByteSizeA[2KB]");
    ExpectPtrNull(SHLW::InvokeStrFormatByteSizeA(2048U, nullptr, 0U), "StrFormatByteSizeA[zero]");
    ExpectPtrNonNull(SHLW::InvokeStrFormatByteSize64A(1048576LL, cvtA.data(), static_cast<std::uint32_t>(cvtA.size())), "StrFormatByteSize64A[1MB]");
    ExpectPtrNull(SHLW::InvokeStrFormatByteSize64A(1048576LL, nullptr, 0U), "StrFormatByteSize64A[zero]");
    ExpectPtrNonNull(SHLW::InvokeStrFormatByteSizeW(1048576LL, cvtW.data(), static_cast<std::uint32_t>(cvtW.size())), "StrFormatByteSizeW[1MB]");
    ExpectPtrNull(SHLW::InvokeStrFormatByteSizeW(1048576LL, nullptr, 0U), "StrFormatByteSizeW[zero]");
    ExpectHrOk(SHLW::InvokeStrFormatByteSizeEx(1048576ULL, SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT, cvtW.data(), static_cast<std::uint32_t>(cvtW.size())), "StrFormatByteSizeEx[round]");
    ExpectHrErr(SHLW::InvokeStrFormatByteSizeEx(1048576ULL, SFBS_FLAGS_TRUNCATE_UNDISPLAYED_DECIMAL_DIGITS, cvtW.data(), 0U), "StrFormatByteSizeEx[zero]");

    ExpectPtrNonNull(SHLW::InvokeStrFormatKBSizeA(4096LL, cvtA.data(), static_cast<std::uint32_t>(cvtA.size())), "StrFormatKBSizeA[4KB]");
    ExpectPtrNull(SHLW::InvokeStrFormatKBSizeA(4096LL, nullptr, 0U), "StrFormatKBSizeA[zero]");
    ExpectPtrNonNull(SHLW::InvokeStrFormatKBSizeW(4096LL, cvtW.data(), static_cast<std::uint32_t>(cvtW.size())), "StrFormatKBSizeW[4KB]");
    ExpectPtrNull(SHLW::InvokeStrFormatKBSizeW(4096LL, nullptr, 0U), "StrFormatKBSizeW[zero]");

    ExpectValNe(SHLW::InvokeStrFromTimeIntervalA(cvtA.data(), static_cast<std::uint32_t>(cvtA.size()), 65000U, 2), 0ULL, "StrFromTimeIntervalA[live]");
    cvtA[0] = '\0';
    ExpectValEq(SHLW::InvokeStrFromTimeIntervalA(cvtA.data(), 0U, 65000U, 2), 0ULL, "StrFromTimeIntervalA[zero]");
    ExpectValNe(SHLW::InvokeStrFromTimeIntervalW(cvtW.data(), static_cast<std::uint32_t>(cvtW.size()), 65000U, 2), 0ULL, "StrFromTimeIntervalW[live]");
    cvtW[0] = L'\0';
    ExpectValEq(SHLW::InvokeStrFromTimeIntervalW(cvtW.data(), 0U, 65000U, 2), 0ULL, "StrFromTimeIntervalW[zero]");

    CopyAnsiZ(cvtA.data(), cvtA.size(), "ab");
    ExpectPtrNonNull(SHLW::InvokeStrNCatA(cvtA.data(), "cd", 5), "StrNCatA[live]");
    EXPECT_EQ(std::strcmp(cvtA.data(), "abcd"), 0);
    CopyWideZ(cvtW.data(), cvtW.size(), L"ab");
    ExpectPtrNonNull(SHLW::InvokeStrNCatW(cvtW.data(), L"cd", 5), "StrNCatW[live]");
    EXPECT_EQ(std::wcscmp(cvtW.data(), L"abcd"), 0);

    STRRET sr1{};
    sr1.uType = STRRET_CSTR;
    CopyAnsiZ(sr1.cStr, sizeof(sr1.cStr), "strret_val");
    ExpectHrOk(SHLW::InvokeStrRetToBufA(&sr1, nullptr, cvtA.data(), static_cast<std::uint32_t>(cvtA.size())), "StrRetToBufA[live]");
    EXPECT_EQ(std::strcmp(cvtA.data(), "strret_val"), 0);
    ExpectHrErr(SHLW::InvokeStrRetToBufA(&sr1, nullptr, cvtA.data(), 0U), "StrRetToBufA[zero]");

    ExpectHrOk(SHLW::InvokeStrRetToBufW(&sr1, nullptr, cvtW.data(), static_cast<std::uint32_t>(cvtW.size())), "StrRetToBufW[live]");
    EXPECT_EQ(std::wcscmp(cvtW.data(), L"strret_val"), 0);
    STRRET srBad{};
    srBad.uType = STRRET_WSTR;
    srBad.pOleStr = nullptr;
    ExpectHrErr(SHLW::InvokeStrRetToBufW(&srBad, nullptr, cvtW.data(), static_cast<std::uint32_t>(cvtW.size())), "StrRetToBufW[null_wstr]");

    char* srAllocA = nullptr;
    ExpectHrOk(SHLW::InvokeStrRetToStrA(&sr1, nullptr, &srAllocA), "StrRetToStrA[live]");
    if (srAllocA != nullptr)
    {
        EXPECT_EQ(std::strcmp(srAllocA, "strret_val"), 0);
        ::CoTaskMemFree(srAllocA);
    }
    wchar_t* srAllocW = nullptr;
    ExpectHrOk(SHLW::InvokeStrRetToStrW(&sr1, nullptr, &srAllocW), "StrRetToStrW[live]");
    if (srAllocW != nullptr)
    {
        EXPECT_EQ(std::wcscmp(srAllocW, L"strret_val"), 0);
        ::CoTaskMemFree(srAllocW);
    }

    ExpectValEq(SHLW::InvokewvnsprintfA(cvtA.data(), static_cast<std::int32_t>(cvtA.size()), "plain_a", nullptr), 7ULL, "wvnsprintfA[live]");
    ExpectValEq(SHLW::InvokewvnsprintfA(nullptr, 0, "plain_a", nullptr), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "wvnsprintfA[zero]");
    ExpectValEq(SHLW::InvokewvnsprintfW(cvtW.data(), static_cast<std::int32_t>(cvtW.size()), L"plain_w", nullptr), 7ULL, "wvnsprintfW[live]");
    ExpectValEq(SHLW::InvokewvnsprintfW(nullptr, 0, L"plain_w", nullptr), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "wvnsprintfW[zero]");
}

TEST(Func_Raii_ShellShlwApi, ShlwApiVolatileRegistryAndUsKeyRoundTripsRaii)
{
    ScopedTempHkcuKey rootKey(L"shlw_reg");
    ASSERT_TRUE(rootKey.Valid());
    const std::wstring rootSubW = rootKey.SubKeyPath();
    const std::string rootSubA = NarrowAscii(rootSubW);

    // Live SHSetValueA, SHGetValueA/W, SHRegGetValueA/W, SHQueryValueExA/W, SHQueryInfoKeyA/W,
    // SHEnumKeyExA/W, SHEnumValueA/W, SHRegSetPathA/W, SHRegGetPathA/W, SHRegGetIntW, SHCopyKeyA/W,
    // SHDeleteValueA/W, SHDeleteKeyA/W, SHRegDuplicateHKey, SHOpenRegStreamA/W, SHOpenRegStream2A/W
    const char payloadA[] = "alpha_val";
    ExpectWin32Ok(SHLW::InvokeSHSetValueA(rootKey.Get(), "SubA", "StrValA", REG_SZ, payloadA, static_cast<std::uint32_t>(sizeof(payloadA))), "SHSetValueA[live]");
    const wchar_t numStrW[] = L"42";
    ASSERT_EQ(::RegSetValueExW(rootKey.Get(), L"IntValW", 0U, REG_SZ, std::bit_cast<const BYTE*>(&numStrW[0]), static_cast<DWORD>(sizeof(numStrW))), ERROR_SUCCESS);

    std::uint32_t rType = 0U;
    std::uint32_t rBytes = 0U;
    ExpectWin32Ok(SHLW::InvokeSHGetValueA(rootKey.Get(), "SubA", "StrValA", &rType, nullptr, &rBytes), "SHGetValueA[size]");
    std::vector<char> rBufA(rBytes + 2U, '\0');
    ExpectWin32Ok(SHLW::InvokeSHGetValueA(rootKey.Get(), "SubA", "StrValA", &rType, rBufA.data(), &rBytes), "SHGetValueA[read]");

    rBytes = 0U;
    ExpectWin32Ok(SHLW::InvokeSHGetValueW(rootKey.Get(), L"SubA", L"StrValA", &rType, nullptr, &rBytes), "SHGetValueW[size]");
    std::vector<wchar_t> rBufW(rBytes / sizeof(wchar_t) + 2U, L'\0');
    ExpectWin32Ok(SHLW::InvokeSHGetValueW(rootKey.Get(), L"SubA", L"StrValA", &rType, rBufW.data(), &rBytes), "SHGetValueW[read]");

    rBytes = static_cast<std::uint32_t>(rBufA.size());
    ExpectWin32Ok(SHLW::InvokeSHRegGetValueA(rootKey.Get(), "SubA", "StrValA", SRRF_RT_REG_SZ, &rType, rBufA.data(), &rBytes), "SHRegGetValueA[live]");
    rBytes = static_cast<std::uint32_t>(rBufW.size() * sizeof(wchar_t));
    ExpectWin32Ok(SHLW::InvokeSHRegGetValueW(rootKey.Get(), L"SubA", L"StrValA", SRRF_RT_REG_SZ, &rType, rBufW.data(), &rBytes), "SHRegGetValueW[live]");

    rBytes = 0U;
    ExpectWin32Ok(SHLW::InvokeSHQueryValueExA(rootKey.Get(), "IntValW", nullptr, &rType, nullptr, &rBytes), "SHQueryValueExA[size]");
    rBufA.assign(rBytes + 2U, '\0');
    ExpectWin32Ok(SHLW::InvokeSHQueryValueExA(rootKey.Get(), "IntValW", nullptr, &rType, rBufA.data(), &rBytes), "SHQueryValueExA[read]");

    rBytes = 0U;
    ExpectWin32Ok(SHLW::InvokeSHQueryValueExW(rootKey.Get(), L"IntValW", nullptr, &rType, nullptr, &rBytes), "SHQueryValueExW[size]");
    rBufW.assign(rBytes / sizeof(wchar_t) + 2U, L'\0');
    ExpectWin32Ok(SHLW::InvokeSHQueryValueExW(rootKey.Get(), L"IntValW", nullptr, &rType, rBufW.data(), &rBytes), "SHQueryValueExW[read]");

    ExpectValEq(SHLW::InvokeSHRegGetIntW(rootKey.Get(), L"IntValW", -1), 42ULL, "SHRegGetIntW[42]");
    ExpectValEq(SHLW::InvokeSHRegGetIntW(rootKey.Get(), L"MissingInt", 77), 77ULL, "SHRegGetIntW[default]");

    std::uint32_t subKeys = 0U, maxSubLen = 0U, valCnt = 0U, maxValLen = 0U;
    ExpectWin32Ok(SHLW::InvokeSHQueryInfoKeyA(rootKey.Get(), &subKeys, &maxSubLen, &valCnt, &maxValLen), "SHQueryInfoKeyA[live]");
    EXPECT_GE(subKeys, 1U);
    ExpectWin32Ok(SHLW::InvokeSHQueryInfoKeyW(rootKey.Get(), &subKeys, &maxSubLen, &valCnt, &maxValLen), "SHQueryInfoKeyW[live]");

    std::array<char, 64U> enumKeyA{};
    std::uint32_t ekLenA = static_cast<std::uint32_t>(enumKeyA.size());
    ExpectWin32Ok(SHLW::InvokeSHEnumKeyExA(rootKey.Get(), 0U, enumKeyA.data(), &ekLenA), "SHEnumKeyExA[0]");
    std::array<wchar_t, 64U> enumKeyW{};
    std::uint32_t ekLenW = static_cast<std::uint32_t>(enumKeyW.size());
    ExpectWin32Ok(SHLW::InvokeSHEnumKeyExW(rootKey.Get(), 0U, enumKeyW.data(), &ekLenW), "SHEnumKeyExW[0]");

    std::array<char, 64U> enumValA{};
    std::uint32_t evLenA = static_cast<std::uint32_t>(enumValA.size());
    std::uint32_t evDataSz = static_cast<std::uint32_t>(rBufA.size());
    ExpectWin32Ok(SHLW::InvokeSHEnumValueA(rootKey.Get(), 0U, enumValA.data(), &evLenA, &rType, rBufA.data(), &evDataSz), "SHEnumValueA[0]");
    std::array<wchar_t, 64U> enumValW{};
    std::uint32_t evLenW = static_cast<std::uint32_t>(enumValW.size());
    evDataSz = static_cast<std::uint32_t>(rBufW.size() * sizeof(wchar_t));
    ExpectWin32Ok(SHLW::InvokeSHEnumValueW(rootKey.Get(), 0U, enumValW.data(), &evLenW, &rType, rBufW.data(), &evDataSz), "SHEnumValueW[0]");

    // SHRegSetPathA/W + SHRegGetPathA/W
    ExpectWin32Ok(SHLW::InvokeSHRegSetPathA(rootKey.Get(), "SubA", "PathA", "C:\\Windows", 0U), "SHRegSetPathA[live]");
    std::array<char, MAX_PATH> regPathA{};
    ExpectWin32Ok(SHLW::InvokeSHRegGetPathA(rootKey.Get(), "SubA", "PathA", regPathA.data(), 0U), "SHRegGetPathA[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegSetPathW(rootKey.Get(), L"SubA", L"PathW", L"C:\\Windows", 0U), "SHRegSetPathW[live]");
    std::array<wchar_t, MAX_PATH> regPathW{};
    ExpectWin32Ok(SHLW::InvokeSHRegGetPathW(rootKey.Get(), L"SubA", L"PathW", regPathW.data(), 0U), "SHRegGetPathW[live]");

    // SHRegDuplicateHKey + SHCopyKeyA/W + SHDeleteValueA/W + SHDeleteKeyA/W
    const auto dupRes = SHLW::InvokeSHRegDuplicateHKey(rootKey.Get());
    ExpectPtrNonNull(dupRes, "SHRegDuplicateHKey[live]");
    ScopedRegHKey dupHKey(dupRes.value_or(nullptr));

    ScopedRegHKey copyDstA;
    ASSERT_EQ(::RegCreateKeyExW(rootKey.Get(), L"CopyDstA", 0U, nullptr, 0U, KEY_ALL_ACCESS, nullptr, copyDstA.Put(), nullptr), ERROR_SUCCESS);
    ExpectWin32Ok(SHLW::InvokeSHCopyKeyA(rootKey.Get(), "SubA", copyDstA.Get(), 0U), "SHCopyKeyA[live]");

    ScopedRegHKey copyDstW;
    ASSERT_EQ(::RegCreateKeyExW(rootKey.Get(), L"CopyDstW", 0U, nullptr, 0U, KEY_ALL_ACCESS, nullptr, copyDstW.Put(), nullptr), ERROR_SUCCESS);
    ExpectWin32Ok(SHLW::InvokeSHCopyKeyW(rootKey.Get(), L"SubA", copyDstW.Get(), 0U), "SHCopyKeyW[live]");

    ExpectWin32Ok(SHLW::InvokeSHDeleteValueA(rootKey.Get(), "CopyDstA", "PathA"), "SHDeleteValueA[live]");
    ExpectWin32Ok(SHLW::InvokeSHDeleteValueW(rootKey.Get(), L"CopyDstW", L"PathW"), "SHDeleteValueW[live]");
    copyDstA.Reset();
    copyDstW.Reset();
    ExpectWin32Ok(SHLW::InvokeSHDeleteKeyA(rootKey.Get(), "CopyDstA"), "SHDeleteKeyA[live]");
    ExpectWin32Ok(SHLW::InvokeSHDeleteKeyW(rootKey.Get(), L"CopyDstW"), "SHDeleteKeyW[live]");

    // SHOpenRegStreamA/W (closes AMB!) + SHOpenRegStream2A/W
    {
        const auto s1A = SHLW::InvokeSHOpenRegStreamA(rootKey.Get(), "SubA", "StreamA", STGM_READWRITE);
        ExpectPtrNonNull(s1A, "SHOpenRegStreamA[live]");
        ScopedShlwComPtr hold1A(s1A.value_or(nullptr));

        const auto s1W = SHLW::InvokeSHOpenRegStreamW(rootKey.Get(), L"SubA", L"StreamW", STGM_READWRITE);
        ExpectPtrNonNull(s1W, "SHOpenRegStreamW[live]");
        ScopedShlwComPtr hold1W(s1W.value_or(nullptr));

        const auto s2A = SHLW::InvokeSHOpenRegStream2A(rootKey.Get(), "SubA", "Stream2A", STGM_READWRITE);
        ExpectPtrNonNull(s2A, "SHOpenRegStream2A[live]");
        ScopedShlwComPtr hold2A(s2A.value_or(nullptr));

        const auto s2W = SHLW::InvokeSHOpenRegStream2W(rootKey.Get(), L"SubA", L"Stream2W", STGM_READWRITE);
        ExpectPtrNonNull(s2W, "SHOpenRegStream2W[live]");
        ScopedShlwComPtr hold2W(s2W.value_or(nullptr));
    }

    // Live HUSKEY round-trip strictly inside ScopedVolatileRegKey's HKCU subkey (auto-cleaned on exit!)
    const std::string usSubA = rootSubA + "\\UsSubA";
    const std::wstring usSubW = rootSubW + L"\\UsSubW";
    ScopedUSKey hUsA;
    ExpectWin32Ok(SHLW::InvokeSHRegCreateUSKeyA(usSubA.c_str(), KEY_ALL_ACCESS, nullptr, hUsA.Put(), SHREGSET_FORCE_HKCU), "SHRegCreateUSKeyA[live]");
    ASSERT_NE(hUsA.Get(), nullptr);

    ScopedUSKey hUsW;
    ExpectWin32Ok(SHLW::InvokeSHRegCreateUSKeyW(usSubW.c_str(), KEY_ALL_ACCESS, nullptr, hUsW.Put(), SHREGSET_FORCE_HKCU), "SHRegCreateUSKeyW[live]");
    ASSERT_NE(hUsW.Get(), nullptr);

    // Create an empty child key inside UsSubA & UsSubW so EnumUSKey & DeleteEmptyUSKey both run positive
    ScopedUSKey hUsChildA;
    ExpectWin32Ok(SHLW::InvokeSHRegCreateUSKeyA("EmptyChildA", KEY_ALL_ACCESS, hUsA.Get(), hUsChildA.Put(), SHREGSET_FORCE_HKCU), "SHRegCreateUSKeyA[child]");
    hUsChildA.Reset();
    ScopedUSKey hUsChildW;
    ExpectWin32Ok(SHLW::InvokeSHRegCreateUSKeyW(L"EmptyChildW", KEY_ALL_ACCESS, hUsW.Get(), hUsChildW.Put(), SHREGSET_FORCE_HKCU), "SHRegCreateUSKeyW[child]");
    hUsChildW.Reset();

    const char usValDataA[] = "yes";
    ExpectWin32Ok(SHLW::InvokeSHRegWriteUSValueA(hUsA.Get(), "FlagA", REG_SZ, usValDataA, static_cast<std::uint32_t>(sizeof(usValDataA)), SHREGSET_FORCE_HKCU), "SHRegWriteUSValueA[live]");
    const wchar_t usValDataW[] = L"yes";
    ExpectWin32Ok(SHLW::InvokeSHRegWriteUSValueW(hUsW.Get(), L"FlagW", REG_SZ, usValDataW, static_cast<std::uint32_t>(sizeof(usValDataW)), SHREGSET_FORCE_HKCU), "SHRegWriteUSValueW[live]");

    ExpectWin32Ok(SHLW::InvokeSHRegSetUSValueA(usSubA.c_str(), "DirectA", REG_SZ, usValDataA, static_cast<std::uint32_t>(sizeof(usValDataA)), SHREGSET_FORCE_HKCU), "SHRegSetUSValueA[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegSetUSValueW(usSubW.c_str(), L"DirectW", REG_SZ, usValDataW, static_cast<std::uint32_t>(sizeof(usValDataW)), SHREGSET_FORCE_HKCU), "SHRegSetUSValueW[live]");

    ExpectBoolTrue(SHLW::InvokeSHRegGetBoolUSValueA(usSubA.c_str(), "DirectA", FALSE, FALSE), "SHRegGetBoolUSValueA[live_yes]");
    ExpectBoolTrue(SHLW::InvokeSHRegGetBoolUSValueW(usSubW.c_str(), L"DirectW", FALSE, FALSE), "SHRegGetBoolUSValueW[live_yes]");
    ExpectBoolTrue(SHLW::InvokeSHRegGetBoolValueFromHKCUHKLM(usSubW.c_str(), L"DirectW", FALSE), "SHRegGetBoolValueFromHKCUHKLM[live_yes]");

    std::uint32_t usType = 0U;
    std::array<char, 64U> usOutA{};
    std::uint32_t usOutSzA = static_cast<std::uint32_t>(usOutA.size());
    ExpectWin32Ok(SHLW::InvokeSHRegQueryUSValueA(hUsA.Get(), "FlagA", &usType, usOutA.data(), &usOutSzA, FALSE, nullptr, 0U), "SHRegQueryUSValueA[live]");

    std::array<wchar_t, 64U> usOutW{};
    std::uint32_t usOutSzW = static_cast<std::uint32_t>(usOutW.size() * sizeof(wchar_t));
    ExpectWin32Ok(SHLW::InvokeSHRegQueryUSValueW(hUsW.Get(), L"FlagW", &usType, usOutW.data(), &usOutSzW, FALSE, nullptr, 0U), "SHRegQueryUSValueW[live]");

    ExpectWin32Ok(SHLW::InvokeSHRegQueryInfoUSKeyA(hUsA.Get(), &subKeys, &maxSubLen, &valCnt, &maxValLen, SHREGENUM_HKCU), "SHRegQueryInfoUSKeyA[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegQueryInfoUSKeyW(hUsW.Get(), &subKeys, &maxSubLen, &valCnt, &maxValLen, SHREGENUM_HKCU), "SHRegQueryInfoUSKeyW[live]");

    ekLenA = static_cast<std::uint32_t>(enumKeyA.size());
    ExpectWin32Ok(SHLW::InvokeSHRegEnumUSKeyA(hUsA.Get(), 0U, enumKeyA.data(), &ekLenA, SHREGENUM_HKCU), "SHRegEnumUSKeyA[0]");
    ekLenW = static_cast<std::uint32_t>(enumKeyW.size());
    ExpectWin32Ok(SHLW::InvokeSHRegEnumUSKeyW(hUsW.Get(), 0U, enumKeyW.data(), &ekLenW, SHREGENUM_HKCU), "SHRegEnumUSKeyW[0]");

    evLenA = static_cast<std::uint32_t>(enumValA.size());
    usOutSzA = static_cast<std::uint32_t>(usOutA.size());
    ExpectWin32Ok(SHLW::InvokeSHRegEnumUSValueA(hUsA.Get(), 0U, enumValA.data(), &evLenA, &usType, usOutA.data(), &usOutSzA, SHREGENUM_HKCU), "SHRegEnumUSValueA[0]");
    evLenW = static_cast<std::uint32_t>(enumValW.size());
    usOutSzW = static_cast<std::uint32_t>(usOutW.size() * sizeof(wchar_t));
    ExpectWin32Ok(SHLW::InvokeSHRegEnumUSValueW(hUsW.Get(), 0U, enumValW.data(), &evLenW, &usType, usOutW.data(), &usOutSzW, SHREGENUM_HKCU), "SHRegEnumUSValueW[0]");

    ScopedUSKey openUsA;
    ExpectWin32Ok(SHLW::InvokeSHRegOpenUSKeyA(usSubA.c_str(), KEY_READ, nullptr, openUsA.Put(), FALSE), "SHRegOpenUSKeyA[live]");
    openUsA.Reset();
    ScopedUSKey openUsW;
    ExpectWin32Ok(SHLW::InvokeSHRegOpenUSKeyW(usSubW.c_str(), KEY_READ, nullptr, openUsW.Put(), FALSE), "SHRegOpenUSKeyW[live]");
    openUsW.Reset();

    ExpectWin32Ok(SHLW::InvokeSHRegDeleteUSValueA(hUsA.Get(), "FlagA", SHREGDEL_HKCU), "SHRegDeleteUSValueA[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegDeleteUSValueW(hUsW.Get(), L"FlagW", SHREGDEL_HKCU), "SHRegDeleteUSValueW[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegDeleteEmptyUSKeyA(hUsA.Get(), "EmptyChildA", SHREGDEL_HKCU), "SHRegDeleteEmptyUSKeyA[live]");
    ExpectWin32Ok(SHLW::InvokeSHRegDeleteEmptyUSKeyW(hUsW.Get(), L"EmptyChildW", SHREGDEL_HKCU), "SHRegDeleteEmptyUSKeyW[live]");
}

TEST(Func_Raii_ShellShlwApi, ShlwApiStreamsComWindowsAndMiscBoundariesRaii)
{
    ScopedShlwComSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"shlw_stm");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring f1W = tempDir.Path() + L"\\stm_a.dat";
    const std::string f1A = NarrowAscii(f1W);
    const std::wstring f2W = tempDir.Path() + L"\\stm_w.dat";
    const std::wstring f3W = tempDir.Path() + L"\\stm_ex.dat";

    // Live SHCreateStreamOnFileA / W / Ex (create + write + release cleanly)
    {
        ScopedShlwComPtr stmA;
        ExpectHrOk(SHLW::InvokeSHCreateStreamOnFileA(f1A.c_str(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, stmA.Put()), "SHCreateStreamOnFileA[live]");
        ScopedShlwComPtr stmW;
        ExpectHrOk(SHLW::InvokeSHCreateStreamOnFileW(f2W.c_str(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, stmW.Put()), "SHCreateStreamOnFileW[live]");
        ScopedShlwComPtr stmEx;
        ExpectHrOk(SHLW::InvokeSHCreateStreamOnFileEx(f3W.c_str(), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, FILE_ATTRIBUTE_NORMAL, TRUE, nullptr, stmEx.Put()), "SHCreateStreamOnFileEx[live]");
    }

    // Live QISearch + IUnknown_AtomicRelease + SHCreateThreadRef + SHGetThreadRef + SHReleaseThreadRef
    LocalQiObject qiObj{};
    static const QITAB kTab[] = {
        { &kShlwIidIUnknown, 0 },
        { nullptr, 0 },
    };
    void* qiOut = nullptr;
    ExpectHrOk(SHLW::InvokeQISearch(&qiObj, kTab, &kShlwIidIUnknown, &qiOut), "QISearch[iunk]");
    ASSERT_EQ(qiOut, static_cast<void*>(&qiObj));
    ExpectVoidOk(SHLW::InvokeIUnknown_AtomicRelease(&qiOut), "IUnknown_AtomicRelease[live]");
    EXPECT_EQ(qiOut, nullptr);

    std::int32_t thRefCnt = 0;
    ScopedShlwComPtr thRefUnk;
    ExpectHrOk(SHLW::InvokeSHCreateThreadRef(&thRefCnt, thRefUnk.Put()), "SHCreateThreadRef[live]");
    EXPECT_EQ(thRefCnt, 1);
    void* curThRef = nullptr;
    ExpectHrErr(SHLW::InvokeSHGetThreadRef(&curThRef), "SHGetThreadRef[unset]");
    ExpectValEq(SHLW::InvokeSHReleaseThreadRef(), static_cast<std::uint64_t>(S_FALSE), "SHReleaseThreadRef[unset]");

    // Live GetMenuPosFromID, SHIsChildOrSelf, SHCreateWorkerWindowW, SHGetInverseCMAP, SHLoadIndirectString, WhichPlatform
    ScopedMenu menu;
    ASSERT_NE(menu.Get(), nullptr);
    ASSERT_NE(::AppendMenuW(menu.Get(), MF_STRING, 77U, L"Item77"), FALSE);
    ExpectValEq(SHLW::InvokeGetMenuPosFromID(menu.Get(), 77U), 0ULL, "GetMenuPosFromID[found_0]");

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    ExpectValEq(SHLW::InvokeSHIsChildOrSelf(win.Get(), win.Get()), 0ULL /* S_OK */, "SHIsChildOrSelf[self]");
    ExpectValEq(SHLW::InvokeSHIsChildOrSelf(nullptr, win.Get()), 1ULL /* S_FALSE */, "SHIsChildOrSelf[null]");

    const auto workerRes = SHLW::InvokeSHCreateWorkerWindowW(nullptr, HWND_MESSAGE, 0U, 0U, nullptr, 0U);
    ExpectPtrNonNull(workerRes, "SHCreateWorkerWindowW[live_msg_only]");
    ScopedWorkerWnd workerHold(workerRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeSHCreateWorkerWindowW(nullptr, std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x1234U)), 1U, 1U, nullptr, 0U), "SHCreateWorkerWindowW[bad_parent]");

    std::vector<std::uint8_t> invCmap(32768U, 0U);
    ExpectHrOk(SHLW::InvokeSHGetInverseCMAP(invCmap.data(), static_cast<std::uint32_t>(invCmap.size())), "SHGetInverseCMAP[32KB]");
    ExpectHrErr(SHLW::InvokeSHGetInverseCMAP(nullptr, 0U), "SHGetInverseCMAP[null]");

    std::array<wchar_t, 128U> indBuf{};
    ExpectHrOk(SHLW::InvokeSHLoadIndirectString(L"plain_text_value", indBuf.data(), static_cast<std::uint32_t>(indBuf.size()), nullptr), "SHLoadIndirectString[plain]");
    ExpectHrErr(SHLW::InvokeSHLoadIndirectString(L"@__cbnt_missing_99999.dll,-1", indBuf.data(), static_cast<std::uint32_t>(indBuf.size()), nullptr), "SHLoadIndirectString[missing_res]");

    ExpectValEq(SHLW::InvokeWhichPlatform(), 2ULL /* PLATFORM_INTEGRATED */, "WhichPlatform[integrated]");
    ExpectBoolFalse(SHLW::InvokeSHIsLowMemoryMachine(0U), "SHIsLowMemoryMachine[0]");

    // Live DllGetVersion + safe negative boundaries for DllGetClassObject, ConnectToConnectionPoint, DelayLoadFailureHook,
    // IUnknown_Exec/QueryStatus/SetSite, MLLoadLibraryA/W, SHAutoComplete, SHGetViewStatePropertyBag, SHMessageBoxCheckA/W (non-modal invalid flags!),
    // SHPinDllOfCLSID, SHPropertyBag_WriteBSTR, SHRegisterValidateTemplate, SHRunIndirectRegClientCommand, SHSendMessageBroadcastA/W (WM_NULL!), SHSkipJunction
    DLLVERSIONINFO shlwDvi{};
    shlwDvi.cbSize = static_cast<DWORD>(sizeof(shlwDvi));
    ExpectHrOk(SHLW::InvokeDllGetVersion(std::bit_cast<std::uint32_t*>(&shlwDvi)), "ShlwApi::DllGetVersion[live]");
    EXPECT_GE(shlwDvi.dwMajorVersion, 6U);

    void* clsOut = nullptr;
    ExpectHrErr(SHLW::InvokeDllGetClassObject(&kShlwBogusIid, &kShlwBogusIid, &clsOut), "ShlwApi::DllGetClassObject[bogus]");
    ExpectHrErr(SHLW::InvokeConnectToConnectionPoint(nullptr, &kShlwBogusIid, FALSE, nullptr, nullptr, nullptr), "ConnectToConnectionPoint[null]");
    ExpectPtrNull(SHLW::InvokeDelayLoadFailureHook(0U, nullptr), "DelayLoadFailureHook[f0]");
    ExpectPtrNull(SHLW::InvokeDelayLoadFailureHook(1U, nullptr), "DelayLoadFailureHook[f1]");
    ExpectHrErr(SHLW::InvokeIUnknown_Exec(nullptr, 0U, 0U, 0U, 0U, 0U), "IUnknown_Exec[f0]");
    ExpectHrErr(SHLW::InvokeIUnknown_Exec(nullptr, 0U, 1U, 1U, 0U, 0U), "IUnknown_Exec[f1]");
    ExpectHrErr(SHLW::InvokeIUnknown_QueryStatus(nullptr, 0U, 0U, 0U, 0U), "IUnknown_QueryStatus[f0]");
    ExpectHrErr(SHLW::InvokeIUnknown_QueryStatus(nullptr, 0U, 1U, 0U, 0U), "IUnknown_QueryStatus[f1]");
    ExpectHrErr(SHLW::InvokeIUnknown_SetSite(nullptr, nullptr), "IUnknown_SetSite[null]");

    ExpectPtrNull(SHLW::InvokeMLLoadLibraryA(nullptr, nullptr, 0U), "MLLoadLibraryA[f0]");
    ExpectPtrNull(SHLW::InvokeMLLoadLibraryA(nullptr, nullptr, 1U), "MLLoadLibraryA[f1]");
    ExpectPtrNull(SHLW::InvokeMLLoadLibraryW(nullptr, nullptr, 0U), "MLLoadLibraryW[f0]");
    ExpectPtrNull(SHLW::InvokeMLLoadLibraryW(nullptr, nullptr, 1U), "MLLoadLibraryW[f1]");

    ExpectHrErr(SHLW::InvokeSHAutoComplete(nullptr, 0U), "SHAutoComplete[f0]");
    ExpectHrErr(SHLW::InvokeSHAutoComplete(nullptr, SHACF_FILESYSTEM), "SHAutoComplete[f1]");

    std::uint16_t emptyPidl = 0U;
    ExpectHrErr(SHLW::InvokeSHGetViewStatePropertyBag(&emptyPidl, L"", 0U, &kShlwBogusIid, &clsOut), "SHGetViewStatePropertyBag[bogus1]");
    ExpectHrErr(SHLW::InvokeSHGetViewStatePropertyBag(&emptyPidl, L"cbnt_bag", SHGVSPB_PERUSER, &kShlwBogusIid, &clsOut), "SHGetViewStatePropertyBag[bogus2]");

    // SHMessageBoxCheckA/W with invalid flags (0xFFFFFFFFU) fail immediately without displaying UI
    ExpectValEq(SHLW::InvokeSHMessageBoxCheckA(nullptr, nullptr, nullptr, 0xFFFFFFFFU, -1, nullptr), 0ULL, "SHMessageBoxCheckA[invalid_flags]");
    ExpectValEq(SHLW::InvokeSHMessageBoxCheckW(nullptr, nullptr, nullptr, 0xFFFFFFFFU, -1, nullptr), 0ULL, "SHMessageBoxCheckW[invalid_flags]");

    GUID bogusClsidMut = kShlwBogusIid;
    ExpectPtrNull(SHLW::InvokeSHPinDllOfCLSID(&bogusClsidMut), "SHPinDllOfCLSID[bogus1]");
    GUID zeroClsid{};
    ExpectPtrNull(SHLW::InvokeSHPinDllOfCLSID(&zeroClsid), "SHPinDllOfCLSID[zero]");

    ExpectHrErr(SHLW::InvokeSHPropertyBag_WriteBSTR(nullptr, L"prop", nullptr), "SHPropertyBag_WriteBSTR[null1]");
    ExpectHrErr(SHLW::InvokeSHPropertyBag_WriteBSTR(nullptr, nullptr, nullptr), "SHPropertyBag_WriteBSTR[null2]");

    ExpectValEq(SHLW::InvokeSHRegisterValidateTemplate(nullptr, 0U), 1ULL, "SHRegisterValidateTemplate[f0]");
    ExpectValEq(SHLW::InvokeSHRegisterValidateTemplate(nullptr, 1U), 1ULL, "SHRegisterValidateTemplate[f1]");
    ExpectHrErr(SHLW::InvokeSHRunIndirectRegClientCommand(win.Get(), 0U), "SHRunIndirectRegClientCommand[null]");

    ExpectValEq(SHLW::InvokeSHSendMessageBroadcastA(WM_NULL, 0U, 0), 1ULL, "SHSendMessageBroadcastA[wm_null]");
    ExpectValEq(SHLW::InvokeSHSendMessageBroadcastW(WM_NULL, 0U, 0), 1ULL, "SHSendMessageBroadcastW[wm_null]");

    ExpectBoolFalse(SHLW::InvokeSHSkipJunction(nullptr, &kShlwBogusIid), "SHSkipJunction[bogus]");
    ExpectBoolFalse(SHLW::InvokeSHSkipJunction(nullptr, nullptr), "SHSkipJunction[null]");
}
