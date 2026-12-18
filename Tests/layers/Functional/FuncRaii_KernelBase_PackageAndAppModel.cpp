/// @file FuncRaii_KernelBase_PackageAndAppModel.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (Package, AppModel, AppPolicy & Quirks).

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

TEST(Func_RaiiKernelBase_PackageAndAppModel, LiveAppPolicyDeveloperModeQuirksAndRelease)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. All 8 AppPolicyGet* APIs (live positive on current process token + negative on nullptr!)
    ScopedProcessToken appPolTok(TOKEN_QUERY);
    ASSERT_TRUE(appPolTok.Valid());
    HANDLE effTok = appPolTok.Get();
    {
        std::int32_t policyVal = 0;
        ExpectWin32Ok(KB::InvokeAppPolicyGetClrCompat(effTok, &policyVal), "AppPolicyGetClrCompat[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetClrCompat(effTok, nullptr), "AppPolicyGetClrCompat[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetCreateFileAccess(effTok, &policyVal), "AppPolicyGetCreateFileAccess[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetCreateFileAccess(effTok, nullptr), "AppPolicyGetCreateFileAccess[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetLifecycleManagement(effTok, &policyVal), "AppPolicyGetLifecycleManagement[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetLifecycleManagement(effTok, nullptr), "AppPolicyGetLifecycleManagement[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetMediaFoundationCodecLoading(effTok, &policyVal), "AppPolicyGetMediaFoundationCodecLoading[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetMediaFoundationCodecLoading(effTok, nullptr), "AppPolicyGetMediaFoundationCodecLoading[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetProcessTerminationMethod(effTok, &policyVal), "AppPolicyGetProcessTerminationMethod[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetProcessTerminationMethod(effTok, nullptr), "AppPolicyGetProcessTerminationMethod[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetShowDeveloperDiagnostic(effTok, &policyVal), "AppPolicyGetShowDeveloperDiagnostic[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetShowDeveloperDiagnostic(effTok, nullptr), "AppPolicyGetShowDeveloperDiagnostic[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetThreadInitializationType(effTok, &policyVal), "AppPolicyGetThreadInitializationType[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetThreadInitializationType(effTok, nullptr), "AppPolicyGetThreadInitializationType[null]");

        ExpectWin32Ok(KB::InvokeAppPolicyGetWindowingModel(effTok, &policyVal), "AppPolicyGetWindowingModel[live]");
        ExpectWin32Err(KB::InvokeAppPolicyGetWindowingModel(effTok, nullptr), "AppPolicyGetWindowingModel[null]");
    }

    // 2. DeveloperMode / Sideloading / CheckIsMSIXPackage / QuirkIsEnabled* / PSM / DeletePackageDependency / GetAppModelVersion / ReleasePackagedDataForFile
    {
        std::int32_t devEn = 0;
        ExpectHrOk(KB::InvokeIsDeveloperModeEnabled(&devEn), "IsDeveloperModeEnabled[live]");
        EXPECT_TRUE(devEn == 0 || devEn == 1);
        ExpectHrErr(KB::InvokeIsDeveloperModeEnabled(nullptr), "IsDeveloperModeEnabled[null]");

        std::uint32_t devPol1 = 0U;
        std::uint32_t devPol2 = 0U;
        ExpectHrOk(KB::InvokeIsDeveloperModePolicyApplied(&devPol1), "IsDeveloperModePolicyApplied[live1]");
        ExpectHrOk(KB::InvokeIsDeveloperModePolicyApplied(&devPol2), "IsDeveloperModePolicyApplied[live2]");
        EXPECT_EQ(devPol1, devPol2);

        std::uint32_t sideEn = 0U;
        ExpectHrOk(KB::InvokeIsSideloadingEnabled(&sideEn), "IsSideloadingEnabled[live]");
        ExpectHrErr(KB::InvokeIsSideloadingEnabled(nullptr), "IsSideloadingEnabled[null]");

        std::uint32_t sidePol = 0U;
        ExpectWin32Ok(KB::InvokeIsSideloadingPolicyApplied(&sidePol), "IsSideloadingPolicyApplied[live]");
        std::uint32_t sidePol2 = 0U;
        ExpectWin32Ok(KB::InvokeIsSideloadingPolicyApplied(&sidePol2), "IsSideloadingPolicyApplied[repeat]");
        EXPECT_EQ(sidePol, sidePol2);

        std::int32_t isMsix = 1;
        ExpectHrOk(KB::InvokeCheckIsMSIXPackage(L"C:\\Windows\\System32\\notepad.exe", &isMsix), "CheckIsMSIXPackage[notepad_false]");
        EXPECT_EQ(isMsix, 0);
        ExpectHrErr(KB::InvokeCheckIsMSIXPackage(L"", &isMsix), "CheckIsMSIXPackage[empty_path]");

        std::int32_t qEn = 0;
        ExpectValIn(KB::InvokeQuirkIsEnabled2(0x00010001U, ::GetCurrentProcess(), &qEn), { 0ULL, 1ULL }, "QuirkIsEnabled2[live]");
        ExpectBoolTrue(KB::InvokeQuirkIsEnabled2(0U, nullptr, nullptr), "QuirkIsEnabled2[zero_id]");

        std::int32_t qpEn = 0;
        ExpectHrOk(KB::InvokeQuirkIsEnabledForProcess(::GetCurrentProcess(), 0x00010001, &qpEn), "QuirkIsEnabledForProcess[live]");
        ExpectHrErr(KB::InvokeQuirkIsEnabledForProcess(nullptr, 0, nullptr), "QuirkIsEnabledForProcess[null]");

        // Pure string PSM comparisons (live positive + negative!)
        ExpectBoolTrue(KB::InvokePsmEqualApplication(L"CbntPkgA+App1", L"CbntPkgA+App1"), "PsmEqualApplication[equal]");
        ExpectBoolFalse(KB::InvokePsmEqualApplication(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmEqualApplication[unequal]");
        ExpectBoolTrue(KB::InvokePsmEqualPackage(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmEqualPackage[equal]");
        ExpectBoolFalse(KB::InvokePsmEqualPackage(L"CbntPkgA+App1", L"CbntPkgB+App1"), "PsmEqualPackage[unequal]");
        ExpectBoolFalse(KB::InvokePsmIsChildKey(L"CbntPkgA+App1", L"CbntPkgA+App1"), "PsmIsChildKey[same]");
        ExpectBoolFalse(KB::InvokePsmIsChildKey(L"CbntPkgA+App1", L"CbntPkgA+App2"), "PsmIsChildKey[diff]");

        // DeletePackageDependency & GetAppModelVersion
        ExpectHrErr(KB::InvokeDeletePackageDependency(nullptr), "DeletePackageDependency[null]");
        ExpectHrOk(KB::InvokeDeletePackageDependency(L""), "DeletePackageDependency[empty_idempotent]");
        ExpectWin32Err(KB::InvokeGetAppModelVersion(nullptr), "GetAppModelVersion[null]");
        std::int64_t amVer = 0LL;
        const auto rAmv = KB::InvokeGetAppModelVersion(&amVer);
        if (rAmv.has_value() && *rAmv == ERROR_SUCCESS) { ExpectWin32Ok(rAmv, "GetAppModelVersion[live]"); }
        else { ExpectWin32Err(rAmv, "GetAppModelVersion[not_configured]"); }

        // ReleasePackagedDataForFile (frees HeapAlloc buffer cleanly + null no-op)
        ExpectVoidOk(KB::InvokeReleasePackagedDataForFile(nullptr), "ReleasePackagedDataForFile[null]");
        void* const zeroPkg = ::HeapAlloc(::GetProcessHeap(), HEAP_ZERO_MEMORY, 4096U);
        ASSERT_NE(zeroPkg, nullptr);
        ExpectVoidOk(KB::InvokeReleasePackagedDataForFile(zeroPkg), "ReleasePackagedDataForFile[heap_zero]");
    }
}


TEST(Func_RaiiKernelBase_PackageAndAppModel, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernelbase!AddExtensionProgId
    {
        ExpectHrErr(KB::InvokeAddExtensionProgId(L"123", L"123", L"123", L"123"), "AddExtensionProgId[invalid_b1]");
        ExpectHrErr(KB::InvokeAddExtensionProgId(L"", L"", L"", L""), "AddExtensionProgId[invalid_b2]");
    }
    // kernelbase!AddPackageNameAliasesByPackageDependency
    {
        ExpectHrErr(KB::InvokeAddPackageNameAliasesByPackageDependency("123", static_cast<std::uint32_t>(0), nullptr), "AddPackageNameAliasesByPackageDependency[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b2{};
        ExpectHrErr(KB::InvokeAddPackageNameAliasesByPackageDependency("", static_cast<std::uint32_t>(0), c1_b2.data()), "AddPackageNameAliasesByPackageDependency[invalid_b2]");
    }
    // kernelbase!AddPackageNameAliasesByPackageFullName
    {
        ExpectHrErr(KB::InvokeAddPackageNameAliasesByPackageFullName("123", static_cast<std::uint32_t>(0), nullptr), "AddPackageNameAliasesByPackageFullName[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b2{};
        ExpectHrErr(KB::InvokeAddPackageNameAliasesByPackageFullName("", static_cast<std::uint32_t>(0), c1_b2.data()), "AddPackageNameAliasesByPackageFullName[invalid_b2]");
    }
    // kernelbase!AppXGetApplicationData
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b1{};
        ExpectHrErr(KB::InvokeAppXGetApplicationData(c0_b0.data(), c0_b1.data(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "AppXGetApplicationData[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b2{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b3{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b4{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b5{};
        alignas(16) std::array<void*, 64U> c1_b6{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b7{};
        ExpectHrErr(KB::InvokeAppXGetApplicationData(c1_b0.data(), c1_b1.data(), c1_b2.data(), c1_b3.data(), c1_b4.data(), c1_b5.data(), c1_b6.data(), c1_b7.data()), "AppXGetApplicationData[invalid_b2]");
    }
    // kernelbase!AppXGetDevelopmentMode
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<std::uint16_t>(256U);
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(KB::InvokeAppXGetDevelopmentMode(c0_b0.data(), c0_b1.data()), "AppXGetDevelopmentMode[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectHrErr(KB::InvokeAppXGetDevelopmentMode(c1_b0.data(), c1_b1.data()), "AppXGetDevelopmentMode[invalid_b2]");
    }
    // kernelbase!AppXGetOSMaxVersionTested
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<std::uint16_t>(256U);
        alignas(16) std::array<std::uint64_t, 64U> c0_b1{};
        ExpectHrErr(KB::InvokeAppXGetOSMaxVersionTested(c0_b0.data(), c0_b1.data()), "AppXGetOSMaxVersionTested[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b1{};
        ExpectHrErr(KB::InvokeAppXGetOSMaxVersionTested(c1_b0.data(), c1_b1.data()), "AppXGetOSMaxVersionTested[invalid_b2]");
    }
    // kernelbase!AppXGetPackageCapabilities
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeAppXGetPackageCapabilities(c0_b0.data(), nullptr, nullptr, nullptr), "AppXGetPackageCapabilities[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::int32_t, 64U> c1_b1{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b2{};
        alignas(16) std::array<std::int32_t, 64U> c1_b3{};
        ExpectHrErr(KB::InvokeAppXGetPackageCapabilities(c1_b0.data(), c1_b1.data(), c1_b2.data(), c1_b3.data()), "AppXGetPackageCapabilities[invalid_b2]");
    }
    // kernelbase!AppXLookupDisplayName
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeAppXLookupDisplayName(c0_b0.data(), nullptr), "AppXLookupDisplayName[invalid_b1]");
    }
    // kernelbase!AppXLookupMoniker
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeAppXLookupMoniker(c0_b0.data(), nullptr), "AppXLookupMoniker[invalid_b1]");
    }
    // kernelbase!CouldMultiUserAppsBehaviorBePossibleForPackage
    {
        ExpectHrErr(KB::InvokeCouldMultiUserAppsBehaviorBePossibleForPackage(nullptr, nullptr), "CouldMultiUserAppsBehaviorBePossibleForPackage[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(KB::InvokeCouldMultiUserAppsBehaviorBePossibleForPackage(c1_b0.data(), c1_b1.data()), "CouldMultiUserAppsBehaviorBePossibleForPackage[invalid_b2]");
    }
    // kernelbase!EnumerateExtensionNames
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b5{};
        ExpectHrErr(KB::InvokeEnumerateExtensionNames(static_cast<std::uint32_t>(1U), c0_b1.data(), c0_b2.data(), c0_b3.data(), static_cast<std::uintptr_t>(1U), c0_b5.data()), "EnumerateExtensionNames[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b5{};
        ExpectHrErr(KB::InvokeEnumerateExtensionNames(static_cast<std::uint32_t>(0), c1_b1.data(), c1_b2.data(), c1_b3.data(), static_cast<std::uintptr_t>(0), c1_b5.data()), "EnumerateExtensionNames[invalid_b2]");
    }
    // kernelbase!FindPackageDependency
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectHrErr(KB::InvokeFindPackageDependency(nullptr, c0_b1.data(), nullptr), "FindPackageDependency[invalid_b1]");
        ExpectHrErr(KB::InvokeFindPackageDependency(nullptr, nullptr, nullptr), "FindPackageDependency[invalid_b2]");
    }
    // kernelbase!FindPackagesByPackageFamily
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<wchar_t*, 64U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        alignas(16) std::array<wchar_t, 256U> c0_b5{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b6{};
        ExpectWin32Err(KB::InvokeFindPackagesByPackageFamily(L"", static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data(), c0_b5.data(), c0_b6.data()), "FindPackagesByPackageFamily[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<wchar_t*, 64U> c1_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        alignas(16) std::array<wchar_t, 256U> c1_b5{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b6{};
        ExpectWin32Err(KB::InvokeFindPackagesByPackageFamily(L"Z:\\__winapi_probe_nonexistent__\\x", static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data(), c1_b4.data(), c1_b5.data(), c1_b6.data()), "FindPackagesByPackageFamily[invalid_b2]");
    }
    // kernelbase!GetAlternatePackageRoots
    {
        ExpectBoolFalse(KB::InvokeGetAlternatePackageRoots(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetAlternatePackageRoots[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetAlternatePackageRoots(static_cast<std::uintptr_t>(-42), static_cast<std::uintptr_t>(0)), "GetAlternatePackageRoots[invalid_b2]");
    }
    // kernelbase!GetCurrentApplicationUserModelId
    {
        ExpectWin32Err(KB::InvokeGetCurrentApplicationUserModelId(nullptr, nullptr), "GetCurrentApplicationUserModelId[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentApplicationUserModelId(c1_b0.data(), c1_b1.data()), "GetCurrentApplicationUserModelId[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageApplicationContext
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageApplicationContext(c0_b0.data(), static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U)), "GetCurrentPackageApplicationContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageApplicationContext(nullptr, static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetCurrentPackageApplicationContext[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageApplicationResourcesContext
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageApplicationResourcesContext(static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), c0_b2.data()), "GetCurrentPackageApplicationResourcesContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageApplicationResourcesContext(static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetCurrentPackageApplicationResourcesContext[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageContext
    {
        alignas(16) std::array<void*, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageContext(static_cast<std::int32_t>(1U), static_cast<std::uintptr_t>(1U), c0_b2.data()), "GetCurrentPackageContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageContext(static_cast<std::int32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetCurrentPackageContext[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageFamilyName
    {
        ExpectWin32Err(KB::InvokeGetCurrentPackageFamilyName(nullptr, nullptr), "GetCurrentPackageFamilyName[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageFamilyName(c1_b0.data(), c1_b1.data()), "GetCurrentPackageFamilyName[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageFullName
    {
        ExpectWin32Err(KB::InvokeGetCurrentPackageFullName(nullptr, nullptr), "GetCurrentPackageFullName[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageFullName(c1_b0.data(), c1_b1.data()), "GetCurrentPackageFullName[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageGlobalizationContext
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageGlobalizationContext(static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), c0_b2.data()), "GetCurrentPackageGlobalizationContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageGlobalizationContext(static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetCurrentPackageGlobalizationContext[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageId
    {
        ExpectWin32Err(KB::InvokeGetCurrentPackageId(nullptr, nullptr), "GetCurrentPackageId[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageId(c1_b0.data(), c1_b1.data()), "GetCurrentPackageId[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageInfo
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageInfo(static_cast<std::uint32_t>(0), c0_b1.data(), c0_b2.data(), c0_b3.data()), "GetCurrentPackageInfo[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageInfo(static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetCurrentPackageInfo[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageInfo2
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageInfo2(static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetCurrentPackageInfo2[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageInfo2(static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetCurrentPackageInfo2[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageInfo3
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectHrErr(KB::InvokeGetCurrentPackageInfo3(static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetCurrentPackageInfo3[invalid_b1]");
        ExpectHrErr(KB::InvokeGetCurrentPackageInfo3(static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetCurrentPackageInfo3[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageInfo_PackageNameAliases
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectBoolFalse(KB::InvokeGetCurrentPackageInfo_PackageNameAliases(static_cast<std::int32_t>(0), c0_b1.data(), nullptr, c0_b3.data()), "GetCurrentPackageInfo_PackageNameAliases[invalid_b1]");
        ExpectHrErr(KB::InvokeGetCurrentPackageInfo_PackageNameAliases(static_cast<std::int32_t>(0), nullptr, nullptr, nullptr), "GetCurrentPackageInfo_PackageNameAliases[invalid_b2]");
    }
    // kernelbase!GetCurrentPackagePath
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackagePath(c0_b0.data(), c0_b1.data()), "GetCurrentPackagePath[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackagePath(nullptr, nullptr), "GetCurrentPackagePath[invalid_b2]");
    }
    // kernelbase!GetCurrentPackagePath2
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackagePath2(static_cast<std::int32_t>(0), c0_b1.data(), L"Z:\\__winapi_probe_nonexistent__\\x"), "GetCurrentPackagePath2[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackagePath2(static_cast<std::int32_t>(0), c1_b1.data(), L""), "GetCurrentPackagePath2[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageResourcesContext
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageResourcesContext(static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), c0_b2.data()), "GetCurrentPackageResourcesContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageResourcesContext(static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetCurrentPackageResourcesContext[invalid_b2]");
    }
    // kernelbase!GetCurrentTargetPlatformContext
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentTargetPlatformContext(static_cast<std::uintptr_t>(1U), c0_b1.data()), "GetCurrentTargetPlatformContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentTargetPlatformContext(static_cast<std::uintptr_t>(0), nullptr), "GetCurrentTargetPlatformContext[invalid_b2]");
    }
    // kernelbase!GetEffectivePackageStatusForUser
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetEffectivePackageStatusForUser(MakeBogusHandle(), L"Z:\\__winapi_probe_nonexistent__\\x", c0_b2.data()), "GetEffectivePackageStatusForUser[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        ExpectWin32Err(KB::InvokeGetEffectivePackageStatusForUser(MakeBogusHandle(), L"", c1_b2.data()), "GetEffectivePackageStatusForUser[invalid_b2]");
    }
    // kernelbase!GetExtensionApplicationUserModelId
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b4{};
        ExpectHrErr(KB::InvokeGetExtensionApplicationUserModelId(c0_b0.data(), L"", L"", static_cast<std::uint32_t>(0), c0_b4.data()), "GetExtensionApplicationUserModelId[invalid_b1]");
        ExpectHrErr(KB::InvokeGetExtensionApplicationUserModelId(nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetExtensionApplicationUserModelId[invalid_b2]");
    }
    // kernelbase!GetExtensionProperty
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        const std::array<std::uint16_t, 16U> c0_u16_4{ 0U };
        alignas(16) std::array<std::uint8_t, 256U> c0_b6{};
        ExpectHrErr(KB::InvokeGetExtensionProperty(c0_b0.data(), c0_b1.data(), L"", c0_b3.data(), c0_u16_4.data(), static_cast<std::uint32_t>(0), c0_b6.data()), "GetExtensionProperty[invalid_b1]");
        ExpectHrErr(KB::InvokeGetExtensionProperty(nullptr, nullptr, nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetExtensionProperty[invalid_b2]");
    }
    // kernelbase!GetExtensionProperty2
    {
        ExpectHrErr(KB::InvokeGetExtensionProperty2(nullptr, nullptr, L"123", nullptr, L"123", static_cast<std::int32_t>(0), nullptr, nullptr), "GetExtensionProperty2[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b6{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b7{};
        ExpectHrErr(KB::InvokeGetExtensionProperty2(c1_b0.data(), c1_b1.data(), L"", c1_b3.data(), L"", static_cast<std::int32_t>(0), c1_b6.data(), c1_b7.data()), "GetExtensionProperty2[invalid_b2]");
    }
    // kernelbase!GetIdForPackageDependencyContext
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeGetIdForPackageDependencyContext(c0_b0.data(), nullptr), "GetIdForPackageDependencyContext[invalid_b1]");
        ExpectHrErr(KB::InvokeGetIdForPackageDependencyContext(nullptr, nullptr), "GetIdForPackageDependencyContext[invalid_b2]");
    }
    // kernelbase!GetPackageApplicationContext
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetPackageApplicationContext(nullptr, c0_b1.data(), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPackageApplicationContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageApplicationContext(nullptr, nullptr, static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPackageApplicationContext[invalid_b2]");
    }
    // kernelbase!GetPackageApplicationIds
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackageApplicationIds(c0_b0.data(), c0_b1.data(), c0_b2.data(), c0_b3.data()), "GetPackageApplicationIds[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageApplicationIds(nullptr, nullptr, nullptr, nullptr), "GetPackageApplicationIds[invalid_b2]");
    }
    // kernelbase!GetPackageApplicationProperty
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackageApplicationProperty(nullptr, static_cast<std::uint32_t>(0), nullptr, c0_b3.data()), "GetPackageApplicationProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageApplicationProperty(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackageApplicationProperty[invalid_b2]");
    }
    // kernelbase!GetPackageApplicationPropertyString
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackageApplicationPropertyString(nullptr, static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackageApplicationPropertyString[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageApplicationPropertyString(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackageApplicationPropertyString[invalid_b2]");
    }
    // kernelbase!GetPackageApplicationResourcesContext
    {
        ExpectWin32Err(KB::InvokeGetPackageApplicationResourcesContext(static_cast<std::uintptr_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), nullptr), "GetPackageApplicationResourcesContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageApplicationResourcesContext(static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetPackageApplicationResourcesContext[invalid_b2]");
    }
    // kernelbase!GetPackageContext
    {
        ExpectWin32Err(KB::InvokeGetPackageContext(static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPackageContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageContext(static_cast<std::uintptr_t>(-42), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "GetPackageContext[invalid_b2]");
    }
    // kernelbase!GetPackageDependencyInformation
    {
        ExpectHrErr(KB::InvokeGetPackageDependencyInformation(L"123", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "GetPackageDependencyInformation[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b1{};
        alignas(16) std::array<wchar_t*, 64U> c1_b2{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        alignas(16) std::array<wchar_t*, 64U> c1_b6{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b7{};
        alignas(16) FILETIME c1_b8{};
        ExpectHrErr(KB::InvokeGetPackageDependencyInformation(L"", c1_b1.data(), c1_b2.data(), c1_b3.data(), nullptr, c1_b5.data(), c1_b6.data(), c1_b7.data(), &c1_b8), "GetPackageDependencyInformation[invalid_b2]");
    }
    // kernelbase!GetPackageGlobalizationContext
    {
        ExpectWin32Err(KB::InvokeGetPackageGlobalizationContext(static_cast<std::uintptr_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), nullptr), "GetPackageGlobalizationContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageGlobalizationContext(static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetPackageGlobalizationContext[invalid_b2]");
    }
    // kernelbase!GetPackageGlobalizationProperty
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::int32_t, 64U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackageGlobalizationProperty(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackageGlobalizationProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageGlobalizationProperty(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), nullptr, nullptr), "GetPackageGlobalizationProperty[invalid_b2]");
    }
    // kernelbase!GetPackageInfo
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetPackageInfo(nullptr, static_cast<std::uint32_t>(0), c0_b2.data(), nullptr, c0_b4.data()), "GetPackageInfo[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageInfo(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetPackageInfo[invalid_b2]");
    }
    // kernelbase!GetPackageInfo2
    {
        ExpectWin32Err(KB::InvokeGetPackageInfo2(nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), nullptr, nullptr, nullptr), "GetPackageInfo2[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 256U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        c1_b3[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b5{};
        c1_b5[0] = static_cast<std::uint32_t>(256U);
        ExpectWin32Err(KB::InvokeGetPackageInfo2(c1_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(65U), c1_b3.data(), c1_b4.data(), c1_b5.data()), "GetPackageInfo2[invalid_b2]");
    }
    // kernelbase!GetPackageInfo3
    {
        ExpectHrErr(KB::InvokeGetPackageInfo3(nullptr, static_cast<std::uint32_t>(0), static_cast<std::int32_t>(0), nullptr, nullptr, nullptr), "GetPackageInfo3[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 256U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        c1_b3[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b5{};
        c1_b5[0] = static_cast<std::uint32_t>(256U);
        ExpectHrErr(KB::InvokeGetPackageInfo3(c1_b0.data(), static_cast<std::uint32_t>(0), static_cast<std::int32_t>(65U), c1_b3.data(), c1_b4.data(), c1_b5.data()), "GetPackageInfo3[invalid_b2]");
    }
    // kernelbase!GetPackageNameAliasesByPackageFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectHrErr(KB::InvokeGetPackageNameAliasesByPackageFullName(L"", nullptr, c0_b2.data()), "GetPackageNameAliasesByPackageFullName[invalid_b1]");
        alignas(16) std::array<std::uint64_t, 64U> c1_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        ExpectBoolFalse(KB::InvokeGetPackageNameAliasesByPackageFullName(L"", c1_b1.data(), c1_b2.data()), "GetPackageNameAliasesByPackageFullName[invalid_b2]");
    }
    // kernelbase!GetPackageOSMaxVersionTested
    {
        ExpectWin32Err(KB::InvokeGetPackageOSMaxVersionTested(static_cast<std::uintptr_t>(1U), nullptr), "GetPackageOSMaxVersionTested[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageOSMaxVersionTested(static_cast<std::uintptr_t>(0), nullptr), "GetPackageOSMaxVersionTested[invalid_b2]");
    }
    // kernelbase!GetPackagePath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePath(c0_b0.data(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackagePath[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackagePath(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackagePath[invalid_b2]");
    }
    // kernelbase!GetPackagePathByFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackagePathByFullName(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data()), "GetPackagePathByFullName[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackagePathByFullName(nullptr, nullptr, nullptr), "GetPackagePathByFullName[invalid_b2]");
    }
    // kernelbase!GetPackagePathByFullName2
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePathByFullName2(nullptr, static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(c0_b1.data())), c0_b2.data(), c0_b3.data()), "GetPackagePathByFullName2[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePathByFullName2(L"", static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data()), "GetPackagePathByFullName2[invalid_b2]");
    }
    // kernelbase!GetPackagePathOnVolume
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePathOnVolume(static_cast<std::uint32_t>(0), c0_b1.data(), c0_b2.data(), c0_b3.data()), "GetPackagePathOnVolume[invalid_b1]");
        const std::array<std::uint16_t, 16U> c1_u16_1{ 0U };
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePathOnVolume(static_cast<std::uint32_t>(0), c1_u16_1.data(), c1_b2.data(), c1_b3.data()), "GetPackagePathOnVolume[invalid_b2]");
    }
    // kernelbase!GetPackageProperty
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<char, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackageProperty(nullptr, static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackageProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageProperty(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackageProperty[invalid_b2]");
    }
    // kernelbase!GetPackagePropertyString
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<char, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeGetPackagePropertyString(nullptr, static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackagePropertyString[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackagePropertyString(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackagePropertyString[invalid_b2]");
    }
    // kernelbase!GetPackageResourcesContext
    {
        ExpectWin32Err(KB::InvokeGetPackageResourcesContext(static_cast<std::uintptr_t>(1U), static_cast<std::uint32_t>(1U), static_cast<std::uintptr_t>(1U), nullptr), "GetPackageResourcesContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageResourcesContext(static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetPackageResourcesContext[invalid_b2]");
    }
    // kernelbase!GetPackageResourcesProperty
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetPackageResourcesProperty(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), c0_b2.data(), nullptr, c0_b4.data()), "GetPackageResourcesProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageResourcesProperty(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), nullptr, nullptr, nullptr), "GetPackageResourcesProperty[invalid_b2]");
    }
    // kernelbase!GetPackageStatus
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetPackageStatus(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data()), "GetPackageStatus[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetPackageStatus(L"", c1_b1.data()), "GetPackageStatus[invalid_b2]");
    }
    // kernelbase!GetPackageStatusForUser
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetPackageStatusForUser(MakeBogusHandle(), c0_b1.data(), static_cast<std::uintptr_t>(0)), "GetPackageStatusForUser[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageStatusForUser(MakeBogusHandle(), nullptr, static_cast<std::uintptr_t>(0)), "GetPackageStatusForUser[invalid_b2]");
    }
    // kernelbase!GetPackageTargetPlatformProperty
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackageTargetPlatformProperty(nullptr, static_cast<std::int32_t>(0), c0_b2.data(), nullptr), "GetPackageTargetPlatformProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageTargetPlatformProperty(nullptr, static_cast<std::int32_t>(0), nullptr, nullptr), "GetPackageTargetPlatformProperty[invalid_b2]");
    }
    // kernelbase!GetPackageVolumeSisPath
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackageVolumeSisPath(static_cast<std::uint32_t>(0), c0_b1.data(), c0_b2.data()), "GetPackageVolumeSisPath[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageVolumeSisPath(static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackageVolumeSisPath[invalid_b2]");
    }
    // kernelbase!GetPackagedDataForFile
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<void*, 64U> c0_b3{};
        ExpectNtErr(KB::InvokeGetPackagedDataForFile(c0_b0.data(), c0_b1.data(), static_cast<std::int32_t>(0), c0_b3.data()), "GetPackagedDataForFile[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b1.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<void*, 64U> c1_b3{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b3.data(), &sz, sizeof(sz)); }
        ExpectNtErr(KB::InvokeGetPackagedDataForFile(c1_b0.data(), c1_b1.data(), static_cast<std::int32_t>(0), c1_b3.data()), "GetPackagedDataForFile[invalid_b2]");
    }
    // kernelbase!GetPackagesByPackageFamily
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t*, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        alignas(16) std::array<wchar_t, 256U> c0_b4{};
        ExpectWin32Err(KB::InvokeGetPackagesByPackageFamily(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetPackagesByPackageFamily[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackagesByPackageFamily(nullptr, nullptr, nullptr, nullptr, nullptr), "GetPackagesByPackageFamily[invalid_b2]");
    }
    // kernelbase!GetPhysicallyInstalledSystemMemory
    {
        ExpectBoolFalse(KB::InvokeGetPhysicallyInstalledSystemMemory(nullptr), "GetPhysicallyInstalledSystemMemory[invalid_b1]");
    }
    // kernelbase!GetProcessesUsingPackageDependency
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectHrErr(KB::InvokeGetProcessesUsingPackageDependency(nullptr, nullptr, static_cast<std::int32_t>(0), c0_b3.data(), nullptr), "GetProcessesUsingPackageDependency[invalid_b1]");
        ExpectHrErr(KB::InvokeGetProcessesUsingPackageDependency(nullptr, nullptr, static_cast<std::int32_t>(0), nullptr, nullptr), "GetProcessesUsingPackageDependency[invalid_b2]");
    }
    // kernelbase!GetProtocolAumid
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b3{};
        ExpectHrErr(KB::InvokeGetProtocolAumid(c0_b0.data(), L"", static_cast<std::uint32_t>(0), c0_b3.data()), "GetProtocolAumid[invalid_b1]");
        ExpectHrErr(KB::InvokeGetProtocolAumid(nullptr, nullptr, static_cast<std::uint32_t>(0), nullptr), "GetProtocolAumid[invalid_b2]");
    }
    // kernelbase!GetProtocolProperty
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        ExpectHrErr(KB::InvokeGetProtocolProperty(c0_b0.data(), c0_b1.data(), nullptr, c0_b3.data(), static_cast<std::uint32_t>(0), c0_b5.data()), "GetProtocolProperty[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        const std::array<std::uint16_t, 16U> c1_u16_3{ 0U };
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        ExpectHrErr(KB::InvokeGetProtocolProperty(c1_b0.data(), c1_b1.data(), c1_b2.data(), c1_u16_3.data(), static_cast<std::uint32_t>(0), c1_b5.data()), "GetProtocolProperty[invalid_b2]");
    }
    // kernelbase!GetResolvedPackageFullNameForPackageDependency
    {
        alignas(16) std::array<wchar_t*, 64U> c0_b1{};
        ExpectBoolFalse(KB::InvokeGetResolvedPackageFullNameForPackageDependency(L"", c0_b1.data()), "GetResolvedPackageFullNameForPackageDependency[invalid_b1]");
        ExpectHrErr(KB::InvokeGetResolvedPackageFullNameForPackageDependency(nullptr, nullptr), "GetResolvedPackageFullNameForPackageDependency[invalid_b2]");
    }
    // kernelbase!GetResolvedPackageFullNameForPackageDependency2
    {
        alignas(16) std::array<wchar_t*, 64U> c0_b1{};
        ExpectHrErr(KB::InvokeGetResolvedPackageFullNameForPackageDependency2(L"", c0_b1.data()), "GetResolvedPackageFullNameForPackageDependency2[invalid_b1]");
        alignas(16) std::array<wchar_t*, 64U> c1_b1{};
        ExpectHrErr(KB::InvokeGetResolvedPackageFullNameForPackageDependency2(L"CBNT_Test_Alpha_123", c1_b1.data()), "GetResolvedPackageFullNameForPackageDependency2[invalid_b2]");
    }
    // kernelbase!GetStagedPackageOrigin
    {
        ExpectWin32Err(KB::InvokeGetStagedPackageOrigin(L"Z:\\__winapi_probe_nonexistent__\\x", nullptr), "GetStagedPackageOrigin[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeGetStagedPackageOrigin(L"", c1_b1.data()), "GetStagedPackageOrigin[invalid_b2]");
    }
    // kernelbase!GetStagedPackagePathByFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetStagedPackagePathByFullName(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data()), "GetStagedPackagePathByFullName[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        ExpectWin32Err(KB::InvokeGetStagedPackagePathByFullName(L"", c1_b1.data(), c1_b2.data()), "GetStagedPackagePathByFullName[invalid_b2]");
    }
    // kernelbase!GetStagedPackagePathByFullName2
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        std::wstring c0_ws_3(L"");
        ExpectWin32Err(KB::InvokeGetStagedPackagePathByFullName2(c0_b0.data(), static_cast<std::uint32_t>(std::bit_cast<std::uintptr_t>(c0_b1.data())), c0_b2.data(), c0_ws_3.data()), "GetStagedPackagePathByFullName2[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        ExpectWin32Err(KB::InvokeGetStagedPackagePathByFullName2(L"", static_cast<std::uint32_t>(0), c1_b2.data(), c1_b3.data()), "GetStagedPackagePathByFullName2[invalid_b2]");
    }
    // kernelbase!GetTargetPlatformContext
    {
        ExpectWin32Err(KB::InvokeGetTargetPlatformContext(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U), nullptr), "GetTargetPlatformContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetTargetPlatformContext(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetTargetPlatformContext[invalid_b2]");
    }
    // kernelbase!IsMrtResourceRedirectionEnabled
    {
        const std::array<std::uint16_t, 16U> c0_u16_0{ 0U };
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectHrErr(KB::InvokeIsMrtResourceRedirectionEnabled(c0_u16_0.data(), c0_b1.data()), "IsMrtResourceRedirectionEnabled[invalid_b1]");
        ExpectHrErr(KB::InvokeIsMrtResourceRedirectionEnabled(nullptr, nullptr), "IsMrtResourceRedirectionEnabled[invalid_b2]");
    }
    // kernelbase!IsOnDemandRegistrationSupportedForExtensionCategory
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<std::uint16_t>(32U);
        ExpectHrErr(KB::InvokeIsOnDemandRegistrationSupportedForExtensionCategory(c0_b0.data(), nullptr), "IsOnDemandRegistrationSupportedForExtensionCategory[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(KB::InvokeIsOnDemandRegistrationSupportedForExtensionCategory(c1_b0.data(), c1_b1.data()), "IsOnDemandRegistrationSupportedForExtensionCategory[invalid_b2]");
    }
    // kernelbase!LoadPackagedLibrary
    {
        ExpectPtrNull(KB::InvokeLoadPackagedLibrary(L"123", static_cast<std::uint32_t>(0)), "LoadPackagedLibrary[invalid_b1]");
        ExpectPtrNull(KB::InvokeLoadPackagedLibrary(L"", static_cast<std::uint32_t>(0)), "LoadPackagedLibrary[invalid_b2]");
    }
    // kernelbase!MsixIsSystemPackageByPackageFullName
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::int32_t, 64U> c0_b1{};
        ExpectHrErr(KB::InvokeMsixIsSystemPackageByPackageFullName(c0_b0.data(), c0_b1.data()), "MsixIsSystemPackageByPackageFullName[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        c1_b0[0] = static_cast<std::uint16_t>(32U);
        alignas(16) std::array<std::int32_t, 64U> c1_b1{};
        c1_b1[0] = static_cast<std::int32_t>(32U);
        ExpectHrErr(KB::InvokeMsixIsSystemPackageByPackageFullName(c1_b0.data(), c1_b1.data()), "MsixIsSystemPackageByPackageFullName[invalid_b2]");
    }
    // kernelbase!OpenPackageInfoByFullName
    {
        ExpectWin32Err(KB::InvokeOpenPackageInfoByFullName(L"123", static_cast<std::uint32_t>(0), nullptr), "OpenPackageInfoByFullName[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b2{};
        ExpectWin32Err(KB::InvokeOpenPackageInfoByFullName(L"", static_cast<std::uint32_t>(0), c1_b2.data()), "OpenPackageInfoByFullName[invalid_b2]");
    }
    // kernelbase!PackageFamilyNameFromProductId
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b1.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        ExpectBoolFalse(KB::InvokePackageFamilyNameFromProductId(c0_b0.data(), c0_b1.data(), c0_b2.data()), "PackageFamilyNameFromProductId[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b2{};
        ExpectWin32Err(KB::InvokePackageFamilyNameFromProductId(c1_b0.data(), c1_b1.data(), c1_b2.data()), "PackageFamilyNameFromProductId[invalid_b2]");
    }
    // kernelbase!PackageIsEffectiveSupportedUsersMultiple
    {
        ExpectHrErr(KB::InvokePackageIsEffectiveSupportedUsersMultiple(nullptr, nullptr), "PackageIsEffectiveSupportedUsersMultiple[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        ExpectBoolFalse(KB::InvokePackageIsEffectiveSupportedUsersMultiple(c1_b0.data(), c1_b1.data()), "PackageIsEffectiveSupportedUsersMultiple[invalid_b2]");
    }
    // kernelbase!PackagePublisherAddUserIfNecessary
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<void*, 64U> c0_b2{};
        ExpectHrErr(KB::InvokePackagePublisherAddUserIfNecessary(c0_b0.data(), c0_b1.data(), c0_b2.data()), "PackagePublisherAddUserIfNecessary[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b0.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b1.data(), &sz, sizeof(sz)); }
        alignas(16) std::array<void*, 64U> c1_b2{};
        { const std::uint32_t sz = 32U; std::memcpy(c1_b2.data(), &sz, sizeof(sz)); }
        ExpectHrErr(KB::InvokePackagePublisherAddUserIfNecessary(c1_b0.data(), c1_b1.data(), c1_b2.data()), "PackagePublisherAddUserIfNecessary[invalid_b2]");
    }
    // kernelbase!PackagePublisherIdFromPublisher
    {
        ExpectWin32Err(KB::InvokePackagePublisherIdFromPublisher(nullptr, nullptr, nullptr), "PackagePublisherIdFromPublisher[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        ExpectWin32Err(KB::InvokePackagePublisherIdFromPublisher(c1_b0.data(), c1_b1.data(), c1_b2.data()), "PackagePublisherIdFromPublisher[invalid_b2]");
    }
    // kernelbase!PathCchAddExtension
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokePathCchAddExtension(c0_b0.data(), static_cast<std::size_t>(0), L""), "PathCchAddExtension[invalid_b1]");
    }
    // kernelbase!PathCchFindExtension
    {
        alignas(16) std::array<const wchar_t*, 64U> c0_b2{};
        ExpectHrErr(KB::InvokePathCchFindExtension(L"", static_cast<std::size_t>(0), c0_b2.data()), "PathCchFindExtension[invalid_b1]");
    }
    // kernelbase!PathCchRemoveExtension
    {
        ExpectHrErr(KB::InvokePathCchRemoveExtension(nullptr, static_cast<std::size_t>(0)), "PathCchRemoveExtension[invalid_b1]");
    }
    // kernelbase!PathCchRenameExtension
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokePathCchRenameExtension(c0_b0.data(), static_cast<std::size_t>(0), L""), "PathCchRenameExtension[invalid_b1]");
    }
    // kernelbase!QuirkGetData
    {
        ExpectHrErr(KB::InvokeQuirkGetData(static_cast<std::int32_t>(1U), static_cast<std::uintptr_t>(0)), "QuirkGetData[invalid_b1]");
        ExpectHrErr(KB::InvokeQuirkGetData(static_cast<std::int32_t>(2U), static_cast<std::uintptr_t>(0)), "QuirkGetData[invalid_b2]");
    }
    // kernelbase!QuirkGetData2
    {
        ExpectHrErr(KB::InvokeQuirkGetData2(L"123", static_cast<std::uintptr_t>(0)), "QuirkGetData2[invalid_b1]");
        ExpectHrErr(KB::InvokeQuirkGetData2(L"", static_cast<std::uintptr_t>(0)), "QuirkGetData2[invalid_b2]");
    }
    // kernelbase!QuirkIsEnabledForPackage
    {
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage(nullptr, nullptr, static_cast<std::int32_t>(0), nullptr), "QuirkIsEnabledForPackage[invalid_b1]");
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage(nullptr, nullptr, static_cast<std::int32_t>(1U), nullptr), "QuirkIsEnabledForPackage[invalid_b2]");
    }
    // kernelbase!QuirkIsEnabledForPackage3
    {
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage3(nullptr, nullptr, nullptr, static_cast<std::int32_t>(0), nullptr), "QuirkIsEnabledForPackage3[invalid_b1]");
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage3(nullptr, nullptr, nullptr, static_cast<std::int32_t>(1U), nullptr), "QuirkIsEnabledForPackage3[invalid_b2]");
    }
    // kernelbase!QuirkIsEnabledForPackage4
    {
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage4(nullptr, nullptr, nullptr, static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0)), "QuirkIsEnabledForPackage4[invalid_b1]");
        ExpectHrErr(KB::InvokeQuirkIsEnabledForPackage4(nullptr, nullptr, nullptr, static_cast<std::uintptr_t>(1U), static_cast<std::uint32_t>(1U)), "QuirkIsEnabledForPackage4[invalid_b2]");
    }
    // kernelbase!RefreshPackageInfo
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeRefreshPackageInfo(c0_b0.data()), "RefreshPackageInfo[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        c1_b0[0] = static_cast<wchar_t>(32U);
        ExpectHrErr(KB::InvokeRefreshPackageInfo(c1_b0.data()), "RefreshPackageInfo[invalid_b2]");
    }
    // kernelbase!RemoveExtensionProgIds
    {
        ExpectHrErr(KB::InvokeRemoveExtensionProgIds(nullptr), "RemoveExtensionProgIds[invalid_b1]");
        std::array<std::uint16_t, 16U> c1_u16_0{ 0U };
        ExpectHrErr(KB::InvokeRemoveExtensionProgIds(c1_u16_0.data()), "RemoveExtensionProgIds[invalid_b2]");
    }
    // kernelbase!RemovePackageDependency
    {
        ExpectHrErr(KB::InvokeRemovePackageDependency(nullptr), "RemovePackageDependency[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectHrErr(KB::InvokeRemovePackageDependency(c1_b0.data()), "RemovePackageDependency[invalid_b2]");
    }
    // kernelbase!RemovePackageStatus
    {
        ExpectWin32Err(KB::InvokeRemovePackageStatus(nullptr), "RemovePackageStatus[invalid_b1]");
        std::wstring c1_sv_0(L"");
        ExpectWin32Err(KB::InvokeRemovePackageStatus(c1_sv_0.data()), "RemovePackageStatus[invalid_b2]");
    }
    // kernelbase!RemovePackageStatusForUser
    {
        ExpectWin32Err(KB::InvokeRemovePackageStatusForUser(static_cast<std::uintptr_t>(0), nullptr), "RemovePackageStatusForUser[invalid_b1]");
        ExpectWin32Err(KB::InvokeRemovePackageStatusForUser(static_cast<std::uintptr_t>(1U), nullptr), "RemovePackageStatusForUser[invalid_b2]");
    }
    // kernelbase!SetExtensionProperty
    {
        ExpectHrErr(KB::InvokeSetExtensionProperty(nullptr, nullptr, L"123", nullptr, nullptr, nullptr), "SetExtensionProperty[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        ExpectHrErr(KB::InvokeSetExtensionProperty(c1_b0.data(), c1_b1.data(), L"", c1_b3.data(), c1_b4.data(), c1_b5.data()), "SetExtensionProperty[invalid_b2]");
    }
    // kernelbase!SetProtocolProperty
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b3{};
        c0_b3[0] = static_cast<std::uint16_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        c0_b4[0] = static_cast<std::uint8_t>(256U);
        ExpectHrErr(KB::InvokeSetProtocolProperty(c0_b0.data(), c0_b1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data()), "SetProtocolProperty[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        ExpectHrErr(KB::InvokeSetProtocolProperty(c1_b0.data(), c1_b1.data(), c1_b2.data(), c1_b3.data(), c1_b4.data()), "SetProtocolProperty[invalid_b2]");
    }
    // kernelbase!UpdatePackageStatus
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectWin32Err(KB::InvokeUpdatePackageStatus(c0_b0.data(), c0_b1.data(), static_cast<std::int32_t>(1U)), "UpdatePackageStatus[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokeUpdatePackageStatus(c1_b0.data(), c1_b1.data(), static_cast<std::int32_t>(0)), "UpdatePackageStatus[invalid_b2]");
    }
    // kernelbase!UpdatePackageStatusForUser
    {
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        ExpectWin32Err(KB::InvokeUpdatePackageStatusForUser(static_cast<std::uintptr_t>(1U), c0_b1.data(), static_cast<std::uint32_t>(1U), c0_b3.data()), "UpdatePackageStatusForUser[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b3{};
        ExpectWin32Err(KB::InvokeUpdatePackageStatusForUser(static_cast<std::uintptr_t>(0), c1_b1.data(), static_cast<std::uint32_t>(0), c1_b3.data()), "UpdatePackageStatusForUser[invalid_b2]");
    }
}
