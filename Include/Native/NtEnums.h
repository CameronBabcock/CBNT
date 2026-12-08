#pragma once

/// @file NtEnums.h
/// @brief Authoritative C++23 enum class definitions for Windows 11 Build 10.0.26340.10032.
/// @note Core InfoClass enums (SystemInformationClass, FileInformationClass, JobObjectInformationClass,
///       ObjectInformationClass, WobInformationClass, PsMitigationOption, etc.) are extracted directly
///       from Microsoft Build 10.0.26340.10032 PDB symbols (`ntdll.pdb`, `ntkrnlmp.pdb`, `combase.pdb`, and companion RSDS-matched Build 26340 PDBs).

#include <cstdint>

#include "NtMacroGuardPush.inc"

namespace CbNt::Native
{
/// @brief NtQuerySystemInformation / NtSetSystemInformation class (PDB-verified Build 26340).
enum class SystemInformationClass : std::uint32_t
{
    BasicInformation = 0U,
    ProcessorInformation = 1U,
    PerformanceInformation = 2U,
    TimeOfDayInformation = 3U,
    PathInformation = 4U,
    ProcessInformation = 5U,
    CallCountInformation = 6U,
    DeviceInformation = 7U,
    ProcessorPerformanceInformation = 8U,
    FlagsInformation = 9U,
    CallTimeInformation = 10U,
    ModuleInformation = 11U,
    LocksInformation = 12U,
    StackTraceInformation = 13U,
    PagedPoolInformation = 14U,
    NonPagedPoolInformation = 15U,
    HandleInformation = 16U,
    ObjectInformation = 17U,
    PageFileInformation = 18U,
    VdmInstemulInformation = 19U,
    VdmBopInformation = 20U,
    FileCacheInformation = 21U,
    PoolTagInformation = 22U,
    InterruptInformation = 23U,
    DpcBehaviorInformation = 24U,
    FullMemoryInformation = 25U,
    LoadGdiDriverInformation = 26U,
    UnloadGdiDriverInformation = 27U,
    TimeAdjustmentInformation = 28U,
    SummaryMemoryInformation = 29U,
    MirrorMemoryInformation = 30U,
    PerformanceTraceInformation = 31U,
    Obsolete0 = 32U,
    ExceptionInformation = 33U,
    CrashDumpStateInformation = 34U,
    KernelDebuggerInformation = 35U,
    ContextSwitchInformation = 36U,
    RegistryQuotaInformation = 37U,
    ExtendServiceTableInformation = 38U,
    PrioritySeperation = 39U,
    VerifierAddDriverInformation = 40U,
    VerifierRemoveDriverInformation = 41U,
    ProcessorIdleInformation = 42U,
    LegacyDriverInformation = 43U,
    CurrentTimeZoneInformation = 44U,
    LookasideInformation = 45U,
    TimeSlipNotification = 46U,
    SessionCreate = 47U,
    SessionDetach = 48U,
    SessionInformation = 49U,
    RangeStartInformation = 50U,
    VerifierInformation = 51U,
    VerifierReserved = 52U,
    SessionProcessInformation = 53U,
    LoadGdiDriverInSystemSpace = 54U,
    NumaProcessorMap = 55U,
    PrefetcherInformation = 56U,
    ExtendedProcessInformation = 57U,
    RecommendedSharedDataAlignment = 58U,
    ComPlusPackage = 59U,
    NumaAvailableMemory = 60U,
    ProcessorPowerInformation = 61U,
    EmulationBasicInformation = 62U,
    EmulationProcessorInformation = 63U,
    ExtendedHandleInformation = 64U,
    LostDelayedWriteInformation = 65U,
    BigPoolInformation = 66U,
    SessionPoolTagInformation = 67U,
    SessionMappedViewInformation = 68U,
    HotpatchInformation = 69U,
    ObjectSecurityMode = 70U,
    WatchdogTimerHandler = 71U,
    WatchdogTimerInformation = 72U,
    LogicalProcessorInformation = 73U,
    Wow64SharedInformationObsolete = 74U,
    RegisterFirmwareTableInformationHandler = 75U,
    FirmwareTableInformation = 76U,
    ModuleInformationEx = 77U,
    VerifierTriageInformation = 78U,
    SuperfetchInformation = 79U,
    MemoryListInformation = 80U,
    FileCacheInformationEx = 81U,
    ThreadPriorityClientIdInformation = 82U,
    ProcessorIdleCycleTimeInformation = 83U,
    VerifierCancellationInformation = 84U,
    ProcessorPowerInformationEx = 85U,
    RefTraceInformation = 86U,
    SpecialPoolInformation = 87U,
    ProcessIdInformation = 88U,
    ErrorPortInformation = 89U,
    BootEnvironmentInformation = 90U,
    HypervisorInformation = 91U,
    VerifierInformationEx = 92U,
    TimeZoneInformation = 93U,
    ImageFileExecutionOptionsInformation = 94U,
    CoverageInformation = 95U,
    PrefetchPatchInformation = 96U,
    VerifierFaultsInformation = 97U,
    SystemPartitionInformation = 98U,
    SystemDiskInformation = 99U,
    ProcessorPerformanceDistribution = 100U,
    NumaProximityNodeInformation = 101U,
    DynamicTimeZoneInformation = 102U,
    CodeIntegrityInformation = 103U,
    ProcessorMicrocodeUpdateInformation = 104U,
    ProcessorBrandString = 105U,
    VirtualAddressInformation = 106U,
    LogicalProcessorAndGroupInformation = 107U,
    ProcessorCycleTimeInformation = 108U,
    StoreInformation = 109U,
    RegistryAppendString = 110U,
    AitSamplingValue = 111U,
    VhdBootInformation = 112U,
    CpuQuotaInformation = 113U,
    NativeBasicInformation = 114U,
    ErrorPortTimeouts = 115U,
    LowPriorityIoInformation = 116U,
    BootEntropyInformation = 117U,
    VerifierCountersInformation = 118U,
    PagedPoolInformationEx = 119U,
    SystemPtesInformationEx = 120U,
    NodeDistanceInformation = 121U,
    AcpiAuditInformation = 122U,
    BasicPerformanceInformation = 123U,
    QueryPerformanceCounterInformation = 124U,
    SessionBigPoolInformation = 125U,
    BootGraphicsInformation = 126U,
    ScrubPhysicalMemoryInformation = 127U,
    BadPageInformation = 128U,
    ProcessorProfileControlArea = 129U,
    CombinePhysicalMemoryInformation = 130U,
    EntropyInterruptTimingInformation = 131U,
    ConsoleInformation = 132U,
    PlatformBinaryInformation = 133U,
    PolicyInformation = 134U,
    HypervisorProcessorCountInformation = 135U,
    DeviceDataInformation = 136U,
    DeviceDataEnumerationInformation = 137U,
    MemoryTopologyInformation = 138U,
    MemoryChannelInformation = 139U,
    BootLogoInformation = 140U,
    ProcessorPerformanceInformationEx = 141U,
    CriticalProcessErrorLogInformation = 142U,
    SecureBootPolicyInformation = 143U,
    PageFileInformationEx = 144U,
    SecureBootInformation = 145U,
    EntropyInterruptTimingRawInformation = 146U,
    PortableWorkspaceEfiLauncherInformation = 147U,
    FullProcessInformation = 148U,
    KernelDebuggerInformationEx = 149U,
    BootMetadataInformation = 150U,
    SoftRebootInformation = 151U,
    ElamCertificateInformation = 152U,
    OfflineDumpConfigInformation = 153U,
    ProcessorFeaturesInformation = 154U,
    RegistryReconciliationInformation = 155U,
    EdidInformation = 156U,
    ManufacturingInformation = 157U,
    EnergyEstimationConfigInformation = 158U,
    HypervisorDetailInformation = 159U,
    ProcessorCycleStatsInformation = 160U,
    VmGenerationCountInformation = 161U,
    TrustedPlatformModuleInformation = 162U,
    KernelDebuggerFlags = 163U,
    CodeIntegrityPolicyInformation = 164U,
    IsolatedUserModeInformation = 165U,
    HardwareSecurityTestInterfaceResultsInformation = 166U,
    SingleModuleInformation = 167U,
    AllowedCpuSetsInformation = 168U,
    VsmProtectionInformation = 169U,
    InterruptCpuSetsInformation = 170U,
    SecureBootPolicyFullInformation = 171U,
    CodeIntegrityPolicyFullInformation = 172U,
    AffinitizedInterruptProcessorInformation = 173U,
    RootSiloInformation = 174U,
    CpuSetInformation = 175U,
    CpuSetTagInformation = 176U,
    Win32WerStartCallout = 177U,
    SecureKernelProfileInformation = 178U,
    CodeIntegrityPlatformManifestInformation = 179U,
    InterruptSteeringInformation = 180U,
    SupportedProcessorArchitectures = 181U,
    MemoryUsageInformation = 182U,
    CodeIntegrityCertificateInformation = 183U,
    PhysicalMemoryInformation = 184U,
    ControlFlowTransition = 185U,
    KernelDebuggingAllowed = 186U,
    ActivityModerationExeState = 187U,
    ActivityModerationUserSettings = 188U,
    CodeIntegrityPoliciesFullInformation = 189U,
    CodeIntegrityUnlockInformation = 190U,
    IntegrityQuotaInformation = 191U,
    FlushInformation = 192U,
    ProcessorIdleMaskInformation = 193U,
    SecureDumpEncryptionInformation = 194U,
    WriteConstraintInformation = 195U,
    KernelVaShadowInformation = 196U,
    HypervisorSharedPageInformation = 197U,
    FirmwareBootPerformanceInformation = 198U,
    CodeIntegrityVerificationInformation = 199U,
    FirmwarePartitionInformation = 200U,
    SpeculationControlInformation = 201U,
    DmaGuardPolicyInformation = 202U,
    EnclaveLaunchControlInformation = 203U,
    WorkloadAllowedCpuSetsInformation = 204U,
    CodeIntegrityUnlockModeInformation = 205U,
    LeapSecondInformation = 206U,
    Flags2Information = 207U,
    SecurityModelInformation = 208U,
    CodeIntegritySyntheticCacheInformation = 209U,
    FeatureConfigurationInformation = 210U,
    FeatureConfigurationSectionInformation = 211U,
    FeatureUsageSubscriptionInformation = 212U,
    SecureSpeculationControlInformation = 213U,
    SpacesBootInformation = 214U,
    FwRamdiskInformation = 215U,
    WheaIpmiHardwareInformation = 216U,
    DifSetRuleClassInformation = 217U,
    DifClearRuleClassInformation = 218U,
    DifApplyPluginVerificationOnDriver = 219U,
    DifRemovePluginVerificationOnDriver = 220U,
    ShadowStackInformation = 221U,
    BuildVersionInformation = 222U,
    PoolLimitInformation = 223U,
    CodeIntegrityAddDynamicStore = 224U,
    CodeIntegrityClearDynamicStores = 225U,
    DifPoolTrackingInformation = 226U,
    PoolZeroingInformation = 227U,
    DpcWatchdogInformation = 228U,
    DpcWatchdogInformation2 = 229U,
    SupportedProcessorArchitectures2 = 230U,
    SingleProcessorRelationshipInformation = 231U,
    XfgCheckFailureInformation = 232U,
    IommuStateInformation = 233U,
    HypervisorMinrootInformation = 234U,
    HypervisorBootPagesInformation = 235U,
    PointerAuthInformation = 236U,
    SecureKernelDebuggerInformation = 237U,
    OriginalImageFeatureInformation = 238U,
    MemoryNumaInformation = 239U,
    MemoryNumaPerformanceInformation = 240U,
    CodeIntegritySignedPoliciesFullInformation = 241U,
    SecureCoreInformation = 242U,
    TrustedAppsRuntimeInformation = 243U,
    BadPageInformationEx = 244U,
    ResourceDeadlockTimeout = 245U,
    BreakOnContextUnwindFailureInformation = 246U,
    OslRamdiskInformation = 247U,
    ProcessorFeaturesBitMapInformation = 250U,
    BasicProcessInformation = 252U,
    HandleCountInformation = 253U,
    RuntimeAttestationReport = 254U,
    CodeIntegrityEndpointSecurityInformation = 256U,
    MaxSystemInfoClass = 257U,
};

/// @brief NtQueryInformationFile / NtSetInformationFile class (PDB-verified Build 26340).
enum class FileInformationClass : std::uint32_t
{
    FileDirectoryInformation = 1U,
    FileFullDirectoryInformation = 2U,
    FileBothDirectoryInformation = 3U,
    FileBasicInformation = 4U,
    FileStandardInformation = 5U,
    FileInternalInformation = 6U,
    FileEaInformation = 7U,
    FileAccessInformation = 8U,
    FileNameInformation = 9U,
    FileRenameInformation = 10U,
    FileLinkInformation = 11U,
    FileNamesInformation = 12U,
    FileDispositionInformation = 13U,
    FilePositionInformation = 14U,
    FileFullEaInformation = 15U,
    FileModeInformation = 16U,
    FileAlignmentInformation = 17U,
    FileAllInformation = 18U,
    FileAllocationInformation = 19U,
    FileEndOfFileInformation = 20U,
    FileAlternateNameInformation = 21U,
    FileStreamInformation = 22U,
    FilePipeInformation = 23U,
    FilePipeLocalInformation = 24U,
    FilePipeRemoteInformation = 25U,
    FileMailslotQueryInformation = 26U,
    FileMailslotSetInformation = 27U,
    FileCompressionInformation = 28U,
    FileObjectIdInformation = 29U,
    FileCompletionInformation = 30U,
    FileMoveClusterInformation = 31U,
    FileQuotaInformation = 32U,
    FileReparsePointInformation = 33U,
    FileNetworkOpenInformation = 34U,
    FileAttributeTagInformation = 35U,
    FileTrackingInformation = 36U,
    FileIdBothDirectoryInformation = 37U,
    FileIdFullDirectoryInformation = 38U,
    FileValidDataLengthInformation = 39U,
    FileShortNameInformation = 40U,
    FileIoCompletionNotificationInformation = 41U,
    FileIoStatusBlockRangeInformation = 42U,
    FileIoPriorityHintInformation = 43U,
    FileSfioReserveInformation = 44U,
    FileSfioVolumeInformation = 45U,
    FileHardLinkInformation = 46U,
    FileProcessIdsUsingFileInformation = 47U,
    FileNormalizedNameInformation = 48U,
    FileNetworkPhysicalNameInformation = 49U,
    FileIdGlobalTxDirectoryInformation = 50U,
    FileIsRemoteDeviceInformation = 51U,
    FileUnusedInformation = 52U,
    FileNumaNodeInformation = 53U,
    FileStandardLinkInformation = 54U,
    FileRemoteProtocolInformation = 55U,
    FileRenameInformationBypassAccessCheck = 56U,
    FileLinkInformationBypassAccessCheck = 57U,
    FileVolumeNameInformation = 58U,
    FileIdInformation = 59U,
    FileIdExtdDirectoryInformation = 60U,
    FileReplaceCompletionInformation = 61U,
    FileHardLinkFullIdInformation = 62U,
    FileIdExtdBothDirectoryInformation = 63U,
    FileDispositionInformationEx = 64U,
    FileRenameInformationEx = 65U,
    FileRenameInformationExBypassAccessCheck = 66U,
    FileDesiredStorageClassInformation = 67U,
    FileStatInformation = 68U,
    FileMemoryPartitionInformation = 69U,
    FileStatLxInformation = 70U,
    FileCaseSensitiveInformation = 71U,
    FileLinkInformationEx = 72U,
    FileLinkInformationExBypassAccessCheck = 73U,
    FileStorageReserveIdInformation = 74U,
    FileCaseSensitiveInformationForceAccessCheck = 75U,
    FileKnownFolderInformation = 76U,
    FileStatBasicInformation = 77U,
    FileId64ExtdDirectoryInformation = 78U,
    FileId64ExtdBothDirectoryInformation = 79U,
    FileIdAllExtdDirectoryInformation = 80U,
    FileIdAllExtdBothDirectoryInformation = 81U,
    FileStreamReservationInformation = 82U,
    FileMupProviderInfo = 83U,
    FileMaximumInformation = 84U,
};

/// @brief NtQueryVolumeInformationFile / NtSetVolumeInformationFile class (PDB-verified Build 26340).
enum class FsInformationClass : std::uint32_t
{
    FileFsVolumeInformation = 1U,
    FileFsLabelInformation = 2U,
    FileFsSizeInformation = 3U,
    FileFsDeviceInformation = 4U,
    FileFsAttributeInformation = 5U,
    FileFsControlInformation = 6U,
    FileFsFullSizeInformation = 7U,
    FileFsObjectIdInformation = 8U,
    FileFsDriverPathInformation = 9U,
    FileFsVolumeFlagsInformation = 10U,
    FileFsSectorSizeInformation = 11U,
    FileFsDataCopyInformation = 12U,
    FileFsMetadataSizeInformation = 13U,
    FileFsFullSizeInformationEx = 14U,
    FileFsGuidInformation = 15U,
    FileFsMaximumInformation = 16U,
};

/// @brief NtQueryInformationJobObject / NtSetInformationJobObject class (PDB-verified Build 26340).
enum class JobObjectInformationClass : std::uint32_t
{
    JobObjectBasicAccountingInformation = 1U,
    JobObjectBasicLimitInformation = 2U,
    JobObjectBasicProcessIdList = 3U,
    JobObjectBasicUIRestrictions = 4U,
    JobObjectSecurityLimitInformation = 5U,
    JobObjectEndOfJobTimeInformation = 6U,
    JobObjectAssociateCompletionPortInformation = 7U,
    JobObjectBasicAndIoAccountingInformation = 8U,
    JobObjectExtendedLimitInformation = 9U,
    JobObjectJobSetInformation = 10U,
    JobObjectGroupInformation = 11U,
    JobObjectNotificationLimitInformation = 12U,
    JobObjectLimitViolationInformation = 13U,
    JobObjectGroupInformationEx = 14U,
    JobObjectCpuRateControlInformation = 15U,
    JobObjectCompletionFilter = 16U,
    JobObjectCompletionCounter = 17U,
    JobObjectFreezeInformation = 18U,
    JobObjectExtendedAccountingInformation = 19U,
    JobObjectWakeInformation = 20U,
    JobObjectBackgroundInformation = 21U,
    JobObjectSchedulingRankBiasInformation = 22U,
    JobObjectTimerVirtualizationInformation = 23U,
    JobObjectCycleTimeNotification = 24U,
    JobObjectClearEvent = 25U,
    JobObjectInterferenceInformation = 26U,
    JobObjectClearPeakJobMemoryUsed = 27U,
    JobObjectMemoryUsageInformation = 28U,
    JobObjectSharedCommit = 29U,
    JobObjectContainerId = 30U,
    JobObjectIoRateControlInformation = 31U,
    JobObjectSiloRootDirectory = 37U,
    JobObjectServerSiloBasicInformation = 38U,
    JobObjectServerSiloUserSharedData = 39U,
    JobObjectServerSiloInitialize = 40U,
    JobObjectServerSiloRunningState = 41U,
    JobObjectIoAttribution = 42U,
    JobObjectMemoryPartitionInformation = 43U,
    JobObjectContainerTelemetryId = 44U,
    JobObjectSiloSystemRoot = 45U,
    JobObjectEnergyTrackingState = 46U,
    JobObjectThreadImpersonationInformation = 47U,
    JobObjectIoPriorityLimit = 48U,
    JobObjectPagePriorityLimit = 49U,
    JobObjectServerSiloDiagnosticInformation = 50U,
    JobObjectReserved1Information = 18U,
    JobObjectReserved2Information = 19U,
    JobObjectReserved3Information = 20U,
    JobObjectReserved4Information = 21U,
    JobObjectReserved5Information = 22U,
    JobObjectReserved6Information = 23U,
    JobObjectReserved7Information = 24U,
    JobObjectReserved8Information = 25U,
    JobObjectReserved9Information = 26U,
    JobObjectReserved10Information = 27U,
    JobObjectReserved11Information = 28U,
    JobObjectReserved12Information = 29U,
    JobObjectReserved13Information = 30U,
    JobObjectReserved14Information = 31U,
    JobObjectNetRateControlInformation = 32U,
    JobObjectNotificationLimitInformation2 = 33U,
    JobObjectLimitViolationInformation2 = 34U,
    JobObjectCreateSilo = 35U,
    JobObjectSiloBasicInformation = 36U,
    JobObjectReserved15Information = 37U,
    JobObjectReserved16Information = 38U,
    JobObjectReserved17Information = 39U,
    JobObjectReserved18Information = 40U,
    JobObjectReserved19Information = 41U,
    JobObjectReserved20Information = 42U,
    JobObjectReserved21Information = 43U,
    JobObjectReserved22Information = 44U,
    JobObjectReserved23Information = 45U,
    JobObjectReserved24Information = 46U,
    JobObjectReserved25Information = 47U,
    JobObjectReserved26Information = 48U,
    JobObjectReserved27Information = 49U,
    JobObjectReserved28Information = 50U,
    JobObjectNetworkAccountingInformation = 51U,
    MaxJobObjectInfoClass = 52U,
};

/// @brief NtQueryObject / NtSetInformationObject class (PDB-verified Build 26340).
enum class ObjectInformationClass : std::uint32_t
{
    ObjectBasicInformation = 0U,
    ObjectNameInformation = 1U,
    ObjectTypeInformation = 2U,
    ObjectTypesInformation = 3U,
    ObjectHandleFlagInformation = 4U,
    ObjectSessionInformation = 5U,
    ObjectSessionObjectInformation = 6U,
    MaxObjectInfoClass = 7U,
};

/// @brief ETW trace information class (PDB-verified Build 26340).
enum class TraceInformationClass : std::uint32_t
{
    TraceIdClass = 0U,
    TraceHandleClass = 1U,
    TraceEnableFlagsClass = 2U,
    TraceEnableLevelClass = 3U,
    GlobalLoggerHandleClass = 4U,
    EventLoggerHandleClass = 5U,
    AllLoggerHandlesClass = 6U,
    TraceHandleByNameClass = 7U,
    LoggerEventsLostClass = 8U,
    TraceSessionSettingsClass = 9U,
    LoggerEventsLoggedClass = 10U,
    DiskIoNotifyRoutinesClass = 11U,
    TraceInformationClassReserved1 = 12U,
    AllPossibleNotifyRoutinesClass = 12U,
    FltIoNotifyRoutinesClass = 13U,
    TraceInformationClassReserved2 = 14U,
    WdfNotifyRoutinesClass = 15U,
    MaxTraceInformationClass = 16U,
};

/// @brief NtManageWobTicket information class (PDB-verified Build 26340 ntdll!_WOB_INFORMATION_CLASS).
enum class WobInformationClass : std::uint32_t
{
    QueryQos = 0U,
    QueryCpuPriority = 1U,
    Max = 2U,
};

/// @brief Process mitigation policy option indices (PDB-verified Build 26340).
enum class PsMitigationOption : std::uint32_t
{
    Nx = 0U,
    Sehop = 1U,
    ForceRelocateImages = 2U,
    HeapTerminate = 3U,
    BottomUpAslr = 4U,
    HighEntropyAslr = 5U,
    StrictHandleChecks = 6U,
    Win32kSystemCallDisable = 7U,
    ExtensionPointDisable = 8U,
    ProhibitDynamicCode = 9U,
    ControlFlowGuard = 10U,
    BlockNonMicrosoftBinaries = 11U,
    FontDisable = 12U,
    ImageLoadNoRemote = 13U,
    ImageLoadNoLowLabel = 14U,
    ImageLoadPreferSystem32 = 15U,
    ReturnFlowGuard = 16U,
    LoaderIntegrityContinuity = 17U,
    StrictControlFlowGuard = 18U,
    RestrictSetThreadContext = 19U,
    RopStackpivot = 20U,
    RopCallerCheck = 21U,
    RopSimexec = 22U,
    ExportAddressFilter = 23U,
    ExportAddressFilterPlus = 24U,
    RestrictChildProcessCreation = 25U,
    ImportAddressFilter = 26U,
    ModuleTamperingProtection = 27U,
    RestrictIndirectBranchPrediction = 28U,
    SpeculativeStoreBypassDisable = 29U,
    AllowDowngradeDynamicCodePolicy = 30U,
    CetUserShadowStacks = 31U,
    UserCetSetContextIpValidation = 32U,
    BlockNonCetBinaries = 33U,
    ReservedWasXfg = 34U,
    PointerAuthUserIp = 35U,
    CetDynamicApisOutOfProcOnly = 36U,
    RedirectionTrust = 37U,
    RestrictCoreSharing = 38U,
    FsctlSystemCallDisable = 39U,
};

/// @brief Protected process signer identity (PDB-verified Build 26340).
enum class PsProtectedSigner : std::uint32_t
{
    None = 0U,
    Authenticode = 1U,
    CodeGen = 2U,
    Antimalware = 3U,
    Lsa = 4U,
    Windows = 5U,
    WinTcb = 6U,
    WinSystem = 7U,
    App = 8U,
    Max = 9U,
};

/// @brief Protected process level (PDB-verified Build 26340).
enum class PsProtectedType : std::uint32_t
{
    None = 0U,
    ProtectedLight = 1U,
    Protected = 2U,
    Max = 3U,
};

/// @brief Loader DLL load reason (PDB-verified Build 26340).
enum class LdrDllLoadReason : std::int32_t
{
    StaticDependency = 0,
    StaticForwarderDependency = 1,
    DynamicForwarderDependency = 2,
    DelayloadDependency = 3,
    DynamicLoad = 4,
    AsImageLoad = 5,
    AsDataLoad = 6,
    EnclavePrimary = 7,
    EnclaveDependency = 8,
    PatchImage = 9,
    Unknown = -1,
};

/// @brief Loader DDAG node state (PDB-verified Build 26340).
enum class LdrDdagState : std::int32_t
{
    Merged = -5,
    InitError = -4,
    SnapError = -3,
    Unloaded = -2,
    Unloading = -1,
    PlaceHolder = 0,
    Mapping = 1,
    Mapped = 2,
    WaitingForDependencies = 3,
    Snapping = 4,
    Snapped = 5,
    Condensed = 6,
    ReadyToInit = 7,
    Initializing = 8,
    ReadyToRun = 9,
};

/// @brief Thread pool callback priority (PDB-verified Build 26340).
enum class TpCallbackPriority : std::uint32_t
{
    High = 0U,
    Normal = 1U,
    Low = 2U,
    Invalid = 3U,
    Count = 3U,
};

/// @brief I/O priority hint levels (PDB-verified Build 26340).
enum class IoPriorityHint : std::uint32_t
{
    VeryLow = 0U,
    Low = 1U,
    Normal = 2U,
    High = 3U,
    Critical = 4U,
    MaxIoPriorityTypes = 5U,
};

/// @brief Memory caching attributes (PDB-verified Build 26340).
enum class MemoryCachingType : std::int32_t
{
    NonCached = 0,
    Cached = 1,
    WriteCombined = 2,
    HardwareCoherentCached = 3,
    NonCachedUnordered = 4,
    USWCCached = 5,
    MaximumCacheType = 6,
    NotMapped = -1,
};

/// @brief Kernel event reset behavior (NotificationEvent / SynchronizationEvent).
enum class EventType : std::uint32_t
{
    NotificationEvent = 0U,
    SynchronizationEvent = 1U,
};

/// @brief Windows product type (WinNt / LanManNt / Server).
enum class NtProductType : std::uint32_t
{
    WinNt = 1U,
    LanManNt = 2U,
    Server = 3U,
};

/// @brief Kernel/user execution mode (KernelMode / UserMode).
enum class ProcessorMode : std::uint32_t
{
    KernelMode = 0U,
    UserMode = 1U,
    MaximumMode = 2U,
};

/// @brief Security impersonation level.
enum class SecurityImpersonationLevel : std::uint32_t
{
    SecurityAnonymous = 0U,
    SecurityIdentification = 1U,
    SecurityImpersonation = 2U,
    SecurityDelegation = 3U,
};

/// @brief Access token type (Primary / Impersonation).
enum class TokenType : std::uint32_t
{
    TokenPrimary = 1U,
    TokenImpersonation = 2U,
};

/// @brief NtNotifyChangeDirectoryFileEx information class.
enum class DirectoryNotifyInformationClass : std::uint32_t
{
    DirectoryNotifyInformation = 1U,
    DirectoryNotifyExtendedInformation = 2U,
    DirectoryNotifyFullInformation = 3U,
    DirectoryNotifyMaximumInformation = 4U,
};

/// @brief Kernel memory pool type (PDB-verified Build 26340).
enum class PoolType : std::uint32_t
{
    NonPagedPool = 0U,
    NonPagedPoolExecute = 0U,
    PagedPool = 1U,
    NonPagedPoolMustSucceed = 2U,
    DontUseThisType = 3U,
    NonPagedPoolCacheAligned = 4U,
    PagedPoolCacheAligned = 5U,
    NonPagedPoolCacheAlignedMustS = 6U,
    MaxPoolType = 7U,
    NonPagedPoolBase = 0U,
    NonPagedPoolBaseMustSucceed = 2U,
    NonPagedPoolBaseCacheAligned = 4U,
    NonPagedPoolBaseCacheAlignedMustS = 6U,
    NonPagedPoolSession = 32U,
    PagedPoolSession = 33U,
    NonPagedPoolMustSucceedSession = 34U,
    DontUseThisTypeSession = 35U,
    NonPagedPoolCacheAlignedSession = 36U,
    PagedPoolCacheAlignedSession = 37U,
    NonPagedPoolCacheAlignedMustSSession = 38U,
    NonPagedPoolNx = 512U,
    NonPagedPoolNxCacheAligned = 516U,
    NonPagedPoolSessionNx = 544U,
};

/// @brief MDL page probe access mode.
enum class LockOperation : std::uint32_t
{
    IoReadAccess = 0U,
    IoWriteAccess = 1U,
    IoModifyAccess = 2U,
};

/// @brief SEH exception handler disposition.
enum class ExceptionDisposition : std::uint32_t
{
    ExceptionContinueExecution = 0U,
    ExceptionContinueSearch = 1U,
    ExceptionNestedException = 2U,
    ExceptionCollidedUnwind = 3U,
};

/// @brief NtQueryInformationProcess / NtSetInformationProcess class. (PDB TPI: `combase.pdb!_PROCESSINFOCLASS`).
enum class ProcessInfoClass : std::uint32_t
{
    ProcessBasicInformation = 0U,
    ProcessQuotaLimits = 1U,
    ProcessIoCounters = 2U,
    ProcessVmCounters = 3U,
    ProcessTimes = 4U,
    ProcessBasePriority = 5U,
    ProcessRaisePriority = 6U,
    ProcessDebugPort = 7U,
    ProcessExceptionPort = 8U,
    ProcessAccessToken = 9U,
    ProcessLdtInformation = 10U,
    ProcessLdtSize = 11U,
    ProcessDefaultHardErrorMode = 12U,
    ProcessIoPortHandlers = 13U,
    ProcessPooledUsageAndLimits = 14U,
    ProcessWorkingSetWatch = 15U,
    ProcessUserModeIOPL = 16U,
    ProcessEnableAlignmentFaultFixup = 17U,
    ProcessPriorityClass = 18U,
    ProcessWx86Information = 19U,
    ProcessHandleCount = 20U,
    ProcessAffinityMask = 21U,
    ProcessPriorityBoost = 22U,
    ProcessDeviceMap = 23U,
    ProcessSessionInformation = 24U,
    ProcessForegroundInformation = 25U,
    ProcessWow64Information = 26U,
    ProcessImageFileName = 27U,
    ProcessLUIDDeviceMapsEnabled = 28U,
    ProcessBreakOnTermination = 29U,
    ProcessDebugObjectHandle = 30U,
    ProcessDebugFlags = 31U,
    ProcessHandleTracing = 32U,
    ProcessIoPriority = 33U,
    ProcessExecuteFlags = 34U,
    ProcessTlsInformation = 35U,
    ProcessCookie = 36U,
    ProcessImageInformation = 37U,
    ProcessCycleTime = 38U,
    ProcessPagePriority = 39U,
    ProcessInstrumentationCallback = 40U,
    ProcessThreadStackAllocation = 41U,
    ProcessWorkingSetWatchEx = 42U,
    ProcessImageFileNameWin32 = 43U,
    ProcessImageFileMapping = 44U,
    ProcessAffinityUpdateMode = 45U,
    ProcessMemoryAllocationMode = 46U,
    ProcessGroupInformation = 47U,
    ProcessTokenVirtualizationEnabled = 48U,
    ProcessOwnerInformation = 49U,
    ProcessWindowInformation = 50U,
    ProcessHandleInformation = 51U,
    ProcessMitigationPolicy = 52U,
    ProcessDynamicFunctionTableInformation = 53U,
    ProcessHandleCheckingMode = 54U,
    ProcessKeepAliveCount = 55U,
    ProcessRevokeFileHandles = 56U,
    ProcessWorkingSetControl = 57U,
    ProcessHandleTable = 58U,
    ProcessCheckStackExtentsMode = 59U,
    ProcessCommandLineInformation = 60U,
    ProcessProtectionInformation = 61U,
    ProcessMemoryExhaustion = 62U,
    ProcessFaultInformation = 63U,
    ProcessTelemetryIdInformation = 64U,
    ProcessCommitReleaseInformation = 65U,
    ProcessDefaultCpuSetsInformation = 66U,
    ProcessAllowedCpuSetsInformation = 67U,
    ProcessReserved1Information = 66U,
    ProcessReserved2Information = 67U,
    ProcessSubsystemProcess = 68U,
    ProcessJobMemoryInformation = 69U,
    ProcessInPrivate = 70U,
    ProcessRaiseUMExceptionOnInvalidHandleClose = 71U,
    ProcessIumChallengeResponse = 72U,
    ProcessChildProcessInformation = 73U,
    ProcessHighGraphicsPriorityInformation = 74U,
    ProcessSubsystemInformation = 75U,
    ProcessEnergyValues = 76U,
    ProcessPowerThrottlingState = 77U,
    ProcessReserved3Information = 78U,
    ProcessWin32kSyscallFilterInformation = 79U,
    ProcessDisableSystemAllowedCpuSets = 80U,
    ProcessWakeInformation = 81U,
    ProcessEnergyTrackingState = 82U,
    ProcessManageWritesToExecutableMemory = 83U,
    ProcessCaptureTrustletLiveDump = 84U,
    ProcessTelemetryCoverage = 85U,
    ProcessEnclaveInformation = 86U,
    ProcessEnableReadWriteVmLogging = 87U,
    ProcessUptimeInformation = 88U,
    ProcessImageSection = 89U,
    ProcessDebugAuthInformation = 90U,
    ProcessSystemResourceManagement = 91U,
    ProcessSequenceNumber = 92U,
    ProcessReserved4Information = 93U,
    ProcessSecurityDomainInformation = 94U,
    ProcessCombineSecurityDomainsInformation = 95U,
    ProcessEnableLogging = 96U,
    ProcessLeapSecondInformation = 97U,
    ProcessFiberShadowStackAllocation = 98U,
    ProcessFreeFiberShadowStackAllocation = 99U,
    ProcessAltSystemCallInformation = 100U,
    ProcessDynamicEHContinuationTargets = 101U,
    ProcessDynamicEnforcedCetCompatibleRanges = 102U,
    ProcessCreateStateChange = 103U,
    ProcessApplyStateChange = 104U,
    ProcessEnableOptionalXStateFeatures = 105U,
    ProcessAltPrefetchParam = 106U,
    ProcessAssignCpuPartitions = 107U,
    ProcessPriorityClassEx = 108U,
    ProcessMembershipInformation = 109U,
    ProcessEffectiveIoPriority = 110U,
    ProcessEffectivePagePriority = 111U,
    ProcessSchedulerSharedData = 112U,
    ProcessSlistRollbackInformation = 113U,
    ProcessNetworkIoCounters = 114U,
    ProcessFindFirstThreadByTebValue = 115U,
    ProcessEnclaveAddressSpaceRestriction = 116U,
    MaxProcessInfoClass = 117U,
};

/// @brief NtQueryInformationThread / NtSetInformationThread class. (PDB TPI: `combase.pdb!_THREADINFOCLASS`).
enum class ThreadInfoClass : std::uint32_t
{
    ThreadBasicInformation = 0U,
    ThreadTimes = 1U,
    ThreadPriority = 2U,
    ThreadBasePriority = 3U,
    ThreadAffinityMask = 4U,
    ThreadImpersonationToken = 5U,
    ThreadDescriptorTableEntry = 6U,
    ThreadEnableAlignmentFaultFixup = 7U,
    ThreadEventPairReusable = 8U,
    ThreadQuerySetWin32StartAddress = 9U,
    ThreadZeroTlsCell = 10U,
    ThreadPerformanceCount = 11U,
    ThreadAmILastThread = 12U,
    ThreadIdealProcessor = 13U,
    ThreadPriorityBoost = 14U,
    ThreadSetTlsArrayAddress = 15U,
    ThreadIsIoPending = 16U,
    ThreadHideFromDebugger = 17U,
    ThreadBreakOnTermination = 18U,
    ThreadSwitchLegacyState = 19U,
    ThreadIsTerminated = 20U,
    ThreadLastSystemCall = 21U,
    ThreadIoPriority = 22U,
    ThreadCycleTime = 23U,
    ThreadPagePriority = 24U,
    ThreadActualBasePriority = 25U,
    ThreadTebInformation = 26U,
    ThreadCSwitchMon = 27U,
    ThreadCSwitchPmu = 28U,
    ThreadWow64Context = 29U,
    ThreadGroupInformation = 30U,
    ThreadUmsInformation = 31U,
    ThreadCounterProfiling = 32U,
    ThreadIdealProcessorEx = 33U,
    ThreadCpuAccountingInformation = 34U,
    ThreadSuspendCount = 35U,
    ThreadHeterogeneousCpuPolicy = 36U,
    ThreadContainerId = 37U,
    ThreadNameInformation = 38U,
    ThreadSelectedCpuSets = 39U,
    ThreadSystemThreadInformation = 40U,
    ThreadActualGroupAffinity = 41U,
    ThreadDynamicCodePolicyInfo = 42U,
    ThreadExplicitCaseSensitivity = 43U,
    ThreadWorkOnBehalfTicket = 44U,
    ThreadSubsystemInformation = 45U,
    ThreadDbgkWerReportActive = 46U,
    ThreadAttachContainer = 47U,
    ThreadManageWritesToExecutableMemory = 48U,
    ThreadPowerThrottlingState = 49U,
    ThreadWorkloadClass = 50U,
    ThreadCreateStateChange = 51U,
    ThreadApplyStateChange = 52U,
    ThreadStrongerBadHandleChecks = 53U,
    ThreadEffectiveIoPriority = 54U,
    ThreadEffectivePagePriority = 55U,
    ThreadUpdateLockOwnership = 56U,
    ThreadSchedulerSharedDataSlot = 57U,
    ThreadTebInformationAtomic = 58U,
    ThreadIndexInformation = 59U,
    MaxThreadInfoClass = 60U,
};

/// @brief NtQueryVirtualMemory information class. (PDB TPI: `combase.pdb!_MEMORY_INFORMATION_CLASS`).
enum class MemoryInformationClass : std::uint32_t
{
    MemoryBasicInformation = 0U,
    MemoryWorkingSetInformation = 1U,
    MemoryMappedFilenameInformation = 2U,
    MemoryRegionInformation = 3U,
    MemoryWorkingSetExInformation = 4U,
    MemorySharedCommitInformation = 5U,
    MemoryImageInformation = 6U,
    MemoryRegionInformationEx = 7U,
    MemoryPrivilegedBasicInformation = 8U,
    MemoryEnclaveImageInformation = 9U,
    MemoryBasicInformationCapped = 10U,
    MemoryPhysicalContiguityInformation = 11U,
    MemoryBadInformation = 12U,
    MemoryBadInformationAllProcesses = 13U,
    MemoryImageExtensionInformation = 14U,
};

/// @brief NtSetInformationVirtualMemory information class. (PDB TPI: `combase.pdb!_VIRTUAL_MEMORY_INFORMATION_CLASS`).
enum class VirtualMemoryInformationClass : std::uint32_t
{
    VmPrefetchInformation = 0U,
    VmPagePriorityInformation = 1U,
    VmCfgCallTargetInformation = 2U,
    VmPageDirtyStateInformation = 3U,
    VmImageHotPatchInformation = 4U,
    VmPhysicalContiguityInformation = 5U,
    VmVirtualMachinePrepopulateInformation = 6U,
    VmRemoveFromWorkingSetInformation = 7U,
};

/// @brief NtQuerySection information class. (PDB TPI: `combase.pdb!_SECTION_INFORMATION_CLASS`).
enum class SectionInformationClass : std::uint32_t
{
    SectionBasicInformation = 0U,
    SectionImageInformation = 1U,
    SectionRelocationInformation = 2U,
    SectionOriginalBaseInformation = 3U,
    SectionInternalImageInformation = 4U,
    MaxSectionInfoClass = 5U,
};

/// @brief Section view inheritance across child processes. (PDB TPI: `combase.pdb!_SECTION_INHERIT`).
enum class SectionInherit : std::uint32_t
{
    ViewShare = 1U,
    ViewUnmap = 2U,
};

/// @brief NtQueryKey information class. (PDB TPI: `combase.pdb!_KEY_INFORMATION_CLASS`).
enum class KeyInformationClass : std::uint32_t
{
    KeyBasicInformation = 0U,
    KeyNodeInformation = 1U,
    KeyFullInformation = 2U,
    KeyNameInformation = 3U,
    KeyCachedInformation = 4U,
    KeyFlagsInformation = 5U,
    KeyVirtualizationInformation = 6U,
    KeyHandleTagsInformation = 7U,
    KeyTrustInformation = 8U,
    KeyLayerInformation = 9U,
    MaxKeyInfoClass = 10U,
};

/// @brief NtSetInformationKey information class. (PDB TPI: `combase.pdb!_KEY_SET_INFORMATION_CLASS`).
enum class KeySetInformationClass : std::uint32_t
{
    KeyWriteTimeInformation = 0U,
    KeyWow64FlagsInformation = 1U,
    KeyControlFlagsInformation = 2U,
    KeySetVirtualizationInformation = 3U,
    KeySetDebugInformation = 4U,
    KeySetHandleTagsInformation = 5U,
    KeySetLayerInformation = 6U,
    MaxKeySetInfoClass = 7U,
};

/// @brief NtQueryValueKey information class. (PDB TPI: `combase.pdb!_KEY_VALUE_INFORMATION_CLASS`).
enum class KeyValueInformationClass : std::uint32_t
{
    KeyValueBasicInformation = 0U,
    KeyValueFullInformation = 1U,
    KeyValuePartialInformation = 2U,
    KeyValueFullInformationAlign64 = 3U,
    KeyValuePartialInformationAlign64 = 4U,
    KeyValueLayerInformation = 5U,
    MaxKeyValueInfoClass = 6U,
};

/// @brief NtQueryEvent information class. (PDB TPI: `combase.pdb!_EVENT_INFORMATION_CLASS`).
enum class EventInformationClass : std::uint32_t
{
    EventBasicInformation = 0U,
};

/// @brief NtQueryMutant information class. (PDB TPI: `combase.pdb!_MUTANT_INFORMATION_CLASS`).
enum class MutantInformationClass : std::uint32_t
{
    MutantBasicInformation = 0U,
    MutantOwnerInformation = 1U,
};

/// @brief NtQuerySemaphore information class. (PDB TPI: `combase.pdb!_SEMAPHORE_INFORMATION_CLASS`).
enum class SemaphoreInformationClass : std::uint32_t
{
    SemaphoreBasicInformation = 0U,
};

/// @brief NtQueryTimer information class. (PDB TPI: `combase.pdb!_TIMER_INFORMATION_CLASS`).
enum class TimerInformationClass : std::uint32_t
{
    TimerBasicInformation = 0U,
};

/// @brief NtQueryIoCompletion information class. (PDB TPI: `combase.pdb!_IO_COMPLETION_INFORMATION_CLASS`).
enum class IoCompletionInformationClass : std::uint32_t
{
    IoCompletionBasicInformation = 0U,
};

/// @brief Legacy LPC port information class. (PDB TPI: `combase.pdb!_PORT_INFORMATION_CLASS`).
enum class PortInformationClass : std::uint32_t
{
    PortBasicInformation = 0U,
    PortDumpInformation = 1U,
};

/// @brief ALPC port query/set information class. (PDB TPI: `combase.pdb!_ALPC_PORT_INFORMATION_CLASS`).
enum class AlpcPortInformationClass : std::uint32_t
{
    AlpcBasicInformation = 0U,
    AlpcPortInformation = 1U,
    AlpcAssociateCompletionPortInformation = 2U,
    AlpcConnectedSIDInformation = 3U,
    AlpcServerInformation = 4U,
    AlpcMessageZoneInformation = 5U,
    AlpcRegisterCompletionListInformation = 6U,
    AlpcUnregisterCompletionListInformation = 7U,
    AlpcAdjustCompletionListConcurrencyCountInformation = 8U,
    AlpcRegisterCallbackInformation = 9U,
    AlpcCompletionListRundownInformation = 10U,
    AlpcWaitForPortReferences = 11U,
    AlpcServerSessionInformation = 12U,
};

/// @brief ALPC message query/set information class. (PDB TPI: `combase.pdb!_ALPC_MESSAGE_INFORMATION_CLASS`).
enum class AlpcMessageInformationClass : std::uint32_t
{
    AlpcMessageSidInformation = 0U,
    AlpcMessageTokenModifiedIdInformation = 1U,
    AlpcMessageDirectStatusInformation = 2U,
    AlpcMessageHandleInformation = 3U,
};

/// @brief NtQueryInformationWorkerFactory / NtSetInformationWorkerFactory class. (PDB TPI: `combase.pdb!_WORKERFACTORYINFOCLASS`).
enum class WorkerFactoryInfoClass : std::uint32_t
{
    WorkerFactoryTimeout = 0U,
    WorkerFactoryRetryTimeout = 1U,
    WorkerFactoryIdleTimeout = 2U,
    WorkerFactoryBindingCount = 3U,
    WorkerFactoryThreadMinimum = 4U,
    WorkerFactoryThreadMaximum = 5U,
    WorkerFactoryPaused = 6U,
    WorkerFactoryBasicInformation = 7U,
    WorkerFactoryAdjustThreadGoal = 8U,
    WorkerFactoryCallbackType = 9U,
    WorkerFactoryStackInformation = 10U,
    WorkerFactoryThreadBasePriority = 11U,
    WorkerFactoryTimeoutWaiters = 12U,
    WorkerFactoryFlags = 13U,
    WorkerFactoryThreadSoftMaximum = 14U,
    WorkerFactoryThreadCpuSets = 15U,
    MaxWorkerFactoryInfoClass = 16U,
};

/// @brief NtQueryInformationAtom information class. (PDB TPI: `combase.pdb!_ATOM_INFORMATION_CLASS`).
enum class AtomInformationClass : std::uint32_t
{
    AtomBasicInformation = 0U,
    AtomTableInformation = 1U,
};

/// @brief NtManagePartition information class. (PDB TPI: `combase.pdb!_PARTITION_INFORMATION_CLASS`).
enum class PartitionInformationClass : std::uint32_t
{
    SystemMemoryPartitionInformation = 0U,
    SystemMemoryPartitionMoveMemory = 1U,
    SystemMemoryPartitionAddPagefile = 2U,
    SystemMemoryPartitionCombineMemory = 3U,
    SystemMemoryPartitionInitialAddMemory = 4U,
    SystemMemoryPartitionGetMemoryEvents = 5U,
    SystemMemoryPartitionSetAttributes = 6U,
    SystemMemoryPartitionNodeInformation = 7U,
    SystemMemoryPartitionCreateLargePages = 8U,
    SystemMemoryPartitionDedicatedMemoryInformation = 9U,
    SystemMemoryPartitionOpenDedicatedMemory = 10U,
    SystemMemoryPartitionMemoryChargeAttributes = 11U,
    SystemMemoryPartitionClearAttributes = 12U,
    SystemMemoryPartitionSetMemoryThresholds = 13U,
    SystemMemoryPartitionMemoryListCommand = 14U,
    SystemMemoryPartitionMax = 15U,
};

/// @brief NtManageHotPatch information class. (PDB TPI: `combase.pdb!_HOT_PATCH_INFORMATION_CLASS`).
enum class HotPatchInformationClass : std::uint32_t
{
    ManageHotPatchLoadPatch = 0U,
    ManageHotPatchUnloadPatch = 1U,
    ManageHotPatchQueryPatches = 2U,
    ManageHotPatchLoadPatchForUser = 3U,
    ManageHotPatchUnloadPatchForUser = 4U,
    ManageHotPatchQueryPatchesForUser = 5U,
    ManageHotPatchQueryActivePatches = 6U,
    ManageHotPatchApplyImagePatch = 7U,
    ManageHotPatchQuerySinglePatch = 8U,
    ManageHotPatchCheckEnabled = 9U,
    ManageHotPatchCreatePatchSection = 10U,
    ManageHotPatchQueryPatchForBaseImage = 11U,
    ManageHotPatchMax = 12U,
};

/// @brief NtChangeProcessState transition kind. (PDB TPI: `combase.pdb!_PROCESS_STATE_CHANGE_TYPE`).
enum class ProcessStateChangeType : std::uint32_t
{
    ProcessStateChangeSuspend = 0U,
    ProcessStateChangeResume = 1U,
    ProcessStateChangeMax = 2U,
};

/// @brief NtChangeThreadState transition kind. (PDB TPI: `combase.pdb!_THREAD_STATE_CHANGE_TYPE`).
enum class ThreadStateChangeType : std::uint32_t
{
    ThreadStateChangeSuspend = 0U,
    ThreadStateChangeResume = 1U,
    ThreadStateChangeMax = 2U,
};

/// @brief Output value type for NtQuerySecurityPolicy (passed by pointer). (PDB TPI: `combase.pdb!_SECURE_SETTING_VALUE_TYPE`).
enum class SecureSettingValueType : std::uint32_t
{
    SecureSettingValueTypeBoolean = 0U,
    SecureSettingValueTypeUlong = 1U,
    SecureSettingValueTypeBinary = 2U,
    SecureSettingValueTypeString = 3U,
    SecureSettingValueTypeUnknown = 4U,
};

/// @brief NtQueryWnfStateNameInformation query kind. (PDB TPI: `combase.pdb!_WNF_STATE_NAME_INFORMATION`).
enum class WnfStateNameInformation : std::uint32_t
{
    WnfInfoStateNameExist = 0U,
    WnfInfoSubscribersPresent = 1U,
    WnfInfoIsQuiescent = 2U,
};

/// @brief WNF state name persistence lifetime. (PDB TPI: `ntkrnlmp.pdb!_WNF_STATE_NAME_LIFETIME`).
enum class WnfStateNameLifetime : std::uint32_t
{
    WnfWellKnownStateName = 0U,
    WnfPermanentStateName = 1U,
    WnfPersistentStateName = 2U,
    WnfTemporaryStateName = 3U,
};

/// @brief WNF state data scoping domain. (PDB TPI: `ntkrnlmp.pdb!_WNF_DATA_SCOPE`).
enum class WnfDataScope : std::uint32_t
{
    WnfDataScopeSystem = 0U,
    WnfDataScopeSession = 1U,
    WnfDataScopeUser = 2U,
    WnfDataScopeProcess = 3U,
    WnfDataScopeMachine = 4U,
    WnfDataScopePhysicalMachine = 5U,
};

/// @brief NtShutdownSystem action. (PDB TPI: `combase.pdb!_SHUTDOWN_ACTION`).
enum class ShutdownAction : std::uint32_t
{
    ShutdownNoReboot = 0U,
    ShutdownReboot = 1U,
    ShutdownPowerOff = 2U,
    ShutdownRebootForRecovery = 3U,
};

/// @brief NtSystemDebugControl command code. (PDB TPI: `combase.pdb!_SYSDBG_COMMAND`).
enum class SysDbgCommand : std::uint32_t
{
    SysDbgQueryModuleInformation = 0U,
    SysDbgQueryTraceInformation = 1U,
    SysDbgSetTracepoint = 2U,
    SysDbgSetSpecialCall = 3U,
    SysDbgClearSpecialCalls = 4U,
    SysDbgQuerySpecialCalls = 5U,
    SysDbgBreakPoint = 6U,
    SysDbgQueryVersion = 7U,
    SysDbgReadVirtual = 8U,
    SysDbgWriteVirtual = 9U,
    SysDbgReadPhysical = 10U,
    SysDbgWritePhysical = 11U,
    SysDbgReadControlSpace = 12U,
    SysDbgWriteControlSpace = 13U,
    SysDbgReadIoSpace = 14U,
    SysDbgWriteIoSpace = 15U,
    SysDbgReadMsr = 16U,
    SysDbgWriteMsr = 17U,
    SysDbgReadBusData = 18U,
    SysDbgWriteBusData = 19U,
    SysDbgCheckLowMemory = 20U,
    SysDbgEnableKernelDebugger = 21U,
    SysDbgDisableKernelDebugger = 22U,
    SysDbgGetAutoKdEnable = 23U,
    SysDbgSetAutoKdEnable = 24U,
    SysDbgGetPrintBufferSize = 25U,
    SysDbgSetPrintBufferSize = 26U,
    SysDbgGetKdUmExceptionEnable = 27U,
    SysDbgSetKdUmExceptionEnable = 28U,
    SysDbgGetTriageDump = 29U,
    SysDbgGetKdBlockEnable = 30U,
    SysDbgSetKdBlockEnable = 31U,
    SysDbgRegisterForUmBreakInfo = 32U,
    SysDbgGetUmBreakPid = 33U,
    SysDbgClearUmBreakPid = 34U,
    SysDbgGetUmAttachPid = 35U,
    SysDbgClearUmAttachPid = 36U,
    SysDbgGetLiveKernelDump = 37U,
    SysDbgKdPullRemoteFile = 38U,
};

/// @brief Kernel profiler hardware/timer source. (PDB TPI: `ntkrnlmp.pdb!_KPROFILE_SOURCE`).
enum class KProfileSource : std::uint32_t
{
    ProfileTime = 0U,
    ProfileAlignmentFixup = 1U,
    ProfileTotalIssues = 2U,
    ProfilePipelineDry = 3U,
    ProfileLoadInstructions = 4U,
    ProfilePipelineFrozen = 5U,
    ProfileBranchInstructions = 6U,
    ProfileTotalNonissues = 7U,
    ProfileDcacheMisses = 8U,
    ProfileIcacheMisses = 9U,
    ProfileCacheMisses = 10U,
    ProfileBranchMispredictions = 11U,
    ProfileStoreInstructions = 12U,
    ProfileFpInstructions = 13U,
    ProfileIntegerInstructions = 14U,
    Profile2Issue = 15U,
    Profile3Issue = 16U,
    Profile4Issue = 17U,
    ProfileSpecialInstructions = 18U,
    ProfileTotalCycles = 19U,
    ProfileIcacheIssues = 20U,
    ProfileDcacheAccesses = 21U,
    ProfileMemoryBarrierCycles = 22U,
    ProfileLoadLinkedIssues = 23U,
    ProfileMaximum = 24U,
};

/// @brief NtRaiseHardError UI response option. (PDB TPI: `combase.pdb!_HARDERROR_RESPONSE_OPTION`).
enum class HardErrorResponseOption : std::uint32_t
{
    OptionAbortRetryIgnore = 0U,
    OptionOk = 1U,
    OptionOkCancel = 2U,
    OptionRetryCancel = 3U,
    OptionYesNo = 4U,
    OptionYesNoCancel = 5U,
    OptionShutdownSystem = 6U,
    OptionOkNoWait = 7U,
    OptionCancelTryContinue = 8U,
};

/// @brief NtRaiseHardError returned response. (PDB TPI: `combase.pdb!_HARDERROR_RESPONSE`).
enum class HardErrorResponse : std::uint32_t
{
    ResponseReturnToCaller = 0U,
    ResponseNotHandled = 1U,
    ResponseAbort = 2U,
    ResponseCancel = 3U,
    ResponseIgnore = 4U,
    ResponseNo = 5U,
    ResponseOk = 6U,
    ResponseRetry = 7U,
    ResponseYes = 8U,
    ResponseTryAgain = 9U,
    ResponseContinue = 10U,
};

/// @brief NtFilterBootOption operation code. (PDB TPI: `combase.pdb!_FILTER_BOOT_OPTION_OPERATION`).
enum class FilterBootOptionOperation : std::uint32_t
{
    FilterBootOptionOperationOpenSystemStore = 0U,
    FilterBootOptionOperationSetElement = 1U,
    FilterBootOptionOperationDeleteElement = 2U,
    FilterBootOptionOperationMax = 3U,
};

/// @brief WaitForMultipleObjects wait mode (WaitAll / WaitAny / WaitNotification). (PDB TPI: `combase.pdb!_WAIT_TYPE`).
enum class WaitType : std::uint32_t
{
    WaitAll = 0U,
    WaitAny = 1U,
    WaitNotification = 2U,
    WaitDequeue = 3U,
    WaitDpc = 4U,
};

/// @brief Kernel timer mode (NotificationTimer / SynchronizationTimer). (PDB TPI: `combase.pdb!_TIMER_TYPE`).
enum class TimerType : std::uint32_t
{
    NotificationTimer = 0U,
    SynchronizationTimer = 1U,
};

/// @brief NtSetTimerEx information class. (PDB TPI: `combase.pdb!_TIMER_SET_INFORMATION_CLASS`).
enum class TimerSetInformationClass : std::uint32_t
{
    TimerSetCoalescableTimer = 0U,
    MaxTimerInfoClass = 1U,
};

/// @brief Process subsystem information type. (PDB TPI: `combase.pdb!_SUBSYSTEM_INFORMATION_TYPE`).
enum class SubsystemInformationType : std::uint32_t
{
    SubsystemInformationTypeWin32 = 0U,
    SubsystemInformationTypeWSL = 1U,
    MaxSubsystemInformationType = 2U,
};

/// @brief NtAllocateReserveObject reserve object type. (PDB TPI: `combase.pdb!_MEMORY_RESERVE_TYPE`).
enum class MemoryReserveType : std::uint32_t
{
    MemoryReserveUserApc = 0U,
    MemoryReserveIoCompletion = 1U,
    MemoryReserveTypeMax = 2U,
};

/// @brief NtPlugPlayControl control class code. (PDB TPI: `combase.pdb!_PLUGPLAY_CONTROL_CLASS`).
enum class PlugPlayControlClass : std::uint32_t
{
    PlugPlayControlEnumerateDevice = 0U,
    PlugPlayControlRegisterNewDevice = 1U,
    PlugPlayControlDeregisterDevice = 2U,
    PlugPlayControlInitializeDevice = 3U,
    PlugPlayControlStartDevice = 4U,
    PlugPlayControlUnlockDevice = 5U,
    PlugPlayControlQueryAndRemoveDevice = 6U,
    PlugPlayControlUserResponse = 7U,
    PlugPlayControlGenerateLegacyDevice = 8U,
    PlugPlayControlGetInterfaceDeviceList = 9U,
    PlugPlayControlProperty = 10U,
    PlugPlayControlDeviceClassAssociation = 11U,
    PlugPlayControlGetRelatedDevice = 12U,
    PlugPlayControlGetInterfaceDeviceAlias = 13U,
    PlugPlayControlDeviceStatus = 14U,
    PlugPlayControlGetDeviceDepth = 15U,
    PlugPlayControlQueryDeviceRelations = 16U,
    PlugPlayControlTargetDeviceRelation = 17U,
    PlugPlayControlQueryConflictList = 18U,
    PlugPlayControlRetrieveDock = 19U,
    PlugPlayControlResetDevice = 20U,
    PlugPlayControlHaltDevice = 21U,
    PlugPlayControlGetBlockedDriverList = 22U,
    PlugPlayControlGetDeviceInterfaceEnabled = 23U,
    MaxPlugPlayControl = 24U,
};

/// @brief NtPowerInformation selector code. (PDB TPI: `combase.pdb!POWER_INFORMATION_LEVEL`).
enum class PowerInformationLevel : std::uint32_t
{
    SystemPowerPolicyAc = 0U,
    SystemPowerPolicyDc = 1U,
    VerifySystemPolicyAc = 2U,
    VerifySystemPolicyDc = 3U,
    SystemPowerCapabilities = 4U,
    SystemBatteryState = 5U,
    SystemPowerStateHandler = 6U,
    ProcessorStateHandler = 7U,
    SystemPowerPolicyCurrent = 8U,
    AdministratorPowerPolicy = 9U,
    SystemReserveHiberFile = 10U,
    ProcessorInformation = 11U,
    SystemPowerInformation = 12U,
    ProcessorStateHandler2 = 13U,
    LastWakeTime = 14U,
    LastSleepTime = 15U,
    SystemExecutionState = 16U,
    SystemPowerStateNotifyHandler = 17U,
    ProcessorPowerPolicyAc = 18U,
    ProcessorPowerPolicyDc = 19U,
    VerifyProcessorPowerPolicyAc = 20U,
    VerifyProcessorPowerPolicyDc = 21U,
    ProcessorPowerPolicyCurrent = 22U,
    SystemPowerStateLogging = 23U,
    SystemPowerLoggingEntry = 24U,
    SetPowerSettingValue = 25U,
    NotifyUserPowerSetting = 26U,
    PowerInformationLevelUnused0 = 27U,
    SystemMonitorHiberBootPowerOff = 28U,
    SystemVideoState = 29U,
    TraceApplicationPowerMessage = 30U,
    TraceApplicationPowerMessageEnd = 31U,
    ProcessorPerfStates = 32U,
    ProcessorIdleStates = 33U,
    ProcessorCap = 34U,
    SystemWakeSource = 35U,
    SystemHiberFileInformation = 36U,
    TraceServicePowerMessage = 37U,
    ProcessorLoad = 38U,
    PowerShutdownNotification = 39U,
    MonitorCapabilities = 40U,
    SessionPowerInit = 41U,
    SessionDisplayState = 42U,
    PowerRequestCreate = 43U,
    PowerRequestAction = 44U,
    GetPowerRequestList = 45U,
    ProcessorInformationEx = 46U,
    NotifyUserModeLegacyPowerEvent = 47U,
    GroupPark = 48U,
    ProcessorIdleDomains = 49U,
    WakeTimerList = 50U,
    SystemHiberFileSize = 51U,
    ProcessorIdleStatesHv = 52U,
    ProcessorPerfStatesHv = 53U,
    ProcessorPerfCapHv = 54U,
    ProcessorSetIdle = 55U,
    LogicalProcessorIdling = 56U,
    UserPresence = 57U,
    PowerSettingNotificationName = 58U,
    GetPowerSettingValue = 59U,
    IdleResiliency = 60U,
    SessionRITState = 61U,
    SessionConnectNotification = 62U,
    SessionPowerCleanup = 63U,
    SessionLockState = 64U,
    SystemHiberbootState = 65U,
    PlatformInformation = 66U,
    PdcInvocation = 67U,
    MonitorInvocation = 68U,
    FirmwareTableInformationRegistered = 69U,
    SetShutdownSelectedTime = 70U,
    SuspendResumeInvocation = 71U,
    PlmPowerRequestCreate = 72U,
    ScreenOff = 73U,
    CsDeviceNotification = 74U,
    PlatformRole = 75U,
    LastResumePerformance = 76U,
    DisplayBurst = 77U,
    ExitLatencySamplingPercentage = 78U,
    RegisterSpmPowerSettings = 79U,
    PlatformIdleStates = 80U,
    ProcessorIdleVeto = 81U,
    PlatformIdleVeto = 82U,
    SystemBatteryStatePrecise = 83U,
    ThermalEvent = 84U,
    PowerRequestActionInternal = 85U,
    BatteryDeviceState = 86U,
    PowerInformationInternal = 87U,
    ThermalStandby = 88U,
    SystemHiberFileType = 89U,
    PhysicalPowerButtonPress = 90U,
    QueryPotentialDripsConstraint = 91U,
    EnergyTrackerCreate = 92U,
    EnergyTrackerQuery = 93U,
    UpdateBlackBoxRecorder = 94U,
    SessionAllowExternalDmaDevices = 95U,
    SendSuspendResumeNotification = 96U,
    BlackBoxRecorderDirectAccessBuffer = 97U,
    SystemPowerSourceState = 98U,
    PowerInformationLevelMaximum = 99U,
};

/// @brief Windows ACPI system power state (S0..S5). (PDB TPI: `ntdll.pdb!_SYSTEM_POWER_STATE`).
enum class SystemPowerState : std::uint32_t
{
    PowerSystemUnspecified = 0U,
    PowerSystemWorking = 1U,
    PowerSystemSleeping1 = 2U,
    PowerSystemSleeping2 = 3U,
    PowerSystemSleeping3 = 4U,
    PowerSystemHibernate = 5U,
    PowerSystemShutdown = 6U,
    PowerSystemMaximum = 7U,
};

/// @brief Windows ACPI device power state (D0..D3). (PDB TPI: `ntdll.pdb!_DEVICE_POWER_STATE`).
enum class DevicePowerState : std::uint32_t
{
    PowerDeviceUnspecified = 0U,
    PowerDeviceD0 = 1U,
    PowerDeviceD1 = 2U,
    PowerDeviceD2 = 3U,
    PowerDeviceD3 = 4U,
    PowerDeviceMaximum = 5U,
};

/// @brief NtInitiatePowerAction / NtSetSystemPowerState action. (PDB TPI: `ntdll.pdb!POWER_ACTION`).
enum class PowerAction : std::uint32_t
{
    PowerActionNone = 0U,
    PowerActionReserved = 1U,
    PowerActionSleep = 2U,
    PowerActionHibernate = 3U,
    PowerActionShutdown = 4U,
    PowerActionShutdownReset = 5U,
    PowerActionShutdownOff = 6U,
    PowerActionWarmEject = 7U,
    PowerActionDisplayOff = 8U,
};

/// @brief RtlDetermineDosPathNameType_U path classification. (PDB TPI: `combase.pdb!_RTL_PATH_TYPE`).
enum class RtlPathType : std::uint32_t
{
    RtlPathTypeUnknown = 0U,
    RtlPathTypeUncAbsolute = 1U,
    RtlPathTypeDriveAbsolute = 2U,
    RtlPathTypeDriveRelative = 3U,
    RtlPathTypeRooted = 4U,
    RtlPathTypeRelative = 5U,
    RtlPathTypeLocalDevice = 6U,
    RtlPathTypeRootLocalDevice = 7U,
};

/// @brief NtCreateUserProcess PS_ATTRIBUTE list entry indices. (PDB TPI: `ntdll.pdb!_PS_ATTRIBUTE_NUM`).
enum class PsAttributeNum : std::uint32_t
{
    PsAttributeParentProcess = 0U,
    PsAttributeDebugObject = 1U,
    PsAttributeToken = 2U,
    PsAttributeClientId = 3U,
    PsAttributeTebAddress = 4U,
    PsAttributeImageName = 5U,
    PsAttributeImageInfo = 6U,
    PsAttributeMemoryReserve = 7U,
    PsAttributePriorityClass = 8U,
    PsAttributeErrorMode = 9U,
    PsAttributeStdHandleInfo = 10U,
    PsAttributeHandleList = 11U,
    PsAttributeGroupAffinity = 12U,
    PsAttributePreferredNode = 13U,
    PsAttributeIdealProcessor = 14U,
    PsAttributeUmsThread = 15U,
    PsAttributeMitigationOptions = 16U,
    PsAttributeProtectionLevel = 17U,
    PsAttributeSecureProcess = 18U,
    PsAttributeJobList = 19U,
    PsAttributeChildProcessPolicy = 20U,
    PsAttributeAllApplicationPackagesPolicy = 21U,
    PsAttributeWin32kFilter = 22U,
    PsAttributeSafeOpenPromptOriginClaim = 23U,
    PsAttributeBnoIsolation = 24U,
    PsAttributeDesktopAppPolicy = 25U,
    PsAttributeChpe = 26U,
    PsAttributeMitigationAuditOptions = 27U,
    PsAttributeMachineType = 28U,
    PsAttributeComponentFilter = 29U,
    PsAttributeEnableOptionalXStateFeatures = 30U,
    PsAttributeSupportedMachines = 31U,
    PsAttributeSveVectorLength = 32U,
    PsAttributeReserved0 = 33U,
    PsAttributeHeapFeatures = 34U,
    PsAttributeContainmentConfiguration = 35U,
    PsAttributeIsolationConfiguration = 36U,
    PsAttributeMax = 37U,
};

/// @brief NtCreateUserProcess creation state machine stage. (PDB TPI: `ntdll.pdb!PS_CREATE_STATE`).
enum class PsCreateState : std::uint32_t
{
    PsCreateInitialState = 0U,
    PsCreateFailOnFileOpen = 1U,
    PsCreateFailOnSectionCreate = 2U,
    PsCreateFailExeFormat = 3U,
    PsCreateFailMachineMismatch = 4U,
    PsCreateFailExeName = 5U,
    PsCreateSuccess = 6U,
    PsCreateMaximumStates = 7U,
};

/// @brief Kernel process/thread wake reason classification. (PDB TPI: `ntdll.pdb!_PS_WAKE_REASON`).
enum class PsWakeReason : std::uint32_t
{
    PsWakeReasonUser = 0U,
    PsWakeReasonExecutionRequired = 1U,
    PsWakeReasonKernel = 2U,
    PsWakeReasonInstrumentation = 3U,
    PsWakeReasonPreserveProcess = 4U,
    PsWakeReasonActivityReference = 5U,
    PsWakeReasonWorkOnBehalf = 6U,
    PsMaxWakeReasons = 7U,
};

/// @brief System boot firmware type (BIOS / UEFI). (PDB TPI: `combase.pdb!_FIRMWARE_TYPE`).
enum class FirmwareType : std::uint32_t
{
    FirmwareTypeUnknown = 0U,
    FirmwareTypeBios = 1U,
    FirmwareTypeUefi = 2U,
    FirmwareTypeMax = 3U,
};

/// @brief KUSER_SHARED_DATA alternative architecture type. (PDB TPI: `ntdll.pdb!_ALTERNATIVE_ARCHITECTURE_TYPE`).
enum class AlternativeArchitectureType : std::uint32_t
{
    StandardDesign = 0U,
    NEC98x86 = 1U,
    EndAlternatives = 2U,
};

/// @brief Windows product suite bit positions. (PDB TPI: `combase.pdb!_SUITE_TYPE`).
enum class SuiteType : std::uint32_t
{
    SmallBusiness = 0U,
    Enterprise = 1U,
    BackOffice = 2U,
    CommunicationServer = 3U,
    TerminalServer = 4U,
    SmallBusinessRestricted = 5U,
    EmbeddedNT = 6U,
    DataCenter = 7U,
    SingleUserTS = 8U,
    Personal = 9U,
    Blade = 10U,
    EmbeddedRestricted = 11U,
    SecurityAppliance = 12U,
    StorageServer = 13U,
    ComputeServer = 14U,
    WHServer = 15U,
    PhoneNT = 16U,
    MultiUserTS = 17U,
    MaxSuiteType = 18U,
};

/// @brief UAC token elevation state. (PDB TPI: `combase.pdb!_TOKEN_ELEVATION_TYPE`).
enum class TokenElevationType : std::uint32_t
{
    TokenElevationTypeDefault = 1U,
    TokenElevationTypeFull = 2U,
    TokenElevationTypeLimited = 3U,
};

/// @brief Windows Mandatory Integrity Control level. (PDB TPI: `combase.pdb!_MANDATORY_LEVEL`).
enum class MandatoryLevel : std::uint32_t
{
    MandatoryLevelUntrusted = 0U,
    MandatoryLevelLow = 1U,
    MandatoryLevelMedium = 2U,
    MandatoryLevelHigh = 3U,
    MandatoryLevelSystem = 4U,
    MandatoryLevelSecureProcess = 5U,
    MandatoryLevelCount = 6U,
};

/// @brief NtAccessCheckByType*AuditAlarm audit event type. (PDB TPI: `combase.pdb!_AUDIT_EVENT_TYPE`).
enum class AuditEventType : std::uint32_t
{
    AuditEventObjectAccess = 0U,
    AuditEventDirectoryServiceAccess = 1U,
};

/// @brief Standard Windows well-known SID identifiers. (PDB TPI: `combase.pdb!WELL_KNOWN_SID_TYPE`).
enum class WellKnownSidType : std::uint32_t
{
    WinNullSid = 0U,
    WinWorldSid = 1U,
    WinLocalSid = 2U,
    WinCreatorOwnerSid = 3U,
    WinCreatorGroupSid = 4U,
    WinCreatorOwnerServerSid = 5U,
    WinCreatorGroupServerSid = 6U,
    WinNtAuthoritySid = 7U,
    WinDialupSid = 8U,
    WinNetworkSid = 9U,
    WinBatchSid = 10U,
    WinInteractiveSid = 11U,
    WinServiceSid = 12U,
    WinAnonymousSid = 13U,
    WinProxySid = 14U,
    WinEnterpriseControllersSid = 15U,
    WinSelfSid = 16U,
    WinAuthenticatedUserSid = 17U,
    WinRestrictedCodeSid = 18U,
    WinTerminalServerSid = 19U,
    WinRemoteLogonIdSid = 20U,
    WinLogonIdsSid = 21U,
    WinLocalSystemSid = 22U,
    WinLocalServiceSid = 23U,
    WinNetworkServiceSid = 24U,
    WinBuiltinDomainSid = 25U,
    WinBuiltinAdministratorsSid = 26U,
    WinBuiltinUsersSid = 27U,
    WinBuiltinGuestsSid = 28U,
    WinBuiltinPowerUsersSid = 29U,
    WinBuiltinAccountOperatorsSid = 30U,
    WinBuiltinSystemOperatorsSid = 31U,
    WinBuiltinPrintOperatorsSid = 32U,
    WinBuiltinBackupOperatorsSid = 33U,
    WinBuiltinReplicatorSid = 34U,
    WinBuiltinPreWindows2000CompatibleAccessSid = 35U,
    WinBuiltinRemoteDesktopUsersSid = 36U,
    WinBuiltinNetworkConfigurationOperatorsSid = 37U,
    WinAccountAdministratorSid = 38U,
    WinAccountGuestSid = 39U,
    WinAccountKrbtgtSid = 40U,
    WinAccountDomainAdminsSid = 41U,
    WinAccountDomainUsersSid = 42U,
    WinAccountDomainGuestsSid = 43U,
    WinAccountComputersSid = 44U,
    WinAccountControllersSid = 45U,
    WinAccountCertAdminsSid = 46U,
    WinAccountSchemaAdminsSid = 47U,
    WinAccountEnterpriseAdminsSid = 48U,
    WinAccountPolicyAdminsSid = 49U,
    WinAccountRasAndIasServersSid = 50U,
    WinNTLMAuthenticationSid = 51U,
    WinDigestAuthenticationSid = 52U,
    WinSChannelAuthenticationSid = 53U,
    WinThisOrganizationSid = 54U,
    WinOtherOrganizationSid = 55U,
    WinBuiltinIncomingForestTrustBuildersSid = 56U,
    WinBuiltinPerfMonitoringUsersSid = 57U,
    WinBuiltinPerfLoggingUsersSid = 58U,
    WinBuiltinAuthorizationAccessSid = 59U,
    WinBuiltinTerminalServerLicenseServersSid = 60U,
    WinBuiltinDCOMUsersSid = 61U,
    WinBuiltinIUsersSid = 62U,
    WinIUserSid = 63U,
    WinBuiltinCryptoOperatorsSid = 64U,
    WinUntrustedLabelSid = 65U,
    WinLowLabelSid = 66U,
    WinMediumLabelSid = 67U,
    WinHighLabelSid = 68U,
    WinSystemLabelSid = 69U,
    WinWriteRestrictedCodeSid = 70U,
    WinCreatorOwnerRightsSid = 71U,
    WinCacheablePrincipalsGroupSid = 72U,
    WinNonCacheablePrincipalsGroupSid = 73U,
    WinEnterpriseReadonlyControllersSid = 74U,
    WinAccountReadonlyControllersSid = 75U,
    WinBuiltinEventLogReadersGroup = 76U,
    WinNewEnterpriseReadonlyControllersSid = 77U,
    WinBuiltinCertSvcDComAccessGroup = 78U,
    WinMediumPlusLabelSid = 79U,
    WinLocalLogonSid = 80U,
    WinConsoleLogonSid = 81U,
    WinThisOrganizationCertificateSid = 82U,
    WinApplicationPackageAuthoritySid = 83U,
    WinBuiltinAnyPackageSid = 84U,
    WinCapabilityInternetClientSid = 85U,
    WinCapabilityInternetClientServerSid = 86U,
    WinCapabilityPrivateNetworkClientServerSid = 87U,
    WinCapabilityPicturesLibrarySid = 88U,
    WinCapabilityVideosLibrarySid = 89U,
    WinCapabilityMusicLibrarySid = 90U,
    WinCapabilityDocumentsLibrarySid = 91U,
    WinCapabilitySharedUserCertificatesSid = 92U,
    WinCapabilityEnterpriseAuthenticationSid = 93U,
    WinCapabilityRemovableStorageSid = 94U,
    WinBuiltinRDSRemoteAccessServersSid = 95U,
    WinBuiltinRDSEndpointServersSid = 96U,
    WinBuiltinRDSManagementServersSid = 97U,
    WinUserModeDriversSid = 98U,
    WinBuiltinHyperVAdminsSid = 99U,
    WinAccountCloneableControllersSid = 100U,
    WinBuiltinAccessControlAssistanceOperatorsSid = 101U,
    WinBuiltinRemoteManagementUsersSid = 102U,
    WinAuthenticationAuthorityAssertedSid = 103U,
    WinAuthenticationServiceAssertedSid = 104U,
    WinLocalAccountSid = 105U,
    WinLocalAccountAndAdministratorSid = 106U,
    WinAccountProtectedUsersSid = 107U,
    WinCapabilityAppointmentsSid = 108U,
    WinCapabilityContactsSid = 109U,
    WinAccountDefaultSystemManagedSid = 110U,
    WinBuiltinDefaultSystemManagedGroupSid = 111U,
    WinBuiltinStorageReplicaAdminsSid = 112U,
    WinAccountKeyAdminsSid = 113U,
    WinAccountEnterpriseKeyAdminsSid = 114U,
    WinAuthenticationKeyTrustSid = 115U,
    WinAuthenticationKeyPropertyMFASid = 116U,
    WinAuthenticationKeyPropertyAttestationSid = 117U,
    WinAuthenticationFreshKeyAuthSid = 118U,
    WinBuiltinDeviceOwnersSid = 119U,
    WinBuiltinUserModeHardwareOperatorsSid = 120U,
    WinBuiltinOpenSSHUsersSid = 121U,
    WinBuiltinAgentUsersSid = 122U,
};

/// @brief Security identifier account classification. (PDB TPI: `combase.pdb!_SID_NAME_USE`).
enum class SidNameUse : std::uint32_t
{
    SidTypeUser = 1U,
    SidTypeGroup = 2U,
    SidTypeDomain = 3U,
    SidTypeAlias = 4U,
    SidTypeWellKnownGroup = 5U,
    SidTypeDeletedAccount = 6U,
    SidTypeInvalid = 7U,
    SidTypeUnknown = 8U,
    SidTypeComputer = 9U,
    SidTypeLabel = 10U,
    SidTypeLogonSession = 11U,
};

/// @brief ACL revision/size query class. (PDB TPI: `combase.pdb!_ACL_INFORMATION_CLASS`).
enum class AclInformationClass : std::uint32_t
{
    AclRevisionInformation = 1U,
    AclSizeInformation = 2U,
};

/// @brief RtlQueryHeapInformation / RtlSetHeapInformation class. (PDB TPI: `combase.pdb!_HEAP_INFORMATION_CLASS`).
enum class HeapInformationClass : std::int32_t
{
    HeapCompatibilityInformation = 0,
    HeapEnableTerminationOnCorruption = 1,
    HeapExtendedInformation = 2,
    HeapOptimizeResources = 3,
    HeapTaggingInformation = 4,
    HeapStackDatabase = 5,
    HeapMemoryLimit = 6,
    HeapTag = 7,
    HeapMemoryUsageInformation = 8,
    HeapDetailedFailureInformation = -2147483647,
    HeapSetDebuggingInformation = -2147483646,
};

/// @brief NtEnumerateTransactionObject KTM object type. (PDB TPI: `combase.pdb!_KTMOBJECT_TYPE`).
enum class KtmObjectType : std::uint32_t
{
    KtmobjectTransaction = 0U,
    KtmobjectTransactionManager = 1U,
    KtmobjectResourceManager = 2U,
    KtmobjectEnlistment = 3U,
    KtmobjectInvalid = 4U,
};

/// @brief Windows I/O Ring submission queue opcode. (PDB TPI: `ntkrnlmp.pdb!IORING_OP_CODE`).
enum class IoRingOpCode : std::uint32_t
{
    IoringOpNop = 0U,
    IoringOpRead = 1U,
    IoringOpRegisterFiles = 2U,
    IoringOpRegisterBuffers = 3U,
    IoringOpCancel = 4U,
    IoringOpWrite = 5U,
    IoringOpFlush = 6U,
    IoringOpReadScatter = 7U,
    IoringOpWriteGather = 8U,
};

/// @brief Configuration Manager registry notification class. (PDB TPI: `ntdll.pdb!_REG_NOTIFY_CLASS`).
enum class RegNotifyClass : std::uint32_t
{
    RegNtDeleteKey = 0U,
    RegNtPreDeleteKey = 0U,
    RegNtSetValueKey = 1U,
    RegNtPreSetValueKey = 1U,
    RegNtDeleteValueKey = 2U,
    RegNtPreDeleteValueKey = 2U,
    RegNtSetInformationKey = 3U,
    RegNtPreSetInformationKey = 3U,
    RegNtRenameKey = 4U,
    RegNtPreRenameKey = 4U,
    RegNtEnumerateKey = 5U,
    RegNtPreEnumerateKey = 5U,
    RegNtEnumerateValueKey = 6U,
    RegNtPreEnumerateValueKey = 6U,
    RegNtQueryKey = 7U,
    RegNtPreQueryKey = 7U,
    RegNtQueryValueKey = 8U,
    RegNtPreQueryValueKey = 8U,
    RegNtQueryMultipleValueKey = 9U,
    RegNtPreQueryMultipleValueKey = 9U,
    RegNtPreCreateKey = 10U,
    RegNtPostCreateKey = 11U,
    RegNtPreOpenKey = 12U,
    RegNtPostOpenKey = 13U,
    RegNtKeyHandleClose = 14U,
    RegNtPreKeyHandleClose = 14U,
    RegNtPostDeleteKey = 15U,
    RegNtPostSetValueKey = 16U,
    RegNtPostDeleteValueKey = 17U,
    RegNtPostSetInformationKey = 18U,
    RegNtPostRenameKey = 19U,
    RegNtPostEnumerateKey = 20U,
    RegNtPostEnumerateValueKey = 21U,
    RegNtPostQueryKey = 22U,
    RegNtPostQueryValueKey = 23U,
    RegNtPostQueryMultipleValueKey = 24U,
    RegNtPostKeyHandleClose = 25U,
    RegNtPreCreateKeyEx = 26U,
    RegNtPostCreateKeyEx = 27U,
    RegNtPreOpenKeyEx = 28U,
    RegNtPostOpenKeyEx = 29U,
    RegNtPreFlushKey = 30U,
    RegNtPostFlushKey = 31U,
    RegNtPreLoadKey = 32U,
    RegNtPostLoadKey = 33U,
    RegNtPreUnLoadKey = 34U,
    RegNtPostUnLoadKey = 35U,
    RegNtPreQueryKeySecurity = 36U,
    RegNtPostQueryKeySecurity = 37U,
    RegNtPreSetKeySecurity = 38U,
    RegNtPostSetKeySecurity = 39U,
    RegNtCallbackObjectContextCleanup = 40U,
    RegNtPreRestoreKey = 41U,
    RegNtPostRestoreKey = 42U,
    RegNtPreSaveKey = 43U,
    RegNtPostSaveKey = 44U,
    RegNtPreReplaceKey = 45U,
    RegNtPostReplaceKey = 46U,
    RegNtPreQueryKeyName = 47U,
    RegNtPostQueryKeyName = 48U,
    RegNtPreSaveMergedKey = 49U,
    RegNtPostSaveMergedKey = 50U,
    MaxRegNtNotifyClass = 51U,
};

/// @brief ETW provider/session notification type. (PDB TPI: `ntkrnlmp.pdb!_ETW_NOTIFICATION_TYPE`).
enum class EtwNotificationType : std::uint32_t
{
    EtwNotificationTypeNoReply = 1U,
    EtwNotificationTypeLegacyEnable = 2U,
    EtwNotificationTypeEnable = 3U,
    EtwNotificationTypePrivateLogger = 4U,
    EtwNotificationTypePerflib = 5U,
    EtwNotificationTypeAudio = 6U,
    EtwNotificationTypeSession = 7U,
    EtwNotificationTypeReserved = 8U,
    EtwNotificationTypeCredentialUI = 9U,
    EtwNotificationTypeInProcSession = 10U,
    EtwNotificationTypeFilteredPrivateLogger = 11U,
    EtwNotificationTypeMax = 12U,
};

/// @brief Process exploit mitigation policy selector. (PDB TPI: `concrt140.amd64.pdb!_PROCESS_MITIGATION_POLICY`).
enum class ProcessMitigationPolicy : std::uint32_t
{
    ProcessDEPPolicy = 0U,
    ProcessASLRPolicy = 1U,
    ProcessDynamicCodePolicy = 2U,
    ProcessStrictHandleCheckPolicy = 3U,
    ProcessSystemCallDisablePolicy = 4U,
    ProcessMitigationOptionsMask = 5U,
    ProcessExtensionPointDisablePolicy = 6U,
    ProcessControlFlowGuardPolicy = 7U,
    ProcessSignaturePolicy = 8U,
    ProcessFontDisablePolicy = 9U,
    ProcessImageLoadPolicy = 10U,
    ProcessSystemCallFilterPolicy = 11U,
    ProcessPayloadRestrictionPolicy = 12U,
    ProcessChildProcessPolicy = 13U,
    ProcessSideChannelIsolationPolicy = 14U,
    ProcessUserShadowStackPolicy = 15U,
    ProcessRedirectionTrustPolicy = 16U,
    ProcessUserPointerAuthPolicy = 17U,
    ProcessSEHOPPolicy = 18U,
    ProcessActivationContextTrustPolicy = 19U,
    MaxProcessMitigationPolicy = 20U,
};

/// @brief I/O manager user session lifecycle state. (PDB TPI: `combase.pdb!_IO_SESSION_STATE`).
enum class IoSessionState : std::uint32_t
{
    IoSessionStateCreated = 1U,
    IoSessionStateInitialized = 2U,
    IoSessionStateConnected = 3U,
    IoSessionStateDisconnected = 4U,
    IoSessionStateDisconnectedLoggedOn = 5U,
    IoSessionStateLoggedOn = 6U,
    IoSessionStateLoggedOff = 7U,
    IoSessionStateTerminated = 8U,
    IoSessionStateMax = 9U,
};

/// @brief Security descriptor operation selector. (PDB TPI: `ntdll.pdb!_SECURITY_OPERATION_CODE`).
enum class SecurityOperationCode : std::uint32_t
{
    SetSecurityDescriptor = 0U,
    QuerySecurityDescriptor = 1U,
    DeleteSecurityDescriptor = 2U,
    AssignSecurityDescriptor = 3U,
};

/// @brief Code integrity image signature classification. (PDB TPI: `combase.pdb!_SE_IMAGE_SIGNATURE_TYPE`).
enum class SeImageSignatureType : std::uint32_t
{
    SeImageSignatureNone = 0U,
    SeImageSignatureEmbedded = 1U,
    SeImageSignatureCache = 2U,
    SeImageSignatureCatalogCached = 3U,
    SeImageSignatureCatalogNotCached = 4U,
    SeImageSignatureCatalogHint = 5U,
    SeImageSignaturePackageCatalog = 6U,
    SeImageSignaturePplMitigated = 7U,
};

/// @brief Kernel thread wait reason enumeration. (PDB TPI: `ntkrnlmp.pdb!_KWAIT_REASON`).
enum class KWaitReason : std::uint32_t
{
    Executive = 0U,
    FreePage = 1U,
    PageIn = 2U,
    PoolAllocation = 3U,
    DelayExecution = 4U,
    Suspended = 5U,
    UserRequest = 6U,
    WrExecutive = 7U,
    WrFreePage = 8U,
    WrPageIn = 9U,
    WrPoolAllocation = 10U,
    WrDelayExecution = 11U,
    WrSuspended = 12U,
    WrUserRequest = 13U,
    WrSpare0 = 14U,
    WrQueue = 15U,
    WrLpcReceive = 16U,
    WrLpcReply = 17U,
    WrVirtualMemory = 18U,
    WrPageOut = 19U,
    WrRendezvous = 20U,
    WrKeyedEvent = 21U,
    WrTerminated = 22U,
    WrProcessInSwap = 23U,
    WrCpuRateControl = 24U,
    WrCalloutStack = 25U,
    WrKernel = 26U,
    WrResource = 27U,
    WrPushLock = 28U,
    WrMutex = 29U,
    WrQuantumEnd = 30U,
    WrDispatchInt = 31U,
    WrPreempted = 32U,
    WrYieldExecution = 33U,
    WrFastMutex = 34U,
    WrGuardedMutex = 35U,
    WrRundown = 36U,
    WrAlertByThreadId = 37U,
    WrDeferredPreempt = 38U,
    WrPhysicalFault = 39U,
    WrIoRing = 40U,
    WrMdlCache = 41U,
    WrRcu = 42U,
    MaximumWaitReason = 43U,
};

/// @brief Kernel scheduler thread execution state. (PDB TPI: `ntkrnlmp.pdb!_KTHREAD_STATE`).
enum class KThreadState : std::uint32_t
{
    Initialized = 0U,
    Ready = 1U,
    Running = 2U,
    Standby = 3U,
    Terminated = 4U,
    Waiting = 5U,
    Transition = 6U,
    DeferredReady = 7U,
    GateWaitObsolete = 8U,
    WaitingForProcessInSwap = 9U,
};

/// @brief Interrupt trigger mode (LevelSensitive / Latched). (PDB TPI: `ntkrnlmp.pdb!_KINTERRUPT_MODE`).
enum class KInterruptMode : std::uint32_t
{
    LevelSensitive = 0U,
    Latched = 1U,
};

/// @brief ETW EventSetInformation class selector. (PDB TPI: `ntkrnlmp.pdb!_EVENT_INFO_CLASS`).
enum class EventInfoClass : std::uint32_t
{
    EventProviderBinaryTrackInfo = 0U,
    EventProviderSetReserved1 = 1U,
    EventProviderSetTraits = 2U,
    EventProviderUseDescriptorType = 3U,
    EventProviderSetReserved2 = 4U,
    MaxEventInfo = 5U,
};

/// @brief Hardware resource sharing disposition. (PDB TPI: `ntkrnlmp.pdb!_CM_SHARE_DISPOSITION`).
enum class CmShareDisposition : std::uint32_t
{
    CmResourceShareUndetermined = 0U,
    CmResourceShareDeviceExclusive = 1U,
    CmResourceShareDriverExclusive = 2U,
    CmResourceShareShared = 3U,
};

/// @brief Storage tier physical media classification. (PDB TPI: `combase.pdb!_FILE_STORAGE_TIER_MEDIA_TYPE`).
enum class FileStorageTierMediaType : std::uint32_t
{
    FileStorageTierMediaTypeUnspecified = 0U,
    FileStorageTierMediaTypeDisk = 1U,
    FileStorageTierMediaTypeSsd = 2U,
    FileStorageTierMediaTypeScm = 4U,
    FileStorageTierMediaTypeMax = 5U,
};

/// @brief Storage device interconnect bus type. (PDB TPI: `Windows.Graphics.pdb!_STORAGE_BUS_TYPE`).
enum class StorageBusType : std::uint32_t
{
    BusTypeUnknown = 0U,
    BusTypeScsi = 1U,
    BusTypeAtapi = 2U,
    BusTypeAta = 3U,
    BusType1394 = 4U,
    BusTypeSsa = 5U,
    BusTypeFibre = 6U,
    BusTypeUsb = 7U,
    BusTypeRAID = 8U,
    BusTypeiScsi = 9U,
    BusTypeSas = 10U,
    BusTypeSata = 11U,
    BusTypeSd = 12U,
    BusTypeMmc = 13U,
    BusTypeVirtual = 14U,
    BusTypeFileBackedVirtual = 15U,
    BusTypeSpaces = 16U,
    BusTypeNvme = 17U,
    BusTypeSCM = 18U,
    BusTypeUfs = 19U,
    BusTypeNvmeof = 20U,
    BusTypeMax = 21U,
    BusTypeMaxReserved = 127U,
};

/// @brief HAL/PnP hardware bus interface type. (PDB TPI: `ntdll.pdb!_INTERFACE_TYPE`).
enum class InterfaceType : std::int32_t
{
    InterfaceTypeUndefined = -1,
    Internal = 0,
    Isa = 1,
    Eisa = 2,
    MicroChannel = 3,
    TurboChannel = 4,
    PCIBus = 5,
    VMEBus = 6,
    NuBus = 7,
    PCMCIABus = 8,
    CBus = 9,
    MPIBus = 10,
    MPSABus = 11,
    ProcessorInternal = 12,
    InternalPowerBus = 13,
    PNPISABus = 14,
    PNPBus = 15,
    Vmcs = 16,
    ACPIBus = 17,
    MaximumInterfaceType = 18,
};

/// @brief Process standard handle duplication state. (PDB TPI: `ntdll.pdb!_PS_STD_HANDLE_STATE`).
enum class PsStdHandleState : std::uint32_t
{
    PsNeverDuplicate = 0U,
    PsRequestDuplicate = 1U,
    PsAlwaysDuplicate = 2U,
    PsMaxStdHandleStates = 3U,
};

/// @brief RTL generic/AVL table comparator result. (PDB TPI: `ntdll.pdb!_RTL_GENERIC_COMPARE_RESULTS`).
enum class RtlGenericCompareResults : std::uint32_t
{
    GenericLessThan = 0U,
    GenericGreaterThan = 1U,
    GenericEqual = 2U,
};

/// @brief Hardware PMU counter type. (PDB TPI: `ntdll.pdb!_HARDWARE_COUNTER_TYPE`).
enum class HardwareCounterType : std::uint32_t
{
    PMCCounter = 0U,
    MaxHardwareCounterType = 1U,
};

/// @brief CPU topology logical processor relationship. (PDB TPI: `concrt140.amd64.pdb!_LOGICAL_PROCESSOR_RELATIONSHIP`).
enum class LogicalProcessorRelationship : std::uint32_t
{
    RelationProcessorCore = 0U,
    RelationNumaNode = 1U,
    RelationCache = 2U,
    RelationProcessorPackage = 3U,
    RelationGroup = 4U,
    RelationProcessorDie = 5U,
    RelationNumaNodeEx = 6U,
    RelationProcessorModule = 7U,
    RelationProcessorSharedComputeUnit = 8U,
    RelationAll = 65535U,
};

/// @brief Processor cache hierarchy classification. (PDB TPI: `ntdll.pdb!_PROCESSOR_CACHE_TYPE`).
enum class ProcessorCacheType : std::uint32_t
{
    CacheUnified = 0U,
    CacheInstruction = 1U,
    CacheData = 2U,
    CacheTrace = 3U,
    CacheUnknown = 4U,
};

/// @brief Job object CPU/network rate-control tolerance. (PDB TPI: `combase.pdb!_JOBOBJECT_RATE_CONTROL_TOLERANCE`).
enum class JobObjectRateControlTolerance : std::uint32_t
{
    ToleranceLow = 1U,
    ToleranceMedium = 2U,
    ToleranceHigh = 3U,
};

/// @brief Job object rate-control measurement interval. (PDB TPI: `combase.pdb!_JOBOBJECT_RATE_CONTROL_TOLERANCE_INTERVAL`).
enum class JobObjectRateControlToleranceInterval : std::uint32_t
{
    ToleranceIntervalShort = 1U,
    ToleranceIntervalMedium = 2U,
    ToleranceIntervalLong = 3U,
};

/// @brief Windows Hardware Error Architecture severity level. (PDB TPI: `ntdll.pdb!_WHEA_ERROR_SEVERITY`).
enum class WheaErrorSeverity : std::uint32_t
{
    WheaErrSevRecoverable = 0U,
    WheaErrSevFatal = 1U,
    WheaErrSevCorrected = 2U,
    WheaErrSevInformational = 3U,
};

/// @brief Windows Hardware Error Architecture source type. (PDB TPI: `ntdll.pdb!_WHEA_ERROR_SOURCE_TYPE`).
enum class WheaErrorSourceType : std::uint32_t
{
    WheaErrSrcTypeMCE = 0U,
    WheaErrSrcTypeCMC = 1U,
    WheaErrSrcTypeCPE = 2U,
    WheaErrSrcTypeNMI = 3U,
    WheaErrSrcTypePCIe = 4U,
    WheaErrSrcTypeGeneric = 5U,
    WheaErrSrcTypeINIT = 6U,
    WheaErrSrcTypeBOOT = 7U,
    WheaErrSrcTypeSCIGeneric = 8U,
    WheaErrSrcTypeIPFMCA = 9U,
    WheaErrSrcTypeIPFCMC = 10U,
    WheaErrSrcTypeIPFCPE = 11U,
    WheaErrSrcTypeGenericV2 = 12U,
    WheaErrSrcTypeSCIGenericV2 = 13U,
    WheaErrSrcTypeBMC = 14U,
    WheaErrSrcTypePMEM = 15U,
    WheaErrSrcTypeDeviceDriver = 16U,
    WheaErrSrcTypeSea = 17U,
    WheaErrSrcTypeSei = 18U,
    WheaErrSrcTypeMax = 19U,
};

/// @brief Generic I/O & memory priority hint. (PDB TPI: `combase.pdb!_PRIORITY_HINT`).
enum class PriorityHint : std::uint32_t
{
    IoPriorityHintVeryLow = 0U,
    IoPriorityHintLow = 1U,
    IoPriorityHintNormal = 2U,
    MaximumIoPriorityHintType = 3U,
};

/// @brief File system filter section sync type. (PDB TPI: `ntdll.pdb!_FS_FILTER_SECTION_SYNC_TYPE`).
enum class FsFilterSectionSyncType : std::uint32_t
{
    SyncTypeOther = 0U,
    SyncTypeCreateSection = 1U,
};

/// @brief PnP notification event category. (PDB TPI: `ntkrnlmp.pdb!_PLUGPLAY_EVENT_CATEGORY`).
enum class PlugPlayEventCategory : std::uint32_t
{
    HardwareProfileChangeEvent = 0U,
    TargetDeviceChangeEvent = 1U,
    DeviceClassChangeEvent = 2U,
    CustomDeviceEvent = 3U,
    DeviceInstallEvent = 4U,
    DeviceArrivalEvent = 5U,
    VetoEvent = 6U,
    BlockedDriverEvent = 7U,
    InvalidIDEvent = 8U,
    DevicePropertyChangeEvent = 9U,
    DeviceInstanceRemovalEvent = 10U,
    DeviceInstanceStartedEvent = 11U,
    MaxPlugEventCategory = 12U,
};

/// @brief PnP device removal/query veto reason. (PDB TPI: `ntkrnlmp.pdb!_PNP_VETO_TYPE`).
enum class PnpVetoType : std::uint32_t
{
    PnpVetoTypeUnknown = 0U,
    PnpVetoLegacyDevice = 1U,
    PnpVetoPendingClose = 2U,
    PnpVetoWindowsApp = 3U,
    PnpVetoWindowsService = 4U,
    PnpVetoOutstandingOpen = 5U,
    PnpVetoDevice = 6U,
    PnpVetoDriver = 7U,
    PnpVetoIllegalDeviceRequest = 8U,
    PnpVetoInsufficientPower = 9U,
    PnpVetoNonDisableable = 10U,
    PnpVetoLegacyDriver = 11U,
    PnpVetoInsufficientRights = 12U,
    PnpVetoAlreadyRemoved = 13U,
};

/// @brief Deepest device wake-capable power state. (PDB TPI: `ntdll.pdb!_DEVICE_WAKE_DEPTH`).
enum class DeviceWakeDepth : std::uint32_t
{
    DeviceWakeDepthNotWakeable = 0U,
    DeviceWakeDepthD0 = 1U,
    DeviceWakeDepthD1 = 2U,
    DeviceWakeDepthD2 = 3U,
    DeviceWakeDepthD3hot = 4U,
    DeviceWakeDepthD3cold = 5U,
    DeviceWakeDepthMaximum = 6U,
};

/// @brief HAL/PCI bus configuration space type. (PDB TPI: `ntkrnlmp.pdb!_BUS_DATA_TYPE`).
enum class BusDataType : std::int32_t
{
    ConfigurationSpaceUndefined = -1,
    Cmos = 0,
    EisaConfiguration = 1,
    Pos = 2,
    CbusConfiguration = 3,
    PCIConfiguration = 4,
    VMEConfiguration = 5,
    NuBusConfiguration = 6,
    PCMCIAConfiguration = 7,
    MPIConfiguration = 8,
    MPSAConfiguration = 9,
    PNPISAConfiguration = 10,
    SgiInternalConfiguration = 11,
    MaximumBusDataType = 12,
};

/// @brief DMA controller transfer width. (PDB TPI: `ntkrnlmp.pdb!_DMA_WIDTH`).
enum class DmaWidth : std::uint32_t
{
    Width8Bits = 0U,
    Width16Bits = 1U,
    Width32Bits = 2U,
    Width64Bits = 3U,
    WidthNoWrap = 4U,
    MaximumDmaWidth = 5U,
};

/// @brief DMA controller transfer speed. (PDB TPI: `ntkrnlmp.pdb!_DMA_SPEED`).
enum class DmaSpeed : std::uint32_t
{
    Compatible = 0U,
    TypeA = 1U,
    TypeB = 2U,
    TypeC = 3U,
    TypeF = 4U,
    MaximumDmaSpeed = 5U,
};

/// @brief Interrupt request priority level. (PDB TPI: `ntdll.pdb!_IRQ_PRIORITY`).
enum class IrqPriority : std::uint32_t
{
    IrqPriorityUndefined = 0U,
    IrqPriorityLow = 1U,
    IrqPriorityNormal = 2U,
    IrqPriorityHigh = 3U,
};

/// @brief ReFS SMR volume garbage collection action. (PDB TPI: `combase.pdb!_REFS_SMR_VOLUME_GC_ACTION`).
enum class RefsSmrVolumeGcAction : std::uint32_t
{
    SmrGcActionStart = 1U,
    SmrGcActionStartFullSpeed = 2U,
    SmrGcActionPause = 3U,
    SmrGcActionStop = 4U,
};

/// @brief Virtual storage behavior control code. (PDB TPI: `combase.pdb!_VIRTUAL_STORAGE_BEHAVIOR_CODE`).
enum class VirtualStorageBehaviorCode : std::uint32_t
{
    VirtualStorageBehaviorUndefined = 0U,
    VirtualStorageBehaviorCacheWriteThrough = 1U,
    VirtualStorageBehaviorCacheWriteBack = 2U,
    VirtualStorageBehaviorStopIoProcessing = 3U,
    VirtualStorageBehaviorRestartIoProcessing = 4U,
};

/// @brief I/O transfer direction classification. (PDB TPI: `ntkrnlmp.pdb!_TRANSFER_TYPE`).
enum class TransferType : std::uint32_t
{
    ReadTransfer = 0U,
    WriteTransfer = 1U,
    OtherTransfer = 2U,
};

/// @brief Processor hypervisor presence/mode state. (PDB TPI: `ntdll.pdb!_PROC_HYPERVISOR_STATE`).
enum class ProcHypervisorState : std::uint32_t
{
    ProcHypervisorNone = 0U,
    ProcHypervisorPresent = 1U,
    ProcHypervisorPower = 2U,
    ProcHypervisorHvCounters = 3U,
};

/// @brief Object manager handle open reason. (PDB TPI: `ntdll.pdb!_OB_OPEN_REASON`).
enum class ObOpenReason : std::uint32_t
{
    ObCreateHandle = 0U,
    ObOpenHandle = 1U,
    ObDuplicateHandle = 2U,
    ObInheritHandle = 3U,
    ObMaxOpenReason = 4U,
};

/// @brief I/O adapter channel allocation action. (PDB TPI: `ntdll.pdb!_IO_ALLOCATION_ACTION`).
enum class IoAllocationAction : std::uint32_t
{
    KeepObject = 1U,
    DeallocateObject = 2U,
    DeallocateObjectKeepRegisters = 3U,
};

/// @brief NtSetInformationDebugObject information class (verified from ntoskrnl!NtSetInformationDebugObject: only class 1 is accepted, taking a 4-byte flags mask).
enum class DebugObjectInformationClass : std::uint32_t
{
    DebugObjectUnusedInformation = 0U,
    DebugObjectFlags = 1U,
    MaxDebugObjectInfoClass = 2U,
};

/// @brief NtQueryInformationToken / NtSetInformationToken information class (WinSDK + Build 26340).
enum class TokenInformationClass : std::uint32_t
{
    TokenUser = 1U,
    TokenGroups = 2U,
    TokenPrivileges = 3U,
    TokenOwner = 4U,
    TokenPrimaryGroup = 5U,
    TokenDefaultDacl = 6U,
    TokenSource = 7U,
    TokenType = 8U,
    TokenImpersonationLevel = 9U,
    TokenStatistics = 10U,
    TokenRestrictedSids = 11U,
    TokenSessionId = 12U,
    TokenGroupsAndPrivileges = 13U,
    TokenSessionReference = 14U,
    TokenSandBoxInert = 15U,
    TokenAuditPolicy = 16U,
    TokenOrigin = 17U,
    TokenElevationType = 18U,
    TokenLinkedToken = 19U,
    TokenElevation = 20U,
    TokenHasRestrictions = 21U,
    TokenAccessInformation = 22U,
    TokenVirtualizationAllowed = 23U,
    TokenVirtualizationEnabled = 24U,
    TokenIntegrityLevel = 25U,
    TokenUIAccess = 26U,
    TokenMandatoryPolicy = 27U,
    TokenLogonSid = 28U,
    TokenIsAppContainer = 29U,
    TokenCapabilities = 30U,
    TokenAppContainerSid = 31U,
    TokenAppContainerNumber = 32U,
    TokenUserClaimAttributes = 33U,
    TokenDeviceClaimAttributes = 34U,
    TokenRestrictedUserClaimAttributes = 35U,
    TokenRestrictedDeviceClaimAttributes = 36U,
    TokenDeviceGroups = 37U,
    TokenRestrictedDeviceGroups = 38U,
    TokenSecurityAttributes = 39U,
    TokenIsRestricted = 40U,
    TokenProcessTrustLevel = 41U,
    TokenPrivateNameSpace = 42U,
    TokenSingletonAttributes = 43U,
    TokenBnoIsolation = 44U,
    TokenChildProcessFlags = 45U,
    TokenIsLessPrivilegedAppContainer = 46U,
    TokenIsSandboxed = 47U,
    TokenIsAppSilo = 48U,
    TokenLoggingInformation = 49U,
    TokenLearningMode = 50U,
    TokenIsSystemManagedAdmin = 51U,
    TokenIsInstaller = 52U,
    TokenHasTamperProtection = 53U,
    TokenAppIdentitySid = 54U,
    TokenAppInstanceSid = 55U,
    TokenAppSuiteSid = 56U,
    TokenEntitlements = 57U,
    TokenAgentId = 58U,
    MaxTokenInfoClass = 59U,
};

/// @brief KTM transaction information class (WinSDK 10.0.26100).
enum class TransactionInformationClass : std::uint32_t
{
    TransactionBasicInformation = 0U,
    TransactionPropertiesInformation = 1U,
    TransactionEnlistmentInformation = 2U,
    TransactionSuperiorEnlistmentInformation = 3U,
    TransactionBindInformation = 4U,
    TransactionDTCPrivateInformation = 5U,
};

/// @brief KTM transaction manager information class (WinSDK 10.0.26100).
enum class TransactionManagerInformationClass : std::uint32_t
{
    TransactionManagerBasicInformation = 0U,
    TransactionManagerLogInformation = 1U,
    TransactionManagerLogPathInformation = 2U,
    TransactionManagerOnlineProbeInformation = 3U,
    TransactionManagerRecoveryInformation = 4U,
    TransactionManagerOldestTransactionInformation = 5U,
};

/// @brief KTM resource manager information class (WinSDK 10.0.26100).
enum class ResourceManagerInformationClass : std::uint32_t
{
    ResourceManagerBasicInformation = 0U,
    ResourceManagerCompletionInformation = 1U,
};

/// @brief KTM enlistment information class (WinSDK 10.0.26100).
enum class EnlistmentInformationClass : std::uint32_t
{
    EnlistmentBasicInformation = 0U,
    EnlistmentRecoveryInformation = 1U,
    EnlistmentCrmInformation = 2U,
};

/// @brief Extended parameter tag for NtCreateCpuPartition (reverse-engineered from ntoskrnl!0x78B020).
enum class CpuPartitionExtendedParameterType : std::uint8_t
{
    Invalid = 0U,
    ParentPartitionHandle = 1U,
    MakePermanent = 2U,
};
} // namespace CbNt::Native

#include "NtMacroGuardPop.inc"
