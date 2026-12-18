/// @file FuncRaii_KernelBase_SecurityAclToken.cpp
/// @brief Strongly-typed C++23 RAII functional and boundary Google Tests for `kernelbase.dll` (Security, ACL, SID, SD, Token & Boundary).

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

TEST(Func_RaiiKernelBase_SecurityAclToken, LiveAclAceSidAndSecurityDescriptors)
{
    ScopedHandleLeakGuard leakGuard;

    // 1. SID creation, inspection, copy, well-known checks, and RAII cleanup
    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> worldSid{};
    DWORD worldSidLen = static_cast<DWORD>(worldSid.size());
    ASSERT_NE(::CreateWellKnownSid(WinWorldSid, nullptr, worldSid.data(), &worldSidLen), 0);

    std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> adminSid{};
    DWORD adminSidLen = static_cast<DWORD>(adminSid.size());
    ASSERT_NE(::CreateWellKnownSid(WinBuiltinAdministratorsSid, nullptr, adminSid.data(), &adminSidLen), 0);

    ExpectValEq(KB::InvokeGetSidLengthRequired(1U), static_cast<std::uint32_t>(::GetSidLengthRequired(1U)), "GetSidLengthRequired[1]");
    ExpectValEq(KB::InvokeGetSidLengthRequired(2U), static_cast<std::uint32_t>(::GetSidLengthRequired(2U)), "GetSidLengthRequired[2]");

    ExpectValEq(KB::InvokeGetLengthSid(worldSid.data()), static_cast<std::uint32_t>(worldSidLen), "GetLengthSid[world]");
    ExpectValEq(KB::InvokeGetLengthSid(adminSid.data()), static_cast<std::uint32_t>(adminSidLen), "GetLengthSid[admin]");

    {
        const auto authWorld = KB::InvokeGetSidIdentifierAuthority(worldSid.data());
        ExpectPtrNonNull(authWorld, "GetSidIdentifierAuthority[world]");
        const auto authAdmin = KB::InvokeGetSidIdentifierAuthority(adminSid.data());
        ExpectPtrNonNull(authAdmin, "GetSidIdentifierAuthority[admin]");

        const auto cntWorld = KB::InvokeGetSidSubAuthorityCount(worldSid.data());
        ExpectPtrNonNull(cntWorld, "GetSidSubAuthorityCount[world]");
        if (cntWorld.has_value() && *cntWorld != nullptr)
        {
            EXPECT_EQ(**cntWorld, 1U);
        }
        const auto cntAdmin = KB::InvokeGetSidSubAuthorityCount(adminSid.data());
        ExpectPtrNonNull(cntAdmin, "GetSidSubAuthorityCount[admin]");
        if (cntAdmin.has_value() && *cntAdmin != nullptr)
        {
            EXPECT_EQ(**cntAdmin, 2U);
        }
    }

    ExpectBoolTrue(KB::InvokeIsWellKnownSid(worldSid.data(), static_cast<std::uint32_t>(WinWorldSid)), "IsWellKnownSid[world_match]");
    ExpectBoolFalse(KB::InvokeIsWellKnownSid(worldSid.data(), static_cast<std::uint32_t>(WinLocalSystemSid)), "IsWellKnownSid[world_mismatch]");

    {
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> copiedSid{};
        ExpectBoolTrue(KB::InvokeCopySid(static_cast<std::uint32_t>(copiedSid.size()), copiedSid.data(), worldSid.data()), "CopySid[live]");
        EXPECT_NE(::EqualSid(copiedSid.data(), worldSid.data()), 0);
        ExpectBoolFalse(KB::InvokeCopySid(2U, copiedSid.data(), worldSid.data()), "CopySid[small_buf]");
    }

    {
        SID_IDENTIFIER_AUTHORITY ntAuth = SECURITY_NT_AUTHORITY;
        std::array<std::uint8_t, SECURITY_MAX_SID_SIZE> initSidBuf{};
        ExpectBoolTrue(KB::InvokeInitializeSid(initSidBuf.data(), &ntAuth, 1U), "InitializeSid[live]");
        ExpectBoolFalse(KB::InvokeInitializeSid(initSidBuf.data(), &ntAuth, 16U), "InitializeSid[invalid_subauth]");

        void* allocSid = nullptr;
        ExpectBoolTrue(KB::InvokeAllocateAndInitializeSid(&ntAuth, 1U, SECURITY_LOCAL_SYSTEM_RID, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &allocSid), "AllocateAndInitializeSid[live]");
        ASSERT_NE(allocSid, nullptr);
        ExpectPtrNull(KB::InvokeFreeSid(allocSid), "FreeSid[live]");
        ExpectBoolFalse(KB::InvokeAllocateAndInitializeSid(&ntAuth, 16U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &allocSid), "AllocateAndInitializeSid[invalid_count]");
        ExpectPtrNull(KB::InvokeFreeSid(nullptr), "FreeSid[null]");
    }

    // 2. Live ACL + ACE family (InitializeAcl, AddAccessAllowedAce, Object/Audit/ScopedPolicy/ResourceAttribute ACEs, DeleteAce, GetAppContainerAce)
    {
        AlignedAclBuf aclBuf{};
        ExpectBoolTrue(KB::InvokeInitializeAcl(&aclBuf.hdr, static_cast<std::uint32_t>(sizeof(aclBuf)), ACL_REVISION), "InitializeAcl[rev2]");
        ExpectBoolTrue(KB::InvokeAddAccessAllowedAce(&aclBuf.hdr, ACL_REVISION, GENERIC_READ, worldSid.data()), "AddAccessAllowedAce[live]");
        ExpectBoolTrue(KB::InvokeAddAuditAccessAce(&aclBuf.hdr, ACL_REVISION, GENERIC_READ, worldSid.data(), TRUE, FALSE), "AddAuditAccessAce[live]");
        ExpectBoolTrue(KB::InvokeAddAuditAccessAceEx(&aclBuf.hdr, ACL_REVISION, OBJECT_INHERIT_ACE, GENERIC_READ, worldSid.data(), TRUE, TRUE), "AddAuditAccessAceEx[live]");
        ExpectBoolTrue(KB::InvokeDeleteAce(&aclBuf.hdr, 0U), "DeleteAce[index0]");
        ExpectBoolFalse(KB::InvokeDeleteAce(&aclBuf.hdr, 99U), "DeleteAce[invalid_oob]");

        ExpectBoolFalse(KB::InvokeInitializeAcl(&aclBuf.hdr, 4U, ACL_REVISION), "InitializeAcl[small_buf]");
        // ntdll!RtlAdd*Ace validates unsigned AceRevision <= MAX_ACL_REVISION (4), so 0U succeeds; 0xFFU fails with STATUS_REVISION_MISMATCH.
        ExpectBoolFalse(KB::InvokeAddAccessAllowedAce(&aclBuf.hdr, 0xFFU, GENERIC_READ, worldSid.data()), "AddAccessAllowedAce[invalid_rev]");
        ExpectBoolFalse(KB::InvokeAddAuditAccessAce(&aclBuf.hdr, 0xFFU, GENERIC_READ, worldSid.data(), TRUE, FALSE), "AddAuditAccessAce[invalid_rev]");
        ExpectBoolFalse(KB::InvokeAddAuditAccessAceEx(&aclBuf.hdr, 0xFFU, 0U, GENERIC_READ, worldSid.data(), TRUE, FALSE), "AddAuditAccessAceEx[invalid_rev]");

        // ACL_REVISION_DS for Object ACEs
        AlignedAclBuf dsAcl{};
        ExpectBoolTrue(KB::InvokeInitializeAcl(&dsAcl.hdr, static_cast<std::uint32_t>(sizeof(dsAcl)), ACL_REVISION_DS), "InitializeAcl[rev_ds]");
        GUID objGuid{ 0x11223344U, 0x5566U, 0x7788U, { 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U } };
        ExpectBoolTrue(KB::InvokeAddAccessAllowedObjectAce(&dsAcl.hdr, ACL_REVISION_DS, 0U, GENERIC_READ, &objGuid, nullptr, worldSid.data()), "AddAccessAllowedObjectAce[live_opt_null]");
        ExpectBoolTrue(KB::InvokeAddAccessAllowedObjectAce(&dsAcl.hdr, ACL_REVISION_DS, OBJECT_INHERIT_ACE, GENERIC_READ, &objGuid, &objGuid, worldSid.data()), "AddAccessAllowedObjectAce[live_both_guids]");
        ExpectBoolFalse(KB::InvokeAddAccessAllowedObjectAce(&dsAcl.hdr, 0xFFU, 0U, GENERIC_READ, nullptr, nullptr, worldSid.data()), "AddAccessAllowedObjectAce[invalid_rev]");

        ExpectBoolTrue(KB::InvokeAddAccessDeniedObjectAce(&dsAcl.hdr, ACL_REVISION_DS, 0U, GENERIC_WRITE, &objGuid, nullptr, worldSid.data()), "AddAccessDeniedObjectAce[live_opt_null]");
        ExpectBoolFalse(KB::InvokeAddAccessDeniedObjectAce(&dsAcl.hdr, 0xFFU, 0U, GENERIC_WRITE, nullptr, nullptr, worldSid.data()), "AddAccessDeniedObjectAce[invalid_rev]");

        ExpectBoolTrue(KB::InvokeAddAuditAccessObjectAce(&dsAcl.hdr, ACL_REVISION_DS, 0U, GENERIC_READ, &objGuid, nullptr, worldSid.data(), TRUE, FALSE), "AddAuditAccessObjectAce[live_opt_null]");
        ExpectBoolFalse(KB::InvokeAddAuditAccessObjectAce(&dsAcl.hdr, 0xFFU, 0U, GENERIC_READ, nullptr, nullptr, worldSid.data(), TRUE, FALSE), "AddAuditAccessObjectAce[invalid_rev]");

        // ScopedPolicyID ACE (requires S-1-17-* scoped policy SID)
        SID_IDENTIFIER_AUTHORITY scopedAuth = { { 0, 0, 0, 0, 0, 17 } };
        void* scopedSid = nullptr;
        ASSERT_NE(::AllocateAndInitializeSid(&scopedAuth, 1U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, &scopedSid), 0);
        AlignedAclBuf saclBuf{};
        ASSERT_NE(::InitializeAcl(&saclBuf.hdr, static_cast<DWORD>(sizeof(saclBuf)), ACL_REVISION), 0);
        ExpectBoolTrue(KB::InvokeAddScopedPolicyIDAce(&saclBuf.hdr, ACL_REVISION, 0U, 0U, scopedSid), "AddScopedPolicyIDAce[live]");
        ExpectBoolFalse(KB::InvokeAddScopedPolicyIDAce(&saclBuf.hdr, 0xFFU, 0U, 0U, scopedSid), "AddScopedPolicyIDAce[invalid_rev]");
        ::FreeSid(scopedSid);

        // ResourceAttribute ACE (two-phase size query + fill)
        CLAIM_SECURITY_ATTRIBUTE_V1 attr{};
        wchar_t attrName[] = L"CBNT_RAII_ATTR";
        std::int64_t attrVal = 42LL;
        attr.Name = attrName;
        attr.ValueType = CLAIM_SECURITY_ATTRIBUTE_TYPE_INT64;
        attr.ValueCount = 1U;
        attr.Values.pInt64 = &attrVal;
        CLAIM_SECURITY_ATTRIBUTES_INFORMATION attrInfo{};
        attrInfo.Version = CLAIM_SECURITY_ATTRIBUTES_INFORMATION_VERSION_V1;
        attrInfo.AttributeCount = 1U;
        attrInfo.Attribute.pAttributeV1 = &attr;
        std::uint32_t reqLen = 0U;
        AlignedAclBuf tinyAcl{};
        ASSERT_NE(::InitializeAcl(&tinyAcl.hdr, 8U, ACL_REVISION), 0);
        ExpectBoolFalse(KB::InvokeAddResourceAttributeAce(&tinyAcl.hdr, ACL_REVISION, 0U, 0U, worldSid.data(), &attrInfo, &reqLen), "AddResourceAttributeAce[size_query]");
        AlignedAclBuf resAcl{};
        ASSERT_NE(::InitializeAcl(&resAcl.hdr, static_cast<DWORD>(sizeof(resAcl)), ACL_REVISION), 0);
        std::uint32_t outLen = 0U;
        ExpectBoolTrue(KB::InvokeAddResourceAttributeAce(&resAcl.hdr, ACL_REVISION, 0U, 0U, worldSid.data(), &attrInfo, &outLen), "AddResourceAttributeAce[fill]");
        EXPECT_GT(outLen, 0U);

        // GetAppContainerAce on valid ACL (no app-container ACE -> FALSE) + nullptr
        void* acAce = nullptr;
        std::uint32_t acIdx = 0U;
        ExpectBoolFalse(KB::InvokeGetAppContainerAce(&aclBuf.hdr, 0U, &acAce, &acIdx), "GetAppContainerAce[not_present]");
        ExpectBoolFalse(KB::InvokeGetAppContainerAce(nullptr, 0U, &acAce, &acIdx), "GetAppContainerAce[null]");
    }

    // 3. Security Descriptors (Init, Control, Dacl, Sacl, Owner, Group, Length, RMControl, MakeSelfRelative/MakeAbsolute/MakeAbsoluteSD2, IsValidRelative, MapGenericMask, QuerySecurityAccessMask)
    {
        SECURITY_DESCRIPTOR absSd{};
        ExpectBoolTrue(KB::InvokeInitializeSecurityDescriptor(&absSd, SECURITY_DESCRIPTOR_REVISION), "InitializeSecurityDescriptor[live]");
        ExpectBoolFalse(KB::InvokeInitializeSecurityDescriptor(&absSd, 0U), "InitializeSecurityDescriptor[invalid_rev]");

        AlignedAclBuf dacl{};
        ASSERT_NE(::InitializeAcl(&dacl.hdr, static_cast<DWORD>(sizeof(dacl)), ACL_REVISION), 0);
        ASSERT_NE(::AddAccessAllowedAce(&dacl.hdr, ACL_REVISION, GENERIC_ALL, worldSid.data()), 0);
        ASSERT_NE(::SetSecurityDescriptorDacl(&absSd, TRUE, &dacl.hdr, FALSE), 0);
        ASSERT_NE(::SetSecurityDescriptorOwner(&absSd, worldSid.data(), FALSE), 0);
        ASSERT_NE(::SetSecurityDescriptorGroup(&absSd, worldSid.data(), FALSE), 0);

        SECURITY_DESCRIPTOR badSd{};
        std::uint16_t ctrl = 0U;
        std::uint32_t rev = 0U;
        ExpectBoolTrue(KB::InvokeGetSecurityDescriptorControl(&absSd, &ctrl, &rev), "GetSecurityDescriptorControl[live]");
        EXPECT_EQ(rev, static_cast<std::uint32_t>(SECURITY_DESCRIPTOR_REVISION));
        ExpectBoolFalse(KB::InvokeGetSecurityDescriptorControl(&badSd, &ctrl, &rev), "GetSecurityDescriptorControl[bad_sd]");

        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorControl(&absSd, SE_DACL_PROTECTED, SE_DACL_PROTECTED), "SetSecurityDescriptorControl[set]");
        ExpectBoolTrue(KB::InvokeSetSecurityDescriptorControl(&absSd, SE_DACL_PROTECTED, 0U), "SetSecurityDescriptorControl[clear]");
        // ntdll!RtlSetControlSecurityDescriptor validates (ControlBitsOfInterest & 0xFFFFC03F) == 0
        // rather than checking sd->Revision; SE_DACL_PRESENT (0x0004) deterministically returns ERROR_INVALID_PARAMETER.
        ExpectBoolFalse(KB::InvokeSetSecurityDescriptorControl(&absSd, SE_DACL_PRESENT, SE_DACL_PRESENT), "SetSecurityDescriptorControl[invalid_bits]");

        std::int32_t present = 0;
        std::int32_t defaulted = 0;
        ACL* outAcl = nullptr;
        ExpectBoolTrue(KB::InvokeGetSecurityDescriptorDacl(&absSd, &present, &outAcl, &defaulted), "GetSecurityDescriptorDacl[live]");
        EXPECT_NE(present, 0);
        EXPECT_EQ(outAcl, &dacl.hdr);
        ExpectBoolFalse(KB::InvokeGetSecurityDescriptorDacl(&badSd, &present, &outAcl, &defaulted), "GetSecurityDescriptorDacl[bad_sd]");

        ExpectBoolTrue(KB::InvokeGetSecurityDescriptorSacl(&absSd, &present, &outAcl, &defaulted), "GetSecurityDescriptorSacl[live]");
        EXPECT_EQ(present, 0);
        ExpectBoolFalse(KB::InvokeGetSecurityDescriptorSacl(&badSd, &present, &outAcl, &defaulted), "GetSecurityDescriptorSacl[bad_sd]");

        void* outSid = nullptr;
        ExpectBoolTrue(KB::InvokeGetSecurityDescriptorOwner(&absSd, &outSid, &defaulted), "GetSecurityDescriptorOwner[live]");
        EXPECT_EQ(outSid, worldSid.data());
        ExpectBoolFalse(KB::InvokeGetSecurityDescriptorOwner(&badSd, &outSid, &defaulted), "GetSecurityDescriptorOwner[bad_sd]");

        ExpectBoolTrue(KB::InvokeGetSecurityDescriptorGroup(&absSd, &outSid, &defaulted), "GetSecurityDescriptorGroup[live]");
        EXPECT_EQ(outSid, worldSid.data());
        ExpectBoolFalse(KB::InvokeGetSecurityDescriptorGroup(&badSd, &outSid, &defaulted), "GetSecurityDescriptorGroup[bad_sd]");

        std::uint8_t rmSet = 0x3AU;
        ASSERT_EQ(::SetSecurityDescriptorRMControl(&absSd, &rmSet), ERROR_SUCCESS);
        std::uint8_t rmCtrl = 0U;
        ExpectWin32Ok(KB::InvokeGetSecurityDescriptorRMControl(&absSd, &rmCtrl), "GetSecurityDescriptorRMControl[live]");
        EXPECT_EQ(rmCtrl, rmSet);
        ExpectWin32Err(KB::InvokeGetSecurityDescriptorRMControl(&badSd, &rmCtrl), "GetSecurityDescriptorRMControl[bad_sd]");

        // Two-phase MakeSelfRelativeSD
        std::uint32_t reqLen = 0U;
        ExpectBoolFalse(KB::InvokeMakeSelfRelativeSD(&absSd, nullptr, &reqLen), "MakeSelfRelativeSD[size_query]");
        ASSERT_GT(reqLen, 0U);
        std::vector<std::uint8_t> selfRelBuf(reqLen, 0U);
        ExpectBoolTrue(KB::InvokeMakeSelfRelativeSD(&absSd, selfRelBuf.data(), &reqLen), "MakeSelfRelativeSD[fill]");

        ExpectValEq(KB::InvokeGetSecurityDescriptorLength(selfRelBuf.data()), reqLen, "GetSecurityDescriptorLength[live]");
        ExpectBoolTrue(KB::InvokeIsValidRelativeSecurityDescriptor(selfRelBuf.data(), static_cast<std::uint32_t>(selfRelBuf.size()), OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION), "IsValidRelativeSecurityDescriptor[live]");
        ExpectBoolFalse(KB::InvokeIsValidRelativeSecurityDescriptor(nullptr, 0U, 0U), "IsValidRelativeSecurityDescriptor[null]");

        // Two-phase MakeAbsoluteSD
        std::uint32_t absSz = 0U;
        std::uint32_t daclSz = 0U;
        std::uint32_t saclSz = 0U;
        std::uint32_t ownSz = 0U;
        std::uint32_t grpSz = 0U;
        ExpectBoolFalse(KB::InvokeMakeAbsoluteSD(selfRelBuf.data(), nullptr, &absSz, nullptr, &daclSz, nullptr, &saclSz, nullptr, &ownSz, nullptr, &grpSz), "MakeAbsoluteSD[size_query]");
        std::vector<std::uint8_t> outAbs(absSz > 0U ? absSz : 64U, 0U);
        std::vector<std::uint8_t> outDacl(daclSz > 0U ? daclSz : 64U, 0U);
        std::vector<std::uint8_t> outSacl(saclSz > 0U ? saclSz : 64U, 0U);
        std::vector<std::uint8_t> outOwn(ownSz > 0U ? ownSz : 64U, 0U);
        std::vector<std::uint8_t> outGrp(grpSz > 0U ? grpSz : 64U, 0U);
        ExpectBoolTrue(KB::InvokeMakeAbsoluteSD(selfRelBuf.data(), outAbs.data(), &absSz, outDacl.data(), &daclSz, outSacl.data(), &saclSz, outOwn.data(), &ownSz, outGrp.data(), &grpSz), "MakeAbsoluteSD[fill]");

        // MakeAbsoluteSD2 (in-place conversion)
        std::vector<std::uint8_t> relCopy(selfRelBuf.size() + 256U, 0U);
        std::memcpy(relCopy.data(), selfRelBuf.data(), selfRelBuf.size());
        std::uint32_t abs2Len = 0U;
        ExpectBoolFalse(KB::InvokeMakeAbsoluteSD2(relCopy.data(), &abs2Len), "MakeAbsoluteSD2[size_query]");
        std::uint32_t abs2Cap = static_cast<std::uint32_t>(relCopy.size());
        ExpectBoolTrue(KB::InvokeMakeAbsoluteSD2(relCopy.data(), &abs2Cap), "MakeAbsoluteSD2[fill]");

        // MapGenericMask & QuerySecurityAccessMask
        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        std::uint32_t mask = GENERIC_READ;
        ExpectVoidOk(KB::InvokeMapGenericMask(&mask, &gm), "MapGenericMask[read]");
        EXPECT_EQ(mask, static_cast<std::uint32_t>(FILE_GENERIC_READ));
        std::uint32_t maskW = GENERIC_WRITE;
        ExpectVoidOk(KB::InvokeMapGenericMask(&maskW, &gm), "MapGenericMask[write]");
        EXPECT_EQ(maskW, static_cast<std::uint32_t>(FILE_GENERIC_WRITE));

        std::uint32_t desAcc = 0U;
        ExpectVoidOk(KB::InvokeQuerySecurityAccessMask(OWNER_SECURITY_INFORMATION, &desAcc), "QuerySecurityAccessMask[owner]");
        EXPECT_NE(desAcc, 0U);
        ExpectVoidOk(KB::InvokeQuerySecurityAccessMask(DACL_SECURITY_INFORMATION, &desAcc), "QuerySecurityAccessMask[dacl]");
        EXPECT_NE(desAcc, 0U);

        // GetPrivateObjectSecurity (two-phase sizing)
        std::uint32_t privReqLen = 0U;
        ExpectBoolFalse(KB::InvokeGetPrivateObjectSecurity(selfRelBuf.data(), OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, nullptr, 0U, &privReqLen), "GetPrivateObjectSecurity[size_query]");
        ASSERT_GT(privReqLen, 0U);
        std::vector<std::uint8_t> privOut(privReqLen, 0U);
        ExpectBoolTrue(KB::InvokeGetPrivateObjectSecurity(selfRelBuf.data(), OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, privOut.data(), static_cast<std::uint32_t>(privOut.size()), &privReqLen), "GetPrivateObjectSecurity[fill]");
    }

    // 4. GetFileSecurityW, GetKernelObjectSecurity, SetKernelObjectSecurity
    {
        ScopedTempDir dir(L"cbnt_kb_sec");
        ASSERT_TRUE(dir.Valid());
        ScopedTempFile file(dir, L"sec.txt", "sec_payload");
        ASSERT_TRUE(file.Valid());

        std::uint32_t reqLen = 0U;
        ExpectBoolFalse(KB::InvokeGetFileSecurityW(file.Path().c_str(), OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, nullptr, 0U, &reqLen), "GetFileSecurityW[size_query]");
        ASSERT_GT(reqLen, 0U);
        std::vector<std::uint8_t> sdBuf(reqLen, 0U);
        ExpectBoolTrue(KB::InvokeGetFileSecurityW(file.Path().c_str(), OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, sdBuf.data(), static_cast<std::uint32_t>(sdBuf.size()), &reqLen), "GetFileSecurityW[fill]");

        // Unnamed events created without SECURITY_ATTRIBUTES lack an ObjectHeader SecurityDescriptor
        // (ObSetSecurityDescriptorInfo returns STATUS_NO_SECURITY_ON_OBJECT). Use a named event with an explicit SD.
        SECURITY_DESCRIPTOR evInitSd{};
        ASSERT_NE(::InitializeSecurityDescriptor(&evInitSd, SECURITY_DESCRIPTOR_REVISION), 0);
        ASSERT_NE(::SetSecurityDescriptorDacl(&evInitSd, TRUE, nullptr, FALSE), 0);
        SECURITY_ATTRIBUTES evSa{ sizeof(SECURITY_ATTRIBUTES), &evInitSd, FALSE };
        const std::wstring evName = L"Local\\CbntKbSecEv_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        ScopedWinHandle ev(::CreateEventW(&evSa, TRUE, FALSE, evName.c_str()));
        ASSERT_TRUE(ev.Valid());
        std::uint32_t objReqLen = 0U;
        ExpectBoolFalse(KB::InvokeGetKernelObjectSecurity(ev.Get(), DACL_SECURITY_INFORMATION, nullptr, 0U, &objReqLen), "GetKernelObjectSecurity[size_query]");
        ASSERT_GT(objReqLen, 0U);
        std::vector<std::uint8_t> objSd(objReqLen, 0U);
        ExpectBoolTrue(KB::InvokeGetKernelObjectSecurity(ev.Get(), DACL_SECURITY_INFORMATION, objSd.data(), static_cast<std::uint32_t>(objSd.size()), &objReqLen), "GetKernelObjectSecurity[fill]");
        ExpectBoolTrue(KB::InvokeSetKernelObjectSecurity(ev.Get(), DACL_SECURITY_INFORMATION, objSd.data()), "SetKernelObjectSecurity[live]");
        ExpectBoolFalse(KB::InvokeSetKernelObjectSecurity(MakeBogusHandle(), DACL_SECURITY_INFORMATION, objSd.data()), "SetKernelObjectSecurity[invalid]");
    }

    // 5. Tokens, PrivilegeCheck, GetWindowsAccountDomainSid, CreatePrivateObjectSecurity*, BoundaryDescriptor, DeriveCapabilitySidsFromName, HashData, GroupAffinity
    {
        HANDLE hTokRaw = nullptr;
        ExpectBoolTrue(KB::InvokeOpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &hTokRaw), "OpenProcessToken[live]");
        ScopedWinHandle tok(hTokRaw);
        ASSERT_TRUE(tok.Valid());
        ExpectBoolFalse(KB::InvokeOpenProcessToken(MakeBogusHandle(), TOKEN_QUERY, &hTokRaw), "OpenProcessToken[invalid]");

        HANDLE hDupRaw = nullptr;
        ExpectBoolTrue(KB::InvokeDuplicateToken(tok.Get(), static_cast<std::uint32_t>(SecurityImpersonation), &hDupRaw), "DuplicateToken[live]");
        ScopedWinHandle dupTok(hDupRaw);
        ASSERT_TRUE(dupTok.Valid());
        ExpectBoolFalse(KB::InvokeDuplicateToken(MakeBogusHandle(), static_cast<std::uint32_t>(SecurityImpersonation), &hDupRaw), "DuplicateToken[invalid]");

        HANDLE hDupExRaw = nullptr;
        ExpectBoolTrue(KB::InvokeDuplicateTokenEx(tok.Get(), TOKEN_QUERY | TOKEN_ADJUST_PRIVILEGES | TOKEN_ADJUST_GROUPS | TOKEN_ADJUST_DEFAULT, nullptr, static_cast<std::uint32_t>(SecurityImpersonation), static_cast<std::uint32_t>(TokenImpersonation), &hDupExRaw), "DuplicateTokenEx[live_null_sa]");
        ScopedWinHandle dupEx(hDupExRaw);
        ASSERT_TRUE(dupEx.Valid());
        ExpectBoolFalse(KB::InvokeDuplicateTokenEx(MakeBogusHandle(), TOKEN_QUERY, nullptr, static_cast<std::uint32_t>(SecurityImpersonation), static_cast<std::uint32_t>(TokenImpersonation), &hDupExRaw), "DuplicateTokenEx[invalid]");

        ExpectBoolFalse(KB::InvokeIsTokenRestricted(tok.Get()), "IsTokenRestricted[unrestricted]");
        ExpectBoolFalse(KB::InvokeIsTokenRestricted(MakeBogusHandle()), "IsTokenRestricted[invalid]");

        PRIVILEGE_SET ps{};
        ps.PrivilegeCount = 1U;
        ps.Control = PRIVILEGE_SET_ALL_NECESSARY;
        ASSERT_NE(::LookupPrivilegeValueW(nullptr, SE_CHANGE_NOTIFY_NAME, &ps.Privilege[0].Luid), 0);
        std::int32_t hasPriv = 0;
        ExpectBoolTrue(KB::InvokePrivilegeCheck(dupTok.Get(), &ps, &hasPriv), "PrivilegeCheck[live]");
        ExpectBoolFalse(KB::InvokePrivilegeCheck(MakeBogusHandle(), &ps, &hasPriv), "PrivilegeCheck[invalid]");

        // AdjustTokenPrivileges / AdjustTokenGroups / SetTokenInformation negative & live boundary
        ExpectBoolFalse(KB::InvokeAdjustTokenPrivileges(MakeBogusHandle(), FALSE, nullptr, 0U, nullptr, nullptr), "AdjustTokenPrivileges[invalid]");
        ExpectBoolFalse(KB::InvokeAdjustTokenGroups(MakeBogusHandle(), FALSE, nullptr, 0U, nullptr, nullptr), "AdjustTokenGroups[invalid]");
        std::uint32_t tokInfoDummy = 0U;
        ExpectBoolFalse(KB::InvokeSetTokenInformation(MakeBogusHandle(), static_cast<std::uint32_t>(TokenSessionId), &tokInfoDummy, sizeof(tokInfoDummy)), "SetTokenInformation[invalid]");

        // OpenThreadToken (impersonate temporarily with RAII revert)
        ASSERT_NE(::ImpersonateLoggedOnUser(dupTok.Get()), 0);
        HANDLE hThTok = nullptr;
        ExpectBoolTrue(KB::InvokeOpenThreadToken(::GetCurrentThread(), TOKEN_QUERY, TRUE, &hThTok), "OpenThreadToken[live]");
        ScopedWinHandle thTok(hThTok);
        ::RevertToSelf();
        ExpectBoolFalse(KB::InvokeOpenThreadToken(MakeBogusHandle(), TOKEN_QUERY, FALSE, &hThTok), "OpenThreadToken[invalid]");

        // CreatePrivateObjectSecurityEx / WithMultipleInheritance
        GENERIC_MAPPING gm{ FILE_GENERIC_READ, FILE_GENERIC_WRITE, FILE_GENERIC_EXECUTE, FILE_ALL_ACCESS };
        void* privSd1 = nullptr;
        ExpectBoolTrue(KB::InvokeCreatePrivateObjectSecurityEx(nullptr, nullptr, &privSd1, nullptr, FALSE, 0U, dupTok.Get(), &gm), "CreatePrivateObjectSecurityEx[live]");
        if (privSd1 != nullptr) { ::DestroyPrivateObjectSecurity(&privSd1); }
        void* privSdBad = nullptr;
        ExpectBoolFalse(KB::InvokeCreatePrivateObjectSecurityEx(nullptr, nullptr, &privSdBad, nullptr, FALSE, 0U, MakeBogusHandle(), &gm), "CreatePrivateObjectSecurityEx[invalid_tok]");

        void* privSd2 = nullptr;
        ExpectBoolTrue(KB::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, nullptr, &privSd2, nullptr, 0U, FALSE, 0U, dupTok.Get(), &gm), "CreatePrivateObjectSecurityWithMultipleInheritance[live]");
        if (privSd2 != nullptr) { ::DestroyPrivateObjectSecurity(&privSd2); }
        ExpectBoolFalse(KB::InvokeCreatePrivateObjectSecurityWithMultipleInheritance(nullptr, nullptr, &privSdBad, nullptr, 0U, FALSE, 0U, MakeBogusHandle(), &gm), "CreatePrivateObjectSecurityWithMultipleInheritance[invalid_tok]");

        // GetWindowsAccountDomainSid on current user SID
        ScopedSecurityDescriptor userSd;
        ASSERT_TRUE(userSd.Valid());
        std::uint32_t domLen = 0U;
        ExpectBoolFalse(KB::InvokeGetWindowsAccountDomainSid(userSd.UserSid(), nullptr, &domLen), "GetWindowsAccountDomainSid[size_query]");
        if (domLen > 0U)
        {
            std::vector<std::uint8_t> domSid(domLen, 0U);
            ExpectBoolTrue(KB::InvokeGetWindowsAccountDomainSid(userSd.UserSid(), domSid.data(), &domLen), "GetWindowsAccountDomainSid[fill]");
        }
        else
        {
            std::uint32_t badLen = 0U;
            ExpectBoolFalse(KB::InvokeGetWindowsAccountDomainSid(worldSid.data(), nullptr, &badLen), "GetWindowsAccountDomainSid[non_domain]");
        }

        // BoundaryDescriptor + PrivateNamespace
        const std::wstring bdName = L"CbntKbBd_" + std::to_wstring(::GetCurrentProcessId()) + L"_" + std::to_wstring(NextFixtureSequence());
        const auto rBd = KB::InvokeCreateBoundaryDescriptorW(bdName.c_str(), 0U);
        ExpectPtrNonNull(rBd, "CreateBoundaryDescriptorW[live]");
        if (rBd.has_value() && *rBd != nullptr)
        {
            HANDLE bd = *rBd;
            ExpectBoolTrue(KB::InvokeAddSIDToBoundaryDescriptor(&bd, worldSid.data()), "AddSIDToBoundaryDescriptor[live]");
            ExpectBoolFalse(KB::InvokeAddSIDToBoundaryDescriptor(&bd, nullptr), "AddSIDToBoundaryDescriptor[null_sid]");

            const std::wstring nsAlias = L"CbntKbNs_" + std::to_wstring(NextFixtureSequence());
            const auto rNs = KB::InvokeCreatePrivateNamespaceW(nullptr, bd, nsAlias.c_str());
            ExpectPtrNonNull(rNs, "CreatePrivateNamespaceW[live]");
            if (rNs.has_value() && *rNs != nullptr)
            {
                const std::wstring nsAliasOpen = nsAlias + L"_op";
                const auto rOpenNs = KB::InvokeOpenPrivateNamespaceW(bd, nsAliasOpen.c_str());
                ExpectPtrNonNull(rOpenNs, "OpenPrivateNamespaceW[live]");
                if (rOpenNs.has_value() && *rOpenNs != nullptr)
                {
                    ::ClosePrivateNamespace(*rOpenNs, 0U);
                }
                ::ClosePrivateNamespace(*rNs, PRIVATE_NAMESPACE_FLAG_DESTROY);
            }
            ExpectVoidOk(KB::InvokeDeleteBoundaryDescriptor(bd), "DeleteBoundaryDescriptor[live]");
        }
        ExpectPtrNull(KB::InvokeCreateBoundaryDescriptorW(L"", 0U), "CreateBoundaryDescriptorW[empty]");
        ExpectPtrNull(KB::InvokeCreatePrivateNamespaceW(nullptr, nullptr, L""), "CreatePrivateNamespaceW[null]");
        ExpectPtrNull(KB::InvokeOpenPrivateNamespaceW(nullptr, L""), "OpenPrivateNamespaceW[null]");

        // DeriveCapabilitySidsFromName: ntdll!RtlDeriveCapabilitySidsFromName hashes any non-null name
        // (including empty) via SHA-256 and succeeds; exercise both well-known and custom SHA-256 paths with full LocalFree cleanup.
        auto freeCapSids = [](void** grpSids, std::uint32_t grpCount, void** sids, std::uint32_t count) noexcept
        {
            if (grpSids != nullptr)
            {
                for (std::uint32_t i = 0U; i < grpCount; ++i) { ::LocalFree(grpSids[i]); }
                ::LocalFree(grpSids);
            }
            if (sids != nullptr)
            {
                for (std::uint32_t i = 0U; i < count; ++i) { ::LocalFree(sids[i]); }
                ::LocalFree(sids);
            }
        };
        void** capGrpSids = nullptr;
        std::uint32_t capGrpCount = 0U;
        void** capSids = nullptr;
        std::uint32_t capCount = 0U;
        ExpectBoolTrue(KB::InvokeDeriveCapabilitySidsFromName(L"internetClient", &capGrpSids, &capGrpCount, &capSids, &capCount), "DeriveCapabilitySidsFromName[well_known]");
        EXPECT_GT(capCount, 0U);
        freeCapSids(capGrpSids, capGrpCount, capSids, capCount);

        capGrpSids = nullptr;
        capGrpCount = 0U;
        capSids = nullptr;
        capCount = 0U;
        ExpectBoolTrue(KB::InvokeDeriveCapabilitySidsFromName(L"cbntCustomCapability", &capGrpSids, &capGrpCount, &capSids, &capCount), "DeriveCapabilitySidsFromName[custom_sha256]");
        EXPECT_GT(capCount, 0U);
        freeCapSids(capGrpSids, capGrpCount, capSids, capCount);

        // HashData (positive + negative)
        std::array<std::uint8_t, 8U> inBytes{ 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U };
        std::array<std::uint8_t, 8U> outHash{};
        ExpectHrOk(KB::InvokeHashData(inBytes.data(), static_cast<std::uint32_t>(inBytes.size()), outHash.data(), static_cast<std::uint32_t>(outHash.size())), "HashData[live]");
        ExpectHrErr(KB::InvokeHashData(nullptr, 0U, nullptr, 0U), "HashData[null]");

        // GetThreadGroupAffinity & GetProcessGroupAffinity
        GROUP_AFFINITY ga{};
        ExpectBoolTrue(KB::InvokeGetThreadGroupAffinity(::GetCurrentThread(), &ga), "GetThreadGroupAffinity[live]");
        EXPECT_NE(ga.Mask, 0U);
        ExpectBoolFalse(KB::InvokeGetThreadGroupAffinity(MakeBogusHandle(), &ga), "GetThreadGroupAffinity[invalid]");

        std::uint16_t grpCnt = 0U;
        ExpectBoolFalse(KB::InvokeGetProcessGroupAffinity(::GetCurrentProcess(), &grpCnt, nullptr), "GetProcessGroupAffinity[size_query]");
        std::vector<std::uint16_t> grpArr(grpCnt > 0U ? grpCnt : 4U, 0U);
        grpCnt = static_cast<std::uint16_t>(grpArr.size());
        ExpectBoolTrue(KB::InvokeGetProcessGroupAffinity(::GetCurrentProcess(), &grpCnt, grpArr.data()), "GetProcessGroupAffinity[fill]");
        EXPECT_GE(grpCnt, 1U);
    }
}


TEST(Func_RaiiKernelBase_SecurityAclToken, TypedBoundaryVerification)
{
    ScopedHandleLeakGuard leakGuard;
    // kernelbase!AccessCheckAndAuditAlarmW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        { const std::uint32_t sz = 256U; std::memcpy(c0_b4.data(), &sz, sizeof(sz)); }
        alignas(16) GENERIC_MAPPING c0_b6{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b8{};
        alignas(16) std::array<std::int32_t, 64U> c0_b9{};
        c0_b9[0] = static_cast<std::int32_t>(256U);
        alignas(16) std::array<std::int32_t, 64U> c0_b10{};
        ExpectBoolFalse(KB::InvokeAccessCheckAndAuditAlarmW(L"CBNT_Test_Alpha_123", c0_b1.data(), c0_b2.data(), c0_b3.data(), c0_b4.data(), static_cast<std::uint32_t>(65U), &c0_b6, static_cast<std::int32_t>(65U), c0_b8.data(), c0_b9.data(), c0_b10.data()), "AccessCheckAndAuditAlarmW[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) std::array<wchar_t, 256U> c1_b2{};
        alignas(16) std::array<wchar_t, 256U> c1_b3{};
        alignas(16) std::array<std::uint8_t, 256U> c1_b4{};
        { const std::uint32_t sz = 256U; std::memcpy(c1_b4.data(), &sz, sizeof(sz)); }
        alignas(16) GENERIC_MAPPING c1_b6{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b8{};
        alignas(16) std::array<std::int32_t, 64U> c1_b9{};
        c1_b9[0] = static_cast<std::int32_t>(256U);
        alignas(16) std::array<std::int32_t, 64U> c1_b10{};
        ExpectBoolFalse(KB::InvokeAccessCheckAndAuditAlarmW(L"123", c1_b1.data(), c1_b2.data(), c1_b3.data(), c1_b4.data(), static_cast<std::uint32_t>(65U), &c1_b6, static_cast<std::int32_t>(65U), c1_b8.data(), c1_b9.data(), c1_b10.data()), "AccessCheckAndAuditAlarmW[invalid_b2]");
    }
    // kernelbase!AccessCheckByTypeAndAuditAlarmW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        alignas(16) OBJECT_TYPE_LIST c0_b9{};
        alignas(16) GENERIC_MAPPING c0_b11{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b13{};
        alignas(16) std::array<std::int32_t, 64U> c0_b14{};
        alignas(16) std::array<std::int32_t, 64U> c0_b15{};
        ExpectBoolFalse(KB::InvokeAccessCheckByTypeAndAuditAlarmW(L"CBNT_Test_Alpha_123", c0_b1.data(), L"CBNT_Test_Alpha_123", L"CBNT_Test_Alpha_123", c0_b4.data(), c0_b5.data(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), &c0_b9, static_cast<std::uint32_t>(0), &c0_b11, static_cast<std::int32_t>(0), c0_b13.data(), c0_b14.data(), c0_b15.data()), "AccessCheckByTypeAndAuditAlarmW[invalid_b1]");
    }
    // kernelbase!AccessCheckByTypeResultListAndAuditAlarmW
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b4{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b5{};
        alignas(16) OBJECT_TYPE_LIST c0_b9{};
        alignas(16) GENERIC_MAPPING c0_b11{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b13{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b14{};
        alignas(16) std::array<std::int32_t, 64U> c0_b15{};
        ExpectBoolFalse(KB::InvokeAccessCheckByTypeResultListAndAuditAlarmW(L"CBNT_Test_Alpha_123", c0_b1.data(), L"CBNT_Test_Alpha_123", L"CBNT_Test_Alpha_123", c0_b4.data(), c0_b5.data(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), &c0_b9, static_cast<std::uint32_t>(0), &c0_b11, static_cast<std::int32_t>(0), c0_b13.data(), c0_b14.data(), c0_b15.data()), "AccessCheckByTypeResultListAndAuditAlarmW[invalid_b1]");
    }
    // kernelbase!AppContainerDeriveSidFromMoniker
    {
        ExpectHrErr(KB::InvokeAppContainerDeriveSidFromMoniker("123", nullptr), "AppContainerDeriveSidFromMoniker[invalid_b1]");
        ExpectHrErr(KB::InvokeAppContainerDeriveSidFromMoniker(nullptr, nullptr), "AppContainerDeriveSidFromMoniker[invalid_b2]");
    }
    // kernelbase!AppContainerLookupDisplayNameMrtReference
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeAppContainerLookupDisplayNameMrtReference(c0_b0.data(), nullptr), "AppContainerLookupDisplayNameMrtReference[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b1{};
        ExpectHrErr(KB::InvokeAppContainerLookupDisplayNameMrtReference(c1_b0.data(), c1_b1.data()), "AppContainerLookupDisplayNameMrtReference[invalid_b2]");
    }
    // kernelbase!AppContainerLookupMoniker
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        ExpectHrErr(KB::InvokeAppContainerLookupMoniker(c0_b0.data(), nullptr), "AppContainerLookupMoniker[invalid_b1]");
    }
    // kernelbase!AppContainerRegisterSid
    {
        ExpectHrErr(KB::InvokeAppContainerRegisterSid(nullptr, nullptr, nullptr), "AppContainerRegisterSid[invalid_b1]");
        ExpectHrErr(KB::InvokeAppContainerRegisterSid(nullptr, "", ""), "AppContainerRegisterSid[invalid_b2]");
    }
    // kernelbase!AppContainerUnregisterSid
    {
        ExpectHrErr(KB::InvokeAppContainerUnregisterSid(nullptr), "AppContainerUnregisterSid[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        ExpectHrErr(KB::InvokeAppContainerUnregisterSid(c1_b0.data()), "AppContainerUnregisterSid[invalid_b2]");
    }
    // kernelbase!BasepAdjustObjectAttributesForPrivateNamespace
    {
        ExpectVoidOk(KB::InvokeBasepAdjustObjectAttributesForPrivateNamespace(static_cast<std::uintptr_t>(55U)), "BasepAdjustObjectAttributesForPrivateNamespace[b1]");
        ExpectVoidOk(KB::InvokeBasepAdjustObjectAttributesForPrivateNamespace(static_cast<std::uintptr_t>(65U)), "BasepAdjustObjectAttributesForPrivateNamespace[b2]");
    }
    // kernelbase!CheckGroupPolicyEnabled
    {
        ExpectBoolFalse(KB::InvokeCheckGroupPolicyEnabled(L"", static_cast<std::int32_t>(0)), "CheckGroupPolicyEnabled[invalid_b1]");
        ExpectBoolFalse(KB::InvokeCheckGroupPolicyEnabled(nullptr, static_cast<std::int32_t>(0)), "CheckGroupPolicyEnabled[invalid_b2]");
    }
    // kernelbase!CreateAppSiloToken
    {
        ExpectBoolFalse(KB::InvokeCreateAppSiloToken(nullptr, nullptr, nullptr), "CreateAppSiloToken[invalid_b1]");
        ExpectBoolFalse(KB::InvokeCreateAppSiloToken(MakeBogusHandle(), nullptr, nullptr), "CreateAppSiloToken[invalid_b2]");
    }
    // kernelbase!GetAppContainerNamedObjectPath
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b3{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b4{};
        ExpectBoolFalse(KB::InvokeGetAppContainerNamedObjectPath(MakeBogusHandle(), c0_b1.data(), static_cast<std::uint32_t>(0), c0_b3.data(), c0_b4.data()), "GetAppContainerNamedObjectPath[invalid_b1]");
        ExpectBoolFalse(KB::InvokeGetAppContainerNamedObjectPath(MakeBogusHandle(), nullptr, static_cast<std::uint32_t>(0), nullptr, nullptr), "GetAppContainerNamedObjectPath[invalid_b2]");
    }
    // kernelbase!GetApplicationUserModelIdFromToken
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetApplicationUserModelIdFromToken(MakeBogusHandle(), c0_b1.data(), c0_b2.data()), "GetApplicationUserModelIdFromToken[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetApplicationUserModelIdFromToken(MakeBogusHandle(), nullptr, nullptr), "GetApplicationUserModelIdFromToken[invalid_b2]");
    }
    // kernelbase!GetCurrentPackageSecurityContext
    {
        alignas(16) std::array<std::uint64_t, 64U> c0_b1{};
        ExpectWin32Err(KB::InvokeGetCurrentPackageSecurityContext(static_cast<std::uintptr_t>(1U), c0_b1.data()), "GetCurrentPackageSecurityContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetCurrentPackageSecurityContext(static_cast<std::uintptr_t>(0), nullptr), "GetCurrentPackageSecurityContext[invalid_b2]");
    }
    // kernelbase!GetEffectivePackageStatusForUserSid
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetEffectivePackageStatusForUserSid(nullptr, nullptr, c0_b2.data()), "GetEffectivePackageStatusForUserSid[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetEffectivePackageStatusForUserSid(nullptr, nullptr, nullptr), "GetEffectivePackageStatusForUserSid[invalid_b2]");
    }
    // kernelbase!GetPackageFamilyNameFromToken
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackageFamilyNameFromToken(MakeBogusHandle(), c0_b1.data(), c0_b2.data()), "GetPackageFamilyNameFromToken[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageFamilyNameFromToken(MakeBogusHandle(), nullptr, nullptr), "GetPackageFamilyNameFromToken[invalid_b2]");
    }
    // kernelbase!GetPackageFullNameFromToken
    {
        alignas(16) std::array<std::uint32_t, 64U> c0_b1{};
        alignas(16) std::array<wchar_t, 256U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackageFullNameFromToken(MakeBogusHandle(), c0_b1.data(), c0_b2.data()), "GetPackageFullNameFromToken[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageFullNameFromToken(MakeBogusHandle(), nullptr, nullptr), "GetPackageFullNameFromToken[invalid_b2]");
    }
    // kernelbase!GetPackageSecurityContext
    {
        ExpectWin32Err(KB::InvokeGetPackageSecurityContext(static_cast<std::uintptr_t>(1U), static_cast<std::uintptr_t>(1U), nullptr), "GetPackageSecurityContext[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageSecurityContext(static_cast<std::uintptr_t>(0), static_cast<std::uintptr_t>(0), nullptr), "GetPackageSecurityContext[invalid_b2]");
    }
    // kernelbase!GetPackageSecurityProperty
    {
        alignas(16) std::array<std::uint16_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint32_t, 64U> c0_b2{};
        ExpectWin32Err(KB::InvokeGetPackageSecurityProperty(c0_b0.data(), static_cast<std::int32_t>(0), c0_b2.data(), nullptr), "GetPackageSecurityProperty[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageSecurityProperty(nullptr, static_cast<std::int32_t>(0), nullptr, nullptr), "GetPackageSecurityProperty[invalid_b2]");
    }
    // kernelbase!GetPackageStatusForUserSid
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<std::uint8_t, 256U> c0_b1{};
        const std::array<std::uint16_t, 16U> c0_u16_2{ 0U };
        ExpectWin32Err(KB::InvokeGetPackageStatusForUserSid(c0_b0.data(), c0_b1.data(), c0_u16_2.data()), "GetPackageStatusForUserSid[invalid_b1]");
        ExpectWin32Err(KB::InvokeGetPackageStatusForUserSid(nullptr, nullptr, nullptr), "GetPackageStatusForUserSid[invalid_b2]");
    }
    // kernelbase!ImpersonateNamedPipeClient
    {
        ExpectBoolFalse(KB::InvokeImpersonateNamedPipeClient(nullptr), "ImpersonateNamedPipeClient[invalid_b1]");
    }
    // kernelbase!ObjectCloseAuditAlarmW
    {
        ExpectBoolTrue(KB::InvokeObjectCloseAuditAlarmW(nullptr, nullptr, static_cast<std::int32_t>(0)), "ObjectCloseAuditAlarmW[b1]");
        ExpectBoolFalse(KB::InvokeObjectCloseAuditAlarmW(nullptr, nullptr, static_cast<std::int32_t>(1U)), "ObjectCloseAuditAlarmW[invalid_b2]");
    }
    // kernelbase!ObjectDeleteAuditAlarmW
    {
        ExpectBoolTrue(KB::InvokeObjectDeleteAuditAlarmW(nullptr, nullptr, static_cast<std::int32_t>(0)), "ObjectDeleteAuditAlarmW[b1]");
        ExpectBoolFalse(KB::InvokeObjectDeleteAuditAlarmW(nullptr, nullptr, static_cast<std::int32_t>(1U)), "ObjectDeleteAuditAlarmW[invalid_b2]");
    }
    // kernelbase!ObjectOpenAuditAlarmW
    {
        ExpectBoolFalse(KB::InvokeObjectOpenAuditAlarmW(L"123", nullptr, nullptr, nullptr, nullptr, MakeBogusHandle(), static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::int32_t>(0), static_cast<std::int32_t>(0), nullptr), "ObjectOpenAuditAlarmW[invalid_b1]");
        ExpectBoolFalse(KB::InvokeObjectOpenAuditAlarmW(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, static_cast<std::uint32_t>(0), static_cast<std::uint32_t>(0), nullptr, static_cast<std::int32_t>(0), static_cast<std::int32_t>(0), nullptr), "ObjectOpenAuditAlarmW[invalid_b2]");
    }
    // kernelbase!ObjectPrivilegeAuditAlarmW
    {
        ExpectBoolFalse(KB::InvokeObjectPrivilegeAuditAlarmW(L"123", nullptr, MakeBogusHandle(), static_cast<std::uint32_t>(0), nullptr, static_cast<std::int32_t>(0)), "ObjectPrivilegeAuditAlarmW[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b1{};
        alignas(16) PRIVILEGE_SET c1_b4{};
        ExpectBoolFalse(KB::InvokeObjectPrivilegeAuditAlarmW(L"", c1_b1.data(), MakeBogusHandle(), static_cast<std::uint32_t>(0), &c1_b4, static_cast<std::int32_t>(0)), "ObjectPrivilegeAuditAlarmW[invalid_b2]");
    }
    // kernelbase!PackageSidFromFamilyName
    {
        ExpectWin32Err(KB::InvokePackageSidFromFamilyName(nullptr, nullptr), "PackageSidFromFamilyName[invalid_b1]");
        alignas(16) std::array<std::uint16_t, 256U> c1_b0{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b1{};
        ExpectWin32Err(KB::InvokePackageSidFromFamilyName(c1_b0.data(), c1_b1.data()), "PackageSidFromFamilyName[invalid_b2]");
    }
    // kernelbase!PackageSidFromProductId
    {
        ExpectWin32Err(KB::InvokePackageSidFromProductId(nullptr, nullptr), "PackageSidFromProductId[invalid_b1]");
    }
    // kernelbase!PrivilegedServiceAuditAlarmW
    {
        ExpectBoolFalse(KB::InvokePrivilegedServiceAuditAlarmW(L"123", L"123", MakeBogusHandle(), nullptr, static_cast<std::int32_t>(0)), "PrivilegedServiceAuditAlarmW[invalid_b1]");
        alignas(16) PRIVILEGE_SET c1_b3{};
        ExpectBoolFalse(KB::InvokePrivilegedServiceAuditAlarmW(L"", L"", MakeBogusHandle(), &c1_b3, static_cast<std::int32_t>(0)), "PrivilegedServiceAuditAlarmW[invalid_b2]");
    }
    // kernelbase!PsmGetKeyFromToken
    {
        ExpectNtErr(KB::InvokePsmGetKeyFromToken(nullptr, nullptr, nullptr, nullptr), "PsmGetKeyFromToken[invalid_b1]");
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint32_t, 64U> c1_b2{};
        alignas(16) std::array<std::uint64_t, 64U> c1_b3{};
        ExpectNtErr(KB::InvokePsmGetKeyFromToken(MakeBogusHandle(), c1_b1.data(), c1_b2.data(), c1_b3.data()), "PsmGetKeyFromToken[invalid_b2]");
    }
    // kernelbase!QueryProtectedPolicy
    {
        const GUID c0_g0{ 0xFFFFFFFFU, 0xFFFFU, 0xFFFFU, { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU } };
        ExpectBoolFalse(KB::InvokeQueryProtectedPolicy(&c0_g0, nullptr), "QueryProtectedPolicy[invalid_b1]");
        ExpectBoolFalse(KB::InvokeQueryProtectedPolicy(nullptr, nullptr), "QueryProtectedPolicy[invalid_b2]");
    }
    // kernelbase!UpdatePackageStatusForUserSid
    {
        alignas(16) std::array<std::uint8_t, 256U> c0_b0{};
        alignas(16) std::array<wchar_t, 256U> c0_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c0_b2{};
        c0_b2[0] = static_cast<std::uint16_t>(256U);
        ExpectWin32Err(KB::InvokeUpdatePackageStatusForUserSid(c0_b0.data(), c0_b1.data(), c0_b2.data(), static_cast<std::uint32_t>(0)), "UpdatePackageStatusForUserSid[invalid_b1]");
        alignas(16) std::array<std::uint8_t, 256U> c1_b0{};
        alignas(16) std::array<wchar_t, 256U> c1_b1{};
        alignas(16) std::array<std::uint16_t, 256U> c1_b2{};
        ExpectWin32Err(KB::InvokeUpdatePackageStatusForUserSid(c1_b0.data(), c1_b1.data(), c1_b2.data(), static_cast<std::uint32_t>(0)), "UpdatePackageStatusForUserSid[invalid_b2]");
    }
}
