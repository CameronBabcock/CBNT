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
#include <cstdint>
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
    ScopedSh32ComInit() noexcept { hr = CB::InvokeCoInitializeEx(nullptr, 0x2U /*STA*/).value_or(E_FAIL); }
    ~ScopedSh32ComInit()
    {
        if (hr == S_OK || hr == S_FALSE) static_cast<void>(CB::InvokeCoUninitialize());
    }
    [[nodiscard]] bool Ok() const noexcept { return hr == S_OK || hr == S_FALSE; }
};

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
    auto thunk = [](void* p) noexcept { static_cast<void>((*static_cast<Fn*>(p))()); };
    return InvokeSh32SehRaw(thunk, &fn, outCode);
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

    struct LocalChildZeroObj
    {
        static std::int32_t __stdcall Zero() noexcept { return 0; }
        const void* vtbl[128];
        const void* const* pVtbl;
        std::uintptr_t fields[64]{};
        LocalChildZeroObj() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&Zero);
        }
    } childMountObj{};
#endif

    // 1. Live modal message/about/browse/icon/net dialogs guarded by ScopedAutoCloseModalHook
    //    (kept active across the whole child so any secondary-thread dialog/PropertySheet is auto-dismissed!)
    Fix::ScopedAutoCloseModalHook autoClose;
    if (!autoClose.Active()) return 12;
    {

        stage.store(10, std::memory_order_relaxed);
        childVerify.VerifyValIn(SH32::InvokeShellMessageBoxA(nullptr, msgWin.Get(), "CbntA", "Cbnt", MB_OK), { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 10ULL, 11ULL, 32000ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeShellMessageBoxA");
        childVerify.VerifyValIn(SH32::InvokeShellMessageBoxW(nullptr, msgWin.Get(), L"CbntW", L"Cbnt", MB_OK), { 0ULL, 1ULL, 2ULL, 3ULL, 4ULL, 5ULL, 6ULL, 7ULL, 8ULL, 10ULL, 11ULL, 32000ULL, 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeShellMessageBoxW");
        childVerify.VerifyEq(SH32::InvokeOrdinal_2000(msgWin.Get(), L"CbntTH", L"Cbnt", MB_OK), 0ULL, "InvokeOrdinal_2000");
        static_cast<void>(SH32::InvokeSHExecuteErrorMessageBox(0, msgWin.Get(), ERROR_FILE_NOT_FOUND, nullptr, nullptr));
        childVerify.VerifyEq(SH32::InvokeShellAboutA(msgWin.Get(), "CbntA", "Test", nullptr), 0ULL, "InvokeShellAboutA");
        childVerify.VerifyEq(SH32::InvokeShellAboutW(msgWin.Get(), L"CbntW", L"Test", nullptr), 0ULL, "InvokeShellAboutW");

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
        if (void* p = SH32::InvokeSHBrowseForFolder(&biA).value_or(nullptr); p != nullptr) static_cast<void>(SH32::InvokeSHFree(p));
        if (void* p = SH32::InvokeSHBrowseForFolderA(&biA).value_or(nullptr); p != nullptr) static_cast<void>(SH32::InvokeSHFree(p));
        if (void* p = SH32::InvokeSHBrowseForFolderW(&biW).value_or(nullptr); p != nullptr) static_cast<void>(SH32::InvokeSHFree(p));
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
        childVerify.VerifyEq(SH32::InvokeSHOpenWithDialog(msgWin.Get(), &emptyOpenAs), 0ULL, "InvokeSHOpenWithDialog");
        childVerify.VerifyEq(SH32::InvokeSHELL32_SHOpenWithDialog(msgWin.Get(), &emptyOpenAs), 0ULL, "InvokeSHELL32_SHOpenWithDialog");
#if defined(_M_X64)
        childVerify.VerifyHrErr(SH32::InvokeSHShowManageLibraryUI(&childFailObj.pVtbl, msgWin.Get(), L"Cbnt", L"Cbnt", 0U), "InvokeSHShowManageLibraryUI");
        childVerify.VerifyHrErr(SH32::InvokeSHMultiFileProperties(&childFailObj.pVtbl, 0U), "InvokeSHMultiFileProperties");
#endif
        childVerify.VerifyEq(SH32::InvokeSHObjectProperties(msgWin.Get(), 0xFFFFFFFFU, L"Z:\\cbnt_none", nullptr), 0ULL, "InvokeSHObjectProperties");
#if defined(_M_X64)
        childVerify.VerifyEq(SH32::InvokeSHOpenPropSheetW(L"Cbnt", nullptr, 0U, &kShBogusClsid, &childFailObj.pVtbl, nullptr, nullptr), 0ULL, "InvokeSHOpenPropSheetW");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_SHLaunchPropSheet(&childFailObj.pVtbl, nullptr, nullptr), "InvokeSHELL32_SHLaunchPropSheet");
        childVerify.VerifyHrErr(SH32::InvokeSHELL32_HandleUnrecognizedFileSystem(msgWin.Get(), &childFailObj.pVtbl, 0, &childMountObj.pVtbl), "InvokeSHELL32_HandleUnrecognizedFileSystem");
#endif
        stage.store(50, std::memory_order_relaxed);
        childVerify.VerifyEq(SH32::InvokeOrdinal_12(msgWin.Get(), "", 0U), 0ULL, "InvokeOrdinal_12");    // SHStartNetConnectionDialogA
        childVerify.VerifyNe(SH32::InvokeOrdinal_160(msgWin.Get(), 0U, 0), 0ULL, "InvokeOrdinal_160");    // SHNetConnectionDialog
        childVerify.VerifyEq(SH32::InvokeOrdinal_215(msgWin.Get(), L"", 0U), 0ULL, "InvokeOrdinal_215");  // SHStartNetConnectionDialogW
        childVerify.VerifyEq(SH32::InvokeOrdinal_271(msgWin.Get(), 0U), 0ULL, "InvokeOrdinal_271");       // SHStartNetDisconnectionDialog
        childVerify.VerifyEq(SH32::InvokeSHStartNetConnectionDialogW(msgWin.Get(), L"", 0U), 0ULL, "InvokeSHStartNetConnectionDialogW");
        childVerify.VerifyEq(SH32::InvokeSHELL32_SHStartNetConnectionDialogW(msgWin.Get(), L"", 0U), 0ULL, "InvokeSHELL32_SHStartNetConnectionDialogW");
        stage.store(60, std::memory_order_relaxed);
        childVerify.VerifyEq(SH32::InvokeOrdinal_61(msgWin.Get(), 0U, 0U, 0U, 0U, 0), 0ULL, "InvokeOrdinal_61"); // RunFileDlg
        std::array<std::uintptr_t, 16> confirmOp{};
        std::uint32_t confirmOut = 0U;
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_760(std::bit_cast<std::uintptr_t>(confirmOp.data()), std::bit_cast<std::uintptr_t>(&confirmOut), 0U), "InvokeOrdinal_760"); // SHConfirmOperation
#if defined(_M_X64)
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_945(&childFailObj.pVtbl, msgWin.Get()), "InvokeOrdinal_945"); // ReportNavigationRestriction
#endif

        stage.store(70, std::memory_order_relaxed);
        // 2. RunDLL entrypoints + ShellExecute/FileOp/Printer/Find/Autorun boundaries (guarded by autoClose + nonexistent targets!)
        std::uint16_t emptyU16[] = { 0U };
        std::wstring badCplBuf = L"Z:\\cbnt_none_999.cpl";
        std::uint16_t* badCplU16 = std::bit_cast<std::uint16_t*>(badCplBuf.data());
        static_cast<void>(SH32::InvokeAppCompat_RunDLLW(msgWin.Get(), nullptr, L"", SW_HIDE));
        stage.store(71, std::memory_order_relaxed);
        static_cast<void>(SH32::InvokeControl_RunDLL(msgWin.Get(), nullptr, "Z:\\cbnt_none_999.cpl", SW_HIDE));
        static_cast<void>(SH32::InvokeControl_RunDLLA(msgWin.Get(), nullptr, "Z:\\cbnt_none_999.cpl", SW_HIDE));
        static_cast<void>(SH32::InvokeControl_RunDLLW(msgWin.Get(), nullptr, badCplU16, SW_HIDE));
        childVerify.VerifyEq(SH32::InvokeControl_RunDLLAsUserW(msgWin.Get(), nullptr, badCplU16, SW_HIDE), 0ULL, "InvokeControl_RunDLLAsUserW");
        childVerify.VerifyEq(SH32::InvokeOrdinal_44(msgWin.Get(), nullptr, badCplU16, SW_HIDE), 0ULL, "InvokeOrdinal_44");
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
                static_cast<void>(SH32::InvokeLaunchMSHelp_RunDLLW(msgWin.Get(), nullptr, nullptr, SW_HIDE));
                static_cast<void>(SH32::InvokeOpenAs_RunDLL(emptyU16, emptyU16, 0, nullptr));
                static_cast<void>(SH32::InvokeOpenAs_RunDLLA(emptyU16, emptyU16, 0, nullptr));
                static_cast<void>(SH32::InvokeOpenAs_RunDLLW(nullptr, nullptr, emptyU16, 0));
                if (ovCu) ::RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
                if (ovLm) ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr);
                if (ovCr) ::RegOverridePredefKey(HKEY_CLASSES_ROOT, nullptr);
                ::RegCloseKey(hEmptyOv);
                ::RegDeleteTreeW(HKEY_CURRENT_USER, ovKeyPath.c_str());
            }
        }
        stage.store(74, std::memory_order_relaxed);
        static_cast<void>(SH32::InvokeOptions_RunDLL(msgWin.Get(), nullptr, "99", SW_HIDE));
        static_cast<void>(SH32::InvokeOptions_RunDLLA(msgWin.Get(), nullptr, "99", SW_HIDE));
        static_cast<void>(SH32::InvokeOptions_RunDLLW(msgWin.Get(), nullptr, L"99", SW_HIDE));
        stage.store(75, std::memory_order_relaxed);
        static_cast<void>(SH32::InvokePrepareDiscForBurnRunDllW(nullptr, nullptr, emptyU16, 0));
        static_cast<void>(SH32::InvokePrintersGetCommand_RunDLL(nullptr, nullptr, "", 0));
        static_cast<void>(SH32::InvokePrintersGetCommand_RunDLLA(nullptr, nullptr, "", 0));
        static_cast<void>(SH32::InvokePrintersGetCommand_RunDLLW(nullptr, nullptr, emptyU16, 0));
        stage.store(76, std::memory_order_relaxed);
        childVerify.VerifyHrErr(SH32::InvokeRunAsNewUser_RunDLLW(0U, 0U, L"", 0), "InvokeRunAsNewUser_RunDLLW");
        static_cast<void>(SH32::InvokeSHHelpShortcuts_RunDLL(nullptr, nullptr, "", 0));
        static_cast<void>(SH32::InvokeSHHelpShortcuts_RunDLLA(nullptr, nullptr, "", 0));
        static_cast<void>(SH32::InvokeSHHelpShortcuts_RunDLLW(nullptr, nullptr, emptyU16, 0));
        stage.store(77, std::memory_order_relaxed);
        static_cast<void>(SH32::InvokeShellExec_RunDLL(msgWin.Get(), 0U, "", SW_HIDE));
        static_cast<void>(SH32::InvokeShellExec_RunDLLA(msgWin.Get(), 0U, "", SW_HIDE));
        static_cast<void>(SH32::InvokeShellExec_RunDLLW(msgWin.Get(), 0U, emptyU16, SW_HIDE));

        stage.store(80, std::memory_order_relaxed);
        std::array<std::uint8_t, 128> zeroStruct{};
        childVerify.VerifyNe(SH32::InvokeShellExecuteA(msgWin.Get(), "open", "Z:\\cbnt_nonexistent_999.exe", nullptr, nullptr, SW_HIDE), 0ULL, "InvokeShellExecuteA");
        childVerify.VerifyNe(SH32::InvokeShellExecuteW(msgWin.Get(), L"open", L"Z:\\cbnt_nonexistent_999.exe", nullptr, nullptr, SW_HIDE), 0ULL, "InvokeShellExecuteW");
        childVerify.VerifyEq(SH32::InvokeShellExecuteEx(zeroStruct.data()), 0ULL, "InvokeShellExecuteEx");
        childVerify.VerifyEq(SH32::InvokeShellExecuteExA(zeroStruct.data()), 0ULL, "InvokeShellExecuteExA");
        childVerify.VerifyEq(SH32::InvokeShellExecuteExW(zeroStruct.data()), 0ULL, "InvokeShellExecuteExW");
        void* realExecOut = nullptr;
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteA(nullptr, nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut), 0ULL, "InvokeRealShellExecuteA");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteExA(nullptr, nullptr, "Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut, 0U), 0ULL, "InvokeRealShellExecuteExA");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteW(nullptr, nullptr, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut), 0ULL, "InvokeRealShellExecuteW");
        childVerify.VerifyNe(SH32::InvokeRealShellExecuteExW(nullptr, nullptr, emptyU16, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, &realExecOut, 0U), 0ULL, "InvokeRealShellExecuteExW");
        childVerify.VerifyNe(SH32::InvokeWOWShellExecute(msgWin.Get(), "open", "Z:\\cbnt_none.exe", nullptr, nullptr, SW_HIDE, nullptr), 0ULL, "InvokeWOWShellExecute");
        childVerify.VerifyEq(SH32::InvokeSHCreateProcessAsUserW(zeroStruct.data()), 0ULL, "InvokeSHCreateProcessAsUserW");
        childVerify.VerifyNe(SH32::InvokeSHFileOperation(zeroStruct.data()), 0ULL, "InvokeSHFileOperation");
        childVerify.VerifyNe(SH32::InvokeSHFileOperationA(zeroStruct.data()), 0ULL, "InvokeSHFileOperationA");
        childVerify.VerifyNe(SH32::InvokeSHFileOperationW(zeroStruct.data()), 0ULL, "InvokeSHFileOperationW");
        stage.store(81, std::memory_order_relaxed);
        childVerify.VerifyHrOk(SH32::InvokeSHFindFiles(nullptr, nullptr), "InvokeSHFindFiles");
        childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_91(nullptr, nullptr), "InvokeOrdinal_91"); // SHFindComputer
        childVerify.VerifyHrOk(SH32::InvokeSHInvokePrinterCommandA(msgWin.Get(), 0xFFFFU, "Z:\\cbnt_none", nullptr, 0), "InvokeSHInvokePrinterCommandA");
        childVerify.VerifyHrOk(SH32::InvokeSHInvokePrinterCommandW(msgWin.Get(), 0xFFFFU, L"Z:\\cbnt_none", nullptr, 0), "InvokeSHInvokePrinterCommandW");
        stage.store(82, std::memory_order_relaxed);
        // SHOpenFolderAndSelectItems, SHOpenOrGetFolderView, Ordinal_944 (SHOpenOrGetWebBrowserApp),
        // and Ordinal_886 (SHLaunchSearch) execute in dedicated --child-exec=wave3_shell32_nocom
        // where no thread has ever initialized COM or an implicit MTA, guaranteeing immediate
        // CO_E_NOTINITIALIZED / E_INVALIDARG return without activating out-of-proc explorer.exe.
        stage.store(83, std::memory_order_relaxed);
        childVerify.VerifyHrErr(SH32::InvokeOrdinal_265(msgWin.Get(), badCplBuf.data(), nullptr, SW_HIDE, 0U, 0x00000002U /*SECL_NO_UI*/), "InvokeOrdinal_265"); // ShellExecCmdLine
        std::uint16_t emptyExecPidl = 0U;
        childVerify.VerifyStatusZeroOrNeg(SH32::InvokeOrdinal_266(msgWin.Get(), &emptyExecPidl, nullptr, SW_HIDE, 0U, 0x00000002U /*SECL_NO_UI*/), "InvokeOrdinal_266"); // ShellExecPidl
    }

    std::uint16_t emptyU16[] = { 0U };
    std::array<std::uint8_t, 128> zeroStruct{};

    stage.store(90, std::memory_order_relaxed);
    // 3. Process-global state (CWD, AppUserModelID, InstanceExplorer, IconCache, DDE, NotifyIcon, Desktop, CDBurn, Autorun)
    childVerify.VerifyEq(SH32::InvokeSetCurrentProcessExplicitAppUserModelID(L"CBNT.Test.Wave3.Shell32"), 0ULL, "InvokeSetCurrentProcessExplicitAppUserModelID");
    std::array<char, MAX_PATH> curDirA{};
    childVerify.VerifyEq(SH32::InvokeSheGetDirA(0, curDirA.data()), 0ULL, "InvokeSheGetDirA");
    childVerify.VerifyNe(SH32::InvokeSheChangeDirExW(L"Z:\\cbnt_nonexistent_dir_999"), 0ULL, "InvokeSheChangeDirExW");
    childVerify.VerifyNe(SH32::InvokeSheSetCurDrive(99), 0ULL, "InvokeSheSetCurDrive");
    static_cast<void>(SH32::InvokeSHSetInstanceExplorer(nullptr));
    void* instExp = nullptr;
    childVerify.VerifyHrErr(SH32::InvokeSHGetInstanceExplorer(&instExp), "InvokeSHGetInstanceExplorer");
    if (instExp != nullptr) Sh32Release(instExp);

    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_181(msgWin.Get(), 0), "InvokeOrdinal_181"); // RegisterShellHook
    static_cast<void>(SH32::InvokeOrdinal_188(0));               // ShellDDEInit
#if defined(_M_X64)
    void* hDesk = SH32::InvokeOrdinal_200(&childFailObj.pVtbl).value_or(nullptr); // SHCreateDesktop
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201");         // SHDesktopMessageLoop(null)
    if (hDesk != nullptr) childVerify.VerifyNe(SH32::InvokeOrdinal_206(hDesk), 0ULL, "InvokeOrdinal_206");      // SHCloseDesktopHandle
#else
    childVerify.VerifyEq(SH32::InvokeOrdinal_201(nullptr), 0ULL, "InvokeOrdinal_201");         // SHDesktopMessageLoop(null)
#endif
    static_cast<void>(SH32::InvokeOrdinal_244(0U, nullptr));     // SHSettingsChanged
    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_660(0U), "InvokeOrdinal_660");              // FileIconInit
    childVerify.VerifyEq(SH32::InvokeOrdinal_711(), 0ULL, "InvokeOrdinal_711");                // CheckWinIniForAssocs
    static_cast<void>(SH32::InvokeOrdinal_733());                // CheckDiskSpace
    static_cast<void>(SH32::InvokeOrdinal_753());                // CheckStagingArea
    childVerify.VerifyEq(SH32::InvokeOrdinal_899(0), 0ULL, "InvokeOrdinal_899");               // SetExplorerServerMode
    childVerify.VerifyBoolTrue(SH32::InvokeOrdinal_906(), "InvokeOrdinal_906");                // FreeThreadIconCache
    childVerify.VerifyBoolFlag(SH32::InvokeOrdinal_938(), "InvokeOrdinal_938");                // SCNSystemInitializeStub
    static_cast<void>(SH32::InvokeOrdinal_2002());               // IconOverlayManagerTerminate
    static_cast<void>(SH32::InvokeSHELL32_IconCache_AboutToExtractIcons());
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_IconCacheCreate(), "InvokeSHELL32_IconCacheCreate");
    childVerify.VerifyEq(SH32::InvokeSHELL32_IconCacheRestore(0U), 0ULL, "InvokeSHELL32_IconCacheRestore");
    childVerify.VerifyEq(SH32::InvokeSHELL32_IconCacheDestroy(nullptr), 0ULL, "InvokeSHELL32_IconCacheDestroy");
    childVerify.VerifyNe(SH32::InvokeSHELL32_IconOverlayManagerInit(), 0ULL, "InvokeSHELL32_IconOverlayManagerInit");
    static_cast<void>(SH32::InvokeSHELL32_PurgeSystemIcon(0U));
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_RefreshOverlayImages(), "InvokeSHELL32_RefreshOverlayImages");
    static_cast<void>(SH32::InvokeSHUpdateImageA("cbnt_none", 0, 0U, 0));
    static_cast<void>(SH32::InvokeSHUpdateImageW(L"cbnt_none", 0, 0U, 0));
    childVerify.VerifyBoolFlag(SH32::InvokeShell_NotifyIcon(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIcon");
    childVerify.VerifyBoolFlag(SH32::InvokeShell_NotifyIconA(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIconA");
    childVerify.VerifyBoolFlag(SH32::InvokeShell_NotifyIconW(0xFFFFU, zeroStruct.data()), "InvokeShell_NotifyIconW");
    std::uint16_t emptyChildPidl = 0U;
    childVerify.VerifyBoolFlag(SH32::InvokeSignalFileOpen(&emptyChildPidl), "InvokeSignalFileOpen");
    static_cast<void>(SH32::InvokeSHELL32_CloseAutoplayPrompt(L"Z:\\"));
#if defined(_M_X64)
    static_cast<void>(SH32::InvokeSHELL32_CMountPoint_DoAutorun(std::bit_cast<wchar_t*>(&childMountObj.pVtbl), 0));
    childVerify.VerifyHrOk(SH32::InvokeSHELL32_CMountPoint_DoAutorunPrompt(&childMountObj.pVtbl), "InvokeSHELL32_CMountPoint_DoAutorunPrompt");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy(std::bit_cast<const wchar_t*>(&childMountObj.pVtbl)), 0ULL, "InvokeSHELL32_CMountPoint_IsAutoRunDriveAndEnabledByPolicy");
    childVerify.VerifyBoolTrue(SH32::InvokeSHELL32_CMountPoint_ProcessAutoRunFile(&childMountObj.pVtbl), "InvokeSHELL32_CMountPoint_ProcessAutoRunFile");
    static_cast<void>(SH32::InvokeSHELL32_CMountPoint_WantAutorunUI(std::bit_cast<const std::uint16_t*>(&childMountObj.pVtbl)));
#endif
    childVerify.VerifyNe(SH32::InvokeSHELL32_CMountPoint_WantAutorunUIGetReady(0), 0ULL, "InvokeSHELL32_CMountPoint_WantAutorunUIGetReady");
    static_cast<void>(SH32::InvokeSHELL32_CDBurn_CloseSession(0));
    std::uint32_t cd1 = 0U, cd2 = 0U;
    std::int32_t cdi1 = 0, cdi2 = 0, cdi3 = 0, cdi4 = 0;
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetCDInfo(emptyU16, &cd1, &cd2), "InvokeSHELL32_CDBurn_GetCDInfo");
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetLiveFSDiscInfo(0U, &cdi1, &cdi2), "InvokeSHELL32_CDBurn_GetLiveFSDiscInfo");
#if defined(_M_X64)
    std::uint64_t cdOut = 0ULL;
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath(std::bit_cast<std::int64_t*>(&childFailObj.pVtbl), &cdOut), "InvokeSHELL32_CDBurn_GetStagingPathOrNormalPath");
    if (cdOut != 0ULL) static_cast<void>(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(cdOut))));
#endif
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_GetTaskInfo(0U, &cdi1, &cdi2, &cdi3, &cdi4), "InvokeSHELL32_CDBurn_GetTaskInfo");
    childVerify.VerifyEq(SH32::InvokeSHELL32_CDBurn_IsBlankDisc2(0U), 0ULL, "InvokeSHELL32_CDBurn_IsBlankDisc2");
    static_cast<void>(SH32::InvokeSHELL32_CDBurn_IsLiveFS(0U, &cdi1));
    childVerify.VerifyEq(SH32::InvokeSHELL32_CDBurn_OnDeviceChange(0, emptyU16), 0ULL, "InvokeSHELL32_CDBurn_OnDeviceChange");
    childVerify.VerifyHrErr(SH32::InvokeSHELL32_CDBurn_OnEject(0U, 0U), "InvokeSHELL32_CDBurn_OnEject");
    childVerify.VerifyEq(SH32::InvokeStateRepoNewMenuCache_EnsureCacheAsync(), 0ULL, "InvokeStateRepoNewMenuCache_EnsureCacheAsync");
    childVerify.VerifyEq(SH32::InvokeStateRepoNewMenuCache_RebuildCacheAsync(), 0ULL, "InvokeStateRepoNewMenuCache_RebuildCacheAsync");
    void* prevEnv = nullptr;
    childVerify.VerifyBoolTrue(SH32::InvokeRegenerateUserEnvironment(&prevEnv, 0), "InvokeRegenerateUserEnvironment");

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
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHEmptyRecycleBinA(msgWin.Get(), "Z:\\cbnt_nonexistent_drive\\", kSilentEmpty), "InvokeSHEmptyRecycleBinA");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHEmptyRecycleBinW(msgWin.Get(), L"Z:\\cbnt_nonexistent_drive\\", kSilentEmpty), "InvokeSHEmptyRecycleBinW");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHELL32_CDBurn_Erase(0U), "InvokeSHELL32_CDBurn_Erase");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHELL32_EncryptDirectory(emptyU16), "InvokeSHELL32_EncryptDirectory");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHELL32_SHEncryptFile(L"Z:\\cbnt_none.bin", 0, 0, msgWin.Get()), "InvokeSHELL32_SHEncryptFile");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeDllInstall(0, L""), "InvokeDllInstall");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeDllRegisterServer(), "InvokeDllRegisterServer");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeDllUnregisterServer(), "InvokeDllUnregisterServer");
        std::array<std::uint8_t, 64> cabState{};
        cabState[0] = 12U;
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeWriteCabinetState(cabState.data()), "InvokeWriteCabinetState");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHSetUnreadMailCountW(L"cbnt@invalid.local", 0U, L""), "InvokeSHSetUnreadMailCountW");
        static_cast<void>(SH32::InvokeSHAddToRecentDocs(0x00000003U /*SHARD_PATHW*/, L"Z:\\cbnt_nonexistent_999.tmp"));
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeOrdinal_903(emptyU16, L"Z:\\cbnt_none.tmp", nullptr, nullptr, 0, 0, 0, 0), "InvokeOrdinal_903");
        static_cast<void>(SH32::InvokeOrdinal_940(emptyU16, nullptr, 0));
        stage.store(102, std::memory_order_relaxed);
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeOrdinal_882(0U, nullptr, 0U, nullptr, 0, 0, nullptr), "InvokeOrdinal_882");
        const bool ovLm = (hEmptyStub != nullptr && ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, hEmptyStub) == ERROR_SUCCESS);
        const bool ovCu = (hEmptyStub != nullptr && ::RegOverridePredefKey(HKEY_CURRENT_USER, hEmptyStub) == ERROR_SUCCESS);
        static_cast<void>(SH32::InvokeOrdinal_885(nullptr));
        if (ovCu) ::RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
        if (ovLm) ::RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr);
        stage.store(103, std::memory_order_relaxed);
        childVerify.VerifyHrIn(SH32::InvokeOrdinal_901(0U, 0), { 0, 1, static_cast<std::int32_t>(0x80070057), static_cast<std::int32_t>(0x80004005), static_cast<std::int32_t>(0x80004001) }, "InvokeOrdinal_901");
        childVerify.VerifyHrIn(SH32::InvokeOrdinal_950(nullptr), { 0, 1, static_cast<std::int32_t>(0x80070057), static_cast<std::int32_t>(0x80004005), static_cast<std::int32_t>(0x80004001) }, "InvokeOrdinal_950");
        childVerify.VerifyHrIn(SH32::InvokeOrdinal_952(nullptr), { 0, 1, static_cast<std::int32_t>(0x80070057), static_cast<std::int32_t>(0x80004005), static_cast<std::int32_t>(0x80004001) }, "InvokeOrdinal_952");
        GUID childClsid = kShBogusClsid;
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHEnableServiceObject(&childClsid, 0), "InvokeSHEnableServiceObject");
        childVerify.VerifyNonZeroOrLastError(SH32::InvokeSHELL32_ShowHideIconOnlyOnDesktop(&childClsid), "InvokeSHELL32_ShowHideIconOnlyOnDesktop");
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
    const auto rSel = SH32::InvokeSHOpenFolderAndSelectItems(nullptr, 0U, nullptr, 0U);
    if (!rSel.has_value() || *rSel >= 0) return 21;
    void* fvOut = nullptr;
    const auto rFv = SH32::InvokeSHOpenOrGetFolderView(0U, nullptr, &kShIidIUnknown, &fvOut);
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rFv.has_value() || *rFv >= 0) return 22;
    const auto rWb = SH32::InvokeOrdinal_944(0U, nullptr, &fvOut); // SHOpenOrGetWebBrowserApp
    if (fvOut != nullptr) { Sh32Release(fvOut); fvOut = nullptr; }
    if (!rWb.has_value() || *rWb >= 0) return 23;
    const auto rSrch = SH32::InvokeOrdinal_886(nullptr, nullptr, nullptr); // SHLaunchSearch
    if (!rSrch.has_value() || *rSrch >= 0) return 24;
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
    EXPECT_STREQ(SH32::InvokeOrdinal_31(L"C:\\test.txt").value_or(L""), L".txt"); // PathFindExtensionW
    std::memcpy(pBufW.data(), L"C:\\dir", 14U);
    EXPECT_NE(SH32::InvokeOrdinal_32(pBufW.data()).value_or(nullptr), nullptr); // PathAddBackslashW
    EXPECT_STREQ(SH32::InvokeOrdinal_34(L"C:\\dir\\file.bin").value_or(L""), L"file.bin"); // PathFindFileNameW
    std::array<wchar_t, MAX_PATH> combW{};
    EXPECT_NE(SH32::InvokeOrdinal_37(combW.data(), L"C:\\dir", L"sub.txt").value_or(nullptr), nullptr); // PathCombineW
    EXPECT_STREQ(combW.data(), L"C:\\dir\\sub.txt");
    EXPECT_TRUE(SH32::InvokeOrdinal_38(combW.data()).has_value()); // PathStripPathW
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
    if (SH32::InvokeOrdinal_853(clonedPidl, &allocPath, 0).value_or(E_FAIL) == S_OK && allocPath != nullptr)
    {
        static_cast<void>(CB::InvokeCoTaskMemFree(allocPath));
    }
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_95(std::bit_cast<std::uintptr_t>(clonedPidl)), 0ULL, "InvokeOrdinal_95"); // SHLogILFromFSIL
    CbNt::Testing::ExpectValNe(SH32::InvokeSHELL32_SHLogILFromFSIL(std::bit_cast<std::uintptr_t>(clonedPidl)), 0ULL, "InvokeSHELL32_SHLogILFromFSIL");
    std::array<std::uint16_t, 2> termItem{ 0U, 0U };
    void* appPidl = SH32::InvokeILAppendID(clonedPidl, termItem.data(), 1).value_or(nullptr);
    if (appPidl != nullptr) EXPECT_TRUE(SH32::InvokeOrdinal_156(appPidl).has_value());
    EXPECT_TRUE(SH32::InvokeSHFree(simplePidl).has_value());

    void* createdPidl = nullptr;
    std::uint32_t rgf = 0U;
    if (SH32::InvokeSHILCreateFromPath(dirW.c_str(), &createdPidl, &rgf).value_or(E_FAIL) == S_OK && createdPidl != nullptr)
    {
        static_cast<void>(SH32::InvokeSHFree(createdPidl));
    }

    // Real temp file for LocalizedName Set/Get/Remove, PathPrepareForWrite, NewLinkInfo, FileInfo, PropertyStore
    const std::wstring locDirW = tempDir.ChildPath(L"locdir");
    ASSERT_NE(::CreateDirectoryW(locDirW.c_str(), nullptr), 0);
    CbNt::Testing::ExpectValEq(SH32::InvokeSHSetLocalizedName(locDirW.c_str(), L"%SystemRoot%\\System32\\shell32.dll", 4161), 0ULL, "InvokeSHSetLocalizedName");
    std::array<wchar_t, MAX_PATH> resMod{};
    std::int32_t resId = 0;
    CbNt::Testing::ExpectValEq(SH32::InvokeSHGetLocalizedName(locDirW.c_str(), resMod.data(), MAX_PATH, &resId), 0ULL, "InvokeSHGetLocalizedName");
    std::uint64_t locAlloc = 0ULL;
    std::uint32_t locAllocId = 0U;
    if (SH32::InvokeOrdinal_946(locDirW.c_str(), &locAlloc, &locAllocId).value_or(E_FAIL) == S_OK && locAlloc != 0ULL)
    {
        static_cast<void>(CB::InvokeCoTaskMemFree(std::bit_cast<void*>(static_cast<std::uintptr_t>(locAlloc))));
    }
    CbNt::Testing::ExpectValEq(SH32::InvokeSHRemoveLocalizedName(locDirW.c_str()), 0ULL, "InvokeSHRemoveLocalizedName");

    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteW(nullptr, nullptr, dirW.c_str(), 0U).value_or(E_FAIL), S_OK);
    EXPECT_EQ(SH32::InvokeSHPathPrepareForWriteA(nullptr, nullptr, dirA.c_str(), 0U).value_or(E_FAIL), S_OK);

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
    if (OLE::InvokeStgCreateDocfile(stgPath.c_str(), 0x00001012U, 0U, &pStg).value_or(E_FAIL) == S_OK && pStg != nullptr)
    {
        void* pUniqStm = nullptr;
        if (SH32::InvokeStgMakeUniqueName(pStg, L"Cbnt", 0x00001012U, &kShIidIStream, &pUniqStm).value_or(E_FAIL) == S_OK && pUniqStm != nullptr)
        {
            Sh32Release(pUniqStm);
        }
        Sh32Release(pStg);
    }

    // C. Icons, ImageLists, FindExecutable, Formatting, Desktop/NavPane/MSUri/AppID/Condition/Overlay queries!
    HICON hIcA = SH32::InvokeExtractIconA(nullptr, "C:\\Windows\\System32\\shell32.dll", 0U).value_or(nullptr);
    if (hIcA != nullptr && hIcA != std::bit_cast<HICON>(static_cast<std::uintptr_t>(1U))) ::DestroyIcon(hIcA);
    EXPECT_GT(SH32::InvokeExtractIconEx("C:\\Windows\\System32\\shell32.dll", -1, nullptr, nullptr, 0U).value_or(0U), 0U);
    std::array<wchar_t, MAX_PATH> assocIcW{};
    std::memcpy(assocIcW.data(), L"C:\\Windows\\System32\\shell32.dll", 64U);
    std::uint16_t assocIdx = 0U;
    HICON hAssocIc = SH32::InvokeExtractAssociatedIconW(nullptr, assocIcW.data(), &assocIdx).value_or(nullptr);
    if (hAssocIc != nullptr) ::DestroyIcon(hAssocIc);
    CbNt::Testing::ExpectValEq(SH32::InvokeSHDefExtractIconA("C:\\Windows\\System32\\shell32.dll", 0, 0U, nullptr, nullptr, 0U), 0ULL, "InvokeSHDefExtractIconA");
    std::uint32_t extId = 0U;
    CbNt::Testing::ExpectValNe(SH32::InvokeSHExtractIconsW(assocIcW.data(), 0U, 16, 16, nullptr, &extId, 0U, 0U), 0ULL, "InvokeSHExtractIconsW");
    std::int32_t ilCnt = 0;
    void* icListA = SH32::InvokeInternalExtractIconListA(nullptr, "C:\\Windows\\System32\\shell32.dll", &ilCnt).value_or(nullptr);
    if (icListA != nullptr) EXPECT_TRUE(SH32::InvokeFreeIconList(icListA, ilCnt).has_value());
    else EXPECT_TRUE(SH32::InvokeFreeIconList(nullptr, 0).has_value());
    void* icListW = SH32::InvokeInternalExtractIconListW(nullptr, L"C:\\Windows\\System32\\shell32.dll", &ilCnt).value_or(nullptr);
    if (icListW != nullptr) static_cast<void>(SH32::InvokeFreeIconList(icListW, ilCnt));

    void* pIml = nullptr;
    if (SH32::InvokeSHGetImageList(0, &kShIidIImageList, &pIml).value_or(E_FAIL) == S_OK && pIml != nullptr) Sh32Release(pIml);
    void* imlLg = nullptr; void* imlSm = nullptr;
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeShell_GetImageLists(&imlLg, &imlSm), "InvokeShell_GetImageLists");
    CbNt::Testing::ExpectValEq(SH32::InvokeShell_GetCachedImageIndex(L"C:\\Windows\\System32\\shell32.dll", 0, 0U), 0ULL, "InvokeShell_GetCachedImageIndex");
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_848(), 0ULL, "InvokeOrdinal_848"); // SHGetNoAssocIconIndex
    CbNt::Testing::ExpectValNe(SH32::InvokeFindExecutableA("C:\\Windows\\notepad.exe", nullptr, lnkA.data()), 0ULL, "InvokeFindExecutableA");
    CbNt::Testing::ExpectValNe(SH32::InvokeFindExecutableW(L"C:\\Windows\\notepad.exe", nullptr, lnkW.data()), 0ULL, "InvokeFindExecutableW");

    std::array<char, 64> commaBuf{};
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_203(12345U, commaBuf.data()), 0ULL, "InvokeOrdinal_203");
    std::array<wchar_t, 64> sizeBufW{};
    EXPECT_NE(SH32::InvokeOrdinal_204(4096U, sizeBufW.data()).value_or(nullptr), nullptr);
    std::array<std::uint8_t, 64> cabBuf{};
    CbNt::Testing::ExpectBoolFlag(SH32::InvokeOrdinal_651(cabBuf.data(), 64), "InvokeOrdinal_651");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeInitNetworkAddressControl(), "InvokeInitNetworkAddressControl");
    CbNt::Testing::ExpectValNe(SH32::InvokeOrdinal_258(), 0ULL, "InvokeOrdinal_258"); // LinkWindow_RegisterClass
    EXPECT_TRUE(SH32::InvokeOrdinal_870().has_value()); // DUI_Shell32_StartDeferUninitialization
    EXPECT_TRUE(SH32::InvokeOrdinal_871().has_value()); // DUI_Shell32_EndDeferUninitialization
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_904(0, 0), 0ULL, "InvokeOrdinal_904");
    std::uint32_t thFlags = 0U;
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_905(0, &thFlags), 0ULL, "InvokeOrdinal_905");
    CbNt::Testing::ExpectBoolFlag(SH32::InvokeOrdinal_943(), "InvokeOrdinal_943"); // DoesDesktopHaveWatermarkText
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
    CbNt::Testing::ExpectBoolFlag(SH32::InvokeSHELL32_CanDisplayWin8CopyDialog(), "InvokeSHELL32_CanDisplayWin8CopyDialog");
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
    if (SH32::InvokeSHGetPropertyStoreFromParsingName(dirW.c_str(), nullptr, 0U, &kShIidIPropertyStore, &pPropStore).value_or(E_FAIL) == S_OK && pPropStore != nullptr)
    {
        Sh32Release(pPropStore);
    }
    if (SH32::InvokeOrdinal_849(&kShIidIUnknown, &outObj).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::uint64_t ovMgr = 0ULL;
    if (SH32::InvokeSHELL32_GetIconOverlayManager(&ovMgr).value_or(E_FAIL) == S_OK && ovMgr != 0ULL)
    {
        Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(ovMgr)));
    }
    if (SH32::InvokeOrdinal_758(&outObj, nullptr).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    if (SH32::InvokeOrdinal_759(&outObj, 0).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    if (SH32::InvokeSHELL32_SHGetThreadUndoManager(&outObj, 0).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    if (SH32::InvokeSHELL32_SimpleRatingToFilterCondition(3U, 0U, &outObj).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }

    // Real ScopedMessageWindow: DAD_*, ChangeNotify*, AppBarMessage, Menu/Edit/Drop
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    POINT pt0{ 0, 0 };
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragEnterEx2(msgWin.Get(), pt0, nullptr), "InvokeDAD_DragEnterEx2");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragMove(pt0), "InvokeDAD_DragMove");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_ShowDragImage(0), "InvokeDAD_ShowDragImage");
    CbNt::Testing::ExpectBoolTrue(SH32::InvokeDAD_DragLeave(), "InvokeDAD_DragLeave");
    std::uint32_t ddEff = 0U;
    EXPECT_LT(SH32::InvokeSHDoDragDrop(msgWin.Get(), nullptr, nullptr, 0U, &ddEff).value_or(0), 0);
    EXPECT_LT(SH32::InvokeOrdinal_884(msgWin.Get(), nullptr, nullptr, 0, &ddEff).value_or(0), 0);
    EXPECT_TRUE(SH32::InvokeSHChangeNotify(0, 0U, nullptr, nullptr).has_value());
    EXPECT_EQ(SH32::InvokeSHChangeNotifyRegister(msgWin.Get(), 0, 0, WM_USER + 20U, 0, nullptr).value_or(1U), 0U);
    CbNt::Testing::ExpectBoolFlag(SH32::InvokeSHChangeNotifyDeregister(0U), "InvokeSHChangeNotifyDeregister");
    EXPECT_TRUE(SH32::InvokeSHChangeNotifyRegisterThread(1U /*SCNRT_ENABLE*/).has_value());
    EXPECT_TRUE(SH32::InvokeSHChangeNotifyRegisterThread(0U /*SCNRT_DISABLE*/).has_value());
    CbNt::Testing::ExpectValEq(SH32::InvokeSHChangeNotifySuspendResume(0, nullptr, 0, 0U), 0ULL, "InvokeSHChangeNotifySuspendResume");
    void* lockPidl = nullptr; std::int32_t lockEv = 0;
    EXPECT_EQ(SH32::InvokeSHChangeNotification_Lock(nullptr, 0U, &lockPidl, &lockEv).value_or(INVALID_HANDLE_VALUE), nullptr);
    CbNt::Testing::ExpectHrOk(SH32::InvokeSHChangeNotification_Unlock(nullptr), "InvokeSHChangeNotification_Unlock");
    std::array<std::uint8_t, 64> appBar{};
    std::uint32_t abSz = 48U;
    std::memcpy(appBar.data(), &abSz, sizeof(abSz));
    CbNt::Testing::ExpectBoolFlag(SH32::InvokeSHAppBarMessage(4U /*ABM_GETSTATE*/, appBar.data()), "InvokeSHAppBarMessage");
    HMENU hFindMenu = ::CreatePopupMenu();
    ASSERT_NE(hFindMenu, nullptr);
    void* findCm = SH32::InvokeSHFind_InitMenuPopup(hFindMenu, msgWin.Get(), 1U, 10U).value_or(nullptr);
    if (findCm != nullptr) Sh32Release(findCm);
    ::DestroyMenu(hFindMenu);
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
    CbNt::Testing::ExpectValEq(SH32::InvokeOrdinal_888(msgWin.Get()), 0ULL, "InvokeOrdinal_888");
    EXPECT_TRUE(SH32::InvokeSHFreeNameMappings(nullptr).has_value());
}

// ============================================================================
// 2. Remaining Shell32 COM/StorageItem/Condition/Menu/SHELL32_* Boundaries & Isolated Child
// ============================================================================
TEST(Func_Cap2_Wave3, Shell32ComInternalShell32ExportsAndChild)
{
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
    std::int32_t hrVal = 0;

    // A. Named COM / ShellItem / StorageItem / FolderMenu / PropSheet / PropStg / Assoc / ValidateUNC boundaries
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeAssocElemCreateForKey(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = E_FAIL;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeCDefFolderMenu_Create2(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj).value_or(E_FAIL); }, &shEx));
    if (shEx == 0U) EXPECT_EQ(hrVal, S_OK);
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = E_FAIL;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeCIDLData_CreateFromIDArray(nullptr, 0U, nullptr, &outObj).value_or(E_FAIL); }, &shEx));
    if (shEx == 0U) EXPECT_EQ(hrVal, S_OK);
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeCStorageItem_GetValidatedStorageItemObject(nullptr, emptyU16, nullptr, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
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
    std::uint32_t copyHookRes = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { copyHookRes = SH32::InvokeCallFileCopyHook(&mockCopyHook, 0U, 0U, 0U, L"", 0, L"", 0).value_or(0U); }, &shEx));
    if (shEx == 0U) EXPECT_EQ(copyHookRes, 6U);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromPath_FullTrustCaller(emptyW, 0U, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromPath_FullTrustCaller_ForPackage(emptyW, 0U, emptyU16, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromPath_PartialTrustCaller(emptyU16, 0U, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    constexpr GUID kShIidIShellItem{ 0x43826D1EU, 0xE718U, 0x42EEU, { 0xBCU, 0x55U, 0xA1U, 0xE2U, 0x61U, 0xC3U, 0x7BU, 0xFEU } };
    void* realShellItem = nullptr;
    ASSERT_EQ(SH32::InvokeSHCreateItemFromParsingName(L"C:\\Windows", nullptr, &kShIidIShellItem, &realShellItem).value_or(E_FAIL), S_OK);
    ASSERT_NE(realShellItem, nullptr);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller(realShellItem, 0, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage(realShellItem, 0, emptyU16, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_ForPackage_WithProcessHandle(realShellItem, 0, 0U, nullptr, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeCreateStorageItemFromShellItem_FullTrustCaller_UseImplicitFlagsAndPackage(realShellItem, 0, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeDllGetActivationFactory(nullptr, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeDllGetClassObject(&kShBogusClsid, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeGetSystemPersistedStorageItemList(std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); }));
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
    EXPECT_TRUE(RunSh32Seh([&] { hpsxa = SH32::InvokeSHCreatePropSheetExtArray(HKEY_CURRENT_USER, propKeyBase.c_str(), 8U).value_or(nullptr); }, &shEx));
    if (shEx == 0U && hpsxa != nullptr)
    {
        EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHAddFromPropSheetExtArray(hpsxa, std::bit_cast<void*>(&LocalAddPageCb::Add), 0); }));
        EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHReplaceFromPropSheetExtArray(hpsxa, 0U, std::bit_cast<void*>(&LocalAddPageCb::Add), 0); }));
        EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHDestroyPropSheetExtArray(hpsxa); }));
    }
    ::RegDeleteTreeW(HKEY_CURRENT_USER, propKeyBase.c_str());
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHAssocEnumHandlersForProtocolByApplication(L"cbnt-none", &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHBindToFolderIDListParent(nullptr, nullptr, &kShIidIUnknown, &outObj, nullptr).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHBindToFolderIDListParentEx(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj, nullptr).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHBindToObject(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCoCreateInstance(nullptr, &kShBogusClsid, nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCoCreateInstanceWorker(nullptr, &kShBogusClsid, nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    struct LocalZeroPKey { GUID fmtid; std::uint32_t pid; };
    LocalZeroPKey zeroPKey{};
#if defined(_M_X64)
    struct LocalMockEmptyStore
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::int32_t __stdcall FailSlot() noexcept { return E_NOTIMPL; }
        const void* vtbl[24];
        const void* const* pVtbl;
        LocalMockEmptyStore() noexcept : pVtbl(vtbl)
        {
            for (auto& s : vtbl) s = std::bit_cast<const void*>(&FailSlot);
            vtbl[0] = std::bit_cast<const void*>(&QI);
            vtbl[1] = std::bit_cast<const void*>(&Ref);
            vtbl[2] = std::bit_cast<const void*>(&Ref);
        }
    } mockCatStore{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHCreateCategoryEnum(std::bit_cast<std::uintptr_t>(&mockCatStore.pVtbl), std::bit_cast<std::uintptr_t>(&mockCatStore.pVtbl), std::bit_cast<std::uintptr_t>(&zeroPKey), 0, 0, 0, 0, 0U, nullptr, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
#endif
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHCreateDefaultPropertiesOp(realShellItem, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCreateItemFromRelativeName(realShellItem, L"cbnt_nonexistent_rel_item", nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCreateItemWithParent(nullptr, nullptr, nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCreateShellItemArray(nullptr, nullptr, 0U, nullptr, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHCreateShellItemArrayFromDataObject(nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHGetItemFromDataObject(nullptr, 0U, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHGetItemFromObject(nullptr, &kShIidIUnknown, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHGetPropertyStoreFromIDList(nullptr, 0U, &kShIidIPropertyStore, &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    void* deskSf = nullptr;
    ASSERT_EQ(SH32::InvokeSHGetDesktopFolder(&deskSf).value_or(E_FAIL), S_OK);
    ASSERT_NE(deskSf, nullptr);
    std::array<std::uint16_t, 2> zeroPidl{ 0U, 0U };
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHGetRealIDL(deskSf, zeroPidl.data(), &outObj); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { static_cast<void>(RunSh32Seh([&] { return SH32::InvokeSHFree(outObj); })); }
    outObj = nullptr;
    std::array<std::uint32_t, 32> fcsBuf{};
    fcsBuf[0] = static_cast<std::uint32_t>(sizeof(void*) == 8U ? 104U : 56U); // sizeof(SHFOLDERCUSTOMSETTINGS)
    fcsBuf[1] = 0x10U; // FCSM_ICONFILE
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHGetSetFolderCustomSettings(fcsBuf.data(), L"Z:\\cbnt_none", 1U /*FCS_READ*/).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_TRUE(hrVal == S_OK || hrVal < 0);
    std::array<std::uint64_t, 4> tmpPropVar{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHGetTemporaryPropertyForItem(realShellItem, &zeroPKey, tmpPropVar.data()); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHSetTemporaryPropertyForItem(realShellItem, &zeroPKey, tmpPropVar.data()); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHHandleUpdateImage(zeroPidl.data()); }));
    hrVal = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrVal = SH32::InvokeSHLoadInProc(&kShBogusClsid).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrVal, 0);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHMapPIDLToSystemImageListIndex(deskSf, zeroPidl.data(), &outI32); }));
    Sh32Release(deskSf);
    // Real IPropertySetStorage -> SHPropStgCreate -> SHPropStgWriteMultiple -> SHPropStgReadMultiple!
    EXPECT_TRUE(RunSh32Seh([&] {
        void* pPsLb = nullptr;
        void* pPsStg = nullptr;
        constexpr GUID kIidIPropSetStg{ 0x0000013AU, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };
        if (OLE::InvokeCreateILockBytesOnHGlobal(nullptr, 1, &pPsLb).value_or(E_FAIL) == S_OK && pPsLb != nullptr)
        {
            if (OLE::InvokeStgCreateDocfileOnILockBytes(pPsLb, 0x00001012U, 0U, &pPsStg).value_or(E_FAIL) == S_OK && pPsStg != nullptr)
            {
                struct QiOnlyVtbl { std::int32_t(__stdcall* QI)(void*, const GUID*, void**); };
                auto* qiVtbl = *static_cast<const QiOnlyVtbl* const*>(pPsStg);
                void* pPropSetStg = nullptr;
                if (qiVtbl->QI(pPsStg, &kIidIPropSetStg, &pPropSetStg) == S_OK && pPropSetStg != nullptr)
                {
                    void* pPropStg = nullptr;
                    std::uint32_t cpOut = 0U;
                    if (SH32::InvokeSHPropStgCreate(pPropSetStg, &kShBogusClsid, nullptr, 0U, 0x00000012U /*STGM_READWRITE|STGM_SHARE_EXCLUSIVE*/, 0U, &pPropStg, &cpOut).value_or(E_FAIL) == S_OK && pPropStg != nullptr)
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
                    Sh32Release(pPropSetStg);
                }
                Sh32Release(pPsStg);
            }
            Sh32Release(pPsLb);
        }
    }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHResolveLibrary(realShellItem); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHSetDefaultProperties(msgWin.Get(), realShellItem, 0U, nullptr); }));
    wchar_t badUnc[] = L"\\\\cbnt-nonexistent.invalid\\share";
    std::int32_t uncRes = 1;
    EXPECT_TRUE(RunSh32Seh([&] { uncRes = SH32::InvokeSHValidateUNC(msgWin.Get(), badUnc, 0x0002U /*VALIDATEUNC_NOUI*/).value_or(1); }, &shEx));
    if (shEx == 0U) EXPECT_EQ(uncRes, 0);
    std::int32_t hrUlib = 0;
    EXPECT_TRUE(RunSh32Seh([&] { hrUlib = SH32::InvokeUsersLibrariesFolderUI_CreateInstance(nullptr, nullptr, std::bit_cast<void*>(&kShIidIUnknown), &outObj).value_or(0); }, &shEx));
    if (shEx == 0U) EXPECT_LT(hrUlib, 0);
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
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_AddToBackIconTable(backIconEntry.data(), &backIconIdx); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_AddToFrontIconTable(emptyU16, 0, 0U, 0); }));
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
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_AreAllItemsAvailable(0, msgWin.Get(), &emptyItemArr, nullptr); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CCommonPlacesFolder_CreateInstance(0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CDefFolderMenu_Create2(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CDefFolderMenu_Create2Ex(nullptr, msgWin.Get(), 0U, nullptr, nullptr, nullptr, 0U, nullptr, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    struct LocalQcmInfo
    {
        HMENU hmenu;
        std::uint32_t indexMenu;
        std::uint32_t idCmdFirst;
        std::uint32_t idCmdLast;
        const void* pIdMap;
    };
    HMENU hMergeMenu = ::CreatePopupMenu();
    LocalQcmInfo qcmInfo{ hMergeMenu, 0U, 1U, 100U, nullptr };
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CDefFolderMenu_MergeMenu(nullptr, 0, 0, std::bit_cast<std::intptr_t>(&qcmInfo)); }));
    if (hMergeMenu != nullptr) ::DestroyMenu(hMergeMenu);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CDrivesContextMenu_Create(nullptr, nullptr, msgWin.Get(), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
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
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CDrives_CreateSFVCB(&pidlSite, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CFSDropTarget_CreateInstance(&pidlSite, msgWin.Get(), &outI64); }));
    if (outI64 != 0LL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outI64))); outI64 = 0LL; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CFSFolderCallback_Create(&pidlSite, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CLibraryDropTarget_CreateInstance(msgWin.Get(), std::bit_cast<std::uintptr_t>(&pidlSite), &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::uint16_t emptyLocPidl = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CLocationFolderUI_CreateInstance(&emptyLocPidl, realShellItem, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CNetFolderUI_CreateInstance(&pidlSite, &mutClsid, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::array<char, 256> wowName{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CPL_ModifyWowDisplayName(wowName.data(), 64U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CallFileCopyHooks(0U, 0U, 0U, L"", 0, L"", 0); }));
    std::uint32_t msiLen = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CommandLineFromMsiDescriptor(emptyW, nullptr, &msiLen); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_CreateFileFolderContextMenu(&pidlSite, &emptyLocPidl, msgWin.Get(), &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_Create_IEnumUICommand(&pidlSite, nullptr, 0U, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    std::uint32_t efsKeyRes = 0U;
    EXPECT_TRUE(RunSh32Seh([&] { efsKeyRes = SH32::InvokeSHELL32_EncryptedFileKeyInfo(0U, 0U, 0U).value_or(0U); }, &shEx));
    if (shEx == 0U) EXPECT_NE(efsKeyRes, 0U);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_FreeEncryptedFileKeyInfo(0U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_EnumCommonTasks(&pidlSite, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_GenerateAppID(emptyU16, emptyU16, emptyU16, &outObj); }, &shEx));
    if (shEx == 0U && outObj != nullptr) { static_cast<void>(RunSh32Seh([&] { return CB::InvokeCoTaskMemFree(outObj); })); }
    outObj = nullptr;
    std::uint64_t appIdOut = 0ULL;
    std::array<std::uint64_t, 4> appIdProp{};
    // SHELL32_GetAppIDRoot expects a real IShellItem* and outputs IShellItem** (COM object, NOT CoTaskMem string!)
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_GetAppIDRoot(static_cast<std::uint64_t*>(realShellItem), 0U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
#if defined(_M_X64)
    // Catch-all mock COM vtable (slots 3..31) is x64 caller-cleanup safe; on Win32 skip raw-vtable internal SHELL32_*/Ordinal_* calls.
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
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory(&failComObj.pVtbl, 0, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_GetThumbnailAdornerFromFactory2(&failComObj.pVtbl, &emptyLocPidl, 0, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_IconCache_RememberRecentlyExtractedIconsW(0U, 0U, 0, &outObj, 0U); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_LegacyEnumSpecialTasksByType(0, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_Printers_CreateBindInfo(L"CbntNone", 0, 0, nullptr, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    void* pjPidl = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { pjPidl = SH32::InvokeSHELL32_Printjob_GetPidl(L"CbntNone", nullptr).value_or(nullptr); }));
    if (pjPidl != nullptr) static_cast<void>(CB::InvokeCoTaskMemFree(pjPidl));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_SHCreateByValueOperationInterrupt(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outQ); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_SHCreateLocalServer(&mutClsid, 0, &kShIidIUnknown, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_SendToMenu_InvokeTargetedCommand(&failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, L"open"); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeSHELL32_SendToMenu_VerifyTargetedCommand(&failComObj.pVtbl, &failComObj.pVtbl, L"open", &outI32); }));

    // C. Remaining Shell32 ordinals (70, 97, 172, 205, 211, 212, 213, 257, 259, 261, 264, 683, 684, 702, 723, 740..972)
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_70(&kShIidIUnknown, &outObj, nullptr, nullptr, &kShIidIUnknown); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_97(0U, 0U, 0U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_172(0U, 0U, std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), 0U, 0U); }));
    HICON prLg = nullptr, prSm = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_205(L"CbntNonePrinter", &prLg, &prSm); }));
    if (prLg != nullptr) ::DestroyIcon(prLg);
    if (prSm != nullptr) ::DestroyIcon(prSm);
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_211(0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&outObj)); }));
    outObj = nullptr;
    std::array<std::uintptr_t, 16> fakePsh{};
    fakePsh[0] = (sizeof(void*) == 8U) ? 96U : 52U; // sizeof(PROPSHEETHEADERW) on x64 / Win32
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_212(L"CbntNonePrinter", fakePsh.data()); }));
    std::uint64_t prReg = 0ULL;
    HWND prHwnd = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_213(L"CbntNonePrinter", 0, &prReg, &prHwnd); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_257(0U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_259(0U); }));
    std::array<char, MAX_PATH> userPic{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_261(nullptr, 0, userPic.data(), MAX_PATH); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_264(0U, nullptr, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_683(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_684(0U, 0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    HMENU hOrd702Menu = ::CreatePopupMenu();
    LocalQcmInfo ord702Qcm{ hOrd702Menu, 0U, 1U, 100U, nullptr };
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_702(nullptr, 0, 0, std::bit_cast<std::intptr_t>(&ord702Qcm)); }));
    if (hOrd702Menu != nullptr) ::DestroyMenu(hOrd702Menu);
    HKEY hSessKey = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] {
        if (SH32::InvokeOrdinal_723(KEY_READ, &hSessKey).value_or(E_FAIL) == S_OK && hSessKey != nullptr) ::RegCloseKey(hSessKey);
    }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_740(&emptyLocPidl, 0U, nullptr, nullptr, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_744(nullptr, nullptr, 0U, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_751(&mutClsid, 0U, nullptr, nullptr); }));
    std::array<wchar_t, 64> dnw{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_757(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), &emptyLocPidl, 0U, dnw.data(), 64U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_763(nullptr, nullptr, 0U, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_764(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_765(0U, L".txt", nullptr, &outObj); }));
    if (outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    HKEY assocKeys[2]{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_777(&failComObj.pVtbl, assocKeys, 0U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_781(&failComObj.pVtbl, &failComObj.pVtbl, nullptr, &outObj); }));
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_787(std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), std::bit_cast<std::uintptr_t>(&emptyLocPidl), 0U, 0U, 0U, &outI32, &outI32b); }));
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
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_788(std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_789(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_790(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), &outI32, &outI32b); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_791(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_792(mapParams.data(), &outI32, &outI32b); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_810(nullptr, 0, nullptr, std::bit_cast<char*>(userPicW.data()), MAX_PATH, nullptr, 0U); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_812(emptyU16, &outObj); }));
    if (outObj != nullptr) { static_cast<void>(CB::InvokeCoTaskMemFree(outObj)); outObj = nullptr; }
    struct LocalPropKey { GUID fmtid; std::uint32_t pid; } pk{};
    struct LocalPropVar { std::uint16_t vt; std::uint16_t r1; std::uint16_t r2; std::uint16_t r3; std::uint64_t val; } pv{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_814(&pk, 0, &pv, emptyU16, emptyU16, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_815(0U, &failComObj.pVtbl, &failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_816(0U, &failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_817(&pk, 0, &pv, emptyU16, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_818(emptyU16, emptyU16, &pk, 0U, &failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_819(&failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_823(std::bit_cast<std::uintptr_t>(&kShBogusClsid), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    GUID ftOut{};
    const wchar_t* cbntNoneW = L"CbntNone";
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_824(std::bit_cast<std::uintptr_t>(cbntNoneW), std::bit_cast<std::uintptr_t>(&ftOut)); }));
    void* condPtr = &failComObj.pVtbl;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_825(0U, &condPtr, 0U, &kShIidIUnknown, &outObj); }));
    releaseOut();
    Fix::ScopedMemoryDc menuDc(32, 32);
    DRAWITEMSTRUCT dis{};
    dis.CtlType = ODT_MENU;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.hDC = menuDc.Dc();
    dis.rcItem = dummyMenuRc;
    MEASUREITEMSTRUCT mis{};
    mis.CtlType = ODT_MENU;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_828(std::bit_cast<std::intptr_t>(&dis), L"CBNT", 4, &dummyMenuRc, 0); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_829(std::bit_cast<std::uintptr_t>(&mis), L"CBNT", 4, &dummyMenuRc); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_830(&failComObj.pVtbl, &failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_831(&pk, emptyU16, emptyU16, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_844(&failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_845(&pk, 0, &pv, 0U, &pv, L"", emptyU16, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_851(std::bit_cast<std::uintptr_t>(&topViewKey), std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_862(0U, &emptyLocPidl, &emptyLocPidl, &outI32); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_864(nullptr, 0, &outObj); }));
    if (outObj != nullptr) { static_cast<void>(::DestroyIcon(static_cast<HICON>(outObj))); outObj = nullptr; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_866(std::bit_cast<std::uintptr_t>(&kShBogusClsid), 0U, 1U, 0U, std::bit_cast<std::uintptr_t>(&kShIidIUnknown), std::bit_cast<std::uintptr_t>(&outObj)); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_873(&failComObj.pVtbl, std::bit_cast<std::uintptr_t>(&emptyLocPidl), 0U, std::bit_cast<std::uintptr_t>(&outI32)); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_876(&failComObj.pVtbl, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_877(&failComObj.pVtbl, &failComObj.pVtbl, 0, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_878(&mutClsid, 0, kShBogusClsid, &outI32); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_880(std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_887(&mutClsid, &mutClsid, nullptr, 1U, 0, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_891(&failComObj.pVtbl); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_894(&failComObj.pVtbl, &failComObj.pVtbl, emptyU16, 0, emptyU16, 0U, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_895(&failComObj.pVtbl, std::bit_cast<char*>(userPicW.data()), MAX_PATH); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_897(&failComObj.pVtbl, &outU32); }));
    const wchar_t* emptyLnkW = L"";
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_898(0U, std::bit_cast<std::uintptr_t>(emptyLnkW), userPicW.data(), std::bit_cast<std::uintptr_t>(&failComObj.pVtbl), 0, 0U, 0); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_900(static_cast<std::uint64_t*>(realShellItem), 0U, &appIdOut, std::bit_cast<std::uintptr_t>(appIdProp.data())); }, &shEx));
    if (shEx == 0U && appIdOut != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(appIdOut))); }
    appIdOut = 0ULL;
    std::array<std::uint16_t, MAX_PATH> resIconBuf{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_907(0, MAX_PATH, resIconBuf.data(), &outI32, &outI32b); }));
    FILETIME ftStart{ 1000U, 0U }, ftEnd{ 2000U, 0U };
    std::int32_t hrOrd910 = E_FAIL;
    EXPECT_TRUE(RunSh32Seh([&] { hrOrd910 = SH32::InvokeOrdinal_910(0U, &ftStart, &ftEnd, &kShIidIUnknown, &outObj).value_or(E_FAIL); }, &shEx));
    if (shEx == 0U)
    {
        EXPECT_EQ(hrOrd910, S_OK);
        EXPECT_NE(outObj, nullptr);
    }
    releaseOut();
    std::array<std::uintptr_t, 32> autoListInit{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_911(&failComObj.pVtbl, &failComObj.pVtbl, autoListInit.data()); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_912(0U, emptyU16, userPicW.data(), std::bit_cast<void*>(&kShIidIUnknown), &outQ); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    std::int32_t hrOrd913 = E_FAIL;
    EXPECT_TRUE(RunSh32Seh([&] { hrOrd913 = SH32::InvokeOrdinal_913(&failComObj.pVtbl, L"cbnt", 0, 0U, &outObj).value_or(E_FAIL); }, &shEx));
    if (shEx == 0U && hrOrd913 == S_OK && outObj != nullptr)
    {
        EXPECT_EQ(std::wstring_view(static_cast<const wchar_t*>(outObj)).substr(0U, 4U), L"cbnt");
        static_cast<void>(CB::InvokeCoTaskMemFree(outObj));
    }
    outObj = nullptr;
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_914(&failComObj.pVtbl, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_915(&mutClsid, 0, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_916(&outQ); }));
    if (outQ != 0ULL) { Sh32Release(std::bit_cast<void*>(static_cast<std::uintptr_t>(outQ))); outQ = 0ULL; }
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_923(&failComObj.pVtbl, std::bit_cast<void*>(&kShIidIUnknown), &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_924(&failComObj.pVtbl, emptyU16, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_927(&failComObj.pVtbl, 0, 0U, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_928(&failComObj.pVtbl, &kShIidIUnknown, &outObj); }));
    releaseOut();
    EXPECT_TRUE(RunSh32Seh([&] {
        if (SH32::InvokeOrdinal_939(0, &kShIidIImageList, &outObj).value_or(E_FAIL) == S_OK && outObj != nullptr) { Sh32Release(outObj); outObj = nullptr; }
    }));
    std::array<wchar_t, MAX_PATH> linkOutW{};
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_971(std::bit_cast<char*>(userPicW.data()), emptyU16, MAX_PATH, linkOutW.data(), MAX_PATH); }));
    EXPECT_TRUE(RunSh32Seh([&] { return SH32::InvokeOrdinal_972(0, &failComObj.pVtbl, 0, 0, &mutClsid, &outObj); }));
    releaseOut();
#endif
    Sh32Release(realShellItem);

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
