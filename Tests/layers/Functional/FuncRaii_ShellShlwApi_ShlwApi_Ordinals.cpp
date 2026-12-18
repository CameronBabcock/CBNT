/// @file FuncRaii_ShellShlwApi_ShlwApi_Ordinals.cpp
/// @brief Strongly-typed C++23 RAII functional tests for all 122 cross-architecture (x64 + Win32)
///        shlwapi.dll ordinal-only exports: live file/dir/INI/path/string/GDI/USER/COM/SHMapHandle
///        round-trips and safe non-modal boundary contracts (explicitly preserving pointer returns
///        for Ordinal_38 CharLowerW and Ordinal_43 CharUpperW).

#include <gtest/gtest.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <objbase.h>
#include <oleauto.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <commdlg.h>
#include <ddeml.h>
#include <mmsystem.h>
#include <propkey.h>

#include "Layers/ShlwApiExports.h"
#include "Layers/Shell32Exports.h"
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
namespace SH32 = CbNt::Layers::Shell32;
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

constexpr GUID kShlwOrdIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

class ScopedOrdBothSta final
{
public:
    ScopedOrdBothSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_shouldUninit = (hr == S_OK || hr == S_FALSE);
        m_ok = (m_shouldUninit || hr == RPC_E_CHANGED_MODE);
    }
    ScopedOrdBothSta(const ScopedOrdBothSta&) = delete;
    ScopedOrdBothSta& operator=(const ScopedOrdBothSta&) = delete;
    ~ScopedOrdBothSta() noexcept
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

class ScopedGdiFont final
{
public:
    explicit ScopedGdiFont(HFONT f = nullptr) noexcept : m_font(f) {}
    ScopedGdiFont(const ScopedGdiFont&) = delete;
    ScopedGdiFont& operator=(const ScopedGdiFont&) = delete;
    ~ScopedGdiFont() noexcept
    {
        if (m_font != nullptr)
        {
            static_cast<void>(::DeleteObject(m_font));
        }
    }
    [[nodiscard]] HFONT Get() const noexcept { return m_font; }

private:
    HFONT m_font{ nullptr };
};

class ScopedGdiDc final
{
public:
    explicit ScopedGdiDc(HDC dc = nullptr) noexcept : m_dc(dc) {}
    ScopedGdiDc(const ScopedGdiDc&) = delete;
    ScopedGdiDc& operator=(const ScopedGdiDc&) = delete;
    ~ScopedGdiDc() noexcept
    {
        if (m_dc != nullptr)
        {
            static_cast<void>(::DeleteDC(m_dc));
        }
    }
    [[nodiscard]] HDC Get() const noexcept { return m_dc; }

private:
    HDC m_dc{ nullptr };
};

class ScopedAccel final
{
public:
    explicit ScopedAccel(HACCEL a = nullptr) noexcept : m_acc(a) {}
    ScopedAccel(const ScopedAccel&) = delete;
    ScopedAccel& operator=(const ScopedAccel&) = delete;
    ~ScopedAccel() noexcept
    {
        if (m_acc != nullptr)
        {
            static_cast<void>(::DestroyAcceleratorTable(m_acc));
        }
    }
    [[nodiscard]] HACCEL Get() const noexcept { return m_acc; }

private:
    HACCEL m_acc{ nullptr };
};

class ScopedModuleHandle final
{
public:
    explicit ScopedModuleHandle(HMODULE m = nullptr) noexcept : m_mod(m) {}
    ScopedModuleHandle(const ScopedModuleHandle&) = delete;
    ScopedModuleHandle& operator=(const ScopedModuleHandle&) = delete;
    ~ScopedModuleHandle() noexcept
    {
        if (m_mod != nullptr)
        {
            static_cast<void>(::FreeLibrary(m_mod));
        }
    }
    [[nodiscard]] HMODULE Get() const noexcept { return m_mod; }

private:
    HMODULE m_mod{ nullptr };
};

class ScopedWorkerWndA final
{
public:
    explicit ScopedWorkerWndA(HWND h = nullptr) noexcept : m_hwnd(h) {}
    ScopedWorkerWndA(const ScopedWorkerWndA&) = delete;
    ScopedWorkerWndA& operator=(const ScopedWorkerWndA&) = delete;
    ~ScopedWorkerWndA() noexcept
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

// --- ShlwApi X64 Ordinal Helpers ---

#if defined(_M_X64)

constexpr GUID kX64BogusIid{ 0x81C2D3E4U, 0x3344U, 0x4566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x11U } };
constexpr GUID kX64IidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kX64IidIPropertyBag{ 0x55272A00U, 0x42CBU, 0x11CEU, { 0x81U, 0x35U, 0x00U, 0xAAU, 0x00U, 0x4BU, 0xB8U, 0x51U } };

class ScopedX64Sta final
{
public:
    ScopedX64Sta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_shouldUninit = (hr == S_OK || hr == S_FALSE);
        m_ok = (m_shouldUninit || hr == RPC_E_CHANGED_MODE);
    }
    ScopedX64Sta(const ScopedX64Sta&) = delete;
    ScopedX64Sta& operator=(const ScopedX64Sta&) = delete;
    ~ScopedX64Sta() noexcept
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

class ScopedX64ComPtr final
{
public:
    explicit ScopedX64ComPtr(void* p = nullptr) noexcept : m_ptr(p) {}
    ScopedX64ComPtr(const ScopedX64ComPtr&) = delete;
    ScopedX64ComPtr& operator=(const ScopedX64ComPtr&) = delete;
    ~ScopedX64ComPtr() noexcept { Reset(); }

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

class ScopedX64RegKey final
{
public:
    explicit ScopedX64RegKey(HKEY k = nullptr) noexcept : m_key(k) {}
    ScopedX64RegKey(const ScopedX64RegKey&) = delete;
    ScopedX64RegKey& operator=(const ScopedX64RegKey&) = delete;
    ~ScopedX64RegKey() noexcept { Reset(); }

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

class ScopedX64MemDc final
{
public:
    ScopedX64MemDc() noexcept : m_dc(::CreateCompatibleDC(nullptr)) {}
    ScopedX64MemDc(const ScopedX64MemDc&) = delete;
    ScopedX64MemDc& operator=(const ScopedX64MemDc&) = delete;
    ~ScopedX64MemDc() noexcept
    {
        if (m_dc != nullptr)
        {
            static_cast<void>(::DeleteDC(m_dc));
        }
    }
    [[nodiscard]] HDC Get() const noexcept { return m_dc; }

private:
    HDC m_dc{ nullptr };
};

class ScopedX64Icon final
{
public:
    explicit ScopedX64Icon(HICON h = nullptr) noexcept : m_icon(h) {}
    ScopedX64Icon(const ScopedX64Icon&) = delete;
    ScopedX64Icon& operator=(const ScopedX64Icon&) = delete;
    ~ScopedX64Icon() noexcept
    {
        if (m_icon != nullptr && m_icon != std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U)))
        {
            static_cast<void>(::DestroyIcon(m_icon));
        }
    }
    [[nodiscard]] HICON Get() const noexcept { return m_icon; }

private:
    HICON m_icon{ nullptr };
};

class ScopedX64Accel final
{
public:
    explicit ScopedX64Accel(HACCEL a = nullptr) noexcept : m_acc(a) {}
    ScopedX64Accel(const ScopedX64Accel&) = delete;
    ScopedX64Accel& operator=(const ScopedX64Accel&) = delete;
    ~ScopedX64Accel() noexcept
    {
        if (m_acc != nullptr)
        {
            static_cast<void>(::DestroyAcceleratorTable(m_acc));
        }
    }
    [[nodiscard]] HACCEL Get() const noexcept { return m_acc; }

private:
    HACCEL m_acc{ nullptr };
};

#endif

} // namespace

TEST(Func_Raii_ShellShlwApi, ShlwApiBothArchFileDirIniPathAndStringOrdinalsRaii)
{
    ScopedOrdBothSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"shlw_ord_fs");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring dirW = tempDir.Path();
    std::string dirA;
    for (const wchar_t ch : dirW)
    {
        dirA.push_back(static_cast<char>(ch & 0x7FU));
    }

    // Ordinal_5 (PathFindOnPathExA), Ordinal_6 (PathFindOnPathExW), Ordinal_170 (PathSkipLeadingSlashesA)
    std::array<char, MAX_PATH> findPathA{};
    CopyAnsiZ(findPathA.data(), findPathA.size(), "kernel32.dll");
    ExpectBoolTrue(SHLW::InvokeOrdinal_5(findPathA.data(), nullptr, 0U), "Ordinal_5[PathFindOnPathExA_kernel32]");
    std::array<wchar_t, MAX_PATH> findPathW{};
    CopyWideZ(findPathW.data(), findPathW.size(), L"kernel32.dll");
    ExpectBoolTrue(SHLW::InvokeOrdinal_6(findPathW.data(), nullptr, 0U), "Ordinal_6[PathFindOnPathExW_kernel32]");

    std::array<std::uint8_t, 16U> slashStr{ '\\', '\\', 'a', 'b', 0U };
    const auto rSkip = SHLW::InvokeOrdinal_170(slashStr.data());
    ExpectPtrNonNull(rSkip, "Ordinal_170[PathSkipLeadingSlashesA_live]");
    ExpectPtrNull(SHLW::InvokeOrdinal_170(nullptr), "Ordinal_170[null]");

    // Ordinal_38 (CharLowerW - returns POINTER, NOT bool!), Ordinal_43 (CharUpperW - returns POINTER, NOT bool!),
    // Ordinal_40 (CharNextW), Ordinal_41 (CharPrevW), Ordinal_452 (CharUpperNoDBCSW), Ordinal_454 (CharLowerNoDBCSW)
    std::array<wchar_t, 16U> caseBuf{ L'A', L'b', L'C', L'\0' };
    const auto rLow38 = SHLW::InvokeOrdinal_38(caseBuf.data());
    ASSERT_TRUE(rLow38.has_value() && *rLow38 == caseBuf.data());
    EXPECT_EQ(std::wcscmp(caseBuf.data(), L"abc"), 0);
    ExpectPtrNull(SHLW::InvokeOrdinal_38(nullptr), "Ordinal_38[CharLowerW_null]");

    const auto rUp43 = SHLW::InvokeOrdinal_43(caseBuf.data());
    ASSERT_TRUE(rUp43.has_value() && *rUp43 == caseBuf.data());
    EXPECT_EQ(std::wcscmp(caseBuf.data(), L"ABC"), 0);
    ExpectPtrNull(SHLW::InvokeOrdinal_43(nullptr), "Ordinal_43[CharUpperW_null]");

    const wchar_t* walkStr = L"XYZ";
    const auto rNext40 = SHLW::InvokeOrdinal_40(walkStr);
    ASSERT_TRUE(rNext40.has_value() && *rNext40 == walkStr + 1);
    const auto rPrev41 = SHLW::InvokeOrdinal_41(walkStr, walkStr + 1);
    ASSERT_TRUE(rPrev41.has_value() && *rPrev41 == walkStr);

    ExpectValEq(SHLW::InvokeOrdinal_452(nullptr), 0ULL, "Ordinal_452[CharUpperNoDBCSW_null]");
    ExpectValEq(SHLW::InvokeOrdinal_454(nullptr), 0ULL, "Ordinal_454[CharLowerNoDBCSW_null]");

    // Ordinal_399 (StrCpyNXA), Ordinal_400 (StrCpyNXW), Ordinal_150 (wvsprintfW), Ordinal_115 (OutputDebugStringW)
    std::array<std::uint8_t, 32U> nxDstA{};
    const auto rNxA = SHLW::InvokeOrdinal_399(nxDstA.data(), std::bit_cast<std::uintptr_t>(static_cast<const char*>("hi")), static_cast<std::int32_t>(nxDstA.size()));
    ExpectPtrNonNull(rNxA, "Ordinal_399[StrCpyNXA_live]");
    ExpectPtrNull(SHLW::InvokeOrdinal_399(nullptr, 0U, 0), "Ordinal_399[null]");

    std::array<wchar_t, 32U> nxDstW{};
    const auto rNxW = SHLW::InvokeOrdinal_400(nxDstW.data(), L"hi", static_cast<std::int32_t>(nxDstW.size()));
    ExpectPtrNonNull(rNxW, "Ordinal_400[StrCpyNXW_live]");
    ExpectPtrNull(SHLW::InvokeOrdinal_400(nullptr, L"hi", 0), "Ordinal_400[zero]");

    std::array<wchar_t, 64U> fmtOutW{};
    ExpectValEq(SHLW::InvokeOrdinal_150(fmtOutW.data(), L"plain150", nullptr), 8ULL, "Ordinal_150[wvsprintfW_plain]");
    ExpectVoidOk(SHLW::InvokeOrdinal_115(L""), "Ordinal_115[OutputDebugStringW_empty]");

    // Live file/dir/find/attributes/short/long/search/temp/INI operations strictly inside ScopedTempDir
    const std::wstring subDir = dirW + L"\\ord50_sub";
    ExpectBoolTrue(SHLW::InvokeOrdinal_50(subDir.c_str(), nullptr), "Ordinal_50[CreateDirectoryW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_75(subDir.c_str()), static_cast<std::uint64_t>(INVALID_FILE_ATTRIBUTES), "Ordinal_75[GetFileAttributesW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_75(L""), static_cast<std::uint64_t>(INVALID_FILE_ATTRIBUTES), "Ordinal_75[empty]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_360(subDir.c_str()), "Ordinal_360[RemoveDirectoryW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_360(L""), "Ordinal_360[empty]");

    const std::wstring fSrc = dirW + L"\\ord52_src.txt";
    const std::wstring fCopy = dirW + L"\\ord112_copy.txt";
    const std::wstring fMove = dirW + L"\\ord113_move.txt";
    {
        const auto hFileRes = SHLW::InvokeOrdinal_52(fSrc.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        ASSERT_TRUE(hFileRes.has_value() && *hFileRes != INVALID_HANDLE_VALUE);
        Fix::ScopedWinHandle hFile(*hFileRes);
        const char msg[] = "ord52";
        DWORD written = 0U;
        ASSERT_NE(::WriteFile(hFile.Get(), msg, static_cast<DWORD>(sizeof(msg) - 1U), &written, nullptr), FALSE);
    }
    ExpectValEq(SHLW::InvokeOrdinal_52(L"", 0U, 0U, nullptr, OPEN_EXISTING, 0U, nullptr), static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(INVALID_HANDLE_VALUE)), "Ordinal_52[CreateFileW_empty]");

    WIN32_FIND_DATAW ffd{};
    const auto hFindRes = SHLW::InvokeOrdinal_65(fSrc.c_str(), &ffd);
    ASSERT_TRUE(hFindRes.has_value() && *hFindRes != INVALID_HANDLE_VALUE);
    ASSERT_NE(::FindClose(*hFindRes), FALSE);
    ExpectValEq(SHLW::InvokeOrdinal_65(L"", &ffd), static_cast<std::uint64_t>(std::bit_cast<std::uintptr_t>(INVALID_HANDLE_VALUE)), "Ordinal_65[FindFirstFileW_empty]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_112(fSrc.c_str(), fCopy.c_str(), FALSE), "Ordinal_112[CopyFileW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_112(L"", L"", FALSE), "Ordinal_112[empty]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_113(fCopy.c_str(), fMove.c_str()), "Ordinal_113[MoveFileW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_113(L"", L""), "Ordinal_113[empty]");

    // Ordinal_82 (SearchPathW), Ordinal_89 (GetTempFileNameW), Ordinal_361 (GetShortPathNameW), Ordinal_457/458 (GetLongPathNameW/A)
    std::array<wchar_t, MAX_PATH> spBuf{};
    ExpectValNe(SHLW::InvokeOrdinal_82(nullptr, L"kernel32", L".dll", static_cast<std::uint32_t>(spBuf.size()), spBuf.data(), nullptr), 0ULL, "Ordinal_82[SearchPathW_kernel32]");
    ExpectValEq(SHLW::InvokeOrdinal_82(nullptr, L"__cbnt_no_such__", L".dll", 0U, nullptr, nullptr), 0ULL, "Ordinal_82[missing]");

    std::array<wchar_t, MAX_PATH> tmpOut{};
    ExpectValEq(SHLW::InvokeOrdinal_89(dirW.c_str(), L"shw", 42U, tmpOut.data()), 42ULL, "Ordinal_89[GetTempFileNameW_noncreating]");
    ExpectValEq(SHLW::InvokeOrdinal_89(L"Z:\\__cbnt_no_such_dir__", L"shw", 0U, tmpOut.data()), 0ULL, "Ordinal_89[missing_dir]");

    std::array<wchar_t, MAX_PATH> shortBufW{};
    ExpectValNe(SHLW::InvokeOrdinal_361(dirW.c_str(), shortBufW.data(), static_cast<std::uint32_t>(shortBufW.size())), 0ULL, "Ordinal_361[GetShortPathNameW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_361(nullptr, nullptr, 0U), 0ULL, "Ordinal_361[null]");

    std::array<wchar_t, MAX_PATH> longBufW{};
    ExpectValNe(SHLW::InvokeOrdinal_457(dirW.c_str(), longBufW.data(), static_cast<std::uint32_t>(longBufW.size())), 0ULL, "Ordinal_457[GetLongPathNameW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_457(nullptr, nullptr, 0U), 0ULL, "Ordinal_457[null]");

    std::array<char, MAX_PATH> longBufA{};
    ExpectValNe(SHLW::InvokeOrdinal_458(dirA.c_str(), longBufA.data(), static_cast<std::uint32_t>(longBufA.size())), 0ULL, "Ordinal_458[GetLongPathNameA_live]");
    ExpectValEq(SHLW::InvokeOrdinal_458(nullptr, nullptr, 0U), 0ULL, "Ordinal_458[null]");

    // Live INI round-trip strictly on temp INI file inside ScopedTempDir: Ordinal_298, 312, 85, 367, 295
    const std::wstring iniPath = dirW + L"\\ord_test.ini";
    ExpectBoolTrue(SHLW::InvokeOrdinal_298(L"Sec1", L"Key1", L"123", iniPath.c_str()), "Ordinal_298[WritePrivateProfileStringW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_298(L"", L"", L"", L""), "Ordinal_298[empty]");

    std::array<wchar_t, 64U> iniRead{};
    ExpectValEq(SHLW::InvokeOrdinal_312(L"Sec1", L"Key1", L"def", iniRead.data(), static_cast<std::uint32_t>(iniRead.size()), iniPath.c_str()), 3ULL, "Ordinal_312[GetPrivateProfileStringW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_312(L"Sec1", L"Key1", L"def", nullptr, 0U, iniPath.c_str()), 0ULL, "Ordinal_312[zero]");

    ExpectValEq(SHLW::InvokeOrdinal_85(L"Sec1", L"Key1", 0, iniPath.c_str()), 123ULL, "Ordinal_85[GetPrivateProfileIntW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_85(L"Sec1", L"NoKey", 77, iniPath.c_str()), 77ULL, "Ordinal_85[default]");

    std::uint32_t iniBlob = 0x11223344U;
    ExpectBoolTrue(SHLW::InvokeOrdinal_367(L"Sec1", L"Bin1", &iniBlob, static_cast<std::uint32_t>(sizeof(iniBlob)), iniPath.c_str()), "Ordinal_367[WritePrivateProfileStructW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_367(L"", L"", nullptr, 0U, L""), "Ordinal_367[empty]");

    ExpectValEq(SHLW::InvokeOrdinal_295(nullptr, nullptr, L"sample", nullptr), 1ULL, "Ordinal_295[SHSetIniStringW_noop]");

    // Ordinal_11 (SHMapHandle), Ordinal_105 (LoadLibraryExW), Ordinal_309 (LoadLibraryW), Ordinal_307 (CreateSemaphoreW),
    // Ordinal_194 (SHSetWindowBits/Wait? Forwarded to SHCORE), Ordinal_137 (SetCurrentDirectoryW negative), Ordinal_369 (CreateProcessW negative)
    Fix::ScopedSyncEvent ev(true, false);
    ASSERT_TRUE(ev.Valid());
    const DWORD pid = ::GetCurrentProcessId();
    const auto mappedRes = SHLW::InvokeOrdinal_11(ev.Get(), pid, pid, 0U, DUPLICATE_SAME_ACCESS);
    ExpectPtrNonNull(mappedRes, "Ordinal_11[SHMapHandle_self_dup]");
    Fix::ScopedWinHandle mappedHold(mappedRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_11(INVALID_HANDLE_VALUE, 0U, 0U, 0U, 0U), "Ordinal_11[invalid]");

    const auto mod105 = SHLW::InvokeOrdinal_105(L"kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    ExpectPtrNonNull(mod105, "Ordinal_105[LoadLibraryExW_kernel32]");
    ScopedModuleHandle hold105(mod105.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_105(L"__cbnt_no_mod_105__.dll", nullptr, 0U), "Ordinal_105[missing]");

    const auto mod309 = SHLW::InvokeOrdinal_309(L"kernel32.dll");
    ExpectPtrNonNull(mod309, "Ordinal_309[LoadLibraryW_kernel32]");
    ScopedModuleHandle hold309(mod309.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_309(L"__cbnt_no_mod_309__.dll"), "Ordinal_309[missing]");

    const auto sem307 = SHLW::InvokeOrdinal_307(nullptr, 1, 2, nullptr);
    ExpectPtrNonNull(sem307, "Ordinal_307[CreateSemaphoreW_live]");
    Fix::ScopedWinHandle hold307(sem307.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_307(nullptr, 0, 0, nullptr), "Ordinal_307[max0]");

    ExpectValEq(SHLW::InvokeOrdinal_194(INVALID_HANDLE_VALUE, 0U), 0xFFFFFFFFULL, "Ordinal_194[invalid0]");
    ExpectValEq(SHLW::InvokeOrdinal_194(INVALID_HANDLE_VALUE, 1U), 0xFFFFFFFFULL, "Ordinal_194[invalid1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_137(nullptr), "Ordinal_137[SetCurrentDirectoryW_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_369(nullptr, nullptr, nullptr, nullptr, FALSE, 0U, nullptr, nullptr, nullptr, nullptr), "Ordinal_369[CreateProcessW_null]");

    // Ordinal_313 (SHGetFileInfoW), Ordinal_334 (SHGetPathFromIDListW), Ordinal_380 (Shell_GetCachedImageIndexA), Ordinal_394 (SHChangeNotify), Ordinal_419 (SHFlushSFCache)
    SHFILEINFOW sfiW{};
    ExpectValNe(SHLW::InvokeOrdinal_313(L"C:\\Windows\\System32\\kernel32.dll", 0U, &sfiW, static_cast<std::uint32_t>(sizeof(sfiW)), SHGFI_DISPLAYNAME), 0ULL, "Ordinal_313[SHGetFileInfoW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_313(L"C:\\__cbnt_no_such__", 0U, nullptr, 0U, 0U), 0ULL, "Ordinal_313[zero]");

    const auto rPidl = SH32::InvokeILCreateFromPath(dirW.c_str());
    ExpectPtrNonNull(rPidl, "ILCreateFromPath[ord334_fixture]");
    if (rPidl.has_value() && *rPidl != nullptr)
    {
        std::array<wchar_t, MAX_PATH> pidlPath{};
        ExpectBoolTrue(SHLW::InvokeOrdinal_334(*rPidl, pidlPath.data()), "Ordinal_334[SHGetPathFromIDListW_live]");
        ::CoTaskMemFree(*rPidl);
    }
    ExpectValEq(SHLW::InvokeOrdinal_380("", 0, 0U), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "Ordinal_380[empty]");
    ExpectVoidOk(SHLW::InvokeOrdinal_394(0, SHCNF_IDLIST, nullptr, nullptr), "Ordinal_394[SHChangeNotify_noop]");
    ExpectVoidOk(SHLW::InvokeOrdinal_419(), "Ordinal_419[SHFlushSFCache]");
}

TEST(Func_Raii_ShellShlwApi, ShlwApiBothArchUserGdiComZoneAndPropertyBagOrdinalsRaii)
{
    ScopedOrdBothSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    const HWND invalidHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x1234U));

    // USER32/GDI32 forwarders (all leak-free & non-modal):
    // 37, 47, 48, 49, 53, 54, 79, 116, 117, 118, 131, 132, 133, 135, 136, 142, 144, 145, 149, 183, 237, 240, 257, 289, 291, 292,
    // 314, 332, 335, 336, 340, 371, 384, 389, 393, 395, 397, 401, 402, 403, 427, 428, 434
    ExpectValEq(SHLW::InvokeOrdinal_37(std::bit_cast<void*>(&::DefWindowProcW), win.Get(), WM_NULL, 0U, 0), 0ULL, "Ordinal_37[CallWindowProcW_wm_null]");

    ACCEL acc{ FVIRTKEY, 'A', 1U };
    const auto hAccRes = SHLW::InvokeOrdinal_47(&acc, 1);
    ExpectPtrNonNull(hAccRes, "Ordinal_47[CreateAcceleratorTableW_live]");
    ScopedAccel holdAcc(hAccRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_47(&acc, 0), "Ordinal_47[zero]");

    const auto hDcRes = SHLW::InvokeOrdinal_48(L"DISPLAY", nullptr, nullptr, nullptr);
    ExpectPtrNonNull(hDcRes, "Ordinal_48[CreateDCW_display]");
    ScopedGdiDc holdDc(hDcRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_48(L"__cbnt_no_drv__", nullptr, nullptr, nullptr), "Ordinal_48[missing]");

    ExpectPtrNull(SHLW::InvokeOrdinal_49(::GetModuleHandleW(nullptr), L"__cbnt_no_dlg__", win.Get(), nullptr, 0), "Ordinal_49[CreateDialogParamW_missing]");

    LOGFONTW lf{};
    lf.lfHeight = -12;
    CopyWideZ(lf.lfFaceName, LF_FACESIZE, L"Segoe UI");
    const auto hFontRes = SHLW::InvokeOrdinal_53(&lf);
    ExpectPtrNonNull(hFontRes, "Ordinal_53[CreateFontIndirectW_live]");
    ScopedGdiFont holdFont(hFontRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_53(nullptr), "Ordinal_53[null]");

    const auto hIcRes = SHLW::InvokeOrdinal_54(L"DISPLAY", nullptr, nullptr, nullptr);
    ExpectPtrNonNull(hIcRes, "Ordinal_54[CreateICW_display]");
    ScopedGdiDc holdIc(hIcRes.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_54(L"__cbnt_no_drv__", nullptr, nullptr, nullptr), "Ordinal_54[missing]");

    MSG msg{};
    // Ordinal_79 (GetMessageW): MUST pass invalid HWND so it returns -1 immediately without blocking!
    ExpectValEq(SHLW::InvokeOrdinal_79(&msg, invalidHwnd, 0U, 0U), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "Ordinal_79[GetMessageW_invalid_hwnd]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_117(win.Get(), WM_USER + 7U, 0U, 0), "Ordinal_117[PostMessageW_live]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_116(&msg, win.Get(), WM_USER + 7U, WM_USER + 7U, PM_REMOVE), "Ordinal_116[PeekMessageW_remove]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_118(0U, WM_NULL, 0U, 0), "Ordinal_118[PostThreadMessageW_tid0]");

    WNDCLASSW badWc{};
    ExpectValEq(SHLW::InvokeOrdinal_131(&badWc), 0ULL, "Ordinal_131[RegisterClassW_zero]");
    ExpectValEq(SHLW::InvokeOrdinal_314(&badWc), 0ULL, "Ordinal_314[RegisterClassExW_zero]");
    ExpectValEq(SHLW::InvokeOrdinal_183(&badWc), 0ULL, "Ordinal_183[SHRegisterClassA_zero]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_237(&badWc), "Ordinal_237[SHRegisterClassW_zero]");

    const auto rClip = SHLW::InvokeOrdinal_132(L"CBNT_Raii_ShlwApi_ClipFmt");
    EXPECT_TRUE(rClip.has_value() && *rClip >= 0xC000U);
    const auto rMsg = SHLW::InvokeOrdinal_133(L"CBNT_Raii_ShlwApi_RegMsg");
    EXPECT_TRUE(rMsg.has_value() && *rMsg >= 0xC000U);

    ExpectValEq(SHLW::InvokeOrdinal_135(win.Get(), 999, WM_NULL, 0U, 0), 0ULL, "Ordinal_135[SendDlgItemMessageW_none]");
    ExpectValEq(SHLW::InvokeOrdinal_136(win.Get(), WM_NULL, 0U, 0), 0ULL, "Ordinal_136[SendMessageW_wm_null]");
    std::uintptr_t smtoRes = 0U;
    ExpectValNe(SHLW::InvokeOrdinal_434(win.Get(), WM_NULL, 0U, 0, SMTO_ABORTIFHUNG, 100U, &smtoRes), 0ULL, "Ordinal_434[SendMessageTimeoutW_wm_null]");
    ExpectValEq(SHLW::InvokeOrdinal_240(win.Get(), WM_NULL, 0U, 0), 0ULL, "Ordinal_240[SHDefWindowProc_wm_null]");

    ExpectPtrNull(SHLW::InvokeOrdinal_142(WH_CBT, nullptr, nullptr, 0U), "Ordinal_142[SetWindowsHookExW_null]");
    ExpectValEq(SHLW::InvokeOrdinal_144(nullptr, nullptr), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "Ordinal_144[StartDocW_null]");

    BOOL spiBeep = FALSE;
    ExpectBoolTrue(SHLW::InvokeOrdinal_145(SPI_GETBEEP, 0U, &spiBeep, 0U), "Ordinal_145[SystemParametersInfoW_getbeep]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_149(win.Get(), L"__cbnt_no_help__.hlp", 0U, 0U), "Ordinal_149[WinHelpW_bad]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_395(win.Get(), "__cbnt_no_help__.hlp", 0U, 0U), "Ordinal_395[WinHelpA_bad]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_397(win.Get(), L"__cbnt_no_help__.hlp", 0U, 0U), "Ordinal_397[WinHelpW2_bad]");

    const auto w257 = SHLW::InvokeOrdinal_257(0, HWND_MESSAGE, 0, 0U, nullptr, 0);
    ExpectPtrNonNull(w257, "Ordinal_257[SHCreateWorkerWindowA_live]");
    ScopedWorkerWndA holdW257(w257.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_257(0, invalidHwnd, 1, 1U, nullptr, 0), "Ordinal_257[bad_parent]");

    ExpectBoolFalse(SHLW::InvokeOrdinal_289(L"__cbnt_no_sound__.wav", ::GetModuleHandleW(nullptr), SND_NODEFAULT | SND_FILENAME), "Ordinal_289[PlaySoundW_missing]");
    ExpectValEq(SHLW::InvokeOrdinal_291(win.Get(), ::GetModuleHandleW(nullptr), "__cbnt_no_dlg__", 0U, 0U, 0, "cbnt_val"), 0xFFFFFFFFULL, "Ordinal_291[SHMessageBoxCheckExA_no_res]");
    ExpectValEq(SHLW::InvokeOrdinal_292(win.Get(), ::GetModuleHandleW(nullptr), L"__cbnt_no_dlg__", 0U, 0U, 0, L"cbnt_val"), 0xFFFFFFFFULL, "Ordinal_292[SHMessageBoxCheckExW_no_res]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_332(&msg, 0), "Ordinal_332[CallMsgFilterW_none]");

    SHELLEXECUTEINFOW sei{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_335(&sei), "Ordinal_335[ShellExecuteExW_zero]");
    ExpectValEq(SHLW::InvokeOrdinal_336(nullptr), static_cast<std::uint64_t>(ERROR_INVALID_PARAMETER), "Ordinal_336[SHFileOperationW_null]");
    ExpectValEq(SHLW::InvokeOrdinal_340(invalidHwnd, L"", L"", 0xFFFFFFFFU), 0ULL, "Ordinal_340[MessageBoxW_invalid_hwnd]");

    std::uint32_t ddeInst = 0U;
    ExpectValEq(SHLW::InvokeOrdinal_371(&ddeInst, nullptr, 1U, 1U), 0x4006ULL, "Ordinal_371[DdeInitializeW_bad_res]");
    ExpectValEq(SHLW::InvokeOrdinal_384(invalidHwnd), 0ULL, "Ordinal_384[SHRestrictedMessageBox_invalid_hwnd]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_389(nullptr), "Ordinal_389[GetSaveFileNameW_null]");
    struct EmptyDlgTmpl
    {
        DLGTEMPLATE hdr{};
        WORD menu{ 0U };
        WORD cls{ 0U };
        WORD title{ 0U };
    };
    EmptyDlgTmpl badDlg{};
    ExpectPtrNull(SHLW::InvokeOrdinal_393(::GetModuleHandleW(nullptr), &badDlg, invalidHwnd, nullptr, 0), "Ordinal_393[CreateDialogIndirectParamW_invalid_parent]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_401(nullptr), "Ordinal_401[PageSetupDlgW_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_402(nullptr), "Ordinal_402[PrintDlgW_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_403(nullptr), "Ordinal_403[GetOpenFileNameW_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_427(nullptr, 0U, 0, 0, 0, nullptr, nullptr), "Ordinal_427[TrackPopupMenu_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_428(nullptr, 0U, 0, 0, nullptr, nullptr), "Ordinal_428[TrackPopupMenuEx_null]");

    // Remaining shlwapi internal cross-arch ordinals:
    // 160, 173, 201, 209, 210, 211, 228..235, 279, 285, 287, 288, 355, 363, 409, 410, 435, 436, 463, 468, 469, 476, 478, 479, 481, 484, 494..497, 499
    std::array<char, 64U> aboutBuf{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_160(aboutBuf.data(), 0U), "Ordinal_160[SHAboutInfoA_0]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_160(aboutBuf.data(), 1U), "Ordinal_160[SHAboutInfoA_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_173(nullptr, 0U), "Ordinal_173[IUnknown_SetOwner_null]");

    std::array<std::uint8_t, 64U> scratch{};
    ExpectHrErr(SHLW::InvokeOrdinal_201(nullptr, 0, scratch.data(), 0U, 0U, scratch.data(), scratch.data()), "Ordinal_201[MayExecForward_0]");
    ExpectHrErr(SHLW::InvokeOrdinal_201(nullptr, 1, scratch.data(), 1U, 1U, scratch.data(), scratch.data()), "Ordinal_201[MayExecForward_1]");
    ExpectValEq(SHLW::InvokeOrdinal_209(0U), 1ULL, "Ordinal_209[FDSA_Destroy_null]");

    std::int32_t fdsaArr[8]{};
    std::array<wchar_t, 16U> fdsaBuf{};
    ExpectValEq(SHLW::InvokeOrdinal_210(std::bit_cast<std::uintptr_t>(&fdsaArr[0]), -1, fdsaBuf.data()), 0xFFFFFFFFULL, "Ordinal_210[FDSA_InsertItem_bad]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_211(fdsaArr, 1), "Ordinal_211[FDSA_DeleteItem_oob]");

    std::int32_t zOut1 = 0, zOut2 = 0;
    std::uint64_t zCache = 0ULL;
    ExpectHrErr(SHLW::InvokeOrdinal_228(nullptr, 0U, 0, 0U), "Ordinal_228[ZoneCheckUrlA_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_229(0U, 0U, 0, 0U), "Ordinal_229[ZoneCheckUrlW_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_230(nullptr, &zOut1, 0, &zOut2, 0, 0U, 0, 0U), "Ordinal_230[ZoneCheckUrlExA_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_231(0U, &zOut1, 0, &zOut2, 0, 0U, 0, 0U), "Ordinal_231[ZoneCheckUrlExW_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_232(nullptr, &zOut1, 0, &zOut2, 0, 0U, 0, 0U, &zCache), "Ordinal_232[ZoneCheckUrlExCacheA_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_233(0U, &zOut1, 0, &zOut2, 0, 0U, 0, 0U, &zCache), "Ordinal_233[ZoneCheckUrlExCacheW_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_234(nullptr, 0U, 0), "Ordinal_234[ZoneCheckHost_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_235(nullptr, nullptr, 0U, nullptr, 0, 0U, 0), "Ordinal_235[ZoneCheckHostEx_null]");

    ExpectHrErr(SHLW::InvokeOrdinal_279(win.Get(), nullptr, 0U), "Ordinal_279[SHInvokeDefaultCommand_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_285(nullptr, 0), "Ordinal_285[IConnectionPoint_OnChanged_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_287(nullptr, 0), "Ordinal_287[IUnknown_CPContainerOnChanged_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_288(nullptr, 0U, 0U), "Ordinal_288[IUnknown_CPContainerInvokeIndirect_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_355(nullptr, 0U), "Ordinal_355[IUnknown_EnableModeless_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_363(win.Get(), nullptr, 0U, nullptr), "Ordinal_363[SHInvokeCommand_null]");

    const HKEY invalidHkey = std::bit_cast<HKEY>(INVALID_HANDLE_VALUE);
    std::array<std::uint16_t, 8U> emptyW16{ 0U };
    ExpectHrErr(SHLW::InvokeOrdinal_409(0, invalidHkey, emptyW16.data()), "Ordinal_409[AssocMakeApplicationByKeyW_inv]");
    ExpectHrErr(SHLW::InvokeOrdinal_410(0, invalidHkey, ""), "Ordinal_410[AssocMakeApplicationByKeyA_inv]");

    GUID clsidOut{};
    ExpectHrOk(SHLW::InvokeOrdinal_436(L"{00000000-0000-0000-C000-000000000046}", &clsidOut), "Ordinal_436[CLSIDFromStringWrap_live]");
    EXPECT_EQ(std::memcmp(&clsidOut, &kShlwOrdIidIUnknown, sizeof(GUID)), 0);
    ExpectHrErr(SHLW::InvokeOrdinal_435(L"__cbnt_no_such_progid__", &clsidOut), "Ordinal_435[CLSIDFromProgIDWrap_missing]");

    std::array<char, 64U> expEnvA{};
    const HANDLE badUserTok = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U));
    ExpectValEq(SHLW::InvokeOrdinal_463(badUserTok, "%SystemRoot%", expEnvA.data(), 0U), 0ULL, "Ordinal_463[ExpandEnvironmentStringsForUserA_inv0]");
    ExpectValEq(SHLW::InvokeOrdinal_463(badUserTok, "", expEnvA.data(), static_cast<std::uint32_t>(expEnvA.size())), 0ULL, "Ordinal_463[ExpandEnvironmentStringsForUserA_inv_buf]");

    ExpectHrErr(SHLW::InvokeOrdinal_468(win.Get(), invalidHkey, 0U, L""), "Ordinal_468[RunIndirectRegCommand_inv]");
    ExpectHrErr(SHLW::InvokeOrdinal_469(win.Get(), nullptr, aboutBuf.data()), "Ordinal_469[RunRegCommand_null]");
    ExpectValEq(SHLW::InvokeOrdinal_476(nullptr, nullptr), 0ULL, "Ordinal_476[SHCORE_fwd_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_478(nullptr, 0U), "Ordinal_478[IUnknown_TranslateAcceleratorIO_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_479(nullptr, 0U, 0U), "Ordinal_479[IUnknown_UIActivateIO_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_481(nullptr), "Ordinal_481[IUnknown_HasFocusIO_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_484(nullptr, nullptr, 0U, 0U, 0U, 0U, 0U), "Ordinal_484[IUnknown_QueryServiceExec_null]");

    std::array<wchar_t, 32U> bagStr{};
    std::int32_t bagInt = 0;
    ExpectHrErr(SHLW::InvokeOrdinal_494(nullptr, L"k", bagStr.data(), static_cast<std::int32_t>(bagStr.size())), "Ordinal_494[SHPropertyBag_ReadStr_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_495(nullptr, L"k", L"v"), "Ordinal_495[SHPropertyBag_WriteStr_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_496(nullptr, L"k", &bagInt), "Ordinal_496[SHPropertyBag_ReadInt_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_497(nullptr, L"k", 1), "Ordinal_497[SHPropertyBag_WriteInt_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_499(nullptr, L"k", TRUE), "Ordinal_499[SHPropertyBag_WriteBOOL_null]");
}

TEST(Func_Raii_ShellShlwApi, ShlwApiX64CharStringLocalePathAndDirOrdinalsRaii)
{
#if defined(_M_X64)
    Fix::ScopedTempDir tempDir(L"shlw_x64");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring dirW = tempDir.Path();

    // Ordinal_3/4/511 (PathFileExistsDefExtA/W/AndAttributesW), Ordinal_445 (PathFileExistsAndAttributesA)
    std::array<char, MAX_PATH> defExtA{};
    CopyAnsiZ(defExtA.data(), defExtA.size(), "C:\\Windows\\System32\\kernel32");
    ExpectBoolFalse(SHLW::InvokeOrdinal_3(nullptr, 0U), "Ordinal_3[null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_3(defExtA.data(), 0U), "Ordinal_3[no_flags]");

    std::array<wchar_t, MAX_PATH> defExtW{};
    CopyWideZ(defExtW.data(), defExtW.size(), L"C:\\Windows\\System32\\kernel32");
    ExpectBoolFalse(SHLW::InvokeOrdinal_4(nullptr, 0U), "Ordinal_4[null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_4(defExtW.data(), 0U), "Ordinal_4[no_flags]");

    std::uint32_t outAttr511 = 0U;
    std::array<wchar_t, MAX_PATH> emptyDefW{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_511(emptyDefW.data(), 0U, &outAttr511), "Ordinal_511[empty0]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_511(emptyDefW.data(), 1U, &outAttr511), "Ordinal_511[empty1]");

    std::array<char, MAX_PATH> existA{};
    CopyAnsiZ(existA.data(), existA.size(), "C:\\Windows\\System32\\kernel32.dll");
    std::uint32_t outAttr445 = 0U;
    ExpectBoolTrue(SHLW::InvokeOrdinal_445(existA.data(), &outAttr445), "Ordinal_445[kernel32]");
    std::array<char, MAX_PATH> emptyExistA{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_445(emptyExistA.data(), &outAttr445), "Ordinal_445[empty]");

    // Ordinal_21/22 (SHRemoveDataBlock / SHFindDataBlock), Ordinal_23/24 (SHStringFromGUIDA/W), Ordinal_269 (GUIDFromStringA)
    std::array<std::uint32_t, 8U> emptyDataBlock{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_21(emptyDataBlock.data(), 1), "Ordinal_21[empty1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_21(emptyDataBlock.data(), 2), "Ordinal_21[empty2]");
    ExpectPtrNull(SHLW::InvokeOrdinal_22(emptyDataBlock.data(), 1), "Ordinal_22[empty]");
    ExpectPtrNull(SHLW::InvokeOrdinal_22(nullptr, 0), "Ordinal_22[null]");

    std::array<char, 64U> guidBufA{};
    ExpectHrOk(SHLW::InvokeOrdinal_23(&kX64IidIUnknown, guidBufA.data(), static_cast<std::int32_t>(guidBufA.size())), "Ordinal_23[live]");
    EXPECT_EQ(guidBufA[0], '{');
    ExpectHrErr(SHLW::InvokeOrdinal_23(&kX64IidIUnknown, guidBufA.data(), 0), "Ordinal_23[zero]");

    std::array<std::uint16_t, 64U> guidBufW{};
    ExpectHrOk(SHLW::InvokeOrdinal_24(&kX64IidIUnknown, guidBufW.data(), static_cast<std::int32_t>(guidBufW.size())), "Ordinal_24[live]");
    EXPECT_EQ(guidBufW[0], static_cast<std::uint16_t>(L'{'));
    ExpectHrErr(SHLW::InvokeOrdinal_24(&kX64IidIUnknown, guidBufW.data(), 0), "Ordinal_24[zero]");

    GUID parsedA{};
    ExpectValEq(SHLW::InvokeOrdinal_269("{00000000-0000-0000-C000-000000000046}", &parsedA), 1ULL, "Ordinal_269[live]");
    ExpectValEq(SHLW::InvokeOrdinal_269("bad-guid", &parsedA), 0ULL, "Ordinal_269[bad]");

    // Character classification & case conversion: 25..28, 30..35, 39, 42, 44, 114, 148, 451, 453, 455, 456
    ExpectBoolTrue(SHLW::InvokeOrdinal_25(L'A'), "Ordinal_25[IsCharAlphaW_A]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_25(L'7'), "Ordinal_25[IsCharAlphaW_7]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_26(L'A'), "Ordinal_26[IsCharUpperW_A]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_26(L'a'), "Ordinal_26[IsCharUpperW_a]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_27(L'a'), "Ordinal_27[IsCharLowerW_a]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_27(L'A'), "Ordinal_27[IsCharLowerW_A]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_28(L'7'), "Ordinal_28[IsCharAlphaNumericW_7]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_28(L'!'), "Ordinal_28[IsCharAlphaNumericW_bang]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_30(static_cast<std::int16_t>(L' ')), "Ordinal_30[IsCharBlankW_space]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_30(static_cast<std::int16_t>(L'A')), "Ordinal_30[IsCharBlankW_A]");
    ExpectValEq(SHLW::InvokeOrdinal_31(static_cast<std::uint16_t>(L'!')), 1ULL, "Ordinal_31[IsCharPunctW_bang]");
    ExpectValEq(SHLW::InvokeOrdinal_31(static_cast<std::uint16_t>(L'A')), 0ULL, "Ordinal_31[IsCharPunctW_A]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_32(static_cast<std::uint16_t>(0x07U)), "Ordinal_32[IsCharCntrlW_bel]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_32(static_cast<std::uint16_t>(L'A')), "Ordinal_32[IsCharCntrlW_A]");
    ExpectValEq(SHLW::InvokeOrdinal_33(static_cast<std::uint16_t>(L'7')), 1ULL, "Ordinal_33[IsCharDigitW_7]");
    ExpectValEq(SHLW::InvokeOrdinal_33(static_cast<std::uint16_t>(L'A')), 0ULL, "Ordinal_33[IsCharDigitW_A]");
    ExpectValEq(SHLW::InvokeOrdinal_34(static_cast<std::uint16_t>(L'F')), 1ULL, "Ordinal_34[IsCharXDigitW_F]");
    ExpectValEq(SHLW::InvokeOrdinal_34(static_cast<std::uint16_t>(L'G')), 0ULL, "Ordinal_34[IsCharXDigitW_G]");

    std::array<std::uint16_t, 8U> st3In{ u'A', u'1', 0U };
    std::array<std::uint16_t, 8U> st3Out{};
    ExpectValEq(SHLW::InvokeOrdinal_35(st3In.data(), 2, st3Out.data()), 1ULL, "Ordinal_35[GetStringType3ExW_2]");
    ExpectValEq(SHLW::InvokeOrdinal_35(nullptr, 0, nullptr), 1ULL, "Ordinal_35[null]");

    std::array<wchar_t, 16U> caseBufW{ L'H', L'i', L'!', L'\0' };
    ExpectValEq(SHLW::InvokeOrdinal_39(caseBufW.data(), 3U), 3ULL, "Ordinal_39[CharLowerBuffW_3]");
    ExpectValEq(SHLW::InvokeOrdinal_39(nullptr, 0U), 0ULL, "Ordinal_39[null]");
    ExpectValEq(SHLW::InvokeOrdinal_44(caseBufW.data(), 3U), 3ULL, "Ordinal_44[CharUpperBuffW_3]");
    ExpectValEq(SHLW::InvokeOrdinal_44(nullptr, 0U), 0ULL, "Ordinal_44[null]");

    std::array<char, 32U> oemBuf{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_42(L"Hello", oemBuf.data()), "Ordinal_42[CharToOemW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_42(nullptr, nullptr), "Ordinal_42[null]");
    std::array<wchar_t, 32U> fromOemW{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_114("Hello", fromOemW.data()), "Ordinal_114[OemToCharW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_114(nullptr, nullptr), "Ordinal_114[null]");

    ExpectValEq(SHLW::InvokeOrdinal_148(L'7'), 0x37ULL, "Ordinal_148[VkKeyScanW_7]");
    ExpectValEq(SHLW::InvokeOrdinal_148(static_cast<wchar_t>(0xFFFFU)), static_cast<std::int16_t>(-1), "Ordinal_148[VkKeyScanW_unmapped]");

    std::array<char, 16U> noDbcsBuf{};
    ExpectValEq(SHLW::InvokeOrdinal_451(nullptr), 0ULL, "Ordinal_451[CharUpperNoDBCSA_null]");
    ExpectValEq(SHLW::InvokeOrdinal_451(noDbcsBuf.data()), 0ULL, "Ordinal_451[CharUpperNoDBCSA_empty]");
    ExpectValEq(SHLW::InvokeOrdinal_453(nullptr), 0ULL, "Ordinal_453[CharLowerNoDBCSA_null]");
    ExpectValEq(SHLW::InvokeOrdinal_453(noDbcsBuf.data()), 0ULL, "Ordinal_453[CharLowerNoDBCSA_empty]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_455(static_cast<std::uint8_t>('A'), 1), "Ordinal_455[PathIsValidCharA_A]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_455(static_cast<std::uint8_t>('*'), 0), "Ordinal_455[PathIsValidCharA_star]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_456(static_cast<std::uint16_t>(L'A'), 1), "Ordinal_456[PathIsValidCharW_A]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_456(static_cast<std::uint16_t>(L'*'), 0), "Ordinal_456[PathIsValidCharW_star]");

    // CompareStringW (45, 159), GetLocaleInfoW (77), GetStringTypeExW (88), GetTimeFormatW (310), GetDateFormatW (311), GetNumberFormatW (339)
    ExpectValEq(SHLW::InvokeOrdinal_45(LOCALE_INVARIANT, 0U, L"abc", 3, L"abc", 3), static_cast<std::uint64_t>(CSTR_EQUAL), "Ordinal_45[CompareStringW_eq]");
    ExpectValEq(SHLW::InvokeOrdinal_45(LOCALE_INVARIANT, NORM_IGNORECASE, L"abc", 3, L"ABC", 3), static_cast<std::uint64_t>(CSTR_EQUAL), "Ordinal_45[ci]");
    ExpectValEq(SHLW::InvokeOrdinal_159(LOCALE_INVARIANT, 0U, L"abc", 3, L"abc", 3), static_cast<std::uint64_t>(CSTR_EQUAL), "Ordinal_159[CompareStringWrapW_eq]");
    ExpectValEq(SHLW::InvokeOrdinal_159(LOCALE_INVARIANT, NORM_IGNORECASE, L"abc", 3, L"XYZ", 3), static_cast<std::uint64_t>(CSTR_LESS_THAN), "Ordinal_159[lt]");

    std::array<wchar_t, 64U> locBuf{};
    ExpectValNe(SHLW::InvokeOrdinal_77(LOCALE_INVARIANT, LOCALE_SISO639LANGNAME, locBuf.data(), static_cast<std::int32_t>(locBuf.size())), 0ULL, "Ordinal_77[GetLocaleInfoW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_77(LOCALE_INVARIANT, 0U, nullptr, 0), 0ULL, "Ordinal_77[bad]");

    std::array<std::uint16_t, 8U> ctypeOut{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_88(LOCALE_INVARIANT, CT_CTYPE1, L"A1", 2, ctypeOut.data()), "Ordinal_88[GetStringTypeExW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_88(LOCALE_INVARIANT, 0U, L"A1", 2, ctypeOut.data()), "Ordinal_88[bad_type]");

    SYSTEMTIME stSample{};
    stSample.wYear = 2026U;
    stSample.wMonth = 12U;
    stSample.wDay = 18U;
    stSample.wHour = 10U;
    stSample.wMinute = 30U;
    stSample.wSecond = 0U;
    ExpectValNe(SHLW::InvokeOrdinal_310(LOCALE_INVARIANT, 0U, &stSample, L"HH:mm", locBuf.data(), static_cast<std::int32_t>(locBuf.size())), 0ULL, "Ordinal_310[GetTimeFormatW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_310(LOCALE_INVARIANT, TIME_FORCE24HOURFORMAT, &stSample, nullptr, nullptr, 0), 0ULL, "Ordinal_310[size_query]");
    ExpectValNe(SHLW::InvokeOrdinal_311(LOCALE_INVARIANT, 0U, &stSample, L"yyyy-MM-dd", locBuf.data(), static_cast<std::int32_t>(locBuf.size())), 0ULL, "Ordinal_311[GetDateFormatW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_311(LOCALE_INVARIANT, DATE_SHORTDATE, &stSample, nullptr, nullptr, 0), 0ULL, "Ordinal_311[size_query]");
    ExpectValNe(SHLW::InvokeOrdinal_339(LOCALE_INVARIANT, 0U, L"1234.5", nullptr, locBuf.data(), static_cast<std::int32_t>(locBuf.size())), 0ULL, "Ordinal_339[GetNumberFormatW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_339(LOCALE_INVARIANT, 0U, L"1234.5", nullptr, nullptr, 0), 0ULL, "Ordinal_339[size_query]");

    // Paths, directories, modules, environment, strings, version, INI, event, WNet:
    // 76, 80, 81, 83, 86, 90, 97, 162, 216, 294, 306, 308, 318, 331, 342, 348..352, 359, 364, 365, 368, 391, 442..444, 450, 459, 460, 464..466, 500, 502, 643
    std::array<wchar_t, MAX_PATH> pathOutW{};
    std::array<char, MAX_PATH> pathOutA{};
    ExpectValNe(SHLW::InvokeOrdinal_76(L".", static_cast<std::uint32_t>(pathOutW.size()), pathOutW.data(), nullptr), 0ULL, "Ordinal_76[GetFullPathNameW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_76(L".", 0U, nullptr, nullptr), 0ULL, "Ordinal_76[size_query]");

    ExpectValNe(SHLW::InvokeOrdinal_80(::GetModuleHandleW(nullptr), pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_80[GetModuleFileNameW_self]");
    ExpectValEq(SHLW::InvokeOrdinal_80(std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(0x1234U)), pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_80[bad]");

    ExpectValNe(SHLW::InvokeOrdinal_81(pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_81[GetSystemDirectoryW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_81(nullptr, 0U), 0ULL, "Ordinal_81[size_query]");

    ExpectPtrNonNull(SHLW::InvokeOrdinal_83(nullptr), "Ordinal_83[GetModuleHandleW_self]");
    ExpectPtrNull(SHLW::InvokeOrdinal_83(L"__cbnt_no_such_mod_83__.dll"), "Ordinal_83[missing]");

    ExpectValNe(SHLW::InvokeOrdinal_86(L"__cbnt_no_sec__", L"__cbnt_no_key__", L"defval", pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_86[GetProfileStringW_def]");
    ExpectValEq(SHLW::InvokeOrdinal_86(L"__cbnt_no_sec__", L"__cbnt_no_key__", L"defval", pathOutW.data(), 0U), 0ULL, "Ordinal_86[zero]");

    ExpectValNe(SHLW::InvokeOrdinal_90(static_cast<std::uint32_t>(pathOutW.size()), pathOutW.data()), 0ULL, "Ordinal_90[GetTempPathW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_90(0U, nullptr), 0ULL, "Ordinal_90[size_query]");

    ExpectValNe(SHLW::InvokeOrdinal_97(pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_97[GetWindowsDirectoryW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_97(nullptr, 0U), 0ULL, "Ordinal_97[size_query]");

    std::array<char, 32U> truncBuf{};
    CopyAnsiZ(truncBuf.data(), truncBuf.size(), "abcdef");
    ExpectValEq(SHLW::InvokeOrdinal_162(truncBuf.data(), 4U), 3ULL, "Ordinal_162[SHTruncateString_4]");
    ExpectValEq(SHLW::InvokeOrdinal_162(nullptr, 0U), 0ULL, "Ordinal_162[null]");

    ExpectValEq(SHLW::InvokeOrdinal_216(CP_UTF8, "hello", pathOutW.data(), pathOutW.size()), 6ULL, "Ordinal_216[SHAnsiToUnicodeCP_live]");
    ExpectValEq(SHLW::InvokeOrdinal_216(CP_ACP, "hello", pathOutW.data(), 0U), 0ULL, "Ordinal_216[zero]");

    std::array<wchar_t, 64U> iniSecW{ L'S', L'\0' };
    ExpectValEq(SHLW::InvokeOrdinal_294(iniSecW.data(), L"", pathOutW.data(), 0U, L""), 0ULL, "Ordinal_294[SHGetIniStringW_0]");
    ExpectValEq(SHLW::InvokeOrdinal_294(iniSecW.data(), L"k", pathOutW.data(), 0U, L"Z:\\__cbnt_no__.ini"), 0ULL, "Ordinal_294[missing]");

    ExpectValNe(SHLW::InvokeOrdinal_306(L"%SystemRoot%", pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_306[ExpandEnvironmentStringsW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_306(L"%SystemRoot%", nullptr, 0U), 0ULL, "Ordinal_306[size_query]");

    ExpectBoolFalse(SHLW::InvokeOrdinal_308(L"readable", 8U), "Ordinal_308[IsBadStringPtrW_valid]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_308(nullptr, 0U), "Ordinal_308[zero]");

    ExpectValEq(SHLW::InvokeOrdinal_318(nullptr, 0U, nullptr, 0U), 0ULL, "Ordinal_318[DragQueryFileW_null1]");
    ExpectValEq(SHLW::InvokeOrdinal_318(nullptr, 0U, pathOutW.data(), 16U), 0ULL, "Ordinal_318[DragQueryFileW_null2]");

    ExpectValNe(SHLW::InvokeOrdinal_331(L"text/plain", pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_331[MIME_GetExtensionW_txt]");
    ExpectValEq(SHLW::InvokeOrdinal_331(nullptr, nullptr, 0U), 0ULL, "Ordinal_331[null]");

    std::int64_t casTarget = 10LL;
    ExpectValEq(SHLW::InvokeOrdinal_342(&casTarget, 20U, 10U), 10ULL, "Ordinal_342[SHInterlockedCompareExchange_swap]");
    EXPECT_EQ(casTarget, 20LL);
    ExpectValEq(SHLW::InvokeOrdinal_342(&casTarget, 30U, 99U), 20ULL, "Ordinal_342[SHInterlockedCompareExchange_noswap]");

    std::array<std::uint16_t, 16U> emptyW16{ 0U };
    std::uint32_t descLen = static_cast<std::uint32_t>(pathOutA.size());
    ExpectBoolFalse(SHLW::InvokeOrdinal_348(pathOutW.data(), pathOutA.data(), emptyW16.data(), pathOutA.data(), &descLen), "Ordinal_348[SHGetFileDescriptionW_1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_348(pathOutW.data(), pathOutA.data(), emptyW16.data(), pathOutA.data(), &descLen), "Ordinal_348[SHGetFileDescriptionW_2]");
    ExpectValEq(SHLW::InvokeOrdinal_349(pathOutA.data(), "nofile", "noext", pathOutA.data(), &descLen), 0ULL, "Ordinal_349[SHGetFileDescriptionA_1]");
    ExpectValEq(SHLW::InvokeOrdinal_349(pathOutA.data(), "", "", pathOutA.data(), &descLen), 0ULL, "Ordinal_349[SHGetFileDescriptionA_2]");

    std::uint32_t verHandle = 0U;
    const auto verSz = SHLW::InvokeOrdinal_350(L"C:\\Windows\\System32\\kernel32.dll", &verHandle);
    EXPECT_TRUE(verSz.has_value() && *verSz > 0U);
    ExpectValEq(SHLW::InvokeOrdinal_350(L"Z:\\__cbnt_no_ver__.dll", &verHandle), 0ULL, "Ordinal_350[missing]");

    std::vector<std::uint8_t> verBlock(verSz.value_or(0U) + 16U, 0U);
    ExpectBoolTrue(SHLW::InvokeOrdinal_351(L"C:\\Windows\\System32\\kernel32.dll", 0U, verSz.value_or(0U), verBlock.data()), "Ordinal_351[GetFileVersionInfoW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_351(L"C:\\Windows\\System32\\kernel32.dll", 0U, 0U, verBlock.data()), "Ordinal_351[zero]");

    void* fixedInfoPtr = nullptr;
    std::uint32_t fixedInfoLen = 0U;
    ExpectBoolTrue(SHLW::InvokeOrdinal_352(verBlock.data(), L"\\", &fixedInfoPtr, &fixedInfoLen), "Ordinal_352[VerQueryValueW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_352(verBlock.data(), L"\\__cbnt_no_subblock__", &fixedInfoPtr, &fixedInfoLen), "Ordinal_352[missing]");

    ExpectPtrNull(SHLW::InvokeOrdinal_359(EVENT_ALL_ACCESS, FALSE, nullptr), "Ordinal_359[OpenEventW_null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_359(EVENT_ALL_ACCESS, FALSE, L"__cbnt_no_event_359__"), "Ordinal_359[missing]");

    ExpectValEq(SHLW::InvokeOrdinal_364("hello", pathOutA.data(), pathOutA.size()), 1ULL, "Ordinal_364[DoesStringRoundTripA_live]");
    ExpectValEq(SHLW::InvokeOrdinal_364("hello", pathOutA.data(), 16U), 1ULL, "Ordinal_364[DoesStringRoundTripA_16]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_365(L"hello", pathOutA.data(), static_cast<std::int32_t>(pathOutA.size())), "Ordinal_365[DoesStringRoundTripW_live]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_365(L"hello", pathOutA.data(), 0), "Ordinal_365[DoesStringRoundTripW_zero]");

    std::uint32_t iniStructVal = 0U;
    const std::wstring badIni = dirW + L"\\no_struct.ini";
    ExpectBoolFalse(SHLW::InvokeOrdinal_368(L"S", L"K", &iniStructVal, static_cast<std::uint32_t>(sizeof(iniStructVal)), badIni.c_str()), "Ordinal_368[GetPrivateProfileStructW_missing1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_368(L"S", L"K", &iniStructVal, 0U, badIni.c_str()), "Ordinal_368[GetPrivateProfileStructW_zero]");

    std::uint32_t wnetErr = 0U;
    std::array<wchar_t, 64U> wnetErrBuf{};
    std::array<wchar_t, 64U> wnetNameBuf{};
    ExpectWin32Ok(SHLW::InvokeOrdinal_391(&wnetErr, wnetErrBuf.data(), static_cast<std::uint32_t>(wnetErrBuf.size()), wnetNameBuf.data(), static_cast<std::uint32_t>(wnetNameBuf.size())), "Ordinal_391[WNetGetLastErrorW_live]");
    ExpectWin32Ok(SHLW::InvokeOrdinal_391(&wnetErr, wnetErrBuf.data(), 16U, wnetNameBuf.data(), 16U), "Ordinal_391[WNetGetLastErrorW_16]");

    ExpectValNe(SHLW::InvokeOrdinal_442(L"SystemRoot", pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_442[GetEnvironmentVariableW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_442(L"__CBNT_NO_SUCH_ENV_442__", pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_442[missing]");

    ExpectValNe(SHLW::InvokeOrdinal_443(pathOutA.data(), static_cast<std::uint32_t>(pathOutA.size())), 0ULL, "Ordinal_443[GetSystemWindowsDirectoryA_live]");
    ExpectValNe(SHLW::InvokeOrdinal_443(nullptr, 0U), 0ULL, "Ordinal_443[size_query]");
    ExpectValNe(SHLW::InvokeOrdinal_444(pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), 0ULL, "Ordinal_444[GetSystemWindowsDirectoryW_live]");
    ExpectValNe(SHLW::InvokeOrdinal_444(nullptr, 0U), 0ULL, "Ordinal_444[size_query]");

    std::size_t nextPathIn = 0U;
    ExpectPtrNull(SHLW::InvokeOrdinal_450(&nextPathIn, pathOutW.data(), 0U), "Ordinal_450[NextPathW_zero]");
    ExpectPtrNull(SHLW::InvokeOrdinal_450(nullptr, nullptr, 0U), "Ordinal_450[null]");

    ExpectValNe(SHLW::InvokeOrdinal_459("%SystemRoot%", pathOutA.data(), static_cast<std::uint32_t>(pathOutA.size())), 0ULL, "Ordinal_459[SHExpandEnvironmentStringsA_live]");
    ExpectValEq(SHLW::InvokeOrdinal_459("%SystemRoot%", nullptr, 0U), 0ULL, "Ordinal_459[size_zero]");
    ExpectValNe(SHLW::InvokeOrdinal_460(L"%SystemRoot%", pathOutW.data(), pathOutW.size()), 0ULL, "Ordinal_460[SHExpandEnvironmentStringsW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_460(L"%SystemRoot%", nullptr, 0U), 0ULL, "Ordinal_460[size_zero]");

    const HANDLE badTok = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U));
    wchar_t envSrcW[] = L"%SystemRoot%";
    ExpectBoolFalse(SHLW::InvokeOrdinal_464(badTok, envSrcW, pathOutW.data(), 0U), "Ordinal_464[bad_tok_zero]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_464(badTok, envSrcW, pathOutW.data(), static_cast<std::uint32_t>(pathOutW.size())), "Ordinal_464[bad_tok_buf]");
    ExpectValEq(SHLW::InvokeOrdinal_465(badTok, "C:\\Windows", pathOutA.data(), 0U), 0ULL, "Ordinal_465[inv1]");
    ExpectValEq(SHLW::InvokeOrdinal_465(badTok, "", pathOutA.data(), 0U), 0ULL, "Ordinal_465[inv2]");
    ExpectValEq(SHLW::InvokeOrdinal_466(badTok, L"C:\\Windows", pathOutA.data(), 0U), 0ULL, "Ordinal_466[inv1]");
    ExpectValEq(SHLW::InvokeOrdinal_466(badTok, L"", pathOutA.data(), 0U), 0ULL, "Ordinal_466[inv2]");

    // X64-ONLY Ordinal_500 (ualstrcpynW) & Ordinal_502 (ualstrcmpW) + Ordinal_643 (PathUnExpandSystemEnvStringsW)
    std::array<wchar_t, 32U> ualBuf{};
    ExpectPtrNonNull(SHLW::InvokeOrdinal_500(ualBuf.data(), L"ual_ok", 16), "Ordinal_500[ualstrcpynW_live]");
    EXPECT_EQ(std::wcscmp(ualBuf.data(), L"ual_ok"), 0);
    ExpectValEq(SHLW::InvokeOrdinal_502(L"same", L"same"), 0ULL, "Ordinal_502[ualstrcmpW_eq]");
    ExpectValNe(SHLW::InvokeOrdinal_502(L"abc", L"xyz"), 0ULL, "Ordinal_502[ualstrcmpW_ne]");

    ExpectValEq(SHLW::InvokeOrdinal_643(nullptr, nullptr, 0U), 0ULL, "Ordinal_643[null]");
    ExpectValEq(SHLW::InvokeOrdinal_643(emptyW16.data(), pathOutA.data(), 0U), 0ULL, "Ordinal_643[zero]");
#else
    EXPECT_NE(::GetModuleHandleW(L"shlwapi.dll"), nullptr);
#endif
}

TEST(Func_Raii_ShellShlwApi, ShlwApiX64MenuWindowGdiAndResourceOrdinalsRaii)
{
#if defined(_M_X64)
    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    const HWND badHwnd = std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x1234U));
    const HINSTANCE selfInst = ::GetModuleHandleW(nullptr);

    // Live HMENU lifecycle across ALL menu ordinals: 36, 78, 98, 109, 139, 179, 180, 181, 182, 192, 302, 303, 425, 426
    HMENU hMenu = ::CreatePopupMenu();
    ASSERT_NE(hMenu, nullptr);
    ExpectBoolTrue(SHLW::InvokeOrdinal_36(hMenu, MF_STRING, 101U, L"First"), "Ordinal_36[AppendMenuW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_36(nullptr, 0U, 0U, nullptr), "Ordinal_36[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_98(hMenu, 0U, MF_BYPOSITION | MF_STRING, 102U, L"Inserted"), "Ordinal_98[InsertMenuW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_98(nullptr, 0U, 0U, 0U, nullptr), "Ordinal_98[null]");

    MENUITEMINFOW mii{};
    mii.cbSize = static_cast<UINT>(sizeof(mii));
    mii.fMask = MIIM_ID | MIIM_STRING;
    mii.wID = 103U;
    std::array<wchar_t, 32U> menuLbl{ L'M', L'3', L'\0' };
    mii.dwTypeData = menuLbl.data();
    ExpectBoolTrue(SHLW::InvokeOrdinal_303(hMenu, 0U, TRUE, &mii), "Ordinal_303[InsertMenuItemW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_303(nullptr, 0U, FALSE, &mii), "Ordinal_303[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_109(hMenu, 101U, MF_BYCOMMAND | MF_STRING, 101U, L"FirstMod"), "Ordinal_109[ModifyMenuW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_109(nullptr, 0U, 0U, 0U, nullptr), "Ordinal_109[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_139(hMenu, 103U, FALSE, &mii), "Ordinal_139[SetMenuItemInfoW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_139(nullptr, 0U, FALSE, &mii), "Ordinal_139[null]");

    MENUITEMINFOW miiGet{};
    miiGet.cbSize = static_cast<UINT>(sizeof(miiGet));
    miiGet.fMask = MIIM_ID;
    ExpectBoolTrue(SHLW::InvokeOrdinal_302(hMenu, 103U, FALSE, &miiGet), "Ordinal_302[GetMenuItemInfoW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_302(nullptr, 0U, FALSE, &miiGet), "Ordinal_302[null]");

    std::array<wchar_t, 64U> mStr{};
    ExpectValNe(SHLW::InvokeOrdinal_78(hMenu, 101U, mStr.data(), static_cast<std::int32_t>(mStr.size()), MF_BYCOMMAND), 0ULL, "Ordinal_78[GetMenuStringW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_78(nullptr, 0U, mStr.data(), static_cast<std::int32_t>(mStr.size()), MF_BYCOMMAND), 0ULL, "Ordinal_78[null]");

    ExpectValNe(SHLW::InvokeOrdinal_179(hMenu, 101), 0xFFFFFFFEULL, "Ordinal_179[SHMenuIndexFromID_live]");
    ExpectValEq(SHLW::InvokeOrdinal_179(nullptr, 0), 0xFFFFFFFEULL, "Ordinal_179[null]");

    ExpectValEq(SHLW::InvokeOrdinal_181(hMenu, 101U, 1U), 0ULL, "Ordinal_181[SHEnableMenuItem_live]");
    ExpectValEq(SHLW::InvokeOrdinal_181(nullptr, 0U, 0U), -1, "Ordinal_181[null]");

    ExpectValEq(SHLW::InvokeOrdinal_182(hMenu, 101U, 1U), 0ULL, "Ordinal_182[SHCheckMenuItem_check]");
    ExpectValEq(SHLW::InvokeOrdinal_182(hMenu, 101U, 0U), 8ULL, "Ordinal_182[SHCheckMenuItem_uncheck]");
    ExpectValEq(SHLW::InvokeOrdinal_182(nullptr, 0U, 0U), 0xFFFFFFFFULL, "Ordinal_182[null]");

    ExpectPtrNull(SHLW::InvokeOrdinal_192(hMenu, 101U), "Ordinal_192[SHGetMenuFromID_no_sub]");
    ExpectPtrNull(SHLW::InvokeOrdinal_192(nullptr, 0U), "Ordinal_192[null]");

    ExpectValEq(SHLW::InvokeOrdinal_180(hMenu), 0ULL, "Ordinal_180[SHRemoveAllSubMenus_live]");
    ExpectValEq(SHLW::InvokeOrdinal_180(nullptr), -1, "Ordinal_180[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_425(hMenu, 101U, MF_BYCOMMAND), "Ordinal_425[DeleteMenu_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_425(nullptr, 0U, 0U), "Ordinal_425[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_426(hMenu), "Ordinal_426[DestroyMenu_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_426(nullptr), "Ordinal_426[null]");

    // Live Window & Prop & Class & Dialog & Accel ordinals:
    // 46, 72, 74, 87, 94, 95, 96, 99, 134, 138, 140, 141, 143, 146, 147, 165, 167, 177, 178, 221, 238, 239, 315, 319, 372, 373, 392
    ACCEL accIn{ FVIRTKEY, 'B', 7U };
    ScopedX64Accel hAcc(::CreateAcceleratorTableW(&accIn, 1));
    ASSERT_NE(hAcc.Get(), nullptr);
    ACCEL accOut{};
    ExpectValEq(SHLW::InvokeOrdinal_46(hAcc.Get(), &accOut, 1), 1ULL, "Ordinal_46[CopyAcceleratorTableW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_46(nullptr, &accOut, 1), 0ULL, "Ordinal_46[null]");

    const UINT clipFmt = ::RegisterClipboardFormatW(L"CBNT_X64_Ord72_Fmt");
    ASSERT_GE(clipFmt, 0xC000U);
    std::array<wchar_t, 64U> clipBuf{};
    ExpectValNe(SHLW::InvokeOrdinal_72(clipFmt, clipBuf.data(), static_cast<std::int32_t>(clipBuf.size())), 0ULL, "Ordinal_72[GetClipboardFormatNameW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_72(0U, nullptr, 0), 0ULL, "Ordinal_72[zero]");

    ExpectValEq(SHLW::InvokeOrdinal_74(win.Get(), 999, clipBuf.data(), static_cast<std::int32_t>(clipBuf.size())), 0ULL, "Ordinal_74[GetDlgItemTextW_none]");
    ExpectValEq(SHLW::InvokeOrdinal_74(badHwnd, 0, clipBuf.data(), 16), 0ULL, "Ordinal_74[bad]");

    const HANDLE propVal = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x55AAU));
    ExpectBoolTrue(SHLW::InvokeOrdinal_140(win.Get(), L"CBNT_Prop", propVal), "Ordinal_140[SetPropW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_140(nullptr, nullptr, nullptr), "Ordinal_140[null]");
    ExpectValEq(SHLW::InvokeOrdinal_87(win.Get(), L"CBNT_Prop"), 0x55AAULL, "Ordinal_87[GetPropW_live]");
    ExpectPtrNull(SHLW::InvokeOrdinal_87(nullptr, nullptr), "Ordinal_87[null]");
    ExpectValEq(SHLW::InvokeOrdinal_134(win.Get(), L"CBNT_Prop"), 0x55AAULL, "Ordinal_134[RemovePropW_live]");
    ExpectPtrNull(SHLW::InvokeOrdinal_134(nullptr, nullptr), "Ordinal_134[null]");

    ExpectBoolTrue(SHLW::InvokeOrdinal_143(win.Get(), L"RaiiWin"), "Ordinal_143[SetWindowTextW_live]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_143(win.Get(), L"RaiiWin2"), "Ordinal_143[SetWindowTextW_live2]");
    ExpectValEq(SHLW::InvokeOrdinal_96(win.Get()), 8ULL, "Ordinal_96[GetWindowTextLengthW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_96(nullptr), 0ULL, "Ordinal_96[null]");
    ExpectValEq(SHLW::InvokeOrdinal_95(win.Get(), clipBuf.data(), static_cast<std::int32_t>(clipBuf.size())), 8ULL, "Ordinal_95[GetWindowTextW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_95(badHwnd, clipBuf.data(), 16), 0ULL, "Ordinal_95[bad]");

    ExpectValEq(SHLW::InvokeOrdinal_94(badHwnd, GWL_STYLE), 0ULL, "Ordinal_94[GetWindowLongW_bad]");
    ExpectValEq(SHLW::InvokeOrdinal_94(nullptr, 0), 0ULL, "Ordinal_94[null]");
    ExpectValEq(SHLW::InvokeOrdinal_141(badHwnd, GWLP_USERDATA, 0), 0ULL, "Ordinal_141[SetWindowLongW_bad]");
    ExpectValEq(SHLW::InvokeOrdinal_141(nullptr, 0, 0), 0ULL, "Ordinal_141[null]");
    ExpectValEq(SHLW::InvokeOrdinal_165(badHwnd, 0, 0, 0), 0ULL, "Ordinal_165[SHSetWindowBits_bad]");
    ExpectValEq(SHLW::InvokeOrdinal_165(nullptr, 0, 0, 0), 0ULL, "Ordinal_165[null]");
    ExpectValEq(SHLW::InvokeOrdinal_167(win.Get(), win.Get()), 0ULL, "Ordinal_167[SHSetParentHwnd_self]");
    ExpectValEq(SHLW::InvokeOrdinal_167(nullptr, nullptr), 0ULL, "Ordinal_167[null]");

    MSG dummyMsg{};
    ExpectBoolFalse(SHLW::InvokeOrdinal_99(badHwnd, &dummyMsg), "Ordinal_99[IsDialogMessageW_bad1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_99(nullptr, &dummyMsg), "Ordinal_99[IsDialogMessageW_null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_138(win.Get(), 999, L"txt"), "Ordinal_138[SetDlgItemTextW_none]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_138(nullptr, 0, nullptr), "Ordinal_138[null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_146(win.Get(), hAcc.Get(), &dummyMsg), "Ordinal_146[TranslateAcceleratorW_noop]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_146(nullptr, nullptr, nullptr), "Ordinal_146[null]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_147(L"__cbnt_no_cls_147__", selfInst), "Ordinal_147[UnregisterClassW_missing]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_147(nullptr, nullptr), "Ordinal_147[null]");

    ExpectPtrNull(SHLW::InvokeOrdinal_177(selfInst, 0U), "Ordinal_177[SHLoadMenuPopup_missing]");
    ExpectPtrNull(SHLW::InvokeOrdinal_177(nullptr, 0U), "Ordinal_177[null]");
    ExpectVoidOk(SHLW::InvokeOrdinal_178(win.Get(), WM_NULL, 0U, 0U, 0), "Ordinal_178[SHPropagateMessage_win]");
    ExpectVoidOk(SHLW::InvokeOrdinal_178(nullptr, WM_NULL, 0U, 0U, 0), "Ordinal_178[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_221(nullptr), "Ordinal_221[SHRemoveDefaultDialogFont_null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_221(badHwnd), "Ordinal_221[bad]");

    const char* emptyClsListA[1]{ nullptr };
    const wchar_t* emptyClsListW[1]{ nullptr };
    const HINSTANCE invalidInst = std::bit_cast<HINSTANCE>(static_cast<std::uintptr_t>(1U));
    ExpectValEq(SHLW::InvokeOrdinal_238(selfInst, emptyClsListA, 0U), 1ULL, "Ordinal_238[SHUnregisterClassesA_0]");
    ExpectValEq(SHLW::InvokeOrdinal_238(invalidInst, emptyClsListA, 0U), 1ULL, "Ordinal_238[invalid_inst]");
    ExpectValEq(SHLW::InvokeOrdinal_239(selfInst, emptyClsListW, 0U), 1ULL, "Ordinal_239[SHUnregisterClassesW_0]");
    ExpectValEq(SHLW::InvokeOrdinal_239(invalidInst, emptyClsListW, 0U), 1ULL, "Ordinal_239[invalid_inst]");

    WNDCLASSEXW wcex{};
    wcex.cbSize = static_cast<UINT>(sizeof(wcex));
    ExpectBoolFalse(SHLW::InvokeOrdinal_315(selfInst, L"__cbnt_no_cls_315__", &wcex), "Ordinal_315[GetClassInfoExW_missing1]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_315(nullptr, L"__cbnt_no_cls_315b__", &wcex), "Ordinal_315[missing2]");
    ExpectPtrNull(SHLW::InvokeOrdinal_319(badHwnd, nullptr, L"__cbnt_no_cls__", nullptr), "Ordinal_319[FindWindowExW_bad1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_319(badHwnd, nullptr, nullptr, nullptr), "Ordinal_319[bad2]");

    ExpectPtrNull(SHLW::InvokeOrdinal_372(0U, nullptr, 0), "Ordinal_372[DdeCreateStringHandleW_null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_372(0U, L"topic", CP_WINUNICODE), "Ordinal_372[uninit]");
    ExpectValEq(SHLW::InvokeOrdinal_373(0U, nullptr, nullptr, 0U, 0), 0ULL, "Ordinal_373[DdeQueryStringW_null]");
    ExpectValEq(SHLW::InvokeOrdinal_373(0U, nullptr, clipBuf.data(), 16U, CP_WINUNICODE), 0ULL, "Ordinal_373[uninit]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_392(win.Get(), 0), "Ordinal_392[EndDialog_non_dlg]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_392(nullptr, 0), "Ordinal_392[null]");

    // Live GDI & Resource ordinals: 66, 84, 91, 92, 93, 100..104, 106, 107, 110, 111, 197, 299, 301, 370, 543
    ScopedX64MemDc memDc;
    ASSERT_NE(memDc.Get(), nullptr);
    const HGDIOBJ stockFont = ::GetStockObject(DEFAULT_GUI_FONT);
    LOGFONTW gotLf{};
    ExpectValNe(SHLW::InvokeOrdinal_84(stockFont, static_cast<std::int32_t>(sizeof(gotLf)), &gotLf), 0ULL, "Ordinal_84[GetObjectW_stock_font]");
    ExpectValEq(SHLW::InvokeOrdinal_84(nullptr, static_cast<std::int32_t>(sizeof(gotLf)), &gotLf), 0ULL, "Ordinal_84[null]");

    SIZE textSz{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_91(memDc.Get(), L"Hello", 5, &textSz), "Ordinal_91[GetTextExtentPoint32W_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_91(nullptr, L"Hello", 5, &textSz), "Ordinal_91[null]");

    std::array<wchar_t, 64U> faceBuf{};
    ExpectValNe(SHLW::InvokeOrdinal_92(memDc.Get(), static_cast<std::int32_t>(faceBuf.size()), faceBuf.data()), 0ULL, "Ordinal_92[GetTextFaceW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_92(nullptr, 0, nullptr), 0ULL, "Ordinal_92[null]");

    TEXTMETRICW tm{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_93(memDc.Get(), &tm), "Ordinal_93[GetTextMetricsW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_93(nullptr, &tm), "Ordinal_93[null]");

    std::int32_t charW = 0;
    ExpectBoolTrue(SHLW::InvokeOrdinal_110(memDc.Get(), static_cast<std::uint32_t>(L'A'), static_cast<std::uint32_t>(L'A'), &charW), "Ordinal_110[GetCharWidth32W_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_110(nullptr, 0U, 0U, &charW), "Ordinal_110[null]");

    std::array<wchar_t, 16U> gcpOutStr{};
    GCP_RESULTSW gcp{};
    gcp.lStructSize = static_cast<DWORD>(sizeof(gcp));
    gcp.lpOutString = gcpOutStr.data();
    gcp.nGlyphs = static_cast<UINT>(gcpOutStr.size());
    ExpectValNe(SHLW::InvokeOrdinal_111(memDc.Get(), L"AB", 2, 0, &gcp, 0U), 0ULL, "Ordinal_111[GetCharacterPlacementW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_111(nullptr, L"AB", 2, 0, &gcp, 0U), 0ULL, "Ordinal_111[null]");

    BITMAPINFO dibInfo{};
    dibInfo.bmiHeader.biSize = static_cast<DWORD>(sizeof(BITMAPINFOHEADER));
    dibInfo.bmiHeader.biWidth = 16;
    dibInfo.bmiHeader.biHeight = -16;
    dibInfo.bmiHeader.biPlanes = 1U;
    dibInfo.bmiHeader.biBitCount = 32U;
    dibInfo.bmiHeader.biCompression = BI_RGB;
    void* dibBits = nullptr;
    HBITMAP hColorBmp = ::CreateDIBSection(memDc.Get(), &dibInfo, DIB_RGB_COLORS, &dibBits, nullptr, 0U);
    ASSERT_NE(hColorBmp, nullptr);
    EXPECT_NE(dibBits, nullptr);
    const HGDIOBJ oldBmp = ::SelectObject(memDc.Get(), hColorBmp);

    RECT rc{ 0, 0, 16, 16 };
    static_cast<void>(::SetBkColor(memDc.Get(), RGB(1, 2, 3)));
    // shlwapi!Ordinal_197 (SHFillRectClr) sets BkColor=clr, fills via ExtTextOutW, restores old BkColor, and returns SetBkColor(hdc, old) == clr.
    ExpectValEq(SHLW::InvokeOrdinal_197(memDc.Get(), &rc, RGB(10, 20, 30)), static_cast<std::uint64_t>(RGB(10, 20, 30)), "Ordinal_197[SHFillRectClr_live]");
    ExpectValEq(SHLW::InvokeOrdinal_197(nullptr, &rc, 0U), 0xFFFFFFFFULL, "Ordinal_197[null]");
    static_cast<void>(::SelectObject(memDc.Get(), oldBmp));
    EXPECT_NE(::DeleteObject(hColorBmp), FALSE);

    ExpectBoolTrue(SHLW::InvokeOrdinal_299(memDc.Get(), 0, 0, 0U, &rc, L"Hi", 2U, nullptr), "Ordinal_299[ExtTextOutW_live]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_299(nullptr, 0, 0, 0U, &rc, L"Hi", 2U, nullptr), "Ordinal_299[null]");

    std::array<wchar_t, 16U> dtText{ L'H', L'i', L'\0' };
    ExpectValNe(SHLW::InvokeOrdinal_301(memDc.Get(), dtText.data(), 2, &rc, DT_CALCRECT, nullptr), 0ULL, "Ordinal_301[DrawTextExW_live]");
    ExpectValEq(SHLW::InvokeOrdinal_301(nullptr, dtText.data(), 2, &rc, DT_CALCRECT, nullptr), 0ULL, "Ordinal_301[null]");

    ExpectPtrNull(SHLW::InvokeOrdinal_543(nullptr), "Ordinal_543[CreateColorSpaceW_null]");

    // Missing resource negative probes (zero leaked HBITMAP/HICON/HCURSOR/HMENU/HACCEL)
    ExpectPtrNull(SHLW::InvokeOrdinal_66(selfInst, L"__cbnt_no_res__", L"RT_DATA"), "Ordinal_66[FindResourceW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_66(nullptr, nullptr, nullptr), "Ordinal_66[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_100(selfInst, L"__cbnt_no_acc__"), "Ordinal_100[LoadAcceleratorsW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_100(nullptr, nullptr), "Ordinal_100[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_101(selfInst, L"__cbnt_no_bmp__"), "Ordinal_101[LoadBitmapW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_101(nullptr, nullptr), "Ordinal_101[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_102(selfInst, L"__cbnt_no_cur__"), "Ordinal_102[LoadCursorW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_102(nullptr, nullptr), "Ordinal_102[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_103(selfInst, L"__cbnt_no_ico__"), "Ordinal_103[LoadIconW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_103(nullptr, nullptr), "Ordinal_103[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_104(selfInst, L"__cbnt_no_img__", IMAGE_BITMAP, 0, 0, 0U), "Ordinal_104[LoadImageW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_104(nullptr, nullptr, 0U, 0, 0, 0U), "Ordinal_104[null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_106(selfInst, L"__cbnt_no_mnu__"), "Ordinal_106[LoadMenuW_1]");
    ExpectPtrNull(SHLW::InvokeOrdinal_106(nullptr, nullptr), "Ordinal_106[null]");
    ExpectValEq(SHLW::InvokeOrdinal_107(selfInst, 65500U, clipBuf.data(), static_cast<std::int32_t>(clipBuf.size())), 0ULL, "Ordinal_107[LoadStringW_missing]");
    ExpectValEq(SHLW::InvokeOrdinal_107(nullptr, 0U, clipBuf.data(), 16), 0ULL, "Ordinal_107[null]");

    const auto rExtIco = SHLW::InvokeOrdinal_370(selfInst, L"C:\\Windows\\System32\\shell32.dll", 0U);
    ExpectPtrNonNull(rExtIco, "Ordinal_370[ExtractIconW_live]");
    ScopedX64Icon holdIco(rExtIco.value_or(nullptr));
    ExpectPtrNull(SHLW::InvokeOrdinal_370(selfInst, L"C:\\__cbnt_no_ico__.dll", 0U), "Ordinal_370[missing]");
#else
    EXPECT_NE(::GetModuleHandleW(L"shlwapi.dll"), nullptr);
#endif
}

TEST(Func_Raii_ShellShlwApi, ShlwApiX64RegistryAndPropertyBagRoundTripsRaii)
{
#if defined(_M_X64)
    ScopedX64Sta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedVolatileRegKey vKey(L"shlw_x64_reg");
    ASSERT_TRUE(vKey.Valid());

    // Live Reg*WrapW round-trip inside ScopedVolatileRegKey: 120, 121, 123, 124, 125, 126, 127, 128, 130, 347, 366
    const HKEY invalidHkey = std::bit_cast<HKEY>(INVALID_HANDLE_VALUE);
    ScopedX64RegKey subKey;
    ScopedX64RegKey badKey;
    std::uint32_t disp = 0U;
    ExpectWin32Ok(SHLW::InvokeOrdinal_120(vKey.Get(), L"Child120", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, subKey.Put(), &disp), "Ordinal_120[RegCreateKeyExWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_120(invalidHkey, L"Bad", 0U, nullptr, 0U, 0U, nullptr, badKey.Put(), &disp), "Ordinal_120[invalid]");
    subKey.Reset();

    // Re-open Child120 cleanly for value ops
    ScopedX64RegKey open124;
    ExpectWin32Ok(SHLW::InvokeOrdinal_124(vKey.Get(), L"Child120", open124.Put()), "Ordinal_124[RegOpenKeyWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_124(invalidHkey, L"Bad", badKey.Put()), "Ordinal_124[invalid]");

    ScopedX64RegKey open125;
    ExpectWin32Ok(SHLW::InvokeOrdinal_125(vKey.Get(), L"Child120", 0U, KEY_ALL_ACCESS, open125.Put()), "Ordinal_125[RegOpenKeyExWrapW_live]");
    ASSERT_NE(open125.Get(), nullptr);

    const wchar_t valStr[] = L"hello130";
    ExpectWin32Ok(SHLW::InvokeOrdinal_130(open125.Get(), L"Val130", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(&valStr[0]), static_cast<std::uint32_t>(sizeof(valStr))), "Ordinal_130[RegSetValueExWrapW_live]");
    ExpectWin32Ok(SHLW::InvokeOrdinal_130(open125.Get(), L"", 0U, REG_SZ, std::bit_cast<const std::uint8_t*>(&valStr[0]), static_cast<std::uint32_t>(sizeof(valStr))), "Ordinal_130[default_val]");

    std::uint32_t qType = 0U;
    std::array<std::uint8_t, 64U> qData{};
    std::uint32_t qBytes = static_cast<std::uint32_t>(qData.size());
    ExpectWin32Ok(SHLW::InvokeOrdinal_128(open125.Get(), L"Val130", nullptr, &qType, qData.data(), &qBytes), "Ordinal_128[RegQueryValueExWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_128(invalidHkey, L"Val130", nullptr, &qType, qData.data(), &qBytes), "Ordinal_128[invalid]");

    std::array<wchar_t, 64U> qvBuf{};
    std::int32_t qvBytes = static_cast<std::int32_t>(qvBuf.size() * sizeof(wchar_t));
    ExpectWin32Ok(SHLW::InvokeOrdinal_127(vKey.Get(), L"Child120", qvBuf.data(), &qvBytes), "Ordinal_127[RegQueryValueWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_127(invalidHkey, L"Child120", qvBuf.data(), &qvBytes), "Ordinal_127[invalid]");

    std::uint32_t nSub = 0U, nVal = 0U;
    ExpectWin32Ok(SHLW::InvokeOrdinal_126(vKey.Get(), nullptr, nullptr, nullptr, &nSub, nullptr, nullptr, &nVal, nullptr, nullptr, nullptr, nullptr), "Ordinal_126[RegQueryInfoKeyWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_126(invalidHkey, nullptr, nullptr, nullptr, &nSub, nullptr, nullptr, &nVal, nullptr, nullptr, nullptr, nullptr), "Ordinal_126[invalid]");

    std::array<wchar_t, 64U> ekBuf{};
    std::uint32_t ekLen = static_cast<std::uint32_t>(ekBuf.size());
    ExpectWin32Ok(SHLW::InvokeOrdinal_123(vKey.Get(), 0U, ekBuf.data(), &ekLen, nullptr, nullptr, nullptr, nullptr), "Ordinal_123[RegEnumKeyExWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_123(invalidHkey, 0U, ekBuf.data(), &ekLen, nullptr, nullptr, nullptr, nullptr), "Ordinal_123[invalid]");

    std::array<wchar_t, 64U> evBuf{};
    std::uint32_t evLen = static_cast<std::uint32_t>(evBuf.size());
    qBytes = static_cast<std::uint32_t>(qData.size());
    ExpectWin32Ok(SHLW::InvokeOrdinal_366(open125.Get(), 0U, evBuf.data(), &evLen, nullptr, &qType, qData.data(), &qBytes), "Ordinal_366[RegEnumValueWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_366(invalidHkey, 0U, evBuf.data(), &evLen, nullptr, &qType, qData.data(), &qBytes), "Ordinal_366[invalid]");

    ExpectWin32Ok(SHLW::InvokeOrdinal_347(open125.Get(), L"Val130"), "Ordinal_347[RegDeleteValueWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_347(invalidHkey, L"Val130"), "Ordinal_347[invalid]");

    open124.Reset();
    open125.Reset();
    ExpectWin32Ok(SHLW::InvokeOrdinal_121(vKey.Get(), L"Child120"), "Ordinal_121[RegDeleteKeyWrapW_live]");
    ExpectWin32Err(SHLW::InvokeOrdinal_121(invalidHkey, L"Child120"), "Ordinal_121[invalid]");
    ExpectWin32Err(SHLW::InvokeOrdinal_125(invalidHkey, L"Child120", 0U, KEY_READ, badKey.Put()), "Ordinal_125[invalid]");
    ExpectWin32Err(SHLW::InvokeOrdinal_130(invalidHkey, L"V", 0U, REG_SZ, nullptr, 0U), "Ordinal_130[invalid]");

    // Registry/ShellKey/Assoc boundary ordinals: 205, 206, 344, 381, 407, 408, 438, 439, 471, 472, 491, 516..519, 576, 635
    ExpectWin32Err(SHLW::InvokeOrdinal_205(invalidHkey, "s", "v", &qType, qData.data(), &qBytes), "Ordinal_205[inv1]");
    ExpectWin32Err(SHLW::InvokeOrdinal_205(nullptr, "s", "v", &qType, qData.data(), &qBytes), "Ordinal_205[null]");
    ExpectWin32Err(SHLW::InvokeOrdinal_206(invalidHkey, L"s", L"v", &qType, qData.data(), &qBytes), "Ordinal_206[inv1]");
    ExpectWin32Err(SHLW::InvokeOrdinal_206(nullptr, L"s", L"v", &qType, qData.data(), &qBytes), "Ordinal_206[null]");

    constexpr GUID kMissingClsid344{ 0x8F11C2D3U, 0x9A44U, 0x4E55U, { 0xA1U, 0xB2U, 0xC3U, 0xD4U, 0xE5U, 0xF6U, 0x07U, 0x18U } };
    HKEY outClsidKey = nullptr;
    ExpectHrErr(SHLW::InvokeOrdinal_344(&kMissingClsid344, L"NoSub", FALSE, FALSE, KEY_READ, &outClsidKey), "Ordinal_344[SHRegGetCLSIDKey_1]");
    if (outClsidKey != nullptr)
    {
        ::RegCloseKey(outClsidKey);
        outClsidKey = nullptr;
    }
    ExpectHrErr(SHLW::InvokeOrdinal_344(&kMissingClsid344, L"", FALSE, FALSE, KEY_READ, &outClsidKey), "Ordinal_344[SHRegGetCLSIDKey_2]");
    if (outClsidKey != nullptr)
    {
        ::RegCloseKey(outClsidKey);
        outClsidKey = nullptr;
    }

    ExpectHrErr(SHLW::InvokeOrdinal_381(nullptr, nullptr), "Ordinal_381[AssocCopyVerbs_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_381(vKey.Get(), vKey.Get()), "Ordinal_381[AssocCopyVerbs_same]");
    ExpectHrErr(SHLW::InvokeOrdinal_407(0U, qvBuf.data(), 0U, &outClsidKey), "Ordinal_407[AssocMakeProgid_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_407(1U, qvBuf.data(), 0U, &outClsidKey), "Ordinal_407[AssocMakeProgid_2]");
    ExpectHrErr(SHLW::InvokeOrdinal_408(0U, nullptr, nullptr, 0U), "Ordinal_408[AssocMakeShell_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_408(1U, vKey.Get(), nullptr, 0U), "Ordinal_408[AssocMakeShell_2]");

    std::array<char, 64U> uiStrA{};
    ExpectHrErr(SHLW::InvokeOrdinal_438(0U, nullptr, nullptr, 0), "Ordinal_438[SHLoadRegUIStringA_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_438(0U, "no_val", uiStrA.data(), 0), "Ordinal_438[zero]");
    ExpectHrErr(SHLW::InvokeOrdinal_439(nullptr, nullptr, nullptr, 0U), "Ordinal_439[SHLoadRegUIStringW_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_439(invalidHkey, L"no_val", qvBuf.data(), 0U), "Ordinal_439[zero]");

    void* bagOut = nullptr;
    GUID bogusIidMut = kX64BogusIid;
    ExpectHrErr(SHLW::InvokeOrdinal_471(invalidHkey, L"", 0, &bogusIidMut, &bagOut), "Ordinal_471[SHCreatePropertyBagOnRegKey_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_471(nullptr, L"", 0, &bogusIidMut, &bagOut), "Ordinal_471[2]");
    std::array<std::uint16_t, 8U> emptyW16{ 0U };
    std::uint64_t bagOutQ = 0ULL;
    ExpectHrErr(SHLW::InvokeOrdinal_472(emptyW16.data(), L"", 1, 1U, &bagOutQ), "Ordinal_472[SHCreatePropertyBagOnProfileSection_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_472(emptyW16.data(), L"", 0, 0U, &bagOutQ), "Ordinal_472[2]");
    ExpectHrErr(SHLW::InvokeOrdinal_576(invalidHkey, L"", 0, 0, &bogusIidMut, &bagOut), "Ordinal_576[inv1]");
    ExpectHrErr(SHLW::InvokeOrdinal_576(nullptr, L"", 0, 0, &bogusIidMut, &bagOut), "Ordinal_576[null]");

    ExpectPtrNull(SHLW::InvokeOrdinal_491(0, nullptr, 0), "Ordinal_491[SHGetShellKey_null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_491(0, L"__cbnt_no_sk__", 0), "Ordinal_491[missing]");
    ExpectPtrNull(SHLW::InvokeOrdinal_635(0, nullptr, 0, 0U), "Ordinal_635[SHGetShellKeyEx_null]");
    ExpectPtrNull(SHLW::InvokeOrdinal_635(0, L"__cbnt_no_sk__", 0, 0U), "Ordinal_635[missing]");

    ExpectHrErr(SHLW::InvokeOrdinal_516(0, L"__cbnt_no_sk__", L"v", &qType, qData.data(), &qBytes), "Ordinal_516[SKGetValueW_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_516(0, L"", L"", &qType, qData.data(), &qBytes), "Ordinal_516[2]");
    ExpectHrErr(SHLW::InvokeOrdinal_517(0, L"__cbnt_no_sk__", L"v", 0U, nullptr, 0U), "Ordinal_517[SKSetValueW]");
    ExpectHrErr(SHLW::InvokeOrdinal_518(0, L"__cbnt_no_sk__", L"v"), "Ordinal_518[SKDeleteValueW]");
    ExpectHrErr(SHLW::InvokeOrdinal_519(0, L"__cbnt_no_sk__", L"v", &qType, &bagOut, &qBytes), "Ordinal_519[SKAllocValueW_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_519(0, L"", L"", &qType, &bagOut, &qBytes), "Ordinal_519[2]");

    // Live SHCreatePropertyBagOnMemory (477) + ALL SHPropertyBag_Write*/Read*/Delete round-trips (505..508, 520..532, 534, 535, 577, 578, 613, 637)
    ScopedX64ComPtr memBag;
    ExpectHrOk(SHLW::InvokeOrdinal_477(STGM_READWRITE, &kX64IidIPropertyBag, memBag.Put()), "Ordinal_477[SHCreatePropertyBagOnMemory_live]");
    ASSERT_NE(memBag.Get(), nullptr);
    ExpectHrErr(SHLW::InvokeOrdinal_477(0U, &kX64BogusIid, &bagOut), "Ordinal_477[bogus_iid]");

    ExpectHrOk(SHLW::InvokeOrdinal_506(memBag.Get(), L"P_Guid", &kX64IidIUnknown), "Ordinal_506[WriteGUID]");
    GUID readGuid{};
    ExpectHrOk(SHLW::InvokeOrdinal_505(memBag.Get(), L"P_Guid", &readGuid), "Ordinal_505[ReadGUID]");
    EXPECT_EQ(std::memcmp(&readGuid, &kX64IidIUnknown, sizeof(GUID)), 0);

    ExpectHrOk(SHLW::InvokeOrdinal_508(memBag.Get(), L"P_Dword", 0x12345678U), "Ordinal_508[WriteDWORD]");
    std::uint32_t readDw = 0U;
    ExpectHrOk(SHLW::InvokeOrdinal_507(memBag.Get(), L"P_Dword", &readDw), "Ordinal_507[ReadDWORD]");
    EXPECT_EQ(readDw, 0x12345678U);

    POINTL inPtL{ 10, 20 };
    ExpectHrOk(SHLW::InvokeOrdinal_522(memBag.Get(), L"P_PtL", &inPtL), "Ordinal_522[WritePOINTL]");
    POINTL readPtL{};
    ExpectHrOk(SHLW::InvokeOrdinal_521(memBag.Get(), L"P_PtL", &readPtL), "Ordinal_521[ReadPOINTL]");
    EXPECT_EQ(readPtL.x, 10);
    EXPECT_EQ(readPtL.y, 20);

    RECTL inRcL{ 1, 2, 3, 4 };
    RECTL readRcL{};
    ExpectHrOk(SHLW::InvokeOrdinal_524(memBag.Get(), L"P_RcL", &inRcL), "Ordinal_524[WriteRECTL]");
    ExpectHrOk(SHLW::InvokeOrdinal_523(memBag.Get(), L"P_RcL", &readRcL), "Ordinal_523[ReadRECTL]");
    EXPECT_EQ(readRcL.right, 3);

    POINTS inPtS{ 5, 6 };
    POINTS readPtS{};
    ExpectHrOk(SHLW::InvokeOrdinal_526(memBag.Get(), L"P_PtS", &inPtS), "Ordinal_526[WritePOINTS]");
    ExpectHrOk(SHLW::InvokeOrdinal_525(memBag.Get(), L"P_PtS", &readPtS), "Ordinal_525[ReadPOINTS]");
    EXPECT_EQ(readPtS.x, 5);

    ExpectHrOk(SHLW::InvokeOrdinal_528(memBag.Get(), L"P_Short", 321), "Ordinal_528[WriteSHORT]");
    std::int16_t readSh = 0;
    ExpectHrOk(SHLW::InvokeOrdinal_527(memBag.Get(), L"P_Short", &readSh), "Ordinal_527[ReadSHORT]");
    EXPECT_EQ(readSh, 321);

    ExpectHrOk(SHLW::InvokeOrdinal_530(memBag.Get(), L"P_Long", 98765), "Ordinal_530[WriteLONG]");
    std::int32_t readLg = 0;
    ExpectHrOk(SHLW::InvokeOrdinal_529(memBag.Get(), L"P_Long", &readLg), "Ordinal_529[ReadLONG]");
    EXPECT_EQ(readLg, 98765);

    ExpectHrOk(SHLW::InvokeOrdinal_578(memBag.Get(), L"P_U64", 0x1122334455667788ULL), "Ordinal_578[WriteULONGLONG]");
    std::uint64_t readU64 = 0ULL;
    ExpectHrOk(SHLW::InvokeOrdinal_577(memBag.Get(), L"P_U64", &readU64), "Ordinal_577[ReadULONGLONG]");
    EXPECT_EQ(readU64, 0x1122334455667788ULL);

    ExpectHrOk(SHLW::InvokeOrdinal_613(memBag.Get(), L"P_PKey", &PKEY_ItemNameDisplay), "Ordinal_613[WritePropertyKey]");
    ExpectHrOk(SHLW::InvokeOrdinal_637(memBag.Get(), L"P_Unk", memBag.Get()), "Ordinal_637[WriteUnknown]");

    ScopedX64ComPtr memStm;
    ASSERT_EQ(::CreateStreamOnHGlobal(nullptr, TRUE, std::bit_cast<IStream**>(memStm.Put())), S_OK);
    ExpectHrOk(SHLW::InvokeOrdinal_532(memBag.Get(), L"P_Stm", memStm.Get()), "Ordinal_532[WriteStream]");
    ScopedX64ComPtr readStm;
    ExpectHrOk(SHLW::InvokeOrdinal_531(memBag.Get(), L"P_Stm", readStm.Put()), "Ordinal_531[ReadStream]");

    // WriteBSTR + ReadBSTR (520), WriteBOOL (499) + ReadBOOL (534), Delete (535)
    BSTR inBstr = ::SysAllocString(L"bag_bstr");
    ASSERT_NE(inBstr, nullptr);
    ExpectHrOk(SHLW::InvokeSHPropertyBag_WriteBSTR(memBag.Get(), L"P_Bstr", inBstr), "SHPropertyBag_WriteBSTR[for_520]");
    ::SysFreeString(inBstr);
    BSTR readBstr = nullptr;
    ExpectHrOk(SHLW::InvokeOrdinal_520(memBag.Get(), L"P_Bstr", &readBstr), "Ordinal_520[ReadBSTR]");
    if (readBstr != nullptr)
    {
        EXPECT_STREQ(readBstr, L"bag_bstr");
        ::SysFreeString(readBstr);
    }
    ExpectHrOk(SHLW::InvokeOrdinal_499(memBag.Get(), L"P_Bool", TRUE), "Ordinal_499[WriteBOOL_live]");
    std::int32_t readBool = 0;
    ExpectHrOk(SHLW::InvokeOrdinal_534(memBag.Get(), L"P_Bool", &readBool), "Ordinal_534[ReadBOOL]");
    EXPECT_EQ(readBool, TRUE);
    ExpectHrOk(SHLW::InvokeOrdinal_535(memBag.Get(), L"P_Unk"), "Ordinal_535[Delete]");
#else
    EXPECT_NE(::GetModuleHandleW(L"shlwapi.dll"), nullptr);
#endif
}

TEST(Func_Raii_ShellShlwApi, ShlwApiX64ComHelpersRestrictionsAndMiscOrdinalsRaii)
{
#if defined(_M_X64)
    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());

    // 198, 200, 202, 208, 266, 267, 271, 413, 485, 486, 509, 514, 533, 536, 537, 539, 545, 561, 571, 581, 611, 627, 628, 632, 638, 646, 647, 648
    std::array<std::uint32_t, 4U> mapK{ 1U, 2U, 3U, 4U };
    std::array<std::uint32_t, 4U> mapV{ 10U, 20U, 30U, 40U };
    ExpectValEq(SHLW::InvokeOrdinal_198(mapK.data(), mapV.data(), 4, 2U), 20ULL, "Ordinal_198[SHSearchMapInt_hit]");
    ExpectValEq(SHLW::InvokeOrdinal_198(mapK.data(), mapV.data(), 0, 99U), 0xFFFFFFFFULL, "Ordinal_198[miss]");

    std::array<std::uint8_t, 64U> scratch{};
    std::uint64_t qOut = 0ULL;
    std::uint32_t uOut = 0U;
    ExpectHrErr(SHLW::InvokeOrdinal_200(nullptr, 0, &qOut, 0U, &uOut, 0U), "Ordinal_200[MayQSForward_0]");
    ExpectHrErr(SHLW::InvokeOrdinal_200(nullptr, 0, &qOut, 1U, &uOut, 0U), "Ordinal_200[MayQSForward_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_202(&qOut, 0, &uOut), "Ordinal_202[IsQSForward_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_202(&qOut, 1, &uOut), "Ordinal_202[IsQSForward_2]");

    std::array<std::uint8_t, 64U> fdsaHdr{};
    std::array<std::uint8_t, 64U> fdsaStatic{};
    ExpectBoolTrue(SHLW::InvokeOrdinal_208(4, 4, std::bit_cast<std::uintptr_t>(fdsaHdr.data()), fdsaStatic.data(), 4), "Ordinal_208[FDSA_Initialize_live]");
    ExpectValEq(SHLW::InvokeOrdinal_209(std::bit_cast<std::uintptr_t>(fdsaHdr.data())), 1ULL, "Ordinal_209[FDSA_Destroy_after_208]");
    ExpectBoolTrue(SHLW::InvokeOrdinal_208(0, 0, 0U, fdsaStatic.data(), 0), "Ordinal_208[FDSA_Initialize_0]");

    struct LocalRestrItem
    {
        std::uint32_t id;
        const wchar_t* key;
        const wchar_t* val;
    };
    const LocalRestrItem restrItem{ 99999U, L"__cbnt_no_restr2__", L"__cbnt_val__" };
    std::int32_t restrCache = 0;
    ExpectValEq(SHLW::InvokeOrdinal_266(0U, L"__cbnt_no_restr__", 0U, &uOut, 0U, &restrCache), 0ULL, "Ordinal_266[SHRestrictionLookup_1]");
    ExpectValEq(SHLW::InvokeOrdinal_266(0U, L"__cbnt_no_restr2__", std::bit_cast<std::uintptr_t>(&restrItem), &uOut, 1U, &restrCache), 0ULL, "Ordinal_266[2]");
    ExpectHrErr(SHLW::InvokeOrdinal_267(0U, scratch.data(), 0U, &qOut), "Ordinal_267[SHWeakQueryInterface_1]");
    ExpectHrErr(SHLW::InvokeOrdinal_267(0U, nullptr, 0U, &qOut), "Ordinal_267[2]");
    ExpectValEq(SHLW::InvokeOrdinal_271(nullptr, nullptr, nullptr), 0ULL, "Ordinal_271[SHGetRestriction_null]");
    ExpectValEq(SHLW::InvokeOrdinal_271(L"", L"", L""), 0ULL, "Ordinal_271[empty]");

    ExpectValEq(SHLW::InvokeOrdinal_413('7'), 0ULL, "Ordinal_413[SHGetMachineInfo_bad1]");
    ExpectValEq(SHLW::InvokeOrdinal_413('A'), 0ULL, "Ordinal_413[SHGetMachineInfo_bad2]");
    ExpectValEq(SHLW::InvokeOrdinal_485('7'), 0x37ULL, "Ordinal_485[ch7]");
    ExpectValEq(SHLW::InvokeOrdinal_485('A'), 0x41ULL, "Ordinal_485[chA]");
    ExpectValEq(SHLW::InvokeOrdinal_485(static_cast<std::int32_t>(HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND))), static_cast<std::int32_t>(STG_E_FILENOTFOUND), "Ordinal_485[map_fnf_to_stg]");

    std::uint32_t u1 = 0U, u2 = 0U, u3 = 0U;
    ExpectValEq(SHLW::InvokeOrdinal_486(0, 0, &u1, &u2, &u3), 0ULL, "Ordinal_486[1]");
    ExpectValEq(SHLW::InvokeOrdinal_486(1, 0, &u1, &u2, &u3), 0ULL, "Ordinal_486[2]");

    ExpectHrErr(SHLW::InvokeOrdinal_509(nullptr, 0U, 0U), "Ordinal_509[IUnknown_OnFocusChangeIS_0]");
    ExpectHrErr(SHLW::InvokeOrdinal_509(nullptr, 0U, 1U), "Ordinal_509[1]");
    ExpectHrErr(SHLW::InvokeOrdinal_514(nullptr, 0U, 0U, nullptr), "Ordinal_514[null]");

    std::array<wchar_t, 64U> resNameBuf{};
    ExpectValNe(SHLW::InvokeOrdinal_533(resNameBuf.data(), static_cast<std::uint32_t>(resNameBuf.size()), 0), 0ULL, "Ordinal_533[SHGetPerScreenResName_live]");
    ExpectValEq(SHLW::InvokeOrdinal_533(nullptr, 0U, 0), 0ULL, "Ordinal_533[null]");

    ExpectHrErr(SHLW::InvokeOrdinal_536(nullptr, 0U, 0U, 0U), "Ordinal_536[IUnknown_QueryServicePropertyBag_0]");
    ExpectHrErr(SHLW::InvokeOrdinal_536(nullptr, 1U, 0U, 0U), "Ordinal_536[1]");

    std::uint32_t spiVal = 0U;
    // Ordinal_537 (SHBoolSystemParametersInfo) returns ERROR_INVALID_PARAMETER (87) for unmapped non-0x3000 actions (0U),
    // and forwards 0x3000-masked actions (0xFFFFU) to SystemParametersInfoW which returns BOOL FALSE (0).
    ExpectWin32Err(SHLW::InvokeOrdinal_537(0U, &spiVal), "Ordinal_537[SHBoolSystemParametersInfo_bad0]");
    ExpectBoolFalse(SHLW::InvokeOrdinal_537(0xFFFFU, &spiVal), "Ordinal_537[SHBoolSystemParametersInfo_bad1]");

    ExpectHrErr(SHLW::InvokeOrdinal_539(nullptr, nullptr, 0), "Ordinal_539[IUnknown_ShowBrowserBar_null]");
    ExpectHrErr(SHLW::InvokeOrdinal_545(nullptr, 0U, 0U, 0U, nullptr, 0), "Ordinal_545[SHForwardContextMenuMsg_0]");
    ExpectHrErr(SHLW::InvokeOrdinal_545(nullptr, 1U, 0U, 0U, &qOut, 0), "Ordinal_545[1]");

    ExpectValEq(SHLW::InvokeOrdinal_561(L""), 0x1806ULL, "Ordinal_561[AssocGetUrlAction_empty]");
    ExpectHrErr(SHLW::InvokeOrdinal_571(win.Get(), nullptr, nullptr, 0U, 0, nullptr, nullptr), "Ordinal_571[SHInvokeCommandWithFlagsAndSite_null]");

    // Ordinal_581 (CalculateAspectRatio) writes normalized RECT {0, 0, cx, cy} and leaves cx (16) in EAX.
    std::array<std::int32_t, 4U> arIn{ 16, 9, 0, 0 };
    std::array<std::int32_t, 4U> arOut{ 0, 0, 320, 180 };
    ExpectValEq(SHLW::InvokeOrdinal_581(arIn.data(), 1, arOut.data()), 16ULL, "Ordinal_581[CalculateAspectRatio_1]");
    EXPECT_EQ(arOut[0], 0);
    EXPECT_EQ(arOut[1], 0);
    EXPECT_EQ(arOut[2], 16);
    EXPECT_EQ(arOut[3], 9);
    std::array<std::int32_t, 4U> arOut0{ 0, 0, 160, 90 };
    ExpectValEq(SHLW::InvokeOrdinal_581(arIn.data(), 0, arOut0.data()), 16ULL, "Ordinal_581[CalculateAspectRatio_0]");
    EXPECT_EQ(arOut0[0], 0);
    EXPECT_EQ(arOut0[1], 0);
    EXPECT_EQ(arOut0[2], 16);
    EXPECT_EQ(arOut0[3], 9);

    ExpectHrErr(SHLW::InvokeOrdinal_611(nullptr), "Ordinal_611[null]");
    std::int64_t out627 = 0LL;
    ExpectHrErr(SHLW::InvokeOrdinal_627(L"__cbnt_a__", L"__cbnt_b__", L"__cbnt_c__", &out627), "Ordinal_627[missing1]");
    ExpectHrErr(SHLW::InvokeOrdinal_627(L"", L"", L"", &out627), "Ordinal_627[missing2]");

    void* out628 = nullptr;
    ExpectHrErr(SHLW::InvokeOrdinal_628(::GetModuleHandleW(nullptr), L"__cbnt_no_628__", L"RT_DATA", &out628), "Ordinal_628[missing1]");
    ExpectHrErr(SHLW::InvokeOrdinal_628(nullptr, L"", L"", &out628), "Ordinal_628[missing2]");

    ExpectValEq(SHLW::InvokeOrdinal_632(1), 0ULL, "Ordinal_632[1]");
    ExpectValEq(SHLW::InvokeOrdinal_632('7'), 0ULL, "Ordinal_632[ch7]");
    ExpectHrErr(SHLW::InvokeOrdinal_638(nullptr, 0U), "Ordinal_638[IUnknown_TranslateAcceleratorGlobal_null]");

    std::array<wchar_t, 64U> buf646{};
    ExpectHrErr(SHLW::InvokeOrdinal_646(buf646.data(), 1U, 1U, 1U, 1U, 1U, scratch.data()), "Ordinal_646[bad1]");
    ExpectHrErr(SHLW::InvokeOrdinal_646(buf646.data(), 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, scratch.data()), "Ordinal_646[bad_max]");
    ExpectHrErr(SHLW::InvokeOrdinal_647(buf646.data(), 1U, 1U, 1, 1, 1U, &out628), "Ordinal_647[bad1]");
    ExpectHrErr(SHLW::InvokeOrdinal_647(buf646.data(), 0xFFFFFFFFU, 0xFFFFFFFFU, -1, -1, 0xFFFFFFFFU, &out628), "Ordinal_647[bad_max]");
    ExpectValEq(SHLW::InvokeOrdinal_648(INVALID_HANDLE_VALUE, 1U, 1U), 0xFFFFFFFFULL, "Ordinal_648[inv1]");
    ExpectValEq(SHLW::InvokeOrdinal_648(INVALID_HANDLE_VALUE, 0U, 0U), 0xFFFFFFFFULL, "Ordinal_648[inv0]");
#else
    // SysWOW64\shlwapi.dll shifts ordinals >= 500 so Ordinal 500 maps to named AssocCreate (6-arg __stdcall) and
    // Ordinal 502 maps to named AssocIsDangerous (1-arg __stdcall) instead of x64 ualstrcpynW/ualstrcmpW;
    // verify resolution presence without invoking under the incompatible x64 signatures.
    EXPECT_TRUE(SHLW::ResolveOrdinal_500().has_value());
    EXPECT_TRUE(SHLW::ResolveOrdinal_502().has_value());
#endif
}
