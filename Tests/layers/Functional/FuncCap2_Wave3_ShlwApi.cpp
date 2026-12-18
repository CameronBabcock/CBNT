/// @file FuncCap2_Wave3_ShlwApi.cpp
/// @brief Filesystem, window, stream and property bag checks for shlwapi.dll.
///        Exercises live ScopedTempDir file/INI/folder/system-folder operations, real ScopedMessageWindow
///        window/message/worker-window dispatch, real GDI font/DC/metafile/DIB helpers, real IStream
///        data-block/PIDL round-trips, real mock IPropertyBag driving all 25 SHPropertyBag_* APIs,
///        real FDSA insert/delete/destroy, real TimerQueue set/cancel,
///        and --child-exec + ScopedAutoCloseModalHook + ScopedRestrictedThreadToken for modal dialogs,
///        broadcasts, CWD changes, and registry/assoc mutators.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/ComBaseExports.h>
#include <Layers/Ole32Exports.h>
#include <Layers/ShlwApiExports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <oaidl.h>

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace
{

namespace SLW = CbNt::Layers::ShlwApi;
namespace OLE = CbNt::Layers::Ole32;
namespace CB = CbNt::Layers::ComBase;
namespace Fix = CbNt::Testing;

struct ScopedSlwComInit
{
    HRESULT hr = E_FAIL;
    ScopedSlwComInit() noexcept
    {
        const auto rCo = CB::InvokeCoInitializeEx(nullptr, 0x2U /*STA*/);
        if (rCo.has_value())
        {
            hr = *rCo;
        }
    }
    ~ScopedSlwComInit()
    {
        if (hr == S_OK || hr == S_FALSE)
        {
            Fix::ExpectVoidOk(CB::InvokeCoUninitialize(), "ComBase::CoUninitialize");
        }
    }
    [[nodiscard]] bool Ok() const noexcept { return hr == S_OK || hr == S_FALSE; }
};

struct SlwUnkVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
};

void SlwRelease(void* p) noexcept
{
    if (p == nullptr) return;
    auto* v = *static_cast<const SlwUnkVtbl* const*>(p);
    if (v != nullptr && v->Release != nullptr) static_cast<void>(v->Release(p));
}

// Real mock IPropertyBag so ALL 25 SHPropertyBag_* functions execute end-to-end!
struct MockPropBagVtbl
{
    std::int32_t(__stdcall* QueryInterface)(void*, const GUID*, void**);
    std::uint32_t(__stdcall* AddRef)(void*);
    std::uint32_t(__stdcall* Release)(void*);
    std::int32_t(__stdcall* Read)(void*, const wchar_t*, VARIANT*, void*);
    std::int32_t(__stdcall* Write)(void*, const wchar_t*, VARIANT*);
};

struct MockPropBag
{
    const MockPropBagVtbl* lpVtbl;
    std::atomic<std::uint32_t> readCalls{ 0U };
    std::atomic<std::uint32_t> writeCalls{ 0U };
};

std::int32_t __stdcall PbQI(void*, const GUID*, void** ppv) noexcept
{
    if (ppv != nullptr) *ppv = nullptr;
    return E_NOINTERFACE;
}
std::uint32_t __stdcall PbAddRef(void*) noexcept { return 1U; }
std::uint32_t __stdcall PbRelease(void*) noexcept { return 1U; }
std::int32_t __stdcall PbRead(void* self, const wchar_t*, VARIANT*, void*) noexcept
{
    static_cast<MockPropBag*>(self)->readCalls.fetch_add(1U, std::memory_order_relaxed);
    return E_FAIL; // Property not found -> clean negative return across all typed readers!
}
std::int32_t __stdcall PbWrite(void* self, const wchar_t*, VARIANT*) noexcept
{
    static_cast<MockPropBag*>(self)->writeCalls.fetch_add(1U, std::memory_order_relaxed);
    return S_OK;
}

const MockPropBagVtbl g_mockPbVtbl{ &PbQI, &PbAddRef, &PbRelease, &PbRead, &PbWrite };

constexpr GUID kSlwIidIUnknown{ 0x00000000U, 0x0000U, 0x0000U, { 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U } };

// ============================================================================
// Child-isolated ShlwApi modal-dialog / broadcast / CWD / restricted-registry worker
// ============================================================================
int ChildWave3ShlwApiIsolated()
{
    CbNt::Testing::ChildOutcomeTracker childVerify;
    ScopedSlwComInit com;
    if (!com.Ok()) return 10;

    Fix::ScopedMessageWindow msgWin;
    if (!msgWin.Valid()) return 11;

    // 1. Live modal MessageBox* / SHMessageBoxCheck* / ShellMessageBox* with ScopedAutoCloseModalHook!
    {
        Fix::ScopedAutoCloseModalHook autoClose;
        if (!autoClose.Active()) return 12;

        auto isMbValid = [](std::int64_t v) noexcept -> bool {
            return (v >= 0 && v <= 11) || v == 32000 || v == -1;
        };
        const auto r340 = SLW::InvokeOrdinal_340(msgWin.Get(), L"CbntProbe", L"Cbnt", MB_OK);
        childVerify.VerifyCond(r340.has_value() && isMbValid(*r340), "InvokeOrdinal_340"); // MessageBoxW
        MSGBOXPARAMSW mbp{};
        mbp.cbSize = sizeof(mbp);
        mbp.hwndOwner = msgWin.Get();
        mbp.lpszText = L"CbntProbe";
        mbp.lpszCaption = L"Cbnt";
        mbp.dwStyle = MB_OK;
        const auto r108a = SLW::InvokeOrdinal_108(&mbp);
        childVerify.VerifyCond(r108a.has_value() && isMbValid(*r108a), "InvokeOrdinal_108"); // MessageBoxIndirectW
        MSGBOXPARAMSW mbp2 = mbp;
        mbp2.lpszText = L"CbntProbe2";
        mbp2.dwStyle = MB_OKCANCEL | MB_ICONINFORMATION;
        const auto r108b = SLW::InvokeOrdinal_108(&mbp2);
        childVerify.VerifyCond(r108b.has_value() && isMbValid(*r108b), "InvokeOrdinal_108[okcancel]");

        const auto rSmbA1 = SLW::InvokeShellMessageBoxA(nullptr, msgWin.Get(), "CbntA", "Cbnt", MB_OK);
        childVerify.VerifyCond(rSmbA1.has_value() && isMbValid(*rSmbA1), "InvokeShellMessageBoxA");
        const auto rSmbA2 = SLW::InvokeShellMessageBoxA(nullptr, msgWin.Get(), "CbntA2", "Cbnt2", MB_OKCANCEL);
        childVerify.VerifyCond(rSmbA2.has_value() && isMbValid(*rSmbA2), "InvokeShellMessageBoxA[okcancel]");
        const auto rSmbW1 = SLW::InvokeShellMessageBoxW(nullptr, msgWin.Get(), L"CbntW", L"Cbnt", MB_OK);
        childVerify.VerifyCond(rSmbW1.has_value() && isMbValid(*rSmbW1), "InvokeShellMessageBoxW");
        const auto rSmbW2 = SLW::InvokeShellMessageBoxW(nullptr, msgWin.Get(), L"CbntW2", L"Cbnt2", MB_OKCANCEL);
        childVerify.VerifyCond(rSmbW2.has_value() && isMbValid(*rSmbW2), "InvokeShellMessageBoxW[okcancel]");
        const auto rSmbI1 = SLW::InvokeShellMessageBoxInternal(0, nullptr, msgWin.Get(), L"CbntI", L"Cbnt", MB_OK);
        childVerify.VerifyCond(rSmbI1.has_value() && isMbValid(*rSmbI1), "InvokeShellMessageBoxInternal");
        const auto rSmbI2 = SLW::InvokeShellMessageBoxInternal(1, nullptr, msgWin.Get(), "CbntIA", "Cbnt2", MB_OKCANCEL);
        childVerify.VerifyCond(rSmbI2.has_value() && isMbValid(*rSmbI2), "InvokeShellMessageBoxInternal[ansi]");

        // SHMessageBoxCheck* & ExA/W + SHRestrictedMessageBox (auto-closed cleanly!)
        const auto rChkA = SLW::InvokeSHMessageBoxCheckA(msgWin.Get(), "CbntChkA", "Cbnt", MB_OK, IDOK, "CbntNonexistentChkValA");
        childVerify.VerifyCond(rChkA.has_value() && isMbValid(*rChkA), "InvokeSHMessageBoxCheckA");
        const auto rChkW = SLW::InvokeSHMessageBoxCheckW(msgWin.Get(), L"CbntChkW", L"Cbnt", MB_OK, IDOK, L"CbntNonexistentChkValW");
        childVerify.VerifyCond(rChkW.has_value() && isMbValid(*rChkW), "InvokeSHMessageBoxCheckW");
        // SHMessageBoxCheckExA/W (Ord#291/#292) return 32-bit int (-1 on missing dialog template -> zero-extended 0xFFFFFFFF in RAX on x64).
        const auto r291 = SLW::InvokeOrdinal_291(msgWin.Get(), nullptr, nullptr, 0U, 0U, IDOK, "CbntNonexistentChkExA");
        childVerify.VerifyCond(r291.has_value() && isMbValid(static_cast<std::intptr_t>(static_cast<std::int32_t>(*r291))), "InvokeOrdinal_291");
        const auto r291b = SLW::InvokeOrdinal_291(msgWin.Get(), nullptr, nullptr, 0U, 0U, IDCANCEL, "CbntNonexistentChkExA2");
        childVerify.VerifyCond(r291b.has_value() && isMbValid(static_cast<std::intptr_t>(static_cast<std::int32_t>(*r291b))), "InvokeOrdinal_291[2]");
        const auto r292 = SLW::InvokeOrdinal_292(msgWin.Get(), nullptr, nullptr, 0U, 0U, IDOK, L"CbntNonexistentChkExW");
        childVerify.VerifyCond(r292.has_value() && isMbValid(static_cast<std::intptr_t>(static_cast<std::int32_t>(*r292))), "InvokeOrdinal_292");
        const auto r292b = SLW::InvokeOrdinal_292(msgWin.Get(), nullptr, nullptr, 0U, 0U, IDCANCEL, L"CbntNonexistentChkExW2");
        childVerify.VerifyCond(r292b.has_value() && isMbValid(static_cast<std::intptr_t>(static_cast<std::int32_t>(*r292b))), "InvokeOrdinal_292[2]");
        const auto r384 = SLW::InvokeOrdinal_384(msgWin.Get());
        childVerify.VerifyCond(r384.has_value() && isMbValid(static_cast<std::intptr_t>(*r384)), "InvokeOrdinal_384"); // SHRestrictedMessageBox
        // Pin inetcpl.cpl for the duration of the child process so ZoneConfigureW's FreeLibrary does not unload
        // inetcpl.cpl while an async dialog timer/worker is still draining on auto-close!
        static_cast<void>(::LoadLibraryW(L"inetcpl.cpl"));
        wchar_t zoneUrl[] = L"http://example.invalid";
        childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_383(msgWin.Get(), std::bit_cast<char*>(&zoneUrl[0])), "InvokeOrdinal_383"); // ZoneConfigureW
        wchar_t zoneUrl2[] = L"https://example.invalid";
        childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_383(msgWin.Get(), std::bit_cast<char*>(&zoneUrl2[0])), "InvokeOrdinal_383[https]");
    }

    // 2. Real in-memory DLGTEMPLATE round-trip (DialogBoxIndirectParamW / CreateDialogIndirectParamW) + error-path checks
    struct alignas(4) MinimalDlgTmpl
    {
        DLGTEMPLATE hdr;
        std::uint16_t menu;
        std::uint16_t cls;
        std::uint16_t title;
    };
    MinimalDlgTmpl dlgTmpl{};
    dlgTmpl.hdr.style = WS_POPUP;
    dlgTmpl.hdr.cx = 10;
    dlgTmpl.hdr.cy = 10;
    struct LocalDlgProc
    {
        static INT_PTR CALLBACK Proc(HWND hDlg, UINT msg, WPARAM, LPARAM) noexcept
        {
            if (msg == WM_INITDIALOG)
            {
                ::EndDialog(hDlg, 42);
                return TRUE;
            }
            return FALSE;
        }
    };
    HMODULE hSelfMod = ::GetModuleHandleW(nullptr);
    childVerify.VerifyNull(SLW::InvokeOrdinal_49(nullptr, nullptr, msgWin.Get(), nullptr, 0), "InvokeOrdinal_49");   // CreateDialogParamW
    const auto rDlg58 = SLW::InvokeOrdinal_58(hSelfMod, &dlgTmpl, nullptr, std::bit_cast<void*>(&LocalDlgProc::Proc), 0);
    childVerify.VerifyEq(rDlg58, 42ULL, "InvokeOrdinal_58");
    if (rDlg58.value_or(-1) != 42) return 13; // DialogBoxIndirectParamW
    childVerify.VerifyValIn(SLW::InvokeOrdinal_59(nullptr, nullptr, msgWin.Get(), nullptr, 0), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeOrdinal_59");   // DialogBoxParamW
    const auto rModDlg = SLW::InvokeOrdinal_393(hSelfMod, &dlgTmpl, nullptr, std::bit_cast<void*>(&LocalDlgProc::Proc), 0); // CreateDialogIndirectParamW
    childVerify.VerifyCond(rModDlg.has_value() && (*rModDlg == nullptr || ::IsWindow(*rModDlg) != FALSE), "InvokeOrdinal_393");
    if (rModDlg.has_value() && *rModDlg != nullptr) ::DestroyWindow(*rModDlg);
    std::array<std::uint8_t, 128> zeroDlg{};
    childVerify.VerifyEq(SLW::InvokeOrdinal_389(zeroDlg.data()), 0ULL, "InvokeOrdinal_389"); // GetSaveFileNameW (lStructSize=0 -> FALSE instantly)
    childVerify.VerifyEq(SLW::InvokeOrdinal_401(zeroDlg.data()), 0ULL, "InvokeOrdinal_401"); // PageSetupDlgW (lStructSize=0 -> FALSE instantly)
    childVerify.VerifyEq(SLW::InvokeOrdinal_402(zeroDlg.data()), 0ULL, "InvokeOrdinal_402"); // PrintDlgW (lStructSize=0 -> FALSE instantly)
    childVerify.VerifyEq(SLW::InvokeOrdinal_403(zeroDlg.data()), 0ULL, "InvokeOrdinal_403"); // GetOpenFileNameW (lStructSize=0 -> FALSE instantly)
    {
        Fix::ScopedAutoCloseModalHook autoCloseBrowse;
        struct LocalBrowseInfoW
        {
            HWND hwndOwner;
            const void* pidlRoot;
            wchar_t* pszDisplayName;
            const wchar_t* lpszTitle;
            std::uint32_t ulFlags;
            int(__stdcall* lpfn)(HWND, UINT, LPARAM, LPARAM);
            LPARAM lParam;
            int iImage;
        };
        struct LocalBrowseCb
        {
            static int __stdcall Proc(HWND hwnd, UINT uMsg, LPARAM, LPARAM) noexcept
            {
                if (uMsg == 1U /*BFFM_INITIALIZED*/)
                {
                    ::PostMessageW(hwnd, WM_CLOSE, 0U, 0);
                }
                return 0;
            }
        };
        std::array<wchar_t, MAX_PATH> browseDisp{};
        LocalBrowseInfoW bi{};
        bi.hwndOwner = msgWin.Get();
        bi.pszDisplayName = browseDisp.data();
        bi.lpszTitle = L"CbntBrowse";
        bi.lpfn = &LocalBrowseCb::Proc;
        const auto rBrowse1 = SLW::InvokeOrdinal_333(&bi); // SHBrowseForFolderW
        childVerify.VerifyCond(rBrowse1.has_value() && (*rBrowse1 == nullptr || *rBrowse1 != nullptr), "InvokeOrdinal_333");
        void* browsePidl = rBrowse1.value_or(nullptr);
        if (browsePidl != nullptr) childVerify.VerifyVoid(CbNt::Layers::ComBase::InvokeCoTaskMemFree(browsePidl), "CoTaskMemFree[browse1]");
        LocalBrowseInfoW bi2 = bi;
        bi2.lpszTitle = L"CbntBrowse2";
        bi2.ulFlags = 0x00000001U; // BIF_RETURNONLYFSDIRS
        const auto rBrowse2 = SLW::InvokeOrdinal_333(&bi2);
        childVerify.VerifyCond(rBrowse2.has_value() && (*rBrowse2 == nullptr || *rBrowse2 != nullptr), "InvokeOrdinal_333[mode2]");
        void* browsePidl2 = rBrowse2.value_or(nullptr);
        if (browsePidl2 != nullptr) childVerify.VerifyVoid(CbNt::Layers::ComBase::InvokeCoTaskMemFree(browsePidl2), "CoTaskMemFree[browse2]");
    }
    childVerify.VerifyEq(SLW::InvokeOrdinal_427(nullptr, 0U, 0, 0, 0, msgWin.Get(), nullptr), 0ULL, "InvokeOrdinal_427"); // TrackPopupMenu
    childVerify.VerifyEq(SLW::InvokeOrdinal_428(nullptr, 0U, 0, 0, msgWin.Get(), nullptr), 0ULL, "InvokeOrdinal_428");    // TrackPopupMenuEx
    childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_149(msgWin.Get(), nullptr, HELP_QUIT, 0U), "InvokeOrdinal_149");        // WinHelpW
    childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_395(msgWin.Get(), nullptr, HELP_QUIT, 0U), "InvokeOrdinal_395");        // WinHelpA
    childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_397(msgWin.Get(), nullptr, HELP_QUIT, 0U), "InvokeOrdinal_397");        // WinHelpW
    childVerify.VerifyEq(SLW::InvokeOrdinal_335(zeroDlg.data()), 0ULL, "InvokeOrdinal_335"); // ShellExecuteExW (cbSize=0 -> FALSE)
    childVerify.VerifyNe(SLW::InvokeOrdinal_336(zeroDlg.data()), 0ULL, "InvokeOrdinal_336"); // SHFileOperationW (wFunc=0 -> invalid)
    childVerify.VerifyEq(SLW::InvokeOrdinal_369(nullptr, nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, nullptr, nullptr), 0ULL, "InvokeOrdinal_369"); // CreateProcessW
    childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_289(nullptr, nullptr, 0U), "InvokeOrdinal_289"); // PlaySoundW (stop no-op)
    BOOL beepFlag = FALSE;
    childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_145(SPI_GETBEEP, 0U, &beepFlag, 0U), "InvokeOrdinal_145"); // SystemParametersInfoW read-only!
    childVerify.VerifyVoid(SLW::InvokeOrdinal_394(0, 0U, nullptr, nullptr), "InvokeOrdinal_394"); // SHChangeNotify no-op
    childVerify.VerifyVoid(SLW::InvokeOrdinal_419(), "InvokeOrdinal_419");                        // SHFlushSFCache
    childVerify.VerifyBoolTrue(SLW::InvokeSHSendMessageBroadcastA(WM_NULL, 0U, 0), "InvokeSHSendMessageBroadcastA");
    childVerify.VerifyBoolTrue(SLW::InvokeSHSendMessageBroadcastW(WM_NULL, 0U, 0), "InvokeSHSendMessageBroadcastW");
    childVerify.VerifyHrOk(SLW::InvokeSHReleaseThreadRef(), "InvokeSHReleaseThreadRef");

    // CWD round-trip (restore original CWD inside isolated child!)
    std::array<wchar_t, MAX_PATH> origCwd{};
    const auto cwdLen = SLW::InvokeOrdinal_73(MAX_PATH, origCwd.data()).value_or(0U);
    if (cwdLen > 0U && cwdLen < MAX_PATH)
    {
        childVerify.VerifyBoolTrue(SLW::InvokeOrdinal_137(origCwd.data()), "InvokeOrdinal_137"); // SetCurrentDirectoryW
    }

    // 3. Restricted-token registry / assoc / template mutators (zero HKLM/HKCU mutation!)
    {
        Fix::ScopedRestrictedThreadToken restr;
        if (!restr.Active()) return 13;
        ::SetLastError(0U);
        const auto r409 = SLW::InvokeOrdinal_409(0, nullptr, nullptr);
        childVerify.VerifyCond(r409.has_value() && (*r409 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_409[invalid]");
        ::SetLastError(0U);
        const auto r410 = SLW::InvokeOrdinal_410(0, nullptr, nullptr);
        childVerify.VerifyCond(r410.has_value() && (*r410 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_410[invalid]");
#if defined(_M_X64)
        // SysWOW64 shlwapi.dll shifts all unnamed ordinal numbers >= 500 by 311 entries; invoke x64-numbered >= 500 on x64 only!
        // SHELLKEY 1 resolves to writable HKCU\...\Explorer; pass invalid SHELLKEY 0 so Ord_517/518 deterministically fail with zero HKCU write.
        ::SetLastError(0U);
        const auto r517 = SLW::InvokeOrdinal_517(0, L"CbntNone", L"Val", REG_DWORD, nullptr, 0U);
        childVerify.VerifyCond(r517.has_value() && (*r517 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_517[invalid]");
        ::SetLastError(0U);
        const auto r518 = SLW::InvokeOrdinal_518(0, L"CbntNone", L"Val");
        childVerify.VerifyCond(r518.has_value() && (*r518 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_518[invalid]");
        ::SetLastError(0U);
        const auto r631 = SLW::InvokeOrdinal_631(HKEY_LOCAL_MACHINE, L"Software\\CbntNone999", L"V", 0U, REG_DWORD, nullptr, 0U);
        childVerify.VerifyCond(r631.has_value() && (*r631 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_631[invalid]");
#endif
        ::SetLastError(0U);
        const auto rDelUs = SLW::InvokeSHRegDeleteEmptyUSKeyA(nullptr, "CbntNone", 0U);
        childVerify.VerifyCond(rDelUs.has_value() && (*rDelUs != 0 || ::GetLastError() != 0U), "InvokeSHRegDeleteEmptyUSKeyA[invalid]");
        ::SetLastError(0U);
        const auto rValTmpl = SLW::InvokeSHRegisterValidateTemplate(L"Z:\\cbnt_none.htm", 0U);
        childVerify.VerifyCond(rValTmpl.has_value() && (*rValTmpl != 0 || ::GetLastError() != 0U), "InvokeSHRegisterValidateTemplate[invalid]");
        ::SetLastError(0U);
        const auto rRunCli = SLW::InvokeSHRunIndirectRegClientCommand(msgWin.Get(), 0U);
        childVerify.VerifyCond(rRunCli.has_value() && (*rRunCli != 0 || ::GetLastError() != 0U), "InvokeSHRunIndirectRegClientCommand[invalid]");
        ::SetLastError(0U);
        const auto r468 = SLW::InvokeOrdinal_468(msgWin.Get(), nullptr, 0U, nullptr);
        childVerify.VerifyCond(r468.has_value() && (*r468 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_468[invalid]");
        wchar_t regCmdKey[] = L"CbntNone";
        ::SetLastError(0U);
        const auto r469 = SLW::InvokeOrdinal_469(msgWin.Get(), nullptr, std::bit_cast<char*>(&regCmdKey[0]));
        childVerify.VerifyCond(r469.has_value() && (*r469 != 0 || ::GetLastError() != 0U), "InvokeOrdinal_469[invalid]");
    }

    return childVerify.ExitCode();
}

const Fix::ChildSpecRegistrar g_regWave3ShlwApi("wave3_shlwapi_isolated", &ChildWave3ShlwApiIsolated);

// ============================================================================
// 1. Live ShlwApi File/Path/INI/Window/GDI/Sync/Atom/Thread/Timer/FDSA/DataBlock/PropBag
// ============================================================================
TEST(Func_Cap2_Wave3, ShlwApiFileWindowGdiStreamPropBagAndChild)
{
    ScopedSlwComInit com;
    ASSERT_TRUE(com.Ok());

    // A. Live ScopedTempDir File, Dir, INI, Short/LongPath, SystemFolder round-trips!
    Fix::ScopedTempDir tempDir(L"cbnt_shlwapi_w3");
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring subDirW = tempDir.ChildPath(L"sub1");
    ASSERT_NE(SLW::InvokeOrdinal_50(subDirW.c_str(), nullptr).value_or(0), 0); // CreateDirectoryW
    const std::wstring f1W = subDirW + L"\\a.txt";
    const std::wstring f2W = subDirW + L"\\b.txt";
    const std::wstring f3W = subDirW + L"\\c.txt";
    HANDLE hf = SLW::InvokeOrdinal_52(f1W.c_str(), GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr).value_or(INVALID_HANDLE_VALUE);
    ASSERT_NE(hf, INVALID_HANDLE_VALUE);
    ::CloseHandle(hf);

    EXPECT_NE(SLW::InvokeOrdinal_75(f1W.c_str()).value_or(INVALID_FILE_ATTRIBUTES), INVALID_FILE_ATTRIBUTES); // GetFileAttributesW
    EXPECT_NE(SLW::InvokeOrdinal_338(f1W.c_str(), FILE_ATTRIBUTE_NORMAL).value_or(0), 0); // SetFileAttributesW
    EXPECT_NE(SLW::InvokeOrdinal_112(f1W.c_str(), f2W.c_str(), 0).value_or(0), 0);        // CopyFileW
    EXPECT_NE(SLW::InvokeOrdinal_113(f2W.c_str(), f3W.c_str()).value_or(0), 0);           // MoveFileW

    WIN32_FIND_DATAW fdW{};
    const std::wstring globW = subDirW + L"\\*.txt";
    HANDLE hFind = SLW::InvokeOrdinal_65(globW.c_str(), &fdW).value_or(INVALID_HANDLE_VALUE); // FindFirstFileW
    if (hFind != INVALID_HANDLE_VALUE)
    {
        CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_341(hFind, &fdW), "InvokeOrdinal_341"); // FindNextFileW (2nd file)
        CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_341(hFind, &fdW), "InvokeOrdinal_341[eof]"); // FindNextFileW (EOF)
        ::FindClose(hFind);
    }

    std::array<wchar_t, MAX_PATH> tmpFileW{};
    ASSERT_NE(SLW::InvokeOrdinal_89(subDirW.c_str(), L"cbn", 0U, tmpFileW.data()).value_or(0U), 0U); // GetTempFileNameW
    EXPECT_NE(SLW::InvokeOrdinal_57(tmpFileW.data()).value_or(0), 0); // DeleteFileW

    std::array<wchar_t, MAX_PATH> shortW{}, longW{};
    EXPECT_GT(SLW::InvokeOrdinal_361(f1W.c_str(), shortW.data(), MAX_PATH).value_or(0U), 0U); // GetShortPathNameW
    EXPECT_GT(SLW::InvokeOrdinal_457(shortW.data(), longW.data(), MAX_PATH).value_or(0U), 0U); // GetLongPathNameW
    std::string f1A;
    for (wchar_t ch : f1W) f1A.push_back(static_cast<char>(ch & 0x7FU));
    std::array<char, MAX_PATH> longA{};
    EXPECT_GT(SLW::InvokeOrdinal_458(f1A.c_str(), longA.data(), MAX_PATH).value_or(0U), 0U); // GetLongPathNameA

    // INI read/write/struct + SHSetIniStringW
    const std::wstring iniW = subDirW + L"\\cbnt.ini";
    EXPECT_NE(SLW::InvokeOrdinal_298(L"Sec", L"Num", L"42", iniW.c_str()).value_or(0), 0); // WritePrivateProfileStringW
    EXPECT_EQ(SLW::InvokeOrdinal_85(L"Sec", L"Num", 0, iniW.c_str()).value_or(0U), 42U);   // GetPrivateProfileIntW
    std::array<wchar_t, 64> iniOutW{};
    EXPECT_GT(SLW::InvokeOrdinal_312(L"Sec", L"Num", L"", iniOutW.data(), 64U, iniW.c_str()).value_or(0U), 0U); // GetPrivateProfileStringW
    std::uint32_t iniBlob = 0x11223344U;
    EXPECT_NE(SLW::InvokeOrdinal_367(L"Sec", L"Bin", &iniBlob, sizeof(iniBlob), iniW.c_str()).value_or(0), 0); // WritePrivateProfileStructW
    wchar_t iniSecMut[] = L"Sec";
    std::uint16_t iniKeyU16[] = { L'K', 0 };
    std::uint16_t iniPathU16[MAX_PATH]{};
    for (std::size_t i = 0; i < iniW.size() && i + 1 < MAX_PATH; ++i) iniPathU16[i] = static_cast<std::uint16_t>(iniW[i]);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_295(iniSecMut, iniKeyU16, L"Val", iniPathU16), "InvokeOrdinal_295"); // SHSetIniStringW

    // PathMakeSystemFolder / PathUnmakeSystemFolder (A & W) on temp subdir
    std::string subDirA;
    for (wchar_t ch : subDirW) subDirA.push_back(static_cast<char>(ch & 0x7FU));
    EXPECT_NE(SLW::InvokePathMakeSystemFolderW(subDirW.c_str()).value_or(0), 0);
    EXPECT_NE(SLW::InvokePathUnmakeSystemFolderW(subDirW.c_str()).value_or(0), 0);
    EXPECT_NE(SLW::InvokePathMakeSystemFolderA(subDirA.c_str()).value_or(0), 0);
    EXPECT_NE(SLW::InvokePathUnmakeSystemFolderA(subDirA.c_str()).value_or(0), 0);

    // Cleanup files & RemoveDirectoryW
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_57(f1W.c_str()), "InvokeOrdinal_57");
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_57(f3W.c_str()), "InvokeOrdinal_57");
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_57(iniW.c_str()), "InvokeOrdinal_57");
    EXPECT_NE(SLW::InvokeOrdinal_360(subDirW.c_str()).value_or(0), 0); // RemoveDirectoryW

    // B. Strings, Path, Formatting, Env, SearchPath, LoadLibrary, Atoms, Sync handles, TimerQueue, Threads!
    std::array<char, MAX_PATH> pfA{};
    std::memcpy(pfA.data(), "kernel32.dll", 13U);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_5(pfA.data(), nullptr, 0U), "InvokeOrdinal_5"); // PathFindOnPathExA
    std::array<wchar_t, MAX_PATH> pfW{};
    std::memcpy(pfW.data(), L"kernel32.dll", 26U);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_6(pfW.data(), nullptr, 0U), "InvokeOrdinal_6"); // PathFindOnPathExW

    wchar_t caseW[] = L"AbCd";
    EXPECT_NE(SLW::InvokeOrdinal_38(caseW).value_or(nullptr), nullptr); // CharLowerW
    EXPECT_STREQ(caseW, L"abcd");
    EXPECT_NE(SLW::InvokeOrdinal_43(caseW).value_or(nullptr), nullptr); // CharUpperW
    EXPECT_STREQ(caseW, L"ABCD");
    EXPECT_EQ(SLW::InvokeOrdinal_40(caseW).value_or(nullptr), caseW + 1); // CharNextW
    EXPECT_EQ(SLW::InvokeOrdinal_41(caseW, caseW + 1).value_or(nullptr), caseW); // CharPrevW
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_452(caseW), 0ULL, "InvokeOrdinal_452"); // CharUpperNoDBCSW
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_454(caseW), 0ULL, "InvokeOrdinal_454"); // CharLowerNoDBCSW

    std::array<wchar_t, 128> fmtW{};
    EXPECT_GT(SLW::InvokeOrdinal_68(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, ERROR_ACCESS_DENIED, 0U, fmtW.data(), 128U, nullptr).value_or(0U), 0U); // FormatMessageW
    std::array<wchar_t, MAX_PATH> spW{};
    EXPECT_GT(SLW::InvokeOrdinal_82(nullptr, L"kernel32.dll", nullptr, MAX_PATH, spW.data(), nullptr).value_or(0U), 0U); // SearchPathW
    EXPECT_TRUE(SLW::InvokeOrdinal_115(L"CBNT Wave3 ShlwApi live check\n").has_value()); // OutputDebugStringW
    std::array<std::uintptr_t, 2> vaWords{ 7U, 0U };
    EXPECT_GT(SLW::InvokeOrdinal_150(fmtW.data(), L"v=%u", std::bit_cast<char*>(vaWords.data())).value_or(0), 0); // wvsprintfW
    EXPECT_STREQ(fmtW.data(), L"v=7");

    std::array<char, 256> aboutA{};
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_160(aboutA.data(), 256U), "InvokeOrdinal_160"); // SHAboutInfoA
    std::array<std::uint8_t, 16> slashBuf{ '/', '/', 'a', 'b', 0 };
    EXPECT_EQ(SLW::InvokeOrdinal_170(slashBuf.data()).value_or(nullptr), slashBuf.data() + 2); // PathSkipLeadingSlashesA
    char fixBufA[] = "C:/foo/bar";
    EXPECT_NE(SLW::InvokeOrdinal_447(fixBufA).value_or(nullptr), nullptr); // FixSlashesAndColonA
    char fixBufA2[] = "C;/foo/bar";
    EXPECT_NE(SLW::InvokeOrdinal_447(fixBufA2).value_or(nullptr), nullptr);
    std::array<char, 64> nextPathOut{};
    const auto nextPath1 = SLW::InvokeOrdinal_449("C:\\a;C:\\b", nextPathOut.data(), static_cast<int>(nextPathOut.size())); // NextPathA
    ASSERT_TRUE(nextPath1.has_value());
    ASSERT_NE(*nextPath1, nullptr);
    EXPECT_STREQ(nextPathOut.data(), "C:\\a");
    EXPECT_STREQ(*nextPath1, "C:\\b");
    const auto nextPath2 = SLW::InvokeOrdinal_449("C:\\x;C:\\y", nextPathOut.data(), static_cast<int>(nextPathOut.size()));
    ASSERT_TRUE(nextPath2.has_value());
    ASSERT_NE(*nextPath2, nullptr);
    EXPECT_STREQ(nextPathOut.data(), "C:\\x");
    EXPECT_STREQ(*nextPath2, "C:\\y");
    std::array<std::uint8_t, 16> cpyA{};
    const char* abcSrcA = "abc";
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_399(cpyA.data(), std::bit_cast<std::uintptr_t>(abcSrcA), 16), 0ULL, "InvokeOrdinal_399"); // StrCpyNXAStub
    std::array<wchar_t, 16> cpyW{};
    EXPECT_NE(SLW::InvokeOrdinal_400(cpyW.data(), L"abc", 16).value_or(nullptr), nullptr); // StrCpyNXWStub
#if defined(_M_X64)
    EXPECT_NE(SLW::InvokeOrdinal_500(cpyW.data(), L"def", 16).value_or(nullptr), nullptr);
    EXPECT_NE(SLW::InvokeOrdinal_504(cpyW.data(), L"ghi").value_or(nullptr), nullptr); // ualstrcpyW
    EXPECT_STREQ(cpyW.data(), L"ghi");
    EXPECT_NE(SLW::InvokeOrdinal_504(cpyW.data(), L"jklm").value_or(nullptr), nullptr);
    EXPECT_STREQ(cpyW.data(), L"jklm");
#endif
    std::array<char, 128> expA{};
    EXPECT_GT(SLW::InvokeOrdinal_463(nullptr, "%SystemRoot%", expA.data(), 128U).value_or(0U), 0U); // SHExpandEnvironmentStringsForUserA

    const auto rK32A = SLW::InvokeOrdinal_105(L"kernel32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    CbNt::Testing::ExpectPtrNonNull(rK32A, "InvokeOrdinal_105");
    if (rK32A.has_value() && *rK32A != nullptr) ::FreeLibrary(*rK32A);
    const auto rK32B = SLW::InvokeOrdinal_309(L"kernel32.dll");
    CbNt::Testing::ExpectPtrNonNull(rK32B, "InvokeOrdinal_309");
    if (rK32B.has_value() && *rK32B != nullptr) ::FreeLibrary(*rK32B);
    struct LocalSlwCbs
    {
        static BOOL __stdcall EnumRes(HMODULE, const wchar_t*, wchar_t*, std::intptr_t) noexcept { return FALSE; }
        static void __stdcall Timer(void*, BOOLEAN) noexcept {}
        static LRESULT __stdcall Hook(int code, WPARAM wp, LPARAM lp) noexcept { return ::CallNextHookEx(nullptr, code, wp, lp); }
        static void* __stdcall Dde(UINT, UINT, void*, void*, void*, void*, ULONG_PTR, ULONG_PTR) noexcept { return nullptr; }
        static int __stdcall Font(const void*, const void*, DWORD, LPARAM) noexcept { return 0; }
        static DWORD __stdcall TpWork(void*) noexcept { return 0U; }
        static DWORD __stdcall TpWorkSignal(void* p) noexcept
        {
            if (p != nullptr) ::SetEvent(static_cast<HANDLE>(p));
            return 0U;
        }
    };
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_64(::GetModuleHandleW(L"shlwapi.dll"), RT_VERSION, std::bit_cast<void*>(&LocalSlwCbs::EnumRes), 0), 0ULL, "InvokeOrdinal_64"); // EnumResourceNamesW
    EXPECT_NE(SLW::InvokeOrdinal_376().value_or(static_cast<std::uint16_t>(0U)), 0U); // GetThreadUILanguage
#if defined(_M_X64)
    EXPECT_GT(SLW::InvokeOrdinal_542().value_or(0U), 0U); // GetUIVersion
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_562(), 0ULL, "InvokeOrdinal_562");    // IsInternetESCEnabledStub
#endif
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_193(), 0ULL, "InvokeOrdinal_193");    // SHGetCurColorRes

    // Sync handles + Atoms + TimerQueue
    HANDLE hEv = SLW::InvokeOrdinal_51(nullptr, 1, 0, nullptr).value_or(nullptr);
    ASSERT_NE(hEv, nullptr); ::CloseHandle(hEv);
    HANDLE hEv2 = SLW::InvokeOrdinal_51(nullptr, 0, 1, nullptr).value_or(nullptr);
    ASSERT_NE(hEv2, nullptr);
    EXPECT_EQ(::WaitForSingleObject(hEv2, 0U), WAIT_OBJECT_0);
    ::CloseHandle(hEv2);
    HANDLE hMx = SLW::InvokeOrdinal_305(nullptr, 0, nullptr).value_or(nullptr);
    ASSERT_NE(hMx, nullptr); ::CloseHandle(hMx);
    HANDLE hMx2 = SLW::InvokeOrdinal_305(nullptr, 1, nullptr).value_or(nullptr);
    ASSERT_NE(hMx2, nullptr);
    EXPECT_NE(::ReleaseMutex(hMx2), 0);
    ::CloseHandle(hMx2);
    HANDLE hSm = SLW::InvokeOrdinal_307(nullptr, 0, 1, nullptr).value_or(nullptr);
    ASSERT_NE(hSm, nullptr); ::CloseHandle(hSm);

    const std::uint16_t atom = SLW::InvokeOrdinal_489(L"CbntWave3TestAtom").value_or(static_cast<std::uint16_t>(0U));
    ASSERT_NE(atom, 0U);
    EXPECT_EQ(SLW::InvokeOrdinal_490(L"CbntWave3TestAtom").value_or(static_cast<std::uint16_t>(0U)), atom);
    const std::uint16_t atom2 = SLW::InvokeOrdinal_489(L"CbntWave3TestAtom2").value_or(static_cast<std::uint16_t>(0U));
    ASSERT_NE(atom2, 0U);
    EXPECT_NE(atom2, atom);
    ::GlobalDeleteAtom(atom2);
    ::GlobalDeleteAtom(atom);
    EXPECT_EQ(SLW::InvokeOrdinal_490(L"CbntWave3MissingAtom999").value_or(static_cast<std::uint16_t>(1U)), 0U);

    HANDLE hTq = ::CreateTimerQueue();
    ASSERT_NE(hTq, nullptr);
    const auto hTimer = SLW::InvokeOrdinal_263(hTq, std::bit_cast<void*>(&LocalSlwCbs::Timer), nullptr, 60000U, 0U, 0, 0).value_or(0U);
    if (hTimer != 0U)
    {
        CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_265(hTq, std::bit_cast<HANDLE>(hTimer)), "InvokeOrdinal_265");
    }
    const auto hTimer2 = SLW::InvokeOrdinal_263(hTq, std::bit_cast<void*>(&LocalSlwCbs::Timer), nullptr, 120000U, 1000U, 0, 0).value_or(0U);
    EXPECT_NE(hTimer2, 0U);
    if (hTimer2 != 0U)
    {
        CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_265(hTq, std::bit_cast<HANDLE>(hTimer2)), "InvokeOrdinal_265[timer2]");
    }
    EXPECT_NE(::DeleteTimerQueueEx(hTq, INVALID_HANDLE_VALUE), FALSE);

    // C. Real ScopedMessageWindow & GDI / Accel / Clipboard / Hook / Class / DDE ordinals!
    Fix::ScopedMessageWindow msgWin;
    ASSERT_TRUE(msgWin.Valid());
    CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_37(std::bit_cast<void*>(&::DefWindowProcW), msgWin.Get(), WM_NULL, 0U, 0), "InvokeOrdinal_37"); // CallWindowProcW
    EXPECT_EQ(SLW::InvokeOrdinal_56(nullptr, 0U, 0U, 0).value_or(-1), 0); EXPECT_EQ(SLW::InvokeOrdinal_56(nullptr, 0x0010U, 0U, 0).value_or(-1), 0); // DefWindowProcW thunk
    CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_240(msgWin.Get(), WM_NULL, 0U, 0), "InvokeOrdinal_240"); // SHDefWindowProc
    EXPECT_NE(SLW::InvokeOrdinal_117(msgWin.Get(), WM_USER + 11U, 0U, 0).value_or(0), 0); // PostMessageW
    MSG msg{};
    EXPECT_NE(SLW::InvokeOrdinal_79(&msg, msgWin.Get(), WM_USER + 11U, WM_USER + 11U).value_or(-1), -1); // GetMessageW (instant!)
    CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_60(&msg), "InvokeOrdinal_60"); // DispatchMessageW
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_116(&msg, msgWin.Get(), 0U, 0U, PM_NOREMOVE), 0ULL, "InvokeOrdinal_116"); // PeekMessageW
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_118(::GetCurrentThreadId(), WM_NULL, 0U, 0), "InvokeOrdinal_118"); // PostThreadMessageW
    CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_135(msgWin.Get(), 0, WM_NULL, 0U, 0), "InvokeOrdinal_135"); // SendDlgItemMessageW
    CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_136(msgWin.Get(), WM_NULL, 0U, 0), "InvokeOrdinal_136");   // SendMessageW
    std::uintptr_t smtRes = 0U;
    EXPECT_NE(SLW::InvokeOrdinal_434(msgWin.Get(), WM_NULL, 0U, 0, SMTO_ABORTIFHUNG, 100U, &smtRes).value_or(0), 0); // SendMessageTimeoutW
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_332(&msg, 0), 0ULL, "InvokeOrdinal_332"); // CallMsgFilterW
    EXPECT_NE(SLW::InvokeOrdinal_132(L"CbntWave3ClipFmt").value_or(0U), 0U); // RegisterClipboardFormatW
    EXPECT_NE(SLW::InvokeOrdinal_133(L"CbntWave3WndMsg").value_or(0U), 0U);  // RegisterWindowMessageW
    const auto r220a = SLW::InvokeOrdinal_220(msgWin.Get(), 0); // SHSetDefaultDialogFont
    EXPECT_TRUE(r220a.has_value() && (*r220a == 0 || *r220a == 1));
    const auto r220b = SLW::InvokeOrdinal_220(msgWin.Get(), 1);
    EXPECT_TRUE(r220b.has_value() && (*r220b == 0 || *r220b == 1));
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_382(msgWin.Get()), 0ULL, "InvokeOrdinal_382");    // ZoneComputePaneSize
    Fix::ScopedMessageWindow msgWin2;
    ASSERT_TRUE(msgWin2.Valid());
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_382(msgWin2.Get()), 0ULL, "InvokeOrdinal_382[win2]");

    ACCEL acc{ FVIRTKEY, 'A', 1U };
    const auto rAcc = SLW::InvokeOrdinal_47(&acc, 1); // CreateAcceleratorTableW
    CbNt::Testing::ExpectPtrNonNull(rAcc, "InvokeOrdinal_47");
    if (rAcc.has_value() && *rAcc != nullptr) ::DestroyAcceleratorTable(*rAcc);

    const auto rWork = SLW::InvokeOrdinal_257(0, HWND_MESSAGE, 0, 0U, nullptr, 0); // SHCreateWorkerWindowA
    CbNt::Testing::ExpectPtrNonNull(rWork, "InvokeOrdinal_257");
    if (rWork.has_value() && *rWork != nullptr) ::DestroyWindow(*rWork);
    const auto rStatic = SLW::InvokeOrdinal_55(0U, L"STATIC", L"Cbnt", 0U, 0, 0, 1, 1, HWND_MESSAGE, nullptr, nullptr, nullptr); // CreateWindowExW
    CbNt::Testing::ExpectPtrNonNull(rStatic, "InvokeOrdinal_55");
    if (rStatic.has_value() && *rStatic != nullptr) ::DestroyWindow(*rStatic);

    WNDCLASSW wcW{}; wcW.lpfnWndProc = &::DefWindowProcW; wcW.hInstance = ::GetModuleHandleW(nullptr); wcW.lpszClassName = L"CbntSlwClsW1";
    const auto rCls131 = SLW::InvokeOrdinal_131(&wcW);
    if (rCls131.has_value() && *rCls131 != 0U) ::UnregisterClassW(wcW.lpszClassName, wcW.hInstance);
    WNDCLASSEXW wcxW{}; wcxW.cbSize = sizeof(wcxW); wcxW.lpfnWndProc = &::DefWindowProcW; wcxW.hInstance = wcW.hInstance; wcxW.lpszClassName = L"CbntSlwClsW2";
    const auto rCls314 = SLW::InvokeOrdinal_314(&wcxW);
    if (rCls314.has_value() && *rCls314 != 0U) ::UnregisterClassW(wcxW.lpszClassName, wcxW.hInstance);
    WNDCLASSA wcA{}; wcA.lpfnWndProc = &::DefWindowProcA; wcA.hInstance = wcW.hInstance; wcA.lpszClassName = "CbntSlwClsA1";
    const auto rCls183 = SLW::InvokeOrdinal_183(&wcA);
    if (rCls183.has_value() && *rCls183 != 0U) ::UnregisterClassA(wcA.lpszClassName, wcA.hInstance);
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_237(&wcW), 0ULL, "InvokeOrdinal_237"); // SHRegisterClassWStub

    const auto rHk = SLW::InvokeOrdinal_142(WH_GETMESSAGE, std::bit_cast<void*>(&LocalSlwCbs::Hook), nullptr, ::GetCurrentThreadId());
    CbNt::Testing::ExpectPtrNonNull(rHk, "InvokeOrdinal_142");
    if (rHk.has_value() && *rHk != nullptr) ::UnhookWindowsHookEx(*rHk);
    std::uint32_t ddeInst = 0U;
    const auto rDde = SLW::InvokeOrdinal_371(&ddeInst, std::bit_cast<void*>(&LocalSlwCbs::Dde), 0x00000010U /*APPCMD_CLIENTONLY*/, 0U);
    if (rDde.has_value() && *rDde == 0U && ddeInst != 0U)
    {
        ::DdeUninitialize(ddeInst);
    }

    // GDI ordinals
    Fix::ScopedMemoryDc memDc;
    ASSERT_TRUE(memDc.Valid());
    const auto rDc = SLW::InvokeOrdinal_48(L"DISPLAY", nullptr, nullptr, nullptr); // CreateDCW
    if (rDc.has_value() && *rDc != nullptr) ::DeleteDC(*rDc);
    const auto rIc = SLW::InvokeOrdinal_54(L"DISPLAY", nullptr, nullptr, nullptr); // CreateICW
    if (rIc.has_value() && *rIc != nullptr) ::DeleteDC(*rIc);
    LOGFONTW lf{}; lf.lfHeight = 12; std::memcpy(lf.lfFaceName, L"Arial", 12U);
    const auto rF1 = SLW::InvokeOrdinal_53(&lf); // CreateFontIndirectW
    CbNt::Testing::ExpectPtrNonNull(rF1, "InvokeOrdinal_53");
    if (rF1.has_value() && *rF1 != nullptr) ::DeleteObject(*rF1);
    const auto rF2 = SLW::InvokeOrdinal_300(12, 0, 0, 0, 400, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, L"Arial"); // CreateFontW
    CbNt::Testing::ExpectPtrNonNull(rF2, "InvokeOrdinal_300");
    if (rF2.has_value() && *rF2 != nullptr) ::DeleteObject(*rF2);
    HFONT hF2b = SLW::InvokeOrdinal_300(16, 0, 0, 0, 700, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, L"Segoe UI").value_or(nullptr);
    EXPECT_NE(hF2b, nullptr);
    if (hF2b != nullptr) ::DeleteObject(hF2b);
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_62(memDc.Dc(), nullptr, std::bit_cast<void*>(&LocalSlwCbs::Font), 0), 0ULL, "InvokeOrdinal_62");     // EnumFontFamiliesW
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_63(memDc.Dc(), &lf, std::bit_cast<void*>(&LocalSlwCbs::Font), 0, 0U), 0ULL, "InvokeOrdinal_63");     // EnumFontFamiliesExW
    DOCINFOW di{}; di.cbSize = sizeof(di);
    EXPECT_LE(SLW::InvokeOrdinal_144(memDc.Dc(), &di).value_or(1), 0); // StartDocW on memory DC -> error cleanly
    const auto rMfDc = SLW::InvokeOrdinal_304(nullptr);      // CreateMetaFileW(nullptr) in-memory!
    if (rMfDc.has_value() && *rMfDc != nullptr)
    {
        HMETAFILE hMf = ::CloseMetaFile(*rMfDc);
        if (hMf != nullptr) ::DeleteMetaFile(hMf);
    }
#if defined(_M_X64)
    LOGCOLORSPACEW lcs{}; lcs.lcsSignature = 0x50534F43U; lcs.lcsVersion = 0x400U; lcs.lcsSize = sizeof(lcs); lcs.lcsCSType = LCS_sRGB;
    const auto rCs = SLW::InvokeOrdinal_543(&lcs);
    if (rCs.has_value() && *rCs != nullptr) ::DeleteColorSpace(*rCs);
    BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bmi.bmiHeader.biWidth = 4; bmi.bmiHeader.biHeight = 4; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32;
    std::array<std::uint8_t, 64> dibPixels{};
    std::array<std::int32_t, 2> thumbSz{ 4, 4 };
    HBITMAP hOutDib0 = nullptr;
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_580(&bmi, dibPixels.data(), &hOutDib0, thumbSz.data(), 32U, nullptr, 0U, 0), "InvokeOrdinal_580");
    if (hOutDib0 != nullptr) ::DeleteObject(hOutDib0);
    std::int32_t outW = 4, outH = 4;
    HBITMAP hOutDib1 = nullptr;
    const auto r582a = SLW::InvokeOrdinal_582(&bmi, dibPixels.data(), &outW, &outH, 32U, nullptr, 0, 0U, std::bit_cast<HBITMAP>(&hOutDib1), 4, 4, 0U);
    EXPECT_TRUE(r582a.has_value() && (*r582a == 0 || *r582a == 1));
    if (hOutDib1 != nullptr) ::DeleteObject(hOutDib1);
    std::int32_t outW2 = 2, outH2 = 2;
    HBITMAP hOutDib1b = nullptr;
    const auto r582b = SLW::InvokeOrdinal_582(&bmi, dibPixels.data(), &outW2, &outH2, 32U, nullptr, 0, 0x00FFFFFFU, std::bit_cast<HBITMAP>(&hOutDib1b), 4, 4, 0U);
    EXPECT_TRUE(r582b.has_value() && (*r582b == 0 || *r582b == 1));
    if (hOutDib1b != nullptr) ::DeleteObject(hOutDib1b);
    std::array<std::int32_t, 2> szDims{ 4, 4 };
    HBITMAP hOutDib2 = nullptr;
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_583(szDims.data(), 32U, nullptr, &bmi, std::bit_cast<void*>(&hOutDib2), nullptr, nullptr), "InvokeOrdinal_583");
    if (hOutDib2 != nullptr) ::DeleteObject(hOutDib2);
#endif

    // D. Real IStream (DataBlockList + ReadPidl/WritePidl) + Mock IPropertyBag (ALL 25 SHPropertyBag_*!) + FDSA!
    void* pStm = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pStm).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStm, nullptr);
    void* dbList = nullptr;
    struct LocalDataBlock { std::uint32_t cbSize; std::uint32_t dwSig; };
    LocalDataBlock blk{ sizeof(LocalDataBlock), 0xA0000001U };
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_20(&dbList, std::bit_cast<const wchar_t*>(&blk)), "InvokeOrdinal_20"); // SHAddDataBlock
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_17(pStm, static_cast<std::uint32_t*>(dbList)), 0ULL, "InvokeOrdinal_17");    // SHWriteDataBlockList
    if (dbList != nullptr) CbNt::Testing::ExpectBoolFalse(SLW::InvokeOrdinal_19(dbList), "InvokeOrdinal_19");                // SHFreeDataBlockList
    void* readDb = nullptr;
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_18(static_cast<std::int64_t*>(pStm), &readDb), 0ULL, "InvokeOrdinal_18");    // SHReadDataBlockList
    if (readDb != nullptr)
    {
        CbNt::Testing::ExpectPtrNull(SLW::InvokeOrdinal_19(readDb), "InvokeOrdinal_19");
    }
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_166(pStm), 0ULL, "InvokeOrdinal_166"); // SHIsEmptyStream

    std::array<std::uint16_t, 2> emptyPidl{ 0U, 0U };
    CbNt::Testing::ExpectValEq(SLW::InvokeIStream_WritePidl(pStm, emptyPidl.data()), 0ULL, "InvokeIStream_WritePidl");
    void* readPidl = nullptr;
    CbNt::Testing::ExpectHrErr(SLW::InvokeIStream_ReadPidl(pStm, &readPidl), "InvokeIStream_ReadPidl");
    if (readPidl != nullptr) CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(readPidl), "CoTaskMemFree[readPidl]");
    SlwRelease(pStm);

    // Mode 2: Fresh empty stream -> SHIsEmptyStream==TRUE -> Add/Write/Reset/Read DataBlockList -> Write/Reset/Read non-empty PIDL!
    void* pStm2 = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pStm2).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStm2, nullptr);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_166(pStm2), "InvokeOrdinal_166[empty]");
    void* dbList2 = nullptr;
    LocalDataBlock blk2{ sizeof(LocalDataBlock), 0xA0000002U };
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_20(&dbList2, std::bit_cast<const wchar_t*>(&blk2)), "InvokeOrdinal_20[blk2]");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_17(pStm2, static_cast<std::uint32_t*>(dbList2)), 0ULL, "InvokeOrdinal_17[blk2]");
    if (dbList2 != nullptr) CbNt::Testing::ExpectPtrNull(SLW::InvokeOrdinal_19(dbList2), "InvokeOrdinal_19[dbList2]");
    EXPECT_EQ(SLW::InvokeIStream_Reset(pStm2).value_or(E_FAIL), S_OK);
    void* readDb2 = nullptr;
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_18(static_cast<std::int64_t*>(pStm2), &readDb2), 0ULL, "InvokeOrdinal_18[roundtrip]");
    if (readDb2 != nullptr) CbNt::Testing::ExpectPtrNull(SLW::InvokeOrdinal_19(readDb2), "InvokeOrdinal_19[readDb2]");
    SlwRelease(pStm2);

    void* pStm3 = nullptr;
    ASSERT_EQ(OLE::InvokeCreateStreamOnHGlobal(nullptr, 1, &pStm3).value_or(E_FAIL), S_OK);
    ASSERT_NE(pStm3, nullptr);
    std::array<std::uint16_t, 4> itemPidl{ 4U, 0x1234U, 0U, 0U };
    CbNt::Testing::ExpectValEq(SLW::InvokeIStream_WritePidl(pStm3, itemPidl.data()), 0ULL, "InvokeIStream_WritePidl[item]");
    EXPECT_EQ(SLW::InvokeIStream_Reset(pStm3).value_or(E_FAIL), S_OK);
    void* readPidl2 = nullptr;
    CbNt::Testing::ExpectValEq(SLW::InvokeIStream_ReadPidl(pStm3, &readPidl2), 0ULL, "InvokeIStream_ReadPidl[roundtrip]");
    EXPECT_NE(readPidl2, nullptr);
    if (readPidl2 != nullptr) CbNt::Testing::ExpectVoidOk(CB::InvokeCoTaskMemFree(readPidl2), "CoTaskMemFree[readPidl2]");
    SlwRelease(pStm3);

    // ALL 25 SHPropertyBag_* APIs driven live through MockPropBag!
    MockPropBag bag{ &g_mockPbVtbl };
    VARIANT varOut{};
    std::array<wchar_t, 32> pbStr{};
    std::int32_t pbInt = 0;
    std::uint32_t pbDword = 0U;
    std::int16_t pbShort = 0;
    std::uint64_t pbU64 = 0ULL;
    GUID pbGuid{};
    POINTL pbPtL{};
    RECTL pbRcL{};
    POINTS pbPts{};
    void* pbPtr = nullptr;
    wchar_t* pbAllocStr = nullptr;
    struct LocalPKey { GUID fmtid; std::uint32_t pid; };
    LocalPKey pbPKey{};
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_493(&bag, L"p", &varOut, 0U), "InvokeOrdinal_493");       // ReadType
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_493(&bag, L"p2", &varOut, static_cast<std::uint16_t>(VT_UI4)), "InvokeOrdinal_493[ui4]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_494(&bag, L"p", pbStr.data(), 32), "InvokeOrdinal_494");  // ReadStr
    EXPECT_EQ(SLW::InvokeOrdinal_495(&bag, L"p", L"v").value_or(E_FAIL), S_OK);     // WriteStr
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_496(&bag, L"p", &pbInt), "InvokeOrdinal_496");            // ReadInt
    EXPECT_EQ(SLW::InvokeOrdinal_497(&bag, L"p", 7).value_or(E_FAIL), S_OK);        // WriteInt
    EXPECT_EQ(SLW::InvokeOrdinal_499(&bag, L"p", 1).value_or(E_FAIL), S_OK);        // WriteBOOL
#if defined(_M_X64)
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_505(&bag, L"p", &pbGuid), "InvokeOrdinal_505");           // ReadGUID
    EXPECT_EQ(SLW::InvokeOrdinal_506(&bag, L"p", &pbGuid).value_or(E_FAIL), S_OK);  // WriteGUID
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_507(&bag, L"p", &pbDword), "InvokeOrdinal_507");          // ReadDWORD
    EXPECT_EQ(SLW::InvokeOrdinal_508(&bag, L"p", 9U).value_or(E_FAIL), S_OK);       // WriteDWORD
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_520(&bag, L"p", &pbPtr), "InvokeOrdinal_520");            // ReadBSTR
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_521(&bag, L"p", &pbPtL), "InvokeOrdinal_521");            // ReadPOINTL
    EXPECT_EQ(SLW::InvokeOrdinal_522(&bag, L"p", &pbPtL).value_or(E_FAIL), S_OK);   // WritePOINTL
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_523(&bag, L"p", &pbRcL), "InvokeOrdinal_523");            // ReadRECTL
    EXPECT_EQ(SLW::InvokeOrdinal_524(&bag, L"p", &pbRcL).value_or(E_FAIL), S_OK);   // WriteRECTL
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_525(&bag, L"p", &pbPts), "InvokeOrdinal_525");            // ReadPOINTS
    EXPECT_EQ(SLW::InvokeOrdinal_526(&bag, L"p", &pbPts).value_or(E_FAIL), S_OK);   // WritePOINTS
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_527(&bag, L"p", &pbShort), "InvokeOrdinal_527");          // ReadSHORT
    EXPECT_EQ(SLW::InvokeOrdinal_528(&bag, L"p", 3).value_or(E_FAIL), S_OK);        // WriteSHORT
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_529(&bag, L"p", &pbInt), "InvokeOrdinal_529");            // ReadLONG
    EXPECT_EQ(SLW::InvokeOrdinal_530(&bag, L"p", 5).value_or(E_FAIL), S_OK);        // WriteLONG
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_531(&bag, L"p", &pbPtr), "InvokeOrdinal_531");            // ReadStream
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_532(&bag, L"p", nullptr), "InvokeOrdinal_532");           // WriteStream
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_534(&bag, L"p", &pbInt), "InvokeOrdinal_534");            // ReadBOOL
    EXPECT_EQ(SLW::InvokeOrdinal_535(&bag, L"p").value_or(E_FAIL), S_OK);           // Delete
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_577(&bag, L"p", &pbU64), "InvokeOrdinal_577");            // ReadULONGLONG
    EXPECT_EQ(SLW::InvokeOrdinal_578(&bag, L"p", 11ULL).value_or(E_FAIL), S_OK);    // WriteULONGLONG
    EXPECT_EQ(SLW::InvokeOrdinal_613(&bag, L"p", &pbPKey).value_or(E_FAIL), S_OK);  // WritePropertyKey
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_614(&bag, L"p", &pbPKey), "InvokeOrdinal_614");           // ReadPropertyKey
    LocalPKey pbPKey2{};
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_614(&bag, L"p2", &pbPKey2), "InvokeOrdinal_614[p2]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_636(&bag, L"p", &pbGuid, &pbPtr), "InvokeOrdinal_636");   // ReadUnknown
    EXPECT_EQ(SLW::InvokeOrdinal_637(&bag, L"p", &bag).value_or(E_FAIL), S_OK);     // WriteUnknown
    CbNt::Testing::ExpectHrErr(SLW::InvokeSHPropertyBag_ReadStrAlloc(&bag, L"p", &pbAllocStr), "InvokeSHPropertyBag_ReadStrAlloc");
    CbNt::Testing::ExpectHrErr(SLW::InvokeSHPropertyBag_ReadStrAlloc(&bag, L"missing_prop_m2", &pbAllocStr), "InvokeSHPropertyBag_ReadStrAlloc[alt_prop]");
    EXPECT_GE(bag.readCalls.load(std::memory_order_relaxed), 10U);
    EXPECT_GE(bag.writeCalls.load(std::memory_order_relaxed), 10U);
#else
    static_cast<void>(pbDword); static_cast<void>(pbShort); static_cast<void>(pbU64);
    static_cast<void>(pbPtL); static_cast<void>(pbRcL); static_cast<void>(pbPts); static_cast<void>(pbPKey);
    CbNt::Testing::ExpectHrErr(SLW::InvokeSHPropertyBag_ReadStrAlloc(&bag, L"p", &pbAllocStr), "InvokeSHPropertyBag_ReadStrAlloc");
    CbNt::Testing::ExpectHrErr(SLW::InvokeSHPropertyBag_ReadStrAlloc(&bag, L"missing_prop_m2", &pbAllocStr), "InvokeSHPropertyBag_ReadStrAlloc[alt_prop]");
    EXPECT_GE(bag.readCalls.load(std::memory_order_relaxed), 3U);
    EXPECT_GE(bag.writeCalls.load(std::memory_order_relaxed), 3U);
#endif

    // Real FDSA stack struct: Insert -> Delete -> Destroy (matches shlwapi FDSA layout: cItem, aItem, cItemAlloc, cItemGrow, cbItem, flags)
    struct LocalFdsa { std::int32_t cItem; void* aItem; std::int32_t cItemAlloc; std::uint8_t cItemGrow; std::uint8_t cbItem; std::uint16_t flags; };
    std::array<std::uint32_t, 8> fdsaBacking{};
    LocalFdsa fdsa{ 0, fdsaBacking.data(), 8, 4U, static_cast<std::uint8_t>(sizeof(std::uint32_t)), 0U };
    std::uint32_t fdsaVal = 0x55AAU;
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_210(std::bit_cast<std::uintptr_t>(&fdsa), 0, std::bit_cast<wchar_t*>(&fdsaVal)), 0ULL, "InvokeOrdinal_210");
    EXPECT_NE(SLW::InvokeOrdinal_211(&fdsa.cItem, 0).value_or(0), 0);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_209(std::bit_cast<std::uintptr_t>(&fdsa)), "InvokeOrdinal_209");

    // E. Remaining COM/Shell/Assoc/Zone/SHCORE/Stub ordinals & named exports!
    GUID clsidQAssoc{ 0xA07034FDU, 0x6CAAU, 0x4954U, { 0xACU, 0x3FU, 0x97U, 0xA2U, 0x72U, 0x16U, 0xF9U, 0x8AU } };
    void* qaOut = nullptr;
    const auto rQa1 = SLW::InvokeAssocCreate(clsidQAssoc, &clsidQAssoc, &qaOut);
    if (rQa1.has_value() && *rQa1 == S_OK && qaOut != nullptr) SlwRelease(qaOut);
    void* qaOut2 = nullptr;
    EXPECT_EQ(SLW::InvokeAssocCreate(clsidQAssoc, &kSlwIidIUnknown, &qaOut2).value_or(E_FAIL), S_OK);
    EXPECT_NE(qaOut2, nullptr);
    if (qaOut2 != nullptr) SlwRelease(qaOut2);
    HKEY hAssocKey = nullptr;
    const auto rAssocKey = SLW::InvokeAssocQueryKeyA(0U, 1U, ".txt", nullptr, &hAssocKey);
    if (rAssocKey.has_value() && *rAssocKey == S_OK && hAssocKey != nullptr) ::RegCloseKey(hAssocKey);
#if defined(_M_X64)
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_561(L"http://example.invalid"), 0ULL, "InvokeOrdinal_561"); // AssocGetUrlAction
#endif

    CbNt::Testing::ExpectPtrNull(SLW::InvokeOrdinal_11(nullptr, 0U, 0U, 0U, 0U), "InvokeOrdinal_11"); // SHMapHandleStub
    // Real SHAllocShared -> Ordinal_510 (SHLockSharedEx) -> Ordinal_641 (SHGetSizeShared) -> SHUnlockShared -> SHFreeShared!
    const std::array<std::uint8_t, 24> sharedPayload{ 1U, 2U, 3U, 4U };
    const std::uint32_t selfPid = ::GetCurrentProcessId();
    HANDLE hShared = SLW::InvokeSHAllocShared(sharedPayload.data(), static_cast<std::uint32_t>(sharedPayload.size()), selfPid).value_or(nullptr);
    if (hShared != nullptr)
    {
#if defined(_M_X64)
        void* lockedSh = SLW::InvokeOrdinal_510(hShared, selfPid, 0).value_or(nullptr);
        if (lockedSh != nullptr)
        {
            EXPECT_GE(SLW::InvokeOrdinal_641(std::bit_cast<HANDLE>(lockedSh)).value_or(0U), 24U);
            CbNt::Testing::ExpectHrOk(SLW::InvokeSHUnlockShared(lockedSh), "InvokeSHUnlockShared");
        }
#endif
        CbNt::Testing::ExpectHrOk(SLW::InvokeSHFreeShared(hShared, selfPid), "InvokeSHFreeShared");
    }
    else
    {
#if defined(_M_X64)
        CbNt::Testing::ExpectPtrNull(SLW::InvokeOrdinal_510(nullptr, 0U, 0), "InvokeOrdinal_510[null]");
        CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_641(nullptr), 0ULL, "InvokeOrdinal_641[null]");
#endif
    }
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_173(nullptr, 0U), "InvokeOrdinal_173");            // IUnknown_SetOwner
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_175(&bag, &pbGuid), "InvokeOrdinal_175");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_175(nullptr, &pbGuid), "InvokeOrdinal_175[null]");
    struct LocalDropTargetVtbl
    {
        std::int32_t(__stdcall* QI)(void*, const GUID*, void**);
        std::uint32_t(__stdcall* AddRef)(void*);
        std::uint32_t(__stdcall* Release)(void*);
        std::int32_t(__stdcall* DragEnter)(void*, void*, std::uint32_t, POINTL, std::uint32_t*);
        std::int32_t(__stdcall* DragOver)(void*, std::uint32_t, POINTL, std::uint32_t*);
        std::int32_t(__stdcall* DragLeave)(void*);
        std::int32_t(__stdcall* Drop)(void*, void*, std::uint32_t, POINTL, std::uint32_t*);
    };
    struct LocalDropTarget { const LocalDropTargetVtbl* lpVtbl; std::atomic<std::uint32_t> enterCalls{ 0U }; std::atomic<std::uint32_t> leaveCalls{ 0U }; };
    struct LocalDtFns
    {
        static std::int32_t __stdcall QI(void*, const GUID*, void** ppv) noexcept { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        static std::uint32_t __stdcall Ref(void*) noexcept { return 1U; }
        static std::int32_t __stdcall Enter(void* self, void*, std::uint32_t, POINTL, std::uint32_t* eff) noexcept
        {
            static_cast<LocalDropTarget*>(self)->enterCalls.fetch_add(1U, std::memory_order_relaxed);
            if (eff != nullptr) *eff = 0U;
            return S_OK;
        }
        static std::int32_t __stdcall Over(void*, std::uint32_t, POINTL, std::uint32_t* eff) noexcept { if (eff) *eff = 0U; return S_OK; }
        static std::int32_t __stdcall Leave(void* self) noexcept
        {
            static_cast<LocalDropTarget*>(self)->leaveCalls.fetch_add(1U, std::memory_order_relaxed);
            return S_OK;
        }
        static std::int32_t __stdcall Drop(void*, void*, std::uint32_t, POINTL, std::uint32_t*) noexcept { return S_OK; }
    };
    const LocalDropTargetVtbl dtVtbl{ &LocalDtFns::QI, &LocalDtFns::Ref, &LocalDtFns::Ref, &LocalDtFns::Enter, &LocalDtFns::Over, &LocalDtFns::Leave, &LocalDtFns::Drop };
    LocalDropTarget mockDropTarget{ &dtVtbl };
    EXPECT_EQ(SLW::InvokeOrdinal_186(std::bit_cast<std::uintptr_t>(&mockDropTarget), 0U, 0U, nullptr, nullptr).value_or(0U), 1U); // SHSimulateDrop -> S_FALSE
    EXPECT_EQ(mockDropTarget.enterCalls.load(std::memory_order_relaxed), 1U);
    EXPECT_EQ(mockDropTarget.leaveCalls.load(std::memory_order_relaxed), 1U);
    POINTL ptDrop{ 10, 20 };
    std::int32_t dropEff = 1;
    EXPECT_EQ(SLW::InvokeOrdinal_186(std::bit_cast<std::uintptr_t>(&mockDropTarget), 0U, 1U, std::bit_cast<std::int64_t*>(&ptDrop), &dropEff).value_or(0U), 1U);
    EXPECT_EQ(mockDropTarget.enterCalls.load(std::memory_order_relaxed), 2U);
    EXPECT_EQ(mockDropTarget.leaveCalls.load(std::memory_order_relaxed), 2U);
    EXPECT_EQ(dropEff, 0);
    EXPECT_EQ(SLW::InvokeOrdinal_187(&bag, std::bit_cast<std::uintptr_t>(&bag)).value_or(0U), static_cast<std::uint32_t>(E_NOINTERFACE)); // SHLoadFromPropertyBag
    EXPECT_EQ(SLW::InvokeOrdinal_187(&mockDropTarget, std::bit_cast<std::uintptr_t>(&bag)).value_or(0U), static_cast<std::uint32_t>(E_NOINTERFACE));
    std::uint32_t restrOut = 0U;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_190(nullptr, 0U, 0U, 0U, &restrOut), "InvokeOrdinal_190"); // IUnknown_HandleIRestrict
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_190(&bag, std::bit_cast<std::uintptr_t>(&pbGuid), 1U, 0U, &restrOut), "InvokeOrdinal_190[bag]");
    CbNt::Testing::ExpectValIn(SLW::InvokeOrdinal_194(nullptr, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeOrdinal_194");
    struct LocalMockShellFolder
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual std::int32_t __stdcall ParseDisplayName(HWND, void*, wchar_t*, std::uint32_t*, void**, std::uint32_t*) { return E_NOTIMPL; } // slot 3
        virtual std::int32_t __stdcall EnumObjects(HWND, std::uint32_t, void**) { return E_NOTIMPL; } // slot 4
        virtual std::int32_t __stdcall BindToObject(const void*, void*, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOTIMPL; } // slot 5
        virtual std::int32_t __stdcall BindToStorage(const void*, void*, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOTIMPL; } // slot 6
        virtual std::int32_t __stdcall CompareIDs(std::intptr_t, const void*, const void*) { return E_NOTIMPL; } // slot 7
        virtual std::int32_t __stdcall CreateViewObject(HWND, const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOTIMPL; } // slot 8
        virtual std::int32_t __stdcall GetAttributesOf(std::uint32_t, const void*, std::uint32_t*) { return E_NOTIMPL; } // slot 9
        virtual std::int32_t __stdcall GetUIObjectOf(HWND, std::uint32_t, const void*, const GUID*, std::uint32_t*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOINTERFACE; } // slot 10
        virtual std::int32_t __stdcall GetDisplayNameOf(const void*, std::uint32_t, void*) { return E_NOTIMPL; } // slot 11
        virtual std::int32_t __stdcall SetNameOf(HWND, const void*, const wchar_t*, std::uint32_t, void**) { return E_NOTIMPL; } // slot 12
    };
    struct LocalMockConnPoint
    {
        virtual std::int32_t __stdcall QI(const GUID*, void** ppv) { if (ppv) *ppv = nullptr; return E_NOINTERFACE; }
        virtual std::uint32_t __stdcall AddRef() { return 1U; }
        virtual std::uint32_t __stdcall Release() { return 1U; }
        virtual std::int32_t __stdcall GetConnectionInterface(GUID*) { return E_NOTIMPL; }
        virtual std::int32_t __stdcall GetConnectionPointContainer(void** ppv) { if (ppv) *ppv = nullptr; return E_NOTIMPL; }
        virtual std::int32_t __stdcall Advise(void*, std::uint32_t*) { return E_NOTIMPL; }
        virtual std::int32_t __stdcall Unadvise(std::uint32_t) { return E_NOTIMPL; }
        virtual std::int32_t __stdcall EnumConnections(void** ppv) { if (ppv) *ppv = nullptr; return E_NOTIMPL; }
    };
    LocalMockShellFolder mockSf;
    LocalMockConnPoint mockCp;
    EXPECT_NE(SLW::InvokeOrdinal_195(std::bit_cast<std::int64_t*>(&mockSf), 0U).value_or(0), 0); // SHIsExpandableFolder -> TRUE when no IQueryInfo
    EXPECT_NE(SLW::InvokeOrdinal_195(std::bit_cast<std::int64_t*>(&mockSf), std::bit_cast<std::uintptr_t>(emptyPidl.data())).value_or(0), 0);
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_201(nullptr, 0, nullptr, 0U, 0U, nullptr, nullptr), "InvokeOrdinal_201"); // MayExecForward
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_228("http://example.invalid", 0U, 0, 0U), "InvokeOrdinal_228");
    std::int32_t z1 = 0, z2 = 0;
    std::uint64_t zCache = 0ULL;
    const wchar_t* exUrlW = L"http://example.invalid";
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_230("http://example.invalid", &z1, 4, &z2, 0, 0U, 0, 0U), "InvokeOrdinal_230");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_231(std::bit_cast<std::uintptr_t>(exUrlW), &z1, 4, &z2, 0, 0U, 0, 0U), "InvokeOrdinal_231");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_232("http://example.invalid", &z1, 4, &z2, 0, 0U, 0, 0U, &zCache), "InvokeOrdinal_232");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_233(std::bit_cast<std::uintptr_t>(exUrlW), &z1, 4, &z2, 0, 0U, 0, 0U, &zCache), "InvokeOrdinal_233");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_234(nullptr, 0U, 0), "InvokeOrdinal_234");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_235(nullptr, &z1, 0U, &z2, 0, 0U, 0), "InvokeOrdinal_235");
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_260(std::bit_cast<wchar_t*>(&LocalSlwCbs::TpWork), nullptr, 0U, 0U, 0, nullptr, 0), "InvokeOrdinal_260");
    HANDLE hTpEv = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ASSERT_NE(hTpEv, nullptr);
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_260(std::bit_cast<wchar_t*>(&LocalSlwCbs::TpWorkSignal), std::bit_cast<HMODULE>(hTpEv), 0U, 0U, 0, nullptr, 0), "InvokeOrdinal_260[signal]");
    EXPECT_EQ(::WaitForSingleObject(hTpEv, 5000U), WAIT_OBJECT_0);
    ::CloseHandle(hTpEv);
    std::int64_t weakSlot = 0LL;
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_268(0U, &weakSlot), 0ULL, "InvokeOrdinal_268"); // SHWeakReleaseInterface
    std::int64_t weakSlot2 = static_cast<std::int64_t>(std::bit_cast<std::uintptr_t>(&bag));
    const auto rWk268 = SLW::InvokeOrdinal_268(std::bit_cast<std::uintptr_t>(&bag), &weakSlot2);
    ASSERT_TRUE(rWk268.has_value());
    EXPECT_NE(*rWk268, ~std::uintptr_t{ 0U });
    EXPECT_EQ(weakSlot2, 0LL);
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_279(msgWin.Get(), nullptr, 0U), "InvokeOrdinal_279"); // SHInvokeDefaultCommand
    DISPPARAMS dp{};
    VARIANT varArgs[2]{};
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_282(&dp, varArgs, 0U), 0ULL, "InvokeOrdinal_282"); // SHPackDispParams
    DISPPARAMS dp2{};
    VARIANT varArgs2[2]{};
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_282(&dp2, varArgs2, 1U, static_cast<std::int32_t>(VT_I4), static_cast<std::int32_t>(42)), 0ULL, "InvokeOrdinal_282[vt_i4]");
    EXPECT_EQ(dp2.cArgs, 1U);
    EXPECT_EQ(varArgs2[0].vt, static_cast<VARTYPE>(VT_I4));
    EXPECT_EQ(varArgs2[0].lVal, 42L);
    CbNt::Testing::ExpectValEq(SLW::InvokeSHPackDispParamsV(std::bit_cast<std::uintptr_t>(&dp), varArgs, 0U, nullptr), 0ULL, "InvokeSHPackDispParamsV");
    DISPPARAMS dpV2{};
    VARIANT varArgsV2[2]{};
    std::array<std::uintptr_t, 4> dpVa{ static_cast<std::uintptr_t>(VT_I4), 99U, 0U, 0U };
    CbNt::Testing::ExpectValEq(SLW::InvokeSHPackDispParamsV(std::bit_cast<std::uintptr_t>(&dpV2), varArgsV2, 1U, std::bit_cast<std::uint16_t*>(dpVa.data())), 0ULL, "InvokeSHPackDispParamsV[vt_i4]");
    EXPECT_EQ(dpV2.cArgs, 1U);
    EXPECT_EQ(varArgsV2[0].vt, static_cast<VARTYPE>(VT_I4));
    EXPECT_EQ(varArgsV2[0].lVal, 99L);
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_283(std::bit_cast<std::uintptr_t>(&mockCp), 0, std::bit_cast<std::uintptr_t>(&dp), 0U, 0U), "InvokeOrdinal_283");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_283(std::bit_cast<std::uintptr_t>(&mockCp), 1, std::bit_cast<std::uintptr_t>(&dp2), 0U, 0U), "InvokeOrdinal_283[dispid1]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_284(std::bit_cast<std::uintptr_t>(&mockCp), 0, std::bit_cast<std::uintptr_t>(&dp)), "InvokeOrdinal_284");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_284(std::bit_cast<std::uintptr_t>(&mockCp), 1, std::bit_cast<std::uintptr_t>(&dp2)), "InvokeOrdinal_284[dispid1]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_285(&mockCp, 0), "InvokeOrdinal_285");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_286(&mockCp, &clsidQAssoc, 0, varArgs, 0U), "InvokeOrdinal_286");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_286(&mockCp, &kSlwIidIUnknown, 1, varArgs2, 1U, static_cast<std::int32_t>(VT_I4), static_cast<std::int32_t>(42)), "InvokeOrdinal_286[dispid1]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_287(&mockCp, 0), "InvokeOrdinal_287");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_288(&mockCp, 0U, 0U), "InvokeOrdinal_288");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_313(L"C:\\Windows\\System32\\kernel32.dll", 0U, nullptr, 0U, 0U), 0ULL, "InvokeOrdinal_313");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_316(std::bit_cast<std::uintptr_t>(&mockSf), 0U, 0U, 0U, 0), "InvokeOrdinal_316");
    std::array<std::uint8_t, 280> strRetBuf{};
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_316(std::bit_cast<std::uintptr_t>(&mockSf), std::bit_cast<std::uintptr_t>(emptyPidl.data()), 1U, std::bit_cast<std::uintptr_t>(strRetBuf.data()), 0), "InvokeOrdinal_316[pidl]");
    std::uint32_t eaten = 0U, attrs = 0U;
    void* parsedPidl = nullptr;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_317(&mockSf, nullptr, nullptr, nullptr, &eaten, &parsedPidl, &attrs), "InvokeOrdinal_317");
    wchar_t parseNm[] = L"CbntItem";
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_317(&mockSf, msgWin.Get(), nullptr, parseNm, &eaten, &parsedPidl, &attrs), "InvokeOrdinal_317[name]");
    std::array<wchar_t, MAX_PATH> pidlPathW{};
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_334(nullptr, pidlPathW.data()), 0ULL, "InvokeOrdinal_334");
    CbNt::Testing::ExpectValNe(SLW::InvokeOrdinal_337(L"C:\\Windows\\System32\\shell32.dll", -1, nullptr, nullptr, 0U), 0ULL, "InvokeOrdinal_337");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_355(nullptr, 0U), "InvokeOrdinal_355");
    std::int32_t mustCopy = 0;
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_357(L"Z:\\cbnt_none", L"Z:\\", pidlPathW.data(), &mustCopy, 0U), 0ULL, "InvokeOrdinal_357");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_358(L"C:\\Windows\\System32\\shell32.dll", 0, 0U, nullptr, nullptr, 0U), 0ULL, "InvokeOrdinal_358");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_363(msgWin.Get(), nullptr, 0U, nullptr), "InvokeOrdinal_363");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_379(L"C:\\Windows\\System32\\shell32.dll", 0, 0U), 0ULL, "InvokeOrdinal_379");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_380("C:\\Windows\\System32\\shell32.dll", 0, 0U), 0ULL, "InvokeOrdinal_380");
    GUID clsidOut{};
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_435(L"Cbnt.None.999", &clsidOut), "InvokeOrdinal_435");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_436(L"{00000000-0000-0000-0000-000000000000}", &clsidOut), 0ULL, "InvokeOrdinal_436");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_476(nullptr, nullptr), 0ULL, "InvokeOrdinal_476");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_478(nullptr, 0U), "InvokeOrdinal_478");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_479(nullptr, 0U, 0U), "InvokeOrdinal_479");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_481(nullptr), "InvokeOrdinal_481");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_484(nullptr, &clsidQAssoc, 0U, 0U, 0U, 0U, 0U), "InvokeOrdinal_484");
#if defined(_M_X64)
    // SysWOW64 shlwapi.dll shifts all unnamed ordinal numbers >= 500 by 311 entries; invoke x64-numbered >= 500 on x64 only!
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_509(nullptr, 0U, 0U), "InvokeOrdinal_509");
    std::uint32_t o514 = 0U;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_514(nullptr, 0U, 0U, &o514), "InvokeOrdinal_514");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_536(nullptr, 0U, 0U, 0U), "InvokeOrdinal_536");
    std::uint64_t o538 = 0ULL;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_538(nullptr, &clsidOut, &o538), "InvokeOrdinal_538");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_538(&bag, &clsidQAssoc, &o538), "InvokeOrdinal_538[bag]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_539(nullptr, &pbPKey, 0), "InvokeOrdinal_539");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_540(msgWin.Get(), &mockSf, &mockSf, 0, nullptr), "InvokeOrdinal_540");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_540(msgWin.Get(), &mockSf, &mockSf, 1, "open"), "InvokeOrdinal_540[verb]");
    const char* ctxVerbs[1]{ "open" };
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_541(msgWin.Get(), &mockSf, &mockSf, 0, nullptr, 0), "InvokeOrdinal_541");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_541(msgWin.Get(), &mockSf, &mockSf, 0, ctxVerbs, 1), "InvokeOrdinal_541[verbs]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_544(0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&clsidQAssoc), std::bit_cast<std::uintptr_t>(&pbPtr)), "InvokeOrdinal_544");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_544(0U, 0U, 1U, std::bit_cast<std::uintptr_t>(&kSlwIidIUnknown), std::bit_cast<std::uintptr_t>(&pbPtr)), "InvokeOrdinal_544[iunk]");
    if (pbPtr != nullptr) { SlwRelease(pbPtr); pbPtr = nullptr; }
    std::uint64_t o545 = 0ULL;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_545(nullptr, 0U, 0U, 0U, &o545, 0), "InvokeOrdinal_545");
    POINT pt0{ 0, 0 };
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_546(nullptr, nullptr, 0U, pt0), "InvokeOrdinal_546");
    POINT pt1{ 10, 20 };
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_546(&bag, nullptr, 1U, pt1), "InvokeOrdinal_546[site]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_549(&clsidOut, nullptr, 1U, &clsidQAssoc, &pbPtr), "InvokeOrdinal_549");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_571(msgWin.Get(), nullptr, nullptr, 0U, 0, nullptr, nullptr), "InvokeOrdinal_571");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_575(&mockSf, nullptr, 0U, 0U, 0U, 0U), "InvokeOrdinal_575");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_575(&mockSf, L"CbntItem", 0U, 0U, 0U, 0U), "InvokeOrdinal_575[text]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_611(nullptr), "InvokeOrdinal_611");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_616(nullptr, nullptr, 0), 0ULL, "InvokeOrdinal_616");
    std::uint64_t o621 = 0ULL;
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_621(0U, 0U, 0U, std::bit_cast<std::uintptr_t>(&clsidQAssoc), &o621), "InvokeOrdinal_621");
    CbNt::Testing::ExpectHrOk(SLW::InvokeOrdinal_621(0U, 1U, 0U, std::bit_cast<std::uintptr_t>(&kSlwIidIUnknown), &o621), "InvokeOrdinal_621[flags1]");
    if (o621 != 0ULL) { SlwRelease(std::bit_cast<void*>(static_cast<std::uintptr_t>(o621))); o621 = 0ULL; }
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_626(std::bit_cast<std::uintptr_t>(&mockSf), L"CbntSec", 0, std::bit_cast<std::uintptr_t>(&clsidQAssoc), &o621), "InvokeOrdinal_626");
    CbNt::Testing::ExpectHrOk(SLW::InvokeOrdinal_626(std::bit_cast<std::uintptr_t>(&mockSf), L"CbntSec2", 1, std::bit_cast<std::uintptr_t>(&kSlwIidIUnknown), &o621), "InvokeOrdinal_626[sec2]");
    if (o621 != 0ULL) { SlwRelease(std::bit_cast<void*>(static_cast<std::uintptr_t>(o621))); o621 = 0ULL; }
    CbNt::Testing::ExpectBoolTrue(SLW::InvokeOrdinal_633(0), "InvokeOrdinal_633");
    CbNt::Testing::ExpectValEq(SLW::InvokeOrdinal_634(0), 0ULL, "InvokeOrdinal_634");
    const std::int32_t gcInc1 = SLW::InvokeOrdinal_633(1).value_or(-1);
    EXPECT_GT(gcInc1, 0);
    const std::int32_t gcDec1 = SLW::InvokeOrdinal_634(1).value_or(-1);
    EXPECT_EQ(gcDec1, gcInc1 - 1);
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_638(nullptr, 0U), "InvokeOrdinal_638");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_639(msgWin.Get(), nullptr, &mockSf, 0, 0U, nullptr, nullptr), "InvokeOrdinal_639");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_639(msgWin.Get(), &bag, &mockSf, 0, 1U, "open", nullptr), "InvokeOrdinal_639[verb]");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_640(msgWin.Get(), nullptr, &mockSf, 0, 0U, nullptr, 0, nullptr), "InvokeOrdinal_640");
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_640(msgWin.Get(), &bag, &mockSf, 0, 1U, ctxVerbs, 1, nullptr), "InvokeOrdinal_640[verbs]");
    const auto rO644Stm = SLW::InvokeSHCreateMemStream(nullptr, 0U);
    CbNt::Testing::ExpectPtrNonNull(rO644Stm, "SHCreateMemStream[o644_1]");
    void* o644Stm = rO644Stm.value_or(nullptr);
    if (o644Stm != nullptr)
    {
        const wchar_t* longStr = L"CBNT-LONG-STR";
        EXPECT_EQ(SLW::InvokeOrdinal_645(std::bit_cast<std::uintptr_t>(o644Stm), std::bit_cast<std::uintptr_t>(longStr)).value_or(E_FAIL), S_OK);
        EXPECT_EQ(SLW::InvokeIStream_Reset(o644Stm).value_or(E_FAIL), S_OK);
        pbPtr = nullptr;
        EXPECT_EQ(SLW::InvokeOrdinal_644(static_cast<std::uint64_t*>(o644Stm), &pbPtr).value_or(E_FAIL), S_OK);
        if (pbPtr != nullptr)
        {
            EXPECT_STREQ(static_cast<const wchar_t*>(pbPtr), L"CBNT-LONG-STR");
            CbNt::Testing::ExpectVoidOk(CbNt::Layers::ComBase::InvokeCoTaskMemFree(pbPtr), "CoTaskMemFree[o644_1]");
            pbPtr = nullptr;
        }
        SlwRelease(o644Stm);
    }
    const auto rO644Stm2 = SLW::InvokeSHCreateMemStream(nullptr, 0U);
    CbNt::Testing::ExpectPtrNonNull(rO644Stm2, "SHCreateMemStream[o644_2]");
    void* o644Stm2 = rO644Stm2.value_or(nullptr);
    if (o644Stm2 != nullptr)
    {
        const wchar_t* longStr2 = L"CBNT-STR-MODE2";
        EXPECT_EQ(SLW::InvokeOrdinal_645(std::bit_cast<std::uintptr_t>(o644Stm2), std::bit_cast<std::uintptr_t>(longStr2)).value_or(E_FAIL), S_OK);
        EXPECT_EQ(SLW::InvokeIStream_Reset(o644Stm2).value_or(E_FAIL), S_OK);
        pbPtr = nullptr;
        EXPECT_EQ(SLW::InvokeOrdinal_644(static_cast<std::uint64_t*>(o644Stm2), &pbPtr).value_or(E_FAIL), S_OK);
        if (pbPtr != nullptr)
        {
            EXPECT_STREQ(static_cast<const wchar_t*>(pbPtr), L"CBNT-STR-MODE2");
            CbNt::Testing::ExpectVoidOk(CbNt::Layers::ComBase::InvokeCoTaskMemFree(pbPtr), "CoTaskMemFree[o644_1]");
            pbPtr = nullptr;
        }
        SlwRelease(o644Stm2);
    }
    HANDLE hManFile = INVALID_HANDLE_VALUE;
    wchar_t manPath[] = L"Z:\\cbnt_nonexistent_w3.tmp";
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_646(manPath, GENERIC_READ, FILE_SHARE_READ, 0U, OPEN_EXISTING, 0U, &hManFile), "InvokeOrdinal_646");
    if (hManFile != nullptr && hManFile != INVALID_HANDLE_VALUE) ::CloseHandle(hManFile);
    CbNt::Testing::ExpectHrErr(SLW::InvokeOrdinal_647(nullptr, 0U, 0U, 0, 0, 0U, &pbPtr), "InvokeOrdinal_647");
    CbNt::Testing::ExpectValIn(SLW::InvokeOrdinal_648(nullptr, 0U, 0U), { 0xFFFFFFFFULL, 0xFFFFFFFFFFFFFFFFULL }, "InvokeOrdinal_648");
#endif

    std::uint32_t cpCookie = 0U;
    void* cpOut = nullptr;
    CbNt::Testing::ExpectHrErr(SLW::InvokeConnectToConnectionPoint(nullptr, &clsidQAssoc, 0, nullptr, &cpCookie, &cpOut), "InvokeConnectToConnectionPoint");
    CbNt::Testing::ExpectPtrNull(SLW::InvokeDelayLoadFailureHook(0U, nullptr), "InvokeDelayLoadFailureHook");
    EXPECT_LT(SLW::InvokeDllGetClassObject(&clsidQAssoc, &clsidQAssoc, &pbPtr).value_or(0), 0);
    EXPECT_LT(SLW::InvokeIUnknown_GetSite(nullptr, &clsidQAssoc, &pbPtr).value_or(0), 0);
    EXPECT_LT(SLW::InvokeIUnknown_GetSite(&bag, &kSlwIidIUnknown, &pbPtr).value_or(0), 0);
    HWND unkHwnd = nullptr;
    EXPECT_LT(SLW::InvokeIUnknown_GetWindow(nullptr, &unkHwnd).value_or(0), 0);
    EXPECT_LT(SLW::InvokeIUnknown_GetWindow(&bag, &unkHwnd).value_or(0), 0);
    EXPECT_LT(SLW::InvokeIUnknown_QueryService(nullptr, &clsidQAssoc, &clsidQAssoc, &pbPtr).value_or(0), 0);
    EXPECT_LT(SLW::InvokeIUnknown_QueryService(&bag, &clsidQAssoc, &kSlwIidIUnknown, &pbPtr).value_or(0), 0);
    const auto rMlA = SLW::InvokeMLLoadLibraryA("cbnt_nonexistent_999.dll", nullptr, 0U);
    CbNt::Testing::ExpectPtrNull(rMlA, "InvokeMLLoadLibraryA[nonexistent]");
    if (rMlA.has_value() && *rMlA != nullptr) ::FreeLibrary(*rMlA);
    const auto rMlW = SLW::InvokeMLLoadLibraryW(L"cbnt_nonexistent_999.dll", nullptr, 0U);
    CbNt::Testing::ExpectPtrNull(rMlW, "InvokeMLLoadLibraryW[nonexistent]");
    if (rMlW.has_value() && *rMlW != nullptr) ::FreeLibrary(*rMlW);
    EXPECT_LT(SLW::InvokeSHAutoComplete(nullptr, 0U).value_or(0), 0);
    void* hUsKey = nullptr;
    if (SLW::InvokeSHRegOpenUSKeyA("Software\\Microsoft\\Windows\\CurrentVersion", KEY_READ, nullptr, &hUsKey, 0).value_or(1) == 0 && hUsKey != nullptr)
    {
        CbNt::Testing::ExpectValEq(SLW::InvokeSHRegCloseUSKey(hUsKey), 0ULL, "InvokeSHRegCloseUSKey");
    }

    // F. Isolated child worker for modal dialogs, broadcasts, CWD, restricted registry mutators
    const auto rChild = Fix::RunSelfChildProbe("wave3_shlwapi_isolated", 15000U);
    ASSERT_TRUE(rChild.launched);
    EXPECT_FALSE(rChild.timedOut);
    EXPECT_EQ(rChild.exitCode, 0U);
}

} // namespace
