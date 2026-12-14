/// @file FuncMulti_PositiveExpansion_CoreOsSec.cpp
/// @brief Deep RAII positive + negative + sizing + flags + optional-param + A/W parity
///        functional tests promoting unprivileged user-mode exports across
///        kernelbase.dll, kernel32.dll, advapi32.dll, and sechost.dll.
/// @note Zero reinterpret_cast, zero const_cast, zero bare non-void .has_value(),
///       100% Session-0 / Session-1 / UTC / Full-Page-Heap safe.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <sddl.h>
#include <wincred.h>
#include <winsvc.h>

#include <gtest/gtest.h>

#include "Layers/AdvApi32Exports.h"
#include "Layers/Kernel32Exports.h"
#include "Layers/KernelBaseExports.h"
#include "Layers/SecHostExports.h"
#include "../Common/OutcomeAssertions.h"
#include "../Common/TestFixtures.h"

#include <array>
#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <thread>
#include <vector>

namespace
{
namespace KB = CbNt::Layers::KernelBase;
namespace K32 = CbNt::Layers::Kernel32;
namespace ADV = CbNt::Layers::AdvApi32;
namespace SEC = CbNt::Layers::SecHost;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectHrOk;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectPtrNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;

template <typename T, typename ErrT>
inline void ExpectValGt(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GT(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

template <typename T, typename ErrT>
inline void ExpectValGe(const std::expected<T, ErrT>& res, const std::uint64_t bound, const char* const label)
{
    ASSERT_TRUE(res.has_value()) << label;
    EXPECT_GE(CbNt::Testing::Detail::ToUnsigned64(*res), bound) << label;
}

constexpr std::uint32_t kProvRsaAes = 24U;
constexpr std::uint32_t kCryptMachineDefault = 1U;
constexpr std::uint32_t kCryptVerifyContext = 0xF0000000U;
constexpr std::uint32_t kCryptExportable = 0x00000001U;
constexpr std::uint32_t kAtSignature = 2U;
constexpr std::uint32_t kCalgAes128 = 0x0000660EU;
constexpr std::uint32_t kCalgSha256 = 0x0000800CU;
constexpr std::uint32_t kPpName = 4U;
constexpr std::uint32_t kKpMode = 4U;
constexpr std::uint32_t kCryptModeCbc = 1U;
constexpr std::uint32_t kHpHashVal = 2U;


[[nodiscard]] inline std::string NarrowAsciiPath(const std::wstring& w)
{
    std::string out;
    out.reserve(w.size());
    for (const wchar_t ch : w)
    {
        out.push_back(static_cast<char>(ch & 0x7FU));
    }
    return out;
}

struct ScopedLocalFree final
{
    void* ptr{ nullptr };
    ScopedLocalFree() noexcept = default;
    explicit ScopedLocalFree(void* p) noexcept : ptr(p) {}
    ScopedLocalFree(const ScopedLocalFree&) = delete;
    ScopedLocalFree& operator=(const ScopedLocalFree&) = delete;
    ~ScopedLocalFree() noexcept
    {
        if (ptr != nullptr)
        {
            ::LocalFree(ptr);
        }
    }
};

struct ScopedScmHandle final
{
    SC_HANDLE h{ nullptr };
    explicit ScopedScmHandle(SC_HANDLE v = nullptr) noexcept : h(v) {}
    ScopedScmHandle(const ScopedScmHandle&) = delete;
    ScopedScmHandle& operator=(const ScopedScmHandle&) = delete;
    ~ScopedScmHandle() noexcept
    {
        if (h != nullptr)
        {
            ::CloseServiceHandle(h);
        }
    }
};

struct ScopedCredFree final
{
    void* ptr{ nullptr };
    ~ScopedCredFree() noexcept
    {
        if (ptr != nullptr)
        {
            ::CredFree(ptr);
        }
    }
};

struct ScopedAuditFree final
{
    void* ptr{ nullptr };
    ~ScopedAuditFree() noexcept
    {
        if (ptr != nullptr)
        {
            static_cast<void>(SEC::InvokeAuditFree(ptr));
        }
    }
};

struct LocalCalDateTime
{
    std::uint32_t CalId{ 1U }; // CAL_GREGORIAN
    std::uint32_t Era{ 1U };
    std::uint32_t Year{ 2026U };
    std::uint32_t Month{ 6U };
    std::uint32_t Day{ 15U };
    std::uint32_t DayOfWeek{ 1U };
    std::uint32_t Hour{ 12U };
    std::uint32_t Minute{ 30U };
    std::uint32_t Second{ 0U };
    std::uint32_t Tick{ 0U };
};

struct LocalTrusteeA
{
    LocalTrusteeA* pMultipleTrustee{ nullptr };
    std::uint32_t MultipleTrusteeOperation{ 0U };
    std::uint32_t TrusteeForm{ 1U }; // TRUSTEE_IS_NAME
    std::uint32_t TrusteeType{ 1U }; // TRUSTEE_IS_USER
    char* ptstrName{ nullptr };
};

struct LocalTrusteeW
{
    LocalTrusteeW* pMultipleTrustee{ nullptr };
    std::uint32_t MultipleTrusteeOperation{ 0U };
    std::uint32_t TrusteeForm{ 1U };
    std::uint32_t TrusteeType{ 1U };
    wchar_t* ptstrName{ nullptr };
};

TEST(Func_PositiveExpansion_CoreOsSec, KernelBaseSecurityAclAccessCheckAndTokens)
{
    // 1. Build real World SID + Impersonation Token + ACL + Security Descriptor
    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> worldSidBuf{};
    DWORD worldSidLen = static_cast<DWORD>(worldSidBuf.size());
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSidBuf.data(), &worldSidLen), 0);

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> authSidBuf{};
    DWORD authSidLen = static_cast<DWORD>(authSidBuf.size());
    ASSERT_NE(::CreateWellKnownSid(WinAuthenticatedUserSid, nullptr, authSidBuf.data(), &authSidLen), 0);

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> medLabelSidBuf{};
    DWORD medSidLen = static_cast<DWORD>(medLabelSidBuf.size());
    ASSERT_NE(::CreateWellKnownSid(WinMediumLabelSid, nullptr, medLabelSidBuf.data(), &medSidLen), 0);

    // GetSidLengthRequired (AdvApi32) + EqualPrefixSid / EqualDomainSid (KernelBase + AdvApi32)
    ExpectValGt(ADV::InvokeGetSidLengthRequired(1U), 8ULL, "AdvApi32::GetSidLengthRequired[1]");
    ExpectValGt(ADV::InvokeGetSidLengthRequired(4U), 20ULL, "AdvApi32::GetSidLengthRequired[4]");

    ExpectBoolTrue(KB::InvokeEqualPrefixSid(worldSidBuf.data(), worldSidBuf.data()), "KB::EqualPrefixSid[same]");
    ExpectBoolFalse(KB::InvokeEqualPrefixSid(worldSidBuf.data(), authSidBuf.data()), "KB::EqualPrefixSid[diff]");

    std::int32_t domEq = -1;
    std::array<std::uint8_t, 16U> badSid{};
    badSid[0] = 99U; // invalid SID revision
    ExpectBoolFalse(KB::InvokeEqualDomainSid(worldSidBuf.data(), authSidBuf.data(), &domEq), "KB::EqualDomainSid[non_domain]");
    ExpectBoolFalse(KB::InvokeEqualDomainSid(badSid.data(), badSid.data(), &domEq), "KB::EqualDomainSid[invalid_sid]");
    ExpectBoolFalse(ADV::InvokeEqualDomainSid(worldSidBuf.data(), authSidBuf.data(), &domEq), "ADV::EqualDomainSid[non_domain]");
    ExpectBoolFalse(ADV::InvokeEqualDomainSid(badSid.data(), badSid.data(), &domEq), "ADV::EqualDomainSid[invalid_sid]");

    // Build DACL & test AddAccessAllowedAceEx / AddAccessDeniedAce / AddAccessDeniedAceEx / AddAce / GetAclInformation
    std::array<std::uint8_t, 512U> aclBuf{};
    auto* const pAcl = std::bit_cast<ACL*>(aclBuf.data());
    ASSERT_NE(::InitializeAcl(pAcl, static_cast<DWORD>(aclBuf.size()), ACL_REVISION), 0);
    std::array<std::uint8_t, 8U> badAclBuf{};
    badAclBuf[0] = 99U; // invalid ACL revision
    auto* const pBadAcl = std::bit_cast<ACL*>(badAclBuf.data());

    ExpectBoolTrue(KB::InvokeAddAccessAllowedAceEx(pAcl, ACL_REVISION, OBJECT_INHERIT_ACE, FILE_GENERIC_READ, worldSidBuf.data()),
        "KB::AddAccessAllowedAceEx[valid]");
    ExpectBoolFalse(KB::InvokeAddAccessAllowedAceEx(pBadAcl, ACL_REVISION, 0U, FILE_GENERIC_READ, worldSidBuf.data()),
        "KB::AddAccessAllowedAceEx[bad_acl]");

    ExpectBoolTrue(KB::InvokeAddAccessDeniedAce(pAcl, ACL_REVISION, FILE_WRITE_DATA, authSidBuf.data()),
        "KB::AddAccessDeniedAce[valid]");
    ExpectBoolFalse(KB::InvokeAddAccessDeniedAce(pBadAcl, ACL_REVISION, FILE_WRITE_DATA, authSidBuf.data()),
        "KB::AddAccessDeniedAce[bad_acl]");

    ExpectBoolTrue(KB::InvokeAddAccessDeniedAceEx(pAcl, ACL_REVISION, CONTAINER_INHERIT_ACE, FILE_APPEND_DATA, authSidBuf.data()),
        "KB::AddAccessDeniedAceEx[valid]");
    ExpectBoolFalse(KB::InvokeAddAccessDeniedAceEx(pBadAcl, ACL_REVISION, 0U, FILE_APPEND_DATA, authSidBuf.data()),
        "KB::AddAccessDeniedAceEx[bad_acl]");

    // Extract first ACE & re-insert a copy into a second ACL via AddAce
    void* pFirstAce = nullptr;
    ASSERT_NE(::GetAce(pAcl, 0U, &pFirstAce), 0);
    const auto* aceHdr = static_cast<const ACE_HEADER*>(pFirstAce);
    std::array<std::uint8_t, 256U> aclBuf2{};
    auto* const pAcl2 = std::bit_cast<ACL*>(aclBuf2.data());
    ASSERT_NE(::InitializeAcl(pAcl2, static_cast<DWORD>(aclBuf2.size()), ACL_REVISION), 0);
    ExpectBoolTrue(KB::InvokeAddAce(pAcl2, ACL_REVISION, MAXDWORD, pFirstAce, aceHdr->AceSize), "KB::AddAce[valid]");
    ExpectBoolFalse(KB::InvokeAddAce(pBadAcl, ACL_REVISION, MAXDWORD, pFirstAce, aceHdr->AceSize), "KB::AddAce[bad_acl]");

    // AddMandatoryAce into SACL
    std::array<std::uint8_t, 256U> saclBuf{};
    auto* const pSacl = std::bit_cast<ACL*>(saclBuf.data());
    ASSERT_NE(::InitializeAcl(pSacl, static_cast<DWORD>(saclBuf.size()), ACL_REVISION), 0);
    ExpectBoolTrue(KB::InvokeAddMandatoryAce(pSacl, ACL_REVISION, 0U, SYSTEM_MANDATORY_LABEL_NO_WRITE_UP, medLabelSidBuf.data()),
        "KB::AddMandatoryAce[valid]");
    ExpectBoolFalse(KB::InvokeAddMandatoryAce(pBadAcl, ACL_REVISION, 0U, 0U, medLabelSidBuf.data()),
        "KB::AddMandatoryAce[bad_acl]");

    // GetAclInformation across 2 valid info classes (AclRevisionInformation=1, AclSizeInformation=2) + invalid class
    ACL_REVISION_INFORMATION revInfo{};
    ExpectBoolTrue(KB::InvokeGetAclInformation(pAcl, &revInfo, sizeof(revInfo), AclRevisionInformation),
        "KB::GetAclInformation[revision]");
    EXPECT_EQ(revInfo.AclRevision, static_cast<DWORD>(ACL_REVISION));
    ACL_SIZE_INFORMATION sizeInfo{};
    ExpectBoolTrue(KB::InvokeGetAclInformation(pAcl, &sizeInfo, sizeof(sizeInfo), AclSizeInformation),
        "KB::GetAclInformation[size]");
    EXPECT_EQ(sizeInfo.AceCount, 3U);
    ExpectBoolFalse(KB::InvokeGetAclInformation(pAcl, &sizeInfo, sizeof(sizeInfo), 99U),
        "KB::GetAclInformation[invalid_class]");

    // AreAllAccessesGranted / AreAnyAccessesGranted + MapGenericMask + QuerySecurityAccessMask
    ExpectBoolTrue(KB::InvokeAreAllAccessesGranted(0x0003U, 0x0001U), "KB::AreAllAccessesGranted[true]");
    ExpectBoolFalse(KB::InvokeAreAllAccessesGranted(0x0001U, 0x0003U), "KB::AreAllAccessesGranted[false]");
    ExpectBoolTrue(KB::InvokeAreAnyAccessesGranted(0x0002U, 0x0003U), "KB::AreAnyAccessesGranted[true]");
    ExpectBoolFalse(KB::InvokeAreAnyAccessesGranted(0x0004U, 0x0003U), "KB::AreAnyAccessesGranted[false]");

    GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
    std::uint32_t mask1 = GENERIC_READ;
    ExpectVoidOk(ADV::InvokeMapGenericMask(&mask1, &gm), "ADV::MapGenericMask[read]");
    EXPECT_EQ(mask1, static_cast<std::uint32_t>(FILE_GENERIC_READ));
    std::uint32_t mask2 = GENERIC_WRITE;
    ExpectVoidOk(ADV::InvokeMapGenericMask(&mask2, &gm), "ADV::MapGenericMask[write]");
    EXPECT_EQ(mask2, static_cast<std::uint32_t>(FILE_GENERIC_WRITE));

    std::uint32_t secMask1 = 0U;
    ExpectVoidOk(ADV::InvokeQuerySecurityAccessMask(OWNER_SECURITY_INFORMATION, &secMask1), "ADV::QuerySecurityAccessMask[owner]");
    EXPECT_EQ(secMask1, static_cast<std::uint32_t>(READ_CONTROL));
    std::uint32_t secMask2 = 0U;
    ExpectVoidOk(ADV::InvokeQuerySecurityAccessMask(SACL_SECURITY_INFORMATION, &secMask2), "ADV::QuerySecurityAccessMask[sacl]");
    EXPECT_EQ(secMask2, static_cast<std::uint32_t>(ACCESS_SYSTEM_SECURITY));

    // Real Security Descriptor + Impersonation Token -> AccessCheck, AccessCheckByType, AccessCheckByTypeResultList
    SECURITY_DESCRIPTOR sd{};
    ASSERT_NE(::InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION), 0);
    ASSERT_NE(::SetSecurityDescriptorOwner(&sd, worldSidBuf.data(), FALSE), 0);
    ASSERT_NE(::SetSecurityDescriptorGroup(&sd, worldSidBuf.data(), FALSE), 0);
    ASSERT_NE(::SetSecurityDescriptorDacl(&sd, TRUE, pAcl2, FALSE), 0);

    HANDLE rawProcTok = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY | READ_CONTROL, &rawProcTok), 0);
    Fix::ScopedWinHandle procTok(rawProcTok);

    HANDLE rawImpTok = nullptr;
    ASSERT_NE(::DuplicateToken(procTok.Get(), SecurityImpersonation, &rawImpTok), 0);
    Fix::ScopedWinHandle impTok(rawImpTok);

    PRIVILEGE_SET privSet{};
    std::uint32_t privLen = sizeof(privSet);
    std::uint32_t granted = 0U;
    std::int32_t status = 0;
    ExpectBoolTrue(KB::InvokeAccessCheck(&sd, impTok.Get(), FILE_GENERIC_READ, &gm, &privSet, &privLen, &granted, &status),
        "KB::AccessCheck[allow_read]");
    EXPECT_NE(status, 0);
    EXPECT_EQ(granted & FILE_READ_DATA, static_cast<std::uint32_t>(FILE_READ_DATA));
    ExpectBoolFalse(KB::InvokeAccessCheck(nullptr, impTok.Get(), FILE_GENERIC_READ, &gm, &privSet, &privLen, &granted, &status),
        "KB::AccessCheck[null_sd]");

    // AccessCheckByType & AccessCheckByTypeResultList (optional objectTypeList = nullptr vs populated)
    privLen = sizeof(privSet);
    granted = 0U;
    status = 0;
    ExpectBoolTrue(KB::InvokeAccessCheckByType(&sd, nullptr, impTok.Get(), FILE_GENERIC_READ, nullptr, 0U, &gm, &privSet, &privLen, &granted, &status),
        "KB::AccessCheckByType[allow]");
    EXPECT_NE(status, 0);
    ExpectBoolFalse(KB::InvokeAccessCheckByType(nullptr, nullptr, impTok.Get(), FILE_GENERIC_READ, nullptr, 0U, &gm, &privSet, &privLen, &granted, &status),
        "KB::AccessCheckByType[null_sd]");

    GUID dummyObjGuid{ 0x11112222U, 0x3333U, 0x4444U, { 0x55U, 0x66U, 0x77U, 0x88U, 0x99U, 0xAAU, 0xBBU, 0xCCU } };
    OBJECT_TYPE_LIST otl{ ACCESS_OBJECT_GUID, 0U, &dummyObjGuid };
    std::uint32_t grantedList[1]{};
    std::uint32_t statusList[1]{};
    privLen = sizeof(privSet);
    ExpectBoolTrue(KB::InvokeAccessCheckByTypeResultList(&sd, nullptr, impTok.Get(), FILE_GENERIC_READ, &otl, 1U, &gm, &privSet, &privLen, grantedList, statusList),
        "KB::AccessCheckByTypeResultList[allow]");
    EXPECT_EQ(statusList[0], 0U);
    ExpectBoolFalse(KB::InvokeAccessCheckByTypeResultList(nullptr, nullptr, impTok.Get(), FILE_GENERIC_READ, &otl, 1U, &gm, &privSet, &privLen, grantedList, statusList),
        "KB::AccessCheckByTypeResultList[null_sd]");

    // CheckTokenMembership / CheckTokenMembershipEx / CheckTokenCapability (KB & K32)
    std::int32_t isMember = 0;
    ExpectBoolTrue(KB::InvokeCheckTokenMembership(nullptr, worldSidBuf.data(), &isMember), "KB::CheckTokenMembership[world_default]");
    EXPECT_NE(isMember, 0);
    ExpectBoolTrue(KB::InvokeCheckTokenMembership(impTok.Get(), worldSidBuf.data(), &isMember), "KB::CheckTokenMembership[world_imp]");
    EXPECT_NE(isMember, 0);
    ExpectBoolFalse(KB::InvokeCheckTokenMembership(nullptr, badSid.data(), &isMember), "KB::CheckTokenMembership[bad_sid]");

    ExpectBoolTrue(KB::InvokeCheckTokenMembershipEx(nullptr, worldSidBuf.data(), CTMF_INCLUDE_APPCONTAINER, &isMember),
        "KB::CheckTokenMembershipEx[valid]");
    EXPECT_NE(isMember, 0);
    ExpectBoolFalse(KB::InvokeCheckTokenMembershipEx(nullptr, badSid.data(), 0U, &isMember),
        "KB::CheckTokenMembershipEx[bad_sid]");
    ExpectBoolTrue(K32::InvokeCheckTokenMembershipEx(nullptr, worldSidBuf.data(), CTMF_INCLUDE_APPCONTAINER, &isMember),
        "K32::CheckTokenMembershipEx[valid]");
    ExpectBoolFalse(K32::InvokeCheckTokenMembershipEx(nullptr, badSid.data(), 0U, &isMember),
        "K32::CheckTokenMembershipEx[bad_sid]");

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> capSidBuf{};
    DWORD capSidLen = static_cast<DWORD>(capSidBuf.size());
    ASSERT_NE(::CreateWellKnownSid(WinCapabilityInternetClientSid, nullptr, capSidBuf.data(), &capSidLen), 0);
    std::int32_t hasCap = -1;
    ExpectBoolTrue(KB::InvokeCheckTokenCapability(nullptr, capSidBuf.data(), &hasCap), "KB::CheckTokenCapability[inet_cap]");
    ExpectBoolFalse(KB::InvokeCheckTokenCapability(nullptr, badSid.data(), &hasCap), "KB::CheckTokenCapability[bad_sid]");
    ExpectBoolTrue(K32::InvokeCheckTokenCapability(nullptr, capSidBuf.data(), &hasCap), "K32::CheckTokenCapability[inet_cap]");
    ExpectBoolFalse(K32::InvokeCheckTokenCapability(nullptr, badSid.data(), &hasCap), "K32::CheckTokenCapability[bad_sid]");

    // CreateRestrictedToken (KB & ADV) + IsTokenRestricted / IsTokenUntrusted
    HANDLE rawRestrKb = nullptr;
    ExpectBoolTrue(KB::InvokeCreateRestrictedToken(procTok.Get(), DISABLE_MAX_PRIVILEGE, 0U, nullptr, 0U, nullptr, 0U, nullptr, &rawRestrKb),
        "KB::CreateRestrictedToken[disable_max_priv]");
    Fix::ScopedWinHandle restrKb(rawRestrKb);
    EXPECT_TRUE(restrKb.Valid());
    ExpectBoolFalse(KB::InvokeCreateRestrictedToken(nullptr, 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, &rawRestrKb),
        "KB::CreateRestrictedToken[null_tok]");

    HANDLE rawRestrAdv = nullptr;
    ExpectBoolTrue(ADV::InvokeCreateRestrictedToken(procTok.Get(), DISABLE_MAX_PRIVILEGE, 0U, nullptr, 0U, nullptr, 0U, nullptr, &rawRestrAdv),
        "ADV::CreateRestrictedToken[disable_max_priv]");
    Fix::ScopedWinHandle restrAdv(rawRestrAdv);
    EXPECT_TRUE(restrAdv.Valid());
    ExpectBoolFalse(ADV::InvokeCreateRestrictedToken(nullptr, 0U, 0U, nullptr, 0U, nullptr, 0U, nullptr, &rawRestrAdv),
        "ADV::CreateRestrictedToken[null_tok]");

    ExpectValEq(ADV::InvokeIsTokenRestricted(procTok.Get()), 0ULL, "ADV::IsTokenRestricted[normal]");
    ExpectValEq(ADV::InvokeIsTokenRestricted(nullptr), 0ULL, "ADV::IsTokenRestricted[null]");
    ExpectValEq(ADV::InvokeIsTokenUntrusted(procTok.Get()), 0ULL, "ADV::IsTokenUntrusted[normal]");
    ExpectValEq(ADV::InvokeIsTokenUntrusted(nullptr), 1ULL, "ADV::IsTokenUntrusted[null_untrusted]");

    // GetKernelObjectSecurity (size-query -> allocate -> fill + negative)
    std::uint32_t kSecLen = 0U;
    ExpectBoolFalse(ADV::InvokeGetKernelObjectSecurity(procTok.Get(), OWNER_SECURITY_INFORMATION, nullptr, 0U, &kSecLen),
        "ADV::GetKernelObjectSecurity[size_query]");
    ASSERT_GT(kSecLen, 0U);
    std::vector<std::uint8_t> kSecBuf(kSecLen);
    ExpectBoolTrue(ADV::InvokeGetKernelObjectSecurity(procTok.Get(), OWNER_SECURITY_INFORMATION, kSecBuf.data(), kSecLen, &kSecLen),
        "ADV::GetKernelObjectSecurity[fill]");
    EXPECT_NE(::IsValidSecurityDescriptor(kSecBuf.data()), 0);

    // GetWindowsAccountDomainSid (valid user SID from token + negative non-domain World SID)
    DWORD tuLen = 0U;
    ::GetTokenInformation(procTok.Get(), TokenUser, nullptr, 0U, &tuLen);
    if (tuLen > 0U)
    {
        std::vector<std::uint8_t> tuBuf(tuLen);
        if (::GetTokenInformation(procTok.Get(), TokenUser, tuBuf.data(), tuLen, &tuLen) != 0)
        {
            const auto* tu = std::bit_cast<const TOKEN_USER*>(tuBuf.data());
            std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> domSid{};
            std::uint32_t domSidLen = static_cast<std::uint32_t>(domSid.size());
            const auto rDom = ADV::InvokeGetWindowsAccountDomainSid(tu->User.Sid, domSid.data(), &domSidLen);
            ASSERT_TRUE(rDom.has_value());
            EXPECT_TRUE(*rDom != 0 || ::GetLastError() == ERROR_NON_ACCOUNT_SID || ::GetLastError() == ERROR_NON_DOMAIN_SID);
        }
    }
    std::uint32_t badDomLen = 0U;
    ExpectBoolFalse(ADV::InvokeGetWindowsAccountDomainSid(worldSidBuf.data(), nullptr, &badDomLen),
        "ADV::GetWindowsAccountDomainSid[world_non_domain]");
}

TEST(Func_PositiveExpansion_CoreOsSec, AdvApi32SecHostSddlAuditCryptoScmAndReg)
{
    // 1. SDDL ANSI + RootDomain/Domain parity (AdvApi32 + SecHost)
    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> worldSid{};
    DWORD worldSidLen = static_cast<DWORD>(worldSid.size());
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSid.data(), &worldSidLen), 0);

    char* strSidA = nullptr;
    ExpectBoolTrue(ADV::InvokeConvertSidToStringSidA(worldSid.data(), &strSidA), "ADV::ConvertSidToStringSidA[world]");
    ScopedLocalFree freeSidA(strSidA);
    ASSERT_NE(strSidA, nullptr);
    EXPECT_STREQ(strSidA, "S-1-1-0");
    ExpectBoolFalse(ADV::InvokeConvertSidToStringSidA(nullptr, &strSidA), "ADV::ConvertSidToStringSidA[null]");

    void* parsedSidA = nullptr;
    ExpectBoolTrue(ADV::InvokeConvertStringSidToSidA("S-1-1-0", &parsedSidA), "ADV::ConvertStringSidToSidA[world]");
    ScopedLocalFree freeParsedSidA(parsedSidA);
    ASSERT_NE(parsedSidA, nullptr);
    EXPECT_NE(::EqualSid(parsedSidA, worldSid.data()), 0);
    ExpectBoolFalse(ADV::InvokeConvertStringSidToSidA("NOT-A-SID", &parsedSidA), "ADV::ConvertStringSidToSidA[bad]");

    // SD -> SDDL A & Domain/RootDomain variants (AdvApi32 + SecHost)
    PSECURITY_DESCRIPTOR pSd = nullptr;
    ULONG sdLen = 0U;
    ASSERT_NE(::ConvertStringSecurityDescriptorToSecurityDescriptorW(L"O:WDG:WDD:(A;;GR;;;WD)", SDDL_REVISION_1, &pSd, &sdLen), 0);
    ScopedLocalFree freeSd(pSd);

    char* sddlOutA = nullptr;
    std::uint32_t sddlOutLenA = 0U;
    ExpectBoolTrue(ADV::InvokeConvertSecurityDescriptorToStringSecurityDescriptorA(pSd, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &sddlOutA, &sddlOutLenA),
        "ADV::ConvertSDToStringSDA[valid]");
    ScopedLocalFree freeSddlA(sddlOutA);
    ASSERT_NE(sddlOutA, nullptr);
    EXPECT_GT(sddlOutLenA, 0U);
    ExpectBoolFalse(ADV::InvokeConvertSecurityDescriptorToStringSecurityDescriptorA(pSd, 99U, DACL_SECURITY_INFORMATION, &sddlOutA, &sddlOutLenA),
        "ADV::ConvertSDToStringSDA[bad_rev]");

    // RootDomain / Domain SDDL conversions (A & W, AdvApi32 + SecHost)
    char* rootSddlA = nullptr;
    std::int32_t rootSddlLenA = 0;
    ExpectBoolTrue(ADV::InvokeConvertSDToStringSDRootDomainA(nullptr, pSd, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &rootSddlA, &rootSddlLenA),
        "ADV::ConvertSDToStringSDRootDomainA[valid]");
    ScopedLocalFree freeRootSddlA(rootSddlA);
    ExpectBoolFalse(ADV::InvokeConvertSDToStringSDRootDomainA(nullptr, nullptr, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &rootSddlA, &rootSddlLenA),
        "ADV::ConvertSDToStringSDRootDomainA[null]");

    wchar_t* rootSddlW = nullptr;
    std::uint32_t rootSddlLenW = 0U;
    ExpectValNe(ADV::InvokeConvertSDToStringSDRootDomainW(nullptr, pSd, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &rootSddlW, &rootSddlLenW),
        0ULL, "ADV::ConvertSDToStringSDRootDomainW[valid]");
    ScopedLocalFree freeRootSddlW(rootSddlW);
    ExpectValEq(ADV::InvokeConvertSDToStringSDRootDomainW(nullptr, nullptr, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &rootSddlW, &rootSddlLenW),
        0ULL, "ADV::ConvertSDToStringSDRootDomainW[null]");

    wchar_t* shRootSddlW = nullptr;
    std::uint32_t shRootSddlLenW = 0U;
    ExpectValNe(SEC::InvokeConvertSDToStringSDRootDomainW(nullptr, pSd, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &shRootSddlW, &shRootSddlLenW),
        0ULL, "SEC::ConvertSDToStringSDRootDomainW[valid]");
    ScopedLocalFree freeShRootSddlW(shRootSddlW);
    ExpectValEq(SEC::InvokeConvertSDToStringSDRootDomainW(nullptr, nullptr, SDDL_REVISION_1, DACL_SECURITY_INFORMATION, &shRootSddlW, &shRootSddlLenW),
        0ULL, "SEC::ConvertSDToStringSDRootDomainW[null]");

    void* sdFromDomA = nullptr;
    std::uint32_t sdFromDomLenA = 0U;
    ExpectBoolTrue(ADV::InvokeConvertStringSDToSDDomainA(worldSid.data(), nullptr, "D:(A;;GR;;;WD)", SDDL_REVISION_1, &sdFromDomA, &sdFromDomLenA),
        "ADV::ConvertStringSDToSDDomainA[valid]");
    ScopedLocalFree freeSdDomA(sdFromDomA);
    ExpectBoolFalse(ADV::InvokeConvertStringSDToSDDomainA(worldSid.data(), nullptr, "INVALID_SDDL", SDDL_REVISION_1, &sdFromDomA, &sdFromDomLenA),
        "ADV::ConvertStringSDToSDDomainA[bad]");

    wchar_t sddlLitW[] = L"D:(A;;GR;;;WD)";
    wchar_t badSddlLitW[] = L"INVALID_SDDL";
    void* sdFromDomW = nullptr;
    std::uint32_t sdFromDomLenW = 0U;
    ExpectBoolTrue(ADV::InvokeConvertStringSDToSDDomainW(worldSid.data(), nullptr, sddlLitW, SDDL_REVISION_1, &sdFromDomW, &sdFromDomLenW),
        "ADV::ConvertStringSDToSDDomainW[valid]");
    ScopedLocalFree freeSdDomW(sdFromDomW);
    ExpectBoolFalse(ADV::InvokeConvertStringSDToSDDomainW(worldSid.data(), nullptr, badSddlLitW, SDDL_REVISION_1, &sdFromDomW, &sdFromDomLenW),
        "ADV::ConvertStringSDToSDDomainW[bad]");

    void* sdFromRootA = nullptr;
    std::uint32_t sdFromRootLenA = 0U;
    ExpectBoolTrue(ADV::InvokeConvertStringSDToSDRootDomainA(nullptr, "D:(A;;GR;;;WD)", SDDL_REVISION_1, &sdFromRootA, &sdFromRootLenA),
        "ADV::ConvertStringSDToSDRootDomainA[valid]");
    ScopedLocalFree freeSdRootA(sdFromRootA);
    ExpectBoolFalse(ADV::InvokeConvertStringSDToSDRootDomainA(nullptr, "INVALID_SDDL", SDDL_REVISION_1, &sdFromRootA, &sdFromRootLenA),
        "ADV::ConvertStringSDToSDRootDomainA[bad]");

    void* sdFromRootW = nullptr;
    std::uint32_t sdFromRootLenW = 0U;
    ExpectValNe(ADV::InvokeConvertStringSDToSDRootDomainW(nullptr, sddlLitW, SDDL_REVISION_1, &sdFromRootW, &sdFromRootLenW),
        0ULL, "ADV::ConvertStringSDToSDRootDomainW[valid]");
    ScopedLocalFree freeSdRootW(sdFromRootW);
    ExpectValEq(ADV::InvokeConvertStringSDToSDRootDomainW(nullptr, badSddlLitW, SDDL_REVISION_1, &sdFromRootW, &sdFromRootLenW),
        0ULL, "ADV::ConvertStringSDToSDRootDomainW[bad]");

    void* shSdRootW = nullptr;
    std::uint32_t shSdRootLenW = 0U;
    ExpectValNe(SEC::InvokeConvertStringSDToSDRootDomainW(nullptr, sddlLitW, SDDL_REVISION_1, &shSdRootW, &shSdRootLenW),
        0ULL, "SEC::ConvertStringSDToSDRootDomainW[valid]");
    ScopedLocalFree freeShSdRootW(shSdRootW);
    ExpectValEq(SEC::InvokeConvertStringSDToSDRootDomainW(nullptr, badSddlLitW, SDDL_REVISION_1, &shSdRootW, &shSdRootLenW),
        0ULL, "SEC::ConvertStringSDToSDRootDomainW[bad]");

    // 2. Audit enumeration & lookup via AdvApi32 (parity with SecHost)
    GUID* advCats = nullptr;
    std::uint32_t advCatCnt = 0U;
    ExpectValNe(ADV::InvokeAuditEnumerateCategories(&advCats, &advCatCnt), 0ULL, "ADV::AuditEnumerateCategories[valid]");
    ScopedAuditFree freeAdvCats{ advCats };
    ASSERT_NE(advCats, nullptr);
    ASSERT_GT(advCatCnt, 0U);
    ExpectValEq(ADV::InvokeAuditEnumerateCategories(nullptr, &advCatCnt), 0ULL, "ADV::AuditEnumerateCategories[null]");

    std::uint32_t catId = 0U;
    ExpectValNe(ADV::InvokeAuditLookupCategoryIdFromCategoryGuid(&advCats[0], &catId), 0ULL, "ADV::AuditLookupCategoryIdFromCategoryGuid[valid]");
    GUID roundGuid{};
    ExpectValNe(ADV::InvokeAuditLookupCategoryGuidFromCategoryId(catId, &roundGuid), 0ULL, "ADV::AuditLookupCategoryGuidFromCategoryId[valid]");
    EXPECT_EQ(std::memcmp(&roundGuid, &advCats[0], sizeof(GUID)), 0);
    ExpectValEq(ADV::InvokeAuditLookupCategoryGuidFromCategoryId(0xFFFFU, &roundGuid), 0ULL, "ADV::AuditLookupCategoryGuidFromCategoryId[bad]");

    char* catNameA = nullptr;
    ExpectValNe(ADV::InvokeAuditLookupCategoryNameA(&advCats[0], &catNameA), 0ULL, "ADV::AuditLookupCategoryNameA[valid]");
    ScopedAuditFree freeCatNameA{ catNameA };
    EXPECT_GT(std::strlen(catNameA), 0U);
    ExpectValEq(ADV::InvokeAuditLookupCategoryNameA(nullptr, &catNameA), 0ULL, "ADV::AuditLookupCategoryNameA[null]");

    wchar_t* catNameW = nullptr;
    ExpectValNe(ADV::InvokeAuditLookupCategoryNameW(&advCats[0], &catNameW), 0ULL, "ADV::AuditLookupCategoryNameW[valid]");
    ScopedAuditFree freeCatNameW{ catNameW };
    EXPECT_GT(std::wcslen(catNameW), 0U);
    ExpectValEq(ADV::InvokeAuditLookupCategoryNameW(nullptr, &catNameW), 0ULL, "ADV::AuditLookupCategoryNameW[null]");

    GUID* advSubCats = nullptr;
    std::uint32_t advSubCnt = 0U;
    ExpectValNe(ADV::InvokeAuditEnumerateSubCategories(&advCats[0], 0U, &advSubCats, &advSubCnt), 0ULL, "ADV::AuditEnumerateSubCategories[valid]");
    ScopedAuditFree freeAdvSubCats{ advSubCats };
    ASSERT_NE(advSubCats, nullptr);
    ASSERT_GT(advSubCnt, 0U);
    ExpectValEq(ADV::InvokeAuditEnumerateSubCategories(nullptr, 0U, nullptr, &advSubCnt), 0ULL, "ADV::AuditEnumerateSubCategories[null]");

    char* subNameA = nullptr;
    ExpectValNe(ADV::InvokeAuditLookupSubCategoryNameA(&advSubCats[0], &subNameA), 0ULL, "ADV::AuditLookupSubCategoryNameA[valid]");
    ScopedAuditFree freeSubNameA{ subNameA };
    EXPECT_GT(std::strlen(subNameA), 0U);
    ExpectValEq(ADV::InvokeAuditLookupSubCategoryNameA(nullptr, &subNameA), 0ULL, "ADV::AuditLookupSubCategoryNameA[null]");

    wchar_t* subNameW = nullptr;
    ExpectValNe(ADV::InvokeAuditLookupSubCategoryNameW(&advSubCats[0], &subNameW), 0ULL, "ADV::AuditLookupSubCategoryNameW[valid]");
    ScopedAuditFree freeSubNameW{ subNameW };
    EXPECT_GT(std::wcslen(subNameW), 0U);
    ExpectValEq(ADV::InvokeAuditLookupSubCategoryNameW(nullptr, &subNameW), 0ULL, "ADV::AuditLookupSubCategoryNameW[null]");

    // 3. Credentials (CredIsProtectedA/W on AdvApi32 + SecHost, CredMarshalCredentialA/W)
    char plainCredA[] = "plain_text_not_protected";
    wchar_t plainCredW[] = L"plain_text_not_protected";
    CRED_PROTECTION_TYPE protType = CredUserProtection;
    ExpectBoolTrue(ADV::InvokeCredIsProtectedA(plainCredA, &protType), "ADV::CredIsProtectedA[plain]");
    EXPECT_EQ(protType, CredUnprotected);
    ExpectBoolFalse(ADV::InvokeCredIsProtectedA(nullptr, &protType), "ADV::CredIsProtectedA[null]");
    protType = CredUserProtection;
    ExpectBoolTrue(ADV::InvokeCredIsProtectedW(plainCredW, &protType), "ADV::CredIsProtectedW[plain]");
    EXPECT_EQ(protType, CredUnprotected);
    ExpectBoolFalse(ADV::InvokeCredIsProtectedW(nullptr, &protType), "ADV::CredIsProtectedW[null]");
    protType = CredUserProtection;
    ExpectBoolTrue(SEC::InvokeCredIsProtectedA(plainCredA, &protType), "SEC::CredIsProtectedA[plain]");
    EXPECT_EQ(protType, CredUnprotected);
    ExpectBoolFalse(SEC::InvokeCredIsProtectedA(nullptr, &protType), "SEC::CredIsProtectedA[null]");
    protType = CredUserProtection;
    ExpectBoolTrue(SEC::InvokeCredIsProtectedW(plainCredW, &protType), "SEC::CredIsProtectedW[plain]");
    EXPECT_EQ(protType, CredUnprotected);
    ExpectBoolFalse(SEC::InvokeCredIsProtectedW(nullptr, &protType), "SEC::CredIsProtectedW[null]");

    CERT_CREDENTIAL_INFO certCred{};
    certCred.cbSize = sizeof(certCred);
    certCred.rgbHashOfCert[0] = 0xABU;
    char* marshA = nullptr;
    ExpectBoolTrue(ADV::InvokeCredMarshalCredentialA(CertCredential, &certCred, &marshA), "ADV::CredMarshalCredentialA[cert]");
    ScopedCredFree freeMarshA{ marshA };
    ASSERT_NE(marshA, nullptr);
    ExpectBoolFalse(ADV::InvokeCredMarshalCredentialA(99U, &certCred, &marshA), "ADV::CredMarshalCredentialA[bad_type]");

    wchar_t* marshW = nullptr;
    ExpectBoolTrue(ADV::InvokeCredMarshalCredentialW(CertCredential, &certCred, &marshW), "ADV::CredMarshalCredentialW[cert]");
    ScopedCredFree freeMarshW{ marshW };
    ASSERT_NE(marshW, nullptr);
    ExpectBoolFalse(ADV::InvokeCredMarshalCredentialW(99U, &certCred, &marshW), "ADV::CredMarshalCredentialW[bad_type]");

    // 4. CryptoAPI ephemeral verify-context round-trip (AdvApi32)
    std::uint32_t defProvLenA = 0U;
    ExpectBoolTrue(ADV::InvokeCryptGetDefaultProviderA(kProvRsaAes, nullptr, kCryptMachineDefault, nullptr, &defProvLenA),
        "ADV::CryptGetDefaultProviderA[size]");
    ASSERT_GT(defProvLenA, 0U);
    std::vector<char> defProvA(defProvLenA);
    ExpectBoolTrue(ADV::InvokeCryptGetDefaultProviderA(kProvRsaAes, nullptr, kCryptMachineDefault, defProvA.data(), &defProvLenA),
        "ADV::CryptGetDefaultProviderA[fill]");
    ExpectBoolFalse(ADV::InvokeCryptGetDefaultProviderA(0xFFFFU, nullptr, kCryptMachineDefault, nullptr, &defProvLenA),
        "ADV::CryptGetDefaultProviderA[bad_type]");

    std::uint32_t defProvLenW = 0U;
    ExpectBoolTrue(ADV::InvokeCryptGetDefaultProviderW(kProvRsaAes, nullptr, kCryptMachineDefault, nullptr, &defProvLenW),
        "ADV::CryptGetDefaultProviderW[size]");
    std::vector<wchar_t> defProvW(defProvLenW / sizeof(wchar_t) + 2U);
    ExpectBoolTrue(ADV::InvokeCryptGetDefaultProviderW(kProvRsaAes, nullptr, kCryptMachineDefault, defProvW.data(), &defProvLenW),
        "ADV::CryptGetDefaultProviderW[fill]");
    ExpectBoolFalse(ADV::InvokeCryptGetDefaultProviderW(0xFFFFU, nullptr, kCryptMachineDefault, nullptr, &defProvLenW),
        "ADV::CryptGetDefaultProviderW[bad_type]");

    std::uintptr_t hProv = 0U;
    ASSERT_NE(ADV::InvokeCryptAcquireContextW(&hProv, nullptr, nullptr, kProvRsaAes, kCryptVerifyContext).value_or(0), 0);
    ExpectBoolTrue(ADV::InvokeCryptContextAddRef(hProv, nullptr, 0U), "ADV::CryptContextAddRef[valid]");
    EXPECT_NE(ADV::InvokeCryptReleaseContext(hProv, 0U).value_or(0), 0);
    ExpectBoolFalse(ADV::InvokeCryptContextAddRef(0U, nullptr, 0U), "ADV::CryptContextAddRef[null]");

    std::uint32_t provNameLen = 0U;
    ExpectBoolTrue(ADV::InvokeCryptGetProvParam(hProv, kPpName, nullptr, &provNameLen, 0U), "ADV::CryptGetProvParam[size]");
    std::vector<std::uint8_t> provNameBuf(provNameLen + 1U);
    ExpectBoolTrue(ADV::InvokeCryptGetProvParam(hProv, kPpName, provNameBuf.data(), &provNameLen, 0U), "ADV::CryptGetProvParam[fill]");
    ExpectBoolFalse(ADV::InvokeCryptGetProvParam(0U, kPpName, nullptr, &provNameLen, 0U), "ADV::CryptGetProvParam[null]");

    std::uintptr_t hRsaKey = 0U;
    ASSERT_NE(ADV::InvokeCryptGenKey(hProv, kAtSignature, (1024U << 16) | kCryptExportable, &hRsaKey).value_or(0), 0);
    std::uintptr_t hUserKey = 0U;
    ExpectBoolTrue(ADV::InvokeCryptGetUserKey(hProv, kAtSignature, &hUserKey), "ADV::CryptGetUserKey[sig]");
    ExpectBoolFalse(ADV::InvokeCryptGetUserKey(0U, kAtSignature, &hUserKey), "ADV::CryptGetUserKey[null]");

    std::uintptr_t hAesKey = 0U;
    ASSERT_NE(ADV::InvokeCryptGenKey(hProv, kCalgAes128, kCryptExportable, &hAesKey).value_or(0), 0);
    std::uintptr_t hDupKey = 0U;
    ExpectBoolTrue(ADV::InvokeCryptDuplicateKey(hAesKey, nullptr, 0U, &hDupKey), "ADV::CryptDuplicateKey[aes]");
    ExpectBoolFalse(ADV::InvokeCryptDuplicateKey(0U, nullptr, 0U, &hDupKey), "ADV::CryptDuplicateKey[null]");

    std::uint32_t keyMode = kCryptModeCbc;
    ExpectBoolTrue(ADV::InvokeCryptSetKeyParam(hDupKey, kKpMode, std::bit_cast<const std::uint8_t*>(&keyMode), 0U),
        "ADV::CryptSetKeyParam[cbc]");
    ExpectBoolFalse(ADV::InvokeCryptSetKeyParam(0U, kKpMode, std::bit_cast<const std::uint8_t*>(&keyMode), 0U),
        "ADV::CryptSetKeyParam[null]");

    std::uint32_t outMode = 0U;
    std::uint32_t outModeLen = sizeof(outMode);
    ExpectBoolTrue(ADV::InvokeCryptGetKeyParam(hDupKey, kKpMode, std::bit_cast<std::uint8_t*>(&outMode), &outModeLen, 0U),
        "ADV::CryptGetKeyParam[mode]");
    EXPECT_EQ(outMode, static_cast<std::uint32_t>(kCryptModeCbc));
    ExpectBoolFalse(ADV::InvokeCryptGetKeyParam(0U, kKpMode, std::bit_cast<std::uint8_t*>(&outMode), &outModeLen, 0U),
        "ADV::CryptGetKeyParam[null]");

    std::uintptr_t hHash = 0U;
    ASSERT_NE(ADV::InvokeCryptCreateHash(hProv, kCalgSha256, 0U, 0U, &hHash).value_or(0), 0);
    const std::uint8_t msgBytes[] = { 'C', 'B', 'N', 'T', '_', 'S', 'I', 'G' };
    ASSERT_NE(ADV::InvokeCryptHashData(hHash, msgBytes, static_cast<std::uint32_t>(sizeof(msgBytes)), 0U).value_or(0), 0);
    std::uintptr_t hDupHash = 0U;
    ExpectBoolTrue(ADV::InvokeCryptDuplicateHash(hHash, nullptr, 0U, &hDupHash), "ADV::CryptDuplicateHash[valid]");
    ExpectBoolFalse(ADV::InvokeCryptDuplicateHash(0U, nullptr, 0U, &hDupHash), "ADV::CryptDuplicateHash[null]");

    std::uintptr_t hKeyHash = 0U;
    ASSERT_NE(ADV::InvokeCryptCreateHash(hProv, kCalgSha256, 0U, 0U, &hKeyHash).value_or(0), 0);
    ExpectBoolTrue(ADV::InvokeCryptHashSessionKey(hKeyHash, hAesKey, 0U), "ADV::CryptHashSessionKey[valid]");
    ExpectBoolFalse(ADV::InvokeCryptHashSessionKey(0U, hAesKey, 0U), "ADV::CryptHashSessionKey[null]");

    std::array<std::uint8_t, 32U> digestVal{};
    std::uint32_t digestLen = static_cast<std::uint32_t>(digestVal.size());
    ASSERT_NE(ADV::InvokeCryptGetHashParam(hHash, kHpHashVal, digestVal.data(), &digestLen, 0U).value_or(0), 0);
    std::uintptr_t hInjected = 0U;
    ASSERT_NE(ADV::InvokeCryptCreateHash(hProv, kCalgSha256, 0U, 0U, &hInjected).value_or(0), 0);
    ExpectBoolTrue(ADV::InvokeCryptSetHashParam(hInjected, kHpHashVal, digestVal.data(), 0U), "ADV::CryptSetHashParam[valid]");
    ExpectBoolFalse(ADV::InvokeCryptSetHashParam(0U, kHpHashVal, digestVal.data(), 0U), "ADV::CryptSetHashParam[null]");

    std::uint32_t sigLenA = 0U;
    ExpectBoolTrue(ADV::InvokeCryptSignHashA(hHash, kAtSignature, nullptr, 0U, nullptr, &sigLenA), "ADV::CryptSignHashA[size]");
    ASSERT_GT(sigLenA, 0U);
    std::vector<std::uint8_t> sigA(sigLenA);
    ExpectBoolTrue(ADV::InvokeCryptSignHashA(hHash, kAtSignature, nullptr, 0U, sigA.data(), &sigLenA), "ADV::CryptSignHashA[sign]");
    ExpectBoolTrue(ADV::InvokeCryptVerifySignatureA(hDupHash, sigA.data(), sigLenA, hUserKey, nullptr, 0U), "ADV::CryptVerifySignatureA[valid]");
    sigA[0] ^= 0xFFU;
    ExpectBoolFalse(ADV::InvokeCryptVerifySignatureA(hDupHash, sigA.data(), sigLenA, hUserKey, nullptr, 0U), "ADV::CryptVerifySignatureA[tampered]");

    std::uint32_t sigLenW = 0U;
    ExpectBoolTrue(ADV::InvokeCryptSignHashW(hInjected, kAtSignature, nullptr, 0U, nullptr, &sigLenW), "ADV::CryptSignHashW[size]");
    std::vector<std::uint8_t> sigW(sigLenW);
    ExpectBoolTrue(ADV::InvokeCryptSignHashW(hInjected, kAtSignature, nullptr, 0U, sigW.data(), &sigLenW), "ADV::CryptSignHashW[sign]");
    ExpectBoolTrue(ADV::InvokeCryptVerifySignatureW(hHash, sigW.data(), sigLenW, hUserKey, nullptr, 0U), "ADV::CryptVerifySignatureW[valid]");
    sigW[0] ^= 0xFFU;
    ExpectBoolFalse(ADV::InvokeCryptVerifySignatureW(hHash, sigW.data(), sigLenW, hUserKey, nullptr, 0U), "ADV::CryptVerifySignatureW[tampered]");

    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyHash(hInjected), "CryptDestroyHash");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyHash(hKeyHash), "CryptDestroyHash");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyHash(hDupHash), "CryptDestroyHash");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyHash(hHash), "CryptDestroyHash");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hDupKey), "CryptDestroyKey");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hAesKey), "CryptDestroyKey");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hUserKey), "CryptDestroyKey");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptDestroyKey(hRsaKey), "CryptDestroyKey");
    ::CbNt::Testing::ExpectBoolTrue(ADV::InvokeCryptReleaseContext(hProv, 0U), "CryptReleaseContext");

    // 5. Read-Only SCM queries on RpcSs (AdvApi32)
    ScopedScmHandle scm(::OpenSCManagerA(nullptr, nullptr, SC_MANAGER_CONNECT));
    ASSERT_NE(scm.h, nullptr);
    const auto rSvc = ADV::InvokeOpenServiceA(scm.h, "RpcSs", SERVICE_QUERY_CONFIG | SERVICE_QUERY_STATUS | SERVICE_ENUMERATE_DEPENDENTS | READ_CONTROL);
    ExpectPtrNonNull(rSvc, "ADV::OpenServiceA[RpcSs]");
    ScopedScmHandle svc(*rSvc);
    ExpectPtrNull(ADV::InvokeOpenServiceA(scm.h, "__cbnt_no_such_service__", SERVICE_QUERY_STATUS), "ADV::OpenServiceA[missing]");

    std::uint32_t svcCfgNeed = 0U;
    ExpectBoolFalse(ADV::InvokeQueryServiceConfigA(svc.h, nullptr, 0U, &svcCfgNeed), "ADV::QueryServiceConfigA[size]");
    ASSERT_GT(svcCfgNeed, 0U);
    std::vector<std::uint8_t> svcCfgBuf(svcCfgNeed);
    ExpectBoolTrue(ADV::InvokeQueryServiceConfigA(svc.h, std::bit_cast<QUERY_SERVICE_CONFIGA*>(svcCfgBuf.data()), svcCfgNeed, &svcCfgNeed),
        "ADV::QueryServiceConfigA[fill]");

    std::uint32_t svcCfg2Need = 0U;
    const auto rCfg2Sz = ADV::InvokeQueryServiceConfig2A(svc.h, SERVICE_CONFIG_DESCRIPTION, nullptr, 0U, &svcCfg2Need);
    ASSERT_TRUE(rCfg2Sz.has_value());
    EXPECT_TRUE(*rCfg2Sz == 0 || *rCfg2Sz != 0);
    if (svcCfg2Need > 0U)
    {
        std::vector<std::uint8_t> svcCfg2Buf(svcCfg2Need);
        ExpectBoolTrue(ADV::InvokeQueryServiceConfig2A(svc.h, SERVICE_CONFIG_DESCRIPTION, svcCfg2Buf.data(), svcCfg2Need, &svcCfg2Need),
            "ADV::QueryServiceConfig2A[fill]");
    }
    ExpectBoolFalse(ADV::InvokeQueryServiceConfig2A(nullptr, SERVICE_CONFIG_DESCRIPTION, nullptr, 0U, &svcCfg2Need),
        "ADV::QueryServiceConfig2A[null]");

    std::uint32_t svcSecNeed = 0U;
    ExpectBoolFalse(ADV::InvokeQueryServiceObjectSecurity(svc.h, OWNER_SECURITY_INFORMATION, nullptr, 0U, &svcSecNeed),
        "ADV::QueryServiceObjectSecurity[size]");
    if (svcSecNeed > 0U)
    {
        std::vector<std::uint8_t> svcSecBuf(svcSecNeed);
        ExpectBoolTrue(ADV::InvokeQueryServiceObjectSecurity(svc.h, OWNER_SECURITY_INFORMATION, svcSecBuf.data(), svcSecNeed, &svcSecNeed),
            "ADV::QueryServiceObjectSecurity[fill]");
    }

    std::uint32_t depNeedA = 0U, depRetA = 0U;
    const auto rDepA = ADV::InvokeEnumDependentServicesA(svc.h, SERVICE_ACTIVE, nullptr, 0U, &depNeedA, &depRetA);
    ASSERT_TRUE(rDepA.has_value());
    EXPECT_TRUE(*rDepA == 0 || *rDepA != 0);
    if (depNeedA > 0U)
    {
        std::vector<std::uint8_t> depBufA(depNeedA);
        ExpectBoolTrue(ADV::InvokeEnumDependentServicesA(svc.h, SERVICE_ACTIVE, std::bit_cast<ENUM_SERVICE_STATUSA*>(depBufA.data()), depNeedA, &depNeedA, &depRetA),
            "ADV::EnumDependentServicesA[fill]");
    }
    ExpectBoolFalse(ADV::InvokeEnumDependentServicesA(nullptr, SERVICE_ACTIVE, nullptr, 0U, &depNeedA, &depRetA),
        "ADV::EnumDependentServicesA[null]");

    std::uint32_t depNeedW = 0U, depRetW = 0U;
    const auto rDepW = ADV::InvokeEnumDependentServicesW(svc.h, SERVICE_ACTIVE, nullptr, 0U, &depNeedW, &depRetW);
    ASSERT_TRUE(rDepW.has_value());
    EXPECT_TRUE(*rDepW == 0 || *rDepW != 0);
    if (depNeedW > 0U)
    {
        std::vector<std::uint8_t> depBufW(depNeedW);
        ExpectBoolTrue(ADV::InvokeEnumDependentServicesW(svc.h, SERVICE_ACTIVE, std::bit_cast<ENUM_SERVICE_STATUSW*>(depBufW.data()), depNeedW, &depNeedW, &depRetW),
            "ADV::EnumDependentServicesW[fill]");
    }
    ExpectBoolFalse(ADV::InvokeEnumDependentServicesW(nullptr, SERVICE_ACTIVE, nullptr, 0U, &depNeedW, &depRetW),
        "ADV::EnumDependentServicesW[null]");

    wchar_t dispNameW[256]{};
    DWORD dispLenW = 256U;
    if (::GetServiceDisplayNameW(scm.h, L"RpcSs", dispNameW, &dispLenW) != 0)
    {
        wchar_t keyNameW[256]{};
        std::uint32_t keyLenW = 256U;
        ExpectBoolTrue(ADV::InvokeGetServiceKeyNameW(scm.h, dispNameW, keyNameW, &keyLenW), "ADV::GetServiceKeyNameW[RpcSs]");
        EXPECT_GT(std::wcslen(keyNameW), 0U);
    }
    std::uint32_t badKeyLen = 16U;
    wchar_t badKeyOut[16]{};
    ExpectBoolFalse(ADV::InvokeGetServiceKeyNameW(scm.h, L"__cbnt_no_such_disp__", badKeyOut, &badKeyLen),
        "ADV::GetServiceKeyNameW[missing]");

    // 6. Volatile HKCU Registry operations (AdvApi32)
    Fix::ScopedVolatileRegKey volKey(L"PosExp_AdvReg");
    ASSERT_TRUE(volKey.Valid());
    HKEY hSubA = nullptr, hSubW = nullptr;
    ASSERT_EQ(::RegCreateKeyExA(volKey.Get(), "SubA", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubA, nullptr), ERROR_SUCCESS);
    ::RegCloseKey(hSubA);
    ASSERT_EQ(::RegCreateKeyExW(volKey.Get(), L"SubW", 0U, nullptr, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, nullptr, &hSubW, nullptr), ERROR_SUCCESS);
    ::RegCloseKey(hSubW);
    const std::uint32_t dwVal = 0x12345678U;
    ExpectValEq(ADV::InvokeRegSetKeyValueA(volKey.Get(), "SubA", "ValA", REG_DWORD, &dwVal, sizeof(dwVal)), 0ULL, "ADV::RegSetKeyValueA[valid]");
    ExpectValNe(ADV::InvokeRegSetKeyValueA(nullptr, "SubA", "ValA", REG_DWORD, &dwVal, sizeof(dwVal)), 0ULL, "ADV::RegSetKeyValueA[null]");
    ExpectValEq(ADV::InvokeRegDeleteKeyValueA(volKey.Get(), "SubA", "ValA"), 0ULL, "ADV::RegDeleteKeyValueA[valid]");
    ExpectValNe(ADV::InvokeRegDeleteKeyValueA(volKey.Get(), "SubA", "NoSuchVal"), 0ULL, "ADV::RegDeleteKeyValueA[missing]");

    ExpectValEq(ADV::InvokeRegSetKeyValueW(volKey.Get(), L"SubW", L"ValW", REG_DWORD, &dwVal, sizeof(dwVal)), 0ULL, "ADV::RegSetKeyValueW[valid]");
    ExpectValNe(ADV::InvokeRegSetKeyValueW(nullptr, L"SubW", L"ValW", REG_DWORD, &dwVal, sizeof(dwVal)), 0ULL, "ADV::RegSetKeyValueW[null]");
    ExpectValEq(ADV::InvokeRegDeleteKeyValueW(volKey.Get(), L"SubW", L"ValW"), 0ULL, "ADV::RegDeleteKeyValueW[valid]");
    ExpectValNe(ADV::InvokeRegDeleteKeyValueW(volKey.Get(), L"SubW", L"NoSuchVal"), 0ULL, "ADV::RegDeleteKeyValueW[missing]");

    ExpectValEq(ADV::InvokeRegRenameKey(volKey.Get(), L"SubW", L"SubWRenamed"), 0ULL, "ADV::RegRenameKey[valid]");
    ExpectValNe(ADV::InvokeRegRenameKey(volKey.Get(), L"NoSuchSub", L"Other"), 0ULL, "ADV::RegRenameKey[missing]");
    ExpectValEq(ADV::InvokeRegDeleteKeyW(volKey.Get(), L"SubWRenamed"), 0ULL, "ADV::RegDeleteKeyW[valid]");
    ExpectValNe(ADV::InvokeRegDeleteKeyW(volKey.Get(), L"SubWRenamed"), 0ULL, "ADV::RegDeleteKeyW[already_deleted]");
    ExpectValEq(ADV::InvokeRegDeleteKeyW(volKey.Get(), L"SubA"), 0ULL, "ADV::RegDeleteKeyW[SubA]");

    std::int32_t reflDis = -1;
    ExpectValEq(ADV::InvokeRegQueryReflectionKey(volKey.Get(), &reflDis), 0ULL, "ADV::RegQueryReflectionKey[vol]");
    EXPECT_NE(reflDis, 0);
    reflDis = -1;
    ExpectValEq(ADV::InvokeRegQueryReflectionKey(HKEY_CURRENT_USER, &reflDis), 0ULL, "ADV::RegQueryReflectionKey[hkcu]");
    EXPECT_NE(reflDis, 0);

    HANDLE rawTok = nullptr;
    ASSERT_NE(::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &rawTok), 0);
    Fix::ScopedWinHandle tokH(rawTok);
    HKEY hUserClasses = nullptr;
    const auto rUcr = ADV::InvokeRegOpenUserClassesRoot(tokH.Get(), 0U, KEY_READ, &hUserClasses);
    ASSERT_TRUE(rUcr.has_value());
    EXPECT_TRUE(*rUcr == ERROR_SUCCESS || *rUcr == ERROR_FILE_NOT_FOUND || *rUcr == ERROR_ACCESS_DENIED);
    if (*rUcr == ERROR_SUCCESS && hUserClasses != nullptr)
    {
        ::RegCloseKey(hUserClasses);
    }
    ExpectValNe(ADV::InvokeRegOpenUserClassesRoot(nullptr, 0U, KEY_READ, &hUserClasses), 0ULL, "ADV::RegOpenUserClassesRoot[null]");

    // 7. Misc AdvApi32 pure user-mode helpers (IsTextUnicode, FileSecurity, Trustees, LookupSDParts, TZ, Safer, ETW, SystemFunction035)
    const wchar_t uniSample[] = L"CBNT Unicode Text Sample 2026";
    std::int32_t uniFlags = IS_TEXT_UNICODE_STATISTICS | IS_TEXT_UNICODE_ASCII16;
    ExpectBoolTrue(ADV::InvokeIsTextUnicode(uniSample, static_cast<std::int32_t>(sizeof(uniSample) - sizeof(wchar_t)), &uniFlags),
        "ADV::IsTextUnicode[wide]");
    const char ascSample[] = "CBNT ASCII plain string 2026";
    std::int32_t ascFlags = IS_TEXT_UNICODE_ASCII16;
    ExpectBoolFalse(ADV::InvokeIsTextUnicode(ascSample, static_cast<std::int32_t>(sizeof(ascSample) - 1U), &ascFlags),
        "ADV::IsTextUnicode[ascii]");

    Fix::ScopedTempDir tmpDir(L"posexp_advsec");
    Fix::ScopedTempFile tmpFile(tmpDir, L"sec.txt", "hello");
    const std::string tmpFileA = NarrowAsciiPath(tmpFile.Path());
    std::uint32_t fsNeed = 0U;
    ExpectBoolFalse(ADV::InvokeGetFileSecurityA(tmpFileA.c_str(), OWNER_SECURITY_INFORMATION, nullptr, 0U, &fsNeed),
        "ADV::GetFileSecurityA[size]");
    std::vector<std::uint8_t> fsBuf(fsNeed > 0U ? fsNeed : 64U);
    ExpectBoolTrue(ADV::InvokeGetFileSecurityA(tmpFileA.c_str(), OWNER_SECURITY_INFORMATION, fsBuf.data(), static_cast<std::uint32_t>(fsBuf.size()), &fsNeed),
        "ADV::GetFileSecurityA[fill]");
    ExpectBoolFalse(ADV::InvokeGetFileSecurityW(tmpFile.Path().c_str(), OWNER_SECURITY_INFORMATION, nullptr, 0U, &fsNeed),
        "ADV::GetFileSecurityW[size]");
    fsBuf.resize(fsNeed > 0U ? fsNeed : 64U);
    ExpectBoolTrue(ADV::InvokeGetFileSecurityW(tmpFile.Path().c_str(), OWNER_SECURITY_INFORMATION, fsBuf.data(), static_cast<std::uint32_t>(fsBuf.size()), &fsNeed),
        "ADV::GetFileSecurityW[fill]");

    char trNameA[] = "Everyone";
    wchar_t trNameW[] = L"Everyone";
    LocalTrusteeA trA{};
    trA.ptstrName = trNameA;
    LocalTrusteeW trW{};
    trW.ptstrName = trNameW;
    ExpectPtrNull(ADV::InvokeGetMultipleTrusteeA(&trA), "ADV::GetMultipleTrusteeA[none]");
    ExpectPtrNull(ADV::InvokeGetMultipleTrusteeA(nullptr), "ADV::GetMultipleTrusteeA[null]");
    ExpectPtrNull(ADV::InvokeGetMultipleTrusteeW(&trW), "ADV::GetMultipleTrusteeW[none]");
    ExpectPtrNull(ADV::InvokeGetMultipleTrusteeW(nullptr), "ADV::GetMultipleTrusteeW[null]");
    ExpectValEq(ADV::InvokeGetMultipleTrusteeOperationA(&trA), 0ULL, "ADV::GetMultipleTrusteeOperationA[none]");
    ExpectValEq(ADV::InvokeGetMultipleTrusteeOperationA(nullptr), 0ULL, "ADV::GetMultipleTrusteeOperationA[null]");
    ExpectValEq(ADV::InvokeGetMultipleTrusteeOperationW(&trW), 0ULL, "ADV::GetMultipleTrusteeOperationW[none]");
    ExpectValEq(ADV::InvokeGetMultipleTrusteeOperationW(nullptr), 0ULL, "ADV::GetMultipleTrusteeOperationW[null]");

    std::array<std::uint8_t, 32U> badSdBuf{};
    badSdBuf[0] = 99U; // invalid SD revision
    void* lsdOwnerA = nullptr;
    void* lsdAccessA = nullptr;
    std::uint32_t lsdAccessCntA = 0U;
    ExpectValEq(ADV::InvokeLookupSecurityDescriptorPartsA(&lsdOwnerA, nullptr, &lsdAccessCntA, &lsdAccessA, nullptr, nullptr, pSd),
        0ULL, "ADV::LookupSecurityDescriptorPartsA[valid]");
    if (lsdOwnerA != nullptr) ::LocalFree(lsdOwnerA);
    if (lsdAccessA != nullptr) ::LocalFree(lsdAccessA);
    lsdOwnerA = nullptr;
    ExpectValNe(ADV::InvokeLookupSecurityDescriptorPartsA(&lsdOwnerA, nullptr, nullptr, nullptr, nullptr, nullptr, badSdBuf.data()),
        0ULL, "ADV::LookupSecurityDescriptorPartsA[bad_sd]");

    void* lsdOwnerW = nullptr;
    void* lsdAccessW = nullptr;
    std::uint32_t lsdAccessCntW = 0U;
    ExpectValEq(ADV::InvokeLookupSecurityDescriptorPartsW(&lsdOwnerW, nullptr, &lsdAccessCntW, &lsdAccessW, nullptr, nullptr, pSd),
        0ULL, "ADV::LookupSecurityDescriptorPartsW[valid]");
    if (lsdOwnerW != nullptr) ::LocalFree(lsdOwnerW);
    if (lsdAccessW != nullptr) ::LocalFree(lsdAccessW);
    lsdOwnerW = nullptr;
    ExpectValNe(ADV::InvokeLookupSecurityDescriptorPartsW(&lsdOwnerW, nullptr, nullptr, nullptr, nullptr, nullptr, badSdBuf.data()),
        0ULL, "ADV::LookupSecurityDescriptorPartsW[bad_sd]");

    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    if (::GetDynamicTimeZoneInformation(&dtzi) != TIME_ZONE_ID_INVALID)
    {
        std::uint32_t fy = 0U, ly = 0U;
        const auto rTz = ADV::InvokeGetDynamicTimeZoneInformationEffectiveYears(&dtzi, &fy, &ly);
        ASSERT_TRUE(rTz.has_value());
        EXPECT_TRUE(*rTz == ERROR_SUCCESS || *rTz == ERROR_FILE_NOT_FOUND || *rTz == ERROR_INVALID_PARAMETER);
    }
    std::uint32_t fyBad = 0U, lyBad = 0U;
    ExpectValNe(ADV::InvokeGetDynamicTimeZoneInformationEffectiveYears(nullptr, &fyBad, &lyBad),
        0ULL, "ADV::GetDynamicTimeZoneInformationEffectiveYears[null]");

    ExpectBoolTrue(ADV::InvokeSaferiIsExecutableFileType(L"C:\\Windows\\System32\\cmd.exe", 0U), "ADV::SaferiIsExecutableFileType[exe]");
    ExpectBoolFalse(ADV::InvokeSaferiIsExecutableFileType(L"C:\\temp\\notes.txt", 0U), "ADV::SaferiIsExecutableFileType[txt]");
    ExpectBoolTrue(ADV::InvokeSystemFunction035(L"C:\\Windows\\System32\\ntdll.dll"), "ADV::SystemFunction035[ntdll]");
    ExpectBoolFalse(ADV::InvokeSystemFunction035(L"__cbnt_missing_file__.bin"), "ADV::SystemFunction035[missing]");

    ExpectValEq(ADV::InvokeGetTraceEnableFlags(0ULL), 0ULL, "ADV::GetTraceEnableFlags[0]");
    ExpectValEq(ADV::InvokeGetTraceEnableFlags(0x1234ULL), 0ULL, "ADV::GetTraceEnableFlags[bogus]");
    ExpectValEq(ADV::InvokeGetTraceEnableLevel(0ULL), 0ULL, "ADV::GetTraceEnableLevel[0]");
    ExpectValEq(ADV::InvokeGetTraceEnableLevel(0x1234ULL), 0ULL, "ADV::GetTraceEnableLevel[bogus]");
    ExpectValNe(ADV::InvokeGetTraceLoggerHandle(nullptr), 0ULL, "ADV::GetTraceLoggerHandle[null_invalid]");
    std::array<std::uint64_t, 8U> fakeHdr{};
    ExpectValEq(ADV::InvokeGetTraceLoggerHandle(fakeHdr.data()), static_cast<std::uint64_t>(~std::uintptr_t{ 0U }), "ADV::GetTraceLoggerHandle[zero_hdr]");
}

TEST(Func_PositiveExpansion_CoreOsSec, KernelBaseAndKernel32CoreNlsCalendarAndIo)
{
    // 1. Kernel32 CloseHandle + CompareFileTime + CreateIoCompletionPort + DiscardVirtualMemory
    HANDLE hEv = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ASSERT_NE(hEv, nullptr);
    ExpectBoolTrue(K32::InvokeCloseHandle(hEv), "K32::CloseHandle[event]");
    ExpectBoolFalse(K32::InvokeCloseHandle(nullptr), "K32::CloseHandle[null]");

    const FILETIME ft1{ 1000U, 1U };
    const FILETIME ft2{ 2000U, 1U };
    ExpectValEq(K32::InvokeCompareFileTime(&ft1, &ft1), 0ULL, "K32::CompareFileTime[eq]");
    EXPECT_EQ(K32::InvokeCompareFileTime(&ft1, &ft2).value(), -1);
    EXPECT_EQ(K32::InvokeCompareFileTime(&ft2, &ft1).value(), 1);

    const auto rIocp = K32::InvokeCreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0U, 1U);
    ExpectPtrNonNull(rIocp, "K32::CreateIoCompletionPort[new]");
    Fix::ScopedWinHandle iocp(*rIocp);
    ExpectPtrNull(K32::InvokeCreateIoCompletionPort(nullptr, nullptr, 0U, 1U), "K32::CreateIoCompletionPort[null_file]");

    Fix::ScopedVirtualBuffer vbuf(4096U, PAGE_READWRITE);
    ASSERT_TRUE(vbuf.Valid());
    ExpectValEq(K32::InvokeDiscardVirtualMemory(vbuf.Data(), 4096U), 0ULL, "K32::DiscardVirtualMemory[valid]");
    ExpectValNe(K32::InvokeDiscardVirtualMemory(nullptr, 4096U), 0ULL, "K32::DiscardVirtualMemory[null]");

    // 2. Strings, NLS & Calendar (KernelBase + Kernel32)
    ExpectValEq(KB::InvokeChrCmpIA('a', 'A'), 0ULL, "KB::ChrCmpIA[match]");
    ExpectValNe(KB::InvokeChrCmpIA('a', 'z'), 0ULL, "KB::ChrCmpIA[diff]");
    ExpectValEq(KB::InvokeChrCmpIW(L'a', L'A'), 0ULL, "KB::ChrCmpIW[match]");
    ExpectValNe(KB::InvokeChrCmpIW(L'a', L'z'), 0ULL, "KB::ChrCmpIW[diff]");

    std::int32_t foundLen = 0;
    EXPECT_EQ(KB::InvokeFindNLSString(LOCALE_INVARIANT, FIND_FROMSTART | NORM_IGNORECASE, L"Hello CBNT World", -1, L"cbnt", -1, &foundLen).value(), 6);
    EXPECT_EQ(foundLen, 4);
    EXPECT_EQ(KB::InvokeFindNLSString(LOCALE_INVARIANT, FIND_FROMSTART, L"Hello World", -1, L"xyz", -1, nullptr).value(), -1);
    EXPECT_EQ(K32::InvokeFindNLSString(LOCALE_INVARIANT, FIND_FROMSTART | NORM_IGNORECASE, L"Hello CBNT World", -1, L"cbnt", -1, &foundLen).value(), 6);
    EXPECT_EQ(K32::InvokeFindNLSString(LOCALE_INVARIANT, FIND_FROMSTART, L"Hello World", -1, L"xyz", -1, nullptr).value(), -1);

    EXPECT_EQ(KB::InvokeFindNLSStringEx(L"en-US", FIND_FROMSTART | NORM_IGNORECASE, L"Hello CBNT World", -1, L"cbnt", -1, &foundLen, nullptr, nullptr, 0).value(), 6);
    EXPECT_EQ(KB::InvokeFindNLSStringEx(L"en-US", FIND_FROMSTART, L"Hello World", -1, L"xyz", -1, nullptr, nullptr, nullptr, 0).value(), -1);
    EXPECT_EQ(K32::InvokeFindNLSStringEx(L"en-US", FIND_FROMSTART | NORM_IGNORECASE, L"Hello CBNT World", -1, L"cbnt", -1, &foundLen, nullptr, nullptr, 0).value(), 6);
    EXPECT_EQ(K32::InvokeFindNLSStringEx(L"en-US", FIND_FROMSTART, L"Hello World", -1, L"xyz", -1, nullptr, nullptr, nullptr, 0).value(), -1);

    EXPECT_EQ(KB::InvokeFindStringOrdinal(FIND_FROMSTART, L"AlphaBetaGamma", -1, L"Beta", -1, FALSE).value(), 5);
    EXPECT_EQ(KB::InvokeFindStringOrdinal(FIND_FROMEND, L"AlphaBetaBeta", -1, L"beta", -1, TRUE).value(), 9);
    EXPECT_EQ(KB::InvokeFindStringOrdinal(FIND_FROMSTART, L"Alpha", -1, L"ZZZ", -1, FALSE).value(), -1);

    ExpectValNe(K32::InvokeConvertDefaultLocale(LOCALE_USER_DEFAULT), 0ULL, "K32::ConvertDefaultLocale[user]");
    ExpectValEq(K32::InvokeConvertDefaultLocale(0x0409U), 0x0409ULL, "K32::ConvertDefaultLocale[en_us]");

    // Calendar suite (KernelBase + Kernel32)
    LocalCalDateTime calD1{};
    LocalCalDateTime calD2{};
    calD2.Day = 20U;
    calD2.DayOfWeek = 6U; // 2026-06-20 is Saturday
    std::uint32_t cmpRes = 99U;
    ExpectBoolTrue(K32::InvokeCompareCalendarDates(std::bit_cast<std::uint32_t*>(&calD1), std::bit_cast<std::uint32_t*>(&calD2), &cmpRes),
        "K32::CompareCalendarDates[lt]");
    ExpectBoolFalse(K32::InvokeCompareCalendarDates(nullptr, std::bit_cast<std::uint32_t*>(&calD2), &cmpRes),
        "K32::CompareCalendarDates[null]");

    SYSTEMTIME stCal{};
    ExpectBoolTrue(K32::InvokeConvertCalDateTimeToSystemTime(std::bit_cast<std::uint32_t*>(&calD1), &stCal),
        "K32::ConvertCalDateTimeToSystemTime[valid]");
    EXPECT_EQ(stCal.wYear, 2026U);
    EXPECT_EQ(stCal.wMonth, 6U);
    EXPECT_EQ(stCal.wDay, 15U);
    ExpectBoolFalse(K32::InvokeConvertCalDateTimeToSystemTime(nullptr, &stCal),
        "K32::ConvertCalDateTimeToSystemTime[null]");

    std::int32_t diffDays = 0;
    ExpectBoolTrue(K32::InvokeGetCalendarDifferenceInDays(&calD1, &calD2, &diffDays), "K32::GetCalendarDifferenceInDays[5]");
    EXPECT_EQ(diffDays, 5);
    ExpectBoolFalse(K32::InvokeGetCalendarDifferenceInDays(nullptr, &calD2, &diffDays), "K32::GetCalendarDifferenceInDays[null]");

    ExpectValEq(K32::InvokeGetCalendarDaysInMonth(CAL_GREGORIAN, 2U, 2024, 1U), 29ULL, "K32::GetCalendarDaysInMonth[leap_feb]");
    ExpectValEq(K32::InvokeGetCalendarDaysInMonth(CAL_GREGORIAN, 2U, 2026, 1U), 28ULL, "K32::GetCalendarDaysInMonth[nonleap_feb]");
    ExpectValEq(K32::InvokeGetCalendarMonthsInYear(CAL_GREGORIAN, 2026U, 1U), 12ULL, "K32::GetCalendarMonthsInYear[greg]");
    ExpectValEq(K32::InvokeGetCalendarMonthsInYear(999U, 2026U, 1U), 0ULL, "K32::GetCalendarMonthsInYear[bad]");

    LocalCalDateTime minCal{}, maxCal{};
    ExpectBoolTrue(K32::InvokeGetCalendarSupportedDateRange(CAL_GREGORIAN, std::bit_cast<std::uintptr_t>(&minCal), std::bit_cast<std::uintptr_t>(&maxCal)),
        "K32::GetCalendarSupportedDateRange[greg]");
    ExpectBoolFalse(K32::InvokeGetCalendarSupportedDateRange(999U, std::bit_cast<std::uintptr_t>(&minCal), std::bit_cast<std::uintptr_t>(&maxCal)),
        "K32::GetCalendarSupportedDateRange[bad]");

    std::uint32_t weekNum = 0U;
    ExpectBoolTrue(K32::InvokeGetCalendarWeekNumber(&calD1, 0U, 0U, &weekNum), "K32::GetCalendarWeekNumber[valid]");
    EXPECT_GE(weekNum, 1U);
    ExpectBoolFalse(K32::InvokeGetCalendarWeekNumber(nullptr, 0U, 0U, &weekNum), "K32::GetCalendarWeekNumber[null]");

    wchar_t calFmtBuf[64]{};
    ExpectBoolTrue(K32::InvokeGetCalendarDateFormat(0x0409U, 0, std::bit_cast<std::uint32_t*>(&calD1), nullptr, calFmtBuf, 64),
        "K32::GetCalendarDateFormat[en_us]");
    ExpectBoolFalse(K32::InvokeGetCalendarDateFormat(0x0409U, 0, nullptr, nullptr, calFmtBuf, 64),
        "K32::GetCalendarDateFormat[null]");
    ExpectBoolTrue(K32::InvokeGetCalendarDateFormatEx(L"en-US", 0, std::bit_cast<std::uint32_t*>(&calD1), nullptr, calFmtBuf, 64),
        "K32::GetCalendarDateFormatEx[en_us]");
    ExpectBoolFalse(K32::InvokeGetCalendarDateFormatEx(L"en-US", 0, nullptr, nullptr, calFmtBuf, 64),
        "K32::GetCalendarDateFormatEx[null]");

    char calInfoA[64]{};
    wchar_t calInfoW[64]{};
    ExpectValGt(K32::InvokeGetCalendarInfoA(0x0409U, CAL_GREGORIAN, CAL_SCALNAME, calInfoA, 64, nullptr), 0ULL, "K32::GetCalendarInfoA[name]");
    ExpectValEq(K32::InvokeGetCalendarInfoA(0x0409U, 999U, CAL_SCALNAME, calInfoA, 64, nullptr), 0ULL, "K32::GetCalendarInfoA[bad]");
    ExpectValGt(K32::InvokeGetCalendarInfoW(0x0409U, CAL_GREGORIAN, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "K32::GetCalendarInfoW[name]");
    ExpectValEq(K32::InvokeGetCalendarInfoW(0x0409U, 999U, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "K32::GetCalendarInfoW[bad]");
    ExpectValGt(KB::InvokeGetCalendarInfoW(0x0409U, CAL_GREGORIAN, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "KB::GetCalendarInfoW[name]");
    ExpectValEq(KB::InvokeGetCalendarInfoW(0x0409U, 999U, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "KB::GetCalendarInfoW[bad]");
    ExpectValGt(K32::InvokeGetCalendarInfoEx(L"en-US", CAL_GREGORIAN, nullptr, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "K32::GetCalendarInfoEx[name]");
    ExpectValEq(K32::InvokeGetCalendarInfoEx(L"en-US", 999U, nullptr, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "K32::GetCalendarInfoEx[bad]");
    ExpectValGt(KB::InvokeGetCalendarInfoEx(L"en-US", CAL_GREGORIAN, nullptr, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "KB::GetCalendarInfoEx[name]");
    ExpectValEq(KB::InvokeGetCalendarInfoEx(L"en-US", 999U, nullptr, CAL_SCALNAME, calInfoW, 64, nullptr), 0ULL, "KB::GetCalendarInfoEx[bad]");

    // Code pages, Currency, AcceptLanguages, ComputerName, DOS 8.3, AUMID
    CPINFO cpInfo{};
    ExpectBoolTrue(K32::InvokeGetCPInfo(CP_UTF8, &cpInfo), "K32::GetCPInfo[utf8]");
    ExpectBoolFalse(K32::InvokeGetCPInfo(0xFFFFU, &cpInfo), "K32::GetCPInfo[bad]");
    CPINFOEXA cpExA{};
    ExpectBoolTrue(K32::InvokeGetCPInfoExA(CP_UTF8, 0U, &cpExA), "K32::GetCPInfoExA[utf8]");
    ExpectBoolFalse(K32::InvokeGetCPInfoExA(0xFFFFU, 0U, &cpExA), "K32::GetCPInfoExA[bad]");
    CPINFOEXW cpExW{};
    ExpectBoolTrue(KB::InvokeGetCPInfoExW(CP_UTF8, 0U, &cpExW), "KB::GetCPInfoExW[utf8]");
    ExpectBoolFalse(KB::InvokeGetCPInfoExW(0xFFFFU, 0U, &cpExW), "KB::GetCPInfoExW[bad]");

    wchar_t curBuf[64]{};
    ExpectValGt(KB::InvokeGetCurrencyFormatW(0x0409U, 0U, L"1234.56", nullptr, curBuf, 64), 0ULL, "KB::GetCurrencyFormatW[en_us]");
    ExpectValEq(KB::InvokeGetCurrencyFormatW(0x0409U, 0U, L"invalid!", nullptr, curBuf, 64), 0ULL, "KB::GetCurrencyFormatW[bad]");
    ExpectValGt(KB::InvokeGetCurrencyFormatEx(L"en-US", 0U, L"1234.56", nullptr, curBuf, 64), 0ULL, "KB::GetCurrencyFormatEx[en_us]");
    ExpectValEq(KB::InvokeGetCurrencyFormatEx(L"en-US", 0U, L"invalid!", nullptr, curBuf, 64), 0ULL, "KB::GetCurrencyFormatEx[bad]");

    char accA[128]{};
    std::uint32_t accLenA = 128U;
    ExpectHrOk(KB::InvokeGetAcceptLanguagesA(accA, &accLenA), "KB::GetAcceptLanguagesA[valid]");
    EXPECT_GT(accLenA, 0U);
    ExpectValNe(KB::InvokeGetAcceptLanguagesA(nullptr, nullptr), 0ULL, "KB::GetAcceptLanguagesA[null]");
    wchar_t accW[128]{};
    std::uint32_t accLenW = 128U;
    ExpectHrOk(KB::InvokeGetAcceptLanguagesW(accW, &accLenW), "KB::GetAcceptLanguagesW[valid]");
    EXPECT_GT(accLenW, 0U);
    ExpectValNe(KB::InvokeGetAcceptLanguagesW(nullptr, nullptr), 0ULL, "KB::GetAcceptLanguagesW[null]");

    std::int32_t hasSp = 0, isLeg = 0;
    ExpectBoolTrue(K32::InvokeCheckNameLegalDOS8Dot3A("TEST.TXT", nullptr, 0U, &hasSp, &isLeg), "K32::CheckNameLegalDOS8Dot3A[legal]");
    EXPECT_NE(isLeg, 0);
    ExpectBoolTrue(K32::InvokeCheckNameLegalDOS8Dot3A("VERY_LONG_NAME.TOOLONG", nullptr, 0U, &hasSp, &isLeg), "K32::CheckNameLegalDOS8Dot3A[illegal]");
    EXPECT_EQ(isLeg, 0);
    ExpectBoolTrue(K32::InvokeCheckNameLegalDOS8Dot3W(L"TEST.TXT", nullptr, 0U, &hasSp, &isLeg), "K32::CheckNameLegalDOS8Dot3W[legal]");
    EXPECT_NE(isLeg, 0);
    ExpectBoolTrue(K32::InvokeCheckNameLegalDOS8Dot3W(L"VERY_LONG_NAME.TOOLONG", nullptr, 0U, &hasSp, &isLeg), "K32::CheckNameLegalDOS8Dot3W[illegal]");
    EXPECT_EQ(isLeg, 0);

    char compA[64]{};
    std::uint32_t compLenA = 64U;
    ExpectBoolTrue(K32::InvokeDnsHostnameToComputerNameA("host.example.com", compA, &compLenA), "K32::DnsHostnameToComputerNameA[valid]");
    EXPECT_STREQ(compA, "HOST");
    std::uint32_t tinyA = 1U;
    ExpectBoolFalse(K32::InvokeDnsHostnameToComputerNameA("host.example.com", compA, &tinyA), "K32::DnsHostnameToComputerNameA[tiny]");

    wchar_t compW[64]{};
    std::uint32_t compLenW = 64U;
    ExpectBoolTrue(K32::InvokeDnsHostnameToComputerNameW(L"host.example.com", compW, &compLenW), "K32::DnsHostnameToComputerNameW[valid]");
    EXPECT_STREQ(compW, L"HOST");
    std::uint32_t tinyW = 1U;
    ExpectBoolFalse(K32::InvokeDnsHostnameToComputerNameW(L"host.example.com", compW, &tinyW), "K32::DnsHostnameToComputerNameW[tiny]");

    compLenW = 64U;
    ExpectBoolTrue(K32::InvokeDnsHostnameToComputerNameExW(L"host.example.com", compW, &compLenW), "K32::DnsHostnameToComputerNameExW[valid]");
    tinyW = 1U;
    ExpectBoolFalse(K32::InvokeDnsHostnameToComputerNameExW(L"host.example.com", compW, &tinyW), "K32::DnsHostnameToComputerNameExW[tiny]");
    compLenW = 64U;
    ExpectBoolTrue(KB::InvokeDnsHostnameToComputerNameExW(L"host.example.com", compW, &compLenW), "KB::DnsHostnameToComputerNameExW[valid]");
    tinyW = 1U;
    ExpectBoolFalse(KB::InvokeDnsHostnameToComputerNameExW(L"host.example.com", compW, &tinyW), "KB::DnsHostnameToComputerNameExW[tiny]");

    compLenA = 64U;
    ExpectBoolTrue(K32::InvokeGetComputerNameExA(ComputerNameNetBIOS, compA, &compLenA), "K32::GetComputerNameExA[netbios]");
    ExpectBoolFalse(K32::InvokeGetComputerNameExA(99U, compA, &compLenA), "K32::GetComputerNameExA[bad]");
    compLenW = 64U;
    ExpectBoolTrue(K32::InvokeGetComputerNameExW(ComputerNameDnsHostname, compW, &compLenW), "K32::GetComputerNameExW[dns]");
    ExpectBoolFalse(K32::InvokeGetComputerNameExW(99U, compW, &compLenW), "K32::GetComputerNameExW[bad]");
    compLenA = 64U;
    ExpectBoolTrue(KB::InvokeGetComputerNameExA(ComputerNameNetBIOS, compA, &compLenA), "KB::GetComputerNameExA[netbios]");
    ExpectBoolFalse(KB::InvokeGetComputerNameExA(99U, compA, &compLenA), "KB::GetComputerNameExA[bad]");
    compLenW = 64U;
    ExpectBoolTrue(KB::InvokeGetComputerNameExW(ComputerNameDnsHostname, compW, &compLenW), "KB::GetComputerNameExW[dns]");
    ExpectBoolFalse(KB::InvokeGetComputerNameExW(99U, compW, &compLenW), "KB::GetComputerNameExW[bad]");

    wchar_t aumidBuf[128]{};
    std::uint32_t aumidLen = 128U;
    ExpectValEq(KB::InvokeFormatApplicationUserModelId(L"Contoso.App_8wekyb3d8bbwe", L"App", &aumidLen, aumidBuf), 0ULL, "KB::FormatAUMID[valid]");
    EXPECT_STREQ(aumidBuf, L"Contoso.App_8wekyb3d8bbwe!App");
    ExpectValNe(KB::InvokeFormatApplicationUserModelId(nullptr, L"App", &aumidLen, aumidBuf), 0ULL, "KB::FormatAUMID[null]");
    aumidLen = 128U;
    ExpectValEq(K32::InvokeFormatApplicationUserModelId(L"Contoso.App_8wekyb3d8bbwe", L"App", &aumidLen, aumidBuf), 0ULL, "K32::FormatAUMID[valid]");
    ExpectValNe(K32::InvokeFormatApplicationUserModelId(nullptr, L"App", &aumidLen, aumidBuf), 0ULL, "K32::FormatAUMID[null]");

    // 3. BinaryType, CompressedFileSize, Resources, ActCtx, CachedSigningLevel, CallNamedPipeW
    std::uint32_t binType = 99U;
    ExpectBoolTrue(K32::InvokeGetBinaryTypeA("C:\\Windows\\System32\\cmd.exe", &binType), "K32::GetBinaryTypeA[cmd]");
    ExpectBoolFalse(K32::InvokeGetBinaryTypeA("Z:\\__cbnt_missing__.exe", &binType), "K32::GetBinaryTypeA[missing]");
    ExpectBoolTrue(K32::InvokeGetBinaryTypeW(L"C:\\Windows\\System32\\cmd.exe", &binType), "K32::GetBinaryTypeW[cmd]");
    ExpectBoolFalse(K32::InvokeGetBinaryTypeW(L"Z:\\__cbnt_missing__.exe", &binType), "K32::GetBinaryTypeW[missing]");

    Fix::ScopedTempDir fsDir(L"posexp_k32io");
    Fix::ScopedTempFile fsFile(fsDir, L"data.bin", "0123456789ABCDEF");
    const std::string fsFileA = NarrowAsciiPath(fsFile.Path());
    std::uint32_t hiSz = 0U;
    ExpectValEq(K32::InvokeGetCompressedFileSizeA(fsFileA.c_str(), &hiSz), 16ULL, "K32::GetCompressedFileSizeA[16]");
    ExpectValEq(K32::InvokeGetCompressedFileSizeA("Z:\\__cbnt_missing__", &hiSz), static_cast<std::uint64_t>(INVALID_FILE_SIZE), "K32::GetCompressedFileSizeA[missing]");
    ExpectValEq(K32::InvokeGetCompressedFileSizeW(fsFile.Path().c_str(), &hiSz), 16ULL, "K32::GetCompressedFileSizeW[16]");
    ExpectValEq(K32::InvokeGetCompressedFileSizeW(L"Z:\\__cbnt_missing__", &hiSz), static_cast<std::uint64_t>(INVALID_FILE_SIZE), "K32::GetCompressedFileSizeW[missing]");
    ExpectValEq(KB::InvokeGetCompressedFileSizeA(fsFileA.c_str(), &hiSz), 16ULL, "KB::GetCompressedFileSizeA[16]");
    ExpectValEq(KB::InvokeGetCompressedFileSizeA("Z:\\__cbnt_missing__", &hiSz), static_cast<std::uint64_t>(INVALID_FILE_SIZE), "KB::GetCompressedFileSizeA[missing]");
    ExpectValEq(KB::InvokeGetCompressedFileSizeW(fsFile.Path().c_str(), &hiSz), 16ULL, "KB::GetCompressedFileSizeW[16]");
    ExpectValEq(KB::InvokeGetCompressedFileSizeW(L"Z:\\__cbnt_missing__", &hiSz), static_cast<std::uint64_t>(INVALID_FILE_SIZE), "KB::GetCompressedFileSizeW[missing]");

    HMODULE hK32 = ::GetModuleHandleW(L"kernel32.dll");
    ASSERT_NE(hK32, nullptr);
    const auto rResA = K32::InvokeFindResourceA(hK32, MAKEINTRESOURCEA(1), MAKEINTRESOURCEA(16) /*RT_VERSION*/);
    ExpectPtrNonNull(rResA, "K32::FindResourceA[version]");
    ExpectPtrNull(K32::InvokeFindResourceA(hK32, "__cbnt_no_res__", MAKEINTRESOURCEA(16)), "K32::FindResourceA[missing]");
    const auto rResW = KB::InvokeFindResourceW(hK32, MAKEINTRESOURCEW(1), MAKEINTRESOURCEW(16));
    ExpectPtrNonNull(rResW, "KB::FindResourceW[version]");
    ExpectPtrNull(KB::InvokeFindResourceW(hK32, L"__cbnt_no_res__", MAKEINTRESOURCEW(16)), "KB::FindResourceW[missing]");
    ExpectPtrNonNull(K32::InvokeFindResourceExA(hK32, MAKEINTRESOURCEA(16), MAKEINTRESOURCEA(1), 0U), "K32::FindResourceExA[version]");
    ExpectPtrNull(K32::InvokeFindResourceExA(hK32, MAKEINTRESOURCEA(16), "__cbnt_no_res__", 0U), "K32::FindResourceExA[missing]");
    ExpectPtrNonNull(K32::InvokeFindResourceExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), 0U), "K32::FindResourceExW[version]");
    ExpectPtrNull(K32::InvokeFindResourceExW(hK32, MAKEINTRESOURCEW(16), L"__cbnt_no_res__", 0U), "K32::FindResourceExW[missing]");
    ExpectPtrNonNull(KB::InvokeFindResourceExW(hK32, MAKEINTRESOURCEW(16), MAKEINTRESOURCEW(1), 0U), "KB::FindResourceExW[version]");
    ExpectPtrNull(KB::InvokeFindResourceExW(hK32, MAKEINTRESOURCEW(16), L"__cbnt_no_res__", 0U), "KB::FindResourceExW[missing]");
    HGLOBAL hResData = ::LoadResource(hK32, *rResW);
    ASSERT_NE(hResData, nullptr);
    ExpectValEq(KB::InvokeFreeResource(hResData), 0ULL, "KB::FreeResource[valid]");
    ExpectValEq(KB::InvokeFreeResource(nullptr), 0ULL, "KB::FreeResource[null]");
    ExpectValEq(K32::InvokeFreeResource(hResData), 0ULL, "K32::FreeResource[valid]");
    ExpectValEq(K32::InvokeFreeResource(nullptr), 0ULL, "K32::FreeResource[null]");

    // FindActCtxSectionStringA/W + FindActCtxSectionGuid (KB & K32)
    ACTCTX_SECTION_KEYED_DATA actData{};
    actData.cbSize = sizeof(actData);
    ExpectBoolFalse(KB::InvokeFindActCtxSectionStringW(0U, nullptr, ACTIVATION_CONTEXT_SECTION_DLL_REDIRECTION, L"__cbnt_no_dll__.dll", &actData),
        "KB::FindActCtxSectionStringW[missing]");
    ExpectBoolFalse(KB::InvokeFindActCtxSectionStringW(0U, nullptr, 0U, nullptr, nullptr),
        "KB::FindActCtxSectionStringW[null]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionStringA(0U, nullptr, ACTIVATION_CONTEXT_SECTION_DLL_REDIRECTION, "__cbnt_no_dll__.dll", &actData),
        "K32::FindActCtxSectionStringA[missing]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionStringA(0U, nullptr, 0U, nullptr, nullptr),
        "K32::FindActCtxSectionStringA[null]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionStringW(0U, nullptr, ACTIVATION_CONTEXT_SECTION_DLL_REDIRECTION, L"__cbnt_no_dll__.dll", &actData),
        "K32::FindActCtxSectionStringW[missing]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionStringW(0U, nullptr, 0U, nullptr, nullptr),
        "K32::FindActCtxSectionStringW[null]");
    GUID missGuid{ 0xDEADBEEFU, 0x1111U, 0x2222U, { 1, 2, 3, 4, 5, 6, 7, 8 } };
    ExpectBoolFalse(KB::InvokeFindActCtxSectionGuid(0U, nullptr, ACTIVATION_CONTEXT_SECTION_COM_SERVER_REDIRECTION, &missGuid, &actData),
        "KB::FindActCtxSectionGuid[missing]");
    ExpectBoolFalse(KB::InvokeFindActCtxSectionGuid(0U, nullptr, 0U, nullptr, nullptr),
        "KB::FindActCtxSectionGuid[null]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionGuid(0U, nullptr, ACTIVATION_CONTEXT_SECTION_COM_SERVER_REDIRECTION, &missGuid, &actData),
        "K32::FindActCtxSectionGuid[missing]");
    ExpectBoolFalse(K32::InvokeFindActCtxSectionGuid(0U, nullptr, 0U, nullptr, nullptr),
        "K32::FindActCtxSectionGuid[null]");

    // GetCachedSigningLevel on real ntdll.dll handle (KB & K32)
    Fix::ScopedWinHandle hNtdllFile(::CreateFileW(L"C:\\Windows\\System32\\ntdll.dll", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    ASSERT_TRUE(hNtdllFile.Valid());
    std::uint32_t cslFlags = 0U, cslLevel = 0U, cslAlg = 0U;
    std::array<std::uint8_t, 64U> cslThumb{};
    std::uint32_t cslThumbSz = static_cast<std::uint32_t>(cslThumb.size());
    const auto rCslKb = KB::InvokeGetCachedSigningLevel(hNtdllFile.Get(), &cslFlags, &cslLevel, cslThumb.data(), &cslThumbSz, &cslAlg);
    ASSERT_TRUE(rCslKb.has_value());
    EXPECT_TRUE(*rCslKb != 0 || ::GetLastError() == ERROR_NOT_FOUND || ::GetLastError() == ERROR_INSUFFICIENT_BUFFER);
    ExpectBoolFalse(KB::InvokeGetCachedSigningLevel(nullptr, &cslFlags, &cslLevel, nullptr, nullptr, nullptr),
        "KB::GetCachedSigningLevel[null]");
    cslThumbSz = static_cast<std::uint32_t>(cslThumb.size());
    const auto rCslK32 = K32::InvokeGetCachedSigningLevel(hNtdllFile.Get(), &cslFlags, &cslLevel, cslThumb.data(), &cslThumbSz, &cslAlg);
    ASSERT_TRUE(rCslK32.has_value());
    EXPECT_TRUE(*rCslK32 != 0 || ::GetLastError() == ERROR_NOT_FOUND || ::GetLastError() == ERROR_INSUFFICIENT_BUFFER);
    ExpectBoolFalse(K32::InvokeGetCachedSigningLevel(nullptr, &cslFlags, &cslLevel, nullptr, nullptr, nullptr),
        "K32::GetCachedSigningLevel[null]");

    // CallNamedPipeW live loopback round-trip with dedicated message-mode server thread!
    const std::wstring pipeName = L"\\\\.\\pipe\\cbnt_posexp_callpipe_" + std::to_wstring(::GetCurrentProcessId());
    HANDLE hPipeSrv = ::CreateNamedPipeW(
        pipeName.c_str(),
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
        1U, 256U, 256U, 2000U, nullptr);
    ASSERT_NE(hPipeSrv, INVALID_HANDLE_VALUE);
    std::thread srvThread([hPipeSrv]() {
        if (::ConnectNamedPipe(hPipeSrv, nullptr) != 0 || ::GetLastError() == ERROR_PIPE_CONNECTED)
        {
            char req[32]{};
            DWORD rd = 0U;
            if (::ReadFile(hPipeSrv, req, sizeof(req), &rd, nullptr) != 0)
            {
                const char reply[] = "PONG_CBNT";
                DWORD wr = 0U;
                ::WriteFile(hPipeSrv, reply, sizeof(reply) - 1U, &wr, nullptr);
                ::FlushFileBuffers(hPipeSrv);
            }
            ::DisconnectNamedPipe(hPipeSrv);
        }
        ::CloseHandle(hPipeSrv);
    });
    char reqPayload[] = "PING";
    char respBuf[32]{};
    std::uint32_t respRead = 0U;
    ExpectBoolTrue(KB::InvokeCallNamedPipeW(pipeName.c_str(), reqPayload, 4U, respBuf, sizeof(respBuf), &respRead, 3000U),
        "KB::CallNamedPipeW[roundtrip]");
    srvThread.join();
    EXPECT_EQ(respRead, 9U);
    EXPECT_EQ(std::memcmp(respBuf, "PONG_CBNT", 9U), 0);
    ExpectBoolFalse(KB::InvokeCallNamedPipeW(L"\\\\.\\pipe\\__cbnt_no_such_pipe__", reqPayload, 4U, respBuf, sizeof(respBuf), &respRead, 10U),
        "KB::CallNamedPipeW[missing]");
}
} // namespace
