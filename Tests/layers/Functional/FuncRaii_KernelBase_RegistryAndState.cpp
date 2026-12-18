/// @file FuncRaii_KernelBase_RegistryAndState.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (Registry, SHRegUS & StateRepository).

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>
#include <TestHelpers.h>

#include <Layers/KernelBaseExports.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <evntrace.h>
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
namespace KB = CbNt::Layers::KernelBase;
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

TEST(Func_RaiiKernelBase_RegistryAndState, LiveVolatileRegistryAndShRegUs)
{
    ScopedHandleLeakGuard leakGuard;

    ScopedVolatileRegKey rootKey(L"kb_raii_reg");
    ASSERT_TRUE(rootKey.Valid());

    // 1. RegCreateKeyExW/A, RegCreateKeyExInternalW/A, RegOpenKeyExW/A, RegOpenKeyExInternalW/A, RegCloseKey
    HKEY hSubW = nullptr;
    std::uint32_t dispW = 0U;
    ExpectWin32Ok(KB::InvokeRegCreateKeyExW(rootKey.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubW, &dispW), "RegCreateKeyExW[live_null_sa]");
    ASSERT_NE(hSubW, nullptr);
    EXPECT_EQ(dispW, static_cast<std::uint32_t>(REG_CREATED_NEW_KEY));
    SECURITY_ATTRIBUTES saReg{ sizeof(SECURITY_ATTRIBUTES), nullptr, FALSE };
    HKEY hSubW2 = nullptr;
    ExpectWin32Ok(KB::InvokeRegCreateKeyExW(rootKey.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_READ | KEY_WRITE, &saReg, &hSubW2, &dispW), "RegCreateKeyExW[reopen_sa]");
    if (hSubW2 != nullptr) { ExpectWin32Ok(KB::InvokeRegCloseKey(hSubW2), "RegCloseKey[subW2]"); }
    ExpectWin32Err(KB::InvokeRegCreateKeyExW(MakeBogusHkey(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_READ, nullptr, &hSubW2, &dispW), "RegCreateKeyExW[invalid]");

    HKEY hSubA = nullptr;
    std::uint32_t dispA = 0U;
    ExpectWin32Ok(KB::InvokeRegCreateKeyExA(rootKey.Get(), "SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubA, &dispA), "RegCreateKeyExA[live]");
    ASSERT_NE(hSubA, nullptr);
    HKEY hSubABad = nullptr;
    ExpectWin32Err(KB::InvokeRegCreateKeyExA(MakeBogusHkey(), "SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_READ, nullptr, &hSubABad, &dispA), "RegCreateKeyExA[invalid]");

    HANDLE hIntW = nullptr;
    ExpectWin32Ok(KB::InvokeRegCreateKeyExInternalW(rootKey.Get(), L"IntW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hIntW, &dispW, nullptr), "RegCreateKeyExInternalW[live]");
    ASSERT_NE(hIntW, nullptr);
    HANDLE hOpenIntW = nullptr;
    ExpectWin32Ok(KB::InvokeRegOpenKeyExInternalW(rootKey.Get(), L"IntW", 0U, KEY_READ, &hOpenIntW, nullptr), "RegOpenKeyExInternalW[live]");
    if (hOpenIntW != nullptr) { ::RegCloseKey(std::bit_cast<HKEY>(hOpenIntW)); }
    ::RegCloseKey(std::bit_cast<HKEY>(hIntW));
    ExpectWin32Ok(KB::InvokeRegDeleteKeyExInternalW(rootKey.Get(), L"IntW", 0U, 0U, nullptr), "RegDeleteKeyExInternalW[live]");
    ExpectWin32Err(KB::InvokeRegDeleteKeyExInternalW(rootKey.Get(), L"NoSuchIntW", 0U, 0U, nullptr), "RegDeleteKeyExInternalW[missing]");

    HANDLE hIntA = nullptr;
    ExpectWin32Ok(KB::InvokeRegCreateKeyExInternalA(rootKey.Get(), "IntA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hIntA, &dispA, nullptr), "RegCreateKeyExInternalA[live]");
    ASSERT_NE(hIntA, nullptr);
    HANDLE hOpenIntA = nullptr;
    ExpectWin32Ok(KB::InvokeRegOpenKeyExInternalA(rootKey.Get(), "IntA", 0U, KEY_READ, &hOpenIntA, nullptr), "RegOpenKeyExInternalA[live]");
    if (hOpenIntA != nullptr) { ::RegCloseKey(std::bit_cast<HKEY>(hOpenIntA)); }
    ::RegCloseKey(std::bit_cast<HKEY>(hIntA));
    ExpectWin32Ok(KB::InvokeRegDeleteKeyExInternalA(rootKey.Get(), "IntA", 0U, 0U, nullptr), "RegDeleteKeyExInternalA[live]");
    ExpectWin32Err(KB::InvokeRegDeleteKeyExInternalA(rootKey.Get(), "NoSuchIntA", 0U, 0U, nullptr), "RegDeleteKeyExInternalA[missing]");

    // Populate deterministic test values
    const wchar_t valStrW[] = L"HelloRaiiReg";
    const char valStrA[] = "HelloAnsiReg";
    const DWORD valDw = 0x12345678U;
    ASSERT_EQ(::RegSetValueExW(hSubW, L"StrW", 0U, REG_SZ, std::bit_cast<const BYTE*>(&valStrW[0]), static_cast<DWORD>(sizeof(valStrW))), ERROR_SUCCESS);
    ASSERT_EQ(::RegSetValueExW(hSubW, L"NumW", 0U, REG_DWORD, std::bit_cast<const BYTE*>(&valDw), sizeof(valDw)), ERROR_SUCCESS);
    ASSERT_EQ(::RegSetValueExA(hSubA, "StrA", 0U, REG_SZ, std::bit_cast<const BYTE*>(&valStrA[0]), static_cast<DWORD>(sizeof(valStrA))), ERROR_SUCCESS);
    ASSERT_EQ(::RegSetValueExA(hSubA, "NumA", 0U, REG_DWORD, std::bit_cast<const BYTE*>(&valDw), sizeof(valDw)), ERROR_SUCCESS);

    // 2. RegOpenKeyExW/A
    HKEY hRoW = nullptr;
    ExpectWin32Ok(KB::InvokeRegOpenKeyExW(rootKey.Get(), L"SubW", 0U, KEY_READ, &hRoW), "RegOpenKeyExW[read]");
    ASSERT_NE(hRoW, nullptr);
    ExpectWin32Ok(KB::InvokeRegCloseKey(hRoW), "RegCloseKey[roW]");
    ExpectWin32Err(KB::InvokeRegOpenKeyExW(rootKey.Get(), L"MissingSubW", 0U, KEY_READ, &hRoW), "RegOpenKeyExW[missing]");

    HKEY hRoA = nullptr;
    ExpectWin32Ok(KB::InvokeRegOpenKeyExA(rootKey.Get(), "SubA", 0U, KEY_READ, &hRoA), "RegOpenKeyExA[read]");
    ASSERT_NE(hRoA, nullptr);
    ExpectWin32Ok(KB::InvokeRegCloseKey(hRoA), "RegCloseKey[roA]");
    ExpectWin32Err(KB::InvokeRegOpenKeyExA(rootKey.Get(), "MissingSubA", 0U, KEY_READ, &hRoA), "RegOpenKeyExA[missing]");

    // 3. RegQueryValueExW/A & RegGetValueW/A (two-phase buffer sizing + flags!)
    {
        std::uint32_t qType = 0U;
        std::uint32_t reqLen = 0U;
        ExpectWin32Ok(KB::InvokeRegQueryValueExW(hSubW, L"StrW", nullptr, &qType, nullptr, &reqLen), "RegQueryValueExW[size_query]");
        ASSERT_GT(reqLen, 0U);
        std::vector<std::uint8_t> outBuf(reqLen, 0U);
        ExpectWin32Ok(KB::InvokeRegQueryValueExW(hSubW, L"StrW", nullptr, &qType, outBuf.data(), &reqLen), "RegQueryValueExW[fill]");
        EXPECT_EQ(qType, static_cast<std::uint32_t>(REG_SZ));
        ExpectWin32Err(KB::InvokeRegQueryValueExW(hSubW, L"NoSuchVal", nullptr, &qType, nullptr, &reqLen), "RegQueryValueExW[missing]");

        std::uint32_t reqLenA = 0U;
        ExpectWin32Ok(KB::InvokeRegQueryValueExA(hSubA, "StrA", nullptr, &qType, nullptr, &reqLenA), "RegQueryValueExA[size_query]");
        ASSERT_GT(reqLenA, 0U);
        std::vector<std::uint8_t> outBufA(reqLenA, 0U);
        ExpectWin32Ok(KB::InvokeRegQueryValueExA(hSubA, "StrA", nullptr, &qType, outBufA.data(), &reqLenA), "RegQueryValueExA[fill]");
        ExpectWin32Err(KB::InvokeRegQueryValueExA(hSubA, "NoSuchValA", nullptr, &qType, nullptr, &reqLenA), "RegQueryValueExA[missing]");

        std::uint32_t gvLen = 0U;
        ExpectWin32Ok(KB::InvokeRegGetValueW(rootKey.Get(), L"SubW", L"StrW", RRF_RT_REG_SZ, &qType, nullptr, &gvLen), "RegGetValueW[size_query]");
        std::vector<std::uint8_t> gvBuf(gvLen, 0U);
        ExpectWin32Ok(KB::InvokeRegGetValueW(rootKey.Get(), L"SubW", L"StrW", RRF_RT_ANY, &qType, gvBuf.data(), &gvLen), "RegGetValueW[fill]");
        ExpectWin32Err(KB::InvokeRegGetValueW(rootKey.Get(), L"SubW", L"NoSuch", RRF_RT_ANY, nullptr, nullptr, &gvLen), "RegGetValueW[missing]");

        std::uint32_t gvLenA = 0U;
        ExpectWin32Ok(KB::InvokeRegGetValueA(rootKey.Get(), "SubA", "StrA", RRF_RT_REG_SZ, &qType, nullptr, &gvLenA), "RegGetValueA[size_query]");
        std::vector<std::uint8_t> gvBufA(gvLenA, 0U);
        ExpectWin32Ok(KB::InvokeRegGetValueA(rootKey.Get(), "SubA", "StrA", RRF_RT_ANY, &qType, gvBufA.data(), &gvLenA), "RegGetValueA[fill]");
        ExpectWin32Err(KB::InvokeRegGetValueA(rootKey.Get(), "SubA", "NoSuch", RRF_RT_ANY, nullptr, nullptr, &gvLenA), "RegGetValueA[missing]");

        // GetRegistryValueWithFallbackW (primary miss -> fallback hit!)
        std::array<wchar_t, 64U> fbOut{};
        std::uint32_t fbOutLen = 0U;
        ExpectWin32Ok(KB::InvokeGetRegistryValueWithFallbackW(rootKey.Get(), L"NoPrimary", rootKey.Get(), L"SubW", L"StrW", RRF_RT_REG_SZ, &qType, fbOut.data(), static_cast<std::uint32_t>(fbOut.size() * sizeof(wchar_t)), &fbOutLen), "GetRegistryValueWithFallbackW[fallback_hit]");
        EXPECT_GT(fbOutLen, 0U);
        ExpectWin32Ok(KB::InvokeGetRegistryValueWithFallbackW(rootKey.Get(), L"SubW", rootKey.Get(), L"NoFallback", L"StrW", RRF_RT_ANY, nullptr, fbOut.data(), static_cast<std::uint32_t>(fbOut.size() * sizeof(wchar_t)), &fbOutLen), "GetRegistryValueWithFallbackW[primary_hit]");
        ExpectWin32Err(KB::InvokeGetRegistryValueWithFallbackW(rootKey.Get(), L"NoP", rootKey.Get(), L"NoF", L"NoV", RRF_RT_ANY, nullptr, fbOut.data(), static_cast<std::uint32_t>(fbOut.size() * sizeof(wchar_t)), &fbOutLen), "GetRegistryValueWithFallbackW[miss]");
    }

    // 4. RegQueryInfoKeyW/A, RegEnumKeyExW/A, RegEnumValueW/A, RegQueryMultipleValuesW/A
    {
        std::uint32_t cSub = 0U, maxSub = 0U, maxCls = 0U, cVal = 0U, maxVN = 0U, maxVL = 0U, sdLen = 0U;
        FILETIME ft{};
        ExpectWin32Ok(KB::InvokeRegQueryInfoKeyW(rootKey.Get(), nullptr, nullptr, nullptr, &cSub, &maxSub, &maxCls, &cVal, &maxVN, &maxVL, &sdLen, &ft), "RegQueryInfoKeyW[live]");
        EXPECT_GE(cSub, 2U);
        ExpectWin32Err(KB::InvokeRegQueryInfoKeyW(MakeBogusHkey(), nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "RegQueryInfoKeyW[invalid]");

        ExpectWin32Ok(KB::InvokeRegQueryInfoKeyA(rootKey.Get(), nullptr, nullptr, nullptr, &cSub, &maxSub, &maxCls, &cVal, &maxVN, &maxVL, &sdLen, &ft), "RegQueryInfoKeyA[live]");
        EXPECT_GE(cSub, 2U);
        ExpectWin32Err(KB::InvokeRegQueryInfoKeyA(MakeBogusHkey(), nullptr, nullptr, nullptr, &cSub, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "RegQueryInfoKeyA[invalid]");

        std::array<wchar_t, 64U> nameW{};
        std::uint32_t nameWLen = static_cast<std::uint32_t>(nameW.size());
        ExpectWin32Ok(KB::InvokeRegEnumKeyExW(rootKey.Get(), 0U, nameW.data(), &nameWLen, nullptr, nullptr, nullptr, &ft), "RegEnumKeyExW[idx0]");
        nameWLen = static_cast<std::uint32_t>(nameW.size());
        ExpectWin32Err(KB::InvokeRegEnumKeyExW(rootKey.Get(), 999U, nameW.data(), &nameWLen, nullptr, nullptr, nullptr, nullptr), "RegEnumKeyExW[oob]");

        std::array<char, 64U> nameA{};
        std::uint32_t nameALen = static_cast<std::uint32_t>(nameA.size());
        ExpectWin32Ok(KB::InvokeRegEnumKeyExA(rootKey.Get(), 0U, nameA.data(), &nameALen, nullptr, nullptr, nullptr, &ft), "RegEnumKeyExA[idx0]");
        nameALen = static_cast<std::uint32_t>(nameA.size());
        ExpectWin32Err(KB::InvokeRegEnumKeyExA(rootKey.Get(), 999U, nameA.data(), &nameALen, nullptr, nullptr, nullptr, nullptr), "RegEnumKeyExA[oob]");

        nameWLen = static_cast<std::uint32_t>(nameW.size());
        std::uint32_t vType = 0U, vDataLen = 0U;
        ExpectWin32Ok(KB::InvokeRegEnumValueW(hSubW, 0U, nameW.data(), &nameWLen, nullptr, &vType, nullptr, &vDataLen), "RegEnumValueW[idx0]");
        nameWLen = static_cast<std::uint32_t>(nameW.size());
        ExpectWin32Err(KB::InvokeRegEnumValueW(hSubW, 999U, nameW.data(), &nameWLen, nullptr, nullptr, nullptr, nullptr), "RegEnumValueW[oob]");

        nameALen = static_cast<std::uint32_t>(nameA.size());
        ExpectWin32Ok(KB::InvokeRegEnumValueA(hSubA, 0U, nameA.data(), &nameALen, nullptr, &vType, nullptr, &vDataLen), "RegEnumValueA[idx0]");
        nameALen = static_cast<std::uint32_t>(nameA.size());
        ExpectWin32Err(KB::InvokeRegEnumValueA(hSubA, 999U, nameA.data(), &nameALen, nullptr, nullptr, nullptr, nullptr), "RegEnumValueA[oob]");

        // RegQueryMultipleValuesW/A (two-phase sizing)
        wchar_t qmvNameW[] = L"StrW";
        VALENTW valW{};
        valW.ve_valuename = qmvNameW;
        std::uint32_t totW = 0U;
        ExpectWin32Err(KB::InvokeRegQueryMultipleValuesW(hSubW, &valW, 1U, nullptr, &totW), "RegQueryMultipleValuesW[size_query]");
        std::vector<wchar_t> qmvBufW((totW / sizeof(wchar_t)) + 16U, L'\0');
        std::uint32_t totWCap = static_cast<std::uint32_t>(qmvBufW.size() * sizeof(wchar_t));
        ExpectWin32Ok(KB::InvokeRegQueryMultipleValuesW(hSubW, &valW, 1U, qmvBufW.data(), &totWCap), "RegQueryMultipleValuesW[fill]");

        char qmvNameA[] = "StrA";
        VALENTA valA{};
        valA.ve_valuename = qmvNameA;
        std::uint32_t totA = 0U;
        ExpectWin32Err(KB::InvokeRegQueryMultipleValuesA(hSubA, &valA, 1U, nullptr, &totA), "RegQueryMultipleValuesA[size_query]");
        std::vector<char> qmvBufA(totA + 32U, '\0');
        std::uint32_t totACap = static_cast<std::uint32_t>(qmvBufA.size());
        ExpectWin32Ok(KB::InvokeRegQueryMultipleValuesA(hSubA, &valA, 1U, qmvBufA.data(), &totACap), "RegQueryMultipleValuesA[fill]");
    }

    // 5. RegGetKeySecurity, RegNotifyChangeKeyValue, RegOpenCurrentUser, RegOpenUserClassesRoot, RegCopyTreeW, RegDelete*
    {
        std::uint32_t sdReq = 0U;
        ExpectWin32Err(KB::InvokeRegGetKeySecurity(hSubW, DACL_SECURITY_INFORMATION, nullptr, &sdReq), "RegGetKeySecurity[size_query]");
        ASSERT_GT(sdReq, 0U);
        std::vector<std::uint8_t> sdBuf(sdReq, 0U);
        ExpectWin32Ok(KB::InvokeRegGetKeySecurity(hSubW, DACL_SECURITY_INFORMATION, sdBuf.data(), &sdReq), "RegGetKeySecurity[fill]");

        ScopedSyncEvent notifyEv(true, false);
        ASSERT_TRUE(notifyEv.Valid());
        ExpectWin32Ok(KB::InvokeRegNotifyChangeKeyValue(hSubW, FALSE, REG_NOTIFY_CHANGE_LAST_SET, notifyEv.Get(), TRUE), "RegNotifyChangeKeyValue[async]");
        ExpectWin32Err(KB::InvokeRegNotifyChangeKeyValue(MakeBogusHkey(), FALSE, REG_NOTIFY_CHANGE_LAST_SET, notifyEv.Get(), TRUE), "RegNotifyChangeKeyValue[invalid]");

        HKEY hCurUser = nullptr;
        ExpectWin32Ok(KB::InvokeRegOpenCurrentUser(KEY_READ, &hCurUser), "RegOpenCurrentUser[live]");
        if (hCurUser != nullptr) { ::RegCloseKey(hCurUser); }
        ExpectWin32Err(KB::InvokeRegOpenCurrentUser(KEY_READ, nullptr), "RegOpenCurrentUser[null]");

        ScopedProcessToken procTok(TOKEN_QUERY);
        ASSERT_TRUE(procTok.Valid());
        HKEY hClasses = nullptr;
        const auto rCls = KB::InvokeRegOpenUserClassesRoot(procTok.Get(), 0U, KEY_READ, &hClasses);
        if (rCls.has_value() && *rCls == ERROR_SUCCESS && hClasses != nullptr)
        {
            ExpectWin32Ok(rCls, "RegOpenUserClassesRoot[live]");
            ::RegCloseKey(hClasses);
        }
        else
        {
            ExpectWin32Err(rCls, "RegOpenUserClassesRoot[no_hive]");
        }
        ExpectWin32Err(KB::InvokeRegOpenUserClassesRoot(MakeBogusHandle(), 0U, KEY_READ, &hClasses), "RegOpenUserClassesRoot[invalid]");

        HKEY hCopyDst = nullptr;
        ExpectWin32Ok(KB::InvokeRegCreateKeyExW(rootKey.Get(), L"CopyDst", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hCopyDst, nullptr), "RegCreateKeyExW[copydst]");
        ASSERT_NE(hCopyDst, nullptr);
        ExpectWin32Ok(KB::InvokeRegCopyTreeW(rootKey.Get(), L"SubW", hCopyDst), "RegCopyTreeW[live]");
        ExpectWin32Err(KB::InvokeRegCopyTreeW(rootKey.Get(), L"NoSuchSrc", hCopyDst), "RegCopyTreeW[missing]");
        ::RegCloseKey(hCopyDst);

        ExpectWin32Ok(KB::InvokeRegDeleteKeyValueW(rootKey.Get(), L"SubW", L"NumW"), "RegDeleteKeyValueW[live]");
        ExpectWin32Err(KB::InvokeRegDeleteKeyValueW(rootKey.Get(), L"SubW", L"NumW"), "RegDeleteKeyValueW[missing]");
        ExpectWin32Ok(KB::InvokeRegDeleteValueW(hSubW, L"StrW"), "RegDeleteValueW[live]");
        ExpectWin32Err(KB::InvokeRegDeleteValueW(hSubW, L"StrW"), "RegDeleteValueW[missing]");

        ExpectWin32Ok(KB::InvokeRegDeleteKeyValueA(rootKey.Get(), "SubA", "NumA"), "RegDeleteKeyValueA[live]");
        ExpectWin32Err(KB::InvokeRegDeleteKeyValueA(rootKey.Get(), "SubA", "NumA"), "RegDeleteKeyValueA[missing]");
        ExpectWin32Ok(KB::InvokeRegDeleteValueA(hSubA, "StrA"), "RegDeleteValueA[live]");
        ExpectWin32Err(KB::InvokeRegDeleteValueA(hSubA, "StrA"), "RegDeleteValueA[missing]");

        ::RegCloseKey(hSubW);
        ::RegCloseKey(hSubA);
        ExpectWin32Ok(KB::InvokeRegDeleteKeyExW(rootKey.Get(), L"SubW", 0U, 0U), "RegDeleteKeyExW[live]");
        ExpectWin32Err(KB::InvokeRegDeleteKeyExW(rootKey.Get(), L"SubW", 0U, 0U), "RegDeleteKeyExW[missing]");
        ExpectWin32Ok(KB::InvokeRegDeleteKeyExA(rootKey.Get(), "SubA", 0U, 0U), "RegDeleteKeyExA[live]");
        ExpectWin32Err(KB::InvokeRegDeleteKeyExA(rootKey.Get(), "SubA", 0U, 0U), "RegDeleteKeyExA[missing]");
        ExpectWin32Ok(KB::InvokeRegDeleteTreeW(rootKey.Get(), L"CopyDst"), "RegDeleteTreeW[live]");
        ExpectWin32Err(KB::InvokeRegDeleteTreeW(rootKey.Get(), L"NoSuchTreeW"), "RegDeleteTreeW[missing]");
        HKEY hTreeA = nullptr;
        ExpectWin32Ok(KB::InvokeRegCreateKeyExA(rootKey.Get(), "TreeA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hTreeA, nullptr), "RegCreateKeyExA[treeA]");
        if (hTreeA != nullptr) { ::RegCloseKey(hTreeA); }
        ExpectWin32Ok(KB::InvokeRegDeleteTreeA(rootKey.Get(), "TreeA"), "RegDeleteTreeA[live]");
        ExpectWin32Err(KB::InvokeRegDeleteTreeA(rootKey.Get(), "NoSuchTreeA"), "RegDeleteTreeA[missing]");
    }

    // 6. All 20 SHReg*US* APIs under a non-volatile HKCU scratch path (RAII-deleted via RegDeleteTreeW;
    //    cannot nest under ScopedVolatileRegKey because non-volatile child under volatile parent fails with ERROR_CHILD_MUST_BE_VOLATILE)
    {
        struct ScopedHkcuTreeGuard final
        {
            std::wstring path;
            explicit ScopedHkcuTreeGuard(std::wstring p) : path(std::move(p)) {}
            ~ScopedHkcuTreeGuard() noexcept { static_cast<void>(::RegDeleteTreeW(HKEY_CURRENT_USER, path.c_str())); }
        };

        const std::wstring shBaseW = L"Software\\CBNT_SHUs_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        ScopedHkcuTreeGuard shGuard(shBaseW);
        const std::string shBaseA = WideToAnsiLocal(shBaseW);

        constexpr std::uint32_t kShRegSetHkcu = 0x00000001U;
        constexpr std::uint32_t kShRegSetForceHkcu = 0x00000002U;
        constexpr std::uint32_t kShRegDelHkcu = 0x00000001U;
        constexpr std::uint32_t kShRegEnumHkcu = 0U;

        const std::wstring usPathW = shBaseW + L"\\SHUsW";
        const std::string usPathA = shBaseA + "\\SHUsA";

        // Wide SHReg*US* lifecycle
        HANDLE hUsW = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegCreateUSKeyW(usPathW.c_str(), KEY_ALL_ACCESS, nullptr, &hUsW, kShRegSetForceHkcu), "SHRegCreateUSKeyW[live]");
        ASSERT_NE(hUsW, nullptr);
        const wchar_t usStrW[] = L"SHValW";
        ExpectWin32Ok(KB::InvokeSHRegWriteUSValueW(hUsW, L"V1", REG_SZ, usStrW, static_cast<std::uint32_t>(sizeof(usStrW)), kShRegSetForceHkcu), "SHRegWriteUSValueW[force]");
        ExpectWin32Ok(KB::InvokeSHRegWriteUSValueW(hUsW, L"V1", REG_SZ, usStrW, static_cast<std::uint32_t>(sizeof(usStrW)), kShRegSetHkcu), "SHRegWriteUSValueW[hkcu]");
        ExpectWin32Ok(KB::InvokeSHRegSetUSValueW(usPathW.c_str(), L"BoolW", REG_SZ, L"YES", 8U, kShRegSetForceHkcu), "SHRegSetUSValueW[force]");
        ExpectWin32Ok(KB::InvokeSHRegSetUSValueW(usPathW.c_str(), L"BoolW", REG_SZ, L"YES", 8U, kShRegSetHkcu), "SHRegSetUSValueW[hkcu]");

        HANDLE hChildUsW = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegCreateUSKeyW(L"EmptySubW", KEY_ALL_ACCESS, hUsW, &hChildUsW, kShRegSetForceHkcu), "SHRegCreateUSKeyW[child]");
        if (hChildUsW != nullptr) { ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hChildUsW), "SHRegCloseUSKey[childW]"); }

        std::uint32_t cSub = 0U, maxSub = 0U, cVal = 0U, maxVal = 0U;
        ExpectWin32Ok(KB::InvokeSHRegQueryInfoUSKeyW(hUsW, &cSub, &maxSub, &cVal, &maxVal, kShRegEnumHkcu), "SHRegQueryInfoUSKeyW[live]");
        EXPECT_GE(cVal, 1U);
        std::array<wchar_t, 64U> eKeyW{};
        std::uint32_t eKeyWLen = static_cast<std::uint32_t>(eKeyW.size());
        ExpectWin32Ok(KB::InvokeSHRegEnumUSKeyW(hUsW, 0U, eKeyW.data(), &eKeyWLen, kShRegEnumHkcu), "SHRegEnumUSKeyW[live]");
        eKeyWLen = static_cast<std::uint32_t>(eKeyW.size());
        ExpectWin32Err(KB::InvokeSHRegEnumUSKeyW(hUsW, 99U, eKeyW.data(), &eKeyWLen, kShRegEnumHkcu), "SHRegEnumUSKeyW[oob]");

        std::array<wchar_t, 64U> eValW{};
        std::uint32_t eValWLen = static_cast<std::uint32_t>(eValW.size());
        std::uint32_t eType = 0U, eDataLen = 0U;
        ExpectWin32Ok(KB::InvokeSHRegEnumUSValueW(hUsW, 0U, eValW.data(), &eValWLen, &eType, nullptr, &eDataLen, kShRegEnumHkcu), "SHRegEnumUSValueW[live]");
        eValWLen = static_cast<std::uint32_t>(eValW.size());
        ExpectWin32Err(KB::InvokeSHRegEnumUSValueW(hUsW, 99U, eValW.data(), &eValWLen, &eType, nullptr, &eDataLen, kShRegEnumHkcu), "SHRegEnumUSValueW[oob]");

        std::uint32_t qLenW = 0U;
        ExpectWin32Ok(KB::InvokeSHRegQueryUSValueW(hUsW, L"V1", &eType, nullptr, &qLenW, FALSE, nullptr, 0U), "SHRegQueryUSValueW[size_query]");
        std::vector<std::uint8_t> qBufW(qLenW > 0U ? qLenW : 32U, 0U);
        ExpectWin32Ok(KB::InvokeSHRegQueryUSValueW(hUsW, L"V1", &eType, qBufW.data(), &qLenW, FALSE, nullptr, 0U), "SHRegQueryUSValueW[fill]");

        std::uint32_t gLenW = 0U;
        ExpectWin32Ok(KB::InvokeSHRegGetUSValueW(usPathW.c_str(), L"V1", &eType, nullptr, &gLenW, FALSE, nullptr, 0U), "SHRegGetUSValueW[size_query]");
        std::vector<std::uint8_t> gBufW(gLenW > 0U ? gLenW : 32U, 0U);
        ExpectWin32Ok(KB::InvokeSHRegGetUSValueW(usPathW.c_str(), L"V1", &eType, gBufW.data(), &gLenW, FALSE, nullptr, 0U), "SHRegGetUSValueW[fill]");

        ExpectBoolTrue(KB::InvokeSHRegGetBoolUSValueW(usPathW.c_str(), L"BoolW", FALSE, FALSE), "SHRegGetBoolUSValueW[true]");
        ExpectBoolFalse(KB::InvokeSHRegGetBoolUSValueW(usPathW.c_str(), L"MissingBoolW", FALSE, FALSE), "SHRegGetBoolUSValueW[default_false]");

        HANDLE hOpenUsW = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegOpenUSKeyW(usPathW.c_str(), KEY_READ, nullptr, &hOpenUsW, FALSE), "SHRegOpenUSKeyW[live]");
        if (hOpenUsW != nullptr) { ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hOpenUsW), "SHRegCloseUSKey[openW]"); }
        ExpectWin32Err(KB::InvokeSHRegOpenUSKeyW(L"Software\\CbntNoSuchUsKey_9999", KEY_READ, nullptr, &hOpenUsW, FALSE), "SHRegOpenUSKeyW[missing]");

        ExpectWin32Ok(KB::InvokeSHRegDeleteUSValueW(hUsW, L"V1", kShRegDelHkcu), "SHRegDeleteUSValueW[live]");
        ExpectWin32Err(KB::InvokeSHRegDeleteUSValueW(hUsW, L"V1", kShRegDelHkcu), "SHRegDeleteUSValueW[missing]");
        ExpectWin32Ok(KB::InvokeSHRegDeleteEmptyUSKeyW(hUsW, L"EmptySubW", kShRegDelHkcu), "SHRegDeleteEmptyUSKeyW[live]");
        ExpectWin32Err(KB::InvokeSHRegDeleteEmptyUSKeyW(hUsW, L"EmptySubW", kShRegDelHkcu), "SHRegDeleteEmptyUSKeyW[missing]");
        ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hUsW), "SHRegCloseUSKey[rootW]");

        // ANSI SHReg*US* lifecycle
        HANDLE hUsA = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegCreateUSKeyA(usPathA.c_str(), KEY_ALL_ACCESS, nullptr, &hUsA, kShRegSetForceHkcu), "SHRegCreateUSKeyA[live]");
        ASSERT_NE(hUsA, nullptr);
        const char usStrA[] = "SHValA";
        ExpectWin32Ok(KB::InvokeSHRegWriteUSValueA(hUsA, "V1", REG_SZ, usStrA, static_cast<std::uint32_t>(sizeof(usStrA)), kShRegSetForceHkcu), "SHRegWriteUSValueA[force]");
        ExpectWin32Ok(KB::InvokeSHRegWriteUSValueA(hUsA, "V1", REG_SZ, usStrA, static_cast<std::uint32_t>(sizeof(usStrA)), kShRegSetHkcu), "SHRegWriteUSValueA[hkcu]");
        ExpectWin32Ok(KB::InvokeSHRegSetUSValueA(usPathA.c_str(), "BoolA", REG_SZ, "YES", 4U, kShRegSetForceHkcu), "SHRegSetUSValueA[force]");
        ExpectWin32Ok(KB::InvokeSHRegSetUSValueA(usPathA.c_str(), "BoolA", REG_SZ, "YES", 4U, kShRegSetHkcu), "SHRegSetUSValueA[hkcu]");

        HANDLE hChildUsA = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegCreateUSKeyA("EmptySubA", KEY_ALL_ACCESS, hUsA, &hChildUsA, kShRegSetForceHkcu), "SHRegCreateUSKeyA[child]");
        if (hChildUsA != nullptr) { ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hChildUsA), "SHRegCloseUSKey[childA]"); }

        ExpectWin32Ok(KB::InvokeSHRegQueryInfoUSKeyA(hUsA, &cSub, &maxSub, &cVal, &maxVal, kShRegEnumHkcu), "SHRegQueryInfoUSKeyA[live]");
        std::array<char, 64U> eKeyA{};
        std::uint32_t eKeyALen = static_cast<std::uint32_t>(eKeyA.size());
        ExpectWin32Ok(KB::InvokeSHRegEnumUSKeyA(hUsA, 0U, eKeyA.data(), &eKeyALen, kShRegEnumHkcu), "SHRegEnumUSKeyA[live]");
        eKeyALen = static_cast<std::uint32_t>(eKeyA.size());
        ExpectWin32Err(KB::InvokeSHRegEnumUSKeyA(hUsA, 99U, eKeyA.data(), &eKeyALen, kShRegEnumHkcu), "SHRegEnumUSKeyA[oob]");

        std::array<char, 64U> eValA{};
        std::uint32_t eValALen = static_cast<std::uint32_t>(eValA.size());
        ExpectWin32Ok(KB::InvokeSHRegEnumUSValueA(hUsA, 0U, eValA.data(), &eValALen, &eType, nullptr, &eDataLen, kShRegEnumHkcu), "SHRegEnumUSValueA[live]");
        eValALen = static_cast<std::uint32_t>(eValA.size());
        ExpectWin32Err(KB::InvokeSHRegEnumUSValueA(hUsA, 99U, eValA.data(), &eValALen, &eType, nullptr, &eDataLen, kShRegEnumHkcu), "SHRegEnumUSValueA[oob]");

        std::uint32_t qLenA = 0U;
        ExpectWin32Ok(KB::InvokeSHRegQueryUSValueA(hUsA, "V1", &eType, nullptr, &qLenA, FALSE, nullptr, 0U), "SHRegQueryUSValueA[size_query]");
        std::vector<std::uint8_t> qBufA(qLenA > 0U ? qLenA : 32U, 0U);
        ExpectWin32Ok(KB::InvokeSHRegQueryUSValueA(hUsA, "V1", &eType, qBufA.data(), &qLenA, FALSE, nullptr, 0U), "SHRegQueryUSValueA[fill]");

        std::uint32_t gLenA = 0U;
        ExpectWin32Ok(KB::InvokeSHRegGetUSValueA(usPathA.c_str(), "V1", &eType, nullptr, &gLenA, FALSE, nullptr, 0U), "SHRegGetUSValueA[size_query]");
        std::vector<std::uint8_t> gBufA(gLenA > 0U ? gLenA : 32U, 0U);
        ExpectWin32Ok(KB::InvokeSHRegGetUSValueA(usPathA.c_str(), "V1", &eType, gBufA.data(), &gLenA, FALSE, nullptr, 0U), "SHRegGetUSValueA[fill]");

        ExpectBoolTrue(KB::InvokeSHRegGetBoolUSValueA(usPathA.c_str(), "BoolA", FALSE, FALSE), "SHRegGetBoolUSValueA[true]");
        ExpectBoolFalse(KB::InvokeSHRegGetBoolUSValueA(usPathA.c_str(), "MissingBoolA", FALSE, FALSE), "SHRegGetBoolUSValueA[default_false]");

        HANDLE hOpenUsA = nullptr;
        ExpectWin32Ok(KB::InvokeSHRegOpenUSKeyA(usPathA.c_str(), KEY_READ, nullptr, &hOpenUsA, FALSE), "SHRegOpenUSKeyA[live]");
        if (hOpenUsA != nullptr) { ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hOpenUsA), "SHRegCloseUSKey[openA]"); }
        ExpectWin32Err(KB::InvokeSHRegOpenUSKeyA("Software\\CbntNoSuchUsKeyA_9999", KEY_READ, nullptr, &hOpenUsA, FALSE), "SHRegOpenUSKeyA[missing]");

        ExpectWin32Ok(KB::InvokeSHRegDeleteUSValueA(hUsA, "V1", kShRegDelHkcu), "SHRegDeleteUSValueA[live]");
        ExpectWin32Err(KB::InvokeSHRegDeleteUSValueA(hUsA, "V1", kShRegDelHkcu), "SHRegDeleteUSValueA[missing]");
        ExpectWin32Ok(KB::InvokeSHRegDeleteEmptyUSKeyA(hUsA, "EmptySubA", kShRegDelHkcu), "SHRegDeleteEmptyUSKeyA[live]");
        ExpectWin32Err(KB::InvokeSHRegDeleteEmptyUSKeyA(hUsA, "EmptySubA", kShRegDelHkcu), "SHRegDeleteEmptyUSKeyA[missing]");
        ExpectWin32Ok(KB::InvokeSHRegCloseUSKey(hUsA), "SHRegCloseUSKey[rootA]");
    }
}


TEST(Func_RaiiKernelBase_RegistryAndState, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernelbase!CheckIfStateChangeNotificationExists
    {
        ExpectBoolFalse(KB::InvokeCheckIfStateChangeNotificationExists(nullptr, static_cast<std::uintptr_t>(0)), "CheckIfStateChangeNotificationExists[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        ExpectBoolFalse(KB::InvokeCheckIfStateChangeNotificationExists(c1_b0.data(), static_cast<std::uintptr_t>(0)), "CheckIfStateChangeNotificationExists[invalid_b2]");
    }
    // kernelbase!EnumerateStateContainerItems
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectBoolFalse(KB::InvokeEnumerateStateContainerItems(MakeBogusHkey(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "EnumerateStateContainerItems[invalid_b1]");
        ExpectBoolFalse(KB::InvokeEnumerateStateContainerItems(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "EnumerateStateContainerItems[invalid_b2]");
    }
    // kernelbase!GetAppDataFolder
    {
        ExpectBoolFalse(KB::InvokeGetAppDataFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetAppDataFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetAppDataFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetAppDataFolder[invalid_b2]");
    }
    // kernelbase!GetHivePath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        c0_b3[0] = static_cast<std::uint32_t>(256U);
        ExpectBoolFalse(KB::InvokeGetHivePath(c0_b0.data(), static_cast<std::int32_t>(0), c0_b2.data(), c0_b3.data()), "GetHivePath[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        ExpectBoolFalse(KB::InvokeGetHivePath(c1_b0.data(), static_cast<std::int32_t>(0), c1_b2.data(), c1_b3.data()), "GetHivePath[invalid_b2]");
    }
    // kernelbase!GetPersistedRegistryLocationW
    {
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetPersistedRegistryLocationW(L"", L"Z:\\__winapi_probe_nonexistent__\\x", c0_b2.data(), static_cast<std::uint32_t>(0), c0_b4.data()), "GetPersistedRegistryLocationW[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        ExpectWin32Err(KB::InvokeGetPersistedRegistryLocationW(L"", L"", c1_b2.data(), static_cast<std::uint32_t>(0), c1_b4.data()), "GetPersistedRegistryLocationW[invalid_b2]");
    }
    // kernelbase!GetPersistedRegistryValueW
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b7{};
        ExpectWin32Err(KB::InvokeGetPersistedRegistryValueW(L"", L"Z:\\__winapi_probe_nonexistent__\\x", L"", static_cast<std::uint32_t>(0), c0_b4.data(), c0_b5.data(), static_cast<std::uint32_t>(0), c0_b7.data()), "GetPersistedRegistryValueW[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b7{};
        ExpectWin32Err(KB::InvokeGetPersistedRegistryValueW(L"", L"", L"", static_cast<std::uint32_t>(0), c1_b4.data(), c1_b5.data(), static_cast<std::uint32_t>(0), c1_b7.data()), "GetPersistedRegistryValueW[invalid_b2]");
    }
    // kernelbase!GetPublisherCacheFolder
    {
        ExpectBoolFalse(KB::InvokeGetPublisherCacheFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPublisherCacheFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetPublisherCacheFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPublisherCacheFolder[invalid_b2]");
    }
    // kernelbase!GetPublisherRootFolder
    {
        ExpectBoolFalse(KB::InvokeGetPublisherRootFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPublisherRootFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetPublisherRootFolder(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPublisherRootFolder[invalid_b2]");
    }
    // kernelbase!GetRoamingLastObservedChangeTime
    {
        ExpectBoolFalse(KB::InvokeGetRoamingLastObservedChangeTime(nullptr, static_cast<std::uintptr_t>(0)), "GetRoamingLastObservedChangeTime[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        ExpectBoolFalse(KB::InvokeGetRoamingLastObservedChangeTime(c1_b0.data(), static_cast<std::uintptr_t>(0)), "GetRoamingLastObservedChangeTime[invalid_b2]");
    }
    // kernelbase!GetSecureSystemAppDataFolder
    {
        ExpectBoolFalse(KB::InvokeGetSecureSystemAppDataFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSecureSystemAppDataFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSecureSystemAppDataFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSecureSystemAppDataFolder[invalid_b2]");
    }
    // kernelbase!GetSerializedAtomBytes
    {
        ExpectBoolFalse(KB::InvokeGetSerializedAtomBytes(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSerializedAtomBytes[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSerializedAtomBytes(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSerializedAtomBytes[invalid_b2]");
    }
    // kernelbase!GetSharedLocalFolder
    {
        ExpectBoolFalse(KB::InvokeGetSharedLocalFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSharedLocalFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSharedLocalFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSharedLocalFolder[invalid_b2]");
    }
    // kernelbase!GetStateContainerDepth
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        ExpectBoolFalse(KB::InvokeGetStateContainerDepth(c0_b0.data(), static_cast<std::uintptr_t>(0)), "GetStateContainerDepth[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetStateContainerDepth(nullptr, static_cast<std::uintptr_t>(0)), "GetStateContainerDepth[invalid_b2]");
    }
    // kernelbase!GetStateFolder
    {
        ExpectBoolFalse(KB::InvokeGetStateFolder(nullptr, static_cast<std::int32_t>(0), nullptr, nullptr), "GetStateFolder[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        c1_b3[0] = static_cast<std::uint32_t>(256U);
        ExpectBoolFalse(KB::InvokeGetStateFolder(c1_b0.data(), static_cast<std::int32_t>(0), c1_b2.data(), c1_b3.data()), "GetStateFolder[invalid_b2]");
    }
    // kernelbase!GetStateRootFolder
    {
        ExpectBoolFalse(KB::InvokeGetStateRootFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateRootFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetStateRootFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateRootFolder[invalid_b2]");
    }
    // kernelbase!GetStateRootFolderBase
    {
        ExpectBoolFalse(KB::InvokeGetStateRootFolderBase(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateRootFolderBase[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetStateRootFolderBase(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateRootFolderBase[invalid_b2]");
    }
    // kernelbase!GetStateSettingsFolder
    {
        ExpectBoolFalse(KB::InvokeGetStateSettingsFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateSettingsFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetStateSettingsFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetStateSettingsFolder[invalid_b2]");
    }
    // kernelbase!GetStateVersion
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::int32_t, 64U> c0_b2{};
        ExpectBoolFalse(KB::InvokeGetStateVersion(nullptr, c0_b1.data(), c0_b2.data()), "GetStateVersion[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetStateVersion(nullptr, nullptr, nullptr), "GetStateVersion[invalid_b2]");
    }
    // kernelbase!GetSystemAppDataFolder
    {
        ExpectBoolFalse(KB::InvokeGetSystemAppDataFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSystemAppDataFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataFolder[invalid_b2]");
    }
    // kernelbase!GetSystemAppDataKey
    {
        ExpectBoolFalse(KB::InvokeGetSystemAppDataKey(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataKey[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSystemAppDataKey(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemAppDataKey[invalid_b2]");
    }
    // kernelbase!GetSystemMetadataPath
    {
        ExpectWin32Err(KB::InvokeGetSystemMetadataPath(nullptr, nullptr), "GetSystemMetadataPath[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetSystemMetadataPath(c1_b0.data(), c1_b1.data()), "GetSystemMetadataPath[invalid_b2]");
    }
    // kernelbase!GetSystemMetadataPathForPackage
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetSystemMetadataPathForPackage(c0_b0.data(), c0_b1.data(), c0_b2.data()), "GetSystemMetadataPathForPackage[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetSystemMetadataPathForPackage(nullptr, nullptr, nullptr), "GetSystemMetadataPathForPackage[invalid_b2]");
    }
    // kernelbase!GetSystemMetadataPathForPackageFamily
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetSystemMetadataPathForPackageFamily(c0_b0.data(), c0_b1.data(), nullptr), "GetSystemMetadataPathForPackageFamily[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetSystemMetadataPathForPackageFamily(nullptr, nullptr, nullptr), "GetSystemMetadataPathForPackageFamily[invalid_b2]");
    }
    // kernelbase!GetSystemStateRootFolder
    {
        ExpectBoolFalse(KB::InvokeGetSystemStateRootFolder(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemStateRootFolder[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetSystemStateRootFolder(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetSystemStateRootFolder[invalid_b2]");
    }
    // kernelbase!MapPredefinedHandleInternal
    {
        alignas(16) std::array<HKEY, 64U> c0_b1{};
        { const std::uint32_t sz = 64U; std::memcpy(c0_b1.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<HKEY, 64U> c0_b2{};
        { const std::uint32_t sz = 64U; std::memcpy(c0_b2.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        { const std::uint32_t sz = 64U; std::memcpy(c0_b3.data(), &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeMapPredefinedHandleInternal(MakeBogusHkey(), c0_b1.data(), c0_b2.data(), c0_b3.data()), "MapPredefinedHandleInternal[invalid_b1]");
        alignas(16) std::array<HKEY, 64U> c1_b1{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b1.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<HKEY, 64U> c1_b2{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b2.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b3.data(), &sz, sizeof(sz)); }
        ExpectBoolFalse(KB::InvokeMapPredefinedHandleInternal(MakeBogusHkey(), c1_b1.data(), c1_b2.data(), c1_b3.data()), "MapPredefinedHandleInternal[invalid_b2]");
    }
    // kernelbase!OpenRegKey
    {
        alignas(16) std::array<HANDLE, 64U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectNtErr(KB::InvokeOpenRegKey(c0_b0.data(), c0_b1.data(), L"", static_cast<std::uint32_t>(-1), static_cast<char>(-1)), "OpenRegKey[invalid_b1]");
    }
    // kernelbase!QueryStateAtomValueInfo
    {
        ExpectBoolFalse(KB::InvokeQueryStateAtomValueInfo(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "QueryStateAtomValueInfo[invalid_b1]");
        ExpectBoolFalse(KB::InvokeQueryStateAtomValueInfo(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "QueryStateAtomValueInfo[invalid_b2]");
    }
    // kernelbase!QueryStateContainerItemInfo
    {
        alignas(16) std::array<char, 256U> c0_b1{};
        ExpectBoolFalse(KB::InvokeQueryStateContainerItemInfo(nullptr, c0_b1.data(), nullptr), "QueryStateContainerItemInfo[invalid_b1]");
        ExpectBoolFalse(KB::InvokeQueryStateContainerItemInfo(nullptr, nullptr, nullptr), "QueryStateContainerItemInfo[invalid_b2]");
    }
    // kernelbase!SHRegQueryInfoUSKeyA
    {
        ExpectWin32Err(KB::InvokeSHRegQueryInfoUSKeyA(nullptr, nullptr, nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "SHRegQueryInfoUSKeyA[invalid_b1]");
    }
    // kernelbase!SHRegQueryInfoUSKeyW
    {
        ExpectWin32Err(KB::InvokeSHRegQueryInfoUSKeyW(nullptr, nullptr, nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0)), "SHRegQueryInfoUSKeyW[invalid_b1]");
    }
    // kernelbase!UnsubscribeStateChangeNotification
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        ExpectBoolTrue(KB::InvokeUnsubscribeStateChangeNotification(c0_b0.data()), "UnsubscribeStateChangeNotification[b1]");
        ExpectBoolFalse(KB::InvokeUnsubscribeStateChangeNotification(nullptr), "UnsubscribeStateChangeNotification[invalid_b2]");
    }
}
