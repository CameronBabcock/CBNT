/// @file FuncRaii_ShellShlwApi_Shell32.cpp
/// @brief Strongly-typed C++23 RAII functional tests for named shell32.dll exports:
///        live PIDL round-trips, known/special folder queries, live HDROP drag-and-drop,
///        icons/menus/image lists, Shell COM item/folder/property-store objects,
///        disk free space, volatile registry stream, path utilities, and SHELL32_* helpers.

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
#include <shellapi.h>
#include <shlwapi.h>
#include <knownfolders.h>
#include <propkey.h>

#include "Layers/ComBaseExports.h"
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
#include <optional>
#include <string>
#include <vector>

namespace
{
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

constexpr GUID kShellBogusIid{ 0x6A41E9B1U, 0x3C22U, 0x4F01U, { 0x81U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0xE1U } };
constexpr GUID kIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIShellItem{ 0x43826D1EU, 0xE718U, 0x42EEU, { 0xBCU, 0x55U, 0xA1U, 0xE2U, 0x61U, 0xC3U, 0x7BU, 0xFEU } };
constexpr GUID kIidIShellFolder{ 0x000214E6U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIDataObject{ 0x0000010EU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kIidIImageList{ 0x46EB5926U, 0x582EU, 0x4017U, { 0x9FU, 0xDFU, 0xE8U, 0x99U, 0x8DU, 0xAAU, 0x09U, 0x50U } };
constexpr GUID kIidIPropertyStore{ 0x886D8EEBU, 0x8CF2U, 0x4446U, { 0x8DU, 0x02U, 0xCDU, 0xBAU, 0x1DU, 0xBDU, 0xCFU, 0x99U } };
constexpr GUID kIidIQueryAssociations{ 0xC46CA590U, 0x3C3FU, 0x11D2U, { 0xBEU, 0xE6U, 0x00U, 0x00U, 0xF8U, 0x05U, 0xCAU, 0x57U } };
constexpr GUID kIidIShellItemArray{ 0xB63EA76DU, 0x1F85U, 0x456FU, { 0xA1U, 0x9CU, 0x48U, 0x15U, 0x9EU, 0xFAU, 0x85U, 0x8BU } };
constexpr GUID kFolderIdWindows{ 0xF38BF404U, 0x1D43U, 0x42F2U, { 0x93U, 0x05U, 0x67U, 0xDEU, 0x0BU, 0x28U, 0xFCU, 0x23U } };
constexpr GUID kFolderIdSystem{ 0x1AC14E77U, 0x02E7U, 0x4E5DU, { 0xB7U, 0x44U, 0x2EU, 0xB1U, 0xAEU, 0x51U, 0x98U, 0xB7U } };
constexpr GUID kFolderIdProfile{ 0x5E6C858FU, 0x0E22U, 0x4760U, { 0x9AU, 0xFEU, 0xEAU, 0x33U, 0x17U, 0xB6U, 0x71U, 0x73U } };

class ScopedShellSta final
{
public:
    ScopedShellSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_shouldUninit = (hr == S_OK || hr == S_FALSE);
        m_ok = (m_shouldUninit || hr == RPC_E_CHANGED_MODE);
    }
    ScopedShellSta(const ScopedShellSta&) = delete;
    ScopedShellSta& operator=(const ScopedShellSta&) = delete;
    ~ScopedShellSta() noexcept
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

class ScopedPidl final
{
public:
    explicit ScopedPidl(void* pidl = nullptr) noexcept : m_pidl(pidl) {}
    ScopedPidl(const ScopedPidl&) = delete;
    ScopedPidl& operator=(const ScopedPidl&) = delete;
    ~ScopedPidl() noexcept { Reset(); }

    void Reset(void* pidl = nullptr) noexcept
    {
        if (m_pidl != nullptr)
        {
            ::CoTaskMemFree(m_pidl);
        }
        m_pidl = pidl;
    }

    [[nodiscard]] void* Get() const noexcept { return m_pidl; }
    [[nodiscard]] void** Put() noexcept
    {
        Reset();
        return &m_pidl;
    }

private:
    void* m_pidl{ nullptr };
};

class ScopedCoTaskWStr final
{
public:
    ScopedCoTaskWStr() noexcept = default;
    ScopedCoTaskWStr(const ScopedCoTaskWStr&) = delete;
    ScopedCoTaskWStr& operator=(const ScopedCoTaskWStr&) = delete;
    ~ScopedCoTaskWStr() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_str != nullptr)
        {
            ::CoTaskMemFree(m_str);
            m_str = nullptr;
        }
    }

    [[nodiscard]] wchar_t* Get() const noexcept { return m_str; }
    [[nodiscard]] wchar_t** Put() noexcept
    {
        Reset();
        return &m_str;
    }

private:
    wchar_t* m_str{ nullptr };
};

class ScopedShellComPtr final
{
public:
    explicit ScopedShellComPtr(void* p = nullptr) noexcept : m_ptr(p) {}
    ScopedShellComPtr(const ScopedShellComPtr&) = delete;
    ScopedShellComPtr& operator=(const ScopedShellComPtr&) = delete;
    ~ScopedShellComPtr() noexcept { Reset(); }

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

class ScopedIcon final
{
public:
    explicit ScopedIcon(HICON h = nullptr) noexcept : m_icon(h) {}
    ScopedIcon(const ScopedIcon&) = delete;
    ScopedIcon& operator=(const ScopedIcon&) = delete;
    ~ScopedIcon() noexcept { Reset(); }

    void Reset(HICON h = nullptr) noexcept
    {
        if (m_icon != nullptr && m_icon != std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U)))
        {
            static_cast<void>(::DestroyIcon(m_icon));
        }
        m_icon = h;
    }

    [[nodiscard]] HICON Get() const noexcept { return m_icon; }

private:
    HICON m_icon{ nullptr };
};

class ScopedPopupMenu final
{
public:
    ScopedPopupMenu() noexcept : m_menu(::CreatePopupMenu()) {}
    ScopedPopupMenu(const ScopedPopupMenu&) = delete;
    ScopedPopupMenu& operator=(const ScopedPopupMenu&) = delete;
    ~ScopedPopupMenu() noexcept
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

class ScopedGlobalDrop final
{
public:
    ScopedGlobalDrop() noexcept = default;
    ScopedGlobalDrop(const ScopedGlobalDrop&) = delete;
    ScopedGlobalDrop& operator=(const ScopedGlobalDrop&) = delete;
    ~ScopedGlobalDrop() noexcept { Reset(); }

    void Reset() noexcept
    {
        if (m_hMem != nullptr)
        {
            static_cast<void>(::GlobalFree(m_hMem));
            m_hMem = nullptr;
        }
    }

    bool InitWide(const std::wstring& filePath, POINT pt, BOOL fNc) noexcept
    {
        Reset();
        const std::size_t strBytes = (filePath.size() + 2U) * sizeof(wchar_t);
        const std::size_t totalBytes = sizeof(DROPFILES) + strBytes;
        HGLOBAL h = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, totalBytes);
        if (h == nullptr)
        {
            return false;
        }
        void* p = ::GlobalLock(h);
        if (p == nullptr)
        {
            static_cast<void>(::GlobalFree(h));
            return false;
        }
        DROPFILES df{};
        df.pFiles = static_cast<DWORD>(sizeof(DROPFILES));
        df.pt = pt;
        df.fNC = fNc;
        df.fWide = TRUE;
        std::memcpy(p, &df, sizeof(df));
        std::memcpy(static_cast<std::uint8_t*>(p) + sizeof(df), filePath.c_str(), (filePath.size() + 1U) * sizeof(wchar_t));
        static_cast<void>(::GlobalUnlock(h));
        m_hMem = h;
        return true;
    }

    [[nodiscard]] HGLOBAL Get() const noexcept { return m_hMem; }
    [[nodiscard]] HGLOBAL Release() noexcept
    {
        HGLOBAL h = m_hMem;
        m_hMem = nullptr;
        return h;
    }

private:
    HGLOBAL m_hMem{ nullptr };
};

int ChildRaiiShell32Isolated()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    Fix::ChildOutcomeTracker v;

    // Isolated SHUpdateRecycleBinIcon (queues async Shell threadpool work item; returns TRUE=1)
    v.VerifyEq(SH32::InvokeSHUpdateRecycleBinIcon(), 1ULL, "SHUpdateRecycleBinIcon[1]");
    v.VerifyEq(SH32::InvokeSHUpdateRecycleBinIcon(), 1ULL, "SHUpdateRecycleBinIcon[2]");

    // Isolated positive round-trip for Set/GetCurrentProcessExplicitAppUserModelID
    v.VerifyHrOk(SH32::InvokeSetCurrentProcessExplicitAppUserModelID(L"CBNT.Raii.Shell32.AppId"), "SetCurrentProcessExplicitAppUserModelID[live]");
    ScopedCoTaskWStr fetchedId;
    v.VerifyHrOk(SH32::InvokeGetCurrentProcessExplicitAppUserModelID(fetchedId.Put()), "GetCurrentProcessExplicitAppUserModelID[live]");
    v.VerifyCond(fetchedId.Get() != nullptr && std::wcscmp(fetchedId.Get(), L"CBNT.Raii.Shell32.AppId") == 0, "GetCurrentProcessExplicitAppUserModelID[match]");

    return v.ExitCode();
}

const Fix::ChildSpecRegistrar g_regRaiiShell32Isolated("raii_shell32_named_isolated", &ChildRaiiShell32Isolated);

// --- Shell32 Ordinal Helpers ---

constexpr GUID kOrdBogusIid{ 0x91B2C3D4U, 0x2233U, 0x4455U, { 0x66U, 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xEEU } };
constexpr GUID kOrdIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

class ScopedOrdComSta final
{
public:
    ScopedOrdComSta() noexcept
    {
        const HRESULT hr = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        m_shouldUninit = (hr == S_OK || hr == S_FALSE);
        m_ok = (m_shouldUninit || hr == RPC_E_CHANGED_MODE);
    }
    ScopedOrdComSta(const ScopedOrdComSta&) = delete;
    ScopedOrdComSta& operator=(const ScopedOrdComSta&) = delete;
    ~ScopedOrdComSta() noexcept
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

class ScopedOrdPidl final
{
public:
    explicit ScopedOrdPidl(void* p = nullptr) noexcept : m_pidl(p) {}
    ScopedOrdPidl(const ScopedOrdPidl&) = delete;
    ScopedOrdPidl& operator=(const ScopedOrdPidl&) = delete;
    ~ScopedOrdPidl() noexcept { Reset(); }

    void Reset(void* p = nullptr) noexcept
    {
        if (m_pidl != nullptr)
        {
            ::CoTaskMemFree(m_pidl);
        }
        m_pidl = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_pidl; }
    [[nodiscard]] void* Release() noexcept
    {
        void* p = m_pidl;
        m_pidl = nullptr;
        return p;
    }

private:
    void* m_pidl{ nullptr };
};

class ScopedOrdComPtr final
{
public:
    explicit ScopedOrdComPtr(void* p = nullptr) noexcept : m_ptr(p) {}
    ScopedOrdComPtr(const ScopedOrdComPtr&) = delete;
    ScopedOrdComPtr& operator=(const ScopedOrdComPtr&) = delete;
    ~ScopedOrdComPtr() noexcept { Reset(); }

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

#if defined(_M_X64)
template <typename Fn>
bool RunOrdSeh(Fn&& fn) noexcept
{
    __try
    {
        fn();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
    return true;
}
#endif

} // namespace

TEST(Func_Raii_ShellShlwApi, Shell32PidlsKnownFoldersAndShellObjectsRaii)
{
    ScopedShellSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"sh32_pidl");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring tempPathW = tempDir.Path();
    std::string tempPathA;
    tempPathA.reserve(tempPathW.size());
    for (const wchar_t ch : tempPathW)
    {
        tempPathA.push_back(static_cast<char>(ch & 0x7FU));
    }

    // Live PIDL creation (ILCreateFromPath, ILCreateFromPathA, SHILCreateFromPath, SHSimpleIDListFromPath) + null/nonexistent boundaries
    ScopedPidl pidlDir;
    const auto rCreateW = SH32::InvokeILCreateFromPath(tempPathW.c_str());
    ExpectPtrNonNull(rCreateW, "ILCreateFromPath[live_tempdir]");
    pidlDir.Reset(rCreateW.value_or(nullptr));
    ASSERT_NE(pidlDir.Get(), nullptr);
    ExpectPtrNull(SH32::InvokeILCreateFromPath(nullptr), "ILCreateFromPath[null]");

    ScopedPidl pidlDirA;
    const auto rCreateA = SH32::InvokeILCreateFromPathA(tempPathA.c_str());
    ExpectPtrNonNull(rCreateA, "ILCreateFromPathA[live_tempdir]");
    pidlDirA.Reset(rCreateA.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeILCreateFromPathA("C:\\__cbnt_no_such_shell32_path__"), "ILCreateFromPathA[nonexistent]");

    ScopedPidl pidlShil;
    std::uint32_t rgfAttrs = SFGAO_FOLDER;
    ExpectHrOk(SH32::InvokeSHILCreateFromPath(tempPathW.c_str(), pidlShil.Put(), &rgfAttrs), "SHILCreateFromPath[live]");
    ASSERT_NE(pidlShil.Get(), nullptr);
    void* badPidlOut = nullptr;
    std::uint32_t badRgf = 0U;
    ExpectHrErr(SH32::InvokeSHILCreateFromPath(L"Z:\\__cbnt_missing_shil__", &badPidlOut, &badRgf), "SHILCreateFromPath[missing]");

    ScopedPidl pidlSimple;
    const auto rSimple = SH32::InvokeSHSimpleIDListFromPath(L"C:\\Windows\\notepad.exe");
    ExpectPtrNonNull(rSimple, "SHSimpleIDListFromPath[live]");
    pidlSimple.Reset(rSimple.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeSHSimpleIDListFromPath(L""), "SHSimpleIDListFromPath[empty]");

    // Live ILClone, ILCloneFirst, ILCombine, ILFindChild, ILFindLastID, ILGetNext, ILGetSize, ILIsParent, ILRemoveLastID
    ScopedPidl pidlClone;
    const auto rClone = SH32::InvokeILClone(pidlDir.Get());
    ExpectPtrNonNull(rClone, "ILClone[live]");
    pidlClone.Reset(rClone.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeILClone(nullptr), "ILClone[null]");

    ScopedPidl pidlFirst;
    const auto rFirst = SH32::InvokeILCloneFirst(pidlDir.Get());
    ExpectPtrNonNull(rFirst, "ILCloneFirst[live]");
    pidlFirst.Reset(rFirst.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeILCloneFirst(nullptr), "ILCloneFirst[null]");

    const auto rLast = SH32::InvokeILFindLastID(pidlDir.Get());
    ExpectPtrNonNull(rLast, "ILFindLastID[live]");
    ExpectPtrNull(SH32::InvokeILFindLastID(nullptr), "ILFindLastID[null]");

    const auto rNext = SH32::InvokeILGetNext(pidlDir.Get());
    ExpectPtrNonNull(rNext, "ILGetNext[live]");
    ExpectPtrNull(SH32::InvokeILGetNext(nullptr), "ILGetNext[null]");

    const auto rSize = SH32::InvokeILGetSize(pidlDir.Get());
    EXPECT_TRUE(rSize.has_value() && *rSize > 2U);
    ExpectValEq(SH32::InvokeILGetSize(nullptr), 0ULL, "ILGetSize[null]");

    std::uint16_t emptyTerminator = 0U;
    ScopedPidl pidlCombined;
    const auto rComb = SH32::InvokeILCombine(pidlDir.Get(), &emptyTerminator);
    ExpectPtrNonNull(rComb, "ILCombine[live_plus_empty]");
    pidlCombined.Reset(rComb.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeILCombine(nullptr, nullptr), "ILCombine[null]");

    ExpectPtrNonNull(SH32::InvokeILFindChild(pidlDir.Get(), pidlClone.Get()), "ILFindChild[self]");
    ExpectPtrNull(SH32::InvokeILFindChild(nullptr, nullptr), "ILFindChild[null]");

    ExpectBoolTrue(SH32::InvokeILIsParent(pidlDir.Get(), pidlClone.Get(), FALSE), "ILIsParent[self_non_immediate]");
    ExpectBoolFalse(SH32::InvokeILIsParent(pidlDir.Get(), pidlClone.Get(), TRUE), "ILIsParent[self_immediate]");

    ExpectBoolTrue(SH32::InvokeILRemoveLastID(pidlClone.Get()), "ILRemoveLastID[live]");
    ExpectBoolFalse(SH32::InvokeILRemoveLastID(nullptr), "ILRemoveLastID[null]");

    // Live SHGetPathFromIDList / A / Ex + SHGetNameFromIDList + SHBindToParent
    std::array<char, MAX_PATH> pathFromPidlA{};
    ExpectBoolTrue(SH32::InvokeSHGetPathFromIDList(pidlDir.Get(), pathFromPidlA.data()), "SHGetPathFromIDList[live]");
    EXPECT_NE(pathFromPidlA[0], '\0');
    pathFromPidlA.fill('\0');
    ExpectBoolTrue(SH32::InvokeSHGetPathFromIDListA(pidlDir.Get(), pathFromPidlA.data()), "SHGetPathFromIDListA[live]");
    EXPECT_NE(pathFromPidlA[0], '\0');

    std::array<wchar_t, MAX_PATH> pathFromPidlW{};
    ExpectBoolTrue(SH32::InvokeSHGetPathFromIDListEx(pidlDir.Get(), pathFromPidlW.data(), static_cast<std::uint32_t>(pathFromPidlW.size()), GPFIDL_DEFAULT), "SHGetPathFromIDListEx[default]");
    ExpectBoolFalse(SH32::InvokeSHGetPathFromIDListEx(pidlDir.Get(), pathFromPidlW.data(), 0U, GPFIDL_ALTNAME), "SHGetPathFromIDListEx[zero_buf]");

    ScopedCoTaskWStr dispName;
    ExpectHrOk(SH32::InvokeSHGetNameFromIDList(pidlDir.Get(), static_cast<std::uint32_t>(SIGDN_FILESYSPATH), dispName.Put()), "SHGetNameFromIDList[live_fs]");
    EXPECT_NE(dispName.Get(), nullptr);
    ExpectHrErr(SH32::InvokeSHGetNameFromIDList(nullptr, static_cast<std::uint32_t>(SIGDN_NORMALDISPLAY), dispName.Put()), "SHGetNameFromIDList[null]");

    ScopedShellComPtr parentFolder;
    void* relChildPidl = nullptr;
    ExpectHrOk(SH32::InvokeSHBindToParent(pidlDir.Get(), &kIidIShellFolder, parentFolder.Put(), &relChildPidl), "SHBindToParent[live_folder]");
    ASSERT_NE(parentFolder.Get(), nullptr);
    ASSERT_NE(relChildPidl, nullptr);
    void* badBindOut = nullptr;
    ExpectHrErr(SH32::InvokeSHBindToParent(pidlDir.Get(), &kShellBogusIid, &badBindOut, nullptr), "SHBindToParent[bogus_iid]");

    // Live SHGetDataFromIDListA/W (WIN32_FIND_DATA on real parent folder + child pidl) + negative null
    WIN32_FIND_DATAA fdA{};
    ExpectHrOk(SH32::InvokeSHGetDataFromIDListA(parentFolder.Get(), relChildPidl, SHGDFIL_FINDDATA, &fdA, static_cast<std::int32_t>(sizeof(fdA))), "SHGetDataFromIDListA[live]");
    ExpectHrErr(SH32::InvokeSHGetDataFromIDListA(nullptr, nullptr, 0, nullptr, 0), "SHGetDataFromIDListA[null]");

    WIN32_FIND_DATAW fdW{};
    ExpectHrOk(SH32::InvokeSHGetDataFromIDListW(parentFolder.Get(), relChildPidl, SHGDFIL_FINDDATA, &fdW, static_cast<std::int32_t>(sizeof(fdW))), "SHGetDataFromIDListW[live]");
    ExpectHrErr(SH32::InvokeSHGetDataFromIDListW(nullptr, nullptr, 0, nullptr, 0), "SHGetDataFromIDListW[null]");

    // Live SHCreateItemFromIDList, SHCreateItemInKnownFolder, SHCreateShellItemArray, SHCreateShellItemArrayFromIDLists, SHCreateDataObject, SHGetAttributesFromDataObject, SHGetPropertyStoreFromIDList
    ScopedShellComPtr shItem;
    ExpectHrOk(SH32::InvokeSHCreateItemFromIDList(pidlDir.Get(), &kIidIShellItem, shItem.Put()), "SHCreateItemFromIDList[live]");
    ExpectHrErr(SH32::InvokeSHCreateItemFromIDList(pidlDir.Get(), &kShellBogusIid, &badBindOut), "SHCreateItemFromIDList[bogus_iid]");

    ScopedShellComPtr kfItem;
    ExpectHrOk(SH32::InvokeSHCreateItemInKnownFolder(&kFolderIdWindows, 0U, L"explorer.exe", &kIidIShellItem, kfItem.Put()), "SHCreateItemInKnownFolder[live]");
    ExpectHrErr(SH32::InvokeSHCreateItemInKnownFolder(&kFolderIdWindows, 0U, L"__cbnt_missing__.bin", &kShellBogusIid, &badBindOut), "SHCreateItemInKnownFolder[bogus]");

    const void* childPidls[1]{ relChildPidl };
    ScopedShellComPtr shItemArr;
    ExpectHrOk(SH32::InvokeSHCreateShellItemArray(nullptr, parentFolder.Get(), 1U, childPidls, shItemArr.Put()), "SHCreateShellItemArray[live]");
    ExpectHrErr(SH32::InvokeSHCreateShellItemArray(nullptr, nullptr, 0U, nullptr, &badBindOut), "SHCreateShellItemArray[null]");

    const void* absPidls[1]{ pidlDir.Get() };
    ScopedShellComPtr shItemArrFromIds;
    ExpectHrOk(SH32::InvokeSHCreateShellItemArrayFromIDLists(1U, absPidls, shItemArrFromIds.Put()), "SHCreateShellItemArrayFromIDLists[live]");
    ExpectHrErr(SH32::InvokeSHCreateShellItemArrayFromIDLists(0U, absPidls, &badBindOut), "SHCreateShellItemArrayFromIDLists[zero]");

    const auto rParentPidl = SH32::InvokeILClone(pidlDir.Get());
    ExpectPtrNonNull(rParentPidl, "ILClone[parent_for_do]");
    ScopedPidl parentPidl(rParentPidl.value_or(nullptr));
    ASSERT_NE(parentPidl.Get(), nullptr);
    ExpectBoolTrue(SH32::InvokeILRemoveLastID(parentPidl.Get()), "ILRemoveLastID[parent_for_do]");

    ScopedShellComPtr dataObj;
    ExpectHrOk(SH32::InvokeSHCreateDataObject(parentPidl.Get(), 1U, childPidls, nullptr, &kIidIDataObject, dataObj.Put()), "SHCreateDataObject[live]");
    ExpectHrErr(SH32::InvokeSHCreateDataObject(nullptr, 0U, nullptr, nullptr, &kShellBogusIid, &badBindOut), "SHCreateDataObject[bogus]");

    std::uint32_t doAttrs = 0U;
    std::uint32_t doItems = 0U;
    ExpectHrOk(SH32::InvokeSHGetAttributesFromDataObject(dataObj.Get(), SFGAO_FOLDER, &doAttrs, &doItems), "SHGetAttributesFromDataObject[live]");
    EXPECT_EQ(doItems, 1U);
    ExpectHrOk(SH32::InvokeSHGetAttributesFromDataObject(nullptr, 0U, nullptr, nullptr), "SHGetAttributesFromDataObject[null_noop]");

    ScopedShellComPtr propStore;
    ExpectHrOk(SH32::InvokeSHGetPropertyStoreFromIDList(pidlDir.Get(), GPS_DEFAULT, &kIidIPropertyStore, propStore.Put()), "SHGetPropertyStoreFromIDList[live_default]");
    ExpectHrErr(SH32::InvokeSHGetPropertyStoreFromIDList(pidlDir.Get(), GPS_READWRITE, &kShellBogusIid, &badBindOut), "SHGetPropertyStoreFromIDList[bogus_iid]");

    // Live KnownFolder & SpecialFolder queries (A + W + Ex + IDList)
    ScopedCoTaskWStr winFolderPath;
    ExpectHrOk(SH32::InvokeSHGetKnownFolderPath(&kFolderIdWindows, 0U, nullptr, winFolderPath.Put()), "SHGetKnownFolderPath[windows]");
    EXPECT_NE(winFolderPath.Get(), nullptr);
    ScopedCoTaskWStr badKfPath;
    const HANDLE bogusKfTok = std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x1234U));
    ExpectHrErr(SH32::InvokeSHGetKnownFolderPath(&kFolderIdProfile, 0U, bogusKfTok, badKfPath.Put()), "SHGetKnownFolderPath[bad_tok]");

    ScopedPidl kfPidl;
    ExpectHrOk(SH32::InvokeSHGetKnownFolderIDList(&kFolderIdSystem, 0U, nullptr, kfPidl.Put()), "SHGetKnownFolderIDList[system]");
    ExpectHrErr(SH32::InvokeSHGetKnownFolderIDList(nullptr, 0U, nullptr, nullptr), "SHGetKnownFolderIDList[null]");

    std::array<char, MAX_PATH> folderBufA{};
    ExpectHrOk(SH32::InvokeSHGetFolderPathA(nullptr, CSIDL_WINDOWS, nullptr, SHGFP_TYPE_CURRENT, folderBufA.data()), "SHGetFolderPathA[windows_cur]");
    EXPECT_NE(folderBufA[0], '\0');
    ExpectHrErr(SH32::InvokeSHGetFolderPathA(nullptr, CSIDL_WINDOWS, INVALID_HANDLE_VALUE, SHGFP_TYPE_DEFAULT, nullptr), "SHGetFolderPathA[null_out]");

    std::array<wchar_t, MAX_PATH> folderBufW{};
    ExpectHrOk(SH32::InvokeSHGetFolderPathW(nullptr, CSIDL_WINDOWS, nullptr, SHGFP_TYPE_CURRENT, folderBufW.data()), "SHGetFolderPathW[windows_cur]");
    EXPECT_NE(folderBufW[0], L'\0');
    ExpectHrErr(SH32::InvokeSHGetFolderPathW(nullptr, CSIDL_WINDOWS, INVALID_HANDLE_VALUE, SHGFP_TYPE_DEFAULT, nullptr), "SHGetFolderPathW[null_out]");

    folderBufA.fill('\0');
    ExpectHrOk(SH32::InvokeSHGetFolderPathAndSubDirA(nullptr, CSIDL_WINDOWS, nullptr, SHGFP_TYPE_CURRENT, "System32", folderBufA.data()), "SHGetFolderPathAndSubDirA[live]");
    ExpectHrErr(SH32::InvokeSHGetFolderPathAndSubDirA(nullptr, CSIDL_WINDOWS, INVALID_HANDLE_VALUE, SHGFP_TYPE_DEFAULT, "System32", nullptr), "SHGetFolderPathAndSubDirA[null]");

    folderBufW.fill(L'\0');
    ExpectHrOk(SH32::InvokeSHGetFolderPathAndSubDirW(nullptr, CSIDL_WINDOWS, nullptr, SHGFP_TYPE_CURRENT, L"System32", folderBufW.data()), "SHGetFolderPathAndSubDirW[live]");
    ExpectHrErr(SH32::InvokeSHGetFolderPathAndSubDirW(nullptr, CSIDL_WINDOWS, INVALID_HANDLE_VALUE, SHGFP_TYPE_DEFAULT, L"System32", nullptr), "SHGetFolderPathAndSubDirW[null]");

    std::array<std::uint16_t, MAX_PATH> folderExBuf{};
    GUID kfWinMut = kFolderIdWindows;
    ExpectHrOk(SH32::InvokeSHGetFolderPathEx(&kfWinMut, 0, nullptr, folderExBuf.data(), static_cast<std::uint32_t>(folderExBuf.size())), "SHGetFolderPathEx[windows]");
    ExpectHrErr(SH32::InvokeSHGetFolderPathEx(&kfWinMut, -1, INVALID_HANDLE_VALUE, folderExBuf.data(), 0U), "SHGetFolderPathEx[invalid]");

    ScopedPidl specPidl;
    ExpectHrOk(SH32::InvokeSHGetSpecialFolderLocation(nullptr, CSIDL_WINDOWS, specPidl.Put()), "SHGetSpecialFolderLocation[windows]");
    ExpectHrErr(SH32::InvokeSHGetSpecialFolderLocation(nullptr, CSIDL_WINDOWS, nullptr), "SHGetSpecialFolderLocation[null]");

    folderBufA.fill('\0');
    ExpectBoolTrue(SH32::InvokeSHGetSpecialFolderPathA(nullptr, folderBufA.data(), CSIDL_WINDOWS, FALSE), "SHGetSpecialFolderPathA[windows]");
    ExpectBoolFalse(SH32::InvokeSHGetSpecialFolderPathA(nullptr, nullptr, 0, FALSE), "SHGetSpecialFolderPathA[null]");

    folderBufW.fill(L'\0');
    ExpectBoolTrue(SH32::InvokeSHGetSpecialFolderPathW(nullptr, folderBufW.data(), CSIDL_WINDOWS, FALSE), "SHGetSpecialFolderPathW[windows]");
    ExpectBoolFalse(SH32::InvokeSHGetSpecialFolderPathW(nullptr, nullptr, 0, FALSE), "SHGetSpecialFolderPathW[null]");

    // SHAlloc / SHFree live allocation round-trip + impossible size null check
    const auto rAlloc = SH32::InvokeSHAlloc(64U);
    ExpectPtrNonNull(rAlloc, "SHAlloc[64B]");
    if (rAlloc.has_value() && *rAlloc != nullptr)
    {
        ExpectVoidOk(SH32::InvokeSHFree(*rAlloc), "SHFree[live_64B]");
    }
    ExpectPtrNull(SH32::InvokeSHAlloc(static_cast<std::size_t>(-42)), "SHAlloc[neg42]");
}

TEST(Func_Raii_ShellShlwApi, Shell32DragDropIconsMenusFilesAndDiskRaii)
{
    ScopedShellSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"sh32_io");
    ASSERT_TRUE(tempDir.Valid());
    Fix::ScopedTempFile tempFile(tempDir, L"drop_sample.txt", "shell32-raii-payload");
    ASSERT_TRUE(tempFile.Valid());

    // Live HDROP creation -> DragQueryPoint, DragQueryFile/A/W/AorW (count + size query + filled buffer) -> DragFinish
    ScopedGlobalDrop drop;
    const POINT dropPt{ 42, 84 };
    ASSERT_TRUE(drop.InitWide(tempFile.Path(), dropPt, TRUE));

    POINT queriedPt{};
    ExpectBoolFalse(SH32::InvokeDragQueryPoint(drop.Get(), &queriedPt), "DragQueryPoint[fNC_true]");
    EXPECT_EQ(queriedPt.x, 42);
    EXPECT_EQ(queriedPt.y, 84);
    ExpectBoolFalse(SH32::InvokeDragQueryPoint(nullptr, &queriedPt), "DragQueryPoint[null]");

    ExpectValEq(SH32::InvokeDragQueryFile(drop.Get(), 0xFFFFFFFFU, nullptr, 0U), 1ULL, "DragQueryFile[count]");
    const auto lenA = SH32::InvokeDragQueryFile(drop.Get(), 0U, nullptr, 0U);
    EXPECT_TRUE(lenA.has_value() && *lenA > 0U);
    std::vector<char> dropBufA(lenA.value_or(0U) + 1U, '\0');
    ExpectValEq(SH32::InvokeDragQueryFile(drop.Get(), 0U, dropBufA.data(), static_cast<std::uint32_t>(dropBufA.size())), lenA.value_or(0U), "DragQueryFile[fill]");

    ExpectValEq(SH32::InvokeDragQueryFileA(drop.Get(), 0xFFFFFFFFU, nullptr, 0U), 1ULL, "DragQueryFileA[count]");
    dropBufA.assign(lenA.value_or(0U) + 1U, '\0');
    ExpectValEq(SH32::InvokeDragQueryFileA(drop.Get(), 0U, dropBufA.data(), static_cast<std::uint32_t>(dropBufA.size())), lenA.value_or(0U), "DragQueryFileA[fill]");

    ExpectValEq(SH32::InvokeDragQueryFileW(drop.Get(), 0xFFFFFFFFU, nullptr, 0U), 1ULL, "DragQueryFileW[count]");
    const auto lenW = SH32::InvokeDragQueryFileW(drop.Get(), 0U, nullptr, 0U);
    EXPECT_TRUE(lenW.has_value() && *lenW == tempFile.Path().size());
    std::vector<wchar_t> dropBufW(lenW.value_or(0U) + 1U, L'\0');
    ExpectValEq(SH32::InvokeDragQueryFileW(drop.Get(), 0U, dropBufW.data(), static_cast<std::uint32_t>(dropBufW.size())), lenW.value_or(0U), "DragQueryFileW[fill]");

    ExpectValEq(SH32::InvokeDragQueryFileAorW(drop.Get(), 0xFFFFFFFFU, nullptr, 0U, FALSE, FALSE), 1ULL, "DragQueryFileAorW[count_live]");
    ExpectValEq(SH32::InvokeDragQueryFileAorW(nullptr, 0U, nullptr, 0U, FALSE, FALSE), 0ULL, "DragQueryFileAorW[null]");

    // Transfer ownership of HGLOBAL to DragFinish so it frees it cleanly without double-free
    ExpectVoidOk(SH32::InvokeDragFinish(drop.Release()), "DragFinish[live_hdrop]");
    ExpectVoidOk(SH32::InvokeDragFinish(nullptr), "DragFinish[null]");

    // Live ExtractIconA/W, ExtractIconEx/A, DuplicateIcon, InternalExtractIconListA/W (zero icon leaks via ScopedIcon)
    const HINSTANCE selfInst = ::GetModuleHandleW(nullptr);
    ScopedIcon iconW;
    const auto rIconW = SH32::InvokeExtractIconW(selfInst, L"C:\\Windows\\System32\\shell32.dll", 0U);
    ExpectPtrNonNull(rIconW, "ExtractIconW[shell32_0]");
    iconW.Reset(rIconW.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeExtractIconW(selfInst, L"C:\\__cbnt_no_such_icon__.dll", 0U), "ExtractIconW[missing]");

    ScopedIcon iconA;
    const auto rIconA = SH32::InvokeExtractIconA(selfInst, "C:\\Windows\\System32\\shell32.dll", 0U);
    ExpectPtrNonNull(rIconA, "ExtractIconA[shell32_0]");
    iconA.Reset(rIconA.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeExtractIconA(selfInst, "C:\\__cbnt_no_such_icon__.dll", 0U), "ExtractIconA[missing]");

    ScopedIcon dupIcon;
    const auto rDup = SH32::InvokeDuplicateIcon(selfInst, iconW.Get());
    ExpectPtrNonNull(rDup, "DuplicateIcon[live]");
    dupIcon.Reset(rDup.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeDuplicateIcon(nullptr, nullptr), "DuplicateIcon[null]");

    HICON rawLg1 = nullptr;
    HICON rawSm1 = nullptr;
    const auto rEx1 = SH32::InvokeExtractIconEx("C:\\Windows\\System32\\shell32.dll", 0, &rawLg1, &rawSm1, 1U);
    ScopedIcon lg1(rawLg1);
    ScopedIcon sm1(rawSm1);
    EXPECT_TRUE(rEx1.has_value() && *rEx1 >= 1U);
    ExpectValEq(SH32::InvokeExtractIconEx("C:\\__cbnt_no_such__.dll", 0, nullptr, nullptr, 0U), 0ULL, "ExtractIconEx[missing]");

    HICON rawLg2 = nullptr;
    HICON rawSm2 = nullptr;
    const auto rEx2 = SH32::InvokeExtractIconExA("C:\\Windows\\System32\\shell32.dll", 0, &rawLg2, &rawSm2, 1U);
    ScopedIcon lg2(rawLg2);
    ScopedIcon sm2(rawSm2);
    EXPECT_TRUE(rEx2.has_value() && *rEx2 >= 1U);
    ExpectValEq(SH32::InvokeExtractIconExA("C:\\__cbnt_no_such__.dll", 0, nullptr, nullptr, 0U), 0ULL, "ExtractIconExA[missing]");

    std::int32_t iconCntA = 0;
    ExpectPtrNull(SH32::InvokeInternalExtractIconListA(INVALID_HANDLE_VALUE, "C:\\__cbnt_no_such__.dll", &iconCntA), "InternalExtractIconListA[missing]");
    std::int32_t iconCntW = 0;
    ExpectPtrNull(SH32::InvokeInternalExtractIconListW(INVALID_HANDLE_VALUE, L"C:\\__cbnt_no_such__.dll", &iconCntW), "InternalExtractIconListW[missing]");

    // Live SHGetFileInfo / A / W (display name + typename + attributes; no unfreed icons) + invalid flags
    SHFILEINFOA sfiA{};
    ExpectValNe(SH32::InvokeSHGetFileInfo("C:\\Windows\\System32\\kernel32.dll", 0U, &sfiA, static_cast<std::uint32_t>(sizeof(sfiA)), SHGFI_DISPLAYNAME | SHGFI_TYPENAME), 0ULL, "SHGetFileInfo[live]");
    ExpectValEq(SH32::InvokeSHGetFileInfo("C:\\__cbnt_no_such__.bin", 0U, nullptr, 0U, 0U), 0ULL, "SHGetFileInfo[zero]");

    sfiA = {};
    ExpectValNe(SH32::InvokeSHGetFileInfoA("C:\\Windows\\System32\\kernel32.dll", 0U, &sfiA, static_cast<std::uint32_t>(sizeof(sfiA)), SHGFI_DISPLAYNAME | SHGFI_ATTRIBUTES), 0ULL, "SHGetFileInfoA[live]");
    ExpectValEq(SH32::InvokeSHGetFileInfoA("C:\\__cbnt_no_such__.bin", 0U, nullptr, 0U, 0U), 0ULL, "SHGetFileInfoA[zero]");

    SHFILEINFOW sfiW{};
    ExpectValNe(SH32::InvokeSHGetFileInfoW(L"C:\\Windows\\System32\\kernel32.dll", 0U, &sfiW, static_cast<std::uint32_t>(sizeof(sfiW)), SHGFI_DISPLAYNAME | SHGFI_TYPENAME), 0ULL, "SHGetFileInfoW[live]");
    ExpectValEq(SH32::InvokeSHGetFileInfoW(L"C:\\__cbnt_no_such__.bin", 0U, nullptr, 0U, 0U), 0ULL, "SHGetFileInfoW[zero]");

    // Live SHGetStockIconInfo + Shell_GetImageLists + SHGetImageList + Shell_MergeMenus
    SHSTOCKICONINFO stockInfo{};
    stockInfo.cbSize = static_cast<DWORD>(sizeof(stockInfo));
    ExpectHrOk(SH32::InvokeSHGetStockIconInfo(SIID_DOCNOASSOC, SHGSI_ICONLOCATION, &stockInfo), "SHGetStockIconInfo[live_loc]");
    ExpectHrErr(SH32::InvokeSHGetStockIconInfo(0U, 0U, nullptr), "SHGetStockIconInfo[null]");

    void* himlLarge = nullptr;
    void* himlSmall = nullptr;
    ExpectBoolTrue(SH32::InvokeShell_GetImageLists(&himlLarge, &himlSmall), "Shell_GetImageLists[live]");
    EXPECT_NE(himlLarge, nullptr);
    EXPECT_NE(himlSmall, nullptr);

    ScopedShellComPtr imgList;
    ExpectHrOk(SH32::InvokeSHGetImageList(SHIL_SMALL, &kIidIImageList, imgList.Put()), "SHGetImageList[small]");
    void* badImgOut = nullptr;
    ExpectHrErr(SH32::InvokeSHGetImageList(SHIL_LARGE, &kShellBogusIid, &badImgOut), "SHGetImageList[bogus_iid]");

    ScopedPopupMenu dstMenu;
    ScopedPopupMenu srcMenu;
    ASSERT_NE(dstMenu.Get(), nullptr);
    ASSERT_NE(srcMenu.Get(), nullptr);
    ASSERT_NE(::AppendMenuW(srcMenu.Get(), MF_STRING, 10U, L"ItemA"), FALSE);
    const auto rMerge = SH32::InvokeShell_MergeMenus(dstMenu.Get(), srcMenu.Get(), 0U, 100U, 200U, MM_ADDSEPARATOR);
    EXPECT_TRUE(rMerge.has_value() && *rMerge >= 110U);
    ExpectValEq(SH32::InvokeShell_MergeMenus(nullptr, nullptr, 0U, 0U, 256U, 0U), 0ULL, "Shell_MergeMenus[null]");

    // Live SHCreateDirectory / ExA / ExW inside ScopedTempDir + Win32DeleteFile on real temp file
    const std::wstring subDir1 = tempDir.Path() + L"\\sh_mkdir_1";
    const std::wstring subDir2 = tempDir.Path() + L"\\sh_mkdir_2";
    const std::wstring subDir3 = tempDir.Path() + L"\\sh_mkdir_3";
    std::string subDir2A;
    for (const wchar_t ch : subDir2)
    {
        subDir2A.push_back(static_cast<char>(ch & 0x7FU));
    }
    ExpectWin32Ok(SH32::InvokeSHCreateDirectory(nullptr, subDir1.c_str()), "SHCreateDirectory[live]");
    ExpectWin32Err(SH32::InvokeSHCreateDirectory(nullptr, L"relative_bad_path"), "SHCreateDirectory[relative]");

    ExpectWin32Ok(SH32::InvokeSHCreateDirectoryExA(nullptr, subDir2A.c_str(), nullptr), "SHCreateDirectoryExA[live]");
    ExpectWin32Err(SH32::InvokeSHCreateDirectoryExA(nullptr, "relative_bad_path", nullptr), "SHCreateDirectoryExA[relative]");

    ExpectWin32Ok(SH32::InvokeSHCreateDirectoryExW(nullptr, subDir3.c_str(), nullptr), "SHCreateDirectoryExW[live]");
    ExpectWin32Err(SH32::InvokeSHCreateDirectoryExW(nullptr, L"relative_bad_path", nullptr), "SHCreateDirectoryExW[relative]");

    {
        Fix::ScopedTempFile ephemeral(tempDir, L"to_delete.tmp", "delete-me");
        ASSERT_TRUE(ephemeral.Valid());
        ExpectBoolTrue(SH32::InvokeWin32DeleteFile(ephemeral.Path().c_str()), "Win32DeleteFile[live]");
    }
    ExpectBoolFalse(SH32::InvokeWin32DeleteFile(nullptr), "Win32DeleteFile[null]");

    // Live SHGetDiskFreeSpaceA / ExA / ExW on C:\ + nonexistent drive negative
    ULARGE_INTEGER availBytes{}, totalBytes{}, freeBytes{};
    ExpectBoolTrue(SH32::InvokeSHGetDiskFreeSpaceA("C:\\", &availBytes, &totalBytes, &freeBytes), "SHGetDiskFreeSpaceA[C]");
    EXPECT_GT(totalBytes.QuadPart, 0ULL);
    ExpectBoolFalse(SH32::InvokeSHGetDiskFreeSpaceA(nullptr, nullptr, nullptr, nullptr), "SHGetDiskFreeSpaceA[null]");

    availBytes.QuadPart = totalBytes.QuadPart = freeBytes.QuadPart = 0ULL;
    ExpectBoolTrue(SH32::InvokeSHGetDiskFreeSpaceExA("C:\\", &availBytes, &totalBytes, &freeBytes), "SHGetDiskFreeSpaceExA[C]");
    EXPECT_GT(totalBytes.QuadPart, 0ULL);
    ExpectBoolFalse(SH32::InvokeSHGetDiskFreeSpaceExA("Z:\\__cbnt_no_drive__\\", &availBytes, &totalBytes, &freeBytes), "SHGetDiskFreeSpaceExA[bad]");

    availBytes.QuadPart = totalBytes.QuadPart = freeBytes.QuadPart = 0ULL;
    ExpectBoolTrue(SH32::InvokeSHGetDiskFreeSpaceExW(L"C:\\", &availBytes, &totalBytes, &freeBytes), "SHGetDiskFreeSpaceExW[C]");
    EXPECT_GT(totalBytes.QuadPart, 0ULL);
    ExpectBoolFalse(SH32::InvokeSHGetDiskFreeSpaceExW(L"Z:\\__cbnt_no_drive__\\", &availBytes, &totalBytes, &freeBytes), "SHGetDiskFreeSpaceExW[bad]");

    // Live OpenRegStream on ScopedVolatileRegKey + null negative
    Fix::ScopedVolatileRegKey regKey(L"sh32_openregstream");
    ASSERT_TRUE(regKey.Valid());
    ScopedShellComPtr regStream;
    const auto rStream = SH32::InvokeOpenRegStream(regKey.Get(), L"", L"StreamVal", STGM_READWRITE);
    ExpectPtrNonNull(rStream, "OpenRegStream[live_volatile_key]");
    regStream.Reset(rStream.value_or(nullptr));
    ExpectPtrNull(SH32::InvokeOpenRegStream(nullptr, nullptr, nullptr, 0U), "OpenRegStream[null]");
}

TEST(Func_Raii_ShellShlwApi, Shell32PathsDrivesComFactoriesAndEnvironmentRaii)
{
    ScopedShellSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"sh32_path");
    ASSERT_TRUE(tempDir.Valid());
    Fix::ScopedTempFile tempFile(tempDir, L"link_target.txt", "target");
    ASSERT_TRUE(tempFile.Valid());

    // Live PathCleanupSpec, PathGetShortPath, PathIsSlowA/W, PathMakeUniqueName, PathQualify, PathYetAnotherMakeUniqueName
    std::array<wchar_t, MAX_PATH> specBuf{};
    CopyWideZ(specBuf.data(), specBuf.size(), L"bad:name*?.txt");
    ExpectValNe(SH32::InvokePathCleanupSpec(tempDir.Path().c_str(), specBuf.data()), 0ULL, "PathCleanupSpec[cleaned_bad_chars]");

    std::array<wchar_t, MAX_PATH> shortBuf{};
    CopyWideZ(shortBuf.data(), shortBuf.size(), tempDir.Path().c_str());
    ExpectVoidOk(SH32::InvokePathGetShortPath(shortBuf.data()), "PathGetShortPath[live_tempdir]");
    ExpectVoidOk(SH32::InvokePathGetShortPath(nullptr), "PathGetShortPath[null]");

    ExpectBoolFalse(SH32::InvokePathIsSlowA("C:\\Windows\\System32\\kernel32.dll", FILE_ATTRIBUTE_NORMAL), "PathIsSlowA[local_c]");
    ExpectBoolFalse(SH32::InvokePathIsSlowW(L"C:\\Windows\\System32\\kernel32.dll", FILE_ATTRIBUTE_NORMAL), "PathIsSlowW[local_c]");

    std::array<wchar_t, MAX_PATH> uniqBuf{};
    ExpectBoolTrue(SH32::InvokePathMakeUniqueName(uniqBuf.data(), static_cast<std::uint32_t>(uniqBuf.size()), L"uniq.txt", L"unique_long.txt", tempDir.Path().c_str()), "PathMakeUniqueName[live]");
    ExpectBoolFalse(SH32::InvokePathMakeUniqueName(nullptr, 0U, L"uniq.txt", L"unique_long.txt", tempDir.Path().c_str()), "PathMakeUniqueName[zero_buf]");

    std::array<wchar_t, MAX_PATH> qualBuf{};
    CopyWideZ(qualBuf.data(), qualBuf.size(), L"C:\\Windows\\..\\Windows\\System32");
    ExpectVoidOk(SH32::InvokePathQualify(qualBuf.data()), "PathQualify[live]");

    uniqBuf.fill(L'\0');
    ExpectBoolTrue(SH32::InvokePathYetAnotherMakeUniqueName(uniqBuf.data(), tempDir.Path().c_str(), L"short.txt", L"long_sample.txt"), "PathYetAnotherMakeUniqueName[live]");
    ExpectBoolFalse(SH32::InvokePathYetAnotherMakeUniqueName(nullptr, nullptr, nullptr, nullptr), "PathYetAnotherMakeUniqueName[null]");

    // Live DoEnvironmentSubstW + DriveType / RealDriveType / IsLFNDrive / A / W / IsNetDrive
    std::array<wchar_t, MAX_PATH> envBuf{};
    CopyWideZ(envBuf.data(), envBuf.size(), L"%SystemRoot%");
    const auto rSubst = SH32::InvokeDoEnvironmentSubstW(envBuf.data(), static_cast<std::uint32_t>(envBuf.size()));
    EXPECT_TRUE(rSubst.has_value() && HIWORD(*rSubst) == TRUE);
    ExpectValEq(SH32::InvokeDoEnvironmentSubstW(envBuf.data(), 0U), 0ULL, "DoEnvironmentSubstW[zero]");

    ExpectValEq(SH32::InvokeDriveType(2 /* C: */), static_cast<std::uint64_t>(DRIVE_FIXED), "DriveType[C]");
    ExpectValEq(SH32::InvokeRealDriveType(2 /* C: */, FALSE), static_cast<std::uint64_t>(DRIVE_FIXED), "RealDriveType[C]");
    ExpectValEq(SH32::InvokeIsNetDrive(2 /* C: */), 0ULL, "IsNetDrive[C]");
    ExpectBoolTrue(SH32::InvokeIsLFNDrive(L"C:\\"), "IsLFNDrive[C]");
    ExpectBoolTrue(SH32::InvokeIsLFNDriveA("C:\\"), "IsLFNDriveA[C]");
    ExpectBoolTrue(SH32::InvokeIsLFNDriveW(L"C:\\"), "IsLFNDriveW[C]");

    // Live SHGetNewLinkInfo / A / W
    std::string dirA;
    std::string fileA;
    for (const wchar_t ch : tempDir.Path())
    {
        dirA.push_back(static_cast<char>(ch & 0x7FU));
    }
    for (const wchar_t ch : tempFile.Path())
    {
        fileA.push_back(static_cast<char>(ch & 0x7FU));
    }
    std::array<char, MAX_PATH> linkOutA{};
    std::int32_t mustCopy = 0;
    ExpectBoolTrue(SH32::InvokeSHGetNewLinkInfo(fileA.c_str(), dirA.c_str(), linkOutA.data(), &mustCopy, SHGNLI_PREFIXNAME), "SHGetNewLinkInfo[live]");
    linkOutA.fill('\0');
    ExpectBoolTrue(SH32::InvokeSHGetNewLinkInfoA(fileA.c_str(), dirA.c_str(), linkOutA.data(), &mustCopy, SHGNLI_PREFIXNAME), "SHGetNewLinkInfoA[live]");
    std::array<wchar_t, MAX_PATH> linkOutW{};
    ExpectBoolTrue(SH32::InvokeSHGetNewLinkInfoW(tempFile.Path().c_str(), tempDir.Path().c_str(), linkOutW.data(), &mustCopy, SHGNLI_PREFIXNAME), "SHGetNewLinkInfoW[live]");

    // Live DllGetVersion, DllCanUnloadNow, InitNetworkAddressControl, IsDesktopExplorerProcess, IsProcessAnExplorer, IsUserAnAdmin
    DLLVERSIONINFO dvi{};
    dvi.cbSize = static_cast<DWORD>(sizeof(dvi));
    ExpectHrOk(SH32::InvokeDllGetVersion(std::bit_cast<std::uint32_t*>(&dvi)), "DllGetVersion[live]");
    EXPECT_GE(dvi.dwMajorVersion, 6U);
    ExpectHrErr(SH32::InvokeDllGetVersion(nullptr), "DllGetVersion[null]");

    ExpectValEq(SH32::InvokeDllCanUnloadNow(), static_cast<std::uint64_t>(S_FALSE), "DllCanUnloadNow[s_false]");
    ExpectBoolTrue(SH32::InvokeInitNetworkAddressControl(), "InitNetworkAddressControl[live]");
    ExpectBoolFalse(SH32::InvokeIsDesktopExplorerProcess(), "IsDesktopExplorerProcess[test_proc]");
    ExpectBoolFalse(SH32::InvokeIsProcessAnExplorer(), "IsProcessAnExplorer[test_proc]");

    SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
    PSID adminSid = nullptr;
    BOOL expectedAdmin = FALSE;
    if (::AllocateAndInitializeSid(&ntAuth, 2U, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0U, 0U, 0U, 0U, 0U, 0U, &adminSid) != FALSE)
    {
        static_cast<void>(::CheckTokenMembership(nullptr, adminSid, &expectedAdmin));
        static_cast<void>(::FreeSid(adminSid));
    }
    ExpectValEq(SH32::InvokeIsUserAnAdmin(), static_cast<std::uint64_t>(expectedAdmin != FALSE ? 1U : 0U), "IsUserAnAdmin[matches_token]");

    // Live Shell COM factories + positive creation & bogus IID boundaries
    ScopedShellComPtr assocReg;
    ExpectHrOk(SH32::InvokeSHCreateAssociationRegistration(&kIidIUnknown, assocReg.Put()), "SHCreateAssociationRegistration[live_iunk]");
    void* badObj = nullptr;
    ExpectHrErr(SH32::InvokeSHCreateAssociationRegistration(&kShellBogusIid, &badObj), "SHCreateAssociationRegistration[bogus]");

    ScopedShellComPtr defIcon;
    ExpectHrOk(SH32::InvokeSHCreateDefaultExtractIcon(&kIidIUnknown, defIcon.Put()), "SHCreateDefaultExtractIcon[live_iunk]");
    ExpectHrErr(SH32::InvokeSHCreateDefaultExtractIcon(&kShellBogusIid, &badObj), "SHCreateDefaultExtractIcon[bogus]");

    ScopedShellComPtr fileIcon;
    ExpectHrOk(SH32::InvokeSHCreateFileExtractIconW(L".txt", FILE_ATTRIBUTE_NORMAL, &kIidIUnknown, fileIcon.Put()), "SHCreateFileExtractIconW[live_txt]");
    ExpectHrErr(SH32::InvokeSHCreateFileExtractIconW(L".txt", 0U, &kShellBogusIid, &badObj), "SHCreateFileExtractIconW[bogus]");

    ScopedShellComPtr autoPlayMon;
    ExpectHrOk(SH32::InvokeSHCreateQueryCancelAutoPlayMoniker(autoPlayMon.Put()), "SHCreateQueryCancelAutoPlayMoniker[live]");
    ExpectHrErr(SH32::InvokeSHCreateQueryCancelAutoPlayMoniker(nullptr), "SHCreateQueryCancelAutoPlayMoniker[null]");

    ASSOCIATIONELEMENT assocElem{};
    assocElem.ac = ASSOCCLASS_PROGID_STR;
    assocElem.pszClass = L"txtfile";
    ScopedShellComPtr queryAssoc;
    ExpectHrOk(SH32::InvokeAssocCreateForClasses(&assocElem, 1U, &kIidIQueryAssociations, queryAssoc.Put()), "AssocCreateForClasses[live_txtfile]");
    ExpectHrErr(SH32::InvokeAssocCreateForClasses(&assocElem, 1U, &kShellBogusIid, &badObj), "AssocCreateForClasses[bogus_iid]");

    // Live SHQueryUserNotificationState + SHGetSetSettings + SHLoadNonloadedIconOverlayIdentifiers
    QUERY_USER_NOTIFICATION_STATE notifState = QUNS_NOT_PRESENT;
    ExpectHrOk(SH32::InvokeSHQueryUserNotificationState(&notifState), "SHQueryUserNotificationState[live]");
    EXPECT_GE(static_cast<int>(notifState), 1);
    ExpectHrErr(SH32::InvokeSHQueryUserNotificationState(nullptr), "SHQueryUserNotificationState[null]");

    SHELLSTATEW shState{};
    ExpectVoidOk(SH32::InvokeSHGetSetSettings(&shState, SSF_SHOWALLOBJECTS, FALSE), "SHGetSetSettings[query]");
    ExpectHrOk(SH32::InvokeSHLoadNonloadedIconOverlayIdentifiers(), "SHLoadNonloadedIconOverlayIdentifiers[1]");
    ExpectHrOk(SH32::InvokeSHLoadNonloadedIconOverlayIdentifiers(), "SHLoadNonloadedIconOverlayIdentifiers[2]");

    // Live DAD_* (including non-ambiguous DAD_SetDragImage closing ambiguous_macro_only!)
    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    POINT ptZero{ 0, 0 };
    std::array<std::uint8_t, 64U> dadPad{};
    ExpectBoolFalse(SH32::InvokeDAD_AutoScroll(win.Get(), dadPad.data(), &ptZero), "DAD_AutoScroll[live_win]");
    ExpectBoolFalse(SH32::InvokeDAD_AutoScroll(nullptr, nullptr, nullptr), "DAD_AutoScroll[null]");
    ExpectBoolTrue(SH32::InvokeDAD_SetDragImage(nullptr, nullptr), "DAD_SetDragImage[clear_null]");
    ExpectBoolTrue(SH32::InvokeDAD_SetDragImage(dadPad.data(), nullptr), "DAD_SetDragImage[clear_buf]");
    ExpectBoolTrue(SH32::InvokeDAD_ShowDragImage(TRUE), "DAD_ShowDragImage[show]");
    ExpectBoolTrue(SH32::InvokeDAD_ShowDragImage(FALSE), "DAD_ShowDragImage[hide]");

    // Live SHGetPropertyStoreForWindow on dummy window + invalid HWND negative
    ScopedShellComPtr winPropStore;
    ExpectHrOk(SH32::InvokeSHGetPropertyStoreForWindow(win.Get(), &kIidIPropertyStore, winPropStore.Put()), "SHGetPropertyStoreForWindow[live_win]");
    ExpectHrErr(SH32::InvokeSHGetPropertyStoreForWindow(nullptr, &kShellBogusIid, &badObj), "SHGetPropertyStoreForWindow[null]");

    // Live StgMakeUniqueName on IStorage (DocFile on ILockBytes) + negative boundary
    ScopedShellComPtr lockBytes;
    ASSERT_EQ(::CreateILockBytesOnHGlobal(nullptr, TRUE, std::bit_cast<ILockBytes**>(lockBytes.Put())), S_OK);
    ScopedShellComPtr docStg;
    ASSERT_EQ(::StgCreateDocfileOnILockBytes(static_cast<ILockBytes*>(lockBytes.Get()), STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, 0U, std::bit_cast<IStorage**>(docStg.Put())), S_OK);
    ScopedShellComPtr uniqStream;
    ExpectHrOk(SH32::InvokeStgMakeUniqueName(docStg.Get(), L"item.dat", STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE, &IID_IStream, uniqStream.Put()), "StgMakeUniqueName[live_stream]");
    ExpectHrErr(SH32::InvokeStgMakeUniqueName(nullptr, L"item.dat", 0U, &kShellBogusIid, &badObj), "StgMakeUniqueName[null]");

    // Run isolated child probe for SHUpdateRecycleBinIcon & Set/GetCurrentProcessExplicitAppUserModelID
    const auto rChild = Fix::RunSelfChildProbe("raii_shell32_named_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut) << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << rChild.output;
}

TEST(Func_Raii_ShellShlwApi, Shell32InternalHelpersAndBoundaryContractsRaii)
{
    ScopedShellSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    void* outPtr = nullptr;

    // AssocGetDetailsOfPropKey + CreateStorageItemFromPath_* + DllGetActivationFactory + GetSystemPersistedStorageItemList
    std::array<std::uint8_t, 64U> scratchA{};
    std::array<std::uint8_t, 64U> scratchB{};
    std::array<std::uint8_t, 64U> scratchC{};
    std::int32_t foundProp = 0;
    const PROPERTYKEY bogusPkey{ kShellBogusIid, 999U };
    ExpectHrErr(SH32::InvokeAssocGetDetailsOfPropKey(scratchA.data(), scratchB.data(), &bogusPkey, scratchC.data(), &foundProp), "AssocGetDetailsOfPropKey[bogus_pkey]");
    ExpectHrErr(SH32::InvokeAssocGetDetailsOfPropKey(nullptr, nullptr, &bogusPkey, nullptr, &foundProp), "AssocGetDetailsOfPropKey[null_psf]");

    std::array<wchar_t, 64U> badStoragePath{};
    CopyWideZ(badStoragePath.data(), badStoragePath.size(), L"Z:\\__cbnt_no_such_storage__.dat");
    std::array<std::uint16_t, 32U> badPkgName{ u'c', u'b', u'n', u't', u'_', u'n', u'o', u'_', u'p', u'k', u'g', 0U };
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_FullTrustCaller(badStoragePath.data(), 0U, &kIidIUnknown, &outPtr), "CreateStorageItemFromPath_FullTrustCaller[f0]");
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_FullTrustCaller(badStoragePath.data(), 1U, &kShellBogusIid, &outPtr), "CreateStorageItemFromPath_FullTrustCaller[f1]");
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(badStoragePath.data(), 0U, badPkgName.data(), &kIidIUnknown, &outPtr), "CreateStorageItemFromPath_FullTrustCaller_ForPackage[f0]");
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(badStoragePath.data(), 1U, badPkgName.data(), &kShellBogusIid, &outPtr), "CreateStorageItemFromPath_FullTrustCaller_ForPackage[f1]");
    GUID bogusPtIid = kShellBogusIid;
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_PartialTrustCaller(badPkgName.data(), 0U, &bogusPtIid, &outPtr), "CreateStorageItemFromPath_PartialTrustCaller[f0]");
    ExpectHrErr(SH32::InvokeCreateStorageItemFromPath_PartialTrustCaller(badPkgName.data(), 0xFFFFFFFFU, &bogusPtIid, &outPtr), "CreateStorageItemFromPath_PartialTrustCaller[fmax]");

    static constexpr wchar_t kBadShellClass[] = L"Cbnt.NonExistent.ShellClass";
    void* badShellHs = nullptr;
    ASSERT_EQ(CbNt::Layers::ComBase::InvokeWindowsCreateString(kBadShellClass, static_cast<std::uint32_t>(std::size(kBadShellClass) - 1U), &badShellHs).value_or(E_FAIL), S_OK);
    ExpectHrErr(SH32::InvokeDllGetActivationFactory(std::bit_cast<std::uint32_t*>(badShellHs), &outPtr), "DllGetActivationFactory[missing]");
    ExpectHrErr(SH32::InvokeDllGetActivationFactory(nullptr, &outPtr), "DllGetActivationFactory[null]");
    ExpectHrOk(CbNt::Layers::ComBase::InvokeWindowsDeleteString(badShellHs), "WindowsDeleteString[shell_bad_hs]");
    std::uint64_t persistedOut = 0ULL;
    ExpectHrErr(SH32::InvokeGetSystemPersistedStorageItemList(std::bit_cast<std::uintptr_t>(&kShellBogusIid), &persistedOut), "GetSystemPersistedStorageItemList[bogus_iid]");

    // PifMgr_* / SHAddDefaultPropertiesByExt / SHAssocEnumHandlersForProtocolByApplication / SHCoCreateInstance* / SHCreateShellFolderView*
    ExpectValEq(SH32::InvokePifMgr_GetProperties(nullptr, nullptr, nullptr, 0, 0U), 0ULL, "PifMgr_GetProperties[null]");
    ExpectValEq(SH32::InvokePifMgr_GetProperties(INVALID_HANDLE_VALUE, "", scratchA.data(), 0, 0U), 0ULL, "PifMgr_GetProperties[invalid]");
    ExpectValEq(SH32::InvokePifMgr_SetProperties(nullptr, nullptr, nullptr, 0, 0U), 0ULL, "PifMgr_SetProperties[null]");
    ExpectValEq(SH32::InvokePifMgr_SetProperties(INVALID_HANDLE_VALUE, "", scratchA.data(), 0, 0U), 0ULL, "PifMgr_SetProperties[invalid]");

    // SHAddDefaultPropertiesByExt falls back to HKCR\* (SetDefaultsFor) and unconditionally calls IPropertyStore::GetValue/SetValue -> use live CLSID_InMemoryPropertyStore.
    constexpr GUID kClsidInMemoryPropertyStore{ 0x9A02E012U, 0x6303U, 0x4E1EU, { 0xB9U, 0xA1U, 0x63U, 0x0FU, 0x80U, 0x25U, 0x92U, 0xC5U } };
    ScopedShellComPtr memPropStore;
    ExpectHrOk(CbNt::Layers::ComBase::InvokeCoCreateInstance(&kClsidInMemoryPropertyStore, nullptr, CLSCTX_INPROC_SERVER, &kIidIPropertyStore, memPropStore.Put()), "CoCreateInstance[InMemoryPropertyStore]");
    ASSERT_NE(memPropStore.Get(), nullptr);
    ExpectHrOk(SH32::InvokeSHAddDefaultPropertiesByExt(L".cbnt_no_such_ext", memPropStore.Get()), "SHAddDefaultPropertiesByExt[unknown_ext]");
    ExpectHrOk(SH32::InvokeSHAddDefaultPropertiesByExt(L".txt", memPropStore.Get()), "SHAddDefaultPropertiesByExt[txt]");
    ExpectHrErr(SH32::InvokeSHAssocEnumHandlersForProtocolByApplication(L"cbntnosuchproto", &kShellBogusIid, &outPtr), "SHAssocEnumHandlersForProtocolByApplication[bogus]");
    ExpectHrErr(SH32::InvokeSHCoCreateInstance(L"not-a-clsid", &kShellBogusIid, nullptr, &kShellBogusIid, &outPtr), "SHCoCreateInstance[bad_clsid]");
    ExpectHrErr(SH32::InvokeSHCoCreateInstanceWorker(L"not-a-clsid", &kShellBogusIid, nullptr, &kShellBogusIid, &outPtr), "SHCoCreateInstanceWorker[bad_clsid]");

    SFV_CREATE sfvBad{};
    ExpectHrErr(SH32::InvokeSHCreateShellFolderView(&sfvBad, &outPtr), "SHCreateShellFolderView[zero_cbsize]");
    ExpectHrErr(SH32::InvokeSHCreateShellFolderView(nullptr, &outPtr), "SHCreateShellFolderView[null]");
    ExpectHrErr(SH32::InvokeSHCreateShellFolderViewEx(scratchA.data(), &outPtr), "SHCreateShellFolderViewEx[invalid]");
    ExpectHrErr(SH32::InvokeSHCreateShellFolderViewEx(scratchB.data(), &outPtr), "SHCreateShellFolderViewEx[invalid2]");

    // SHDoDragDrop, SHEnumerateUnreadMailAccountsW, SHFreeNameMappings, SHGetLocalizedName, SHGetSetFolderCustomSettings,
    // SHGetUnreadMailCountW, SHHandleUpdateImage, SHLoadInProc, SHReplaceFromPropSheetExtArray, SHResolveLibrary,
    // SHShellFolderView_Message, ShellHookProc, Shell_NotifyIconGetRect
    ExpectHrErr(SH32::InvokeSHDoDragDrop(win.Get(), nullptr, nullptr, 0U, nullptr), "SHDoDragDrop[null_data]");

    const HKEY invalidHkey = std::bit_cast<HKEY>(INVALID_HANDLE_VALUE);
    std::array<wchar_t, 64U> mailBuf{};
    ExpectHrErr(SH32::InvokeSHEnumerateUnreadMailAccountsW(invalidHkey, 0U, mailBuf.data(), static_cast<std::int32_t>(mailBuf.size())), "SHEnumerateUnreadMailAccountsW[invalid1]");
    ExpectHrErr(SH32::InvokeSHEnumerateUnreadMailAccountsW(invalidHkey, 1U, mailBuf.data(), 0), "SHEnumerateUnreadMailAccountsW[invalid2]");
    ExpectVoidOk(SH32::InvokeSHFreeNameMappings(nullptr), "SHFreeNameMappings[null]");

    std::array<wchar_t, MAX_PATH> locMod{};
    std::int32_t locId = 0;
    ExpectHrErr(SH32::InvokeSHGetLocalizedName(L"C:\\__cbnt_no_such_loc__.txt", nullptr, 0U, nullptr), "SHGetLocalizedName[zero_buf]");
    ExpectHrErr(SH32::InvokeSHGetLocalizedName(L"C:\\__cbnt_no_such_loc__.txt", locMod.data(), static_cast<std::uint32_t>(locMod.size()), &locId), "SHGetLocalizedName[missing]");

    ExpectHrErr(SH32::InvokeSHGetSetFolderCustomSettings(nullptr, nullptr, 0U), "SHGetSetFolderCustomSettings[null]");

    std::uint32_t unreadCnt = 0U;
    FILETIME unreadFt{};
    ExpectHrErr(SH32::InvokeSHGetUnreadMailCountW(invalidHkey, L"", &unreadCnt, &unreadFt, mailBuf.data(), static_cast<std::int32_t>(mailBuf.size())), "SHGetUnreadMailCountW[invalid1]");
    ExpectHrErr(SH32::InvokeSHGetUnreadMailCountW(invalidHkey, nullptr, nullptr, nullptr, nullptr, 0), "SHGetUnreadMailCountW[invalid2]");

    ExpectValEq(SH32::InvokeSHHandleUpdateImage(scratchA.data()), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "SHHandleUpdateImage[invalid]");
    ExpectHrErr(SH32::InvokeSHLoadInProc(&kShellBogusIid), "SHLoadInProc[e_notimpl]");
    ExpectValEq(SH32::InvokeSHReplaceFromPropSheetExtArray(scratchA.data(), 1U, scratchB.data(), 1), 0ULL, "SHReplaceFromPropSheetExtArray[empty]");
    ExpectHrErr(SH32::InvokeSHResolveLibrary(nullptr), "SHResolveLibrary[null]");
    ExpectValEq(SH32::InvokeSHShellFolderView_Message(win.Get(), 0U, 0), 0ULL, "SHShellFolderView_Message[live_win]");
    ExpectValEq(SH32::InvokeSHShellFolderView_Message(nullptr, 0U, 0), 0ULL, "SHShellFolderView_Message[null]");
    ExpectValEq(SH32::InvokeShellHookProc(0U, 0U, 0U), 0ULL, "ShellHookProc[stub0]");
    RECT iconRect{};
    ExpectHrErr(SH32::InvokeShell_NotifyIconGetRect(nullptr, &iconRect), "Shell_NotifyIconGetRect[null_id]");
    ExpectHrErr(SH32::InvokeShell_NotifyIconGetRect(nullptr, nullptr), "Shell_NotifyIconGetRect[null_both]");

    // SHELL32_* internal exports (all 35 covered cleanly with live & boundary inputs)
    std::array<std::uint16_t, 32U> driveWords{ u'Z', u':', u'\\', 0U };
    std::array<std::uint16_t, 32U> emptyWords{ 0U };
    ExpectValEq(SH32::InvokeSHELL32_CDBurn_DriveSupportedForDataBurn(driveWords.data()), 0ULL, "SHELL32_CDBurn_DriveSupportedForDataBurn[Z]");
    ExpectValEq(SH32::InvokeSHELL32_CDBurn_DriveSupportedForDataBurn(emptyWords.data()), 0ULL, "SHELL32_CDBurn_DriveSupportedForDataBurn[empty]");
    ExpectValEq(SH32::InvokeSHELL32_CDBurn_IsBlankDisc(driveWords.data()), 0ULL, "SHELL32_CDBurn_IsBlankDisc[Z]");
    ExpectValEq(SH32::InvokeSHELL32_CDBurn_IsBlankDisc(emptyWords.data()), 0ULL, "SHELL32_CDBurn_IsBlankDisc[empty]");
    ExpectHrErr(SH32::InvokeSHELL32_CDBurn_OnMediaChange(0, driveWords.data()), "SHELL32_CDBurn_OnMediaChange[Z]");
    ExpectHrErr(SH32::InvokeSHELL32_CDBurn_OnMediaChange(0, nullptr), "SHELL32_CDBurn_OnMediaChange[null]");

    ExpectHrErr(SH32::InvokeSHELL32_CFillPropertiesTask_CreateInstance(scratchA.data(), 0U, 0U, &outPtr), "SHELL32_CFillPropertiesTask_CreateInstance[1]");
    ExpectHrErr(SH32::InvokeSHELL32_CFillPropertiesTask_CreateInstance(nullptr, 0U, 0U, &outPtr), "SHELL32_CFillPropertiesTask_CreateInstance[2]");
    ExpectHrErr(SH32::InvokeSHELL32_CLocationFolderUI_CreateInstance(nullptr, nullptr, &kShellBogusIid, &outPtr), "SHELL32_CLocationFolderUI_CreateInstance[null]");

    std::array<std::uint8_t, 32U> emptyVariant{};
    std::array<std::uint8_t, 64U> catOut{};
    std::array<std::uint8_t, 64U> catOut2{};
    ExpectHrOk(SH32::InvokeSHELL32_CPL_CategoryIdArrayFromVariant(emptyVariant.data(), catOut.data()), "SHELL32_CPL_CategoryIdArrayFromVariant[empty1]");
    ExpectHrOk(SH32::InvokeSHELL32_CPL_CategoryIdArrayFromVariant(emptyVariant.data(), catOut2.data()), "SHELL32_CPL_CategoryIdArrayFromVariant[empty2]");
    ExpectBoolFalse(SH32::InvokeSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey(nullptr, nullptr), "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey[null]");
    ExpectBoolFalse(SH32::InvokeSHELL32_CPL_IsLegacyCanonicalNameListedUnderKey(L"cbnt_no_key", emptyWords.data()), "SHELL32_CPL_IsLegacyCanonicalNameListedUnderKey[missing]");

    std::array<char, 64U> wowDisp{};
    ExpectHrErr(SH32::InvokeSHELL32_CPL_ModifyWowDisplayName(wowDisp.data(), 1U), "SHELL32_CPL_ModifyWowDisplayName[len1]");
    ExpectHrErr(SH32::InvokeSHELL32_CPL_ModifyWowDisplayName(wowDisp.data(), 0xFFFFFFFFU), "SHELL32_CPL_ModifyWowDisplayName[invalid]");

    ExpectHrErr(SH32::InvokeSHELL32_CRecentDocsContextMenu_CreateInstance(0U, &kShellBogusIid, &outPtr), "SHELL32_CRecentDocsContextMenu_CreateInstance[bogus1]");
    ExpectHrErr(SH32::InvokeSHELL32_CRecentDocsContextMenu_CreateInstance(0U, scratchA.data(), &outPtr), "SHELL32_CRecentDocsContextMenu_CreateInstance[bogus2]");
    ExpectHrErr(SH32::InvokeSHELL32_CTransferConfirmation_CreateInstance(nullptr, nullptr, nullptr), "SHELL32_CTransferConfirmation_CreateInstance[null]");
    ExpectHrErr(SH32::InvokeSHELL32_CTransferConfirmation_CreateInstance(scratchA.data(), &kShellBogusIid, &outPtr), "SHELL32_CTransferConfirmation_CreateInstance[bogus]");

    ExpectValEq(SH32::InvokeSHELL32_CallFileCopyHooks(0U, 0U, 0U, nullptr, 0, nullptr, 0), static_cast<std::uint64_t>(IDYES), "SHELL32_CallFileCopyHooks[f0]");
    ExpectValEq(SH32::InvokeSHELL32_CallFileCopyHooks(1U, 1U, 1U, nullptr, 1, nullptr, 1), static_cast<std::uint64_t>(IDYES), "SHELL32_CallFileCopyHooks[f1]");

    std::uint32_t msiCmdLen = 0U;
    ExpectWin32Err(SH32::InvokeSHELL32_CommandLineFromMsiDescriptor(nullptr, nullptr, &msiCmdLen), "SHELL32_CommandLineFromMsiDescriptor[null]");
    ExpectValEq(SH32::InvokeSHELL32_CopySecondaryTiles(nullptr), 0ULL, "SHELL32_CopySecondaryTiles[null]");
    ExpectValEq(SH32::InvokeSHELL32_CopySecondaryTiles(scratchA.data()), 0ULL, "SHELL32_CopySecondaryTiles[buf]");

    GUID bogusGuidMut = kShellBogusIid;
    ExpectHrErr(SH32::InvokeSHELL32_CreateConfirmationInterrupt(scratchA.data(), &kShellBogusIid, &outPtr), "SHELL32_CreateConfirmationInterrupt[1]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateConfirmationInterrupt(scratchB.data(), &kShellBogusIid, &outPtr), "SHELL32_CreateConfirmationInterrupt[2]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateConflictInterrupt(scratchA.data(), scratchB.data(), scratchC.data(), &kShellBogusIid, &outPtr), "SHELL32_CreateConflictInterrupt[1]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateConflictInterrupt(scratchB.data(), nullptr, nullptr, &kShellBogusIid, &outPtr), "SHELL32_CreateConflictInterrupt[2]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateDefaultOperationDataProvider(&bogusGuidMut, &outPtr), "SHELL32_CreateDefaultOperationDataProvider[1]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateDefaultOperationDataProvider(scratchA.data(), &outPtr), "SHELL32_CreateDefaultOperationDataProvider[2]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateQosRecorder(scratchA.data(), scratchB.data(), &outPtr), "SHELL32_CreateQosRecorder[1]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateQosRecorder(nullptr, nullptr, &outPtr), "SHELL32_CreateQosRecorder[2]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateSharePointView(nullptr, &bogusGuidMut, &outPtr), "SHELL32_CreateSharePointView[null]");
    ExpectHrErr(SH32::InvokeSHELL32_CreateSharePointView(badStoragePath.data(), &bogusGuidMut, &outPtr), "SHELL32_CreateSharePointView[bad]");

    ExpectValEq(SH32::InvokeSHELL32_GetDPIAdjustedLogicalSize(win.Get(), 0, 0U), 0ULL, "SHELL32_GetDPIAdjustedLogicalSize[win_0]");
    ExpectValEq(SH32::InvokeSHELL32_GetDPIAdjustedLogicalSize(nullptr, 0, 1U), 0ULL, "SHELL32_GetDPIAdjustedLogicalSize[null_1]");
    ExpectValEq(SH32::InvokeSHELL32_GetDiskCleanupPath(nullptr, 0), 1ULL, "SHELL32_GetDiskCleanupPath[null_0]");
    ExpectValEq(SH32::InvokeSHELL32_GetDiskCleanupPath(nullptr, 1), 1ULL, "SHELL32_GetDiskCleanupPath[null_1]");

    // SHELL32_GetRatingBucket & SHELL32_NormalizeRating write a full PROPVARIANT (VT_UI4 at +0, ulVal at +8 -> 12 bytes).
    PROPVARIANT ratingBucket{};
    ExpectHrOk(SH32::InvokeSHELL32_GetRatingBucket(0U, std::bit_cast<std::uint32_t*>(&ratingBucket)), "SHELL32_GetRatingBucket[0]");
    ExpectHrOk(SH32::InvokeSHELL32_GetRatingBucket(50U, std::bit_cast<std::uint32_t*>(&ratingBucket)), "SHELL32_GetRatingBucket[50]");
    PROPVARIANT normRating{};
    ExpectHrOk(SH32::InvokeSHELL32_NormalizeRating(0U, std::bit_cast<std::uint32_t*>(&normRating)), "SHELL32_NormalizeRating[0]");
    ExpectHrOk(SH32::InvokeSHELL32_NormalizeRating(50U, std::bit_cast<std::uint32_t*>(&normRating)), "SHELL32_NormalizeRating[50]");

    std::array<wchar_t, 64U> sqmBuf{};
    ExpectHrOk(SH32::InvokeSHELL32_GetSqmableFileName(L"", sqmBuf.data(), 0U), "SHELL32_GetSqmableFileName[0]");
    ExpectHrOk(SH32::InvokeSHELL32_GetSqmableFileName(L"sample.exe", sqmBuf.data(), static_cast<std::uint32_t>(sqmBuf.size())), "SHELL32_GetSqmableFileName[buf]");

    std::array<wchar_t, MAX_PATH> expIconBuf{};
    ExpectValNe(SH32::InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(L"%SystemRoot%\\System32\\shell32.dll", expIconBuf.data(), static_cast<std::uint32_t>(expIconBuf.size())), 0ULL, "SHELL32_IconCache_ExpandEnvAndSearchPath[live]");
    ExpectValEq(SH32::InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(L"", expIconBuf.data(), 0U), 0ULL, "SHELL32_IconCache_ExpandEnvAndSearchPath[zero]");

    ExpectValEq(SH32::InvokeSHELL32_IsGetKeyboardLayoutPresent(), 1ULL, "SHELL32_IsGetKeyboardLayoutPresent[1]");
    ExpectValEq(SH32::InvokeSHELL32_IsGetKeyboardLayoutPresent(), 1ULL, "SHELL32_IsGetKeyboardLayoutPresent[2]");
    ExpectValEq(SH32::InvokeSHELL32_IsSystemUpgradeInProgress(), 0ULL, "SHELL32_IsSystemUpgradeInProgress[1]");
    ExpectValEq(SH32::InvokeSHELL32_IsSystemUpgradeInProgress(), 0ULL, "SHELL32_IsSystemUpgradeInProgress[2]");
    ExpectBoolFalse(SH32::InvokeSHELL32_IsValidLinkInfo(nullptr), "SHELL32_IsValidLinkInfo[null]");

    ExpectHrErr(SH32::InvokeSHELL32_NotifyLinkTrackingServiceOfMove(INVALID_HANDLE_VALUE, nullptr, INVALID_HANDLE_VALUE, nullptr), "SHELL32_NotifyLinkTrackingServiceOfMove[null]");
    ExpectHrErr(SH32::InvokeSHELL32_NotifyLinkTrackingServiceOfMove(INVALID_HANDLE_VALUE, L"", INVALID_HANDLE_VALUE, L""), "SHELL32_NotifyLinkTrackingServiceOfMove[empty]");

    ExpectPtrNull(SH32::InvokeSHELL32_PifMgr_CloseProperties(nullptr, 0U), "SHELL32_PifMgr_CloseProperties[null]");
    // shell32!ValidPifHandle checks h <= g_MaxPifHandle and reads DWORD at [h+0xC] == 'JP' (0x504A):
    // pass a zeroed stack buffer so the magic check safely fails regardless of shuffle order / g_MaxPifHandle.
    std::array<std::uint8_t, 64U> fakePif{};
    const HANDLE fakePifHandle = std::bit_cast<HANDLE>(fakePif.data());
    ExpectValEq(SH32::InvokeSHELL32_PifMgr_CloseProperties(fakePifHandle, 0U), std::bit_cast<std::uintptr_t>(fakePifHandle), "SHELL32_PifMgr_CloseProperties[echo_handle]");
    ExpectValEq(SH32::InvokeSHELL32_PifMgr_GetProperties(0U, 0U, 0U, 0U, 0U), 0ULL, "SHELL32_PifMgr_GetProperties[0]");
    ExpectValEq(SH32::InvokeSHELL32_PifMgr_GetProperties(std::bit_cast<std::uintptr_t>(fakePif.data()), 0U, 0U, 0U, 0U), 0ULL, "SHELL32_PifMgr_GetProperties[fake]");
    ExpectValEq(SH32::InvokeSHELL32_PifMgr_SetProperties(0U, 0U, 0U, 0U, 0U), 0ULL, "SHELL32_PifMgr_SetProperties[0]");
    ExpectValEq(SH32::InvokeSHELL32_PifMgr_SetProperties(std::bit_cast<std::uintptr_t>(fakePif.data()), 0U, 0U, 0U, 0U), 0ULL, "SHELL32_PifMgr_SetProperties[fake]");

    ExpectWin32Err(SH32::InvokeSHELL32_SHDuplicateEncryptionInfoFile(L"Z:\\__cbnt_no_src__.dat", L"Z:\\__cbnt_no_dst__.dat", CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr), "SHELL32_SHDuplicateEncryptionInfoFile[missing1]");
    ExpectWin32Err(SH32::InvokeSHELL32_SHDuplicateEncryptionInfoFile(L"Z:\\__cbnt_no_src__.dat", L"Z:\\__cbnt_no_dst__.dat", OPEN_EXISTING, 0U, nullptr), "SHELL32_SHDuplicateEncryptionInfoFile[missing2]");

    std::array<std::uint16_t, 256U> userNameBuf{};
    std::uint32_t userNameLen = static_cast<std::uint32_t>(userNameBuf.size());
    ExpectBoolTrue(SH32::InvokeSHELL32_SHGetUserNameW(userNameBuf.data(), &userNameLen), "SHELL32_SHGetUserNameW[live]");
    EXPECT_GT(userNameLen, 0U);
    userNameLen = 0U;
    ExpectBoolFalse(SH32::InvokeSHELL32_SHGetUserNameW(userNameBuf.data(), &userNameLen), "SHELL32_SHGetUserNameW[zero_len]");

    ExpectBoolFalse(SH32::InvokeSHELL32_SHIsVirtualDevice(INVALID_HANDLE_VALUE), "SHELL32_SHIsVirtualDevice[invalid]");
    ExpectValEq(SH32::InvokeSHELL32_SHLogILFromFSIL(0U), 0ULL, "SHELL32_SHLogILFromFSIL[0]");
}

TEST(Func_Raii_ShellShlwApi, Shell32BothArchOrdinalsLiveAndBoundariesRaii)
{
    ScopedOrdComSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedTempDir tempDir(L"sh32_ord");
    ASSERT_TRUE(tempDir.Valid());
    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());

    // Live PIDL -> Ordinal_15 (ILGetDisplayName), Ordinal_186 (ILGetDisplayNameEx),
    // Ordinal_20 (ILClone), Ordinal_156 (ILFree), Ordinal_853 (SHGetPathFromIDListAlloc)
    const auto rLivePidl = SH32::InvokeILCreateFromPath(tempDir.Path().c_str());
    ExpectPtrNonNull(rLivePidl, "ILCreateFromPath[ord_fixture]");
    ScopedOrdPidl livePidl(rLivePidl.value_or(nullptr));
    ASSERT_NE(livePidl.Get(), nullptr);

    std::array<wchar_t, MAX_PATH> dispBuf{};
    ExpectBoolTrue(SH32::InvokeOrdinal_15(livePidl.Get(), dispBuf.data()), "Ordinal_15[ILGetDisplayName_live]");
    EXPECT_NE(dispBuf[0], L'\0');

    dispBuf.fill(L'\0');
    ExpectBoolTrue(SH32::InvokeOrdinal_186(nullptr, livePidl.Get(), dispBuf.data(), 0 /* ILGDN_FORPARSING */), "Ordinal_186[ILGetDisplayNameEx_live]");
    EXPECT_NE(dispBuf[0], L'\0');
    ExpectBoolFalse(SH32::InvokeOrdinal_186(nullptr, nullptr, nullptr, 0), "Ordinal_186[null]");

    const auto rClone20 = SH32::InvokeOrdinal_20(livePidl.Get());
    ExpectPtrNonNull(rClone20, "Ordinal_20[ILClone_live]");
    ExpectPtrNull(SH32::InvokeOrdinal_20(nullptr), "Ordinal_20[null]");
    if (rClone20.has_value() && *rClone20 != nullptr)
    {
        ExpectVoidOk(SH32::InvokeOrdinal_156(*rClone20), "Ordinal_156[ILFree_live]");
    }
    ExpectVoidOk(SH32::InvokeOrdinal_156(nullptr), "Ordinal_156[null]");

    wchar_t* allocPath853 = nullptr;
    ExpectHrOk(SH32::InvokeOrdinal_853(livePidl.Get(), &allocPath853, 0), "Ordinal_853[SHGetPathFromIDListAlloc_live]");
    if (allocPath853 != nullptr)
    {
        EXPECT_NE(allocPath853[0], L'\0');
        ::CoTaskMemFree(allocPath853);
    }

    // Live path/string ordinals: 29, 31, 32, 34, 37, 38, 45, 52, 94, 159, 175, 204, 713, 714, 930
    std::array<char, 64U> zeroAnsi{};
    ExpectBoolFalse(SH32::InvokeOrdinal_29(zeroAnsi.data()), "Ordinal_29[PathIsRoot_empty]");
    ExpectBoolFalse(SH32::InvokeOrdinal_29(nullptr), "Ordinal_29[null]");

    const wchar_t* sampleWithExt = L"C:\\Windows\\notepad.exe";
    const auto rExt31 = SH32::InvokeOrdinal_31(sampleWithExt);
    ASSERT_TRUE(rExt31.has_value() && *rExt31 != nullptr);
    EXPECT_EQ(std::wcscmp(*rExt31, L".exe"), 0);

    std::array<wchar_t, MAX_PATH> slashBuf{};
    CopyWideZ(slashBuf.data(), slashBuf.size(), L"C:\\Windows");
    const auto rSlash32 = SH32::InvokeOrdinal_32(slashBuf.data());
    ExpectPtrNonNull(rSlash32, "Ordinal_32[PathAddBackslashW_live]");
    EXPECT_EQ(std::wcscmp(slashBuf.data(), L"C:\\Windows\\"), 0);
    ExpectPtrNull(SH32::InvokeOrdinal_32(nullptr), "Ordinal_32[null]");

    const auto rFile34 = SH32::InvokeOrdinal_34(sampleWithExt);
    ASSERT_TRUE(rFile34.has_value() && *rFile34 != nullptr);
    EXPECT_EQ(std::wcscmp(*rFile34, L"notepad.exe"), 0);

    std::array<wchar_t, MAX_PATH> combBuf{};
    const auto rComb37 = SH32::InvokeOrdinal_37(combBuf.data(), L"C:\\Windows", L"System32");
    ExpectPtrNonNull(rComb37, "Ordinal_37[PathCombineW_live]");
    EXPECT_EQ(std::wcscmp(combBuf.data(), L"C:\\Windows\\System32"), 0);
    ExpectPtrNull(SH32::InvokeOrdinal_37(nullptr, nullptr, nullptr), "Ordinal_37[null]");

    std::array<wchar_t, MAX_PATH> stripBuf{};
    CopyWideZ(stripBuf.data(), stripBuf.size(), sampleWithExt);
    ExpectVoidOk(SH32::InvokeOrdinal_38(stripBuf.data()), "Ordinal_38[PathStripPathW_live]");
    EXPECT_EQ(std::wcscmp(stripBuf.data(), L"notepad.exe"), 0);

    std::array<wchar_t, MAX_PATH> existBuf{};
    CopyWideZ(existBuf.data(), existBuf.size(), tempDir.Path().c_str());
    ExpectValEq(SH32::InvokeOrdinal_45(existBuf.data()), 1ULL, "Ordinal_45[PathFileExists_live]");
    ExpectValEq(SH32::InvokeOrdinal_45(nullptr), 0ULL, "Ordinal_45[null]");

    const wchar_t* cmdWithArgs = L"notepad.exe /A sample.txt";
    const auto rArgs52 = SH32::InvokeOrdinal_52(cmdWithArgs);
    ASSERT_TRUE(rArgs52.has_value() && *rArgs52 != nullptr);
    EXPECT_EQ(std::wcscmp(*rArgs52, L"/A sample.txt"), 0);

    const std::wstring remSubDir = tempDir.Path() + L"\\ord94_rmdir";
    ASSERT_NE(::CreateDirectoryW(remSubDir.c_str(), nullptr), FALSE);
    ExpectBoolTrue(SH32::InvokeOrdinal_94(remSubDir.c_str()), "Ordinal_94[Win32RemoveDirectory_live]");
    ExpectBoolFalse(SH32::InvokeOrdinal_94(nullptr), "Ordinal_94[null]");

    ExpectValEq(SH32::InvokeOrdinal_95(0U), 0ULL, "Ordinal_95[SHLogILFromFSIL_0]");

    ExpectValNe(SH32::InvokeOrdinal_159(tempDir.Path().c_str()), 0ULL, "Ordinal_159[PathIsDirectoryW_live]");
    ExpectBoolFalse(SH32::InvokeOrdinal_159(nullptr), "Ordinal_159[null]");

    std::array<wchar_t, MAX_PATH> specBuf{};
    ExpectBoolTrue(SH32::InvokeOrdinal_175(nullptr, specBuf.data(), CSIDL_WINDOWS, FALSE), "Ordinal_175[SHGetSpecialFolderPathW_live]");
    EXPECT_NE(specBuf[0], L'\0');
    ExpectBoolFalse(SH32::InvokeOrdinal_175(win.Get(), nullptr, 0, FALSE), "Ordinal_175[null]");

    std::array<wchar_t, 64U> sizeFmtBuf{};
    const auto rFmt204 = SH32::InvokeOrdinal_204(4096U, sizeFmtBuf.data());
    ExpectPtrNonNull(rFmt204, "Ordinal_204[ShortSizeFormatExportW_4KB]");
    EXPECT_NE(sizeFmtBuf[0], L'\0');
    ExpectPtrNull(SH32::InvokeOrdinal_204(0U, nullptr), "Ordinal_204[null]");

    ExpectValEq(SH32::InvokeOrdinal_69(nullptr, 0U, nullptr, 0U), 0ULL, "Ordinal_69[SHGetNetResource_null0]");
    ExpectValEq(SH32::InvokeOrdinal_69(nullptr, 1U, nullptr, 64U), 0ULL, "Ordinal_69[SHGetNetResource_null1]");

    ExpectValEq(SH32::InvokeOrdinal_713("C:\\Windows\\System32\\kernel32.dll"), 0ULL, "Ordinal_713[PathIsTemporaryA_sys]");
    ExpectValEq(SH32::InvokeOrdinal_714(L"C:\\Windows\\System32\\kernel32.dll"), 0ULL, "Ordinal_714[PathIsTemporaryW_sys]");

    // Live Thread/DUI/Condition/DragDrop/URI/TestHook ordinals: 758, 849, 870, 871, 884, 888, 904, 905, 930, 932, 933, 2001
    ExpectHrErr(SH32::InvokeOrdinal_758(nullptr, nullptr), "Ordinal_758[SHCreateThreadUndoManager_null]");

    void* condFactOut = nullptr;
    ExpectHrErr(SH32::InvokeOrdinal_849(&kOrdBogusIid, &condFactOut), "Ordinal_849[SHCreateConditionFactory_bogus]");

    ExpectVoidOk(SH32::InvokeOrdinal_870(), "Ordinal_870[DUI_StartDeferUninit]");
    ExpectVoidOk(SH32::InvokeOrdinal_871(), "Ordinal_871[DUI_EndDeferUninit]");

    ExpectHrErr(SH32::InvokeOrdinal_884(win.Get(), nullptr, nullptr, 0, nullptr), "Ordinal_884[SHDoDragDropWithPreferredEffect_null]");
    ExpectValEq(SH32::InvokeOrdinal_888(win.Get()), 0ULL, "Ordinal_888[SHLimitInputEndSubclass_live]");

    std::uint32_t thFlagsOut = 0U;
    ExpectHrOk(SH32::InvokeOrdinal_904(1, 1), "Ordinal_904[SetThreadFlags_1]");
    ExpectHrOk(SH32::InvokeOrdinal_905(1, &thFlagsOut), "Ordinal_905[GetThreadFlags_1]");
    ExpectHrOk(SH32::InvokeOrdinal_904(1, 0), "Ordinal_904[SetThreadFlags_restore]");

    ExpectValNe(SH32::InvokeOrdinal_930(tempDir.Path().c_str()), 0ULL, "Ordinal_930[PathFileExistsForUniqueName_live]");
    ExpectValEq(SH32::InvokeOrdinal_930(nullptr), 0ULL, "Ordinal_930[null]");

    std::array<std::uint16_t, 32U> badUri{ u'n', u'o', u't', u'u', u'r', u'i', 0U };
    void* uriPathOut = nullptr;
    ExpectHrErr(SH32::InvokeOrdinal_932(badUri.data()), "Ordinal_932[SHValidateMSUri_bad]");
    ExpectHrErr(SH32::InvokeOrdinal_933(badUri.data(), badUri.data(), &uriPathOut), "Ordinal_933[SHGetPathFromMsUri_bad]");
    ExpectHrOk(SH32::InvokeOrdinal_2001(), "Ordinal_2001[TestHook_EnsureApplicationDefaults]");
}

TEST(Func_Raii_ShellShlwApi, Shell32X64PathStringAndNumberOrdinalsRaii)
{
#if defined(_M_X64)
    ScopedOrdComSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());

    // Ordinal_33 (PathRemoveBlanksW), Ordinal_35 (PathRemoveFileSpec), Ordinal_36 (PathAppend)
    std::array<wchar_t, 64U> blankBuf{};
    CopyWideZ(blankBuf.data(), blankBuf.size(), L"  C:\\Windows  ");
    ExpectVoidOk(SH32::InvokeOrdinal_33(blankBuf.data()), "Ordinal_33[PathRemoveBlanksW_live]");
    EXPECT_EQ(std::wcscmp(blankBuf.data(), L"C:\\Windows"), 0);
    ExpectVoidOk(SH32::InvokeOrdinal_33(nullptr), "Ordinal_33[null]");

    std::array<char, 64U> emptyPathBuf{};
    ExpectBoolFalse(SH32::InvokeOrdinal_35(nullptr), "Ordinal_35[null]");
    ExpectBoolFalse(SH32::InvokeOrdinal_35(emptyPathBuf.data()), "Ordinal_35[empty]");
    ExpectBoolTrue(SH32::InvokeOrdinal_36(emptyPathBuf.data(), ""), "Ordinal_36[empty]");
    ExpectBoolFalse(SH32::InvokeOrdinal_36(nullptr, nullptr), "Ordinal_36[null]");

    // Ordinal_39 (PathIsUNCW), Ordinal_40 (PathIsRelativeW), Ordinal_46 (PathMatchSpecW), Ordinal_48 (PathSetDlgItemPathW)
    ExpectBoolTrue(SH32::InvokeOrdinal_39(L"\\\\server\\share"), "Ordinal_39[PathIsUNCW_true]");
    ExpectBoolFalse(SH32::InvokeOrdinal_39(L"C:\\Windows"), "Ordinal_39[PathIsUNCW_false]");
    ExpectBoolTrue(SH32::InvokeOrdinal_40(L"relative\\sub"), "Ordinal_40[PathIsRelativeW_true]");
    ExpectBoolFalse(SH32::InvokeOrdinal_40(L"C:\\Windows"), "Ordinal_40[PathIsRelativeW_false]");
    ExpectBoolTrue(SH32::InvokeOrdinal_46(L"report.txt", L"*.txt"), "Ordinal_46[PathMatchSpecW_match]");
    ExpectBoolFalse(SH32::InvokeOrdinal_46(L"report.txt", L"*.bin"), "Ordinal_46[PathMatchSpecW_nomatch]");
    ExpectVoidOk(SH32::InvokeOrdinal_48(nullptr, 0, nullptr), "Ordinal_48[PathSetDlgItemPathW_null]");
    ExpectVoidOk(SH32::InvokeOrdinal_48(win.Get(), 999, L"C:\\Windows"), "Ordinal_48[PathSetDlgItemPathW_no_ctrl]");

    // Ordinal_50 (PathStripToRootW), Ordinal_55 (PathQuoteSpacesW), Ordinal_56 (PathUnquoteSpacesW), Ordinal_57 (PathGetDriveNumberW), Ordinal_58 (ParseField)
    std::array<wchar_t, 64U> rootBuf{};
    CopyWideZ(rootBuf.data(), rootBuf.size(), L"C:\\Windows\\System32");
    ExpectBoolTrue(SH32::InvokeOrdinal_50(rootBuf.data()), "Ordinal_50[PathStripToRootW_live]");
    EXPECT_EQ(std::wcscmp(rootBuf.data(), L"C:\\"), 0);
    ExpectBoolFalse(SH32::InvokeOrdinal_50(nullptr), "Ordinal_50[null]");

    std::array<wchar_t, 64U> quoteBuf{};
    CopyWideZ(quoteBuf.data(), quoteBuf.size(), L"C:\\Program Files\\Test");
    ExpectBoolTrue(SH32::InvokeOrdinal_55(quoteBuf.data()), "Ordinal_55[PathQuoteSpacesW_live]");
    EXPECT_EQ(quoteBuf[0], L'"');
    ExpectBoolFalse(SH32::InvokeOrdinal_55(nullptr), "Ordinal_55[null]");
    ExpectBoolTrue(SH32::InvokeOrdinal_56(quoteBuf.data()), "Ordinal_56[PathUnquoteSpacesW_live]");
    EXPECT_EQ(quoteBuf[0], L'C');
    ExpectBoolFalse(SH32::InvokeOrdinal_56(nullptr), "Ordinal_56[null]");

    ExpectValEq(SH32::InvokeOrdinal_57(L"C:\\Windows"), 2ULL, "Ordinal_57[PathGetDriveNumberW_C]");
    ExpectValEq(SH32::InvokeOrdinal_57(nullptr), static_cast<std::uint64_t>(static_cast<std::int64_t>(-1)), "Ordinal_57[null]");

    std::array<std::uint16_t, 32U> fieldIn{ u'a', u',', u'b', 0U };
    std::array<std::uint16_t, 32U> fieldOut{};
    ExpectValEq(SH32::InvokeOrdinal_58(fieldIn.data(), 1, fieldOut.data(), static_cast<std::int32_t>(fieldOut.size())), 1ULL, "Ordinal_58[ParseField_1]");
    ExpectValEq(SH32::InvokeOrdinal_58(nullptr, 0, nullptr, 0), 0ULL, "Ordinal_58[null]");

    // Ordinal_65 (InvalidateDriveType), Ordinal_76 (DragQueryInfo), Ordinal_97 (CAutoPlayVerb::DragLeave)
    ExpectVoidOk(SH32::InvokeOrdinal_65(25), "Ordinal_65[InvalidateDriveType_Z]");
    ExpectVoidOk(SH32::InvokeOrdinal_65(-1), "Ordinal_65[InvalidateDriveType_neg1]");
    ExpectValEq(SH32::InvokeOrdinal_76(nullptr, 0U), 0ULL, "Ordinal_76[DragQueryInfo_0]");
    ExpectValEq(SH32::InvokeOrdinal_76(nullptr, 1U), 0ULL, "Ordinal_76[DragQueryInfo_1]");
    ExpectHrOk(SH32::InvokeOrdinal_97(0U, 0U, 0U), "Ordinal_97[stub_0]");

    // Ordinal_145 (PathFindOnPathW), Ordinal_205 (Printer_LoadIconsW), Ordinal_209 (Int64ToString), Ordinal_210 (LargeIntegerToString), Ordinal_212
    std::array<wchar_t, MAX_PATH> findBuf{};
    CopyWideZ(findBuf.data(), findBuf.size(), L"kernel32.dll");
    ExpectBoolTrue(SH32::InvokeOrdinal_145(findBuf.data(), nullptr), "Ordinal_145[PathFindOnPathW_kernel32]");
    ExpectBoolFalse(SH32::InvokeOrdinal_145(nullptr, nullptr), "Ordinal_145[null]");

    ExpectVoidOk(SH32::InvokeOrdinal_205(L"__cbnt_no_printer__", nullptr, nullptr), "Ordinal_205[Printer_LoadIconsW]");

    std::array<wchar_t, 64U> numBuf{};
    ExpectValNe(SH32::InvokeOrdinal_209(12345LL, numBuf.data(), static_cast<std::uint32_t>(numBuf.size()), FALSE, nullptr, 0U), 0ULL, "Ordinal_209[Int64ToString_live]");
    ExpectValEq(SH32::InvokeOrdinal_209(0LL, numBuf.data(), 0U, FALSE, nullptr, 0U), 0ULL, "Ordinal_209[Int64ToString_zero]");

    std::int64_t liVal = 67890LL;
    std::array<wchar_t, 64U> liBuf{};
    ExpectValNe(SH32::InvokeOrdinal_210(&liVal, liBuf.data(), static_cast<std::uint32_t>(liBuf.size()), FALSE, nullptr, 0), 0ULL, "Ordinal_210[LargeIntegerToString_live]");
    ExpectValEq(SH32::InvokeOrdinal_210(&liVal, liBuf.data(), 0U, FALSE, nullptr, 0), 0ULL, "Ordinal_210[LargeIntegerToString_zero]");

    std::array<std::uint8_t, 64U> prnBuf{};
    ExpectBoolFalse(SH32::InvokeOrdinal_212(L"__cbnt_no_printer__", prnBuf.data()), "Ordinal_212[Printer_AddPrinterPropPages]");

    // Ordinal_236 (SHTestTokenPrivilegeW), Ordinal_237 (SHShouldShowWizards), Ordinal_241 (SHGetUserDisplayName)
    ExpectValEq(SH32::InvokeOrdinal_236(INVALID_HANDLE_VALUE, L""), 0ULL, "Ordinal_236[SHTestTokenPrivilegeW_inv]");
    ExpectValEq(SH32::InvokeOrdinal_236(nullptr, nullptr), 0ULL, "Ordinal_236[null]");
    ExpectValEq(SH32::InvokeOrdinal_237(0U), 1ULL, "Ordinal_237[SHShouldShowWizards_0]");
    ExpectValEq(SH32::InvokeOrdinal_237(1U), 1ULL, "Ordinal_237[SHShouldShowWizards_1]");
    ExpectHrErr(SH32::InvokeOrdinal_241(numBuf.data(), nullptr), "Ordinal_241[SHGetUserDisplayName_null_len]");
    ExpectHrErr(SH32::InvokeOrdinal_241(nullptr, nullptr), "Ordinal_241[null]");

    // Ordinal_249 (PathParseIconLocationW), Ordinal_250 (PathRemoveExtensionW), Ordinal_251 (PathRemoveArgsW),
    // Ordinal_252 (PathIsURLW), Ordinal_257, Ordinal_259, Ordinal_650 (PathIsSameRootW), Ordinal_703/704 (GUIDFromStringA/W), Ordinal_755 (PathIsEqualOrSubFolder)
    std::array<wchar_t, 64U> iconLoc{};
    CopyWideZ(iconLoc.data(), iconLoc.size(), L"shell32.dll,5");
    ExpectValEq(SH32::InvokeOrdinal_249(iconLoc.data()), 5ULL, "Ordinal_249[PathParseIconLocationW_5]");
    ExpectValEq(SH32::InvokeOrdinal_249(nullptr), 0ULL, "Ordinal_249[null]");

    std::array<wchar_t, 64U> extBuf{};
    CopyWideZ(extBuf.data(), extBuf.size(), L"sample.txt");
    ExpectVoidOk(SH32::InvokeOrdinal_250(extBuf.data()), "Ordinal_250[PathRemoveExtensionW_live]");
    EXPECT_EQ(std::wcscmp(extBuf.data(), L"sample"), 0);
    ExpectVoidOk(SH32::InvokeOrdinal_250(nullptr), "Ordinal_250[null]");

    std::array<wchar_t, 64U> argsBuf{};
    CopyWideZ(argsBuf.data(), argsBuf.size(), L"app.exe /flag");
    ExpectVoidOk(SH32::InvokeOrdinal_251(argsBuf.data()), "Ordinal_251[PathRemoveArgsW_live]");
    EXPECT_EQ(std::wcscmp(argsBuf.data(), L"app.exe"), 0);
    ExpectVoidOk(SH32::InvokeOrdinal_251(nullptr), "Ordinal_251[null]");

    ExpectBoolTrue(SH32::InvokeOrdinal_252(L"https://example.com"), "Ordinal_252[PathIsURLW_https]");
    ExpectBoolFalse(SH32::InvokeOrdinal_252(L"C:\\Windows"), "Ordinal_252[PathIsURLW_path]");
    ExpectHrOk(SH32::InvokeOrdinal_257(1U), "Ordinal_257[stub_0]");
    ExpectValEq(SH32::InvokeOrdinal_259(1U), 1ULL, "Ordinal_259[stub_1]");

    ExpectBoolTrue(SH32::InvokeOrdinal_650(L"C:\\Windows", L"C:\\Users"), "Ordinal_650[PathIsSameRootW_true]");
    ExpectBoolFalse(SH32::InvokeOrdinal_650(nullptr, nullptr), "Ordinal_650[null]");

    GUID parsedGuidA{};
    ExpectValEq(SH32::InvokeOrdinal_703("{00000000-0000-0000-C000-000000000046}", &parsedGuidA), 1ULL, "Ordinal_703[GUIDFromStringA_live]");
    ExpectValEq(SH32::InvokeOrdinal_703(nullptr, nullptr), 0ULL, "Ordinal_703[null]");

    GUID parsedGuidW{};
    ExpectBoolTrue(SH32::InvokeOrdinal_704(L"{00000000-0000-0000-C000-000000000046}", &parsedGuidW), "Ordinal_704[GUIDFromStringW_live]");
    ExpectBoolFalse(SH32::InvokeOrdinal_704(L"not-a-guid", &parsedGuidW), "Ordinal_704[bad]");

    std::array<wchar_t, 64U> parentW{};
    CopyWideZ(parentW.data(), parentW.size(), L"C:\\Windows");
    ExpectValEq(SH32::InvokeOrdinal_755(parentW.data(), L"C:\\Windows\\System32"), 1ULL, "Ordinal_755[PathIsEqualOrSubFolder_true]");
    ExpectValEq(SH32::InvokeOrdinal_755(nullptr, L"C:\\Windows"), 0ULL, "Ordinal_755[null]");
#else
    // X64-only Shell32 path/string ordinals have shifted/incompatible Win32 ordinal numbers; verify module load.
    EXPECT_NE(::GetModuleHandleW(L"shell32.dll"), nullptr);
#endif
}

TEST(Func_Raii_ShellShlwApi, Shell32X64ConditionAssocAndShellOrdinalsRaii)
{
#if defined(_M_X64)
    ScopedOrdComSta sta;
    ASSERT_TRUE(sta.Ok());

    Fix::ScopedMessageWindow win;
    ASSERT_TRUE(win.Valid());
    void* outObj = nullptr;
    std::array<std::uint8_t, 64U> scratch1{};
    std::array<std::uint8_t, 64U> scratch2{};
    std::array<std::uint8_t, 64U> scratch3{};

    // Ordinal_70 (SHCreateDefClassObject), Ordinal_128 (DllGetClassObject), Ordinal_184 (ArrangeWindows)
    std::uint32_t defRef = 0U;
    ExpectHrErr(SH32::InvokeOrdinal_70(&kOrdBogusIid, &outObj, nullptr, &defRef, &kOrdBogusIid), "Ordinal_70[SHCreateDefClassObject_bogus]");
    ExpectHrErr(SH32::InvokeOrdinal_128(&kOrdBogusIid, &kOrdBogusIid, &outObj), "Ordinal_128[DllGetClassObject_bogus1]");
    ExpectHrErr(SH32::InvokeOrdinal_128(&kOrdBogusIid, &kOrdIidIUnknown, &outObj), "Ordinal_128[DllGetClassObject_bogus2]");

    RECT arrRect{ 0, 0, 100, 100 };
    HWND arrWins[1]{ nullptr };
    ExpectValEq(SH32::InvokeOrdinal_184(nullptr, 0U, &arrRect, 0U, arrWins), 0ULL, "Ordinal_184[ArrangeWindows_zero]");
    ExpectValEq(SH32::InvokeOrdinal_184(nullptr, 1U, &arrRect, 1U, arrWins), 0ULL, "Ordinal_184[ArrangeWindows_bad_hwnd]");

    // Ordinal_260 (CreateInfoTipFromItem), Ordinal_261 (SHGetUserPicturePath), Ordinal_270 (SHResolveUserNames)
    std::array<char, 64U> ansiBuf{};
    std::array<wchar_t, 64U> wideBuf{};
    std::array<std::uint16_t, 64U> wordBuf{};
    ExpectHrErr(SH32::InvokeOrdinal_260(0U, scratch1.data(), ansiBuf.data(), scratch2.data(), &outObj), "Ordinal_260[CreateInfoTipFromItem_1]");
    ExpectHrErr(SH32::InvokeOrdinal_260(0U, scratch2.data(), ansiBuf.data(), scratch3.data(), &outObj), "Ordinal_260[CreateInfoTipFromItem_2]");
    ExpectHrErr(SH32::InvokeOrdinal_261(wideBuf.data(), 0, ansiBuf.data(), 0), "Ordinal_261[SHGetUserPicturePath_0]");
    ExpectHrErr(SH32::InvokeOrdinal_270(L"", wordBuf.data(), 0U), "Ordinal_270[SHResolveUserNames_empty]");
    ExpectHrErr(SH32::InvokeOrdinal_270(nullptr, nullptr, 0U), "Ordinal_270[null]");

    // Ordinal_690 (SHIsLegacyAnsiProperty), Ordinal_748 (SHLimitInputCombo), Ordinal_751 (SHSimulateDropOnClsid),
    // Ordinal_752 (SHGetComputerDisplayName), Ordinal_754 (SHLimitInputEditWithFlags)
    std::int32_t isAnsiProp = 0;
    ExpectBoolFalse(SH32::InvokeOrdinal_690(&kOrdBogusIid, 0U, &isAnsiProp), "Ordinal_690[SHIsLegacyAnsiProperty_out]");
    ExpectBoolFalse(SH32::InvokeOrdinal_690(&kOrdBogusIid, 0U, nullptr), "Ordinal_690[SHIsLegacyAnsiProperty_null]");
    // Ordinal_748 (SHLimitInputCombo(HWND, IShellFolder*)) calls EnumChildWindows(hwnd, ...) -> NULL hwnd enumerates desktop windows & derefs arg2.
    Fix::ScopedMessageWindow win2;
    ASSERT_TRUE(win2.Valid());
    ExpectHrErr(SH32::InvokeOrdinal_748(win.Get(), 0), "Ordinal_748[SHLimitInputCombo_win]");
    ExpectHrErr(SH32::InvokeOrdinal_748(win2.Get(), 0), "Ordinal_748[SHLimitInputCombo_win2]");
    ExpectHrErr(SH32::InvokeOrdinal_751(scratch1.data(), 1U, scratch2.data(), scratch3.data()), "Ordinal_751[SHSimulateDropOnClsid_f1]");
    ExpectHrErr(SH32::InvokeOrdinal_752(L"__cbnt_no_host__", ansiBuf.data(), 0, wordBuf.data(), 0U), "Ordinal_752[SHGetComputerDisplayName_1]");
    ExpectHrErr(SH32::InvokeOrdinal_752(L"", ansiBuf.data(), 0, wordBuf.data(), 0U), "Ordinal_752[SHGetComputerDisplayName_2]");
    ExpectHrErr(SH32::InvokeOrdinal_754(nullptr, scratch1.data()), "Ordinal_754[SHLimitInputEditWithFlags_1]");
    ExpectHrErr(SH32::InvokeOrdinal_754(nullptr, scratch2.data()), "Ordinal_754[SHLimitInputEditWithFlags_2]");

    // Ordinal_765 (SHCreateAssocHandler), Ordinal_767 (AssocCreateListForClasses), Ordinal_778 (AssocGetPropListForExt), Ordinal_779 (IsBlockedFromOpenWithBrowse)
    ExpectHrErr(SH32::InvokeOrdinal_765(1U, L"", L"", &outObj), "Ordinal_765[SHCreateAssocHandler_empty]");
    ExpectHrErr(SH32::InvokeOrdinal_767(scratch1.data(), 1U, &kOrdBogusIid, &outObj), "Ordinal_767[AssocCreateListForClasses_1]");
    ExpectHrErr(SH32::InvokeOrdinal_767(scratch2.data(), 0U, &kOrdBogusIid, &outObj), "Ordinal_767[AssocCreateListForClasses_2]");
    ExpectHrErr(SH32::InvokeOrdinal_778(L".cbnt_none", scratch1.data(), scratch2.data(), &outObj), "Ordinal_778[AssocGetPropListForExt_1]");
    ExpectHrErr(SH32::InvokeOrdinal_778(L".cbnt_none2", scratch2.data(), scratch3.data(), &outObj), "Ordinal_778[AssocGetPropListForExt_2]");
    std::array<std::uint16_t, 16U> extWords{ u'.', u't', u'x', u't', 0U };
    ExpectValEq(SH32::InvokeOrdinal_779(extWords.data()), 0ULL, "Ordinal_779[IsBlockedFromOpenWithBrowse_txt]");
    ExpectValEq(SH32::InvokeOrdinal_779(wordBuf.data()), 0ULL, "Ordinal_779[IsBlockedFromOpenWithBrowse_empty]");

    // Ordinal_810 (SHGetUserPicturePathEx), Ordinal_811 (SHGetDefaultUserPicture), Ordinal_813 (SHUserSetPasswordHint),
    // Ordinal_816/817/825/831/847 (Condition/Filter factories), Ordinal_833 (SHKnownFolderFromCSIDL), Ordinal_840 (PathGetPathDisplayName)
    ExpectHrErr(SH32::InvokeOrdinal_810(nullptr, 0, L"sample", nullptr, 0U, nullptr, 0U), "Ordinal_810[SHGetUserPicturePathEx_null]");
    ExpectHrErr(SH32::InvokeOrdinal_811(ansiBuf.data(), 1U), "Ordinal_811[SHGetDefaultUserPicture_1]");
    ExpectHrErr(SH32::InvokeOrdinal_811(nullptr, 0U), "Ordinal_811[SHGetDefaultUserPicture_0]");
    ExpectHrErr(SH32::InvokeOrdinal_813(nullptr, 0U), "Ordinal_813[SHUserSetPasswordHint_null]");
    ExpectHrErr(SH32::InvokeOrdinal_813(wordBuf.data(), 0U), "Ordinal_813[SHUserSetPasswordHint_empty]");

    struct LocalOrdFailObj
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept
        {
            if (ppv != nullptr) *ppv = nullptr;
            return static_cast<std::int32_t>(0x80004002U);
        }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::int32_t __stdcall Fail() noexcept { return static_cast<std::int32_t>(0x80004002U); }
        const void* vtbl[16];
        const void* const* pVtbl;
        LocalOrdFailObj() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&Fail);
            vtbl[0] = std::bit_cast<const void*>(&QI);
            vtbl[1] = std::bit_cast<const void*>(&Ref);
            vtbl[2] = std::bit_cast<const void*>(&Ref);
        }
    } ordFailObj{};
    ExpectHrErr(SH32::InvokeOrdinal_816(0xFFFFFFFFU, &ordFailObj.pVtbl, scratch2.data(), &outObj), "Ordinal_816[SHCreateAndOrCondition_bad_type]");
    ExpectHrErr(SH32::InvokeOrdinal_817(scratch1.data(), 0, scratch2.data(), wordBuf.data(), scratch3.data(), &outObj), "Ordinal_817[SHCreateLeafCondition_invalid]");
    void* condArr[1]{ nullptr };
    ExpectHrErr(SH32::InvokeOrdinal_825(0U, condArr, 0U, &kOrdBogusIid, &outObj), "Ordinal_825[SHCombineMultipleConditions_zero]");
    // SHCreateFilterFromFullText returns S_FALSE + pCond==nullptr for empty query text, then dereferences pCond; pass non-empty query with bogus IID!
    std::array<std::uint16_t, 8U> filterQuery{ u'c', u'b', u'n', u't', 0U };
    ExpectHrErr(SH32::InvokeOrdinal_831(scratch1.data(), filterQuery.data(), filterQuery.data(), scratch2.data(), &outObj), "Ordinal_831[SHCreateFilterFromFullText_invalid]");

    GUID kfDesktop{};
    ExpectValEq(SH32::InvokeOrdinal_833(CSIDL_DESKTOP, &kfDesktop), 0ULL, "Ordinal_833[SHKnownFolderFromCSIDL_desktop]");
    GUID kfWindows{};
    ExpectValEq(SH32::InvokeOrdinal_833(CSIDL_WINDOWS, &kfWindows), 0ULL, "Ordinal_833[SHKnownFolderFromCSIDL_windows]");

    ExpectHrErr(SH32::InvokeOrdinal_840(L"C:\\Windows", ansiBuf.data(), 0U), "Ordinal_840[PathGetPathDisplayName_zero]");
    ExpectHrErr(SH32::InvokeOrdinal_840(L"", ansiBuf.data(), 0U), "Ordinal_840[PathGetPathDisplayName_empty]");
    ExpectHrErr(SH32::InvokeOrdinal_847(2U, condArr, 0U, nullptr, &kOrdBogusIid, &outObj), "Ordinal_847[SHCombineMultipleConditionsEx_1]");
    ExpectHrErr(SH32::InvokeOrdinal_847(3U, condArr, 0U, nullptr, &kOrdBogusIid, &outObj), "Ordinal_847[SHCombineMultipleConditionsEx_2]");

    // Ordinal_859 (WPC_InstallState), Ordinal_860 (SHGetCorrectOwnerSid), Ordinal_862 (SHCompareIDsFull),
    // Ordinal_864 (StampIconForElevation), Ordinal_865 (IsElevationRequired), Ordinal_880 (CreateAutoListParser),
    // Ordinal_881 (SHEnumClassesOfCategories), Ordinal_883 (PrepareURLForDisplayUTF8W)
    std::uint32_t wpcState = 0U;
    ExpectValEq(SH32::InvokeOrdinal_859(&wpcState), 0ULL, "Ordinal_859[WPC_InstallState_1]");
    ExpectValEq(SH32::InvokeOrdinal_859(&wpcState), 0ULL, "Ordinal_859[WPC_InstallState_2]");
    ExpectHrErr(SH32::InvokeOrdinal_860(L"S-1-0-invalid", scratch1.data(), &outObj), "Ordinal_860[SHGetCorrectOwnerSid_1]");
    ExpectHrErr(SH32::InvokeOrdinal_860(L"", scratch2.data(), &outObj), "Ordinal_860[SHGetCorrectOwnerSid_2]");

    std::int32_t cmpOut = 0;
    ExpectHrOk(SH32::InvokeOrdinal_862(0U, scratch1.data(), scratch2.data(), &cmpOut), "Ordinal_862[SHCompareIDsFull_empty]");
    ExpectHrErr(SH32::InvokeOrdinal_864(std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U)), 1, scratch1.data()), "Ordinal_864[StampIconForElevation_bad]");
    ExpectBoolFalse(SH32::InvokeOrdinal_865(L""), "Ordinal_865[IsElevationRequired_empty]");
    ExpectBoolFalse(SH32::InvokeOrdinal_865(nullptr), "Ordinal_865[null]");

    ScopedOrdComPtr autoListParser;
    GUID iidUnkMut = kOrdIidIUnknown;
    ExpectHrOk(SH32::InvokeOrdinal_880(&iidUnkMut, autoListParser.Put()), "Ordinal_880[CreateAutoListParser_iunk]");
    ExpectHrErr(SH32::InvokeOrdinal_881(0U, scratch1.data(), 0U, scratch2.data(), &outObj), "Ordinal_881[SHEnumClassesOfCategories_1]");
    ExpectHrErr(SH32::InvokeOrdinal_881(0U, scratch2.data(), 0U, scratch3.data(), &outObj), "Ordinal_881[SHEnumClassesOfCategories_2]");

    std::array<std::uint16_t, 32U> urlIn{ u'h', u't', u't', u'p', u's', u':', u'/', u'/', u'a', u'.', u'b', 0U };
    std::array<std::uint16_t, 64U> urlOut{};
    std::uint32_t urlOutLen = static_cast<std::uint32_t>(urlOut.size());
    ExpectHrOk(SH32::InvokeOrdinal_883(urlIn.data(), urlOut.data(), &urlOutLen, 0), "Ordinal_883[PrepareURLForDisplayUTF8W_live]");
    urlOutLen = 0U;
    ExpectHrErr(SH32::InvokeOrdinal_883(urlIn.data(), urlOut.data(), &urlOutLen, 0), "Ordinal_883[PrepareURLForDisplayUTF8W_zero]");

    // Ordinal_891 (RefreshBrowserLayout), Ordinal_893 (SetWindowRelaunchProperties), Ordinal_894 (MakeDestinationItem),
    // Ordinal_907 (GetIconResourceInfoGivenILIndex), Ordinal_910 (CreateDateGroupDescription),
    // Ordinal_912 (CreateTryHarderItemInternet), Ordinal_916 (GetSettingsEnvironmentInstance),
    // Ordinal_922 (SHQueryShellFolderValue), Ordinal_939 (SHCreateIconImageList)
    ExpectHrErr(SH32::InvokeOrdinal_891(nullptr), "Ordinal_891[RefreshBrowserLayout_null]");
    ExpectHrErr(SH32::InvokeOrdinal_893(nullptr, L"", L"", L"", L"", 0), "Ordinal_893[SetWindowRelaunchProperties_null1]");
    ExpectHrErr(SH32::InvokeOrdinal_893(nullptr, nullptr, nullptr, nullptr, nullptr, 0), "Ordinal_893[SetWindowRelaunchProperties_null2]");
    ExpectHrErr(SH32::InvokeOrdinal_894(nullptr, nullptr, nullptr, 0, nullptr, 0U, nullptr), "Ordinal_894[MakeDestinationItem_null]");

    std::array<std::uint16_t, MAX_PATH> iconResBuf{};
    std::int32_t iconResIdx = 0;
    std::uint64_t iconResExtra = 0ULL;
    std::optional<decltype(SH32::InvokeOrdinal_907(-1, iconResBuf.size(), iconResBuf.data(), &iconResIdx, &iconResExtra))> rOrd907;
    EXPECT_TRUE(RunOrdSeh([&] {
        rOrd907.emplace(SH32::InvokeOrdinal_907(-1, iconResBuf.size(), iconResBuf.data(), &iconResIdx, &iconResExtra));
    }));
    if (rOrd907.has_value())
    {
        ExpectHrErr(*rOrd907, "Ordinal_907[GetIconResourceInfoGivenILIndex_neg1]");
    }

    FILETIME ftStart{ 1000U, 0U };
    FILETIME ftEnd{ 2000U, 0U };
    ExpectHrErr(SH32::InvokeOrdinal_910(0U, &ftStart, &ftEnd, &kOrdBogusIid, &outObj), "Ordinal_910[CreateDateGroupDescription_bogus]");
    std::uint64_t tryHarderOut = 0ULL;
    ExpectHrErr(SH32::InvokeOrdinal_912(0U, wordBuf.data(), wideBuf.data(), scratch1.data(), &tryHarderOut), "Ordinal_912[CreateTryHarderItemInternet_bad]");

    std::uint64_t settingsEnvOut = 0ULL;
    const bool hasSettingsDll = (::GetFileAttributesW(L"C:\\Windows\\System32\\SettingsEnvironment.Desktop.dll") != INVALID_FILE_ATTRIBUTES);
    if (hasSettingsDll)
    {
        ExpectHrOk(SH32::InvokeOrdinal_916(&settingsEnvOut), "Ordinal_916[GetSettingsEnvironmentInstance_present]");
        if (settingsEnvOut != 0ULL)
        {
            static_cast<IUnknown*>(std::bit_cast<void*>(static_cast<std::uintptr_t>(settingsEnvOut)))->Release();
        }
    }
    else
    {
        ExpectHrErr(SH32::InvokeOrdinal_916(&settingsEnvOut), "Ordinal_916[GetSettingsEnvironmentInstance_absent]");
    }

    ExpectValEq(SH32::InvokeOrdinal_922(scratch1.data(), 1), 0ULL, "Ordinal_922[SHQueryShellFolderValue_1]");
    ExpectValEq(SH32::InvokeOrdinal_922(scratch1.data(), 0), 1ULL, "Ordinal_922[SHQueryShellFolderValue_0]");
    ExpectHrErr(SH32::InvokeOrdinal_939(0, &kOrdBogusIid, &outObj), "Ordinal_939[SHCreateIconImageList_bogus]");
#else
    // X64-only Shell32 condition/assoc ordinals have shifted/incompatible Win32 ordinal numbers; verify module load.
    EXPECT_NE(::GetModuleHandleW(L"shell32.dll"), nullptr);
#endif
}
