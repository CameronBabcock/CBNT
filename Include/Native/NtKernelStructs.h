#pragma once

/// @file NtKernelStructs.h
/// @brief Version-tagged x64 kernel structure sizes and field offsets extracted directly from
///        Windows 11 Build 10.0.26340.10032 PDB symbols (`ntkrnlmp.pdb` / `ntdll.pdb`).
/// @note Kernel structure layouts shift across Windows builds; verify live build number via
///       `QueryLiveOsBuildInfo()` before applying these reference offsets.

#include <cstddef>

namespace CbNt::Native::Builds::Win11_26340_10032::KernelLayouts
{
/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_KPROCESS` (x64).
struct KprocessLayout
{
    constexpr static std::size_t Size = 0x1C8U;
    constexpr static std::size_t PdbFieldCount = 66U;
    constexpr static std::size_t HeaderOffset = 0x0U;
    constexpr static std::size_t DirectoryTableBaseOffset = 0x28U;
    constexpr static std::size_t ThreadListHeadOffset = 0x30U;
    constexpr static std::size_t ProcessLockOffset = 0x40U;
    constexpr static std::size_t ActiveGroupsMaskOffset = 0x98U;
    constexpr static std::size_t UserDirectoryTableBaseOffset = 0x158U;
};
static_assert(KprocessLayout::Size == 0x1C8U && KprocessLayout::Size > 0U, "_KPROCESS x64 PDB size invariant");
static_assert(KprocessLayout::PdbFieldCount == 66U, "_KPROCESS x64 PDB field count invariant");
static_assert(KprocessLayout::ActiveGroupsMaskOffset < KprocessLayout::Size, "_KPROCESS::ActiveGroupsMaskOffset within struct bounds");
static_assert(KprocessLayout::DirectoryTableBaseOffset < KprocessLayout::Size, "_KPROCESS::DirectoryTableBaseOffset within struct bounds");
static_assert(KprocessLayout::HeaderOffset < KprocessLayout::Size, "_KPROCESS::HeaderOffset within struct bounds");
static_assert(KprocessLayout::ProcessLockOffset < KprocessLayout::Size, "_KPROCESS::ProcessLockOffset within struct bounds");
static_assert(KprocessLayout::ThreadListHeadOffset < KprocessLayout::Size, "_KPROCESS::ThreadListHeadOffset within struct bounds");
static_assert(KprocessLayout::UserDirectoryTableBaseOffset < KprocessLayout::Size, "_KPROCESS::UserDirectoryTableBaseOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_EPROCESS` (x64).
struct EprocessLayout
{
    constexpr static std::size_t Size = 0x840U;
    constexpr static std::size_t PdbFieldCount = 264U;
    constexpr static std::size_t PcbOffset = 0x0U;
    constexpr static std::size_t ProcessLockOffset = 0x1C8U;
    constexpr static std::size_t UniqueProcessIdOffset = 0x1D0U;
    constexpr static std::size_t ActiveProcessLinksOffset = 0x1D8U;
    constexpr static std::size_t TokenOffset = 0x248U;
    constexpr static std::size_t ObjectTableOffset = 0x300U;
    constexpr static std::size_t PebOffset = 0x2E0U;
    constexpr static std::size_t ImageFileNameOffset = 0x338U;
    constexpr static std::size_t VadRootOffset = 0x558U;
    constexpr static std::size_t SectionObjectOffset = 0x2A8U;
    constexpr static std::size_t SectionBaseAddressOffset = 0x2B0U;
    constexpr static std::size_t ProtectionOffset = 0x5FAU;
    constexpr static std::size_t MitigationFlagsOffset = 0x750U;
    constexpr static std::size_t MitigationFlags2Offset = 0x754U;
    constexpr static std::size_t MitigationFlags3Offset = 0x7D8U;
    constexpr static std::size_t JobOffset = 0x2A0U;
    constexpr static std::size_t ThreadListHeadOffset = 0x370U;
    constexpr static std::size_t ActiveThreadsOffset = 0x380U;
    constexpr static std::size_t InheritedFromUniqueProcessIdOffset = 0x2D0U;
    constexpr static std::size_t WoW64ProcessOffset = 0x310U;
    constexpr static std::size_t ExitStatusOffset = 0x554U;
};
static_assert(EprocessLayout::Size == 0x840U && EprocessLayout::Size > 0U, "_EPROCESS x64 PDB size invariant");
static_assert(EprocessLayout::PdbFieldCount == 264U, "_EPROCESS x64 PDB field count invariant");
static_assert(EprocessLayout::ActiveProcessLinksOffset < EprocessLayout::Size, "_EPROCESS::ActiveProcessLinksOffset within struct bounds");
static_assert(EprocessLayout::ActiveThreadsOffset < EprocessLayout::Size, "_EPROCESS::ActiveThreadsOffset within struct bounds");
static_assert(EprocessLayout::ExitStatusOffset < EprocessLayout::Size, "_EPROCESS::ExitStatusOffset within struct bounds");
static_assert(EprocessLayout::ImageFileNameOffset < EprocessLayout::Size, "_EPROCESS::ImageFileNameOffset within struct bounds");
static_assert(EprocessLayout::InheritedFromUniqueProcessIdOffset < EprocessLayout::Size, "_EPROCESS::InheritedFromUniqueProcessIdOffset within struct bounds");
static_assert(EprocessLayout::JobOffset < EprocessLayout::Size, "_EPROCESS::JobOffset within struct bounds");
static_assert(EprocessLayout::MitigationFlags2Offset < EprocessLayout::Size, "_EPROCESS::MitigationFlags2Offset within struct bounds");
static_assert(EprocessLayout::MitigationFlags3Offset < EprocessLayout::Size, "_EPROCESS::MitigationFlags3Offset within struct bounds");
static_assert(EprocessLayout::MitigationFlagsOffset < EprocessLayout::Size, "_EPROCESS::MitigationFlagsOffset within struct bounds");
static_assert(EprocessLayout::ObjectTableOffset < EprocessLayout::Size, "_EPROCESS::ObjectTableOffset within struct bounds");
static_assert(EprocessLayout::PcbOffset < EprocessLayout::Size, "_EPROCESS::PcbOffset within struct bounds");
static_assert(EprocessLayout::PebOffset < EprocessLayout::Size, "_EPROCESS::PebOffset within struct bounds");
static_assert(EprocessLayout::ProcessLockOffset < EprocessLayout::Size, "_EPROCESS::ProcessLockOffset within struct bounds");
static_assert(EprocessLayout::ProtectionOffset < EprocessLayout::Size, "_EPROCESS::ProtectionOffset within struct bounds");
static_assert(EprocessLayout::SectionBaseAddressOffset < EprocessLayout::Size, "_EPROCESS::SectionBaseAddressOffset within struct bounds");
static_assert(EprocessLayout::SectionObjectOffset < EprocessLayout::Size, "_EPROCESS::SectionObjectOffset within struct bounds");
static_assert(EprocessLayout::ThreadListHeadOffset < EprocessLayout::Size, "_EPROCESS::ThreadListHeadOffset within struct bounds");
static_assert(EprocessLayout::TokenOffset < EprocessLayout::Size, "_EPROCESS::TokenOffset within struct bounds");
static_assert(EprocessLayout::UniqueProcessIdOffset < EprocessLayout::Size, "_EPROCESS::UniqueProcessIdOffset within struct bounds");
static_assert(EprocessLayout::VadRootOffset < EprocessLayout::Size, "_EPROCESS::VadRootOffset within struct bounds");
static_assert(EprocessLayout::WoW64ProcessOffset < EprocessLayout::Size, "_EPROCESS::WoW64ProcessOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_KTHREAD` (x64).
struct KthreadLayout
{
    constexpr static std::size_t Size = 0x4C0U;
    constexpr static std::size_t PdbFieldCount = 239U;
    constexpr static std::size_t HeaderOffset = 0x0U;
    constexpr static std::size_t InitialStackOffset = 0x28U;
    constexpr static std::size_t StackLimitOffset = 0x30U;
    constexpr static std::size_t StackBaseOffset = 0x38U;
    constexpr static std::size_t TrapFrameOffset = 0x90U;
    constexpr static std::size_t ApcStateOffset = 0x98U;
    constexpr static std::size_t TebOffset = 0xF0U;
    constexpr static std::size_t PriorityOffset = 0xC3U;
    constexpr static std::size_t BasePriorityOffset = 0x233U;
    constexpr static std::size_t PreviousModeOffset = 0x232U;
    constexpr static std::size_t ProcessOffset = 0x220U;
    constexpr static std::size_t KernelApcDisableOffset = 0x1E4U;
    constexpr static std::size_t SpecialApcDisableOffset = 0x1E6U;
    constexpr static std::size_t StateOffset = 0x184U;
    constexpr static std::size_t WaitReasonOffset = 0x283U;
    constexpr static std::size_t SystemCallNumberOffset = 0x80U;
};
static_assert(KthreadLayout::Size == 0x4C0U && KthreadLayout::Size > 0U, "_KTHREAD x64 PDB size invariant");
static_assert(KthreadLayout::PdbFieldCount == 239U, "_KTHREAD x64 PDB field count invariant");
static_assert(KthreadLayout::ApcStateOffset < KthreadLayout::Size, "_KTHREAD::ApcStateOffset within struct bounds");
static_assert(KthreadLayout::BasePriorityOffset < KthreadLayout::Size, "_KTHREAD::BasePriorityOffset within struct bounds");
static_assert(KthreadLayout::HeaderOffset < KthreadLayout::Size, "_KTHREAD::HeaderOffset within struct bounds");
static_assert(KthreadLayout::InitialStackOffset < KthreadLayout::Size, "_KTHREAD::InitialStackOffset within struct bounds");
static_assert(KthreadLayout::KernelApcDisableOffset < KthreadLayout::Size, "_KTHREAD::KernelApcDisableOffset within struct bounds");
static_assert(KthreadLayout::PreviousModeOffset < KthreadLayout::Size, "_KTHREAD::PreviousModeOffset within struct bounds");
static_assert(KthreadLayout::PriorityOffset < KthreadLayout::Size, "_KTHREAD::PriorityOffset within struct bounds");
static_assert(KthreadLayout::ProcessOffset < KthreadLayout::Size, "_KTHREAD::ProcessOffset within struct bounds");
static_assert(KthreadLayout::SpecialApcDisableOffset < KthreadLayout::Size, "_KTHREAD::SpecialApcDisableOffset within struct bounds");
static_assert(KthreadLayout::StackBaseOffset < KthreadLayout::Size, "_KTHREAD::StackBaseOffset within struct bounds");
static_assert(KthreadLayout::StackLimitOffset < KthreadLayout::Size, "_KTHREAD::StackLimitOffset within struct bounds");
static_assert(KthreadLayout::StateOffset < KthreadLayout::Size, "_KTHREAD::StateOffset within struct bounds");
static_assert(KthreadLayout::SystemCallNumberOffset < KthreadLayout::Size, "_KTHREAD::SystemCallNumberOffset within struct bounds");
static_assert(KthreadLayout::TebOffset < KthreadLayout::Size, "_KTHREAD::TebOffset within struct bounds");
static_assert(KthreadLayout::TrapFrameOffset < KthreadLayout::Size, "_KTHREAD::TrapFrameOffset within struct bounds");
static_assert(KthreadLayout::WaitReasonOffset < KthreadLayout::Size, "_KTHREAD::WaitReasonOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_ETHREAD` (x64).
struct EthreadLayout
{
    constexpr static std::size_t Size = 0x798U;
    constexpr static std::size_t PdbFieldCount = 149U;
    constexpr static std::size_t TcbOffset = 0x0U;
    constexpr static std::size_t CreateTimeOffset = 0x4C0U;
    constexpr static std::size_t CidOffset = 0x508U;
    constexpr static std::size_t StartAddressOffset = 0x4E0U;
    constexpr static std::size_t Win32StartAddressOffset = 0x560U;
    constexpr static std::size_t ThreadListEntryOffset = 0x578U;
    constexpr static std::size_t CrossThreadFlagsOffset = 0x5A0U;
    constexpr static std::size_t SameThreadPassiveFlagsOffset = 0x5A4U;
    constexpr static std::size_t ActiveImpersonationInfoOffset = 0x5A0U;
    constexpr static std::size_t ClientSecurityOffset = 0x538U;
    constexpr static std::size_t ExitStatusOffset = 0x5D8U;
    constexpr static std::size_t ThreadNameOffset = 0x6A0U;
};
static_assert(EthreadLayout::Size == 0x798U && EthreadLayout::Size > 0U, "_ETHREAD x64 PDB size invariant");
static_assert(EthreadLayout::PdbFieldCount == 149U, "_ETHREAD x64 PDB field count invariant");
static_assert(EthreadLayout::ActiveImpersonationInfoOffset < EthreadLayout::Size, "_ETHREAD::ActiveImpersonationInfoOffset within struct bounds");
static_assert(EthreadLayout::CidOffset < EthreadLayout::Size, "_ETHREAD::CidOffset within struct bounds");
static_assert(EthreadLayout::ClientSecurityOffset < EthreadLayout::Size, "_ETHREAD::ClientSecurityOffset within struct bounds");
static_assert(EthreadLayout::CreateTimeOffset < EthreadLayout::Size, "_ETHREAD::CreateTimeOffset within struct bounds");
static_assert(EthreadLayout::CrossThreadFlagsOffset < EthreadLayout::Size, "_ETHREAD::CrossThreadFlagsOffset within struct bounds");
static_assert(EthreadLayout::ExitStatusOffset < EthreadLayout::Size, "_ETHREAD::ExitStatusOffset within struct bounds");
static_assert(EthreadLayout::SameThreadPassiveFlagsOffset < EthreadLayout::Size, "_ETHREAD::SameThreadPassiveFlagsOffset within struct bounds");
static_assert(EthreadLayout::StartAddressOffset < EthreadLayout::Size, "_ETHREAD::StartAddressOffset within struct bounds");
static_assert(EthreadLayout::TcbOffset < EthreadLayout::Size, "_ETHREAD::TcbOffset within struct bounds");
static_assert(EthreadLayout::ThreadListEntryOffset < EthreadLayout::Size, "_ETHREAD::ThreadListEntryOffset within struct bounds");
static_assert(EthreadLayout::ThreadNameOffset < EthreadLayout::Size, "_ETHREAD::ThreadNameOffset within struct bounds");
static_assert(EthreadLayout::Win32StartAddressOffset < EthreadLayout::Size, "_ETHREAD::Win32StartAddressOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_TOKEN` (x64).
struct TokenLayout
{
    constexpr static std::size_t Size = 0x5D0U;
    constexpr static std::size_t PdbFieldCount = 57U;
    constexpr static std::size_t TokenSourceOffset = 0x0U;
    constexpr static std::size_t TokenIdOffset = 0x10U;
    constexpr static std::size_t AuthenticationIdOffset = 0x18U;
    constexpr static std::size_t ParentTokenIdOffset = 0x20U;
    constexpr static std::size_t ExpirationTimeOffset = 0x28U;
    constexpr static std::size_t TokenLockOffset = 0x30U;
    constexpr static std::size_t PrivilegesOffset = 0x40U;
    constexpr static std::size_t AuditPolicyOffset = 0x58U;
    constexpr static std::size_t SessionIdOffset = 0x78U;
    constexpr static std::size_t UserAndGroupCountOffset = 0x7CU;
    constexpr static std::size_t RestrictedSidCountOffset = 0x80U;
    constexpr static std::size_t VariableLengthOffset = 0x84U;
    constexpr static std::size_t DynamicChargedOffset = 0x88U;
    constexpr static std::size_t DynamicAvailableOffset = 0x8CU;
    constexpr static std::size_t DefaultOwnerIndexOffset = 0x90U;
    constexpr static std::size_t UserAndGroupsOffset = 0x98U;
    constexpr static std::size_t TokenTypeOffset = 0xC0U;
    constexpr static std::size_t ImpersonationLevelOffset = 0xC4U;
    constexpr static std::size_t TokenFlagsOffset = 0xC8U;
    constexpr static std::size_t IntegrityLevelIndexOffset = 0xD0U;
    constexpr static std::size_t MandatoryPolicyOffset = 0xD4U;
    constexpr static std::size_t LogonSessionOffset = 0xD8U;
    constexpr static std::size_t TrustLevelSidOffset = 0x450U;
};
static_assert(TokenLayout::Size == 0x5D0U && TokenLayout::Size > 0U, "_TOKEN x64 PDB size invariant");
static_assert(TokenLayout::PdbFieldCount == 57U, "_TOKEN x64 PDB field count invariant");
static_assert(TokenLayout::AuditPolicyOffset < TokenLayout::Size, "_TOKEN::AuditPolicyOffset within struct bounds");
static_assert(TokenLayout::AuthenticationIdOffset < TokenLayout::Size, "_TOKEN::AuthenticationIdOffset within struct bounds");
static_assert(TokenLayout::DefaultOwnerIndexOffset < TokenLayout::Size, "_TOKEN::DefaultOwnerIndexOffset within struct bounds");
static_assert(TokenLayout::DynamicAvailableOffset < TokenLayout::Size, "_TOKEN::DynamicAvailableOffset within struct bounds");
static_assert(TokenLayout::DynamicChargedOffset < TokenLayout::Size, "_TOKEN::DynamicChargedOffset within struct bounds");
static_assert(TokenLayout::ExpirationTimeOffset < TokenLayout::Size, "_TOKEN::ExpirationTimeOffset within struct bounds");
static_assert(TokenLayout::ImpersonationLevelOffset < TokenLayout::Size, "_TOKEN::ImpersonationLevelOffset within struct bounds");
static_assert(TokenLayout::IntegrityLevelIndexOffset < TokenLayout::Size, "_TOKEN::IntegrityLevelIndexOffset within struct bounds");
static_assert(TokenLayout::LogonSessionOffset < TokenLayout::Size, "_TOKEN::LogonSessionOffset within struct bounds");
static_assert(TokenLayout::MandatoryPolicyOffset < TokenLayout::Size, "_TOKEN::MandatoryPolicyOffset within struct bounds");
static_assert(TokenLayout::ParentTokenIdOffset < TokenLayout::Size, "_TOKEN::ParentTokenIdOffset within struct bounds");
static_assert(TokenLayout::PrivilegesOffset < TokenLayout::Size, "_TOKEN::PrivilegesOffset within struct bounds");
static_assert(TokenLayout::RestrictedSidCountOffset < TokenLayout::Size, "_TOKEN::RestrictedSidCountOffset within struct bounds");
static_assert(TokenLayout::SessionIdOffset < TokenLayout::Size, "_TOKEN::SessionIdOffset within struct bounds");
static_assert(TokenLayout::TokenFlagsOffset < TokenLayout::Size, "_TOKEN::TokenFlagsOffset within struct bounds");
static_assert(TokenLayout::TokenIdOffset < TokenLayout::Size, "_TOKEN::TokenIdOffset within struct bounds");
static_assert(TokenLayout::TokenLockOffset < TokenLayout::Size, "_TOKEN::TokenLockOffset within struct bounds");
static_assert(TokenLayout::TokenSourceOffset < TokenLayout::Size, "_TOKEN::TokenSourceOffset within struct bounds");
static_assert(TokenLayout::TokenTypeOffset < TokenLayout::Size, "_TOKEN::TokenTypeOffset within struct bounds");
static_assert(TokenLayout::TrustLevelSidOffset < TokenLayout::Size, "_TOKEN::TrustLevelSidOffset within struct bounds");
static_assert(TokenLayout::UserAndGroupCountOffset < TokenLayout::Size, "_TOKEN::UserAndGroupCountOffset within struct bounds");
static_assert(TokenLayout::UserAndGroupsOffset < TokenLayout::Size, "_TOKEN::UserAndGroupsOffset within struct bounds");
static_assert(TokenLayout::VariableLengthOffset < TokenLayout::Size, "_TOKEN::VariableLengthOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_OBJECT_HEADER` (x64).
struct ObjectHeaderLayout
{
    constexpr static std::size_t Size = 0x38U;
    constexpr static std::size_t PdbFieldCount = 23U;
    constexpr static std::size_t PointerCountOffset = 0x0U;
    constexpr static std::size_t HandleCountOffset = 0x8U;
    constexpr static std::size_t LockOffset = 0x10U;
    constexpr static std::size_t TypeIndexOffset = 0x18U;
    constexpr static std::size_t TraceFlagsOffset = 0x19U;
    constexpr static std::size_t InfoMaskOffset = 0x1AU;
    constexpr static std::size_t FlagsOffset = 0x1BU;
    constexpr static std::size_t SecurityDescriptorOffset = 0x28U;
    constexpr static std::size_t BodyOffset = 0x30U;
};
static_assert(ObjectHeaderLayout::Size == 0x38U && ObjectHeaderLayout::Size > 0U, "_OBJECT_HEADER x64 PDB size invariant");
static_assert(ObjectHeaderLayout::PdbFieldCount == 23U, "_OBJECT_HEADER x64 PDB field count invariant");
static_assert(ObjectHeaderLayout::BodyOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::BodyOffset within struct bounds");
static_assert(ObjectHeaderLayout::FlagsOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::FlagsOffset within struct bounds");
static_assert(ObjectHeaderLayout::HandleCountOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::HandleCountOffset within struct bounds");
static_assert(ObjectHeaderLayout::InfoMaskOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::InfoMaskOffset within struct bounds");
static_assert(ObjectHeaderLayout::LockOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::LockOffset within struct bounds");
static_assert(ObjectHeaderLayout::PointerCountOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::PointerCountOffset within struct bounds");
static_assert(ObjectHeaderLayout::SecurityDescriptorOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::SecurityDescriptorOffset within struct bounds");
static_assert(ObjectHeaderLayout::TraceFlagsOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::TraceFlagsOffset within struct bounds");
static_assert(ObjectHeaderLayout::TypeIndexOffset < ObjectHeaderLayout::Size, "_OBJECT_HEADER::TypeIndexOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_OBJECT_TYPE` (x64).
struct ObjectTypeLayout
{
    constexpr static std::size_t Size = 0xE0U;
    constexpr static std::size_t PdbFieldCount = 14U;
    constexpr static std::size_t TypeListOffset = 0x0U;
    constexpr static std::size_t NameOffset = 0x10U;
    constexpr static std::size_t DefaultObjectOffset = 0x20U;
    constexpr static std::size_t IndexOffset = 0x28U;
    constexpr static std::size_t TotalNumberOfObjectsOffset = 0x2CU;
    constexpr static std::size_t TotalNumberOfHandlesOffset = 0x30U;
    constexpr static std::size_t TypeInfoOffset = 0x40U;
    constexpr static std::size_t TypeLockOffset = 0xB8U;
    constexpr static std::size_t KeyOffset = 0xC0U;
};
static_assert(ObjectTypeLayout::Size == 0xE0U && ObjectTypeLayout::Size > 0U, "_OBJECT_TYPE x64 PDB size invariant");
static_assert(ObjectTypeLayout::PdbFieldCount == 14U, "_OBJECT_TYPE x64 PDB field count invariant");
static_assert(ObjectTypeLayout::DefaultObjectOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::DefaultObjectOffset within struct bounds");
static_assert(ObjectTypeLayout::IndexOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::IndexOffset within struct bounds");
static_assert(ObjectTypeLayout::KeyOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::KeyOffset within struct bounds");
static_assert(ObjectTypeLayout::NameOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::NameOffset within struct bounds");
static_assert(ObjectTypeLayout::TotalNumberOfHandlesOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::TotalNumberOfHandlesOffset within struct bounds");
static_assert(ObjectTypeLayout::TotalNumberOfObjectsOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::TotalNumberOfObjectsOffset within struct bounds");
static_assert(ObjectTypeLayout::TypeInfoOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::TypeInfoOffset within struct bounds");
static_assert(ObjectTypeLayout::TypeListOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::TypeListOffset within struct bounds");
static_assert(ObjectTypeLayout::TypeLockOffset < ObjectTypeLayout::Size, "_OBJECT_TYPE::TypeLockOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_FILE_OBJECT` (x64).
struct FileObjectLayout
{
    constexpr static std::size_t Size = 0xD8U;
    constexpr static std::size_t PdbFieldCount = 30U;
    constexpr static std::size_t TypeOffset = 0x0U;
    constexpr static std::size_t SizeOffset = 0x2U;
    constexpr static std::size_t DeviceObjectOffset = 0x8U;
    constexpr static std::size_t VpbOffset = 0x10U;
    constexpr static std::size_t FsContextOffset = 0x18U;
    constexpr static std::size_t FsContext2Offset = 0x20U;
    constexpr static std::size_t SectionObjectPointerOffset = 0x28U;
    constexpr static std::size_t PrivateCacheMapOffset = 0x30U;
    constexpr static std::size_t FinalStatusOffset = 0x38U;
    constexpr static std::size_t RelatedFileObjectOffset = 0x40U;
    constexpr static std::size_t FlagsOffset = 0x50U;
    constexpr static std::size_t FileNameOffset = 0x58U;
    constexpr static std::size_t CurrentByteOffsetOffset = 0x68U;
};
static_assert(FileObjectLayout::Size == 0xD8U && FileObjectLayout::Size > 0U, "_FILE_OBJECT x64 PDB size invariant");
static_assert(FileObjectLayout::PdbFieldCount == 30U, "_FILE_OBJECT x64 PDB field count invariant");
static_assert(FileObjectLayout::CurrentByteOffsetOffset < FileObjectLayout::Size, "_FILE_OBJECT::CurrentByteOffsetOffset within struct bounds");
static_assert(FileObjectLayout::DeviceObjectOffset < FileObjectLayout::Size, "_FILE_OBJECT::DeviceObjectOffset within struct bounds");
static_assert(FileObjectLayout::FileNameOffset < FileObjectLayout::Size, "_FILE_OBJECT::FileNameOffset within struct bounds");
static_assert(FileObjectLayout::FinalStatusOffset < FileObjectLayout::Size, "_FILE_OBJECT::FinalStatusOffset within struct bounds");
static_assert(FileObjectLayout::FlagsOffset < FileObjectLayout::Size, "_FILE_OBJECT::FlagsOffset within struct bounds");
static_assert(FileObjectLayout::FsContext2Offset < FileObjectLayout::Size, "_FILE_OBJECT::FsContext2Offset within struct bounds");
static_assert(FileObjectLayout::FsContextOffset < FileObjectLayout::Size, "_FILE_OBJECT::FsContextOffset within struct bounds");
static_assert(FileObjectLayout::PrivateCacheMapOffset < FileObjectLayout::Size, "_FILE_OBJECT::PrivateCacheMapOffset within struct bounds");
static_assert(FileObjectLayout::RelatedFileObjectOffset < FileObjectLayout::Size, "_FILE_OBJECT::RelatedFileObjectOffset within struct bounds");
static_assert(FileObjectLayout::SectionObjectPointerOffset < FileObjectLayout::Size, "_FILE_OBJECT::SectionObjectPointerOffset within struct bounds");
static_assert(FileObjectLayout::SizeOffset < FileObjectLayout::Size, "_FILE_OBJECT::SizeOffset within struct bounds");
static_assert(FileObjectLayout::TypeOffset < FileObjectLayout::Size, "_FILE_OBJECT::TypeOffset within struct bounds");
static_assert(FileObjectLayout::VpbOffset < FileObjectLayout::Size, "_FILE_OBJECT::VpbOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_HANDLE_TABLE` (x64).
struct HandleTableLayout
{
    constexpr static std::size_t Size = 0x80U;
    constexpr static std::size_t PdbFieldCount = 17U;
    constexpr static std::size_t NextHandleNeedingPoolOffset = 0x0U;
    constexpr static std::size_t ExtraInfoPagesOffset = 0x4U;
    constexpr static std::size_t TableCodeOffset = 0x8U;
    constexpr static std::size_t QuotaProcessOffset = 0x10U;
    constexpr static std::size_t HandleTableListOffset = 0x18U;
    constexpr static std::size_t UniqueProcessIdOffset = 0x28U;
    constexpr static std::size_t FlagsOffset = 0x2CU;
};
static_assert(HandleTableLayout::Size == 0x80U && HandleTableLayout::Size > 0U, "_HANDLE_TABLE x64 PDB size invariant");
static_assert(HandleTableLayout::PdbFieldCount == 17U, "_HANDLE_TABLE x64 PDB field count invariant");
static_assert(HandleTableLayout::ExtraInfoPagesOffset < HandleTableLayout::Size, "_HANDLE_TABLE::ExtraInfoPagesOffset within struct bounds");
static_assert(HandleTableLayout::FlagsOffset < HandleTableLayout::Size, "_HANDLE_TABLE::FlagsOffset within struct bounds");
static_assert(HandleTableLayout::HandleTableListOffset < HandleTableLayout::Size, "_HANDLE_TABLE::HandleTableListOffset within struct bounds");
static_assert(HandleTableLayout::NextHandleNeedingPoolOffset < HandleTableLayout::Size, "_HANDLE_TABLE::NextHandleNeedingPoolOffset within struct bounds");
static_assert(HandleTableLayout::QuotaProcessOffset < HandleTableLayout::Size, "_HANDLE_TABLE::QuotaProcessOffset within struct bounds");
static_assert(HandleTableLayout::TableCodeOffset < HandleTableLayout::Size, "_HANDLE_TABLE::TableCodeOffset within struct bounds");
static_assert(HandleTableLayout::UniqueProcessIdOffset < HandleTableLayout::Size, "_HANDLE_TABLE::UniqueProcessIdOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_HANDLE_TABLE_ENTRY` (x64).
struct HandleTableEntryLayout
{
    constexpr static std::size_t Size = 0x10U;
    constexpr static std::size_t PdbFieldCount = 15U;
    constexpr static std::size_t VolatileLowValueOffset = 0x0U;
    constexpr static std::size_t LowValueOffset = 0x0U;
    constexpr static std::size_t HighValueOffset = 0x8U;
    constexpr static std::size_t GrantedAccessBitsOffset = 0x8U;
};
static_assert(HandleTableEntryLayout::Size == 0x10U && HandleTableEntryLayout::Size > 0U, "_HANDLE_TABLE_ENTRY x64 PDB size invariant");
static_assert(HandleTableEntryLayout::PdbFieldCount == 15U, "_HANDLE_TABLE_ENTRY x64 PDB field count invariant");
static_assert(HandleTableEntryLayout::GrantedAccessBitsOffset < HandleTableEntryLayout::Size, "_HANDLE_TABLE_ENTRY::GrantedAccessBitsOffset within struct bounds");
static_assert(HandleTableEntryLayout::HighValueOffset < HandleTableEntryLayout::Size, "_HANDLE_TABLE_ENTRY::HighValueOffset within struct bounds");
static_assert(HandleTableEntryLayout::LowValueOffset < HandleTableEntryLayout::Size, "_HANDLE_TABLE_ENTRY::LowValueOffset within struct bounds");
static_assert(HandleTableEntryLayout::VolatileLowValueOffset < HandleTableEntryLayout::Size, "_HANDLE_TABLE_ENTRY::VolatileLowValueOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_DEVICE_OBJECT` (x64).
struct DeviceObjectLayout
{
    constexpr static std::size_t Size = 0x150U;
    constexpr static std::size_t PdbFieldCount = 25U;
    constexpr static std::size_t TypeOffset = 0x0U;
    constexpr static std::size_t SizeOffset = 0x2U;
    constexpr static std::size_t ReferenceCountOffset = 0x4U;
    constexpr static std::size_t DriverObjectOffset = 0x8U;
    constexpr static std::size_t NextDeviceOffset = 0x10U;
    constexpr static std::size_t AttachedDeviceOffset = 0x18U;
    constexpr static std::size_t CurrentIrpOffset = 0x20U;
    constexpr static std::size_t FlagsOffset = 0x30U;
    constexpr static std::size_t CharacteristicsOffset = 0x34U;
    constexpr static std::size_t DeviceTypeOffset = 0x48U;
    constexpr static std::size_t StackSizeOffset = 0x4CU;
    constexpr static std::size_t DeviceExtensionOffset = 0x40U;
};
static_assert(DeviceObjectLayout::Size == 0x150U && DeviceObjectLayout::Size > 0U, "_DEVICE_OBJECT x64 PDB size invariant");
static_assert(DeviceObjectLayout::PdbFieldCount == 25U, "_DEVICE_OBJECT x64 PDB field count invariant");
static_assert(DeviceObjectLayout::AttachedDeviceOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::AttachedDeviceOffset within struct bounds");
static_assert(DeviceObjectLayout::CharacteristicsOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::CharacteristicsOffset within struct bounds");
static_assert(DeviceObjectLayout::CurrentIrpOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::CurrentIrpOffset within struct bounds");
static_assert(DeviceObjectLayout::DeviceExtensionOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::DeviceExtensionOffset within struct bounds");
static_assert(DeviceObjectLayout::DeviceTypeOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::DeviceTypeOffset within struct bounds");
static_assert(DeviceObjectLayout::DriverObjectOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::DriverObjectOffset within struct bounds");
static_assert(DeviceObjectLayout::FlagsOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::FlagsOffset within struct bounds");
static_assert(DeviceObjectLayout::NextDeviceOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::NextDeviceOffset within struct bounds");
static_assert(DeviceObjectLayout::ReferenceCountOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::ReferenceCountOffset within struct bounds");
static_assert(DeviceObjectLayout::SizeOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::SizeOffset within struct bounds");
static_assert(DeviceObjectLayout::StackSizeOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::StackSizeOffset within struct bounds");
static_assert(DeviceObjectLayout::TypeOffset < DeviceObjectLayout::Size, "_DEVICE_OBJECT::TypeOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_DRIVER_OBJECT` (x64).
struct DriverObjectLayout
{
    constexpr static std::size_t Size = 0x150U;
    constexpr static std::size_t PdbFieldCount = 15U;
    constexpr static std::size_t TypeOffset = 0x0U;
    constexpr static std::size_t SizeOffset = 0x2U;
    constexpr static std::size_t DeviceObjectOffset = 0x8U;
    constexpr static std::size_t FlagsOffset = 0x10U;
    constexpr static std::size_t DriverStartOffset = 0x18U;
    constexpr static std::size_t DriverSizeOffset = 0x20U;
    constexpr static std::size_t DriverSectionOffset = 0x28U;
    constexpr static std::size_t DriverExtensionOffset = 0x30U;
    constexpr static std::size_t DriverNameOffset = 0x38U;
    constexpr static std::size_t HardwareDatabaseOffset = 0x48U;
    constexpr static std::size_t FastIoDispatchOffset = 0x50U;
    constexpr static std::size_t DriverInitOffset = 0x58U;
    constexpr static std::size_t DriverStartIoOffset = 0x60U;
    constexpr static std::size_t DriverUnloadOffset = 0x68U;
    constexpr static std::size_t MajorFunctionOffset = 0x70U;
};
static_assert(DriverObjectLayout::Size == 0x150U && DriverObjectLayout::Size > 0U, "_DRIVER_OBJECT x64 PDB size invariant");
static_assert(DriverObjectLayout::PdbFieldCount == 15U, "_DRIVER_OBJECT x64 PDB field count invariant");
static_assert(DriverObjectLayout::DeviceObjectOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DeviceObjectOffset within struct bounds");
static_assert(DriverObjectLayout::DriverExtensionOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverExtensionOffset within struct bounds");
static_assert(DriverObjectLayout::DriverInitOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverInitOffset within struct bounds");
static_assert(DriverObjectLayout::DriverNameOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverNameOffset within struct bounds");
static_assert(DriverObjectLayout::DriverSectionOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverSectionOffset within struct bounds");
static_assert(DriverObjectLayout::DriverSizeOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverSizeOffset within struct bounds");
static_assert(DriverObjectLayout::DriverStartIoOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverStartIoOffset within struct bounds");
static_assert(DriverObjectLayout::DriverStartOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverStartOffset within struct bounds");
static_assert(DriverObjectLayout::DriverUnloadOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::DriverUnloadOffset within struct bounds");
static_assert(DriverObjectLayout::FastIoDispatchOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::FastIoDispatchOffset within struct bounds");
static_assert(DriverObjectLayout::FlagsOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::FlagsOffset within struct bounds");
static_assert(DriverObjectLayout::HardwareDatabaseOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::HardwareDatabaseOffset within struct bounds");
static_assert(DriverObjectLayout::MajorFunctionOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::MajorFunctionOffset within struct bounds");
static_assert(DriverObjectLayout::SizeOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::SizeOffset within struct bounds");
static_assert(DriverObjectLayout::TypeOffset < DriverObjectLayout::Size, "_DRIVER_OBJECT::TypeOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_IRP` (x64).
struct IrpLayout
{
    constexpr static std::size_t Size = 0xD0U;
    constexpr static std::size_t PdbFieldCount = 25U;
    constexpr static std::size_t TypeOffset = 0x0U;
    constexpr static std::size_t SizeOffset = 0x2U;
    constexpr static std::size_t MdlAddressOffset = 0x8U;
    constexpr static std::size_t FlagsOffset = 0x10U;
    constexpr static std::size_t AssociatedIrpOffset = 0x18U;
    constexpr static std::size_t IoStatusOffset = 0x30U;
    constexpr static std::size_t RequestorModeOffset = 0x40U;
    constexpr static std::size_t PendingReturnedOffset = 0x41U;
    constexpr static std::size_t StackCountOffset = 0x42U;
    constexpr static std::size_t CurrentLocationOffset = 0x43U;
    constexpr static std::size_t CancelOffset = 0x44U;
    constexpr static std::size_t CancelIrqlOffset = 0x45U;
    constexpr static std::size_t UserIosbOffset = 0x48U;
    constexpr static std::size_t UserEventOffset = 0x50U;
    constexpr static std::size_t UserBufferOffset = 0x70U;
    constexpr static std::size_t TailOffset = 0x78U;
};
static_assert(IrpLayout::Size == 0xD0U && IrpLayout::Size > 0U, "_IRP x64 PDB size invariant");
static_assert(IrpLayout::PdbFieldCount == 25U, "_IRP x64 PDB field count invariant");
static_assert(IrpLayout::AssociatedIrpOffset < IrpLayout::Size, "_IRP::AssociatedIrpOffset within struct bounds");
static_assert(IrpLayout::CancelIrqlOffset < IrpLayout::Size, "_IRP::CancelIrqlOffset within struct bounds");
static_assert(IrpLayout::CancelOffset < IrpLayout::Size, "_IRP::CancelOffset within struct bounds");
static_assert(IrpLayout::CurrentLocationOffset < IrpLayout::Size, "_IRP::CurrentLocationOffset within struct bounds");
static_assert(IrpLayout::FlagsOffset < IrpLayout::Size, "_IRP::FlagsOffset within struct bounds");
static_assert(IrpLayout::IoStatusOffset < IrpLayout::Size, "_IRP::IoStatusOffset within struct bounds");
static_assert(IrpLayout::MdlAddressOffset < IrpLayout::Size, "_IRP::MdlAddressOffset within struct bounds");
static_assert(IrpLayout::PendingReturnedOffset < IrpLayout::Size, "_IRP::PendingReturnedOffset within struct bounds");
static_assert(IrpLayout::RequestorModeOffset < IrpLayout::Size, "_IRP::RequestorModeOffset within struct bounds");
static_assert(IrpLayout::SizeOffset < IrpLayout::Size, "_IRP::SizeOffset within struct bounds");
static_assert(IrpLayout::StackCountOffset < IrpLayout::Size, "_IRP::StackCountOffset within struct bounds");
static_assert(IrpLayout::TailOffset < IrpLayout::Size, "_IRP::TailOffset within struct bounds");
static_assert(IrpLayout::TypeOffset < IrpLayout::Size, "_IRP::TypeOffset within struct bounds");
static_assert(IrpLayout::UserBufferOffset < IrpLayout::Size, "_IRP::UserBufferOffset within struct bounds");
static_assert(IrpLayout::UserEventOffset < IrpLayout::Size, "_IRP::UserEventOffset within struct bounds");
static_assert(IrpLayout::UserIosbOffset < IrpLayout::Size, "_IRP::UserIosbOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_IO_STACK_LOCATION` (x64).
struct IoStackLocationLayout
{
    constexpr static std::size_t Size = 0x48U;
    constexpr static std::size_t PdbFieldCount = 9U;
    constexpr static std::size_t MajorFunctionOffset = 0x0U;
    constexpr static std::size_t MinorFunctionOffset = 0x1U;
    constexpr static std::size_t FlagsOffset = 0x2U;
    constexpr static std::size_t ControlOffset = 0x3U;
    constexpr static std::size_t ParametersOffset = 0x8U;
    constexpr static std::size_t DeviceObjectOffset = 0x28U;
    constexpr static std::size_t FileObjectOffset = 0x30U;
    constexpr static std::size_t CompletionRoutineOffset = 0x38U;
    constexpr static std::size_t ContextOffset = 0x40U;
};
static_assert(IoStackLocationLayout::Size == 0x48U && IoStackLocationLayout::Size > 0U, "_IO_STACK_LOCATION x64 PDB size invariant");
static_assert(IoStackLocationLayout::PdbFieldCount == 9U, "_IO_STACK_LOCATION x64 PDB field count invariant");
static_assert(IoStackLocationLayout::CompletionRoutineOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::CompletionRoutineOffset within struct bounds");
static_assert(IoStackLocationLayout::ContextOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::ContextOffset within struct bounds");
static_assert(IoStackLocationLayout::ControlOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::ControlOffset within struct bounds");
static_assert(IoStackLocationLayout::DeviceObjectOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::DeviceObjectOffset within struct bounds");
static_assert(IoStackLocationLayout::FileObjectOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::FileObjectOffset within struct bounds");
static_assert(IoStackLocationLayout::FlagsOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::FlagsOffset within struct bounds");
static_assert(IoStackLocationLayout::MajorFunctionOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::MajorFunctionOffset within struct bounds");
static_assert(IoStackLocationLayout::MinorFunctionOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::MinorFunctionOffset within struct bounds");
static_assert(IoStackLocationLayout::ParametersOffset < IoStackLocationLayout::Size, "_IO_STACK_LOCATION::ParametersOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_MDL` (x64).
struct MdlLayout
{
    constexpr static std::size_t Size = 0x30U;
    constexpr static std::size_t PdbFieldCount = 10U;
    constexpr static std::size_t NextOffset = 0x0U;
    constexpr static std::size_t SizeOffset = 0x8U;
    constexpr static std::size_t MdlFlagsOffset = 0xAU;
    constexpr static std::size_t ProcessOffset = 0x10U;
    constexpr static std::size_t MappedSystemVaOffset = 0x18U;
    constexpr static std::size_t StartVaOffset = 0x20U;
    constexpr static std::size_t ByteCountOffset = 0x28U;
    constexpr static std::size_t ByteOffsetOffset = 0x2CU;
};
static_assert(MdlLayout::Size == 0x30U && MdlLayout::Size > 0U, "_MDL x64 PDB size invariant");
static_assert(MdlLayout::PdbFieldCount == 10U, "_MDL x64 PDB field count invariant");
static_assert(MdlLayout::ByteCountOffset < MdlLayout::Size, "_MDL::ByteCountOffset within struct bounds");
static_assert(MdlLayout::ByteOffsetOffset < MdlLayout::Size, "_MDL::ByteOffsetOffset within struct bounds");
static_assert(MdlLayout::MappedSystemVaOffset < MdlLayout::Size, "_MDL::MappedSystemVaOffset within struct bounds");
static_assert(MdlLayout::MdlFlagsOffset < MdlLayout::Size, "_MDL::MdlFlagsOffset within struct bounds");
static_assert(MdlLayout::NextOffset < MdlLayout::Size, "_MDL::NextOffset within struct bounds");
static_assert(MdlLayout::ProcessOffset < MdlLayout::Size, "_MDL::ProcessOffset within struct bounds");
static_assert(MdlLayout::SizeOffset < MdlLayout::Size, "_MDL::SizeOffset within struct bounds");
static_assert(MdlLayout::StartVaOffset < MdlLayout::Size, "_MDL::StartVaOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_KTRAP_FRAME` (x64).
struct KtrapFrameLayout
{
    constexpr static std::size_t Size = 0x190U;
    constexpr static std::size_t PdbFieldCount = 66U;
    constexpr static std::size_t PreviousModeOffset = 0x28U;
    constexpr static std::size_t SegCsOffset = 0x170U;
    constexpr static std::size_t SegSsOffset = 0x188U;
    constexpr static std::size_t RipOffset = 0x168U;
    constexpr static std::size_t RspOffset = 0x180U;
    constexpr static std::size_t RbpOffset = 0x158U;
    constexpr static std::size_t RaxOffset = 0x30U;
    constexpr static std::size_t RcxOffset = 0x38U;
    constexpr static std::size_t RdxOffset = 0x40U;
    constexpr static std::size_t R8Offset = 0x48U;
    constexpr static std::size_t R9Offset = 0x50U;
    constexpr static std::size_t EFlagsOffset = 0x178U;
};
static_assert(KtrapFrameLayout::Size == 0x190U && KtrapFrameLayout::Size > 0U, "_KTRAP_FRAME x64 PDB size invariant");
static_assert(KtrapFrameLayout::PdbFieldCount == 66U, "_KTRAP_FRAME x64 PDB field count invariant");
static_assert(KtrapFrameLayout::EFlagsOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::EFlagsOffset within struct bounds");
static_assert(KtrapFrameLayout::PreviousModeOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::PreviousModeOffset within struct bounds");
static_assert(KtrapFrameLayout::R8Offset < KtrapFrameLayout::Size, "_KTRAP_FRAME::R8Offset within struct bounds");
static_assert(KtrapFrameLayout::R9Offset < KtrapFrameLayout::Size, "_KTRAP_FRAME::R9Offset within struct bounds");
static_assert(KtrapFrameLayout::RaxOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RaxOffset within struct bounds");
static_assert(KtrapFrameLayout::RbpOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RbpOffset within struct bounds");
static_assert(KtrapFrameLayout::RcxOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RcxOffset within struct bounds");
static_assert(KtrapFrameLayout::RdxOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RdxOffset within struct bounds");
static_assert(KtrapFrameLayout::RipOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RipOffset within struct bounds");
static_assert(KtrapFrameLayout::RspOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::RspOffset within struct bounds");
static_assert(KtrapFrameLayout::SegCsOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::SegCsOffset within struct bounds");
static_assert(KtrapFrameLayout::SegSsOffset < KtrapFrameLayout::Size, "_KTRAP_FRAME::SegSsOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_KPCR` (x64).
struct KpcrLayout
{
    constexpr static std::size_t Size = 0xD080U;
    constexpr static std::size_t PdbFieldCount = 27U;
    constexpr static std::size_t GdtBaseOffset = 0x0U;
    constexpr static std::size_t TssBaseOffset = 0x8U;
    constexpr static std::size_t UserRspOffset = 0x10U;
    constexpr static std::size_t SelfOffset = 0x18U;
    constexpr static std::size_t CurrentPrcbOffset = 0x20U;
    constexpr static std::size_t IdtBaseOffset = 0x38U;
    constexpr static std::size_t MajorVersionOffset = 0x60U;
    constexpr static std::size_t MinorVersionOffset = 0x62U;
    constexpr static std::size_t PrcbOffset = 0x180U;
};
static_assert(KpcrLayout::Size == 0xD080U && KpcrLayout::Size > 0U, "_KPCR x64 PDB size invariant");
static_assert(KpcrLayout::PdbFieldCount == 27U, "_KPCR x64 PDB field count invariant");
static_assert(KpcrLayout::CurrentPrcbOffset < KpcrLayout::Size, "_KPCR::CurrentPrcbOffset within struct bounds");
static_assert(KpcrLayout::GdtBaseOffset < KpcrLayout::Size, "_KPCR::GdtBaseOffset within struct bounds");
static_assert(KpcrLayout::IdtBaseOffset < KpcrLayout::Size, "_KPCR::IdtBaseOffset within struct bounds");
static_assert(KpcrLayout::MajorVersionOffset < KpcrLayout::Size, "_KPCR::MajorVersionOffset within struct bounds");
static_assert(KpcrLayout::MinorVersionOffset < KpcrLayout::Size, "_KPCR::MinorVersionOffset within struct bounds");
static_assert(KpcrLayout::PrcbOffset < KpcrLayout::Size, "_KPCR::PrcbOffset within struct bounds");
static_assert(KpcrLayout::SelfOffset < KpcrLayout::Size, "_KPCR::SelfOffset within struct bounds");
static_assert(KpcrLayout::TssBaseOffset < KpcrLayout::Size, "_KPCR::TssBaseOffset within struct bounds");
static_assert(KpcrLayout::UserRspOffset < KpcrLayout::Size, "_KPCR::UserRspOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_KPRCB` (x64).
struct KprcbLayout
{
    constexpr static std::size_t Size = 0xCF00U;
    constexpr static std::size_t PdbFieldCount = 410U;
    constexpr static std::size_t MxCsrOffset = 0x0U;
    constexpr static std::size_t NumberOffset = 0x24U;
    constexpr static std::size_t CurrentThreadOffset = 0x8U;
    constexpr static std::size_t NextThreadOffset = 0x10U;
    constexpr static std::size_t IdleThreadOffset = 0x18U;
    constexpr static std::size_t RspBaseOffset = 0x28U;
    constexpr static std::size_t KernelDirectoryTableBaseOffset = 0xAE80U;
    constexpr static std::size_t InterruptCountOffset = 0x8640U;
};
static_assert(KprcbLayout::Size == 0xCF00U && KprcbLayout::Size > 0U, "_KPRCB x64 PDB size invariant");
static_assert(KprcbLayout::PdbFieldCount == 410U, "_KPRCB x64 PDB field count invariant");
static_assert(KprcbLayout::CurrentThreadOffset < KprcbLayout::Size, "_KPRCB::CurrentThreadOffset within struct bounds");
static_assert(KprcbLayout::IdleThreadOffset < KprcbLayout::Size, "_KPRCB::IdleThreadOffset within struct bounds");
static_assert(KprcbLayout::InterruptCountOffset < KprcbLayout::Size, "_KPRCB::InterruptCountOffset within struct bounds");
static_assert(KprcbLayout::KernelDirectoryTableBaseOffset < KprcbLayout::Size, "_KPRCB::KernelDirectoryTableBaseOffset within struct bounds");
static_assert(KprcbLayout::MxCsrOffset < KprcbLayout::Size, "_KPRCB::MxCsrOffset within struct bounds");
static_assert(KprcbLayout::NextThreadOffset < KprcbLayout::Size, "_KPRCB::NextThreadOffset within struct bounds");
static_assert(KprcbLayout::NumberOffset < KprcbLayout::Size, "_KPRCB::NumberOffset within struct bounds");
static_assert(KprcbLayout::RspBaseOffset < KprcbLayout::Size, "_KPRCB::RspBaseOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_KCPU_PARTITION` (x64).
struct KcpuPartitionLayout
{
    constexpr static std::size_t Size = 0x70U;
    constexpr static std::size_t PdbFieldCount = 6U;
    constexpr static std::size_t AffinityOffset = 0x0U;
    constexpr static std::size_t LockOffset = 0x8U;
    constexpr static std::size_t ProcessListOffset = 0x10U;
    constexpr static std::size_t CpuPartitionObjectOffset = 0x20U;
    constexpr static std::size_t AvailableCpusNotificationWorkItemOffset = 0x28U;
    constexpr static std::size_t FlagsOffset = 0x68U;
};
static_assert(KcpuPartitionLayout::Size == 0x70U && KcpuPartitionLayout::Size > 0U, "_KCPU_PARTITION x64 PDB size invariant");
static_assert(KcpuPartitionLayout::PdbFieldCount == 6U, "_KCPU_PARTITION x64 PDB field count invariant");
static_assert(KcpuPartitionLayout::AffinityOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::AffinityOffset within struct bounds");
static_assert(KcpuPartitionLayout::AvailableCpusNotificationWorkItemOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::AvailableCpusNotificationWorkItemOffset within struct bounds");
static_assert(KcpuPartitionLayout::CpuPartitionObjectOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::CpuPartitionObjectOffset within struct bounds");
static_assert(KcpuPartitionLayout::FlagsOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::FlagsOffset within struct bounds");
static_assert(KcpuPartitionLayout::LockOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::LockOffset within struct bounds");
static_assert(KcpuPartitionLayout::ProcessListOffset < KcpuPartitionLayout::Size, "_KCPU_PARTITION::ProcessListOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_PS_CPU_PARTITION` (x64).
struct PsCpuPartitionLayout
{
    constexpr static std::size_t Size = 0x20U;
    constexpr static std::size_t PdbFieldCount = 3U;
    constexpr static std::size_t PartitionOffset = 0x0U;
    constexpr static std::size_t ParentOffset = 0x8U;
    constexpr static std::size_t PartitionListEntryOffset = 0x10U;
};
static_assert(PsCpuPartitionLayout::Size == 0x20U && PsCpuPartitionLayout::Size > 0U, "_PS_CPU_PARTITION x64 PDB size invariant");
static_assert(PsCpuPartitionLayout::PdbFieldCount == 3U, "_PS_CPU_PARTITION x64 PDB field count invariant");
static_assert(PsCpuPartitionLayout::ParentOffset < PsCpuPartitionLayout::Size, "_PS_CPU_PARTITION::ParentOffset within struct bounds");
static_assert(PsCpuPartitionLayout::PartitionListEntryOffset < PsCpuPartitionLayout::Size, "_PS_CPU_PARTITION::PartitionListEntryOffset within struct bounds");
static_assert(PsCpuPartitionLayout::PartitionOffset < PsCpuPartitionLayout::Size, "_PS_CPU_PARTITION::PartitionOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntdll!_EJOB` (x64).
struct EjobLayout
{
    constexpr static std::size_t Size = 0x728U;
    constexpr static std::size_t PdbFieldCount = 163U;
    constexpr static std::size_t EventOffset = 0x0U;
    constexpr static std::size_t JobLinksOffset = 0x18U;
    constexpr static std::size_t ProcessListHeadOffset = 0x28U;
    constexpr static std::size_t JobLockOffset = 0x38U;
    constexpr static std::size_t TotalProcessesOffset = 0xD4U;
    constexpr static std::size_t ActiveProcessesOffset = 0xD8U;
    constexpr static std::size_t LimitFlagsOffset = 0x100U;
    constexpr static std::size_t ParentJobOffset = 0x518U;
    constexpr static std::size_t ServerSiloGlobalsOffset = 0x5E0U;
};
static_assert(EjobLayout::Size == 0x728U && EjobLayout::Size > 0U, "_EJOB x64 PDB size invariant");
static_assert(EjobLayout::PdbFieldCount == 163U, "_EJOB x64 PDB field count invariant");
static_assert(EjobLayout::ActiveProcessesOffset < EjobLayout::Size, "_EJOB::ActiveProcessesOffset within struct bounds");
static_assert(EjobLayout::EventOffset < EjobLayout::Size, "_EJOB::EventOffset within struct bounds");
static_assert(EjobLayout::JobLinksOffset < EjobLayout::Size, "_EJOB::JobLinksOffset within struct bounds");
static_assert(EjobLayout::JobLockOffset < EjobLayout::Size, "_EJOB::JobLockOffset within struct bounds");
static_assert(EjobLayout::LimitFlagsOffset < EjobLayout::Size, "_EJOB::LimitFlagsOffset within struct bounds");
static_assert(EjobLayout::ParentJobOffset < EjobLayout::Size, "_EJOB::ParentJobOffset within struct bounds");
static_assert(EjobLayout::ProcessListHeadOffset < EjobLayout::Size, "_EJOB::ProcessListHeadOffset within struct bounds");
static_assert(EjobLayout::ServerSiloGlobalsOffset < EjobLayout::Size, "_EJOB::ServerSiloGlobalsOffset within struct bounds");
static_assert(EjobLayout::TotalProcessesOffset < EjobLayout::Size, "_EJOB::TotalProcessesOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_MMVAD_SHORT` (x64).
struct MmVadShortLayout
{
    constexpr static std::size_t Size = 0x40U;
    constexpr static std::size_t PdbFieldCount = 14U;
    constexpr static std::size_t VadNodeOffset = 0x0U;
    constexpr static std::size_t StartingVpnOffset = 0x18U;
    constexpr static std::size_t EndingVpnOffset = 0x1CU;
    constexpr static std::size_t StartingVpnHighOffset = 0x20U;
    constexpr static std::size_t EndingVpnHighOffset = 0x21U;
    constexpr static std::size_t UOffset = 0x30U;
};
static_assert(MmVadShortLayout::Size == 0x40U && MmVadShortLayout::Size > 0U, "_MMVAD_SHORT x64 PDB size invariant");
static_assert(MmVadShortLayout::PdbFieldCount == 14U, "_MMVAD_SHORT x64 PDB field count invariant");
static_assert(MmVadShortLayout::EndingVpnHighOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::EndingVpnHighOffset within struct bounds");
static_assert(MmVadShortLayout::EndingVpnOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::EndingVpnOffset within struct bounds");
static_assert(MmVadShortLayout::StartingVpnHighOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::StartingVpnHighOffset within struct bounds");
static_assert(MmVadShortLayout::StartingVpnOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::StartingVpnOffset within struct bounds");
static_assert(MmVadShortLayout::UOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::UOffset within struct bounds");
static_assert(MmVadShortLayout::VadNodeOffset < MmVadShortLayout::Size, "_MMVAD_SHORT::VadNodeOffset within struct bounds");

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_MMVAD` (x64).
struct MmVadLayout
{
    constexpr static std::size_t Size = 0x88U;
    constexpr static std::size_t PdbFieldCount = 9U;
    constexpr static std::size_t CoreOffset = 0x0U;
    constexpr static std::size_t SubsectionOffset = 0x48U;
    constexpr static std::size_t FirstPrototypePteOffset = 0x50U;
    constexpr static std::size_t LastContiguousPteOffset = 0x58U;
};
static_assert(MmVadLayout::Size == 0x88U && MmVadLayout::Size > 0U, "_MMVAD x64 PDB size invariant");
static_assert(MmVadLayout::PdbFieldCount == 9U, "_MMVAD x64 PDB field count invariant");
static_assert(MmVadLayout::CoreOffset < MmVadLayout::Size, "_MMVAD::CoreOffset within struct bounds");
static_assert(MmVadLayout::FirstPrototypePteOffset < MmVadLayout::Size, "_MMVAD::FirstPrototypePteOffset within struct bounds");
static_assert(MmVadLayout::LastContiguousPteOffset < MmVadLayout::Size, "_MMVAD::LastContiguousPteOffset within struct bounds");
static_assert(MmVadLayout::SubsectionOffset < MmVadLayout::Size, "_MMVAD::SubsectionOffset within struct bounds");

static_assert(EprocessLayout::PcbOffset == 0U && EprocessLayout::Size >= KprocessLayout::Size, "_EPROCESS embeds _KPROCESS at offset 0");
static_assert(EthreadLayout::TcbOffset == 0U && EthreadLayout::Size >= KthreadLayout::Size, "_ETHREAD embeds _KTHREAD at offset 0");
static_assert(MmVadLayout::CoreOffset == 0U && MmVadLayout::Size >= MmVadShortLayout::Size, "_MMVAD embeds _MMVAD_SHORT at offset 0");
static_assert(KpcrLayout::PrcbOffset + KprcbLayout::Size <= KpcrLayout::Size, "_KPCR embeds _KPRCB within bounds");
} // namespace CbNt::Native::Builds::Win11_26340_10032::KernelLayouts
