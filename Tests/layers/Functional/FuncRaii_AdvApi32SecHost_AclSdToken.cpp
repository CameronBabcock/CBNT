/// @file FuncRaii_AdvApi32SecHost_AclSdToken.cpp
/// @brief Strongly-typed RAII functional verification for `advapi32.dll` Security, SID, ACL/ACE,
///        Trustee/ExplicitAccess, SecurityDescriptor/PrivateSD, Named/Handle/Tree/File Security,
///        Token/Impersonation/AccessCheck/AuditAlarm/Audit, Account & Privilege Lookups, and Logon/Process boundaries.

#include <gtest/gtest.h>
#include <OutcomeAssertions.h>

#include <Layers/AdvApi32Exports.h>
#include <SubsystemFixtures.h>
#include <TestFixtures.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <accctrl.h>
#include <aclapi.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace
{

namespace ADV = CbNt::Layers::AdvApi32;
namespace Fix = CbNt::Testing;

using CbNt::Testing::ExpectBoolFalse;
using CbNt::Testing::ExpectBoolTrue;
using CbNt::Testing::ExpectLowByteFalse;
using CbNt::Testing::ExpectLowByteTrue;
using CbNt::Testing::ExpectPtrNonNull;
using CbNt::Testing::ExpectValEq;
using CbNt::Testing::ExpectValNe;
using CbNt::Testing::ExpectVoidOk;
using CbNt::Testing::ExpectWin32Err;
using CbNt::Testing::ExpectWin32Ok;

// ============================================================================
// Strict RAII guards (zero leaks); Trustee / ExplicitAccess use official SDK structs
// ============================================================================
class ScopedLocalMem final
{
public:
    ScopedLocalMem() noexcept = default;
    explicit ScopedLocalMem(void* p) noexcept : m_p{ p } {}
    ~ScopedLocalMem() noexcept { Reset(); }
    ScopedLocalMem(const ScopedLocalMem&) = delete;
    ScopedLocalMem& operator=(const ScopedLocalMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ::LocalFree(m_p);
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedWinHandle final
{
public:
    ScopedWinHandle() noexcept = default;
    explicit ScopedWinHandle(HANDLE h) noexcept : m_h{ h } {}
    ~ScopedWinHandle() noexcept { Reset(); }
    ScopedWinHandle(const ScopedWinHandle&) = delete;
    ScopedWinHandle& operator=(const ScopedWinHandle&) = delete;

    void Reset(HANDLE h = nullptr) noexcept
    {
        if (m_h != nullptr && m_h != INVALID_HANDLE_VALUE)
        {
            ::CloseHandle(m_h);
        }
        m_h = h;
    }

    [[nodiscard]] HANDLE Get() const noexcept { return m_h; }

private:
    HANDLE m_h{ nullptr };
};

class ScopedPrivateSd final
{
public:
    ScopedPrivateSd() noexcept = default;
    explicit ScopedPrivateSd(void* p) noexcept : m_p{ p } {}
    ~ScopedPrivateSd() noexcept { Reset(); }
    ScopedPrivateSd(const ScopedPrivateSd&) = delete;
    ScopedPrivateSd& operator=(const ScopedPrivateSd&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            void* tmp = std::exchange(m_p, nullptr);
            ExpectBoolTrue(ADV::InvokeDestroyPrivateObjectSecurity(&tmp), "DestroyPrivateObjectSecurity[dtor]");
        }
        m_p = p;
    }

    [[nodiscard]] void* Get() const noexcept { return m_p; }

private:
    void* m_p{ nullptr };
};

class ScopedAuditMem final
{
public:
    ScopedAuditMem() noexcept = default;
    explicit ScopedAuditMem(void* p) noexcept : m_p{ p } {}
    ~ScopedAuditMem() noexcept { Reset(); }
    ScopedAuditMem(const ScopedAuditMem&) = delete;
    ScopedAuditMem& operator=(const ScopedAuditMem&) = delete;

    void Reset(void* p = nullptr) noexcept
    {
        if (m_p != nullptr)
        {
            ExpectVoidOk(ADV::InvokeAuditFree(m_p), "AuditFree[dtor]");
        }
        m_p = p;
    }

private:
    void* m_p{ nullptr };
};

std::string NarrowAsciiPath(const std::wstring& w)
{
    std::string out;
    out.reserve(w.size());
    for (const wchar_t ch : w)
    {
        out.push_back(static_cast<char>(ch & 0x7FU));
    }
    return out;
}

} // namespace

// ============================================================================
// 1. SID, ACL/ACE (incl. Object & Audit & Conditional ACEs), Trustee & SD RAII
// ============================================================================
TEST(Func_Raii_AdvApi32, SidAclAceTrusteeAndSdRaii)
{
    // A. CreateWellKnownSid (2-phase!), IsWellKnownSid, EqualPrefixSid, GetSid*, ConvertStringSidToSidW
    std::vector<std::uint8_t> everyoneSid;
    {
        std::uint32_t cbSid = 0U;
        ExpectBoolFalse(ADV::InvokeCreateWellKnownSid(WinWorldSid, nullptr, nullptr, &cbSid), "CreateWellKnownSid[size]");
        ASSERT_GT(cbSid, 0U);
        everyoneSid.assign(cbSid, 0U);
        std::uint32_t cbSidOut = cbSid;
        ExpectBoolTrue(ADV::InvokeCreateWellKnownSid(WinWorldSid, nullptr, everyoneSid.data(), &cbSidOut), "CreateWellKnownSid[fill]");
        ExpectBoolTrue(ADV::InvokeIsWellKnownSid(everyoneSid.data(), WinWorldSid), "IsWellKnownSid[world]");
        ExpectBoolFalse(ADV::InvokeIsWellKnownSid(everyoneSid.data(), WinLocalSystemSid), "IsWellKnownSid[mismatch]");

        void* rawSid = nullptr;
        ExpectBoolTrue(ADV::InvokeConvertStringSidToSidW(L"S-1-5-32-544", &rawSid), "ConvertStringSidToSidW[admins]");
        ScopedLocalMem adminSidGuard{ rawSid };
        ASSERT_NE(rawSid, nullptr);
        ExpectBoolTrue(ADV::InvokeEqualPrefixSid(everyoneSid.data(), everyoneSid.data()), "EqualPrefixSid[same]");
        ExpectBoolFalse(ADV::InvokeEqualPrefixSid(everyoneSid.data(), rawSid), "EqualPrefixSid[diff]");
        ExpectPtrNonNull(ADV::InvokeGetSidIdentifierAuthority(everyoneSid.data()), "GetSidIdentifierAuthority[world]");
        const auto rSubCnt = ADV::InvokeGetSidSubAuthorityCount(everyoneSid.data());
        ExpectPtrNonNull(rSubCnt, "GetSidSubAuthorityCount[world]");
        EXPECT_EQ(**rSubCnt, 1U);
    }

    // B. ACL/ACE live construction on stack ACL_REVISION_DS buffer:
    //    AddAccessAllowedAceEx, AddAccessDeniedAce/Ex, AddAccessAllowedObjectAce (d0), AddAccessDeniedObjectAce (d0),
    //    AddAuditAccessAce, AddAuditAccessAceEx (d0), AddAuditAccessObjectAce (d0), AddMandatoryAce, AddConditionalAce,
    //    AddAce, DeleteAce, IsValidAcl
    GUID objGuid1{ 0x11223344U, 0x5566U, 0x7788U, { 0x99U, 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U } };
    GUID objGuid2{ 0x22334455U, 0x6677U, 0x8899U, { 0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U, 0x02U } };
    alignas(ACL) std::array<std::uint8_t, 512> daclBuf{};
    ACL* pDacl = std::bit_cast<ACL*>(daclBuf.data());
    ASSERT_NE(::InitializeAcl(pDacl, static_cast<DWORD>(daclBuf.size()), ACL_REVISION_DS), 0);
    ExpectBoolTrue(ADV::InvokeIsValidAcl(pDacl), "IsValidAcl[dacl_ds]");

    ExpectBoolTrue(ADV::InvokeAddAccessAllowedAceEx(pDacl, ACL_REVISION_DS, OBJECT_INHERIT_ACE, GENERIC_READ, everyoneSid.data()), "AddAccessAllowedAceEx[live]");
    ExpectBoolTrue(ADV::InvokeAddAccessDeniedAce(pDacl, ACL_REVISION_DS, DELETE, everyoneSid.data()), "AddAccessDeniedAce[live]");
    ExpectBoolTrue(ADV::InvokeAddAccessDeniedAceEx(pDacl, ACL_REVISION_DS, CONTAINER_INHERIT_ACE, WRITE_DAC, everyoneSid.data()), "AddAccessDeniedAceEx[live]");
    ExpectBoolTrue(
        ADV::InvokeAddAccessAllowedObjectAce(pDacl, ACL_REVISION_DS, 0U, GENERIC_READ, &objGuid1, &objGuid2, everyoneSid.data()),
        "AddAccessAllowedObjectAce[live]");
    ExpectBoolFalse(ADV::InvokeAddAccessAllowedObjectAce(nullptr, 0U, 0U, 0U, &objGuid1, &objGuid2, nullptr), "AddAccessAllowedObjectAce[null]");

    ExpectBoolTrue(
        ADV::InvokeAddAccessDeniedObjectAce(pDacl, ACL_REVISION_DS, 0U, GENERIC_WRITE, &objGuid1, nullptr, everyoneSid.data()),
        "AddAccessDeniedObjectAce[live]");
    ExpectBoolFalse(ADV::InvokeAddAccessDeniedObjectAce(nullptr, 0U, 0U, 0U, &objGuid1, nullptr, nullptr), "AddAccessDeniedObjectAce[null]");

    // AddConditionalAce live positive on ACL_REVISION_DS + invalid boundary
    {
        wchar_t condExpr[] = L"(WIN://SYSAPPID Contains \"Cbnt\")";
        std::uint32_t condRet = 0U;
        ExpectBoolTrue(
            ADV::InvokeAddConditionalAce(
                pDacl,
                ACL_REVISION_DS,
                0U,
                ACCESS_ALLOWED_CALLBACK_ACE_TYPE,
                GENERIC_READ,
                everyoneSid.data(),
                condExpr,
                &condRet),
            "AddConditionalAce[live]");
    }

    // Extract first ACE and test AddAce + DeleteAce
    {
        void* pFirstAce = nullptr;
        ASSERT_NE(::GetAce(pDacl, 0U, &pFirstAce), 0);
        const auto* aceHdr = static_cast<const ACE_HEADER*>(pFirstAce);
        alignas(ACL) std::array<std::uint8_t, 256> copyAclBuf{};
        ACL* pCopyAcl = std::bit_cast<ACL*>(copyAclBuf.data());
        ASSERT_NE(::InitializeAcl(pCopyAcl, static_cast<DWORD>(copyAclBuf.size()), ACL_REVISION_DS), 0);
        ExpectBoolTrue(ADV::InvokeAddAce(pCopyAcl, ACL_REVISION_DS, MAXDWORD, pFirstAce, aceHdr->AceSize), "AddAce[live]");
        ExpectBoolTrue(ADV::InvokeDeleteAce(pCopyAcl, 0U), "DeleteAce[live]");
    }

    // SACL with Audit & Mandatory ACEs
    alignas(ACL) std::array<std::uint8_t, 512> saclBuf{};
    ACL* pSacl = std::bit_cast<ACL*>(saclBuf.data());
    ASSERT_NE(::InitializeAcl(pSacl, static_cast<DWORD>(saclBuf.size()), ACL_REVISION_DS), 0);
    ExpectBoolTrue(ADV::InvokeAddAuditAccessAce(pSacl, ACL_REVISION_DS, GENERIC_READ, everyoneSid.data(), 1, 0), "AddAuditAccessAce[live]");
    ExpectBoolTrue(ADV::InvokeAddAuditAccessAceEx(pSacl, ACL_REVISION_DS, OBJECT_INHERIT_ACE, GENERIC_WRITE, everyoneSid.data(), 1, 1), "AddAuditAccessAceEx[live]");
    ExpectBoolFalse(ADV::InvokeAddAuditAccessAceEx(nullptr, 0U, 0U, 0U, nullptr, 0, 0), "AddAuditAccessAceEx[null]");
    ExpectBoolTrue(
        ADV::InvokeAddAuditAccessObjectAce(pSacl, ACL_REVISION_DS, 0U, GENERIC_READ, &objGuid1, nullptr, everyoneSid.data(), 1, 0),
        "AddAuditAccessObjectAce[live]");
    ExpectBoolFalse(ADV::InvokeAddAuditAccessObjectAce(nullptr, 0U, 0U, 0U, &objGuid1, nullptr, nullptr, 0, 0), "AddAuditAccessObjectAce[null]");

    // Mandatory integrity label SID (S-1-16-8192 = Medium)
    {
        void* rawLabelSid = nullptr;
        ExpectBoolTrue(ADV::InvokeConvertStringSidToSidW(L"S-1-16-8192", &rawLabelSid), "ConvertStringSidToSidW[medium_il]");
        ScopedLocalMem ilGuard{ rawLabelSid };
        alignas(ACL) std::array<std::uint8_t, 128> ilAclBuf{};
        ACL* pIlAcl = std::bit_cast<ACL*>(ilAclBuf.data());
        ASSERT_NE(::InitializeAcl(pIlAcl, static_cast<DWORD>(ilAclBuf.size()), ACL_REVISION), 0);
        ExpectBoolTrue(ADV::InvokeAddMandatoryAce(pIlAcl, ACL_REVISION, 0U, SYSTEM_MANDATORY_LABEL_NO_WRITE_UP, rawLabelSid), "AddMandatoryAce[live]");
    }

    // C. Trustee / ExplicitAccess / SetEntriesInAcl / GetExplicitEntriesFromAcl / GetEffectiveRights / GetAuditedPermissions / BuildSecurityDescriptor
    {
        TRUSTEE_A trA{};
        TRUSTEE_A impTrA{};
        TRUSTEE_A nameTrA{};
        TRUSTEE_W trW{};
        TRUSTEE_W impTrW{};
        char evNameA[] = "EVERYONE";
        wchar_t evNameW[] = L"EVERYONE";
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithNameA(&trA, evNameA), "BuildTrusteeWithNameA[ev]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithNameA(&nameTrA, evNameA), "BuildTrusteeWithNameA[owner_name]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithNameW(&trW, evNameW), "BuildTrusteeWithNameW[ev]");
        ExpectPtrNonNull(ADV::InvokeGetTrusteeNameA(&trA), "GetTrusteeNameA[ev]");
        ExpectPtrNonNull(ADV::InvokeGetTrusteeNameW(&trW), "GetTrusteeNameW[ev]");
        ExpectValEq(ADV::InvokeGetTrusteeTypeA(&trA), 0ULL, "GetTrusteeTypeA[unknown]");
        ExpectValEq(ADV::InvokeGetTrusteeTypeW(&trW), 0ULL, "GetTrusteeTypeW[unknown]");

        ExpectVoidOk(ADV::InvokeBuildTrusteeWithSidA(&impTrA, everyoneSid.data()), "BuildTrusteeWithSidA[world]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithSidW(&impTrW, everyoneSid.data()), "BuildTrusteeWithSidW[world]");
        ExpectVoidOk(ADV::InvokeBuildImpersonateTrusteeA(&trA, &impTrA), "BuildImpersonateTrusteeA[live]");
        ExpectVoidOk(ADV::InvokeBuildImpersonateTrusteeW(&trW, &impTrW), "BuildImpersonateTrusteeW[live]");

        // Use concrete standard+specific rights (FILE_GENERIC_READ) rather than unmapped GENERIC_READ
        // so GetEffectiveRightsFromAclA/W evaluates non-zero effective rights.
        constexpr std::uint32_t kFileGenericRead = static_cast<std::uint32_t>(FILE_GENERIC_READ);
        constexpr std::uint32_t kNoInheritance = static_cast<std::uint32_t>(NO_INHERITANCE);
        EXPLICIT_ACCESS_A eaA{};
        EXPLICIT_ACCESS_W eaW{};
        ExpectVoidOk(ADV::InvokeBuildExplicitAccessWithNameA(&eaA, evNameA, kFileGenericRead, static_cast<std::uint32_t>(SET_ACCESS), kNoInheritance), "BuildExplicitAccessWithNameA[live]");
        ExpectVoidOk(ADV::InvokeBuildExplicitAccessWithNameW(&eaW, evNameW, kFileGenericRead, static_cast<std::uint32_t>(SET_ACCESS), kNoInheritance), "BuildExplicitAccessWithNameW[live]");

        EXPLICIT_ACCESS_A impEaA{};
        EXPLICIT_ACCESS_W impEaW{};
        ExpectVoidOk(ADV::InvokeBuildImpersonateExplicitAccessWithNameA(&impEaA, evNameA, &impTrA, kFileGenericRead, static_cast<std::uint32_t>(SET_ACCESS), kNoInheritance), "BuildImpersonateExplicitAccessWithNameA[live]");
        ExpectVoidOk(ADV::InvokeBuildImpersonateExplicitAccessWithNameW(&impEaW, evNameW, &impTrW, kFileGenericRead, static_cast<std::uint32_t>(SET_ACCESS), kNoInheritance), "BuildImpersonateExplicitAccessWithNameW[live]");

        OBJECTS_AND_NAME_A objNameA{};
        OBJECTS_AND_NAME_W objNameW{};
        OBJECTS_AND_SID objSidA{};
        OBJECTS_AND_SID objSidW{};
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithObjectsAndNameA(&trA, &objNameA, static_cast<std::uint32_t>(SE_FILE_OBJECT), nullptr, nullptr, evNameA), "BuildTrusteeWithObjectsAndNameA[live]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithObjectsAndNameW(&trW, &objNameW, static_cast<std::uint32_t>(SE_FILE_OBJECT), nullptr, nullptr, evNameW), "BuildTrusteeWithObjectsAndNameW[live]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithObjectsAndSidA(&trA, &objSidA, &objGuid1, nullptr, everyoneSid.data()), "BuildTrusteeWithObjectsAndSidA[live]");
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithObjectsAndSidW(&trW, &objSidW, &objGuid1, nullptr, everyoneSid.data()), "BuildTrusteeWithObjectsAndSidW[live]");

        // SetEntriesInAclA/W (DACL + SACL) -> GetExplicitEntriesFromAclA/W -> GetEffectiveRightsFromAclA/W -> GetAuditedPermissionsFromAclA/W
        ACL* newAclA = nullptr;
        ExpectWin32Ok(ADV::InvokeSetEntriesInAclA(1U, &eaA, nullptr, &newAclA), "SetEntriesInAclA[live]");
        ScopedLocalMem aclAGuard{ newAclA };
        ASSERT_NE(newAclA, nullptr);

        std::uint32_t cntExpA = 0U;
        void* listExpA = nullptr;
        ExpectWin32Ok(ADV::InvokeGetExplicitEntriesFromAclA(newAclA, &cntExpA, &listExpA), "GetExplicitEntriesFromAclA[live]");
        ScopedLocalMem expAGuard{ listExpA };
        EXPECT_EQ(cntExpA, 1U);

        TRUSTEE_A sidTrA{};
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithSidA(&sidTrA, everyoneSid.data()), "BuildTrusteeWithSidA[eff]");
        std::uint32_t effRightsA = 0U;
        ExpectWin32Ok(ADV::InvokeGetEffectiveRightsFromAclA(newAclA, &sidTrA, &effRightsA), "GetEffectiveRightsFromAclA[live]");
        EXPECT_NE(effRightsA, 0U);
        EXPECT_EQ(effRightsA & kFileGenericRead, kFileGenericRead);

        // GetAuditedPermissionsFromAclA requires a SACL (SYSTEM_AUDIT_ACE entries), not a DACL.
        EXPLICIT_ACCESS_A auditEaA{};
        ExpectVoidOk(ADV::InvokeBuildExplicitAccessWithNameA(&auditEaA, evNameA, kFileGenericRead, static_cast<std::uint32_t>(SET_AUDIT_SUCCESS), kNoInheritance), "BuildExplicitAccessWithNameA[audit]");
        ACL* newSaclA = nullptr;
        ExpectWin32Ok(ADV::InvokeSetEntriesInAclA(1U, &auditEaA, nullptr, &newSaclA), "SetEntriesInAclA[sacl]");
        ScopedLocalMem saclAGuard{ newSaclA };
        ASSERT_NE(newSaclA, nullptr);
        std::uint32_t audSuccA = 0U;
        std::uint32_t audFailA = 0U;
        ExpectWin32Ok(ADV::InvokeGetAuditedPermissionsFromAclA(newSaclA, &sidTrA, &audSuccA, &audFailA), "GetAuditedPermissionsFromAclA[live]");
        EXPECT_NE(audSuccA, 0U);

        ACL* newAclW = nullptr;
        ExpectWin32Ok(ADV::InvokeSetEntriesInAclW(1U, &eaW, nullptr, &newAclW), "SetEntriesInAclW[live]");
        ScopedLocalMem aclWGuard{ newAclW };
        ASSERT_NE(newAclW, nullptr);

        std::uint32_t cntExpW = 0U;
        void* listExpW = nullptr;
        ExpectWin32Ok(ADV::InvokeGetExplicitEntriesFromAclW(newAclW, &cntExpW, &listExpW), "GetExplicitEntriesFromAclW[live]");
        ScopedLocalMem expWGuard{ listExpW };
        EXPECT_EQ(cntExpW, 1U);

        TRUSTEE_W sidTrW{};
        ExpectVoidOk(ADV::InvokeBuildTrusteeWithSidW(&sidTrW, everyoneSid.data()), "BuildTrusteeWithSidW[eff]");
        std::uint32_t effRightsW = 0U;
        ExpectWin32Ok(ADV::InvokeGetEffectiveRightsFromAclW(newAclW, &sidTrW, &effRightsW), "GetEffectiveRightsFromAclW[live]");
        EXPECT_NE(effRightsW, 0U);
        EXPECT_EQ(effRightsW & kFileGenericRead, kFileGenericRead);

        EXPLICIT_ACCESS_W auditEaW{};
        ExpectVoidOk(ADV::InvokeBuildExplicitAccessWithNameW(&auditEaW, evNameW, kFileGenericRead, static_cast<std::uint32_t>(SET_AUDIT_SUCCESS), kNoInheritance), "BuildExplicitAccessWithNameW[audit]");
        ACL* newSaclW = nullptr;
        ExpectWin32Ok(ADV::InvokeSetEntriesInAclW(1U, &auditEaW, nullptr, &newSaclW), "SetEntriesInAclW[sacl]");
        ScopedLocalMem saclWGuard{ newSaclW };
        ASSERT_NE(newSaclW, nullptr);
        std::uint32_t audSuccW = 0U;
        std::uint32_t audFailW = 0U;
        ExpectWin32Ok(ADV::InvokeGetAuditedPermissionsFromAclW(newSaclW, &sidTrW, &audSuccW, &audFailW), "GetAuditedPermissionsFromAclW[live]");
        EXPECT_NE(audSuccW, 0U);

        // BuildSecurityDescriptorA/W (positive with real EA + owner/group trustees!)
        // NOTE: advapi32!BuildSecurityDescriptorA unconditionally calls LocalFree(ownerW.ptstrName) and
        // LocalFree(groupW.ptstrName) after ConvertTrusteeAToW(..., fCopySid=0), so passing TRUSTEE_IS_SID
        // would corrupt the heap (0xC0000374) by LocalFree-ing the caller's SID pointer; pass TRUSTEE_IS_NAME
        // for BuildSecurityDescriptorA so ConvertTrusteeAToW allocates fresh LocalAlloc UTF-16 buffers.
        std::uint32_t sdSzA = 0U;
        void* builtSdA = nullptr;
        ExpectWin32Ok(ADV::InvokeBuildSecurityDescriptorA(&nameTrA, &nameTrA, 1U, &eaA, 0U, nullptr, nullptr, &sdSzA, &builtSdA), "BuildSecurityDescriptorA[live]");
        ScopedLocalMem builtSdAGuard{ builtSdA };
        EXPECT_GT(sdSzA, 0U);

        std::uint32_t sdSzW = 0U;
        void* builtSdW = nullptr;
        ExpectWin32Ok(ADV::InvokeBuildSecurityDescriptorW(&sidTrW, &sidTrW, 1U, &eaW, 0U, nullptr, nullptr, &sdSzW, &builtSdW), "BuildSecurityDescriptorW[live]");
        ScopedLocalMem builtSdWGuard{ builtSdW };
        EXPECT_GT(sdSzW, 0U);

        // D. SD inspection, control, MakeAbsoluteSD (2-phase!), MakeAbsoluteSD2, SDDL round-trip
        ExpectBoolTrue(
            ADV::InvokeIsValidRelativeSecurityDescriptor(builtSdW, sdSzW, OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION),
            "IsValidRelativeSecurityDescriptor[live]");
        const auto rSdLen = ADV::InvokeGetSecurityDescriptorLength(builtSdW);
        ASSERT_TRUE(rSdLen.has_value());
        EXPECT_GT(*rSdLen, 0U);

        std::uint16_t sdCtrl = 0U;
        std::uint32_t sdRev = 0U;
        ExpectBoolTrue(ADV::InvokeGetSecurityDescriptorControl(builtSdW, &sdCtrl, &sdRev), "GetSecurityDescriptorControl[live]");
        EXPECT_EQ(sdRev, 1U);

        void* outOwner = nullptr;
        std::int32_t ownerDef = 0;
        ExpectBoolTrue(ADV::InvokeGetSecurityDescriptorOwner(builtSdW, &outOwner, &ownerDef), "GetSecurityDescriptorOwner[live]");
        EXPECT_NE(outOwner, nullptr);

        void* outGroup = nullptr;
        std::int32_t groupDef = 0;
        ExpectBoolTrue(ADV::InvokeGetSecurityDescriptorGroup(builtSdW, &outGroup, &groupDef), "GetSecurityDescriptorGroup[live]");
        EXPECT_NE(outGroup, nullptr);

        std::int32_t saclPres = 0;
        ACL* outSacl = nullptr;
        std::int32_t saclDef = 0;
        ExpectBoolTrue(ADV::InvokeGetSecurityDescriptorSacl(builtSdW, &saclPres, &outSacl, &saclDef), "GetSecurityDescriptorSacl[live]");

        std::uint8_t rmCtrl = 0U;
        ExpectWin32Err(ADV::InvokeGetSecurityDescriptorRMControl(builtSdW, &rmCtrl), "GetSecurityDescriptorRMControl[unset]");

        ExpectBoolTrue(
            ADV::InvokeSetSecurityDescriptorControl(builtSdW, SE_DACL_PROTECTED, SE_DACL_PROTECTED),
            "SetSecurityDescriptorControl[dacl_protected]");

        // ConvertSecurityDescriptorToStringSecurityDescriptorW & ConvertSDToStringSDDomainW
        wchar_t* sddlStr = nullptr;
        std::uint32_t sddlLen = 0U;
        ExpectBoolTrue(
            ADV::InvokeConvertSecurityDescriptorToStringSecurityDescriptorW(
                builtSdW, 1U, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &sddlStr, &sddlLen),
            "ConvertSecurityDescriptorToStringSecurityDescriptorW[live]");
        ScopedLocalMem sddlStrGuard{ sddlStr };
        EXPECT_GT(sddlLen, 0U);

        alignas(SID) std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> domSidBuf{};
        SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
        PSID domSid = domSidBuf.data();
        ASSERT_NE(::InitializeSid(domSid, &ntAuth, 4U), 0);
        *::GetSidSubAuthority(domSid, 0U) = 21U;
        *::GetSidSubAuthority(domSid, 1U) = 1000U;
        *::GetSidSubAuthority(domSid, 2U) = 2000U;
        *::GetSidSubAuthority(domSid, 3U) = 3000U;

        wchar_t* domSddlStr = nullptr;
        std::uint32_t domSddlLen = 0U;
        ExpectValNe(
            ADV::InvokeConvertSDToStringSDDomainW(
                domSid, domSid, builtSdW, 1, DACL_SECURITY_INFORMATION, &domSddlStr, &domSddlLen),
            0ULL,
            "ConvertSDToStringSDDomainW[live]");
        ScopedLocalMem domSddlGuard{ domSddlStr };
        EXPECT_GT(domSddlLen, 0U);

        // MakeAbsoluteSD (2-phase size query -> allocated fill!)
        std::uint32_t absSdSz = 0U;
        std::uint32_t daclSz = 0U;
        std::uint32_t saclSz = 0U;
        std::uint32_t ownerSz = 0U;
        std::uint32_t groupSz = 0U;
        ExpectBoolFalse(
            ADV::InvokeMakeAbsoluteSD(builtSdW, nullptr, &absSdSz, nullptr, &daclSz, nullptr, &saclSz, nullptr, &ownerSz, nullptr, &groupSz),
            "MakeAbsoluteSD[size]");
        ASSERT_GT(absSdSz, 0U);
        std::vector<std::uint8_t> absSdBuf(absSdSz, 0U);
        std::vector<std::uint8_t> absDaclBuf(daclSz > 0U ? daclSz : 8U, 0U);
        std::vector<std::uint8_t> absSaclBuf(saclSz > 0U ? saclSz : 8U, 0U);
        std::vector<std::uint8_t> absOwnerBuf(ownerSz > 0U ? ownerSz : 8U, 0U);
        std::vector<std::uint8_t> absGroupBuf(groupSz > 0U ? groupSz : 8U, 0U);
        ExpectBoolTrue(
            ADV::InvokeMakeAbsoluteSD(
                builtSdW,
                absSdBuf.data(), &absSdSz,
                daclSz > 0U ? absDaclBuf.data() : nullptr, &daclSz,
                saclSz > 0U ? absSaclBuf.data() : nullptr, &saclSz,
                ownerSz > 0U ? absOwnerBuf.data() : nullptr, &ownerSz,
                groupSz > 0U ? absGroupBuf.data() : nullptr, &groupSz),
            "MakeAbsoluteSD[fill]");

        // MakeAbsoluteSD2 (in-place conversion on copy with extra headroom!)
        std::vector<std::uint8_t> sd2Buf(static_cast<std::size_t>(sdSzW) + 256U, 0U);
        std::memcpy(sd2Buf.data(), builtSdW, sdSzW);
        std::uint32_t sd2Cap = static_cast<std::uint32_t>(sd2Buf.size());
        ExpectBoolTrue(ADV::InvokeMakeAbsoluteSD2(sd2Buf.data(), &sd2Cap), "MakeAbsoluteSD2[live]");

        // GetStringConditionFromBinary (drop_to_0, >= 2 calls)
        std::array<std::uint8_t, 32> binCond{};
        std::uint64_t condOutQ = 0ULL;
        ExpectBoolFalse(ADV::InvokeGetStringConditionFromBinary(nullptr, 0U, 0U, nullptr), "GetStringConditionFromBinary[null]");
        ExpectBoolFalse(ADV::InvokeGetStringConditionFromBinary(binCond.data(), 0U, 0U, &condOutQ), "GetStringConditionFromBinary[empty]");
    }
}

// ============================================================================
// 2. Private Object Security, Named/File/Kernel/Tree Security & Legacy NT4 ACL APIs
// ============================================================================
TEST(Func_Raii_AdvApi32, PrivateSdNamedFileTreeAndLegacyAccessApis)
{
    // A. OpenProcessToken + DuplicateToken + DuplicateTokenEx + CreatePrivateObjectSecurityEx / WithMultipleInheritance
    //    + GetPrivateObjectSecurity (drop_to_0, 2-phase positive!)
    HANDLE rawProcTok = nullptr;
    ExpectBoolTrue(
        ADV::InvokeOpenProcessToken(::GetCurrentProcess(), TOKEN_DUPLICATE | TOKEN_QUERY, &rawProcTok),
        "OpenProcessToken[self]");
    ScopedWinHandle procTok{ rawProcTok };
    ASSERT_NE(procTok.Get(), nullptr);

    HANDLE rawImpTok = nullptr;
    ExpectBoolTrue(ADV::InvokeDuplicateToken(procTok.Get(), SecurityImpersonation, &rawImpTok), "DuplicateToken[imp]");
    ScopedWinHandle impTok{ rawImpTok };
    ASSERT_NE(impTok.Get(), nullptr);

    HANDLE rawDupEx = nullptr;
    ExpectBoolTrue(
        ADV::InvokeDuplicateTokenEx(procTok.Get(), TOKEN_QUERY | TOKEN_IMPERSONATE | TOKEN_ADJUST_PRIVILEGES | TOKEN_ADJUST_GROUPS, nullptr, SecurityImpersonation, TokenImpersonation, &rawDupEx),
        "DuplicateTokenEx[imp]");
    ScopedWinHandle dupExTok{ rawDupEx };
    ASSERT_NE(dupExTok.Get(), nullptr);

    SECURITY_DESCRIPTOR initSd{};
    ASSERT_NE(::InitializeSecurityDescriptor(&initSd, SECURITY_DESCRIPTOR_REVISION), 0);
    ASSERT_NE(::SetSecurityDescriptorDacl(&initSd, TRUE, nullptr, FALSE), 0);
    GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };

    {
        void* rawPrivEx = nullptr;
        ExpectBoolTrue(
            ADV::InvokeCreatePrivateObjectSecurityEx(nullptr, &initSd, &rawPrivEx, nullptr, 0, 0U, impTok.Get(), &gm),
            "CreatePrivateObjectSecurityEx[live]");
        ScopedPrivateSd privExGuard{ rawPrivEx };
        ASSERT_NE(privExGuard.Get(), nullptr);

        // GetPrivateObjectSecurity (drop_to_0): 2-phase positive size query -> fill + null/invalid negative!
        std::uint32_t cbNeeded = 0U;
        ExpectBoolFalse(
            ADV::InvokeGetPrivateObjectSecurity(privExGuard.Get(), OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, nullptr, 0U, &cbNeeded),
            "GetPrivateObjectSecurity[size]");
        ASSERT_GT(cbNeeded, 0U);
        std::vector<std::uint8_t> outSdBuf(cbNeeded, 0U);
        std::uint32_t cbOut = 0U;
        ExpectBoolTrue(
            ADV::InvokeGetPrivateObjectSecurity(
                privExGuard.Get(),
                OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                outSdBuf.data(),
                static_cast<std::uint32_t>(outSdBuf.size()),
                &cbOut),
            "GetPrivateObjectSecurity[fill]");

        std::array<std::uint8_t, 64> badSd{};
        std::uint32_t badNeed = 0U;
        ExpectBoolFalse(
            ADV::InvokeGetPrivateObjectSecurity(badSd.data(), 0U, badSd.data(), 0U, &badNeed),
            "GetPrivateObjectSecurity[invalid_sd]");

        void* rawPrivMi = nullptr;
        ExpectBoolTrue(
            ADV::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, &initSd, &rawPrivMi, nullptr, 0U, 0, 0U, impTok.Get(), &gm),
            "CreatePrivateObjectSecurityWithMultipleInheritance[live]");
        ScopedPrivateSd privMiGuard{ rawPrivMi };
        EXPECT_NE(privMiGuard.Get(), nullptr);
    }

    // B. Live Named/Handle/File/Kernel/Tree Security on ScopedTempDir + ScopedSyncEvent
    Fix::ScopedTempDir tempDir;
    ASSERT_TRUE(tempDir.Valid());
    const std::wstring fPathW = tempDir.ChildPath(L"raii_acl_file.dat");
    {
        ScopedWinHandle hf{ ::CreateFileW(fPathW.c_str(), GENERIC_WRITE | WRITE_DAC | READ_CONTROL, 0U, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr) };
        ASSERT_NE(hf.Get(), INVALID_HANDLE_VALUE);

        void* sdFromH = nullptr;
        void* ownerH = nullptr;
        ACL* daclH = nullptr;
        ExpectWin32Ok(
            ADV::InvokeGetSecurityInfo(hf.Get(), 1U /*SE_FILE_OBJECT*/, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &ownerH, nullptr, &daclH, nullptr, &sdFromH),
            "GetSecurityInfo[file_handle]");
        ScopedLocalMem sdHGuard{ sdFromH };
        EXPECT_NE(sdFromH, nullptr);

        ExpectWin32Ok(
            ADV::InvokeSetSecurityInfo(hf.Get(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, daclH, nullptr),
            "SetSecurityInfo[file_handle]");
    }

    const std::string fPathA = NarrowAsciiPath(fPathW);
    std::vector<char> mutFileA(fPathA.begin(), fPathA.end());
    mutFileA.push_back('\0');
    std::vector<wchar_t> mutFileW(fPathW.begin(), fPathW.end());
    mutFileW.push_back(L'\0');

    // GetNamedSecurityInfoA/W + SetNamedSecurityInfoA/W + SetFileSecurityA/W
    {
        void* sdA = nullptr;
        void* daclA = nullptr;
        ExpectWin32Ok(
            ADV::InvokeGetNamedSecurityInfoA(fPathA.c_str(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, &daclA, nullptr, &sdA),
            "GetNamedSecurityInfoA[file]");
        ScopedLocalMem sdAGuard{ sdA };

        void* sdW = nullptr;
        ACL* daclW = nullptr;
        ExpectWin32Ok(
            ADV::InvokeGetNamedSecurityInfoW(fPathW.c_str(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, &daclW, nullptr, &sdW),
            "GetNamedSecurityInfoW[file]");
        ScopedLocalMem sdWGuard{ sdW };

        ExpectBoolTrue(ADV::InvokeSetFileSecurityA(fPathA.c_str(), DACL_SECURITY_INFORMATION, &initSd), "SetFileSecurityA[file]");
        ExpectBoolTrue(ADV::InvokeSetFileSecurityW(fPathW.c_str(), DACL_SECURITY_INFORMATION, &initSd), "SetFileSecurityW[file]");
        ExpectWin32Ok(ADV::InvokeSetNamedSecurityInfoA(mutFileA.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr), "SetNamedSecurityInfoA[file]");
        ExpectWin32Ok(ADV::InvokeSetNamedSecurityInfoW(mutFileW.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, nullptr, nullptr), "SetNamedSecurityInfoW[file]");

        // TreeResetNamedSecurityInfoA/W (drop_to_0!) & TreeSetNamedSecurityInfoA/W: positive on temp sub-dir + null negative!
        const std::wstring subDirW = tempDir.ChildPath(L"tree_sub");
        ASSERT_NE(::CreateDirectoryW(subDirW.c_str(), nullptr), 0);
        const std::string subDirA = NarrowAsciiPath(subDirW);
        std::vector<char> mutDirA(subDirA.begin(), subDirA.end());
        mutDirA.push_back('\0');
        std::vector<wchar_t> mutDirW(subDirW.begin(), subDirW.end());
        mutDirW.push_back(L'\0');

        // Note: advapi32!TreeResetNamedSecurityInfoA and TreeSetNamedSecurityInfoA are stubs returning
        // ERROR_CALL_NOT_IMPLEMENTED (120) on Windows Build 26100; W variants perform live tree operations.
        ExpectValEq(
            ADV::InvokeTreeResetNamedSecurityInfoA(mutDirA.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, daclW, nullptr, 1, nullptr, 1U /*ProgressInvokeNever*/, nullptr),
            static_cast<std::uint64_t>(ERROR_CALL_NOT_IMPLEMENTED),
            "TreeResetNamedSecurityInfoA[dir]");
        ExpectValEq(
            ADV::InvokeTreeResetNamedSecurityInfoA(nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0, nullptr, 0U, nullptr),
            static_cast<std::uint64_t>(ERROR_CALL_NOT_IMPLEMENTED),
            "TreeResetNamedSecurityInfoA[null]");

        ExpectWin32Ok(
            ADV::InvokeTreeResetNamedSecurityInfoW(mutDirW.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, daclW, nullptr, 1, nullptr, 1U, nullptr),
            "TreeResetNamedSecurityInfoW[dir]");
        ExpectWin32Err(
            ADV::InvokeTreeResetNamedSecurityInfoW(nullptr, 0U, 0U, nullptr, nullptr, nullptr, nullptr, 0, nullptr, 0U, nullptr),
            "TreeResetNamedSecurityInfoW[null]");

        ExpectValEq(
            ADV::InvokeTreeSetNamedSecurityInfoA(mutDirA.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, daclW, nullptr, 1U /*TREE_SEC_INFO_SET*/, nullptr, 1U, nullptr),
            static_cast<std::uint64_t>(ERROR_CALL_NOT_IMPLEMENTED),
            "TreeSetNamedSecurityInfoA[dir]");
        ExpectWin32Ok(
            ADV::InvokeTreeSetNamedSecurityInfoW(mutDirW.data(), 1U, DACL_SECURITY_INFORMATION, nullptr, nullptr, daclW, nullptr, 1U /*TREE_SEC_INFO_SET*/, nullptr, 1U, nullptr),
            "TreeSetNamedSecurityInfoW[dir]");

        // GetInheritanceSourceA/W + FreeInheritedFromArray
        ExpectWin32Err(ADV::InvokeGetInheritanceSourceA(nullptr, 1U, OWNER_SECURITY_INFORMATION, 0, nullptr, 0U, nullptr, nullptr, &gm, nullptr), "GetInheritanceSourceA[null]");
        ExpectWin32Err(ADV::InvokeGetInheritanceSourceW(nullptr, 1U, OWNER_SECURITY_INFORMATION, 0, nullptr, 0U, nullptr, nullptr, &gm, nullptr), "GetInheritanceSourceW[null]");
        ExpectWin32Ok(ADV::InvokeFreeInheritedFromArray(nullptr, 0U, nullptr), "FreeInheritedFromArray[zero]");
    }

    // SetKernelObjectSecurity on named event with explicit SECURITY_ATTRIBUTES
    // (unnamed events created with nullptr lpEventAttributes lack a kernel SD -> STATUS_NO_SECURITY_ON_OBJECT)
    {
        SECURITY_ATTRIBUTES evSa{};
        evSa.nLength = sizeof(evSa);
        evSa.lpSecurityDescriptor = &initSd;
        evSa.bInheritHandle = FALSE;
        const std::wstring evName =
            L"Local\\CbntRaiiAclEv_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(::GetTickCount64());
        ScopedWinHandle ev{ ::CreateEventW(&evSa, TRUE, FALSE, evName.c_str()) };
        ASSERT_NE(ev.Get(), nullptr);
        ExpectBoolTrue(ADV::InvokeSetKernelObjectSecurity(ev.Get(), DACL_SECURITY_INFORMATION, &initSd), "SetKernelObjectSecurity[event]");
    }

    // C. Legacy NT4 Access/SecurityInfoEx/CancelOverlappedAccess boundaries (drop_to_0 >= 2 calls, drop_to_1 >= 1 call)
    {
        std::array<char, 64> emptyAnsi{};
        ExpectWin32Err(ADV::InvokeCancelOverlappedAccess(nullptr), "CancelOverlappedAccess[null]");
        ExpectWin32Err(ADV::InvokeCancelOverlappedAccess(emptyAnsi.data()), "CancelOverlappedAccess[empty]");

        std::array<std::uint8_t, 64> buf1{};
        std::array<std::uint8_t, 64> buf2{};
        std::array<char, 64> str1{};
        std::array<char, 64> str2{};
        // ConvertAccessToSecurityDescriptorA forwards ppSecurityDescriptor without null check to ntmarta!BuildSD,
        // and LookupAccountNameW(nullptr, L"") succeeds with the machine domain SID; always pass a valid out-slot
        // and a genuinely nonexistent trustee name on the negative call.
        void* outAccessSd = nullptr;
        char noSuchTrusteeA[] = "CBNT_NO_SUCH_TRUSTEE_99999";
        ExpectWin32Err(
            ADV::InvokeConvertAccessToSecurityDescriptorA(nullptr, nullptr, nullptr, nullptr, std::bit_cast<std::uintptr_t>(&outAccessSd)),
            "ConvertAccessToSecurityDescriptorA[null]");
        ScopedLocalMem accessSdGuard1{ outAccessSd };
        outAccessSd = nullptr;
        ExpectWin32Err(
            ADV::InvokeConvertAccessToSecurityDescriptorA(buf1.data(), buf2.data(), noSuchTrusteeA, nullptr, std::bit_cast<std::uintptr_t>(&outAccessSd)),
            "ConvertAccessToSecurityDescriptorA[missing_owner]");
        ScopedLocalMem accessSdGuard2{ outAccessSd };

        void* outP1 = nullptr;
        void* outP2 = nullptr;
        void* outP3 = nullptr;
        void* outP4 = nullptr;
        char* outC1 = nullptr;
        char* outC2 = nullptr;
        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessA(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ConvertSecurityDescriptorToAccessA[null]");
        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessA(0U, 0U, buf1.data(), &outP1, &outP2, &outC1, &outC2), "ConvertSecurityDescriptorToAccessA[empty]");

        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessNamedA(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ConvertSecurityDescriptorToAccessNamedA[null]");
        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessNamedA(1U, 1U, buf1.data(), &outP1, &outP2, &outC1, &outC2), "ConvertSecurityDescriptorToAccessNamedA[f1]");

        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessNamedW(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ConvertSecurityDescriptorToAccessNamedW[null]");
        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessNamedW(1U, 1U, buf1.data(), &outP1, &outP2, &outP3, &outP4), "ConvertSecurityDescriptorToAccessNamedW[f1]");

        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessW(0U, 0U, nullptr, nullptr, nullptr, nullptr, nullptr), "ConvertSecurityDescriptorToAccessW[null]");
        ExpectWin32Err(ADV::InvokeConvertSecurityDescriptorToAccessW(0U, 0U, buf1.data(), &outP1, &outP2, &outP3, &outP4), "ConvertSecurityDescriptorToAccessW[empty]");

        std::uint32_t outU32 = 0U;
        std::uint64_t outQ1 = 0ULL;
        std::uint64_t outQ2 = 0ULL;
        ExpectWin32Err(ADV::InvokeGetAccessPermissionsForObjectA(nullptr, 0U, nullptr, nullptr, nullptr, nullptr, 0U, nullptr, 0U), "GetAccessPermissionsForObjectA[null]");
        ExpectWin32Err(ADV::InvokeGetAccessPermissionsForObjectA(str1.data(), 0U, str1.data(), str2.data(), &outU32, &outQ1, 0U, &outQ2, 0U), "GetAccessPermissionsForObjectA[empty]");

        ExpectWin32Err(ADV::InvokeGetAccessPermissionsForObjectW(nullptr, 0U, 0U, nullptr, 0U, 0U, 0U, 0U, 0U), "GetAccessPermissionsForObjectW[null]");
        ExpectWin32Err(ADV::InvokeGetAccessPermissionsForObjectW(str1.data(), 0U, 0U, L"", 0U, 0U, 0U, 0U, 0U), "GetAccessPermissionsForObjectW[empty]");

        wchar_t* outW1 = nullptr;
        wchar_t* outW2 = nullptr;
        ExpectWin32Err(ADV::InvokeGetNamedSecurityInfoExA(nullptr, 0U, 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "GetNamedSecurityInfoExA[null]");
        ExpectWin32Err(ADV::InvokeGetNamedSecurityInfoExA(str1.data(), 1U, 1, str1.data(), str2.data(), buf1.data(), buf2.data(), &outC1, &outC2), "GetNamedSecurityInfoExA[f1]");

        ExpectWin32Err(ADV::InvokeGetNamedSecurityInfoExW(nullptr, 0U, 0, nullptr, 0U, 0U, 0U, nullptr, nullptr), "GetNamedSecurityInfoExW[null]");
        ExpectWin32Err(ADV::InvokeGetNamedSecurityInfoExW(str1.data(), 0U, 0, L"", 0U, 0U, 0U, &outW1, &outW2), "GetNamedSecurityInfoExW[empty]");

        ExpectWin32Err(ADV::InvokeGetSecurityInfoExA(nullptr, 0U, 0, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr), "GetSecurityInfoExA[null]");
        ExpectWin32Err(ADV::InvokeGetSecurityInfoExA(str1.data(), 1U, 1, str1.data(), str2.data(), buf1.data(), buf2.data(), &outC1, &outC2), "GetSecurityInfoExA[f1]");

        ExpectWin32Err(ADV::InvokeGetSecurityInfoExW(nullptr, 0U, 0, nullptr, 0U, 0U, 0U, nullptr, nullptr), "GetSecurityInfoExW[null]");
        ExpectWin32Err(ADV::InvokeGetSecurityInfoExW(str1.data(), 0U, 0, L"", 0U, 0U, 0U, &outW1, &outW2), "GetSecurityInfoExW[empty]");

        // drop_to_1 NT4 ACL mutators/queries (2nd distinct boundary)
        char* const oneEntryCount = std::bit_cast<char*>(static_cast<std::uintptr_t>(1U));
        ExpectWin32Err(ADV::InvokeSetEntriesInAccessListA(oneEntryCount, nullptr, 1U, nullptr, nullptr, &outP1), "SetEntriesInAccessListA[f1]");
        ExpectWin32Err(ADV::InvokeSetEntriesInAccessListW(oneEntryCount, nullptr, 1U, nullptr, nullptr, &outP1), "SetEntriesInAccessListW[f1]");
        ExpectWin32Err(ADV::InvokeSetEntriesInAuditListA(oneEntryCount, nullptr, 1U, nullptr, nullptr, &outP1), "SetEntriesInAuditListA[f1]");
        ExpectWin32Err(ADV::InvokeSetEntriesInAuditListW(oneEntryCount, nullptr, 1U, nullptr, nullptr, &outP1), "SetEntriesInAuditListW[f1]");
        ExpectWin32Err(ADV::InvokeSetNamedSecurityInfoExA(str1.data(), 1U, 1U, nullptr, nullptr, nullptr, nullptr, nullptr, &outP1), "SetNamedSecurityInfoExA[f1]");
        ExpectWin32Err(ADV::InvokeSetNamedSecurityInfoExW(str1.data(), 1U, 1U, L"", nullptr, nullptr, 0U, 0U, &outP1), "SetNamedSecurityInfoExW[f1]");
        ExpectWin32Err(ADV::InvokeSetSecurityInfoExA(str1.data(), 1U, 1U, nullptr, nullptr, nullptr, nullptr, nullptr, &outP1), "SetSecurityInfoExA[f1]");
        ExpectWin32Err(ADV::InvokeSetSecurityInfoExW(str1.data(), 1U, 1U, L"", nullptr, nullptr, 0U, 0U, &outP1), "SetSecurityInfoExW[f1]");
        ExpectWin32Err(ADV::InvokeTrusteeAccessToObjectA(str1.data(), 1U, str2.data(), nullptr, 1U, 0U), "TrusteeAccessToObjectA[f1]");
        ExpectWin32Err(ADV::InvokeTrusteeAccessToObjectW(str1.data(), 1U, L"", 0U, 1U, 0U), "TrusteeAccessToObjectW[f1]");
    }
}

// ============================================================================
// 3. Token, Impersonation, AccessCheck*, AuditAlarm*, Audit*, Lookups, Logon/Proc
// ============================================================================
TEST(Func_Raii_AdvApi32, TokenAccessCheckAuditLookupsAndLogon)
{
    // A. Live ImpersonateSelf -> OpenThreadToken -> RevertToSelf + ImpersonateLoggedOnUser + CheckTokenMembership + PrivilegeCheck
    ExpectBoolTrue(ADV::InvokeImpersonateSelf(SecurityImpersonation), "ImpersonateSelf[imp]");
    HANDLE rawThreadTok = nullptr;
    ExpectBoolTrue(ADV::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY | TOKEN_IMPERSONATE | TOKEN_ADJUST_PRIVILEGES | TOKEN_ADJUST_GROUPS, 1, &rawThreadTok), "OpenThreadToken[self]");
    ScopedWinHandle threadTok{ rawThreadTok };
    ExpectBoolTrue(ADV::InvokeRevertToSelf(), "RevertToSelf[self]");
    ASSERT_NE(threadTok.Get(), nullptr);

    ExpectBoolTrue(ADV::InvokeImpersonateLoggedOnUser(threadTok.Get()), "ImpersonateLoggedOnUser[thread_tok]");
    ExpectBoolTrue(ADV::InvokeRevertToSelf(), "RevertToSelf[after_imp]");
    ExpectBoolFalse(ADV::InvokeImpersonateNamedPipeClient(INVALID_HANDLE_VALUE), "ImpersonateNamedPipeClient[inv]");

    DWORD cbWorldSid = SECURITY_MAX_SID_SIZE;
    std::vector<std::uint8_t> worldSid(cbWorldSid, 0U);
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSid.data(), &cbWorldSid), 0);
    worldSid.resize(cbWorldSid);

    std::int32_t isMember = 0;
    ExpectBoolTrue(ADV::InvokeCheckTokenMembership(threadTok.Get(), worldSid.data(), &isMember), "CheckTokenMembership[world]");
    EXPECT_NE(isMember, 0);

    // AdjustTokenGroups / AdjustTokenPrivileges / SetTokenInformation boundaries on duplicated token
    {
        std::uint32_t retLen = 0U;
        ExpectBoolFalse(ADV::InvokeAdjustTokenGroups(nullptr, 0, nullptr, 0U, nullptr, &retLen), "AdjustTokenGroups[null]");
        ExpectBoolFalse(ADV::InvokeAdjustTokenPrivileges(nullptr, 0, nullptr, 0U, nullptr, &retLen), "AdjustTokenPrivileges[null]");
        ExpectBoolFalse(ADV::InvokeSetTokenInformation(nullptr, 0U, nullptr, 0U), "SetTokenInformation[null]");
    }

    // AreAnyAccessesGranted
    ExpectBoolTrue(ADV::InvokeAreAnyAccessesGranted(FILE_GENERIC_READ | FILE_GENERIC_WRITE, FILE_GENERIC_READ), "AreAnyAccessesGranted[hit]");
    ExpectBoolFalse(ADV::InvokeAreAnyAccessesGranted(FILE_GENERIC_READ, DELETE), "AreAnyAccessesGranted[miss]");

    // B. Live AccessCheck + AccessCheckByType (drop_to_0!) + AccessCheckByTypeResultList (drop_to_0!)
    {
        void* rawSd = nullptr;
        std::uint32_t cbSd = 0U;
        ExpectBoolTrue(ADV::InvokeConvertStringSecurityDescriptorToSecurityDescriptorW(L"O:BAG:BAD:(A;;FR;;;WD)", 1U, &rawSd, &cbSd), "ConvertStringSd[access_check]");
        ScopedLocalMem sdGuard{ rawSd };

        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        PRIVILEGE_SET privSet{};
        std::uint32_t privLen = sizeof(privSet);
        std::uint32_t granted = 0U;
        std::int32_t accessStatus = 0;
        ExpectBoolTrue(
            ADV::InvokeAccessCheck(rawSd, threadTok.Get(), FILE_GENERIC_READ, &gm, &privSet, &privLen, &granted, &accessStatus),
            "AccessCheck[live_read]");
        EXPECT_NE(accessStatus, 0);

        // AccessCheckByType (drop_to_0): live positive + null negative
        privLen = sizeof(privSet);
        granted = 0U;
        accessStatus = 0;
        ExpectBoolTrue(
            ADV::InvokeAccessCheckByType(rawSd, nullptr, threadTok.Get(), FILE_GENERIC_READ, nullptr, 0U, &gm, &privSet, &privLen, &granted, &accessStatus),
            "AccessCheckByType[live_read]");
        EXPECT_NE(accessStatus, 0);
        ExpectBoolFalse(
            ADV::InvokeAccessCheckByType(nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr),
            "AccessCheckByType[null]");

        // AccessCheckByTypeResultList (drop_to_0): live positive + null negative
        GUID objTypeGuid{ 0x33445566U, 0x7788U, 0x99AAU, { 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x01U, 0x02U, 0x03U } };
        OBJECT_TYPE_LIST otl{};
        otl.Level = 0U;
        otl.Sbz = 0U;
        otl.ObjectType = &objTypeGuid;
        privLen = sizeof(privSet);
        std::uint32_t grantedList[1]{ 0U };
        std::uint32_t statusList[1]{ 1U };
        ExpectBoolTrue(
            ADV::InvokeAccessCheckByTypeResultList(rawSd, nullptr, threadTok.Get(), FILE_GENERIC_READ, &otl, 1U, &gm, &privSet, &privLen, grantedList, statusList),
            "AccessCheckByTypeResultList[live_read]");
        EXPECT_EQ(statusList[0], 0U);
        ExpectBoolFalse(
            ADV::InvokeAccessCheckByTypeResultList(nullptr, nullptr, nullptr, 0U, nullptr, 0U, nullptr, nullptr, nullptr, nullptr, nullptr),
            "AccessCheckByTypeResultList[null]");

        // AccessCheckAndAuditAlarmA/W (drop_to_0) & AccessCheckByType*AuditAlarm* (drop_to_1)
        // & ObjectClose/Delete/Open/PrivilegeAuditAlarmA/W (drop_to_0) & PrivilegedServiceAuditAlarmA/W (drop_to_0)
        // Use ScopedRestrictedThreadToken in same scope and ALWAYS reset() BEFORE GTest assertions!
        {
            char objTypeA[] = "CbntType";
            char objNameA[] = "CbntObj";
            wchar_t objTypeW[] = L"CbntType";
            wchar_t objNameW[] = L"CbntObj";
            std::int32_t genClose = 0;
            std::uint32_t statusU = 0U;
            std::uint32_t handleTag = 1U;

            std::optional<Fix::ScopedRestrictedThreadToken> restr;
            restr.emplace();
            const bool restrOk1 = restr->Active();
            const auto rAcA1 = ADV::InvokeAccessCheckAndAuditAlarmA("CbntSub", &handleTag, objTypeA, objNameA, rawSd, FILE_GENERIC_READ, &gm, 0, &granted, &accessStatus, &genClose);
            const auto rAcA2 = ADV::InvokeAccessCheckAndAuditAlarmA("CbntSub2", &handleTag, objTypeA, objNameA, rawSd, FILE_GENERIC_WRITE, &gm, 1, &granted, &accessStatus, &genClose);
            const auto rAcW1 = ADV::InvokeAccessCheckAndAuditAlarmW(L"CbntSub", &handleTag, objTypeW, objNameW, rawSd, FILE_GENERIC_READ, &gm, 0, &granted, &accessStatus, &genClose);
            const auto rAcW2 = ADV::InvokeAccessCheckAndAuditAlarmW(L"CbntSub2", &handleTag, objTypeW, objNameW, rawSd, FILE_GENERIC_WRITE, &gm, 1, &granted, &accessStatus, &genClose);
            restr.reset();
            ASSERT_TRUE(restrOk1);
            ExpectBoolFalse(rAcA1, "AccessCheckAndAuditAlarmA[read]");
            ExpectBoolFalse(rAcA2, "AccessCheckAndAuditAlarmA[write]");
            ExpectBoolFalse(rAcW1, "AccessCheckAndAuditAlarmW[read]");
            ExpectBoolFalse(rAcW2, "AccessCheckAndAuditAlarmW[write]");

            restr.emplace();
            const bool restrOk2 = restr->Active();
            const auto rAcBtA = ADV::InvokeAccessCheckByTypeAndAuditAlarmA("CbntSub", &handleTag, "Obj", "Name", rawSd, nullptr, FILE_GENERIC_WRITE, 0U, 0U, nullptr, 0U, &gm, 1, &granted, &accessStatus, &genClose);
            const auto rAcBtW = ADV::InvokeAccessCheckByTypeAndAuditAlarmW(L"CbntSub", &handleTag, L"Obj", L"Name", rawSd, nullptr, FILE_GENERIC_WRITE, 0U, 0U, nullptr, 0U, &gm, 1, &granted, &accessStatus, &genClose);
            const auto rAcRlA = ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmA("CbntSub", &handleTag, "Obj", "Name", rawSd, nullptr, FILE_GENERIC_WRITE, 0U, 0U, nullptr, 0U, &gm, 1, &granted, &statusU, &genClose);
            const auto rAcRlW = ADV::InvokeAccessCheckByTypeResultListAndAuditAlarmW(L"CbntSub", &handleTag, L"Obj", L"Name", rawSd, nullptr, FILE_GENERIC_WRITE, 0U, 0U, nullptr, 0U, &gm, 1, &granted, &statusU, &genClose);
            restr.reset();
            ASSERT_TRUE(restrOk2);
            ExpectBoolFalse(rAcBtA, "AccessCheckByTypeAndAuditAlarmA[restricted]");
            ExpectBoolFalse(rAcBtW, "AccessCheckByTypeAndAuditAlarmW[restricted]");
            ExpectBoolFalse(rAcRlA, "AccessCheckByTypeResultListAndAuditAlarmA[restricted]");
            ExpectBoolFalse(rAcRlW, "AccessCheckByTypeResultListAndAuditAlarmW[restricted]");

            restr.emplace();
            const bool restrOk3 = restr->Active();
            const auto rObjCloseA0 = ADV::InvokeObjectCloseAuditAlarmA(nullptr, nullptr, 0);
            const auto rObjCloseA1 = ADV::InvokeObjectCloseAuditAlarmA("CbntSub", &handleTag, 1);
            const auto rObjCloseW0 = ADV::InvokeObjectCloseAuditAlarmW(nullptr, nullptr, 0);
            const auto rObjCloseW1 = ADV::InvokeObjectCloseAuditAlarmW(L"CbntSub", &handleTag, 1);
            restr.reset();
            ASSERT_TRUE(restrOk3);
            ExpectBoolTrue(rObjCloseA0, "ObjectCloseAuditAlarmA[gen0]");
            ExpectBoolFalse(rObjCloseA1, "ObjectCloseAuditAlarmA[gen1_restricted]");
            ExpectBoolTrue(rObjCloseW0, "ObjectCloseAuditAlarmW[gen0]");
            ExpectBoolFalse(rObjCloseW1, "ObjectCloseAuditAlarmW[gen1_restricted]");

            restr.emplace();
            const bool restrOk4 = restr->Active();
            const auto rObjDelA0 = ADV::InvokeObjectDeleteAuditAlarmA(nullptr, nullptr, 0);
            const auto rObjDelA1 = ADV::InvokeObjectDeleteAuditAlarmA("CbntSub", &handleTag, 1);
            const auto rObjDelW0 = ADV::InvokeObjectDeleteAuditAlarmW(nullptr, nullptr, 0);
            const auto rObjDelW1 = ADV::InvokeObjectDeleteAuditAlarmW(L"CbntSub", &handleTag, 1);
            restr.reset();
            ASSERT_TRUE(restrOk4);
            ExpectBoolTrue(rObjDelA0, "ObjectDeleteAuditAlarmA[gen0]");
            ExpectBoolFalse(rObjDelA1, "ObjectDeleteAuditAlarmA[gen1_restricted]");
            ExpectBoolTrue(rObjDelW0, "ObjectDeleteAuditAlarmW[gen0]");
            ExpectBoolFalse(rObjDelW1, "ObjectDeleteAuditAlarmW[gen1_restricted]");

            restr.emplace();
            const bool restrOk5 = restr->Active();
            const auto rObjOpenA1 = ADV::InvokeObjectOpenAuditAlarmA(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0, 0, &genClose);
            const auto rObjOpenA2 = ADV::InvokeObjectOpenAuditAlarmA("CbntSub", &handleTag, objTypeA, objNameA, rawSd, INVALID_HANDLE_VALUE, 0U, 0U, nullptr, 0, 0, &genClose);
            const auto rObjOpenW1 = ADV::InvokeObjectOpenAuditAlarmW(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0U, 0U, nullptr, 0, 0, &genClose);
            const auto rObjOpenW2 = ADV::InvokeObjectOpenAuditAlarmW(L"CbntSub", &handleTag, objTypeW, objNameW, rawSd, INVALID_HANDLE_VALUE, 0U, 0U, nullptr, 0, 0, &genClose);
            restr.reset();
            ASSERT_TRUE(restrOk5);
            ExpectBoolFalse(rObjOpenA1, "ObjectOpenAuditAlarmA[null]");
            ExpectBoolFalse(rObjOpenA2, "ObjectOpenAuditAlarmA[inv]");
            ExpectBoolFalse(rObjOpenW1, "ObjectOpenAuditAlarmW[null]");
            ExpectBoolFalse(rObjOpenW2, "ObjectOpenAuditAlarmW[inv]");

            restr.emplace();
            const bool restrOk6 = restr->Active();
            const auto rObjPrivA1 = ADV::InvokeObjectPrivilegeAuditAlarmA("CbntSub", nullptr, INVALID_HANDLE_VALUE, 0U, nullptr, 0);
            const auto rObjPrivA2 = ADV::InvokeObjectPrivilegeAuditAlarmA("", &handleTag, INVALID_HANDLE_VALUE, 0U, &privSet, 0);
            const auto rObjPrivW1 = ADV::InvokeObjectPrivilegeAuditAlarmW(L"CbntSub", nullptr, INVALID_HANDLE_VALUE, 0U, nullptr, 0);
            const auto rObjPrivW2 = ADV::InvokeObjectPrivilegeAuditAlarmW(L"", &handleTag, INVALID_HANDLE_VALUE, 0U, &privSet, 0);
            restr.reset();
            ASSERT_TRUE(restrOk6);
            ExpectBoolFalse(rObjPrivA1, "ObjectPrivilegeAuditAlarmA[null_ps]");
            ExpectBoolFalse(rObjPrivA2, "ObjectPrivilegeAuditAlarmA[inv]");
            ExpectBoolFalse(rObjPrivW1, "ObjectPrivilegeAuditAlarmW[null_ps]");
            ExpectBoolFalse(rObjPrivW2, "ObjectPrivilegeAuditAlarmW[inv]");

            restr.emplace();
            const bool restrOk7 = restr->Active();
            const auto rPrivSvcA1 = ADV::InvokePrivilegedServiceAuditAlarmA("CbntSub", "CbntSvc", INVALID_HANDLE_VALUE, nullptr, 0);
            const auto rPrivSvcA2 = ADV::InvokePrivilegedServiceAuditAlarmA("", "", INVALID_HANDLE_VALUE, &privSet, 0);
            const auto rPrivSvcW1 = ADV::InvokePrivilegedServiceAuditAlarmW(L"CbntSub", L"CbntSvc", INVALID_HANDLE_VALUE, nullptr, 0);
            const auto rPrivSvcW2 = ADV::InvokePrivilegedServiceAuditAlarmW(L"", L"", INVALID_HANDLE_VALUE, &privSet, 0);
            restr.reset();
            ASSERT_TRUE(restrOk7);
            ExpectBoolFalse(rPrivSvcA1, "PrivilegedServiceAuditAlarmA[null_ps]");
            ExpectBoolFalse(rPrivSvcA2, "PrivilegedServiceAuditAlarmA[inv]");
            ExpectBoolFalse(rPrivSvcW1, "PrivilegedServiceAuditAlarmW[null_ps]");
            ExpectBoolFalse(rPrivSvcW2, "PrivilegedServiceAuditAlarmW[inv]");
        }
    }

    // C. AdvApi32 Audit* (drop_to_0: AuditComputeEffectivePolicyBySid/ByToken, AuditQueryGlobalSaclA/W, AuditQueryPerUserPolicy, AuditQuerySystemPolicy;
    //    drop_to_1: AuditLookupCategoryIdFromCategoryGuid)
    {
        GUID zeroGuid{};
        std::array<std::uint8_t, 32> badSid{};
        void* pOut = nullptr;
        ACL* pSaclOut = nullptr;
        ExpectLowByteFalse(ADV::InvokeAuditComputeEffectivePolicyBySid(nullptr, nullptr, 0U, nullptr), "AuditComputeEffectivePolicyBySid[null]");
        ExpectLowByteFalse(ADV::InvokeAuditComputeEffectivePolicyBySid(badSid.data(), &zeroGuid, 1U, &pOut), "AuditComputeEffectivePolicyBySid[bad]");
        ScopedAuditMem g1{ pOut };

        ExpectLowByteFalse(ADV::InvokeAuditComputeEffectivePolicyByToken(nullptr, nullptr, 0U, nullptr), "AuditComputeEffectivePolicyByToken[null]");
        ExpectLowByteFalse(ADV::InvokeAuditComputeEffectivePolicyByToken(INVALID_HANDLE_VALUE, &zeroGuid, 0U, &pOut), "AuditComputeEffectivePolicyByToken[inv]");

        ExpectLowByteFalse(ADV::InvokeAuditQueryGlobalSaclA(nullptr, nullptr), "AuditQueryGlobalSaclA[null]");
        ExpectLowByteFalse(ADV::InvokeAuditQueryGlobalSaclA("CbntMissingObj", &pSaclOut), "AuditQueryGlobalSaclA[missing]");
        ExpectLowByteFalse(ADV::InvokeAuditQueryGlobalSaclW(nullptr, nullptr), "AuditQueryGlobalSaclW[null]");
        ExpectLowByteFalse(ADV::InvokeAuditQueryGlobalSaclW(L"CbntMissingObj", &pSaclOut), "AuditQueryGlobalSaclW[missing]");

        ExpectLowByteFalse(ADV::InvokeAuditQueryPerUserPolicy(nullptr, nullptr, 0U, nullptr), "AuditQueryPerUserPolicy[null]");
        ExpectLowByteFalse(ADV::InvokeAuditQueryPerUserPolicy(badSid.data(), &zeroGuid, 1U, &pOut), "AuditQueryPerUserPolicy[bad]");

        ExpectLowByteFalse(ADV::InvokeAuditQuerySystemPolicy(nullptr, 0U, nullptr), "AuditQuerySystemPolicy[null]");
        ExpectLowByteFalse(ADV::InvokeAuditQuerySystemPolicy(&zeroGuid, 1U, &pOut), "AuditQuerySystemPolicy[zero_guid]");

        std::uint32_t catId = 0U;
        ExpectLowByteFalse(ADV::InvokeAuditLookupCategoryIdFromCategoryGuid(&zeroGuid, &catId), "AuditLookupCategoryIdFromCategoryGuid[zero]");
    }

    // D. Two-phase buffer-sizing for LookupAccountNameA/W, LookupAccountSidA/W, LookupPrivilege*, GetUserNameA, PrivilegeCheck
    {
        std::uint32_t cbSid = 0U;
        std::uint32_t cchDom = 0U;
        std::uint32_t snu = 0U;
        ExpectBoolFalse(ADV::InvokeLookupAccountNameA(nullptr, "Administrators", nullptr, &cbSid, nullptr, &cchDom, &snu), "LookupAccountNameA[size]");
        ASSERT_GT(cbSid, 0U);
        std::vector<std::uint8_t> sidA(cbSid, 0U);
        std::vector<char> domA(static_cast<std::size_t>(cchDom) + 1U, '\0');
        std::uint32_t cbSidOut = cbSid;
        std::uint32_t cchDomOut = cchDom + 1U;
        ExpectBoolTrue(ADV::InvokeLookupAccountNameA(nullptr, "Administrators", sidA.data(), &cbSidOut, domA.data(), &cchDomOut, &snu), "LookupAccountNameA[fill]");

        std::uint32_t cchName = 0U;
        cchDom = 0U;
        ExpectBoolFalse(ADV::InvokeLookupAccountSidA(nullptr, sidA.data(), nullptr, &cchName, nullptr, &cchDom, &snu), "LookupAccountSidA[size]");
        ASSERT_GT(cchName, 0U);
        std::vector<char> nameA(static_cast<std::size_t>(cchName) + 1U, '\0');
        domA.assign(static_cast<std::size_t>(cchDom) + 1U, '\0');
        std::uint32_t cchNameOut = cchName + 1U;
        cchDomOut = cchDom + 1U;
        ExpectBoolTrue(ADV::InvokeLookupAccountSidA(nullptr, sidA.data(), nameA.data(), &cchNameOut, domA.data(), &cchDomOut, &snu), "LookupAccountSidA[fill]");
        EXPECT_STREQ(nameA.data(), "Administrators");

        cbSid = 0U;
        cchDom = 0U;
        ExpectBoolFalse(ADV::InvokeLookupAccountNameW(nullptr, L"Administrators", nullptr, &cbSid, nullptr, &cchDom, &snu), "LookupAccountNameW[size]");
        ASSERT_GT(cbSid, 0U);
        std::vector<std::uint8_t> sidW(cbSid, 0U);
        std::vector<wchar_t> domW(static_cast<std::size_t>(cchDom) + 1U, L'\0');
        cbSidOut = cbSid;
        cchDomOut = cchDom + 1U;
        ExpectBoolTrue(ADV::InvokeLookupAccountNameW(nullptr, L"Administrators", sidW.data(), &cbSidOut, domW.data(), &cchDomOut, &snu), "LookupAccountNameW[fill]");

        cchName = 0U;
        cchDom = 0U;
        ExpectBoolFalse(ADV::InvokeLookupAccountSidW(nullptr, sidW.data(), nullptr, &cchName, nullptr, &cchDom, &snu), "LookupAccountSidW[size]");
        ASSERT_GT(cchName, 0U);
        std::vector<wchar_t> nameW(static_cast<std::size_t>(cchName) + 1U, L'\0');
        domW.assign(static_cast<std::size_t>(cchDom) + 1U, L'\0');
        cchNameOut = cchName + 1U;
        cchDomOut = cchDom + 1U;
        ExpectBoolTrue(ADV::InvokeLookupAccountSidW(nullptr, sidW.data(), nameW.data(), &cchNameOut, domW.data(), &cchDomOut, &snu), "LookupAccountSidW[fill]");
        EXPECT_STREQ(nameW.data(), L"Administrators");

        // LookupPrivilegeValueA -> LookupPrivilegeNameA (2-phase) -> LookupPrivilegeDisplayNameA/W (2-phase) -> PrivilegeCheck
        LUID chgLuid{};
        ExpectBoolTrue(ADV::InvokeLookupPrivilegeValueA(nullptr, "SeChangeNotifyPrivilege", &chgLuid), "LookupPrivilegeValueA[SeChangeNotify]");

        std::uint32_t cchPrivA = 0U;
        ExpectBoolFalse(ADV::InvokeLookupPrivilegeNameA(nullptr, &chgLuid, nullptr, &cchPrivA), "LookupPrivilegeNameA[size]");
        ASSERT_GT(cchPrivA, 0U);
        std::vector<char> privNameA(static_cast<std::size_t>(cchPrivA) + 1U, '\0');
        std::uint32_t cchPrivAOut = cchPrivA + 1U;
        ExpectBoolTrue(ADV::InvokeLookupPrivilegeNameA(nullptr, &chgLuid, privNameA.data(), &cchPrivAOut), "LookupPrivilegeNameA[fill]");
        EXPECT_STREQ(privNameA.data(), "SeChangeNotifyPrivilege");

        std::uint32_t cchDispA = 0U;
        std::uint32_t langId = 0U;
        ExpectBoolFalse(ADV::InvokeLookupPrivilegeDisplayNameA(nullptr, "SeChangeNotifyPrivilege", nullptr, &cchDispA, &langId), "LookupPrivilegeDisplayNameA[size]");
        ASSERT_GT(cchDispA, 0U);
        std::vector<char> dispA(static_cast<std::size_t>(cchDispA) + 1U, '\0');
        std::uint32_t cchDispAOut = cchDispA + 1U;
        ExpectBoolTrue(ADV::InvokeLookupPrivilegeDisplayNameA(nullptr, "SeChangeNotifyPrivilege", dispA.data(), &cchDispAOut, &langId), "LookupPrivilegeDisplayNameA[fill]");

        std::uint32_t cchDispW = 0U;
        ExpectBoolFalse(ADV::InvokeLookupPrivilegeDisplayNameW(nullptr, L"SeChangeNotifyPrivilege", nullptr, &cchDispW, &langId), "LookupPrivilegeDisplayNameW[size]");
        ASSERT_GT(cchDispW, 0U);
        std::vector<wchar_t> dispW(static_cast<std::size_t>(cchDispW) + 1U, L'\0');
        std::uint32_t cchDispWOut = cchDispW + 1U;
        ExpectBoolTrue(ADV::InvokeLookupPrivilegeDisplayNameW(nullptr, L"SeChangeNotifyPrivilege", dispW.data(), &cchDispWOut, &langId), "LookupPrivilegeDisplayNameW[fill]");

        PRIVILEGE_SET ps{};
        ps.PrivilegeCount = 1U;
        ps.Control = PRIVILEGE_SET_ALL_NECESSARY;
        ps.Privilege[0].Luid = chgLuid;
        ps.Privilege[0].Attributes = 0U;
        std::int32_t hasPriv = 0;
        ExpectBoolTrue(ADV::InvokePrivilegeCheck(threadTok.Get(), &ps, &hasPriv), "PrivilegeCheck[SeChangeNotify]");

        // GetUserNameA (2-phase!)
        std::uint32_t cchUser = 0U;
        ExpectBoolFalse(ADV::InvokeGetUserNameA(nullptr, &cchUser), "GetUserNameA[size]");
        ASSERT_GT(cchUser, 0U);
        std::vector<char> userBuf(static_cast<std::size_t>(cchUser) + 1U, '\0');
        std::uint32_t cchUserOut = cchUser + 1U;
        ExpectBoolTrue(ADV::InvokeGetUserNameA(userBuf.data(), &cchUserOut), "GetUserNameA[fill]");
        EXPECT_GT(std::strlen(userBuf.data()), 0U);
    }

    // E. LogonUser*, CreateProcessAsUserW/WithLogonW/WithTokenW, NpGetUserName (2nd distinct boundary calls)
    {
        HANDLE hLogon = nullptr;
        QUOTA_LIMITS ql{};
        ExpectBoolFalse(ADV::InvokeLogonUserA("CbntBadUser", ".", "BadPass", LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &hLogon), "LogonUserA[bad]");
        ExpectBoolFalse(ADV::InvokeLogonUserW(L"CbntBadUser", L".", L"BadPass", LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &hLogon), "LogonUserW[bad]");
        ExpectBoolFalse(ADV::InvokeLogonUserExA("CbntBadUser", ".", "BadPass", LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &hLogon, nullptr, nullptr, nullptr, &ql), "LogonUserExA[bad]");
        ExpectBoolFalse(ADV::InvokeLogonUserExW(L"CbntBadUser", L".", L"BadPass", LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &hLogon, nullptr, nullptr, nullptr, &ql), "LogonUserExW[bad]");
        ExpectBoolFalse(ADV::InvokeLogonUserExExW(L"CbntBadUser", L".", L"BadPass", LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, nullptr, &hLogon, nullptr, nullptr, nullptr, &ql), "LogonUserExExW[bad]");

        STARTUPINFOW siW{};
        siW.cb = sizeof(siW);
        PROCESS_INFORMATION pi{};
        ExpectBoolFalse(ADV::InvokeCreateProcessAsUserW(INVALID_HANDLE_VALUE, L"Z:\\cbnt_none.exe", nullptr, nullptr, nullptr, 0, 0U, nullptr, nullptr, &siW, &pi), "CreateProcessAsUserW[inv]");
        ExpectBoolFalse(ADV::InvokeCreateProcessWithLogonW(L"CbntBad", L".", L"BadPass", LOGON_WITH_PROFILE, L"Z:\\cbnt_none.exe", nullptr, 0U, nullptr, nullptr, &siW, &pi), "CreateProcessWithLogonW[bad]");
        ExpectBoolFalse(ADV::InvokeCreateProcessWithTokenW(INVALID_HANDLE_VALUE, LOGON_WITH_PROFILE, L"Z:\\cbnt_none.exe", nullptr, 0U, nullptr, nullptr, &siW, &pi), "CreateProcessWithTokenW[inv]");

        std::array<wchar_t, 64> npBuf{};
        ExpectLowByteFalse(ADV::InvokeNpGetUserName(INVALID_HANDLE_VALUE, npBuf.data(), 64U), "NpGetUserName[inv]");
    }
}
