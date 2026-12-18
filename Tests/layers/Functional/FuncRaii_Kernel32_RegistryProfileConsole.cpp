/// @file FuncRaii_Kernel32_RegistryProfileConsole.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (Registry, Profile/INI, Atom Table, Termsrv & PseudoConsole).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/Kernel32Exports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <TlHelp32.h>
#include <processsnapshot.h>
#include <sddl.h>
#include <winver.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace
{
namespace K32 = CbNt::Layers::Kernel32;
using namespace CbNt::Testing;

struct AlignedAclBuf
{
    ACL hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommPropBuf
{
    COMMPROP hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedDcbBuf
{
    DCB hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedCommConfigBuf
{
    COMMCONFIG hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedOverlappedBuf
{
    OVERLAPPED hdr{};
    std::array<std::uint8_t, 256U> pad{};
};

struct AlignedContextBuf
{
    alignas(16) CONTEXT hdr{};
    std::array<std::uint8_t, 512U> pad{};
};

[[maybe_unused]] inline HANDLE MakeBogusHandle() noexcept
{
    return std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HMODULE MakeBogusModule() noexcept
{
    return std::bit_cast<HMODULE>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HRSRC MakeBogusRsrc() noexcept
{
    return std::bit_cast<HRSRC>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HWND MakeBogusHwnd() noexcept
{
    return std::bit_cast<HWND>(static_cast<std::uintptr_t>(0x0000CAFEU));
}

[[maybe_unused]] inline HGLOBAL MakeBogusGlobal() noexcept
{
    return std::bit_cast<HGLOBAL>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline HKEY MakeBogusHkey() noexcept
{
    return std::bit_cast<HKEY>(static_cast<std::uintptr_t>(0x12345678U));
}

[[maybe_unused]] inline void CopyWideLocal(wchar_t* dst, std::size_t cap, const wchar_t* src) noexcept
{
    if (dst == nullptr || cap == 0U)
    {
        return;
    }
    if (src == nullptr)
    {
        dst[0] = L'\0';
        return;
    }
    const std::size_t len = std::char_traits<wchar_t>::length(src);
    const std::size_t n = (len < (cap - 1U)) ? len : (cap - 1U);
    std::char_traits<wchar_t>::copy(dst, src, n);
    dst[n] = L'\0';
}

[[maybe_unused]] inline std::string WideToAnsiLocal(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0)
    {
        return {};
    }
    std::string out(static_cast<std::size_t>(needed), '\0');
    ::WideCharToMultiByte(
        CP_ACP, 0U, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

} // namespace

TEST(Func_RaiiKernel32_RegistryProfileConsole, LiveRegistryIniProfileAtomTermsrvAndPseudoConsole)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Live volatile HKCU registry (RegCreateKeyExA/W, OpenKeyExA/W, QueryValueExA/W, GetValueA/W, QueryInfoKeyA/W, EnumKeyExA/W, EnumValueA/W, NotifyChangeKeyValue, OpenCurrentUser, OpenUserClassesRoot, CopyTreeW, Delete*)
    {
        ScopedVolatileRegKey rootKey(L"k32_raii_reg");
        ASSERT_TRUE(rootKey.Valid());

        HKEY hSubW = nullptr;
        std::uint32_t disp = 0U;
        ExpectWin32Ok(K32::InvokeRegCreateKeyExW(rootKey.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubW, &disp), "RegCreateKeyExW[live]");
        ASSERT_NE(hSubW, nullptr);
        HKEY hSubA = nullptr;
        ExpectWin32Ok(K32::InvokeRegCreateKeyExA(rootKey.Get(), "SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubA, &disp), "RegCreateKeyExA[live]");
        ASSERT_NE(hSubA, nullptr);

        const wchar_t valW[] = L"K32RegValW";
        const char valA[] = "K32RegValA";
        ASSERT_EQ(::RegSetValueExW(hSubW, L"V1", 0U, REG_SZ, std::bit_cast<const BYTE*>(&valW[0]), static_cast<DWORD>(sizeof(valW))), ERROR_SUCCESS);
        ASSERT_EQ(::RegSetValueExA(hSubA, "V1", 0U, REG_SZ, std::bit_cast<const BYTE*>(&valA[0]), static_cast<DWORD>(sizeof(valA))), ERROR_SUCCESS);

        HKEY hRoW = nullptr;
        ExpectWin32Ok(K32::InvokeRegOpenKeyExW(rootKey.Get(), L"SubW", 0U, KEY_READ, &hRoW), "RegOpenKeyExW[live]");
        if (hRoW != nullptr) { ExpectWin32Ok(K32::InvokeRegCloseKey(hRoW), "RegCloseKey[roW]"); }
        HKEY hRoA = nullptr;
        ExpectWin32Ok(K32::InvokeRegOpenKeyExA(rootKey.Get(), "SubA", 0U, KEY_READ, &hRoA), "RegOpenKeyExA[live]");
        if (hRoA != nullptr) { ExpectWin32Ok(K32::InvokeRegCloseKey(hRoA), "RegCloseKey[roA]"); }

        std::uint32_t qType = 0U, reqLen = 0U;
        ExpectWin32Ok(K32::InvokeRegQueryValueExW(hSubW, L"V1", nullptr, &qType, nullptr, &reqLen), "RegQueryValueExW[size_query]");
        std::vector<std::uint8_t> bufW(reqLen > 0U ? reqLen : 32U, 0U);
        ExpectWin32Ok(K32::InvokeRegQueryValueExW(hSubW, L"V1", nullptr, &qType, bufW.data(), &reqLen), "RegQueryValueExW[fill]");

        std::uint32_t reqLenA = 0U;
        ExpectWin32Ok(K32::InvokeRegQueryValueExA(hSubA, "V1", nullptr, &qType, nullptr, &reqLenA), "RegQueryValueExA[size_query]");
        std::vector<std::uint8_t> bufA(reqLenA > 0U ? reqLenA : 32U, 0U);
        ExpectWin32Ok(K32::InvokeRegQueryValueExA(hSubA, "V1", nullptr, &qType, bufA.data(), &reqLenA), "RegQueryValueExA[fill]");

        std::uint32_t gvW = 0U;
        ExpectWin32Ok(K32::InvokeRegGetValueW(rootKey.Get(), L"SubW", L"V1", RRF_RT_REG_SZ, &qType, nullptr, &gvW), "RegGetValueW[size_query]");
        std::vector<std::uint8_t> gvBufW(gvW > 0U ? gvW : 32U, 0U);
        ExpectWin32Ok(K32::InvokeRegGetValueW(rootKey.Get(), L"SubW", L"V1", RRF_RT_ANY, &qType, gvBufW.data(), &gvW), "RegGetValueW[fill]");

        std::uint32_t gvA = 0U;
        ExpectWin32Ok(K32::InvokeRegGetValueA(rootKey.Get(), "SubA", "V1", RRF_RT_REG_SZ, &qType, nullptr, &gvA), "RegGetValueA[size_query]");
        std::vector<std::uint8_t> gvBufA(gvA > 0U ? gvA : 32U, 0U);
        ExpectWin32Ok(K32::InvokeRegGetValueA(rootKey.Get(), "SubA", "V1", RRF_RT_ANY, &qType, gvBufA.data(), &gvA), "RegGetValueA[fill]");

        std::uint32_t cSub = 0U, maxSub = 0U, maxCls = 0U, cVal = 0U, maxVN = 0U, maxVL = 0U, sdLen = 0U;
        FILETIME ft{};
        ExpectWin32Ok(K32::InvokeRegQueryInfoKeyW(rootKey.Get(), nullptr, nullptr, nullptr, &cSub, &maxSub, &maxCls, &cVal, &maxVN, &maxVL, &sdLen, &ft), "RegQueryInfoKeyW[live]");
        ExpectWin32Err(K32::InvokeRegQueryInfoKeyW(MakeBogusHkey(), nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "RegQueryInfoKeyW[invalid]");
        ExpectWin32Ok(K32::InvokeRegQueryInfoKeyA(rootKey.Get(), nullptr, nullptr, nullptr, &cSub, &maxSub, &maxCls, &cVal, &maxVN, &maxVL, &sdLen, &ft), "RegQueryInfoKeyA[live]");
        ExpectWin32Err(K32::InvokeRegQueryInfoKeyA(MakeBogusHkey(), nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "RegQueryInfoKeyA[invalid]");

        std::array<wchar_t, 64U> nW{};
        std::uint32_t nWLen = static_cast<std::uint32_t>(nW.size());
        ExpectWin32Ok(K32::InvokeRegEnumKeyExW(rootKey.Get(), 0U, nW.data(), &nWLen, nullptr, nullptr, nullptr, &ft), "RegEnumKeyExW[idx0]");
        std::array<char, 64U> nA{};
        std::uint32_t nALen = static_cast<std::uint32_t>(nA.size());
        ExpectWin32Ok(K32::InvokeRegEnumKeyExA(rootKey.Get(), 0U, nA.data(), &nALen, nullptr, nullptr, nullptr, &ft), "RegEnumKeyExA[idx0]");
        nALen = static_cast<std::uint32_t>(nA.size());
        ExpectWin32Err(K32::InvokeRegEnumKeyExA(rootKey.Get(), 999U, nA.data(), &nALen, nullptr, nullptr, nullptr, nullptr), "RegEnumKeyExA[oob]");

        nWLen = static_cast<std::uint32_t>(nW.size());
        std::uint32_t eT = 0U, eDL = 0U;
        ExpectWin32Ok(K32::InvokeRegEnumValueW(hSubW, 0U, nW.data(), &nWLen, nullptr, &eT, nullptr, &eDL), "RegEnumValueW[idx0]");
        ExpectWin32Err(K32::InvokeRegEnumValueW(hSubW, 999U, nW.data(), &nWLen, nullptr, nullptr, nullptr, nullptr), "RegEnumValueW[oob]");
        nALen = static_cast<std::uint32_t>(nA.size());
        ExpectWin32Ok(K32::InvokeRegEnumValueA(hSubA, 0U, nA.data(), &nALen, nullptr, &eT, nullptr, &eDL), "RegEnumValueA[idx0]");
        ExpectWin32Err(K32::InvokeRegEnumValueA(hSubA, 999U, nA.data(), &nALen, nullptr, nullptr, nullptr, nullptr), "RegEnumValueA[oob]");

        ScopedSyncEvent regEv(true, false);
        ASSERT_TRUE(regEv.Valid());
        ExpectWin32Ok(K32::InvokeRegNotifyChangeKeyValue(hSubW, FALSE, REG_NOTIFY_CHANGE_LAST_SET, regEv.Get(), TRUE), "RegNotifyChangeKeyValue[live]");
        ExpectWin32Err(K32::InvokeRegNotifyChangeKeyValue(MakeBogusHkey(), FALSE, REG_NOTIFY_CHANGE_LAST_SET, regEv.Get(), TRUE), "RegNotifyChangeKeyValue[invalid]");

        HKEY hCurUser = nullptr;
        ExpectWin32Ok(K32::InvokeRegOpenCurrentUser(KEY_READ, &hCurUser), "RegOpenCurrentUser[live]");
        if (hCurUser != nullptr) { ::RegCloseKey(hCurUser); }

        ScopedProcessToken pTok(TOKEN_QUERY);
        ASSERT_TRUE(pTok.Valid());
        HKEY hCls = nullptr;
        const auto rCls = K32::InvokeRegOpenUserClassesRoot(pTok.Get(), 0U, KEY_READ, &hCls);
        if (rCls.has_value() && *rCls == ERROR_SUCCESS && hCls != nullptr)
        {
            ExpectWin32Ok(rCls, "RegOpenUserClassesRoot[live]");
            ::RegCloseKey(hCls);
        }
        else { ExpectWin32Err(rCls, "RegOpenUserClassesRoot[no_hive]"); }
        ExpectWin32Err(K32::InvokeRegOpenUserClassesRoot(MakeBogusHandle(), 0U, KEY_READ, &hCls), "RegOpenUserClassesRoot[invalid]");

        HKEY hCopyDst = nullptr;
        ASSERT_EQ(::RegCreateKeyExW(rootKey.Get(), L"CopyDst", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hCopyDst, nullptr), ERROR_SUCCESS);
        ExpectWin32Ok(K32::InvokeRegCopyTreeW(rootKey.Get(), L"SubW", hCopyDst), "RegCopyTreeW[live]");
        ExpectWin32Err(K32::InvokeRegCopyTreeW(rootKey.Get(), L"MissingSrc", hCopyDst), "RegCopyTreeW[missing]");
        ::RegCloseKey(hCopyDst);

        ExpectWin32Ok(K32::InvokeRegDeleteValueW(hSubW, L"V1"), "RegDeleteValueW[live]");
        ExpectWin32Err(K32::InvokeRegDeleteValueW(hSubW, L"V1"), "RegDeleteValueW[missing]");
        ExpectWin32Ok(K32::InvokeRegDeleteValueA(hSubA, "V1"), "RegDeleteValueA[live]");
        ExpectWin32Err(K32::InvokeRegDeleteValueA(hSubA, "V1"), "RegDeleteValueA[missing]");

        ::RegCloseKey(hSubW);
        ::RegCloseKey(hSubA);
        ExpectWin32Ok(K32::InvokeRegDeleteKeyExW(rootKey.Get(), L"SubW", 0U, 0U), "RegDeleteKeyExW[live]");
        ExpectWin32Err(K32::InvokeRegDeleteKeyExW(rootKey.Get(), L"SubW", 0U, 0U), "RegDeleteKeyExW[missing]");
        ExpectWin32Ok(K32::InvokeRegDeleteKeyExA(rootKey.Get(), "SubA", 0U, 0U), "RegDeleteKeyExA[live]");
        ExpectWin32Err(K32::InvokeRegDeleteKeyExA(rootKey.Get(), "SubA", 0U, 0U), "RegDeleteKeyExA[missing]");
        ExpectWin32Ok(K32::InvokeRegDeleteTreeW(rootKey.Get(), L"CopyDst"), "RegDeleteTreeW[live]");
        ExpectWin32Err(K32::InvokeRegDeleteTreeA(rootKey.Get(), "NoSuchTreeA"), "RegDeleteTreeA[missing]");
    }

    // 2. Profile / INI (live temp INI file!), Atom Table, TermsrvGetWindowsDirectory, ComputerNames, PseudoConsole
    {
        ScopedTempDir iniDir(L"cbnt_k32_ini");
        ASSERT_TRUE(iniDir.Valid());
        ScopedTempFile iniFile(iniDir, L"cfg.ini", "[SecA]\r\nKey1=Val1\r\n[SecB]\r\nKey2=Val2\r\n");
        ASSERT_TRUE(iniFile.Valid());
        const std::string iniAnsi = WideToAnsiLocal(iniFile.Path());

        std::array<char, 128U> secBuf{};
        ExpectValNe(K32::InvokeGetPrivateProfileSectionA("SecA", secBuf.data(), static_cast<std::uint32_t>(secBuf.size()), iniAnsi.c_str()), 0U, "GetPrivateProfileSectionA[live]");
        ExpectValNe(K32::InvokeGetPrivateProfileSectionNamesA(secBuf.data(), static_cast<std::uint32_t>(secBuf.size()), iniAnsi.c_str()), 0U, "GetPrivateProfileSectionNamesA[live]");

        ExpectValEq(K32::InvokeGetProfileIntA("CbntNoSec", "NoKey", 77), 77U, "GetProfileIntA[default]");
        ExpectValEq(K32::InvokeGetProfileIntA("CbntNoSec", "NoKey", 0), 0U, "GetProfileIntA[zero]");
        ExpectValEq(K32::InvokeGetProfileIntW(L"CbntNoSec", L"NoKey", 88), 88U, "GetProfileIntW[default]");
        ExpectValEq(K32::InvokeGetProfileIntW(L"CbntNoSec", L"NoKey", 0), 0U, "GetProfileIntW[zero]");

        std::array<char, 64U> psA{};
        ExpectValEq(K32::InvokeGetProfileStringA("CbntNoSec", "NoKey", "DefA", psA.data(), static_cast<std::uint32_t>(psA.size())), 4U, "GetProfileStringA[default]");
        ExpectBoolFalse(K32::InvokeGetProfileStringA("CbntNoSec", "NoKey", "DefA", psA.data(), 0U), "GetProfileStringA[zero_cap]");
        std::array<wchar_t, 64U> psW{};
        ExpectValEq(K32::InvokeGetProfileStringW(L"CbntNoSec", L"NoKey", L"DefW", psW.data(), static_cast<std::uint32_t>(psW.size())), 4U, "GetProfileStringW[default]");
        ExpectBoolFalse(K32::InvokeGetProfileStringW(L"CbntNoSec", L"NoKey", L"DefW", psW.data(), 0U), "GetProfileStringW[zero_cap]");

        ExpectBoolFalse(K32::InvokeGetProfileSectionA("CbntNoSuchProfileSec", psA.data(), static_cast<std::uint32_t>(psA.size())), "GetProfileSectionA[missing]");
        ExpectBoolFalse(K32::InvokeGetProfileSectionA("CbntNoSuchProfileSec", psA.data(), 0U), "GetProfileSectionA[zero_cap]");
        ExpectBoolFalse(K32::InvokeGetProfileSectionW(L"CbntNoSuchProfileSec", psW.data(), static_cast<std::uint32_t>(psW.size())), "GetProfileSectionW[missing]");
        ExpectBoolFalse(K32::InvokeGetProfileSectionW(L"CbntNoSuchProfileSec", psW.data(), 0U), "GetProfileSectionW[zero_cap]");

        // Atom tables
        ExpectBoolTrue(K32::InvokeInitAtomTable(37U), "InitAtomTable[live]");
        const ATOM locAtom = ::AddAtomA("CbntK32LocAtom");
        ASSERT_NE(locAtom, 0U);
        std::array<char, 64U> atomBuf{};
        ExpectValNe(K32::InvokeGetAtomNameA(locAtom, atomBuf.data(), static_cast<std::int32_t>(atomBuf.size())), 0U, "GetAtomNameA[live]");
        ::DeleteAtom(locAtom);

        const ATOM globAtom = ::GlobalAddAtomA("CbntK32GlobAtom");
        ASSERT_NE(globAtom, 0U);
        ExpectValNe(K32::InvokeGlobalGetAtomNameA(globAtom, atomBuf.data(), static_cast<std::int32_t>(atomBuf.size())), 0U, "GlobalGetAtomNameA[live]");
        ::GlobalDeleteAtom(globAtom);

        // TermsrvGetWindowsDirectoryA/W
        std::array<char, MAX_PATH> tsDirA{};
        ExpectValEq(K32::InvokeTermsrvGetWindowsDirectoryA(tsDirA.data(), static_cast<std::uint32_t>(tsDirA.size())), 0U, "TermsrvGetWindowsDirectoryA[non_ts]");
        std::array<wchar_t, MAX_PATH> tsDirW{};
        ExpectValEq(K32::InvokeTermsrvGetWindowsDirectoryW(tsDirW.data(), static_cast<std::uint32_t>(tsDirW.size())), 0U, "TermsrvGetWindowsDirectoryW[non_ts]");

        // EnumerateLocalComputerNamesA/W (primary computer name)
        std::array<char, 128U> cnA{};
        std::uint32_t cnALen = static_cast<std::uint32_t>(cnA.size());
        ExpectWin32Ok(K32::InvokeEnumerateLocalComputerNamesA(0U, 0, cnA.data(), &cnALen), "EnumerateLocalComputerNamesA[primary]");
        std::array<wchar_t, 128U> cnW{};
        std::uint32_t cnWLen = static_cast<std::uint32_t>(cnW.size());
        ExpectWin32Ok(K32::InvokeEnumerateLocalComputerNamesW(0U, 0, cnW.data(), &cnWLen), "EnumerateLocalComputerNamesW[primary]");

        // PseudoConsole lifecycle (real anonymous pipes!)
        ScopedAnonPipe pIn(4096U), pOut(4096U);
        ASSERT_TRUE(pIn.Valid() && pOut.Valid());
        void* hPcRaw = nullptr;
        const auto rPc = K32::InvokeCreatePseudoConsole(COORD{ 80, 25 }, pIn.ReadEnd(), pOut.WriteEnd(), 0U, &hPcRaw);
        if (rPc.has_value() && *rPc >= 0 && hPcRaw != nullptr)
        {
            ExpectHrOk(rPc, "CreatePseudoConsole[live]");
            auto hPc = static_cast<HPCON>(hPcRaw);
            ExpectHrOk(K32::InvokeResizePseudoConsole(hPc, COORD{ 100, 30 }), "ResizePseudoConsole[live]");
            ExpectHrErr(K32::InvokeResizePseudoConsole(nullptr, COORD{ 80, 25 }), "ResizePseudoConsole[null]");
            const auto rRel = K32::InvokeReleasePseudoConsole(hPc);
            if (rRel.has_value()) { ExpectHrOk(rRel, "ReleasePseudoConsole[live]"); }
            else { EXPECT_EQ(rRel.error().code, CbNt::LoadErrorCode::ExportNotFound); }
            ExpectVoidOk(K32::InvokeClosePseudoConsole(hPc), "ClosePseudoConsole[live]");
        }
        else
        {
            ExpectHrErr(K32::InvokeResizePseudoConsole(nullptr, COORD{ 80, 25 }), "ResizePseudoConsole[null_fb]");
            ExpectHrErr(K32::InvokeResizePseudoConsole(nullptr, COORD{ 0, 0 }), "ResizePseudoConsole[zero_fb]");
        }
    }
}


TEST(Func_RaiiKernel32_RegistryProfileConsole, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir tmpDir(L"cbnt_ileconsole");
    ASSERT_TRUE(tmpDir.Valid());
    ScopedTempFile tmpFile(tmpDir, L"boundary.bin", "cbnt_boundary");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedWinHandle liveFile = tmpFile.OpenReadWrite();
    ASSERT_TRUE(liveFile.Valid());
    // kernel32!AddLocalAlternateComputerNameA
    {
        ExpectWin32Err(K32::InvokeAddLocalAlternateComputerNameA("", static_cast<std::int32_t>(1U)), "AddLocalAlternateComputerNameA[invalid_b1]");
        ExpectWin32Err(K32::InvokeAddLocalAlternateComputerNameA("", static_cast<std::int32_t>(-1)), "AddLocalAlternateComputerNameA[invalid_b2]");
    }
    // kernel32!AddLocalAlternateComputerNameW
    {
        ExpectWin32Err(K32::InvokeAddLocalAlternateComputerNameW(L"", static_cast<std::int32_t>(1U)), "AddLocalAlternateComputerNameW[invalid_b1]");
        ExpectWin32Err(K32::InvokeAddLocalAlternateComputerNameW(L"", static_cast<std::int32_t>(-1)), "AddLocalAlternateComputerNameW[invalid_b2]");
    }
    // kernel32!BaseDllReadWriteIniFile
    {
        ExpectNtErr(K32::InvokeBaseDllReadWriteIniFile(static_cast<char>(0), static_cast<char>(0), static_cast<char>(0), nullptr, nullptr, nullptr, nullptr, nullptr), "BaseDllReadWriteIniFile[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        alignas(16) std::array<wchar_t, 256U> c1_b6{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b7{};
        ExpectNtErr(K32::InvokeBaseDllReadWriteIniFile(static_cast<char>(0), static_cast<char>(0), static_cast<char>(0), c1_b3.data(), "123", "123", c1_b6.data(), c1_b7.data()), "BaseDllReadWriteIniFile[invalid_b2]");
    }
    // kernel32!BasepGetComputerNameFromNtPath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        c0_b3[0] = static_cast<std::uint32_t>(256U);
        ExpectWin32Err(K32::InvokeBasepGetComputerNameFromNtPath(c0_b0.data(), liveFile.Get(), c0_b2.data(), c0_b3.data()), "BasepGetComputerNameFromNtPath[invalid_b1]");
    }
    // kernel32!CloseConsoleHandle
    {
        ExpectBoolFalse(K32::InvokeCloseConsoleHandle(nullptr), "CloseConsoleHandle[invalid_b1]");
        ExpectBoolFalse(K32::InvokeCloseConsoleHandle(MakeBogusHandle()), "CloseConsoleHandle[invalid_b2]");
    }
    // kernel32!DuplicateConsoleHandle
    {
        ExpectValEq(K32::InvokeDuplicateConsoleHandle(MakeBogusHandle(), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0x12345678U), static_cast<std::uint32_t>(0)), INVALID_HANDLE_VALUE, "DuplicateConsoleHandle[invalid_b1]");
        ExpectValEq(K32::InvokeDuplicateConsoleHandle(nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), static_cast<std::uint32_t>(0)), INVALID_HANDLE_VALUE, "DuplicateConsoleHandle[invalid_b2]");
    }
    // kernel32!GetConsoleCharType
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetConsoleCharType(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), c0_b2.data()), "GetConsoleCharType[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetConsoleCharType(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), nullptr), "GetConsoleCharType[invalid_b2]");
    }
    // kernel32!GetConsoleCursorMode
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetConsoleCursorMode(static_cast<std::uintptr_t>(0), c0_b1.data(), c0_b2.data()), "GetConsoleCursorMode[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetConsoleCursorMode(static_cast<std::uintptr_t>(0), nullptr, nullptr), "GetConsoleCursorMode[invalid_b2]");
    }
    // kernel32!GetConsoleFontInfo
    {
        ExpectBoolFalse(K32::InvokeGetConsoleFontInfo(static_cast<std::uintptr_t>(0), static_cast<char>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0)), "GetConsoleFontInfo[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetConsoleFontInfo(static_cast<std::uintptr_t>(-42), static_cast<char>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0)), "GetConsoleFontInfo[invalid_b2]");
    }
    // kernel32!GetConsoleHardwareState
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectBoolFalse(K32::InvokeGetConsoleHardwareState(static_cast<std::uintptr_t>(0), c0_b1.data(), c0_b2.data()), "GetConsoleHardwareState[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetConsoleHardwareState(static_cast<std::uintptr_t>(0), nullptr, nullptr), "GetConsoleHardwareState[invalid_b2]");
    }
    // kernel32!GetConsoleKeyboardLayoutNameA
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<wchar_t>(32U);
        ExpectBoolFalse(K32::InvokeGetConsoleKeyboardLayoutNameA(c0_b0.data()), "GetConsoleKeyboardLayoutNameA[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        ExpectBoolFalse(K32::InvokeGetConsoleKeyboardLayoutNameA(c1_b0.data()), "GetConsoleKeyboardLayoutNameA[invalid_b2]");
    }
    // kernel32!GetConsoleKeyboardLayoutNameW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<wchar_t>(32U);
        ExpectBoolFalse(K32::InvokeGetConsoleKeyboardLayoutNameW(c0_b0.data()), "GetConsoleKeyboardLayoutNameW[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        ExpectBoolFalse(K32::InvokeGetConsoleKeyboardLayoutNameW(c1_b0.data()), "GetConsoleKeyboardLayoutNameW[invalid_b2]");
    }
    // kernel32!GetConsoleNlsMode
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetConsoleNlsMode(static_cast<std::uintptr_t>(0), c0_b1.data()), "GetConsoleNlsMode[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetConsoleNlsMode(static_cast<std::uintptr_t>(0), nullptr), "GetConsoleNlsMode[invalid_b2]");
    }
    // kernel32!GetNextVDMCommand
    {
        ExpectBoolFalse(K32::InvokeGetNextVDMCommand(nullptr), "GetNextVDMCommand[invalid_b1]");
        alignas(16) std::array<HANDLE, 64U> c1_b0{};
        ExpectBoolFalse(K32::InvokeGetNextVDMCommand(c1_b0.data()), "GetNextVDMCommand[invalid_b2]");
    }
    // kernel32!GetVDMCurrentDirectories
    {
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetVDMCurrentDirectories(static_cast<std::uint32_t>(0), c0_b1.data()), "GetVDMCurrentDirectories[invalid_b1]");
        ExpectBoolFalse(K32::InvokeGetVDMCurrentDirectories(static_cast<std::uint32_t>(0), nullptr), "GetVDMCurrentDirectories[invalid_b2]");
    }
    // kernel32!RegisterConsoleIME
    {
        ExpectWin32Ok(K32::InvokeRegisterConsoleIME(nullptr, nullptr), "RegisterConsoleIME[b1]");
        ExpectWin32Ok(K32::InvokeRegisterConsoleIME(MakeBogusHwnd(), nullptr), "RegisterConsoleIME[b2]");
    }
    // kernel32!RemoveLocalAlternateComputerNameA
    {
        ExpectWin32Err(K32::InvokeRemoveLocalAlternateComputerNameA(nullptr, static_cast<std::int32_t>(0)), "RemoveLocalAlternateComputerNameA[invalid_b1]");
    }
    // kernel32!RemoveLocalAlternateComputerNameW
    {
        ExpectWin32Err(K32::InvokeRemoveLocalAlternateComputerNameW(nullptr, static_cast<std::int32_t>(0)), "RemoveLocalAlternateComputerNameW[invalid_b1]");
    }
    // kernel32!SetLocalPrimaryComputerNameA
    {
        ExpectWin32Err(K32::InvokeSetLocalPrimaryComputerNameA("123", static_cast<std::int32_t>(0)), "SetLocalPrimaryComputerNameA[invalid_b1]");
    }
    // kernel32!SetLocalPrimaryComputerNameW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        ExpectWin32Err(K32::InvokeSetLocalPrimaryComputerNameW(c0_b0.data(), static_cast<std::int32_t>(1U)), "SetLocalPrimaryComputerNameW[invalid_b1]");
    }
    // kernel32!TermsrvConvertSysRootToUserDir
    {
        ExpectNtErr(K32::InvokeTermsrvConvertSysRootToUserDir(nullptr, nullptr), "TermsrvConvertSysRootToUserDir[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectNtErr(K32::InvokeTermsrvConvertSysRootToUserDir(std::bit_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)), c1_b1.data()), "TermsrvConvertSysRootToUserDir[invalid_b2]");
    }
    // kernel32!TermsrvCreateRegEntry
    {
        ExpectWin32Ok(K32::InvokeTermsrvCreateRegEntry(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "TermsrvCreateRegEntry[b1]");
        ExpectWin32Ok(K32::InvokeTermsrvCreateRegEntry(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "TermsrvCreateRegEntry[b2]");
    }
    // kernel32!TermsrvDeleteKey
    {
        ExpectWin32Ok(K32::InvokeTermsrvDeleteKey(nullptr), "TermsrvDeleteKey[b1]");
        ExpectWin32Ok(K32::InvokeTermsrvDeleteKey(MakeBogusHandle()), "TermsrvDeleteKey[b2]");
    }
    // kernel32!TermsrvDeleteValue
    {
        ExpectWin32Ok(K32::InvokeTermsrvDeleteValue(nullptr, nullptr), "TermsrvDeleteValue[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Ok(K32::InvokeTermsrvDeleteValue(MakeBogusHandle(), c1_b1.data()), "TermsrvDeleteValue[b2]");
    }
    // kernel32!TermsrvGetPreSetValue
    {
        ExpectNtErr(K32::InvokeTermsrvGetPreSetValue(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "TermsrvGetPreSetValue[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        ExpectNtErr(K32::InvokeTermsrvGetPreSetValue(MakeBogusHandle(), c1_b1.data(), static_cast<std::uint32_t>(0), c1_b3.data()), "TermsrvGetPreSetValue[invalid_b2]");
    }
    // kernel32!TermsrvOpenRegEntry
    {
        ExpectWin32Ok(K32::InvokeTermsrvOpenRegEntry(nullptr, static_cast<std::uint32_t>(0), nullptr), "TermsrvOpenRegEntry[b1]");
    }
    // kernel32!TermsrvOpenUserClasses
    {
        ExpectWin32Ok(K32::InvokeTermsrvOpenUserClasses(static_cast<std::uint32_t>(0), nullptr), "TermsrvOpenUserClasses[b1]");
    }
    // kernel32!TermsrvRestoreKey
    {
        ExpectWin32Ok(K32::InvokeTermsrvRestoreKey(MakeBogusHandle(), liveFile.Get(), static_cast<std::uint32_t>(0)), "TermsrvRestoreKey[b1]");
    }
    // kernel32!TermsrvSetKeySecurity
    {
        ExpectWin32Ok(K32::InvokeTermsrvSetKeySecurity(nullptr, static_cast<std::uint32_t>(0), nullptr), "TermsrvSetKeySecurity[b1]");
        ExpectWin32Ok(K32::InvokeTermsrvSetKeySecurity(MakeBogusHandle(), static_cast<std::uint32_t>(0), nullptr), "TermsrvSetKeySecurity[b2]");
    }
    // kernel32!TermsrvSetValueKey
    {
        ExpectWin32Ok(K32::InvokeTermsrvSetValueKey(nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "TermsrvSetValueKey[b1]");
        ExpectWin32Ok(K32::InvokeTermsrvSetValueKey(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::uint32_t>(0)), "TermsrvSetValueKey[b2]");
    }
    // kernel32!TermsrvSyncUserIniFileExt
    {
        ExpectWin32Ok(K32::InvokeTermsrvSyncUserIniFileExt(L"123"), "TermsrvSyncUserIniFileExt[b1]");
        ExpectWin32Ok(K32::InvokeTermsrvSyncUserIniFileExt(L""), "TermsrvSyncUserIniFileExt[b2]");
    }
    // kernel32!VerifyConsoleIoHandle
    {
        ExpectBoolFalse(K32::InvokeVerifyConsoleIoHandle(static_cast<std::uintptr_t>(0)), "VerifyConsoleIoHandle[invalid_b1]");
        ExpectBoolFalse(K32::InvokeVerifyConsoleIoHandle(static_cast<std::uintptr_t>(-42)), "VerifyConsoleIoHandle[invalid_b2]");
    }
}
