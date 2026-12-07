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

/// @brief Build 10.0.26340.10032 PDB offsets for `ntoskrnl!_PS_CPU_PARTITION` (x64).
struct PsCpuPartitionLayout
{
    constexpr static std::size_t Size = 0x20U;
    constexpr static std::size_t PdbFieldCount = 3U;
    constexpr static std::size_t PartitionOffset = 0x0U;
    constexpr static std::size_t ParentOffset = 0x8U;
    constexpr static std::size_t PartitionListEntryOffset = 0x10U;
};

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

} // namespace CbNt::Native::Builds::Win11_26340_10032::KernelLayouts
