/// @file FuncRaii_Kernel32_SecurityActCtxPkgBasep.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernel32.dll` (Security, Boundary, ActCtx, AppPolicy, Package & Basep).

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

TEST(Func_RaiiKernel32_SecurityActCtxPkgBasep, LiveSecurityBoundaryActCtxAppPolicyBaseAndStatus)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. Live ACL/ACE, Tokens, BoundaryDescriptor (incl. IntegrityLabel!), PrivateNamespace
    {
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> worldSid{};
        DWORD worldLen = static_cast<DWORD>(worldSid.size());
        ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSid.data(), &worldLen), 0);

        SID_IDENTIFIER_AUTHORITY scopedAuth = { { 0, 0, 0, 0, 0, 17 } };
        void* scopedSid = nullptr;
        ASSERT_NE(::AllocateAndInitializeSid(&scopedAuth, 1U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &scopedSid), 0);
        AlignedAclBuf sacl{};
        ASSERT_NE(::InitializeAcl(&sacl.hdr, static_cast<DWORD>(sizeof(sacl)), ACL_REVISION), 0);
        ExpectBoolTrue(K32::InvokeAddScopedPolicyIDAce(&sacl.hdr, ACL_REVISION, 0U, 0U, scopedSid), "AddScopedPolicyIDAce[live]");
        ExpectBoolFalse(K32::InvokeAddScopedPolicyIDAce(nullptr, ACL_REVISION, 0U, 0U, scopedSid), "AddScopedPolicyIDAce[null]");
        ::FreeSid(scopedSid);

        CLAIM_SECURITY_ATTRIBUTE_V1 attr{};
        wchar_t attrName[] = L"CBNT_K32_ATTR";
        std::int64_t attrVal = 99LL;
        attr.Name = attrName;
        attr.ValueType = CLAIM_SECURITY_ATTRIBUTE_TYPE_INT64;
        attr.ValueCount = 1U;
        attr.Values.pInt64 = &attrVal;
        CLAIM_SECURITY_ATTRIBUTES_INFORMATION attrInfo{};
        attrInfo.Version = CLAIM_SECURITY_ATTRIBUTES_INFORMATION_VERSION_V1;
        attrInfo.AttributeCount = 1U;
        attrInfo.Attribute.pAttributeV1 = &attr;
        std::uint32_t raLen = 0U;
        AlignedAclBuf tinyAcl{};
        ASSERT_NE(::InitializeAcl(&tinyAcl.hdr, 8U, ACL_REVISION), 0);
        ExpectBoolFalse(K32::InvokeAddResourceAttributeAce(&tinyAcl.hdr, ACL_REVISION, 0U, 0U, worldSid.data(), &attrInfo, &raLen), "AddResourceAttributeAce[size_query]");
        AlignedAclBuf resAcl{};
        ASSERT_NE(::InitializeAcl(&resAcl.hdr, static_cast<DWORD>(sizeof(resAcl)), ACL_REVISION), 0);
        ExpectBoolTrue(K32::InvokeAddResourceAttributeAce(&resAcl.hdr, ACL_REVISION, 0U, 0U, worldSid.data(), &attrInfo, &raLen), "AddResourceAttributeAce[fill]");

        void* acAce = nullptr;
        std::uint32_t acIdx = 0U;
        ExpectBoolFalse(K32::InvokeGetAppContainerAce(&resAcl.hdr, 0U, &acAce, &acIdx), "GetAppContainerAce[absent]");
        ExpectBoolFalse(K32::InvokeGetAppContainerAce(nullptr, 0U, &acAce, &acIdx), "GetAppContainerAce[null]");

        HANDLE hTok = nullptr;
        ExpectBoolTrue(K32::InvokeOpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &hTok), "OpenProcessToken[live]");
        ScopedWinHandle procTok(hTok);
        ASSERT_TRUE(procTok.Valid());
        HANDLE hImp = nullptr;
        ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &hImp), 0);
        ScopedWinHandle impTok(hImp);
        ASSERT_NE(::ImpersonateLoggedOnUser(impTok.Get()), 0);
        HANDLE hThTok = nullptr;
        ExpectBoolTrue(K32::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY, TRUE, &hThTok), "OpenThreadToken[live]");
        ScopedWinHandle thTok(hThTok);
        ::RevertToSelf();

        // BoundaryDescriptor W & A + AddSIDToBoundaryDescriptor + AddIntegrityLabelToBoundaryDescriptor + PrivateNamespace W & A
        SID_IDENTIFIER_AUTHORITY ilAuth = SECURITY_MANDATORY_LABEL_AUTHORITY;
        void* lowIlSid = nullptr;
        ASSERT_NE(::AllocateAndInitializeSid(&ilAuth, 1U, SECURITY_MANDATORY_LOW_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &lowIlSid), 0);

        const std::wstring bdW = L"CbntK32BdW_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rBdW = K32::InvokeCreateBoundaryDescriptorW(bdW.c_str(), 0U);
        ExpectPtrNonNull(rBdW, "CreateBoundaryDescriptorW[live]");
        if (rBdW.has_value() && *rBdW != nullptr)
        {
            HANDLE bd = *rBdW;
            ExpectBoolTrue(K32::InvokeAddSIDToBoundaryDescriptor(&bd, worldSid.data()), "AddSIDToBoundaryDescriptor[live]");
            ExpectBoolTrue(K32::InvokeAddIntegrityLabelToBoundaryDescriptor(&bd, lowIlSid), "AddIntegrityLabelToBoundaryDescriptor[live]");
            ExpectBoolFalse(K32::InvokeAddIntegrityLabelToBoundaryDescriptor(&bd, nullptr), "AddIntegrityLabelToBoundaryDescriptor[null]");
            const std::wstring nsW = L"CbntK32NsW_" + std::to_wstring(NextFixtureSequence());
            const auto rNsW = K32::InvokeCreatePrivateNamespaceW(nullptr, bd, nsW.c_str());
            ExpectPtrNonNull(rNsW, "CreatePrivateNamespaceW[live]");
            if (rNsW.has_value() && *rNsW != nullptr)
            {
                const std::wstring nsWOpen = nsW + L"_op";
                const auto rOpW = K32::InvokeOpenPrivateNamespaceW(bd, nsWOpen.c_str());
                ExpectPtrNonNull(rOpW, "OpenPrivateNamespaceW[live]");
                if (rOpW.has_value() && *rOpW != nullptr) { ::ClosePrivateNamespace(*rOpW, 0U); }
                ::ClosePrivateNamespace(*rNsW, PRIVATE_NAMESPACE_FLAG_DESTROY);
            }
            ::DeleteBoundaryDescriptor(bd);
        }
        ::FreeSid(lowIlSid);

        const std::string bdA = "CbntK32BdA_" + std::to_string(::GetCurrentProcessId()) + "_" + std::to_string(NextFixtureSequence());
        const auto rBdA = K32::InvokeCreateBoundaryDescriptorA(bdA.c_str(), 0U);
        ExpectPtrNonNull(rBdA, "CreateBoundaryDescriptorA[live]");
        if (rBdA.has_value() && *rBdA != nullptr)
        {
            HANDLE bd = *rBdA;
            ASSERT_NE(::AddSIDToBoundaryDescriptor(&bd, worldSid.data()), 0);
            const std::string nsA = "CbntK32NsA_" + std::to_string(NextFixtureSequence());
            const auto rNsA = K32::InvokeCreatePrivateNamespaceA(nullptr, bd, nsA.c_str());
            ExpectPtrNonNull(rNsA, "CreatePrivateNamespaceA[live]");
            if (rNsA.has_value() && *rNsA != nullptr)
            {
                const std::string nsAOpen = nsA + "_op";
                const auto rOpA = K32::InvokeOpenPrivateNamespaceA(bd, nsAOpen.c_str());
                ExpectPtrNonNull(rOpA, "OpenPrivateNamespaceA[live]");
                if (rOpA.has_value() && *rOpA != nullptr) { ::ClosePrivateNamespace(*rOpA, 0U); }
                ::ClosePrivateNamespace(*rNsA, PRIVATE_NAMESPACE_FLAG_DESTROY);
            }
            ::DeleteBoundaryDescriptor(bd);
        }
    }

    // 2. ActCtx & ActCtx*Worker (fixes unowned ambiguous ZombifyActCtxWorker!)
    {
        ScopedTempDir acDir(L"cbnt_k32_ac");
        ASSERT_TRUE(acDir.Valid());
        ScopedTempFile acMf(acDir, L"app.manifest",
            "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
            "<assembly xmlns=\"urn:schemas-microsoft-com:asm.v1\" manifestVersion=\"1.0\">"
            "<assemblyIdentity type=\"win32\" name=\"CbntK32RaiiAc\" version=\"1.0.0.0\"/>"
            "</assembly>");
        ASSERT_TRUE(acMf.Valid());
        const std::string mfAnsi = WideToAnsiLocal(acMf.Path());

        ACTCTXA acA{};
        acA.cbSize = sizeof(acA);
        acA.lpSource = mfAnsi.c_str();
        const auto rAcA = K32::InvokeCreateActCtxA(&acA);
        ExpectPtrNonNull(rAcA, "CreateActCtxA[live]");
        if (rAcA.has_value() && *rAcA != INVALID_HANDLE_VALUE)
        {
            HANDLE hAc = *rAcA;
            ExpectVoidOk(K32::InvokeAddRefActCtx(hAc), "AddRefActCtx[live]");
            ExpectVoidOk(K32::InvokeAddRefActCtxWorker(std::bit_cast<std::uint32_t*>(hAc)), "AddRefActCtxWorker[live]");
            ExpectVoidOk(K32::InvokeAddRefActCtxWorker(std::bit_cast<std::uint32_t*>(hAc)), "AddRefActCtxWorker[repeat]");

            HANDLE curAc = nullptr;
            ExpectBoolTrue(K32::InvokeGetCurrentActCtx(&curAc), "GetCurrentActCtx[live]");
            if (curAc != nullptr) { ::ReleaseActCtx(curAc); curAc = nullptr; }
            ExpectBoolTrue(K32::InvokeGetCurrentActCtxWorker(&curAc), "GetCurrentActCtxWorker[live]");
            if (curAc != nullptr) { ::ReleaseActCtx(curAc); curAc = nullptr; }
            ExpectBoolFalse(K32::InvokeGetCurrentActCtxWorker(nullptr), "GetCurrentActCtxWorker[null]");

            ACTIVATION_CONTEXT_BASIC_INFORMATION acbi{};
            std::size_t wr = 0U;
            ExpectBoolTrue(K32::InvokeQueryActCtxW(0U, hAc, nullptr, ActivationContextBasicInformation, &acbi, sizeof(acbi), &wr), "QueryActCtxW[live]");
            ExpectBoolTrue(K32::InvokeQueryActCtxWWorker(0U, hAc, nullptr, ActivationContextBasicInformation, &acbi, sizeof(acbi), &wr), "QueryActCtxWWorker[live]");
            ExpectBoolFalse(K32::InvokeQueryActCtxWWorker(0U, nullptr, nullptr, 0U, nullptr, 0U, nullptr), "QueryActCtxWWorker[null]");

            std::array<wchar_t, 64U> setBuf{};
            ExpectBoolFalse(K32::InvokeQueryActCtxSettingsW(0U, hAc, nullptr, L"cbntNoSuch", setBuf.data(), setBuf.size(), &wr), "QueryActCtxSettingsW[missing]");
            ExpectBoolFalse(K32::InvokeQueryActCtxSettingsW(0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "QueryActCtxSettingsW[null]");
            ExpectBoolFalse(K32::InvokeQueryActCtxSettingsWWorker(0U, hAc, nullptr, L"cbntNoSuch", setBuf.data(), setBuf.size(), &wr), "QueryActCtxSettingsWWorker[missing]");
            ExpectBoolFalse(K32::InvokeQueryActCtxSettingsWWorker(0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr), "QueryActCtxSettingsWWorker[null]");

            // ZombifyActCtxWorker (unowned ambiguous fix: positive on live ActCtx + negative on bogus!)
            ExpectBoolTrue(K32::InvokeZombifyActCtxWorker(hAc), "ZombifyActCtxWorker[live]");
            ExpectBoolFalse(K32::InvokeZombifyActCtxWorker(INVALID_HANDLE_VALUE), "ZombifyActCtxWorker[invalid_handle]");

            // Release initial ref + 3 AddRefs
            ::ReleaseActCtx(hAc);
            ::ReleaseActCtx(hAc);
            ::ReleaseActCtx(hAc);
            ::ReleaseActCtx(hAc);
        }
    }

    // 3. AppPolicyGet*, Base*, SystemRegistryQuota, OOBEComplete, GetBinaryType, GetComPlusPackageInstallStatus
    {
        ScopedProcessToken appPolTok(TOKEN_QUERY);
        ASSERT_TRUE(appPolTok.Valid());
        HANDLE effTok = appPolTok.Get();
        std::int32_t pol = 0;
        ExpectWin32Ok(K32::InvokeAppPolicyGetClrCompat(effTok, &pol), "AppPolicyGetClrCompat[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetCreateFileAccess(effTok, &pol), "AppPolicyGetCreateFileAccess[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetLifecycleManagement(effTok, &pol), "AppPolicyGetLifecycleManagement[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetMediaFoundationCodecLoading(effTok, &pol), "AppPolicyGetMediaFoundationCodecLoading[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetProcessTerminationMethod(effTok, &pol), "AppPolicyGetProcessTerminationMethod[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetShowDeveloperDiagnostic(effTok, &pol), "AppPolicyGetShowDeveloperDiagnostic[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetThreadInitializationType(effTok, &pol), "AppPolicyGetThreadInitializationType[live]");
        ExpectWin32Ok(K32::InvokeAppPolicyGetWindowingModel(effTok, &pol), "AppPolicyGetWindowingModel[live]");

        std::uint64_t toVal = 0ULL;
        ExpectValEq(K32::InvokeBaseFormatTimeOut(&toVal, 1000U), &toVal, "BaseFormatTimeOut[1000ms]");
        ExpectPtrNull(K32::InvokeBaseFormatTimeOut(&toVal, 0xFFFFFFFFU), "BaseFormatTimeOut[infinite]");

        ExpectValEq(K32::InvokeBaseSetLastNTError(0), 0U, "BaseSetLastNTError[ok]");
        ExpectValEq(K32::InvokeBaseSetLastNTError(static_cast<std::int32_t>(0xC000000DU)), static_cast<std::uint32_t>(ERROR_INVALID_PARAMETER), "BaseSetLastNTError[invalid_param]");

        std::uint64_t namedDir = 0ULL;
        ExpectNtOk(K32::InvokeBaseGetNamedObjectDirectory(&namedDir), "BaseGetNamedObjectDirectory[live]");
        ExpectNtErr(K32::InvokeBaseGetNamedObjectDirectory(nullptr), "BaseGetNamedObjectDirectory[null]");

        std::uint32_t regAllowed = 0U, regUsed = 0U;
        ExpectBoolTrue(K32::InvokeGetSystemRegistryQuota(&regAllowed, &regUsed), "GetSystemRegistryQuota[live]");
        EXPECT_GT(regAllowed, 0U);
        ExpectBoolTrue(K32::InvokeGetSystemRegistryQuota(nullptr, nullptr), "GetSystemRegistryQuota[opt_null]");

        std::int32_t oobe = 0;
        ExpectBoolTrue(K32::InvokeOOBEComplete(&oobe), "OOBEComplete[live]");
        ExpectBoolFalse(K32::InvokeOOBEComplete(nullptr), "OOBEComplete[null]");

        std::uint32_t binType = 0U;
        ExpectBoolTrue(K32::InvokeGetBinaryType("C:\\Windows\\System32\\notepad.exe", &binType), "GetBinaryType[notepad]");
        ExpectBoolFalse(K32::InvokeGetBinaryType("", &binType), "GetBinaryType[empty]");

        ExpectValIn(K32::InvokeGetComPlusPackageInstallStatus(), { 0ULL, 1ULL }, "GetComPlusPackageInstallStatus[live]");
    }
}


TEST(Func_RaiiKernel32_SecurityActCtxPkgBasep, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    ScopedTempDir tmpDir(L"cbnt_txpkgbasep");
    ASSERT_TRUE(tmpDir.Valid());
    ScopedTempFile tmpFile(tmpDir, L"boundary.bin", "cbnt_boundary");
    ASSERT_TRUE(tmpFile.Valid());
    ScopedWinHandle liveFile = tmpFile.OpenReadWrite();
    ASSERT_TRUE(liveFile.Valid());
    // kernel32!AppXGetOSMaxVersionTested
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        c0_b0[0] = static_cast<std::uint16_t>(256U);
        alignas(16) std::array<std::uint64_t, 64U> c0_b1{};
        ExpectHrErr(K32::InvokeAppXGetOSMaxVersionTested(c0_b0.data(), c0_b1.data()), "AppXGetOSMaxVersionTested[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b1{};
        ExpectHrErr(K32::InvokeAppXGetOSMaxVersionTested(c1_b0.data(), c1_b1.data()), "AppXGetOSMaxVersionTested[invalid_b2]");
    }
    // kernel32!BaseCheckAppcompatCacheEx
    {
        ExpectBoolFalse(K32::InvokeBaseCheckAppcompatCacheEx(L"123", liveFile.Get(), L"123", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "BaseCheckAppcompatCacheEx[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b5{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b6{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b7{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b8{};
        ExpectBoolFalse(K32::InvokeBaseCheckAppcompatCacheEx(L"", MakeBogusHandle(), L"", c1_b3.data(), c1_b4.data(), c1_b5.data(), c1_b6.data(), c1_b7.data(), c1_b8.data()), "BaseCheckAppcompatCacheEx[invalid_b2]");
    }
    // kernel32!BaseIsDosApplication
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolFalse(K32::InvokeBaseIsDosApplication(c0_b0.data(), static_cast<std::int32_t>(1U)), "BaseIsDosApplication[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectBoolFalse(K32::InvokeBaseIsDosApplication(c1_b0.data(), static_cast<std::int32_t>(-1)), "BaseIsDosApplication[invalid_b2]");
    }
    // kernel32!BaseUpdateAppcompatCache
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeBaseUpdateAppcompatCache(c0_b0.data(), c0_b1.data(), static_cast<std::int32_t>(1U)), "BaseUpdateAppcompatCache[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(K32::InvokeBaseUpdateAppcompatCache(c1_b0.data(), c1_b1.data(), static_cast<std::int32_t>(0)), "BaseUpdateAppcompatCache[invalid_b2]");
    }
    // kernel32!BaseUpdateAppcompatCacheWorker
    {
        alignas(16) std::array<wchar_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        ExpectBoolFalse(K32::InvokeBaseUpdateAppcompatCacheWorker(c0_b0.data(), c0_b1.data(), static_cast<std::int32_t>(1U)), "BaseUpdateAppcompatCacheWorker[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectBoolFalse(K32::InvokeBaseUpdateAppcompatCacheWorker(c1_b0.data(), c1_b1.data(), static_cast<std::int32_t>(0)), "BaseUpdateAppcompatCacheWorker[invalid_b2]");
    }
    // kernel32!Basep8BitStringToDynamicUnicodeString
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolTrue(K32::InvokeBasep8BitStringToDynamicUnicodeString(c0_b0.data(), "CBNT_Test_Alpha_123"), "Basep8BitStringToDynamicUnicodeString[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectBoolTrue(K32::InvokeBasep8BitStringToDynamicUnicodeString(c1_b0.data(), "123"), "Basep8BitStringToDynamicUnicodeString[b2]");
    }
    // kernel32!BasepAnsiStringToDynamicUnicodeString
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectBoolTrue(K32::InvokeBasepAnsiStringToDynamicUnicodeString(c0_b0.data(), "CBNT_Test_Alpha_123"), "BasepAnsiStringToDynamicUnicodeString[b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectBoolTrue(K32::InvokeBasepAnsiStringToDynamicUnicodeString(c1_b0.data(), "123"), "BasepAnsiStringToDynamicUnicodeString[b2]");
    }
    // kernel32!BasepAppXExtension
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        ExpectNtErr(K32::InvokeBasepAppXExtension(MakeBogusHandle(), c0_b1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data(), c0_b5.data()), "BasepAppXExtension[invalid_b1]");
        ExpectHrErr(K32::InvokeBasepAppXExtension(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "BasepAppXExtension[invalid_b2]");
    }
    // kernel32!BasepCheckPplSupport
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeBasepCheckPplSupport(static_cast<std::uintptr_t>(0), c0_b1.data()), "BasepCheckPplSupport[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        c1_b1[0] = static_cast<std::uint32_t>(32U);
        ExpectBoolFalse(K32::InvokeBasepCheckPplSupport(static_cast<std::uintptr_t>(0), c1_b1.data()), "BasepCheckPplSupport[invalid_b2]");
    }
    // kernel32!BasepCheckWebBladeHashes
    {
        ExpectBoolFalse(K32::InvokeBasepCheckWebBladeHashes(nullptr), "BasepCheckWebBladeHashes[invalid_b1]");
        ExpectBoolFalse(K32::InvokeBasepCheckWebBladeHashes(MakeBogusHandle()), "BasepCheckWebBladeHashes[invalid_b2]");
    }
    // kernel32!BasepCheckWinSaferRestrictions
    {
        ExpectNtErr(K32::InvokeBasepCheckWinSaferRestrictions(nullptr, nullptr, static_cast<std::uintptr_t>(0), nullptr), "BasepCheckWinSaferRestrictions[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b1{};
        alignas(16) std::array<void*, 64U> c1_b3{};
        ExpectNtErr(K32::InvokeBasepCheckWinSaferRestrictions(MakeBogusHandle(), c1_b1.data(), static_cast<std::uintptr_t>(0), c1_b3.data()), "BasepCheckWinSaferRestrictions[invalid_b2]");
    }
    // kernel32!BasepCopyEncryption
    {
        ExpectBoolFalse(K32::InvokeBasepCopyEncryption(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), nullptr), "BasepCopyEncryption[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        c1_b2[0] = static_cast<std::uint32_t>(32U);
        ExpectBoolFalse(K32::InvokeBasepCopyEncryption(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), c1_b2.data()), "BasepCopyEncryption[invalid_b2]");
    }
    // kernel32!BasepGetExeArchType
    {
        alignas(16) std::array<std::int16_t, 256U> c0_b0{};
        ExpectNtErr(K32::InvokeBasepGetExeArchType(c0_b0.data(), MakeBogusHandle(), L"CBNT_Test_Alpha_123"), "BasepGetExeArchType[invalid_b1]");
        alignas(16) std::array<std::int16_t, 256U> c1_b0{};
        ExpectNtErr(K32::InvokeBasepGetExeArchType(c1_b0.data(), MakeBogusHandle(), L"123"), "BasepGetExeArchType[invalid_b2]");
    }
    // kernel32!BasepGetPackageActivationTokenForFilePath
    {
        ExpectWin32Err(K32::InvokeBasepGetPackageActivationTokenForFilePath(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), "BasepGetPackageActivationTokenForFilePath[invalid_b1]");
        ExpectWin32Err(K32::InvokeBasepGetPackageActivationTokenForFilePath(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "BasepGetPackageActivationTokenForFilePath[invalid_b2]");
    }
    // kernel32!BasepGetPackageActivationTokenForSxS
    {
        ExpectWin32Err(K32::InvokeBasepGetPackageActivationTokenForSxS(static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1), static_cast<std::uintptr_t>(-1)), "BasepGetPackageActivationTokenForSxS[invalid_b1]");
        ExpectWin32Err(K32::InvokeBasepGetPackageActivationTokenForSxS(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0)), "BasepGetPackageActivationTokenForSxS[invalid_b2]");
    }
    // kernel32!BasepIsProcessAllowed
    {
        ExpectBoolFalse(K32::InvokeBasepIsProcessAllowed(static_cast<std::uintptr_t>(-1)), "BasepIsProcessAllowed[invalid_b1]");
        ExpectBoolFalse(K32::InvokeBasepIsProcessAllowed(static_cast<std::uintptr_t>(0)), "BasepIsProcessAllowed[invalid_b2]");
    }
    // kernel32!BasepQueryModuleChpeSettings
    {
        ExpectWin32Err(K32::InvokeBasepQueryModuleChpeSettings(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), nullptr, static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), nullptr, nullptr, nullptr, nullptr, nullptr), "BasepQueryModuleChpeSettings[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b6{};
        alignas(16) std::array<std::int32_t, 64U> c1_b7{};
        alignas(16) std::array<void*, 64U> c1_b8{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b9{};
        alignas(16) std::array<std::int64_t, 64U> c1_b10{};
        ExpectWin32Err(K32::InvokeBasepQueryModuleChpeSettings(static_cast<std::uintptr_t>(0), static_cast<std::int32_t>(0), L"123", static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), c1_b6.data(), c1_b7.data(), c1_b8.data(), c1_b9.data(), c1_b10.data()), "BasepQueryModuleChpeSettings[invalid_b2]");
    }
    // kernel32!BasepReportFault
    {
        ExpectWin32Err(K32::InvokeBasepReportFault(nullptr, static_cast<std::uint32_t>(0)), "BasepReportFault[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectWin32Err(K32::InvokeBasepReportFault(c1_b0.data(), static_cast<std::uint32_t>(0)), "BasepReportFault[invalid_b2]");
    }
    // kernel32!ClosePackageInfo
    {
        ExpectWin32Err(K32::InvokeClosePackageInfo(nullptr), "ClosePackageInfo[invalid_b1]");
    }
    // kernel32!CloseState
    {
        ExpectBoolFalse(K32::InvokeCloseState(nullptr), "CloseState[invalid_b1]");
    }
    // kernel32!DuplicatePackageVirtualizationContext
    {
        alignas(16) std::array<HANDLE, 64U> c0_b1{};
        ExpectHrErr(K32::InvokeDuplicatePackageVirtualizationContext(std::bit_cast<HANDLE>(static_cast<std::uintptr_t>(1U)), c0_b1.data()), "DuplicatePackageVirtualizationContext[invalid_b1]");
    }
    // kernel32!FindActCtxSectionGuidWorker
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeFindActCtxSectionGuidWorker(static_cast<std::int32_t>(0), c0_b1.data(), static_cast<std::uint32_t>(0), c0_b3.data(), c0_b4.data()), "FindActCtxSectionGuidWorker[invalid_b1]");
        GUID c1_g1{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        GUID c1_g3{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        ExpectBoolFalse(K32::InvokeFindActCtxSectionGuidWorker(static_cast<std::int32_t>(0), &c1_g1, static_cast<std::uint32_t>(65U), &c1_g3, c1_b4.data()), "FindActCtxSectionGuidWorker[invalid_b2]");
    }
    // kernel32!FindActCtxSectionStringWWorker
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(K32::InvokeFindActCtxSectionStringWWorker(static_cast<std::int32_t>(0), c0_b1.data(), static_cast<std::uint32_t>(0), L"", c0_b4.data()), "FindActCtxSectionStringWWorker[invalid_b1]");
        GUID c1_g1{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        alignas(16) std::array<std::uint32_t, 64U> c1_b4{};
        ExpectBoolFalse(K32::InvokeFindActCtxSectionStringWWorker(static_cast<std::int32_t>(0), &c1_g1, static_cast<std::uint32_t>(65U), L"CBNT_Test_Alpha_123", c1_b4.data()), "FindActCtxSectionStringWWorker[invalid_b2]");
    }
    // kernel32!FindPackagesByPackageFamily
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<wchar_t*, 64U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        alignas(16) std::array<wchar_t, 256U> c0_b5{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b6{};
        ExpectWin32Err(K32::InvokeFindPackagesByPackageFamily(L"", static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data(), c0_b4.data(), c0_b5.data(), c0_b6.data()), "FindPackagesByPackageFamily[invalid_b1]");
        ExpectWin32Err(K32::InvokeFindPackagesByPackageFamily(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr, nullptr, nullptr), "FindPackagesByPackageFamily[invalid_b2]");
    }
    // kernel32!GetCommState
    {
        alignas(16) AlignedDcbBuf c0_b1{};
        { const std::uint32_t sz = 64U; std::memcpy(&c0_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(K32::InvokeGetCommState(MakeBogusHandle(), &c0_b1.hdr), "GetCommState[invalid_b1]");
        alignas(16) AlignedDcbBuf c1_b1{};
        { const std::uint32_t sz = 32U; std::memcpy(&c1_b1.hdr, &sz, sizeof(sz)); }
        ExpectBoolFalse(K32::InvokeGetCommState(MakeBogusHandle(), &c1_b1.hdr), "GetCommState[invalid_b2]");
    }
    // kernel32!GetCurrentPackageFamilyName
    {
        ExpectWin32Err(K32::InvokeGetCurrentPackageFamilyName(nullptr, nullptr), "GetCurrentPackageFamilyName[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(K32::InvokeGetCurrentPackageFamilyName(c1_b0.data(), c1_b1.data()), "GetCurrentPackageFamilyName[invalid_b2]");
    }
    // kernel32!GetCurrentPackageFullName
    {
        ExpectWin32Err(K32::InvokeGetCurrentPackageFullName(nullptr, nullptr), "GetCurrentPackageFullName[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        ExpectWin32Err(K32::InvokeGetCurrentPackageFullName(c1_b0.data(), c1_b1.data()), "GetCurrentPackageFullName[invalid_b2]");
    }
    // kernel32!GetCurrentPackageId
    {
        ExpectWin32Err(K32::InvokeGetCurrentPackageId(nullptr, nullptr), "GetCurrentPackageId[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b0{};
        c1_b0[0] = static_cast<std::uint32_t>(256U);
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        ExpectWin32Err(K32::InvokeGetCurrentPackageId(c1_b0.data(), c1_b1.data()), "GetCurrentPackageId[invalid_b2]");
    }
    // kernel32!GetCurrentPackageInfo
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(K32::InvokeGetCurrentPackageInfo(static_cast<std::uint32_t>(0), c0_b1.data(), c0_b2.data(), c0_b3.data()), "GetCurrentPackageInfo[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetCurrentPackageInfo(static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetCurrentPackageInfo[invalid_b2]");
    }
    // kernel32!GetCurrentPackagePath
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetCurrentPackagePath(c0_b0.data(), c0_b1.data()), "GetCurrentPackagePath[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetCurrentPackagePath(nullptr, nullptr), "GetCurrentPackagePath[invalid_b2]");
    }
    // kernel32!GetDevicePowerState
    {
        alignas(16) std::array<std::int32_t, 64U> c0_b1{};
        ExpectBoolFalse(K32::InvokeGetDevicePowerState(MakeBogusHandle(), c0_b1.data()), "GetDevicePowerState[invalid_b1]");
        alignas(16) std::array<std::int32_t, 64U> c1_b1{};
        ExpectBoolFalse(K32::InvokeGetDevicePowerState(MakeBogusHandle(), c1_b1.data()), "GetDevicePowerState[invalid_b2]");
    }
    // kernel32!GetPackageApplicationIds
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        ExpectWin32Err(K32::InvokeGetPackageApplicationIds(c0_b0.data(), c0_b1.data(), c0_b2.data(), c0_b3.data()), "GetPackageApplicationIds[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetPackageApplicationIds(nullptr, nullptr, nullptr, nullptr), "GetPackageApplicationIds[invalid_b2]");
    }
    // kernel32!GetPackageFamilyName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetPackageFamilyName(MakeBogusHandle(), c0_b1.data(), nullptr), "GetPackageFamilyName[invalid_b1]");
    }
    // kernel32!GetPackageFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetPackageFullName(MakeBogusHandle(), c0_b1.data(), nullptr), "GetPackageFullName[invalid_b1]");
    }
    // kernel32!GetPackageId
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        ExpectWin32Err(K32::InvokeGetPackageId(MakeBogusHandle(), c0_b1.data(), nullptr), "GetPackageId[invalid_b1]");
    }
    // kernel32!GetPackageInfo
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectWin32Err(K32::InvokeGetPackageInfo(nullptr, static_cast<std::uint32_t>(0), c0_b2.data(), nullptr, c0_b4.data()), "GetPackageInfo[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetPackageInfo(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr, nullptr), "GetPackageInfo[invalid_b2]");
    }
    // kernel32!GetPackagePath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        ExpectWin32Err(K32::InvokeGetPackagePath(c0_b0.data(), static_cast<std::uint32_t>(0), c0_b2.data(), c0_b3.data()), "GetPackagePath[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetPackagePath(nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetPackagePath[invalid_b2]");
    }
    // kernel32!GetPackagePathByFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(K32::InvokeGetPackagePathByFullName(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data()), "GetPackagePathByFullName[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetPackagePathByFullName(nullptr, nullptr, nullptr), "GetPackagePathByFullName[invalid_b2]");
    }
    // kernel32!GetPackagesByPackageFamily
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t*, 64U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        alignas(16) std::array<wchar_t, 256U> c0_b4{};
        ExpectWin32Err(K32::InvokeGetPackagesByPackageFamily(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data()), "GetPackagesByPackageFamily[invalid_b1]");
        alignas(16) std::array<std::uint32_t, 64U> c1_b1{};
        alignas(16) std::array<wchar_t*, 64U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        alignas(16) std::array<wchar_t, 256U> c1_b4{};
        ExpectWin32Err(K32::InvokeGetPackagesByPackageFamily(L"", c1_b1.data(), c1_b2.data(), c1_b3.data(), c1_b4.data()), "GetPackagesByPackageFamily[invalid_b2]");
    }
    // kernel32!GetStagedPackagePathByFullName
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(K32::InvokeGetStagedPackagePathByFullName(L"Z:\\__winapi_probe_nonexistent__\\x", c0_b1.data(), c0_b2.data()), "GetStagedPackagePathByFullName[invalid_b1]");
        ExpectWin32Err(K32::InvokeGetStagedPackagePathByFullName(nullptr, nullptr, nullptr), "GetStagedPackagePathByFullName[invalid_b2]");
    }
    // kernel32!GetStateFolder
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b3{};
        c0_b3[0] = static_cast<std::uint32_t>(256U);
        ExpectBoolFalse(K32::InvokeGetStateFolder(c0_b0.data(), static_cast<std::int32_t>(0), c0_b2.data(), c0_b3.data()), "GetStateFolder[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b3{};
        ExpectBoolFalse(K32::InvokeGetStateFolder(c1_b0.data(), static_cast<std::int32_t>(0), c1_b2.data(), c1_b3.data()), "GetStateFolder[invalid_b2]");
    }
    // kernel32!InstallELAMCertificateInfo
    {
        ExpectBoolFalse(K32::InvokeInstallELAMCertificateInfo(nullptr), "InstallELAMCertificateInfo[invalid_b1]");
    }
    // kernel32!LoadPackagedLibrary
    {
        ExpectPtrNull(K32::InvokeLoadPackagedLibrary(L"123", static_cast<std::uint32_t>(0)), "LoadPackagedLibrary[invalid_b1]");
        ExpectPtrNull(K32::InvokeLoadPackagedLibrary(L"", static_cast<std::uint32_t>(0)), "LoadPackagedLibrary[invalid_b2]");
    }
    // kernel32!OpenPackageInfoByFullName
    {
        ExpectWin32Err(K32::InvokeOpenPackageInfoByFullName(L"123", static_cast<std::uint32_t>(0), nullptr), "OpenPackageInfoByFullName[invalid_b1]");
        alignas(16) std::array<void*, 64U> c1_b2{};
        ExpectWin32Err(K32::InvokeOpenPackageInfoByFullName(L"", static_cast<std::uint32_t>(0), c1_b2.data()), "OpenPackageInfoByFullName[invalid_b2]");
    }
    // kernel32!OpenState
    {
        ExpectPtrNull(K32::InvokeOpenState(), "OpenState[invalid_b1]");
    }
    // kernel32!OpenStateExplicit
    {
        ExpectBoolFalse(K32::InvokeOpenStateExplicit(static_cast<std::uintptr_t>(0), nullptr), "OpenStateExplicit[invalid_b1]");
    }
    // kernel32!QueryProtectedPolicy
    {
        const GUID c0_g0{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        ExpectBoolFalse(K32::InvokeQueryProtectedPolicy(&c0_g0, nullptr), "QueryProtectedPolicy[invalid_b1]");
        ExpectBoolFalse(K32::InvokeQueryProtectedPolicy(nullptr, nullptr), "QueryProtectedPolicy[invalid_b2]");
    }
    // kernel32!QuirkGetData2Worker
    {
        ExpectHrErr(K32::InvokeQuirkGetData2Worker(L"123", static_cast<std::uintptr_t>(0)), "QuirkGetData2Worker[invalid_b1]");
        ExpectHrErr(K32::InvokeQuirkGetData2Worker(L"", static_cast<std::uintptr_t>(0)), "QuirkGetData2Worker[invalid_b2]");
    }
    // kernel32!QuirkGetDataWorker
    {
        ExpectHrErr(K32::InvokeQuirkGetDataWorker(static_cast<std::int32_t>(1U), static_cast<std::uintptr_t>(0)), "QuirkGetDataWorker[invalid_b1]");
        ExpectHrErr(K32::InvokeQuirkGetDataWorker(static_cast<std::int32_t>(2U), static_cast<std::uintptr_t>(0)), "QuirkGetDataWorker[invalid_b2]");
    }
    // kernel32!QuirkIsEnabled2Worker
    {
        ExpectBoolTrue(K32::InvokeQuirkIsEnabled2Worker(static_cast<std::uint32_t>(0), nullptr, nullptr), "QuirkIsEnabled2Worker[b1]");
    }
    // kernel32!QuirkIsEnabled3Worker
    {
        ExpectBoolFalse(K32::InvokeQuirkIsEnabled3Worker(nullptr, static_cast<std::int32_t>(0)), "QuirkIsEnabled3Worker[invalid_b1]");
        ExpectBoolFalse(K32::InvokeQuirkIsEnabled3Worker(nullptr, static_cast<std::int32_t>(1U)), "QuirkIsEnabled3Worker[invalid_b2]");
    }
    // kernel32!QuirkIsEnabledForPackage2Worker
    {
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackage2Worker(nullptr, nullptr, static_cast<std::int32_t>(-1), static_cast<std::uint64_t>(-1), nullptr), "QuirkIsEnabledForPackage2Worker[invalid_b1]");
    }
    // kernel32!QuirkIsEnabledForPackage3Worker
    {
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackage3Worker(nullptr, nullptr, nullptr, static_cast<std::int32_t>(0), nullptr), "QuirkIsEnabledForPackage3Worker[invalid_b1]");
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackage3Worker(nullptr, nullptr, nullptr, static_cast<std::int32_t>(1U), nullptr), "QuirkIsEnabledForPackage3Worker[invalid_b2]");
    }
    // kernel32!QuirkIsEnabledForPackage4Worker
    {
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackage4Worker(nullptr, nullptr, nullptr, static_cast<std::uintptr_t>(0), static_cast<std::uint32_t>(0)), "QuirkIsEnabledForPackage4Worker[invalid_b1]");
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackage4Worker(nullptr, nullptr, nullptr, static_cast<std::uintptr_t>(1U), static_cast<std::uint32_t>(1U)), "QuirkIsEnabledForPackage4Worker[invalid_b2]");
    }
    // kernel32!QuirkIsEnabledForPackageWorker
    {
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackageWorker(nullptr, nullptr, static_cast<std::int32_t>(0), nullptr), "QuirkIsEnabledForPackageWorker[invalid_b1]");
        ExpectHrErr(K32::InvokeQuirkIsEnabledForPackageWorker(nullptr, nullptr, static_cast<std::int32_t>(1U), nullptr), "QuirkIsEnabledForPackageWorker[invalid_b2]");
    }
    // kernel32!QuirkIsEnabledForProcessWorker
    {
        ExpectHrErr(K32::InvokeQuirkIsEnabledForProcessWorker(nullptr, static_cast<std::int32_t>(0), nullptr), "QuirkIsEnabledForProcessWorker[invalid_b1]");
    }
    // kernel32!SetCachedSigningLevel
    {
        ExpectBoolFalse(K32::InvokeSetCachedSigningLevel(nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), liveFile.Get()), "SetCachedSigningLevel[invalid_b1]");
    }
    // kernel32!SetCommState
    {
        ExpectBoolFalse(K32::InvokeSetCommState(nullptr, nullptr), "SetCommState[invalid_b1]");
        ExpectBoolFalse(K32::InvokeSetCommState(MakeBogusHandle(), nullptr), "SetCommState[invalid_b2]");
    }
}
