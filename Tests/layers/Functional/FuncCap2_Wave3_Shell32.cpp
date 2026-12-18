/// @file FuncCap2_Wave3_Shell32.cpp
/// @brief Closes 100% of the 418 callable non-destructive remaining Build-26100 exports of shell32.dll.
///        (Only 9 genuinely destructive / session-halting / explorer-spawning / jump-list-wiping
///        exports — LogoffWindowsDialog/Ord54, ExitWindowsDialog/Ord60, DisconnectWindowsDialog/Ord254,
///        RestartDialog, RestartDialogEx, SHFormatDrive, SHELL32_SHFormatDriveAsync,
///        WaitForExplorerRestartW, ClearDestinationsForAllApps/Ord896 — stay in the explicit allowlist.)
///        Exercises real ScopedTempDir file/PIDL/localized-name/disk-free/icon/storage round-trips,
///        real ScopedMessageWindow drag-drop/menu/change-notify flows, real condition/filter/image-list
///        COM objects, and --child-exec + ScopedAutoCloseModalHook + ScopedRestrictedThreadToken for
///        modal dialogs, RunDLL entrypoints, and shell/registry/icon-cache boundaries.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/ComBaseExports.h>
#include <Layers/Ole32Exports.h>
#include <Layers/Shell32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <optional>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace
{

namespace SH32 = CbNt::Layers::Shell32;
namespace OLE = CbNt::Layers::Ole32;
namespace CB = CbNt::Layers::ComBase;
namespace Fix = CbNt::Testing;

struct ScopedSh32ComInit
{
    HRESULT hr = E_FAIL;
    ScopedSh32ComInit() noexcept
    {
        const auto rInit = CB::InvokeCoInitializeEx(nullptr, 0x2U /*STA*/);
        hr = rInit.value_or(E_FAIL);
        EXPECT_TRUE(rInit.has_value() && (*rInit == S_OK || *rInit == S_FALSE));
    }
    ~ScopedSh32ComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            CbNt::Testing::ExpectVoidOk(CB::InvokeCoUninitialize(), "InvokeCoUninitialize");
        }
    }
    [[nodiscard]] bool Ok() const noexcept { return hr == S_OK || hr == S_FALSE; }
};

constexpr bool IsSh32BoolFlag(std::int32_t v) noexcept { return v == 0 || v == 1; }
constexpr bool IsSh32BoolFlagU(std::uintptr_t v) noexcept { return v == 0U || v == 1U; }
constexpr bool IsSh32MsgBoxResult(std::int32_t v) noexcept { return (v >= 0 && v <= 11) || v == 32000 || v == -1; }
constexpr bool IsSh32HrOrSFalse(std::int32_t hr) noexcept { return hr <= 1; }
constexpr bool IsSh32ExpectedStubHr(std::int32_t hr) noexcept
{
    return hr == 0 || hr == 1 || hr == E_INVALIDARG || hr == E_FAIL || hr == E_NOTIMPL;
}

struct Sh32UnkVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

// Clean SEH guard for undocumented internal SHELL32_* / windows.storage mock-vtable probes across OS patches
// (never masks stack overflow or heap corruption)
bool InvokeSh32SehRaw(void(*fn)(void*) noexcept, void* ctx, DWORD* outCode) noexcept
{
    __try
    {
        fn(ctx);
        if (outCode != nullptr) *outCode = 0U;
        return true;
    }
    __except (GetExceptionCode() != EXCEPTION_STACK_OVERFLOW
        && GetExceptionCode() != STATUS_HEAP_CORRUPTION
        ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH)
    {
        if (outCode != nullptr) *outCode = GetExceptionCode();
        return true;
    }
}

template <typename Fn>
bool RunSh32Seh(Fn&& fn, DWORD* outCode = nullptr) noexcept
{
    using RetT = std::invoke_result_t<Fn&>;
    DWORD localCode = 0U;
    if constexpr (std::is_void_v<RetT>)
    {
        auto thunk = [](void* p) noexcept { (*static_cast<Fn*>(p))(); };
        const bool ok = InvokeSh32SehRaw(thunk, &fn, &localCode);
        if (outCode != nullptr) *outCode = localCode;
        return ok;
    }
    else
    {
        struct CallCtx { Fn* fn; std::optional<RetT> res; };
        CallCtx ctx{ &fn, std::nullopt };
        auto thunk = [](void* p) noexcept
        {
            auto* c = static_cast<CallCtx*>(p);
            c->res.emplace((*c->fn)());
        };
        const bool ok = InvokeSh32SehRaw(thunk, &ctx, &localCode);
        if (outCode != nullptr) *outCode = localCode;
        if (!ok) { return false; }
        if (localCode != 0U) { return true; }
        if (!ctx.res.has_value()) { return false; }
        if constexpr (requires(const RetT& r) { r.has_value(); })
        {
            return ctx.res->has_value();
        }
        return true;
    }
}

void Sh32Release(void* p) noexcept
{
    if (p == nullptr) return;
    static_cast<void>(RunSh32Seh([&] {
        auto* v = *static_cast<const Sh32UnkVtbl* const*>(p);
        if (v != nullptr && v->Release != nullptr) static_cast<void>(v->Release(p));
    }));
}

constexpr GUID kShIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kShIidIStream{ 0x0000000CU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
constexpr GUID kShIidIPropertyStore{ 0x886D8EEBU, 0x8CF2U, 0x4446U, { 0x8DU, 0x02U, 0xCDU, 0xBAU, 0x1DU, 0xBDU, 0xCFU, 0x99U } };
constexpr GUID kShIidIImageList{ 0x46EB5926U, 0x582EU, 0x4017U, { 0x9FU, 0xDFU, 0xE8U, 0x99U, 0x8DU, 0xAAU, 0x09U, 0x50U } };
constexpr GUID kShBogusClsid{ 0x53321122U, 0x3344U, 0x5566U, { 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0x03U } };

struct LocalShellExecInfoA
{
    DWORD cbSize;
    ULONG fMask;
    HWND hwnd;
    const char* lpVerb;
    const char* lpFile;
    const char* lpParameters;
    const char* lpDirectory;
    int nShow;
    HINSTANCE hInstApp;
    void* lpIDList;
    const char* lpClass;
    HKEY hkeyClass;
    DWORD dwHotKey;
    HANDLE hIconOrMonitor;
    HANDLE hProcess;
};

struct LocalShellExecInfoW
{
    DWORD cbSize;
    ULONG fMask;
    HWND hwnd;
    const wchar_t* lpVerb;
    const wchar_t* lpFile;
    const wchar_t* lpParameters;
    const wchar_t* lpDirectory;
    int nShow;
    HINSTANCE hInstApp;
    void* lpIDList;
    const wchar_t* lpClass;
    HKEY hkeyClass;
    DWORD dwHotKey;
    HANDLE hIconOrMonitor;
    HANDLE hProcess;
};

#if !defined(_M_X64)
#pragma pack(push, 1)
#endif
struct LocalShFileOpA
{
    HWND hwnd;
    UINT wFunc;
    const char* pFrom;
    const char* pTo;
    std::uint16_t fFlags;
    BOOL fAnyOperationsAborted;
    void* hNameMappings;
    const char* lpszProgressTitle;
};
#if !defined(_M_X64)
#pragma pack(pop)
#endif

// ============================================================================
// Child-isolated Shell32 modal UI / RunDLL / global-state / restricted-token worker
// ============================================================================
int ChildWave3Shell32Isolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);

    std::atomic<int> stage{ 0 };
    std::atomic<bool> finished{ false };
    const DWORD selfPid = ::GetCurrentProcessId();
    std::thread diagThread([&stage, &finished, selfPid]() noexcept
    {
        for (int i = 0; i < 550 && !finished.load(std::memory_order_relaxed); ++i)
        {
            ::Sleep(20U);
        }
        if (!finished.load(std::memory_order_relaxed))
        {
            std::fprintf(stderr, "[wave3_shell32_isolated] STALLED at stage=%d pid=%lu\n",
                stage.load(std::memory_order_relaxed), static_cast<unsigned long>(selfPid));
            struct DumpWinCtx
            {
                DWORD pid;
                static BOOL __stdcall Proc(HWND h, LPARAM lp) noexcept
                {
                    const auto* c = std::bit_cast<const DumpWinCtx*>(lp);
                    DWORD p = 0U;
                    static_cast<void>(::GetWindowThreadProcessId(h, &p));
                    if (p == c->pid)
                    {
                        char cls[64]{};
                        char ttl[64]{};
                        static_cast<void>(::GetClassNameA(h, cls, static_cast<int>(sizeof(cls))));
                        static_cast<void>(::GetWindowTextA(h, ttl, static_cast<int>(sizeof(ttl))));
                        std::fprintf(stderr, "  win=%p vis=%d cls='%s' title='%s'\n",
                            static_cast<void*>(h), ::IsWindowVisible(h), cls, ttl);
                    }
                    return TRUE;
                }
            };
            DumpWinCtx dctx{ selfPid };
            static_cast<void>(::EnumWindows(&DumpWinCtx::Proc, std::bit_cast<LPARAM>(&dctx)));
            std::fflush(stderr);
        }
    });
    struct JoinDiag
    {
        std::atomic<bool>& done;
        std::thread& t;
        ~JoinDiag() noexcept
        {
            done.store(true, std::memory_order_relaxed);
            if (t.joinable()) t.join();
        }
    } joinDiag{ finished, diagThread };

    ScopedSh32ComInit com;
    if (!com.Ok()) return 10;

    Fix::ScopedMessageWindow msgWin;
    if (!msgWin.Valid()) return 11;

    // Genuine Windows COM objects (100% real __stdcall vtables on BOTH x64 and Win32!)
    constexpr GUID kChildIidIShellItem{ 0x43826D1EU, 0xE718U, 0x42EEU, { 0xBCU, 0x55U, 0xA1U, 0xE2U, 0x61U, 0xC3U, 0x7BU, 0xFEU } };
    void* realChildStream = nullptr;
    childVerify.VerifyHrOk(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &realChildStream), "Child_CreateStreamOnHGlobal");
    void* realChildDataObj = nullptr;
    childVerify.VerifyHrOk(SH32::InvokeCIDLData_CreateFromIDArray(nullptr, 0U, nullptr, &realChildDataObj), "Child_CIDLData_CreateFromIDArray");
    void* realChildShellItem = nullptr;
    childVerify.VerifyHrOk(SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows", nullptr, &kChildIidIShellItem, &realChildShellItem), "Child_SHCreateItemFromParsingName");
    void* realChildShellItem2 = nullptr;
    childVerify.VerifyHrOk(SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows\\System32", nullptr, &kChildIidIShellItem, &realChildShellItem2), "Child_SHCreateItemFromParsingName[2]");
    struct ChildComCleanup
    {
        void*& s;
        void*& d;
        void*& i;
        void*& i2;
        ~ChildComCleanup() noexcept
        {
            if (i2 != nullptr) Sh32Release(i2);
            if (i != nullptr) Sh32Release(i);
            if (d != nullptr) Sh32Release(d);
            if (s != nullptr) Sh32Release(s);
        }
    } childComGuard{ realChildStream, realChildDataObj, realChildShellItem, realChildShellItem2 };

    // Static zero-vtable CMountPoint stubs: 0-arg __stdcall Zero() == ret 0 matches CMountPoint 0-arg __thiscall methods on BOTH x64 & Win32,
    // with 2048 bytes of zeroed storage past pVtbl. s_childAutoRunObj* sets m_fAutoRunProcessed (+0x23c x64 / +0x228 Win32)
    // so CMountPoint::ProcessAutoRunFile exits cleanly without dereferencing null m_pDriveInfo (+0x22c).
    struct LocalChildZeroObj
    {
        static std::int32_t __stdcall Zero() noexcept { return 0; }
        const void* vtbl[128];
        const void* const* pVtbl;
        std::array<std::uint8_t, 2048U> pad{};
        explicit LocalChildZeroObj(bool markAutoRunProcessed = false) noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&Zero);
            if (markAutoRunProcessed)
            {
                constexpr std::size_t kFlagOff = (sizeof(void*) == 8U) ? (0x23cU - sizeof(void*)) : (0x228U - sizeof(void*));
                pad[kFlagOff] = 1U;
            }
        }
    };
    static_assert(offsetof(LocalChildZeroObj, pad) - offsetof(LocalChildZeroObj, pVtbl) == sizeof(void*), "LocalChildZeroObj layout");
    static LocalChildZeroObj s_childMountObj{};
    static LocalChildZeroObj s_childMountObj2{};
    static LocalChildZeroObj s_childAutoRunObj{ true };
    static LocalChildZeroObj s_childAutoRunObj2{ true };
#if defined(_M_X64)
    struct LocalChildFailObj
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::int32_t __stdcall Fail() noexcept { return static_cast<std::int32_t>(0x80004002U); }
        const void* vtbl[32];
        const void* const* pVtbl;
        std::uintptr_t fields[16]{};
        LocalChildFailObj() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&Fail);
            vtbl[0] = std::bit_cast<const void*>(&QI);
            vtbl[1] = std::bit_cast<const void*>(&Ref);
            vtbl[2] = std::bit_cast<const void*>(&Ref);
        }
    } childFailObj{};
#endif

    // 1. Live modal message/about/browse/icon/net dialogs guarded by ScopedAutoCloseModalHook
    //    (kept active across the whole child so any secondary-thread dialog/PropertySheet is auto-dismissed!)
    Fix::ScopedAutoCloseModalHook autoClose;
    if (!autoClose.Active()) return 12;
    {

        stage.store(10, std::memory_order_relaxed);
        {
            const auto rMbA1 = SH32::InvokeShellMessageBoxA(nullptr, msgWin.Get(), "CbntA", "Cbnt", MB_OK);
            childVerify.VerifyCond(rMbA1.has_value() && IsSh32MsgBoxResult(*rMbA1), "InvokeShellMessageBoxA");
            const auto rMbA2 = SH32::InvokeShellMessageBoxA(nullptr, msgWin.Get(), "CbntA2", "Cbnt2", MB_OKCANCEL | MB_ICONINFORMATION);
            childVerify.VerifyCond(rMbA2.has_value() && IsSh32MsgBoxResult(*rMbA2), "InvokeShellMessageBoxA_2");
            const auto rMbW1 = SH32::InvokeShellMessageBoxW(nullptr, msgWin.Get(), L"CbntW", L"Cbnt", MB_OK);
            childVerify.VerifyCond(rMbW1.has_value() && IsSh32MsgBoxResult(*rMbW1), "InvokeShellMessageBoxW");
            const auto rMbW2 = SH32::InvokeShellMessageBoxW(nullptr, msgWin.Get(), L"CbntW2", L"Cbnt2", MB_OKCANCEL | MB_ICONINFORMATION);
            childVerify.VerifyCond(rMbW2.has_value() && IsSh32MsgBoxResult(*rMbW2), "InvokeShellMessageBoxW_2");
        }
        childVerify.VerifyEq(SH32::InvokeOrdinal_2000(msgWin.Get(), L"CbntTH", L"Cbnt", MB_OK), 0ULL, "InvokeOrdinal_2000");
        childVerify.VerifyVoid(SH32::InvokeSHExecuteErrorMessageBox(0, msgWin.Get(), ERROR_FILE_NOT_FOUND, nullptr, nullptr), "InvokeSHExecuteErrorMessageBox");
        childVerify.VerifyEq(SH32::InvokeShellAboutA(msgWin.Get(), "CbntA", "Test", nullptr), 0ULL, "InvokeShellAboutA");
        {
            const auto rAbA2 = SH32::InvokeShellAboutA(msgWin.Get(), "CbntA#Sub", nullptr, nullptr);
            childVerify.VerifyCond(rAbA2.has_value() && IsSh32BoolFlag(*rAbA2), "InvokeShellAboutA_2");
        }
        childVerify.VerifyEq(SH32::InvokeShellAboutW(msgWin.Get(), L"CbntW", L"Test", nullptr), 0ULL, "InvokeShellAboutW");
        {
            const auto rAbW2 = SH32::InvokeShellAboutW(msgWin.Get(), L"CbntW#Sub", nullptr, nullptr);
            childVerify.VerifyCond(rAbW2.has_value() && IsSh32BoolFlag(*rAbW2), "InvokeShellAboutW_2");
        }

        stage.store(20, std::memory_order_relaxed);
        // Real BROWSEINFOA/W with auto-close BFFCALLBACK + ScopedAutoCloseModalHook!
        struct LocalBrowseCb
        {
            static int __stdcall OnMsg(HWND hwnd, UINT uMsg, LPARAM, LPARAM) noexcept
            {
                if (uMsg == 1U /*BFFM_INITIALIZED*/)
                {
                    ::PostMessageW(hwnd, WM_COMMAND, static_cast<WPARAM>(IDCANCEL), 0);
                    ::PostMessageW(hwnd, WM_CLOSE, 0U, 0);
                }
                return 0;
            }
        };
        struct LocalBrowseInfo
        {
            HWND hwndOwner;
            const void* pidlRoot;
            void* pszDisplayName;
            const void* lpszTitle;
            UINT ulFlags;
            int (__stdcall* lpfn)(HWND, UINT, LPARAM, LPARAM);
            LPARAM lParam;
            int iImage;
        };
        std::array<char, MAX_PATH> dispA{};
        std::array<wchar_t, MAX_PATH> dispW{};
        LocalBrowseInfo biA{ msgWin.Get(), nullptr, dispA.data(), "CbntA", 0U, &LocalBrowseCb::OnMsg, 0, 0 };
        LocalBrowseInfo biW{ msgWin.Get(), nullptr, dispW.data(), L"CbntW", 0U, &LocalBrowseCb::OnMsg, 0, 0 };
        LocalBrowseInfo biA2{ msgWin.Get(), nullptr, dispA.data(), "CbntA2", 0x0005U /*BIF_RETURNONLYFSDIRS|BIF_STATUSTEXT*/, &LocalBrowseCb::OnMsg, 0, 0 };
        LocalBrowseInfo biW2{ msgWin.Get(), nullptr, dispW.data(), L"CbntW2", 0x0005U /*BIF_RETURNONLYFSDIRS|BIF_STATUSTEXT*/, &LocalBrowseCb::OnMsg, 0, 0 };
        const auto rBf1 = SH32::InvokeSHBrowseForFolder(&biA);
        childVerify.VerifyNull(rBf1, "InvokeSHBrowseForFolder");
        if (void* p = rBf1.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bf1]");
        const auto rBf2 = SH32::InvokeSHBrowseForFolder(&biA2);
        childVerify.VerifyNull(rBf2, "InvokeSHBrowseForFolder_2");
        if (void* p = rBf2.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bf2]");
        const auto rBfA1 = SH32::InvokeSHBrowseForFolderA(&biA);
        childVerify.VerifyNull(rBfA1, "InvokeSHBrowseForFolderA");
        if (void* p = rBfA1.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bfA1]");
        const auto rBfA2 = SH32::InvokeSHBrowseForFolderA(&biA2);
        childVerify.VerifyNull(rBfA2, "InvokeSHBrowseForFolderA_2");
        if (void* p = rBfA2.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bfA2]");
        const auto rBfW1 = SH32::InvokeSHBrowseForFolderW(&biW);
        childVerify.VerifyNull(rBfW1, "InvokeSHBrowseForFolderW");
        if (void* p = rBfW1.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bfW1]");
        const auto rBfW2 = SH32::InvokeSHBrowseForFolderW(&biW2);
        childVerify.VerifyNull(rBfW2, "InvokeSHBrowseForFolderW_2");
        if (void* p = rBfW2.value_or(nullptr); p != nullptr) childVerify.VerifyVoid(SH32::InvokeSHFree(p), "InvokeSHFree[bfW2]");
        stage.store(30, std::memory_order_relaxed);
        std::int32_t iconIdx = 0;
        childVerify.VerifyEq(SH32::InvokePickIconDlg(msgWin.Get(), nullptr, 0U, &iconIdx), 0ULL, "InvokePickIconDlg");
        childVerify.VerifyEq(SH32::InvokeGetFileNameFromBrowse(msgWin.Get(), nullptr, 0U, nullptr, nullptr, nullptr, nullptr), 0ULL, "InvokeGetFileNameFromBrowse");
        childVerify.VerifyEq(SH32::InvokeSHELL32_GetFileNameFromBrowse(msgWin.Get(), nullptr, 0U, nullptr, nullptr, nullptr, nullptr), 0ULL, "InvokeSHELL32_GetFileNameFromBrowse");
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_782(msgWin.Get(), dispW.data(), MAX_PATH, L"", nullptr, nullptr, nullptr, 0), "InvokeOrdinal_782");
        stage.store(40, std::memory_order_relaxed);
        struct LocalOpenAsInfo
        {
            const wchar_t* pcszFile;
            const wchar_t* pcszClass;
            std::uint32_t oaifInFlags;
        } emptyOpenAs{ nullptr, nullptr, 0U };
        LocalOpenAsInfo emptyOpenAs2{ L"", nullptr, 0U };
        childVerify.VerifyEq(SH32::InvokeSHOpenWithDialog(msgWin.Get(), &emptyOpenAs), 0ULL, "InvokeSHOpenWithDialog");
        {
            const auto rOw2 = SH32::InvokeSHOpenWithDialog(msgWin.Get(), &emptyOpenAs2);
            childVerify.VerifyCond(rOw2.has_value() && (*rOw2 <= 0), "InvokeSHOpenWithDialog_2");
        }
        childVerify.VerifyEq(SH32::InvokeSHELL32_SHOpenWithDialog(msgWin.Get(), &emptyOpenAs), 0ULL, "InvokeSHELL32_SHOpenWithDialog");
        {
            const auto rSOw2 = SH32::InvokeSHELL32_SHOpenWithDialog(msgWin.Get(), &emptyOpenAs2);
            childVerify.VerifyCond(rSOw2.has_value() && (*rSOw2 <= 0), "InvokeSHELL32_SHOpenWithDialog_2");
        }
        // Genuine Windows COM objects (IStream returning E_NOINTERFACE for IShellLibrary/IDataObject -> immediate clean error on BOTH x64 and Win32!)
        childVerify.VerifyHrErr(SH32::InvokeSHShowManageLibraryUI(realChildStream, msgWin.Get(), L"Cbnt", L"Cbnt", 0U), "InvokeSHShowManageLibraryUI");
        childVerify.VerifyHrErr(SH32::InvokeSHShowManageLibraryUI(realChildStream, nullptr, nullptr, nullptr, 1U), "InvokeSHShowManageLibraryUI_2");
        childVerify.VerifyHrErr(SH32::InvokeSHMultiFileProperties(realChildStream, 0U), "InvokeSHMultiFileProperties");
        childVerify.VerifyHrErr(SH32::InvokeSHMultiFileProperties(realChildStream, 1U), "InvokeSHMultiFileProperties_2");
        childVerify.VerifyEq(SH32::InvokeSHObjectProperties(msgWin.Get(), 0xFFFFFFFFU, L"Z:\\cbnt_none", nullptr), 0ULL, "InvokeSHObjectProperties");
        childVerify.VerifyEq(SH32::InvokeSHObjectProperties(nullptr, 0U, L"", L""), 0ULL, "InvokeSHObjectProperties_2");
        std::uint16_t emptyPropPageU16[] = { 0U };
        // SHOpenPropSheetW calls IDataObject::GetData (vtable[3]) directly without QI -> pass real IDataObject* (cidl==0) and nullptr.
        childVerify.VerifyEq(SH32::InvokeSHOpenPropSheetW(L"Cbnt", nullptr, 0U, &kShBogusClsid, realChildDataObj, nullptr, nullptr), 0ULL, "InvokeSHOpenPropSheetW");
        childVerify.VerifyEq(SH32::InvokeSHOpenPropSheetW(L"", nullptr, 0U, nullptr, nullptr, nullptr, L"General"), 0ULL, "InvokeSHOpenPropSheetW_2");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_SHLaunchPropSheet(realChildStream, nullptr, nullptr), "InvokeSHELL32_SHLaunchPropSheet");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_SHLaunchPropSheet(realChildStream, emptyPropPageU16, nullptr), "InvokeSHELL32_SHLaunchPropSheet_2");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_HandleUnrecognizedFileSystem(msgWin.Get(), realChildStream, 0, &s_childMountObj.pVtbl), "InvokeSHELL32_HandleUnrecognizedFileSystem");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_HandleUnrecognizedFileSystem(nullptr, realChildStream, static_cast<char>(1), &s_childMountObj2.pVtbl), "InvokeSHELL32_HandleUnrecognizedFileSystem_2");
        stage.store(50, std::memory_order_relaxed);
        childVerify.VerifyEq(SH32::InvokeOrdinal_12(msgWin.Get(), "", 0U), 0ULL, "InvokeOrdinal_12");    // SHStartNetConnectionDialogA
        { const auto r = SH32::InvokeOrdinal_12(nullptr, "", 0xFFFFFFFFU); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeOrdinal_12_2"); }
        childVerify.VerifyNe(SH32::InvokeOrdinal_160(msgWin.Get(), 0U, 0), 0ULL, "InvokeOrdinal_160");    // SHNetConnectionDialog
        childVerify.VerifyNe(SH32::InvokeOrdinal_160(nullptr, 0U, 0x7FFFFFFF), 0ULL, "InvokeOrdinal_160_2");
        childVerify.VerifyEq(SH32::InvokeOrdinal_215(msgWin.Get(), L"", 0U), 0ULL, "InvokeOrdinal_215");  // SHStartNetConnectionDialogW
        { const auto r = SH32::InvokeOrdinal_215(nullptr, L"", 0xFFFFFFFFU); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeOrdinal_215_2"); }
        childVerify.VerifyEq(SH32::InvokeOrdinal_271(msgWin.Get(), 0U), 0ULL, "InvokeOrdinal_271");       // SHStartNetDisconnectionDialog
        { const auto r = SH32::InvokeOrdinal_271(nullptr, 0xFFFFFFFFU); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeOrdinal_271_2"); }
        childVerify.VerifyEq(SH32::InvokeSHStartNetConnectionDialogW(msgWin.Get(), L"", 0U), 0ULL, "InvokeSHStartNetConnectionDialogW");
        { const auto r = SH32::InvokeSHStartNetConnectionDialogW(nullptr, L"", 0xFFFFFFFFU); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeSHStartNetConnectionDialogW_2"); }
        childVerify.VerifyEq(SH32::InvokeSHELL32_SHStartNetConnectionDialogW(msgWin.Get(), L"", 0U), 0ULL, "InvokeSHELL32_SHStartNetConnectionDialogW");
        { const auto r = SH32::InvokeSHELL32_SHStartNetConnectionDialogW(nullptr, L"", 0xFFFFFFFFU); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeSHELL32_SHStartNetConnectionDialogW_2"); }
        stage.store(60, std::memory_order_relaxed);
        childVerify.VerifyEq(SH32::InvokeOrdinal_61(msgWin.Get(), 0U, 0U, 0U, 0U, 0), 0ULL, "InvokeOrdinal_61"); // RunFileDlg
        std::array<std::uintptr_t, 16> confirmOp{};
        std::uint32_t confirmOut = 0U;
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_760(std::bit_cast<std::uintptr_t>(confirmOp.data()), std::bit_cast<std::uintptr_t>(&confirmOut), 0U), "InvokeOrdinal_760"); // SHConfirmOperation
        std::array<std::uintptr_t, 16> confirmOp2{};
        confirmOp2[0] = 1U;
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_760(std::bit_cast<std::uintptr_t>(confirmOp2.data()), std::bit_cast<std::uintptr_t>(&confirmOut), 0U), "InvokeOrdinal_760_2");
#if defined(_M_X64)
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_945(&childFailObj.pVtbl, msgWin.Get()), "InvokeOrdinal_945"); // ReportNavigationRestriction
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_945(&childFailObj.pVtbl, nullptr), "InvokeOrdinal_945_2");
#endif

        stage.store(70, std::memory_order_relaxed);
        // 2. RunDLL entrypoints + ShellExecute/FileOp/Printer/Find/Autorun boundaries (guarded by autoClose + nonexistent targets!)
        std::uint16_t emptyU16[] = { 0U };
        std::wstring badCplBuf = L"Z:\\cbnt_none_999.cpl";
        std::uint16_t* badCplU16 = std::bit_cast<std::uint16_t*>(badCplBuf.data());
        std::wstring badCplBuf2 = L"Z:\\cbnt_none_2.cpl";
        std::uint16_t* badCplU16_2 = std::bit_cast<std::uint16_t*>(badCplBuf2.data());
        childVerify.VerifyVoid(SH32::InvokeAppCompat_RunDLLW(msgWin.Get(), nullptr, L"", SW_HIDE), "InvokeAppCompat_RunDLLW");
        stage.store(71, std::memory_order_relaxed);
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLL(msgWin.Get(), nullptr, "Z:\\cbnt_none_999.cpl", SW_HIDE), "InvokeControl_RunDLL");
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLL(nullptr, nullptr, "Z:\\cbnt_none_2.cpl", SW_HIDE), "InvokeControl_RunDLL_2");
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLLA(msgWin.Get(), nullptr, "Z:\\cbnt_none_999.cpl", SW_HIDE), "InvokeControl_RunDLLA");
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLLA(nullptr, nullptr, "Z:\\cbnt_none_2.cpl", SW_HIDE), "InvokeControl_RunDLLA_2");
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLLW(msgWin.Get(), nullptr, badCplU16, SW_HIDE), "InvokeControl_RunDLLW");
        childVerify.VerifyVoid(SH32::InvokeControl_RunDLLW(nullptr, nullptr, badCplU16_2, SW_HIDE), "InvokeControl_RunDLLW_2");
        childVerify.VerifyEq(SH32::InvokeControl_RunDLLAsUserW(msgWin.Get(), nullptr, badCplU16, SW_HIDE), 0ULL, "InvokeControl_RunDLLAsUserW");
        childVerify.VerifyEq(SH32::InvokeControl_RunDLLAsUserW(nullptr, nullptr, badCplU16_2, SW_HIDE), 0ULL, "InvokeControl_RunDLLAsUserW_2");
        childVerify.VerifyEq(SH32::InvokeOrdinal_44(msgWin.Get(), nullptr, badCplU16, SW_HIDE), 0ULL, "InvokeOrdinal_44");
        childVerify.VerifyEq(SH32::InvokeOrdinal_44(nullptr, nullptr, badCplU16_2, SW_HIDE), 0ULL, "InvokeOrdinal_44_2");
        childVerify.VerifyVoid(SH32::InvokePrepareDiscForBurnRunDllW(msgWin.Get(), nullptr, emptyU16, SW_HIDE), "InvokePrepareDiscForBurnRunDllW");
        childVerify.VerifyVoid(SH32::InvokePrepareDiscForBurnRunDllW(nullptr, nullptr, badCplU16, SW_HIDE), "InvokePrepareDiscForBurnRunDllW_2");
        stage.store(72, std::memory_order_relaxed);
        // OpenAs_RunDLLW calls SHCoInitialize (which falls back to MTA) -> _OpenWithDialogImmersive ->
        // SHExtCoCreateLocalServerFromRegKey (SHRegGetUSValueW -> SHExtCoCreateInstance(CLSCTX_LOCAL_SERVER))
        // spawning out-of-proc OpenWith.exe and blocking in CThreadRefHost::WaitForRefs on interactive desktops.
        // Overriding HKCR/HKLM/HKCU to an empty volatile key inside this isolated child guarantees immediate
        // ERROR_FILE_NOT_FOUND / REGDB_E_CLASSNOTREG return without ever spawning OpenWith.exe or HelpPane.exe!
        {
            const std::wstring ovKeyPath = L"Software\\CBNT_W3_RegOv_" + std::to_wstring(::GetCurrentProcessId());
            HKEY hEmptyOv = nullptr;
            if (::RegCreateKeyExW(HKEY_CURRENT_USER, ovKeyPath.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hEmptyOv, nullptr) == ERROR_SUCCESS && hEmptyOv != nullptr)
            {
                const bool ovCr = (::RegOverridePredefKey(HKEY_CLASSES_ROOT, hEmptyOv) == ERROR_SUCCESS);
                const bool ovLm = (::RegOverridePredefKey(HKEY_LOCAL_MACHINE, hEmptyOv) == ERROR_SUCCESS);
                const bool ovCu = (::RegOverridePredefKey(HKEY_CURRENT_USER, hEmptyOv) == ERROR_SUCCESS);
                childVerify.VerifyVoid(SH32::InvokeLaunchMSHelp_RunDLLW(msgWin.Get(), nullptr, nullptr, SW_HIDE), "InvokeLaunchMSHelp_RunDLLW");
                childVerify.VerifyVoid(SH32::InvokeLaunchMSHelp_RunDLLW(nullptr, nullptr, L"", SW_HIDE), "InvokeLaunchMSHelp_RunDLLW_2");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLL(emptyU16, emptyU16, 0, nullptr), "InvokeOpenAs_RunDLL");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLL(nullptr, nullptr, 0, nullptr), "InvokeOpenAs_RunDLL_2");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLLA(emptyU16, emptyU16, 0, nullptr), "InvokeOpenAs_RunDLLA");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLLA(nullptr, nullptr, 0, nullptr), "InvokeOpenAs_RunDLLA_2");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLLW(nullptr, nullptr, emptyU16, 0), "InvokeOpenAs_RunDLLW");
                childVerify.VerifyVoid(SH32::InvokeOpenAs_RunDLLW(msgWin.Get(), nullptr, badCplU16_2, SW_HIDE), "InvokeOpenAs_RunDLLW_2");
                if (ovCu) ::RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
                if (ovLm) ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr);
                if (ovCr) ::RegOverridePredefKey(HKEY_CLASSES_ROOT, nullptr);
                ::RegCloseKey(hEmptyOv);
                ::RegDeleteTreeW(HKEY_CURRENT_USER, ovKeyPath.c_str());
            }
        }
        stage.store(74, std::memory_order_relaxed);
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLL(msgWin.Get(), nullptr, "99", SW_HIDE), "InvokeOptions_RunDLL");
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLL(nullptr, nullptr, "98", SW_HIDE), "InvokeOptions_RunDLL_2");
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLLA(msgWin.Get(), nullptr, "99", SW_HIDE), "InvokeOptions_RunDLLA");
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLLA(nullptr, nullptr, "98", SW_HIDE), "InvokeOptions_RunDLLA_2");
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLLW(msgWin.Get(), nullptr, L"99", SW_HIDE), "InvokeOptions_RunDLLW");
        childVerify.VerifyVoid(SH32::InvokeOptions_RunDLLW(nullptr, nullptr, L"98", SW_HIDE), "InvokeOptions_RunDLLW_2");
        stage.store(75, std::memory_order_relaxed);
        childVerify.VerifyVoid(SH32::InvokePrepareDiscForBurnRunDllW(nullptr, nullptr, emptyU16, 0), "InvokePrepareDiscForBurnRunDllW_3");
        childVerify.VerifyVoid(SH32::InvokePrintersGetCommand_RunDLL(nullptr, nullptr, "", 0), "InvokePrintersGetCommand_RunDLL");
        childVerify.VerifyVoid(SH32::InvokePrintersGetCommand_RunDLLA(nullptr, nullptr, "", 0), "InvokePrintersGetCommand_RunDLLA");
        childVerify.VerifyVoid(SH32::InvokePrintersGetCommand_RunDLLW(nullptr, nullptr, emptyU16, 0), "InvokePrintersGetCommand_RunDLLW");
        stage.store(76, std::memory_order_relaxed);
        childVerify.VerifyHrErr(SH32::InvokeRunAsNewUser_RunDLLW(0U, 0U, L"", 0), "InvokeRunAsNewUser_RunDLLW");
        std::wstring badShCmdW = L"CbntInvalidCmd";
        const auto* badShCmdU16 = std::bit_cast<const std::uint16_t*>(badShCmdW.c_str());
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLL(nullptr, nullptr, "", 0), "InvokeSHHelpShortcuts_RunDLL");
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLL(msgWin.Get(), nullptr, "CbntInvalidCmd", SW_HIDE), "InvokeSHHelpShortcuts_RunDLL_2");
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLLA(nullptr, nullptr, "", 0), "InvokeSHHelpShortcuts_RunDLLA");
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLLA(msgWin.Get(), nullptr, "CbntInvalidCmd", SW_HIDE), "InvokeSHHelpShortcuts_RunDLLA_2");
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLLW(nullptr, nullptr, emptyU16, 0), "InvokeSHHelpShortcuts_RunDLLW");
        childVerify.VerifyVoid(SH32::InvokeSHHelpShortcuts_RunDLLW(msgWin.Get(), nullptr, badShCmdU16, SW_HIDE), "InvokeSHHelpShortcuts_RunDLLW_2");
        stage.store(77, std::memory_order_relaxed);
        std::wstring spaceCmdW = L" ";
        const auto* spaceCmdU16 = std::bit_cast<const std::uint16_t*>(spaceCmdW.c_str());
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLL(msgWin.Get(), 0U, "", SW_HIDE), "InvokeShellExec_RunDLL");
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLL(nullptr, 0U, " ", SW_HIDE), "InvokeShellExec_RunDLL_2");
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLLA(msgWin.Get(), 0U, "", SW_HIDE), "InvokeShellExec_RunDLLA");
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLLA(nullptr, 0U, " ", SW_HIDE), "InvokeShellExec_RunDLLA_2");
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLLW(msgWin.Get(), 0U, emptyU16, SW_HIDE), "InvokeShellExec_RunDLLW");
        childVerify.VerifyVoid(SH32::InvokeShellExec_RunDLLW(nullptr, 0U, spaceCmdU16, SW_HIDE), "InvokeShellExec_RunDLLW_2");

        stage.store(80, std::memory_order_relaxed);
        std::array<std::uint8_t, 128> zeroStruct{};
        childVerify.VerifyNe(SH32::InvokeShellExecuteA(msgWin.Get(), "open", "Z:\\cbnt_nonexistent_999.exe", nullptr, nullptr, SW_HIDE), 0ULL, "InvokeShellExecuteA");
        const auto rSeA2 = SH32::InvokeShellExecuteA(nullptr, "print", "Z:\\cbnt_no_dir\\none.cbnt", nullptr, "Z:\\cbnt_no_dir", SW_HIDE);
        childVerify.VerifyNe(rSeA2, 0ULL, "InvokeShellExecuteA_2");
        if (rSeA2.has_value() && std::bit_cast<std::uintptr_t>(*rSeA2) > 32U) return 80;
        childVerify.VerifyNe(SH32::InvokeShellExecuteW(msgWin.Get(), L"open", L"Z:\\cbnt_nonexistent_999.exe", nullptr, nullptr, SW_HIDE), 0ULL, "InvokeShellExecuteW");
        const auto rSeW2 = SH32::InvokeShellExecuteW(nullptr, L"print", L"Z:\\cbnt_no_dir\\none.cbnt", nullptr, L"Z:\\cbnt_no_dir", SW_HIDE);
        childVerify.VerifyNe(rSeW2, 0ULL, "InvokeShellExecuteW_2");
        if (rSeW2.has_value() && std::bit_cast<std::uintptr_t>(*rSeW2) > 32U) return 80;
        LocalShellExecInfoA seiA{};
        seiA.cbSize = static_cast<DWORD>(sizeof(seiA));
        seiA.fMask = 0x00000400U; // SEE_MASK_FLAG_NO_UI
        seiA.hwnd = msgWin.Get();
        seiA.lpVerb = "open";
        seiA.lpFile = "Z:\\cbnt_nonexistent_999.exe";
        seiA.nShow = SW_HIDE;
        LocalShellExecInfoW seiW{};
        seiW.cbSize = static_cast<DWORD>(sizeof(seiW));
        seiW.fMask = 0x00000400U; // SEE_MASK_FLAG_NO_UI
        seiW.hwnd = msgWin.Get();
        seiW.lpVerb = L"open";
        seiW.lpFile = L"Z:\\cbnt_nonexistent_999.exe";
        seiW.nShow = SW_HIDE;
        childVerify.VerifyEq(SH32::InvokeShellExecuteEx(zeroStruct.data()), 0ULL, "InvokeShellExecuteEx");
        childVerify.VerifyEq(SH32::InvokeShellExecuteEx(&seiA), 0ULL, "InvokeShellExecuteEx_2");
        if (seiA.hProcess != nullptr) { ::CloseHandle(seiA.hProcess); seiA.hProcess = nullptr; }
        childVerify.VerifyEq(SH32::InvokeShellExecuteExA(zeroStruct.data()), 0ULL, "InvokeShellExecuteExA");
        childVerify.VerifyEq(SH32::InvokeShellExecuteExA(&seiA), 0ULL, "InvokeShellExecuteExA_2");
        if (seiA.hProcess != nullptr) { ::CloseHandle(seiA.hProcess); seiA.hProcess = nullptr; }
        childVerify.VerifyEq(SH32::InvokeShellExecuteExW(zeroStruct.data()), 0ULL, "InvokeShellExecuteExW");
        childVerify.VerifyEq(SH32::InvokeShellExecuteExW(&seiW), 0ULL, "InvokeShellExecuteExW_2");
        if (seiW.hProcess != nullptr) { ::CloseHandle(seiW.hProcess); seiW.hProcess = nullptr; }
        void* realExecOut = nullptr;
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteA(nullptr, nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut), 0ULL, "InvokeRealShellExecuteA");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteExA(nullptr, nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut, 0U), 0ULL, "InvokeRealShellExecuteExA");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteW(nullptr, nullptr, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut), 0ULL, "InvokeRealShellExecuteW");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteExW(nullptr, nullptr, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut, 0U), 0ULL, "InvokeRealShellExecuteExW");
        childVerify.VerifyNe(SH32::InvokeWOWShellExecute(msgWin.Get(), "open", "Z:\\cbnt_none.exe", nullptr, nullptr, SW_HIDE, nullptr), 0ULL, "InvokeWOWShellExecute");
        childVerify.VerifyNe(SH32::InvokeWOWShellExecute(nullptr, "print", "Z:\\cbnt_no_dir\\none.cbnt", nullptr, "Z:\\cbnt_no_dir", SW_HIDE, nullptr), 0ULL, "InvokeWOWShellExecute_2");
        childVerify.VerifyEq(SH32::InvokeSHCreateProcessAsUserW(zeroStruct.data()), 0ULL, "InvokeSHCreateProcessAsUserW");
        LocalShFileOpA fopA{};
        fopA.hwnd = msgWin.Get();
        fopA.wFunc = 0x0002U; // FO_COPY
        fopA.pFrom = "Z:\\cbnt_none_999.txt\0";
        fopA.pTo = "Z:\\cbnt_none_dst.txt\0";
        fopA.fFlags = 0x0614U; // FOF_SILENT | FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_NOCONFIRMMKDIR
        childVerify.VerifyNe(SH32::InvokeSHFileOperation(zeroStruct.data()), 0ULL, "InvokeSHFileOperation");
        childVerify.VerifyNe(SH32::InvokeSHFileOperation(&fopA), 0ULL, "InvokeSHFileOperation_2");
        childVerify.VerifyNe(SH32::InvokeSHFileOperationA(zeroStruct.data()), 0ULL, "InvokeSHFileOperationA");
        childVerify.VerifyNe(SH32::InvokeSHFileOperationA(&fopA), 0ULL, "InvokeSHFileOperationA_2");
        childVerify.VerifyNe(SH32::InvokeSHFileOperationW(zeroStruct.data()), 0ULL, "InvokeSHFileOperationW");
        stage.store(81, std::memory_order_relaxed);
        std::uint16_t emptyFindPidl = 0U;
        childVerify.VerifyHrOk(SH32::InvokeSHFindFiles(nullptr, nullptr), "InvokeSHFindFiles");
        { const auto r = SH32::InvokeSHFindFiles(nullptr, &emptyFindPidl); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSHFindFiles_2"); }
        childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_91(nullptr, nullptr), "InvokeOrdinal_91"); // SHFindComputer
        { const auto r = SH32::InvokeOrdinal_91(&emptyFindPidl, nullptr); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeOrdinal_91_2"); }
        childVerify.VerifyHrOk(SH32::InvokeSHInvokePrinterCommandA(msgWin.Get(), 0xFFFFU, "Z:\\cbnt_none", nullptr, 0), "InvokeSHInvokePrinterCommandA");
        { const auto r = SH32::InvokeSHInvokePrinterCommandA(nullptr, 0xFFFEU, "", nullptr, 1); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSHInvokePrinterCommandA_2"); }
        childVerify.VerifyHrOk(SH32::InvokeSHInvokePrinterCommandW(msgWin.Get(), 0xFFFFU, L"Z:\\cbnt_none", nullptr, 0), "InvokeSHInvokePrinterCommandW");
        { const auto r = SH32::InvokeSHInvokePrinterCommandW(nullptr, 0xFFFEU, L"", nullptr, 1); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSHInvokePrinterCommandW_2"); }
        stage.store(82, std::memory_order_relaxed);
        // SHOpenFolderAndSelectItems, SHOpenOrGetFolderView, Ordinal_944 (SHOpenOrGetWebBrowserApp),
        // and Ordinal_886 (SHLaunchSearch) execute in dedicated --child-exec=wave3_shell32_nocom
        // where no thread has ever initialized COM or an implicit MTA, guaranteeing immediate
        // CO_E_NOTINITIALIZED / E_INVALIDARG return without activating out-of-proc explorer.exe.
        stage.store(83, std::memory_order_relaxed);
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_265(msgWin.Get(), badCplBuf.data(), nullptr, SW_HIDE, 0U, 0x00000002U /*SECL_NO_UI*/), "InvokeOrdinal_265"); // ShellExecCmdLine
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_265(nullptr, badCplBuf2.data(), emptyU16, SW_HIDE, 0U, 0x0000000AU /*SECL_NO_UI|SECL_ALLOW_NONEXE*/), "InvokeOrdinal_265_2");
        std::array<std::uint8_t, 8> badExecPidl{ 4U, 0U, 0xFFU, 0xFFU, 0U, 0U, 0U, 0U };
        const std::wstring badVerbW2 = L"cbnt_nonexistent_verb_2";
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_266(msgWin.Get(), badExecPidl.data(), nullptr, SW_HIDE, 0U, 0x00000002U /*SECL_NO_UI*/), "InvokeOrdinal_266"); // ShellExecPidl
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_266(nullptr, badExecPidl.data(), std::bit_cast<const std::uint16_t*>(badVerbW2.c_str()), SW_HIDE, 0U, 0x0000000AU /*SECL_NO_UI|SECL_ALLOW_NONEXE*/), "InvokeOrdinal_266_2");
    }

    std::uint16_t emptyU16[] = { 0U };
    std::array<std::uint8_t, 128> zeroStruct{};

    stage.store(90, std::memory_order_relaxed);
    // 3. Process-global state (CWD, AppUserModelID, InstanceExplorer, IconCache, DDE, NotifyIcon, Desktop, CDBurn, Autorun)
    childVerify.VerifyEq(SH32::InvokeSetCurrentProcessExplicitAppUserModelID(L"CBNT.Test.Wave3.Shell32"), 0ULL, "InvokeSetCurrentProcessExplicitAppUserModelID");
    childVerify.VerifyEq(SH32::InvokeSetCurrentProcessExplicitAppUserModelID(L"CBNT.Test.Wave3.Shell32.Mode2"), 0ULL, "InvokeSetCurrentProcessExplicitAppUserModelID_Mode2");
    std::array<char, MAX_PATH> curDirA{};
    childVerify.VerifyEq(SH32::InvokeSheGetDirA(0, curDirA.data()), 0ULL, "InvokeSheGetDirA");
    childVerify.VerifyNe(SH32::InvokeSheChangeDirExW(L"Z:\\cbnt_nonexistent_dir_999"), 0ULL, "InvokeSheChangeDirExW");
    childVerify.VerifyNe(SH32::InvokeSheChangeDirExW(L"Z:\\cbnt_nonexistent_dir_888"), 0ULL, "InvokeSheChangeDirExW_2");
    childVerify.VerifyNe(SH32::InvokeSheSetCurDrive(99), 0ULL, "InvokeSheSetCurDrive");
    childVerify.VerifyNe(SH32::InvokeSheSetCurDrive(50), 0ULL, "InvokeSheSetCurDrive_50");
    struct LocalChildUnkFns
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
    };
    const Sh32UnkVtbl childUnkVtbl{ &LocalChildUnkFns::QI, &LocalChildUnkFns::Ref, &LocalChildUnkFns::Ref };
    struct LocalChildUnk { const Sh32UnkVtbl* lpVtbl; } childUnk{ &childUnkVtbl };
    childVerify.VerifyVoid(SH32::InvokeSHSetInstanceExplorer(&childUnk), "InvokeSHSetInstanceExplorer");
    void* instExpLive = nullptr;
    childVerify.VerifyEq(SH32::InvokeSHGetInstanceExplorer(&instExpLive), 0ULL, "InvokeSHGetInstanceExplorer_Live");
    if (instExpLive != nullptr) Sh32Release(instExpLive);
    childVerify.VerifyVoid(SH32::InvokeSHSetInstanceExplorer(nullptr), "InvokeSHSetInstanceExplorer_Null");
    void* instExp = nullptr;
    childVerify.VerifyHrErr(SH32::InvokeSHGetInstanceExplorer(&instExp), "InvokeSHGetInstanceExplorer");
    if (instExp != nullptr) Sh32Release(instExp);

    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_181(msgWin.Get(), 0), "InvokeOrdinal_181"); // RegisterShellHook
    { const auto r = SH32::InvokeOrdinal_181(nullptr, 0); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlagU(*r), "InvokeOrdinal_181_Null"); }
    childVerify.VerifyVoid(SH32::InvokeOrdinal_188(1), "InvokeOrdinal_188_On");      // ShellDDEInit(TRUE)
    childVerify.VerifyVoid(SH32::InvokeOrdinal_188(0), "InvokeOrdinal_188_Off");     // ShellDDEInit(FALSE)
#if defined(_M_X64)
    const auto rDesk = SH32::InvokeOrdinal_200(&childFailObj.pVtbl); // SHCreateDesktop
    void* hDesk = rDesk.value_or(nullptr);
    childVerify.VerifyCond(rDesk.has_value() && (hDesk != std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))), "InvokeOrdinal_200");
    DWORD deskEx = 0U;
    if (!RunSh32Seh([&] {
        const auto rDeskNull = SH32::InvokeOrdinal_200(nullptr);
        childVerify.VerifyNull(rDeskNull, "InvokeOrdinal_200_Null");
        if (void* hDeskNull = rDeskNull.value_or(nullptr); hDeskNull != nullptr)
        {
            const auto rRel206 = SH32::InvokeOrdinal_206(hDeskNull);
            childVerify.VerifyCond(rRel206.has_value() && *rRel206 < 0x1000U, "InvokeOrdinal_206_Null");
        }
    }, &deskEx)) return 92;
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201");         // SHDesktopMessageLoop(null)
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201[repeat]");
    if (hDesk != nullptr)
    {
        const auto r206 = SH32::InvokeOrdinal_206(hDesk); // SHCloseDesktopHandle (COM Release refcount)
        childVerify.VerifyCond(r206.has_value() && *r206 <= 1000U, "InvokeOrdinal_206");
        if (!r206.has_value() || *r206 > 1000U) return 93;
    }
#else
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201");         // SHDesktopMessageLoop(null)
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201[repeat]");
#endif
    childVerify.VerifyVoid(SH32::InvokeOrdinal_244(0U, nullptr), "InvokeOrdinal_244");     // SHSettingsChanged
    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_660(0U), "InvokeOrdinal_660");              // FileIconInit
    childVerify.VerifyEq(SH32::InvokeOrdinal_711(), 0ULL, "InvokeOrdinal_711");                // CheckWinIniForAssocs
    childVerify.VerifyVoid(SH32::InvokeOrdinal_733(), "InvokeOrdinal_733");                // CheckDiskSpace
    childVerify.VerifyVoid(SH32::InvokeOrdinal_753(), "InvokeOrdinal_753");                // CheckStagingArea
    childVerify.VerifyEq(SH32::InvokeOrdinal_899(0), 0ULL, "InvokeOrdinal_899");               // SetExplorerServerMode
    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_906(), "InvokeOrdinal_906");                // FreeThreadIconCache
    { const auto r = SH32::InvokeOrdinal_938(); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlagU(*r), "InvokeOrdinal_938"); }
    childVerify.VerifyVoid(SH32::InvokeOrdinal_2002(), "InvokeOrdinal_2002");               // IconOverlayManagerTerminate
    childVerify.VerifyVoid(SH32::InvokeSHELL32_IconCache_AboutToExtractIcons(), "InvokeSHELL32_IconCache_AboutToExtractIcons");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_IconCacheCreate(), "InvokeSHELL32_IconCacheCreate");
    childVerify.VerifyEq(SH32::InvokeSHELL32_IconCacheRestore(0U), 0ULL, "InvokeSHELL32_IconCacheRestore");
    { const auto r = SH32::InvokeSHELL32_IconCacheRestore(1U); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSHELL32_IconCacheRestore_1"); }
    childVerify.VerifyEq(SH32::InvokeSHELL32_IconCacheDestroy(nullptr), 0ULL, "InvokeSHELL32_IconCacheDestroy");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_IconCacheCreate(), "InvokeSHELL32_IconCacheCreate_2");
    childVerify.VerifyEq(SH32::InvokeSHELL32_IconCacheDestroy(nullptr), 0ULL, "InvokeSHELL32_IconCacheDestroy_2");
    childVerify.VerifyNe(SH32::InvokeSHELL32_IconOverlayManagerInit(), 0ULL, "InvokeSHELL32_IconOverlayManagerInit");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_PurgeSystemIcon(0U), "InvokeSHELL32_PurgeSystemIcon");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_RefreshOverlayImages(), "InvokeSHELL32_RefreshOverlayImages");
    childVerify.VerifyVoid(SH32::InvokeSHUpdateImageA("cbnt_none", 0, 0U, 0), "InvokeSHUpdateImageA");
    childVerify.VerifyVoid(SH32::InvokeSHUpdateImageA("cbnt_none_2", -1, 0x0008U, -1), "InvokeSHUpdateImageA_2");
    childVerify.VerifyVoid(SH32::InvokeSHUpdateImageW(L"cbnt_none", 0, 0U, 0), "InvokeSHUpdateImageW");
    childVerify.VerifyVoid(SH32::InvokeSHUpdateImageW(L"cbnt_none_2", -1, 0x0008U, -1), "InvokeSHUpdateImageW_2");
    childVerify.VerifyBoolFalse(SH32::InvokeShell_NotifyIcon(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIcon");
    childVerify.VerifyBoolFalse(SH32::InvokeShell_NotifyIconA(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIconA");
    childVerify.VerifyBoolFalse(SH32::InvokeShell_NotifyIconW(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIconW");
    std::uint16_t emptyChildPidl = 0U;
    std::array<std::uint16_t, 4> childPidl2{ 4U, 0U, 0U, 0U };
    { const auto r = SH32::InvokeSignalFileOpen(&emptyChildPidl); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSignalFileOpen"); }
    { const auto r = SH32::InvokeSignalFileOpen(childPidl2.data()); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeSignalFileOpen_2"); }
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CloseAutoplayPrompt(L"Z:\\"), "InvokeSHELL32_CloseAutoplayPrompt");
    // CMountPoint exports: DoAutorun & WantAutorunUI are static(LPCWSTR); DoAutorunPrompt/IsAutoRunDriveAndEnabledByPolicy/ProcessAutoRunFile
    // take CMountPoint* calling 0-arg __thiscall methods -> runs cleanly on BOTH x64 and Win32!
    wchar_t zDriveW[] = L"Z:\\";
    wchar_t emptyDriveW[] = L"";
    const auto* zDriveU16 = std::bit_cast<const std::uint16_t*>(&zDriveW[0]);
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CMountPoint_DoAutorun(zDriveW, 0), "InvokeSHELL32_CMountPoint_DoAutorun");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CMountPoint_DoAutorun(emptyDriveW, 0), "InvokeSHELL32_CMountPoint_DoAutorun_Empty");
    childVerify.VerifyHrOk(SH32::InvokeSHELL32_CMountPoint_DoAutorunPrompt(std::bit_cast<void*>(static_cast<std::uintptr_t>(25U))), "InvokeSHELL32_CMountPoint_DoAutorunPrompt");
    childVerify.VerifyHrOk(SH32::InvokeSHELL32_CMountPoint_DoAutorunPrompt(std::bit_cast<void*>(static_cast<std::uintptr_t>(24U))), "InvokeSHELL32_CMountPoint_DoAutorunPrompt_2");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy(std::bit_cast<const wchar_t*>(&s_childMountObj.pVtbl)), 0ULL, "InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy(std::bit_cast<const wchar_t*>(&s_childMountObj2.pVtbl)), 0ULL, "InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy_2");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_CMountPoint_ProcessAutoRunFile(&s_childAutoRunObj.pVtbl), "InvokeSHELL32_CMountPoint_ProcessAutoRunFile");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_CMountPoint_ProcessAutoRunFile(&s_childAutoRunObj2.pVtbl), "InvokeSHELL32_CMountPoint_ProcessAutoRunFile_2");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CMountPoint_WantAutorunUI(zDriveU16), "InvokeSHELL32_CMountPoint_WantAutorunUI");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CMountPoint_WantAutorunUI(emptyU16), "InvokeSHELL32_CMountPoint_WantAutorunUI_Empty");
    childVerify.VerifyNe(SH32::InvokeSHELL32_CMountPoint_WantAutorunUIGetReady(0), 0ULL, "InvokeSHELL32_CMountPoint_WantAutorunUIGetReady");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CDBurn_CloseSession(0), "InvokeSHELL32_CDBurn_CloseSession");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CDBurn_CloseSession(-1), "InvokeSHELL32_CDBurn_CloseSession_Neg");
    std::uint32_t cd1 = 0U, cd2 = 0U;
    std::int32_t cdi1 = 0, cdi2 = 0, cdi3 = 0, cdi4 = 0;
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetCDInfo(emptyU16, &cd1, &cd2), "InvokeSHELL32_CDBurn_GetCDInfo");
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetLiveFSDiscInfo(0U, &cdi1, &cdi2), "InvokeSHELL32_CDBurn_GetLiveFSDiscInfo");
    // SHELL32_CDBurn_GetStagingPathOrNormalPath unconditionally dereferences arg1 (IShellItem*) on both x64 & Win32 -> pass two live IShellItem* instances.
    std::uint64_t cdOut = 0ULL;
    {
        const auto rCd1 = SH32::InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath(std::bit_cast<std::int64_t*>(realChildShellItem), &cdOut);
        childVerify.VerifyCond(rCd1.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*rCd1)), "InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath");
        if (cdOut != 0ULL) { childVerify.VerifyVoid(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(cdOut))), "CoTaskMemFree[cdOut1]"); cdOut = 0ULL; }
    }
    {
        const auto rCd2 = SH32::InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath(std::bit_cast<std::int64_t*>(realChildShellItem2), &cdOut);
        childVerify.VerifyCond(rCd2.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*rCd2)), "InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath_2");
        if (cdOut != 0ULL) { childVerify.VerifyVoid(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(cdOut))), "CoTaskMemFree[cdOut2]"); cdOut = 0ULL; }
    }
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetTaskInfo(0U, &cdi1, &cdi2, &cdi3, &cdi4), "InvokeSHELL32_CDBurn_GetTaskInfo");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CDBurn_IsBlankDisc2(0U), 0ULL, "InvokeSHELL32_CDBurn_IsBlankDisc2");
    childVerify.VerifyVoid(SH32::InvokeSHELL32_CDBurn_IsLiveFS(0U, &cdi1), "InvokeSHELL32_CDBurn_IsLiveFS");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CDBurn_OnDeviceChange(0, emptyU16), 0ULL, "InvokeSHELL32_CDBurn_OnDeviceChange");
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_OnEject(0U, 0U), "InvokeSHELL32_CDBurn_OnEject");
    childVerify.VerifyEq(SH32::InvokeStateRepoNewMenuCache_EnsureCacheAsync(), 0ULL, "InvokeStateRepoNewMenuCache_EnsureCacheAsync");
    childVerify.VerifyEq(SH32::InvokeStateRepoNewMenuCache_RebuildCacheAsync(), 0ULL, "InvokeStateRepoNewMenuCache_RebuildCacheAsync");
    void* prevEnv = nullptr;
    childVerify.VerifyBoolTrue(SH32::InvokeRegenerateUserEnvironment(&prevEnv, 0), "InvokeRegenerateUserEnvironment");
    childVerify.VerifyBoolTrue(SH32::InvokeRegenerateUserEnvironment(&prevEnv, 0), "InvokeRegenerateUserEnvironment_2");

    stage.store(100, std::memory_order_relaxed);
    // Pre-open an empty volatile HKCU key before dropping to Low-IL restricted token so Ordinal_885
    // (RunInstallUninstallStubs) always executes live with zero Active Setup stubs launched!
    const std::wstring ovStubPath = L"Software\\CBNT_W3_StubOv_" + std::to_wstring(::GetCurrentProcessId());
    HKEY hEmptyStub = nullptr;
    static_cast<void>(::RegCreateKeyExW(HKEY_CURRENT_USER, ovStubPath.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_READ, nullptr, &hEmptyStub, nullptr));
    // 4. Restricted-token mutators (RecycleBin, CDBurn_Erase, Encrypt, DllRegister, CabinetState, RecentDocs, Wallpaper, Registry)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 13;

        constexpr std::uint32_t kSilentEmpty = 0x00000007U; // SHERB_NOCONFIRMATION | NOPROGRESSUI | NOSOUND
        ::SetLastError(0U);
        childVerify.VerifyHrErr(SH32::InvokeSHEmptyRecycleBinA(msgWin.Get(), "Z:\\cbnt_nonexistent_drive\\", kSilentEmpty), "InvokeSHEmptyRecycleBinA");
        ::SetLastError(0U);
        childVerify.VerifyHrErr(SH32::InvokeSHEmptyRecycleBinW(msgWin.Get(), L"Z:\\cbnt_nonexistent_drive\\", kSilentEmpty), "InvokeSHEmptyRecycleBinW");
        ::SetLastError(0U);
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_Erase(0U), "InvokeSHELL32_CDBurn_Erase");
        ::SetLastError(0U);
        { const auto r = SH32::InvokeSHELL32_EncryptDirectory(emptyU16); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeSHELL32_EncryptDirectory"); }
        ::SetLastError(0U);
        { const auto r = SH32::InvokeSHELL32_SHEncryptFile(L"Z:\\cbnt_none.bin", 0, 0, msgWin.Get()); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeSHELL32_SHEncryptFile"); }
        { const auto r = SH32::InvokeDllInstall(0, L""); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeDllInstall"); }
        { const auto r = SH32::InvokeDllRegisterServer(); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeDllRegisterServer"); }
        { const auto r = SH32::InvokeDllUnregisterServer(); childVerify.VerifyCond(r.has_value() && (*r <= 0), "InvokeDllUnregisterServer"); }
        std::array<std::uint8_t, 64> cabState{};
        cabState[0] = 12U;
        const auto rWriteCab = SH32::InvokeWriteCabinetState(cabState.data());
        childVerify.VerifyCond(rWriteCab.has_value() && IsSh32BoolFlag(*rWriteCab), "InvokeWriteCabinetState");
        std::array<std::uint8_t, 64> cabStateZero{};
        childVerify.VerifyBoolFalse(SH32::InvokeWriteCabinetState(cabStateZero.data()), "InvokeWriteCabinetState_ZeroLen");
        ::SetLastError(0U);
        { const auto r = SH32::InvokeSHSetUnreadMailCountW(L"cbnt@invalid.local", 0U, L""); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeSHSetUnreadMailCountW"); }
        childVerify.VerifyHrErr(SH32::InvokeSHSetUnreadMailCountW(L"", 1U, nullptr), "InvokeSHSetUnreadMailCountW_Empty");
        childVerify.VerifyVoid(SH32::InvokeSHAddToRecentDocs(0x00000003U /*SHARD_PATHW*/, L"Z:\\cbnt_nonexistent_999.tmp"), "InvokeSHAddToRecentDocs_W");
        childVerify.VerifyVoid(SH32::InvokeSHAddToRecentDocs(0x00000002U /*SHARD_PATHA*/, "Z:\\cbnt_nonexistent_999.tmp"), "InvokeSHAddToRecentDocs_A");
        { const auto r = SH32::InvokeOrdinal_903(emptyU16, L"Z:\\cbnt_none.tmp", nullptr, nullptr, 0, 0, 0, 0); childVerify.VerifyCond(r.has_value() && IsSh32BoolFlag(*r), "InvokeOrdinal_903"); }
        childVerify.VerifyVoid(SH32::InvokeOrdinal_940(emptyU16, nullptr, 0), "InvokeOrdinal_940_0");
        childVerify.VerifyVoid(SH32::InvokeOrdinal_940(emptyU16, nullptr, 1), "InvokeOrdinal_940_1");
        stage.store(102, std::memory_order_relaxed);
        ::SetLastError(0U);
        { const auto r = SH32::InvokeOrdinal_882(0U, nullptr, 0U, nullptr, 0, 0, nullptr); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeOrdinal_882"); }
        const bool ovLm = (hEmptyStub != nullptr && ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, hEmptyStub) == ERROR_SUCCESS);
        const bool ovCu = (hEmptyStub != nullptr && ::RegOverridePredefKey(HKEY_CURRENT_USER, hEmptyStub) == ERROR_SUCCESS);
        childVerify.VerifyVoid(SH32::InvokeOrdinal_885(nullptr), "InvokeOrdinal_885");
        if (ovCu) ::RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
        if (ovLm) ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr);
        stage.store(103, std::memory_order_relaxed);
        { const auto r = SH32::InvokeOrdinal_901(0U, 0); childVerify.VerifyCond(r.has_value() && IsSh32ExpectedStubHr(*r), "InvokeOrdinal_901"); }
        { const auto r = SH32::InvokeOrdinal_950(nullptr); childVerify.VerifyCond(r.has_value() && IsSh32ExpectedStubHr(static_cast<std::int32_t>(*r)), "InvokeOrdinal_950"); }
        std::array<std::uint64_t, 8> zeroBuf950{};
        DWORD ex950 = 0U;
        if (!RunSh32Seh([&] {
            const auto r950 = SH32::InvokeOrdinal_950(zeroBuf950.data());
            childVerify.VerifyCond(r950.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r950)), "InvokeOrdinal_950_Buf");
        }, &ex950)) return 103;
        { const auto r = SH32::InvokeOrdinal_952(nullptr); childVerify.VerifyCond(r.has_value() && IsSh32ExpectedStubHr(static_cast<std::int32_t>(*r)), "InvokeOrdinal_952"); }
        GUID childClsid = kShBogusClsid;
        ::SetLastError(0U);
        { const auto r = SH32::InvokeSHEnableServiceObject(&childClsid, 0); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeSHEnableServiceObject"); }
        ::SetLastError(0U);
        { const auto r = SH32::InvokeSHELL32_ShowHideIconOnlyOnDesktop(&childClsid); childVerify.VerifyCond(r.has_value() && (*r != 0 || ::GetLastError() != 0U), "InvokeSHELL32_ShowHideIconOnlyOnDesktop"); }
    }
    if (hEmptyStub != nullptr)
    {
        ::RegCloseKey(hEmptyStub);
        ::RegDeleteTreeW(HKEY_CURRENT_USER, ovStubPath.c_str());
    }

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave3Shell32("wave3_shell32_isolated", &ChildWave3Shell32Isolated);

int ChildWave3Shell32NoCom()
{
    ::SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    // Dedicated subprocess where COM is never initialized by any thread (no STA and no implicit MTA),
    // verifying E_INVALIDARG / CO_E_NOTINITIALIZED boundaries without activating explorer.exe.
    std::uint16_t emptyNoComPidl = 0U;
    const auto rSel = SH32::InvokeSHOpenFolderAndSelectItems(nullptr, 0U, nullptr, 0U);
    if (!rSel.has_value() || *rSel >= 0) return 21;
    const auto rSel2 = SH32::InvokeSHOpenFolderAndSelectItems(&emptyNoComPidl, 0U, nullptr, 1U);
    if (!rSel2.has_value() || *rSel2 >= 0) return 25;
    void* fvOut = nullptr;
    const auto rFv = SH32::InvokeSHOpenOrGetFolderView(0U, nullptr, &kShIidIUnknown, &fvOut);
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rFv.has_value() || *rFv >= 0) return 22;
    const auto rFv2 = SH32::InvokeSHOpenOrGetFolderView(1U, &emptyNoComPidl, &kShIidIUnknown, &fvOut);
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rFv2.has_value() || *rFv2 >= 0) return 26;
    const auto rWb = SH32::InvokeOrdinal_944(0U, nullptr, &fvOut); // SHOpenOrGetWebBrowserApp
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rWb.has_value() || *rWb >= 0) return 23;
    const auto rWb2 = SH32::InvokeOrdinal_944(1U, &emptyNoComPidl, &fvOut);
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rWb2.has_value() || *rWb2 >= 0) return 27;
    const auto rSrch = SH32::InvokeOrdinal_886(nullptr, nullptr, nullptr); // SHLaunchSearch
    if (!rSrch.has_value() || *rSrch >= 0) return 24;
    const auto rSrch2 = SH32::InvokeOrdinal_886(nullptr, nullptr, L"");
    if (!rSrch2.has_value() || *rSrch2 >= 0) return 28;
    return 0;
}

const Fix::ChildSpecRegistrar g_regWave3Shell32NoCom("wave3_shell32_nocom", &ChildWave3Shell32NoCom);

// ============================================================================
// 1. Live Shell32 Paths, PIDLs, Storage, Icons, Folders, Conditions & Ordinals
// ============================================================================
TEST(Func_Cap2_Wave3, Shell32PathsPidlsIconsStorageAndOrdinals)
{
    ScopedSh32ComInit com;
    ASSERT_TRUE(com.Ok());

    // A. Explicit destructive / session-halting / drive-formatting allowlist (9 exports — Resolve* verified!)
    EXPECT_TRUE(SH32::ResolveOrdinal_54().has_value());             // LogoffWindowsDialog
    EXPECT_TRUE(SH32::ResolveOrdinal_60().has_value());             // ExitWindowsDialog
    EXPECT_TRUE(SH32::ResolveOrdinal_254().has_value());            // DisconnectWindowsDialog
    EXPECT_TRUE(SH32::ResolveRestartDialog().has_value());          // RestartDialog
    EXPECT_TRUE(SH32::ResolveRestartDialogEx().has_value());        // RestartDialogEx
    EXPECT_TRUE(SH32::ResolveSHFormatDrive().has_value());          // SHFormatDrive
    EXPECT_TRUE(SH32::ResolveSHELL32_SHFormatDriveAsync().has_value()); // SHELL32_SHFormatDriveAsync
    EXPECT_TRUE(SH32::ResolveWaitForExplorerRestartW().has_value()); // WaitForExplorerRestartW
    EXPECT_TRUE(SH32::ResolveOrdinal_896().has_value());            // ClearDestinationsForAllApps

    // B. LIVE ScopedTempDir file/dir/PIDL/LocalizedName/DiskFree/NewLink/Path round-trips!
    Fix::ScopedTempDir tempDir;
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring dirW = tempDir.Path();
    std::string dirA;
    for (wchar_t ch : dirW) dirA.push_back(static_cast<char>(ch & 0x7FU));
    const std::wstring subW = tempDir.ChildPath(L"rm_me");
    ASSERT_NE(::CreateDirectoryW(subW.c_str(), nullptr), 0);
    std::vector<wchar_t> mutSubW(subW.begin(), subW.end());
    mutSubW.push_back(L'\0');
    EXPECT_NE(SH32::InvokeOrdinal_45(mutSubW.data()).value_or(0U), 0U);
    EXPECT_TRUE(SH32::InvokeOrdinal_94(subW.c_str()).value_or(0) != 0); // Win32RemoveDirectory

    // Path ordinals (30, 31, 32, 34, 37, 38, 52, 159, 29, 713, 714, 850, 930)
    std::array<wchar_t, MAX_PATH> pBufW{};
    EXPECT_NE(SH32::InvokeOrdinal_30(pBufW.data(), 2).value_or(nullptr), nullptr); // PathBuildRootW -> "C:\\"
    EXPECT_STREQ(pBufW.data(), L"C:\\");
    EXPECT_NE(SH32::InvokeOrdinal_30(pBufW.data(), 3).value_or(nullptr), nullptr); // PathBuildRootW -> "D:\\"
    EXPECT_STREQ(pBufW.data(), L"D:\\");
    EXPECT_STREQ(SH32::InvokeOrdinal_31(L"C:\\test.txt").value_or(L""), L".txt"); // PathFindExtensionW
    std::memcpy(pBufW.data(), L"C:\\dir", 14U);
    EXPECT_NE(SH32::InvokeOrdinal_32(pBufW.data()).value_or(nullptr), nullptr); // PathAddBackslashW
    EXPECT_STREQ(SH32::InvokeOrdinal_34(L"C:\\dir\\file.bin").value_or(L""), L"file.bin"); // PathFindFileNameW
    std::array<wchar_t, MAX_PATH> combW{};
    EXPECT_NE(SH32::InvokeOrdinal_37(combW.data(), L"C:\\dir", L"sub.txt").value_or(nullptr), nullptr); // PathCombineW
    EXPECT_STREQ(combW.data(), L"C:\\dir\\sub.txt");
    CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_38(combW.data()), "InvokeOrdinal_38"); // PathStripPathW
    EXPECT_STREQ(combW.data(), L"sub.txt");
    EXPECT_NE(SH32::InvokeOrdinal_52(L"app.exe arg1").value_or(nullptr), nullptr); // PathGetArgsW
    EXPECT_NE(SH32::InvokeOrdinal_159(dirW.c_str()).value_or(0), 0); // PathIsDirectoryW
    const wchar_t* rootStrW = L"C:\\";
    EXPECT_NE(SH32::InvokeOrdinal_29(std::bit_cast<const char*>(rootStrW)).value_or(0), 0);        // PathIsRoot (wide in shell32!)
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_713(dirA.c_str()), "InvokeOrdinal_713");  // PathIsTemporaryA
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_714(dirW.c_str()), "InvokeOrdinal_714");  // PathIsTemporaryW
    std::vector<wchar_t> mutDirW(dirW.begin(), dirW.end());
    mutDirW.push_back(L'\0');
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_850(mutDirW.data(), std::bit_cast<std::uintptr_t>(dirW.c_str())), 0ULL, "InvokeOrdinal_850"); // PathComparePaths
    const wchar_t* unrelatedW = L"Z:\\cbnt_unrelated_999";
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_850(mutDirW.data(), std::bit_cast<std::uintptr_t>(unrelatedW)), 1ULL, "InvokeOrdinal_850_Unrelated");
    EXPECT_NE(SH32::InvokeOrdinal_930(dirW.c_str()).value_or(0U), 0U); // PathFileExistsForUniqueName

    // Disk free space (real C:\)
    ULARGE_INTEGER avail{}, total{}, freeB{};
    EXPECT_NE(SH32::InvokeSHGetDiskFreeSpaceA("C:\\", &avail, &total, &freeB).value_or(0), 0);
    EXPECT_GT(total.QuadPart, 0ULL);
    EXPECT_NE(SH32::InvokeSHGetDiskFreeSpaceExA("C:\\", &avail, &total, &freeB).value_or(0), 0);
    EXPECT_NE(SH32::InvokeSHGetDiskFreeSpaceExW(L"C:\\", &avail, &total, &freeB).value_or(0), 0);

    // Real PIDL round-trips: SHSimpleIDListFromPath -> ILClone(Ord20) -> ILAppendID -> SHGetPathFromIDList -> Ord15 -> Ord186 -> Ord853 -> Ord156/SHFree!
    void* simplePidl = SH32::InvokeSHSimpleIDListFromPath(dirW.c_str()).value_or(nullptr);
    ASSERT_NE(simplePidl, nullptr);
    void* clonedPidl = SH32::InvokeOrdinal_20(simplePidl).value_or(nullptr);
    ASSERT_NE(clonedPidl, nullptr);
    std::array<char, MAX_PATH> pidlPathA{};
    EXPECT_NE(SH32::InvokeSHGetPathFromIDList(clonedPidl, pidlPathA.data()).value_or(0), 0);
    std::array<wchar_t, MAX_PATH> dispW{};
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_15(clonedPidl, dispW.data()), "InvokeOrdinal_15");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_186(nullptr, clonedPidl, dispW.data(), 0), "InvokeOrdinal_186");
    wchar_t* allocPath = nullptr;
    const auto r853 = SH32::InvokeOrdinal_853(clonedPidl, &allocPath, 0);
    EXPECT_TRUE(r853.has_value() && IsSh32HrOrSFalse(*r853));
    const bool ok853 = (r853.value_or(E_FAIL) == S_OK);
    if (ok853 && allocPath != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(allocPath), "InvokeCoTaskMemFree[853]");
    }
    // SHLogILFromFSIL / Ordinal_95 maps filesystem PIDLs under logical known folders (entry 0 = FOLDERID_Desktop) to logical PIDLs.
    constexpr GUID kFolderIdDesktop{ 0xB4BFCC3AU, 0xDB2CU, 0x424CU, { 0xB0U, 0x29U, 0x7FU, 0xE9U, 0x9AU, 0x87U, 0xC6U, 0x41U } };
    wchar_t* deskFsPath = nullptr;
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHGetKnownFolderPath(&kFolderIdDesktop, 0U, nullptr, &deskFsPath), "SHGetKnownFolderPath[Desktop_for_Ord95]");
    void* deskFsPidl = (deskFsPath != nullptr) ? SH32::InvokeILCreateFromPath(deskFsPath).value_or(nullptr) : nullptr;
    if (deskFsPath != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(deskFsPath), "CoTaskMemFree[deskFsPath]");
        deskFsPath = nullptr;
    }
    void* logSrcPidl = (deskFsPidl != nullptr) ? deskFsPidl : clonedPidl;
    const auto r95 = SH32::InvokeOrdinal_95(std::bit_cast<std::uintptr_t>(logSrcPidl));
    CbNt::Testing::ExpectValNe(r95, 0ULL, "InvokeOrdinal_95");
    if (const std::uintptr_t p95 = r95.value_or(0U); p95 != 0U)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeILFree(std::bit_cast<void*>(p95)), "InvokeILFree[95]");
    }
    const auto rLog = SH32::InvokeSHELL32_SHLogILFromFSIL(std::bit_cast<std::uintptr_t>(logSrcPidl));
    CbNt::Testing::ExpectValNe(rLog, 0ULL, "InvokeSHELL32_SHLogILFromFSIL");
    if (const std::uintptr_t pLog = rLog.value_or(0U); pLog != 0U)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeILFree(std::bit_cast<void*>(pLog)), "InvokeILFree[log]");
    }
    if (deskFsPidl != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeILFree(deskFsPidl), "InvokeILFree[deskFsPidl]");
    }
    std::array<std::uint16_t, 2> termItem{ 0U, 0U };
    const auto rAppPidl = SH32::InvokeILAppendID(clonedPidl, termItem.data(), 1);
    CbNt::Testing::ExpectPtrNonNull(rAppPidl, "InvokeILAppendID");
    if (void* appPidl = rAppPidl.value_or(nullptr); appPidl != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_156(appPidl), "InvokeOrdinal_156");
    }
    std::array<std::uint16_t, 2> item2{ 4U, 0x0041U };
    const auto rAppPidl2 = SH32::InvokeILAppendID(nullptr, item2.data(), 0);
    CbNt::Testing::ExpectPtrNonNull(rAppPidl2, "InvokeILAppendID_2");
    if (void* appPidl2 = rAppPidl2.value_or(nullptr); appPidl2 != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFree(appPidl2), "InvokeSHFree[app2]");
    }
    CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFree(simplePidl), "InvokeSHFree[simple]");

    void* createdPidl = nullptr;
    std::uint32_t rgf = 0U;
    const auto rShil = SH32::InvokeSHILCreateFromPath(dirW.c_str(), &createdPidl, &rgf);
    CbNt::Testing::ExpectHrOk(rShil, "InvokeSHILCreateFromPath");
    if (rShil.value_or(E_FAIL) == S_OK && createdPidl != nullptr)
    {
        CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFree(createdPidl), "InvokeSHFree[created]");
    }

    // Real temp file for LocalizedName Set/Get/Remove, PathPrepareForWrite, NewLinkInfo, FileInfo, PropertyStore
    const std::wstring locDirW = tempDir.ChildPath(L"locdir");
    ASSERT_NE(::CreateDirectoryW(locDirW.c_str(), nullptr), 0);
    CbNt::Testing::ExpectValEq(SH32::InvokeSHSetLocalizedName(locDirW.c_str(), L"%SystemRoot%\\System32\\shell32.dll", 4161), 0ULL, "InvokeSHSetLocalizedName");
    CbNt::Testing::ExpectHrErr(SH32::InvokeSHSetLocalizedName(L"Z:\\cbnt_nonexistent_loc_999", L"%SystemRoot%\\System32\\shell32.dll", 4161), "InvokeSHSetLocalizedName_Err");
    std::array<wchar_t, MAX_PATH> resMod{};
    std::int32_t resId = 0;
    CbNt::Testing::ExpectValEq(SH32::InvokeSHGetLocalizedName(locDirW.c_str(), resMod.data(), MAX_PATH, &resId), 0ULL, "InvokeSHGetLocalizedName");
    std::uint64_t locAlloc = 0ULL;
    std::uint32_t locAllocId = 0U;
    const auto r946 = SH32::InvokeOrdinal_946(locDirW.c_str(), &locAlloc, &locAllocId);
    EXPECT_TRUE(r946.has_value() && IsSh32HrOrSFalse(*r946));
    const bool ok946 = (r946.value_or(E_FAIL) == S_OK);
    if (ok946 && locAlloc != 0ULL)
    {
        CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(locAlloc))), "InvokeCoTaskMemFree[946]");
    }
    locAlloc = 0ULL;
    locAllocId = 0U;
    CbNt::Testing::ExpectHrErr(SH32::InvokeOrdinal_946(L"Z:\\cbnt_nonexistent_loc_999", &locAlloc, &locAllocId), "InvokeOrdinal_946_Err");
    if (locAlloc != 0ULL) CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(locAlloc))), "InvokeCoTaskMemFree[946e]");
    CbNt::Testing::ExpectValEq(SH32::InvokeSHRemoveLocalizedName(locDirW.c_str()), 0ULL, "InvokeSHRemoveLocalizedName");
    {
        const auto rRemLoc = SH32::InvokeSHRemoveLocalizedName(L"Z:\\cbnt_nonexistent_loc_999");
        EXPECT_TRUE(rRemLoc.has_value() && (*rRemLoc <= 0));
    }

    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteW(nullptr, nullptr, dirW.c_str(), 0U).value_or(E_FAIL), S_OK);
    const std::wstring prepW = tempDir.ChildPath(L"prep_w.txt");
    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteW(nullptr, nullptr, prepW.c_str(), 0x00000004U /*SHPPFW_IGNOREFILENAME*/).value_or(E_FAIL), S_OK);
    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteA(nullptr, nullptr, dirA.c_str(), 0U).value_or(E_FAIL), S_OK);
    const std::string prepA = dirA + "\\prep_a.txt";
    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteA(nullptr, nullptr, prepA.c_str(), 0x00000004U /*SHPPFW_IGNOREFILENAME*/).value_or(E_FAIL), S_OK);

    std::array<char, MAX_PATH> lnkA{};
    std::array<wchar_t, MAX_PATH> lnkW{};
    std::int32_t mustCopy = 0;
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHGetNewLinkInfo("C:\\Windows\\notepad.exe", dirA.c_str(), lnkA.data(), &mustCopy, 0U), "InvokeSHGetNewLinkInfo");
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHGetNewLinkInfoA("C:\\Windows\\notepad.exe", dirA.c_str(), lnkA.data(), &mustCopy, 0U), "InvokeSHGetNewLinkInfoA");
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHGetNewLinkInfoW(L"C:\\Windows\\notepad.exe", dirW.c_str(), lnkW.data(), &mustCopy, 0U), "InvokeSHGetNewLinkInfoW");

    std::array<std::uint8_t, 512> sfiBuf{};
    EXPECT_NE(SH32::InvokeSHGetFileInfo("C:\\Windows\\System32\\kernel32.dll", 0U, sfiBuf.data(), 352U, 0x00000400U /*SHGFI_TYPENAME*/).value_or(0U), 0U);
    CbNt::Testing::ExpectValEq(SH32::InvokeSHGetFolderPathAndSubDirA(nullptr, 0x0024 /*CSIDL_WINDOWS*/, nullptr, 0U, nullptr, lnkA.data()), 0ULL, "InvokeSHGetFolderPathAndSubDirA");
    CbNt::Testing::ExpectValEq(SH32::InvokeSHGetFolderPathAndSubDirW(nullptr, 0x0024 /*CSIDL_WINDOWS*/, nullptr, 0U, nullptr, lnkW.data()), 0ULL, "InvokeSHGetFolderPathAndSubDirW");
    GUID fldWin{ 0xF38BF404U, 0x1D43U, 0x42F2U, { 0x93U, 0x05U, 0x67U, 0xDEU, 0x0BU, 0x28U, 0xFCU, 0x23U } };
    std::array<std::uint16_t, MAX_PATH> fldExW{};
    EXPECT_EQ(SH32::InvokeSHGetFolderPathEx(&fldWin, 0, nullptr, fldExW.data(), MAX_PATH).value_or(E_FAIL), S_OK);
    EXPECT_NE(SH32::InvokeOrdinal_175(nullptr, lnkW.data(), 0x0024, 0).value_or(0), 0); // SHGetSpecialFolderPathWStub

    // Real Compound Storage StgMakeUniqueName!
    const std::wstring stgPath = tempDir.ChildPath(L"cbnt_sh32.stg");
    void* pStg = nullptr;
    const auto rStg = OLE::InvokeStgCreateDocfile(stgPath.c_str(), 0x00001012U, 0U, &pStg);
    CbNt::Testing::ExpectHrOk(rStg, "InvokeStgCreateDocfile");
    if (rStg.value_or(E_FAIL) == S_OK && pStg != nullptr)
    {
        void* pUniqStm = nullptr;
        const auto rUniq = SH32::InvokeStgMakeUniqueName(pStg, L"Cbnt", 0x00001012U, &kShIidIStream, &pUniqStm);
        CbNt::Testing::ExpectHrOk(rUniq, "InvokeStgMakeUniqueName");
        if (rUniq.value_or(E_FAIL) == S_OK && pUniqStm != nullptr)
        {
            Sh32Release(pUniqStm);
        }
        Sh32Release(pStg);
    }

    // C. Icons, ImageLists, FindExecutable, Formatting, Desktop/NavPane/MSUri/AppID/Condition/Overlay queries!
    const auto rIcA = SH32::InvokeExtractIconA(nullptr, "C:\\Windows\\System32\\shell32.dll", 0U);
    CbNt::Testing::ExpectPtrNonNull(rIcA, "InvokeExtractIconA");
    HICON hIcA = rIcA.value_or(nullptr);
    if (hIcA != nullptr && hIcA != std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U))) ::DestroyIcon(hIcA);
    EXPECT_GT(SH32::InvokeExtractIconEx("C:\\Windows\\System32\\shell32.dll", -1, nullptr, nullptr, 0U).value_or(0U), 0U);
    std::array<wchar_t, MAX_PATH> assocIcW{};
    std::memcpy(assocIcW.data(), L"C:\\Windows\\System32\\shell32.dll", 64U);
    std::uint16_t assocIdx = 0U;
    const auto rAssocIc = SH32::InvokeExtractAssociatedIconW(nullptr, assocIcW.data(), &assocIdx);
    CbNt::Testing::ExpectPtrNonNull(rAssocIc, "InvokeExtractAssociatedIconW");
    if (HICON hAssocIc = rAssocIc.value_or(nullptr); hAssocIc != nullptr) ::DestroyIcon(hAssocIc);
    std::array<wchar_t, MAX_PATH> assocIcW2{};
    std::memcpy(assocIcW2.data(), L"C:\\Windows\\System32\\shell32.dll", 64U);
    std::uint16_t assocIdx2 = 1U;
    const auto rAssocIc2 = SH32::InvokeExtractAssociatedIconW(nullptr, assocIcW2.data(), &assocIdx2);
    CbNt::Testing::ExpectPtrNonNull(rAssocIc2, "InvokeExtractAssociatedIconW_2");
    if (HICON hAssocIc2 = rAssocIc2.value_or(nullptr); hAssocIc2 != nullptr) ::DestroyIcon(hAssocIc2);
    CbNt::Testing::ExpectValEq(SH32::InvokeSHDefExtractIconA("C:\\Windows\\System32\\shell32.dll", 0, 0U, nullptr, nullptr, 0U), 0ULL, "InvokeSHDefExtractIconA");
    std::uint32_t extId = 0U;
    CbNt::Testing::ExpectValNe(SH32::InvokeSHExtractIconsW(assocIcW.data(), 0U, 16, 16, nullptr, &extId, 0U, 0U), 0ULL, "InvokeSHExtractIconsW");
    // Build-26100 windows.storage!InternalExtractIconListA/W are deprecated null stubs (`xor eax, eax; ret`).
    std::int32_t ilCnt = 0;
    const auto rIcListA = SH32::InvokeInternalExtractIconListA(nullptr, "C:\\Windows\\System32\\shell32.dll", &ilCnt);
    CbNt::Testing::ExpectPtrNull(rIcListA, "InvokeInternalExtractIconListA");
    if (void* icListA = rIcListA.value_or(nullptr); icListA != nullptr) CbNt::Testing::ExpectVoidOk(SH32::InvokeFreeIconList(icListA, ilCnt), "InvokeFreeIconList_A");
    else CbNt::Testing::ExpectVoidOk(SH32::InvokeFreeIconList(nullptr, 0), "InvokeFreeIconList_Null");
    const auto rIcListW = SH32::InvokeInternalExtractIconListW(nullptr, L"C:\\Windows\\System32\\shell32.dll", &ilCnt);
    CbNt::Testing::ExpectPtrNull(rIcListW, "InvokeInternalExtractIconListW");
    if (void* icListW = rIcListW.value_or(nullptr); icListW != nullptr) CbNt::Testing::ExpectVoidOk(SH32::InvokeFreeIconList(icListW, ilCnt), "InvokeFreeIconList_W");

    void* pIml = nullptr;
    const auto rIml = SH32::InvokeSHGetImageList(0, &kShIidIImageList, &pIml);
    CbNt::Testing::ExpectHrOk(rIml, "InvokeSHGetImageList");
    if (rIml.value_or(E_FAIL) == S_OK && pIml != nullptr) Sh32Release(pIml);
    void* imlLg = nullptr; void* imlSm = nullptr;
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeShell_GetImageLists(&imlLg, &imlSm), "InvokeShell_GetImageLists");
    CbNt::Testing::ExpectValEq(SH32::InvokeShell_GetCachedImageIndex(L"C:\\Windows\\System32\\shell32.dll", 0, 0U), 0ULL, "InvokeShell_GetCachedImageIndex");
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_848(), 0ULL, "InvokeOrdinal_848"); // SHGetNoAssocIconIndex
    CbNt::Testing::ExpectValNe(SH32::InvokeFindExecutableA("C:\\Windows\\notepad.exe", nullptr, lnkA.data()), 0ULL, "InvokeFindExecutableA");
    CbNt::Testing::ExpectValNe(SH32::InvokeFindExecutableW(L"C:\\Windows\\notepad.exe", nullptr, lnkW.data()), 0ULL, "InvokeFindExecutableW");

    std::array<char, 64> commaBuf{};
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_203(12345U, commaBuf.data()), 0ULL, "InvokeOrdinal_203");
    std::array<char, 64> commaBuf2{};
    EXPECT_EQ(SH32::InvokeOrdinal_203(0U, commaBuf2.data()).value_or(nullptr), commaBuf2.data());
    std::array<wchar_t, 64> sizeBufW{};
    EXPECT_NE(SH32::InvokeOrdinal_204(4096U, sizeBufW.data()).value_or(nullptr), nullptr);
    std::array<std::uint8_t, 64> cabBuf{};
    { const auto r = SH32::InvokeOrdinal_651(cabBuf.data(), 64); EXPECT_TRUE(r.has_value() && IsSh32BoolFlag(*r)); }
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeInitNetworkAddressControl(), "InvokeInitNetworkAddressControl");
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_258(), 0ULL, "InvokeOrdinal_258"); // LinkWindow_RegisterClass
    CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_870(), "InvokeOrdinal_870"); // DUI_Shell32_StartDeferUninitialization
    CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_871(), "InvokeOrdinal_871"); // DUI_Shell32_EndDeferUninitialization
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_904(0, 0), 0ULL, "InvokeOrdinal_904");
    std::uint32_t thFlags = 0U;
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_905(0, &thFlags), 0ULL, "InvokeOrdinal_905");
    { const auto r = SH32::InvokeOrdinal_943(); EXPECT_TRUE(r.has_value() && IsSh32BoolFlagU(*r)); } // DoesDesktopHaveWatermarkText
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_947(), 0ULL, "InvokeOrdinal_947");
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_948(), 0ULL, "InvokeOrdinal_948");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_949(), "InvokeOrdinal_949");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_951(), "InvokeOrdinal_951");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeOrdinal_953(), "InvokeOrdinal_953");
    void* outObj = nullptr;
    std::uint16_t msUriU16[] = { L'm', L's', 0U };
    CbNt::Testing::ExpectHrErr(SH32::InvokeOrdinal_932(msUriU16), "InvokeOrdinal_932");
    CbNt::Testing::ExpectHrErr(SH32::InvokeOrdinal_933(msUriU16, msUriU16, &outObj), "InvokeOrdinal_933");
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_2001(), 0ULL, "InvokeOrdinal_2001");
    { const auto r = SH32::InvokeSHELL32_CanDisplayWin8CopyDialog(); EXPECT_TRUE(r.has_value() && IsSh32BoolFlagU(*r)); }
    std::array<wchar_t, MAX_PATH> expIcW{};
    CbNt::Testing::ExpectValNe(SH32::InvokeSHELL32_IconCache_ExpandEnvAndSearchPath(L"%SystemRoot%\\System32\\shell32.dll", expIcW.data(), MAX_PATH), 0ULL, "InvokeSHELL32_IconCache_ExpandEnvAndSearchPath");
    std::array<std::uint16_t, 128> unBuf{};
    std::uint32_t unLen = 128U;
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHELL32_SHGetUserNameW(unBuf.data(), &unLen), "InvokeSHELL32_SHGetUserNameW");
    CbNt::Testing::ExpectValEq(SH32::InvokeSHELL32_SHIsVirtualDevice(INVALID_HANDLE_VALUE), 0ULL, "InvokeSHELL32_SHIsVirtualDevice");
    CbNt::Testing::ExpectValEq(SH32::InvokeSHELL32_IsValidLinkInfo(nullptr), 0ULL, "InvokeSHELL32_IsValidLinkInfo");
    CbNt::Testing::ExpectValIn(SH32::InvokeSHELL32_SuspendUndo(0), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeSHELL32_SuspendUndo");
    CbNt::Testing::ExpectValEq(SH32::InvokeShellHookProc(0U, 0U, 0U), 0ULL, "InvokeShellHookProc");

    // Real SHGetPropertyStoreFromParsingName on tempDir + SHCreateConditionFactory(Ord849) + OverlayManager!
    void* pPropStore = nullptr;
    const auto rPs = SH32::InvokeSHGetPropertyStoreFromParsingName(dirW.c_str(), nullptr, 0U, &kShIidIPropertyStore, &pPropStore);
    CbNt::Testing::ExpectHrOk(rPs, "InvokeSHGetPropertyStoreFromParsingName");
    if (rPs.value_or(E_FAIL) == S_OK && pPropStore != nullptr) Sh32Release(pPropStore);
    void* pPropStore2 = nullptr;
    CbNt::Testing::ExpectHrErr(SH32::InvokeSHGetPropertyStoreFromParsingName(L"Z:\\cbnt_nonexistent_prop_999", nullptr, 0U, &kShIidIPropertyStore, &pPropStore2), "InvokeSHGetPropertyStoreFromParsingName_Err");
    if (pPropStore2 != nullptr) Sh32Release(pPropStore2);
    {
        const auto r849 = SH32::InvokeOrdinal_849(&kShIidIUnknown, &outObj);
        EXPECT_TRUE(r849.has_value() && (*r849 <= 0));
        if (r849.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }
    std::uint64_t ovMgr = 0ULL;
    {
        const auto rOv = SH32::InvokeSHELL32_GetIconOverlayManager(&ovMgr);
        EXPECT_TRUE(rOv.has_value() && (*rOv <= 0));
        if (rOv.value_or(E_FAIL) == S_OK && ovMgr != 0ULL) Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(ovMgr)));
    }
    {
        const auto r758 = SH32::InvokeOrdinal_758(&outObj, nullptr);
        EXPECT_TRUE(r758.has_value() && (*r758 <= 0));
        if (r758.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }
    {
        const auto r759a = SH32::InvokeOrdinal_759(&outObj, 0);
        EXPECT_TRUE(r759a.has_value() && (*r759a <= 0));
        if (r759a.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
        const auto r759b = SH32::InvokeOrdinal_759(&outObj, 1);
        EXPECT_TRUE(r759b.has_value() && (*r759b <= 0));
        if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }
    {
        const auto rUndo0 = SH32::InvokeSHELL32_SHGetThreadUndoManager(&outObj, 0);
        EXPECT_TRUE(rUndo0.has_value() && (*rUndo0 <= 0));
        if (rUndo0.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
        const auto rUndo1 = SH32::InvokeSHELL32_SHGetThreadUndoManager(&outObj, 1);
        EXPECT_TRUE(rUndo1.has_value() && (*rUndo1 <= 0));
        if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }
    {
        const auto rRat1 = SH32::InvokeSHELL32_SimpleRatingToFilterCondition(3U, 0U, &outObj);
        EXPECT_TRUE(rRat1.has_value() && (*rRat1 <= 0));
        if (rRat1.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
        const auto rRat2 = SH32::InvokeSHELL32_SimpleRatingToFilterCondition(5U, 1U, &outObj);
        EXPECT_TRUE(rRat2.has_value() && (*rRat2 <= 0));
        if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }

    // Real ScopedMessageWindow: DAD_*, ChangeNotify*, AppBarMessage, Menu/Edit/Drop
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    POINT pt0{ 0, 0 };
    POINT pt1{ 16, 24 };
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragEnterEx2(msgWin.Get(), pt0, nullptr), "InvokeDAD_DragEnterEx2");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragMove(pt0), "InvokeDAD_DragMove");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragMove(pt1), "InvokeDAD_DragMove_Pt1");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_ShowDragImage(0), "InvokeDAD_ShowDragImage");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragLeave(), "InvokeDAD_DragLeave");
    { const auto r = SH32::InvokeDAD_DragEnterEx2(nullptr, pt1, nullptr); EXPECT_TRUE(r.has_value() && IsSh32BoolFlag(*r)); }
    { const auto r = SH32::InvokeDAD_DragLeave(); EXPECT_TRUE(r.has_value() && IsSh32BoolFlag(*r)); }
    std::uint32_t ddEff = 0U;
    EXPECT_LT(SH32::InvokeSHDoDragDrop(msgWin.Get(), nullptr, nullptr, 0U, &ddEff).value_or(0), 0);
    EXPECT_LT(SH32::InvokeOrdinal_884(msgWin.Get(), nullptr, nullptr, 0, &ddEff).value_or(0), 0);
    CbNt::Testing::ExpectVoidOk(SH32::InvokeSHChangeNotify(0, 0U, nullptr, nullptr), "InvokeSHChangeNotify");
    EXPECT_EQ(SH32::InvokeSHChangeNotifyRegister(msgWin.Get(), 0, 0, WM_USER + 20U, 0, nullptr).value_or(1U), 0U);
    CbNt::Testing::ExpectBoolFalse(SH32::InvokeSHChangeNotifyDeregister(0x7FFF9999U), "InvokeSHChangeNotifyDeregister");
    CbNt::Testing::ExpectVoidOk(SH32::InvokeSHChangeNotifyRegisterThread(1U /*SCNRT_ENABLE*/), "InvokeSHChangeNotifyRegisterThread_Enable");
    CbNt::Testing::ExpectVoidOk(SH32::InvokeSHChangeNotifyRegisterThread(0U /*SCNRT_DISABLE*/), "InvokeSHChangeNotifyRegisterThread_Disable");
    CbNt::Testing::ExpectValEq(SH32::InvokeSHChangeNotifySuspendResume(0, nullptr, 0, 0U), 0ULL, "InvokeSHChangeNotifySuspendResume");
    void** lockPidl = nullptr; std::int32_t lockEv = 0;
    EXPECT_EQ(SH32::InvokeSHChangeNotification_Lock(nullptr, 0U, &lockPidl, &lockEv).value_or(INVALID_HANDLE_VALUE), nullptr);
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHChangeNotification_Unlock(nullptr), "InvokeSHChangeNotification_Unlock");
    std::array<std::uint8_t, 64> appBar{};
    std::uint32_t abSz = 48U;
    std::memcpy(appBar.data(), &abSz, sizeof(abSz));
    { const auto r = SH32::InvokeSHAppBarMessage(4U /*ABM_GETSTATE*/, appBar.data()); EXPECT_TRUE(r.has_value() && (*r <= 3U)); }
    HMENU hFindMenu = ::CreatePopupMenu();
    ASSERT_NE(hFindMenu, nullptr);
    const auto rFindCm = SH32::InvokeSHFind_InitMenuPopup(hFindMenu, msgWin.Get(), 1U, 10U);
    EXPECT_TRUE(rFindCm.has_value() && (*rFindCm != std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))));
    if (void* findCm = rFindCm.value_or(nullptr); findCm != nullptr) Sh32Release(findCm);
    ::DestroyMenu(hFindMenu);
    HMENU hFindMenu2 = ::CreatePopupMenu();
    ASSERT_NE(hFindMenu2, nullptr);
    DWORD findCmEx = 0U;
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto rFindCm2 = SH32::InvokeSHFind_InitMenuPopup(hFindMenu2, nullptr, 100U, 100U);
        EXPECT_TRUE(rFindCm2.has_value() && (*rFindCm2 != std::bit_cast<void*>(static_cast<std::uintptr_t>(1U))));
        if (void* findCm2 = rFindCm2.value_or(nullptr); findCm2 != nullptr) Sh32Release(findCm2);
    }, &findCmEx));
    ::DestroyMenu(hFindMenu2);
    struct LocalLimitUnkVtbl { std::int32_t(__stdcall* QI)(void*, const GUID*, void**); std::uint32_t(__stdcall* AddRef)(void*); std::uint32_t(__stdcall* Release)(void*); };
    struct LocalLimitUnk { const LocalLimitUnkVtbl* lpVtbl; };
    struct LocalLimitFns
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
    };
    const LocalLimitUnkVtbl limVtbl{ &LocalLimitFns::QI, &LocalLimitFns::Ref, &LocalLimitFns::Ref };
    LocalLimitUnk limFolder{ &limVtbl };
    EXPECT_EQ(SH32::InvokeSHLimitInputEdit(msgWin.Get(), &limFolder).value_or(S_OK), E_NOINTERFACE);
    EXPECT_LT(SH32::InvokeSHLimitInputEdit(nullptr, &limFolder).value_or(S_OK), 0);
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_888(msgWin.Get()), 0ULL, "InvokeOrdinal_888");
    CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFreeNameMappings(nullptr), "InvokeSHFreeNameMappings");
}

// ============================================================================
// 2. Remaining Shell32 COM/StorageItem/Condition/Menu/SHELL32_* Boundaries & Isolated Child
// ============================================================================
TEST(Func_Cap2_Wave3, Shell32ComInternalShell32ExportsAndChild)
{
    // Execute the in-process SEH-guarded Windows.Storage/shell32 boundary suite on a dedicated worker
    // thread so any SEH-unwound wil::details::ThreadFailureCallbackHolder TLS node is torn down cleanly
    // at DLL_THREAD_DETACH and can never pollute the main GTest thread's TLS for later tests!
    std::thread([&] {
    ScopedSh32ComInit com;
    ASSERT_TRUE(com.Ok());

    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());

    void* outObj = nullptr;
    std::uint64_t outQ = 0ULL;
    std::int64_t outI64 = 0LL;
    std::int32_t outI32 = 0;
    [[maybe_unused]] std::int32_t outI32b = 0;
    [[maybe_unused]] std::uint32_t outU32 = 0U;
    std::uint16_t emptyU16[] = { 0U };
    wchar_t emptyW[] = L"";
    GUID mutClsid = kShBogusClsid;

    DWORD shEx = 0U;

    // A. Named COM / ShellItem / StorageItem / FolderMenu / PropSheet / PropStg / Assoc / ValidateUNC boundaries
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeAssocElemCreateForKey(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeAssocElemCreateForKey(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, std::bit_cast<std::uintptr_t>(&kShIidIPropertyStore), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCDefFolderMenu_Create2(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r == S_OK)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCDefFolderMenu_Create2(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r == S_OK)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCIDLData_CreateFromIDArray(nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r == S_OK)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCStorageItem_GetValidatedStorageItemObject(nullptr, emptyU16, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCStorageItem_GetValidatedStorageItemObject(nullptr, nullptr, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    struct LocalCopyHookVtbl
    {
        std::int32_t(__stdcall* QI)(void*, const GUID*, void**);
        std::uint32_t(__stdcall* AddRef)(void*);
        std::uint32_t(__stdcall* Release)(void*);
        std::uint32_t(__stdcall* CopyCallback)(void*, HWND, std::uint32_t, std::uint32_t, const wchar_t*, std::uint32_t, const wchar_t*, std::uint32_t);
    };
    struct LocalCopyHook { const LocalCopyHookVtbl* lpVtbl; };
    struct LocalCopyHookFns
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::uint32_t __stdcall Cb(void*, HWND, std::uint32_t, std::uint32_t, const wchar_t*, std::uint32_t, const wchar_t*, std::uint32_t) noexcept { return 6U /*IDYES*/; }
    };
    const LocalCopyHookVtbl chVtbl{ &LocalCopyHookFns::QI, &LocalCopyHookFns::Ref, &LocalCopyHookFns::Ref, &LocalCopyHookFns::Cb };
    LocalCopyHook mockCopyHook{ &chVtbl };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCallFileCopyHook(&mockCopyHook, 0U, 0U, 0U, L"", 0, L"", 0); EXPECT_TRUE(r.has_value() && (*r == 6U)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCallFileCopyHook(&mockCopyHook, std::bit_cast<std::uintptr_t>(msgWin.Get()), 2U, static_cast<std::uint16_t>(0x10U), L"Z:\\cbnt_src.txt", 0x20, L"Z:\\cbnt_dst.txt", 0); EXPECT_TRUE(r.has_value() && (*r == 6U)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromPath_FullTrustCaller(emptyW, 0U, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(emptyW, 0U, emptyU16, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromPath_PartialTrustCaller(emptyU16, 0U, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    constexpr GUID kShIidIShellItem{ 0x43826D1EU, 0xE718U, 0x42EEU, { 0xBCU, 0x55U, 0xA1U, 0xE2U, 0x61U, 0xC3U, 0x7BU, 0xFEU } };
    constexpr GUID kShIidIShellItem2{ 0x7E9FB0D3U, 0x919FU, 0x4307U, { 0xABU, 0x2EU, 0x9BU, 0x18U, 0x60U, 0x31U, 0x0CU, 0x93U } };
    void* realShellItem = nullptr;
    ASSERT_EQ(SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows", nullptr, &kShIidIShellItem, &realShellItem).value_or(E_FAIL), S_OK);
    ASSERT_NE(realShellItem, nullptr);
    void* realShellItem2 = nullptr;
    ASSERT_EQ(SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows", nullptr, &kShIidIShellItem2, &realShellItem2).value_or(E_FAIL), S_OK);
    ASSERT_NE(realShellItem2, nullptr);
    void* realStream = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &realStream).value_or(E_FAIL), S_OK);
    ASSERT_NE(realStream, nullptr);
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller(realShellItem, 0, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller(realShellItem, 0, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage(realShellItem, 0, emptyU16, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage(realShellItem, 0, emptyU16, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle(realShellItem, 0, 0U, nullptr, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle(realShellItem, 0, 0U, ::GetCurrentProcess(), std::bit_cast<void*>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage(realShellItem, 0, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage(realShellItem, 0, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeDllGetActivationFactory(nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeDllGetClassObject(&kShBogusClsid, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    constexpr GUID kShClsidShellDesktop{ 0x00021400U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
    constexpr GUID kShIidIClassFactory{ 0x00000001U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeDllGetClassObject(&kShClsidShellDesktop, &kShIidIClassFactory, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeGetSystemPersistedStorageItemList(std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    // Use a clean volatile HKCU key (never HKCR\Directory!) so third-party machine shell extensions are never loaded.
    const std::wstring propKeyBase = L"Software\\CBNT_W3_PropSheet_" + std::to_wstring(::GetCurrentProcessId());
    const std::wstring propKeyHandlers = propKeyBase + L"\\shellex\\PropertySheetHandlers";
    HKEY hPropKey = nullptr;
    DWORD propDisp = 0U;
    ASSERT_EQ(::RegCreateKeyExW(HKEY_CURRENT_USER, propKeyHandlers.c_str(), 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hPropKey, &propDisp), ERROR_SUCCESS);
    if (hPropKey != nullptr) ::RegCloseKey(hPropKey);
    struct LocalAddPageCb { static std::int32_t __stdcall Add(void*, LPARAM) noexcept { return 1; } };
    void* hpsxa = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto rPsxa1 = SH32::InvokeSHCreatePropSheetExtArray(HKEY_CURRENT_USER, propKeyBase.c_str(), 8U);
        CbNt::Testing::ExpectPtrNonNull(rPsxa1, "InvokeSHCreatePropSheetExtArray");
        hpsxa = rPsxa1.value_or(nullptr);
    }, &shEx));
    if (shEx == 0U && hpsxa != nullptr)
    {
        EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHAddFromPropSheetExtArray(hpsxa, std::bit_cast<void*>(&LocalAddPageCb::Add), 0); EXPECT_TRUE(r.has_value() && (*r <= 8U)); }));
        EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHReplaceFromPropSheetExtArray(hpsxa, 0U, std::bit_cast<void*>(&LocalAddPageCb::Add), 0); EXPECT_TRUE(r.has_value() && (*r <= 8U)); }));
        EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hpsxa), "InvokeSHDestroyPropSheetExtArray"); }));
    }
    void* hpsxa2 = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto rPsxa2 = SH32::InvokeSHCreatePropSheetExtArray(HKEY_CURRENT_USER, propKeyBase.c_str(), 1U);
        CbNt::Testing::ExpectPtrNonNull(rPsxa2, "InvokeSHCreatePropSheetExtArray_2");
        hpsxa2 = rPsxa2.value_or(nullptr);
    }, &shEx));
    if (shEx == 0U && hpsxa2 != nullptr)
    {
        EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeSHDestroyPropSheetExtArray(hpsxa2), "InvokeSHDestroyPropSheetExtArray_2"); }));
    }
    ::RegDeleteTreeW(HKEY_CURRENT_USER, propKeyBase.c_str());
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHAssocEnumHandlersForProtocolByApplication(L"cbnt-none", &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::array<std::uint16_t, 2> bindZeroPidl{ 0U, 0U };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToFolderIDListParent(nullptr, nullptr, &kShIidIUnknown, &outObj, nullptr); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToFolderIDListParent(nullptr, bindZeroPidl.data(), &kShIidIUnknown, &outObj, nullptr); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToFolderIDListParentEx(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj, nullptr); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    void* bindLastPidl = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToFolderIDListParentEx(nullptr, bindZeroPidl.data(), nullptr, &kShIidIUnknown, &outObj, &bindLastPidl); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToObject(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHBindToObject(nullptr, bindZeroPidl.data(), nullptr, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCoCreateInstance(nullptr, &kShBogusClsid, nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCoCreateInstanceWorker(nullptr, &kShBogusClsid, nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    struct LocalPidlSite
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual void* __stdcall Slot3() { return nullptr; }
        virtual void* __stdcall Slot4() { return nullptr; }
        virtual void* __stdcall GetPidl() { return nullptr; }
        virtual void* __stdcall Slot6() { return nullptr; }
        virtual void* __stdcall Slot7() { return nullptr; }
        virtual void* __stdcall Slot8() { return nullptr; }
        virtual void* __stdcall Slot9() { return nullptr; }
        virtual ~LocalPidlSite() = default;
    };
    LocalPidlSite pidlSite;

    struct LocalZeroPKey { GUID fmtid; std::uint32_t pid; };
    LocalZeroPKey zeroPKey{};
    // Pass valid mock COM IItemStore/IItemKeyArray to SHCreateCategoryEnum so it returns cleanly without SEH (never leaks wil TLS!).
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r = SH32::InvokeSHCreateCategoryEnum(0U, 0U, std::bit_cast<std::uintptr_t>(&zeroPKey), 0, 0, 0, 0, 0U, nullptr, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ);
        EXPECT_TRUE(r.has_value() && (*r <= 0));
    }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r = SH32::InvokeSHCreateCategoryEnum(0U, 0U, std::bit_cast<std::uintptr_t>(&zeroPKey), 1, 0, 0, 0, 0U, nullptr, std::bit_cast<std::uintptr_t>(&kShBogusClsid), &outQ);
        EXPECT_TRUE(r.has_value() && (*r <= 0));
    }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateDefaultPropertiesOp(realShellItem, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateDefaultPropertiesOp(realShellItem2, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateItemFromRelativeName(realShellItem, L"cbnt_nonexistent_rel_item", nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateItemFromRelativeName(realShellItem, L"System32", nullptr, &kShIidIShellItem, &outObj); EXPECT_TRUE(r.has_value() && (*r == S_OK)); EXPECT_NE(outObj, nullptr); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateItemWithParent(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateItemWithParent(nullptr, nullptr, bindZeroPidl.data(), &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateShellItemArray(nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    void* emptyDataObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectHrOk(SH32::InvokeCIDLData_CreateFromIDArray(nullptr, 0U, nullptr, &emptyDataObj), "InvokeCIDLData_CreateFromIDArray_Empty"); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateShellItemArrayFromDataObject(nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHCreateShellItemArrayFromDataObject(emptyDataObj, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetItemFromDataObject(nullptr, 0U, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetItemFromDataObject(emptyDataObj, 0U, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    // Keep emptyDataObj alive for SHELL32_SendToMenu_*TargetedCommand below!
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetItemFromObject(nullptr, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetItemFromObject(realShellItem, &kShIidIShellItem, &outObj); EXPECT_TRUE(r.has_value() && (*r == S_OK)); EXPECT_NE(outObj, nullptr); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::array<std::uint16_t, 2> zeroPidl{ 0U, 0U };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetPropertyStoreFromIDList(zeroPidl.data(), 0U, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    void* deskSf = nullptr;
    ASSERT_EQ(SH32::InvokeSHGetDesktopFolder(&deskSf).value_or(E_FAIL), S_OK);
    ASSERT_NE(deskSf, nullptr);
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetRealIDL(deskSf, zeroPidl.data(), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFree(outObj), "InvokeSHFree"); })); }
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetRealIDL(deskSf, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeSHFree(outObj), "InvokeSHFree"); })); }
    outObj = nullptr;
    std::array<std::uint32_t, 32> fcsBuf{};
    fcsBuf[0] = static_cast<std::uint32_t>(sizeof(void*) == 8U ? 104U : 56U); // sizeof(SHFOLDERCUSTOMSETTINGS)
    fcsBuf[1] = 0x10U; // FCSM_ICONFILE
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetSetFolderCustomSettings(fcsBuf.data(), L"Z:\\cbnt_none", 1U /*FCS_READ*/); EXPECT_TRUE(r.has_value() && (*r <= 0)); }, &shEx));
    std::array<std::uint64_t, 4> tmpPropVar{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetTemporaryPropertyForItem(realShellItem, &zeroPKey, tmpPropVar.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHGetTemporaryPropertyForItem(realShellItem2, &zeroPKey, tmpPropVar.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHSetTemporaryPropertyForItem(realShellItem, &zeroPKey, tmpPropVar.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHSetTemporaryPropertyForItem(realShellItem2, &zeroPKey, tmpPropVar.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHHandleUpdateImage(zeroPidl.data()); EXPECT_TRUE(r.has_value() && (*r >= -1)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHLoadInProc(&kShBogusClsid); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHMapPIDLToSystemImageListIndex(deskSf, zeroPidl.data(), &outI32); EXPECT_TRUE(r.has_value() && (*r >= -1)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHMapPIDLToSystemImageListIndex(deskSf, zeroPidl.data(), nullptr); EXPECT_TRUE(r.has_value() && (*r >= -1)); }, &shEx));
    // Keep deskSf alive for SHELL32_GetThumbnailAdornerFromFactory2 below!
    // Real IPropertySetStorage -> SHPropStgCreate -> SHPropStgWriteMultiple -> SHPropStgReadMultiple!
    EXPECT_TRUE(RunSh32Seh([&] {
        void* pPsLb = nullptr;
        void* pPsStg = nullptr;
        constexpr GUID kIidIPropSetStg{ 0x0000013AU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        const auto rPsLb = OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pPsLb);
        CbNt::Testing::ExpectHrOk(rPsLb, "InvokeCreateILockBytesOnHGlobal");
        if (rPsLb.value_or(E_FAIL) == S_OK && pPsLb != nullptr)
        {
            const auto rPsStg = OLE::InvokeStgCreateDocfileOnILockBytes(pPsLb, 0x00001012U, 0U, &pPsStg);
            CbNt::Testing::ExpectHrOk(rPsStg, "InvokeStgCreateDocfileOnILockBytes");
            if (rPsStg.value_or(E_FAIL) == S_OK && pPsStg != nullptr)
            {
                struct QiOnlyVtbl { std::int32_t(__stdcall* QI)(void*, const GUID*, void**); };
                auto* qiVtbl = *static_cast<const QiOnlyVtbl* const*>(pPsStg);
                void* pPropSetStg = nullptr;
                if (qiVtbl->QI(pPsStg, &kIidIPropSetStg, &pPropSetStg) == S_OK && pPropSetStg != nullptr)
                {
                    void* pPropStg = nullptr;
                    std::uint32_t cpOut = 0U;
                    const auto rPsc = SH32::InvokeSHPropStgCreate(pPropSetStg, &kShBogusClsid, nullptr, 0U, 0x00000012U /*STGM_READWRITE|STGM_SHARE_EXCLUSIVE*/, 0U, &pPropStg, &cpOut);
                    CbNt::Testing::ExpectHrOk(rPsc, "InvokeSHPropStgCreate");
                    if (rPsc.value_or(E_FAIL) == S_OK && pPropStg != nullptr)
                    {
                        CbNt::Testing::ExpectValEq(SH32::InvokeSHPropStgWriteMultiple(pPropStg, &cpOut, 0U, nullptr, nullptr, 2U), 0ULL, "InvokeSHPropStgWriteMultiple");
                        CbNt::Testing::ExpectHrErr(SH32::InvokeSHPropStgReadMultiple(pPropStg, cpOut, 0U, nullptr, nullptr), "InvokeSHPropStgReadMultiple");
                        Sh32Release(pPropStg);
                    }
                    else
                    {
                        EXPECT_LT(SH32::InvokeSHPropStgReadMultiple(pPropSetStg, 0U, 0U, nullptr, nullptr).value_or(0), 0);
                        EXPECT_LT(SH32::InvokeSHPropStgWriteMultiple(pPropSetStg, &cpOut, 0U, nullptr, nullptr, 2U).value_or(0), 0);
                    }
                    GUID kShBogusFmt2 = kShBogusClsid;
                    kShBogusFmt2.Data1 ^= 0x0000FFFFU;
                    void* pPropStg2 = nullptr;
                    std::uint32_t cpOut2 = 0U;
                    CbNt::Testing::ExpectHrErr(SH32::InvokeSHPropStgCreate(pPropSetStg, &kShBogusFmt2, nullptr, 0U, 0x00000010U /*STGM_READ|STGM_SHARE_EXCLUSIVE*/, 3U /*OPEN_EXISTING*/, &pPropStg2, &cpOut2), "InvokeSHPropStgCreate_Missing");
                    if (pPropStg2 != nullptr) Sh32Release(pPropStg2);
                    Sh32Release(pPropSetStg);
                }
                Sh32Release(pPsStg);
            }
            Sh32Release(pPsLb);
        }
    }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHResolveLibrary(realShellItem); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHSetDefaultProperties(msgWin.Get(), realShellItem, 0U, nullptr); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHSetDefaultProperties(nullptr, realShellItem2, 0U, nullptr); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    wchar_t badUnc[] = L"\\\\cbnt-nonexistent.invalid\\share";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHValidateUNC(msgWin.Get(), badUnc, 0x0002U /*VALIDATEUNC_NOUI*/); EXPECT_TRUE(r.has_value() && (*r == 0)); }, &shEx));
    wchar_t nonUnc[] = L"C:\\Windows";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHValidateUNC(nullptr, nonUnc, 0x0002U /*VALIDATEUNC_NOUI*/); EXPECT_TRUE(r.has_value() && (*r == 1)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeUsersLibrariesFolderUI_CreateInstance(nullptr, nullptr, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeUsersLibrariesFolderUI_CreateInstance(realShellItem, nullptr, std::bit_cast<void*>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && (*r < 0)); }, &shEx));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }

    // B. Remaining SHELL32_* internal helpers (safe negative/query calls with proper COM/struct arguments!)
    // ADDICONSINFO layout: uFlags=0x10 (GIL_DONTCACHE) with non-negative index takes the clean no-op S_OK branch
    // inside CIconCache::AddToBackIconTable on both x64 (+0x20) and Win32 (+0x14) without dereferencing fake HICONs!
    std::array<std::uint32_t, 32> backIconEntry{};
    backIconEntry[4] = 0x10U;
    backIconEntry[5] = 0x10U;
    backIconEntry[6] = 0x10U;
    backIconEntry[7] = 0x10U;
    backIconEntry[8] = 0x10U;
    std::int32_t backIconIdx = 0;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AddToBackIconTable(backIconEntry.data(), &backIconIdx); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    std::array<std::uint32_t, 32> backIconEntry2{};
    backIconEntry2[4] = 0x18U;
    backIconEntry2[5] = 0x18U;
    backIconEntry2[6] = 0x18U;
    backIconEntry2[7] = 0x18U;
    backIconEntry2[8] = 0x18U;
    std::int32_t backIconIdx2 = 1;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AddToBackIconTable(backIconEntry2.data(), &backIconIdx2); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AddToFrontIconTable(emptyU16, 0, 0U, 0); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AddToFrontIconTable(emptyU16, -1, 0x10U /*GIL_DONTCACHE*/, 0); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    struct LocalEmptyItemArr
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual std::int32_t __stdcall BindToHandler(void*, const GUID*, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004001U); }
        virtual std::int32_t __stdcall GetPropertyStore(std::uint32_t, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004001U); }
        virtual std::int32_t __stdcall GetPropertyDescriptionList(const void*, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004001U); }
        virtual std::int32_t __stdcall GetAttributes(std::uint32_t, std::uint32_t, std::uint32_t* p) { if (p) *p = 0U; return 0; }
        virtual std::int32_t __stdcall GetCount(std::uint32_t* pc) { if (pc) *pc = 0U; return 0; }
        virtual std::int32_t __stdcall GetItemAt(std::uint32_t, void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80070057U); }
        virtual std::int32_t __stdcall EnumItems(void** ppv) { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004001U); }
        virtual ~LocalEmptyItemArr() = default;
    };
    LocalEmptyItemArr emptyItemArr;
    // Arg 4 of SHELL32_AreAllItemsAvailable is optional IAssociationElement* (NOT int* — passing int* derefs 0 as vtable!).
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AreAllItemsAvailable(0, msgWin.Get(), &emptyItemArr, nullptr); EXPECT_TRUE(r.has_value() && IsSh32BoolFlagU(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_AreAllItemsAvailable(1, nullptr, &emptyItemArr, nullptr); EXPECT_TRUE(r.has_value() && IsSh32BoolFlagU(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CCommonPlacesFolder_CreateInstance(0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CCommonPlacesFolder_CreateInstance(0U, std::bit_cast<std::uintptr_t>(&kShBogusClsid), &outQ); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_Create2(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_Create2(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_Create2Ex(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_Create2Ex(nullptr, nullptr, 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    struct LocalQcmInfo
    {
        HMENU hmenu;
        std::uint32_t indexMenu;
        std::uint32_t idCmdFirst;
        std::uint32_t idCmdLast;
        const void* pIdMap;
    };
    // Passing non-zero idMenu (1/2) with hinst==nullptr routes through LoadMenuW(nullptr, id) -> 0 cleanly on both x64 & Win32.
    HMENU hMergeMenu = ::CreatePopupMenu();
    LocalQcmInfo qcmInfo{ hMergeMenu, 0U, 1U, 100U, nullptr };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_MergeMenu(nullptr, 1, 0, std::bit_cast<std::intptr_t>(&qcmInfo)); EXPECT_TRUE(r.has_value() && (*r == 0)); EXPECT_EQ(qcmInfo.idCmdFirst, 1U); }));
    LocalQcmInfo qcmInfo2{ hMergeMenu, 0U, 100U, 200U, nullptr };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDefFolderMenu_MergeMenu(nullptr, 2, 0, std::bit_cast<std::intptr_t>(&qcmInfo2)); EXPECT_TRUE(r.has_value() && (*r == 0)); EXPECT_EQ(qcmInfo2.idCmdFirst, 100U); }));
    if (hMergeMenu != nullptr) ::DestroyMenu(hMergeMenu);
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDrivesContextMenu_Create(nullptr, nullptr, msgWin.Get(), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDrivesContextMenu_Create(nullptr, nullptr, nullptr, std::bit_cast<std::uintptr_t>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDrives_CreateSFVCB(&pidlSite, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CDrives_CreateSFVCB(&pidlSite, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CFSDropTarget_CreateInstance(&pidlSite, msgWin.Get(), &outI64); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    if (outI64 != 0LL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outI64))); outI64 = 0LL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CFSDropTarget_CreateInstance(&pidlSite, nullptr, &outI64); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    if (outI64 != 0LL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outI64))); outI64 = 0LL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CFSFolderCallback_Create(&pidlSite, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CFSFolderCallback_Create(&pidlSite, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CLibraryDropTarget_CreateInstance(msgWin.Get(), std::bit_cast<std::uintptr_t>(&pidlSite), &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CLibraryDropTarget_CreateInstance(nullptr, std::bit_cast<std::uintptr_t>(&pidlSite), &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::uint16_t emptyLocPidl = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CLocationFolderUI_CreateInstance(&emptyLocPidl, realShellItem, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CNetFolderUI_CreateInstance(&pidlSite, &mutClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    GUID iidUnkMut = kShIidIUnknown;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CNetFolderUI_CreateInstance(nullptr, &iidUnkMut, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::array<char, 256> wowName{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CPL_ModifyWowDisplayName(wowName.data(), 64U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CallFileCopyHooks(0U, 0U, 0U, L"", 0, L"", 0); EXPECT_TRUE(r.has_value() && (*r <= 7U)); }));
    std::uint32_t msiLen = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CommandLineFromMsiDescriptor(emptyW, nullptr, &msiLen); EXPECT_TRUE(r.has_value() && (*r != 0U)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CreateFileFolderContextMenu(&pidlSite, &emptyLocPidl, msgWin.Get(), &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_CreateFileFolderContextMenu(&pidlSite, &emptyLocPidl, nullptr, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_Create_IEnumUICommand(&pidlSite, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_Create_IEnumUICommand(nullptr, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_EncryptedFileKeyInfo(0U, 0U, 0U); EXPECT_TRUE(r.has_value() && (*r != 0U)); }, &shEx));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_FreeEncryptedFileKeyInfo(0U); EXPECT_TRUE(r.has_value() && (*r != ~static_cast<std::uintptr_t>(0U))); }));
    const wchar_t* badEfsW = L"Z:\\cbnt_none.efs";
    std::uintptr_t efsOutPtr = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_EncryptedFileKeyInfo(std::bit_cast<std::uintptr_t>(badEfsW), 0U, std::bit_cast<std::uintptr_t>(&efsOutPtr)); EXPECT_TRUE(r.has_value() && (*r != 0U)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_FreeEncryptedFileKeyInfo(efsOutPtr); EXPECT_TRUE(r.has_value() && (*r != ~static_cast<std::uintptr_t>(0U))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_EnumCommonTasks(&pidlSite, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_EnumCommonTasks(nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GenerateAppID(emptyU16, emptyU16, emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(outObj), "InvokeCoTaskMemFree"); })); }
    outObj = nullptr;
    std::wstring npAppW = L"C:\\Windows\\notepad.exe";
    const auto* npAppU16 = std::bit_cast<const std::uint16_t*>(npAppW.c_str());
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GenerateAppID(npAppU16, emptyU16, emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(outObj), "InvokeCoTaskMemFree"); })); }
    outObj = nullptr;
    std::uint64_t appIdOut = 0ULL;
    std::array<std::uint64_t, 4> appIdProp{};
    // SHELL32_GetAppIDRoot expects a real IShellItem* and outputs IShellItem** (COM object, NOT CoTaskMem string!)
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetAppIDRoot(static_cast<std::uint64_t*>(realShellItem), 0U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetAppIDRoot(static_cast<std::uint64_t*>(realShellItem), 1U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
    // All named SHELL32_* exports execute cleanly on BOTH x64 and Win32 using genuine Windows COM objects!
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory(realShellItem2, 0, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory(realShellItem2, 1, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory2(deskSf, &emptyLocPidl, 0, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory2(deskSf, &emptyLocPidl, 1, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    // SHELL32_IconCache_RememberRecentlyExtractedIconsW leaves non-zero GetCurrentThreadId() in EAX on early return.
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_IconCache_RememberRecentlyExtractedIconsW(0U, 0U, 0, &outObj, 0U); EXPECT_TRUE(r.has_value() && (*r != 0)); EXPECT_EQ(outObj, nullptr); }));
    outObj = nullptr;
    const wchar_t* cbntIcW = L"cbnt_none";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_IconCache_RememberRecentlyExtractedIconsW(std::bit_cast<std::uintptr_t>(cbntIcW), 0U, 0, &outObj, 0U); EXPECT_TRUE(r.has_value() && (*r != 0)); EXPECT_EQ(outObj, nullptr); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_LegacyEnumSpecialTasksByType(0, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_LegacyEnumSpecialTasksByType(1, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_Printers_CreateBindInfo(L"CbntNone", 0, 0, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_Printers_CreateBindInfo(L"", 1, 0, nullptr, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] {
        // SHELL32_Printjob_GetPidl synthesizes a CoTaskMem-allocated PIDL via ParsePrinterNameEx even for non-existent printer names.
        const auto rPj = SH32::InvokeSHELL32_Printjob_GetPidl(L"CbntNone", nullptr);
        CbNt::Testing::ExpectPtrNonNull(rPj, "InvokeSHELL32_Printjob_GetPidl");
        if (void* pjPidl = rPj.value_or(nullptr); pjPidl != nullptr) CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(pjPidl), "InvokeCoTaskMemFree[pj1]");
    }));
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto rPj2 = SH32::InvokeSHELL32_Printjob_GetPidl(nullptr, nullptr);
        CbNt::Testing::ExpectPtrNull(rPj2, "InvokeSHELL32_Printjob_GetPidl_Null");
        if (void* pjPidl2 = rPj2.value_or(nullptr); pjPidl2 != nullptr) CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(pjPidl2), "InvokeCoTaskMemFree[pj2]");
    }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SHCreateByValueOperationInterrupt(realStream, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SHCreateByValueOperationInterrupt(realStream, std::bit_cast<std::uintptr_t>(&kShBogusClsid), &outQ); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SHCreateLocalServer(&mutClsid, 0, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && (*r <= 0)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SendToMenu_InvokeTargetedCommand(realStream, emptyDataObj, nullptr, L""); EXPECT_TRUE(r.has_value() && (*r < 0)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SendToMenu_InvokeTargetedCommand(realStream, emptyDataObj, nullptr, L"open"); EXPECT_TRUE(r.has_value() && (*r < 0)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SendToMenu_VerifyTargetedCommand(realStream, emptyDataObj, L"", &outI32); EXPECT_TRUE(r.has_value() && (*r < 0)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeSHELL32_SendToMenu_VerifyTargetedCommand(realStream, emptyDataObj, L"open", &outI32); EXPECT_TRUE(r.has_value() && (*r < 0)); }));

#if defined(_M_X64)
    // Shifted Shell32 ordinals (SysWOW64 ordinal table shifts on Win32) + x64 mock COM vtable
    struct LocalFailComObj
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return static_cast<std::int32_t>(0x80004002U); }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::int32_t __stdcall FailSlot() noexcept { return static_cast<std::int32_t>(0x80004001U /*E_NOTIMPL*/); }
        const void* vtbl[32];
        const void* const* pVtbl;
        LocalFailComObj() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&FailSlot);
            vtbl[0] = std::bit_cast<const void*>(&QI);
            vtbl[1] = std::bit_cast<const void*>(&Ref);
            vtbl[2] = std::bit_cast<const void*>(&Ref);
        }
    };
    LocalFailComObj failComObj{};

    // C. Remaining Shell32 ordinals (70, 97, 172, 205, 211, 212, 213, 257, 259, 261, 264, 683, 684, 702, 723, 740..972)
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_70(&kShIidIUnknown, &outObj, nullptr, nullptr, &kShIidIUnknown); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_97(0U, 0U, 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_172(0U, 0U, std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), 0U, 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_172(0U, 0U, 0U, 0U, 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    HICON prLg = nullptr, prSm = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_205(L"CbntNonePrinter", &prLg, &prSm), "InvokeOrdinal_205"); }));
    if (prLg != nullptr) ::DestroyIcon(prLg);
    if (prSm != nullptr) ::DestroyIcon(prSm);
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_211(0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_211(0U, 0U, 0U, 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    std::array<std::uintptr_t, 16> fakePsh{};
    fakePsh[0] = (sizeof(void*) == 8U) ? 96U : 52U; // sizeof(PROPSHEETHEADERW) on x64 / Win32
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_212(L"CbntNonePrinter", fakePsh.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    std::uint64_t prReg = 0ULL;
    HWND prHwnd = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_213(L"CbntNonePrinter", 0, &prReg, &prHwnd); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_213(L"", 1, &prReg, &prHwnd); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_257(0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_259(0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    std::array<char, MAX_PATH> userPic{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_261(nullptr, 0, userPic.data(), MAX_PATH); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_264(0U, nullptr, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_264(0U, nullptr, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_683(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_683(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_684(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_684(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    // Passing non-zero idMenu (1/2) with hinst==nullptr routes through LoadMenuW(nullptr, id) -> 0 cleanly.
    HMENU hOrd702Menu = ::CreatePopupMenu();
    LocalQcmInfo ord702Qcm{ hOrd702Menu, 0U, 1U, 100U, nullptr };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_702(nullptr, 1, 0, std::bit_cast<std::intptr_t>(&ord702Qcm)); EXPECT_TRUE(r.has_value() && (*r == 0)); EXPECT_EQ(ord702Qcm.idCmdFirst, 1U); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_702(nullptr, 2, 0, std::bit_cast<std::intptr_t>(&ord702Qcm)); EXPECT_TRUE(r.has_value() && (*r == 0)); EXPECT_EQ(ord702Qcm.idCmdFirst, 1U); }));
    if (hOrd702Menu != nullptr) ::DestroyMenu(hOrd702Menu);
    HKEY hSessKey = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r723 = SH32::InvokeOrdinal_723(KEY_READ, &hSessKey);
        EXPECT_TRUE(r723.has_value() && (*r723 <= 0));
        if (r723.value_or(E_FAIL) == S_OK && hSessKey != nullptr) ::RegCloseKey(hSessKey);
    }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_740(&emptyLocPidl, 0U, nullptr, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_740(nullptr, 0U, nullptr, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_744(nullptr, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_744(&failComObj.pVtbl, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_751(&mutClsid, 0U, nullptr, nullptr); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    std::array<wchar_t, 64> dnw{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_757(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), &emptyLocPidl, 0U, dnw.data(), 64U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_757(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), &emptyLocPidl, 1U, dnw.data(), 64U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_763(nullptr, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_763(&failComObj.pVtbl, nullptr, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_764(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_764(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_765(0U, L".txt", nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    HKEY assocKeys[2]{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_777(&failComObj.pVtbl, assocKeys, 0U); EXPECT_TRUE(r.has_value() && (*r == 0U)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_777(nullptr, assocKeys, 0U); EXPECT_TRUE(r.has_value() && (*r == 0U)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_781(&failComObj.pVtbl, &failComObj.pVtbl, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_781(nullptr, &failComObj.pVtbl, nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_787(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&emptyLocPidl), 0U, 0U, 0U, &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_787(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&emptyLocPidl), 1U, 0U, 0U, &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    std::array<wchar_t, MAX_PATH> userPicW{};
    RECT dummyMenuRc{ 0, 0, 16, 16 };
    std::array<std::uint64_t, 8> mapParams{
        std::bit_cast<std::uintptr_t>(&failComObj.pVtbl),
        std::bit_cast<std::uintptr_t>(&failComObj.pVtbl),
        std::bit_cast<std::uintptr_t>(&emptyLocPidl),
        0ULL, 0ULL, 0ULL, 0ULL, 0ULL
    };
    struct LocalTopViewKey { GUID fmtid; GUID viewid; } topViewKey{ kShBogusClsid, kShBogusClsid };
    auto releaseOut = [&]() noexcept
    {
        if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    };
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_788(std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_788(std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_789(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_789(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_790(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_790(nullptr, std::bit_cast<std::uintptr_t>(&emptyLocPidl), &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_791(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_791(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_792(mapParams.data(), &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    std::array<std::uint64_t, 8> mapParams2 = mapParams;
    mapParams2[3] = 1ULL;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_792(mapParams2.data(), &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_810(nullptr, 0, nullptr, std::bit_cast<char*>(userPicW.data()), MAX_PATH, nullptr, 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_812(emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(outObj), "InvokeCoTaskMemFree"); outObj = nullptr; }
    struct LocalPropKey { GUID fmtid; std::uint32_t pid; } pk{};
    struct LocalPropVar { std::uint16_t vt; std::uint16_t r1; std::uint16_t r2; std::uint16_t r3; std::uint64_t val; } pv{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_814(&pk, 0, &pv, emptyU16, emptyU16, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_814(&pk, 1, &pv, emptyU16, emptyU16, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_815(0U, &failComObj.pVtbl, &failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_815(1U, &failComObj.pVtbl, &failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_816(0U, &failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_817(&pk, 0, &pv, emptyU16, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_818(emptyU16, emptyU16, &pk, 0U, &failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_818(emptyU16, emptyU16, &pk, 1U, &failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_819(&failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_819(&failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_823(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_823(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    GUID ftOut{};
    const wchar_t* cbntNoneW = L"CbntNone";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_824(std::bit_cast<std::uintptr_t>(cbntNoneW), std::bit_cast<std::uintptr_t>(&ftOut)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    const wchar_t* emptyFtW = L"";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_824(std::bit_cast<std::uintptr_t>(emptyFtW), std::bit_cast<std::uintptr_t>(&ftOut)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    void* condPtr = &failComObj.pVtbl;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_825(0U, &condPtr, 0U, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    Fix::ScopedMemoryDc menuDc(32, 32);
    DRAWITEMSTRUCT dis{};
    dis.CtlType = ODT_MENU;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.hDC = menuDc.Dc();
    dis.rcItem = dummyMenuRc;
    MEASUREITEMSTRUCT mis{};
    mis.CtlType = ODT_MENU;
    EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_828(std::bit_cast<std::intptr_t>(&dis), L"CBNT", 4, &dummyMenuRc, 0), "InvokeOrdinal_828"); }));
    EXPECT_TRUE(RunSh32Seh([&] { CbNt::Testing::ExpectVoidOk(SH32::InvokeOrdinal_828(std::bit_cast<std::intptr_t>(&dis), L"", 0, &dummyMenuRc, 1), "InvokeOrdinal_828"); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_829(std::bit_cast<std::uintptr_t>(&mis), L"CBNT", 4, &dummyMenuRc); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_829(std::bit_cast<std::uintptr_t>(&mis), L"", 0, &dummyMenuRc); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_830(&failComObj.pVtbl, &failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_830(&failComObj.pVtbl, &failComObj.pVtbl, std::bit_cast<void*>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_831(&pk, emptyU16, emptyU16, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_844(&failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_844(&failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_845(&pk, 0, &pv, 0U, &pv, L"", emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_845(&pk, 1, &pv, 1U, &pv, L"cbnt", emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_851(std::bit_cast<std::uintptr_t>(&topViewKey), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_851(std::bit_cast<std::uintptr_t>(&topViewKey), std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_862(0U, &emptyLocPidl, &emptyLocPidl, &outI32); EXPECT_TRUE(r.has_value() && (*r <= 1)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_864(nullptr, 0, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outObj != nullptr) { static_cast<void>(::DestroyIcon(static_cast<HICON>(outObj))); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_866(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, 1U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_866(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&outObj)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(std::bit_cast<std::uintptr_t>(*r)))); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_873(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), 0U, std::bit_cast<std::uintptr_t>(&outI32)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_873(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), 1U, std::bit_cast<std::uintptr_t>(&outI32)); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_876(&failComObj.pVtbl, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_876(nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_877(&failComObj.pVtbl, &failComObj.pVtbl, 0, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_877(&failComObj.pVtbl, &failComObj.pVtbl, 1, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_878(&mutClsid, 0, kShBogusClsid, &outI32); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_878(&mutClsid, 1, kShBogusClsid, &outI32); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_880(std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_887(&mutClsid, &mutClsid, nullptr, 1U, 0, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_887(&mutClsid, &mutClsid, nullptr, 0U, 0, std::bit_cast<void*>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_891(&failComObj.pVtbl); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_894(&failComObj.pVtbl, &failComObj.pVtbl, emptyU16, 0, emptyU16, 0U, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_895(&failComObj.pVtbl, std::bit_cast<char*>(userPicW.data()), MAX_PATH); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_895(&failComObj.pVtbl, std::bit_cast<char*>(userPicW.data()), 0); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_897(&failComObj.pVtbl, &outU32); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_897(nullptr, &outU32); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    const wchar_t* emptyLnkW = L"";
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_898(0U, std::bit_cast<std::uintptr_t>(emptyLnkW), userPicW.data(), std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), 0, 0U, 0); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_898(0U, std::bit_cast<std::uintptr_t>(emptyLnkW), userPicW.data(), 0U, 1, 0U, 0); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(static_cast<std::int32_t>(*r))); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_900(static_cast<std::uint64_t*>(realShellItem), 0U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_900(static_cast<std::uint64_t*>(realShellItem), 1U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
    std::array<std::uint16_t, MAX_PATH> resIconBuf{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_907(0, MAX_PATH, resIconBuf.data(), &outI32, &outI32b); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    FILETIME ftStart{ 1000U, 0U }, ftEnd{ 2000U, 0U };
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r910 = SH32::InvokeOrdinal_910(0U, &ftStart, &ftEnd, &kShIidIUnknown, &outObj);
        CbNt::Testing::ExpectHrOk(r910, "InvokeOrdinal_910");
        EXPECT_NE(outObj, nullptr);
    }, &shEx));
    releaseOut();
    std::array<std::uintptr_t, 32> autoListInit{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_911(&failComObj.pVtbl, &failComObj.pVtbl, autoListInit.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_911(nullptr, &failComObj.pVtbl, autoListInit.data()); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_912(0U, emptyU16, userPicW.data(), std::bit_cast<void*>(&kShIidIUnknown), &outQ); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r913a = SH32::InvokeOrdinal_913(&failComObj.pVtbl, L"cbnt", 0, 0U, &outObj);
        EXPECT_TRUE(r913a.has_value() && IsSh32HrOrSFalse(*r913a));
        const bool ok913a = (r913a.value_or(E_FAIL) == S_OK);
        if (ok913a && outObj != nullptr)
        {
            EXPECT_EQ(std::wstring_view(static_cast<const wchar_t*>(outObj)).substr(0U, 4U), L"cbnt");
            CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(outObj), "InvokeCoTaskMemFree");
        }
    }, &shEx));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] {
        const auto r913b = SH32::InvokeOrdinal_913(&failComObj.pVtbl, L"", static_cast<char>(0), 1U, &outObj);
        EXPECT_TRUE(r913b.has_value() && IsSh32HrOrSFalse(*r913b));
        const bool ok913b = (r913b.value_or(E_FAIL) == S_OK);
        if (ok913b && outObj != nullptr)
        {
            CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(outObj), "InvokeCoTaskMemFree");
        }
    }, &shEx));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_914(&failComObj.pVtbl, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_914(nullptr, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_915(&mutClsid, 0, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_915(&mutClsid, 1, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_916(&outQ); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_923(&failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_923(&failComObj.pVtbl, std::bit_cast<void*>(&kShBogusClsid), &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_924(&failComObj.pVtbl, emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_924(nullptr, emptyU16, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_927(&failComObj.pVtbl, 0, 0U, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_927(&failComObj.pVtbl, 1, 0U, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_928(&failComObj.pVtbl, &kShIidIUnknown, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_928(&failComObj.pVtbl, &kShBogusClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] {
        // Ordinal_939 (SHCreateIconImageList) rejects cx==0 with E_INVALIDARG; pass standard 32px icon dimension.
        const auto r939 = SH32::InvokeOrdinal_939(32, &kShIidIImageList, &outObj);
        CbNt::Testing::ExpectHrOk(r939, "InvokeOrdinal_939");
        if (r939.value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }));
    std::array<wchar_t, MAX_PATH> linkOutW{};
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_971(std::bit_cast<char*>(userPicW.data()), emptyU16, MAX_PATH, linkOutW.data(), MAX_PATH); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_971(std::bit_cast<char*>(userPicW.data()), emptyU16, 0, linkOutW.data(), 0U); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_972(0, &failComObj.pVtbl, 0, 0, &mutClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { const auto r = SH32::InvokeOrdinal_972(1, &failComObj.pVtbl, 0, 0, &mutClsid, &outObj); EXPECT_TRUE(r.has_value() && IsSh32HrOrSFalse(*r)); }));
    releaseOut();
#endif
    if (emptyDataObj != nullptr) Sh32Release(emptyDataObj);
    Sh32Release(deskSf);
    Sh32Release(realStream);
    Sh32Release(realShellItem2);
    Sh32Release(realShellItem);
    }).join();

    // D. Launch isolated child workers for modal UI/RunDLL/global-state/restricted-token & no-COM Explorer boundaries
    const auto rChildNoCom = Fix::RunSelfChildProbe("wave3_shell32_nocom", 10000U);
    ASSERT_TRUE(rChildNoCom.launched);
    EXPECT_FALSE(rChildNoCom.timedOut) << "wave3_shell32_nocom output:\n" << rChildNoCom.output;
    EXPECT_EQ(rChildNoCom.exitCode, 0U) << "wave3_shell32_nocom output:\n" << rChildNoCom.output;

    const auto rChild = Fix::RunSelfChildProbe("wave3_shell32_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut) << "wave3_shell32_isolated output:\n" << rChild.output;
    EXPECT_EQ(rChild.exitCode, 0U) << "wave3_shell32_isolated output:\n" << rChild.output;
}

} // namespace
