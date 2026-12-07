#pragma once

/// @file NtSyscallNumbers.h
/// @brief Version-tagged reference System Service Number (SSN), canonical RSDS-PDB kernel stub
///        names/RVAs, ICF alias metadata, and stack-argument count (`sa`) tables for
///        Windows 11 Build 10.0.26340.10032 (26H2, x64).
/// @warning Syscall numbers shift across Windows builds and servicing updates.
///          NEVER hardcode these SSNs in runtime calls; always use dynamic export resolution
///          (`Resolve*` / `Invoke*`) or read-only live discovery (`DiscoverLiveSyscallNumber()`).
///          Gate exact SSN equality checks on `QueryLiveOsBuildInfo().buildNumber == BuildNumber`.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace CbNt::Native
{
/// @brief Read-only metadata descriptor for one SSDT / Shadow SSDT entry.
struct SyscallReferenceEntry
{
    std::uint32_t ssn{ 0U };
    std::uint8_t stackArgCount{ 0U };
    std::uint16_t exportOrdinal{ 0U };
    bool isDirectStub{ true };
    std::string_view name{};
    std::string_view kernelModule{};
    std::string_view kernelHandler{};
    std::uint32_t kernelRva{ 0U };
    bool isIcfStub{ false };
    std::string_view icfFoldedWith{};
};
} // namespace CbNt::Native

namespace CbNt::Native::Builds::Win11_26340_10032
{
/// @brief Build identity constants for this reference syscall table.
struct BuildIdentity
{
    constexpr static std::uint32_t Major = 10U;
    constexpr static std::uint32_t Minor = 0U;
    constexpr static std::uint32_t BuildNumber = 26340U;
    constexpr static std::uint32_t Revision = 10032U;
    constexpr static std::size_t NtSyscallCount = 490U;
    constexpr static std::size_t Win32kSyscallCount = 1501U;
    constexpr static std::size_t TotalSyscallCount = 1991U;
    constexpr static std::string_view Label = "10.0.26340.10032";
};

/// @brief Reference KiServiceTable SSNs for Build 10.0.26340.10032 x64 (490 entries).
struct NtSsn
{
    constexpr static std::uint32_t NtAccessCheck = 0x0000U;
    constexpr static std::uint32_t NtWorkerFactoryWorkerReady = 0x0001U;
    constexpr static std::uint32_t NtAcceptConnectPort = 0x0002U;
    constexpr static std::uint32_t NtMapUserPhysicalPagesScatter = 0x0003U;
    constexpr static std::uint32_t NtWaitForSingleObject = 0x0004U;
    constexpr static std::uint32_t NtCallbackReturn = 0x0005U;
    constexpr static std::uint32_t NtReadFile = 0x0006U;
    constexpr static std::uint32_t NtDeviceIoControlFile = 0x0007U;
    constexpr static std::uint32_t NtWriteFile = 0x0008U;
    constexpr static std::uint32_t NtRemoveIoCompletion = 0x0009U;
    constexpr static std::uint32_t NtReleaseSemaphore = 0x000AU;
    constexpr static std::uint32_t NtReplyWaitReceivePort = 0x000BU;
    constexpr static std::uint32_t NtReplyPort = 0x000CU;
    constexpr static std::uint32_t NtSetInformationThread = 0x000DU;
    constexpr static std::uint32_t NtSetEvent = 0x000EU;
    constexpr static std::uint32_t NtClose = 0x000FU;
    constexpr static std::uint32_t NtQueryObject = 0x0010U;
    constexpr static std::uint32_t NtQueryInformationFile = 0x0011U;
    constexpr static std::uint32_t NtOpenKey = 0x0012U;
    constexpr static std::uint32_t NtEnumerateValueKey = 0x0013U;
    constexpr static std::uint32_t NtFindAtom = 0x0014U;
    constexpr static std::uint32_t NtQueryDefaultLocale = 0x0015U;
    constexpr static std::uint32_t NtQueryKey = 0x0016U;
    constexpr static std::uint32_t NtQueryValueKey = 0x0017U;
    constexpr static std::uint32_t NtAllocateVirtualMemory = 0x0018U;
    constexpr static std::uint32_t NtQueryInformationProcess = 0x0019U;
    constexpr static std::uint32_t NtWaitForMultipleObjects32 = 0x001AU;
    constexpr static std::uint32_t NtWriteFileGather = 0x001BU;
    constexpr static std::uint32_t NtSetInformationProcess = 0x001CU;
    constexpr static std::uint32_t NtCreateKey = 0x001DU;
    constexpr static std::uint32_t NtFreeVirtualMemory = 0x001EU;
    constexpr static std::uint32_t NtImpersonateClientOfPort = 0x001FU;
    constexpr static std::uint32_t NtReleaseMutant = 0x0020U;
    constexpr static std::uint32_t NtQueryInformationToken = 0x0021U;
    constexpr static std::uint32_t NtRequestWaitReplyPort = 0x0022U;
    constexpr static std::uint32_t NtQueryVirtualMemory = 0x0023U;
    constexpr static std::uint32_t NtOpenThreadToken = 0x0024U;
    constexpr static std::uint32_t NtQueryInformationThread = 0x0025U;
    constexpr static std::uint32_t NtOpenProcess = 0x0026U;
    constexpr static std::uint32_t NtSetInformationFile = 0x0027U;
    constexpr static std::uint32_t NtMapViewOfSection = 0x0028U;
    constexpr static std::uint32_t NtAccessCheckAndAuditAlarm = 0x0029U;
    constexpr static std::uint32_t NtUnmapViewOfSection = 0x002AU;
    constexpr static std::uint32_t NtReplyWaitReceivePortEx = 0x002BU;
    constexpr static std::uint32_t NtTerminateProcess = 0x002CU;
    constexpr static std::uint32_t NtSetEventBoostPriority = 0x002DU;
    constexpr static std::uint32_t NtReadFileScatter = 0x002EU;
    constexpr static std::uint32_t NtOpenThreadTokenEx = 0x002FU;
    constexpr static std::uint32_t NtOpenProcessTokenEx = 0x0030U;
    constexpr static std::uint32_t NtQueryPerformanceCounter = 0x0031U;
    constexpr static std::uint32_t NtEnumerateKey = 0x0032U;
    constexpr static std::uint32_t NtOpenFile = 0x0033U;
    constexpr static std::uint32_t NtDelayExecution = 0x0034U;
    constexpr static std::uint32_t NtQueryDirectoryFile = 0x0035U;
    constexpr static std::uint32_t NtQuerySystemInformation = 0x0036U;
    constexpr static std::uint32_t NtOpenSection = 0x0037U;
    constexpr static std::uint32_t NtQueryTimer = 0x0038U;
    constexpr static std::uint32_t NtFsControlFile = 0x0039U;
    constexpr static std::uint32_t NtWriteVirtualMemory = 0x003AU;
    constexpr static std::uint32_t NtCloseObjectAuditAlarm = 0x003BU;
    constexpr static std::uint32_t NtDuplicateObject = 0x003CU;
    constexpr static std::uint32_t NtQueryAttributesFile = 0x003DU;
    constexpr static std::uint32_t NtClearEvent = 0x003EU;
    constexpr static std::uint32_t NtReadVirtualMemory = 0x003FU;
    constexpr static std::uint32_t NtOpenEvent = 0x0040U;
    constexpr static std::uint32_t NtAdjustPrivilegesToken = 0x0041U;
    constexpr static std::uint32_t NtDuplicateToken = 0x0042U;
    constexpr static std::uint32_t NtContinue = 0x0043U;
    constexpr static std::uint32_t NtQueryDefaultUILanguage = 0x0044U;
    constexpr static std::uint32_t NtQueueApcThread = 0x0045U;
    constexpr static std::uint32_t NtYieldExecution = 0x0046U;
    constexpr static std::uint32_t NtAddAtom = 0x0047U;
    constexpr static std::uint32_t NtCreateEvent = 0x0048U;
    constexpr static std::uint32_t NtQueryVolumeInformationFile = 0x0049U;
    constexpr static std::uint32_t NtCreateSection = 0x004AU;
    constexpr static std::uint32_t NtFlushBuffersFile = 0x004BU;
    constexpr static std::uint32_t NtApphelpCacheControl = 0x004CU;
    constexpr static std::uint32_t NtCreateProcessEx = 0x004DU;
    constexpr static std::uint32_t NtCreateThread = 0x004EU;
    constexpr static std::uint32_t NtIsProcessInJob = 0x004FU;
    constexpr static std::uint32_t NtProtectVirtualMemory = 0x0050U;
    constexpr static std::uint32_t NtQuerySection = 0x0051U;
    constexpr static std::uint32_t NtResumeThread = 0x0052U;
    constexpr static std::uint32_t NtTerminateThread = 0x0053U;
    constexpr static std::uint32_t NtReadRequestData = 0x0054U;
    constexpr static std::uint32_t NtCreateFile = 0x0055U;
    constexpr static std::uint32_t NtQueryEvent = 0x0056U;
    constexpr static std::uint32_t NtWriteRequestData = 0x0057U;
    constexpr static std::uint32_t NtOpenDirectoryObject = 0x0058U;
    constexpr static std::uint32_t NtAccessCheckByTypeAndAuditAlarm = 0x0059U;
    constexpr static std::uint32_t NtQuerySystemTime = 0x005AU;
    constexpr static std::uint32_t NtWaitForMultipleObjects = 0x005BU;
    constexpr static std::uint32_t NtSetInformationObject = 0x005CU;
    constexpr static std::uint32_t NtCancelIoFile = 0x005DU;
    constexpr static std::uint32_t NtTraceEvent = 0x005EU;
    constexpr static std::uint32_t NtPowerInformation = 0x005FU;
    constexpr static std::uint32_t NtSetValueKey = 0x0060U;
    constexpr static std::uint32_t NtCancelTimer = 0x0061U;
    constexpr static std::uint32_t NtSetTimer = 0x0062U;
    constexpr static std::uint32_t NtAccessCheckByType = 0x0063U;
    constexpr static std::uint32_t NtAccessCheckByTypeResultList = 0x0064U;
    constexpr static std::uint32_t NtAccessCheckByTypeResultListAndAuditAlarm = 0x0065U;
    constexpr static std::uint32_t NtAccessCheckByTypeResultListAndAuditAlarmByHandle = 0x0066U;
    constexpr static std::uint32_t NtAcquireCrossVmMutant = 0x0067U;
    constexpr static std::uint32_t NtAcquireProcessActivityReference = 0x0068U;
    constexpr static std::uint32_t NtAddAtomEx = 0x0069U;
    constexpr static std::uint32_t NtAddBootEntry = 0x006AU;
    constexpr static std::uint32_t NtAddDriverEntry = 0x006BU;
    constexpr static std::uint32_t NtAdjustGroupsToken = 0x006CU;
    constexpr static std::uint32_t NtAdjustTokenClaimsAndDeviceGroups = 0x006DU;
    constexpr static std::uint32_t NtAlertMultipleThreadByThreadId = 0x006EU;
    constexpr static std::uint32_t NtAlertResumeThread = 0x006FU;
    constexpr static std::uint32_t NtAlertThread = 0x0070U;
    constexpr static std::uint32_t NtAlertThreadByThreadId = 0x0071U;
    constexpr static std::uint32_t NtAlertThreadByThreadIdEx = 0x0072U;
    constexpr static std::uint32_t NtAllocateLocallyUniqueId = 0x0073U;
    constexpr static std::uint32_t NtAllocateReserveObject = 0x0074U;
    constexpr static std::uint32_t NtAllocateUserPhysicalPages = 0x0075U;
    constexpr static std::uint32_t NtAllocateUserPhysicalPagesEx = 0x0076U;
    constexpr static std::uint32_t NtAllocateUuids = 0x0077U;
    constexpr static std::uint32_t NtAllocateVirtualMemoryEx = 0x0078U;
    constexpr static std::uint32_t NtAlpcAcceptConnectPort = 0x0079U;
    constexpr static std::uint32_t NtAlpcCancelMessage = 0x007AU;
    constexpr static std::uint32_t NtAlpcConnectPort = 0x007BU;
    constexpr static std::uint32_t NtAlpcConnectPortEx = 0x007CU;
    constexpr static std::uint32_t NtAlpcCreatePort = 0x007DU;
    constexpr static std::uint32_t NtAlpcCreatePortSection = 0x007EU;
    constexpr static std::uint32_t NtAlpcCreateResourceReserve = 0x007FU;
    constexpr static std::uint32_t NtAlpcCreateSectionView = 0x0080U;
    constexpr static std::uint32_t NtAlpcCreateSecurityContext = 0x0081U;
    constexpr static std::uint32_t NtAlpcDeletePortSection = 0x0082U;
    constexpr static std::uint32_t NtAlpcDeleteResourceReserve = 0x0083U;
    constexpr static std::uint32_t NtAlpcDeleteSectionView = 0x0084U;
    constexpr static std::uint32_t NtAlpcDeleteSecurityContext = 0x0085U;
    constexpr static std::uint32_t NtAlpcDisconnectPort = 0x0086U;
    constexpr static std::uint32_t NtAlpcImpersonateClientContainerOfPort = 0x0087U;
    constexpr static std::uint32_t NtAlpcImpersonateClientOfPort = 0x0088U;
    constexpr static std::uint32_t NtAlpcOpenSenderProcess = 0x0089U;
    constexpr static std::uint32_t NtAlpcOpenSenderThread = 0x008AU;
    constexpr static std::uint32_t NtAlpcQueryInformation = 0x008BU;
    constexpr static std::uint32_t NtAlpcQueryInformationMessage = 0x008CU;
    constexpr static std::uint32_t NtAlpcRevokeSecurityContext = 0x008DU;
    constexpr static std::uint32_t NtAlpcSendWaitReceivePort = 0x008EU;
    constexpr static std::uint32_t NtAlpcSetInformation = 0x008FU;
    constexpr static std::uint32_t NtAreMappedFilesTheSame = 0x0090U;
    constexpr static std::uint32_t NtAssignProcessToJobObject = 0x0091U;
    constexpr static std::uint32_t NtAssociateWaitCompletionPacket = 0x0092U;
    constexpr static std::uint32_t NtCallEnclave = 0x0093U;
    constexpr static std::uint32_t NtCancelIoFileEx = 0x0094U;
    constexpr static std::uint32_t NtCancelSynchronousIoFile = 0x0095U;
    constexpr static std::uint32_t NtCancelTimer2 = 0x0096U;
    constexpr static std::uint32_t NtCancelWaitCompletionPacket = 0x0097U;
    constexpr static std::uint32_t NtChangeProcessState = 0x0098U;
    constexpr static std::uint32_t NtChangeThreadState = 0x0099U;
    constexpr static std::uint32_t NtCommitComplete = 0x009AU;
    constexpr static std::uint32_t NtCommitEnlistment = 0x009BU;
    constexpr static std::uint32_t NtCommitRegistryTransaction = 0x009CU;
    constexpr static std::uint32_t NtCommitTransaction = 0x009DU;
    constexpr static std::uint32_t NtCompactKeys = 0x009EU;
    constexpr static std::uint32_t NtCompareObjects = 0x009FU;
    constexpr static std::uint32_t NtCompareSigningLevels = 0x00A0U;
    constexpr static std::uint32_t NtCompareTokens = 0x00A1U;
    constexpr static std::uint32_t NtCompleteConnectPort = 0x00A2U;
    constexpr static std::uint32_t NtCompressKey = 0x00A3U;
    constexpr static std::uint32_t NtConnectPort = 0x00A4U;
    constexpr static std::uint32_t NtContinueEx = 0x00A5U;
    constexpr static std::uint32_t NtConvertBetweenAuxiliaryCounterAndPerformanceCounter = 0x00A6U;
    constexpr static std::uint32_t NtCopyFileChunk = 0x00A7U;
    constexpr static std::uint32_t NtCreateCpuPartition = 0x00A8U;
    constexpr static std::uint32_t NtCreateCrossVmEvent = 0x00A9U;
    constexpr static std::uint32_t NtCreateCrossVmMutant = 0x00AAU;
    constexpr static std::uint32_t NtCreateDebugObject = 0x00ABU;
    constexpr static std::uint32_t NtCreateDirectoryObject = 0x00ACU;
    constexpr static std::uint32_t NtCreateDirectoryObjectEx = 0x00ADU;
    constexpr static std::uint32_t NtCreateEnclave = 0x00AEU;
    constexpr static std::uint32_t NtCreateEnlistment = 0x00AFU;
    constexpr static std::uint32_t NtCreateEventPair = 0x00B0U;
    constexpr static std::uint32_t NtCreateIRTimer = 0x00B1U;
    constexpr static std::uint32_t NtCreateIoCompletion = 0x00B2U;
    constexpr static std::uint32_t NtCreateIoRing = 0x00B3U;
    constexpr static std::uint32_t NtCreateJobObject = 0x00B4U;
    constexpr static std::uint32_t NtCreateJobSet = 0x00B5U;
    constexpr static std::uint32_t NtCreateKeyTransacted = 0x00B6U;
    constexpr static std::uint32_t NtCreateKeyedEvent = 0x00B7U;
    constexpr static std::uint32_t NtCreateLowBoxToken = 0x00B8U;
    constexpr static std::uint32_t NtCreateMailslotFile = 0x00B9U;
    constexpr static std::uint32_t NtCreateMutant = 0x00BAU;
    constexpr static std::uint32_t NtCreateNamedPipeFile = 0x00BBU;
    constexpr static std::uint32_t NtCreatePagingFile = 0x00BCU;
    constexpr static std::uint32_t NtCreatePartition = 0x00BDU;
    constexpr static std::uint32_t NtCreatePort = 0x00BEU;
    constexpr static std::uint32_t NtCreatePrivateNamespace = 0x00BFU;
    constexpr static std::uint32_t NtCreateProcess = 0x00C0U;
    constexpr static std::uint32_t NtCreateProcessStateChange = 0x00C1U;
    constexpr static std::uint32_t NtCreateProfile = 0x00C2U;
    constexpr static std::uint32_t NtCreateProfileEx = 0x00C3U;
    constexpr static std::uint32_t NtCreateRegistryTransaction = 0x00C4U;
    constexpr static std::uint32_t NtCreateResourceManager = 0x00C5U;
    constexpr static std::uint32_t NtCreateSectionEx = 0x00C6U;
    constexpr static std::uint32_t NtCreateSemaphore = 0x00C7U;
    constexpr static std::uint32_t NtCreateSymbolicLinkObject = 0x00C8U;
    constexpr static std::uint32_t NtCreateThreadEx = 0x00C9U;
    constexpr static std::uint32_t NtCreateThreadStateChange = 0x00CAU;
    constexpr static std::uint32_t NtCreateTimer = 0x00CBU;
    constexpr static std::uint32_t NtCreateTimer2 = 0x00CCU;
    constexpr static std::uint32_t NtCreateToken = 0x00CDU;
    constexpr static std::uint32_t NtCreateTokenEx = 0x00CEU;
    constexpr static std::uint32_t NtCreateTransaction = 0x00CFU;
    constexpr static std::uint32_t NtCreateTransactionManager = 0x00D0U;
    constexpr static std::uint32_t NtCreateUserProcess = 0x00D1U;
    constexpr static std::uint32_t NtCreateWaitCompletionPacket = 0x00D2U;
    constexpr static std::uint32_t NtCreateWaitablePort = 0x00D3U;
    constexpr static std::uint32_t NtCreateWnfStateName = 0x00D4U;
    constexpr static std::uint32_t NtCreateWorkerFactory = 0x00D5U;
    constexpr static std::uint32_t NtDebugActiveProcess = 0x00D6U;
    constexpr static std::uint32_t NtDebugContinue = 0x00D7U;
    constexpr static std::uint32_t NtDeleteAtom = 0x00D8U;
    constexpr static std::uint32_t NtDeleteBootEntry = 0x00D9U;
    constexpr static std::uint32_t NtDeleteDriverEntry = 0x00DAU;
    constexpr static std::uint32_t NtDeleteFile = 0x00DBU;
    constexpr static std::uint32_t NtDeleteKey = 0x00DCU;
    constexpr static std::uint32_t NtDeleteObjectAuditAlarm = 0x00DDU;
    constexpr static std::uint32_t NtDeletePrivateNamespace = 0x00DEU;
    constexpr static std::uint32_t NtDeleteValueKey = 0x00DFU;
    constexpr static std::uint32_t NtDeleteWnfStateData = 0x00E0U;
    constexpr static std::uint32_t NtDeleteWnfStateName = 0x00E1U;
    constexpr static std::uint32_t NtDirectGraphicsCall = 0x00E2U;
    constexpr static std::uint32_t NtDisableLastKnownGood = 0x00E3U;
    constexpr static std::uint32_t NtDisplayString = 0x00E4U;
    constexpr static std::uint32_t NtDrawText = 0x00E5U;
    constexpr static std::uint32_t NtEnableLastKnownGood = 0x00E6U;
    constexpr static std::uint32_t NtEnumerateBootEntries = 0x00E7U;
    constexpr static std::uint32_t NtEnumerateDriverEntries = 0x00E8U;
    constexpr static std::uint32_t NtEnumerateSystemEnvironmentValuesEx = 0x00E9U;
    constexpr static std::uint32_t NtEnumerateTransactionObject = 0x00EAU;
    constexpr static std::uint32_t NtExtendSection = 0x00EBU;
    constexpr static std::uint32_t NtFilterBootOption = 0x00ECU;
    constexpr static std::uint32_t NtFilterToken = 0x00EDU;
    constexpr static std::uint32_t NtFilterTokenEx = 0x00EEU;
    constexpr static std::uint32_t NtFlushBuffersFileEx = 0x00EFU;
    constexpr static std::uint32_t NtFlushInstallUILanguage = 0x00F0U;
    constexpr static std::uint32_t NtFlushInstructionCache = 0x00F1U;
    constexpr static std::uint32_t NtFlushKey = 0x00F2U;
    constexpr static std::uint32_t NtFlushProcessWriteBuffers = 0x00F3U;
    constexpr static std::uint32_t NtFlushVirtualMemory = 0x00F4U;
    constexpr static std::uint32_t NtFlushWriteBuffer = 0x00F5U;
    constexpr static std::uint32_t NtFreeUserPhysicalPages = 0x00F6U;
    constexpr static std::uint32_t NtFreezeRegistry = 0x00F7U;
    constexpr static std::uint32_t NtFreezeTransactions = 0x00F8U;
    constexpr static std::uint32_t NtGetCachedSigningLevel = 0x00F9U;
    constexpr static std::uint32_t NtGetCompleteWnfStateSubscription = 0x00FAU;
    constexpr static std::uint32_t NtGetContextThread = 0x00FBU;
    constexpr static std::uint32_t NtGetCurrentProcessorNumber = 0x00FCU;
    constexpr static std::uint32_t NtGetCurrentProcessorNumberEx = 0x00FDU;
    constexpr static std::uint32_t NtGetDevicePowerState = 0x00FEU;
    constexpr static std::uint32_t NtGetMUIRegistryInfo = 0x00FFU;
    constexpr static std::uint32_t NtGetNextProcess = 0x0100U;
    constexpr static std::uint32_t NtGetNextThread = 0x0101U;
    constexpr static std::uint32_t NtGetNlsSectionPtr = 0x0102U;
    constexpr static std::uint32_t NtGetNotificationResourceManager = 0x0103U;
    constexpr static std::uint32_t NtGetWriteWatch = 0x0104U;
    constexpr static std::uint32_t NtImpersonateAnonymousToken = 0x0105U;
    constexpr static std::uint32_t NtImpersonateThread = 0x0106U;
    constexpr static std::uint32_t NtInitializeEnclave = 0x0107U;
    constexpr static std::uint32_t NtInitializeNlsFiles = 0x0108U;
    constexpr static std::uint32_t NtInitializeRegistry = 0x0109U;
    constexpr static std::uint32_t NtInitiatePowerAction = 0x010AU;
    constexpr static std::uint32_t NtIsSystemResumeAutomatic = 0x010BU;
    constexpr static std::uint32_t NtIsUILanguageComitted = 0x010CU;
    constexpr static std::uint32_t NtListenPort = 0x010DU;
    constexpr static std::uint32_t NtLoadDriver = 0x010EU;
    constexpr static std::uint32_t NtLoadEnclaveData = 0x010FU;
    constexpr static std::uint32_t NtLoadKey = 0x0110U;
    constexpr static std::uint32_t NtLoadKey2 = 0x0111U;
    constexpr static std::uint32_t NtLoadKey3 = 0x0112U;
    constexpr static std::uint32_t NtLoadKeyEx = 0x0113U;
    constexpr static std::uint32_t NtLockFile = 0x0114U;
    constexpr static std::uint32_t NtLockProductActivationKeys = 0x0115U;
    constexpr static std::uint32_t NtLockRegistryKey = 0x0116U;
    constexpr static std::uint32_t NtLockVirtualMemory = 0x0117U;
    constexpr static std::uint32_t NtMakePermanentObject = 0x0118U;
    constexpr static std::uint32_t NtMakeTemporaryObject = 0x0119U;
    constexpr static std::uint32_t NtManageHotPatch = 0x011AU;
    constexpr static std::uint32_t NtManagePartition = 0x011BU;
    constexpr static std::uint32_t NtManageWobTicket = 0x011CU;
    constexpr static std::uint32_t NtMapCMFModule = 0x011DU;
    constexpr static std::uint32_t NtMapUserPhysicalPages = 0x011EU;
    constexpr static std::uint32_t NtMapViewOfSectionEx = 0x011FU;
    constexpr static std::uint32_t NtModifyBootEntry = 0x0120U;
    constexpr static std::uint32_t NtModifyDriverEntry = 0x0121U;
    constexpr static std::uint32_t NtNotifyChangeDirectoryFile = 0x0122U;
    constexpr static std::uint32_t NtNotifyChangeDirectoryFileEx = 0x0123U;
    constexpr static std::uint32_t NtNotifyChangeKey = 0x0124U;
    constexpr static std::uint32_t NtNotifyChangeMultipleKeys = 0x0125U;
    constexpr static std::uint32_t NtNotifyChangeSession = 0x0126U;
    constexpr static std::uint32_t NtOpenCpuPartition = 0x0127U;
    constexpr static std::uint32_t NtOpenEnlistment = 0x0128U;
    constexpr static std::uint32_t NtOpenEventPair = 0x0129U;
    constexpr static std::uint32_t NtOpenIoCompletion = 0x012AU;
    constexpr static std::uint32_t NtOpenJobObject = 0x012BU;
    constexpr static std::uint32_t NtOpenKeyEx = 0x012CU;
    constexpr static std::uint32_t NtOpenKeyTransacted = 0x012DU;
    constexpr static std::uint32_t NtOpenKeyTransactedEx = 0x012EU;
    constexpr static std::uint32_t NtOpenKeyedEvent = 0x012FU;
    constexpr static std::uint32_t NtOpenMutant = 0x0130U;
    constexpr static std::uint32_t NtOpenObjectAuditAlarm = 0x0131U;
    constexpr static std::uint32_t NtOpenPartition = 0x0132U;
    constexpr static std::uint32_t NtOpenPrivateNamespace = 0x0133U;
    constexpr static std::uint32_t NtOpenProcessToken = 0x0134U;
    constexpr static std::uint32_t NtOpenRegistryTransaction = 0x0135U;
    constexpr static std::uint32_t NtOpenResourceManager = 0x0136U;
    constexpr static std::uint32_t NtOpenSemaphore = 0x0137U;
    constexpr static std::uint32_t NtOpenSession = 0x0138U;
    constexpr static std::uint32_t NtOpenSymbolicLinkObject = 0x0139U;
    constexpr static std::uint32_t NtOpenThread = 0x013AU;
    constexpr static std::uint32_t NtOpenTimer = 0x013BU;
    constexpr static std::uint32_t NtOpenTransaction = 0x013CU;
    constexpr static std::uint32_t NtOpenTransactionManager = 0x013DU;
    constexpr static std::uint32_t NtPlugPlayControl = 0x013EU;
    constexpr static std::uint32_t NtPrePrepareComplete = 0x013FU;
    constexpr static std::uint32_t NtPrePrepareEnlistment = 0x0140U;
    constexpr static std::uint32_t NtPrepareComplete = 0x0141U;
    constexpr static std::uint32_t NtPrepareEnlistment = 0x0142U;
    constexpr static std::uint32_t NtPrivilegeCheck = 0x0143U;
    constexpr static std::uint32_t NtPrivilegeObjectAuditAlarm = 0x0144U;
    constexpr static std::uint32_t NtPrivilegedServiceAuditAlarm = 0x0145U;
    constexpr static std::uint32_t NtPropagationComplete = 0x0146U;
    constexpr static std::uint32_t NtPropagationFailed = 0x0147U;
    constexpr static std::uint32_t NtPssCaptureVaSpaceBulk = 0x0148U;
    constexpr static std::uint32_t NtPulseEvent = 0x0149U;
    constexpr static std::uint32_t NtQueryAuxiliaryCounterFrequency = 0x014AU;
    constexpr static std::uint32_t NtQueryBootEntryOrder = 0x014BU;
    constexpr static std::uint32_t NtQueryBootOptions = 0x014CU;
    constexpr static std::uint32_t NtQueryDebugFilterState = 0x014DU;
    constexpr static std::uint32_t NtQueryDirectoryFileEx = 0x014EU;
    constexpr static std::uint32_t NtQueryDirectoryObject = 0x014FU;
    constexpr static std::uint32_t NtQueryDriverEntryOrder = 0x0150U;
    constexpr static std::uint32_t NtQueryEaFile = 0x0151U;
    constexpr static std::uint32_t NtQueryFullAttributesFile = 0x0152U;
    constexpr static std::uint32_t NtQueryInformationAtom = 0x0153U;
    constexpr static std::uint32_t NtQueryInformationByName = 0x0154U;
    constexpr static std::uint32_t NtQueryInformationCpuPartition = 0x0155U;
    constexpr static std::uint32_t NtQueryInformationEnlistment = 0x0156U;
    constexpr static std::uint32_t NtQueryInformationJobObject = 0x0157U;
    constexpr static std::uint32_t NtQueryInformationPort = 0x0158U;
    constexpr static std::uint32_t NtQueryInformationResourceManager = 0x0159U;
    constexpr static std::uint32_t NtQueryInformationTransaction = 0x015AU;
    constexpr static std::uint32_t NtQueryInformationTransactionManager = 0x015BU;
    constexpr static std::uint32_t NtQueryInformationWorkerFactory = 0x015CU;
    constexpr static std::uint32_t NtQueryInstallUILanguage = 0x015DU;
    constexpr static std::uint32_t NtQueryIntervalProfile = 0x015EU;
    constexpr static std::uint32_t NtQueryIoCompletion = 0x015FU;
    constexpr static std::uint32_t NtQueryIoRingCapabilities = 0x0160U;
    constexpr static std::uint32_t NtQueryLicenseValue = 0x0161U;
    constexpr static std::uint32_t NtQueryMultipleValueKey = 0x0162U;
    constexpr static std::uint32_t NtQueryMutant = 0x0163U;
    constexpr static std::uint32_t NtQueryOpenSubKeys = 0x0164U;
    constexpr static std::uint32_t NtQueryOpenSubKeysEx = 0x0165U;
    constexpr static std::uint32_t NtQueryPortInformationProcess = 0x0166U;
    constexpr static std::uint32_t NtQueryQuotaInformationFile = 0x0167U;
    constexpr static std::uint32_t NtQuerySecurityAttributesToken = 0x0168U;
    constexpr static std::uint32_t NtQuerySecurityObject = 0x0169U;
    constexpr static std::uint32_t NtQuerySecurityPolicy = 0x016AU;
    constexpr static std::uint32_t NtQuerySemaphore = 0x016BU;
    constexpr static std::uint32_t NtQuerySymbolicLinkObject = 0x016CU;
    constexpr static std::uint32_t NtQuerySystemEnvironmentValue = 0x016DU;
    constexpr static std::uint32_t NtQuerySystemEnvironmentValueEx = 0x016EU;
    constexpr static std::uint32_t NtQuerySystemInformationEx = 0x016FU;
    constexpr static std::uint32_t NtQueryTimerResolution = 0x0170U;
    constexpr static std::uint32_t NtQueryWnfStateData = 0x0171U;
    constexpr static std::uint32_t NtQueryWnfStateNameInformation = 0x0172U;
    constexpr static std::uint32_t NtQueueApcThreadEx = 0x0173U;
    constexpr static std::uint32_t NtQueueApcThreadEx2 = 0x0174U;
    constexpr static std::uint32_t NtRaiseException = 0x0175U;
    constexpr static std::uint32_t NtRaiseHardError = 0x0176U;
    constexpr static std::uint32_t NtReadOnlyEnlistment = 0x0177U;
    constexpr static std::uint32_t NtReadVirtualMemoryEx = 0x0178U;
    constexpr static std::uint32_t NtRecoverEnlistment = 0x0179U;
    constexpr static std::uint32_t NtRecoverResourceManager = 0x017AU;
    constexpr static std::uint32_t NtRecoverTransactionManager = 0x017BU;
    constexpr static std::uint32_t NtRegisterProtocolAddressInformation = 0x017CU;
    constexpr static std::uint32_t NtRegisterThreadTerminatePort = 0x017DU;
    constexpr static std::uint32_t NtReleaseKeyedEvent = 0x017EU;
    constexpr static std::uint32_t NtReleaseWorkerFactoryWorker = 0x017FU;
    constexpr static std::uint32_t NtRemoveIoCompletionEx = 0x0180U;
    constexpr static std::uint32_t NtRemoveProcessDebug = 0x0181U;
    constexpr static std::uint32_t NtRenameKey = 0x0182U;
    constexpr static std::uint32_t NtRenameTransactionManager = 0x0183U;
    constexpr static std::uint32_t NtReplaceKey = 0x0184U;
    constexpr static std::uint32_t NtReplacePartitionUnit = 0x0185U;
    constexpr static std::uint32_t NtReplyWaitReplyPort = 0x0186U;
    constexpr static std::uint32_t NtRequestPort = 0x0187U;
    constexpr static std::uint32_t NtResetEvent = 0x0188U;
    constexpr static std::uint32_t NtResetWriteWatch = 0x0189U;
    constexpr static std::uint32_t NtRestoreKey = 0x018AU;
    constexpr static std::uint32_t NtResumeProcess = 0x018BU;
    constexpr static std::uint32_t NtRevertContainerImpersonation = 0x018CU;
    constexpr static std::uint32_t NtRollbackComplete = 0x018DU;
    constexpr static std::uint32_t NtRollbackEnlistment = 0x018EU;
    constexpr static std::uint32_t NtRollbackRegistryTransaction = 0x018FU;
    constexpr static std::uint32_t NtRollbackTransaction = 0x0190U;
    constexpr static std::uint32_t NtRollforwardTransactionManager = 0x0191U;
    constexpr static std::uint32_t NtSaveKey = 0x0192U;
    constexpr static std::uint32_t NtSaveKeyEx = 0x0193U;
    constexpr static std::uint32_t NtSaveMergedKeys = 0x0194U;
    constexpr static std::uint32_t NtSecureConnectPort = 0x0195U;
    constexpr static std::uint32_t NtSerializeBoot = 0x0196U;
    constexpr static std::uint32_t NtSetBootEntryOrder = 0x0197U;
    constexpr static std::uint32_t NtSetBootOptions = 0x0198U;
    constexpr static std::uint32_t NtSetCachedSigningLevel = 0x0199U;
    constexpr static std::uint32_t NtSetCachedSigningLevel2 = 0x019AU;
    constexpr static std::uint32_t NtSetContextThread = 0x019BU;
    constexpr static std::uint32_t NtSetDebugFilterState = 0x019CU;
    constexpr static std::uint32_t NtSetDefaultHardErrorPort = 0x019DU;
    constexpr static std::uint32_t NtSetDefaultLocale = 0x019EU;
    constexpr static std::uint32_t NtSetDefaultUILanguage = 0x019FU;
    constexpr static std::uint32_t NtSetDriverEntryOrder = 0x01A0U;
    constexpr static std::uint32_t NtSetEaFile = 0x01A1U;
    constexpr static std::uint32_t NtSetEventEx = 0x01A2U;
    constexpr static std::uint32_t NtSetHighEventPair = 0x01A3U;
    constexpr static std::uint32_t NtSetHighWaitLowEventPair = 0x01A4U;
    constexpr static std::uint32_t NtSetIRTimer = 0x01A5U;
    constexpr static std::uint32_t NtSetInformationCpuPartition = 0x01A6U;
    constexpr static std::uint32_t NtSetInformationDebugObject = 0x01A7U;
    constexpr static std::uint32_t NtSetInformationEnlistment = 0x01A8U;
    constexpr static std::uint32_t NtSetInformationIoRing = 0x01A9U;
    constexpr static std::uint32_t NtSetInformationJobObject = 0x01AAU;
    constexpr static std::uint32_t NtSetInformationKey = 0x01ABU;
    constexpr static std::uint32_t NtSetInformationResourceManager = 0x01ACU;
    constexpr static std::uint32_t NtSetInformationSymbolicLink = 0x01ADU;
    constexpr static std::uint32_t NtSetInformationToken = 0x01AEU;
    constexpr static std::uint32_t NtSetInformationTransaction = 0x01AFU;
    constexpr static std::uint32_t NtSetInformationTransactionManager = 0x01B0U;
    constexpr static std::uint32_t NtSetInformationVirtualMemory = 0x01B1U;
    constexpr static std::uint32_t NtSetInformationWorkerFactory = 0x01B2U;
    constexpr static std::uint32_t NtSetIntervalProfile = 0x01B3U;
    constexpr static std::uint32_t NtSetIoCompletion = 0x01B4U;
    constexpr static std::uint32_t NtSetIoCompletionEx = 0x01B5U;
    constexpr static std::uint32_t NtSetLdtEntries = 0x01B6U;
    constexpr static std::uint32_t NtSetLowEventPair = 0x01B7U;
    constexpr static std::uint32_t NtSetLowWaitHighEventPair = 0x01B8U;
    constexpr static std::uint32_t NtSetQuotaInformationFile = 0x01B9U;
    constexpr static std::uint32_t NtSetSecurityObject = 0x01BAU;
    constexpr static std::uint32_t NtSetSystemEnvironmentValue = 0x01BBU;
    constexpr static std::uint32_t NtSetSystemEnvironmentValueEx = 0x01BCU;
    constexpr static std::uint32_t NtSetSystemInformation = 0x01BDU;
    constexpr static std::uint32_t NtSetSystemPowerState = 0x01BEU;
    constexpr static std::uint32_t NtSetSystemTime = 0x01BFU;
    constexpr static std::uint32_t NtSetThreadExecutionState = 0x01C0U;
    constexpr static std::uint32_t NtSetTimer2 = 0x01C1U;
    constexpr static std::uint32_t NtSetTimerEx = 0x01C2U;
    constexpr static std::uint32_t NtSetTimerResolution = 0x01C3U;
    constexpr static std::uint32_t NtSetUuidSeed = 0x01C4U;
    constexpr static std::uint32_t NtSetVolumeInformationFile = 0x01C5U;
    constexpr static std::uint32_t NtSetWnfProcessNotificationEvent = 0x01C6U;
    constexpr static std::uint32_t NtShutdownSystem = 0x01C7U;
    constexpr static std::uint32_t NtShutdownWorkerFactory = 0x01C8U;
    constexpr static std::uint32_t NtSignalAndWaitForSingleObject = 0x01C9U;
    constexpr static std::uint32_t NtSinglePhaseReject = 0x01CAU;
    constexpr static std::uint32_t NtStartProfile = 0x01CBU;
    constexpr static std::uint32_t NtStopProfile = 0x01CCU;
    constexpr static std::uint32_t NtSubmitIoRing = 0x01CDU;
    constexpr static std::uint32_t NtSubscribeWnfStateChange = 0x01CEU;
    constexpr static std::uint32_t NtSuspendProcess = 0x01CFU;
    constexpr static std::uint32_t NtSuspendThread = 0x01D0U;
    constexpr static std::uint32_t NtSystemDebugControl = 0x01D1U;
    constexpr static std::uint32_t NtTerminateEnclave = 0x01D2U;
    constexpr static std::uint32_t NtTerminateJobObject = 0x01D3U;
    constexpr static std::uint32_t NtTestAlert = 0x01D4U;
    constexpr static std::uint32_t NtThawRegistry = 0x01D5U;
    constexpr static std::uint32_t NtThawTransactions = 0x01D6U;
    constexpr static std::uint32_t NtTraceControl = 0x01D7U;
    constexpr static std::uint32_t NtTranslateFilePath = 0x01D8U;
    constexpr static std::uint32_t NtUmsThreadYield = 0x01D9U;
    constexpr static std::uint32_t NtUnloadDriver = 0x01DAU;
    constexpr static std::uint32_t NtUnloadKey = 0x01DBU;
    constexpr static std::uint32_t NtUnloadKey2 = 0x01DCU;
    constexpr static std::uint32_t NtUnloadKeyEx = 0x01DDU;
    constexpr static std::uint32_t NtUnlockFile = 0x01DEU;
    constexpr static std::uint32_t NtUnlockVirtualMemory = 0x01DFU;
    constexpr static std::uint32_t NtUnmapViewOfSectionEx = 0x01E0U;
    constexpr static std::uint32_t NtUnsubscribeWnfStateChange = 0x01E1U;
    constexpr static std::uint32_t NtUpdateWnfStateData = 0x01E2U;
    constexpr static std::uint32_t NtVdmControl = 0x01E3U;
    constexpr static std::uint32_t NtWaitForAlertByThreadId = 0x01E4U;
    constexpr static std::uint32_t NtWaitForDebugEvent = 0x01E5U;
    constexpr static std::uint32_t NtWaitForKeyedEvent = 0x01E6U;
    constexpr static std::uint32_t NtWaitForWorkViaWorkerFactory = 0x01E7U;
    constexpr static std::uint32_t NtWaitHighEventPair = 0x01E8U;
    constexpr static std::uint32_t NtWaitLowEventPair = 0x01E9U;
};

/// @brief Reference KiArgumentTable x64 stack-argument slot counts (`max(0, paramCount - 4)`).
struct NtStackArgs
{
    constexpr static std::uint8_t NtAccessCheck = 4U;
    constexpr static std::uint8_t NtWorkerFactoryWorkerReady = 0U;
    constexpr static std::uint8_t NtAcceptConnectPort = 2U;
    constexpr static std::uint8_t NtMapUserPhysicalPagesScatter = 0U;
    constexpr static std::uint8_t NtWaitForSingleObject = 0U;
    constexpr static std::uint8_t NtCallbackReturn = 0U;
    constexpr static std::uint8_t NtReadFile = 5U;
    constexpr static std::uint8_t NtDeviceIoControlFile = 6U;
    constexpr static std::uint8_t NtWriteFile = 5U;
    constexpr static std::uint8_t NtRemoveIoCompletion = 1U;
    constexpr static std::uint8_t NtReleaseSemaphore = 0U;
    constexpr static std::uint8_t NtReplyWaitReceivePort = 0U;
    constexpr static std::uint8_t NtReplyPort = 0U;
    constexpr static std::uint8_t NtSetInformationThread = 0U;
    constexpr static std::uint8_t NtSetEvent = 0U;
    constexpr static std::uint8_t NtClose = 0U;
    constexpr static std::uint8_t NtQueryObject = 1U;
    constexpr static std::uint8_t NtQueryInformationFile = 1U;
    constexpr static std::uint8_t NtOpenKey = 0U;
    constexpr static std::uint8_t NtEnumerateValueKey = 2U;
    constexpr static std::uint8_t NtFindAtom = 0U;
    constexpr static std::uint8_t NtQueryDefaultLocale = 0U;
    constexpr static std::uint8_t NtQueryKey = 1U;
    constexpr static std::uint8_t NtQueryValueKey = 2U;
    constexpr static std::uint8_t NtAllocateVirtualMemory = 2U;
    constexpr static std::uint8_t NtQueryInformationProcess = 1U;
    constexpr static std::uint8_t NtWaitForMultipleObjects32 = 1U;
    constexpr static std::uint8_t NtWriteFileGather = 5U;
    constexpr static std::uint8_t NtSetInformationProcess = 0U;
    constexpr static std::uint8_t NtCreateKey = 3U;
    constexpr static std::uint8_t NtFreeVirtualMemory = 0U;
    constexpr static std::uint8_t NtImpersonateClientOfPort = 0U;
    constexpr static std::uint8_t NtReleaseMutant = 0U;
    constexpr static std::uint8_t NtQueryInformationToken = 1U;
    constexpr static std::uint8_t NtRequestWaitReplyPort = 0U;
    constexpr static std::uint8_t NtQueryVirtualMemory = 2U;
    constexpr static std::uint8_t NtOpenThreadToken = 0U;
    constexpr static std::uint8_t NtQueryInformationThread = 1U;
    constexpr static std::uint8_t NtOpenProcess = 0U;
    constexpr static std::uint8_t NtSetInformationFile = 1U;
    constexpr static std::uint8_t NtMapViewOfSection = 6U;
    constexpr static std::uint8_t NtAccessCheckAndAuditAlarm = 7U;
    constexpr static std::uint8_t NtUnmapViewOfSection = 0U;
    constexpr static std::uint8_t NtReplyWaitReceivePortEx = 1U;
    constexpr static std::uint8_t NtTerminateProcess = 0U;
    constexpr static std::uint8_t NtSetEventBoostPriority = 0U;
    constexpr static std::uint8_t NtReadFileScatter = 5U;
    constexpr static std::uint8_t NtOpenThreadTokenEx = 1U;
    constexpr static std::uint8_t NtOpenProcessTokenEx = 0U;
    constexpr static std::uint8_t NtQueryPerformanceCounter = 0U;
    constexpr static std::uint8_t NtEnumerateKey = 2U;
    constexpr static std::uint8_t NtOpenFile = 2U;
    constexpr static std::uint8_t NtDelayExecution = 0U;
    constexpr static std::uint8_t NtQueryDirectoryFile = 7U;
    constexpr static std::uint8_t NtQuerySystemInformation = 0U;
    constexpr static std::uint8_t NtOpenSection = 0U;
    constexpr static std::uint8_t NtQueryTimer = 1U;
    constexpr static std::uint8_t NtFsControlFile = 6U;
    constexpr static std::uint8_t NtWriteVirtualMemory = 1U;
    constexpr static std::uint8_t NtCloseObjectAuditAlarm = 0U;
    constexpr static std::uint8_t NtDuplicateObject = 3U;
    constexpr static std::uint8_t NtQueryAttributesFile = 0U;
    constexpr static std::uint8_t NtClearEvent = 0U;
    constexpr static std::uint8_t NtReadVirtualMemory = 1U;
    constexpr static std::uint8_t NtOpenEvent = 0U;
    constexpr static std::uint8_t NtAdjustPrivilegesToken = 2U;
    constexpr static std::uint8_t NtDuplicateToken = 2U;
    constexpr static std::uint8_t NtContinue = 0U;
    constexpr static std::uint8_t NtQueryDefaultUILanguage = 0U;
    constexpr static std::uint8_t NtQueueApcThread = 1U;
    constexpr static std::uint8_t NtYieldExecution = 0U;
    constexpr static std::uint8_t NtAddAtom = 0U;
    constexpr static std::uint8_t NtCreateEvent = 1U;
    constexpr static std::uint8_t NtQueryVolumeInformationFile = 1U;
    constexpr static std::uint8_t NtCreateSection = 3U;
    constexpr static std::uint8_t NtFlushBuffersFile = 0U;
    constexpr static std::uint8_t NtApphelpCacheControl = 0U;
    constexpr static std::uint8_t NtCreateProcessEx = 5U;
    constexpr static std::uint8_t NtCreateThread = 4U;
    constexpr static std::uint8_t NtIsProcessInJob = 0U;
    constexpr static std::uint8_t NtProtectVirtualMemory = 1U;
    constexpr static std::uint8_t NtQuerySection = 1U;
    constexpr static std::uint8_t NtResumeThread = 0U;
    constexpr static std::uint8_t NtTerminateThread = 0U;
    constexpr static std::uint8_t NtReadRequestData = 2U;
    constexpr static std::uint8_t NtCreateFile = 7U;
    constexpr static std::uint8_t NtQueryEvent = 1U;
    constexpr static std::uint8_t NtWriteRequestData = 2U;
    constexpr static std::uint8_t NtOpenDirectoryObject = 0U;
    constexpr static std::uint8_t NtAccessCheckByTypeAndAuditAlarm = 12U;
    constexpr static std::uint8_t NtQuerySystemTime = 0U;
    constexpr static std::uint8_t NtWaitForMultipleObjects = 1U;
    constexpr static std::uint8_t NtSetInformationObject = 0U;
    constexpr static std::uint8_t NtCancelIoFile = 0U;
    constexpr static std::uint8_t NtTraceEvent = 0U;
    constexpr static std::uint8_t NtPowerInformation = 1U;
    constexpr static std::uint8_t NtSetValueKey = 2U;
    constexpr static std::uint8_t NtCancelTimer = 0U;
    constexpr static std::uint8_t NtSetTimer = 3U;
    constexpr static std::uint8_t NtAccessCheckByType = 7U;
    constexpr static std::uint8_t NtAccessCheckByTypeResultList = 7U;
    constexpr static std::uint8_t NtAccessCheckByTypeResultListAndAuditAlarm = 12U;
    constexpr static std::uint8_t NtAccessCheckByTypeResultListAndAuditAlarmByHandle = 13U;
    constexpr static std::uint8_t NtAcquireCrossVmMutant = 0U;
    constexpr static std::uint8_t NtAcquireProcessActivityReference = 0U;
    constexpr static std::uint8_t NtAddAtomEx = 0U;
    constexpr static std::uint8_t NtAddBootEntry = 0U;
    constexpr static std::uint8_t NtAddDriverEntry = 0U;
    constexpr static std::uint8_t NtAdjustGroupsToken = 2U;
    constexpr static std::uint8_t NtAdjustTokenClaimsAndDeviceGroups = 12U;
    constexpr static std::uint8_t NtAlertMultipleThreadByThreadId = 0U;
    constexpr static std::uint8_t NtAlertResumeThread = 0U;
    constexpr static std::uint8_t NtAlertThread = 0U;
    constexpr static std::uint8_t NtAlertThreadByThreadId = 0U;
    constexpr static std::uint8_t NtAlertThreadByThreadIdEx = 0U;
    constexpr static std::uint8_t NtAllocateLocallyUniqueId = 0U;
    constexpr static std::uint8_t NtAllocateReserveObject = 0U;
    constexpr static std::uint8_t NtAllocateUserPhysicalPages = 0U;
    constexpr static std::uint8_t NtAllocateUserPhysicalPagesEx = 1U;
    constexpr static std::uint8_t NtAllocateUuids = 0U;
    constexpr static std::uint8_t NtAllocateVirtualMemoryEx = 3U;
    constexpr static std::uint8_t NtAlpcAcceptConnectPort = 5U;
    constexpr static std::uint8_t NtAlpcCancelMessage = 0U;
    constexpr static std::uint8_t NtAlpcConnectPort = 7U;
    constexpr static std::uint8_t NtAlpcConnectPortEx = 7U;
    constexpr static std::uint8_t NtAlpcCreatePort = 0U;
    constexpr static std::uint8_t NtAlpcCreatePortSection = 2U;
    constexpr static std::uint8_t NtAlpcCreateResourceReserve = 0U;
    constexpr static std::uint8_t NtAlpcCreateSectionView = 0U;
    constexpr static std::uint8_t NtAlpcCreateSecurityContext = 0U;
    constexpr static std::uint8_t NtAlpcDeletePortSection = 0U;
    constexpr static std::uint8_t NtAlpcDeleteResourceReserve = 0U;
    constexpr static std::uint8_t NtAlpcDeleteSectionView = 0U;
    constexpr static std::uint8_t NtAlpcDeleteSecurityContext = 0U;
    constexpr static std::uint8_t NtAlpcDisconnectPort = 0U;
    constexpr static std::uint8_t NtAlpcImpersonateClientContainerOfPort = 0U;
    constexpr static std::uint8_t NtAlpcImpersonateClientOfPort = 0U;
    constexpr static std::uint8_t NtAlpcOpenSenderProcess = 2U;
    constexpr static std::uint8_t NtAlpcOpenSenderThread = 2U;
    constexpr static std::uint8_t NtAlpcQueryInformation = 1U;
    constexpr static std::uint8_t NtAlpcQueryInformationMessage = 2U;
    constexpr static std::uint8_t NtAlpcRevokeSecurityContext = 0U;
    constexpr static std::uint8_t NtAlpcSendWaitReceivePort = 4U;
    constexpr static std::uint8_t NtAlpcSetInformation = 0U;
    constexpr static std::uint8_t NtAreMappedFilesTheSame = 0U;
    constexpr static std::uint8_t NtAssignProcessToJobObject = 0U;
    constexpr static std::uint8_t NtAssociateWaitCompletionPacket = 4U;
    constexpr static std::uint8_t NtCallEnclave = 0U;
    constexpr static std::uint8_t NtCancelIoFileEx = 0U;
    constexpr static std::uint8_t NtCancelSynchronousIoFile = 0U;
    constexpr static std::uint8_t NtCancelTimer2 = 0U;
    constexpr static std::uint8_t NtCancelWaitCompletionPacket = 0U;
    constexpr static std::uint8_t NtChangeProcessState = 2U;
    constexpr static std::uint8_t NtChangeThreadState = 2U;
    constexpr static std::uint8_t NtCommitComplete = 0U;
    constexpr static std::uint8_t NtCommitEnlistment = 0U;
    constexpr static std::uint8_t NtCommitRegistryTransaction = 0U;
    constexpr static std::uint8_t NtCommitTransaction = 0U;
    constexpr static std::uint8_t NtCompactKeys = 0U;
    constexpr static std::uint8_t NtCompareObjects = 0U;
    constexpr static std::uint8_t NtCompareSigningLevels = 0U;
    constexpr static std::uint8_t NtCompareTokens = 0U;
    constexpr static std::uint8_t NtCompleteConnectPort = 0U;
    constexpr static std::uint8_t NtCompressKey = 0U;
    constexpr static std::uint8_t NtConnectPort = 4U;
    constexpr static std::uint8_t NtContinueEx = 0U;
    constexpr static std::uint8_t NtConvertBetweenAuxiliaryCounterAndPerformanceCounter = 0U;
    constexpr static std::uint8_t NtCopyFileChunk = 6U;
    constexpr static std::uint8_t NtCreateCpuPartition = 1U;
    constexpr static std::uint8_t NtCreateCrossVmEvent = 2U;
    constexpr static std::uint8_t NtCreateCrossVmMutant = 2U;
    constexpr static std::uint8_t NtCreateDebugObject = 0U;
    constexpr static std::uint8_t NtCreateDirectoryObject = 0U;
    constexpr static std::uint8_t NtCreateDirectoryObjectEx = 1U;
    constexpr static std::uint8_t NtCreateEnclave = 5U;
    constexpr static std::uint8_t NtCreateEnlistment = 4U;
    constexpr static std::uint8_t NtCreateEventPair = 0U;
    constexpr static std::uint8_t NtCreateIRTimer = 0U;
    constexpr static std::uint8_t NtCreateIoCompletion = 0U;
    constexpr static std::uint8_t NtCreateIoRing = 1U;
    constexpr static std::uint8_t NtCreateJobObject = 0U;
    constexpr static std::uint8_t NtCreateJobSet = 0U;
    constexpr static std::uint8_t NtCreateKeyTransacted = 4U;
    constexpr static std::uint8_t NtCreateKeyedEvent = 0U;
    constexpr static std::uint8_t NtCreateLowBoxToken = 5U;
    constexpr static std::uint8_t NtCreateMailslotFile = 4U;
    constexpr static std::uint8_t NtCreateMutant = 0U;
    constexpr static std::uint8_t NtCreateNamedPipeFile = 10U;
    constexpr static std::uint8_t NtCreatePagingFile = 0U;
    constexpr static std::uint8_t NtCreatePartition = 0U;
    constexpr static std::uint8_t NtCreatePort = 1U;
    constexpr static std::uint8_t NtCreatePrivateNamespace = 0U;
    constexpr static std::uint8_t NtCreateProcess = 4U;
    constexpr static std::uint8_t NtCreateProcessStateChange = 1U;
    constexpr static std::uint8_t NtCreateProfile = 5U;
    constexpr static std::uint8_t NtCreateProfileEx = 6U;
    constexpr static std::uint8_t NtCreateRegistryTransaction = 0U;
    constexpr static std::uint8_t NtCreateResourceManager = 3U;
    constexpr static std::uint8_t NtCreateSectionEx = 5U;
    constexpr static std::uint8_t NtCreateSemaphore = 1U;
    constexpr static std::uint8_t NtCreateSymbolicLinkObject = 0U;
    constexpr static std::uint8_t NtCreateThreadEx = 7U;
    constexpr static std::uint8_t NtCreateThreadStateChange = 1U;
    constexpr static std::uint8_t NtCreateTimer = 0U;
    constexpr static std::uint8_t NtCreateTimer2 = 1U;
    constexpr static std::uint8_t NtCreateToken = 9U;
    constexpr static std::uint8_t NtCreateTokenEx = 13U;
    constexpr static std::uint8_t NtCreateTransaction = 6U;
    constexpr static std::uint8_t NtCreateTransactionManager = 2U;
    constexpr static std::uint8_t NtCreateUserProcess = 7U;
    constexpr static std::uint8_t NtCreateWaitCompletionPacket = 0U;
    constexpr static std::uint8_t NtCreateWaitablePort = 1U;
    constexpr static std::uint8_t NtCreateWnfStateName = 3U;
    constexpr static std::uint8_t NtCreateWorkerFactory = 6U;
    constexpr static std::uint8_t NtDebugActiveProcess = 0U;
    constexpr static std::uint8_t NtDebugContinue = 0U;
    constexpr static std::uint8_t NtDeleteAtom = 0U;
    constexpr static std::uint8_t NtDeleteBootEntry = 0U;
    constexpr static std::uint8_t NtDeleteDriverEntry = 0U;
    constexpr static std::uint8_t NtDeleteFile = 0U;
    constexpr static std::uint8_t NtDeleteKey = 0U;
    constexpr static std::uint8_t NtDeleteObjectAuditAlarm = 0U;
    constexpr static std::uint8_t NtDeletePrivateNamespace = 0U;
    constexpr static std::uint8_t NtDeleteValueKey = 0U;
    constexpr static std::uint8_t NtDeleteWnfStateData = 0U;
    constexpr static std::uint8_t NtDeleteWnfStateName = 0U;
    constexpr static std::uint8_t NtDirectGraphicsCall = 1U;
    constexpr static std::uint8_t NtDisableLastKnownGood = 0U;
    constexpr static std::uint8_t NtDisplayString = 0U;
    constexpr static std::uint8_t NtDrawText = 0U;
    constexpr static std::uint8_t NtEnableLastKnownGood = 0U;
    constexpr static std::uint8_t NtEnumerateBootEntries = 0U;
    constexpr static std::uint8_t NtEnumerateDriverEntries = 0U;
    constexpr static std::uint8_t NtEnumerateSystemEnvironmentValuesEx = 0U;
    constexpr static std::uint8_t NtEnumerateTransactionObject = 1U;
    constexpr static std::uint8_t NtExtendSection = 0U;
    constexpr static std::uint8_t NtFilterBootOption = 1U;
    constexpr static std::uint8_t NtFilterToken = 2U;
    constexpr static std::uint8_t NtFilterTokenEx = 10U;
    constexpr static std::uint8_t NtFlushBuffersFileEx = 1U;
    constexpr static std::uint8_t NtFlushInstallUILanguage = 0U;
    constexpr static std::uint8_t NtFlushInstructionCache = 0U;
    constexpr static std::uint8_t NtFlushKey = 0U;
    constexpr static std::uint8_t NtFlushProcessWriteBuffers = 0U;
    constexpr static std::uint8_t NtFlushVirtualMemory = 0U;
    constexpr static std::uint8_t NtFlushWriteBuffer = 0U;
    constexpr static std::uint8_t NtFreeUserPhysicalPages = 0U;
    constexpr static std::uint8_t NtFreezeRegistry = 0U;
    constexpr static std::uint8_t NtFreezeTransactions = 0U;
    constexpr static std::uint8_t NtGetCachedSigningLevel = 2U;
    constexpr static std::uint8_t NtGetCompleteWnfStateSubscription = 2U;
    constexpr static std::uint8_t NtGetContextThread = 0U;
    constexpr static std::uint8_t NtGetCurrentProcessorNumber = 0U;
    constexpr static std::uint8_t NtGetCurrentProcessorNumberEx = 0U;
    constexpr static std::uint8_t NtGetDevicePowerState = 0U;
    constexpr static std::uint8_t NtGetMUIRegistryInfo = 0U;
    constexpr static std::uint8_t NtGetNextProcess = 1U;
    constexpr static std::uint8_t NtGetNextThread = 2U;
    constexpr static std::uint8_t NtGetNlsSectionPtr = 1U;
    constexpr static std::uint8_t NtGetNotificationResourceManager = 3U;
    constexpr static std::uint8_t NtGetWriteWatch = 3U;
    constexpr static std::uint8_t NtImpersonateAnonymousToken = 0U;
    constexpr static std::uint8_t NtImpersonateThread = 0U;
    constexpr static std::uint8_t NtInitializeEnclave = 1U;
    constexpr static std::uint8_t NtInitializeNlsFiles = 0U;
    constexpr static std::uint8_t NtInitializeRegistry = 0U;
    constexpr static std::uint8_t NtInitiatePowerAction = 0U;
    constexpr static std::uint8_t NtIsSystemResumeAutomatic = 0U;
    constexpr static std::uint8_t NtIsUILanguageComitted = 0U;
    constexpr static std::uint8_t NtListenPort = 0U;
    constexpr static std::uint8_t NtLoadDriver = 0U;
    constexpr static std::uint8_t NtLoadEnclaveData = 5U;
    constexpr static std::uint8_t NtLoadKey = 0U;
    constexpr static std::uint8_t NtLoadKey2 = 0U;
    constexpr static std::uint8_t NtLoadKey3 = 4U;
    constexpr static std::uint8_t NtLoadKeyEx = 4U;
    constexpr static std::uint8_t NtLockFile = 6U;
    constexpr static std::uint8_t NtLockProductActivationKeys = 0U;
    constexpr static std::uint8_t NtLockRegistryKey = 0U;
    constexpr static std::uint8_t NtLockVirtualMemory = 0U;
    constexpr static std::uint8_t NtMakePermanentObject = 0U;
    constexpr static std::uint8_t NtMakeTemporaryObject = 0U;
    constexpr static std::uint8_t NtManageHotPatch = 0U;
    constexpr static std::uint8_t NtManagePartition = 1U;
    constexpr static std::uint8_t NtManageWobTicket = 0U;
    constexpr static std::uint8_t NtMapCMFModule = 2U;
    constexpr static std::uint8_t NtMapUserPhysicalPages = 0U;
    constexpr static std::uint8_t NtMapViewOfSectionEx = 5U;
    constexpr static std::uint8_t NtModifyBootEntry = 0U;
    constexpr static std::uint8_t NtModifyDriverEntry = 0U;
    constexpr static std::uint8_t NtNotifyChangeDirectoryFile = 5U;
    constexpr static std::uint8_t NtNotifyChangeDirectoryFileEx = 6U;
    constexpr static std::uint8_t NtNotifyChangeKey = 6U;
    constexpr static std::uint8_t NtNotifyChangeMultipleKeys = 8U;
    constexpr static std::uint8_t NtNotifyChangeSession = 4U;
    constexpr static std::uint8_t NtOpenCpuPartition = 0U;
    constexpr static std::uint8_t NtOpenEnlistment = 1U;
    constexpr static std::uint8_t NtOpenEventPair = 0U;
    constexpr static std::uint8_t NtOpenIoCompletion = 0U;
    constexpr static std::uint8_t NtOpenJobObject = 0U;
    constexpr static std::uint8_t NtOpenKeyEx = 0U;
    constexpr static std::uint8_t NtOpenKeyTransacted = 0U;
    constexpr static std::uint8_t NtOpenKeyTransactedEx = 1U;
    constexpr static std::uint8_t NtOpenKeyedEvent = 0U;
    constexpr static std::uint8_t NtOpenMutant = 0U;
    constexpr static std::uint8_t NtOpenObjectAuditAlarm = 8U;
    constexpr static std::uint8_t NtOpenPartition = 0U;
    constexpr static std::uint8_t NtOpenPrivateNamespace = 0U;
    constexpr static std::uint8_t NtOpenProcessToken = 0U;
    constexpr static std::uint8_t NtOpenRegistryTransaction = 0U;
    constexpr static std::uint8_t NtOpenResourceManager = 1U;
    constexpr static std::uint8_t NtOpenSemaphore = 0U;
    constexpr static std::uint8_t NtOpenSession = 0U;
    constexpr static std::uint8_t NtOpenSymbolicLinkObject = 0U;
    constexpr static std::uint8_t NtOpenThread = 0U;
    constexpr static std::uint8_t NtOpenTimer = 0U;
    constexpr static std::uint8_t NtOpenTransaction = 1U;
    constexpr static std::uint8_t NtOpenTransactionManager = 2U;
    constexpr static std::uint8_t NtPlugPlayControl = 0U;
    constexpr static std::uint8_t NtPrePrepareComplete = 0U;
    constexpr static std::uint8_t NtPrePrepareEnlistment = 0U;
    constexpr static std::uint8_t NtPrepareComplete = 0U;
    constexpr static std::uint8_t NtPrepareEnlistment = 0U;
    constexpr static std::uint8_t NtPrivilegeCheck = 0U;
    constexpr static std::uint8_t NtPrivilegeObjectAuditAlarm = 2U;
    constexpr static std::uint8_t NtPrivilegedServiceAuditAlarm = 1U;
    constexpr static std::uint8_t NtPropagationComplete = 0U;
    constexpr static std::uint8_t NtPropagationFailed = 0U;
    constexpr static std::uint8_t NtPssCaptureVaSpaceBulk = 1U;
    constexpr static std::uint8_t NtPulseEvent = 0U;
    constexpr static std::uint8_t NtQueryAuxiliaryCounterFrequency = 0U;
    constexpr static std::uint8_t NtQueryBootEntryOrder = 0U;
    constexpr static std::uint8_t NtQueryBootOptions = 0U;
    constexpr static std::uint8_t NtQueryDebugFilterState = 0U;
    constexpr static std::uint8_t NtQueryDirectoryFileEx = 6U;
    constexpr static std::uint8_t NtQueryDirectoryObject = 3U;
    constexpr static std::uint8_t NtQueryDriverEntryOrder = 0U;
    constexpr static std::uint8_t NtQueryEaFile = 5U;
    constexpr static std::uint8_t NtQueryFullAttributesFile = 0U;
    constexpr static std::uint8_t NtQueryInformationAtom = 1U;
    constexpr static std::uint8_t NtQueryInformationByName = 1U;
    constexpr static std::uint8_t NtQueryInformationCpuPartition = 1U;
    constexpr static std::uint8_t NtQueryInformationEnlistment = 1U;
    constexpr static std::uint8_t NtQueryInformationJobObject = 1U;
    constexpr static std::uint8_t NtQueryInformationPort = 1U;
    constexpr static std::uint8_t NtQueryInformationResourceManager = 1U;
    constexpr static std::uint8_t NtQueryInformationTransaction = 1U;
    constexpr static std::uint8_t NtQueryInformationTransactionManager = 1U;
    constexpr static std::uint8_t NtQueryInformationWorkerFactory = 1U;
    constexpr static std::uint8_t NtQueryInstallUILanguage = 0U;
    constexpr static std::uint8_t NtQueryIntervalProfile = 0U;
    constexpr static std::uint8_t NtQueryIoCompletion = 1U;
    constexpr static std::uint8_t NtQueryIoRingCapabilities = 0U;
    constexpr static std::uint8_t NtQueryLicenseValue = 1U;
    constexpr static std::uint8_t NtQueryMultipleValueKey = 2U;
    constexpr static std::uint8_t NtQueryMutant = 1U;
    constexpr static std::uint8_t NtQueryOpenSubKeys = 0U;
    constexpr static std::uint8_t NtQueryOpenSubKeysEx = 0U;
    constexpr static std::uint8_t NtQueryPortInformationProcess = 0U;
    constexpr static std::uint8_t NtQueryQuotaInformationFile = 5U;
    constexpr static std::uint8_t NtQuerySecurityAttributesToken = 2U;
    constexpr static std::uint8_t NtQuerySecurityObject = 1U;
    constexpr static std::uint8_t NtQuerySecurityPolicy = 2U;
    constexpr static std::uint8_t NtQuerySemaphore = 1U;
    constexpr static std::uint8_t NtQuerySymbolicLinkObject = 0U;
    constexpr static std::uint8_t NtQuerySystemEnvironmentValue = 0U;
    constexpr static std::uint8_t NtQuerySystemEnvironmentValueEx = 1U;
    constexpr static std::uint8_t NtQuerySystemInformationEx = 2U;
    constexpr static std::uint8_t NtQueryTimerResolution = 0U;
    constexpr static std::uint8_t NtQueryWnfStateData = 2U;
    constexpr static std::uint8_t NtQueryWnfStateNameInformation = 1U;
    constexpr static std::uint8_t NtQueueApcThreadEx = 2U;
    constexpr static std::uint8_t NtQueueApcThreadEx2 = 3U;
    constexpr static std::uint8_t NtRaiseException = 0U;
    constexpr static std::uint8_t NtRaiseHardError = 2U;
    constexpr static std::uint8_t NtReadOnlyEnlistment = 0U;
    constexpr static std::uint8_t NtReadVirtualMemoryEx = 2U;
    constexpr static std::uint8_t NtRecoverEnlistment = 0U;
    constexpr static std::uint8_t NtRecoverResourceManager = 0U;
    constexpr static std::uint8_t NtRecoverTransactionManager = 0U;
    constexpr static std::uint8_t NtRegisterProtocolAddressInformation = 1U;
    constexpr static std::uint8_t NtRegisterThreadTerminatePort = 0U;
    constexpr static std::uint8_t NtReleaseKeyedEvent = 0U;
    constexpr static std::uint8_t NtReleaseWorkerFactoryWorker = 0U;
    constexpr static std::uint8_t NtRemoveIoCompletionEx = 2U;
    constexpr static std::uint8_t NtRemoveProcessDebug = 0U;
    constexpr static std::uint8_t NtRenameKey = 0U;
    constexpr static std::uint8_t NtRenameTransactionManager = 0U;
    constexpr static std::uint8_t NtReplaceKey = 0U;
    constexpr static std::uint8_t NtReplacePartitionUnit = 0U;
    constexpr static std::uint8_t NtReplyWaitReplyPort = 0U;
    constexpr static std::uint8_t NtRequestPort = 0U;
    constexpr static std::uint8_t NtResetEvent = 0U;
    constexpr static std::uint8_t NtResetWriteWatch = 0U;
    constexpr static std::uint8_t NtRestoreKey = 0U;
    constexpr static std::uint8_t NtResumeProcess = 0U;
    constexpr static std::uint8_t NtRevertContainerImpersonation = 0U;
    constexpr static std::uint8_t NtRollbackComplete = 0U;
    constexpr static std::uint8_t NtRollbackEnlistment = 0U;
    constexpr static std::uint8_t NtRollbackRegistryTransaction = 0U;
    constexpr static std::uint8_t NtRollbackTransaction = 0U;
    constexpr static std::uint8_t NtRollforwardTransactionManager = 0U;
    constexpr static std::uint8_t NtSaveKey = 0U;
    constexpr static std::uint8_t NtSaveKeyEx = 0U;
    constexpr static std::uint8_t NtSaveMergedKeys = 0U;
    constexpr static std::uint8_t NtSecureConnectPort = 5U;
    constexpr static std::uint8_t NtSerializeBoot = 0U;
    constexpr static std::uint8_t NtSetBootEntryOrder = 0U;
    constexpr static std::uint8_t NtSetBootOptions = 0U;
    constexpr static std::uint8_t NtSetCachedSigningLevel = 1U;
    constexpr static std::uint8_t NtSetCachedSigningLevel2 = 2U;
    constexpr static std::uint8_t NtSetContextThread = 0U;
    constexpr static std::uint8_t NtSetDebugFilterState = 0U;
    constexpr static std::uint8_t NtSetDefaultHardErrorPort = 0U;
    constexpr static std::uint8_t NtSetDefaultLocale = 0U;
    constexpr static std::uint8_t NtSetDefaultUILanguage = 0U;
    constexpr static std::uint8_t NtSetDriverEntryOrder = 0U;
    constexpr static std::uint8_t NtSetEaFile = 0U;
    constexpr static std::uint8_t NtSetEventEx = 0U;
    constexpr static std::uint8_t NtSetHighEventPair = 0U;
    constexpr static std::uint8_t NtSetHighWaitLowEventPair = 0U;
    constexpr static std::uint8_t NtSetIRTimer = 0U;
    constexpr static std::uint8_t NtSetInformationCpuPartition = 3U;
    constexpr static std::uint8_t NtSetInformationDebugObject = 1U;
    constexpr static std::uint8_t NtSetInformationEnlistment = 0U;
    constexpr static std::uint8_t NtSetInformationIoRing = 0U;
    constexpr static std::uint8_t NtSetInformationJobObject = 0U;
    constexpr static std::uint8_t NtSetInformationKey = 0U;
    constexpr static std::uint8_t NtSetInformationResourceManager = 0U;
    constexpr static std::uint8_t NtSetInformationSymbolicLink = 0U;
    constexpr static std::uint8_t NtSetInformationToken = 0U;
    constexpr static std::uint8_t NtSetInformationTransaction = 0U;
    constexpr static std::uint8_t NtSetInformationTransactionManager = 0U;
    constexpr static std::uint8_t NtSetInformationVirtualMemory = 2U;
    constexpr static std::uint8_t NtSetInformationWorkerFactory = 0U;
    constexpr static std::uint8_t NtSetIntervalProfile = 0U;
    constexpr static std::uint8_t NtSetIoCompletion = 1U;
    constexpr static std::uint8_t NtSetIoCompletionEx = 2U;
    constexpr static std::uint8_t NtSetLdtEntries = 2U;
    constexpr static std::uint8_t NtSetLowEventPair = 0U;
    constexpr static std::uint8_t NtSetLowWaitHighEventPair = 0U;
    constexpr static std::uint8_t NtSetQuotaInformationFile = 0U;
    constexpr static std::uint8_t NtSetSecurityObject = 0U;
    constexpr static std::uint8_t NtSetSystemEnvironmentValue = 0U;
    constexpr static std::uint8_t NtSetSystemEnvironmentValueEx = 1U;
    constexpr static std::uint8_t NtSetSystemInformation = 0U;
    constexpr static std::uint8_t NtSetSystemPowerState = 0U;
    constexpr static std::uint8_t NtSetSystemTime = 0U;
    constexpr static std::uint8_t NtSetThreadExecutionState = 0U;
    constexpr static std::uint8_t NtSetTimer2 = 0U;
    constexpr static std::uint8_t NtSetTimerEx = 0U;
    constexpr static std::uint8_t NtSetTimerResolution = 0U;
    constexpr static std::uint8_t NtSetUuidSeed = 0U;
    constexpr static std::uint8_t NtSetVolumeInformationFile = 1U;
    constexpr static std::uint8_t NtSetWnfProcessNotificationEvent = 0U;
    constexpr static std::uint8_t NtShutdownSystem = 0U;
    constexpr static std::uint8_t NtShutdownWorkerFactory = 0U;
    constexpr static std::uint8_t NtSignalAndWaitForSingleObject = 0U;
    constexpr static std::uint8_t NtSinglePhaseReject = 0U;
    constexpr static std::uint8_t NtStartProfile = 0U;
    constexpr static std::uint8_t NtStopProfile = 0U;
    constexpr static std::uint8_t NtSubmitIoRing = 0U;
    constexpr static std::uint8_t NtSubscribeWnfStateChange = 0U;
    constexpr static std::uint8_t NtSuspendProcess = 0U;
    constexpr static std::uint8_t NtSuspendThread = 0U;
    constexpr static std::uint8_t NtSystemDebugControl = 2U;
    constexpr static std::uint8_t NtTerminateEnclave = 0U;
    constexpr static std::uint8_t NtTerminateJobObject = 0U;
    constexpr static std::uint8_t NtTestAlert = 0U;
    constexpr static std::uint8_t NtThawRegistry = 0U;
    constexpr static std::uint8_t NtThawTransactions = 0U;
    constexpr static std::uint8_t NtTraceControl = 2U;
    constexpr static std::uint8_t NtTranslateFilePath = 0U;
    constexpr static std::uint8_t NtUmsThreadYield = 0U;
    constexpr static std::uint8_t NtUnloadDriver = 0U;
    constexpr static std::uint8_t NtUnloadKey = 0U;
    constexpr static std::uint8_t NtUnloadKey2 = 0U;
    constexpr static std::uint8_t NtUnloadKeyEx = 0U;
    constexpr static std::uint8_t NtUnlockFile = 1U;
    constexpr static std::uint8_t NtUnlockVirtualMemory = 0U;
    constexpr static std::uint8_t NtUnmapViewOfSectionEx = 0U;
    constexpr static std::uint8_t NtUnsubscribeWnfStateChange = 0U;
    constexpr static std::uint8_t NtUpdateWnfStateData = 3U;
    constexpr static std::uint8_t NtVdmControl = 0U;
    constexpr static std::uint8_t NtWaitForAlertByThreadId = 0U;
    constexpr static std::uint8_t NtWaitForDebugEvent = 0U;
    constexpr static std::uint8_t NtWaitForKeyedEvent = 0U;
    constexpr static std::uint8_t NtWaitForWorkViaWorkerFactory = 1U;
    constexpr static std::uint8_t NtWaitHighEventPair = 0U;
    constexpr static std::uint8_t NtWaitLowEventPair = 0U;
};

/// @brief Reference W32pServiceTable SSNs for Build 10.0.26340.10032 x64 (1501 entries).
struct Win32kSsn
{
    constexpr static std::uint32_t NtUserGetThreadState = 0x1000U;
    constexpr static std::uint32_t NtUserPeekMessage = 0x1001U;
    constexpr static std::uint32_t NtUserGetKeyState = 0x1002U;
    constexpr static std::uint32_t NtUserInvalidateRect = 0x1003U;
    constexpr static std::uint32_t NtUserGetMessage = 0x1004U;
    constexpr static std::uint32_t NtUserMessageCall = 0x1005U;
    constexpr static std::uint32_t NtGdiBitBlt = 0x1006U;
    constexpr static std::uint32_t NtGdiGetCharSet = 0x1007U;
    constexpr static std::uint32_t NtUserGetDC = 0x1008U;
    constexpr static std::uint32_t NtGdiSelectBitmap = 0x1009U;
    constexpr static std::uint32_t NtUserWaitMessage = 0x100AU;
    constexpr static std::uint32_t NtUserTranslateMessage = 0x100BU;
    constexpr static std::uint32_t NtUserGetProp = 0x100CU;
    constexpr static std::uint32_t NtUserPostMessage = 0x100DU;
    constexpr static std::uint32_t NtUserQueryWindow = 0x100EU;
    constexpr static std::uint32_t NtUserTranslateAccelerator = 0x100FU;
    constexpr static std::uint32_t NtGdiFlush = 0x1010U;
    constexpr static std::uint32_t NtUserRedrawWindow = 0x1011U;
    constexpr static std::uint32_t NtUserWindowFromPoint = 0x1012U;
    constexpr static std::uint32_t NtUserCallMsgFilter = 0x1013U;
    constexpr static std::uint32_t NtUserValidateTimerCallback = 0x1014U;
    constexpr static std::uint32_t NtUserBeginPaint = 0x1015U;
    constexpr static std::uint32_t NtUserSetTimer = 0x1016U;
    constexpr static std::uint32_t NtUserEndPaint = 0x1017U;
    constexpr static std::uint32_t NtUserSetCursor = 0x1018U;
    constexpr static std::uint32_t NtUserKillTimer = 0x1019U;
    constexpr static std::uint32_t NtUserBuildHwndList = 0x101AU;
    constexpr static std::uint32_t NtUserSelectPalette = 0x101BU;
    constexpr static std::uint32_t NtUserCallNextHookEx = 0x101CU;
    constexpr static std::uint32_t NtUserHideCaret = 0x101DU;
    constexpr static std::uint32_t NtGdiIntersectClipRect = 0x101EU;
    constexpr static std::uint32_t NtUserGetProcessWindowStation = 0x101FU;
    constexpr static std::uint32_t NtGdiDeleteObjectApp = 0x1020U;
    constexpr static std::uint32_t NtUserSetWindowPos = 0x1021U;
    constexpr static std::uint32_t NtUserShowCaret = 0x1022U;
    constexpr static std::uint32_t NtUserEndDeferWindowPosEx = 0x1023U;
    constexpr static std::uint32_t NtUserVkKeyScanEx = 0x1024U;
    constexpr static std::uint32_t NtGdiSetDIBitsToDeviceInternal = 0x1025U;
    constexpr static std::uint32_t NtGdiGetRandomRgn = 0x1026U;
    constexpr static std::uint32_t NtUserCopyAcceleratorTable = 0x1027U;
    constexpr static std::uint32_t NtUserNotifyWinEvent = 0x1028U;
    constexpr static std::uint32_t NtGdiExtSelectClipRgn = 0x1029U;
    constexpr static std::uint32_t NtUserIsClipboardFormatAvailable = 0x102AU;
    constexpr static std::uint32_t NtUserSetScrollInfo = 0x102BU;
    constexpr static std::uint32_t NtGdiStretchBlt = 0x102CU;
    constexpr static std::uint32_t NtUserCreateCaret = 0x102DU;
    constexpr static std::uint32_t NtGdiRectVisible = 0x102EU;
    constexpr static std::uint32_t NtGdiCombineRgn = 0x102FU;
    constexpr static std::uint32_t NtGdiGetDCObject = 0x1030U;
    constexpr static std::uint32_t NtUserDispatchMessage = 0x1031U;
    constexpr static std::uint32_t NtUserRegisterWindowMessage = 0x1032U;
    constexpr static std::uint32_t NtGdiExtTextOutW = 0x1033U;
    constexpr static std::uint32_t NtGdiSelectFont = 0x1034U;
    constexpr static std::uint32_t NtGdiRestoreDC = 0x1035U;
    constexpr static std::uint32_t NtGdiSaveDC = 0x1036U;
    constexpr static std::uint32_t NtUserGetForegroundWindow = 0x1037U;
    constexpr static std::uint32_t NtUserShowScrollBar = 0x1038U;
    constexpr static std::uint32_t NtUserFindExistingCursorIcon = 0x1039U;
    constexpr static std::uint32_t NtGdiGetDCDword = 0x103AU;
    constexpr static std::uint32_t NtGdiGetRegionData = 0x103BU;
    constexpr static std::uint32_t NtGdiLineTo = 0x103CU;
    constexpr static std::uint32_t NtUserSystemParametersInfo = 0x103DU;
    constexpr static std::uint32_t NtGdiGetAppClipBox = 0x103EU;
    constexpr static std::uint32_t NtUserGetAsyncKeyState = 0x103FU;
    constexpr static std::uint32_t NtUserGetCPD = 0x1040U;
    constexpr static std::uint32_t NtUserRemoveProp = 0x1041U;
    constexpr static std::uint32_t NtGdiDoPalette = 0x1042U;
    constexpr static std::uint32_t NtGdiPolyPolyDraw = 0x1043U;
    constexpr static std::uint32_t NtUserSetCapture = 0x1044U;
    constexpr static std::uint32_t NtUserEnumDisplayMonitors = 0x1045U;
    constexpr static std::uint32_t NtGdiCreateCompatibleBitmap = 0x1046U;
    constexpr static std::uint32_t NtUserSetProp = 0x1047U;
    constexpr static std::uint32_t NtGdiGetTextCharsetInfo = 0x1048U;
    constexpr static std::uint32_t NtUserSBGetParms = 0x1049U;
    constexpr static std::uint32_t NtUserGetIconInfo = 0x104AU;
    constexpr static std::uint32_t NtUserExcludeUpdateRgn = 0x104BU;
    constexpr static std::uint32_t NtUserSetFocus = 0x104CU;
    constexpr static std::uint32_t NtGdiExtGetObjectW = 0x104DU;
    constexpr static std::uint32_t NtUserGetUpdateRect = 0x104EU;
    constexpr static std::uint32_t NtGdiCreateCompatibleDC = 0x104FU;
    constexpr static std::uint32_t NtUserGetClipboardSequenceNumber = 0x1050U;
    constexpr static std::uint32_t NtGdiCreatePen = 0x1051U;
    constexpr static std::uint32_t NtUserShowWindow = 0x1052U;
    constexpr static std::uint32_t NtUserGetKeyboardLayoutList = 0x1053U;
    constexpr static std::uint32_t NtGdiPatBlt = 0x1054U;
    constexpr static std::uint32_t NtUserMapVirtualKeyEx = 0x1055U;
    constexpr static std::uint32_t NtUserSetWindowLong = 0x1056U;
    constexpr static std::uint32_t NtGdiHfontCreate = 0x1057U;
    constexpr static std::uint32_t NtUserMoveWindow = 0x1058U;
    constexpr static std::uint32_t NtUserPostThreadMessage = 0x1059U;
    constexpr static std::uint32_t NtUserDrawIconEx = 0x105AU;
    constexpr static std::uint32_t NtUserGetSystemMenu = 0x105BU;
    constexpr static std::uint32_t NtGdiDrawStream = 0x105CU;
    constexpr static std::uint32_t NtUserInternalGetWindowText = 0x105DU;
    constexpr static std::uint32_t NtUserGetWindowDC = 0x105EU;
    constexpr static std::uint32_t NtGdiInvertRgn = 0x105FU;
    constexpr static std::uint32_t NtGdiGetRgnBox = 0x1060U;
    constexpr static std::uint32_t NtGdiGetAndSetDCDword = 0x1061U;
    constexpr static std::uint32_t NtGdiMaskBlt = 0x1062U;
    constexpr static std::uint32_t NtGdiGetWidthTable = 0x1063U;
    constexpr static std::uint32_t NtUserScrollDC = 0x1064U;
    constexpr static std::uint32_t NtUserGetObjectInformation = 0x1065U;
    constexpr static std::uint32_t NtGdiCreateBitmap = 0x1066U;
    constexpr static std::uint32_t NtUserFindWindowEx = 0x1067U;
    constexpr static std::uint32_t NtGdiPolyPatBlt = 0x1068U;
    constexpr static std::uint32_t NtUserUnhookWindowsHookEx = 0x1069U;
    constexpr static std::uint32_t NtGdiGetNearestColor = 0x106AU;
    constexpr static std::uint32_t NtGdiTransformPoints = 0x106BU;
    constexpr static std::uint32_t NtGdiGetDCPoint = 0x106CU;
    constexpr static std::uint32_t NtGdiCreateDIBBrush = 0x106DU;
    constexpr static std::uint32_t NtGdiGetTextMetricsW = 0x106EU;
    constexpr static std::uint32_t NtUserCreateWindowEx = 0x106FU;
    constexpr static std::uint32_t NtUserSetParent = 0x1070U;
    constexpr static std::uint32_t NtUserGetKeyboardState = 0x1071U;
    constexpr static std::uint32_t NtUserToUnicodeEx = 0x1072U;
    constexpr static std::uint32_t NtUserGetControlBrush = 0x1073U;
    constexpr static std::uint32_t NtUserGetClassName = 0x1074U;
    constexpr static std::uint32_t NtGdiAlphaBlend = 0x1075U;
    constexpr static std::uint32_t NtGdiOffsetRgn = 0x1076U;
    constexpr static std::uint32_t NtUserDefSetText = 0x1077U;
    constexpr static std::uint32_t NtGdiGetTextFaceW = 0x1078U;
    constexpr static std::uint32_t NtGdiStretchDIBitsInternal = 0x1079U;
    constexpr static std::uint32_t NtUserSendInput = 0x107AU;
    constexpr static std::uint32_t NtUserGetThreadDesktop = 0x107BU;
    constexpr static std::uint32_t NtGdiCreateRectRgn = 0x107CU;
    constexpr static std::uint32_t NtGdiGetDIBitsInternal = 0x107DU;
    constexpr static std::uint32_t NtUserGetUpdateRgn = 0x107EU;
    constexpr static std::uint32_t NtGdiDeleteClientObj = 0x107FU;
    constexpr static std::uint32_t NtUserGetIconSize = 0x1080U;
    constexpr static std::uint32_t NtUserFillWindow = 0x1081U;
    constexpr static std::uint32_t NtGdiExtCreateRegion = 0x1082U;
    constexpr static std::uint32_t NtGdiComputeXformCoefficients = 0x1083U;
    constexpr static std::uint32_t NtUserSetWindowsHookEx = 0x1084U;
    constexpr static std::uint32_t NtUserNotifyProcessCreate = 0x1085U;
    constexpr static std::uint32_t NtGdiUnrealizeObject = 0x1086U;
    constexpr static std::uint32_t NtUserGetTitleBarInfo = 0x1087U;
    constexpr static std::uint32_t NtGdiRectangle = 0x1088U;
    constexpr static std::uint32_t NtUserSetThreadDesktop = 0x1089U;
    constexpr static std::uint32_t NtUserGetDCEx = 0x108AU;
    constexpr static std::uint32_t NtUserGetScrollBarInfo = 0x108BU;
    constexpr static std::uint32_t NtGdiGetTextExtent = 0x108CU;
    constexpr static std::uint32_t NtUserSetWindowFNID = 0x108DU;
    constexpr static std::uint32_t NtGdiSetLayout = 0x108EU;
    constexpr static std::uint32_t NtUserCalcMenuBar = 0x108FU;
    constexpr static std::uint32_t NtUserThunkedMenuItemInfo = 0x1090U;
    constexpr static std::uint32_t NtGdiExcludeClipRect = 0x1091U;
    constexpr static std::uint32_t NtGdiCreateDIBSection = 0x1092U;
    constexpr static std::uint32_t NtGdiGetDCforBitmap = 0x1093U;
    constexpr static std::uint32_t NtUserDestroyCursor = 0x1094U;
    constexpr static std::uint32_t NtUserDestroyWindow = 0x1095U;
    constexpr static std::uint32_t NtGdiCreateDIBitmapInternal = 0x1096U;
    constexpr static std::uint32_t NtUserOpenWindowStation = 0x1097U;
    constexpr static std::uint32_t NtUserSetCursorIconData = 0x1098U;
    constexpr static std::uint32_t NtUserCloseDesktop = 0x1099U;
    constexpr static std::uint32_t NtUserOpenDesktop = 0x109AU;
    constexpr static std::uint32_t NtUserSetProcessWindowStation = 0x109BU;
    constexpr static std::uint32_t NtUserGetAtomName = 0x109CU;
    constexpr static std::uint32_t NtGdiExtCreatePen = 0x109DU;
    constexpr static std::uint32_t NtGdiCreatePaletteInternal = 0x109EU;
    constexpr static std::uint32_t NtGdiSetBrushOrg = 0x109FU;
    constexpr static std::uint32_t NtUserBuildNameList = 0x10A0U;
    constexpr static std::uint32_t NtGdiSetPixel = 0x10A1U;
    constexpr static std::uint32_t NtUserRegisterClassExWOW = 0x10A2U;
    constexpr static std::uint32_t NtGdiCreatePatternBrushInternal = 0x10A3U;
    constexpr static std::uint32_t NtUserGetAncestor = 0x10A4U;
    constexpr static std::uint32_t NtGdiGetOutlineTextMetricsInternalW = 0x10A5U;
    constexpr static std::uint32_t NtGdiSetBitmapBits = 0x10A6U;
    constexpr static std::uint32_t NtUserCloseWindowStation = 0x10A7U;
    constexpr static std::uint32_t NtUserGetDoubleClickTime = 0x10A8U;
    constexpr static std::uint32_t NtUserEnableScrollBar = 0x10A9U;
    constexpr static std::uint32_t NtGdiCreateSolidBrush = 0x10AAU;
    constexpr static std::uint32_t NtUserGetClassInfoEx = 0x10ABU;
    constexpr static std::uint32_t NtGdiCreateClientObj = 0x10ACU;
    constexpr static std::uint32_t NtUserUnregisterClass = 0x10ADU;
    constexpr static std::uint32_t NtUserDeleteMenu = 0x10AEU;
    constexpr static std::uint32_t NtGdiRectInRegion = 0x10AFU;
    constexpr static std::uint32_t NtUserScrollWindowEx = 0x10B0U;
    constexpr static std::uint32_t NtGdiGetPixel = 0x10B1U;
    constexpr static std::uint32_t NtUserSetClassLong = 0x10B2U;
    constexpr static std::uint32_t NtUserGetMenuBarInfo = 0x10B3U;
    constexpr static std::uint32_t NtGdiGetNearestPaletteIndex = 0x10B4U;
    constexpr static std::uint32_t NtGdiGetCharWidthW = 0x10B5U;
    constexpr static std::uint32_t NtUserInvalidateRgn = 0x10B6U;
    constexpr static std::uint32_t NtUserGetClipboardOwner = 0x10B7U;
    constexpr static std::uint32_t NtUserSetWindowRgn = 0x10B8U;
    constexpr static std::uint32_t NtUserBitBltSysBmp = 0x10B9U;
    constexpr static std::uint32_t NtGdiGetCharWidthInfo = 0x10BAU;
    constexpr static std::uint32_t NtUserValidateRect = 0x10BBU;
    constexpr static std::uint32_t NtUserCloseClipboard = 0x10BCU;
    constexpr static std::uint32_t NtUserOpenClipboard = 0x10BDU;
    constexpr static std::uint32_t NtUserSetClipboardData = 0x10BEU;
    constexpr static std::uint32_t NtUserEnableMenuItem = 0x10BFU;
    constexpr static std::uint32_t NtUserAlterWindowStyle = 0x10C0U;
    constexpr static std::uint32_t NtGdiFillRgn = 0x10C1U;
    constexpr static std::uint32_t NtUserGetWindowPlacement = 0x10C2U;
    constexpr static std::uint32_t NtGdiModifyWorldTransform = 0x10C3U;
    constexpr static std::uint32_t NtGdiGetFontData = 0x10C4U;
    constexpr static std::uint32_t NtUserGetOpenClipboardWindow = 0x10C5U;
    constexpr static std::uint32_t NtUserSetThreadState = 0x10C6U;
    constexpr static std::uint32_t NtGdiOpenDCW = 0x10C7U;
    constexpr static std::uint32_t NtUserTrackMouseEvent = 0x10C8U;
    constexpr static std::uint32_t NtGdiGetTransform = 0x10C9U;
    constexpr static std::uint32_t NtUserDestroyMenu = 0x10CAU;
    constexpr static std::uint32_t NtGdiGetBitmapBits = 0x10CBU;
    constexpr static std::uint32_t NtUserConsoleControl = 0x10CCU;
    constexpr static std::uint32_t NtUserSetActiveWindow = 0x10CDU;
    constexpr static std::uint32_t NtUserSetInformationThread = 0x10CEU;
    constexpr static std::uint32_t NtUserSetWindowPlacement = 0x10CFU;
    constexpr static std::uint32_t NtUserGetControlColor = 0x10D0U;
    constexpr static std::uint32_t NtGdiSetMetaRgn = 0x10D1U;
    constexpr static std::uint32_t NtGdiSetMiterLimit = 0x10D2U;
    constexpr static std::uint32_t NtGdiSetVirtualResolution = 0x10D3U;
    constexpr static std::uint32_t NtGdiGetRasterizerCaps = 0x10D4U;
    constexpr static std::uint32_t NtUserSetWindowWord = 0x10D5U;
    constexpr static std::uint32_t NtUserGetClipboardFormatName = 0x10D6U;
    constexpr static std::uint32_t NtUserRealInternalGetMessage = 0x10D7U;
    constexpr static std::uint32_t NtUserCreateLocalMemHandle = 0x10D8U;
    constexpr static std::uint32_t NtUserAttachThreadInput = 0x10D9U;
    constexpr static std::uint32_t NtGdiCreateHalftonePalette = 0x10DAU;
    constexpr static std::uint32_t NtUserPaintMenuBar = 0x10DBU;
    constexpr static std::uint32_t NtUserSetKeyboardState = 0x10DCU;
    constexpr static std::uint32_t NtGdiCombineTransform = 0x10DDU;
    constexpr static std::uint32_t NtUserCreateAcceleratorTable = 0x10DEU;
    constexpr static std::uint32_t NtUserGetCursorFrameInfo = 0x10DFU;
    constexpr static std::uint32_t NtUserGetCaretBlinkTime = 0x10E0U;
    constexpr static std::uint32_t NtGdiQueryFontAssocInfo = 0x10E1U;
    constexpr static std::uint32_t NtUserProcessConnect = 0x10E2U;
    constexpr static std::uint32_t NtUserEnumDisplayDevices = 0x10E3U;
    constexpr static std::uint32_t NtUserEmptyClipboard = 0x10E4U;
    constexpr static std::uint32_t NtUserGetClipboardData = 0x10E5U;
    constexpr static std::uint32_t NtUserRemoveMenu = 0x10E6U;
    constexpr static std::uint32_t NtGdiSetBoundsRect = 0x10E7U;
    constexpr static std::uint32_t NtGdiGetBitmapDimension = 0x10E8U;
    constexpr static std::uint32_t NtUserConvertMemHandle = 0x10E9U;
    constexpr static std::uint32_t NtUserDestroyAcceleratorTable = 0x10EAU;
    constexpr static std::uint32_t NtUserGetGUIThreadInfo = 0x10EBU;
    constexpr static std::uint32_t NtGdiCloseFigure = 0x10ECU;
    constexpr static std::uint32_t NtUserSetWindowsHookAW = 0x10EDU;
    constexpr static std::uint32_t NtUserSetMenuDefaultItem = 0x10EEU;
    constexpr static std::uint32_t NtUserCheckMenuItem = 0x10EFU;
    constexpr static std::uint32_t NtUserSetWinEventHook = 0x10F0U;
    constexpr static std::uint32_t NtUserUnhookWinEvent = 0x10F1U;
    constexpr static std::uint32_t NtUserLockWindowUpdate = 0x10F2U;
    constexpr static std::uint32_t NtUserSetSystemMenu = 0x10F3U;
    constexpr static std::uint32_t NtUserThunkedMenuInfo = 0x10F4U;
    constexpr static std::uint32_t NtGdiBeginPath = 0x10F5U;
    constexpr static std::uint32_t NtGdiEndPath = 0x10F6U;
    constexpr static std::uint32_t NtGdiFillPath = 0x10F7U;
    constexpr static std::uint32_t NtUserDdeInitialize = 0x10F8U;
    constexpr static std::uint32_t NtUserModifyUserStartupInfoFlags = 0x10F9U;
    constexpr static std::uint32_t NtUserCountClipboardFormats = 0x10FAU;
    constexpr static std::uint32_t NtGdiAddFontMemResourceEx = 0x10FBU;
    constexpr static std::uint32_t NtGdiEqualRgn = 0x10FCU;
    constexpr static std::uint32_t NtGdiGetSystemPaletteUse = 0x10FDU;
    constexpr static std::uint32_t NtGdiRemoveFontMemResourceEx = 0x10FEU;
    constexpr static std::uint32_t NtUserEnumDisplaySettings = 0x10FFU;
    constexpr static std::uint32_t NtUserPaintDesktop = 0x1100U;
    constexpr static std::uint32_t NtGdiExtEscape = 0x1101U;
    constexpr static std::uint32_t NtGdiSetBitmapDimension = 0x1102U;
    constexpr static std::uint32_t NtGdiSetFontEnumeration = 0x1103U;
    constexpr static std::uint32_t NtUserChangeClipboardChain = 0x1104U;
    constexpr static std::uint32_t NtUserSetClipboardViewer = 0x1105U;
    constexpr static std::uint32_t NtUserShowWindowAsync = 0x1106U;
    constexpr static std::uint32_t NtGdiCreateColorSpace = 0x1107U;
    constexpr static std::uint32_t NtGdiDeleteColorSpace = 0x1108U;
    constexpr static std::uint32_t NtUserActivateKeyboardLayout = 0x1109U;
    constexpr static std::uint32_t NtBindCompositionSurface = 0x110AU;
    constexpr static std::uint32_t NtCloseCompositionInputSink = 0x110BU;
    constexpr static std::uint32_t NtCompositionSetDropTarget = 0x110CU;
    constexpr static std::uint32_t NtCompositorNotifyExitWindows = 0x110DU;
    constexpr static std::uint32_t NtConfigureInputSpace = 0x110EU;
    constexpr static std::uint32_t NtConfirmCompositionSurfaceIndependentFlipEntry = 0x110FU;
    constexpr static std::uint32_t NtCreateCompositionInputSink = 0x1110U;
    constexpr static std::uint32_t NtCreateCompositionSurfaceHandle = 0x1111U;
    constexpr static std::uint32_t NtCreateImplicitCompositionInputSink = 0x1112U;
    constexpr static std::uint32_t NtDCompositionAddCrossDeviceVisualChild = 0x1113U;
    constexpr static std::uint32_t NtDCompositionBeginFrame = 0x1114U;
    constexpr static std::uint32_t NtDCompositionBoostCompositorClock = 0x1115U;
    constexpr static std::uint32_t NtDCompositionCommitChannel = 0x1116U;
    constexpr static std::uint32_t NtDCompositionCommitSynchronizationObject = 0x1117U;
    constexpr static std::uint32_t NtDCompositionConfirmFrame = 0x1118U;
    constexpr static std::uint32_t NtDCompositionConnectPipe = 0x1119U;
    constexpr static std::uint32_t NtDCompositionCreateAndBindSharedSection = 0x111AU;
    constexpr static std::uint32_t NtDCompositionCreateBufferCollection = 0x111BU;
    constexpr static std::uint32_t NtDCompositionCreateChannel = 0x111CU;
    constexpr static std::uint32_t NtDCompositionCreateConnection = 0x111DU;
    constexpr static std::uint32_t NtDCompositionCreateSharedResourceHandle = 0x111EU;
    constexpr static std::uint32_t NtDCompositionCreateSynchronizationObject = 0x111FU;
    constexpr static std::uint32_t NtDCompositionDestroyChannel = 0x1120U;
    constexpr static std::uint32_t NtDCompositionDestroyConnection = 0x1121U;
    constexpr static std::uint32_t NtDCompositionDuplicateHandleToProcess = 0x1122U;
    constexpr static std::uint32_t NtDCompositionDuplicateSwapchainHandleToDwm = 0x1123U;
    constexpr static std::uint32_t NtDCompositionEnableMMCSS = 0x1124U;
    constexpr static std::uint32_t NtDCompositionGetBatchId = 0x1125U;
    constexpr static std::uint32_t NtDCompositionGetChannels = 0x1126U;
    constexpr static std::uint32_t NtDCompositionGetConnectionBatch = 0x1127U;
    constexpr static std::uint32_t NtDCompositionGetDeletedResources = 0x1128U;
    constexpr static std::uint32_t NtDCompositionGetFrameId = 0x1129U;
    constexpr static std::uint32_t NtDCompositionGetFrameIdFromBatchId = 0x112AU;
    constexpr static std::uint32_t NtDCompositionGetFrameLegacyTokens = 0x112BU;
    constexpr static std::uint32_t NtDCompositionGetFrameStatistics = 0x112CU;
    constexpr static std::uint32_t NtDCompositionGetFrameSurfaceUpdates = 0x112DU;
    constexpr static std::uint32_t NtDCompositionGetStatistics = 0x112EU;
    constexpr static std::uint32_t NtDCompositionGetTargetStatistics = 0x112FU;
    constexpr static std::uint32_t NtDCompositionNotifySuperWetInkWork = 0x1130U;
    constexpr static std::uint32_t NtDCompositionProcessChannelBatchBuffer = 0x1131U;
    constexpr static std::uint32_t NtDCompositionRegisterThumbnailVisual = 0x1132U;
    constexpr static std::uint32_t NtDCompositionRegisterVirtualDesktopVisual = 0x1133U;
    constexpr static std::uint32_t NtDCompositionReleaseAllResources = 0x1134U;
    constexpr static std::uint32_t NtDCompositionRemoveCrossDeviceVisualChild = 0x1135U;
    constexpr static std::uint32_t NtDCompositionSendDwmLpcMessage = 0x1136U;
    constexpr static std::uint32_t NtDCompositionSetBlurredWallpaperSurface = 0x1137U;
    constexpr static std::uint32_t NtDCompositionSetChannelCommitCompletionEvent = 0x1138U;
    constexpr static std::uint32_t NtDCompositionSetChannelConnectionId = 0x1139U;
    constexpr static std::uint32_t NtDCompositionSetChildRootVisual = 0x113AU;
    constexpr static std::uint32_t NtDCompositionSetDebugCounter = 0x113BU;
    constexpr static std::uint32_t NtDCompositionSuspendAnimations = 0x113CU;
    constexpr static std::uint32_t NtDCompositionSyncWait = 0x113DU;
    constexpr static std::uint32_t NtDCompositionSynchronize = 0x113EU;
    constexpr static std::uint32_t NtDCompositionTelemetrySetApplicationId = 0x113FU;
    constexpr static std::uint32_t NtDCompositionUpdatePointerCapture = 0x1140U;
    constexpr static std::uint32_t NtDCompositionWaitForChannel = 0x1141U;
    constexpr static std::uint32_t NtDCompositionWaitForCompositorClock = 0x1142U;
    constexpr static std::uint32_t NtDesktopCaptureBits = 0x1143U;
    constexpr static std::uint32_t NtDuplicateCompositionInputSink = 0x1144U;
    constexpr static std::uint32_t NtDxgkAcquireExclusiveEngineAccess = 0x1145U;
    constexpr static std::uint32_t NtDxgkCancelPresents = 0x1146U;
    constexpr static std::uint32_t NtDxgkCheckEngineAccess = 0x1147U;
    constexpr static std::uint32_t NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport = 0x1148U;
    constexpr static std::uint32_t NtDxgkConnectDoorbell = 0x1149U;
    constexpr static std::uint32_t NtDxgkCreateDoorbell = 0x114AU;
    constexpr static std::uint32_t NtDxgkCreateNativeFence = 0x114BU;
    constexpr static std::uint32_t NtDxgkCreateTrackedWorkload = 0x114CU;
    constexpr static std::uint32_t NtDxgkDDisplayEnum2 = 0x114DU;
    constexpr static std::uint32_t NtDxgkDestroyDoorbell = 0x114EU;
    constexpr static std::uint32_t NtDxgkDestroyTrackedWorkload = 0x114FU;
    constexpr static std::uint32_t NtDxgkDisableProcessDebugBlobCollection = 0x1150U;
    constexpr static std::uint32_t NtDxgkDispMgrOperation = 0x1151U;
    constexpr static std::uint32_t NtDxgkDisplayMuxSwitchExecute = 0x1152U;
    constexpr static std::uint32_t NtDxgkDisplayMuxSwitchFinish = 0x1153U;
    constexpr static std::uint32_t NtDxgkDisplayMuxSwitchPrepare = 0x1154U;
    constexpr static std::uint32_t NtDxgkDisplayPortOperation = 0x1155U;
    constexpr static std::uint32_t NtDxgkDuplicateHandle = 0x1156U;
    constexpr static std::uint32_t NtDxgkEnableProcessDebugBlobCollection = 0x1157U;
    constexpr static std::uint32_t NtDxgkEnumAdapters3 = 0x1158U;
    constexpr static std::uint32_t NtDxgkEnumProcesses = 0x1159U;
    constexpr static std::uint32_t NtDxgkGetAvailableTrackedWorkloadIndex = 0x115AU;
    constexpr static std::uint32_t NtDxgkGetContextQos = 0x115BU;
    constexpr static std::uint32_t NtDxgkGetNativeFenceLogDetail = 0x115CU;
    constexpr static std::uint32_t NtDxgkGetProcessList = 0x115DU;
    constexpr static std::uint32_t NtDxgkGetProperties = 0x115EU;
    constexpr static std::uint32_t NtDxgkGetTrackedWorkloadStatistics = 0x115FU;
    constexpr static std::uint32_t NtDxgkIsFeatureEnabled = 0x1160U;
    constexpr static std::uint32_t NtDxgkMapProcessDebugBlob = 0x1161U;
    constexpr static std::uint32_t NtDxgkNotifyWorkSubmission = 0x1162U;
    constexpr static std::uint32_t NtDxgkOpenNativeFenceFromNtHandle = 0x1163U;
    constexpr static std::uint32_t NtDxgkOutputDuplPresentToHwQueue = 0x1164U;
    constexpr static std::uint32_t NtDxgkPinResources = 0x1165U;
    constexpr static std::uint32_t NtDxgkRegisterVailProcess = 0x1166U;
    constexpr static std::uint32_t NtDxgkResetTrackedWorkloadStatistics = 0x1167U;
    constexpr static std::uint32_t NtDxgkSetContextQosOverride = 0x1168U;
    constexpr static std::uint32_t NtDxgkSetProperties = 0x1169U;
    constexpr static std::uint32_t NtDxgkSubmitPresentBltToHwQueue = 0x116AU;
    constexpr static std::uint32_t NtDxgkSubmitPresentToHwQueue = 0x116BU;
    constexpr static std::uint32_t NtDxgkUnmapProcessDebugBlob = 0x116CU;
    constexpr static std::uint32_t NtDxgkUnpinResources = 0x116DU;
    constexpr static std::uint32_t NtDxgkUpdateTrackedWorkload = 0x116EU;
    constexpr static std::uint32_t NtDxgkVailConnect = 0x116FU;
    constexpr static std::uint32_t NtDxgkVailDisconnect = 0x1170U;
    constexpr static std::uint32_t NtDxgkVailPromoteCompositionSurface = 0x1171U;
    constexpr static std::uint32_t NtEnableOneCoreTransformMode = 0x1172U;
    constexpr static std::uint32_t NtFlipObjectAddContent = 0x1173U;
    constexpr static std::uint32_t NtFlipObjectAddPoolBuffer = 0x1174U;
    constexpr static std::uint32_t NtFlipObjectConsumerAcquirePresent = 0x1175U;
    constexpr static std::uint32_t NtFlipObjectConsumerAdjustUsageReference = 0x1176U;
    constexpr static std::uint32_t NtFlipObjectConsumerBeginProcessPresent = 0x1177U;
    constexpr static std::uint32_t NtFlipObjectConsumerEndProcessPresent = 0x1178U;
    constexpr static std::uint32_t NtFlipObjectConsumerPostMessage = 0x1179U;
    constexpr static std::uint32_t NtFlipObjectConsumerQueryBufferInfo = 0x117AU;
    constexpr static std::uint32_t NtFlipObjectCreate = 0x117BU;
    constexpr static std::uint32_t NtFlipObjectDisconnectEndpoint = 0x117CU;
    constexpr static std::uint32_t NtFlipObjectEnablePresentStatisticsType = 0x117DU;
    constexpr static std::uint32_t NtFlipObjectOpen = 0x117EU;
    constexpr static std::uint32_t NtFlipObjectPresentCancel = 0x117FU;
    constexpr static std::uint32_t NtFlipObjectQueryBufferAvailableEvent = 0x1180U;
    constexpr static std::uint32_t NtFlipObjectQueryEndpointConnected = 0x1181U;
    constexpr static std::uint32_t NtFlipObjectQueryLostEvent = 0x1182U;
    constexpr static std::uint32_t NtFlipObjectQueryNextMessageToProducer = 0x1183U;
    constexpr static std::uint32_t NtFlipObjectReadNextMessageToProducer = 0x1184U;
    constexpr static std::uint32_t NtFlipObjectRemoveContent = 0x1185U;
    constexpr static std::uint32_t NtFlipObjectRemovePoolBuffer = 0x1186U;
    constexpr static std::uint32_t NtFlipObjectSetContent = 0x1187U;
    constexpr static std::uint32_t NtGdiAbortDoc = 0x1188U;
    constexpr static std::uint32_t NtGdiAbortPath = 0x1189U;
    constexpr static std::uint32_t NtGdiAddEmbFontToDC = 0x118AU;
    constexpr static std::uint32_t NtGdiAddFontResourceW = 0x118BU;
    constexpr static std::uint32_t NtGdiAddInitialFonts = 0x118CU;
    constexpr static std::uint32_t NtGdiAddRemoteFontToDC = 0x118DU;
    constexpr static std::uint32_t NtGdiAddRemoteMMInstanceToDC = 0x118EU;
    constexpr static std::uint32_t NtGdiAngleArc = 0x118FU;
    constexpr static std::uint32_t NtGdiAnyLinkedFonts = 0x1190U;
    constexpr static std::uint32_t NtGdiArcInternal = 0x1191U;
    constexpr static std::uint32_t NtGdiBRUSHOBJ_DeleteRbrush = 0x1192U;
    constexpr static std::uint32_t NtGdiBRUSHOBJ_hGetColorTransform = 0x1193U;
    constexpr static std::uint32_t NtGdiBRUSHOBJ_pvAllocRbrush = 0x1194U;
    constexpr static std::uint32_t NtGdiBRUSHOBJ_pvGetRbrush = 0x1195U;
    constexpr static std::uint32_t NtGdiBRUSHOBJ_ulGetBrushColor = 0x1196U;
    constexpr static std::uint32_t NtGdiBeginGdiRendering = 0x1197U;
    constexpr static std::uint32_t NtGdiCLIPOBJ_bEnum = 0x1198U;
    constexpr static std::uint32_t NtGdiCLIPOBJ_cEnumStart = 0x1199U;
    constexpr static std::uint32_t NtGdiCLIPOBJ_ppoGetPath = 0x119AU;
    constexpr static std::uint32_t NtGdiCancelDC = 0x119BU;
    constexpr static std::uint32_t NtGdiChangeGhostFont = 0x119CU;
    constexpr static std::uint32_t NtGdiCheckBitmapBits = 0x119DU;
    constexpr static std::uint32_t NtGdiClearBitmapAttributes = 0x119EU;
    constexpr static std::uint32_t NtGdiClearBrushAttributes = 0x119FU;
    constexpr static std::uint32_t NtGdiColorCorrectPalette = 0x11A0U;
    constexpr static std::uint32_t NtGdiConfigureOPMProtectedOutput = 0x11A1U;
    constexpr static std::uint32_t NtGdiConvertMetafileRect = 0x11A2U;
    constexpr static std::uint32_t NtGdiCreateBitmapFromDxSurface = 0x11A3U;
    constexpr static std::uint32_t NtGdiCreateBitmapFromDxSurface2 = 0x11A4U;
    constexpr static std::uint32_t NtGdiCreateColorTransform = 0x11A5U;
    constexpr static std::uint32_t NtGdiCreateEllipticRgn = 0x11A6U;
    constexpr static std::uint32_t NtGdiCreateHatchBrushInternal = 0x11A7U;
    constexpr static std::uint32_t NtGdiCreateMetafileDC = 0x11A8U;
    constexpr static std::uint32_t NtGdiCreateOPMProtectedOutput = 0x11A9U;
    constexpr static std::uint32_t NtGdiCreateOPMProtectedOutputs = 0x11AAU;
    constexpr static std::uint32_t NtGdiCreateRoundRectRgn = 0x11ABU;
    constexpr static std::uint32_t NtGdiCreateServerMetaFile = 0x11ACU;
    constexpr static std::uint32_t NtGdiCreateSessionMappedDIBSection = 0x11ADU;
    constexpr static std::uint32_t NtGdiDDCCIGetCapabilitiesString = 0x11AEU;
    constexpr static std::uint32_t NtGdiDDCCIGetCapabilitiesStringLength = 0x11AFU;
    constexpr static std::uint32_t NtGdiDDCCIGetTimingReport = 0x11B0U;
    constexpr static std::uint32_t NtGdiDDCCIGetVCPFeature = 0x11B1U;
    constexpr static std::uint32_t NtGdiDDCCISaveCurrentSettings = 0x11B2U;
    constexpr static std::uint32_t NtGdiDDCCISetVCPFeature = 0x11B3U;
    constexpr static std::uint32_t NtGdiDdCreateFullscreenSprite = 0x11B4U;
    constexpr static std::uint32_t NtGdiDdDDIAbandonSwapChain = 0x11B5U;
    constexpr static std::uint32_t NtGdiDdDDIAcquireKeyedMutex = 0x11B6U;
    constexpr static std::uint32_t NtGdiDdDDIAcquireKeyedMutex2 = 0x11B7U;
    constexpr static std::uint32_t NtGdiDdDDIAcquireSwapChain = 0x11B8U;
    constexpr static std::uint32_t NtGdiDdDDIAddSurfaceToSwapChain = 0x11B9U;
    constexpr static std::uint32_t NtGdiDdDDIAdjustFullscreenGamma = 0x11BAU;
    constexpr static std::uint32_t NtGdiDdDDICacheHybridQueryValue = 0x11BBU;
    constexpr static std::uint32_t NtGdiDdDDIChangeVideoMemoryReservation = 0x11BCU;
    constexpr static std::uint32_t NtGdiDdDDICheckExclusiveOwnership = 0x11BDU;
    constexpr static std::uint32_t NtGdiDdDDICheckMonitorPowerState = 0x11BEU;
    constexpr static std::uint32_t NtGdiDdDDICheckMultiPlaneOverlaySupport = 0x11BFU;
    constexpr static std::uint32_t NtGdiDdDDICheckMultiPlaneOverlaySupport2 = 0x11C0U;
    constexpr static std::uint32_t NtGdiDdDDICheckMultiPlaneOverlaySupport3 = 0x11C1U;
    constexpr static std::uint32_t NtGdiDdDDICheckOcclusion = 0x11C2U;
    constexpr static std::uint32_t NtGdiDdDDICheckSharedResourceAccess = 0x11C3U;
    constexpr static std::uint32_t NtGdiDdDDICheckVidPnExclusiveOwnership = 0x11C4U;
    constexpr static std::uint32_t NtGdiDdDDICloseAdapter = 0x11C5U;
    constexpr static std::uint32_t NtGdiDdDDIConfigureSharedResource = 0x11C6U;
    constexpr static std::uint32_t NtGdiDdDDICreateAllocation = 0x11C7U;
    constexpr static std::uint32_t NtGdiDdDDICreateBundleObject = 0x11C8U;
    constexpr static std::uint32_t NtGdiDdDDICreateContext = 0x11C9U;
    constexpr static std::uint32_t NtGdiDdDDICreateContextVirtual = 0x11CAU;
    constexpr static std::uint32_t NtGdiDdDDICreateDCFromMemory = 0x11CBU;
    constexpr static std::uint32_t NtGdiDdDDICreateDevice = 0x11CCU;
    constexpr static std::uint32_t NtGdiDdDDICreateHwContext = 0x11CDU;
    constexpr static std::uint32_t NtGdiDdDDICreateHwQueue = 0x11CEU;
    constexpr static std::uint32_t NtGdiDdDDICreateKeyedMutex = 0x11CFU;
    constexpr static std::uint32_t NtGdiDdDDICreateKeyedMutex2 = 0x11D0U;
    constexpr static std::uint32_t NtGdiDdDDICreateOutputDupl = 0x11D1U;
    constexpr static std::uint32_t NtGdiDdDDICreateOverlay = 0x11D2U;
    constexpr static std::uint32_t NtGdiDdDDICreatePagingQueue = 0x11D3U;
    constexpr static std::uint32_t NtGdiDdDDICreateProtectedSession = 0x11D4U;
    constexpr static std::uint32_t NtGdiDdDDICreateSwapChain = 0x11D5U;
    constexpr static std::uint32_t NtGdiDdDDICreateSynchronizationObject = 0x11D6U;
    constexpr static std::uint32_t NtGdiDdDDIDDisplayEnum = 0x11D7U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyAllocation = 0x11D8U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyAllocation2 = 0x11D9U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyContext = 0x11DAU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyDCFromMemory = 0x11DBU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyDevice = 0x11DCU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyHwContext = 0x11DDU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyHwQueue = 0x11DEU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyKeyedMutex = 0x11DFU;
    constexpr static std::uint32_t NtGdiDdDDIDestroyOutputDupl = 0x11E0U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyOverlay = 0x11E1U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyPagingQueue = 0x11E2U;
    constexpr static std::uint32_t NtGdiDdDDIDestroyProtectedSession = 0x11E3U;
    constexpr static std::uint32_t NtGdiDdDDIDestroySynchronizationObject = 0x11E4U;
    constexpr static std::uint32_t NtGdiDdDDIDispMgrCreate = 0x11E5U;
    constexpr static std::uint32_t NtGdiDdDDIDispMgrSourceOperation = 0x11E6U;
    constexpr static std::uint32_t NtGdiDdDDIDispMgrTargetOperation = 0x11E7U;
    constexpr static std::uint32_t NtGdiDdDDIEnumAdapters = 0x11E8U;
    constexpr static std::uint32_t NtGdiDdDDIEnumAdapters2 = 0x11E9U;
    constexpr static std::uint32_t NtGdiDdDDIEscape = 0x11EAU;
    constexpr static std::uint32_t NtGdiDdDDIEvict = 0x11EBU;
    constexpr static std::uint32_t NtGdiDdDDIExtractBundleObject = 0x11ECU;
    constexpr static std::uint32_t NtGdiDdDDIFlipOverlay = 0x11EDU;
    constexpr static std::uint32_t NtGdiDdDDIFlushHeapTransitions = 0x11EEU;
    constexpr static std::uint32_t NtGdiDdDDIFreeGpuVirtualAddress = 0x11EFU;
    constexpr static std::uint32_t NtGdiDdDDIGetAllocationPriority = 0x11F0U;
    constexpr static std::uint32_t NtGdiDdDDIGetCachedHybridQueryValue = 0x11F1U;
    constexpr static std::uint32_t NtGdiDdDDIGetContextInProcessSchedulingPriority = 0x11F2U;
    constexpr static std::uint32_t NtGdiDdDDIGetContextSchedulingPriority = 0x11F3U;
    constexpr static std::uint32_t NtGdiDdDDIGetDWMVerticalBlankEvent = 0x11F4U;
    constexpr static std::uint32_t NtGdiDdDDIGetDeviceState = 0x11F5U;
    constexpr static std::uint32_t NtGdiDdDDIGetDisplayModeList = 0x11F6U;
    constexpr static std::uint32_t NtGdiDdDDIGetMemoryBudgetTarget = 0x11F7U;
    constexpr static std::uint32_t NtGdiDdDDIGetMultiPlaneOverlayCaps = 0x11F8U;
    constexpr static std::uint32_t NtGdiDdDDIGetMultisampleMethodList = 0x11F9U;
    constexpr static std::uint32_t NtGdiDdDDIGetOverlayState = 0x11FAU;
    constexpr static std::uint32_t NtGdiDdDDIGetPostCompositionCaps = 0x11FBU;
    constexpr static std::uint32_t NtGdiDdDDIGetPresentHistory = 0x11FCU;
    constexpr static std::uint32_t NtGdiDdDDIGetPresentQueueEvent = 0x11FDU;
    constexpr static std::uint32_t NtGdiDdDDIGetProcessDeviceRemovalSupport = 0x11FEU;
    constexpr static std::uint32_t NtGdiDdDDIGetProcessSchedulingPriorityBand = 0x11FFU;
    constexpr static std::uint32_t NtGdiDdDDIGetProcessSchedulingPriorityClass = 0x1200U;
    constexpr static std::uint32_t NtGdiDdDDIGetResourcePresentPrivateDriverData = 0x1201U;
    constexpr static std::uint32_t NtGdiDdDDIGetRuntimeData = 0x1202U;
    constexpr static std::uint32_t NtGdiDdDDIGetScanLine = 0x1203U;
    constexpr static std::uint32_t NtGdiDdDDIGetSetSwapChainMetadata = 0x1204U;
    constexpr static std::uint32_t NtGdiDdDDIGetSharedPrimaryHandle = 0x1205U;
    constexpr static std::uint32_t NtGdiDdDDIGetSharedResourceAdapterLuid = 0x1206U;
    constexpr static std::uint32_t NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager = 0x1207U;
    constexpr static std::uint32_t NtGdiDdDDIGetSwapChainSurfacePhysicalAddress = 0x1208U;
    constexpr static std::uint32_t NtGdiDdDDIGetYieldPercentage = 0x1209U;
    constexpr static std::uint32_t NtGdiDdDDIInvalidateActiveVidPn = 0x120AU;
    constexpr static std::uint32_t NtGdiDdDDIInvalidateCache = 0x120BU;
    constexpr static std::uint32_t NtGdiDdDDILock = 0x120CU;
    constexpr static std::uint32_t NtGdiDdDDILock2 = 0x120DU;
    constexpr static std::uint32_t NtGdiDdDDIMakeResident = 0x120EU;
    constexpr static std::uint32_t NtGdiDdDDIMapGpuVirtualAddress = 0x120FU;
    constexpr static std::uint32_t NtGdiDdDDIMarkDeviceAsError = 0x1210U;
    constexpr static std::uint32_t NtGdiDdDDINetDispGetNextChunkInfo = 0x1211U;
    constexpr static std::uint32_t NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus = 0x1212U;
    constexpr static std::uint32_t NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport = 0x1213U;
    constexpr static std::uint32_t NtGdiDdDDINetDispStartMiracastDisplayDevice = 0x1214U;
    constexpr static std::uint32_t NtGdiDdDDINetDispStopMiracastDisplayDevice = 0x1215U;
    constexpr static std::uint32_t NtGdiDdDDIOfferAllocations = 0x1216U;
    constexpr static std::uint32_t NtGdiDdDDIOpenAdapterFromDeviceName = 0x1217U;
    constexpr static std::uint32_t NtGdiDdDDIOpenAdapterFromHdc = 0x1218U;
    constexpr static std::uint32_t NtGdiDdDDIOpenAdapterFromLuid = 0x1219U;
    constexpr static std::uint32_t NtGdiDdDDIOpenBundleObjectNtHandleFromName = 0x121AU;
    constexpr static std::uint32_t NtGdiDdDDIOpenKeyedMutex = 0x121BU;
    constexpr static std::uint32_t NtGdiDdDDIOpenKeyedMutex2 = 0x121CU;
    constexpr static std::uint32_t NtGdiDdDDIOpenKeyedMutexFromNtHandle = 0x121DU;
    constexpr static std::uint32_t NtGdiDdDDIOpenNtHandleFromName = 0x121EU;
    constexpr static std::uint32_t NtGdiDdDDIOpenProtectedSessionFromNtHandle = 0x121FU;
    constexpr static std::uint32_t NtGdiDdDDIOpenResource = 0x1220U;
    constexpr static std::uint32_t NtGdiDdDDIOpenResourceFromNtHandle = 0x1221U;
    constexpr static std::uint32_t NtGdiDdDDIOpenSwapChain = 0x1222U;
    constexpr static std::uint32_t NtGdiDdDDIOpenSyncObjectFromNtHandle = 0x1223U;
    constexpr static std::uint32_t NtGdiDdDDIOpenSyncObjectFromNtHandle2 = 0x1224U;
    constexpr static std::uint32_t NtGdiDdDDIOpenSyncObjectNtHandleFromName = 0x1225U;
    constexpr static std::uint32_t NtGdiDdDDIOpenSynchronizationObject = 0x1226U;
    constexpr static std::uint32_t NtGdiDdDDIOutputDuplGetFrameInfo = 0x1227U;
    constexpr static std::uint32_t NtGdiDdDDIOutputDuplGetMetaData = 0x1228U;
    constexpr static std::uint32_t NtGdiDdDDIOutputDuplGetPointerShapeData = 0x1229U;
    constexpr static std::uint32_t NtGdiDdDDIOutputDuplPresent = 0x122AU;
    constexpr static std::uint32_t NtGdiDdDDIOutputDuplReleaseFrame = 0x122BU;
    constexpr static std::uint32_t NtGdiDdDDIPollDisplayChildren = 0x122CU;
    constexpr static std::uint32_t NtGdiDdDDIPresent = 0x122DU;
    constexpr static std::uint32_t NtGdiDdDDIPresentMultiPlaneOverlay = 0x122EU;
    constexpr static std::uint32_t NtGdiDdDDIPresentMultiPlaneOverlay2 = 0x122FU;
    constexpr static std::uint32_t NtGdiDdDDIPresentMultiPlaneOverlay3 = 0x1230U;
    constexpr static std::uint32_t NtGdiDdDDIPresentRedirected = 0x1231U;
    constexpr static std::uint32_t NtGdiDdDDIQueryAdapterInfo = 0x1232U;
    constexpr static std::uint32_t NtGdiDdDDIQueryAllocationResidency = 0x1233U;
    constexpr static std::uint32_t NtGdiDdDDIQueryClockCalibration = 0x1234U;
    constexpr static std::uint32_t NtGdiDdDDIQueryFSEBlock = 0x1235U;
    constexpr static std::uint32_t NtGdiDdDDIQueryProcessOfferInfo = 0x1236U;
    constexpr static std::uint32_t NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle = 0x1237U;
    constexpr static std::uint32_t NtGdiDdDDIQueryProtectedSessionStatus = 0x1238U;
    constexpr static std::uint32_t NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName = 0x1239U;
    constexpr static std::uint32_t NtGdiDdDDIQueryResourceInfo = 0x123AU;
    constexpr static std::uint32_t NtGdiDdDDIQueryResourceInfoFromNtHandle = 0x123BU;
    constexpr static std::uint32_t NtGdiDdDDIQueryStatistics = 0x123CU;
    constexpr static std::uint32_t NtGdiDdDDIQueryVidPnExclusiveOwnership = 0x123DU;
    constexpr static std::uint32_t NtGdiDdDDIQueryVideoMemoryInfo = 0x123EU;
    constexpr static std::uint32_t NtGdiDdDDIReclaimAllocations = 0x123FU;
    constexpr static std::uint32_t NtGdiDdDDIReclaimAllocations2 = 0x1240U;
    constexpr static std::uint32_t NtGdiDdDDIReleaseKeyedMutex = 0x1241U;
    constexpr static std::uint32_t NtGdiDdDDIReleaseKeyedMutex2 = 0x1242U;
    constexpr static std::uint32_t NtGdiDdDDIReleaseProcessVidPnSourceOwners = 0x1243U;
    constexpr static std::uint32_t NtGdiDdDDIReleaseSwapChain = 0x1244U;
    constexpr static std::uint32_t NtGdiDdDDIRemoveSurfaceFromSwapChain = 0x1245U;
    constexpr static std::uint32_t NtGdiDdDDIRender = 0x1246U;
    constexpr static std::uint32_t NtGdiDdDDIReserveGpuVirtualAddress = 0x1247U;
    constexpr static std::uint32_t NtGdiDdDDISetAllocationPriority = 0x1248U;
    constexpr static std::uint32_t NtGdiDdDDISetContextInProcessSchedulingPriority = 0x1249U;
    constexpr static std::uint32_t NtGdiDdDDISetContextSchedulingPriority = 0x124AU;
    constexpr static std::uint32_t NtGdiDdDDISetDisplayMode = 0x124BU;
    constexpr static std::uint32_t NtGdiDdDDISetDodIndirectSwapchain = 0x124CU;
    constexpr static std::uint32_t NtGdiDdDDISetFSEBlock = 0x124DU;
    constexpr static std::uint32_t NtGdiDdDDISetGammaRamp = 0x124EU;
    constexpr static std::uint32_t NtGdiDdDDISetHwProtectionTeardownRecovery = 0x124FU;
    constexpr static std::uint32_t NtGdiDdDDISetMemoryBudgetTarget = 0x1250U;
    constexpr static std::uint32_t NtGdiDdDDISetMonitorColorSpaceTransform = 0x1251U;
    constexpr static std::uint32_t NtGdiDdDDISetProcessDeviceRemovalSupport = 0x1252U;
    constexpr static std::uint32_t NtGdiDdDDISetProcessSchedulingPriorityBand = 0x1253U;
    constexpr static std::uint32_t NtGdiDdDDISetProcessSchedulingPriorityClass = 0x1254U;
    constexpr static std::uint32_t NtGdiDdDDISetQueuedLimit = 0x1255U;
    constexpr static std::uint32_t NtGdiDdDDISetStablePowerState = 0x1256U;
    constexpr static std::uint32_t NtGdiDdDDISetStereoEnabled = 0x1257U;
    constexpr static std::uint32_t NtGdiDdDDISetSyncRefreshCountWaitTarget = 0x1258U;
    constexpr static std::uint32_t NtGdiDdDDISetVidPnSourceHwProtection = 0x1259U;
    constexpr static std::uint32_t NtGdiDdDDISetVidPnSourceOwner = 0x125AU;
    constexpr static std::uint32_t NtGdiDdDDISetYieldPercentage = 0x125BU;
    constexpr static std::uint32_t NtGdiDdDDIShareObjects = 0x125CU;
    constexpr static std::uint32_t NtGdiDdDDISharedPrimaryLockNotification = 0x125DU;
    constexpr static std::uint32_t NtGdiDdDDISharedPrimaryUnLockNotification = 0x125EU;
    constexpr static std::uint32_t NtGdiDdDDISignalSynchronizationObject = 0x125FU;
    constexpr static std::uint32_t NtGdiDdDDISignalSynchronizationObjectFromCpu = 0x1260U;
    constexpr static std::uint32_t NtGdiDdDDISignalSynchronizationObjectFromGpu = 0x1261U;
    constexpr static std::uint32_t NtGdiDdDDISignalSynchronizationObjectFromGpu2 = 0x1262U;
    constexpr static std::uint32_t NtGdiDdDDISubmitCommand = 0x1263U;
    constexpr static std::uint32_t NtGdiDdDDISubmitCommandToHwQueue = 0x1264U;
    constexpr static std::uint32_t NtGdiDdDDISubmitSignalSyncObjectsToHwQueue = 0x1265U;
    constexpr static std::uint32_t NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue = 0x1266U;
    constexpr static std::uint32_t NtGdiDdDDITrimProcessCommitment = 0x1267U;
    constexpr static std::uint32_t NtGdiDdDDIUnOrderedPresentSwapChain = 0x1268U;
    constexpr static std::uint32_t NtGdiDdDDIUnlock = 0x1269U;
    constexpr static std::uint32_t NtGdiDdDDIUnlock2 = 0x126AU;
    constexpr static std::uint32_t NtGdiDdDDIUpdateAllocationProperty = 0x126BU;
    constexpr static std::uint32_t NtGdiDdDDIUpdateGpuVirtualAddress = 0x126CU;
    constexpr static std::uint32_t NtGdiDdDDIUpdateOverlay = 0x126DU;
    constexpr static std::uint32_t NtGdiDdDDIWaitForIdle = 0x126EU;
    constexpr static std::uint32_t NtGdiDdDDIWaitForSynchronizationObject = 0x126FU;
    constexpr static std::uint32_t NtGdiDdDDIWaitForSynchronizationObjectFromCpu = 0x1270U;
    constexpr static std::uint32_t NtGdiDdDDIWaitForSynchronizationObjectFromGpu = 0x1271U;
    constexpr static std::uint32_t NtGdiDdDDIWaitForVerticalBlankEvent = 0x1272U;
    constexpr static std::uint32_t NtGdiDdDDIWaitForVerticalBlankEvent2 = 0x1273U;
    constexpr static std::uint32_t NtGdiDdDestroyFullscreenSprite = 0x1274U;
    constexpr static std::uint32_t NtGdiDdNotifyFullscreenSpriteUpdate = 0x1275U;
    constexpr static std::uint32_t NtGdiDdQueryVisRgnUniqueness = 0x1276U;
    constexpr static std::uint32_t NtGdiDeleteColorTransform = 0x1277U;
    constexpr static std::uint32_t NtGdiDescribePixelFormat = 0x1278U;
    constexpr static std::uint32_t NtGdiDestroyOPMProtectedOutput = 0x1279U;
    constexpr static std::uint32_t NtGdiDestroyPhysicalMonitor = 0x127AU;
    constexpr static std::uint32_t NtGdiDisableUMPDSandboxing = 0x127BU;
    constexpr static std::uint32_t NtGdiDoBanding = 0x127CU;
    constexpr static std::uint32_t NtGdiDrawEscape = 0x127DU;
    constexpr static std::uint32_t NtGdiDwmCreatedBitmapRemotingOutput = 0x127EU;
    constexpr static std::uint32_t NtGdiEllipse = 0x127FU;
    constexpr static std::uint32_t NtGdiEnableEudc = 0x1280U;
    constexpr static std::uint32_t NtGdiEndDoc = 0x1281U;
    constexpr static std::uint32_t NtGdiEndGdiRendering = 0x1282U;
    constexpr static std::uint32_t NtGdiEndPage = 0x1283U;
    constexpr static std::uint32_t NtGdiEngAlphaBlend = 0x1284U;
    constexpr static std::uint32_t NtGdiEngAssociateSurface = 0x1285U;
    constexpr static std::uint32_t NtGdiEngBitBlt = 0x1286U;
    constexpr static std::uint32_t NtGdiEngCheckAbort = 0x1287U;
    constexpr static std::uint32_t NtGdiEngComputeGlyphSet = 0x1288U;
    constexpr static std::uint32_t NtGdiEngCopyBits = 0x1289U;
    constexpr static std::uint32_t NtGdiEngCreateBitmap = 0x128AU;
    constexpr static std::uint32_t NtGdiEngCreateClip = 0x128BU;
    constexpr static std::uint32_t NtGdiEngCreateDeviceBitmap = 0x128CU;
    constexpr static std::uint32_t NtGdiEngCreateDeviceSurface = 0x128DU;
    constexpr static std::uint32_t NtGdiEngCreatePalette = 0x128EU;
    constexpr static std::uint32_t NtGdiEngDeleteClip = 0x128FU;
    constexpr static std::uint32_t NtGdiEngDeletePalette = 0x1290U;
    constexpr static std::uint32_t NtGdiEngDeletePath = 0x1291U;
    constexpr static std::uint32_t NtGdiEngDeleteSurface = 0x1292U;
    constexpr static std::uint32_t NtGdiEngEraseSurface = 0x1293U;
    constexpr static std::uint32_t NtGdiEngFillPath = 0x1294U;
    constexpr static std::uint32_t NtGdiEngGradientFill = 0x1295U;
    constexpr static std::uint32_t NtGdiEngLineTo = 0x1296U;
    constexpr static std::uint32_t NtGdiEngLockSurface = 0x1297U;
    constexpr static std::uint32_t NtGdiEngMarkBandingSurface = 0x1298U;
    constexpr static std::uint32_t NtGdiEngPaint = 0x1299U;
    constexpr static std::uint32_t NtGdiEngPlgBlt = 0x129AU;
    constexpr static std::uint32_t NtGdiEngStretchBlt = 0x129BU;
    constexpr static std::uint32_t NtGdiEngStretchBltROP = 0x129CU;
    constexpr static std::uint32_t NtGdiEngStrokeAndFillPath = 0x129DU;
    constexpr static std::uint32_t NtGdiEngStrokePath = 0x129EU;
    constexpr static std::uint32_t NtGdiEngTextOut = 0x129FU;
    constexpr static std::uint32_t NtGdiEngTransparentBlt = 0x12A0U;
    constexpr static std::uint32_t NtGdiEngUnlockSurface = 0x12A1U;
    constexpr static std::uint32_t NtGdiEnsureDpiDepDefaultGuiFontForPlateau = 0x12A2U;
    constexpr static std::uint32_t NtGdiEnumFonts = 0x12A3U;
    constexpr static std::uint32_t NtGdiEnumObjects = 0x12A4U;
    constexpr static std::uint32_t NtGdiEudcLoadUnloadLink = 0x12A5U;
    constexpr static std::uint32_t NtGdiExtFloodFill = 0x12A6U;
    constexpr static std::uint32_t NtGdiFONTOBJ_cGetAllGlyphHandles = 0x12A7U;
    constexpr static std::uint32_t NtGdiFONTOBJ_cGetGlyphs = 0x12A8U;
    constexpr static std::uint32_t NtGdiFONTOBJ_pQueryGlyphAttrs = 0x12A9U;
    constexpr static std::uint32_t NtGdiFONTOBJ_pfdg = 0x12AAU;
    constexpr static std::uint32_t NtGdiFONTOBJ_pifi = 0x12ABU;
    constexpr static std::uint32_t NtGdiFONTOBJ_pvTrueTypeFontFile = 0x12ACU;
    constexpr static std::uint32_t NtGdiFONTOBJ_pxoGetXform = 0x12ADU;
    constexpr static std::uint32_t NtGdiFONTOBJ_vGetInfo = 0x12AEU;
    constexpr static std::uint32_t NtGdiFlattenPath = 0x12AFU;
    constexpr static std::uint32_t NtGdiFontIsLinked = 0x12B0U;
    constexpr static std::uint32_t NtGdiForceUFIMapping = 0x12B1U;
    constexpr static std::uint32_t NtGdiFrameRgn = 0x12B2U;
    constexpr static std::uint32_t NtGdiFullscreenControl = 0x12B3U;
    constexpr static std::uint32_t NtGdiGetBitmapDpiScaleValue = 0x12B4U;
    constexpr static std::uint32_t NtGdiGetBoundsRect = 0x12B5U;
    constexpr static std::uint32_t NtGdiGetCOPPCompatibleOPMInformation = 0x12B6U;
    constexpr static std::uint32_t NtGdiGetCertificate = 0x12B7U;
    constexpr static std::uint32_t NtGdiGetCertificateByHandle = 0x12B8U;
    constexpr static std::uint32_t NtGdiGetCertificateSize = 0x12B9U;
    constexpr static std::uint32_t NtGdiGetCertificateSizeByHandle = 0x12BAU;
    constexpr static std::uint32_t NtGdiGetCharABCWidthsW = 0x12BBU;
    constexpr static std::uint32_t NtGdiGetCharacterPlacementW = 0x12BCU;
    constexpr static std::uint32_t NtGdiGetColorAdjustment = 0x12BDU;
    constexpr static std::uint32_t NtGdiGetColorSpaceforBitmap = 0x12BEU;
    constexpr static std::uint32_t NtGdiGetCurrentDpiInfo = 0x12BFU;
    constexpr static std::uint32_t NtGdiGetDCDpiScaleValue = 0x12C0U;
    constexpr static std::uint32_t NtGdiGetDeviceCaps = 0x12C1U;
    constexpr static std::uint32_t NtGdiGetDeviceCapsAll = 0x12C2U;
    constexpr static std::uint32_t NtGdiGetDeviceWidth = 0x12C3U;
    constexpr static std::uint32_t NtGdiGetDhpdev = 0x12C4U;
    constexpr static std::uint32_t NtGdiGetETM = 0x12C5U;
    constexpr static std::uint32_t NtGdiGetEmbUFI = 0x12C6U;
    constexpr static std::uint32_t NtGdiGetEmbedFonts = 0x12C7U;
    constexpr static std::uint32_t NtGdiGetEntry = 0x12C8U;
    constexpr static std::uint32_t NtGdiGetEudcTimeStampEx = 0x12C9U;
    constexpr static std::uint32_t NtGdiGetFontFileData = 0x12CAU;
    constexpr static std::uint32_t NtGdiGetFontFileInfo = 0x12CBU;
    constexpr static std::uint32_t NtGdiGetFontResourceInfoInternalW = 0x12CCU;
    constexpr static std::uint32_t NtGdiGetFontUnicodeRanges = 0x12CDU;
    constexpr static std::uint32_t NtGdiGetGlyphIndicesW = 0x12CEU;
    constexpr static std::uint32_t NtGdiGetGlyphIndicesWInternal = 0x12CFU;
    constexpr static std::uint32_t NtGdiGetGlyphOutline = 0x12D0U;
    constexpr static std::uint32_t NtGdiGetKerningPairs = 0x12D1U;
    constexpr static std::uint32_t NtGdiGetLinkedUFIs = 0x12D2U;
    constexpr static std::uint32_t NtGdiGetMiterLimit = 0x12D3U;
    constexpr static std::uint32_t NtGdiGetMonitorID = 0x12D4U;
    constexpr static std::uint32_t NtGdiGetNumberOfPhysicalMonitors = 0x12D5U;
    constexpr static std::uint32_t NtGdiGetOPMInformation = 0x12D6U;
    constexpr static std::uint32_t NtGdiGetOPMRandomNumber = 0x12D7U;
    constexpr static std::uint32_t NtGdiGetObjectBitmapHandle = 0x12D8U;
    constexpr static std::uint32_t NtGdiGetPath = 0x12D9U;
    constexpr static std::uint32_t NtGdiGetPerBandInfo = 0x12DAU;
    constexpr static std::uint32_t NtGdiGetPhysicalMonitorDescription = 0x12DBU;
    constexpr static std::uint32_t NtGdiGetPhysicalMonitorFromTarget = 0x12DCU;
    constexpr static std::uint32_t NtGdiGetPhysicalMonitors = 0x12DDU;
    constexpr static std::uint32_t NtGdiGetProcessSessionFonts = 0x12DEU;
    constexpr static std::uint32_t NtGdiGetPublicFontTableChangeCookie = 0x12DFU;
    constexpr static std::uint32_t NtGdiGetRealizationInfo = 0x12E0U;
    constexpr static std::uint32_t NtGdiGetServerMetaFileBits = 0x12E1U;
    constexpr static std::uint32_t NtGdiGetSpoolMessage = 0x12E2U;
    constexpr static std::uint32_t NtGdiGetStats = 0x12E3U;
    constexpr static std::uint32_t NtGdiGetStringBitmapW = 0x12E4U;
    constexpr static std::uint32_t NtGdiGetSuggestedOPMProtectedOutputArraySize = 0x12E5U;
    constexpr static std::uint32_t NtGdiGetTextExtentExW = 0x12E6U;
    constexpr static std::uint32_t NtGdiGetUFI = 0x12E7U;
    constexpr static std::uint32_t NtGdiGetUFIPathname = 0x12E8U;
    constexpr static std::uint32_t NtGdiGradientFill = 0x12E9U;
    constexpr static std::uint32_t NtGdiHLSurfGetInformation = 0x12EAU;
    constexpr static std::uint32_t NtGdiHLSurfSetInformation = 0x12EBU;
    constexpr static std::uint32_t NtGdiHT_Get8BPPFormatPalette = 0x12ECU;
    constexpr static std::uint32_t NtGdiHT_Get8BPPMaskPalette = 0x12EDU;
    constexpr static std::uint32_t NtGdiIcmBrushInfo = 0x12EEU;
    constexpr static std::uint32_t NtGdiInit = 0x12EFU;
    constexpr static std::uint32_t NtGdiInit2 = 0x12F0U;
    constexpr static std::uint32_t NtGdiInitSpool = 0x12F1U;
    constexpr static std::uint32_t NtGdiMakeFontDir = 0x12F2U;
    constexpr static std::uint32_t NtGdiMakeInfoDC = 0x12F3U;
    constexpr static std::uint32_t NtGdiMakeObjectUnXferable = 0x12F4U;
    constexpr static std::uint32_t NtGdiMakeObjectXferable = 0x12F5U;
    constexpr static std::uint32_t NtGdiMirrorWindowOrg = 0x12F6U;
    constexpr static std::uint32_t NtGdiMonoBitmap = 0x12F7U;
    constexpr static std::uint32_t NtGdiMoveTo = 0x12F8U;
    constexpr static std::uint32_t NtGdiOffsetClipRgn = 0x12F9U;
    constexpr static std::uint32_t NtGdiPATHOBJ_bEnum = 0x12FAU;
    constexpr static std::uint32_t NtGdiPATHOBJ_bEnumClipLines = 0x12FBU;
    constexpr static std::uint32_t NtGdiPATHOBJ_vEnumStart = 0x12FCU;
    constexpr static std::uint32_t NtGdiPATHOBJ_vEnumStartClipLines = 0x12FDU;
    constexpr static std::uint32_t NtGdiPATHOBJ_vGetBounds = 0x12FEU;
    constexpr static std::uint32_t NtGdiPathToRegion = 0x12FFU;
    constexpr static std::uint32_t NtGdiPlgBlt = 0x1300U;
    constexpr static std::uint32_t NtGdiPolyDraw = 0x1301U;
    constexpr static std::uint32_t NtGdiPolyTextOutW = 0x1302U;
    constexpr static std::uint32_t NtGdiPtInRegion = 0x1303U;
    constexpr static std::uint32_t NtGdiPtVisible = 0x1304U;
    constexpr static std::uint32_t NtGdiQueryFonts = 0x1305U;
    constexpr static std::uint32_t NtGdiRemoveFontResourceW = 0x1306U;
    constexpr static std::uint32_t NtGdiRemoveMergeFont = 0x1307U;
    constexpr static std::uint32_t NtGdiResetDC = 0x1308U;
    constexpr static std::uint32_t NtGdiResizePalette = 0x1309U;
    constexpr static std::uint32_t NtGdiRoundRect = 0x130AU;
    constexpr static std::uint32_t NtGdiSTROBJ_bEnum = 0x130BU;
    constexpr static std::uint32_t NtGdiSTROBJ_bEnumPositionsOnly = 0x130CU;
    constexpr static std::uint32_t NtGdiSTROBJ_bGetAdvanceWidths = 0x130DU;
    constexpr static std::uint32_t NtGdiSTROBJ_dwGetCodePage = 0x130EU;
    constexpr static std::uint32_t NtGdiSTROBJ_vEnumStart = 0x130FU;
    constexpr static std::uint32_t NtGdiScaleRgn = 0x1310U;
    constexpr static std::uint32_t NtGdiScaleValues = 0x1311U;
    constexpr static std::uint32_t NtGdiScaleViewportExtEx = 0x1312U;
    constexpr static std::uint32_t NtGdiScaleWindowExtEx = 0x1313U;
    constexpr static std::uint32_t NtGdiSelectBrush = 0x1314U;
    constexpr static std::uint32_t NtGdiSelectClipPath = 0x1315U;
    constexpr static std::uint32_t NtGdiSelectPen = 0x1316U;
    constexpr static std::uint32_t NtGdiSetBitmapAttributes = 0x1317U;
    constexpr static std::uint32_t NtGdiSetBrushAttributes = 0x1318U;
    constexpr static std::uint32_t NtGdiSetColorAdjustment = 0x1319U;
    constexpr static std::uint32_t NtGdiSetColorSpace = 0x131AU;
    constexpr static std::uint32_t NtGdiSetFontXform = 0x131BU;
    constexpr static std::uint32_t NtGdiSetIcmMode = 0x131CU;
    constexpr static std::uint32_t NtGdiSetLinkedUFIs = 0x131DU;
    constexpr static std::uint32_t NtGdiSetMagicColors = 0x131EU;
    constexpr static std::uint32_t NtGdiSetOPMSigningKeyAndSequenceNumbers = 0x131FU;
    constexpr static std::uint32_t NtGdiSetPUMPDOBJ = 0x1320U;
    constexpr static std::uint32_t NtGdiSetPixelFormat = 0x1321U;
    constexpr static std::uint32_t NtGdiSetRectRgn = 0x1322U;
    constexpr static std::uint32_t NtGdiSetSizeDevice = 0x1323U;
    constexpr static std::uint32_t NtGdiSetSystemPaletteUse = 0x1324U;
    constexpr static std::uint32_t NtGdiSetTextJustification = 0x1325U;
    constexpr static std::uint32_t NtGdiSetUMPDSandboxState = 0x1326U;
    constexpr static std::uint32_t NtGdiStartDoc = 0x1327U;
    constexpr static std::uint32_t NtGdiStartPage = 0x1328U;
    constexpr static std::uint32_t NtGdiStrokeAndFillPath = 0x1329U;
    constexpr static std::uint32_t NtGdiStrokePath = 0x132AU;
    constexpr static std::uint32_t NtGdiSwapBuffers = 0x132BU;
    constexpr static std::uint32_t NtGdiTransparentBlt = 0x132CU;
    constexpr static std::uint32_t NtGdiUMPDEngFreeUserMem = 0x132DU;
    constexpr static std::uint32_t NtGdiUnloadPrinterDriver = 0x132EU;
    constexpr static std::uint32_t NtGdiUnmapMemFont = 0x132FU;
    constexpr static std::uint32_t NtGdiUpdateColors = 0x1330U;
    constexpr static std::uint32_t NtGdiUpdateTransform = 0x1331U;
    constexpr static std::uint32_t NtGdiWaitForTextReady = 0x1332U;
    constexpr static std::uint32_t NtGdiWidenPath = 0x1333U;
    constexpr static std::uint32_t NtGdiXFORMOBJ_bApplyXform = 0x1334U;
    constexpr static std::uint32_t NtGdiXFORMOBJ_iGetXform = 0x1335U;
    constexpr static std::uint32_t NtGdiXLATEOBJ_cGetPalette = 0x1336U;
    constexpr static std::uint32_t NtUserGetOwnerTransformedMonitorRect = 0x1337U;
    constexpr static std::uint32_t NtGdiXLATEOBJ_hGetColorTransform = 0x1338U;
    constexpr static std::uint32_t NtGdiXLATEOBJ_iXlate = 0x1339U;
    constexpr static std::uint32_t NtHWCursorUpdatePointer = 0x133AU;
    constexpr static std::uint32_t NtInputSpaceRegionFromPoint = 0x133BU;
    constexpr static std::uint32_t NtIsOneCoreTransformMode = 0x133CU;
    constexpr static std::uint32_t NtKSTInitialize = 0x133DU;
    constexpr static std::uint32_t NtKSTWait = 0x133EU;
    constexpr static std::uint32_t NtMITAccessibilityTimerNotification = 0x133FU;
    constexpr static std::uint32_t NtMITActivateInputProcessing = 0x1340U;
    constexpr static std::uint32_t NtMITConfigureVirtualTouchpad = 0x1341U;
    constexpr static std::uint32_t NtMITCoreMsgKOpenConnectionTo = 0x1342U;
    constexpr static std::uint32_t NtMITDeactivateInputProcessing = 0x1343U;
    constexpr static std::uint32_t NtMITDisableMouseIntercept = 0x1344U;
    constexpr static std::uint32_t NtMITDispatchCompletion = 0x1345U;
    constexpr static std::uint32_t NtMITEnableMouseIntercept = 0x1346U;
    constexpr static std::uint32_t NtMITGetCursorUpdateHandle = 0x1347U;
    constexpr static std::uint32_t NtMITInitMinuserThread = 0x1348U;
    constexpr static std::uint32_t NtMITMinuserSetInputTransformOffset = 0x1349U;
    constexpr static std::uint32_t NtMITMinuserWindowDestroyed = 0x134AU;
    constexpr static std::uint32_t NtMITPostMouseInputMessage = 0x134BU;
    constexpr static std::uint32_t NtMITPostThreadEventMessage = 0x134CU;
    constexpr static std::uint32_t NtMITPostWindowEventMessage = 0x134DU;
    constexpr static std::uint32_t NtMITPrepareReceiveInputMessage = 0x134EU;
    constexpr static std::uint32_t NtMITPrepareSendInputMessage = 0x134FU;
    constexpr static std::uint32_t NtMITProcessDelegateCapturedPointers = 0x1350U;
    constexpr static std::uint32_t NtMITSetInputCallbacks = 0x1351U;
    constexpr static std::uint32_t NtMITSetInputDelegationMode = 0x1352U;
    constexpr static std::uint32_t NtMITSetInputObservationState = 0x1353U;
    constexpr static std::uint32_t NtMITSetKeyboardInputRoutingPolicy = 0x1354U;
    constexpr static std::uint32_t NtMITSetKeyboardOverriderState = 0x1355U;
    constexpr static std::uint32_t NtMITSetLastInputRecipient = 0x1356U;
    constexpr static std::uint32_t NtMITSynthesizeKeyboardInput = 0x1357U;
    constexpr static std::uint32_t NtMITSynthesizeMouseInput = 0x1358U;
    constexpr static std::uint32_t NtMITSynthesizeTouchInput = 0x1359U;
    constexpr static std::uint32_t NtMITUninitMinuserThread = 0x135AU;
    constexpr static std::uint32_t NtMITUpdateInputGlobals = 0x135BU;
    constexpr static std::uint32_t NtMapVisualRelativePoints = 0x135CU;
    constexpr static std::uint32_t NtMinGetInputTransform = 0x135DU;
    constexpr static std::uint32_t NtMinInteropCoreMessagingWithInput = 0x135EU;
    constexpr static std::uint32_t NtMinQPeekForInput = 0x135FU;
    constexpr static std::uint32_t NtMinQSuspendInputProcessing = 0x1360U;
    constexpr static std::uint32_t NtMinQUpdateWakeMask = 0x1361U;
    constexpr static std::uint32_t NtModerncoreBeginLayoutUpdate = 0x1362U;
    constexpr static std::uint32_t NtModerncoreCreateDCompositionHwndTarget = 0x1363U;
    constexpr static std::uint32_t NtModerncoreCreateGDIHwndTarget = 0x1364U;
    constexpr static std::uint32_t NtModerncoreDestroyDCompositionHwndTarget = 0x1365U;
    constexpr static std::uint32_t NtModerncoreDestroyGDIHwndTarget = 0x1366U;
    constexpr static std::uint32_t NtModerncoreEnableResizeLayoutSynchronization = 0x1367U;
    constexpr static std::uint32_t NtModerncoreGetNavigationWindowVisual = 0x1368U;
    constexpr static std::uint32_t NtModerncoreGetResizeDCompositionSynchronizationObject = 0x1369U;
    constexpr static std::uint32_t NtModerncoreGetWindowContentVisual = 0x136AU;
    constexpr static std::uint32_t NtModerncoreIdleTimerThread = 0x136BU;
    constexpr static std::uint32_t NtModerncoreIsResizeLayoutSynchronizationEnabled = 0x136CU;
    constexpr static std::uint32_t NtModerncoreProcessConnect = 0x136DU;
    constexpr static std::uint32_t NtModerncoreRegisterEnhancedNavigationWindowHandle = 0x136EU;
    constexpr static std::uint32_t NtModerncoreRegisterNavigationWindowHandle = 0x136FU;
    constexpr static std::uint32_t NtModerncoreSetNavigationServiceSid = 0x1370U;
    constexpr static std::uint32_t NtModerncoreUnregisterNavigationWindowHandle = 0x1371U;
    constexpr static std::uint32_t NtNotifyPresentToCompositionSurface = 0x1372U;
    constexpr static std::uint32_t NtOpenCompositionSurfaceDirtyRegion = 0x1373U;
    constexpr static std::uint32_t NtOpenCompositionSurfaceRealizationInfo = 0x1374U;
    constexpr static std::uint32_t NtOpenCompositionSurfaceSectionInfo = 0x1375U;
    constexpr static std::uint32_t NtQueryCompositionInputIsImplicit = 0x1376U;
    constexpr static std::uint32_t NtQueryCompositionInputQueueAndTransform = 0x1377U;
    constexpr static std::uint32_t NtQueryCompositionInputSink = 0x1378U;
    constexpr static std::uint32_t NtQueryCompositionInputSinkLuid = 0x1379U;
    constexpr static std::uint32_t NtQueryCompositionInputSinkViewId = 0x137AU;
    constexpr static std::uint32_t NtQueryCompositionSurfaceBinding = 0x137BU;
    constexpr static std::uint32_t NtQueryCompositionSurfaceFrameRate = 0x137CU;
    constexpr static std::uint32_t NtQueryCompositionSurfaceHDRMetaData = 0x137DU;
    constexpr static std::uint32_t NtQueryCompositionSurfaceRenderingRealization = 0x137EU;
    constexpr static std::uint32_t NtQueryCompositionSurfaceStatistics = 0x137FU;
    constexpr static std::uint32_t NtRIMAddInputObserver = 0x1380U;
    constexpr static std::uint32_t NtRIMAreSiblingDevices = 0x1381U;
    constexpr static std::uint32_t NtRIMDeviceIoControl = 0x1382U;
    constexpr static std::uint32_t NtRIMEnableMonitorMappingForDevice = 0x1383U;
    constexpr static std::uint32_t NtRIMFreeInputBuffer = 0x1384U;
    constexpr static std::uint32_t NtRIMGetDevicePreparsedData = 0x1385U;
    constexpr static std::uint32_t NtRIMGetDevicePreparsedDataLockfree = 0x1386U;
    constexpr static std::uint32_t NtRIMGetDeviceProperties = 0x1387U;
    constexpr static std::uint32_t NtRIMGetDevicePropertiesLockfree = 0x1388U;
    constexpr static std::uint32_t NtRIMGetPhysicalDeviceRect = 0x1389U;
    constexpr static std::uint32_t NtRIMGetSourceProcessId = 0x138AU;
    constexpr static std::uint32_t NtRIMObserveNextInput = 0x138BU;
    constexpr static std::uint32_t NtRIMOnAsyncPnpWorkNotification = 0x138CU;
    constexpr static std::uint32_t NtRIMOnPnpNotification = 0x138DU;
    constexpr static std::uint32_t NtRIMOnTimerNotification = 0x138EU;
    constexpr static std::uint32_t NtRIMQueryDevicePath = 0x138FU;
    constexpr static std::uint32_t NtRIMReadInput = 0x1390U;
    constexpr static std::uint32_t NtRIMRegisterForInputEx = 0x1391U;
    constexpr static std::uint32_t NtRIMRemoveInputObserver = 0x1392U;
    constexpr static std::uint32_t NtRIMSetDeadzoneRotation = 0x1393U;
    constexpr static std::uint32_t NtRIMSetExtendedDeviceProperty = 0x1394U;
    constexpr static std::uint32_t NtRIMSetTestModeStatus = 0x1395U;
    constexpr static std::uint32_t NtRIMUnregisterForInput = 0x1396U;
    constexpr static std::uint32_t NtRIMUpdateInputObserverRegistration = 0x1397U;
    constexpr static std::uint32_t NtSetCompositionSurfaceAnalogExclusive = 0x1398U;
    constexpr static std::uint32_t NtSetCompositionSurfaceBufferUsage = 0x1399U;
    constexpr static std::uint32_t NtSetCompositionSurfaceDirectFlipState = 0x139AU;
    constexpr static std::uint32_t NtSetCompositionSurfaceFlipAwayFence = 0x139BU;
    constexpr static std::uint32_t NtSetCompositionSurfaceIndependentFlipInfo = 0x139CU;
    constexpr static std::uint32_t NtSetCompositionSurfaceStatistics = 0x139DU;
    constexpr static std::uint32_t NtSetCursorInputSpace = 0x139EU;
    constexpr static std::uint32_t NtSetPointerDeviceInputSpace = 0x139FU;
    constexpr static std::uint32_t NtSetShellCursorState = 0x13A0U;
    constexpr static std::uint32_t NtTokenManagerConfirmOutstandingAnalogToken = 0x13A1U;
    constexpr static std::uint32_t NtTokenManagerCreateCompositionTokenHandle = 0x13A2U;
    constexpr static std::uint32_t NtTokenManagerCreateFlipObjectReturnTokenHandle = 0x13A3U;
    constexpr static std::uint32_t NtTokenManagerCreateFlipObjectTokenHandle = 0x13A4U;
    constexpr static std::uint32_t NtTokenManagerGetAnalogExclusiveSurfaceUpdates = 0x13A5U;
    constexpr static std::uint32_t NtTokenManagerGetAnalogExclusiveTokenEvent = 0x13A6U;
    constexpr static std::uint32_t NtTokenManagerOpenSectionAndEvents = 0x13A7U;
    constexpr static std::uint32_t NtTokenManagerThread = 0x13A8U;
    constexpr static std::uint32_t NtUnBindCompositionSurface = 0x13A9U;
    constexpr static std::uint32_t NtUpdateInputSinkTransforms = 0x13AAU;
    constexpr static std::uint32_t NtUserAcquireIAMKey = 0x13ABU;
    constexpr static std::uint32_t NtUserAcquireInteractiveControlBackgroundAccess = 0x13ACU;
    constexpr static std::uint32_t NtUserAddClipboardFormatListener = 0x13ADU;
    constexpr static std::uint32_t NtUserAddVisualIdentifier = 0x13AEU;
    constexpr static std::uint32_t NtUserAllowSetForegroundWindow = 0x13AFU;
    constexpr static std::uint32_t NtUserApplyWindowAction = 0x13B0U;
    constexpr static std::uint32_t NtUserArrangeIconicWindows = 0x13B1U;
    constexpr static std::uint32_t NtUserAssociateInputContext = 0x13B2U;
    constexpr static std::uint32_t NtUserAutoPromoteMouseInPointer = 0x13B3U;
    constexpr static std::uint32_t NtUserAutoRotateScreen = 0x13B4U;
    constexpr static std::uint32_t NtUserBeginDeferWindowPos = 0x13B5U;
    constexpr static std::uint32_t NtUserBeginLayoutUpdate = 0x13B6U;
    constexpr static std::uint32_t NtUserBlockInput = 0x13B7U;
    constexpr static std::uint32_t NtUserBroadcastImeShowStatusChange = 0x13B8U;
    constexpr static std::uint32_t NtUserBroadcastThemeChangeEvent = 0x13B9U;
    constexpr static std::uint32_t NtUserBuildHimcList = 0x13BAU;
    constexpr static std::uint32_t NtUserBuildPropList = 0x13BBU;
    constexpr static std::uint32_t NtUserCalculatePopupWindowPosition = 0x13BCU;
    constexpr static std::uint32_t NtUserCanCurrentThreadChangeForeground = 0x13BDU;
    constexpr static std::uint32_t NtUserCancelQueueEventCompletionPacket = 0x13BEU;
    constexpr static std::uint32_t NtUserChangeDisplaySettings = 0x13BFU;
    constexpr static std::uint32_t NtUserChangeWindowMessageFilter = 0x13C0U;
    constexpr static std::uint32_t NtUserChangeWindowMessageFilterEx = 0x13C1U;
    constexpr static std::uint32_t NtUserCheckImeShowStatusInThread = 0x13C2U;
    constexpr static std::uint32_t NtUserCheckProcessForClipboardAccess = 0x13C3U;
    constexpr static std::uint32_t NtUserCheckProcessSession = 0x13C4U;
    constexpr static std::uint32_t NtUserCheckWindowThreadDesktop = 0x13C5U;
    constexpr static std::uint32_t NtUserChildWindowFromPointEx = 0x13C6U;
    constexpr static std::uint32_t NtUserCitSetInfo = 0x13C7U;
    constexpr static std::uint32_t NtUserClearForeground = 0x13C8U;
    constexpr static std::uint32_t NtUserClearWakeMask = 0x13C9U;
    constexpr static std::uint32_t NtUserClearWindowState = 0x13CAU;
    constexpr static std::uint32_t NtUserClipCursor = 0x13CBU;
    constexpr static std::uint32_t NtUserCompositionInputSinkLuidFromPoint = 0x13CCU;
    constexpr static std::uint32_t NtUserCompositionInputSinkViewInstanceIdFromPoint = 0x13CDU;
    constexpr static std::uint32_t NtUserConfigureActivationObject = 0x13CEU;
    constexpr static std::uint32_t NtUserConfirmResizeCommit = 0x13CFU;
    constexpr static std::uint32_t NtUserConvertPrimaryPointerToMouseDrag = 0x13D0U;
    constexpr static std::uint32_t NtUserConvertToInterceptWindow = 0x13D1U;
    constexpr static std::uint32_t NtUserCreateActivationObject = 0x13D2U;
    constexpr static std::uint32_t NtUserCreateBaseWindow = 0x13D3U;
    constexpr static std::uint32_t NtUserCreateDCompositionHwndTarget = 0x13D4U;
    constexpr static std::uint32_t NtUserCreateDesktopEx = 0x13D5U;
    constexpr static std::uint32_t NtUserCreateEmptyCursorObject = 0x13D6U;
    constexpr static std::uint32_t NtUserCreateInputContext = 0x13D7U;
    constexpr static std::uint32_t NtUserCreateLayoutSyncForHwnd = 0x13D8U;
    constexpr static std::uint32_t NtUserCreateMenu = 0x13D9U;
    constexpr static std::uint32_t NtUserCreatePalmRejectionDelayZone = 0x13DAU;
    constexpr static std::uint32_t NtUserCreatePopupMenu = 0x13DBU;
    constexpr static std::uint32_t NtUserCreateSyntheticPointerDevice2 = 0x13DCU;
    constexpr static std::uint32_t NtUserCreateSystemThreads = 0x13DDU;
    constexpr static std::uint32_t NtUserCreateWindowStation = 0x13DEU;
    constexpr static std::uint32_t NtUserCreateWindowStationEx = 0x13DFU;
    constexpr static std::uint32_t NtUserCsDdeUninitialize = 0x13E0U;
    constexpr static std::uint32_t NtUserCtxDisplayIOCtl = 0x13E1U;
    constexpr static std::uint32_t NtUserDWP_GetEnabledPopupOffset = 0x13E2U;
    constexpr static std::uint32_t NtUserDeferWindowDpiChanges = 0x13E3U;
    constexpr static std::uint32_t NtUserDeferWindowPosAndBand = 0x13E4U;
    constexpr static std::uint32_t NtUserDelegateCapturePointers = 0x13E5U;
    constexpr static std::uint32_t NtUserDelegateInput = 0x13E6U;
    constexpr static std::uint32_t NtUserDeregisterShellHookWindow = 0x13E7U;
    constexpr static std::uint32_t NtUserDestroyActivationObject = 0x13E8U;
    constexpr static std::uint32_t NtUserDestroyCaret = 0x13E9U;
    constexpr static std::uint32_t NtUserDestroyDCompositionHwndTarget = 0x13EAU;
    constexpr static std::uint32_t NtUserDestroyInputContext = 0x13EBU;
    constexpr static std::uint32_t NtUserDestroyPalmRejectionDelayZone = 0x13ECU;
    constexpr static std::uint32_t NtUserDisableImmersiveOwner = 0x13EDU;
    constexpr static std::uint32_t NtUserDisableProcessWindowFiltering = 0x13EEU;
    constexpr static std::uint32_t NtUserDisableProcessWindowsGhosting = 0x13EFU;
    constexpr static std::uint32_t NtUserDisableThreadIme = 0x13F0U;
    constexpr static std::uint32_t NtUserDiscardPointerFrameMessages = 0x13F1U;
    constexpr static std::uint32_t NtUserDisplayConfigGetDeviceInfo = 0x13F2U;
    constexpr static std::uint32_t NtUserDisplayConfigSetDeviceInfo = 0x13F3U;
    constexpr static std::uint32_t NtUserDoInitMessagePumpHook = 0x13F4U;
    constexpr static std::uint32_t NtUserDoMenuOperation = 0x13F5U;
    constexpr static std::uint32_t NtUserDoSoundConnect = 0x13F6U;
    constexpr static std::uint32_t NtUserDoSoundDisconnect = 0x13F7U;
    constexpr static std::uint32_t NtUserDoUninitMessagePumpHook = 0x13F8U;
    constexpr static std::uint32_t NtUserDownlevelTouchpad = 0x13F9U;
    constexpr static std::uint32_t NtUserDragDetect = 0x13FAU;
    constexpr static std::uint32_t NtUserDragObject = 0x13FBU;
    constexpr static std::uint32_t NtUserDrainThreadCoreMessagingCompletions = 0x13FCU;
    constexpr static std::uint32_t NtUserDrainThreadCoreMessagingCompletions2 = 0x13FDU;
    constexpr static std::uint32_t NtUserDrawAnimatedRects = 0x13FEU;
    constexpr static std::uint32_t NtUserDrawCaption = 0x13FFU;
    constexpr static std::uint32_t NtUserDrawCaptionTemp = 0x1400U;
    constexpr static std::uint32_t NtUserDrawMenuBar = 0x1401U;
    constexpr static std::uint32_t NtUserDrawMenuBarTemp = 0x1402U;
    constexpr static std::uint32_t NtUserDwmGetRemoteSessionOcclusionEvent = 0x1403U;
    constexpr static std::uint32_t NtUserDwmGetRemoteSessionOcclusionState = 0x1404U;
    constexpr static std::uint32_t NtUserDwmGetThreadDesktopID = 0x1405U;
    constexpr static std::uint32_t NtUserDwmKernelShutdown = 0x1406U;
    constexpr static std::uint32_t NtUserDwmKernelStartup = 0x1407U;
    constexpr static std::uint32_t NtUserDwmLockScreenUpdates = 0x1408U;
    constexpr static std::uint32_t NtUserDwmValidateWindow = 0x1409U;
    constexpr static std::uint32_t NtUserDwmWindowNotificationsEnabled = 0x140AU;
    constexpr static std::uint32_t NtUserEnableChildWindowDpiMessage = 0x140BU;
    constexpr static std::uint32_t NtUserEnableIAMAccess = 0x140CU;
    constexpr static std::uint32_t NtUserEnableModernAppWindowKeyboardIntercept = 0x140DU;
    constexpr static std::uint32_t NtUserEnableMouseInPointer = 0x140EU;
    constexpr static std::uint32_t NtUserEnableMouseInPointerForThread = 0x140FU;
    constexpr static std::uint32_t NtUserEnableMouseInPointerForWindow = 0x1410U;
    constexpr static std::uint32_t NtUserEnableMouseInputForCursorSuppression = 0x1411U;
    constexpr static std::uint32_t NtUserEnableNonClientDpiScaling = 0x1412U;
    constexpr static std::uint32_t NtUserEnableResizeLayoutSynchronization = 0x1413U;
    constexpr static std::uint32_t NtUserEnableSessionForMMCSS = 0x1414U;
    constexpr static std::uint32_t NtUserEnableShellWindowManagementBehavior = 0x1415U;
    constexpr static std::uint32_t NtUserEnableSoftwareCursorForScreenCapture = 0x1416U;
    constexpr static std::uint32_t NtUserEnableSynchronizedLayout = 0x1417U;
    constexpr static std::uint32_t NtUserEnableTouchPad = 0x1418U;
    constexpr static std::uint32_t NtUserEnableWindow = 0x1419U;
    constexpr static std::uint32_t NtUserEnableWindowGDIScaledDpiMessage = 0x141AU;
    constexpr static std::uint32_t NtUserSetSensorPresence = 0x141BU;
    constexpr static std::uint32_t NtUserEnableWindowResizeOptimization = 0x141CU;
    constexpr static std::uint32_t NtUserEnableWindowShellWindowManagementBehavior = 0x141DU;
    constexpr static std::uint32_t NtUserEndMenu = 0x141EU;
    constexpr static std::uint32_t NtUserEnsureDpiDepSysMetCacheForPlateau = 0x141FU;
    constexpr static std::uint32_t NtUserEnsureDpiMetricsForDpi = 0x1420U;
    constexpr static std::uint32_t NtUserEnsureDpiServerInfoForDpi = 0x1421U;
    constexpr static std::uint32_t NtUserEnsureOemBitmapInfoForDpi = 0x1422U;
    constexpr static std::uint32_t NtUserEnterMoveSizeLoop = 0x1423U;
    constexpr static std::uint32_t NtUserEnumClipboardFormats = 0x1424U;
    constexpr static std::uint32_t NtUserEvent = 0x1425U;
    constexpr static std::uint32_t NtUserFlashWindowEx = 0x1426U;
    constexpr static std::uint32_t NtUserForceEnableNumpadTranslation = 0x1427U;
    constexpr static std::uint32_t NtUserForceWindowToDpiForTest = 0x1428U;
    constexpr static std::uint32_t NtUserFrostCrashedWindow = 0x1429U;
    constexpr static std::uint32_t NtUserFunctionalizeDisplayConfig = 0x142AU;
    constexpr static std::uint32_t NtUserGetActiveProcessesDpis = 0x142BU;
    constexpr static std::uint32_t NtUserGetAppImeLevel = 0x142CU;
    constexpr static std::uint32_t NtUserGetAutoRotationState = 0x142DU;
    constexpr static std::uint32_t NtUserGetCIMSSM = 0x142EU;
    constexpr static std::uint32_t NtUserGetCaretPos = 0x142FU;
    constexpr static std::uint32_t NtUserGetClassIcoCur = 0x1430U;
    constexpr static std::uint32_t NtUserGetClipCursor = 0x1431U;
    constexpr static std::uint32_t NtUserGetClipboardAccessToken = 0x1432U;
    constexpr static std::uint32_t NtUserGetClipboardMetadata = 0x1433U;
    constexpr static std::uint32_t NtUserGetClipboardViewer = 0x1434U;
    constexpr static std::uint32_t NtUserGetComboBoxInfo = 0x1435U;
    constexpr static std::uint32_t NtUserGetCurrentDpiInfoForWindow = 0x1436U;
    constexpr static std::uint32_t NtUserGetCurrentInputMessageSource = 0x1437U;
    constexpr static std::uint32_t NtUserGetCursor = 0x1438U;
    constexpr static std::uint32_t NtUserGetCursorInfo = 0x1439U;
    constexpr static std::uint32_t NtUserGetCursorPos = 0x143AU;
    constexpr static std::uint32_t NtUserGetDCompositionHwndBitmap = 0x143BU;
    constexpr static std::uint32_t NtUserGetDManipHookInitFunction = 0x143CU;
    constexpr static std::uint32_t NtUserGetDesktopID = 0x143DU;
    constexpr static std::uint32_t NtUserGetDesktopVisualTransform = 0x143EU;
    constexpr static std::uint32_t NtUserGetDeviceChangeInfo = 0x143FU;
    constexpr static std::uint32_t NtUserGetDisplayAutoRotationPreferences = 0x1440U;
    constexpr static std::uint32_t NtUserGetDisplayAutoRotationPreferencesByProcessId = 0x1441U;
    constexpr static std::uint32_t NtUserGetDisplayConfigBufferSizes = 0x1442U;
    constexpr static std::uint32_t NtUserGetDpiForCurrentProcess = 0x1443U;
    constexpr static std::uint32_t NtUserGetDpiForMonitor = 0x1444U;
    constexpr static std::uint32_t NtUserGetDwmCursorShape = 0x1445U;
    constexpr static std::uint32_t NtUserGetExtendedPointerDeviceProperty = 0x1446U;
    constexpr static std::uint32_t NtUserGetGestureConfig = 0x1447U;
    constexpr static std::uint32_t NtUserGetGestureExtArgs = 0x1448U;
    constexpr static std::uint32_t NtUserGetGestureInfo = 0x1449U;
    constexpr static std::uint32_t NtUserGetGuiResources = 0x144AU;
    constexpr static std::uint32_t NtUserGetHDevName = 0x144BU;
    constexpr static std::uint32_t NtUserGetHimetricScaleFactorFromPixelLocation = 0x144CU;
    constexpr static std::uint32_t NtUserGetIMEShowStatus = 0x144DU;
    constexpr static std::uint32_t NtUserGetImeHotKey = 0x144EU;
    constexpr static std::uint32_t NtUserGetImeInfoEx = 0x144FU;
    constexpr static std::uint32_t NtUserGetInputContainerId = 0x1450U;
    constexpr static std::uint32_t NtUserGetInputDesktop = 0x1451U;
    constexpr static std::uint32_t NtUserGetInputEvent = 0x1452U;
    constexpr static std::uint32_t NtUserGetInputLocaleInfo = 0x1453U;
    constexpr static std::uint32_t NtUserGetInteractiveControlDeviceInfo = 0x1454U;
    constexpr static std::uint32_t NtUserGetInteractiveControlInfo = 0x1455U;
    constexpr static std::uint32_t NtUserGetInteractiveCtrlSupportedWaveforms = 0x1456U;
    constexpr static std::uint32_t NtUserGetKeyNameText = 0x1457U;
    constexpr static std::uint32_t NtUserGetKeyboardInputThreadId = 0x1458U;
    constexpr static std::uint32_t NtUserGetKeyboardLayout = 0x1459U;
    constexpr static std::uint32_t NtUserGetKeyboardLayoutName = 0x145AU;
    constexpr static std::uint32_t NtUserGetKeyboardType = 0x145BU;
    constexpr static std::uint32_t NtUserGetLatestInputMessageData = 0x145CU;
    constexpr static std::uint32_t NtUserGetLayeredWindowAttributes = 0x145DU;
    constexpr static std::uint32_t NtUserGetListBoxInfo = 0x145EU;
    constexpr static std::uint32_t NtUserGetMenuIndex = 0x145FU;
    constexpr static std::uint32_t NtUserGetMenuItemRect = 0x1460U;
    constexpr static std::uint32_t NtUserGetMessagePos = 0x1461U;
    constexpr static std::uint32_t NtUserGetMinuserIdForBaseWindow = 0x1462U;
    constexpr static std::uint32_t NtUserGetModernAppWindow = 0x1463U;
    constexpr static std::uint32_t NtUserGetMouseMovePointsEx = 0x1464U;
    constexpr static std::uint32_t NtUserGetOemBitmapSize = 0x1465U;
    constexpr static std::uint32_t NtUserGetPhysicalDeviceRect = 0x1466U;
    constexpr static std::uint32_t NtUserGetPointerCursorId = 0x1467U;
    constexpr static std::uint32_t NtUserGetPointerDevice = 0x1468U;
    constexpr static std::uint32_t NtUserGetPointerDeviceCursors = 0x1469U;
    constexpr static std::uint32_t NtUserGetPointerDeviceInputSpace = 0x146AU;
    constexpr static std::uint32_t NtUserGetPointerDeviceOrientation = 0x146BU;
    constexpr static std::uint32_t NtUserGetPointerDeviceProperties = 0x146CU;
    constexpr static std::uint32_t NtUserGetPointerDeviceRects = 0x146DU;
    constexpr static std::uint32_t NtUserGetPointerDevices = 0x146EU;
    constexpr static std::uint32_t NtUserGetPointerFrameTimes = 0x146FU;
    constexpr static std::uint32_t NtUserGetPointerIdForPromotion = 0x1470U;
    constexpr static std::uint32_t NtUserGetPointerInfoList = 0x1471U;
    constexpr static std::uint32_t NtUserGetPointerInputTransform = 0x1472U;
    constexpr static std::uint32_t NtUserGetPointerProprietaryId = 0x1473U;
    constexpr static std::uint32_t NtUserGetPointerType = 0x1474U;
    constexpr static std::uint32_t NtUserGetPriorityClipboardFormat = 0x1475U;
    constexpr static std::uint32_t NtUserGetProcessDefaultLayout = 0x1476U;
    constexpr static std::uint32_t NtUserGetProcessDpiAwarenessContext = 0x1477U;
    constexpr static std::uint32_t NtUserGetProcessUIContextInformation = 0x1478U;
    constexpr static std::uint32_t NtUserGetProp2 = 0x1479U;
    constexpr static std::uint32_t NtUserGetQueueIocp = 0x147AU;
    constexpr static std::uint32_t NtUserGetQueueStatus = 0x147BU;
    constexpr static std::uint32_t NtUserGetQueueStatusReadonly = 0x147CU;
    constexpr static std::uint32_t NtUserGetRawInputBuffer = 0x147DU;
    constexpr static std::uint32_t NtUserGetRawInputData = 0x147EU;
    constexpr static std::uint32_t NtUserGetRawInputDeviceInfo = 0x147FU;
    constexpr static std::uint32_t NtUserGetRawInputDeviceList = 0x1480U;
    constexpr static std::uint32_t NtUserGetRawPointerDeviceData = 0x1481U;
    constexpr static std::uint32_t NtUserGetRegisteredRawInputDevices = 0x1482U;
    constexpr static std::uint32_t NtUserGetRequiredCursorSizes = 0x1483U;
    constexpr static std::uint32_t NtUserGetResizeDCompositionSynchronizationObject = 0x1484U;
    constexpr static std::uint32_t NtUserGetSendMessageReceiver = 0x1485U;
    constexpr static std::uint32_t NtUserGetSharedWindowData = 0x1486U;
    constexpr static std::uint32_t NtUserGetSysMenuOffset = 0x1487U;
    constexpr static std::uint32_t NtUserGetSystemContentRects = 0x1488U;
    constexpr static std::uint32_t NtUserGetSystemDpiForProcess = 0x1489U;
    constexpr static std::uint32_t NtUserGetTopLevelWindow = 0x148AU;
    constexpr static std::uint32_t NtUserGetTouchInputInfo = 0x148BU;
    constexpr static std::uint32_t NtUserGetTouchValidationStatus = 0x148CU;
    constexpr static std::uint32_t NtUserGetUniformSpaceMapping = 0x148DU;
    constexpr static std::uint32_t NtUserGetUnpredictedMessagePos = 0x148EU;
    constexpr static std::uint32_t NtUserGetUpdatedClipboardFormats = 0x148FU;
    constexpr static std::uint32_t NtUserGetWOWClass = 0x1490U;
    constexpr static std::uint32_t NtUserGetWinStationInfo = 0x1491U;
    constexpr static std::uint32_t NtUserGetWindowBand = 0x1492U;
    constexpr static std::uint32_t NtUserGetWindowCompositionAttribute = 0x1493U;
    constexpr static std::uint32_t NtUserGetWindowCompositionInfo = 0x1494U;
    constexpr static std::uint32_t NtUserGetWindowContextHelpId = 0x1495U;
    constexpr static std::uint32_t NtUserGetWindowDisplayAffinity = 0x1496U;
    constexpr static std::uint32_t NtUserGetWindowFeedbackSetting = 0x1497U;
    constexpr static std::uint32_t NtUserGetWindowMinimizeRect = 0x1498U;
    constexpr static std::uint32_t NtUserGetWindowProcessHandle = 0x1499U;
    constexpr static std::uint32_t NtUserGetWindowRgnEx = 0x149AU;
    constexpr static std::uint32_t NtUserGetWindowThreadProcessId = 0x149BU;
    constexpr static std::uint32_t NtUserGetWindowTrackInfoAsync = 0x149CU;
    constexpr static std::uint32_t NtUserGhostWindowFromHungWindow = 0x149DU;
    constexpr static std::uint32_t NtUserHandleDelegatedInput = 0x149EU;
    constexpr static std::uint32_t NtUserHandleSystemThreadCreationFailure = 0x149FU;
    constexpr static std::uint32_t NtUserHardErrorControl = 0x14A0U;
    constexpr static std::uint32_t NtUserHideCursorNoCapture = 0x14A1U;
    constexpr static std::uint32_t NtUserHidePointerContactVisualization = 0x14A2U;
    constexpr static std::uint32_t NtUserHiliteMenuItem = 0x14A3U;
    constexpr static std::uint32_t NtUserHungWindowFromGhostWindow = 0x14A4U;
    constexpr static std::uint32_t NtUserHwndQueryRedirectionInfo = 0x14A5U;
    constexpr static std::uint32_t NtUserHwndSetRedirectionInfo = 0x14A6U;
    constexpr static std::uint32_t NtUserImpersonateDdeClientWindow = 0x14A7U;
    constexpr static std::uint32_t NtUserInheritWindowMonitor = 0x14A8U;
    constexpr static std::uint32_t NtUserInitAnsiOem = 0x14A9U;
    constexpr static std::uint32_t NtUserInitThreadCoreMessagingIocp = 0x14AAU;
    constexpr static std::uint32_t NtUserInitThreadCoreMessagingIocp2 = 0x14ABU;
    constexpr static std::uint32_t NtUserInitialize = 0x14ACU;
    constexpr static std::uint32_t NtUserInitializeClientPfnArrays = 0x14ADU;
    constexpr static std::uint32_t NtUserInitializeGenericHidInjection = 0x14AEU;
    constexpr static std::uint32_t NtUserInitializeInputDeviceInjection = 0x14AFU;
    constexpr static std::uint32_t NtUserInitializeTouchInjection = 0x14B0U;
    constexpr static std::uint32_t NtUserInitializeUserModeMenus = 0x14B1U;
    constexpr static std::uint32_t NtUserInjectDeviceInput = 0x14B2U;
    constexpr static std::uint32_t NtUserInjectGenericHidInput = 0x14B3U;
    constexpr static std::uint32_t NtUserInjectGesture = 0x14B4U;
    constexpr static std::uint32_t NtUserInjectKeyboardInput = 0x14B5U;
    constexpr static std::uint32_t NtUserInjectMouseInput = 0x14B6U;
    constexpr static std::uint32_t NtUserInjectPointerInput = 0x14B7U;
    constexpr static std::uint32_t NtUserInjectTouchInput = 0x14B8U;
    constexpr static std::uint32_t NtUserInjectTouchpadAction = 0x14B9U;
    constexpr static std::uint32_t NtUserInteractiveControlQueryUsage = 0x14BAU;
    constexpr static std::uint32_t NtUserInternalGetWindowIcon = 0x14BBU;
    constexpr static std::uint32_t NtUserInternalToUnicode = 0x14BCU;
    constexpr static std::uint32_t NtUserIsChildWindowDpiMessageEnabled = 0x14BDU;
    constexpr static std::uint32_t NtUserIsInterceptWindow = 0x14BEU;
    constexpr static std::uint32_t NtUserIsMouseInPointerEnabled = 0x14BFU;
    constexpr static std::uint32_t NtUserIsMouseInputEnabled = 0x14C0U;
    constexpr static std::uint32_t NtUserIsNonClientDpiScalingEnabled = 0x14C1U;
    constexpr static std::uint32_t NtUserIsResizeLayoutSynchronizationEnabled = 0x14C2U;
    constexpr static std::uint32_t NtUserIsTopLevelWindow = 0x14C3U;
    constexpr static std::uint32_t NtUserIsTouchWindow = 0x14C4U;
    constexpr static std::uint32_t NtUserIsUtilitySession = 0x14C5U;
    constexpr static std::uint32_t NtUserIsWindowBroadcastingDpiToChildren = 0x14C6U;
    constexpr static std::uint32_t NtUserIsWindowDisplayChangeSuppressed = 0x14C7U;
    constexpr static std::uint32_t NtUserIsWindowGDIScaledDpiMessageEnabled = 0x14C8U;
    constexpr static std::uint32_t NtUserKillSystemTimer = 0x14C9U;
    constexpr static std::uint32_t NtUserLW_LoadFonts = 0x14CAU;
    constexpr static std::uint32_t NtUserLayoutCompleted = 0x14CBU;
    constexpr static std::uint32_t NtUserLinkDpiCursor = 0x14CCU;
    constexpr static std::uint32_t NtUserLoadCursorsAndIcons = 0x14CDU;
    constexpr static std::uint32_t NtUserLoadKeyboardLayoutEx = 0x14CEU;
    constexpr static std::uint32_t NtUserLoadUserApiHook = 0x14CFU;
    constexpr static std::uint32_t NtUserLockCursor = 0x14D0U;
    constexpr static std::uint32_t NtUserLockSetForegroundWindow = 0x14D1U;
    constexpr static std::uint32_t NtUserLockWindowStation = 0x14D2U;
    constexpr static std::uint32_t NtUserLockWorkStation = 0x14D3U;
    constexpr static std::uint32_t NtUserLogicalToPerMonitorDPIPhysicalPoint = 0x14D4U;
    constexpr static std::uint32_t NtUserLogicalToPhysicalDpiPointForWindow = 0x14D5U;
    constexpr static std::uint32_t NtUserLogicalToPhysicalPoint = 0x14D6U;
    constexpr static std::uint32_t NtUserMNDragLeave = 0x14D7U;
    constexpr static std::uint32_t NtUserMNDragOver = 0x14D8U;
    constexpr static std::uint32_t NtUserMagControl = 0x14D9U;
    constexpr static std::uint32_t NtUserMagGetContextInformation = 0x14DAU;
    constexpr static std::uint32_t NtUserMagSetContextInformation = 0x14DBU;
    constexpr static std::uint32_t NtUserMapDesktopObject = 0x14DCU;
    constexpr static std::uint32_t NtUserMapPointsByVisualIdentifier = 0x14DDU;
    constexpr static std::uint32_t NtUserMarkWindowForRawMouse = 0x14DEU;
    constexpr static std::uint32_t NtUserMenuItemFromPoint = 0x14DFU;
    constexpr static std::uint32_t NtUserMessageBeep = 0x14E0U;
    constexpr static std::uint32_t NtUserMinInitialize = 0x14E1U;
    constexpr static std::uint32_t NtUserMinMaximize = 0x14E2U;
    constexpr static std::uint32_t NtUserModifyWindowTouchCapability = 0x14E3U;
    constexpr static std::uint32_t NtUserMsgWaitForMultipleObjectsEx = 0x14E4U;
    constexpr static std::uint32_t NtUserNavigateFocus = 0x14E5U;
    constexpr static std::uint32_t NtUserNlsKbdSendIMENotification = 0x14E6U;
    constexpr static std::uint32_t NtUserNotifyIMEStatus = 0x14E7U;
    constexpr static std::uint32_t NtUserNotifyOverlayWindow = 0x14E8U;
    constexpr static std::uint32_t NtUserOpenInputDesktop = 0x14E9U;
    constexpr static std::uint32_t NtUserOpenThreadDesktop = 0x14EAU;
    constexpr static std::uint32_t NtUserPaintMonitor = 0x14EBU;
    constexpr static std::uint32_t NtUserPerMonitorDPIPhysicalToLogicalPoint = 0x14ECU;
    constexpr static std::uint32_t NtUserPhysicalToLogicalDpiPointForWindow = 0x14EDU;
    constexpr static std::uint32_t NtUserPhysicalToLogicalPoint = 0x14EEU;
    constexpr static std::uint32_t NtUserPlayEventSound = 0x14EFU;
    constexpr static std::uint32_t NtUserPostKeyboardInputMessage = 0x14F0U;
    constexpr static std::uint32_t NtUserPostQuitMessage = 0x14F1U;
    constexpr static std::uint32_t NtUserPrepareForLogoff = 0x14F2U;
    constexpr static std::uint32_t NtUserPrintWindow = 0x14F3U;
    constexpr static std::uint32_t NtUserProcessInkFeedbackCommand = 0x14F4U;
    constexpr static std::uint32_t NtUserPromoteMouseInPointer = 0x14F5U;
    constexpr static std::uint32_t NtUserPromotePointer = 0x14F6U;
    constexpr static std::uint32_t NtUserQueryBSDRWindow = 0x14F7U;
    constexpr static std::uint32_t NtUserQueryDisplayConfig = 0x14F8U;
    constexpr static std::uint32_t NtUserQueryInformationThread = 0x14F9U;
    constexpr static std::uint32_t NtUserQueryInputContext = 0x14FAU;
    constexpr static std::uint32_t NtUserRaiseLowerShellWindow = 0x14FBU;
    constexpr static std::uint32_t NtUserRealChildWindowFromPoint = 0x14FCU;
    constexpr static std::uint32_t NtUserRealWaitMessageEx = 0x14FDU;
    constexpr static std::uint32_t NtUserRealizePalette = 0x14FEU;
    constexpr static std::uint32_t NtUserReassociateQueueEventCompletionPacket = 0x14FFU;
    constexpr static std::uint32_t NtUserRedrawFrame = 0x1500U;
    constexpr static std::uint32_t NtUserRedrawFrameAndHook = 0x1501U;
    constexpr static std::uint32_t NtUserRedrawTitle = 0x1502U;
    constexpr static std::uint32_t NtUserRegisterBSDRWindow = 0x1503U;
    constexpr static std::uint32_t NtUserRegisterCloakedNotification = 0x1504U;
    constexpr static std::uint32_t NtUserRegisterCoreMessagingEndPoint = 0x1505U;
    constexpr static std::uint32_t NtUserRegisterDManipHook = 0x1506U;
    constexpr static std::uint32_t NtUserRegisterEdgy = 0x1507U;
    constexpr static std::uint32_t NtUserRegisterErrorReportingDialog = 0x1508U;
    constexpr static std::uint32_t NtUserRegisterForCustomDockTargets = 0x1509U;
    constexpr static std::uint32_t NtUserRegisterForTooltipDismissNotification = 0x150AU;
    constexpr static std::uint32_t NtUserRegisterGhostWindow = 0x150BU;
    constexpr static std::uint32_t NtUserRegisterHotKey = 0x150CU;
    constexpr static std::uint32_t NtUserRegisterLPK = 0x150DU;
    constexpr static std::uint32_t NtUserRegisterLogonProcess = 0x150EU;
    constexpr static std::uint32_t NtUserRegisterManipulationThread = 0x150FU;
    constexpr static std::uint32_t NtUserRegisterPointerDeviceNotifications = 0x1510U;
    constexpr static std::uint32_t NtUserRegisterPointerInputTarget = 0x1511U;
    constexpr static std::uint32_t NtUserRegisterRawInputDevices = 0x1512U;
    constexpr static std::uint32_t NtUserRegisterServicesProcess = 0x1513U;
    constexpr static std::uint32_t NtUserRegisterSessionPort = 0x1514U;
    constexpr static std::uint32_t NtUserRegisterShellHookWindow = 0x1515U;
    constexpr static std::uint32_t NtUserRegisterSiblingFrostWindow = 0x1516U;
    constexpr static std::uint32_t NtUserRegisterSystemThread = 0x1517U;
    constexpr static std::uint32_t NtUserRegisterTasklist = 0x1518U;
    constexpr static std::uint32_t NtUserRegisterTouchHitTestingWindow = 0x1519U;
    constexpr static std::uint32_t NtUserRegisterTouchPadCapable = 0x151AU;
    constexpr static std::uint32_t NtUserRegisterTouchpadCapableWindow = 0x151BU;
    constexpr static std::uint32_t NtUserRegisterUserApiHook = 0x151CU;
    constexpr static std::uint32_t NtUserRegisterWindowArrangementCallout = 0x151DU;
    constexpr static std::uint32_t NtUserReleaseCapture = 0x151EU;
    constexpr static std::uint32_t NtUserReleaseDC = 0x151FU;
    constexpr static std::uint32_t NtUserReleaseDwmHitTestWaiters = 0x1520U;
    constexpr static std::uint32_t NtUserRemoteConnect = 0x1521U;
    constexpr static std::uint32_t NtUserRemoteConnectState = 0x1522U;
    constexpr static std::uint32_t NtUserRemoteConsoleShadowStop = 0x1523U;
    constexpr static std::uint32_t NtUserRemoteDisconnect = 0x1524U;
    constexpr static std::uint32_t NtUserRemoteNotify = 0x1525U;
    constexpr static std::uint32_t NtUserRemotePassthruDisable = 0x1526U;
    constexpr static std::uint32_t NtUserRemotePassthruEnable = 0x1527U;
    constexpr static std::uint32_t NtUserRemoteReconnect = 0x1528U;
    constexpr static std::uint32_t NtUserRemoteRedrawRectangle = 0x1529U;
    constexpr static std::uint32_t NtUserRemoteRedrawScreen = 0x152AU;
    constexpr static std::uint32_t NtUserRemoteShadowCleanup = 0x152BU;
    constexpr static std::uint32_t NtUserRemoteShadowSetup = 0x152CU;
    constexpr static std::uint32_t NtUserRemoteShadowStart = 0x152DU;
    constexpr static std::uint32_t NtUserRemoteShadowStop = 0x152EU;
    constexpr static std::uint32_t NtUserRemoteStopScreenUpdates = 0x152FU;
    constexpr static std::uint32_t NtUserRemoteThinwireStats = 0x1530U;
    constexpr static std::uint32_t NtUserRemoveClipboardFormatListener = 0x1531U;
    constexpr static std::uint32_t NtUserRemoveInjectionDevice = 0x1532U;
    constexpr static std::uint32_t NtUserRemoveQueueCompletion = 0x1533U;
    constexpr static std::uint32_t NtUserRemoveVisualIdentifier = 0x1534U;
    constexpr static std::uint32_t NtUserReplyMessage = 0x1535U;
    constexpr static std::uint32_t NtUserReportInertia = 0x1536U;
    constexpr static std::uint32_t NtUserRequestLowLatencyProfile = 0x1537U;
    constexpr static std::uint32_t NtUserResetDblClk = 0x1538U;
    constexpr static std::uint32_t NtUserResolveDesktopForWOW = 0x1539U;
    constexpr static std::uint32_t NtUserRestoreWindowDpiChanges = 0x153AU;
    constexpr static std::uint32_t NtUserScaleSystemMetricForDPIWithoutCache = 0x153BU;
    constexpr static std::uint32_t NtUserScheduleDispatchNotification = 0x153CU;
    constexpr static std::uint32_t NtUserSendEventMessage = 0x153DU;
    constexpr static std::uint32_t NtUserSendInteractiveControlHapticsReport = 0x153EU;
    constexpr static std::uint32_t NtUserSetActivationFilter = 0x153FU;
    constexpr static std::uint32_t NtUserSetActiveProcessForMonitor = 0x1540U;
    constexpr static std::uint32_t NtUserSetAdditionalForegroundBoostProcesses = 0x1541U;
    constexpr static std::uint32_t NtUserSetAdditionalPowerThrottlingProcess = 0x1542U;
    constexpr static std::uint32_t NtUserSetAppImeLevel = 0x1543U;
    constexpr static std::uint32_t NtUserSetAutoRotation = 0x1544U;
    constexpr static std::uint32_t NtUserSetBridgeWindowChild = 0x1545U;
    constexpr static std::uint32_t NtUserSetBrokeredForeground = 0x1546U;
    constexpr static std::uint32_t NtUserSetCalibrationData = 0x1547U;
    constexpr static std::uint32_t NtUserSetCancelRotationDelayHintWindow = 0x1548U;
    constexpr static std::uint32_t NtUserSetCaretBlinkTime = 0x1549U;
    constexpr static std::uint32_t NtUserSetCaretPos = 0x154AU;
    constexpr static std::uint32_t NtUserSetChildWindowNoActivate = 0x154BU;
    constexpr static std::uint32_t NtUserSetClassWord = 0x154CU;
    constexpr static std::uint32_t NtUserSetCoreWindow = 0x154DU;
    constexpr static std::uint32_t NtUserSetCoreWindowPartner = 0x154EU;
    constexpr static std::uint32_t NtUserSetCoveredWindowStates = 0x154FU;
    constexpr static std::uint32_t NtUserSetCursorIconDataEx = 0x1550U;
    constexpr static std::uint32_t NtUserSetCursorPos = 0x1551U;
    constexpr static std::uint32_t NtUserSetDesktopColorTransform = 0x1552U;
    constexpr static std::uint32_t NtUserSetDesktopVisualInputSink = 0x1553U;
    constexpr static std::uint32_t NtUserSetDialogControlDpiChangeBehavior = 0x1554U;
    constexpr static std::uint32_t NtUserSetDialogPointer = 0x1555U;
    constexpr static std::uint32_t NtUserSetDialogSystemMenu = 0x1556U;
    constexpr static std::uint32_t NtUserSetDisplayAutoRotationPreferences = 0x1557U;
    constexpr static std::uint32_t NtUserSetDisplayConfig = 0x1558U;
    constexpr static std::uint32_t NtUserSetDisplayMapping = 0x1559U;
    constexpr static std::uint32_t NtUserSetDoubleClickTime = 0x155AU;
    constexpr static std::uint32_t NtUserSetDpiForWindow = 0x155BU;
    constexpr static std::uint32_t NtUserSetFeatureReportResponse = 0x155CU;
    constexpr static std::uint32_t NtUserSetForegroundRedirectionForActivationObject = 0x155DU;
    constexpr static std::uint32_t NtUserSetForegroundWindow = 0x155EU;
    constexpr static std::uint32_t NtUserSetForegroundWindowForApplication = 0x155FU;
    constexpr static std::uint32_t NtUserSetFullscreenMagnifierOffsetsDWMUpdated = 0x1560U;
    constexpr static std::uint32_t NtUserSetGUISystemInformation = 0x1561U;
    constexpr static std::uint32_t NtUserSetGestureConfig = 0x1562U;
    constexpr static std::uint32_t NtUserSetImeHotKey = 0x1563U;
    constexpr static std::uint32_t NtUserSetImeInfoEx = 0x1564U;
    constexpr static std::uint32_t NtUserSetImeOwnerWindow = 0x1565U;
    constexpr static std::uint32_t NtUserSetInputServiceState = 0x1566U;
    constexpr static std::uint32_t NtUserSetInteractiveControlFocus = 0x1567U;
    constexpr static std::uint32_t NtUserSetInteractiveCtrlRotationAngle = 0x1568U;
    constexpr static std::uint32_t NtUserSetInternalWindowPos = 0x1569U;
    constexpr static std::uint32_t NtUserSetJobUILimits = 0x156AU;
    constexpr static std::uint32_t NtUserSetLayeredWindowAttributes = 0x156BU;
    constexpr static std::uint32_t NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated = 0x156CU;
    constexpr static std::uint32_t NtUserSetManipulationInputTarget = 0x156DU;
    constexpr static std::uint32_t NtUserSetMaxTouchpadSensitivity = 0x156EU;
    constexpr static std::uint32_t NtUserSetMenu = 0x156FU;
    constexpr static std::uint32_t NtUserSetMenuContextHelpId = 0x1570U;
    constexpr static std::uint32_t NtUserSetMenuFlagRtoL = 0x1571U;
    constexpr static std::uint32_t NtUserSetMessageExtraInfo = 0x1572U;
    constexpr static std::uint32_t NtUserSetMirrorRendering = 0x1573U;
    constexpr static std::uint32_t NtUserSetModernAppWindow = 0x1574U;
    constexpr static std::uint32_t NtUserSetMonitorWorkArea = 0x1575U;
    constexpr static std::uint32_t NtUserSetMsgBox = 0x1576U;
    constexpr static std::uint32_t NtUserSetObjectInformation = 0x1577U;
    constexpr static std::uint32_t NtUserSetProcessDefaultLayout = 0x1578U;
    constexpr static std::uint32_t NtUserSetProcessDpiAwarenessContext = 0x1579U;
    constexpr static std::uint32_t NtUserSetProcessInteractionFlags = 0x157AU;
    constexpr static std::uint32_t NtUserSetProcessLaunchForegroundPolicy = 0x157BU;
    constexpr static std::uint32_t NtUserSetProcessMousewheelRoutingMode = 0x157CU;
    constexpr static std::uint32_t NtUserSetProcessRestrictionExemption = 0x157DU;
    constexpr static std::uint32_t NtUserSetProcessUIAccessZorder = 0x157EU;
    constexpr static std::uint32_t NtUserSetProgmanWindow = 0x157FU;
    constexpr static std::uint32_t NtUserSetProp2 = 0x1580U;
    constexpr static std::uint32_t NtUserSetSharedWindowData = 0x1581U;
    constexpr static std::uint32_t NtUserSetShellChangeNotifyHWND = 0x1582U;
    constexpr static std::uint32_t NtUserSetShellSpecialWindow = 0x1583U;
    constexpr static std::uint32_t NtUserSetShellWindowEx = 0x1584U;
    constexpr static std::uint32_t NtUserSetSysColors = 0x1585U;
    constexpr static std::uint32_t NtUserSetSysMenu = 0x1586U;
    constexpr static std::uint32_t NtUserSetSystemContentRects = 0x1587U;
    constexpr static std::uint32_t NtUserSetSystemCursor = 0x1588U;
    constexpr static std::uint32_t NtUserSetSystemTimer = 0x1589U;
    constexpr static std::uint32_t NtUserSetTSFEventState = 0x158AU;
    constexpr static std::uint32_t NtUserSetTargetForResourceBrokering = 0x158BU;
    constexpr static std::uint32_t NtUserSetTaskmanWindow = 0x158CU;
    constexpr static std::uint32_t NtUserSetThreadInputBlocked = 0x158DU;
    constexpr static std::uint32_t NtUserSetThreadLayoutHandles = 0x158EU;
    constexpr static std::uint32_t NtUserSetThreadQueueMergeSetting = 0x158FU;
    constexpr static std::uint32_t NtUserSetUserObjectCapability = 0x1590U;
    constexpr static std::uint32_t NtUserSetVisible = 0x1591U;
    constexpr static std::uint32_t NtUserSetWaitForQueueAttach = 0x1592U;
    constexpr static std::uint32_t NtUserSetWatermarkStrings = 0x1593U;
    constexpr static std::uint32_t NtUserSetWindowBand = 0x1594U;
    constexpr static std::uint32_t NtUserSetWindowCompositionAttribute = 0x1595U;
    constexpr static std::uint32_t NtUserSetWindowCompositionTransition = 0x1596U;
    constexpr static std::uint32_t NtUserSetWindowContextHelpId = 0x1597U;
    constexpr static std::uint32_t NtUserSetWindowDisplayAffinity = 0x1598U;
    constexpr static std::uint32_t NtUserSetWindowFeedbackSetting = 0x1599U;
    constexpr static std::uint32_t NtUserSetWindowMessageCapability = 0x159AU;
    constexpr static std::uint32_t NtUserSetWindowRgnEx = 0x159BU;
    constexpr static std::uint32_t NtUserSetWindowShowState = 0x159CU;
    constexpr static std::uint32_t NtUserSetWindowState = 0x159DU;
    constexpr static std::uint32_t NtUserSetWindowStationUser = 0x159EU;
    constexpr static std::uint32_t NtUserShellForegroundBoostProcess = 0x159FU;
    constexpr static std::uint32_t NtUserShellHandwritingDelegateInput = 0x15A0U;
    constexpr static std::uint32_t NtUserShellHandwritingHandleDelegatedInput = 0x15A1U;
    constexpr static std::uint32_t NtUserShellHandwritingUndelegateInput = 0x15A2U;
    constexpr static std::uint32_t NtUserShellMigrateWindow = 0x15A3U;
    constexpr static std::uint32_t NtUserShellRegisterHotKey = 0x15A4U;
    constexpr static std::uint32_t NtUserShellSetWindowPos = 0x15A5U;
    constexpr static std::uint32_t NtUserShowCursor = 0x15A6U;
    constexpr static std::uint32_t NtUserShowOwnedPopups = 0x15A7U;
    constexpr static std::uint32_t NtUserShowStartGlass = 0x15A8U;
    constexpr static std::uint32_t NtUserShowSystemCursor = 0x15A9U;
    constexpr static std::uint32_t NtUserShutdownBlockReasonCreate = 0x15AAU;
    constexpr static std::uint32_t NtUserShutdownBlockReasonQuery = 0x15ABU;
    constexpr static std::uint32_t NtUserShutdownReasonDestroy = 0x15ACU;
    constexpr static std::uint32_t NtUserSignalRedirectionStartComplete = 0x15ADU;
    constexpr static std::uint32_t NtUserSlicerControl = 0x15AEU;
    constexpr static std::uint32_t NtUserSoundSentry = 0x15AFU;
    constexpr static std::uint32_t NtUserStopAndEndInertia = 0x15B0U;
    constexpr static std::uint32_t NtUserSuppressWindowDisplayChange = 0x15B1U;
    constexpr static std::uint32_t NtUserSwapMouseButton = 0x15B2U;
    constexpr static std::uint32_t NtUserSwitchDesktop = 0x15B3U;
    constexpr static std::uint32_t NtUserSwitchToThisWindow = 0x15B4U;
    constexpr static std::uint32_t NtUserSystemParametersInfoForDpi = 0x15B5U;
    constexpr static std::uint32_t NtUserTestForInteractiveUser = 0x15B6U;
    constexpr static std::uint32_t NtUserThreadMessageQueueAttached = 0x15B7U;
    constexpr static std::uint32_t NtUserTraceLoggingSendMixedModeTelemetry = 0x15B8U;
    constexpr static std::uint32_t NtUserTrackPopupMenuEx = 0x15B9U;
    constexpr static std::uint32_t NtUserTransformPoint = 0x15BAU;
    constexpr static std::uint32_t NtUserTransformRect = 0x15BBU;
    constexpr static std::uint32_t NtUserUndelegateInput = 0x15BCU;
    constexpr static std::uint32_t NtUserUnhookWindowsHook = 0x15BDU;
    constexpr static std::uint32_t NtUserUnloadKeyboardLayout = 0x15BEU;
    constexpr static std::uint32_t NtUserUnlockWindowStation = 0x15BFU;
    constexpr static std::uint32_t NtUserUnregisterHotKey = 0x15C0U;
    constexpr static std::uint32_t NtUserUnregisterSessionPort = 0x15C1U;
    constexpr static std::uint32_t NtUserUnregisterUserApiHook = 0x15C2U;
    constexpr static std::uint32_t NtUserUpdateClientRect = 0x15C3U;
    constexpr static std::uint32_t NtUserUpdateDefaultDesktopThumbnail = 0x15C4U;
    constexpr static std::uint32_t NtUserUpdateInputContext = 0x15C5U;
    constexpr static std::uint32_t NtUserUpdateInstance = 0x15C6U;
    constexpr static std::uint32_t NtUserUpdateLayeredWindow = 0x15C7U;
    constexpr static std::uint32_t NtUserUpdatePerUserImmEnabling = 0x15C8U;
    constexpr static std::uint32_t NtUserUpdatePerUserSystemParameters = 0x15C9U;
    constexpr static std::uint32_t NtUserUpdateWindow = 0x15CAU;
    constexpr static std::uint32_t NtUserUpdateWindowInputSinkHints = 0x15CBU;
    constexpr static std::uint32_t NtUserUpdateWindowTrackingInfo = 0x15CCU;
    constexpr static std::uint32_t NtUserUpdateWindows = 0x15CDU;
    constexpr static std::uint32_t NtUserUserHandleGrantAccess = 0x15CEU;
    constexpr static std::uint32_t NtUserUserPowerCalloutWorker = 0x15CFU;
    constexpr static std::uint32_t NtUserValidateHandleSecure = 0x15D0U;
    constexpr static std::uint32_t NtUserValidateRgn = 0x15D1U;
    constexpr static std::uint32_t NtUserWaitAvailableMessageEx = 0x15D2U;
    constexpr static std::uint32_t NtUserWaitForInputIdle = 0x15D3U;
    constexpr static std::uint32_t NtUserWaitForRedirectionStartComplete = 0x15D4U;
    constexpr static std::uint32_t NtUserWakeRITForShutdown = 0x15D5U;
    constexpr static std::uint32_t NtUserWindowFromDC = 0x15D6U;
    constexpr static std::uint32_t NtUserWindowFromPhysicalPoint = 0x15D7U;
    constexpr static std::uint32_t NtUserZapActiveAndFocus = 0x15D8U;
    constexpr static std::uint32_t NtValidateCompositionSurfaceHandle = 0x15D9U;
    constexpr static std::uint32_t NtVisualCaptureBits = 0x15DAU;
    constexpr static std::uint32_t NtUserSetClassLongPtr = 0x15DBU;
    constexpr static std::uint32_t NtUserSetWindowLongPtr = 0x15DCU;
};

/// @brief Reference W32pArgumentTable x64 stack-argument slot counts (`max(0, paramCount - 4)`).
struct Win32kStackArgs
{
    constexpr static std::uint8_t NtUserGetThreadState = 0U;
    constexpr static std::uint8_t NtUserPeekMessage = 2U;
    constexpr static std::uint8_t NtUserGetKeyState = 0U;
    constexpr static std::uint8_t NtUserInvalidateRect = 0U;
    constexpr static std::uint8_t NtUserGetMessage = 0U;
    constexpr static std::uint8_t NtUserMessageCall = 3U;
    constexpr static std::uint8_t NtGdiBitBlt = 7U;
    constexpr static std::uint8_t NtGdiGetCharSet = 0U;
    constexpr static std::uint8_t NtUserGetDC = 0U;
    constexpr static std::uint8_t NtGdiSelectBitmap = 0U;
    constexpr static std::uint8_t NtUserWaitMessage = 0U;
    constexpr static std::uint8_t NtUserTranslateMessage = 0U;
    constexpr static std::uint8_t NtUserGetProp = 0U;
    constexpr static std::uint8_t NtUserPostMessage = 0U;
    constexpr static std::uint8_t NtUserQueryWindow = 0U;
    constexpr static std::uint8_t NtUserTranslateAccelerator = 0U;
    constexpr static std::uint8_t NtGdiFlush = 0U;
    constexpr static std::uint8_t NtUserRedrawWindow = 0U;
    constexpr static std::uint8_t NtUserWindowFromPoint = 0U;
    constexpr static std::uint8_t NtUserCallMsgFilter = 0U;
    constexpr static std::uint8_t NtUserValidateTimerCallback = 0U;
    constexpr static std::uint8_t NtUserBeginPaint = 0U;
    constexpr static std::uint8_t NtUserSetTimer = 1U;
    constexpr static std::uint8_t NtUserEndPaint = 0U;
    constexpr static std::uint8_t NtUserSetCursor = 0U;
    constexpr static std::uint8_t NtUserKillTimer = 0U;
    constexpr static std::uint8_t NtUserBuildHwndList = 4U;
    constexpr static std::uint8_t NtUserSelectPalette = 0U;
    constexpr static std::uint8_t NtUserCallNextHookEx = 0U;
    constexpr static std::uint8_t NtUserHideCaret = 0U;
    constexpr static std::uint8_t NtGdiIntersectClipRect = 1U;
    constexpr static std::uint8_t NtUserGetProcessWindowStation = 0U;
    constexpr static std::uint8_t NtGdiDeleteObjectApp = 0U;
    constexpr static std::uint8_t NtUserSetWindowPos = 3U;
    constexpr static std::uint8_t NtUserShowCaret = 0U;
    constexpr static std::uint8_t NtUserEndDeferWindowPosEx = 0U;
    constexpr static std::uint8_t NtUserVkKeyScanEx = 0U;
    constexpr static std::uint8_t NtGdiSetDIBitsToDeviceInternal = 12U;
    constexpr static std::uint8_t NtGdiGetRandomRgn = 0U;
    constexpr static std::uint8_t NtUserCopyAcceleratorTable = 0U;
    constexpr static std::uint8_t NtUserNotifyWinEvent = 0U;
    constexpr static std::uint8_t NtGdiExtSelectClipRgn = 0U;
    constexpr static std::uint8_t NtUserIsClipboardFormatAvailable = 0U;
    constexpr static std::uint8_t NtUserSetScrollInfo = 0U;
    constexpr static std::uint8_t NtGdiStretchBlt = 8U;
    constexpr static std::uint8_t NtUserCreateCaret = 0U;
    constexpr static std::uint8_t NtGdiRectVisible = 0U;
    constexpr static std::uint8_t NtGdiCombineRgn = 0U;
    constexpr static std::uint8_t NtGdiGetDCObject = 0U;
    constexpr static std::uint8_t NtUserDispatchMessage = 0U;
    constexpr static std::uint8_t NtUserRegisterWindowMessage = 0U;
    constexpr static std::uint8_t NtGdiExtTextOutW = 5U;
    constexpr static std::uint8_t NtGdiSelectFont = 0U;
    constexpr static std::uint8_t NtGdiRestoreDC = 0U;
    constexpr static std::uint8_t NtGdiSaveDC = 0U;
    constexpr static std::uint8_t NtUserGetForegroundWindow = 0U;
    constexpr static std::uint8_t NtUserShowScrollBar = 0U;
    constexpr static std::uint8_t NtUserFindExistingCursorIcon = 0U;
    constexpr static std::uint8_t NtGdiGetDCDword = 0U;
    constexpr static std::uint8_t NtGdiGetRegionData = 0U;
    constexpr static std::uint8_t NtGdiLineTo = 0U;
    constexpr static std::uint8_t NtUserSystemParametersInfo = 0U;
    constexpr static std::uint8_t NtGdiGetAppClipBox = 0U;
    constexpr static std::uint8_t NtUserGetAsyncKeyState = 0U;
    constexpr static std::uint8_t NtUserGetCPD = 0U;
    constexpr static std::uint8_t NtUserRemoveProp = 0U;
    constexpr static std::uint8_t NtGdiDoPalette = 2U;
    constexpr static std::uint8_t NtGdiPolyPolyDraw = 1U;
    constexpr static std::uint8_t NtUserSetCapture = 0U;
    constexpr static std::uint8_t NtUserEnumDisplayMonitors = 0U;
    constexpr static std::uint8_t NtGdiCreateCompatibleBitmap = 0U;
    constexpr static std::uint8_t NtUserSetProp = 0U;
    constexpr static std::uint8_t NtGdiGetTextCharsetInfo = 0U;
    constexpr static std::uint8_t NtUserSBGetParms = 0U;
    constexpr static std::uint8_t NtUserGetIconInfo = 2U;
    constexpr static std::uint8_t NtUserExcludeUpdateRgn = 0U;
    constexpr static std::uint8_t NtUserSetFocus = 0U;
    constexpr static std::uint8_t NtGdiExtGetObjectW = 0U;
    constexpr static std::uint8_t NtUserGetUpdateRect = 0U;
    constexpr static std::uint8_t NtGdiCreateCompatibleDC = 0U;
    constexpr static std::uint8_t NtUserGetClipboardSequenceNumber = 0U;
    constexpr static std::uint8_t NtGdiCreatePen = 0U;
    constexpr static std::uint8_t NtUserShowWindow = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardLayoutList = 0U;
    constexpr static std::uint8_t NtGdiPatBlt = 2U;
    constexpr static std::uint8_t NtUserMapVirtualKeyEx = 0U;
    constexpr static std::uint8_t NtUserSetWindowLong = 0U;
    constexpr static std::uint8_t NtGdiHfontCreate = 1U;
    constexpr static std::uint8_t NtUserMoveWindow = 2U;
    constexpr static std::uint8_t NtUserPostThreadMessage = 0U;
    constexpr static std::uint8_t NtUserDrawIconEx = 7U;
    constexpr static std::uint8_t NtUserGetSystemMenu = 0U;
    constexpr static std::uint8_t NtGdiDrawStream = 0U;
    constexpr static std::uint8_t NtUserInternalGetWindowText = 0U;
    constexpr static std::uint8_t NtUserGetWindowDC = 0U;
    constexpr static std::uint8_t NtGdiInvertRgn = 0U;
    constexpr static std::uint8_t NtGdiGetRgnBox = 0U;
    constexpr static std::uint8_t NtGdiGetAndSetDCDword = 0U;
    constexpr static std::uint8_t NtGdiMaskBlt = 9U;
    constexpr static std::uint8_t NtGdiGetWidthTable = 3U;
    constexpr static std::uint8_t NtUserScrollDC = 3U;
    constexpr static std::uint8_t NtUserGetObjectInformation = 1U;
    constexpr static std::uint8_t NtGdiCreateBitmap = 1U;
    constexpr static std::uint8_t NtUserFindWindowEx = 1U;
    constexpr static std::uint8_t NtGdiPolyPatBlt = 1U;
    constexpr static std::uint8_t NtUserUnhookWindowsHookEx = 0U;
    constexpr static std::uint8_t NtGdiGetNearestColor = 0U;
    constexpr static std::uint8_t NtGdiTransformPoints = 1U;
    constexpr static std::uint8_t NtGdiGetDCPoint = 0U;
    constexpr static std::uint8_t NtGdiCreateDIBBrush = 2U;
    constexpr static std::uint8_t NtGdiGetTextMetricsW = 0U;
    constexpr static std::uint8_t NtUserCreateWindowEx = 13U;
    constexpr static std::uint8_t NtUserSetParent = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardState = 0U;
    constexpr static std::uint8_t NtUserToUnicodeEx = 3U;
    constexpr static std::uint8_t NtUserGetControlBrush = 0U;
    constexpr static std::uint8_t NtUserGetClassName = 0U;
    constexpr static std::uint8_t NtGdiAlphaBlend = 8U;
    constexpr static std::uint8_t NtGdiOffsetRgn = 0U;
    constexpr static std::uint8_t NtUserDefSetText = 0U;
    constexpr static std::uint8_t NtGdiGetTextFaceW = 0U;
    constexpr static std::uint8_t NtGdiStretchDIBitsInternal = 12U;
    constexpr static std::uint8_t NtUserSendInput = 0U;
    constexpr static std::uint8_t NtUserGetThreadDesktop = 0U;
    constexpr static std::uint8_t NtGdiCreateRectRgn = 0U;
    constexpr static std::uint8_t NtGdiGetDIBitsInternal = 5U;
    constexpr static std::uint8_t NtUserGetUpdateRgn = 0U;
    constexpr static std::uint8_t NtGdiDeleteClientObj = 0U;
    constexpr static std::uint8_t NtUserGetIconSize = 0U;
    constexpr static std::uint8_t NtUserFillWindow = 0U;
    constexpr static std::uint8_t NtGdiExtCreateRegion = 0U;
    constexpr static std::uint8_t NtGdiComputeXformCoefficients = 0U;
    constexpr static std::uint8_t NtUserSetWindowsHookEx = 2U;
    constexpr static std::uint8_t NtUserNotifyProcessCreate = 0U;
    constexpr static std::uint8_t NtGdiUnrealizeObject = 0U;
    constexpr static std::uint8_t NtUserGetTitleBarInfo = 0U;
    constexpr static std::uint8_t NtGdiRectangle = 1U;
    constexpr static std::uint8_t NtUserSetThreadDesktop = 0U;
    constexpr static std::uint8_t NtUserGetDCEx = 0U;
    constexpr static std::uint8_t NtUserGetScrollBarInfo = 0U;
    constexpr static std::uint8_t NtGdiGetTextExtent = 1U;
    constexpr static std::uint8_t NtUserSetWindowFNID = 0U;
    constexpr static std::uint8_t NtGdiSetLayout = 0U;
    constexpr static std::uint8_t NtUserCalcMenuBar = 1U;
    constexpr static std::uint8_t NtUserThunkedMenuItemInfo = 2U;
    constexpr static std::uint8_t NtGdiExcludeClipRect = 1U;
    constexpr static std::uint8_t NtGdiCreateDIBSection = 5U;
    constexpr static std::uint8_t NtGdiGetDCforBitmap = 0U;
    constexpr static std::uint8_t NtUserDestroyCursor = 0U;
    constexpr static std::uint8_t NtUserDestroyWindow = 0U;
    constexpr static std::uint8_t NtGdiCreateDIBitmapInternal = 7U;
    constexpr static std::uint8_t NtUserOpenWindowStation = 0U;
    constexpr static std::uint8_t NtUserSetCursorIconData = 0U;
    constexpr static std::uint8_t NtUserCloseDesktop = 0U;
    constexpr static std::uint8_t NtUserOpenDesktop = 0U;
    constexpr static std::uint8_t NtUserSetProcessWindowStation = 0U;
    constexpr static std::uint8_t NtUserGetAtomName = 0U;
    constexpr static std::uint8_t NtGdiExtCreatePen = 7U;
    constexpr static std::uint8_t NtGdiCreatePaletteInternal = 0U;
    constexpr static std::uint8_t NtGdiSetBrushOrg = 0U;
    constexpr static std::uint8_t NtUserBuildNameList = 0U;
    constexpr static std::uint8_t NtGdiSetPixel = 0U;
    constexpr static std::uint8_t NtUserRegisterClassExWOW = 3U;
    constexpr static std::uint8_t NtGdiCreatePatternBrushInternal = 0U;
    constexpr static std::uint8_t NtUserGetAncestor = 0U;
    constexpr static std::uint8_t NtGdiGetOutlineTextMetricsInternalW = 0U;
    constexpr static std::uint8_t NtGdiSetBitmapBits = 0U;
    constexpr static std::uint8_t NtUserCloseWindowStation = 0U;
    constexpr static std::uint8_t NtUserGetDoubleClickTime = 0U;
    constexpr static std::uint8_t NtUserEnableScrollBar = 0U;
    constexpr static std::uint8_t NtGdiCreateSolidBrush = 0U;
    constexpr static std::uint8_t NtUserGetClassInfoEx = 1U;
    constexpr static std::uint8_t NtGdiCreateClientObj = 0U;
    constexpr static std::uint8_t NtUserUnregisterClass = 0U;
    constexpr static std::uint8_t NtUserDeleteMenu = 0U;
    constexpr static std::uint8_t NtGdiRectInRegion = 0U;
    constexpr static std::uint8_t NtUserScrollWindowEx = 4U;
    constexpr static std::uint8_t NtGdiGetPixel = 0U;
    constexpr static std::uint8_t NtUserSetClassLong = 0U;
    constexpr static std::uint8_t NtUserGetMenuBarInfo = 0U;
    constexpr static std::uint8_t NtGdiGetNearestPaletteIndex = 0U;
    constexpr static std::uint8_t NtGdiGetCharWidthW = 2U;
    constexpr static std::uint8_t NtUserInvalidateRgn = 0U;
    constexpr static std::uint8_t NtUserGetClipboardOwner = 0U;
    constexpr static std::uint8_t NtUserSetWindowRgn = 0U;
    constexpr static std::uint8_t NtUserBitBltSysBmp = 1U;
    constexpr static std::uint8_t NtGdiGetCharWidthInfo = 0U;
    constexpr static std::uint8_t NtUserValidateRect = 0U;
    constexpr static std::uint8_t NtUserCloseClipboard = 0U;
    constexpr static std::uint8_t NtUserOpenClipboard = 0U;
    constexpr static std::uint8_t NtUserSetClipboardData = 0U;
    constexpr static std::uint8_t NtUserEnableMenuItem = 0U;
    constexpr static std::uint8_t NtUserAlterWindowStyle = 0U;
    constexpr static std::uint8_t NtGdiFillRgn = 0U;
    constexpr static std::uint8_t NtUserGetWindowPlacement = 0U;
    constexpr static std::uint8_t NtGdiModifyWorldTransform = 0U;
    constexpr static std::uint8_t NtGdiGetFontData = 1U;
    constexpr static std::uint8_t NtUserGetOpenClipboardWindow = 0U;
    constexpr static std::uint8_t NtUserSetThreadState = 0U;
    constexpr static std::uint8_t NtGdiOpenDCW = 5U;
    constexpr static std::uint8_t NtUserTrackMouseEvent = 0U;
    constexpr static std::uint8_t NtGdiGetTransform = 0U;
    constexpr static std::uint8_t NtUserDestroyMenu = 0U;
    constexpr static std::uint8_t NtGdiGetBitmapBits = 0U;
    constexpr static std::uint8_t NtUserConsoleControl = 0U;
    constexpr static std::uint8_t NtUserSetActiveWindow = 0U;
    constexpr static std::uint8_t NtUserSetInformationThread = 0U;
    constexpr static std::uint8_t NtUserSetWindowPlacement = 0U;
    constexpr static std::uint8_t NtUserGetControlColor = 0U;
    constexpr static std::uint8_t NtGdiSetMetaRgn = 0U;
    constexpr static std::uint8_t NtGdiSetMiterLimit = 0U;
    constexpr static std::uint8_t NtGdiSetVirtualResolution = 1U;
    constexpr static std::uint8_t NtGdiGetRasterizerCaps = 0U;
    constexpr static std::uint8_t NtUserSetWindowWord = 0U;
    constexpr static std::uint8_t NtUserGetClipboardFormatName = 0U;
    constexpr static std::uint8_t NtUserRealInternalGetMessage = 2U;
    constexpr static std::uint8_t NtUserCreateLocalMemHandle = 0U;
    constexpr static std::uint8_t NtUserAttachThreadInput = 0U;
    constexpr static std::uint8_t NtGdiCreateHalftonePalette = 0U;
    constexpr static std::uint8_t NtUserPaintMenuBar = 2U;
    constexpr static std::uint8_t NtUserSetKeyboardState = 0U;
    constexpr static std::uint8_t NtGdiCombineTransform = 0U;
    constexpr static std::uint8_t NtUserCreateAcceleratorTable = 0U;
    constexpr static std::uint8_t NtUserGetCursorFrameInfo = 0U;
    constexpr static std::uint8_t NtUserGetCaretBlinkTime = 0U;
    constexpr static std::uint8_t NtGdiQueryFontAssocInfo = 0U;
    constexpr static std::uint8_t NtUserProcessConnect = 0U;
    constexpr static std::uint8_t NtUserEnumDisplayDevices = 0U;
    constexpr static std::uint8_t NtUserEmptyClipboard = 0U;
    constexpr static std::uint8_t NtUserGetClipboardData = 0U;
    constexpr static std::uint8_t NtUserRemoveMenu = 0U;
    constexpr static std::uint8_t NtGdiSetBoundsRect = 0U;
    constexpr static std::uint8_t NtGdiGetBitmapDimension = 0U;
    constexpr static std::uint8_t NtUserConvertMemHandle = 0U;
    constexpr static std::uint8_t NtUserDestroyAcceleratorTable = 0U;
    constexpr static std::uint8_t NtUserGetGUIThreadInfo = 0U;
    constexpr static std::uint8_t NtGdiCloseFigure = 0U;
    constexpr static std::uint8_t NtUserSetWindowsHookAW = 0U;
    constexpr static std::uint8_t NtUserSetMenuDefaultItem = 0U;
    constexpr static std::uint8_t NtUserCheckMenuItem = 0U;
    constexpr static std::uint8_t NtUserSetWinEventHook = 4U;
    constexpr static std::uint8_t NtUserUnhookWinEvent = 0U;
    constexpr static std::uint8_t NtUserLockWindowUpdate = 0U;
    constexpr static std::uint8_t NtUserSetSystemMenu = 0U;
    constexpr static std::uint8_t NtUserThunkedMenuInfo = 0U;
    constexpr static std::uint8_t NtGdiBeginPath = 0U;
    constexpr static std::uint8_t NtGdiEndPath = 0U;
    constexpr static std::uint8_t NtGdiFillPath = 0U;
    constexpr static std::uint8_t NtUserDdeInitialize = 1U;
    constexpr static std::uint8_t NtUserModifyUserStartupInfoFlags = 0U;
    constexpr static std::uint8_t NtUserCountClipboardFormats = 0U;
    constexpr static std::uint8_t NtGdiAddFontMemResourceEx = 1U;
    constexpr static std::uint8_t NtGdiEqualRgn = 0U;
    constexpr static std::uint8_t NtGdiGetSystemPaletteUse = 0U;
    constexpr static std::uint8_t NtGdiRemoveFontMemResourceEx = 0U;
    constexpr static std::uint8_t NtUserEnumDisplaySettings = 0U;
    constexpr static std::uint8_t NtUserPaintDesktop = 0U;
    constexpr static std::uint8_t NtGdiExtEscape = 4U;
    constexpr static std::uint8_t NtGdiSetBitmapDimension = 0U;
    constexpr static std::uint8_t NtGdiSetFontEnumeration = 0U;
    constexpr static std::uint8_t NtUserChangeClipboardChain = 0U;
    constexpr static std::uint8_t NtUserSetClipboardViewer = 0U;
    constexpr static std::uint8_t NtUserShowWindowAsync = 0U;
    constexpr static std::uint8_t NtGdiCreateColorSpace = 0U;
    constexpr static std::uint8_t NtGdiDeleteColorSpace = 0U;
    constexpr static std::uint8_t NtUserActivateKeyboardLayout = 0U;
    constexpr static std::uint8_t NtBindCompositionSurface = 2U;
    constexpr static std::uint8_t NtCloseCompositionInputSink = 0U;
    constexpr static std::uint8_t NtCompositionSetDropTarget = 0U;
    constexpr static std::uint8_t NtCompositorNotifyExitWindows = 0U;
    constexpr static std::uint8_t NtConfigureInputSpace = 0U;
    constexpr static std::uint8_t NtConfirmCompositionSurfaceIndependentFlipEntry = 1U;
    constexpr static std::uint8_t NtCreateCompositionInputSink = 0U;
    constexpr static std::uint8_t NtCreateCompositionSurfaceHandle = 0U;
    constexpr static std::uint8_t NtCreateImplicitCompositionInputSink = 0U;
    constexpr static std::uint8_t NtDCompositionAddCrossDeviceVisualChild = 3U;
    constexpr static std::uint8_t NtDCompositionBeginFrame = 0U;
    constexpr static std::uint8_t NtDCompositionBoostCompositorClock = 0U;
    constexpr static std::uint8_t NtDCompositionCommitChannel = 4U;
    constexpr static std::uint8_t NtDCompositionCommitSynchronizationObject = 0U;
    constexpr static std::uint8_t NtDCompositionConfirmFrame = 0U;
    constexpr static std::uint8_t NtDCompositionConnectPipe = 0U;
    constexpr static std::uint8_t NtDCompositionCreateAndBindSharedSection = 0U;
    constexpr static std::uint8_t NtDCompositionCreateBufferCollection = 1U;
    constexpr static std::uint8_t NtDCompositionCreateChannel = 0U;
    constexpr static std::uint8_t NtDCompositionCreateConnection = 0U;
    constexpr static std::uint8_t NtDCompositionCreateSharedResourceHandle = 0U;
    constexpr static std::uint8_t NtDCompositionCreateSynchronizationObject = 0U;
    constexpr static std::uint8_t NtDCompositionDestroyChannel = 0U;
    constexpr static std::uint8_t NtDCompositionDestroyConnection = 0U;
    constexpr static std::uint8_t NtDCompositionDuplicateHandleToProcess = 0U;
    constexpr static std::uint8_t NtDCompositionDuplicateSwapchainHandleToDwm = 0U;
    constexpr static std::uint8_t NtDCompositionEnableMMCSS = 0U;
    constexpr static std::uint8_t NtDCompositionGetBatchId = 0U;
    constexpr static std::uint8_t NtDCompositionGetChannels = 0U;
    constexpr static std::uint8_t NtDCompositionGetConnectionBatch = 0U;
    constexpr static std::uint8_t NtDCompositionGetDeletedResources = 0U;
    constexpr static std::uint8_t NtDCompositionGetFrameId = 0U;
    constexpr static std::uint8_t NtDCompositionGetFrameIdFromBatchId = 0U;
    constexpr static std::uint8_t NtDCompositionGetFrameLegacyTokens = 0U;
    constexpr static std::uint8_t NtDCompositionGetFrameStatistics = 0U;
    constexpr static std::uint8_t NtDCompositionGetFrameSurfaceUpdates = 0U;
    constexpr static std::uint8_t NtDCompositionGetStatistics = 1U;
    constexpr static std::uint8_t NtDCompositionGetTargetStatistics = 0U;
    constexpr static std::uint8_t NtDCompositionNotifySuperWetInkWork = 0U;
    constexpr static std::uint8_t NtDCompositionProcessChannelBatchBuffer = 0U;
    constexpr static std::uint8_t NtDCompositionRegisterThumbnailVisual = 5U;
    constexpr static std::uint8_t NtDCompositionRegisterVirtualDesktopVisual = 0U;
    constexpr static std::uint8_t NtDCompositionReleaseAllResources = 0U;
    constexpr static std::uint8_t NtDCompositionRemoveCrossDeviceVisualChild = 0U;
    constexpr static std::uint8_t NtDCompositionSendDwmLpcMessage = 0U;
    constexpr static std::uint8_t NtDCompositionSetBlurredWallpaperSurface = 0U;
    constexpr static std::uint8_t NtDCompositionSetChannelCommitCompletionEvent = 0U;
    constexpr static std::uint8_t NtDCompositionSetChannelConnectionId = 0U;
    constexpr static std::uint8_t NtDCompositionSetChildRootVisual = 0U;
    constexpr static std::uint8_t NtDCompositionSetDebugCounter = 0U;
    constexpr static std::uint8_t NtDCompositionSuspendAnimations = 0U;
    constexpr static std::uint8_t NtDCompositionSyncWait = 0U;
    constexpr static std::uint8_t NtDCompositionSynchronize = 0U;
    constexpr static std::uint8_t NtDCompositionTelemetrySetApplicationId = 0U;
    constexpr static std::uint8_t NtDCompositionUpdatePointerCapture = 0U;
    constexpr static std::uint8_t NtDCompositionWaitForChannel = 0U;
    constexpr static std::uint8_t NtDCompositionWaitForCompositorClock = 0U;
    constexpr static std::uint8_t NtDesktopCaptureBits = 4U;
    constexpr static std::uint8_t NtDuplicateCompositionInputSink = 0U;
    constexpr static std::uint8_t NtDxgkAcquireExclusiveEngineAccess = 0U;
    constexpr static std::uint8_t NtDxgkCancelPresents = 0U;
    constexpr static std::uint8_t NtDxgkCheckEngineAccess = 0U;
    constexpr static std::uint8_t NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport = 0U;
    constexpr static std::uint8_t NtDxgkConnectDoorbell = 0U;
    constexpr static std::uint8_t NtDxgkCreateDoorbell = 0U;
    constexpr static std::uint8_t NtDxgkCreateNativeFence = 0U;
    constexpr static std::uint8_t NtDxgkCreateTrackedWorkload = 0U;
    constexpr static std::uint8_t NtDxgkDDisplayEnum2 = 0U;
    constexpr static std::uint8_t NtDxgkDestroyDoorbell = 0U;
    constexpr static std::uint8_t NtDxgkDestroyTrackedWorkload = 0U;
    constexpr static std::uint8_t NtDxgkDisableProcessDebugBlobCollection = 0U;
    constexpr static std::uint8_t NtDxgkDispMgrOperation = 0U;
    constexpr static std::uint8_t NtDxgkDisplayMuxSwitchExecute = 0U;
    constexpr static std::uint8_t NtDxgkDisplayMuxSwitchFinish = 0U;
    constexpr static std::uint8_t NtDxgkDisplayMuxSwitchPrepare = 0U;
    constexpr static std::uint8_t NtDxgkDisplayPortOperation = 0U;
    constexpr static std::uint8_t NtDxgkDuplicateHandle = 0U;
    constexpr static std::uint8_t NtDxgkEnableProcessDebugBlobCollection = 0U;
    constexpr static std::uint8_t NtDxgkEnumAdapters3 = 0U;
    constexpr static std::uint8_t NtDxgkEnumProcesses = 0U;
    constexpr static std::uint8_t NtDxgkGetAvailableTrackedWorkloadIndex = 0U;
    constexpr static std::uint8_t NtDxgkGetContextQos = 0U;
    constexpr static std::uint8_t NtDxgkGetNativeFenceLogDetail = 0U;
    constexpr static std::uint8_t NtDxgkGetProcessList = 0U;
    constexpr static std::uint8_t NtDxgkGetProperties = 0U;
    constexpr static std::uint8_t NtDxgkGetTrackedWorkloadStatistics = 0U;
    constexpr static std::uint8_t NtDxgkIsFeatureEnabled = 0U;
    constexpr static std::uint8_t NtDxgkMapProcessDebugBlob = 0U;
    constexpr static std::uint8_t NtDxgkNotifyWorkSubmission = 0U;
    constexpr static std::uint8_t NtDxgkOpenNativeFenceFromNtHandle = 0U;
    constexpr static std::uint8_t NtDxgkOutputDuplPresentToHwQueue = 0U;
    constexpr static std::uint8_t NtDxgkPinResources = 0U;
    constexpr static std::uint8_t NtDxgkRegisterVailProcess = 0U;
    constexpr static std::uint8_t NtDxgkResetTrackedWorkloadStatistics = 0U;
    constexpr static std::uint8_t NtDxgkSetContextQosOverride = 0U;
    constexpr static std::uint8_t NtDxgkSetProperties = 0U;
    constexpr static std::uint8_t NtDxgkSubmitPresentBltToHwQueue = 0U;
    constexpr static std::uint8_t NtDxgkSubmitPresentToHwQueue = 0U;
    constexpr static std::uint8_t NtDxgkUnmapProcessDebugBlob = 0U;
    constexpr static std::uint8_t NtDxgkUnpinResources = 0U;
    constexpr static std::uint8_t NtDxgkUpdateTrackedWorkload = 0U;
    constexpr static std::uint8_t NtDxgkVailConnect = 0U;
    constexpr static std::uint8_t NtDxgkVailDisconnect = 0U;
    constexpr static std::uint8_t NtDxgkVailPromoteCompositionSurface = 0U;
    constexpr static std::uint8_t NtEnableOneCoreTransformMode = 0U;
    constexpr static std::uint8_t NtFlipObjectAddContent = 0U;
    constexpr static std::uint8_t NtFlipObjectAddPoolBuffer = 2U;
    constexpr static std::uint8_t NtFlipObjectConsumerAcquirePresent = 1U;
    constexpr static std::uint8_t NtFlipObjectConsumerAdjustUsageReference = 0U;
    constexpr static std::uint8_t NtFlipObjectConsumerBeginProcessPresent = 0U;
    constexpr static std::uint8_t NtFlipObjectConsumerEndProcessPresent = 0U;
    constexpr static std::uint8_t NtFlipObjectConsumerPostMessage = 0U;
    constexpr static std::uint8_t NtFlipObjectConsumerQueryBufferInfo = 0U;
    constexpr static std::uint8_t NtFlipObjectCreate = 0U;
    constexpr static std::uint8_t NtFlipObjectDisconnectEndpoint = 0U;
    constexpr static std::uint8_t NtFlipObjectEnablePresentStatisticsType = 0U;
    constexpr static std::uint8_t NtFlipObjectOpen = 0U;
    constexpr static std::uint8_t NtFlipObjectPresentCancel = 0U;
    constexpr static std::uint8_t NtFlipObjectQueryBufferAvailableEvent = 0U;
    constexpr static std::uint8_t NtFlipObjectQueryEndpointConnected = 0U;
    constexpr static std::uint8_t NtFlipObjectQueryLostEvent = 0U;
    constexpr static std::uint8_t NtFlipObjectQueryNextMessageToProducer = 0U;
    constexpr static std::uint8_t NtFlipObjectReadNextMessageToProducer = 0U;
    constexpr static std::uint8_t NtFlipObjectRemoveContent = 0U;
    constexpr static std::uint8_t NtFlipObjectRemovePoolBuffer = 0U;
    constexpr static std::uint8_t NtFlipObjectSetContent = 1U;
    constexpr static std::uint8_t NtGdiAbortDoc = 0U;
    constexpr static std::uint8_t NtGdiAbortPath = 0U;
    constexpr static std::uint8_t NtGdiAddEmbFontToDC = 0U;
    constexpr static std::uint8_t NtGdiAddFontResourceW = 2U;
    constexpr static std::uint8_t NtGdiAddInitialFonts = 0U;
    constexpr static std::uint8_t NtGdiAddRemoteFontToDC = 0U;
    constexpr static std::uint8_t NtGdiAddRemoteMMInstanceToDC = 0U;
    constexpr static std::uint8_t NtGdiAngleArc = 2U;
    constexpr static std::uint8_t NtGdiAnyLinkedFonts = 0U;
    constexpr static std::uint8_t NtGdiArcInternal = 6U;
    constexpr static std::uint8_t NtGdiBRUSHOBJ_DeleteRbrush = 0U;
    constexpr static std::uint8_t NtGdiBRUSHOBJ_hGetColorTransform = 0U;
    constexpr static std::uint8_t NtGdiBRUSHOBJ_pvAllocRbrush = 0U;
    constexpr static std::uint8_t NtGdiBRUSHOBJ_pvGetRbrush = 0U;
    constexpr static std::uint8_t NtGdiBRUSHOBJ_ulGetBrushColor = 0U;
    constexpr static std::uint8_t NtGdiBeginGdiRendering = 0U;
    constexpr static std::uint8_t NtGdiCLIPOBJ_bEnum = 0U;
    constexpr static std::uint8_t NtGdiCLIPOBJ_cEnumStart = 1U;
    constexpr static std::uint8_t NtGdiCLIPOBJ_ppoGetPath = 0U;
    constexpr static std::uint8_t NtGdiCancelDC = 0U;
    constexpr static std::uint8_t NtGdiChangeGhostFont = 0U;
    constexpr static std::uint8_t NtGdiCheckBitmapBits = 4U;
    constexpr static std::uint8_t NtGdiClearBitmapAttributes = 0U;
    constexpr static std::uint8_t NtGdiClearBrushAttributes = 0U;
    constexpr static std::uint8_t NtGdiColorCorrectPalette = 2U;
    constexpr static std::uint8_t NtGdiConfigureOPMProtectedOutput = 0U;
    constexpr static std::uint8_t NtGdiConvertMetafileRect = 0U;
    constexpr static std::uint8_t NtGdiCreateBitmapFromDxSurface = 1U;
    constexpr static std::uint8_t NtGdiCreateBitmapFromDxSurface2 = 3U;
    constexpr static std::uint8_t NtGdiCreateColorTransform = 4U;
    constexpr static std::uint8_t NtGdiCreateEllipticRgn = 0U;
    constexpr static std::uint8_t NtGdiCreateHatchBrushInternal = 0U;
    constexpr static std::uint8_t NtGdiCreateMetafileDC = 0U;
    constexpr static std::uint8_t NtGdiCreateOPMProtectedOutput = 0U;
    constexpr static std::uint8_t NtGdiCreateOPMProtectedOutputs = 1U;
    constexpr static std::uint8_t NtGdiCreateRoundRectRgn = 2U;
    constexpr static std::uint8_t NtGdiCreateServerMetaFile = 2U;
    constexpr static std::uint8_t NtGdiCreateSessionMappedDIBSection = 4U;
    constexpr static std::uint8_t NtGdiDDCCIGetCapabilitiesString = 0U;
    constexpr static std::uint8_t NtGdiDDCCIGetCapabilitiesStringLength = 0U;
    constexpr static std::uint8_t NtGdiDDCCIGetTimingReport = 0U;
    constexpr static std::uint8_t NtGdiDDCCIGetVCPFeature = 1U;
    constexpr static std::uint8_t NtGdiDDCCISaveCurrentSettings = 0U;
    constexpr static std::uint8_t NtGdiDDCCISetVCPFeature = 0U;
    constexpr static std::uint8_t NtGdiDdCreateFullscreenSprite = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAbandonSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAcquireKeyedMutex = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAcquireKeyedMutex2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAcquireSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAddSurfaceToSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIAdjustFullscreenGamma = 0U;
    constexpr static std::uint8_t NtGdiDdDDICacheHybridQueryValue = 0U;
    constexpr static std::uint8_t NtGdiDdDDIChangeVideoMemoryReservation = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckExclusiveOwnership = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckMonitorPowerState = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckMultiPlaneOverlaySupport = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckMultiPlaneOverlaySupport2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckMultiPlaneOverlaySupport3 = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckOcclusion = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckSharedResourceAccess = 0U;
    constexpr static std::uint8_t NtGdiDdDDICheckVidPnExclusiveOwnership = 0U;
    constexpr static std::uint8_t NtGdiDdDDICloseAdapter = 0U;
    constexpr static std::uint8_t NtGdiDdDDIConfigureSharedResource = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateAllocation = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateBundleObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateContext = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateContextVirtual = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateDCFromMemory = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateDevice = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateHwContext = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateHwQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateKeyedMutex = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateKeyedMutex2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateOutputDupl = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateOverlay = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreatePagingQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateProtectedSession = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDICreateSynchronizationObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDDisplayEnum = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyAllocation = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyAllocation2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyContext = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyDCFromMemory = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyDevice = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyHwContext = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyHwQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyKeyedMutex = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyOutputDupl = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyOverlay = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyPagingQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroyProtectedSession = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDestroySynchronizationObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDispMgrCreate = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDispMgrSourceOperation = 0U;
    constexpr static std::uint8_t NtGdiDdDDIDispMgrTargetOperation = 0U;
    constexpr static std::uint8_t NtGdiDdDDIEnumAdapters = 0U;
    constexpr static std::uint8_t NtGdiDdDDIEnumAdapters2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIEscape = 0U;
    constexpr static std::uint8_t NtGdiDdDDIEvict = 0U;
    constexpr static std::uint8_t NtGdiDdDDIExtractBundleObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDIFlipOverlay = 0U;
    constexpr static std::uint8_t NtGdiDdDDIFlushHeapTransitions = 0U;
    constexpr static std::uint8_t NtGdiDdDDIFreeGpuVirtualAddress = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetAllocationPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetCachedHybridQueryValue = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetContextInProcessSchedulingPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetContextSchedulingPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetDWMVerticalBlankEvent = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetDeviceState = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetDisplayModeList = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetMemoryBudgetTarget = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetMultiPlaneOverlayCaps = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetMultisampleMethodList = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetOverlayState = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetPostCompositionCaps = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetPresentHistory = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetPresentQueueEvent = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetProcessDeviceRemovalSupport = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetProcessSchedulingPriorityBand = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetProcessSchedulingPriorityClass = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetResourcePresentPrivateDriverData = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetRuntimeData = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetScanLine = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetSetSwapChainMetadata = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetSharedPrimaryHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetSharedResourceAdapterLuid = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetSwapChainSurfacePhysicalAddress = 0U;
    constexpr static std::uint8_t NtGdiDdDDIGetYieldPercentage = 0U;
    constexpr static std::uint8_t NtGdiDdDDIInvalidateActiveVidPn = 0U;
    constexpr static std::uint8_t NtGdiDdDDIInvalidateCache = 0U;
    constexpr static std::uint8_t NtGdiDdDDILock = 0U;
    constexpr static std::uint8_t NtGdiDdDDILock2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIMakeResident = 0U;
    constexpr static std::uint8_t NtGdiDdDDIMapGpuVirtualAddress = 0U;
    constexpr static std::uint8_t NtGdiDdDDIMarkDeviceAsError = 0U;
    constexpr static std::uint8_t NtGdiDdDDINetDispGetNextChunkInfo = 3U;
    constexpr static std::uint8_t NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus = 0U;
    constexpr static std::uint8_t NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport = 0U;
    constexpr static std::uint8_t NtGdiDdDDINetDispStartMiracastDisplayDevice = 0U;
    constexpr static std::uint8_t NtGdiDdDDINetDispStopMiracastDisplayDevice = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOfferAllocations = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenAdapterFromDeviceName = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenAdapterFromHdc = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenAdapterFromLuid = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenBundleObjectNtHandleFromName = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenKeyedMutex = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenKeyedMutex2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenKeyedMutexFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenNtHandleFromName = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenProtectedSessionFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenResource = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenResourceFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenSyncObjectFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenSyncObjectFromNtHandle2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenSyncObjectNtHandleFromName = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOpenSynchronizationObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOutputDuplGetFrameInfo = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOutputDuplGetMetaData = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOutputDuplGetPointerShapeData = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOutputDuplPresent = 0U;
    constexpr static std::uint8_t NtGdiDdDDIOutputDuplReleaseFrame = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPollDisplayChildren = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPresent = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPresentMultiPlaneOverlay = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPresentMultiPlaneOverlay2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPresentMultiPlaneOverlay3 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIPresentRedirected = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryAdapterInfo = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryAllocationResidency = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryClockCalibration = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryFSEBlock = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryProcessOfferInfo = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryProtectedSessionStatus = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryResourceInfo = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryResourceInfoFromNtHandle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryStatistics = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryVidPnExclusiveOwnership = 0U;
    constexpr static std::uint8_t NtGdiDdDDIQueryVideoMemoryInfo = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReclaimAllocations = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReclaimAllocations2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReleaseKeyedMutex = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReleaseKeyedMutex2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReleaseProcessVidPnSourceOwners = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReleaseSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIRemoveSurfaceFromSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIRender = 0U;
    constexpr static std::uint8_t NtGdiDdDDIReserveGpuVirtualAddress = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetAllocationPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetContextInProcessSchedulingPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetContextSchedulingPriority = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetDisplayMode = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetDodIndirectSwapchain = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetFSEBlock = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetGammaRamp = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetHwProtectionTeardownRecovery = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetMemoryBudgetTarget = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetMonitorColorSpaceTransform = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetProcessDeviceRemovalSupport = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetProcessSchedulingPriorityBand = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetProcessSchedulingPriorityClass = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetQueuedLimit = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetStablePowerState = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetStereoEnabled = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetSyncRefreshCountWaitTarget = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetVidPnSourceHwProtection = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetVidPnSourceOwner = 0U;
    constexpr static std::uint8_t NtGdiDdDDISetYieldPercentage = 0U;
    constexpr static std::uint8_t NtGdiDdDDIShareObjects = 1U;
    constexpr static std::uint8_t NtGdiDdDDISharedPrimaryLockNotification = 0U;
    constexpr static std::uint8_t NtGdiDdDDISharedPrimaryUnLockNotification = 0U;
    constexpr static std::uint8_t NtGdiDdDDISignalSynchronizationObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDISignalSynchronizationObjectFromCpu = 0U;
    constexpr static std::uint8_t NtGdiDdDDISignalSynchronizationObjectFromGpu = 0U;
    constexpr static std::uint8_t NtGdiDdDDISignalSynchronizationObjectFromGpu2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDISubmitCommand = 0U;
    constexpr static std::uint8_t NtGdiDdDDISubmitCommandToHwQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDISubmitSignalSyncObjectsToHwQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue = 0U;
    constexpr static std::uint8_t NtGdiDdDDITrimProcessCommitment = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUnOrderedPresentSwapChain = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUnlock = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUnlock2 = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUpdateAllocationProperty = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUpdateGpuVirtualAddress = 0U;
    constexpr static std::uint8_t NtGdiDdDDIUpdateOverlay = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForIdle = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForSynchronizationObject = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForSynchronizationObjectFromCpu = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForSynchronizationObjectFromGpu = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForVerticalBlankEvent = 0U;
    constexpr static std::uint8_t NtGdiDdDDIWaitForVerticalBlankEvent2 = 0U;
    constexpr static std::uint8_t NtGdiDdDestroyFullscreenSprite = 0U;
    constexpr static std::uint8_t NtGdiDdNotifyFullscreenSpriteUpdate = 0U;
    constexpr static std::uint8_t NtGdiDdQueryVisRgnUniqueness = 0U;
    constexpr static std::uint8_t NtGdiDeleteColorTransform = 0U;
    constexpr static std::uint8_t NtGdiDescribePixelFormat = 0U;
    constexpr static std::uint8_t NtGdiDestroyOPMProtectedOutput = 0U;
    constexpr static std::uint8_t NtGdiDestroyPhysicalMonitor = 0U;
    constexpr static std::uint8_t NtGdiDisableUMPDSandboxing = 0U;
    constexpr static std::uint8_t NtGdiDoBanding = 0U;
    constexpr static std::uint8_t NtGdiDrawEscape = 0U;
    constexpr static std::uint8_t NtGdiDwmCreatedBitmapRemotingOutput = 0U;
    constexpr static std::uint8_t NtGdiEllipse = 1U;
    constexpr static std::uint8_t NtGdiEnableEudc = 0U;
    constexpr static std::uint8_t NtGdiEndDoc = 0U;
    constexpr static std::uint8_t NtGdiEndGdiRendering = 0U;
    constexpr static std::uint8_t NtGdiEndPage = 0U;
    constexpr static std::uint8_t NtGdiEngAlphaBlend = 3U;
    constexpr static std::uint8_t NtGdiEngAssociateSurface = 0U;
    constexpr static std::uint8_t NtGdiEngBitBlt = 7U;
    constexpr static std::uint8_t NtGdiEngCheckAbort = 0U;
    constexpr static std::uint8_t NtGdiEngComputeGlyphSet = 0U;
    constexpr static std::uint8_t NtGdiEngCopyBits = 2U;
    constexpr static std::uint8_t NtGdiEngCreateBitmap = 2U;
    constexpr static std::uint8_t NtGdiEngCreateClip = 0U;
    constexpr static std::uint8_t NtGdiEngCreateDeviceBitmap = 0U;
    constexpr static std::uint8_t NtGdiEngCreateDeviceSurface = 0U;
    constexpr static std::uint8_t NtGdiEngCreatePalette = 2U;
    constexpr static std::uint8_t NtGdiEngDeleteClip = 0U;
    constexpr static std::uint8_t NtGdiEngDeletePalette = 0U;
    constexpr static std::uint8_t NtGdiEngDeletePath = 0U;
    constexpr static std::uint8_t NtGdiEngDeleteSurface = 0U;
    constexpr static std::uint8_t NtGdiEngEraseSurface = 0U;
    constexpr static std::uint8_t NtGdiEngFillPath = 3U;
    constexpr static std::uint8_t NtGdiEngGradientFill = 6U;
    constexpr static std::uint8_t NtGdiEngLineTo = 5U;
    constexpr static std::uint8_t NtGdiEngLockSurface = 0U;
    constexpr static std::uint8_t NtGdiEngMarkBandingSurface = 0U;
    constexpr static std::uint8_t NtGdiEngPaint = 1U;
    constexpr static std::uint8_t NtGdiEngPlgBlt = 7U;
    constexpr static std::uint8_t NtGdiEngStretchBlt = 7U;
    constexpr static std::uint8_t NtGdiEngStretchBltROP = 9U;
    constexpr static std::uint8_t NtGdiEngStrokeAndFillPath = 6U;
    constexpr static std::uint8_t NtGdiEngStrokePath = 4U;
    constexpr static std::uint8_t NtGdiEngTextOut = 6U;
    constexpr static std::uint8_t NtGdiEngTransparentBlt = 4U;
    constexpr static std::uint8_t NtGdiEngUnlockSurface = 0U;
    constexpr static std::uint8_t NtGdiEnsureDpiDepDefaultGuiFontForPlateau = 0U;
    constexpr static std::uint8_t NtGdiEnumFonts = 4U;
    constexpr static std::uint8_t NtGdiEnumObjects = 0U;
    constexpr static std::uint8_t NtGdiEudcLoadUnloadLink = 3U;
    constexpr static std::uint8_t NtGdiExtFloodFill = 1U;
    constexpr static std::uint8_t NtGdiFONTOBJ_cGetAllGlyphHandles = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_cGetGlyphs = 1U;
    constexpr static std::uint8_t NtGdiFONTOBJ_pQueryGlyphAttrs = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_pfdg = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_pifi = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_pvTrueTypeFontFile = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_pxoGetXform = 0U;
    constexpr static std::uint8_t NtGdiFONTOBJ_vGetInfo = 0U;
    constexpr static std::uint8_t NtGdiFlattenPath = 0U;
    constexpr static std::uint8_t NtGdiFontIsLinked = 0U;
    constexpr static std::uint8_t NtGdiForceUFIMapping = 0U;
    constexpr static std::uint8_t NtGdiFrameRgn = 1U;
    constexpr static std::uint8_t NtGdiFullscreenControl = 1U;
    constexpr static std::uint8_t NtGdiGetBitmapDpiScaleValue = 0U;
    constexpr static std::uint8_t NtGdiGetBoundsRect = 0U;
    constexpr static std::uint8_t NtGdiGetCOPPCompatibleOPMInformation = 0U;
    constexpr static std::uint8_t NtGdiGetCertificate = 0U;
    constexpr static std::uint8_t NtGdiGetCertificateByHandle = 0U;
    constexpr static std::uint8_t NtGdiGetCertificateSize = 0U;
    constexpr static std::uint8_t NtGdiGetCertificateSizeByHandle = 0U;
    constexpr static std::uint8_t NtGdiGetCharABCWidthsW = 2U;
    constexpr static std::uint8_t NtGdiGetCharacterPlacementW = 2U;
    constexpr static std::uint8_t NtGdiGetColorAdjustment = 0U;
    constexpr static std::uint8_t NtGdiGetColorSpaceforBitmap = 0U;
    constexpr static std::uint8_t NtGdiGetCurrentDpiInfo = 0U;
    constexpr static std::uint8_t NtGdiGetDCDpiScaleValue = 0U;
    constexpr static std::uint8_t NtGdiGetDeviceCaps = 0U;
    constexpr static std::uint8_t NtGdiGetDeviceCapsAll = 0U;
    constexpr static std::uint8_t NtGdiGetDeviceWidth = 0U;
    constexpr static std::uint8_t NtGdiGetDhpdev = 0U;
    constexpr static std::uint8_t NtGdiGetETM = 0U;
    constexpr static std::uint8_t NtGdiGetEmbUFI = 3U;
    constexpr static std::uint8_t NtGdiGetEmbedFonts = 0U;
    constexpr static std::uint8_t NtGdiGetEntry = 0U;
    constexpr static std::uint8_t NtGdiGetEudcTimeStampEx = 0U;
    constexpr static std::uint8_t NtGdiGetFontFileData = 1U;
    constexpr static std::uint8_t NtGdiGetFontFileInfo = 1U;
    constexpr static std::uint8_t NtGdiGetFontResourceInfoInternalW = 3U;
    constexpr static std::uint8_t NtGdiGetFontUnicodeRanges = 0U;
    constexpr static std::uint8_t NtGdiGetGlyphIndicesW = 1U;
    constexpr static std::uint8_t NtGdiGetGlyphIndicesWInternal = 2U;
    constexpr static std::uint8_t NtGdiGetGlyphOutline = 4U;
    constexpr static std::uint8_t NtGdiGetKerningPairs = 0U;
    constexpr static std::uint8_t NtGdiGetLinkedUFIs = 0U;
    constexpr static std::uint8_t NtGdiGetMiterLimit = 0U;
    constexpr static std::uint8_t NtGdiGetMonitorID = 0U;
    constexpr static std::uint8_t NtGdiGetNumberOfPhysicalMonitors = 0U;
    constexpr static std::uint8_t NtGdiGetOPMInformation = 0U;
    constexpr static std::uint8_t NtGdiGetOPMRandomNumber = 0U;
    constexpr static std::uint8_t NtGdiGetObjectBitmapHandle = 0U;
    constexpr static std::uint8_t NtGdiGetPath = 0U;
    constexpr static std::uint8_t NtGdiGetPerBandInfo = 0U;
    constexpr static std::uint8_t NtGdiGetPhysicalMonitorDescription = 0U;
    constexpr static std::uint8_t NtGdiGetPhysicalMonitorFromTarget = 0U;
    constexpr static std::uint8_t NtGdiGetPhysicalMonitors = 0U;
    constexpr static std::uint8_t NtGdiGetProcessSessionFonts = 1U;
    constexpr static std::uint8_t NtGdiGetPublicFontTableChangeCookie = 0U;
    constexpr static std::uint8_t NtGdiGetRealizationInfo = 0U;
    constexpr static std::uint8_t NtGdiGetServerMetaFileBits = 3U;
    constexpr static std::uint8_t NtGdiGetSpoolMessage = 0U;
    constexpr static std::uint8_t NtGdiGetStats = 1U;
    constexpr static std::uint8_t NtGdiGetStringBitmapW = 1U;
    constexpr static std::uint8_t NtGdiGetSuggestedOPMProtectedOutputArraySize = 0U;
    constexpr static std::uint8_t NtGdiGetTextExtentExW = 4U;
    constexpr static std::uint8_t NtGdiGetUFI = 2U;
    constexpr static std::uint8_t NtGdiGetUFIPathname = 6U;
    constexpr static std::uint8_t NtGdiGradientFill = 2U;
    constexpr static std::uint8_t NtGdiHLSurfGetInformation = 0U;
    constexpr static std::uint8_t NtGdiHLSurfSetInformation = 0U;
    constexpr static std::uint8_t NtGdiHT_Get8BPPFormatPalette = 0U;
    constexpr static std::uint8_t NtGdiHT_Get8BPPMaskPalette = 2U;
    constexpr static std::uint8_t NtGdiIcmBrushInfo = 4U;
    constexpr static std::uint8_t NtGdiInit = 0U;
    constexpr static std::uint8_t NtGdiInit2 = 0U;
    constexpr static std::uint8_t NtGdiInitSpool = 0U;
    constexpr static std::uint8_t NtGdiMakeFontDir = 1U;
    constexpr static std::uint8_t NtGdiMakeInfoDC = 0U;
    constexpr static std::uint8_t NtGdiMakeObjectUnXferable = 0U;
    constexpr static std::uint8_t NtGdiMakeObjectXferable = 0U;
    constexpr static std::uint8_t NtGdiMirrorWindowOrg = 0U;
    constexpr static std::uint8_t NtGdiMonoBitmap = 0U;
    constexpr static std::uint8_t NtGdiMoveTo = 0U;
    constexpr static std::uint8_t NtGdiOffsetClipRgn = 0U;
    constexpr static std::uint8_t NtGdiPATHOBJ_bEnum = 0U;
    constexpr static std::uint8_t NtGdiPATHOBJ_bEnumClipLines = 0U;
    constexpr static std::uint8_t NtGdiPATHOBJ_vEnumStart = 0U;
    constexpr static std::uint8_t NtGdiPATHOBJ_vEnumStartClipLines = 0U;
    constexpr static std::uint8_t NtGdiPATHOBJ_vGetBounds = 0U;
    constexpr static std::uint8_t NtGdiPathToRegion = 0U;
    constexpr static std::uint8_t NtGdiPlgBlt = 7U;
    constexpr static std::uint8_t NtGdiPolyDraw = 0U;
    constexpr static std::uint8_t NtGdiPolyTextOutW = 0U;
    constexpr static std::uint8_t NtGdiPtInRegion = 0U;
    constexpr static std::uint8_t NtGdiPtVisible = 0U;
    constexpr static std::uint8_t NtGdiQueryFonts = 0U;
    constexpr static std::uint8_t NtGdiRemoveFontResourceW = 2U;
    constexpr static std::uint8_t NtGdiRemoveMergeFont = 0U;
    constexpr static std::uint8_t NtGdiResetDC = 1U;
    constexpr static std::uint8_t NtGdiResizePalette = 0U;
    constexpr static std::uint8_t NtGdiRoundRect = 3U;
    constexpr static std::uint8_t NtGdiSTROBJ_bEnum = 0U;
    constexpr static std::uint8_t NtGdiSTROBJ_bEnumPositionsOnly = 0U;
    constexpr static std::uint8_t NtGdiSTROBJ_bGetAdvanceWidths = 0U;
    constexpr static std::uint8_t NtGdiSTROBJ_dwGetCodePage = 0U;
    constexpr static std::uint8_t NtGdiSTROBJ_vEnumStart = 0U;
    constexpr static std::uint8_t NtGdiScaleRgn = 0U;
    constexpr static std::uint8_t NtGdiScaleValues = 0U;
    constexpr static std::uint8_t NtGdiScaleViewportExtEx = 2U;
    constexpr static std::uint8_t NtGdiScaleWindowExtEx = 2U;
    constexpr static std::uint8_t NtGdiSelectBrush = 0U;
    constexpr static std::uint8_t NtGdiSelectClipPath = 0U;
    constexpr static std::uint8_t NtGdiSelectPen = 0U;
    constexpr static std::uint8_t NtGdiSetBitmapAttributes = 0U;
    constexpr static std::uint8_t NtGdiSetBrushAttributes = 0U;
    constexpr static std::uint8_t NtGdiSetColorAdjustment = 0U;
    constexpr static std::uint8_t NtGdiSetColorSpace = 0U;
    constexpr static std::uint8_t NtGdiSetFontXform = 0U;
    constexpr static std::uint8_t NtGdiSetIcmMode = 0U;
    constexpr static std::uint8_t NtGdiSetLinkedUFIs = 0U;
    constexpr static std::uint8_t NtGdiSetMagicColors = 0U;
    constexpr static std::uint8_t NtGdiSetOPMSigningKeyAndSequenceNumbers = 0U;
    constexpr static std::uint8_t NtGdiSetPUMPDOBJ = 0U;
    constexpr static std::uint8_t NtGdiSetPixelFormat = 0U;
    constexpr static std::uint8_t NtGdiSetRectRgn = 1U;
    constexpr static std::uint8_t NtGdiSetSizeDevice = 0U;
    constexpr static std::uint8_t NtGdiSetSystemPaletteUse = 0U;
    constexpr static std::uint8_t NtGdiSetTextJustification = 0U;
    constexpr static std::uint8_t NtGdiSetUMPDSandboxState = 0U;
    constexpr static std::uint8_t NtGdiStartDoc = 0U;
    constexpr static std::uint8_t NtGdiStartPage = 0U;
    constexpr static std::uint8_t NtGdiStrokeAndFillPath = 0U;
    constexpr static std::uint8_t NtGdiStrokePath = 0U;
    constexpr static std::uint8_t NtGdiSwapBuffers = 0U;
    constexpr static std::uint8_t NtGdiTransparentBlt = 7U;
    constexpr static std::uint8_t NtGdiUMPDEngFreeUserMem = 0U;
    constexpr static std::uint8_t NtGdiUnloadPrinterDriver = 0U;
    constexpr static std::uint8_t NtGdiUnmapMemFont = 0U;
    constexpr static std::uint8_t NtGdiUpdateColors = 0U;
    constexpr static std::uint8_t NtGdiUpdateTransform = 0U;
    constexpr static std::uint8_t NtGdiWaitForTextReady = 0U;
    constexpr static std::uint8_t NtGdiWidenPath = 0U;
    constexpr static std::uint8_t NtGdiXFORMOBJ_bApplyXform = 1U;
    constexpr static std::uint8_t NtGdiXFORMOBJ_iGetXform = 0U;
    constexpr static std::uint8_t NtGdiXLATEOBJ_cGetPalette = 0U;
    constexpr static std::uint8_t NtUserGetOwnerTransformedMonitorRect = 0U;
    constexpr static std::uint8_t NtGdiXLATEOBJ_hGetColorTransform = 0U;
    constexpr static std::uint8_t NtGdiXLATEOBJ_iXlate = 0U;
    constexpr static std::uint8_t NtHWCursorUpdatePointer = 0U;
    constexpr static std::uint8_t NtInputSpaceRegionFromPoint = 1U;
    constexpr static std::uint8_t NtIsOneCoreTransformMode = 0U;
    constexpr static std::uint8_t NtKSTInitialize = 0U;
    constexpr static std::uint8_t NtKSTWait = 0U;
    constexpr static std::uint8_t NtMITAccessibilityTimerNotification = 0U;
    constexpr static std::uint8_t NtMITActivateInputProcessing = 0U;
    constexpr static std::uint8_t NtMITConfigureVirtualTouchpad = 0U;
    constexpr static std::uint8_t NtMITCoreMsgKOpenConnectionTo = 0U;
    constexpr static std::uint8_t NtMITDeactivateInputProcessing = 0U;
    constexpr static std::uint8_t NtMITDisableMouseIntercept = 0U;
    constexpr static std::uint8_t NtMITDispatchCompletion = 0U;
    constexpr static std::uint8_t NtMITEnableMouseIntercept = 0U;
    constexpr static std::uint8_t NtMITGetCursorUpdateHandle = 0U;
    constexpr static std::uint8_t NtMITInitMinuserThread = 0U;
    constexpr static std::uint8_t NtMITMinuserSetInputTransformOffset = 0U;
    constexpr static std::uint8_t NtMITMinuserWindowDestroyed = 0U;
    constexpr static std::uint8_t NtMITPostMouseInputMessage = 0U;
    constexpr static std::uint8_t NtMITPostThreadEventMessage = 1U;
    constexpr static std::uint8_t NtMITPostWindowEventMessage = 1U;
    constexpr static std::uint8_t NtMITPrepareReceiveInputMessage = 2U;
    constexpr static std::uint8_t NtMITPrepareSendInputMessage = 0U;
    constexpr static std::uint8_t NtMITProcessDelegateCapturedPointers = 0U;
    constexpr static std::uint8_t NtMITSetInputCallbacks = 0U;
    constexpr static std::uint8_t NtMITSetInputDelegationMode = 0U;
    constexpr static std::uint8_t NtMITSetInputObservationState = 0U;
    constexpr static std::uint8_t NtMITSetKeyboardInputRoutingPolicy = 0U;
    constexpr static std::uint8_t NtMITSetKeyboardOverriderState = 0U;
    constexpr static std::uint8_t NtMITSetLastInputRecipient = 0U;
    constexpr static std::uint8_t NtMITSynthesizeKeyboardInput = 0U;
    constexpr static std::uint8_t NtMITSynthesizeMouseInput = 0U;
    constexpr static std::uint8_t NtMITSynthesizeTouchInput = 0U;
    constexpr static std::uint8_t NtMITUninitMinuserThread = 0U;
    constexpr static std::uint8_t NtMITUpdateInputGlobals = 1U;
    constexpr static std::uint8_t NtMapVisualRelativePoints = 3U;
    constexpr static std::uint8_t NtMinGetInputTransform = 0U;
    constexpr static std::uint8_t NtMinInteropCoreMessagingWithInput = 0U;
    constexpr static std::uint8_t NtMinQPeekForInput = 5U;
    constexpr static std::uint8_t NtMinQSuspendInputProcessing = 0U;
    constexpr static std::uint8_t NtMinQUpdateWakeMask = 0U;
    constexpr static std::uint8_t NtModerncoreBeginLayoutUpdate = 0U;
    constexpr static std::uint8_t NtModerncoreCreateDCompositionHwndTarget = 0U;
    constexpr static std::uint8_t NtModerncoreCreateGDIHwndTarget = 0U;
    constexpr static std::uint8_t NtModerncoreDestroyDCompositionHwndTarget = 0U;
    constexpr static std::uint8_t NtModerncoreDestroyGDIHwndTarget = 0U;
    constexpr static std::uint8_t NtModerncoreEnableResizeLayoutSynchronization = 0U;
    constexpr static std::uint8_t NtModerncoreGetNavigationWindowVisual = 0U;
    constexpr static std::uint8_t NtModerncoreGetResizeDCompositionSynchronizationObject = 0U;
    constexpr static std::uint8_t NtModerncoreGetWindowContentVisual = 0U;
    constexpr static std::uint8_t NtModerncoreIdleTimerThread = 0U;
    constexpr static std::uint8_t NtModerncoreIsResizeLayoutSynchronizationEnabled = 0U;
    constexpr static std::uint8_t NtModerncoreProcessConnect = 0U;
    constexpr static std::uint8_t NtModerncoreRegisterEnhancedNavigationWindowHandle = 0U;
    constexpr static std::uint8_t NtModerncoreRegisterNavigationWindowHandle = 0U;
    constexpr static std::uint8_t NtModerncoreSetNavigationServiceSid = 0U;
    constexpr static std::uint8_t NtModerncoreUnregisterNavigationWindowHandle = 0U;
    constexpr static std::uint8_t NtNotifyPresentToCompositionSurface = 0U;
    constexpr static std::uint8_t NtOpenCompositionSurfaceDirtyRegion = 0U;
    constexpr static std::uint8_t NtOpenCompositionSurfaceRealizationInfo = 0U;
    constexpr static std::uint8_t NtOpenCompositionSurfaceSectionInfo = 0U;
    constexpr static std::uint8_t NtQueryCompositionInputIsImplicit = 0U;
    constexpr static std::uint8_t NtQueryCompositionInputQueueAndTransform = 0U;
    constexpr static std::uint8_t NtQueryCompositionInputSink = 0U;
    constexpr static std::uint8_t NtQueryCompositionInputSinkLuid = 0U;
    constexpr static std::uint8_t NtQueryCompositionInputSinkViewId = 0U;
    constexpr static std::uint8_t NtQueryCompositionSurfaceBinding = 0U;
    constexpr static std::uint8_t NtQueryCompositionSurfaceFrameRate = 0U;
    constexpr static std::uint8_t NtQueryCompositionSurfaceHDRMetaData = 1U;
    constexpr static std::uint8_t NtQueryCompositionSurfaceRenderingRealization = 0U;
    constexpr static std::uint8_t NtQueryCompositionSurfaceStatistics = 0U;
    constexpr static std::uint8_t NtRIMAddInputObserver = 4U;
    constexpr static std::uint8_t NtRIMAreSiblingDevices = 0U;
    constexpr static std::uint8_t NtRIMDeviceIoControl = 5U;
    constexpr static std::uint8_t NtRIMEnableMonitorMappingForDevice = 0U;
    constexpr static std::uint8_t NtRIMFreeInputBuffer = 0U;
    constexpr static std::uint8_t NtRIMGetDevicePreparsedData = 0U;
    constexpr static std::uint8_t NtRIMGetDevicePreparsedDataLockfree = 0U;
    constexpr static std::uint8_t NtRIMGetDeviceProperties = 0U;
    constexpr static std::uint8_t NtRIMGetDevicePropertiesLockfree = 0U;
    constexpr static std::uint8_t NtRIMGetPhysicalDeviceRect = 0U;
    constexpr static std::uint8_t NtRIMGetSourceProcessId = 0U;
    constexpr static std::uint8_t NtRIMObserveNextInput = 0U;
    constexpr static std::uint8_t NtRIMOnAsyncPnpWorkNotification = 0U;
    constexpr static std::uint8_t NtRIMOnPnpNotification = 0U;
    constexpr static std::uint8_t NtRIMOnTimerNotification = 0U;
    constexpr static std::uint8_t NtRIMQueryDevicePath = 0U;
    constexpr static std::uint8_t NtRIMReadInput = 3U;
    constexpr static std::uint8_t NtRIMRegisterForInputEx = 6U;
    constexpr static std::uint8_t NtRIMRemoveInputObserver = 0U;
    constexpr static std::uint8_t NtRIMSetDeadzoneRotation = 0U;
    constexpr static std::uint8_t NtRIMSetExtendedDeviceProperty = 0U;
    constexpr static std::uint8_t NtRIMSetTestModeStatus = 0U;
    constexpr static std::uint8_t NtRIMUnregisterForInput = 0U;
    constexpr static std::uint8_t NtRIMUpdateInputObserverRegistration = 0U;
    constexpr static std::uint8_t NtSetCompositionSurfaceAnalogExclusive = 0U;
    constexpr static std::uint8_t NtSetCompositionSurfaceBufferUsage = 1U;
    constexpr static std::uint8_t NtSetCompositionSurfaceDirectFlipState = 0U;
    constexpr static std::uint8_t NtSetCompositionSurfaceFlipAwayFence = 1U;
    constexpr static std::uint8_t NtSetCompositionSurfaceIndependentFlipInfo = 4U;
    constexpr static std::uint8_t NtSetCompositionSurfaceStatistics = 0U;
    constexpr static std::uint8_t NtSetCursorInputSpace = 0U;
    constexpr static std::uint8_t NtSetPointerDeviceInputSpace = 0U;
    constexpr static std::uint8_t NtSetShellCursorState = 0U;
    constexpr static std::uint8_t NtTokenManagerConfirmOutstandingAnalogToken = 0U;
    constexpr static std::uint8_t NtTokenManagerCreateCompositionTokenHandle = 2U;
    constexpr static std::uint8_t NtTokenManagerCreateFlipObjectReturnTokenHandle = 0U;
    constexpr static std::uint8_t NtTokenManagerCreateFlipObjectTokenHandle = 5U;
    constexpr static std::uint8_t NtTokenManagerGetAnalogExclusiveSurfaceUpdates = 1U;
    constexpr static std::uint8_t NtTokenManagerGetAnalogExclusiveTokenEvent = 0U;
    constexpr static std::uint8_t NtTokenManagerOpenSectionAndEvents = 0U;
    constexpr static std::uint8_t NtTokenManagerThread = 0U;
    constexpr static std::uint8_t NtUnBindCompositionSurface = 0U;
    constexpr static std::uint8_t NtUpdateInputSinkTransforms = 0U;
    constexpr static std::uint8_t NtUserAcquireIAMKey = 0U;
    constexpr static std::uint8_t NtUserAcquireInteractiveControlBackgroundAccess = 0U;
    constexpr static std::uint8_t NtUserAddClipboardFormatListener = 0U;
    constexpr static std::uint8_t NtUserAddVisualIdentifier = 0U;
    constexpr static std::uint8_t NtUserAllowSetForegroundWindow = 0U;
    constexpr static std::uint8_t NtUserApplyWindowAction = 0U;
    constexpr static std::uint8_t NtUserArrangeIconicWindows = 0U;
    constexpr static std::uint8_t NtUserAssociateInputContext = 0U;
    constexpr static std::uint8_t NtUserAutoPromoteMouseInPointer = 0U;
    constexpr static std::uint8_t NtUserAutoRotateScreen = 0U;
    constexpr static std::uint8_t NtUserBeginDeferWindowPos = 0U;
    constexpr static std::uint8_t NtUserBeginLayoutUpdate = 0U;
    constexpr static std::uint8_t NtUserBlockInput = 0U;
    constexpr static std::uint8_t NtUserBroadcastImeShowStatusChange = 0U;
    constexpr static std::uint8_t NtUserBroadcastThemeChangeEvent = 0U;
    constexpr static std::uint8_t NtUserBuildHimcList = 0U;
    constexpr static std::uint8_t NtUserBuildPropList = 0U;
    constexpr static std::uint8_t NtUserCalculatePopupWindowPosition = 1U;
    constexpr static std::uint8_t NtUserCanCurrentThreadChangeForeground = 0U;
    constexpr static std::uint8_t NtUserCancelQueueEventCompletionPacket = 0U;
    constexpr static std::uint8_t NtUserChangeDisplaySettings = 0U;
    constexpr static std::uint8_t NtUserChangeWindowMessageFilter = 0U;
    constexpr static std::uint8_t NtUserChangeWindowMessageFilterEx = 0U;
    constexpr static std::uint8_t NtUserCheckImeShowStatusInThread = 0U;
    constexpr static std::uint8_t NtUserCheckProcessForClipboardAccess = 0U;
    constexpr static std::uint8_t NtUserCheckProcessSession = 0U;
    constexpr static std::uint8_t NtUserCheckWindowThreadDesktop = 0U;
    constexpr static std::uint8_t NtUserChildWindowFromPointEx = 0U;
    constexpr static std::uint8_t NtUserCitSetInfo = 0U;
    constexpr static std::uint8_t NtUserClearForeground = 0U;
    constexpr static std::uint8_t NtUserClearWakeMask = 0U;
    constexpr static std::uint8_t NtUserClearWindowState = 0U;
    constexpr static std::uint8_t NtUserClipCursor = 0U;
    constexpr static std::uint8_t NtUserCompositionInputSinkLuidFromPoint = 1U;
    constexpr static std::uint8_t NtUserCompositionInputSinkViewInstanceIdFromPoint = 0U;
    constexpr static std::uint8_t NtUserConfigureActivationObject = 1U;
    constexpr static std::uint8_t NtUserConfirmResizeCommit = 0U;
    constexpr static std::uint8_t NtUserConvertPrimaryPointerToMouseDrag = 0U;
    constexpr static std::uint8_t NtUserConvertToInterceptWindow = 0U;
    constexpr static std::uint8_t NtUserCreateActivationObject = 0U;
    constexpr static std::uint8_t NtUserCreateBaseWindow = 0U;
    constexpr static std::uint8_t NtUserCreateDCompositionHwndTarget = 0U;
    constexpr static std::uint8_t NtUserCreateDesktopEx = 2U;
    constexpr static std::uint8_t NtUserCreateEmptyCursorObject = 0U;
    constexpr static std::uint8_t NtUserCreateInputContext = 0U;
    constexpr static std::uint8_t NtUserCreateLayoutSyncForHwnd = 0U;
    constexpr static std::uint8_t NtUserCreateMenu = 0U;
    constexpr static std::uint8_t NtUserCreatePalmRejectionDelayZone = 1U;
    constexpr static std::uint8_t NtUserCreatePopupMenu = 0U;
    constexpr static std::uint8_t NtUserCreateSyntheticPointerDevice2 = 0U;
    constexpr static std::uint8_t NtUserCreateSystemThreads = 0U;
    constexpr static std::uint8_t NtUserCreateWindowStation = 4U;
    constexpr static std::uint8_t NtUserCreateWindowStationEx = 5U;
    constexpr static std::uint8_t NtUserCsDdeUninitialize = 0U;
    constexpr static std::uint8_t NtUserCtxDisplayIOCtl = 0U;
    constexpr static std::uint8_t NtUserDWP_GetEnabledPopupOffset = 0U;
    constexpr static std::uint8_t NtUserDeferWindowDpiChanges = 0U;
    constexpr static std::uint8_t NtUserDeferWindowPosAndBand = 6U;
    constexpr static std::uint8_t NtUserDelegateCapturePointers = 0U;
    constexpr static std::uint8_t NtUserDelegateInput = 2U;
    constexpr static std::uint8_t NtUserDeregisterShellHookWindow = 0U;
    constexpr static std::uint8_t NtUserDestroyActivationObject = 0U;
    constexpr static std::uint8_t NtUserDestroyCaret = 0U;
    constexpr static std::uint8_t NtUserDestroyDCompositionHwndTarget = 0U;
    constexpr static std::uint8_t NtUserDestroyInputContext = 0U;
    constexpr static std::uint8_t NtUserDestroyPalmRejectionDelayZone = 0U;
    constexpr static std::uint8_t NtUserDisableImmersiveOwner = 0U;
    constexpr static std::uint8_t NtUserDisableProcessWindowFiltering = 0U;
    constexpr static std::uint8_t NtUserDisableProcessWindowsGhosting = 0U;
    constexpr static std::uint8_t NtUserDisableThreadIme = 0U;
    constexpr static std::uint8_t NtUserDiscardPointerFrameMessages = 0U;
    constexpr static std::uint8_t NtUserDisplayConfigGetDeviceInfo = 0U;
    constexpr static std::uint8_t NtUserDisplayConfigSetDeviceInfo = 0U;
    constexpr static std::uint8_t NtUserDoInitMessagePumpHook = 0U;
    constexpr static std::uint8_t NtUserDoMenuOperation = 0U;
    constexpr static std::uint8_t NtUserDoSoundConnect = 0U;
    constexpr static std::uint8_t NtUserDoSoundDisconnect = 0U;
    constexpr static std::uint8_t NtUserDoUninitMessagePumpHook = 0U;
    constexpr static std::uint8_t NtUserDownlevelTouchpad = 0U;
    constexpr static std::uint8_t NtUserDragDetect = 0U;
    constexpr static std::uint8_t NtUserDragObject = 1U;
    constexpr static std::uint8_t NtUserDrainThreadCoreMessagingCompletions = 0U;
    constexpr static std::uint8_t NtUserDrainThreadCoreMessagingCompletions2 = 0U;
    constexpr static std::uint8_t NtUserDrawAnimatedRects = 0U;
    constexpr static std::uint8_t NtUserDrawCaption = 0U;
    constexpr static std::uint8_t NtUserDrawCaptionTemp = 3U;
    constexpr static std::uint8_t NtUserDrawMenuBar = 0U;
    constexpr static std::uint8_t NtUserDrawMenuBarTemp = 1U;
    constexpr static std::uint8_t NtUserDwmGetRemoteSessionOcclusionEvent = 0U;
    constexpr static std::uint8_t NtUserDwmGetRemoteSessionOcclusionState = 0U;
    constexpr static std::uint8_t NtUserDwmGetThreadDesktopID = 0U;
    constexpr static std::uint8_t NtUserDwmKernelShutdown = 0U;
    constexpr static std::uint8_t NtUserDwmKernelStartup = 0U;
    constexpr static std::uint8_t NtUserDwmLockScreenUpdates = 0U;
    constexpr static std::uint8_t NtUserDwmValidateWindow = 0U;
    constexpr static std::uint8_t NtUserDwmWindowNotificationsEnabled = 0U;
    constexpr static std::uint8_t NtUserEnableChildWindowDpiMessage = 0U;
    constexpr static std::uint8_t NtUserEnableIAMAccess = 0U;
    constexpr static std::uint8_t NtUserEnableModernAppWindowKeyboardIntercept = 0U;
    constexpr static std::uint8_t NtUserEnableMouseInPointer = 0U;
    constexpr static std::uint8_t NtUserEnableMouseInPointerForThread = 0U;
    constexpr static std::uint8_t NtUserEnableMouseInPointerForWindow = 0U;
    constexpr static std::uint8_t NtUserEnableMouseInputForCursorSuppression = 0U;
    constexpr static std::uint8_t NtUserEnableNonClientDpiScaling = 0U;
    constexpr static std::uint8_t NtUserEnableResizeLayoutSynchronization = 0U;
    constexpr static std::uint8_t NtUserEnableSessionForMMCSS = 0U;
    constexpr static std::uint8_t NtUserEnableShellWindowManagementBehavior = 0U;
    constexpr static std::uint8_t NtUserEnableSoftwareCursorForScreenCapture = 0U;
    constexpr static std::uint8_t NtUserEnableSynchronizedLayout = 0U;
    constexpr static std::uint8_t NtUserEnableTouchPad = 0U;
    constexpr static std::uint8_t NtUserEnableWindow = 0U;
    constexpr static std::uint8_t NtUserEnableWindowGDIScaledDpiMessage = 0U;
    constexpr static std::uint8_t NtUserSetSensorPresence = 0U;
    constexpr static std::uint8_t NtUserEnableWindowResizeOptimization = 0U;
    constexpr static std::uint8_t NtUserEnableWindowShellWindowManagementBehavior = 0U;
    constexpr static std::uint8_t NtUserEndMenu = 0U;
    constexpr static std::uint8_t NtUserEnsureDpiDepSysMetCacheForPlateau = 0U;
    constexpr static std::uint8_t NtUserEnsureDpiMetricsForDpi = 0U;
    constexpr static std::uint8_t NtUserEnsureDpiServerInfoForDpi = 0U;
    constexpr static std::uint8_t NtUserEnsureOemBitmapInfoForDpi = 0U;
    constexpr static std::uint8_t NtUserEnterMoveSizeLoop = 0U;
    constexpr static std::uint8_t NtUserEnumClipboardFormats = 0U;
    constexpr static std::uint8_t NtUserEvent = 0U;
    constexpr static std::uint8_t NtUserFlashWindowEx = 0U;
    constexpr static std::uint8_t NtUserForceEnableNumpadTranslation = 0U;
    constexpr static std::uint8_t NtUserForceWindowToDpiForTest = 0U;
    constexpr static std::uint8_t NtUserFrostCrashedWindow = 0U;
    constexpr static std::uint8_t NtUserFunctionalizeDisplayConfig = 2U;
    constexpr static std::uint8_t NtUserGetActiveProcessesDpis = 0U;
    constexpr static std::uint8_t NtUserGetAppImeLevel = 0U;
    constexpr static std::uint8_t NtUserGetAutoRotationState = 0U;
    constexpr static std::uint8_t NtUserGetCIMSSM = 0U;
    constexpr static std::uint8_t NtUserGetCaretPos = 0U;
    constexpr static std::uint8_t NtUserGetClassIcoCur = 0U;
    constexpr static std::uint8_t NtUserGetClipCursor = 0U;
    constexpr static std::uint8_t NtUserGetClipboardAccessToken = 0U;
    constexpr static std::uint8_t NtUserGetClipboardMetadata = 0U;
    constexpr static std::uint8_t NtUserGetClipboardViewer = 0U;
    constexpr static std::uint8_t NtUserGetComboBoxInfo = 0U;
    constexpr static std::uint8_t NtUserGetCurrentDpiInfoForWindow = 0U;
    constexpr static std::uint8_t NtUserGetCurrentInputMessageSource = 0U;
    constexpr static std::uint8_t NtUserGetCursor = 0U;
    constexpr static std::uint8_t NtUserGetCursorInfo = 0U;
    constexpr static std::uint8_t NtUserGetCursorPos = 0U;
    constexpr static std::uint8_t NtUserGetDCompositionHwndBitmap = 0U;
    constexpr static std::uint8_t NtUserGetDManipHookInitFunction = 0U;
    constexpr static std::uint8_t NtUserGetDesktopID = 0U;
    constexpr static std::uint8_t NtUserGetDesktopVisualTransform = 0U;
    constexpr static std::uint8_t NtUserGetDeviceChangeInfo = 0U;
    constexpr static std::uint8_t NtUserGetDisplayAutoRotationPreferences = 0U;
    constexpr static std::uint8_t NtUserGetDisplayAutoRotationPreferencesByProcessId = 0U;
    constexpr static std::uint8_t NtUserGetDisplayConfigBufferSizes = 0U;
    constexpr static std::uint8_t NtUserGetDpiForCurrentProcess = 0U;
    constexpr static std::uint8_t NtUserGetDpiForMonitor = 0U;
    constexpr static std::uint8_t NtUserGetDwmCursorShape = 0U;
    constexpr static std::uint8_t NtUserGetExtendedPointerDeviceProperty = 0U;
    constexpr static std::uint8_t NtUserGetGestureConfig = 2U;
    constexpr static std::uint8_t NtUserGetGestureExtArgs = 0U;
    constexpr static std::uint8_t NtUserGetGestureInfo = 0U;
    constexpr static std::uint8_t NtUserGetGuiResources = 0U;
    constexpr static std::uint8_t NtUserGetHDevName = 0U;
    constexpr static std::uint8_t NtUserGetHimetricScaleFactorFromPixelLocation = 1U;
    constexpr static std::uint8_t NtUserGetIMEShowStatus = 0U;
    constexpr static std::uint8_t NtUserGetImeHotKey = 0U;
    constexpr static std::uint8_t NtUserGetImeInfoEx = 0U;
    constexpr static std::uint8_t NtUserGetInputContainerId = 0U;
    constexpr static std::uint8_t NtUserGetInputDesktop = 0U;
    constexpr static std::uint8_t NtUserGetInputEvent = 0U;
    constexpr static std::uint8_t NtUserGetInputLocaleInfo = 0U;
    constexpr static std::uint8_t NtUserGetInteractiveControlDeviceInfo = 0U;
    constexpr static std::uint8_t NtUserGetInteractiveControlInfo = 0U;
    constexpr static std::uint8_t NtUserGetInteractiveCtrlSupportedWaveforms = 0U;
    constexpr static std::uint8_t NtUserGetKeyNameText = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardInputThreadId = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardLayout = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardLayoutName = 0U;
    constexpr static std::uint8_t NtUserGetKeyboardType = 0U;
    constexpr static std::uint8_t NtUserGetLatestInputMessageData = 0U;
    constexpr static std::uint8_t NtUserGetLayeredWindowAttributes = 0U;
    constexpr static std::uint8_t NtUserGetListBoxInfo = 0U;
    constexpr static std::uint8_t NtUserGetMenuIndex = 0U;
    constexpr static std::uint8_t NtUserGetMenuItemRect = 0U;
    constexpr static std::uint8_t NtUserGetMessagePos = 0U;
    constexpr static std::uint8_t NtUserGetMinuserIdForBaseWindow = 0U;
    constexpr static std::uint8_t NtUserGetModernAppWindow = 0U;
    constexpr static std::uint8_t NtUserGetMouseMovePointsEx = 1U;
    constexpr static std::uint8_t NtUserGetOemBitmapSize = 0U;
    constexpr static std::uint8_t NtUserGetPhysicalDeviceRect = 0U;
    constexpr static std::uint8_t NtUserGetPointerCursorId = 0U;
    constexpr static std::uint8_t NtUserGetPointerDevice = 0U;
    constexpr static std::uint8_t NtUserGetPointerDeviceCursors = 0U;
    constexpr static std::uint8_t NtUserGetPointerDeviceInputSpace = 0U;
    constexpr static std::uint8_t NtUserGetPointerDeviceOrientation = 0U;
    constexpr static std::uint8_t NtUserGetPointerDeviceProperties = 0U;
    constexpr static std::uint8_t NtUserGetPointerDeviceRects = 0U;
    constexpr static std::uint8_t NtUserGetPointerDevices = 0U;
    constexpr static std::uint8_t NtUserGetPointerFrameTimes = 0U;
    constexpr static std::uint8_t NtUserGetPointerIdForPromotion = 0U;
    constexpr static std::uint8_t NtUserGetPointerInfoList = 4U;
    constexpr static std::uint8_t NtUserGetPointerInputTransform = 0U;
    constexpr static std::uint8_t NtUserGetPointerProprietaryId = 0U;
    constexpr static std::uint8_t NtUserGetPointerType = 0U;
    constexpr static std::uint8_t NtUserGetPriorityClipboardFormat = 0U;
    constexpr static std::uint8_t NtUserGetProcessDefaultLayout = 0U;
    constexpr static std::uint8_t NtUserGetProcessDpiAwarenessContext = 0U;
    constexpr static std::uint8_t NtUserGetProcessUIContextInformation = 0U;
    constexpr static std::uint8_t NtUserGetProp2 = 0U;
    constexpr static std::uint8_t NtUserGetQueueIocp = 0U;
    constexpr static std::uint8_t NtUserGetQueueStatus = 0U;
    constexpr static std::uint8_t NtUserGetQueueStatusReadonly = 0U;
    constexpr static std::uint8_t NtUserGetRawInputBuffer = 0U;
    constexpr static std::uint8_t NtUserGetRawInputData = 1U;
    constexpr static std::uint8_t NtUserGetRawInputDeviceInfo = 0U;
    constexpr static std::uint8_t NtUserGetRawInputDeviceList = 0U;
    constexpr static std::uint8_t NtUserGetRawPointerDeviceData = 1U;
    constexpr static std::uint8_t NtUserGetRegisteredRawInputDevices = 0U;
    constexpr static std::uint8_t NtUserGetRequiredCursorSizes = 0U;
    constexpr static std::uint8_t NtUserGetResizeDCompositionSynchronizationObject = 0U;
    constexpr static std::uint8_t NtUserGetSendMessageReceiver = 0U;
    constexpr static std::uint8_t NtUserGetSharedWindowData = 0U;
    constexpr static std::uint8_t NtUserGetSysMenuOffset = 0U;
    constexpr static std::uint8_t NtUserGetSystemContentRects = 0U;
    constexpr static std::uint8_t NtUserGetSystemDpiForProcess = 0U;
    constexpr static std::uint8_t NtUserGetTopLevelWindow = 0U;
    constexpr static std::uint8_t NtUserGetTouchInputInfo = 0U;
    constexpr static std::uint8_t NtUserGetTouchValidationStatus = 0U;
    constexpr static std::uint8_t NtUserGetUniformSpaceMapping = 0U;
    constexpr static std::uint8_t NtUserGetUnpredictedMessagePos = 0U;
    constexpr static std::uint8_t NtUserGetUpdatedClipboardFormats = 0U;
    constexpr static std::uint8_t NtUserGetWOWClass = 0U;
    constexpr static std::uint8_t NtUserGetWinStationInfo = 0U;
    constexpr static std::uint8_t NtUserGetWindowBand = 0U;
    constexpr static std::uint8_t NtUserGetWindowCompositionAttribute = 0U;
    constexpr static std::uint8_t NtUserGetWindowCompositionInfo = 0U;
    constexpr static std::uint8_t NtUserGetWindowContextHelpId = 0U;
    constexpr static std::uint8_t NtUserGetWindowDisplayAffinity = 0U;
    constexpr static std::uint8_t NtUserGetWindowFeedbackSetting = 1U;
    constexpr static std::uint8_t NtUserGetWindowMinimizeRect = 0U;
    constexpr static std::uint8_t NtUserGetWindowProcessHandle = 0U;
    constexpr static std::uint8_t NtUserGetWindowRgnEx = 0U;
    constexpr static std::uint8_t NtUserGetWindowThreadProcessId = 0U;
    constexpr static std::uint8_t NtUserGetWindowTrackInfoAsync = 0U;
    constexpr static std::uint8_t NtUserGhostWindowFromHungWindow = 0U;
    constexpr static std::uint8_t NtUserHandleDelegatedInput = 0U;
    constexpr static std::uint8_t NtUserHandleSystemThreadCreationFailure = 0U;
    constexpr static std::uint8_t NtUserHardErrorControl = 0U;
    constexpr static std::uint8_t NtUserHideCursorNoCapture = 0U;
    constexpr static std::uint8_t NtUserHidePointerContactVisualization = 0U;
    constexpr static std::uint8_t NtUserHiliteMenuItem = 0U;
    constexpr static std::uint8_t NtUserHungWindowFromGhostWindow = 0U;
    constexpr static std::uint8_t NtUserHwndQueryRedirectionInfo = 0U;
    constexpr static std::uint8_t NtUserHwndSetRedirectionInfo = 0U;
    constexpr static std::uint8_t NtUserImpersonateDdeClientWindow = 0U;
    constexpr static std::uint8_t NtUserInheritWindowMonitor = 0U;
    constexpr static std::uint8_t NtUserInitAnsiOem = 0U;
    constexpr static std::uint8_t NtUserInitThreadCoreMessagingIocp = 0U;
    constexpr static std::uint8_t NtUserInitThreadCoreMessagingIocp2 = 0U;
    constexpr static std::uint8_t NtUserInitialize = 0U;
    constexpr static std::uint8_t NtUserInitializeClientPfnArrays = 0U;
    constexpr static std::uint8_t NtUserInitializeGenericHidInjection = 0U;
    constexpr static std::uint8_t NtUserInitializeInputDeviceInjection = 3U;
    constexpr static std::uint8_t NtUserInitializeTouchInjection = 0U;
    constexpr static std::uint8_t NtUserInitializeUserModeMenus = 0U;
    constexpr static std::uint8_t NtUserInjectDeviceInput = 0U;
    constexpr static std::uint8_t NtUserInjectGenericHidInput = 0U;
    constexpr static std::uint8_t NtUserInjectGesture = 1U;
    constexpr static std::uint8_t NtUserInjectKeyboardInput = 0U;
    constexpr static std::uint8_t NtUserInjectMouseInput = 0U;
    constexpr static std::uint8_t NtUserInjectPointerInput = 0U;
    constexpr static std::uint8_t NtUserInjectTouchInput = 0U;
    constexpr static std::uint8_t NtUserInjectTouchpadAction = 0U;
    constexpr static std::uint8_t NtUserInteractiveControlQueryUsage = 1U;
    constexpr static std::uint8_t NtUserInternalGetWindowIcon = 0U;
    constexpr static std::uint8_t NtUserInternalToUnicode = 2U;
    constexpr static std::uint8_t NtUserIsChildWindowDpiMessageEnabled = 0U;
    constexpr static std::uint8_t NtUserIsInterceptWindow = 0U;
    constexpr static std::uint8_t NtUserIsMouseInPointerEnabled = 0U;
    constexpr static std::uint8_t NtUserIsMouseInputEnabled = 0U;
    constexpr static std::uint8_t NtUserIsNonClientDpiScalingEnabled = 0U;
    constexpr static std::uint8_t NtUserIsResizeLayoutSynchronizationEnabled = 0U;
    constexpr static std::uint8_t NtUserIsTopLevelWindow = 0U;
    constexpr static std::uint8_t NtUserIsTouchWindow = 0U;
    constexpr static std::uint8_t NtUserIsUtilitySession = 0U;
    constexpr static std::uint8_t NtUserIsWindowBroadcastingDpiToChildren = 0U;
    constexpr static std::uint8_t NtUserIsWindowDisplayChangeSuppressed = 0U;
    constexpr static std::uint8_t NtUserIsWindowGDIScaledDpiMessageEnabled = 0U;
    constexpr static std::uint8_t NtUserKillSystemTimer = 0U;
    constexpr static std::uint8_t NtUserLW_LoadFonts = 0U;
    constexpr static std::uint8_t NtUserLayoutCompleted = 0U;
    constexpr static std::uint8_t NtUserLinkDpiCursor = 0U;
    constexpr static std::uint8_t NtUserLoadCursorsAndIcons = 0U;
    constexpr static std::uint8_t NtUserLoadKeyboardLayoutEx = 4U;
    constexpr static std::uint8_t NtUserLoadUserApiHook = 0U;
    constexpr static std::uint8_t NtUserLockCursor = 0U;
    constexpr static std::uint8_t NtUserLockSetForegroundWindow = 0U;
    constexpr static std::uint8_t NtUserLockWindowStation = 0U;
    constexpr static std::uint8_t NtUserLockWorkStation = 0U;
    constexpr static std::uint8_t NtUserLogicalToPerMonitorDPIPhysicalPoint = 0U;
    constexpr static std::uint8_t NtUserLogicalToPhysicalDpiPointForWindow = 0U;
    constexpr static std::uint8_t NtUserLogicalToPhysicalPoint = 0U;
    constexpr static std::uint8_t NtUserMNDragLeave = 0U;
    constexpr static std::uint8_t NtUserMNDragOver = 0U;
    constexpr static std::uint8_t NtUserMagControl = 0U;
    constexpr static std::uint8_t NtUserMagGetContextInformation = 0U;
    constexpr static std::uint8_t NtUserMagSetContextInformation = 0U;
    constexpr static std::uint8_t NtUserMapDesktopObject = 0U;
    constexpr static std::uint8_t NtUserMapPointsByVisualIdentifier = 1U;
    constexpr static std::uint8_t NtUserMarkWindowForRawMouse = 0U;
    constexpr static std::uint8_t NtUserMenuItemFromPoint = 0U;
    constexpr static std::uint8_t NtUserMessageBeep = 0U;
    constexpr static std::uint8_t NtUserMinInitialize = 0U;
    constexpr static std::uint8_t NtUserMinMaximize = 0U;
    constexpr static std::uint8_t NtUserModifyWindowTouchCapability = 0U;
    constexpr static std::uint8_t NtUserMsgWaitForMultipleObjectsEx = 1U;
    constexpr static std::uint8_t NtUserNavigateFocus = 0U;
    constexpr static std::uint8_t NtUserNlsKbdSendIMENotification = 0U;
    constexpr static std::uint8_t NtUserNotifyIMEStatus = 0U;
    constexpr static std::uint8_t NtUserNotifyOverlayWindow = 0U;
    constexpr static std::uint8_t NtUserOpenInputDesktop = 0U;
    constexpr static std::uint8_t NtUserOpenThreadDesktop = 0U;
    constexpr static std::uint8_t NtUserPaintMonitor = 0U;
    constexpr static std::uint8_t NtUserPerMonitorDPIPhysicalToLogicalPoint = 0U;
    constexpr static std::uint8_t NtUserPhysicalToLogicalDpiPointForWindow = 0U;
    constexpr static std::uint8_t NtUserPhysicalToLogicalPoint = 0U;
    constexpr static std::uint8_t NtUserPlayEventSound = 0U;
    constexpr static std::uint8_t NtUserPostKeyboardInputMessage = 0U;
    constexpr static std::uint8_t NtUserPostQuitMessage = 0U;
    constexpr static std::uint8_t NtUserPrepareForLogoff = 0U;
    constexpr static std::uint8_t NtUserPrintWindow = 0U;
    constexpr static std::uint8_t NtUserProcessInkFeedbackCommand = 0U;
    constexpr static std::uint8_t NtUserPromoteMouseInPointer = 0U;
    constexpr static std::uint8_t NtUserPromotePointer = 0U;
    constexpr static std::uint8_t NtUserQueryBSDRWindow = 0U;
    constexpr static std::uint8_t NtUserQueryDisplayConfig = 1U;
    constexpr static std::uint8_t NtUserQueryInformationThread = 0U;
    constexpr static std::uint8_t NtUserQueryInputContext = 0U;
    constexpr static std::uint8_t NtUserRaiseLowerShellWindow = 0U;
    constexpr static std::uint8_t NtUserRealChildWindowFromPoint = 0U;
    constexpr static std::uint8_t NtUserRealWaitMessageEx = 0U;
    constexpr static std::uint8_t NtUserRealizePalette = 0U;
    constexpr static std::uint8_t NtUserReassociateQueueEventCompletionPacket = 0U;
    constexpr static std::uint8_t NtUserRedrawFrame = 0U;
    constexpr static std::uint8_t NtUserRedrawFrameAndHook = 0U;
    constexpr static std::uint8_t NtUserRedrawTitle = 0U;
    constexpr static std::uint8_t NtUserRegisterBSDRWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterCloakedNotification = 0U;
    constexpr static std::uint8_t NtUserRegisterCoreMessagingEndPoint = 0U;
    constexpr static std::uint8_t NtUserRegisterDManipHook = 0U;
    constexpr static std::uint8_t NtUserRegisterEdgy = 0U;
    constexpr static std::uint8_t NtUserRegisterErrorReportingDialog = 0U;
    constexpr static std::uint8_t NtUserRegisterForCustomDockTargets = 0U;
    constexpr static std::uint8_t NtUserRegisterForTooltipDismissNotification = 0U;
    constexpr static std::uint8_t NtUserRegisterGhostWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterHotKey = 0U;
    constexpr static std::uint8_t NtUserRegisterLPK = 0U;
    constexpr static std::uint8_t NtUserRegisterLogonProcess = 0U;
    constexpr static std::uint8_t NtUserRegisterManipulationThread = 0U;
    constexpr static std::uint8_t NtUserRegisterPointerDeviceNotifications = 0U;
    constexpr static std::uint8_t NtUserRegisterPointerInputTarget = 0U;
    constexpr static std::uint8_t NtUserRegisterRawInputDevices = 0U;
    constexpr static std::uint8_t NtUserRegisterServicesProcess = 0U;
    constexpr static std::uint8_t NtUserRegisterSessionPort = 0U;
    constexpr static std::uint8_t NtUserRegisterShellHookWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterSiblingFrostWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterSystemThread = 0U;
    constexpr static std::uint8_t NtUserRegisterTasklist = 0U;
    constexpr static std::uint8_t NtUserRegisterTouchHitTestingWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterTouchPadCapable = 0U;
    constexpr static std::uint8_t NtUserRegisterTouchpadCapableWindow = 0U;
    constexpr static std::uint8_t NtUserRegisterUserApiHook = 0U;
    constexpr static std::uint8_t NtUserRegisterWindowArrangementCallout = 0U;
    constexpr static std::uint8_t NtUserReleaseCapture = 0U;
    constexpr static std::uint8_t NtUserReleaseDC = 0U;
    constexpr static std::uint8_t NtUserReleaseDwmHitTestWaiters = 0U;
    constexpr static std::uint8_t NtUserRemoteConnect = 0U;
    constexpr static std::uint8_t NtUserRemoteConnectState = 0U;
    constexpr static std::uint8_t NtUserRemoteConsoleShadowStop = 0U;
    constexpr static std::uint8_t NtUserRemoteDisconnect = 0U;
    constexpr static std::uint8_t NtUserRemoteNotify = 0U;
    constexpr static std::uint8_t NtUserRemotePassthruDisable = 0U;
    constexpr static std::uint8_t NtUserRemotePassthruEnable = 0U;
    constexpr static std::uint8_t NtUserRemoteReconnect = 0U;
    constexpr static std::uint8_t NtUserRemoteRedrawRectangle = 0U;
    constexpr static std::uint8_t NtUserRemoteRedrawScreen = 0U;
    constexpr static std::uint8_t NtUserRemoteShadowCleanup = 0U;
    constexpr static std::uint8_t NtUserRemoteShadowSetup = 0U;
    constexpr static std::uint8_t NtUserRemoteShadowStart = 0U;
    constexpr static std::uint8_t NtUserRemoteShadowStop = 0U;
    constexpr static std::uint8_t NtUserRemoteStopScreenUpdates = 0U;
    constexpr static std::uint8_t NtUserRemoteThinwireStats = 0U;
    constexpr static std::uint8_t NtUserRemoveClipboardFormatListener = 0U;
    constexpr static std::uint8_t NtUserRemoveInjectionDevice = 0U;
    constexpr static std::uint8_t NtUserRemoveQueueCompletion = 0U;
    constexpr static std::uint8_t NtUserRemoveVisualIdentifier = 0U;
    constexpr static std::uint8_t NtUserReplyMessage = 0U;
    constexpr static std::uint8_t NtUserReportInertia = 2U;
    constexpr static std::uint8_t NtUserRequestLowLatencyProfile = 0U;
    constexpr static std::uint8_t NtUserResetDblClk = 0U;
    constexpr static std::uint8_t NtUserResolveDesktopForWOW = 0U;
    constexpr static std::uint8_t NtUserRestoreWindowDpiChanges = 0U;
    constexpr static std::uint8_t NtUserScaleSystemMetricForDPIWithoutCache = 0U;
    constexpr static std::uint8_t NtUserScheduleDispatchNotification = 0U;
    constexpr static std::uint8_t NtUserSendEventMessage = 0U;
    constexpr static std::uint8_t NtUserSendInteractiveControlHapticsReport = 0U;
    constexpr static std::uint8_t NtUserSetActivationFilter = 0U;
    constexpr static std::uint8_t NtUserSetActiveProcessForMonitor = 0U;
    constexpr static std::uint8_t NtUserSetAdditionalForegroundBoostProcesses = 0U;
    constexpr static std::uint8_t NtUserSetAdditionalPowerThrottlingProcess = 0U;
    constexpr static std::uint8_t NtUserSetAppImeLevel = 0U;
    constexpr static std::uint8_t NtUserSetAutoRotation = 0U;
    constexpr static std::uint8_t NtUserSetBridgeWindowChild = 0U;
    constexpr static std::uint8_t NtUserSetBrokeredForeground = 0U;
    constexpr static std::uint8_t NtUserSetCalibrationData = 0U;
    constexpr static std::uint8_t NtUserSetCancelRotationDelayHintWindow = 0U;
    constexpr static std::uint8_t NtUserSetCaretBlinkTime = 0U;
    constexpr static std::uint8_t NtUserSetCaretPos = 0U;
    constexpr static std::uint8_t NtUserSetChildWindowNoActivate = 0U;
    constexpr static std::uint8_t NtUserSetClassWord = 0U;
    constexpr static std::uint8_t NtUserSetCoreWindow = 0U;
    constexpr static std::uint8_t NtUserSetCoreWindowPartner = 0U;
    constexpr static std::uint8_t NtUserSetCoveredWindowStates = 0U;
    constexpr static std::uint8_t NtUserSetCursorIconDataEx = 1U;
    constexpr static std::uint8_t NtUserSetCursorPos = 0U;
    constexpr static std::uint8_t NtUserSetDesktopColorTransform = 0U;
    constexpr static std::uint8_t NtUserSetDesktopVisualInputSink = 0U;
    constexpr static std::uint8_t NtUserSetDialogControlDpiChangeBehavior = 0U;
    constexpr static std::uint8_t NtUserSetDialogPointer = 0U;
    constexpr static std::uint8_t NtUserSetDialogSystemMenu = 0U;
    constexpr static std::uint8_t NtUserSetDisplayAutoRotationPreferences = 0U;
    constexpr static std::uint8_t NtUserSetDisplayConfig = 1U;
    constexpr static std::uint8_t NtUserSetDisplayMapping = 0U;
    constexpr static std::uint8_t NtUserSetDoubleClickTime = 0U;
    constexpr static std::uint8_t NtUserSetDpiForWindow = 0U;
    constexpr static std::uint8_t NtUserSetFeatureReportResponse = 0U;
    constexpr static std::uint8_t NtUserSetForegroundRedirectionForActivationObject = 0U;
    constexpr static std::uint8_t NtUserSetForegroundWindow = 0U;
    constexpr static std::uint8_t NtUserSetForegroundWindowForApplication = 0U;
    constexpr static std::uint8_t NtUserSetFullscreenMagnifierOffsetsDWMUpdated = 0U;
    constexpr static std::uint8_t NtUserSetGUISystemInformation = 0U;
    constexpr static std::uint8_t NtUserSetGestureConfig = 1U;
    constexpr static std::uint8_t NtUserSetImeHotKey = 1U;
    constexpr static std::uint8_t NtUserSetImeInfoEx = 0U;
    constexpr static std::uint8_t NtUserSetImeOwnerWindow = 0U;
    constexpr static std::uint8_t NtUserSetInputServiceState = 0U;
    constexpr static std::uint8_t NtUserSetInteractiveControlFocus = 0U;
    constexpr static std::uint8_t NtUserSetInteractiveCtrlRotationAngle = 1U;
    constexpr static std::uint8_t NtUserSetInternalWindowPos = 0U;
    constexpr static std::uint8_t NtUserSetJobUILimits = 0U;
    constexpr static std::uint8_t NtUserSetLayeredWindowAttributes = 0U;
    constexpr static std::uint8_t NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated = 0U;
    constexpr static std::uint8_t NtUserSetManipulationInputTarget = 2U;
    constexpr static std::uint8_t NtUserSetMaxTouchpadSensitivity = 0U;
    constexpr static std::uint8_t NtUserSetMenu = 0U;
    constexpr static std::uint8_t NtUserSetMenuContextHelpId = 0U;
    constexpr static std::uint8_t NtUserSetMenuFlagRtoL = 0U;
    constexpr static std::uint8_t NtUserSetMessageExtraInfo = 0U;
    constexpr static std::uint8_t NtUserSetMirrorRendering = 0U;
    constexpr static std::uint8_t NtUserSetModernAppWindow = 0U;
    constexpr static std::uint8_t NtUserSetMonitorWorkArea = 0U;
    constexpr static std::uint8_t NtUserSetMsgBox = 0U;
    constexpr static std::uint8_t NtUserSetObjectInformation = 0U;
    constexpr static std::uint8_t NtUserSetProcessDefaultLayout = 0U;
    constexpr static std::uint8_t NtUserSetProcessDpiAwarenessContext = 0U;
    constexpr static std::uint8_t NtUserSetProcessInteractionFlags = 0U;
    constexpr static std::uint8_t NtUserSetProcessLaunchForegroundPolicy = 0U;
    constexpr static std::uint8_t NtUserSetProcessMousewheelRoutingMode = 0U;
    constexpr static std::uint8_t NtUserSetProcessRestrictionExemption = 0U;
    constexpr static std::uint8_t NtUserSetProcessUIAccessZorder = 0U;
    constexpr static std::uint8_t NtUserSetProgmanWindow = 0U;
    constexpr static std::uint8_t NtUserSetProp2 = 0U;
    constexpr static std::uint8_t NtUserSetSharedWindowData = 0U;
    constexpr static std::uint8_t NtUserSetShellChangeNotifyHWND = 0U;
    constexpr static std::uint8_t NtUserSetShellSpecialWindow = 0U;
    constexpr static std::uint8_t NtUserSetShellWindowEx = 0U;
    constexpr static std::uint8_t NtUserSetSysColors = 0U;
    constexpr static std::uint8_t NtUserSetSysMenu = 0U;
    constexpr static std::uint8_t NtUserSetSystemContentRects = 0U;
    constexpr static std::uint8_t NtUserSetSystemCursor = 0U;
    constexpr static std::uint8_t NtUserSetSystemTimer = 0U;
    constexpr static std::uint8_t NtUserSetTSFEventState = 0U;
    constexpr static std::uint8_t NtUserSetTargetForResourceBrokering = 0U;
    constexpr static std::uint8_t NtUserSetTaskmanWindow = 0U;
    constexpr static std::uint8_t NtUserSetThreadInputBlocked = 0U;
    constexpr static std::uint8_t NtUserSetThreadLayoutHandles = 0U;
    constexpr static std::uint8_t NtUserSetThreadQueueMergeSetting = 0U;
    constexpr static std::uint8_t NtUserSetUserObjectCapability = 0U;
    constexpr static std::uint8_t NtUserSetVisible = 0U;
    constexpr static std::uint8_t NtUserSetWaitForQueueAttach = 0U;
    constexpr static std::uint8_t NtUserSetWatermarkStrings = 0U;
    constexpr static std::uint8_t NtUserSetWindowBand = 0U;
    constexpr static std::uint8_t NtUserSetWindowCompositionAttribute = 0U;
    constexpr static std::uint8_t NtUserSetWindowCompositionTransition = 3U;
    constexpr static std::uint8_t NtUserSetWindowContextHelpId = 0U;
    constexpr static std::uint8_t NtUserSetWindowDisplayAffinity = 0U;
    constexpr static std::uint8_t NtUserSetWindowFeedbackSetting = 1U;
    constexpr static std::uint8_t NtUserSetWindowMessageCapability = 0U;
    constexpr static std::uint8_t NtUserSetWindowRgnEx = 0U;
    constexpr static std::uint8_t NtUserSetWindowShowState = 0U;
    constexpr static std::uint8_t NtUserSetWindowState = 0U;
    constexpr static std::uint8_t NtUserSetWindowStationUser = 0U;
    constexpr static std::uint8_t NtUserShellForegroundBoostProcess = 0U;
    constexpr static std::uint8_t NtUserShellHandwritingDelegateInput = 0U;
    constexpr static std::uint8_t NtUserShellHandwritingHandleDelegatedInput = 0U;
    constexpr static std::uint8_t NtUserShellHandwritingUndelegateInput = 0U;
    constexpr static std::uint8_t NtUserShellMigrateWindow = 0U;
    constexpr static std::uint8_t NtUserShellRegisterHotKey = 1U;
    constexpr static std::uint8_t NtUserShellSetWindowPos = 2U;
    constexpr static std::uint8_t NtUserShowCursor = 0U;
    constexpr static std::uint8_t NtUserShowOwnedPopups = 0U;
    constexpr static std::uint8_t NtUserShowStartGlass = 0U;
    constexpr static std::uint8_t NtUserShowSystemCursor = 0U;
    constexpr static std::uint8_t NtUserShutdownBlockReasonCreate = 0U;
    constexpr static std::uint8_t NtUserShutdownBlockReasonQuery = 0U;
    constexpr static std::uint8_t NtUserShutdownReasonDestroy = 0U;
    constexpr static std::uint8_t NtUserSignalRedirectionStartComplete = 0U;
    constexpr static std::uint8_t NtUserSlicerControl = 0U;
    constexpr static std::uint8_t NtUserSoundSentry = 0U;
    constexpr static std::uint8_t NtUserStopAndEndInertia = 0U;
    constexpr static std::uint8_t NtUserSuppressWindowDisplayChange = 0U;
    constexpr static std::uint8_t NtUserSwapMouseButton = 0U;
    constexpr static std::uint8_t NtUserSwitchDesktop = 0U;
    constexpr static std::uint8_t NtUserSwitchToThisWindow = 0U;
    constexpr static std::uint8_t NtUserSystemParametersInfoForDpi = 1U;
    constexpr static std::uint8_t NtUserTestForInteractiveUser = 0U;
    constexpr static std::uint8_t NtUserThreadMessageQueueAttached = 0U;
    constexpr static std::uint8_t NtUserTraceLoggingSendMixedModeTelemetry = 0U;
    constexpr static std::uint8_t NtUserTrackPopupMenuEx = 2U;
    constexpr static std::uint8_t NtUserTransformPoint = 0U;
    constexpr static std::uint8_t NtUserTransformRect = 0U;
    constexpr static std::uint8_t NtUserUndelegateInput = 0U;
    constexpr static std::uint8_t NtUserUnhookWindowsHook = 0U;
    constexpr static std::uint8_t NtUserUnloadKeyboardLayout = 0U;
    constexpr static std::uint8_t NtUserUnlockWindowStation = 0U;
    constexpr static std::uint8_t NtUserUnregisterHotKey = 0U;
    constexpr static std::uint8_t NtUserUnregisterSessionPort = 0U;
    constexpr static std::uint8_t NtUserUnregisterUserApiHook = 0U;
    constexpr static std::uint8_t NtUserUpdateClientRect = 0U;
    constexpr static std::uint8_t NtUserUpdateDefaultDesktopThumbnail = 1U;
    constexpr static std::uint8_t NtUserUpdateInputContext = 0U;
    constexpr static std::uint8_t NtUserUpdateInstance = 0U;
    constexpr static std::uint8_t NtUserUpdateLayeredWindow = 6U;
    constexpr static std::uint8_t NtUserUpdatePerUserImmEnabling = 0U;
    constexpr static std::uint8_t NtUserUpdatePerUserSystemParameters = 0U;
    constexpr static std::uint8_t NtUserUpdateWindow = 0U;
    constexpr static std::uint8_t NtUserUpdateWindowInputSinkHints = 0U;
    constexpr static std::uint8_t NtUserUpdateWindowTrackingInfo = 0U;
    constexpr static std::uint8_t NtUserUpdateWindows = 0U;
    constexpr static std::uint8_t NtUserUserHandleGrantAccess = 0U;
    constexpr static std::uint8_t NtUserUserPowerCalloutWorker = 0U;
    constexpr static std::uint8_t NtUserValidateHandleSecure = 0U;
    constexpr static std::uint8_t NtUserValidateRgn = 0U;
    constexpr static std::uint8_t NtUserWaitAvailableMessageEx = 0U;
    constexpr static std::uint8_t NtUserWaitForInputIdle = 0U;
    constexpr static std::uint8_t NtUserWaitForRedirectionStartComplete = 0U;
    constexpr static std::uint8_t NtUserWakeRITForShutdown = 0U;
    constexpr static std::uint8_t NtUserWindowFromDC = 0U;
    constexpr static std::uint8_t NtUserWindowFromPhysicalPoint = 0U;
    constexpr static std::uint8_t NtUserZapActiveAndFocus = 0U;
    constexpr static std::uint8_t NtValidateCompositionSurfaceHandle = 0U;
    constexpr static std::uint8_t NtVisualCaptureBits = 5U;
    constexpr static std::uint8_t NtUserSetClassLongPtr = 0U;
    constexpr static std::uint8_t NtUserSetWindowLongPtr = 0U;
};

/// @brief Complete ordered KiServiceTable reference array (490 NT syscalls, sorted ascending by SSN).
inline constexpr std::array<SyscallReferenceEntry, BuildIdentity::NtSyscallCount> NtSyscalls = {{
    SyscallReferenceEntry{ 0x0000U, 4U, 204U, true, "NtAccessCheck", "ntoskrnl.exe", "NtAccessCheck", 0x42B160U, false, "" },
    SyscallReferenceEntry{ 0x0001U, 0U, 688U, true, "NtWorkerFactoryWorkerReady", "ntoskrnl.exe", "NtWorkerFactoryWorkerReady", 0x466DA0U, false, "" },
    SyscallReferenceEntry{ 0x0002U, 2U, 203U, true, "NtAcceptConnectPort", "ntoskrnl.exe", "NtAcceptConnectPort", 0xA26720U, false, "" },
    SyscallReferenceEntry{ 0x0003U, 0U, 425U, true, "NtMapUserPhysicalPagesScatter", "ntoskrnl.exe", "NtMapUserPhysicalPagesScatter", 0x8149A0U, false, "" },
    SyscallReferenceEntry{ 0x0004U, 0U, 684U, true, "NtWaitForSingleObject", "ntoskrnl.exe", "NtWaitForSingleObject", 0x85CD30U, false, "" },
    SyscallReferenceEntry{ 0x0005U, 0U, 260U, true, "NtCallbackReturn", "ntoskrnl.exe", "NtCallbackReturn", 0x6BCBC0U, false, "" },
    SyscallReferenceEntry{ 0x0006U, 5U, 546U, true, "NtReadFile", "ntoskrnl.exe", "NtReadFile", 0x8E1190U, false, "" },
    SyscallReferenceEntry{ 0x0007U, 6U, 352U, true, "NtDeviceIoControlFile", "ntoskrnl.exe", "NtDeviceIoControlFile", 0x8DCEC0U, false, "" },
    SyscallReferenceEntry{ 0x0008U, 5U, 689U, true, "NtWriteFile", "ntoskrnl.exe", "NtWriteFile", 0x891AD0U, false, "" },
    SyscallReferenceEntry{ 0x0009U, 1U, 561U, true, "NtRemoveIoCompletion", "ntoskrnl.exe", "NtRemoveIoCompletion", 0x85AF10U, false, "" },
    SyscallReferenceEntry{ 0x000AU, 0U, 559U, true, "NtReleaseSemaphore", "ntoskrnl.exe", "NtReleaseSemaphore", 0x9B7F10U, false, "" },
    SyscallReferenceEntry{ 0x000BU, 0U, 569U, true, "NtReplyWaitReceivePort", "ntoskrnl.exe", "NtReplyWaitReceivePort", 0x961C40U, false, "" },
    SyscallReferenceEntry{ 0x000CU, 0U, 568U, true, "NtReplyPort", "ntoskrnl.exe", "NtReplyPort", 0x9621B0U, false, "" },
    SyscallReferenceEntry{ 0x000DU, 0U, 618U, true, "NtSetInformationThread", "ntoskrnl.exe", "NtSetInformationThread", 0x8EC7F0U, false, "" },
    SyscallReferenceEntry{ 0x000EU, 0U, 601U, true, "NtSetEvent", "ntoskrnl.exe", "NtSetEvent", 0x982680U, false, "" },
    SyscallReferenceEntry{ 0x000FU, 0U, 270U, true, "NtClose", "ntoskrnl.exe", "NtClose", 0x85C9D0U, false, "" },
    SyscallReferenceEntry{ 0x0010U, 1U, 517U, true, "NtQueryObject", "ntoskrnl.exe", "NtQueryObject", 0x991CA0U, false, "" },
    SyscallReferenceEntry{ 0x0011U, 1U, 499U, true, "NtQueryInformationFile", "ntoskrnl.exe", "NtQueryInformationFile", 0x8E07B0U, false, "" },
    SyscallReferenceEntry{ 0x0012U, 0U, 443U, true, "NtOpenKey", "ntoskrnl.exe", "NtOpenKey", 0xA35E20U, false, "" },
    SyscallReferenceEntry{ 0x0013U, 2U, 365U, true, "NtEnumerateValueKey", "ntoskrnl.exe", "NtEnumerateValueKey", 0x8E6680U, false, "" },
    SyscallReferenceEntry{ 0x0014U, 0U, 370U, true, "NtFindAtom", "ntoskrnl.exe", "NtFindAtom", 0xAFB4F0U, false, "" },
    SyscallReferenceEntry{ 0x0015U, 0U, 486U, true, "NtQueryDefaultLocale", "ntoskrnl.exe", "NtQueryDefaultLocale", 0x866F40U, false, "" },
    SyscallReferenceEntry{ 0x0016U, 1U, 513U, true, "NtQueryKey", "ntoskrnl.exe", "NtQueryKey", 0x85BB30U, false, "" },
    SyscallReferenceEntry{ 0x0017U, 2U, 536U, true, "NtQueryValueKey", "ntoskrnl.exe", "NtQueryValueKey", 0x8E5530U, false, "" },
    SyscallReferenceEntry{ 0x0018U, 2U, 230U, true, "NtAllocateVirtualMemory", "ntoskrnl.exe", "NtAllocateVirtualMemory", 0x8BC400U, false, "" },
    SyscallReferenceEntry{ 0x0019U, 1U, 502U, true, "NtQueryInformationProcess", "ntoskrnl.exe", "NtQueryInformationProcess", 0x9AF9E0U, false, "" },
    SyscallReferenceEntry{ 0x001AU, 1U, 683U, true, "NtWaitForMultipleObjects32", "ntoskrnl.exe", "NtWaitForMultipleObjects32", 0x9B75E0U, false, "" },
    SyscallReferenceEntry{ 0x001BU, 5U, 690U, true, "NtWriteFileGather", "ntoskrnl.exe", "NtWriteFileGather", 0xAC1EB0U, false, "" },
    SyscallReferenceEntry{ 0x001CU, 0U, 615U, true, "NtSetInformationProcess", "ntoskrnl.exe", "NtSetInformationProcess", 0xAE8410U, false, "" },
    SyscallReferenceEntry{ 0x001DU, 3U, 303U, true, "NtCreateKey", "ntoskrnl.exe", "NtCreateKey", 0xA72F00U, false, "" },
    SyscallReferenceEntry{ 0x001EU, 0U, 380U, true, "NtFreeVirtualMemory", "ntoskrnl.exe", "NtFreeVirtualMemory", 0x8B9980U, false, "" },
    SyscallReferenceEntry{ 0x001FU, 0U, 398U, true, "NtImpersonateClientOfPort", "ntoskrnl.exe", "NtImpersonateClientOfPort", 0x997E90U, false, "" },
    SyscallReferenceEntry{ 0x0020U, 0U, 558U, true, "NtReleaseMutant", "ntoskrnl.exe", "NtReleaseMutant", 0x85E5B0U, false, "" },
    SyscallReferenceEntry{ 0x0021U, 1U, 505U, true, "NtQueryInformationToken", "ntoskrnl.exe", "NtQueryInformationToken", 0xAF0050U, false, "" },
    SyscallReferenceEntry{ 0x0022U, 0U, 573U, true, "NtRequestWaitReplyPort", "ntoskrnl.exe", "NtRequestWaitReplyPort", 0xA202A0U, false, "" },
    SyscallReferenceEntry{ 0x0023U, 2U, 537U, true, "NtQueryVirtualMemory", "ntoskrnl.exe", "NtQueryVirtualMemory", 0x9C6D70U, false, "" },
    SyscallReferenceEntry{ 0x0024U, 0U, 462U, true, "NtOpenThreadToken", "ntoskrnl.exe", "NtOpenThreadToken", 0x8E93F0U, false, "" },
    SyscallReferenceEntry{ 0x0025U, 1U, 504U, true, "NtQueryInformationThread", "ntoskrnl.exe", "NtQueryInformationThread", 0xAE6800U, false, "" },
    SyscallReferenceEntry{ 0x0026U, 0U, 452U, true, "NtOpenProcess", "ntoskrnl.exe", "NtOpenProcess", 0x9EE860U, false, "" },
    SyscallReferenceEntry{ 0x0027U, 1U, 610U, true, "NtSetInformationFile", "ntoskrnl.exe", "NtSetInformationFile", 0x404600U, false, "" },
    SyscallReferenceEntry{ 0x0028U, 6U, 426U, true, "NtMapViewOfSection", "ntoskrnl.exe", "NtMapViewOfSection", 0x85F430U, false, "" },
    SyscallReferenceEntry{ 0x0029U, 7U, 205U, true, "NtAccessCheckAndAuditAlarm", "ntoskrnl.exe", "NtAccessCheckAndAuditAlarm", 0xA03250U, false, "" },
    SyscallReferenceEntry{ 0x002AU, 0U, 674U, true, "NtUnmapViewOfSection", "ntoskrnl.exe", "NtUnmapViewOfSection", 0x9B51F0U, false, "" },
    SyscallReferenceEntry{ 0x002BU, 1U, 570U, true, "NtReplyWaitReceivePortEx", "ntoskrnl.exe", "NtReplyWaitReceivePortEx", 0x961C60U, false, "" },
    SyscallReferenceEntry{ 0x002CU, 0U, 659U, true, "NtTerminateProcess", "ntoskrnl.exe", "NtTerminateProcess", 0xAEF430U, false, "" },
    SyscallReferenceEntry{ 0x002DU, 0U, 602U, true, "NtSetEventBoostPriority", "ntoskrnl.exe", "NtSetEventBoostPriority", 0xAAD9B0U, false, "" },
    SyscallReferenceEntry{ 0x002EU, 5U, 547U, true, "NtReadFileScatter", "ntoskrnl.exe", "NtReadFileScatter", 0xAD9610U, false, "" },
    SyscallReferenceEntry{ 0x002FU, 1U, 463U, true, "NtOpenThreadTokenEx", "ntoskrnl.exe", "NtOpenThreadTokenEx", 0x8E9410U, false, "" },
    SyscallReferenceEntry{ 0x0030U, 0U, 454U, true, "NtOpenProcessTokenEx", "ntoskrnl.exe", "NtOpenProcessTokenEx", 0x9D5910U, false, "" },
    SyscallReferenceEntry{ 0x0031U, 0U, 520U, true, "NtQueryPerformanceCounter", "ntoskrnl.exe", "NtQueryPerformanceCounter", 0x9EA400U, false, "" },
    SyscallReferenceEntry{ 0x0032U, 2U, 362U, true, "NtEnumerateKey", "ntoskrnl.exe", "NtEnumerateKey", 0x8E4AA0U, false, "" },
    SyscallReferenceEntry{ 0x0033U, 2U, 440U, true, "NtOpenFile", "ntoskrnl.exe", "NtOpenFile", 0x8DEBC0U, false, "" },
    SyscallReferenceEntry{ 0x0034U, 0U, 341U, true, "NtDelayExecution", "ntoskrnl.exe", "NtDelayExecution", 0x886DC0U, false, "" },
    SyscallReferenceEntry{ 0x0035U, 7U, 488U, true, "NtQueryDirectoryFile", "ntoskrnl.exe", "NtQueryDirectoryFile", 0x8910C0U, false, "" },
    SyscallReferenceEntry{ 0x0036U, 0U, 531U, true, "NtQuerySystemInformation", "ntoskrnl.exe", "NtQuerySystemInformation", 0xA47190U, false, "" },
    SyscallReferenceEntry{ 0x0037U, 0U, 457U, true, "NtOpenSection", "ntoskrnl.exe", "NtOpenSection", 0x9EE640U, false, "" },
    SyscallReferenceEntry{ 0x0038U, 1U, 534U, true, "NtQueryTimer", "ntoskrnl.exe", "NtQueryTimer", 0xA503D0U, false, "" },
    SyscallReferenceEntry{ 0x0039U, 6U, 383U, true, "NtFsControlFile", "ntoskrnl.exe", "NtFsControlFile", 0x8DCE50U, false, "" },
    SyscallReferenceEntry{ 0x003AU, 1U, 692U, true, "NtWriteVirtualMemory", "ntoskrnl.exe", "NtWriteVirtualMemory", 0x9B5C90U, false, "" },
    SyscallReferenceEntry{ 0x003BU, 0U, 271U, true, "NtCloseObjectAuditAlarm", "ntoskrnl.exe", "NtCloseObjectAuditAlarm", 0xA0EB00U, false, "" },
    SyscallReferenceEntry{ 0x003CU, 3U, 357U, true, "NtDuplicateObject", "ntoskrnl.exe", "NtDuplicateObject", 0x9CA2D0U, false, "" },
    SyscallReferenceEntry{ 0x003DU, 0U, 481U, true, "NtQueryAttributesFile", "ntoskrnl.exe", "NtQueryAttributesFile", 0x8795E0U, false, "" },
    SyscallReferenceEntry{ 0x003EU, 0U, 269U, true, "NtClearEvent", "ntoskrnl.exe", "NtClearEvent", 0x85E9E0U, false, "" },
    SyscallReferenceEntry{ 0x003FU, 1U, 550U, true, "NtReadVirtualMemory", "ntoskrnl.exe", "NtReadVirtualMemory", 0x9B5CC0U, false, "" },
    SyscallReferenceEntry{ 0x0040U, 0U, 438U, true, "NtOpenEvent", "ntoskrnl.exe", "NtOpenEvent", 0x9EE520U, false, "" },
    SyscallReferenceEntry{ 0x0041U, 2U, 218U, true, "NtAdjustPrivilegesToken", "ntoskrnl.exe", "NtAdjustPrivilegesToken", 0x901410U, false, "" },
    SyscallReferenceEntry{ 0x0042U, 2U, 358U, true, "NtDuplicateToken", "ntoskrnl.exe", "NtDuplicateToken", 0x8E8F30U, false, "" },
    SyscallReferenceEntry{ 0x0043U, 0U, 283U, true, "NtContinue", "ntoskrnl.exe", "NtContinue", 0x6BB550U, false, "" },
    SyscallReferenceEntry{ 0x0044U, 0U, 487U, true, "NtQueryDefaultUILanguage", "ntoskrnl.exe", "NtQueryDefaultUILanguage", 0xA6BF30U, false, "" },
    SyscallReferenceEntry{ 0x0045U, 1U, 541U, true, "NtQueueApcThread", "ntoskrnl.exe", "NtQueueApcThread", 0x9ED080U, false, "" },
    SyscallReferenceEntry{ 0x0046U, 0U, 693U, true, "NtYieldExecution", "ntoskrnl.exe", "NtYieldExecution", 0x3469B0U, false, "" },
    SyscallReferenceEntry{ 0x0047U, 0U, 213U, true, "NtAddAtom", "ntoskrnl.exe", "NtAddAtom", 0x7DA170U, false, "" },
    SyscallReferenceEntry{ 0x0048U, 1U, 295U, true, "NtCreateEvent", "ntoskrnl.exe", "NtCreateEvent", 0x881300U, false, "" },
    SyscallReferenceEntry{ 0x0049U, 1U, 538U, true, "NtQueryVolumeInformationFile", "ntoskrnl.exe", "NtQueryVolumeInformationFile", 0x8DFBD0U, false, "" },
    SyscallReferenceEntry{ 0x004AU, 3U, 321U, true, "NtCreateSection", "ntoskrnl.exe", "NtCreateSection", 0x8DDE20U, false, "" },
    SyscallReferenceEntry{ 0x004BU, 0U, 371U, true, "NtFlushBuffersFile", "ntoskrnl.exe", "NtFlushBuffersFile", 0x9FBA60U, false, "" },
    SyscallReferenceEntry{ 0x004CU, 0U, 255U, true, "NtApphelpCacheControl", "ntoskrnl.exe", "NtApphelpCacheControl", 0x99CBD0U, false, "" },
    SyscallReferenceEntry{ 0x004DU, 5U, 315U, true, "NtCreateProcessEx", "ntoskrnl.exe", "NtCreateProcessEx", 0x788BA0U, false, "" },
    SyscallReferenceEntry{ 0x004EU, 4U, 325U, true, "NtCreateThread", "ntoskrnl.exe", "NtCreateThread", 0x788C40U, false, "" },
    SyscallReferenceEntry{ 0x004FU, 0U, 404U, true, "NtIsProcessInJob", "ntoskrnl.exe", "NtIsProcessInJob", 0xA12FB0U, false, "" },
    SyscallReferenceEntry{ 0x0050U, 1U, 478U, true, "NtProtectVirtualMemory", "ntoskrnl.exe", "NtProtectVirtualMemory", 0x8BA810U, false, "" },
    SyscallReferenceEntry{ 0x0051U, 1U, 523U, true, "NtQuerySection", "ntoskrnl.exe", "NtQuerySection", 0x943F30U, false, "" },
    SyscallReferenceEntry{ 0x0052U, 0U, 578U, true, "NtResumeThread", "ntoskrnl.exe", "NtResumeThread", 0xA09DC0U, false, "" },
    SyscallReferenceEntry{ 0x0053U, 0U, 660U, true, "NtTerminateThread", "ntoskrnl.exe", "NtTerminateThread", 0x9CF890U, false, "" },
    SyscallReferenceEntry{ 0x0054U, 2U, 549U, true, "NtReadRequestData", "ntoskrnl.exe", "NtReadRequestData", 0x7531B0U, true, "NtWriteRequestData" },
    SyscallReferenceEntry{ 0x0055U, 7U, 297U, true, "NtCreateFile", "ntoskrnl.exe", "NtCreateFile", 0x8DEC30U, false, "" },
    SyscallReferenceEntry{ 0x0056U, 1U, 493U, true, "NtQueryEvent", "ntoskrnl.exe", "NtQueryEvent", 0x902A30U, false, "" },
    SyscallReferenceEntry{ 0x0057U, 2U, 691U, true, "NtWriteRequestData", "ntoskrnl.exe", "NtWriteRequestData", 0x7531B0U, false, "" },
    SyscallReferenceEntry{ 0x0058U, 0U, 436U, true, "NtOpenDirectoryObject", "ntoskrnl.exe", "NtOpenDirectoryObject", 0x9E8EE0U, false, "" },
    SyscallReferenceEntry{ 0x0059U, 12U, 207U, true, "NtAccessCheckByTypeAndAuditAlarm", "ntoskrnl.exe", "NtAccessCheckByTypeAndAuditAlarm", 0xA031A0U, false, "" },
    SyscallReferenceEntry{ 0x005AU, 0U, 533U, false, "NtQuerySystemTime", "ntoskrnl.exe", "NtQuerySystemTime", 0x7CF240U, false, "" },
    SyscallReferenceEntry{ 0x005BU, 1U, 682U, true, "NtWaitForMultipleObjects", "ntoskrnl.exe", "NtWaitForMultipleObjects", 0x85E450U, false, "" },
    SyscallReferenceEntry{ 0x005CU, 0U, 614U, true, "NtSetInformationObject", "ntoskrnl.exe", "NtSetInformationObject", 0x9F0080U, false, "" },
    SyscallReferenceEntry{ 0x005DU, 0U, 261U, true, "NtCancelIoFile", "ntoskrnl.exe", "NtCancelIoFile", 0x9DCE60U, false, "" },
    SyscallReferenceEntry{ 0x005EU, 0U, 665U, true, "NtTraceEvent", "ntoskrnl.exe", "NtTraceEvent", 0x3BC580U, false, "" },
    SyscallReferenceEntry{ 0x005FU, 1U, 468U, true, "NtPowerInformation", "ntoskrnl.exe", "NtPowerInformation", 0x99F940U, false, "" },
    SyscallReferenceEntry{ 0x0060U, 2U, 643U, true, "NtSetValueKey", "ntoskrnl.exe", "NtSetValueKey", 0x89F6B0U, false, "" },
    SyscallReferenceEntry{ 0x0061U, 0U, 264U, true, "NtCancelTimer", "ntoskrnl.exe", "NtCancelTimer", 0x425360U, false, "" },
    SyscallReferenceEntry{ 0x0062U, 3U, 638U, true, "NtSetTimer", "ntoskrnl.exe", "NtSetTimer", 0x35B420U, false, "" },
    SyscallReferenceEntry{ 0x0063U, 7U, 206U, true, "NtAccessCheckByType", "ntoskrnl.exe", "NtAccessCheckByType", 0x42B0F0U, false, "" },
    SyscallReferenceEntry{ 0x0064U, 7U, 208U, true, "NtAccessCheckByTypeResultList", "ntoskrnl.exe", "NtAccessCheckByTypeResultList", 0x60D5A0U, false, "" },
    SyscallReferenceEntry{ 0x0065U, 12U, 209U, true, "NtAccessCheckByTypeResultListAndAuditAlarm", "ntoskrnl.exe", "NtAccessCheckByTypeResultListAndAuditAlarm", 0x7A8530U, false, "" },
    SyscallReferenceEntry{ 0x0066U, 13U, 210U, true, "NtAccessCheckByTypeResultListAndAuditAlarmByHandle", "ntoskrnl.exe", "NtAccessCheckByTypeResultListAndAuditAlarmByHandle", 0x7A85E0U, false, "" },
    SyscallReferenceEntry{ 0x0067U, 0U, 211U, true, "NtAcquireCrossVmMutant", "ntoskrnl.exe", "NtAcquireCrossVmMutant", 0x7DDB40U, false, "" },
    SyscallReferenceEntry{ 0x0068U, 0U, 212U, true, "NtAcquireProcessActivityReference", "ntoskrnl.exe", "NtAcquireProcessActivityReference", 0xA8AF90U, false, "" },
    SyscallReferenceEntry{ 0x0069U, 0U, 214U, true, "NtAddAtomEx", "ntoskrnl.exe", "NtAddAtomEx", 0xAFB2B0U, false, "" },
    SyscallReferenceEntry{ 0x006AU, 0U, 215U, true, "NtAddBootEntry", "ntoskrnl.exe", "NtAddBootEntry", 0x7D60D0U, false, "" },
    SyscallReferenceEntry{ 0x006BU, 0U, 216U, true, "NtAddDriverEntry", "ntoskrnl.exe", "NtAddDriverEntry", 0x7D6100U, false, "" },
    SyscallReferenceEntry{ 0x006CU, 2U, 217U, true, "NtAdjustGroupsToken", "ntoskrnl.exe", "NtAdjustGroupsToken", 0x9BE150U, false, "" },
    SyscallReferenceEntry{ 0x006DU, 12U, 219U, true, "NtAdjustTokenClaimsAndDeviceGroups", "ntoskrnl.exe", "NtAdjustTokenClaimsAndDeviceGroups", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x006EU, 0U, 220U, true, "NtAlertMultipleThreadByThreadId", "ntoskrnl.exe", "NtAlertMultipleThreadByThreadId", 0x791910U, false, "" },
    SyscallReferenceEntry{ 0x006FU, 0U, 221U, true, "NtAlertResumeThread", "ntoskrnl.exe", "NtAlertResumeThread", 0x78FB50U, false, "" },
    SyscallReferenceEntry{ 0x0070U, 0U, 222U, true, "NtAlertThread", "ntoskrnl.exe", "NtAlertThread", 0xA87310U, false, "" },
    SyscallReferenceEntry{ 0x0071U, 0U, 223U, true, "NtAlertThreadByThreadId", "ntoskrnl.exe", "NtAlertThreadByThreadId", 0x9AB8F0U, false, "" },
    SyscallReferenceEntry{ 0x0072U, 0U, 224U, true, "NtAlertThreadByThreadIdEx", "ntoskrnl.exe", "NtAlertThreadByThreadIdEx", 0x9AB910U, false, "" },
    SyscallReferenceEntry{ 0x0073U, 0U, 225U, true, "NtAllocateLocallyUniqueId", "ntoskrnl.exe", "NtAllocateLocallyUniqueId", 0x9F9E30U, false, "" },
    SyscallReferenceEntry{ 0x0074U, 0U, 226U, true, "NtAllocateReserveObject", "ntoskrnl.exe", "NtAllocateReserveObject", 0xA5C310U, false, "" },
    SyscallReferenceEntry{ 0x0075U, 0U, 227U, true, "NtAllocateUserPhysicalPages", "ntoskrnl.exe", "NtAllocateUserPhysicalPages", 0x814140U, false, "" },
    SyscallReferenceEntry{ 0x0076U, 1U, 228U, true, "NtAllocateUserPhysicalPagesEx", "ntoskrnl.exe", "NtAllocateUserPhysicalPagesEx", 0x814160U, false, "" },
    SyscallReferenceEntry{ 0x0077U, 0U, 229U, true, "NtAllocateUuids", "ntoskrnl.exe", "NtAllocateUuids", 0xAA0270U, false, "" },
    SyscallReferenceEntry{ 0x0078U, 3U, 231U, true, "NtAllocateVirtualMemoryEx", "ntoskrnl.exe", "NtAllocateVirtualMemoryEx", 0x8625D0U, false, "" },
    SyscallReferenceEntry{ 0x0079U, 5U, 232U, true, "NtAlpcAcceptConnectPort", "ntoskrnl.exe", "NtAlpcAcceptConnectPort", 0xA267A0U, false, "" },
    SyscallReferenceEntry{ 0x007AU, 0U, 233U, true, "NtAlpcCancelMessage", "ntoskrnl.exe", "NtAlpcCancelMessage", 0x9EDC50U, false, "" },
    SyscallReferenceEntry{ 0x007BU, 7U, 234U, true, "NtAlpcConnectPort", "ntoskrnl.exe", "NtAlpcConnectPort", 0x936370U, false, "" },
    SyscallReferenceEntry{ 0x007CU, 7U, 235U, true, "NtAlpcConnectPortEx", "ntoskrnl.exe", "NtAlpcConnectPortEx", 0x9354E0U, false, "" },
    SyscallReferenceEntry{ 0x007DU, 0U, 236U, true, "NtAlpcCreatePort", "ntoskrnl.exe", "NtAlpcCreatePort", 0x9D7630U, false, "" },
    SyscallReferenceEntry{ 0x007EU, 2U, 237U, true, "NtAlpcCreatePortSection", "ntoskrnl.exe", "NtAlpcCreatePortSection", 0x944400U, false, "" },
    SyscallReferenceEntry{ 0x007FU, 0U, 238U, true, "NtAlpcCreateResourceReserve", "ntoskrnl.exe", "NtAlpcCreateResourceReserve", 0x9EF780U, false, "" },
    SyscallReferenceEntry{ 0x0080U, 0U, 239U, true, "NtAlpcCreateSectionView", "ntoskrnl.exe", "NtAlpcCreateSectionView", 0x88C860U, false, "" },
    SyscallReferenceEntry{ 0x0081U, 0U, 240U, true, "NtAlpcCreateSecurityContext", "ntoskrnl.exe", "NtAlpcCreateSecurityContext", 0x88B8B0U, false, "" },
    SyscallReferenceEntry{ 0x0082U, 0U, 241U, true, "NtAlpcDeletePortSection", "ntoskrnl.exe", "NtAlpcDeletePortSection", 0x88CC30U, false, "" },
    SyscallReferenceEntry{ 0x0083U, 0U, 242U, true, "NtAlpcDeleteResourceReserve", "ntoskrnl.exe", "NtAlpcDeleteResourceReserve", 0x88C760U, false, "" },
    SyscallReferenceEntry{ 0x0084U, 0U, 243U, true, "NtAlpcDeleteSectionView", "ntoskrnl.exe", "NtAlpcDeleteSectionView", 0xA20000U, false, "" },
    SyscallReferenceEntry{ 0x0085U, 0U, 244U, true, "NtAlpcDeleteSecurityContext", "ntoskrnl.exe", "NtAlpcDeleteSecurityContext", 0x88B630U, false, "" },
    SyscallReferenceEntry{ 0x0086U, 0U, 245U, true, "NtAlpcDisconnectPort", "ntoskrnl.exe", "NtAlpcDisconnectPort", 0xA02360U, false, "" },
    SyscallReferenceEntry{ 0x0087U, 0U, 246U, true, "NtAlpcImpersonateClientContainerOfPort", "ntoskrnl.exe", "NtAlpcImpersonateClientContainerOfPort", 0x7533E0U, false, "" },
    SyscallReferenceEntry{ 0x0088U, 0U, 247U, true, "NtAlpcImpersonateClientOfPort", "ntoskrnl.exe", "NtAlpcImpersonateClientOfPort", 0x997EC0U, false, "" },
    SyscallReferenceEntry{ 0x0089U, 2U, 248U, true, "NtAlpcOpenSenderProcess", "ntoskrnl.exe", "NtAlpcOpenSenderProcess", 0x9DF5B0U, false, "" },
    SyscallReferenceEntry{ 0x008AU, 2U, 249U, true, "NtAlpcOpenSenderThread", "ntoskrnl.exe", "NtAlpcOpenSenderThread", 0x9B8D50U, false, "" },
    SyscallReferenceEntry{ 0x008BU, 1U, 250U, true, "NtAlpcQueryInformation", "ntoskrnl.exe", "NtAlpcQueryInformation", 0x901CE0U, false, "" },
    SyscallReferenceEntry{ 0x008CU, 2U, 251U, true, "NtAlpcQueryInformationMessage", "ntoskrnl.exe", "NtAlpcQueryInformationMessage", 0x88CD90U, false, "" },
    SyscallReferenceEntry{ 0x008DU, 0U, 252U, true, "NtAlpcRevokeSecurityContext", "ntoskrnl.exe", "NtAlpcRevokeSecurityContext", 0x753630U, false, "" },
    SyscallReferenceEntry{ 0x008EU, 4U, 253U, true, "NtAlpcSendWaitReceivePort", "ntoskrnl.exe", "NtAlpcSendWaitReceivePort", 0x982380U, false, "" },
    SyscallReferenceEntry{ 0x008FU, 0U, 254U, true, "NtAlpcSetInformation", "ntoskrnl.exe", "NtAlpcSetInformation", 0xA27BE0U, false, "" },
    SyscallReferenceEntry{ 0x0090U, 0U, 256U, true, "NtAreMappedFilesTheSame", "ntoskrnl.exe", "NtAreMappedFilesTheSame", 0xA4CFA0U, false, "" },
    SyscallReferenceEntry{ 0x0091U, 0U, 257U, true, "NtAssignProcessToJobObject", "ntoskrnl.exe", "NtAssignProcessToJobObject", 0xA12630U, false, "" },
    SyscallReferenceEntry{ 0x0092U, 4U, 258U, true, "NtAssociateWaitCompletionPacket", "ntoskrnl.exe", "NtAssociateWaitCompletionPacket", 0x201D70U, false, "" },
    SyscallReferenceEntry{ 0x0093U, 0U, 259U, true, "NtCallEnclave", "ntoskrnl.exe", "NtCallEnclave", 0x6C5130U, false, "" },
    SyscallReferenceEntry{ 0x0094U, 0U, 262U, true, "NtCancelIoFileEx", "ntoskrnl.exe", "NtCancelIoFileEx", 0xA336D0U, false, "" },
    SyscallReferenceEntry{ 0x0095U, 0U, 263U, true, "NtCancelSynchronousIoFile", "ntoskrnl.exe", "NtCancelSynchronousIoFile", 0xAB28B0U, false, "" },
    SyscallReferenceEntry{ 0x0096U, 0U, 265U, true, "NtCancelTimer2", "ntoskrnl.exe", "NtCancelTimer2", 0x35AEC0U, false, "" },
    SyscallReferenceEntry{ 0x0097U, 0U, 266U, true, "NtCancelWaitCompletionPacket", "ntoskrnl.exe", "NtCancelWaitCompletionPacket", 0x200740U, false, "" },
    SyscallReferenceEntry{ 0x0098U, 2U, 267U, true, "NtChangeProcessState", "ntoskrnl.exe", "NtChangeProcessState", 0x78ADE0U, false, "" },
    SyscallReferenceEntry{ 0x0099U, 2U, 268U, true, "NtChangeThreadState", "ntoskrnl.exe", "NtChangeThreadState", 0xAED2B0U, false, "" },
    SyscallReferenceEntry{ 0x009AU, 0U, 272U, true, "NtCommitComplete", "ntoskrnl.exe", "NtCommitComplete", 0x4F9FD0U, false, "" },
    SyscallReferenceEntry{ 0x009BU, 0U, 273U, true, "NtCommitEnlistment", "ntoskrnl.exe", "NtCommitEnlistment", 0x4F9FF0U, false, "" },
    SyscallReferenceEntry{ 0x009CU, 0U, 274U, true, "NtCommitRegistryTransaction", "ntoskrnl.exe", "NtCommitRegistryTransaction", 0x9FFB70U, false, "" },
    SyscallReferenceEntry{ 0x009DU, 0U, 275U, true, "NtCommitTransaction", "ntoskrnl.exe", "NtCommitTransaction", 0x4FA010U, false, "" },
    SyscallReferenceEntry{ 0x009EU, 0U, 276U, true, "NtCompactKeys", "ntoskrnl.exe", "NtCompactKeys", 0x7E85F0U, false, "" },
    SyscallReferenceEntry{ 0x009FU, 0U, 277U, true, "NtCompareObjects", "ntoskrnl.exe", "NtCompareObjects", 0xA2B160U, false, "" },
    SyscallReferenceEntry{ 0x00A0U, 0U, 278U, true, "NtCompareSigningLevels", "ntoskrnl.exe", "NtCompareSigningLevels", 0xA33890U, false, "" },
    SyscallReferenceEntry{ 0x00A1U, 0U, 279U, true, "NtCompareTokens", "ntoskrnl.exe", "NtCompareTokens", 0x910E80U, false, "" },
    SyscallReferenceEntry{ 0x00A2U, 0U, 280U, true, "NtCompleteConnectPort", "ntoskrnl.exe", "NtCompleteConnectPort", 0xA92890U, true, "xHalGetInterruptTranslator" },
    SyscallReferenceEntry{ 0x00A3U, 0U, 281U, true, "NtCompressKey", "ntoskrnl.exe", "NtCompressKey", 0x7E8890U, false, "" },
    SyscallReferenceEntry{ 0x00A4U, 4U, 282U, true, "NtConnectPort", "ntoskrnl.exe", "NtConnectPort", 0x934480U, false, "" },
    SyscallReferenceEntry{ 0x00A5U, 0U, 284U, true, "NtContinueEx", "ntoskrnl.exe", "NtContinueEx", 0x6BB560U, false, "" },
    SyscallReferenceEntry{ 0x00A6U, 0U, 285U, true, "NtConvertBetweenAuxiliaryCounterAndPerformanceCounter", "ntoskrnl.exe", "NtConvertBetweenAuxiliaryCounterAndPerformanceCounter", 0xAA26E0U, false, "" },
    SyscallReferenceEntry{ 0x00A7U, 6U, 286U, true, "NtCopyFileChunk", "ntoskrnl.exe", "NtCopyFileChunk", 0xAA9280U, false, "" },
    SyscallReferenceEntry{ 0x00A8U, 1U, 287U, true, "NtCreateCpuPartition", "ntoskrnl.exe", "NtCreateCpuPartition", 0x78B020U, false, "" },
    SyscallReferenceEntry{ 0x00A9U, 2U, 288U, true, "NtCreateCrossVmEvent", "ntoskrnl.exe", "NtCreateCrossVmEvent", 0x7D3C40U, false, "" },
    SyscallReferenceEntry{ 0x00AAU, 2U, 289U, true, "NtCreateCrossVmMutant", "ntoskrnl.exe", "NtCreateCrossVmMutant", 0x7DDC60U, false, "" },
    SyscallReferenceEntry{ 0x00ABU, 0U, 290U, true, "NtCreateDebugObject", "ntoskrnl.exe", "NtCreateDebugObject", 0xABFF30U, false, "" },
    SyscallReferenceEntry{ 0x00ACU, 0U, 291U, true, "NtCreateDirectoryObject", "ntoskrnl.exe", "NtCreateDirectoryObject", 0xA44270U, false, "" },
    SyscallReferenceEntry{ 0x00ADU, 1U, 292U, true, "NtCreateDirectoryObjectEx", "ntoskrnl.exe", "NtCreateDirectoryObjectEx", 0xA44290U, false, "" },
    SyscallReferenceEntry{ 0x00AEU, 5U, 293U, true, "NtCreateEnclave", "ntoskrnl.exe", "NtCreateEnclave", 0x811F10U, false, "" },
    SyscallReferenceEntry{ 0x00AFU, 4U, 294U, true, "NtCreateEnlistment", "ntoskrnl.exe", "NtCreateEnlistment", 0x4FA030U, false, "" },
    SyscallReferenceEntry{ 0x00B0U, 0U, 296U, true, "NtCreateEventPair", "ntoskrnl.exe", "NtCreateEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x00B1U, 0U, 298U, true, "NtCreateIRTimer", "ntoskrnl.exe", "NtCreateIRTimer", 0x7D3C10U, false, "" },
    SyscallReferenceEntry{ 0x00B2U, 0U, 299U, true, "NtCreateIoCompletion", "ntoskrnl.exe", "NtCreateIoCompletion", 0xA1EC80U, false, "" },
    SyscallReferenceEntry{ 0x00B3U, 1U, 300U, true, "NtCreateIoRing", "ntoskrnl.exe", "NtCreateIoRing", 0x727490U, false, "" },
    SyscallReferenceEntry{ 0x00B4U, 0U, 301U, true, "NtCreateJobObject", "ntoskrnl.exe", "NtCreateJobObject", 0x97BAF0U, false, "" },
    SyscallReferenceEntry{ 0x00B5U, 0U, 302U, true, "NtCreateJobSet", "ntoskrnl.exe", "NtCreateJobSet", 0xA7E560U, true, "xHalAllocatePmcCounterSet" },
    SyscallReferenceEntry{ 0x00B6U, 4U, 304U, true, "NtCreateKeyTransacted", "ntoskrnl.exe", "NtCreateKeyTransacted", 0xAAD320U, false, "" },
    SyscallReferenceEntry{ 0x00B7U, 0U, 305U, true, "NtCreateKeyedEvent", "ntoskrnl.exe", "NtCreateKeyedEvent", 0x7DD990U, false, "" },
    SyscallReferenceEntry{ 0x00B8U, 5U, 306U, true, "NtCreateLowBoxToken", "ntoskrnl.exe", "NtCreateLowBoxToken", 0xAB60C0U, false, "" },
    SyscallReferenceEntry{ 0x00B9U, 4U, 307U, true, "NtCreateMailslotFile", "ntoskrnl.exe", "NtCreateMailslotFile", 0xA8F700U, false, "" },
    SyscallReferenceEntry{ 0x00BAU, 0U, 308U, true, "NtCreateMutant", "ntoskrnl.exe", "NtCreateMutant", 0x87BBF0U, false, "" },
    SyscallReferenceEntry{ 0x00BBU, 10U, 309U, true, "NtCreateNamedPipeFile", "ntoskrnl.exe", "NtCreateNamedPipeFile", 0xA2E9E0U, false, "" },
    SyscallReferenceEntry{ 0x00BCU, 0U, 310U, true, "NtCreatePagingFile", "ntoskrnl.exe", "NtCreatePagingFile", 0x809A30U, false, "" },
    SyscallReferenceEntry{ 0x00BDU, 0U, 311U, true, "NtCreatePartition", "ntoskrnl.exe", "NtCreatePartition", 0x78FFF0U, false, "" },
    SyscallReferenceEntry{ 0x00BEU, 1U, 312U, true, "NtCreatePort", "ntoskrnl.exe", "NtCreatePort", 0x753000U, false, "" },
    SyscallReferenceEntry{ 0x00BFU, 0U, 313U, true, "NtCreatePrivateNamespace", "ntoskrnl.exe", "NtCreatePrivateNamespace", 0xA676F0U, false, "" },
    SyscallReferenceEntry{ 0x00C0U, 4U, 314U, true, "NtCreateProcess", "ntoskrnl.exe", "NtCreateProcess", 0x788B10U, false, "" },
    SyscallReferenceEntry{ 0x00C1U, 1U, 316U, true, "NtCreateProcessStateChange", "ntoskrnl.exe", "NtCreateProcessStateChange", 0x78B2B0U, false, "" },
    SyscallReferenceEntry{ 0x00C2U, 5U, 317U, true, "NtCreateProfile", "ntoskrnl.exe", "NtCreateProfile", 0x7DCEA0U, false, "" },
    SyscallReferenceEntry{ 0x00C3U, 6U, 318U, true, "NtCreateProfileEx", "ntoskrnl.exe", "NtCreateProfileEx", 0x7DCF80U, false, "" },
    SyscallReferenceEntry{ 0x00C4U, 0U, 319U, true, "NtCreateRegistryTransaction", "ntoskrnl.exe", "NtCreateRegistryTransaction", 0xA4EE10U, false, "" },
    SyscallReferenceEntry{ 0x00C5U, 3U, 320U, true, "NtCreateResourceManager", "ntoskrnl.exe", "NtCreateResourceManager", 0x4FA050U, false, "" },
    SyscallReferenceEntry{ 0x00C6U, 5U, 322U, true, "NtCreateSectionEx", "ntoskrnl.exe", "NtCreateSectionEx", 0x806020U, false, "" },
    SyscallReferenceEntry{ 0x00C7U, 1U, 323U, true, "NtCreateSemaphore", "ntoskrnl.exe", "NtCreateSemaphore", 0x87C310U, false, "" },
    SyscallReferenceEntry{ 0x00C8U, 0U, 324U, true, "NtCreateSymbolicLinkObject", "ntoskrnl.exe", "NtCreateSymbolicLinkObject", 0xA25E10U, false, "" },
    SyscallReferenceEntry{ 0x00C9U, 7U, 326U, true, "NtCreateThreadEx", "ntoskrnl.exe", "NtCreateThreadEx", 0x9E14C0U, false, "" },
    SyscallReferenceEntry{ 0x00CAU, 1U, 327U, true, "NtCreateThreadStateChange", "ntoskrnl.exe", "NtCreateThreadStateChange", 0xA6FB90U, false, "" },
    SyscallReferenceEntry{ 0x00CBU, 0U, 328U, true, "NtCreateTimer", "ntoskrnl.exe", "NtCreateTimer", 0x9ED9A0U, false, "" },
    SyscallReferenceEntry{ 0x00CCU, 1U, 329U, true, "NtCreateTimer2", "ntoskrnl.exe", "NtCreateTimer2", 0xA1DE90U, false, "" },
    SyscallReferenceEntry{ 0x00CDU, 9U, 330U, true, "NtCreateToken", "ntoskrnl.exe", "NtCreateToken", 0x7A8A00U, false, "" },
    SyscallReferenceEntry{ 0x00CEU, 13U, 331U, true, "NtCreateTokenEx", "ntoskrnl.exe", "NtCreateTokenEx", 0x9BEA40U, false, "" },
    SyscallReferenceEntry{ 0x00CFU, 6U, 332U, true, "NtCreateTransaction", "ntoskrnl.exe", "NtCreateTransaction", 0x4FA070U, false, "" },
    SyscallReferenceEntry{ 0x00D0U, 2U, 333U, true, "NtCreateTransactionManager", "ntoskrnl.exe", "NtCreateTransactionManager", 0x4FA090U, false, "" },
    SyscallReferenceEntry{ 0x00D1U, 7U, 334U, true, "NtCreateUserProcess", "ntoskrnl.exe", "NtCreateUserProcess", 0xAED750U, false, "" },
    SyscallReferenceEntry{ 0x00D2U, 0U, 335U, true, "NtCreateWaitCompletionPacket", "ntoskrnl.exe", "NtCreateWaitCompletionPacket", 0x87B8F0U, false, "" },
    SyscallReferenceEntry{ 0x00D3U, 1U, 336U, true, "NtCreateWaitablePort", "ntoskrnl.exe", "NtCreateWaitablePort", 0x753040U, false, "" },
    SyscallReferenceEntry{ 0x00D4U, 3U, 337U, true, "NtCreateWnfStateName", "ntoskrnl.exe", "NtCreateWnfStateName", 0x9958D0U, false, "" },
    SyscallReferenceEntry{ 0x00D5U, 6U, 338U, true, "NtCreateWorkerFactory", "ntoskrnl.exe", "NtCreateWorkerFactory", 0x9ABF20U, false, "" },
    SyscallReferenceEntry{ 0x00D6U, 0U, 339U, true, "NtDebugActiveProcess", "ntoskrnl.exe", "NtDebugActiveProcess", 0x9D9DF0U, false, "" },
    SyscallReferenceEntry{ 0x00D7U, 0U, 340U, true, "NtDebugContinue", "ntoskrnl.exe", "NtDebugContinue", 0x9DA3D0U, false, "" },
    SyscallReferenceEntry{ 0x00D8U, 0U, 342U, true, "NtDeleteAtom", "ntoskrnl.exe", "NtDeleteAtom", 0xAFB470U, false, "" },
    SyscallReferenceEntry{ 0x00D9U, 0U, 343U, true, "NtDeleteBootEntry", "ntoskrnl.exe", "NtDeleteBootEntry", 0x7D6130U, false, "" },
    SyscallReferenceEntry{ 0x00DAU, 0U, 344U, true, "NtDeleteDriverEntry", "ntoskrnl.exe", "NtDeleteDriverEntry", 0x7D62C0U, false, "" },
    SyscallReferenceEntry{ 0x00DBU, 0U, 345U, true, "NtDeleteFile", "ntoskrnl.exe", "NtDeleteFile", 0xA926C0U, false, "" },
    SyscallReferenceEntry{ 0x00DCU, 0U, 346U, true, "NtDeleteKey", "ntoskrnl.exe", "NtDeleteKey", 0xA0A420U, false, "" },
    SyscallReferenceEntry{ 0x00DDU, 0U, 347U, true, "NtDeleteObjectAuditAlarm", "ntoskrnl.exe", "NtDeleteObjectAuditAlarm", 0x7A86A0U, false, "" },
    SyscallReferenceEntry{ 0x00DEU, 0U, 348U, true, "NtDeletePrivateNamespace", "ntoskrnl.exe", "NtDeletePrivateNamespace", 0x7079D0U, false, "" },
    SyscallReferenceEntry{ 0x00DFU, 0U, 349U, true, "NtDeleteValueKey", "ntoskrnl.exe", "NtDeleteValueKey", 0x8A2680U, false, "" },
    SyscallReferenceEntry{ 0x00E0U, 0U, 350U, true, "NtDeleteWnfStateData", "ntoskrnl.exe", "NtDeleteWnfStateData", 0x7D8400U, false, "" },
    SyscallReferenceEntry{ 0x00E1U, 0U, 351U, true, "NtDeleteWnfStateName", "ntoskrnl.exe", "NtDeleteWnfStateName", 0x995E70U, false, "" },
    SyscallReferenceEntry{ 0x00E2U, 1U, 353U, true, "NtDirectGraphicsCall", "ntoskrnl.exe", "NtDirectGraphicsCall", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x00E3U, 0U, 354U, true, "NtDisableLastKnownGood", "ntoskrnl.exe", "NtDisableLastKnownGood", 0x845280U, false, "" },
    SyscallReferenceEntry{ 0x00E4U, 0U, 355U, true, "NtDisplayString", "ntoskrnl.exe", "NtDisplayString", 0x7CFF40U, false, "" },
    SyscallReferenceEntry{ 0x00E5U, 0U, 356U, true, "NtDrawText", "ntoskrnl.exe", "NtDrawText", 0x65D100U, false, "" },
    SyscallReferenceEntry{ 0x00E6U, 0U, 359U, true, "NtEnableLastKnownGood", "ntoskrnl.exe", "NtEnableLastKnownGood", 0x8453A0U, false, "" },
    SyscallReferenceEntry{ 0x00E7U, 0U, 360U, true, "NtEnumerateBootEntries", "ntoskrnl.exe", "NtEnumerateBootEntries", 0x99A210U, false, "" },
    SyscallReferenceEntry{ 0x00E8U, 0U, 361U, true, "NtEnumerateDriverEntries", "ntoskrnl.exe", "NtEnumerateDriverEntries", 0x7D6450U, false, "" },
    SyscallReferenceEntry{ 0x00E9U, 0U, 363U, true, "NtEnumerateSystemEnvironmentValuesEx", "ntoskrnl.exe", "NtEnumerateSystemEnvironmentValuesEx", 0x7D68B0U, false, "" },
    SyscallReferenceEntry{ 0x00EAU, 1U, 364U, true, "NtEnumerateTransactionObject", "ntoskrnl.exe", "NtEnumerateTransactionObject", 0x4FA0B0U, false, "" },
    SyscallReferenceEntry{ 0x00EBU, 0U, 366U, true, "NtExtendSection", "ntoskrnl.exe", "NtExtendSection", 0x8BFE00U, false, "" },
    SyscallReferenceEntry{ 0x00ECU, 1U, 367U, true, "NtFilterBootOption", "ntoskrnl.exe", "NtFilterBootOption", 0x7AA3A0U, false, "" },
    SyscallReferenceEntry{ 0x00EDU, 2U, 368U, true, "NtFilterToken", "ntoskrnl.exe", "NtFilterToken", 0x9BE690U, false, "" },
    SyscallReferenceEntry{ 0x00EEU, 10U, 369U, true, "NtFilterTokenEx", "ntoskrnl.exe", "NtFilterTokenEx", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x00EFU, 1U, 372U, true, "NtFlushBuffersFileEx", "ntoskrnl.exe", "NtFlushBuffersFileEx", 0x9FBA90U, false, "" },
    SyscallReferenceEntry{ 0x00F0U, 0U, 373U, true, "NtFlushInstallUILanguage", "ntoskrnl.exe", "NtFlushInstallUILanguage", 0x7DBE20U, false, "" },
    SyscallReferenceEntry{ 0x00F1U, 0U, 374U, true, "NtFlushInstructionCache", "ntoskrnl.exe", "NtFlushInstructionCache", 0xA92890U, true, "xHalGetInterruptTranslator" },
    SyscallReferenceEntry{ 0x00F2U, 0U, 375U, true, "NtFlushKey", "ntoskrnl.exe", "NtFlushKey", 0xA87390U, false, "" },
    SyscallReferenceEntry{ 0x00F3U, 0U, 376U, true, "NtFlushProcessWriteBuffers", "ntoskrnl.exe", "NtFlushProcessWriteBuffers", 0x330930U, false, "" },
    SyscallReferenceEntry{ 0x00F4U, 0U, 377U, true, "NtFlushVirtualMemory", "ntoskrnl.exe", "NtFlushVirtualMemory", 0x9C3080U, false, "" },
    SyscallReferenceEntry{ 0x00F5U, 0U, 378U, true, "NtFlushWriteBuffer", "ntoskrnl.exe", "NtFlushWriteBuffer", 0xA92890U, true, "xHalGetInterruptTranslator" },
    SyscallReferenceEntry{ 0x00F6U, 0U, 379U, true, "NtFreeUserPhysicalPages", "ntoskrnl.exe", "NtFreeUserPhysicalPages", 0x814180U, false, "" },
    SyscallReferenceEntry{ 0x00F7U, 0U, 381U, true, "NtFreezeRegistry", "ntoskrnl.exe", "NtFreezeRegistry", 0x7E8A90U, false, "" },
    SyscallReferenceEntry{ 0x00F8U, 0U, 382U, true, "NtFreezeTransactions", "ntoskrnl.exe", "NtFreezeTransactions", 0x4FA0D0U, false, "" },
    SyscallReferenceEntry{ 0x00F9U, 2U, 384U, true, "NtGetCachedSigningLevel", "ntoskrnl.exe", "NtGetCachedSigningLevel", 0xA31200U, false, "" },
    SyscallReferenceEntry{ 0x00FAU, 2U, 385U, true, "NtGetCompleteWnfStateSubscription", "ntoskrnl.exe", "NtGetCompleteWnfStateSubscription", 0x9C4300U, false, "" },
    SyscallReferenceEntry{ 0x00FBU, 0U, 386U, true, "NtGetContextThread", "ntoskrnl.exe", "NtGetContextThread", 0x866FB0U, false, "" },
    SyscallReferenceEntry{ 0x00FCU, 0U, 387U, true, "NtGetCurrentProcessorNumber", "ntoskrnl.exe", "NtGetCurrentProcessorNumber", 0xA90900U, false, "" },
    SyscallReferenceEntry{ 0x00FDU, 0U, 388U, true, "NtGetCurrentProcessorNumberEx", "ntoskrnl.exe", "NtGetCurrentProcessorNumberEx", 0x789BF0U, false, "" },
    SyscallReferenceEntry{ 0x00FEU, 0U, 389U, true, "NtGetDevicePowerState", "ntoskrnl.exe", "NtGetDevicePowerState", 0xA96AD0U, false, "" },
    SyscallReferenceEntry{ 0x00FFU, 0U, 390U, true, "NtGetMUIRegistryInfo", "ntoskrnl.exe", "NtGetMUIRegistryInfo", 0x9E0870U, false, "" },
    SyscallReferenceEntry{ 0x0100U, 1U, 391U, true, "NtGetNextProcess", "ntoskrnl.exe", "NtGetNextProcess", 0x890610U, false, "" },
    SyscallReferenceEntry{ 0x0101U, 2U, 392U, true, "NtGetNextThread", "ntoskrnl.exe", "NtGetNextThread", 0x8EEFC0U, false, "" },
    SyscallReferenceEntry{ 0x0102U, 1U, 393U, true, "NtGetNlsSectionPtr", "ntoskrnl.exe", "NtGetNlsSectionPtr", 0x861110U, false, "" },
    SyscallReferenceEntry{ 0x0103U, 3U, 394U, true, "NtGetNotificationResourceManager", "ntoskrnl.exe", "NtGetNotificationResourceManager", 0x4FA0F0U, false, "" },
    SyscallReferenceEntry{ 0x0104U, 3U, 396U, true, "NtGetWriteWatch", "ntoskrnl.exe", "NtGetWriteWatch", 0x3C55D0U, false, "" },
    SyscallReferenceEntry{ 0x0105U, 0U, 397U, true, "NtImpersonateAnonymousToken", "ntoskrnl.exe", "NtImpersonateAnonymousToken", 0xA2DE70U, false, "" },
    SyscallReferenceEntry{ 0x0106U, 0U, 399U, true, "NtImpersonateThread", "ntoskrnl.exe", "NtImpersonateThread", 0x970640U, false, "" },
    SyscallReferenceEntry{ 0x0107U, 1U, 400U, true, "NtInitializeEnclave", "ntoskrnl.exe", "NtInitializeEnclave", 0x812300U, false, "" },
    SyscallReferenceEntry{ 0x0108U, 0U, 401U, true, "NtInitializeNlsFiles", "ntoskrnl.exe", "NtInitializeNlsFiles", 0x8621F0U, false, "" },
    SyscallReferenceEntry{ 0x0109U, 0U, 402U, true, "NtInitializeRegistry", "ntoskrnl.exe", "NtInitializeRegistry", 0x7E8B50U, false, "" },
    SyscallReferenceEntry{ 0x010AU, 0U, 403U, true, "NtInitiatePowerAction", "ntoskrnl.exe", "NtInitiatePowerAction", 0x767180U, false, "" },
    SyscallReferenceEntry{ 0x010BU, 0U, 405U, true, "NtIsSystemResumeAutomatic", "ntoskrnl.exe", "NtIsSystemResumeAutomatic", 0xAB5950U, false, "" },
    SyscallReferenceEntry{ 0x010CU, 0U, 406U, true, "NtIsUILanguageComitted", "ntoskrnl.exe", "NtIsUILanguageComitted", 0xA9AEF0U, false, "" },
    SyscallReferenceEntry{ 0x010DU, 0U, 407U, true, "NtListenPort", "ntoskrnl.exe", "NtListenPort", 0x753080U, false, "" },
    SyscallReferenceEntry{ 0x010EU, 0U, 408U, true, "NtLoadDriver", "ntoskrnl.exe", "NtLoadDriver", 0xAAC010U, false, "" },
    SyscallReferenceEntry{ 0x010FU, 5U, 409U, true, "NtLoadEnclaveData", "ntoskrnl.exe", "NtLoadEnclaveData", 0xAFD300U, false, "" },
    SyscallReferenceEntry{ 0x0110U, 0U, 410U, true, "NtLoadKey", "ntoskrnl.exe", "NtLoadKey", 0x9731F0U, false, "" },
    SyscallReferenceEntry{ 0x0111U, 0U, 411U, true, "NtLoadKey2", "ntoskrnl.exe", "NtLoadKey2", 0x973190U, false, "" },
    SyscallReferenceEntry{ 0x0112U, 4U, 412U, true, "NtLoadKey3", "ntoskrnl.exe", "NtLoadKey3", 0x972E70U, false, "" },
    SyscallReferenceEntry{ 0x0113U, 4U, 413U, true, "NtLoadKeyEx", "ntoskrnl.exe", "NtLoadKeyEx", 0x973F60U, false, "" },
    SyscallReferenceEntry{ 0x0114U, 6U, 414U, true, "NtLockFile", "ntoskrnl.exe", "NtLockFile", 0x9C5E60U, false, "" },
    SyscallReferenceEntry{ 0x0115U, 0U, 415U, true, "NtLockProductActivationKeys", "ntoskrnl.exe", "NtLockProductActivationKeys", 0xA39780U, false, "" },
    SyscallReferenceEntry{ 0x0116U, 0U, 416U, true, "NtLockRegistryKey", "ntoskrnl.exe", "NtLockRegistryKey", 0x7E8C20U, false, "" },
    SyscallReferenceEntry{ 0x0117U, 0U, 417U, true, "NtLockVirtualMemory", "ntoskrnl.exe", "NtLockVirtualMemory", 0x3C9CF0U, false, "" },
    SyscallReferenceEntry{ 0x0118U, 0U, 418U, true, "NtMakePermanentObject", "ntoskrnl.exe", "NtMakePermanentObject", 0xA92550U, false, "" },
    SyscallReferenceEntry{ 0x0119U, 0U, 419U, true, "NtMakeTemporaryObject", "ntoskrnl.exe", "NtMakeTemporaryObject", 0xA79440U, false, "" },
    SyscallReferenceEntry{ 0x011AU, 0U, 420U, true, "NtManageHotPatch", "ntoskrnl.exe", "NtManageHotPatch", 0xAFCB70U, false, "" },
    SyscallReferenceEntry{ 0x011BU, 1U, 421U, true, "NtManagePartition", "ntoskrnl.exe", "NtManagePartition", 0x8FF650U, false, "" },
    SyscallReferenceEntry{ 0x011CU, 0U, 422U, true, "NtManageWobTicket", "ntoskrnl.exe", "NtManageWobTicket", 0x791D70U, false, "" },
    SyscallReferenceEntry{ 0x011DU, 2U, 423U, true, "NtMapCMFModule", "ntoskrnl.exe", "NtMapCMFModule", 0x7DBF30U, false, "" },
    SyscallReferenceEntry{ 0x011EU, 0U, 424U, true, "NtMapUserPhysicalPages", "ntoskrnl.exe", "NtMapUserPhysicalPages", 0x8146B0U, false, "" },
    SyscallReferenceEntry{ 0x011FU, 5U, 427U, true, "NtMapViewOfSectionEx", "ntoskrnl.exe", "NtMapViewOfSectionEx", 0x862550U, false, "" },
    SyscallReferenceEntry{ 0x0120U, 0U, 428U, true, "NtModifyBootEntry", "ntoskrnl.exe", "NtModifyBootEntry", 0x7D6B00U, false, "" },
    SyscallReferenceEntry{ 0x0121U, 0U, 429U, true, "NtModifyDriverEntry", "ntoskrnl.exe", "NtModifyDriverEntry", 0x7D6B30U, false, "" },
    SyscallReferenceEntry{ 0x0122U, 5U, 430U, true, "NtNotifyChangeDirectoryFile", "ntoskrnl.exe", "NtNotifyChangeDirectoryFile", 0xA08E10U, false, "" },
    SyscallReferenceEntry{ 0x0123U, 6U, 431U, true, "NtNotifyChangeDirectoryFileEx", "ntoskrnl.exe", "NtNotifyChangeDirectoryFileEx", 0xA08E70U, false, "" },
    SyscallReferenceEntry{ 0x0124U, 6U, 432U, true, "NtNotifyChangeKey", "ntoskrnl.exe", "NtNotifyChangeKey", 0x9CE660U, false, "" },
    SyscallReferenceEntry{ 0x0125U, 8U, 433U, true, "NtNotifyChangeMultipleKeys", "ntoskrnl.exe", "NtNotifyChangeMultipleKeys", 0x9CE6D0U, false, "" },
    SyscallReferenceEntry{ 0x0126U, 4U, 434U, true, "NtNotifyChangeSession", "ntoskrnl.exe", "NtNotifyChangeSession", 0xA795B0U, false, "" },
    SyscallReferenceEntry{ 0x0127U, 0U, 435U, true, "NtOpenCpuPartition", "ntoskrnl.exe", "NtOpenCpuPartition", 0x78B460U, false, "" },
    SyscallReferenceEntry{ 0x0128U, 1U, 437U, true, "NtOpenEnlistment", "ntoskrnl.exe", "NtOpenEnlistment", 0x4FA110U, false, "" },
    SyscallReferenceEntry{ 0x0129U, 0U, 439U, true, "NtOpenEventPair", "ntoskrnl.exe", "NtOpenEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x012AU, 0U, 441U, true, "NtOpenIoCompletion", "ntoskrnl.exe", "NtOpenIoCompletion", 0x725470U, false, "" },
    SyscallReferenceEntry{ 0x012BU, 0U, 442U, true, "NtOpenJobObject", "ntoskrnl.exe", "NtOpenJobObject", 0x97BA10U, false, "" },
    SyscallReferenceEntry{ 0x012CU, 0U, 444U, true, "NtOpenKeyEx", "ntoskrnl.exe", "NtOpenKeyEx", 0xA35E40U, false, "" },
    SyscallReferenceEntry{ 0x012DU, 0U, 445U, true, "NtOpenKeyTransacted", "ntoskrnl.exe", "NtOpenKeyTransacted", 0x7E8CE0U, false, "" },
    SyscallReferenceEntry{ 0x012EU, 1U, 446U, true, "NtOpenKeyTransactedEx", "ntoskrnl.exe", "NtOpenKeyTransactedEx", 0x973820U, false, "" },
    SyscallReferenceEntry{ 0x012FU, 0U, 447U, true, "NtOpenKeyedEvent", "ntoskrnl.exe", "NtOpenKeyedEvent", 0x7DDAA0U, false, "" },
    SyscallReferenceEntry{ 0x0130U, 0U, 448U, true, "NtOpenMutant", "ntoskrnl.exe", "NtOpenMutant", 0xA000C0U, false, "" },
    SyscallReferenceEntry{ 0x0131U, 8U, 449U, true, "NtOpenObjectAuditAlarm", "ntoskrnl.exe", "NtOpenObjectAuditAlarm", 0x894330U, false, "" },
    SyscallReferenceEntry{ 0x0132U, 0U, 450U, true, "NtOpenPartition", "ntoskrnl.exe", "NtOpenPartition", 0x790020U, false, "" },
    SyscallReferenceEntry{ 0x0133U, 0U, 451U, true, "NtOpenPrivateNamespace", "ntoskrnl.exe", "NtOpenPrivateNamespace", 0xA1FD20U, false, "" },
    SyscallReferenceEntry{ 0x0134U, 0U, 453U, true, "NtOpenProcessToken", "ntoskrnl.exe", "NtOpenProcessToken", 0x9D58F0U, false, "" },
    SyscallReferenceEntry{ 0x0135U, 0U, 455U, true, "NtOpenRegistryTransaction", "ntoskrnl.exe", "NtOpenRegistryTransaction", 0x7E8D00U, false, "" },
    SyscallReferenceEntry{ 0x0136U, 1U, 456U, true, "NtOpenResourceManager", "ntoskrnl.exe", "NtOpenResourceManager", 0x4FA130U, false, "" },
    SyscallReferenceEntry{ 0x0137U, 0U, 458U, true, "NtOpenSemaphore", "ntoskrnl.exe", "NtOpenSemaphore", 0xA13E30U, false, "" },
    SyscallReferenceEntry{ 0x0138U, 0U, 459U, true, "NtOpenSession", "ntoskrnl.exe", "NtOpenSession", 0xA65CD0U, false, "" },
    SyscallReferenceEntry{ 0x0139U, 0U, 460U, true, "NtOpenSymbolicLinkObject", "ntoskrnl.exe", "NtOpenSymbolicLinkObject", 0x9D8490U, false, "" },
    SyscallReferenceEntry{ 0x013AU, 0U, 461U, true, "NtOpenThread", "ntoskrnl.exe", "NtOpenThread", 0x9B90C0U, false, "" },
    SyscallReferenceEntry{ 0x013BU, 0U, 464U, true, "NtOpenTimer", "ntoskrnl.exe", "NtOpenTimer", 0xA8DCE0U, false, "" },
    SyscallReferenceEntry{ 0x013CU, 1U, 465U, true, "NtOpenTransaction", "ntoskrnl.exe", "NtOpenTransaction", 0x4FA150U, false, "" },
    SyscallReferenceEntry{ 0x013DU, 2U, 466U, true, "NtOpenTransactionManager", "ntoskrnl.exe", "NtOpenTransactionManager", 0x4FA170U, false, "" },
    SyscallReferenceEntry{ 0x013EU, 0U, 467U, true, "NtPlugPlayControl", "ntoskrnl.exe", "NtPlugPlayControl", 0x9278D0U, false, "" },
    SyscallReferenceEntry{ 0x013FU, 0U, 469U, true, "NtPrePrepareComplete", "ntoskrnl.exe", "NtPrePrepareComplete", 0x4FA190U, false, "" },
    SyscallReferenceEntry{ 0x0140U, 0U, 470U, true, "NtPrePrepareEnlistment", "ntoskrnl.exe", "NtPrePrepareEnlistment", 0x4FA1B0U, false, "" },
    SyscallReferenceEntry{ 0x0141U, 0U, 471U, true, "NtPrepareComplete", "ntoskrnl.exe", "NtPrepareComplete", 0x4FA1D0U, false, "" },
    SyscallReferenceEntry{ 0x0142U, 0U, 472U, true, "NtPrepareEnlistment", "ntoskrnl.exe", "NtPrepareEnlistment", 0x4FA1F0U, false, "" },
    SyscallReferenceEntry{ 0x0143U, 0U, 473U, true, "NtPrivilegeCheck", "ntoskrnl.exe", "NtPrivilegeCheck", 0x901830U, false, "" },
    SyscallReferenceEntry{ 0x0144U, 2U, 474U, true, "NtPrivilegeObjectAuditAlarm", "ntoskrnl.exe", "NtPrivilegeObjectAuditAlarm", 0x892C50U, false, "" },
    SyscallReferenceEntry{ 0x0145U, 1U, 475U, true, "NtPrivilegedServiceAuditAlarm", "ntoskrnl.exe", "NtPrivilegedServiceAuditAlarm", 0x892F10U, false, "" },
    SyscallReferenceEntry{ 0x0146U, 0U, 476U, true, "NtPropagationComplete", "ntoskrnl.exe", "NtPropagationComplete", 0x4FA210U, false, "" },
    SyscallReferenceEntry{ 0x0147U, 0U, 477U, true, "NtPropagationFailed", "ntoskrnl.exe", "NtPropagationFailed", 0x4FA230U, false, "" },
    SyscallReferenceEntry{ 0x0148U, 1U, 479U, true, "NtPssCaptureVaSpaceBulk", "ntoskrnl.exe", "NtPssCaptureVaSpaceBulk", 0x7DD520U, false, "" },
    SyscallReferenceEntry{ 0x0149U, 0U, 480U, true, "NtPulseEvent", "ntoskrnl.exe", "NtPulseEvent", 0x9E90C0U, false, "" },
    SyscallReferenceEntry{ 0x014AU, 0U, 482U, true, "NtQueryAuxiliaryCounterFrequency", "ntoskrnl.exe", "NtQueryAuxiliaryCounterFrequency", 0x7DCFF0U, false, "" },
    SyscallReferenceEntry{ 0x014BU, 0U, 483U, true, "NtQueryBootEntryOrder", "ntoskrnl.exe", "NtQueryBootEntryOrder", 0x99AEC0U, false, "" },
    SyscallReferenceEntry{ 0x014CU, 0U, 484U, true, "NtQueryBootOptions", "ntoskrnl.exe", "NtQueryBootOptions", 0xAAD6B0U, false, "" },
    SyscallReferenceEntry{ 0x014DU, 0U, 485U, true, "NtQueryDebugFilterState", "ntoskrnl.exe", "NtQueryDebugFilterState", 0x4502A0U, false, "" },
    SyscallReferenceEntry{ 0x014EU, 6U, 489U, true, "NtQueryDirectoryFileEx", "ntoskrnl.exe", "NtQueryDirectoryFileEx", 0x8911C0U, false, "" },
    SyscallReferenceEntry{ 0x014FU, 3U, 490U, true, "NtQueryDirectoryObject", "ntoskrnl.exe", "NtQueryDirectoryObject", 0x9AF2F0U, false, "" },
    SyscallReferenceEntry{ 0x0150U, 0U, 491U, true, "NtQueryDriverEntryOrder", "ntoskrnl.exe", "NtQueryDriverEntryOrder", 0x7D6B60U, false, "" },
    SyscallReferenceEntry{ 0x0151U, 5U, 492U, true, "NtQueryEaFile", "ntoskrnl.exe", "NtQueryEaFile", 0x9FB0A0U, false, "" },
    SyscallReferenceEntry{ 0x0152U, 0U, 494U, true, "NtQueryFullAttributesFile", "ntoskrnl.exe", "NtQueryFullAttributesFile", 0x879350U, false, "" },
    SyscallReferenceEntry{ 0x0153U, 1U, 495U, true, "NtQueryInformationAtom", "ntoskrnl.exe", "NtQueryInformationAtom", 0xAFB6B0U, false, "" },
    SyscallReferenceEntry{ 0x0154U, 1U, 496U, true, "NtQueryInformationByName", "ntoskrnl.exe", "NtQueryInformationByName", 0x8FFF20U, false, "" },
    SyscallReferenceEntry{ 0x0155U, 1U, 497U, true, "NtQueryInformationCpuPartition", "ntoskrnl.exe", "NtQueryInformationCpuPartition", 0x78B510U, false, "" },
    SyscallReferenceEntry{ 0x0156U, 1U, 498U, true, "NtQueryInformationEnlistment", "ntoskrnl.exe", "NtQueryInformationEnlistment", 0x4FA250U, false, "" },
    SyscallReferenceEntry{ 0x0157U, 1U, 500U, true, "NtQueryInformationJobObject", "ntoskrnl.exe", "NtQueryInformationJobObject", 0xA30340U, false, "" },
    SyscallReferenceEntry{ 0x0158U, 1U, 501U, true, "NtQueryInformationPort", "ntoskrnl.exe", "NtQueryInformationPort", 0x7530E0U, false, "" },
    SyscallReferenceEntry{ 0x0159U, 1U, 503U, true, "NtQueryInformationResourceManager", "ntoskrnl.exe", "NtQueryInformationResourceManager", 0x4FA270U, false, "" },
    SyscallReferenceEntry{ 0x015AU, 1U, 506U, true, "NtQueryInformationTransaction", "ntoskrnl.exe", "NtQueryInformationTransaction", 0x4FA290U, false, "" },
    SyscallReferenceEntry{ 0x015BU, 1U, 507U, true, "NtQueryInformationTransactionManager", "ntoskrnl.exe", "NtQueryInformationTransactionManager", 0x4FA2B0U, false, "" },
    SyscallReferenceEntry{ 0x015CU, 1U, 508U, true, "NtQueryInformationWorkerFactory", "ntoskrnl.exe", "NtQueryInformationWorkerFactory", 0x4CB1F0U, false, "" },
    SyscallReferenceEntry{ 0x015DU, 0U, 509U, true, "NtQueryInstallUILanguage", "ntoskrnl.exe", "NtQueryInstallUILanguage", 0xA6BF50U, false, "" },
    SyscallReferenceEntry{ 0x015EU, 0U, 510U, true, "NtQueryIntervalProfile", "ntoskrnl.exe", "NtQueryIntervalProfile", 0x7DD050U, false, "" },
    SyscallReferenceEntry{ 0x015FU, 1U, 511U, true, "NtQueryIoCompletion", "ntoskrnl.exe", "NtQueryIoCompletion", 0xA85290U, false, "" },
    SyscallReferenceEntry{ 0x0160U, 0U, 512U, true, "NtQueryIoRingCapabilities", "ntoskrnl.exe", "NtQueryIoRingCapabilities", 0x727C60U, false, "" },
    SyscallReferenceEntry{ 0x0161U, 1U, 514U, true, "NtQueryLicenseValue", "ntoskrnl.exe", "NtQueryLicenseValue", 0x9590F0U, false, "" },
    SyscallReferenceEntry{ 0x0162U, 2U, 515U, true, "NtQueryMultipleValueKey", "ntoskrnl.exe", "NtQueryMultipleValueKey", 0x8E3EE0U, false, "" },
    SyscallReferenceEntry{ 0x0163U, 1U, 516U, true, "NtQueryMutant", "ntoskrnl.exe", "NtQueryMutant", 0xA34760U, false, "" },
    SyscallReferenceEntry{ 0x0164U, 0U, 518U, true, "NtQueryOpenSubKeys", "ntoskrnl.exe", "NtQueryOpenSubKeys", 0x7E8E40U, false, "" },
    SyscallReferenceEntry{ 0x0165U, 0U, 519U, true, "NtQueryOpenSubKeysEx", "ntoskrnl.exe", "NtQueryOpenSubKeysEx", 0x7E9050U, false, "" },
    SyscallReferenceEntry{ 0x0166U, 0U, 521U, true, "NtQueryPortInformationProcess", "ntoskrnl.exe", "NtQueryPortInformationProcess", 0x7128F0U, true, "CmpCleanUpHigherLayerKcbCachesPreCallback" },
    SyscallReferenceEntry{ 0x0167U, 5U, 522U, true, "NtQueryQuotaInformationFile", "ntoskrnl.exe", "NtQueryQuotaInformationFile", 0x727F40U, false, "" },
    SyscallReferenceEntry{ 0x0168U, 2U, 524U, true, "NtQuerySecurityAttributesToken", "ntoskrnl.exe", "NtQuerySecurityAttributesToken", 0x960360U, false, "" },
    SyscallReferenceEntry{ 0x0169U, 1U, 525U, true, "NtQuerySecurityObject", "ntoskrnl.exe", "NtQuerySecurityObject", 0x89D280U, false, "" },
    SyscallReferenceEntry{ 0x016AU, 2U, 526U, true, "NtQuerySecurityPolicy", "ntoskrnl.exe", "NtQuerySecurityPolicy", 0x960AF0U, false, "" },
    SyscallReferenceEntry{ 0x016BU, 1U, 527U, true, "NtQuerySemaphore", "ntoskrnl.exe", "NtQuerySemaphore", 0xA68310U, false, "" },
    SyscallReferenceEntry{ 0x016CU, 0U, 528U, true, "NtQuerySymbolicLinkObject", "ntoskrnl.exe", "NtQuerySymbolicLinkObject", 0x9DED60U, false, "" },
    SyscallReferenceEntry{ 0x016DU, 0U, 529U, true, "NtQuerySystemEnvironmentValue", "ntoskrnl.exe", "NtQuerySystemEnvironmentValue", 0x7D6E30U, false, "" },
    SyscallReferenceEntry{ 0x016EU, 1U, 530U, true, "NtQuerySystemEnvironmentValueEx", "ntoskrnl.exe", "NtQuerySystemEnvironmentValueEx", 0x99BD00U, false, "" },
    SyscallReferenceEntry{ 0x016FU, 2U, 532U, true, "NtQuerySystemInformationEx", "ntoskrnl.exe", "NtQuerySystemInformationEx", 0xA470A0U, false, "" },
    SyscallReferenceEntry{ 0x0170U, 0U, 535U, true, "NtQueryTimerResolution", "ntoskrnl.exe", "NtQueryTimerResolution", 0xA5F0F0U, false, "" },
    SyscallReferenceEntry{ 0x0171U, 2U, 539U, true, "NtQueryWnfStateData", "ntoskrnl.exe", "NtQueryWnfStateData", 0x9B7740U, false, "" },
    SyscallReferenceEntry{ 0x0172U, 1U, 540U, true, "NtQueryWnfStateNameInformation", "ntoskrnl.exe", "NtQueryWnfStateNameInformation", 0x994910U, false, "" },
    SyscallReferenceEntry{ 0x0173U, 2U, 542U, true, "NtQueueApcThreadEx", "ntoskrnl.exe", "NtQueueApcThreadEx", 0x9ED0C0U, false, "" },
    SyscallReferenceEntry{ 0x0174U, 3U, 543U, true, "NtQueueApcThreadEx2", "ntoskrnl.exe", "NtQueueApcThreadEx2", 0x9ED110U, false, "" },
    SyscallReferenceEntry{ 0x0175U, 0U, 544U, true, "NtRaiseException", "ntoskrnl.exe", "NtRaiseException", 0x6BB9F0U, false, "" },
    SyscallReferenceEntry{ 0x0176U, 2U, 545U, true, "NtRaiseHardError", "ntoskrnl.exe", "NtRaiseHardError", 0xA52D10U, false, "" },
    SyscallReferenceEntry{ 0x0177U, 0U, 548U, true, "NtReadOnlyEnlistment", "ntoskrnl.exe", "NtReadOnlyEnlistment", 0x4FA2D0U, false, "" },
    SyscallReferenceEntry{ 0x0178U, 2U, 551U, true, "NtReadVirtualMemoryEx", "ntoskrnl.exe", "NtReadVirtualMemoryEx", 0x46A6A0U, false, "" },
    SyscallReferenceEntry{ 0x0179U, 0U, 552U, true, "NtRecoverEnlistment", "ntoskrnl.exe", "NtRecoverEnlistment", 0x4FA2F0U, false, "" },
    SyscallReferenceEntry{ 0x017AU, 0U, 553U, true, "NtRecoverResourceManager", "ntoskrnl.exe", "NtRecoverResourceManager", 0x4FA310U, false, "" },
    SyscallReferenceEntry{ 0x017BU, 0U, 554U, true, "NtRecoverTransactionManager", "ntoskrnl.exe", "NtRecoverTransactionManager", 0x4FA330U, false, "" },
    SyscallReferenceEntry{ 0x017CU, 1U, 555U, true, "NtRegisterProtocolAddressInformation", "ntoskrnl.exe", "NtRegisterProtocolAddressInformation", 0x4FA8B0U, false, "" },
    SyscallReferenceEntry{ 0x017DU, 0U, 556U, true, "NtRegisterThreadTerminatePort", "ntoskrnl.exe", "NtRegisterThreadTerminatePort", 0xA76BA0U, false, "" },
    SyscallReferenceEntry{ 0x017EU, 0U, 557U, true, "NtReleaseKeyedEvent", "ntoskrnl.exe", "NtReleaseKeyedEvent", 0xA64B90U, false, "" },
    SyscallReferenceEntry{ 0x017FU, 0U, 560U, true, "NtReleaseWorkerFactoryWorker", "ntoskrnl.exe", "NtReleaseWorkerFactoryWorker", 0x206B50U, false, "" },
    SyscallReferenceEntry{ 0x0180U, 2U, 562U, true, "NtRemoveIoCompletionEx", "ntoskrnl.exe", "NtRemoveIoCompletionEx", 0x85E740U, false, "" },
    SyscallReferenceEntry{ 0x0181U, 0U, 563U, true, "NtRemoveProcessDebug", "ntoskrnl.exe", "NtRemoveProcessDebug", 0x9D9C80U, false, "" },
    SyscallReferenceEntry{ 0x0182U, 0U, 564U, true, "NtRenameKey", "ntoskrnl.exe", "NtRenameKey", 0x7E9370U, false, "" },
    SyscallReferenceEntry{ 0x0183U, 0U, 565U, true, "NtRenameTransactionManager", "ntoskrnl.exe", "NtRenameTransactionManager", 0x4FA850U, false, "" },
    SyscallReferenceEntry{ 0x0184U, 0U, 566U, true, "NtReplaceKey", "ntoskrnl.exe", "NtReplaceKey", 0x7E9830U, false, "" },
    SyscallReferenceEntry{ 0x0185U, 0U, 567U, true, "NtReplacePartitionUnit", "ntoskrnl.exe", "NtReplacePartitionUnit", 0x6B20D0U, false, "" },
    SyscallReferenceEntry{ 0x0186U, 0U, 571U, true, "NtReplyWaitReplyPort", "ntoskrnl.exe", "NtReplyWaitReplyPort", 0x7531E0U, false, "" },
    SyscallReferenceEntry{ 0x0187U, 0U, 572U, true, "NtRequestPort", "ntoskrnl.exe", "NtRequestPort", 0x9627E0U, false, "" },
    SyscallReferenceEntry{ 0x0188U, 0U, 574U, true, "NtResetEvent", "ntoskrnl.exe", "NtResetEvent", 0x8DCD50U, false, "" },
    SyscallReferenceEntry{ 0x0189U, 0U, 575U, true, "NtResetWriteWatch", "ntoskrnl.exe", "NtResetWriteWatch", 0xA39200U, false, "" },
    SyscallReferenceEntry{ 0x018AU, 0U, 576U, true, "NtRestoreKey", "ntoskrnl.exe", "NtRestoreKey", 0x7E9B80U, false, "" },
    SyscallReferenceEntry{ 0x018BU, 0U, 577U, true, "NtResumeProcess", "ntoskrnl.exe", "NtResumeProcess", 0x707A70U, false, "" },
    SyscallReferenceEntry{ 0x018CU, 0U, 579U, true, "NtRevertContainerImpersonation", "ntoskrnl.exe", "NtRevertContainerImpersonation", 0x456620U, false, "" },
    SyscallReferenceEntry{ 0x018DU, 0U, 580U, true, "NtRollbackComplete", "ntoskrnl.exe", "NtRollbackComplete", 0x4FA350U, false, "" },
    SyscallReferenceEntry{ 0x018EU, 0U, 581U, true, "NtRollbackEnlistment", "ntoskrnl.exe", "NtRollbackEnlistment", 0x4FA370U, false, "" },
    SyscallReferenceEntry{ 0x018FU, 0U, 582U, true, "NtRollbackRegistryTransaction", "ntoskrnl.exe", "NtRollbackRegistryTransaction", 0x7E9DF0U, false, "" },
    SyscallReferenceEntry{ 0x0190U, 0U, 583U, true, "NtRollbackTransaction", "ntoskrnl.exe", "NtRollbackTransaction", 0x4FA390U, false, "" },
    SyscallReferenceEntry{ 0x0191U, 0U, 584U, true, "NtRollforwardTransactionManager", "ntoskrnl.exe", "NtRollforwardTransactionManager", 0x4FA890U, false, "" },
    SyscallReferenceEntry{ 0x0192U, 0U, 585U, true, "NtSaveKey", "ntoskrnl.exe", "NtSaveKey", 0x7E9F10U, false, "" },
    SyscallReferenceEntry{ 0x0193U, 0U, 586U, true, "NtSaveKeyEx", "ntoskrnl.exe", "NtSaveKeyEx", 0x9C9E60U, false, "" },
    SyscallReferenceEntry{ 0x0194U, 0U, 587U, true, "NtSaveMergedKeys", "ntoskrnl.exe", "NtSaveMergedKeys", 0x7E9F30U, false, "" },
    SyscallReferenceEntry{ 0x0195U, 5U, 588U, true, "NtSecureConnectPort", "ntoskrnl.exe", "NtSecureConnectPort", 0x934D30U, false, "" },
    SyscallReferenceEntry{ 0x0196U, 0U, 589U, true, "NtSerializeBoot", "ntoskrnl.exe", "NtSerializeBoot", 0x845660U, false, "" },
    SyscallReferenceEntry{ 0x0197U, 0U, 590U, true, "NtSetBootEntryOrder", "ntoskrnl.exe", "NtSetBootEntryOrder", 0x999DC0U, false, "" },
    SyscallReferenceEntry{ 0x0198U, 0U, 591U, true, "NtSetBootOptions", "ntoskrnl.exe", "NtSetBootOptions", 0x7D7130U, false, "" },
    SyscallReferenceEntry{ 0x0199U, 1U, 592U, true, "NtSetCachedSigningLevel", "ntoskrnl.exe", "NtSetCachedSigningLevel", 0x960DD0U, false, "" },
    SyscallReferenceEntry{ 0x019AU, 2U, 593U, true, "NtSetCachedSigningLevel2", "ntoskrnl.exe", "NtSetCachedSigningLevel2", 0x960E00U, false, "" },
    SyscallReferenceEntry{ 0x019BU, 0U, 594U, true, "NtSetContextThread", "ntoskrnl.exe", "NtSetContextThread", 0xA85110U, false, "" },
    SyscallReferenceEntry{ 0x019CU, 0U, 595U, true, "NtSetDebugFilterState", "ntoskrnl.exe", "NtSetDebugFilterState", 0x8456B0U, false, "" },
    SyscallReferenceEntry{ 0x019DU, 0U, 596U, true, "NtSetDefaultHardErrorPort", "ntoskrnl.exe", "NtSetDefaultHardErrorPort", 0x7D91C0U, false, "" },
    SyscallReferenceEntry{ 0x019EU, 0U, 597U, true, "NtSetDefaultLocale", "ntoskrnl.exe", "NtSetDefaultLocale", 0xAAC220U, false, "" },
    SyscallReferenceEntry{ 0x019FU, 0U, 598U, true, "NtSetDefaultUILanguage", "ntoskrnl.exe", "NtSetDefaultUILanguage", 0xA84B20U, false, "" },
    SyscallReferenceEntry{ 0x01A0U, 0U, 599U, true, "NtSetDriverEntryOrder", "ntoskrnl.exe", "NtSetDriverEntryOrder", 0x7D7310U, false, "" },
    SyscallReferenceEntry{ 0x01A1U, 0U, 600U, true, "NtSetEaFile", "ntoskrnl.exe", "NtSetEaFile", 0xA709C0U, false, "" },
    SyscallReferenceEntry{ 0x01A2U, 0U, 603U, true, "NtSetEventEx", "ntoskrnl.exe", "NtSetEventEx", 0x9826A0U, false, "" },
    SyscallReferenceEntry{ 0x01A3U, 0U, 604U, true, "NtSetHighEventPair", "ntoskrnl.exe", "NtSetHighEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01A4U, 0U, 605U, true, "NtSetHighWaitLowEventPair", "ntoskrnl.exe", "NtSetHighWaitLowEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01A5U, 0U, 606U, true, "NtSetIRTimer", "ntoskrnl.exe", "NtSetIRTimer", 0x35ACE0U, false, "" },
    SyscallReferenceEntry{ 0x01A6U, 3U, 607U, true, "NtSetInformationCpuPartition", "ntoskrnl.exe", "NtSetInformationCpuPartition", 0x78B700U, false, "" },
    SyscallReferenceEntry{ 0x01A7U, 1U, 608U, true, "NtSetInformationDebugObject", "ntoskrnl.exe", "NtSetInformationDebugObject", 0x717610U, false, "" },
    SyscallReferenceEntry{ 0x01A8U, 0U, 609U, true, "NtSetInformationEnlistment", "ntoskrnl.exe", "NtSetInformationEnlistment", 0x4FA3B0U, false, "" },
    SyscallReferenceEntry{ 0x01A9U, 0U, 611U, true, "NtSetInformationIoRing", "ntoskrnl.exe", "NtSetInformationIoRing", 0x727CE0U, false, "" },
    SyscallReferenceEntry{ 0x01AAU, 0U, 612U, true, "NtSetInformationJobObject", "ntoskrnl.exe", "NtSetInformationJobObject", 0xA7F5F0U, false, "" },
    SyscallReferenceEntry{ 0x01ABU, 0U, 613U, true, "NtSetInformationKey", "ntoskrnl.exe", "NtSetInformationKey", 0x9AD160U, false, "" },
    SyscallReferenceEntry{ 0x01ACU, 0U, 616U, true, "NtSetInformationResourceManager", "ntoskrnl.exe", "NtSetInformationResourceManager", 0x4FA3D0U, false, "" },
    SyscallReferenceEntry{ 0x01ADU, 0U, 617U, true, "NtSetInformationSymbolicLink", "ntoskrnl.exe", "NtSetInformationSymbolicLink", 0x755C30U, false, "" },
    SyscallReferenceEntry{ 0x01AEU, 0U, 619U, true, "NtSetInformationToken", "ntoskrnl.exe", "NtSetInformationToken", 0xAF3A10U, false, "" },
    SyscallReferenceEntry{ 0x01AFU, 0U, 620U, true, "NtSetInformationTransaction", "ntoskrnl.exe", "NtSetInformationTransaction", 0x4FA3F0U, false, "" },
    SyscallReferenceEntry{ 0x01B0U, 0U, 621U, true, "NtSetInformationTransactionManager", "ntoskrnl.exe", "NtSetInformationTransactionManager", 0x4FA870U, false, "" },
    SyscallReferenceEntry{ 0x01B1U, 2U, 622U, true, "NtSetInformationVirtualMemory", "ntoskrnl.exe", "NtSetInformationVirtualMemory", 0x9E91E0U, false, "" },
    SyscallReferenceEntry{ 0x01B2U, 0U, 623U, true, "NtSetInformationWorkerFactory", "ntoskrnl.exe", "NtSetInformationWorkerFactory", 0x201380U, false, "" },
    SyscallReferenceEntry{ 0x01B3U, 0U, 624U, true, "NtSetIntervalProfile", "ntoskrnl.exe", "NtSetIntervalProfile", 0x7DD0C0U, false, "" },
    SyscallReferenceEntry{ 0x01B4U, 1U, 625U, true, "NtSetIoCompletion", "ntoskrnl.exe", "NtSetIoCompletion", 0x9CD530U, false, "" },
    SyscallReferenceEntry{ 0x01B5U, 2U, 626U, true, "NtSetIoCompletionEx", "ntoskrnl.exe", "NtSetIoCompletionEx", 0x9ABDA0U, false, "" },
    SyscallReferenceEntry{ 0x01B6U, 2U, 627U, true, "NtSetLdtEntries", "ntoskrnl.exe", "NtSetLdtEntries", 0x4F8B20U, true, "xKdEnumerateDebuggingDevices" },
    SyscallReferenceEntry{ 0x01B7U, 0U, 628U, true, "NtSetLowEventPair", "ntoskrnl.exe", "NtSetLowEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01B8U, 0U, 629U, true, "NtSetLowWaitHighEventPair", "ntoskrnl.exe", "NtSetLowWaitHighEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01B9U, 0U, 630U, true, "NtSetQuotaInformationFile", "ntoskrnl.exe", "NtSetQuotaInformationFile", 0x7286C0U, false, "" },
    SyscallReferenceEntry{ 0x01BAU, 0U, 631U, true, "NtSetSecurityObject", "ntoskrnl.exe", "NtSetSecurityObject", 0xADEE40U, false, "" },
    SyscallReferenceEntry{ 0x01BBU, 0U, 632U, true, "NtSetSystemEnvironmentValue", "ntoskrnl.exe", "NtSetSystemEnvironmentValue", 0x7D74D0U, false, "" },
    SyscallReferenceEntry{ 0x01BCU, 1U, 633U, true, "NtSetSystemEnvironmentValueEx", "ntoskrnl.exe", "NtSetSystemEnvironmentValueEx", 0x7D7810U, false, "" },
    SyscallReferenceEntry{ 0x01BDU, 0U, 634U, true, "NtSetSystemInformation", "ntoskrnl.exe", "NtSetSystemInformation", 0xAF8740U, false, "" },
    SyscallReferenceEntry{ 0x01BEU, 0U, 635U, true, "NtSetSystemPowerState", "ntoskrnl.exe", "NtSetSystemPowerState", 0xB6D620U, false, "" },
    SyscallReferenceEntry{ 0x01BFU, 0U, 636U, true, "NtSetSystemTime", "ntoskrnl.exe", "NtSetSystemTime", 0x7CF2C0U, false, "" },
    SyscallReferenceEntry{ 0x01C0U, 0U, 637U, true, "NtSetThreadExecutionState", "ntoskrnl.exe", "NtSetThreadExecutionState", 0xABE0D0U, false, "" },
    SyscallReferenceEntry{ 0x01C1U, 0U, 639U, true, "NtSetTimer2", "ntoskrnl.exe", "NtSetTimer2", 0x35CB30U, false, "" },
    SyscallReferenceEntry{ 0x01C2U, 0U, 640U, true, "NtSetTimerEx", "ntoskrnl.exe", "NtSetTimerEx", 0x35B6B0U, false, "" },
    SyscallReferenceEntry{ 0x01C3U, 0U, 641U, true, "NtSetTimerResolution", "ntoskrnl.exe", "NtSetTimerResolution", 0x9BAAA0U, false, "" },
    SyscallReferenceEntry{ 0x01C4U, 0U, 642U, true, "NtSetUuidSeed", "ntoskrnl.exe", "NtSetUuidSeed", 0x7D9CA0U, false, "" },
    SyscallReferenceEntry{ 0x01C5U, 1U, 644U, true, "NtSetVolumeInformationFile", "ntoskrnl.exe", "NtSetVolumeInformationFile", 0x7286E0U, false, "" },
    SyscallReferenceEntry{ 0x01C6U, 0U, 645U, true, "NtSetWnfProcessNotificationEvent", "ntoskrnl.exe", "NtSetWnfProcessNotificationEvent", 0xA37FB0U, false, "" },
    SyscallReferenceEntry{ 0x01C7U, 0U, 646U, true, "NtShutdownSystem", "ntoskrnl.exe", "NtShutdownSystem", 0x65D280U, false, "" },
    SyscallReferenceEntry{ 0x01C8U, 0U, 647U, true, "NtShutdownWorkerFactory", "ntoskrnl.exe", "NtShutdownWorkerFactory", 0x2991F0U, false, "" },
    SyscallReferenceEntry{ 0x01C9U, 0U, 648U, true, "NtSignalAndWaitForSingleObject", "ntoskrnl.exe", "NtSignalAndWaitForSingleObject", 0x35D8C0U, false, "" },
    SyscallReferenceEntry{ 0x01CAU, 0U, 649U, true, "NtSinglePhaseReject", "ntoskrnl.exe", "NtSinglePhaseReject", 0x4FA8D0U, false, "" },
    SyscallReferenceEntry{ 0x01CBU, 0U, 650U, true, "NtStartProfile", "ntoskrnl.exe", "NtStartProfile", 0x7DD120U, false, "" },
    SyscallReferenceEntry{ 0x01CCU, 0U, 651U, true, "NtStopProfile", "ntoskrnl.exe", "NtStopProfile", 0x7DD420U, false, "" },
    SyscallReferenceEntry{ 0x01CDU, 0U, 652U, true, "NtSubmitIoRing", "ntoskrnl.exe", "NtSubmitIoRing", 0x4C6150U, false, "" },
    SyscallReferenceEntry{ 0x01CEU, 0U, 653U, true, "NtSubscribeWnfStateChange", "ntoskrnl.exe", "NtSubscribeWnfStateChange", 0x994E20U, false, "" },
    SyscallReferenceEntry{ 0x01CFU, 0U, 654U, true, "NtSuspendProcess", "ntoskrnl.exe", "NtSuspendProcess", 0x9DAA10U, false, "" },
    SyscallReferenceEntry{ 0x01D0U, 0U, 655U, true, "NtSuspendThread", "ntoskrnl.exe", "NtSuspendThread", 0x9DB1C0U, false, "" },
    SyscallReferenceEntry{ 0x01D1U, 2U, 656U, true, "NtSystemDebugControl", "ntoskrnl.exe", "NtSystemDebugControl", 0xA641A0U, false, "" },
    SyscallReferenceEntry{ 0x01D2U, 0U, 657U, true, "NtTerminateEnclave", "ntoskrnl.exe", "NtTerminateEnclave", 0x812570U, false, "" },
    SyscallReferenceEntry{ 0x01D3U, 0U, 658U, true, "NtTerminateJobObject", "ntoskrnl.exe", "NtTerminateJobObject", 0x97B970U, false, "" },
    SyscallReferenceEntry{ 0x01D4U, 0U, 661U, true, "NtTestAlert", "ntoskrnl.exe", "NtTestAlert", 0xA28260U, false, "" },
    SyscallReferenceEntry{ 0x01D5U, 0U, 662U, true, "NtThawRegistry", "ntoskrnl.exe", "NtThawRegistry", 0x7EA1E0U, false, "" },
    SyscallReferenceEntry{ 0x01D6U, 0U, 663U, true, "NtThawTransactions", "ntoskrnl.exe", "NtThawTransactions", 0x4FA410U, false, "" },
    SyscallReferenceEntry{ 0x01D7U, 2U, 664U, true, "NtTraceControl", "ntoskrnl.exe", "NtTraceControl", 0xA9A310U, false, "" },
    SyscallReferenceEntry{ 0x01D8U, 0U, 666U, true, "NtTranslateFilePath", "ntoskrnl.exe", "NtTranslateFilePath", 0x999F20U, false, "" },
    SyscallReferenceEntry{ 0x01D9U, 0U, 667U, true, "NtUmsThreadYield", "ntoskrnl.exe", "NtUmsThreadYield", 0x4D8CB0U, true, "xHalUnmaskInterrupt" },
    SyscallReferenceEntry{ 0x01DAU, 0U, 668U, true, "NtUnloadDriver", "ntoskrnl.exe", "NtUnloadDriver", 0xABCD40U, false, "" },
    SyscallReferenceEntry{ 0x01DBU, 0U, 669U, true, "NtUnloadKey", "ntoskrnl.exe", "NtUnloadKey", 0xA9D8A0U, false, "" },
    SyscallReferenceEntry{ 0x01DCU, 0U, 670U, true, "NtUnloadKey2", "ntoskrnl.exe", "NtUnloadKey2", 0x7EA290U, false, "" },
    SyscallReferenceEntry{ 0x01DDU, 0U, 671U, true, "NtUnloadKeyEx", "ntoskrnl.exe", "NtUnloadKeyEx", 0xAACDB0U, false, "" },
    SyscallReferenceEntry{ 0x01DEU, 1U, 672U, true, "NtUnlockFile", "ntoskrnl.exe", "NtUnlockFile", 0x9D5C80U, false, "" },
    SyscallReferenceEntry{ 0x01DFU, 0U, 673U, true, "NtUnlockVirtualMemory", "ntoskrnl.exe", "NtUnlockVirtualMemory", 0x4EAFF0U, false, "" },
    SyscallReferenceEntry{ 0x01E0U, 0U, 675U, true, "NtUnmapViewOfSectionEx", "ntoskrnl.exe", "NtUnmapViewOfSectionEx", 0x9B52A0U, false, "" },
    SyscallReferenceEntry{ 0x01E1U, 0U, 676U, true, "NtUnsubscribeWnfStateChange", "ntoskrnl.exe", "NtUnsubscribeWnfStateChange", 0x9962C0U, false, "" },
    SyscallReferenceEntry{ 0x01E2U, 3U, 677U, true, "NtUpdateWnfStateData", "ntoskrnl.exe", "NtUpdateWnfStateData", 0x9A3AF0U, false, "" },
    SyscallReferenceEntry{ 0x01E3U, 0U, 678U, true, "NtVdmControl", "ntoskrnl.exe", "NtVdmControl", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01E4U, 0U, 679U, true, "NtWaitForAlertByThreadId", "ntoskrnl.exe", "NtWaitForAlertByThreadId", 0x9DD080U, false, "" },
    SyscallReferenceEntry{ 0x01E5U, 0U, 680U, true, "NtWaitForDebugEvent", "ntoskrnl.exe", "NtWaitForDebugEvent", 0x9C98C0U, false, "" },
    SyscallReferenceEntry{ 0x01E6U, 0U, 681U, true, "NtWaitForKeyedEvent", "ntoskrnl.exe", "NtWaitForKeyedEvent", 0xA67CA0U, false, "" },
    SyscallReferenceEntry{ 0x01E7U, 1U, 685U, true, "NtWaitForWorkViaWorkerFactory", "ntoskrnl.exe", "NtWaitForWorkViaWorkerFactory", 0x3DD2B0U, false, "" },
    SyscallReferenceEntry{ 0x01E8U, 0U, 686U, true, "NtWaitHighEventPair", "ntoskrnl.exe", "NtWaitHighEventPair", 0x70C850U, true, "NtWaitLowEventPair" },
    SyscallReferenceEntry{ 0x01E9U, 0U, 687U, true, "NtWaitLowEventPair", "ntoskrnl.exe", "NtWaitLowEventPair", 0x70C850U, false, "" },
}};

/// @brief Complete ordered W32pServiceTable reference array (1501 Win32k/DXGK syscalls, sorted ascending by SSN).
inline constexpr std::array<SyscallReferenceEntry, BuildIdentity::Win32kSyscallCount> Win32kSyscalls = {{
    SyscallReferenceEntry{ 0x1000U, 0U, 1108U, true, "NtUserGetThreadState", "win32kfull.sys", "NtUserGetThreadState", 0x1D10D0U, false, "" },
    SyscallReferenceEntry{ 0x1001U, 2U, 1236U, true, "NtUserPeekMessage", "win32kfull.sys", "NtUserPeekMessage", 0x397A0U, false, "" },
    SyscallReferenceEntry{ 0x1002U, 0U, 1043U, true, "NtUserGetKeyState", "win32kbase.sys", "NtUserGetKeyState", 0x1909F0U, false, "" },
    SyscallReferenceEntry{ 0x1003U, 0U, 1172U, true, "NtUserInvalidateRect", "win32kfull.sys", "NtUserInvalidateRect", 0x1F5580U, false, "" },
    SyscallReferenceEntry{ 0x1004U, 0U, 1056U, true, "NtUserGetMessage", "win32kfull.sys", "NtUserGetMessage", 0x396B0U, false, "" },
    SyscallReferenceEntry{ 0x1005U, 3U, 1215U, true, "NtUserMessageCall", "win32kfull.sys", "NtUserMessageCall", 0x257D20U, false, "" },
    SyscallReferenceEntry{ 0x1006U, 7U, 156U, true, "NtGdiBitBlt", "win32kfull.sys", "NtGdiBitBlt", 0x94420U, false, "" },
    SyscallReferenceEntry{ 0x1007U, 0U, 488U, true, "NtGdiGetCharSet", "win32kfull.sys", "NtGdiGetCharSet", 0x1153F0U, false, "" },
    SyscallReferenceEntry{ 0x1008U, 0U, 1006U, true, "NtUserGetDC", "win32kbase.sys", "NtUserGetDC", 0xA91B0U, false, "" },
    SyscallReferenceEntry{ 0x1009U, 0U, 618U, true, "NtGdiSelectBitmap", "win32kfull.sys", "NtGdiSelectBitmap", 0x56740U, false, "" },
    SyscallReferenceEntry{ 0x100AU, 0U, 1546U, true, "NtUserWaitMessage", "win32kfull.sys", "NtUserWaitMessage", 0x3D710U, false, "" },
    SyscallReferenceEntry{ 0x100BU, 0U, 1511U, true, "NtUserTranslateMessage", "win32kfull.sys", "NtUserTranslateMessage", 0x1B0000U, false, "" },
    SyscallReferenceEntry{ 0x100CU, 0U, 1086U, true, "NtUserGetProp", "win32kfull.sys", "NtUserGetProp", 0x1E2B10U, false, "" },
    SyscallReferenceEntry{ 0x100DU, 0U, 1242U, true, "NtUserPostMessage", "win32kfull.sys", "NtUserPostMessage", 0x416D0U, false, "" },
    SyscallReferenceEntry{ 0x100EU, 0U, 1257U, true, "NtUserQueryWindow", "win32kfull.sys", "NtUserQueryWindow", 0x1F4180U, false, "" },
    SyscallReferenceEntry{ 0x100FU, 0U, 1510U, true, "NtUserTranslateAccelerator", "win32kfull.sys", "NtUserTranslateAccelerator", 0x18B2F0U, false, "" },
    SyscallReferenceEntry{ 0x1010U, 0U, 471U, true, "NtGdiFlush", "win32kbase.sys", "NtGdiFlush", 0x1139D0U, false, "" },
    SyscallReferenceEntry{ 0x1011U, 0U, 1267U, true, "NtUserRedrawWindow", "win32kfull.sys", "NtUserRedrawWindow", 0x1BB00U, false, "" },
    SyscallReferenceEntry{ 0x1012U, 0U, 1550U, true, "NtUserWindowFromPoint", "win32kfull.sys", "NtUserWindowFromPoint", 0x654A0U, false, "" },
    SyscallReferenceEntry{ 0x1013U, 0U, 821U, true, "NtUserCallMsgFilter", "win32kfull.sys", "NtUserCallMsgFilter", 0xD1ED0U, false, "" },
    SyscallReferenceEntry{ 0x1014U, 0U, 1538U, true, "NtUserValidateTimerCallback", "win32kfull.sys", "NtUserValidateTimerCallback", 0x158DA0U, false, "" },
    SyscallReferenceEntry{ 0x1015U, 0U, 802U, true, "NtUserBeginPaint", "win32kfull.sys", "NtUserBeginPaint", 0x206B0U, false, "" },
    SyscallReferenceEntry{ 0x1016U, 1U, 1444U, true, "NtUserSetTimer", "win32kfull.sys", "NtUserSetTimer", 0x40DF0U, false, "" },
    SyscallReferenceEntry{ 0x1017U, 0U, 954U, true, "NtUserEndPaint", "win32kfull.sys", "NtUserEndPaint", 0x205A0U, false, "" },
    SyscallReferenceEntry{ 0x1018U, 0U, 1363U, true, "NtUserSetCursor", "win32kfull.sys", "NtUserSetCursor", 0x135A0U, false, "" },
    SyscallReferenceEntry{ 0x1019U, 0U, 1189U, true, "NtUserKillTimer", "win32kfull.sys", "NtUserKillTimer", 0xD2F80U, false, "" },
    SyscallReferenceEntry{ 0x101AU, 4U, 808U, true, "NtUserBuildHwndList", "win32kfull.sys", "NtUserBuildHwndList", 0x1FDC70U, false, "" },
    SyscallReferenceEntry{ 0x101BU, 0U, 1336U, true, "NtUserSelectPalette", "win32kfull.sys", "NtUserSelectPalette", 0x191F60U, false, "" },
    SyscallReferenceEntry{ 0x101CU, 0U, 822U, true, "NtUserCallNextHookEx", "win32kfull.sys", "NtUserCallNextHookEx", 0x189D40U, false, "" },
    SyscallReferenceEntry{ 0x101DU, 0U, 1138U, true, "NtUserHideCaret", "win32kfull.sys", "NtUserHideCaret", 0x62560U, false, "" },
    SyscallReferenceEntry{ 0x101EU, 1U, 567U, true, "NtGdiIntersectClipRect", "win32kfull.sys", "NtGdiIntersectClipRect", 0x1A6990U, false, "" },
    SyscallReferenceEntry{ 0x101FU, 0U, 1085U, true, "NtUserGetProcessWindowStation", "win32kbase.sys", "NtUserGetProcessWindowStation", 0x1329D0U, false, "" },
    SyscallReferenceEntry{ 0x1020U, 0U, 401U, true, "NtGdiDeleteObjectApp", "win32kbase.sys", "NtGdiDeleteObjectApp", 0x52850U, false, "" },
    SyscallReferenceEntry{ 0x1021U, 3U, 1462U, true, "NtUserSetWindowPos", "win32kfull.sys", "NtUserSetWindowPos", 0x20B020U, false, "" },
    SyscallReferenceEntry{ 0x1022U, 0U, 1478U, true, "NtUserShowCaret", "win32kfull.sys", "NtUserShowCaret", 0x62630U, false, "" },
    SyscallReferenceEntry{ 0x1023U, 0U, 952U, true, "NtUserEndDeferWindowPosEx", "win32kfull.sys", "NtUserEndDeferWindowPosEx", 0x13AB0U, false, "" },
    SyscallReferenceEntry{ 0x1024U, 0U, 1539U, true, "NtUserVkKeyScanEx", "win32kbase.sys", "NtUserVkKeyScanEx", 0xB7400U, false, "" },
    SyscallReferenceEntry{ 0x1025U, 12U, 631U, true, "NtGdiSetDIBitsToDeviceInternal", "win32kfull.sys", "NtGdiSetDIBitsToDeviceInternal", 0xE38F0U, false, "" },
    SyscallReferenceEntry{ 0x1026U, 0U, 537U, true, "NtGdiGetRandomRgn", "win32kfull.sys", "NtGdiGetRandomRgn", 0xABFA0U, false, "" },
    SyscallReferenceEntry{ 0x1027U, 0U, 856U, true, "NtUserCopyAcceleratorTable", "win32kfull.sys", "NtUserCopyAcceleratorTable", 0x1D5820U, false, "" },
    SyscallReferenceEntry{ 0x1028U, 0U, 1227U, true, "NtUserNotifyWinEvent", "win32kfull.sys", "NtUserNotifyWinEvent", 0x62960U, false, "" },
    SyscallReferenceEntry{ 0x1029U, 0U, 458U, true, "NtGdiExtSelectClipRgn", "win32kfull.sys", "NtGdiExtSelectClipRgn", 0xB2650U, false, "" },
    SyscallReferenceEntry{ 0x102AU, 0U, 1175U, true, "NtUserIsClipboardFormatAvailable", "win32kfull.sys", "NtUserIsClipboardFormatAvailable", 0x38120U, false, "" },
    SyscallReferenceEntry{ 0x102BU, 0U, 1424U, true, "NtUserSetScrollInfo", "win32kfull.sys", "NtUserSetScrollInfo", 0x103F30U, false, "" },
    SyscallReferenceEntry{ 0x102CU, 8U, 652U, true, "NtGdiStretchBlt", "win32kfull.sys", "NtGdiStretchBlt", 0x94240U, false, "" },
    SyscallReferenceEntry{ 0x102DU, 0U, 861U, true, "NtUserCreateCaret", "win32kfull.sys", "NtUserCreateCaret", 0x623C0U, false, "" },
    SyscallReferenceEntry{ 0x102EU, 0U, 599U, true, "NtGdiRectVisible", "win32kfull.sys", "NtGdiRectVisible", 0x134260U, false, "" },
    SyscallReferenceEntry{ 0x102FU, 0U, 167U, true, "NtGdiCombineRgn", "win32kbase.sys", "NtGdiCombineRgn", 0x54FC0U, false, "" },
    SyscallReferenceEntry{ 0x1030U, 0U, 497U, true, "NtGdiGetDCObject", "win32kfull.sys", "NtGdiGetDCObject", 0x1818E0U, false, "" },
    SyscallReferenceEntry{ 0x1031U, 0U, 903U, true, "NtUserDispatchMessage", "win32kfull.sys", "NtUserDispatchMessage", 0x3B8F0U, false, "" },
    SyscallReferenceEntry{ 0x1032U, 0U, 1299U, true, "NtUserRegisterWindowMessage", "win32kfull.sys", "NtUserRegisterWindowMessage", 0x206370U, false, "" },
    SyscallReferenceEntry{ 0x1033U, 5U, 459U, true, "NtGdiExtTextOutW", "win32kfull.sys", "NtGdiExtTextOutW", 0x184D90U, false, "" },
    SyscallReferenceEntry{ 0x1034U, 0U, 621U, true, "NtGdiSelectFont", "win32kfull.sys", "NtGdiSelectFont", 0x184120U, false, "" },
    SyscallReferenceEntry{ 0x1035U, 0U, 606U, true, "NtGdiRestoreDC", "win32kfull.sys", "NtGdiRestoreDC", 0x199C90U, false, "" },
    SyscallReferenceEntry{ 0x1036U, 0U, 613U, true, "NtGdiSaveDC", "win32kfull.sys", "NtGdiSaveDC", 0xA9A80U, false, "" },
    SyscallReferenceEntry{ 0x1037U, 0U, 1021U, true, "NtUserGetForegroundWindow", "win32kfull.sys", "NtUserGetForegroundWindow", 0x2ABF70U, false, "" },
    SyscallReferenceEntry{ 0x1038U, 0U, 1481U, true, "NtUserShowScrollBar", "win32kfull.sys", "NtUserShowScrollBar", 0x104BE0U, false, "" },
    SyscallReferenceEntry{ 0x1039U, 0U, 967U, true, "NtUserFindExistingCursorIcon", "win32kfull.sys", "NtUserFindExistingCursorIcon", 0x177E60U, false, "" },
    SyscallReferenceEntry{ 0x103AU, 0U, 496U, true, "NtGdiGetDCDword", "win32kfull.sys", "NtGdiGetDCDword", 0x94020U, false, "" },
    SyscallReferenceEntry{ 0x103BU, 0U, 540U, true, "NtGdiGetRegionData", "win32kbase.sys", "NtGdiGetRegionData", 0x576F0U, false, "" },
    SyscallReferenceEntry{ 0x103CU, 0U, 569U, true, "NtGdiLineTo", "win32kfull.sys", "NtGdiLineTo", 0x4EC00U, false, "" },
    SyscallReferenceEntry{ 0x103DU, 0U, 1498U, true, "NtUserSystemParametersInfo", "win32kbase.sys", "NtUserSystemParametersInfo", 0x191D60U, false, "" },
    SyscallReferenceEntry{ 0x103EU, 0U, 477U, true, "NtGdiGetAppClipBox", "win32kfull.sys", "NtGdiGetAppClipBox", 0x93C90U, false, "" },
    SyscallReferenceEntry{ 0x103FU, 0U, 979U, true, "NtUserGetAsyncKeyState", "win32kbase.sys", "NtUserGetAsyncKeyState", 0x190620U, false, "" },
    SyscallReferenceEntry{ 0x1040U, 0U, 983U, true, "NtUserGetCPD", "win32kfull.sys", "NtUserGetCPD", 0x78E60U, false, "" },
    SyscallReferenceEntry{ 0x1041U, 0U, 1322U, true, "NtUserRemoveProp", "win32kfull.sys", "NtUserRemoveProp", 0x221CE0U, false, "" },
    SyscallReferenceEntry{ 0x1042U, 2U, 407U, true, "NtGdiDoPalette", "win32kfull.sys", "NtGdiDoPalette", 0x1BA270U, false, "" },
    SyscallReferenceEntry{ 0x1043U, 1U, 592U, true, "NtGdiPolyPolyDraw", "win32kbase.sys", "NtGdiPolyPolyDraw", 0x579A0U, false, "" },
    SyscallReferenceEntry{ 0x1044U, 0U, 1351U, true, "NtUserSetCapture", "win32kfull.sys", "NtUserSetCapture", 0xA6150U, false, "" },
    SyscallReferenceEntry{ 0x1045U, 0U, 962U, true, "NtUserEnumDisplayMonitors", "win32kbase.sys", "NtUserEnumDisplayMonitors", 0x67FF0U, false, "" },
    SyscallReferenceEntry{ 0x1046U, 0U, 178U, true, "NtGdiCreateCompatibleBitmap", "win32kfull.sys", "NtGdiCreateCompatibleBitmap", 0x4CA70U, false, "" },
    SyscallReferenceEntry{ 0x1047U, 0U, 1422U, true, "NtUserSetProp", "win32kfull.sys", "NtUserSetProp", 0x232CD0U, false, "" },
    SyscallReferenceEntry{ 0x1048U, 0U, 548U, true, "NtGdiGetTextCharsetInfo", "win32kfull.sys", "NtGdiGetTextCharsetInfo", 0x185800U, false, "" },
    SyscallReferenceEntry{ 0x1049U, 0U, 1331U, true, "NtUserSBGetParms", "win32kfull.sys", "NtUserSBGetParms", 0x224770U, false, "" },
    SyscallReferenceEntry{ 0x104AU, 2U, 1030U, true, "NtUserGetIconInfo", "win32kfull.sys", "NtUserGetIconInfo", 0x92580U, false, "" },
    SyscallReferenceEntry{ 0x104BU, 0U, 965U, true, "NtUserExcludeUpdateRgn", "win32kfull.sys", "NtUserExcludeUpdateRgn", 0x20FC10U, false, "" },
    SyscallReferenceEntry{ 0x104CU, 0U, 1380U, true, "NtUserSetFocus", "win32kfull.sys", "NtUserSetFocus", 0x213D0U, false, "" },
    SyscallReferenceEntry{ 0x104DU, 0U, 457U, true, "NtGdiExtGetObjectW", "win32kfull.sys", "NtGdiExtGetObjectW", 0x471A0U, false, "" },
    SyscallReferenceEntry{ 0x104EU, 0U, 1115U, true, "NtUserGetUpdateRect", "win32kfull.sys", "NtUserGetUpdateRect", 0x19FC00U, false, "" },
    SyscallReferenceEntry{ 0x104FU, 0U, 179U, true, "NtGdiCreateCompatibleDC", "win32kfull.sys", "NtGdiCreateCompatibleDC", 0x284010U, false, "" },
    SyscallReferenceEntry{ 0x1050U, 0U, 995U, true, "NtUserGetClipboardSequenceNumber", "win32kfull.sys", "NtUserGetClipboardSequenceNumber", 0x37A80U, false, "" },
    SyscallReferenceEntry{ 0x1051U, 0U, 191U, true, "NtGdiCreatePen", "win32kfull.sys", "NtGdiCreatePen", 0x19A9B0U, false, "" },
    SyscallReferenceEntry{ 0x1052U, 0U, 1484U, true, "NtUserShowWindow", "win32kfull.sys", "NtUserShowWindow", 0x105560U, false, "" },
    SyscallReferenceEntry{ 0x1053U, 0U, 1046U, true, "NtUserGetKeyboardLayoutList", "win32kbase.sys", "NtUserGetKeyboardLayoutList", 0x8ABB0U, false, "" },
    SyscallReferenceEntry{ 0x1054U, 2U, 587U, true, "NtGdiPatBlt", "win32kfull.sys", "NtGdiPatBlt", 0x134800U, false, "" },
    SyscallReferenceEntry{ 0x1055U, 0U, 1211U, true, "NtUserMapVirtualKeyEx", "win32kbase.sys", "NtUserMapVirtualKeyEx", 0xB7720U, false, "" },
    SyscallReferenceEntry{ 0x1056U, 0U, 1458U, true, "NtUserSetWindowLong", "win32kfull.sys", "NtUserSetWindowLong", 0x196AF0U, false, "" },
    SyscallReferenceEntry{ 0x1057U, 1U, 562U, true, "NtGdiHfontCreate", "win32kfull.sys", "NtGdiHfontCreate", 0xAAB40U, false, "" },
    SyscallReferenceEntry{ 0x1058U, 2U, 1220U, true, "NtUserMoveWindow", "win32kfull.sys", "NtUserMoveWindow", 0x12FB0U, false, "" },
    SyscallReferenceEntry{ 0x1059U, 0U, 1244U, true, "NtUserPostThreadMessage", "win32kfull.sys", "NtUserPostThreadMessage", 0x258910U, false, "" },
    SyscallReferenceEntry{ 0x105AU, 7U, 919U, true, "NtUserDrawIconEx", "win32kfull.sys", "NtUserDrawIconEx", 0x90970U, false, "" },
    SyscallReferenceEntry{ 0x105BU, 0U, 1106U, true, "NtUserGetSystemMenu", "win32kfull.sys", "NtUserGetSystemMenu", 0x2AD590U, false, "" },
    SyscallReferenceEntry{ 0x105CU, 0U, 409U, true, "NtGdiDrawStream", "win32kfull.sys", "NtGdiDrawStream", 0x149C00U, false, "" },
    SyscallReferenceEntry{ 0x105DU, 0U, 1169U, true, "NtUserInternalGetWindowText", "win32kfull.sys", "NtUserInternalGetWindowText", 0x18B820U, false, "" },
    SyscallReferenceEntry{ 0x105EU, 0U, 1124U, true, "NtUserGetWindowDC", "win32kfull.sys", "NtUserGetWindowDC", 0x1B96D0U, false, "" },
    SyscallReferenceEntry{ 0x105FU, 0U, 568U, true, "NtGdiInvertRgn", "win32kfull.sys", "NtGdiInvertRgn", 0x2233D0U, false, "" },
    SyscallReferenceEntry{ 0x1060U, 0U, 541U, true, "NtGdiGetRgnBox", "win32kbase.sys", "NtGdiGetRgnBox", 0x1280D0U, false, "" },
    SyscallReferenceEntry{ 0x1061U, 0U, 476U, true, "NtGdiGetAndSetDCDword", "win32kfull.sys", "NtGdiGetAndSetDCDword", 0x1AD640U, false, "" },
    SyscallReferenceEntry{ 0x1062U, 9U, 574U, true, "NtGdiMaskBlt", "win32kfull.sys", "NtGdiMaskBlt", 0x133C80U, false, "" },
    SyscallReferenceEntry{ 0x1063U, 3U, 556U, true, "NtGdiGetWidthTable", "win32kfull.sys", "NtGdiGetWidthTable", 0x185350U, false, "" },
    SyscallReferenceEntry{ 0x1064U, 3U, 1334U, true, "NtUserScrollDC", "win32kfull.sys", "NtUserScrollDC", 0x1E17C0U, false, "" },
    SyscallReferenceEntry{ 0x1065U, 1U, 1061U, true, "NtUserGetObjectInformation", "win32kbase.sys", "NtUserGetObjectInformation", 0x11D9F0U, false, "" },
    SyscallReferenceEntry{ 0x1066U, 1U, 172U, true, "NtGdiCreateBitmap", "win32kfull.sys", "NtGdiCreateBitmap", 0x19DD00U, false, "" },
    SyscallReferenceEntry{ 0x1067U, 1U, 968U, true, "NtUserFindWindowEx", "win32kfull.sys", "NtUserFindWindowEx", 0x1D0840U, false, "" },
    SyscallReferenceEntry{ 0x1068U, 1U, 591U, true, "NtGdiPolyPatBlt", "win32kfull.sys", "NtGdiPolyPatBlt", 0x93D70U, false, "" },
    SyscallReferenceEntry{ 0x1069U, 0U, 1515U, true, "NtUserUnhookWindowsHookEx", "win32kfull.sys", "NtUserUnhookWindowsHookEx", 0x90D10U, false, "" },
    SyscallReferenceEntry{ 0x106AU, 0U, 522U, true, "NtGdiGetNearestColor", "win32kfull.sys", "NtGdiGetNearestColor", 0x1C76B0U, false, "" },
    SyscallReferenceEntry{ 0x106BU, 1U, 657U, true, "NtGdiTransformPoints", "win32kfull.sys", "NtGdiTransformPoints", 0x1A98B0U, false, "" },
    SyscallReferenceEntry{ 0x106CU, 0U, 498U, true, "NtGdiGetDCPoint", "win32kfull.sys", "NtGdiGetDCPoint", 0x1A7110U, false, "" },
    SyscallReferenceEntry{ 0x106DU, 2U, 180U, true, "NtGdiCreateDIBBrush", "win32kfull.sys", "NtGdiCreateDIBBrush", 0x2123D0U, false, "" },
    SyscallReferenceEntry{ 0x106EU, 0U, 552U, true, "NtGdiGetTextMetricsW", "win32kfull.sys", "NtGdiGetTextMetricsW", 0x187530U, false, "" },
    SyscallReferenceEntry{ 0x106FU, 13U, 873U, true, "NtUserCreateWindowEx", "win32kfull.sys", "NtUserCreateWindowEx", 0x2558C0U, false, "" },
    SyscallReferenceEntry{ 0x1070U, 0U, 1411U, true, "NtUserSetParent", "win32kfull.sys", "NtUserSetParent", 0x1C95F0U, false, "" },
    SyscallReferenceEntry{ 0x1071U, 0U, 1048U, true, "NtUserGetKeyboardState", "win32kbase.sys", "NtUserGetKeyboardState", 0x190CE0U, false, "" },
    SyscallReferenceEntry{ 0x1072U, 3U, 1504U, true, "NtUserToUnicodeEx", "win32kbase.sys", "NtUserToUnicodeEx", 0xDBD90U, false, "" },
    SyscallReferenceEntry{ 0x1073U, 0U, 998U, true, "NtUserGetControlBrush", "win32kfull.sys", "NtUserGetControlBrush", 0x1F4B70U, false, "" },
    SyscallReferenceEntry{ 0x1074U, 0U, 988U, true, "NtUserGetClassName", "win32kfull.sys", "NtUserGetClassName", 0x256480U, false, "" },
    SyscallReferenceEntry{ 0x1075U, 8U, 145U, true, "NtGdiAlphaBlend", "win32kfull.sys", "NtGdiAlphaBlend", 0x1A0530U, false, "" },
    SyscallReferenceEntry{ 0x1076U, 0U, 580U, true, "NtGdiOffsetRgn", "win32kbase.sys", "NtGdiOffsetRgn", 0x144E30U, false, "" },
    SyscallReferenceEntry{ 0x1077U, 0U, 880U, true, "NtUserDefSetText", "win32kfull.sys", "NtUserDefSetText", 0x1F7500U, false, "" },
    SyscallReferenceEntry{ 0x1078U, 0U, 551U, true, "NtGdiGetTextFaceW", "win32kfull.sys", "NtGdiGetTextFaceW", 0x591C0U, false, "" },
    SyscallReferenceEntry{ 0x1079U, 12U, 653U, true, "NtGdiStretchDIBitsInternal", "win32kfull.sys", "NtGdiStretchDIBitsInternal", 0x45320U, false, "" },
    SyscallReferenceEntry{ 0x107AU, 0U, 1338U, true, "NtUserSendInput", "win32kfull.sys", "NtUserSendInput", 0x23D890U, false, "" },
    SyscallReferenceEntry{ 0x107BU, 0U, 1107U, true, "NtUserGetThreadDesktop", "win32kbase.sys", "NtUserGetThreadDesktop", 0x134B60U, false, "" },
    SyscallReferenceEntry{ 0x107CU, 0U, 192U, true, "NtGdiCreateRectRgn", "win32kbase.sys", "NtGdiCreateRectRgn", 0xF2D20U, false, "" },
    SyscallReferenceEntry{ 0x107DU, 5U, 500U, true, "NtGdiGetDIBitsInternal", "win32kfull.sys", "NtGdiGetDIBitsInternal", 0x48470U, false, "" },
    SyscallReferenceEntry{ 0x107EU, 0U, 1116U, true, "NtUserGetUpdateRgn", "win32kfull.sys", "NtUserGetUpdateRgn", 0x12E10U, false, "" },
    SyscallReferenceEntry{ 0x107FU, 0U, 398U, true, "NtGdiDeleteClientObj", "win32kfull.sys", "NtGdiDeleteClientObj", 0x208500U, false, "" },
    SyscallReferenceEntry{ 0x1080U, 0U, 1031U, true, "NtUserGetIconSize", "win32kfull.sys", "NtUserGetIconSize", 0x1C94C0U, false, "" },
    SyscallReferenceEntry{ 0x1081U, 0U, 966U, true, "NtUserFillWindow", "win32kfull.sys", "NtUserFillWindow", 0xA7950U, false, "" },
    SyscallReferenceEntry{ 0x1082U, 0U, 454U, true, "NtGdiExtCreateRegion", "win32kbase.sys", "NtGdiExtCreateRegion", 0x59BA0U, false, "" },
    SyscallReferenceEntry{ 0x1083U, 0U, 169U, true, "NtGdiComputeXformCoefficients", "win32kfull.sys", "NtGdiComputeXformCoefficients", 0x1DB820U, false, "" },
    SyscallReferenceEntry{ 0x1084U, 2U, 1470U, true, "NtUserSetWindowsHookEx", "win32kfull.sys", "NtUserSetWindowsHookEx", 0x1F6450U, false, "" },
    SyscallReferenceEntry{ 0x1085U, 0U, 1226U, true, "NtUserNotifyProcessCreate", "win32kfull.sys", "NtUserNotifyProcessCreate", 0x22B010U, false, "" },
    SyscallReferenceEntry{ 0x1086U, 0U, 662U, true, "NtGdiUnrealizeObject", "win32kfull.sys", "NtGdiUnrealizeObject", 0x359D40U, false, "" },
    SyscallReferenceEntry{ 0x1087U, 0U, 1109U, true, "NtUserGetTitleBarInfo", "win32kfull.sys", "NtUserGetTitleBarInfo", 0x1D5320U, false, "" },
    SyscallReferenceEntry{ 0x1088U, 1U, 600U, true, "NtGdiRectangle", "win32kfull.sys", "NtGdiRectangle", 0x164210U, false, "" },
    SyscallReferenceEntry{ 0x1089U, 0U, 1439U, true, "NtUserSetThreadDesktop", "win32kfull.sys", "NtUserSetThreadDesktop", 0x38550U, false, "" },
    SyscallReferenceEntry{ 0x108AU, 0U, 1007U, true, "NtUserGetDCEx", "win32kfull.sys", "NtUserGetDCEx", 0x228BD0U, false, "" },
    SyscallReferenceEntry{ 0x108BU, 0U, 1099U, true, "NtUserGetScrollBarInfo", "win32kfull.sys", "NtUserGetScrollBarInfo", 0x1BFE10U, false, "" },
    SyscallReferenceEntry{ 0x108CU, 1U, 549U, true, "NtGdiGetTextExtent", "win32kfull.sys", "NtGdiGetTextExtent", 0x358990U, false, "" },
    SyscallReferenceEntry{ 0x108DU, 0U, 1456U, true, "NtUserSetWindowFNID", "win32kfull.sys", "NtUserSetWindowFNID", 0x259CD0U, false, "" },
    SyscallReferenceEntry{ 0x108EU, 0U, 635U, true, "NtGdiSetLayout", "win32kfull.sys", "NtGdiSetLayout", 0x1E6DD0U, false, "" },
    SyscallReferenceEntry{ 0x108FU, 1U, 811U, true, "NtUserCalcMenuBar", "win32kfull.sys", "NtUserCalcMenuBar", 0x254FB0U, false, "" },
    SyscallReferenceEntry{ 0x1090U, 2U, 1503U, true, "NtUserThunkedMenuItemInfo", "win32kfull.sys", "NtUserThunkedMenuItemInfo", 0x259F90U, false, "" },
    SyscallReferenceEntry{ 0x1091U, 1U, 452U, true, "NtGdiExcludeClipRect", "win32kfull.sys", "NtGdiExcludeClipRect", 0x1AEBF0U, false, "" },
    SyscallReferenceEntry{ 0x1092U, 5U, 181U, true, "NtGdiCreateDIBSection", "win32kfull.sys", "NtGdiCreateDIBSection", 0x269200U, false, "" },
    SyscallReferenceEntry{ 0x1093U, 0U, 499U, true, "NtGdiGetDCforBitmap", "win32kfull.sys", "NtGdiGetDCforBitmap", 0x1A9F20U, false, "" },
    SyscallReferenceEntry{ 0x1094U, 0U, 891U, true, "NtUserDestroyCursor", "win32kfull.sys", "NtUserDestroyCursor", 0x91BD0U, false, "" },
    SyscallReferenceEntry{ 0x1095U, 0U, 896U, true, "NtUserDestroyWindow", "win32kfull.sys", "NtUserDestroyWindow", 0x106C90U, false, "" },
    SyscallReferenceEntry{ 0x1096U, 7U, 182U, true, "NtGdiCreateDIBitmapInternal", "win32kfull.sys", "NtGdiCreateDIBitmapInternal", 0x46AF0U, false, "" },
    SyscallReferenceEntry{ 0x1097U, 0U, 1232U, true, "NtUserOpenWindowStation", "win32kfull.sys", "NtUserOpenWindowStation", 0x1CD9B0U, false, "" },
    SyscallReferenceEntry{ 0x1098U, 0U, 1365U, true, "NtUserSetCursorIconData", "win32kfull.sys", "NtUserSetCursorIconData", 0x2B3B50U, false, "" },
    SyscallReferenceEntry{ 0x1099U, 0U, 846U, true, "NtUserCloseDesktop", "win32kbase.sys", "NtUserCloseDesktop", 0x140900U, false, "" },
    SyscallReferenceEntry{ 0x109AU, 0U, 1229U, true, "NtUserOpenDesktop", "win32kfull.sys", "NtUserOpenDesktop", 0x17B6F0U, false, "" },
    SyscallReferenceEntry{ 0x109BU, 0U, 1420U, true, "NtUserSetProcessWindowStation", "win32kbase.sys", "NtUserSetProcessWindowStation", 0x170D50U, false, "" },
    SyscallReferenceEntry{ 0x109CU, 0U, 980U, true, "NtUserGetAtomName", "win32kfull.sys", "NtUserGetAtomName", 0x1B79C0U, false, "" },
    SyscallReferenceEntry{ 0x109DU, 7U, 453U, true, "NtGdiExtCreatePen", "win32kfull.sys", "NtGdiExtCreatePen", 0x19A770U, false, "" },
    SyscallReferenceEntry{ 0x109EU, 0U, 189U, true, "NtGdiCreatePaletteInternal", "win32kfull.sys", "NtGdiCreatePaletteInternal", 0x1E2BB0U, false, "" },
    SyscallReferenceEntry{ 0x109FU, 0U, 628U, true, "NtGdiSetBrushOrg", "win32kfull.sys", "NtGdiSetBrushOrg", 0xA9270U, false, "" },
    SyscallReferenceEntry{ 0x10A0U, 0U, 809U, true, "NtUserBuildNameList", "win32kfull.sys", "NtUserBuildNameList", 0x17C5E0U, false, "" },
    SyscallReferenceEntry{ 0x10A1U, 0U, 642U, true, "NtGdiSetPixel", "win32kfull.sys", "NtGdiSetPixel", 0x511E0U, false, "" },
    SyscallReferenceEntry{ 0x10A2U, 3U, 1269U, true, "NtUserRegisterClassExWOW", "win32kfull.sys", "NtUserRegisterClassExWOW", 0x12C860U, false, "" },
    SyscallReferenceEntry{ 0x10A3U, 0U, 190U, true, "NtGdiCreatePatternBrushInternal", "win32kfull.sys", "NtGdiCreatePatternBrushInternal", 0x1F2410U, false, "" },
    SyscallReferenceEntry{ 0x10A4U, 0U, 977U, true, "NtUserGetAncestor", "win32kfull.sys", "NtUserGetAncestor", 0x1741B0U, false, "" },
    SyscallReferenceEntry{ 0x10A5U, 0U, 528U, true, "NtGdiGetOutlineTextMetricsInternalW", "win32kfull.sys", "NtGdiGetOutlineTextMetricsInternalW", 0x187A70U, false, "" },
    SyscallReferenceEntry{ 0x10A6U, 0U, 624U, true, "NtGdiSetBitmapBits", "win32kfull.sys", "NtGdiSetBitmapBits", 0xE3890U, false, "" },
    SyscallReferenceEntry{ 0x10A7U, 0U, 847U, true, "NtUserCloseWindowStation", "win32kbase.sys", "NtUserCloseWindowStation", 0xE8F90U, false, "" },
    SyscallReferenceEntry{ 0x10A8U, 0U, 1016U, true, "NtUserGetDoubleClickTime", "win32kbase.sys", "NtUserGetDoubleClickTime", 0x1359B0U, false, "" },
    SyscallReferenceEntry{ 0x10A9U, 0U, 942U, true, "NtUserEnableScrollBar", "win32kfull.sys", "NtUserEnableScrollBar", 0x1EE8F0U, false, "" },
    SyscallReferenceEntry{ 0x10AAU, 0U, 196U, true, "NtGdiCreateSolidBrush", "win32kfull.sys", "NtGdiCreateSolidBrush", 0x1EBBC0U, false, "" },
    SyscallReferenceEntry{ 0x10ABU, 1U, 987U, true, "NtUserGetClassInfoEx", "win32kfull.sys", "NtUserGetClassInfoEx", 0x12C4F0U, false, "" },
    SyscallReferenceEntry{ 0x10ACU, 0U, 175U, true, "NtGdiCreateClientObj", "win32kfull.sys", "NtGdiCreateClientObj", 0x1EE7A0U, false, "" },
    SyscallReferenceEntry{ 0x10ADU, 0U, 1518U, true, "NtUserUnregisterClass", "win32kfull.sys", "NtUserUnregisterClass", 0x12E490U, false, "" },
    SyscallReferenceEntry{ 0x10AEU, 0U, 886U, true, "NtUserDeleteMenu", "win32kfull.sys", "NtUserDeleteMenu", 0x256040U, false, "" },
    SyscallReferenceEntry{ 0x10AFU, 0U, 598U, true, "NtGdiRectInRegion", "win32kbase.sys", "NtGdiRectInRegion", 0x58580U, false, "" },
    SyscallReferenceEntry{ 0x10B0U, 4U, 1335U, true, "NtUserScrollWindowEx", "win32kfull.sys", "NtUserScrollWindowEx", 0x21D1D0U, false, "" },
    SyscallReferenceEntry{ 0x10B1U, 0U, 534U, true, "NtGdiGetPixel", "win32kfull.sys", "NtGdiGetPixel", 0x96C30U, false, "" },
    SyscallReferenceEntry{ 0x10B2U, 0U, 1355U, true, "NtUserSetClassLong", "win32kfull.sys", "NtUserSetClassLong", 0xCF20U, false, "" },
    SyscallReferenceEntry{ 0x10B3U, 0U, 1053U, true, "NtUserGetMenuBarInfo", "win32kfull.sys", "NtUserGetMenuBarInfo", 0x256E00U, false, "" },
    SyscallReferenceEntry{ 0x10B4U, 0U, 523U, true, "NtGdiGetNearestPaletteIndex", "win32kfull.sys", "NtGdiGetNearestPaletteIndex", 0x1BAB60U, false, "" },
    SyscallReferenceEntry{ 0x10B5U, 2U, 490U, true, "NtGdiGetCharWidthW", "win32kfull.sys", "NtGdiGetCharWidthW", 0x187C40U, false, "" },
    SyscallReferenceEntry{ 0x10B6U, 0U, 1173U, true, "NtUserInvalidateRgn", "win32kfull.sys", "NtUserInvalidateRgn", 0x1D4F30U, false, "" },
    SyscallReferenceEntry{ 0x10B7U, 0U, 994U, true, "NtUserGetClipboardOwner", "win32kfull.sys", "NtUserGetClipboardOwner", 0x37A30U, false, "" },
    SyscallReferenceEntry{ 0x10B8U, 0U, 1463U, true, "NtUserSetWindowRgn", "win32kfull.sys", "NtUserSetWindowRgn", 0x10B10U, false, "" },
    SyscallReferenceEntry{ 0x10B9U, 1U, 803U, true, "NtUserBitBltSysBmp", "win32kfull.sys", "NtUserBitBltSysBmp", 0x21BF50U, false, "" },
    SyscallReferenceEntry{ 0x10BAU, 0U, 489U, true, "NtGdiGetCharWidthInfo", "win32kfull.sys", "NtGdiGetCharWidthInfo", 0x357980U, false, "" },
    SyscallReferenceEntry{ 0x10BBU, 0U, 1536U, true, "NtUserValidateRect", "win32kfull.sys", "NtUserValidateRect", 0x1C13B0U, false, "" },
    SyscallReferenceEntry{ 0x10BCU, 0U, 845U, true, "NtUserCloseClipboard", "win32kfull.sys", "NtUserCloseClipboard", 0x369E0U, false, "" },
    SyscallReferenceEntry{ 0x10BDU, 0U, 1228U, true, "NtUserOpenClipboard", "win32kfull.sys", "NtUserOpenClipboard", 0x258020U, false, "" },
    SyscallReferenceEntry{ 0x10BEU, 0U, 1358U, true, "NtUserSetClipboardData", "win32kfull.sys", "NtUserSetClipboardData", 0x258FD0U, false, "" },
    SyscallReferenceEntry{ 0x10BFU, 0U, 933U, true, "NtUserEnableMenuItem", "win32kfull.sys", "NtUserEnableMenuItem", 0x256270U, false, "" },
    SyscallReferenceEntry{ 0x10C0U, 0U, 793U, true, "NtUserAlterWindowStyle", "win32kfull.sys", "NtUserAlterWindowStyle", 0x212210U, false, "" },
    SyscallReferenceEntry{ 0x10C1U, 0U, 469U, true, "NtGdiFillRgn", "win32kfull.sys", "NtGdiFillRgn", 0x1DF1A0U, false, "" },
    SyscallReferenceEntry{ 0x10C2U, 0U, 1128U, true, "NtUserGetWindowPlacement", "win32kfull.sys", "NtUserGetWindowPlacement", 0x208580U, false, "" },
    SyscallReferenceEntry{ 0x10C3U, 0U, 576U, true, "NtGdiModifyWorldTransform", "win32kfull.sys", "NtGdiModifyWorldTransform", 0x1930C0U, false, "" },
    SyscallReferenceEntry{ 0x10C4U, 1U, 510U, true, "NtGdiGetFontData", "win32kfull.sys", "NtGdiGetFontData", 0x184B30U, false, "" },
    SyscallReferenceEntry{ 0x10C5U, 0U, 1063U, true, "NtUserGetOpenClipboardWindow", "win32kfull.sys", "NtUserGetOpenClipboardWindow", 0x363C0U, false, "" },
    SyscallReferenceEntry{ 0x10C6U, 0U, 1443U, true, "NtUserSetThreadState", "win32kfull.sys", "NtUserSetThreadState", 0x208680U, false, "" },
    SyscallReferenceEntry{ 0x10C7U, 5U, 581U, true, "NtGdiOpenDCW", "win32kbase.sys", "NtGdiOpenDCW", 0x588C0U, false, "" },
    SyscallReferenceEntry{ 0x10C8U, 0U, 1506U, true, "NtUserTrackMouseEvent", "win32kfull.sys", "NtUserTrackMouseEvent", 0x1A71C0U, false, "" },
    SyscallReferenceEntry{ 0x10C9U, 0U, 553U, true, "NtGdiGetTransform", "win32kfull.sys", "NtGdiGetTransform", 0x150C60U, false, "" },
    SyscallReferenceEntry{ 0x10CAU, 0U, 894U, true, "NtUserDestroyMenu", "win32kfull.sys", "NtUserDestroyMenu", 0x256180U, false, "" },
    SyscallReferenceEntry{ 0x10CBU, 0U, 478U, true, "NtGdiGetBitmapBits", "win32kfull.sys", "NtGdiGetBitmapBits", 0x45260U, false, "" },
    SyscallReferenceEntry{ 0x10CCU, 0U, 852U, true, "NtUserConsoleControl", "win32kfull.sys", "NtUserConsoleControl", 0x1BCDB0U, false, "" },
    SyscallReferenceEntry{ 0x10CDU, 0U, 1342U, true, "NtUserSetActiveWindow", "win32kfull.sys", "NtUserSetActiveWindow", 0x1F6860U, false, "" },
    SyscallReferenceEntry{ 0x10CEU, 0U, 1390U, true, "NtUserSetInformationThread", "win32kfull.sys", "NtUserSetInformationThread", 0x38620U, false, "" },
    SyscallReferenceEntry{ 0x10CFU, 0U, 1461U, true, "NtUserSetWindowPlacement", "win32kfull.sys", "NtUserSetWindowPlacement", 0x104F30U, false, "" },
    SyscallReferenceEntry{ 0x10D0U, 0U, 999U, true, "NtUserGetControlColor", "win32kfull.sys", "NtUserGetControlColor", 0x214090U, false, "" },
    SyscallReferenceEntry{ 0x10D1U, 0U, 638U, true, "NtGdiSetMetaRgn", "win32kfull.sys", "NtGdiSetMetaRgn", 0x1D5E00U, false, "" },
    SyscallReferenceEntry{ 0x10D2U, 0U, 639U, true, "NtGdiSetMiterLimit", "win32kfull.sys", "NtGdiSetMiterLimit", 0x1EAAB0U, false, "" },
    SyscallReferenceEntry{ 0x10D3U, 1U, 649U, true, "NtGdiSetVirtualResolution", "win32kfull.sys", "NtGdiSetVirtualResolution", 0x1FB290U, false, "" },
    SyscallReferenceEntry{ 0x10D4U, 0U, 538U, true, "NtGdiGetRasterizerCaps", "win32kfull.sys", "NtGdiGetRasterizerCaps", 0x3588B0U, false, "" },
    SyscallReferenceEntry{ 0x10D5U, 0U, 1468U, true, "NtUserSetWindowWord", "win32kfull.sys", "NtUserSetWindowWord", 0x210970U, false, "" },
    SyscallReferenceEntry{ 0x10D6U, 0U, 992U, true, "NtUserGetClipboardFormatName", "win32kfull.sys", "NtUserGetClipboardFormatName", 0x1C2650U, false, "" },
    SyscallReferenceEntry{ 0x10D7U, 2U, 1260U, true, "NtUserRealInternalGetMessage", "win32kfull.sys", "NtUserRealInternalGetMessage", 0x395A0U, false, "" },
    SyscallReferenceEntry{ 0x10D8U, 0U, 867U, true, "NtUserCreateLocalMemHandle", "win32kfull.sys", "NtUserCreateLocalMemHandle", 0x1DD620U, false, "" },
    SyscallReferenceEntry{ 0x10D9U, 0U, 797U, true, "NtUserAttachThreadInput", "win32kfull.sys", "NtUserAttachThreadInput", 0x1EF6C0U, false, "" },
    SyscallReferenceEntry{ 0x10DAU, 0U, 184U, true, "NtGdiCreateHalftonePalette", "win32kfull.sys", "NtGdiCreateHalftonePalette", 0x1EF280U, false, "" },
    SyscallReferenceEntry{ 0x10DBU, 2U, 1234U, true, "NtUserPaintMenuBar", "win32kfull.sys", "NtUserPaintMenuBar", 0x258800U, false, "" },
    SyscallReferenceEntry{ 0x10DCU, 0U, 1396U, true, "NtUserSetKeyboardState", "win32kbase.sys", "NtUserSetKeyboardState", 0x191600U, false, "" },
    SyscallReferenceEntry{ 0x10DDU, 0U, 168U, true, "NtGdiCombineTransform", "win32kfull.sys", "NtGdiCombineTransform", 0x1C4AD0U, false, "" },
    SyscallReferenceEntry{ 0x10DEU, 0U, 858U, true, "NtUserCreateAcceleratorTable", "win32kfull.sys", "NtUserCreateAcceleratorTable", 0x1F0110U, false, "" },
    SyscallReferenceEntry{ 0x10DFU, 0U, 1003U, true, "NtUserGetCursorFrameInfo", "win32kfull.sys", "NtUserGetCursorFrameInfo", 0x1B9F60U, false, "" },
    SyscallReferenceEntry{ 0x10E0U, 0U, 984U, true, "NtUserGetCaretBlinkTime", "win32kfull.sys", "NtUserGetCaretBlinkTime", 0x18F110U, false, "" },
    SyscallReferenceEntry{ 0x10E1U, 0U, 596U, true, "NtGdiQueryFontAssocInfo", "win32kfull.sys", "NtGdiQueryFontAssocInfo", 0x32F480U, false, "" },
    SyscallReferenceEntry{ 0x10E2U, 0U, 1247U, true, "NtUserProcessConnect", "win32kfull.sys", "NtUserProcessConnect", 0x307C0U, false, "" },
    SyscallReferenceEntry{ 0x10E3U, 0U, 961U, true, "NtUserEnumDisplayDevices", "win32kbase.sys", "NtUserEnumDisplayDevices", 0x311B0U, false, "" },
    SyscallReferenceEntry{ 0x10E4U, 0U, 930U, true, "NtUserEmptyClipboard", "win32kfull.sys", "NtUserEmptyClipboard", 0x1F6010U, false, "" },
    SyscallReferenceEntry{ 0x10E5U, 0U, 991U, true, "NtUserGetClipboardData", "win32kfull.sys", "NtUserGetClipboardData", 0x256660U, false, "" },
    SyscallReferenceEntry{ 0x10E6U, 0U, 1321U, true, "NtUserRemoveMenu", "win32kfull.sys", "NtUserRemoveMenu", 0x258CE0U, false, "" },
    SyscallReferenceEntry{ 0x10E7U, 0U, 626U, true, "NtGdiSetBoundsRect", "win32kfull.sys", "NtGdiSetBoundsRect", 0x18BAE0U, false, "" },
    SyscallReferenceEntry{ 0x10E8U, 0U, 479U, true, "NtGdiGetBitmapDimension", "win32kfull.sys", "NtGdiGetBitmapDimension", 0x1DA7C0U, false, "" },
    SyscallReferenceEntry{ 0x10E9U, 0U, 853U, true, "NtUserConvertMemHandle", "win32kfull.sys", "NtUserConvertMemHandle", 0x201CE0U, false, "" },
    SyscallReferenceEntry{ 0x10EAU, 0U, 888U, true, "NtUserDestroyAcceleratorTable", "win32kfull.sys", "NtUserDestroyAcceleratorTable", 0x20E470U, false, "" },
    SyscallReferenceEntry{ 0x10EBU, 0U, 1022U, true, "NtUserGetGUIThreadInfo", "win32kfull.sys", "NtUserGetGUIThreadInfo", 0x1A5D10U, false, "" },
    SyscallReferenceEntry{ 0x10ECU, 0U, 165U, true, "NtGdiCloseFigure", "win32kfull.sys", "NtGdiCloseFigure", 0x163EA0U, false, "" },
    SyscallReferenceEntry{ 0x10EDU, 0U, 1469U, true, "NtUserSetWindowsHookAW", "win32kfull.sys", "NtUserSetWindowsHookAW", 0x2B61B0U, false, "" },
    SyscallReferenceEntry{ 0x10EEU, 0U, 1403U, true, "NtUserSetMenuDefaultItem", "win32kfull.sys", "NtUserSetMenuDefaultItem", 0x259810U, false, "" },
    SyscallReferenceEntry{ 0x10EFU, 0U, 835U, true, "NtUserCheckMenuItem", "win32kfull.sys", "NtUserCheckMenuItem", 0x255650U, false, "" },
    SyscallReferenceEntry{ 0x10F0U, 4U, 1449U, true, "NtUserSetWinEventHook", "win32kfull.sys", "NtUserSetWinEventHook", 0x2B5900U, false, "" },
    SyscallReferenceEntry{ 0x10F1U, 0U, 1513U, true, "NtUserUnhookWinEvent", "win32kfull.sys", "NtUserUnhookWinEvent", 0x14E7A0U, false, "" },
    SyscallReferenceEntry{ 0x10F2U, 0U, 1199U, true, "NtUserLockWindowUpdate", "win32kfull.sys", "NtUserLockWindowUpdate", 0x1CC410U, false, "" },
    SyscallReferenceEntry{ 0x10F3U, 0U, 1434U, true, "NtUserSetSystemMenu", "win32kfull.sys", "NtUserSetSystemMenu", 0x259BA0U, false, "" },
    SyscallReferenceEntry{ 0x10F4U, 0U, 1502U, true, "NtUserThunkedMenuInfo", "win32kfull.sys", "NtUserThunkedMenuInfo", 0x259E30U, false, "" },
    SyscallReferenceEntry{ 0x10F5U, 0U, 155U, true, "NtGdiBeginPath", "win32kfull.sys", "NtGdiBeginPath", 0x161710U, false, "" },
    SyscallReferenceEntry{ 0x10F6U, 0U, 416U, true, "NtGdiEndPath", "win32kfull.sys", "NtGdiEndPath", 0x1BDE40U, false, "" },
    SyscallReferenceEntry{ 0x10F7U, 0U, 468U, true, "NtGdiFillPath", "win32kfull.sys", "NtGdiFillPath", 0x268EF0U, false, "" },
    SyscallReferenceEntry{ 0x10F8U, 1U, 879U, true, "NtUserDdeInitialize", "win32kfull.sys", "NtUserDdeInitialize", 0x197550U, false, "" },
    SyscallReferenceEntry{ 0x10F9U, 0U, 1218U, true, "NtUserModifyUserStartupInfoFlags", "win32kfull.sys", "NtUserModifyUserStartupInfoFlags", 0x2B0810U, false, "" },
    SyscallReferenceEntry{ 0x10FAU, 0U, 857U, true, "NtUserCountClipboardFormats", "win32kfull.sys", "NtUserCountClipboardFormats", 0x255770U, false, "" },
    SyscallReferenceEntry{ 0x10FBU, 1U, 140U, true, "NtGdiAddFontMemResourceEx", "win32kfull.sys", "NtGdiAddFontMemResourceEx", 0x14CA80U, false, "" },
    SyscallReferenceEntry{ 0x10FCU, 0U, 450U, true, "NtGdiEqualRgn", "win32kbase.sys", "NtGdiEqualRgn", 0x5DDA0U, false, "" },
    SyscallReferenceEntry{ 0x10FDU, 0U, 547U, true, "NtGdiGetSystemPaletteUse", "win32kfull.sys", "NtGdiGetSystemPaletteUse", 0x358970U, false, "" },
    SyscallReferenceEntry{ 0x10FEU, 0U, 601U, true, "NtGdiRemoveFontMemResourceEx", "win32kfull.sys", "NtGdiRemoveFontMemResourceEx", 0x22B0C0U, false, "" },
    SyscallReferenceEntry{ 0x10FFU, 0U, 963U, true, "NtUserEnumDisplaySettings", "win32kbase.sys", "NtUserEnumDisplaySettings", 0x190580U, false, "" },
    SyscallReferenceEntry{ 0x1100U, 0U, 1233U, true, "NtUserPaintDesktop", "win32kfull.sys", "NtUserPaintDesktop", 0x2B0C70U, false, "" },
    SyscallReferenceEntry{ 0x1101U, 4U, 455U, true, "NtGdiExtEscape", "win32kfull.sys", "NtGdiExtEscape", 0x2696C0U, false, "" },
    SyscallReferenceEntry{ 0x1102U, 0U, 625U, true, "NtGdiSetBitmapDimension", "win32kfull.sys", "NtGdiSetBitmapDimension", 0x1F81E0U, false, "" },
    SyscallReferenceEntry{ 0x1103U, 0U, 632U, true, "NtGdiSetFontEnumeration", "win32kfull.sys", "NtGdiSetFontEnumeration", 0x32B2C0U, false, "" },
    SyscallReferenceEntry{ 0x1104U, 0U, 829U, true, "NtUserChangeClipboardChain", "win32kfull.sys", "NtUserChangeClipboardChain", 0x228FA0U, false, "" },
    SyscallReferenceEntry{ 0x1105U, 0U, 1359U, true, "NtUserSetClipboardViewer", "win32kfull.sys", "NtUserSetClipboardViewer", 0x2411D0U, false, "" },
    SyscallReferenceEntry{ 0x1106U, 0U, 1485U, true, "NtUserShowWindowAsync", "win32kfull.sys", "NtUserShowWindowAsync", 0xD8C00U, false, "" },
    SyscallReferenceEntry{ 0x1107U, 0U, 176U, true, "NtGdiCreateColorSpace", "win32kfull.sys", "NtGdiCreateColorSpace", 0x283FF0U, false, "" },
    SyscallReferenceEntry{ 0x1108U, 0U, 399U, true, "NtGdiDeleteColorSpace", "win32kfull.sys", "NtGdiDeleteColorSpace", 0x284050U, false, "" },
    SyscallReferenceEntry{ 0x1109U, 0U, 788U, true, "NtUserActivateKeyboardLayout", "win32kbase.sys", "NtUserActivateKeyboardLayout", 0x1D5BA0U, false, "" },
    SyscallReferenceEntry{ 0x110AU, 2U, 8U, true, "NtBindCompositionSurface", "dxgkrnl.sys", "NtBindCompositionSurface", 0x16910U, false, "" },
    SyscallReferenceEntry{ 0x110BU, 0U, 9U, true, "NtCloseCompositionInputSink", "win32kbase.sys", "NtCloseCompositionInputSink", 0x11EF90U, false, "" },
    SyscallReferenceEntry{ 0x110CU, 0U, 11U, true, "NtCompositionSetDropTarget", "win32kbase.sys", "NtCompositionSetDropTarget", 0xD3780U, false, "" },
    SyscallReferenceEntry{ 0x110DU, 0U, 12U, true, "NtCompositorNotifyExitWindows", "win32k.sys", "NtCompositorNotifyExitWindows", 0x243F0U, false, "" },
    SyscallReferenceEntry{ 0x110EU, 0U, 13U, true, "NtConfigureInputSpace", "win32kbase.sys", "NtConfigureInputSpace", 0x1D3990U, false, "" },
    SyscallReferenceEntry{ 0x110FU, 1U, 14U, true, "NtConfirmCompositionSurfaceIndependentFlipEntry", "dxgkrnl.sys", "NtConfirmCompositionSurfaceIndependentFlipEntry", 0xA23A0U, false, "" },
    SyscallReferenceEntry{ 0x1110U, 0U, 15U, true, "NtCreateCompositionInputSink", "win32kbase.sys", "NtCreateCompositionInputSink", 0xD6550U, false, "" },
    SyscallReferenceEntry{ 0x1111U, 0U, 16U, true, "NtCreateCompositionSurfaceHandle", "dxgkrnl.sys", "NtCreateCompositionSurfaceHandle", 0x2C200U, false, "" },
    SyscallReferenceEntry{ 0x1112U, 0U, 17U, true, "NtCreateImplicitCompositionInputSink", "win32kbase.sys", "NtCreateImplicitCompositionInputSink", 0xD50F0U, false, "" },
    SyscallReferenceEntry{ 0x1113U, 3U, 18U, true, "NtDCompositionAddCrossDeviceVisualChild", "win32kbase.sys", "NtDCompositionAddCrossDeviceVisualChild", 0xA00A0U, false, "" },
    SyscallReferenceEntry{ 0x1114U, 0U, 19U, true, "NtDCompositionBeginFrame", "win32kbase.sys", "NtDCompositionBeginFrame", 0xDF760U, false, "" },
    SyscallReferenceEntry{ 0x1115U, 0U, 20U, true, "NtDCompositionBoostCompositorClock", "win32kbase.sys", "NtDCompositionBoostCompositorClock", 0xE11D0U, false, "" },
    SyscallReferenceEntry{ 0x1116U, 4U, 21U, true, "NtDCompositionCommitChannel", "win32kbase.sys", "NtDCompositionCommitChannel", 0xA0FA0U, false, "" },
    SyscallReferenceEntry{ 0x1117U, 0U, 22U, true, "NtDCompositionCommitSynchronizationObject", "win32kbase.sys", "NtDCompositionCommitSynchronizationObject", 0x232D10U, false, "" },
    SyscallReferenceEntry{ 0x1118U, 0U, 23U, true, "NtDCompositionConfirmFrame", "win32kbase.sys", "NtDCompositionConfirmFrame", 0xDB030U, false, "" },
    SyscallReferenceEntry{ 0x1119U, 0U, 24U, true, "NtDCompositionConnectPipe", "win32kbase.sys", "NtDCompositionConnectPipe", 0x232E30U, false, "" },
    SyscallReferenceEntry{ 0x111AU, 0U, 25U, true, "NtDCompositionCreateAndBindSharedSection", "win32kbase.sys", "NtDCompositionCreateAndBindSharedSection", 0xA1C40U, false, "" },
    SyscallReferenceEntry{ 0x111BU, 1U, 26U, true, "NtDCompositionCreateBufferCollection", "win32kbase.sys", "NtDCompositionCreateBufferCollection", 0x232E40U, false, "" },
    SyscallReferenceEntry{ 0x111CU, 0U, 27U, true, "NtDCompositionCreateChannel", "win32kbase.sys", "NtDCompositionCreateChannel", 0x2330A0U, false, "" },
    SyscallReferenceEntry{ 0x111DU, 0U, 28U, true, "NtDCompositionCreateConnection", "win32kbase.sys", "NtDCompositionCreateConnection", 0x233190U, false, "" },
    SyscallReferenceEntry{ 0x111EU, 0U, 29U, true, "NtDCompositionCreateSharedResourceHandle", "win32kbase.sys", "NtDCompositionCreateSharedResourceHandle", 0x19CA50U, false, "" },
    SyscallReferenceEntry{ 0x111FU, 0U, 30U, true, "NtDCompositionCreateSynchronizationObject", "win32kbase.sys", "NtDCompositionCreateSynchronizationObject", 0x233210U, false, "" },
    SyscallReferenceEntry{ 0x1120U, 0U, 31U, true, "NtDCompositionDestroyChannel", "win32kbase.sys", "NtDCompositionDestroyChannel", 0xE12C0U, false, "" },
    SyscallReferenceEntry{ 0x1121U, 0U, 32U, true, "NtDCompositionDestroyConnection", "win32kbase.sys", "NtDCompositionDestroyConnection", 0x233330U, false, "" },
    SyscallReferenceEntry{ 0x1122U, 0U, 33U, true, "NtDCompositionDuplicateHandleToProcess", "win32kbase.sys", "NtDCompositionDuplicateHandleToProcess", 0x233350U, false, "" },
    SyscallReferenceEntry{ 0x1123U, 0U, 34U, true, "NtDCompositionDuplicateSwapchainHandleToDwm", "win32kbase.sys", "NtDCompositionDuplicateSwapchainHandleToDwm", 0x2336A0U, false, "" },
    SyscallReferenceEntry{ 0x1124U, 0U, 35U, true, "NtDCompositionEnableMMCSS", "win32kbase.sys", "NtDCompositionEnableMMCSS", 0xE10E0U, false, "" },
    SyscallReferenceEntry{ 0x1125U, 0U, 36U, true, "NtDCompositionGetBatchId", "win32kbase.sys", "NtDCompositionGetBatchId", 0x84890U, false, "" },
    SyscallReferenceEntry{ 0x1126U, 0U, 37U, true, "NtDCompositionGetChannels", "win32kbase.sys", "NtDCompositionGetChannels", 0x232E30U, false, "" },
    SyscallReferenceEntry{ 0x1127U, 0U, 38U, true, "NtDCompositionGetConnectionBatch", "win32kbase.sys", "NtDCompositionGetConnectionBatch", 0xDB750U, false, "" },
    SyscallReferenceEntry{ 0x1128U, 0U, 39U, true, "NtDCompositionGetDeletedResources", "win32kbase.sys", "NtDCompositionGetDeletedResources", 0xA1D00U, false, "" },
    SyscallReferenceEntry{ 0x1129U, 0U, 40U, true, "NtDCompositionGetFrameId", "win32kbase.sys", "NtDCompositionGetFrameId", 0x136520U, false, "" },
    SyscallReferenceEntry{ 0x112AU, 0U, 41U, true, "NtDCompositionGetFrameIdFromBatchId", "win32kbase.sys", "NtDCompositionGetFrameIdFromBatchId", 0xA1690U, false, "" },
    SyscallReferenceEntry{ 0x112BU, 0U, 42U, true, "NtDCompositionGetFrameLegacyTokens", "win32kbase.sys", "NtDCompositionGetFrameLegacyTokens", 0xE87B0U, false, "" },
    SyscallReferenceEntry{ 0x112CU, 0U, 43U, true, "NtDCompositionGetFrameStatistics", "win32kbase.sys", "NtDCompositionGetFrameStatistics", 0x83CA0U, false, "" },
    SyscallReferenceEntry{ 0x112DU, 0U, 44U, true, "NtDCompositionGetFrameSurfaceUpdates", "win32kbase.sys", "NtDCompositionGetFrameSurfaceUpdates", 0xE9520U, false, "" },
    SyscallReferenceEntry{ 0x112EU, 1U, 46U, true, "NtDCompositionGetStatistics", "win32kbase.sys", "NtDCompositionGetStatistics", 0x83080U, false, "" },
    SyscallReferenceEntry{ 0x112FU, 0U, 47U, true, "NtDCompositionGetTargetStatistics", "win32kbase.sys", "NtDCompositionGetTargetStatistics", 0x833F0U, false, "" },
    SyscallReferenceEntry{ 0x1130U, 0U, 48U, true, "NtDCompositionNotifySuperWetInkWork", "win32kbase.sys", "NtDCompositionNotifySuperWetInkWork", 0x2336B0U, false, "" },
    SyscallReferenceEntry{ 0x1131U, 0U, 49U, true, "NtDCompositionProcessChannelBatchBuffer", "win32kbase.sys", "NtDCompositionProcessChannelBatchBuffer", 0xA22B0U, false, "" },
    SyscallReferenceEntry{ 0x1132U, 5U, 50U, true, "NtDCompositionRegisterThumbnailVisual", "win32kbase.sys", "NtDCompositionRegisterThumbnailVisual", 0xE1E90U, false, "" },
    SyscallReferenceEntry{ 0x1133U, 0U, 51U, true, "NtDCompositionRegisterVirtualDesktopVisual", "win32kbase.sys", "NtDCompositionRegisterVirtualDesktopVisual", 0xE3690U, false, "" },
    SyscallReferenceEntry{ 0x1134U, 0U, 52U, true, "NtDCompositionReleaseAllResources", "win32kbase.sys", "NtDCompositionReleaseAllResources", 0xA0F00U, false, "" },
    SyscallReferenceEntry{ 0x1135U, 0U, 53U, true, "NtDCompositionRemoveCrossDeviceVisualChild", "win32kbase.sys", "NtDCompositionRemoveCrossDeviceVisualChild", 0x9FB00U, false, "" },
    SyscallReferenceEntry{ 0x1136U, 0U, 54U, true, "NtDCompositionSendDwmLpcMessage", "win32kbase.sys", "NtDCompositionSendDwmLpcMessage", 0x233750U, false, "" },
    SyscallReferenceEntry{ 0x1137U, 0U, 55U, true, "NtDCompositionSetBlurredWallpaperSurface", "win32kbase.sys", "NtDCompositionSetBlurredWallpaperSurface", 0xE38C0U, false, "" },
    SyscallReferenceEntry{ 0x1138U, 0U, 56U, true, "NtDCompositionSetChannelCommitCompletionEvent", "win32kbase.sys", "NtDCompositionSetChannelCommitCompletionEvent", 0xA0C90U, false, "" },
    SyscallReferenceEntry{ 0x1139U, 0U, 57U, true, "NtDCompositionSetChannelConnectionId", "win32kbase.sys", "NtDCompositionSetChannelConnectionId", 0xA15F0U, false, "" },
    SyscallReferenceEntry{ 0x113AU, 0U, 58U, true, "NtDCompositionSetChildRootVisual", "win32kbase.sys", "NtDCompositionSetChildRootVisual", 0x233BE0U, false, "" },
    SyscallReferenceEntry{ 0x113BU, 0U, 59U, true, "NtDCompositionSetDebugCounter", "win32kbase.sys", "NtDCompositionSetDebugCounter", 0x2336A0U, false, "" },
    SyscallReferenceEntry{ 0x113CU, 0U, 61U, true, "NtDCompositionSuspendAnimations", "win32kbase.sys", "NtDCompositionSuspendAnimations", 0x2336A0U, false, "" },
    SyscallReferenceEntry{ 0x113DU, 0U, 62U, true, "NtDCompositionSyncWait", "win32kbase.sys", "NtDCompositionSyncWait", 0xE21D0U, false, "" },
    SyscallReferenceEntry{ 0x113EU, 0U, 63U, true, "NtDCompositionSynchronize", "win32kbase.sys", "NtDCompositionSynchronize", 0xA2040U, false, "" },
    SyscallReferenceEntry{ 0x113FU, 0U, 64U, true, "NtDCompositionTelemetrySetApplicationId", "win32kbase.sys", "NtDCompositionTelemetrySetApplicationId", 0xA1990U, false, "" },
    SyscallReferenceEntry{ 0x1140U, 0U, 65U, true, "NtDCompositionUpdatePointerCapture", "win32kbase.sys", "NtDCompositionUpdatePointerCapture", 0x16BBC0U, false, "" },
    SyscallReferenceEntry{ 0x1141U, 0U, 66U, true, "NtDCompositionWaitForChannel", "win32kbase.sys", "NtDCompositionWaitForChannel", 0xA17B0U, false, "" },
    SyscallReferenceEntry{ 0x1142U, 0U, 67U, true, "NtDCompositionWaitForCompositorClock", "win32kbase.sys", "NtDCompositionWaitForCompositorClock", 0x83590U, false, "" },
    SyscallReferenceEntry{ 0x1143U, 4U, 68U, true, "NtDesktopCaptureBits", "win32kbase.sys", "NtDesktopCaptureBits", 0x233CF0U, false, "" },
    SyscallReferenceEntry{ 0x1144U, 0U, 69U, true, "NtDuplicateCompositionInputSink", "win32kbase.sys", "NtDuplicateCompositionInputSink", 0x24B0B0U, false, "" },
    SyscallReferenceEntry{ 0x1145U, 0U, 70U, true, "NtDxgkAcquireExclusiveEngineAccess", "dxgkrnl.sys", "NtDxgkAcquireExclusiveEngineAccess", 0x1B4FA0U, false, "" },
    SyscallReferenceEntry{ 0x1146U, 0U, 71U, true, "NtDxgkCancelPresents", "dxgkrnl.sys", "NtDxgkCancelPresents", 0x3E8BA0U, false, "" },
    SyscallReferenceEntry{ 0x1147U, 0U, 72U, true, "NtDxgkCheckEngineAccess", "dxgkrnl.sys", "NtDxgkCheckEngineAccess", 0x1B51A0U, false, "" },
    SyscallReferenceEntry{ 0x1148U, 0U, 73U, true, "NtDxgkCheckSinglePlaneForMultiPlaneOverlaySupport", "dxgkrnl.sys", "DxgkCheckSinglePlaneForMultiPlaneOverlaySupport", 0x3F89A0U, false, "" },
    SyscallReferenceEntry{ 0x1149U, 0U, 74U, true, "NtDxgkConnectDoorbell", "dxgkrnl.sys", "NtDxgkConnectDoorbell", 0x1FB8F0U, false, "" },
    SyscallReferenceEntry{ 0x114AU, 0U, 75U, true, "NtDxgkCreateDoorbell", "dxgkrnl.sys", "NtDxgkCreateDoorbell", 0x1FB910U, false, "" },
    SyscallReferenceEntry{ 0x114BU, 0U, 76U, true, "NtDxgkCreateNativeFence", "dxgkrnl.sys", "NtDxgkCreateNativeFence", 0x216940U, false, "" },
    SyscallReferenceEntry{ 0x114CU, 0U, 77U, true, "NtDxgkCreateTrackedWorkload", "dxgkrnl.sys", "NtDxgkCreateTrackedWorkload", 0x221A10U, false, "" },
    SyscallReferenceEntry{ 0x114DU, 0U, 78U, true, "NtDxgkDDisplayEnum2", "dxgkrnl.sys", "DxgkDDisplayEnum2", 0x1E17D0U, false, "" },
    SyscallReferenceEntry{ 0x114EU, 0U, 79U, true, "NtDxgkDestroyDoorbell", "dxgkrnl.sys", "NtDxgkDestroyDoorbell", 0x1FB930U, false, "" },
    SyscallReferenceEntry{ 0x114FU, 0U, 80U, true, "NtDxgkDestroyTrackedWorkload", "dxgkrnl.sys", "NtDxgkDestroyTrackedWorkload", 0x221BE0U, false, "" },
    SyscallReferenceEntry{ 0x1150U, 0U, 81U, true, "NtDxgkDisableProcessDebugBlobCollection", "dxgkrnl.sys", "NtDxgkDisableProcessDebugBlobCollection", 0x1B53B0U, false, "" },
    SyscallReferenceEntry{ 0x1151U, 0U, 82U, true, "NtDxgkDispMgrOperation", "dxgkrnl.sys", "DxgkDispMgrOperation", 0x4161B0U, false, "" },
    SyscallReferenceEntry{ 0x1152U, 0U, 83U, true, "NtDxgkDisplayMuxSwitchExecute", "dxgkrnl.sys", "NtDxgkDisplayMuxSwitchExecute", 0x1C78B0U, false, "" },
    SyscallReferenceEntry{ 0x1153U, 0U, 84U, true, "NtDxgkDisplayMuxSwitchFinish", "dxgkrnl.sys", "NtDxgkDisplayMuxSwitchFinish", 0x1C7AB0U, false, "" },
    SyscallReferenceEntry{ 0x1154U, 0U, 85U, true, "NtDxgkDisplayMuxSwitchPrepare", "dxgkrnl.sys", "NtDxgkDisplayMuxSwitchPrepare", 0x1C7C80U, false, "" },
    SyscallReferenceEntry{ 0x1155U, 0U, 86U, true, "NtDxgkDisplayPortOperation", "dxgkrnl.sys", "NtDxgkDisplayPortOperation", 0x71D80U, false, "" },
    SyscallReferenceEntry{ 0x1156U, 0U, 87U, true, "NtDxgkDuplicateHandle", "dxgkrnl.sys", "NtDxgkDuplicateHandle", 0x2040A0U, false, "" },
    SyscallReferenceEntry{ 0x1157U, 0U, 88U, true, "NtDxgkEnableProcessDebugBlobCollection", "dxgkrnl.sys", "NtDxgkEnableProcessDebugBlobCollection", 0x1B54E0U, false, "" },
    SyscallReferenceEntry{ 0x1158U, 0U, 89U, true, "NtDxgkEnumAdapters3", "dxgkrnl.sys", "NtDxgkEnumAdapters3", 0x381360U, false, "" },
    SyscallReferenceEntry{ 0x1159U, 0U, 90U, true, "NtDxgkEnumProcesses", "dxgkrnl.sys", "NtDxgkEnumProcesses", 0x3CE750U, false, "" },
    SyscallReferenceEntry{ 0x115AU, 0U, 91U, true, "NtDxgkGetAvailableTrackedWorkloadIndex", "dxgkrnl.sys", "NtDxgkGetAvailableTrackedWorkloadIndex", 0x222000U, false, "" },
    SyscallReferenceEntry{ 0x115BU, 0U, 92U, true, "NtDxgkGetContextQos", "dxgkrnl.sys", "NtDxgkGetContextQos", 0x1B5620U, false, "" },
    SyscallReferenceEntry{ 0x115CU, 0U, 93U, true, "NtDxgkGetNativeFenceLogDetail", "dxgkrnl.sys", "NtDxgkGetNativeFenceLogDetail", 0x1FB950U, false, "" },
    SyscallReferenceEntry{ 0x115DU, 0U, 94U, true, "NtDxgkGetProcessList", "dxgkrnl.sys", "NtDxgkGetProcessList", 0x1C7EC0U, false, "" },
    SyscallReferenceEntry{ 0x115EU, 0U, 95U, true, "NtDxgkGetProperties", "dxgkrnl.sys", "NtDxgkGetProperties", 0x2A9170U, false, "" },
    SyscallReferenceEntry{ 0x115FU, 0U, 96U, true, "NtDxgkGetTrackedWorkloadStatistics", "dxgkrnl.sys", "NtDxgkGetTrackedWorkloadStatistics", 0x222350U, false, "" },
    SyscallReferenceEntry{ 0x1160U, 0U, 97U, true, "NtDxgkIsFeatureEnabled", "dxgkrnl.sys", "NtDxgkIsFeatureEnabled", 0x43B560U, false, "" },
    SyscallReferenceEntry{ 0x1161U, 0U, 98U, true, "NtDxgkMapProcessDebugBlob", "dxgkrnl.sys", "NtDxgkMapProcessDebugBlob", 0x1B5A70U, false, "" },
    SyscallReferenceEntry{ 0x1162U, 0U, 99U, true, "NtDxgkNotifyWorkSubmission", "dxgkrnl.sys", "NtDxgkNotifyWorkSubmission", 0x1FB970U, false, "" },
    SyscallReferenceEntry{ 0x1163U, 0U, 100U, true, "NtDxgkOpenNativeFenceFromNtHandle", "dxgkrnl.sys", "NtDxgkOpenNativeFenceFromNtHandle", 0x2043A0U, false, "" },
    SyscallReferenceEntry{ 0x1164U, 0U, 101U, true, "NtDxgkOutputDuplPresentToHwQueue", "dxgkrnl.sys", "NtDxgkOutputDuplPresentToHwQueue", 0x33F230U, false, "" },
    SyscallReferenceEntry{ 0x1165U, 0U, 102U, true, "NtDxgkPinResources", "dxgkrnl.sys", "NtDxgkPinResources", 0x3541B0U, false, "" },
    SyscallReferenceEntry{ 0x1166U, 0U, 103U, true, "NtDxgkRegisterVailProcess", "dxgkrnl.sys", "NtDxgkRegisterVailProcess", 0x226EB0U, false, "" },
    SyscallReferenceEntry{ 0x1167U, 0U, 104U, true, "NtDxgkResetTrackedWorkloadStatistics", "dxgkrnl.sys", "NtDxgkResetTrackedWorkloadStatistics", 0x222680U, false, "" },
    SyscallReferenceEntry{ 0x1168U, 0U, 105U, true, "NtDxgkSetContextQosOverride", "dxgkrnl.sys", "NtDxgkSetContextQosOverride", 0x1B5CE0U, false, "" },
    SyscallReferenceEntry{ 0x1169U, 0U, 106U, true, "NtDxgkSetProperties", "dxgkrnl.sys", "NtDxgkSetProperties", 0x2A7F10U, false, "" },
    SyscallReferenceEntry{ 0x116AU, 0U, 107U, true, "NtDxgkSubmitPresentBltToHwQueue", "dxgkrnl.sys", "DxgkSubmitPresentBltToHwQueue", 0x1D54B0U, true, "DxgkDestroyHwContext" },
    SyscallReferenceEntry{ 0x116BU, 0U, 108U, true, "NtDxgkSubmitPresentToHwQueue", "dxgkrnl.sys", "DxgkSubmitPresentToHwQueue", 0x3B3D70U, false, "" },
    SyscallReferenceEntry{ 0x116CU, 0U, 109U, true, "NtDxgkUnmapProcessDebugBlob", "dxgkrnl.sys", "NtDxgkUnmapProcessDebugBlob", 0x1B6110U, false, "" },
    SyscallReferenceEntry{ 0x116DU, 0U, 110U, true, "NtDxgkUnpinResources", "dxgkrnl.sys", "NtDxgkUnpinResources", 0x3CD1B0U, false, "" },
    SyscallReferenceEntry{ 0x116EU, 0U, 111U, true, "NtDxgkUpdateTrackedWorkload", "dxgkrnl.sys", "NtDxgkUpdateTrackedWorkload", 0x222880U, false, "" },
    SyscallReferenceEntry{ 0x116FU, 0U, 112U, true, "NtDxgkVailConnect", "dxgkrnl.sys", "NtDxgkVailConnect", 0x227290U, false, "" },
    SyscallReferenceEntry{ 0x1170U, 0U, 113U, true, "NtDxgkVailDisconnect", "dxgkrnl.sys", "NtDxgkVailDisconnect", 0x227820U, false, "" },
    SyscallReferenceEntry{ 0x1171U, 0U, 114U, true, "NtDxgkVailPromoteCompositionSurface", "dxgkrnl.sys", "NtDxgkVailPromoteCompositionSurface", 0x227C30U, false, "" },
    SyscallReferenceEntry{ 0x1172U, 0U, 115U, true, "NtEnableOneCoreTransformMode", "win32kbase.sys", "NtEnableOneCoreTransformMode", 0x1D3CE0U, false, "" },
    SyscallReferenceEntry{ 0x1173U, 0U, 116U, true, "NtFlipObjectAddContent", "dxgkrnl.sys", "NtFlipObjectAddContent", 0x59430U, false, "" },
    SyscallReferenceEntry{ 0x1174U, 2U, 117U, true, "NtFlipObjectAddPoolBuffer", "dxgkrnl.sys", "NtFlipObjectAddPoolBuffer", 0x53770U, false, "" },
    SyscallReferenceEntry{ 0x1175U, 1U, 118U, true, "NtFlipObjectConsumerAcquirePresent", "dxgkrnl.sys", "NtFlipObjectConsumerAcquirePresent", 0x62B70U, false, "" },
    SyscallReferenceEntry{ 0x1176U, 0U, 119U, true, "NtFlipObjectConsumerAdjustUsageReference", "dxgkrnl.sys", "NtFlipObjectConsumerAdjustUsageReference", 0xA3DB0U, false, "" },
    SyscallReferenceEntry{ 0x1177U, 0U, 120U, true, "NtFlipObjectConsumerBeginProcessPresent", "dxgkrnl.sys", "NtFlipObjectConsumerBeginProcessPresent", 0x217B0U, false, "" },
    SyscallReferenceEntry{ 0x1178U, 0U, 121U, true, "NtFlipObjectConsumerEndProcessPresent", "dxgkrnl.sys", "NtFlipObjectConsumerEndProcessPresent", 0x21FB0U, false, "" },
    SyscallReferenceEntry{ 0x1179U, 0U, 122U, true, "NtFlipObjectConsumerPostMessage", "dxgkrnl.sys", "NtFlipObjectConsumerPostMessage", 0x523D0U, false, "" },
    SyscallReferenceEntry{ 0x117AU, 0U, 123U, true, "NtFlipObjectConsumerQueryBufferInfo", "dxgkrnl.sys", "NtFlipObjectConsumerQueryBufferInfo", 0x60C90U, false, "" },
    SyscallReferenceEntry{ 0x117BU, 0U, 124U, true, "NtFlipObjectCreate", "dxgkrnl.sys", "NtFlipObjectCreate", 0xA3EA0U, false, "" },
    SyscallReferenceEntry{ 0x117CU, 0U, 125U, true, "NtFlipObjectDisconnectEndpoint", "dxgkrnl.sys", "NtFlipObjectDisconnectEndpoint", 0x590E0U, false, "" },
    SyscallReferenceEntry{ 0x117DU, 0U, 126U, true, "NtFlipObjectEnablePresentStatisticsType", "dxgkrnl.sys", "NtFlipObjectEnablePresentStatisticsType", 0xA3F70U, false, "" },
    SyscallReferenceEntry{ 0x117EU, 0U, 127U, true, "NtFlipObjectOpen", "dxgkrnl.sys", "NtFlipObjectOpen", 0x56AC0U, false, "" },
    SyscallReferenceEntry{ 0x117FU, 0U, 128U, true, "NtFlipObjectPresentCancel", "dxgkrnl.sys", "NtFlipObjectPresentCancel", 0xA4040U, false, "" },
    SyscallReferenceEntry{ 0x1180U, 0U, 129U, true, "NtFlipObjectQueryBufferAvailableEvent", "dxgkrnl.sys", "NtFlipObjectQueryBufferAvailableEvent", 0x576E0U, false, "" },
    SyscallReferenceEntry{ 0x1181U, 0U, 130U, true, "NtFlipObjectQueryEndpointConnected", "dxgkrnl.sys", "NtFlipObjectQueryEndpointConnected", 0x1D990U, false, "" },
    SyscallReferenceEntry{ 0x1182U, 0U, 131U, true, "NtFlipObjectQueryLostEvent", "dxgkrnl.sys", "NtFlipObjectQueryLostEvent", 0xA4130U, false, "" },
    SyscallReferenceEntry{ 0x1183U, 0U, 132U, true, "NtFlipObjectQueryNextMessageToProducer", "dxgkrnl.sys", "NtFlipObjectQueryNextMessageToProducer", 0x1EE50U, false, "" },
    SyscallReferenceEntry{ 0x1184U, 0U, 133U, true, "NtFlipObjectReadNextMessageToProducer", "dxgkrnl.sys", "NtFlipObjectReadNextMessageToProducer", 0x1E630U, false, "" },
    SyscallReferenceEntry{ 0x1185U, 0U, 134U, true, "NtFlipObjectRemoveContent", "dxgkrnl.sys", "NtFlipObjectRemoveContent", 0x5A6B0U, false, "" },
    SyscallReferenceEntry{ 0x1186U, 0U, 135U, true, "NtFlipObjectRemovePoolBuffer", "dxgkrnl.sys", "NtFlipObjectRemovePoolBuffer", 0xA4260U, false, "" },
    SyscallReferenceEntry{ 0x1187U, 1U, 136U, true, "NtFlipObjectSetContent", "dxgkrnl.sys", "NtFlipObjectSetContent", 0x1E790U, false, "" },
    SyscallReferenceEntry{ 0x1188U, 0U, 137U, true, "NtGdiAbortDoc", "win32kfull.sys", "NtGdiAbortDoc", 0x3472B0U, false, "" },
    SyscallReferenceEntry{ 0x1189U, 0U, 138U, true, "NtGdiAbortPath", "win32kfull.sys", "NtGdiAbortPath", 0x357140U, false, "" },
    SyscallReferenceEntry{ 0x118AU, 0U, 139U, true, "NtGdiAddEmbFontToDC", "win32kfull.sys", "NtGdiAddEmbFontToDC", 0x347310U, false, "" },
    SyscallReferenceEntry{ 0x118BU, 2U, 141U, true, "NtGdiAddFontResourceW", "win32kfull.sys", "NtGdiAddFontResourceW", 0x115040U, false, "" },
    SyscallReferenceEntry{ 0x118CU, 0U, 142U, true, "NtGdiAddInitialFonts", "win32kfull.sys", "NtGdiAddInitialFonts", 0x15E1F0U, false, "" },
    SyscallReferenceEntry{ 0x118DU, 0U, 143U, true, "NtGdiAddRemoteFontToDC", "win32kfull.sys", "NtGdiAddRemoteFontToDC", 0x3202C0U, false, "" },
    SyscallReferenceEntry{ 0x118EU, 0U, 144U, true, "NtGdiAddRemoteMMInstanceToDC", "win32kfull.sys", "NtGdiAddRemoteMMInstanceToDC", 0x347450U, false, "" },
    SyscallReferenceEntry{ 0x118FU, 2U, 146U, true, "NtGdiAngleArc", "win32kfull.sys", "NtGdiAngleArc", 0x14FEA0U, false, "" },
    SyscallReferenceEntry{ 0x1190U, 0U, 147U, true, "NtGdiAnyLinkedFonts", "win32kfull.sys", "NtGdiAnyLinkedFonts", 0x2162F0U, false, "" },
    SyscallReferenceEntry{ 0x1191U, 6U, 148U, true, "NtGdiArcInternal", "win32kfull.sys", "NtGdiArcInternal", 0x14F320U, false, "" },
    SyscallReferenceEntry{ 0x1192U, 0U, 149U, true, "NtGdiBRUSHOBJ_DeleteRbrush", "win32kfull.sys", "NtGdiBRUSHOBJ_DeleteRbrush", 0x1F5390U, false, "" },
    SyscallReferenceEntry{ 0x1193U, 0U, 150U, true, "NtGdiBRUSHOBJ_hGetColorTransform", "win32kfull.sys", "NtGdiBRUSHOBJ_hGetColorTransform", 0x1F68F0U, false, "" },
    SyscallReferenceEntry{ 0x1194U, 0U, 151U, true, "NtGdiBRUSHOBJ_pvAllocRbrush", "win32kfull.sys", "NtGdiBRUSHOBJ_pvAllocRbrush", 0x35A790U, false, "" },
    SyscallReferenceEntry{ 0x1195U, 0U, 152U, true, "NtGdiBRUSHOBJ_pvGetRbrush", "win32kfull.sys", "NtGdiBRUSHOBJ_pvGetRbrush", 0x2351B0U, false, "" },
    SyscallReferenceEntry{ 0x1196U, 0U, 153U, true, "NtGdiBRUSHOBJ_ulGetBrushColor", "win32kfull.sys", "NtGdiBRUSHOBJ_ulGetBrushColor", 0x6BD40U, false, "" },
    SyscallReferenceEntry{ 0x1197U, 0U, 154U, true, "NtGdiBeginGdiRendering", "win32kfull.sys", "NtGdiBeginGdiRendering", 0xC6C40U, false, "" },
    SyscallReferenceEntry{ 0x1198U, 0U, 157U, true, "NtGdiCLIPOBJ_bEnum", "win32kfull.sys", "NtGdiCLIPOBJ_bEnum", 0x6D120U, false, "" },
    SyscallReferenceEntry{ 0x1199U, 1U, 158U, true, "NtGdiCLIPOBJ_cEnumStart", "win32kfull.sys", "NtGdiCLIPOBJ_cEnumStart", 0x233470U, false, "" },
    SyscallReferenceEntry{ 0x119AU, 0U, 159U, true, "NtGdiCLIPOBJ_ppoGetPath", "win32kfull.sys", "NtGdiCLIPOBJ_ppoGetPath", 0x6BED0U, false, "" },
    SyscallReferenceEntry{ 0x119BU, 0U, 160U, true, "NtGdiCancelDC", "win32kfull.sys", "NtGdiCancelDC", 0x357610U, false, "" },
    SyscallReferenceEntry{ 0x119CU, 0U, 161U, true, "NtGdiChangeGhostFont", "win32kfull.sys", "NtGdiChangeGhostFont", 0x357630U, false, "" },
    SyscallReferenceEntry{ 0x119DU, 4U, 162U, true, "NtGdiCheckBitmapBits", "win32kfull.sys", "NtGdiCheckBitmapBits", 0x35EAB0U, false, "" },
    SyscallReferenceEntry{ 0x119EU, 0U, 163U, true, "NtGdiClearBitmapAttributes", "win32kfull.sys", "NtGdiClearBitmapAttributes", 0x1E78F0U, false, "" },
    SyscallReferenceEntry{ 0x119FU, 0U, 164U, true, "NtGdiClearBrushAttributes", "win32kfull.sys", "NtGdiClearBrushAttributes", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x11A0U, 2U, 166U, true, "NtGdiColorCorrectPalette", "win32kfull.sys", "NtGdiColorCorrectPalette", 0x35ECE0U, false, "" },
    SyscallReferenceEntry{ 0x11A1U, 0U, 170U, true, "NtGdiConfigureOPMProtectedOutput", "win32kbase.sys", "NtGdiConfigureOPMProtectedOutput", 0x76F60U, false, "" },
    SyscallReferenceEntry{ 0x11A2U, 0U, 171U, true, "NtGdiConvertMetafileRect", "win32kfull.sys", "NtGdiConvertMetafileRect", 0x1FEEF0U, false, "" },
    SyscallReferenceEntry{ 0x11A3U, 1U, 173U, true, "NtGdiCreateBitmapFromDxSurface", "win32kfull.sys", "NtGdiCreateBitmapFromDxSurface", 0x3576A0U, false, "" },
    SyscallReferenceEntry{ 0x11A4U, 3U, 174U, true, "NtGdiCreateBitmapFromDxSurface2", "win32kfull.sys", "NtGdiCreateBitmapFromDxSurface2", 0x1D4960U, false, "" },
    SyscallReferenceEntry{ 0x11A5U, 4U, 177U, true, "NtGdiCreateColorTransform", "win32kfull.sys", "NtGdiCreateColorTransform", 0x35EFE0U, false, "" },
    SyscallReferenceEntry{ 0x11A6U, 0U, 183U, true, "NtGdiCreateEllipticRgn", "win32kfull.sys", "NtGdiCreateEllipticRgn", 0x162570U, false, "" },
    SyscallReferenceEntry{ 0x11A7U, 0U, 185U, true, "NtGdiCreateHatchBrushInternal", "win32kfull.sys", "NtGdiCreateHatchBrushInternal", 0x21A930U, false, "" },
    SyscallReferenceEntry{ 0x11A8U, 0U, 186U, true, "NtGdiCreateMetafileDC", "win32kfull.sys", "NtGdiCreateMetafileDC", 0x284030U, false, "" },
    SyscallReferenceEntry{ 0x11A9U, 0U, 187U, true, "NtGdiCreateOPMProtectedOutput", "win32kbase.sys", "NtGdiCreateOPMProtectedOutput", 0x74380U, false, "" },
    SyscallReferenceEntry{ 0x11AAU, 1U, 188U, true, "NtGdiCreateOPMProtectedOutputs", "win32kbase.sys", "NtGdiCreateOPMProtectedOutputs", 0x74630U, false, "" },
    SyscallReferenceEntry{ 0x11ABU, 2U, 193U, true, "NtGdiCreateRoundRectRgn", "win32kfull.sys", "NtGdiCreateRoundRectRgn", 0x1629C0U, false, "" },
    SyscallReferenceEntry{ 0x11ACU, 2U, 194U, true, "NtGdiCreateServerMetaFile", "win32kfull.sys", "NtGdiCreateServerMetaFile", 0x32E330U, false, "" },
    SyscallReferenceEntry{ 0x11ADU, 4U, 195U, true, "NtGdiCreateSessionMappedDIBSection", "win32kfull.sys", "NtGdiCreateSessionMappedDIBSection", 0x44920U, false, "" },
    SyscallReferenceEntry{ 0x11AEU, 0U, 197U, true, "NtGdiDDCCIGetCapabilitiesString", "win32kfull.sys", "NtGdiDDCCIGetCapabilitiesString", 0x283A90U, false, "" },
    SyscallReferenceEntry{ 0x11AFU, 0U, 198U, true, "NtGdiDDCCIGetCapabilitiesStringLength", "win32kfull.sys", "NtGdiDDCCIGetCapabilitiesStringLength", 0x27C090U, false, "" },
    SyscallReferenceEntry{ 0x11B0U, 0U, 199U, true, "NtGdiDDCCIGetTimingReport", "win32kfull.sys", "NtGdiDDCCIGetTimingReport", 0x27C510U, false, "" },
    SyscallReferenceEntry{ 0x11B1U, 1U, 200U, true, "NtGdiDDCCIGetVCPFeature", "win32kfull.sys", "NtGdiDDCCIGetVCPFeature", 0x1FAE90U, false, "" },
    SyscallReferenceEntry{ 0x11B2U, 0U, 201U, true, "NtGdiDDCCISaveCurrentSettings", "win32kfull.sys", "NtGdiDDCCISaveCurrentSettings", 0x341E70U, false, "" },
    SyscallReferenceEntry{ 0x11B3U, 0U, 202U, true, "NtGdiDDCCISetVCPFeature", "win32kfull.sys", "NtGdiDDCCISetVCPFeature", 0x341EB0U, false, "" },
    SyscallReferenceEntry{ 0x11B4U, 0U, 203U, true, "NtGdiDdCreateFullscreenSprite", "win32kfull.sys", "NtGdiDdCreateFullscreenSprite", 0x344FD0U, false, "" },
    SyscallReferenceEntry{ 0x11B5U, 0U, 204U, true, "NtGdiDdDDIAbandonSwapChain", "dxgkrnl.sys", "DxgkAbandonSwapChain", 0x21E400U, false, "" },
    SyscallReferenceEntry{ 0x11B6U, 0U, 205U, true, "NtGdiDdDDIAcquireKeyedMutex", "dxgkrnl.sys", "DxgkAcquireKeyedMutex", 0x215B70U, false, "" },
    SyscallReferenceEntry{ 0x11B7U, 0U, 206U, true, "NtGdiDdDDIAcquireKeyedMutex2", "dxgkrnl.sys", "DxgkAcquireKeyedMutex2", 0x343F90U, false, "" },
    SyscallReferenceEntry{ 0x11B8U, 0U, 207U, true, "NtGdiDdDDIAcquireSwapChain", "dxgkrnl.sys", "DxgkAcquireSwapChain", 0x443730U, false, "" },
    SyscallReferenceEntry{ 0x11B9U, 0U, 208U, true, "NtGdiDdDDIAddSurfaceToSwapChain", "dxgkrnl.sys", "DxgkAddSurfaceToSwapChain", 0x21E5D0U, false, "" },
    SyscallReferenceEntry{ 0x11BAU, 0U, 209U, true, "NtGdiDdDDIAdjustFullscreenGamma", "dxgkrnl.sys", "DxgkAdjustFullscreenGamma", 0x1C2EF0U, false, "" },
    SyscallReferenceEntry{ 0x11BBU, 0U, 210U, true, "NtGdiDdDDICacheHybridQueryValue", "dxgkrnl.sys", "DxgkCacheHybridQueryValue", 0x3E2B90U, false, "" },
    SyscallReferenceEntry{ 0x11BCU, 0U, 211U, true, "NtGdiDdDDIChangeVideoMemoryReservation", "dxgkrnl.sys", "DxgkChangeVideoMemoryReservation", 0x1CD320U, false, "" },
    SyscallReferenceEntry{ 0x11BDU, 0U, 212U, true, "NtGdiDdDDICheckExclusiveOwnership", "dxgkrnl.sys", "DxgkCheckExclusiveOwnership", 0x391980U, false, "" },
    SyscallReferenceEntry{ 0x11BEU, 0U, 213U, true, "NtGdiDdDDICheckMonitorPowerState", "dxgkrnl.sys", "DxgkCheckMonitorPowerState", 0x4141B0U, false, "" },
    SyscallReferenceEntry{ 0x11BFU, 0U, 214U, true, "NtGdiDdDDICheckMultiPlaneOverlaySupport", "dxgkrnl.sys", "DxgkCheckMultiPlaneOverlaySupport", 0x1D8960U, false, "" },
    SyscallReferenceEntry{ 0x11C0U, 0U, 215U, true, "NtGdiDdDDICheckMultiPlaneOverlaySupport2", "dxgkrnl.sys", "DxgkCheckMultiPlaneOverlaySupport2", 0x1D9020U, false, "" },
    SyscallReferenceEntry{ 0x11C1U, 0U, 216U, true, "NtGdiDdDDICheckMultiPlaneOverlaySupport3", "dxgkrnl.sys", "DxgkCheckMultiPlaneOverlaySupport3", 0x396B70U, false, "" },
    SyscallReferenceEntry{ 0x11C2U, 0U, 217U, true, "NtGdiDdDDICheckOcclusion", "dxgkrnl.sys", "DxgkCheckOcclusion", 0x2DA710U, false, "" },
    SyscallReferenceEntry{ 0x11C3U, 0U, 218U, true, "NtGdiDdDDICheckSharedResourceAccess", "dxgkrnl.sys", "DxgkCheckSharedResourceAccess", 0x1CD7F0U, false, "" },
    SyscallReferenceEntry{ 0x11C4U, 0U, 219U, true, "NtGdiDdDDICheckVidPnExclusiveOwnership", "dxgkrnl.sys", "DxgkCheckVidPnExclusiveOwnership", 0x3E3800U, false, "" },
    SyscallReferenceEntry{ 0x11C5U, 0U, 220U, true, "NtGdiDdDDICloseAdapter", "dxgkrnl.sys", "DxgkCloseAdapter", 0x2EB880U, false, "" },
    SyscallReferenceEntry{ 0x11C6U, 0U, 221U, true, "NtGdiDdDDIConfigureSharedResource", "dxgkrnl.sys", "DxgkConfigureSharedResource", 0x34F610U, false, "" },
    SyscallReferenceEntry{ 0x11C7U, 0U, 222U, true, "NtGdiDdDDICreateAllocation", "dxgkrnl.sys", "DxgkCreateAllocation", 0x3B26D0U, false, "" },
    SyscallReferenceEntry{ 0x11C8U, 0U, 223U, true, "NtGdiDdDDICreateBundleObject", "dxgkrnl.sys", "DxgkCreateBundleObject", 0x202440U, false, "" },
    SyscallReferenceEntry{ 0x11C9U, 0U, 224U, true, "NtGdiDdDDICreateContext", "dxgkrnl.sys", "DxgkCreateContext", 0x1D4CF0U, false, "" },
    SyscallReferenceEntry{ 0x11CAU, 0U, 225U, true, "NtGdiDdDDICreateContextVirtual", "dxgkrnl.sys", "DxgkCreateContextVirtual", 0x2E4880U, false, "" },
    SyscallReferenceEntry{ 0x11CBU, 0U, 226U, true, "NtGdiDdDDICreateDCFromMemory", "win32kfull.sys", "NtGdiDdDDICreateDCFromMemory", 0x2678D0U, false, "" },
    SyscallReferenceEntry{ 0x11CCU, 0U, 227U, true, "NtGdiDdDDICreateDevice", "dxgkrnl.sys", "DxgkCreateDevice", 0x3212A0U, false, "" },
    SyscallReferenceEntry{ 0x11CDU, 0U, 228U, true, "NtGdiDdDDICreateHwContext", "dxgkrnl.sys", "DxgkCreateHwContext", 0x1D54B0U, true, "DxgkDestroyHwContext" },
    SyscallReferenceEntry{ 0x11CEU, 0U, 229U, true, "NtGdiDdDDICreateHwQueue", "dxgkrnl.sys", "DxgkCreateHwQueue", 0x33DFB0U, false, "" },
    SyscallReferenceEntry{ 0x11CFU, 0U, 230U, true, "NtGdiDdDDICreateKeyedMutex", "dxgkrnl.sys", "DxgkCreateKeyedMutex", 0x215ED0U, false, "" },
    SyscallReferenceEntry{ 0x11D0U, 0U, 231U, true, "NtGdiDdDDICreateKeyedMutex2", "dxgkrnl.sys", "DxgkCreateKeyedMutex2", 0x3DF7E0U, false, "" },
    SyscallReferenceEntry{ 0x11D1U, 0U, 232U, true, "NtGdiDdDDICreateOutputDupl", "dxgkrnl.sys", "DxgkCreateOutputDupl", 0x40C460U, false, "" },
    SyscallReferenceEntry{ 0x11D2U, 0U, 233U, true, "NtGdiDdDDICreateOverlay", "dxgkrnl.sys", "DxgkCreateOverlay", 0x208D00U, false, "" },
    SyscallReferenceEntry{ 0x11D3U, 0U, 234U, true, "NtGdiDdDDICreatePagingQueue", "dxgkrnl.sys", "DxgkCreatePagingQueue", 0x33B9D0U, false, "" },
    SyscallReferenceEntry{ 0x11D4U, 0U, 235U, true, "NtGdiDdDDICreateProtectedSession", "dxgkrnl.sys", "DxgkCreateProtectedSession", 0x2119B0U, false, "" },
    SyscallReferenceEntry{ 0x11D5U, 0U, 236U, true, "NtGdiDdDDICreateSwapChain", "dxgkrnl.sys", "DxgkCreateSwapChain", 0x21E9E0U, false, "" },
    SyscallReferenceEntry{ 0x11D6U, 0U, 237U, true, "NtGdiDdDDICreateSynchronizationObject", "dxgkrnl.sys", "DxgkCreateSynchronizationObject", 0x33ABE0U, false, "" },
    SyscallReferenceEntry{ 0x11D7U, 0U, 238U, true, "NtGdiDdDDIDDisplayEnum", "dxgkrnl.sys", "DxgkDDisplayEnum", 0x3F16F0U, false, "" },
    SyscallReferenceEntry{ 0x11D8U, 0U, 239U, true, "NtGdiDdDDIDestroyAllocation", "dxgkrnl.sys", "DxgkDestroyAllocation", 0x2DD910U, false, "" },
    SyscallReferenceEntry{ 0x11D9U, 0U, 240U, true, "NtGdiDdDDIDestroyAllocation2", "dxgkrnl.sys", "DxgkDestroyAllocation2", 0x2DDB90U, false, "" },
    SyscallReferenceEntry{ 0x11DAU, 0U, 241U, true, "NtGdiDdDDIDestroyContext", "dxgkrnl.sys", "DxgkDestroyContext", 0x3CA210U, false, "" },
    SyscallReferenceEntry{ 0x11DBU, 0U, 242U, true, "NtGdiDdDDIDestroyDCFromMemory", "win32kfull.sys", "NtGdiDdDDIDestroyDCFromMemory", 0xA0050U, false, "" },
    SyscallReferenceEntry{ 0x11DCU, 0U, 243U, true, "NtGdiDdDDIDestroyDevice", "dxgkrnl.sys", "DxgkDestroyDevice", 0x3CB120U, false, "" },
    SyscallReferenceEntry{ 0x11DDU, 0U, 244U, true, "NtGdiDdDDIDestroyHwContext", "dxgkrnl.sys", "DxgkDestroyHwContext", 0x1D54B0U, false, "" },
    SyscallReferenceEntry{ 0x11DEU, 0U, 245U, true, "NtGdiDdDDIDestroyHwQueue", "dxgkrnl.sys", "DxgkDestroyHwQueue", 0x3E6A00U, false, "" },
    SyscallReferenceEntry{ 0x11DFU, 0U, 246U, true, "NtGdiDdDDIDestroyKeyedMutex", "dxgkrnl.sys", "DxgkDestroyKeyedMutex", 0x345C30U, false, "" },
    SyscallReferenceEntry{ 0x11E0U, 0U, 247U, true, "NtGdiDdDDIDestroyOutputDupl", "dxgkrnl.sys", "DxgkDestroyOutputDupl", 0x42DD40U, false, "" },
    SyscallReferenceEntry{ 0x11E1U, 0U, 248U, true, "NtGdiDdDDIDestroyOverlay", "dxgkrnl.sys", "DxgkDestroyOverlay", 0x209360U, false, "" },
    SyscallReferenceEntry{ 0x11E2U, 0U, 249U, true, "NtGdiDdDDIDestroyPagingQueue", "dxgkrnl.sys", "DxgkDestroyPagingQueue", 0x3DB5B0U, false, "" },
    SyscallReferenceEntry{ 0x11E3U, 0U, 250U, true, "NtGdiDdDDIDestroyProtectedSession", "dxgkrnl.sys", "DxgkDestroyProtectedSession", 0x2127B0U, false, "" },
    SyscallReferenceEntry{ 0x11E4U, 0U, 251U, true, "NtGdiDdDDIDestroySynchronizationObject", "dxgkrnl.sys", "DxgkDestroySynchronizationObject", 0x3D73B0U, false, "" },
    SyscallReferenceEntry{ 0x11E5U, 0U, 252U, true, "NtGdiDdDDIDispMgrCreate", "dxgkrnl.sys", "DxgkDispMgrCreate", 0x3CEE00U, false, "" },
    SyscallReferenceEntry{ 0x11E6U, 0U, 253U, true, "NtGdiDdDDIDispMgrSourceOperation", "dxgkrnl.sys", "DxgkDispMgrSourceOperation", 0x437F70U, false, "" },
    SyscallReferenceEntry{ 0x11E7U, 0U, 254U, true, "NtGdiDdDDIDispMgrTargetOperation", "dxgkrnl.sys", "DxgkDispMgrTargetOperation", 0x4383A0U, false, "" },
    SyscallReferenceEntry{ 0x11E8U, 0U, 255U, true, "NtGdiDdDDIEnumAdapters", "dxgkrnl.sys", "DxgkEnumAdapters", 0x380FB0U, false, "" },
    SyscallReferenceEntry{ 0x11E9U, 0U, 256U, true, "NtGdiDdDDIEnumAdapters2", "dxgkrnl.sys", "DxgkEnumAdapters2", 0x3829A0U, false, "" },
    SyscallReferenceEntry{ 0x11EAU, 0U, 257U, true, "NtGdiDdDDIEscape", "dxgkrnl.sys", "DxgkEscape", 0x438AD0U, false, "" },
    SyscallReferenceEntry{ 0x11EBU, 0U, 258U, true, "NtGdiDdDDIEvict", "dxgkrnl.sys", "DxgkEvict", 0x38BF70U, false, "" },
    SyscallReferenceEntry{ 0x11ECU, 0U, 259U, true, "NtGdiDdDDIExtractBundleObject", "dxgkrnl.sys", "DxgkExtractBundleObject", 0x2025E0U, false, "" },
    SyscallReferenceEntry{ 0x11EDU, 0U, 260U, true, "NtGdiDdDDIFlipOverlay", "dxgkrnl.sys", "DxgkFlipOverlay", 0x2098B0U, false, "" },
    SyscallReferenceEntry{ 0x11EEU, 0U, 261U, true, "NtGdiDdDDIFlushHeapTransitions", "dxgkrnl.sys", "DxgkFlushHeapTransitions", 0x3BF3F0U, false, "" },
    SyscallReferenceEntry{ 0x11EFU, 0U, 262U, true, "NtGdiDdDDIFreeGpuVirtualAddress", "dxgkrnl.sys", "DxgkFreeGpuVirtualAddress", 0x3C5EA0U, false, "" },
    SyscallReferenceEntry{ 0x11F0U, 0U, 263U, true, "NtGdiDdDDIGetAllocationPriority", "dxgkrnl.sys", "DxgkGetAllocationPriority", 0x1CDA60U, false, "" },
    SyscallReferenceEntry{ 0x11F1U, 0U, 264U, true, "NtGdiDdDDIGetCachedHybridQueryValue", "dxgkrnl.sys", "DxgkGetCachedHybridQueryValue", 0x3CAA80U, false, "" },
    SyscallReferenceEntry{ 0x11F2U, 0U, 265U, true, "NtGdiDdDDIGetContextInProcessSchedulingPriority", "dxgkrnl.sys", "DxgkGetContextInProcessSchedulingPriority", 0x1D9740U, false, "" },
    SyscallReferenceEntry{ 0x11F3U, 0U, 266U, true, "NtGdiDdDDIGetContextSchedulingPriority", "dxgkrnl.sys", "DxgkGetContextSchedulingPriority", 0x42FC00U, false, "" },
    SyscallReferenceEntry{ 0x11F4U, 0U, 267U, true, "NtGdiDdDDIGetDWMVerticalBlankEvent", "dxgkrnl.sys", "DxgkGetDWMVerticalBlankEvent", 0x4263D0U, false, "" },
    SyscallReferenceEntry{ 0x11F5U, 0U, 268U, true, "NtGdiDdDDIGetDeviceState", "dxgkrnl.sys", "DxgkGetDeviceState", 0x2AA0E0U, false, "" },
    SyscallReferenceEntry{ 0x11F6U, 0U, 269U, true, "NtGdiDdDDIGetDisplayModeList", "dxgkrnl.sys", "DxgkGetDisplayModeList", 0x369BF0U, false, "" },
    SyscallReferenceEntry{ 0x11F7U, 0U, 270U, true, "NtGdiDdDDIGetMemoryBudgetTarget", "dxgkrnl.sys", "DxgkGetMemoryBudgetTarget", 0x20F600U, false, "" },
    SyscallReferenceEntry{ 0x11F8U, 0U, 271U, true, "NtGdiDdDDIGetMultiPlaneOverlayCaps", "dxgkrnl.sys", "DxgkGetMultiPlaneOverlayCaps", 0x39B4F0U, false, "" },
    SyscallReferenceEntry{ 0x11F9U, 0U, 272U, true, "NtGdiDdDDIGetMultisampleMethodList", "dxgkrnl.sys", "DxgkGetMultisampleMethodList", 0x1E5620U, false, "" },
    SyscallReferenceEntry{ 0x11FAU, 0U, 273U, true, "NtGdiDdDDIGetOverlayState", "dxgkrnl.sys", "DxgkGetOverlayState", 0x209DB0U, false, "" },
    SyscallReferenceEntry{ 0x11FBU, 0U, 274U, true, "NtGdiDdDDIGetPostCompositionCaps", "dxgkrnl.sys", "DxgkGetPostCompositionCaps", 0x39AD80U, false, "" },
    SyscallReferenceEntry{ 0x11FCU, 0U, 275U, true, "NtGdiDdDDIGetPresentHistory", "dxgkrnl.sys", "DxgkGetPresentHistory", 0x20C680U, false, "" },
    SyscallReferenceEntry{ 0x11FDU, 0U, 276U, true, "NtGdiDdDDIGetPresentQueueEvent", "win32kfull.sys", "NtGdiDdDDIGetPresentQueueEvent", 0x345050U, false, "" },
    SyscallReferenceEntry{ 0x11FEU, 0U, 277U, true, "NtGdiDdDDIGetProcessDeviceRemovalSupport", "dxgkrnl.sys", "DxgkGetProcessDeviceRemovalSupport", 0x20F950U, false, "" },
    SyscallReferenceEntry{ 0x11FFU, 0U, 278U, true, "NtGdiDdDDIGetProcessSchedulingPriorityBand", "dxgkrnl.sys", "DxgkGetProcessSchedulingPriorityBand", 0x20FBD0U, false, "" },
    SyscallReferenceEntry{ 0x1200U, 0U, 279U, true, "NtGdiDdDDIGetProcessSchedulingPriorityClass", "dxgkrnl.sys", "DxgkGetProcessSchedulingPriorityClass", 0x413FE0U, false, "" },
    SyscallReferenceEntry{ 0x1201U, 0U, 280U, true, "NtGdiDdDDIGetResourcePresentPrivateDriverData", "dxgkrnl.sys", "DxgkGetResourcePresentPrivateDriverData", 0x352840U, false, "" },
    SyscallReferenceEntry{ 0x1202U, 0U, 281U, true, "NtGdiDdDDIGetRuntimeData", "dxgkrnl.sys", "DxgkGetRuntimeData", 0x1CDDA0U, false, "" },
    SyscallReferenceEntry{ 0x1203U, 0U, 282U, true, "NtGdiDdDDIGetScanLine", "dxgkrnl.sys", "DxgkGetScanLine", 0x2C1B70U, false, "" },
    SyscallReferenceEntry{ 0x1204U, 0U, 283U, true, "NtGdiDdDDIGetSetSwapChainMetadata", "dxgkrnl.sys", "DxgkGetSetSwapChainMetadata", 0x38F0A0U, false, "" },
    SyscallReferenceEntry{ 0x1205U, 0U, 284U, true, "NtGdiDdDDIGetSharedPrimaryHandle", "dxgkrnl.sys", "DxgkGetSharedPrimaryHandle", 0x1C4360U, false, "" },
    SyscallReferenceEntry{ 0x1206U, 0U, 285U, true, "NtGdiDdDDIGetSharedResourceAdapterLuid", "dxgkrnl.sys", "DxgkGetSharedResourceAdapterLuid", 0x1CDE40U, false, "" },
    SyscallReferenceEntry{ 0x1207U, 0U, 286U, true, "NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager", "dxgkrnl.sys", "NtGdiDdDDIGetSharedResourceAdapterLuidFlipManager", 0x1CDE40U, true, "DxgkGetSharedResourceAdapterLuid" },
    SyscallReferenceEntry{ 0x1208U, 0U, 287U, true, "NtGdiDdDDIGetSwapChainSurfacePhysicalAddress", "dxgkrnl.sys", "DxgkGetSwapChainSurfacePhysicalAddress", 0x21F390U, false, "" },
    SyscallReferenceEntry{ 0x1209U, 0U, 288U, true, "NtGdiDdDDIGetYieldPercentage", "dxgkrnl.sys", "DxgkGetYieldPercentage", 0x20FFA0U, false, "" },
    SyscallReferenceEntry{ 0x120AU, 0U, 289U, true, "NtGdiDdDDIInvalidateActiveVidPn", "dxgkrnl.sys", "DxgkInvalidateActiveVidPn", 0x1E5D30U, false, "" },
    SyscallReferenceEntry{ 0x120BU, 0U, 290U, true, "NtGdiDdDDIInvalidateCache", "dxgkrnl.sys", "DxgkInvalidateCache", 0x1CE660U, false, "" },
    SyscallReferenceEntry{ 0x120CU, 0U, 291U, true, "NtGdiDdDDILock", "dxgkrnl.sys", "DxgkLock", 0x38B420U, false, "" },
    SyscallReferenceEntry{ 0x120DU, 0U, 292U, true, "NtGdiDdDDILock2", "dxgkrnl.sys", "DxgkLock2", 0x2AEBE0U, false, "" },
    SyscallReferenceEntry{ 0x120EU, 0U, 293U, true, "NtGdiDdDDIMakeResident", "dxgkrnl.sys", "DxgkMakeResident", 0x2B3020U, false, "" },
    SyscallReferenceEntry{ 0x120FU, 0U, 294U, true, "NtGdiDdDDIMapGpuVirtualAddress", "dxgkrnl.sys", "DxgkMapGpuVirtualAddress", 0x2BFE00U, false, "" },
    SyscallReferenceEntry{ 0x1210U, 0U, 295U, true, "NtGdiDdDDIMarkDeviceAsError", "dxgkrnl.sys", "DxgkMarkDeviceAsError", 0x424F30U, false, "" },
    SyscallReferenceEntry{ 0x1211U, 3U, 296U, true, "NtGdiDdDDINetDispGetNextChunkInfo", "dxgkrnl.sys", "DxgkNetDispGetNextChunkInfo", 0x1C5C70U, false, "" },
    SyscallReferenceEntry{ 0x1212U, 0U, 297U, true, "NtGdiDdDDINetDispQueryMiracastDisplayDeviceStatus", "dxgkrnl.sys", "DxgkNetDispQueryMiracastDisplayDeviceStatus", 0x1C6040U, false, "" },
    SyscallReferenceEntry{ 0x1213U, 0U, 298U, true, "NtGdiDdDDINetDispQueryMiracastDisplayDeviceSupport", "dxgkrnl.sys", "DxgkNetDispQueryMiracastDisplayDeviceSupport", 0x3F06D0U, false, "" },
    SyscallReferenceEntry{ 0x1214U, 0U, 299U, true, "NtGdiDdDDINetDispStartMiracastDisplayDevice", "dxgkrnl.sys", "DxgkNetDispStartMiracastDisplayDevice", 0x1C62C0U, false, "" },
    SyscallReferenceEntry{ 0x1215U, 0U, 300U, true, "NtGdiDdDDINetDispStopMiracastDisplayDevice", "dxgkrnl.sys", "DxgkNetDispStopMiracastDisplayDevice", 0x1C6530U, false, "" },
    SyscallReferenceEntry{ 0x1216U, 0U, 301U, true, "NtGdiDdDDIOfferAllocations", "dxgkrnl.sys", "DxgkOfferAllocations", 0x374B90U, false, "" },
    SyscallReferenceEntry{ 0x1217U, 0U, 302U, true, "NtGdiDdDDIOpenAdapterFromDeviceName", "dxgkrnl.sys", "DxgkOpenAdapterFromDeviceName", 0x31BFD0U, false, "" },
    SyscallReferenceEntry{ 0x1218U, 0U, 303U, true, "NtGdiDdDDIOpenAdapterFromHdc", "dxgkrnl.sys", "DxgkOpenAdapterFromHdc", 0x3CBEB0U, false, "" },
    SyscallReferenceEntry{ 0x1219U, 0U, 304U, true, "NtGdiDdDDIOpenAdapterFromLuid", "dxgkrnl.sys", "DxgkOpenAdapterFromLuid", 0x31D050U, false, "" },
    SyscallReferenceEntry{ 0x121AU, 0U, 305U, true, "NtGdiDdDDIOpenBundleObjectNtHandleFromName", "dxgkrnl.sys", "DxgkOpenBundleObjectNtHandleFromName", 0x2030C0U, false, "" },
    SyscallReferenceEntry{ 0x121BU, 0U, 306U, true, "NtGdiDdDDIOpenKeyedMutex", "dxgkrnl.sys", "DxgkOpenKeyedMutex", 0x2162F0U, false, "" },
    SyscallReferenceEntry{ 0x121CU, 0U, 307U, true, "NtGdiDdDDIOpenKeyedMutex2", "dxgkrnl.sys", "DxgkOpenKeyedMutex2", 0x3CC690U, false, "" },
    SyscallReferenceEntry{ 0x121DU, 0U, 308U, true, "NtGdiDdDDIOpenKeyedMutexFromNtHandle", "dxgkrnl.sys", "DxgkOpenKeyedMutexFromNtHandle", 0x2032C0U, false, "" },
    SyscallReferenceEntry{ 0x121EU, 0U, 309U, true, "NtGdiDdDDIOpenNtHandleFromName", "dxgkrnl.sys", "DxgkOpenNtHandleFromName", 0x203640U, false, "" },
    SyscallReferenceEntry{ 0x121FU, 0U, 310U, true, "NtGdiDdDDIOpenProtectedSessionFromNtHandle", "dxgkrnl.sys", "DxgkOpenProtectedSessionFromNtHandle", 0x212B30U, false, "" },
    SyscallReferenceEntry{ 0x1220U, 0U, 311U, true, "NtGdiDdDDIOpenResource", "dxgkrnl.sys", "DxgkOpenResource", 0x2BAE70U, false, "" },
    SyscallReferenceEntry{ 0x1221U, 0U, 312U, true, "NtGdiDdDDIOpenResourceFromNtHandle", "dxgkrnl.sys", "DxgkOpenResourceFromNtHandle", 0x3EF060U, false, "" },
    SyscallReferenceEntry{ 0x1222U, 0U, 313U, true, "NtGdiDdDDIOpenSwapChain", "dxgkrnl.sys", "DxgkOpenSwapChain", 0x407030U, false, "" },
    SyscallReferenceEntry{ 0x1223U, 0U, 314U, true, "NtGdiDdDDIOpenSyncObjectFromNtHandle", "dxgkrnl.sys", "DxgkOpenSyncObjectFromNtHandle", 0x203840U, false, "" },
    SyscallReferenceEntry{ 0x1224U, 0U, 315U, true, "NtGdiDdDDIOpenSyncObjectFromNtHandle2", "dxgkrnl.sys", "DxgkOpenSyncObjectFromNtHandle2", 0x347F20U, false, "" },
    SyscallReferenceEntry{ 0x1225U, 0U, 316U, true, "NtGdiDdDDIOpenSyncObjectNtHandleFromName", "dxgkrnl.sys", "DxgkOpenSyncObjectNtHandleFromName", 0x203EA0U, false, "" },
    SyscallReferenceEntry{ 0x1226U, 0U, 317U, true, "NtGdiDdDDIOpenSynchronizationObject", "dxgkrnl.sys", "DxgkOpenSynchronizationObject", 0x347060U, false, "" },
    SyscallReferenceEntry{ 0x1227U, 0U, 318U, true, "NtGdiDdDDIOutputDuplGetFrameInfo", "dxgkrnl.sys", "DxgkOutputDuplGetFrameInfo", 0x3CEB50U, false, "" },
    SyscallReferenceEntry{ 0x1228U, 0U, 319U, true, "NtGdiDdDDIOutputDuplGetMetaData", "dxgkrnl.sys", "DxgkOutputDuplGetMetaData", 0x441980U, false, "" },
    SyscallReferenceEntry{ 0x1229U, 0U, 320U, true, "NtGdiDdDDIOutputDuplGetPointerShapeData", "dxgkrnl.sys", "DxgkOutputDuplGetPointerShapeData", 0x3D7A30U, false, "" },
    SyscallReferenceEntry{ 0x122AU, 0U, 321U, true, "NtGdiDdDDIOutputDuplPresent", "dxgkrnl.sys", "DxgkOutputDuplPresent", 0x33E7A0U, false, "" },
    SyscallReferenceEntry{ 0x122BU, 0U, 322U, true, "NtGdiDdDDIOutputDuplReleaseFrame", "dxgkrnl.sys", "DxgkOutputDuplReleaseFrame", 0x3AC7E0U, false, "" },
    SyscallReferenceEntry{ 0x122CU, 0U, 323U, true, "NtGdiDdDDIPollDisplayChildren", "dxgkrnl.sys", "DxgkPollDisplayChildren", 0x3E7600U, false, "" },
    SyscallReferenceEntry{ 0x122DU, 0U, 324U, true, "NtGdiDdDDIPresent", "dxgkrnl.sys", "DxgkPresent", 0x32CD00U, false, "" },
    SyscallReferenceEntry{ 0x122EU, 0U, 325U, true, "NtGdiDdDDIPresentMultiPlaneOverlay", "dxgkrnl.sys", "DxgkPresentMultiPlaneOverlay", 0x1FF2F0U, false, "" },
    SyscallReferenceEntry{ 0x122FU, 0U, 326U, true, "NtGdiDdDDIPresentMultiPlaneOverlay2", "dxgkrnl.sys", "DxgkPresentMultiPlaneOverlay2", 0x1FFE20U, false, "" },
    SyscallReferenceEntry{ 0x1230U, 0U, 327U, true, "NtGdiDdDDIPresentMultiPlaneOverlay3", "dxgkrnl.sys", "DxgkPresentMultiPlaneOverlay3", 0x43F7B0U, false, "" },
    SyscallReferenceEntry{ 0x1231U, 0U, 328U, true, "NtGdiDdDDIPresentRedirected", "dxgkrnl.sys", "DxgkPresentRedirected", 0x36ACC0U, false, "" },
    SyscallReferenceEntry{ 0x1232U, 0U, 329U, true, "NtGdiDdDDIQueryAdapterInfo", "dxgkrnl.sys", "DxgkQueryAdapterInfo", 0x3A4E30U, false, "" },
    SyscallReferenceEntry{ 0x1233U, 0U, 330U, true, "NtGdiDdDDIQueryAllocationResidency", "dxgkrnl.sys", "DxgkQueryAllocationResidency", 0x1CE2E0U, false, "" },
    SyscallReferenceEntry{ 0x1234U, 0U, 331U, true, "NtGdiDdDDIQueryClockCalibration", "dxgkrnl.sys", "DxgkQueryClockCalibration", 0x391CA0U, false, "" },
    SyscallReferenceEntry{ 0x1235U, 0U, 332U, true, "NtGdiDdDDIQueryFSEBlock", "dxgkrnl.sys", "DxgkQueryFSEBlock", 0x1AF050U, true, "W32kStub_GreSfmOpenTokenEvent" },
    SyscallReferenceEntry{ 0x1236U, 0U, 333U, true, "NtGdiDdDDIQueryProcessOfferInfo", "dxgkrnl.sys", "DxgkQueryProcessOfferInfo", 0x2CA630U, false, "" },
    SyscallReferenceEntry{ 0x1237U, 0U, 334U, true, "NtGdiDdDDIQueryProtectedSessionInfoFromNtHandle", "dxgkrnl.sys", "DxgkQueryProtectedSessionInfoFromNtHandle", 0x213100U, false, "" },
    SyscallReferenceEntry{ 0x1238U, 0U, 335U, true, "NtGdiDdDDIQueryProtectedSessionStatus", "dxgkrnl.sys", "DxgkQueryProtectedSessionStatus", 0x213630U, false, "" },
    SyscallReferenceEntry{ 0x1239U, 0U, 336U, true, "NtGdiDdDDIQueryRemoteVidPnSourceFromGdiDisplayName", "dxgkrnl.sys", "DxgkQueryRemoteVidPnSourceFromGdiDisplayName", 0x74560U, false, "" },
    SyscallReferenceEntry{ 0x123AU, 0U, 337U, true, "NtGdiDdDDIQueryResourceInfo", "dxgkrnl.sys", "DxgkQueryResourceInfo", 0x3AE120U, false, "" },
    SyscallReferenceEntry{ 0x123BU, 0U, 338U, true, "NtGdiDdDDIQueryResourceInfoFromNtHandle", "dxgkrnl.sys", "DxgkQueryResourceInfoFromNtHandle", 0x3AB150U, false, "" },
    SyscallReferenceEntry{ 0x123CU, 0U, 339U, true, "NtGdiDdDDIQueryStatistics", "dxgkrnl.sys", "DxgkQueryStatistics", 0x3B05D0U, false, "" },
    SyscallReferenceEntry{ 0x123DU, 0U, 340U, true, "NtGdiDdDDIQueryVidPnExclusiveOwnership", "dxgkrnl.sys", "DxgkQueryVidPnExclusiveOwnership", 0x2CA800U, false, "" },
    SyscallReferenceEntry{ 0x123EU, 0U, 341U, true, "NtGdiDdDDIQueryVideoMemoryInfo", "dxgkrnl.sys", "DxgkQueryVideoMemoryInfo", 0x388C90U, false, "" },
    SyscallReferenceEntry{ 0x123FU, 0U, 342U, true, "NtGdiDdDDIReclaimAllocations", "dxgkrnl.sys", "DxgkReclaimAllocations", 0x36E700U, false, "" },
    SyscallReferenceEntry{ 0x1240U, 0U, 343U, true, "NtGdiDdDDIReclaimAllocations2", "dxgkrnl.sys", "DxgkReclaimAllocations2", 0x36EB20U, false, "" },
    SyscallReferenceEntry{ 0x1241U, 0U, 344U, true, "NtGdiDdDDIReleaseKeyedMutex", "dxgkrnl.sys", "DxgkReleaseKeyedMutex", 0x216650U, false, "" },
    SyscallReferenceEntry{ 0x1242U, 0U, 345U, true, "NtGdiDdDDIReleaseKeyedMutex2", "dxgkrnl.sys", "DxgkReleaseKeyedMutex2", 0x392780U, false, "" },
    SyscallReferenceEntry{ 0x1243U, 0U, 346U, true, "NtGdiDdDDIReleaseProcessVidPnSourceOwners", "dxgkrnl.sys", "DxgkReleaseProcessVidPnSourceOwners", 0x210310U, false, "" },
    SyscallReferenceEntry{ 0x1244U, 0U, 347U, true, "NtGdiDdDDIReleaseSwapChain", "dxgkrnl.sys", "DxgkReleaseSwapChain", 0x3A12B0U, false, "" },
    SyscallReferenceEntry{ 0x1245U, 0U, 348U, true, "NtGdiDdDDIRemoveSurfaceFromSwapChain", "dxgkrnl.sys", "DxgkRemoveSurfaceFromSwapChain", 0x21F5E0U, false, "" },
    SyscallReferenceEntry{ 0x1246U, 0U, 349U, true, "NtGdiDdDDIRender", "dxgkrnl.sys", "DxgkRender", 0x37A1B0U, false, "" },
    SyscallReferenceEntry{ 0x1247U, 0U, 350U, true, "NtGdiDdDDIReserveGpuVirtualAddress", "dxgkrnl.sys", "DxgkReserveGpuVirtualAddress", 0x3C2DF0U, false, "" },
    SyscallReferenceEntry{ 0x1248U, 0U, 351U, true, "NtGdiDdDDISetAllocationPriority", "dxgkrnl.sys", "DxgkSetAllocationPriority", 0x352DC0U, false, "" },
    SyscallReferenceEntry{ 0x1249U, 0U, 352U, true, "NtGdiDdDDISetContextInProcessSchedulingPriority", "dxgkrnl.sys", "DxgkSetContextInProcessSchedulingPriority", 0x3EB670U, false, "" },
    SyscallReferenceEntry{ 0x124AU, 0U, 353U, true, "NtGdiDdDDISetContextSchedulingPriority", "dxgkrnl.sys", "DxgkSetContextSchedulingPriority", 0x40A940U, false, "" },
    SyscallReferenceEntry{ 0x124BU, 0U, 354U, true, "NtGdiDdDDISetDisplayMode", "dxgkrnl.sys", "DxgkSetDisplayMode", 0x309570U, false, "" },
    SyscallReferenceEntry{ 0x124CU, 0U, 355U, true, "NtGdiDdDDISetDodIndirectSwapchain", "dxgkrnl.sys", "DxgkSetDodIndirectSwapchain", 0x1C6CE0U, false, "" },
    SyscallReferenceEntry{ 0x124DU, 0U, 356U, true, "NtGdiDdDDISetFSEBlock", "dxgkrnl.sys", "DxgkSetFSEBlock", 0x1AF050U, true, "W32kStub_GreSfmOpenTokenEvent" },
    SyscallReferenceEntry{ 0x124EU, 0U, 357U, true, "NtGdiDdDDISetGammaRamp", "dxgkrnl.sys", "DxgkSetGammaRamp", 0x429350U, false, "" },
    SyscallReferenceEntry{ 0x124FU, 0U, 358U, true, "NtGdiDdDDISetHwProtectionTeardownRecovery", "dxgkrnl.sys", "DxgkSetHwProtectionTeardownRecovery", 0x74610U, false, "" },
    SyscallReferenceEntry{ 0x1250U, 0U, 359U, true, "NtGdiDdDDISetMemoryBudgetTarget", "dxgkrnl.sys", "DxgkSetMemoryBudgetTarget", 0x3FED00U, false, "" },
    SyscallReferenceEntry{ 0x1251U, 0U, 360U, true, "NtGdiDdDDISetMonitorColorSpaceTransform", "dxgkrnl.sys", "DxgkSetMonitorColorSpaceTransform", 0x1AF050U, true, "W32kStub_GreSfmOpenTokenEvent" },
    SyscallReferenceEntry{ 0x1252U, 0U, 361U, true, "NtGdiDdDDISetProcessDeviceRemovalSupport", "dxgkrnl.sys", "DxgkSetProcessDeviceRemovalSupport", 0x407F80U, false, "" },
    SyscallReferenceEntry{ 0x1253U, 0U, 362U, true, "NtGdiDdDDISetProcessSchedulingPriorityBand", "dxgkrnl.sys", "DxgkSetProcessSchedulingPriorityBand", 0x2104A0U, false, "" },
    SyscallReferenceEntry{ 0x1254U, 0U, 363U, true, "NtGdiDdDDISetProcessSchedulingPriorityClass", "dxgkrnl.sys", "DxgkSetProcessSchedulingPriorityClass", 0x195670U, false, "" },
    SyscallReferenceEntry{ 0x1255U, 0U, 364U, true, "NtGdiDdDDISetQueuedLimit", "dxgkrnl.sys", "DxgkSetQueuedLimit", 0x2A89D0U, false, "" },
    SyscallReferenceEntry{ 0x1256U, 0U, 365U, true, "NtGdiDdDDISetStablePowerState", "dxgkrnl.sys", "DxgkSetStablePowerState", 0x210800U, false, "" },
    SyscallReferenceEntry{ 0x1257U, 0U, 366U, true, "NtGdiDdDDISetStereoEnabled", "dxgkrnl.sys", "DxgkSetStereoEnabled", 0x1F7D60U, false, "" },
    SyscallReferenceEntry{ 0x1258U, 0U, 367U, true, "NtGdiDdDDISetSyncRefreshCountWaitTarget", "dxgkrnl.sys", "DxgkSetSyncRefreshCountWaitTarget", 0x36CEE0U, false, "" },
    SyscallReferenceEntry{ 0x1259U, 0U, 368U, true, "NtGdiDdDDISetVidPnSourceHwProtection", "dxgkrnl.sys", "DxgkSetVidPnSourceHwProtection", 0x42F650U, false, "" },
    SyscallReferenceEntry{ 0x125AU, 0U, 369U, true, "NtGdiDdDDISetVidPnSourceOwner", "dxgkrnl.sys", "DxgkSetVidPnSourceOwner", 0x3F1D20U, false, "" },
    SyscallReferenceEntry{ 0x125BU, 0U, 370U, true, "NtGdiDdDDISetYieldPercentage", "dxgkrnl.sys", "DxgkSetYieldPercentage", 0x3FEFF0U, false, "" },
    SyscallReferenceEntry{ 0x125CU, 1U, 371U, true, "NtGdiDdDDIShareObjects", "dxgkrnl.sys", "DxgkShareObjects", 0x34F9C0U, false, "" },
    SyscallReferenceEntry{ 0x125DU, 0U, 372U, true, "NtGdiDdDDISharedPrimaryLockNotification", "win32kfull.sys", "NtGdiDdDDISharedPrimaryLockNotification", 0x345110U, false, "" },
    SyscallReferenceEntry{ 0x125EU, 0U, 373U, true, "NtGdiDdDDISharedPrimaryUnLockNotification", "win32kfull.sys", "NtGdiDdDDISharedPrimaryUnLockNotification", 0x3451B0U, false, "" },
    SyscallReferenceEntry{ 0x125FU, 0U, 374U, true, "NtGdiDdDDISignalSynchronizationObject", "dxgkrnl.sys", "DxgkSignalSynchronizationObject", 0x2F0510U, false, "" },
    SyscallReferenceEntry{ 0x1260U, 0U, 375U, true, "NtGdiDdDDISignalSynchronizationObjectFromCpu", "dxgkrnl.sys", "DxgkSignalSynchronizationObjectFromCpu", 0x33F960U, false, "" },
    SyscallReferenceEntry{ 0x1261U, 0U, 376U, true, "NtGdiDdDDISignalSynchronizationObjectFromGpu", "dxgkrnl.sys", "DxgkSignalSynchronizationObjectFromGpu", 0x2EF330U, false, "" },
    SyscallReferenceEntry{ 0x1262U, 0U, 377U, true, "NtGdiDdDDISignalSynchronizationObjectFromGpu2", "dxgkrnl.sys", "DxgkSignalSynchronizationObjectFromGpu2", 0x2EF350U, false, "" },
    SyscallReferenceEntry{ 0x1263U, 0U, 378U, true, "NtGdiDdDDISubmitCommand", "dxgkrnl.sys", "DxgkSubmitCommand", 0x37DAF0U, false, "" },
    SyscallReferenceEntry{ 0x1264U, 0U, 379U, true, "NtGdiDdDDISubmitCommandToHwQueue", "dxgkrnl.sys", "DxgkSubmitCommandToHwQueue", 0x2DFAE0U, false, "" },
    SyscallReferenceEntry{ 0x1265U, 0U, 380U, true, "NtGdiDdDDISubmitSignalSyncObjectsToHwQueue", "dxgkrnl.sys", "DxgkSubmitSignalSyncObjectsToHwQueue", 0x3C79B0U, false, "" },
    SyscallReferenceEntry{ 0x1266U, 0U, 381U, true, "NtGdiDdDDISubmitWaitForSyncObjectsToHwQueue", "dxgkrnl.sys", "DxgkSubmitWaitForSyncObjectsToHwQueue", 0x34CEC0U, false, "" },
    SyscallReferenceEntry{ 0x1267U, 0U, 382U, true, "NtGdiDdDDITrimProcessCommitment", "dxgkrnl.sys", "DxgkTrimProcessCommitment", 0x415360U, false, "" },
    SyscallReferenceEntry{ 0x1268U, 0U, 383U, true, "NtGdiDdDDIUnOrderedPresentSwapChain", "dxgkrnl.sys", "DxgkUnOrderedPresentSwapChain", 0x21F8F0U, false, "" },
    SyscallReferenceEntry{ 0x1269U, 0U, 384U, true, "NtGdiDdDDIUnlock", "dxgkrnl.sys", "DxgkUnlock", 0x2B52C0U, false, "" },
    SyscallReferenceEntry{ 0x126AU, 0U, 385U, true, "NtGdiDdDDIUnlock2", "dxgkrnl.sys", "DxgkUnlock2", 0x2AD9C0U, false, "" },
    SyscallReferenceEntry{ 0x126BU, 0U, 386U, true, "NtGdiDdDDIUpdateAllocationProperty", "dxgkrnl.sys", "DxgkUpdateAllocationProperty", 0x408800U, false, "" },
    SyscallReferenceEntry{ 0x126CU, 0U, 387U, true, "NtGdiDdDDIUpdateGpuVirtualAddress", "dxgkrnl.sys", "DxgkUpdateGpuVirtualAddress", 0x3390C0U, false, "" },
    SyscallReferenceEntry{ 0x126DU, 0U, 388U, true, "NtGdiDdDDIUpdateOverlay", "dxgkrnl.sys", "DxgkUpdateOverlay", 0x20A350U, false, "" },
    SyscallReferenceEntry{ 0x126EU, 0U, 389U, true, "NtGdiDdDDIWaitForIdle", "dxgkrnl.sys", "DxgkWaitForIdle", 0x412FF0U, false, "" },
    SyscallReferenceEntry{ 0x126FU, 0U, 390U, true, "NtGdiDdDDIWaitForSynchronizationObject", "dxgkrnl.sys", "DxgkWaitForSynchronizationObject", 0x3C52D0U, false, "" },
    SyscallReferenceEntry{ 0x1270U, 0U, 391U, true, "NtGdiDdDDIWaitForSynchronizationObjectFromCpu", "dxgkrnl.sys", "DxgkWaitForSynchronizationObjectFromCpu", 0x34A300U, false, "" },
    SyscallReferenceEntry{ 0x1271U, 0U, 392U, true, "NtGdiDdDDIWaitForSynchronizationObjectFromGpu", "dxgkrnl.sys", "DxgkWaitForSynchronizationObjectFromGpu", 0x2F0E90U, false, "" },
    SyscallReferenceEntry{ 0x1272U, 0U, 393U, true, "NtGdiDdDDIWaitForVerticalBlankEvent", "dxgkrnl.sys", "DxgkWaitForVerticalBlankEvent", 0x2AB040U, false, "" },
    SyscallReferenceEntry{ 0x1273U, 0U, 394U, true, "NtGdiDdDDIWaitForVerticalBlankEvent2", "dxgkrnl.sys", "DxgkWaitForVerticalBlankEvent2", 0x3E0F80U, false, "" },
    SyscallReferenceEntry{ 0x1274U, 0U, 395U, true, "NtGdiDdDestroyFullscreenSprite", "win32kfull.sys", "NtGdiDdDestroyFullscreenSprite", 0x345240U, false, "" },
    SyscallReferenceEntry{ 0x1275U, 0U, 396U, true, "NtGdiDdNotifyFullscreenSpriteUpdate", "win32kfull.sys", "NtGdiDdNotifyFullscreenSpriteUpdate", 0x3452A0U, false, "" },
    SyscallReferenceEntry{ 0x1276U, 0U, 397U, true, "NtGdiDdQueryVisRgnUniqueness", "win32kfull.sys", "NtGdiDdQueryVisRgnUniqueness", 0x3452F0U, false, "" },
    SyscallReferenceEntry{ 0x1277U, 0U, 400U, true, "NtGdiDeleteColorTransform", "win32kfull.sys", "NtGdiDeleteColorTransform", 0x35F3A0U, false, "" },
    SyscallReferenceEntry{ 0x1278U, 0U, 402U, true, "NtGdiDescribePixelFormat", "win32kfull.sys", "NtGdiDescribePixelFormat", 0x357740U, false, "" },
    SyscallReferenceEntry{ 0x1279U, 0U, 403U, true, "NtGdiDestroyOPMProtectedOutput", "win32kbase.sys", "NtGdiDestroyOPMProtectedOutput", 0x77190U, false, "" },
    SyscallReferenceEntry{ 0x127AU, 0U, 404U, true, "NtGdiDestroyPhysicalMonitor", "win32kfull.sys", "NtGdiDestroyPhysicalMonitor", 0x341F60U, false, "" },
    SyscallReferenceEntry{ 0x127BU, 0U, 405U, true, "NtGdiDisableUMPDSandboxing", "win32kfull.sys", "NtGdiDisableUMPDSandboxing", 0x2466E0U, false, "" },
    SyscallReferenceEntry{ 0x127CU, 0U, 406U, true, "NtGdiDoBanding", "win32kfull.sys", "NtGdiDoBanding", 0x1325A0U, false, "" },
    SyscallReferenceEntry{ 0x127DU, 0U, 408U, true, "NtGdiDrawEscape", "win32kfull.sys", "NtGdiDrawEscape", 0x357850U, false, "" },
    SyscallReferenceEntry{ 0x127EU, 0U, 410U, true, "NtGdiDwmCreatedBitmapRemotingOutput", "win32kfull.sys", "NtGdiDwmCreatedBitmapRemotingOutput", 0x357920U, false, "" },
    SyscallReferenceEntry{ 0x127FU, 1U, 411U, true, "NtGdiEllipse", "win32kfull.sys", "NtGdiEllipse", 0x163810U, false, "" },
    SyscallReferenceEntry{ 0x1280U, 0U, 412U, true, "NtGdiEnableEudc", "win32kfull.sys", "NtGdiEnableEudc", 0x32AB00U, false, "" },
    SyscallReferenceEntry{ 0x1281U, 0U, 413U, true, "NtGdiEndDoc", "win32kfull.sys", "NtGdiEndDoc", 0x3477F0U, false, "" },
    SyscallReferenceEntry{ 0x1282U, 0U, 414U, true, "NtGdiEndGdiRendering", "win32kfull.sys", "NtGdiEndGdiRendering", 0xC6BE0U, false, "" },
    SyscallReferenceEntry{ 0x1283U, 0U, 415U, true, "NtGdiEndPage", "win32kfull.sys", "NtGdiEndPage", 0x347850U, false, "" },
    SyscallReferenceEntry{ 0x1284U, 3U, 417U, true, "NtGdiEngAlphaBlend", "win32kfull.sys", "NtGdiEngAlphaBlend", 0x35A810U, false, "" },
    SyscallReferenceEntry{ 0x1285U, 0U, 418U, true, "NtGdiEngAssociateSurface", "win32kfull.sys", "NtGdiEngAssociateSurface", 0x223D90U, false, "" },
    SyscallReferenceEntry{ 0x1286U, 7U, 419U, true, "NtGdiEngBitBlt", "win32kfull.sys", "NtGdiEngBitBlt", 0x269DE0U, false, "" },
    SyscallReferenceEntry{ 0x1287U, 0U, 420U, true, "NtGdiEngCheckAbort", "win32kfull.sys", "NtGdiEngCheckAbort", 0x148420U, false, "" },
    SyscallReferenceEntry{ 0x1288U, 0U, 421U, true, "NtGdiEngComputeGlyphSet", "win32kfull.sys", "NtGdiEngComputeGlyphSet", 0x198520U, false, "" },
    SyscallReferenceEntry{ 0x1289U, 2U, 422U, true, "NtGdiEngCopyBits", "win32kfull.sys", "NtGdiEngCopyBits", 0x35AAF0U, false, "" },
    SyscallReferenceEntry{ 0x128AU, 2U, 423U, true, "NtGdiEngCreateBitmap", "win32kfull.sys", "NtGdiEngCreateBitmap", 0x35ADA0U, false, "" },
    SyscallReferenceEntry{ 0x128BU, 0U, 424U, true, "NtGdiEngCreateClip", "win32kfull.sys", "NtGdiEngCreateClip", 0x223BE0U, false, "" },
    SyscallReferenceEntry{ 0x128CU, 0U, 425U, true, "NtGdiEngCreateDeviceBitmap", "win32kfull.sys", "NtGdiEngCreateDeviceBitmap", 0x35AFF0U, false, "" },
    SyscallReferenceEntry{ 0x128DU, 0U, 426U, true, "NtGdiEngCreateDeviceSurface", "win32kfull.sys", "NtGdiEngCreateDeviceSurface", 0x35B090U, false, "" },
    SyscallReferenceEntry{ 0x128EU, 2U, 427U, true, "NtGdiEngCreatePalette", "win32kfull.sys", "NtGdiEngCreatePalette", 0x35B130U, false, "" },
    SyscallReferenceEntry{ 0x128FU, 0U, 428U, true, "NtGdiEngDeleteClip", "win32kfull.sys", "NtGdiEngDeleteClip", 0x232340U, false, "" },
    SyscallReferenceEntry{ 0x1290U, 0U, 429U, true, "NtGdiEngDeletePalette", "win32kfull.sys", "NtGdiEngDeletePalette", 0x35B290U, false, "" },
    SyscallReferenceEntry{ 0x1291U, 0U, 430U, true, "NtGdiEngDeletePath", "win32kfull.sys", "NtGdiEngDeletePath", 0x69C60U, false, "" },
    SyscallReferenceEntry{ 0x1292U, 0U, 431U, true, "NtGdiEngDeleteSurface", "win32kfull.sys", "NtGdiEngDeleteSurface", 0x35B320U, false, "" },
    SyscallReferenceEntry{ 0x1293U, 0U, 432U, true, "NtGdiEngEraseSurface", "win32kfull.sys", "NtGdiEngEraseSurface", 0x26A3C0U, false, "" },
    SyscallReferenceEntry{ 0x1294U, 3U, 433U, true, "NtGdiEngFillPath", "win32kfull.sys", "NtGdiEngFillPath", 0x14AF30U, false, "" },
    SyscallReferenceEntry{ 0x1295U, 6U, 434U, true, "NtGdiEngGradientFill", "win32kfull.sys", "NtGdiEngGradientFill", 0x35B390U, false, "" },
    SyscallReferenceEntry{ 0x1296U, 5U, 435U, true, "NtGdiEngLineTo", "win32kfull.sys", "NtGdiEngLineTo", 0x35B860U, false, "" },
    SyscallReferenceEntry{ 0x1297U, 0U, 436U, true, "NtGdiEngLockSurface", "win32kfull.sys", "NtGdiEngLockSurface", 0x20E190U, false, "" },
    SyscallReferenceEntry{ 0x1298U, 0U, 437U, true, "NtGdiEngMarkBandingSurface", "win32kfull.sys", "NtGdiEngMarkBandingSurface", 0x2789F0U, false, "" },
    SyscallReferenceEntry{ 0x1299U, 1U, 438U, true, "NtGdiEngPaint", "win32kfull.sys", "NtGdiEngPaint", 0x35BAD0U, false, "" },
    SyscallReferenceEntry{ 0x129AU, 7U, 439U, true, "NtGdiEngPlgBlt", "win32kfull.sys", "NtGdiEngPlgBlt", 0x35BDC0U, false, "" },
    SyscallReferenceEntry{ 0x129BU, 7U, 440U, true, "NtGdiEngStretchBlt", "win32kfull.sys", "NtGdiEngStretchBlt", 0x35C180U, false, "" },
    SyscallReferenceEntry{ 0x129CU, 9U, 441U, true, "NtGdiEngStretchBltROP", "win32kfull.sys", "NtGdiEngStretchBltROP", 0x35C630U, false, "" },
    SyscallReferenceEntry{ 0x129DU, 6U, 442U, true, "NtGdiEngStrokeAndFillPath", "win32kfull.sys", "NtGdiEngStrokeAndFillPath", 0x35CC20U, false, "" },
    SyscallReferenceEntry{ 0x129EU, 4U, 443U, true, "NtGdiEngStrokePath", "win32kfull.sys", "NtGdiEngStrokePath", 0x35D000U, false, "" },
    SyscallReferenceEntry{ 0x129FU, 6U, 444U, true, "NtGdiEngTextOut", "win32kfull.sys", "NtGdiEngTextOut", 0x35D370U, false, "" },
    SyscallReferenceEntry{ 0x12A0U, 4U, 445U, true, "NtGdiEngTransparentBlt", "win32kfull.sys", "NtGdiEngTransparentBlt", 0x35D760U, false, "" },
    SyscallReferenceEntry{ 0x12A1U, 0U, 446U, true, "NtGdiEngUnlockSurface", "win32kfull.sys", "NtGdiEngUnlockSurface", 0x14B460U, false, "" },
    SyscallReferenceEntry{ 0x12A2U, 0U, 447U, true, "NtGdiEnsureDpiDepDefaultGuiFontForPlateau", "win32kfull.sys", "NtGdiEnsureDpiDepDefaultGuiFontForPlateau", 0x357940U, false, "" },
    SyscallReferenceEntry{ 0x12A3U, 4U, 448U, true, "NtGdiEnumFonts", "win32kfull.sys", "NtGdiEnumFonts", 0x73F50U, false, "" },
    SyscallReferenceEntry{ 0x12A4U, 0U, 449U, true, "NtGdiEnumObjects", "win32kfull.sys", "NtGdiEnumObjects", 0x227720U, false, "" },
    SyscallReferenceEntry{ 0x12A5U, 3U, 451U, true, "NtGdiEudcLoadUnloadLink", "win32kfull.sys", "NtGdiEudcLoadUnloadLink", 0x32AB20U, false, "" },
    SyscallReferenceEntry{ 0x12A6U, 1U, 456U, true, "NtGdiExtFloodFill", "win32kfull.sys", "NtGdiExtFloodFill", 0x159760U, false, "" },
    SyscallReferenceEntry{ 0x12A7U, 0U, 460U, true, "NtGdiFONTOBJ_cGetAllGlyphHandles", "win32kfull.sys", "NtGdiFONTOBJ_cGetAllGlyphHandles", 0x35D9D0U, false, "" },
    SyscallReferenceEntry{ 0x12A8U, 1U, 461U, true, "NtGdiFONTOBJ_cGetGlyphs", "win32kfull.sys", "NtGdiFONTOBJ_cGetGlyphs", 0x26A540U, false, "" },
    SyscallReferenceEntry{ 0x12A9U, 0U, 462U, true, "NtGdiFONTOBJ_pQueryGlyphAttrs", "win32kfull.sys", "NtGdiFONTOBJ_pQueryGlyphAttrs", 0x35DAF0U, false, "" },
    SyscallReferenceEntry{ 0x12AAU, 0U, 463U, true, "NtGdiFONTOBJ_pfdg", "win32kfull.sys", "NtGdiFONTOBJ_pfdg", 0x35DC90U, false, "" },
    SyscallReferenceEntry{ 0x12ABU, 0U, 464U, true, "NtGdiFONTOBJ_pifi", "win32kfull.sys", "NtGdiFONTOBJ_pifi", 0x6C880U, false, "" },
    SyscallReferenceEntry{ 0x12ACU, 0U, 465U, true, "NtGdiFONTOBJ_pvTrueTypeFontFile", "win32kfull.sys", "NtGdiFONTOBJ_pvTrueTypeFontFile", 0x6C6A0U, false, "" },
    SyscallReferenceEntry{ 0x12ADU, 0U, 466U, true, "NtGdiFONTOBJ_pxoGetXform", "win32kfull.sys", "NtGdiFONTOBJ_pxoGetXform", 0x6C640U, false, "" },
    SyscallReferenceEntry{ 0x12AEU, 0U, 467U, true, "NtGdiFONTOBJ_vGetInfo", "win32kfull.sys", "NtGdiFONTOBJ_vGetInfo", 0x1F4740U, false, "" },
    SyscallReferenceEntry{ 0x12AFU, 0U, 470U, true, "NtGdiFlattenPath", "win32kfull.sys", "NtGdiFlattenPath", 0x1615C0U, false, "" },
    SyscallReferenceEntry{ 0x12B0U, 0U, 472U, true, "NtGdiFontIsLinked", "win32kfull.sys", "NtGdiFontIsLinked", 0x188410U, false, "" },
    SyscallReferenceEntry{ 0x12B1U, 0U, 473U, true, "NtGdiForceUFIMapping", "win32kfull.sys", "NtGdiForceUFIMapping", 0x20DE20U, false, "" },
    SyscallReferenceEntry{ 0x12B2U, 1U, 474U, true, "NtGdiFrameRgn", "win32kfull.sys", "NtGdiFrameRgn", 0x1DE780U, false, "" },
    SyscallReferenceEntry{ 0x12B3U, 1U, 475U, true, "NtGdiFullscreenControl", "win32kfull.sys", "NtGdiFullscreenControl", 0x2A2350U, false, "" },
    SyscallReferenceEntry{ 0x12B4U, 0U, 480U, true, "NtGdiGetBitmapDpiScaleValue", "win32kfull.sys", "NtGdiGetBitmapDpiScaleValue", 0x357960U, false, "" },
    SyscallReferenceEntry{ 0x12B5U, 0U, 481U, true, "NtGdiGetBoundsRect", "win32kfull.sys", "NtGdiGetBoundsRect", 0x93BD0U, false, "" },
    SyscallReferenceEntry{ 0x12B6U, 0U, 482U, true, "NtGdiGetCOPPCompatibleOPMInformation", "win32kbase.sys", "NtGdiGetCOPPCompatibleOPMInformation", 0x1E3D50U, false, "" },
    SyscallReferenceEntry{ 0x12B7U, 0U, 483U, true, "NtGdiGetCertificate", "win32kbase.sys", "NtGdiGetCertificate", 0x1E3EA0U, false, "" },
    SyscallReferenceEntry{ 0x12B8U, 0U, 484U, true, "NtGdiGetCertificateByHandle", "win32kbase.sys", "NtGdiGetCertificateByHandle", 0x744F0U, false, "" },
    SyscallReferenceEntry{ 0x12B9U, 0U, 485U, true, "NtGdiGetCertificateSize", "win32kbase.sys", "NtGdiGetCertificateSize", 0x1E3FF0U, false, "" },
    SyscallReferenceEntry{ 0x12BAU, 0U, 486U, true, "NtGdiGetCertificateSizeByHandle", "win32kbase.sys", "NtGdiGetCertificateSizeByHandle", 0x758A0U, false, "" },
    SyscallReferenceEntry{ 0x12BBU, 2U, 487U, true, "NtGdiGetCharABCWidthsW", "win32kfull.sys", "NtGdiGetCharABCWidthsW", 0x187EC0U, false, "" },
    SyscallReferenceEntry{ 0x12BCU, 2U, 491U, true, "NtGdiGetCharacterPlacementW", "win32kfull.sys", "NtGdiGetCharacterPlacementW", 0x357A70U, false, "" },
    SyscallReferenceEntry{ 0x12BDU, 0U, 492U, true, "NtGdiGetColorAdjustment", "win32kfull.sys", "NtGdiGetColorAdjustment", 0x2128C0U, false, "" },
    SyscallReferenceEntry{ 0x12BEU, 0U, 493U, true, "NtGdiGetColorSpaceforBitmap", "win32kfull.sys", "NtGdiGetColorSpaceforBitmap", 0x32E6E0U, false, "" },
    SyscallReferenceEntry{ 0x12BFU, 0U, 494U, true, "NtGdiGetCurrentDpiInfo", "win32kbase.sys", "NtGdiGetCurrentDpiInfo", 0xB7EC0U, false, "" },
    SyscallReferenceEntry{ 0x12C0U, 0U, 495U, true, "NtGdiGetDCDpiScaleValue", "win32kfull.sys", "NtGdiGetDCDpiScaleValue", 0x283ED0U, false, "" },
    SyscallReferenceEntry{ 0x12C1U, 0U, 501U, true, "NtGdiGetDeviceCaps", "win32kbase.sys", "NtGdiGetDeviceCaps", 0x4DD40U, false, "" },
    SyscallReferenceEntry{ 0x12C2U, 0U, 502U, true, "NtGdiGetDeviceCapsAll", "win32kbase.sys", "NtGdiGetDeviceCapsAll", 0x10F740U, false, "" },
    SyscallReferenceEntry{ 0x12C3U, 0U, 503U, true, "NtGdiGetDeviceWidth", "win32kfull.sys", "NtGdiGetDeviceWidth", 0x1C4FA0U, false, "" },
    SyscallReferenceEntry{ 0x12C4U, 0U, 504U, true, "NtGdiGetDhpdev", "win32kfull.sys", "NtGdiGetDhpdev", 0x35DDF0U, false, "" },
    SyscallReferenceEntry{ 0x12C5U, 0U, 505U, true, "NtGdiGetETM", "win32kfull.sys", "NtGdiGetETM", 0x32E830U, false, "" },
    SyscallReferenceEntry{ 0x12C6U, 3U, 506U, true, "NtGdiGetEmbUFI", "win32kfull.sys", "NtGdiGetEmbUFI", 0x3580E0U, false, "" },
    SyscallReferenceEntry{ 0x12C7U, 0U, 507U, true, "NtGdiGetEmbedFonts", "win32kfull.sys", "NtGdiGetEmbedFonts", 0x358310U, false, "" },
    SyscallReferenceEntry{ 0x12C8U, 0U, 508U, true, "NtGdiGetEntry", "win32kbase.sys", "NtGdiGetEntry", 0x29E80U, false, "" },
    SyscallReferenceEntry{ 0x12C9U, 0U, 509U, true, "NtGdiGetEudcTimeStampEx", "win32kfull.sys", "NtGdiGetEudcTimeStampEx", 0x32ACE0U, false, "" },
    SyscallReferenceEntry{ 0x12CAU, 1U, 511U, true, "NtGdiGetFontFileData", "win32kfull.sys", "NtGdiGetFontFileData", 0x1C3D80U, false, "" },
    SyscallReferenceEntry{ 0x12CBU, 1U, 512U, true, "NtGdiGetFontFileInfo", "win32kfull.sys", "NtGdiGetFontFileInfo", 0x74450U, false, "" },
    SyscallReferenceEntry{ 0x12CCU, 3U, 513U, true, "NtGdiGetFontResourceInfoInternalW", "win32kfull.sys", "NtGdiGetFontResourceInfoInternalW", 0x358360U, false, "" },
    SyscallReferenceEntry{ 0x12CDU, 0U, 514U, true, "NtGdiGetFontUnicodeRanges", "win32kfull.sys", "NtGdiGetFontUnicodeRanges", 0x3585A0U, false, "" },
    SyscallReferenceEntry{ 0x12CEU, 1U, 515U, true, "NtGdiGetGlyphIndicesW", "win32kfull.sys", "NtGdiGetGlyphIndicesW", 0x1A4F30U, false, "" },
    SyscallReferenceEntry{ 0x12CFU, 2U, 516U, true, "NtGdiGetGlyphIndicesWInternal", "win32kfull.sys", "NtGdiGetGlyphIndicesWInternal", 0x1A4F60U, false, "" },
    SyscallReferenceEntry{ 0x12D0U, 4U, 517U, true, "NtGdiGetGlyphOutline", "win32kfull.sys", "NtGdiGetGlyphOutline", 0x188150U, false, "" },
    SyscallReferenceEntry{ 0x12D1U, 0U, 518U, true, "NtGdiGetKerningPairs", "win32kfull.sys", "NtGdiGetKerningPairs", 0x3586E0U, false, "" },
    SyscallReferenceEntry{ 0x12D2U, 0U, 519U, true, "NtGdiGetLinkedUFIs", "win32kfull.sys", "NtGdiGetLinkedUFIs", 0x3479B0U, false, "" },
    SyscallReferenceEntry{ 0x12D3U, 0U, 520U, true, "NtGdiGetMiterLimit", "win32kfull.sys", "NtGdiGetMiterLimit", 0x20FD80U, false, "" },
    SyscallReferenceEntry{ 0x12D4U, 0U, 521U, true, "NtGdiGetMonitorID", "win32kfull.sys", "NtGdiGetMonitorID", 0x1E02C0U, false, "" },
    SyscallReferenceEntry{ 0x12D5U, 0U, 524U, true, "NtGdiGetNumberOfPhysicalMonitors", "win32kfull.sys", "NtGdiGetNumberOfPhysicalMonitors", 0x219060U, false, "" },
    SyscallReferenceEntry{ 0x12D6U, 0U, 525U, true, "NtGdiGetOPMInformation", "win32kbase.sys", "NtGdiGetOPMInformation", 0x76410U, false, "" },
    SyscallReferenceEntry{ 0x12D7U, 0U, 526U, true, "NtGdiGetOPMRandomNumber", "win32kbase.sys", "NtGdiGetOPMRandomNumber", 0x771B0U, false, "" },
    SyscallReferenceEntry{ 0x12D8U, 0U, 527U, true, "NtGdiGetObjectBitmapHandle", "win32kfull.sys", "NtGdiGetObjectBitmapHandle", 0x358840U, false, "" },
    SyscallReferenceEntry{ 0x12D9U, 0U, 529U, true, "NtGdiGetPath", "win32kfull.sys", "NtGdiGetPath", 0x162220U, false, "" },
    SyscallReferenceEntry{ 0x12DAU, 0U, 530U, true, "NtGdiGetPerBandInfo", "win32kfull.sys", "NtGdiGetPerBandInfo", 0x132460U, false, "" },
    SyscallReferenceEntry{ 0x12DBU, 0U, 531U, true, "NtGdiGetPhysicalMonitorDescription", "win32kfull.sys", "NtGdiGetPhysicalMonitorDescription", 0x1FACE0U, false, "" },
    SyscallReferenceEntry{ 0x12DCU, 0U, 532U, true, "NtGdiGetPhysicalMonitorFromTarget", "win32kfull.sys", "NtGdiGetPhysicalMonitorFromTarget", 0x341FA0U, false, "" },
    SyscallReferenceEntry{ 0x12DDU, 0U, 533U, true, "NtGdiGetPhysicalMonitors", "win32kfull.sys", "NtGdiGetPhysicalMonitors", 0x21FBD0U, false, "" },
    SyscallReferenceEntry{ 0x12DEU, 1U, 535U, true, "NtGdiGetProcessSessionFonts", "win32kfull.sys", "NtGdiGetProcessSessionFonts", 0x20B390U, false, "" },
    SyscallReferenceEntry{ 0x12DFU, 0U, 536U, true, "NtGdiGetPublicFontTableChangeCookie", "win32kfull.sys", "NtGdiGetPublicFontTableChangeCookie", 0x1D1E70U, false, "" },
    SyscallReferenceEntry{ 0x12E0U, 0U, 539U, true, "NtGdiGetRealizationInfo", "win32kfull.sys", "NtGdiGetRealizationInfo", 0x185680U, false, "" },
    SyscallReferenceEntry{ 0x12E1U, 3U, 542U, true, "NtGdiGetServerMetaFileBits", "win32kfull.sys", "NtGdiGetServerMetaFileBits", 0x32E450U, false, "" },
    SyscallReferenceEntry{ 0x12E2U, 0U, 543U, true, "NtGdiGetSpoolMessage", "win32kfull.sys", "NtGdiGetSpoolMessage", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x12E3U, 1U, 544U, true, "NtGdiGetStats", "win32kfull.sys", "NtGdiGetStats", 0x284070U, false, "" },
    SyscallReferenceEntry{ 0x12E4U, 1U, 545U, true, "NtGdiGetStringBitmapW", "win32kfull.sys", "NtGdiGetStringBitmapW", 0x32AE30U, false, "" },
    SyscallReferenceEntry{ 0x12E5U, 0U, 546U, true, "NtGdiGetSuggestedOPMProtectedOutputArraySize", "win32kbase.sys", "NtGdiGetSuggestedOPMProtectedOutputArraySize", 0x74190U, false, "" },
    SyscallReferenceEntry{ 0x12E6U, 4U, 550U, true, "NtGdiGetTextExtentExW", "win32kfull.sys", "NtGdiGetTextExtentExW", 0x187660U, false, "" },
    SyscallReferenceEntry{ 0x12E7U, 2U, 554U, true, "NtGdiGetUFI", "win32kfull.sys", "NtGdiGetUFI", 0x358BB0U, false, "" },
    SyscallReferenceEntry{ 0x12E8U, 6U, 555U, true, "NtGdiGetUFIPathname", "win32kfull.sys", "NtGdiGetUFIPathname", 0x358DA0U, false, "" },
    SyscallReferenceEntry{ 0x12E9U, 2U, 557U, true, "NtGdiGradientFill", "win32kfull.sys", "NtGdiGradientFill", 0x9C420U, false, "" },
    SyscallReferenceEntry{ 0x12EAU, 0U, 558U, true, "NtGdiHLSurfGetInformation", "win32kfull.sys", "NtGdiHLSurfGetInformation", 0xC4860U, false, "" },
    SyscallReferenceEntry{ 0x12EBU, 0U, 559U, true, "NtGdiHLSurfSetInformation", "win32kfull.sys", "NtGdiHLSurfSetInformation", 0xC3D80U, false, "" },
    SyscallReferenceEntry{ 0x12ECU, 0U, 560U, true, "NtGdiHT_Get8BPPFormatPalette", "win32kfull.sys", "NtGdiHT_Get8BPPFormatPalette", 0x35DE30U, false, "" },
    SyscallReferenceEntry{ 0x12EDU, 2U, 561U, true, "NtGdiHT_Get8BPPMaskPalette", "win32kfull.sys", "NtGdiHT_Get8BPPMaskPalette", 0x35DEE0U, false, "" },
    SyscallReferenceEntry{ 0x12EEU, 4U, 563U, true, "NtGdiIcmBrushInfo", "win32kfull.sys", "NtGdiIcmBrushInfo", 0x35F440U, false, "" },
    SyscallReferenceEntry{ 0x12EFU, 0U, 564U, true, "NtGdiInit", "win32kbase.sys", "NtGdiInit", 0x1EB1B0U, false, "" },
    SyscallReferenceEntry{ 0x12F0U, 0U, 565U, true, "NtGdiInit2", "win32kbase.sys", "NtGdiInit2", 0x711A0U, false, "" },
    SyscallReferenceEntry{ 0x12F1U, 0U, 566U, true, "NtGdiInitSpool", "win32kfull.sys", "NtGdiInitSpool", 0x3471C0U, false, "" },
    SyscallReferenceEntry{ 0x12F2U, 1U, 570U, true, "NtGdiMakeFontDir", "win32kfull.sys", "NtGdiMakeFontDir", 0x1C1740U, false, "" },
    SyscallReferenceEntry{ 0x12F3U, 0U, 571U, true, "NtGdiMakeInfoDC", "win32kfull.sys", "NtGdiMakeInfoDC", 0x238450U, false, "" },
    SyscallReferenceEntry{ 0x12F4U, 0U, 572U, true, "NtGdiMakeObjectUnXferable", "win32kfull.sys", "NtGdiMakeObjectUnXferable", 0x347BE0U, false, "" },
    SyscallReferenceEntry{ 0x12F5U, 0U, 573U, true, "NtGdiMakeObjectXferable", "win32kfull.sys", "NtGdiMakeObjectXferable", 0x148A40U, false, "" },
    SyscallReferenceEntry{ 0x12F6U, 0U, 575U, true, "NtGdiMirrorWindowOrg", "win32kfull.sys", "NtGdiMirrorWindowOrg", 0x1CEE80U, false, "" },
    SyscallReferenceEntry{ 0x12F7U, 0U, 577U, true, "NtGdiMonoBitmap", "win32kfull.sys", "NtGdiMonoBitmap", 0x189310U, false, "" },
    SyscallReferenceEntry{ 0x12F8U, 0U, 578U, true, "NtGdiMoveTo", "win32kfull.sys", "NtGdiMoveTo", 0x3591E0U, false, "" },
    SyscallReferenceEntry{ 0x12F9U, 0U, 579U, true, "NtGdiOffsetClipRgn", "win32kfull.sys", "NtGdiOffsetClipRgn", 0x1D6D60U, false, "" },
    SyscallReferenceEntry{ 0x12FAU, 0U, 582U, true, "NtGdiPATHOBJ_bEnum", "win32kfull.sys", "NtGdiPATHOBJ_bEnum", 0x6B400U, false, "" },
    SyscallReferenceEntry{ 0x12FBU, 0U, 583U, true, "NtGdiPATHOBJ_bEnumClipLines", "win32kfull.sys", "NtGdiPATHOBJ_bEnumClipLines", 0x35DFF0U, false, "" },
    SyscallReferenceEntry{ 0x12FCU, 0U, 584U, true, "NtGdiPATHOBJ_vEnumStart", "win32kfull.sys", "NtGdiPATHOBJ_vEnumStart", 0x6B840U, false, "" },
    SyscallReferenceEntry{ 0x12FDU, 0U, 585U, true, "NtGdiPATHOBJ_vEnumStartClipLines", "win32kfull.sys", "NtGdiPATHOBJ_vEnumStartClipLines", 0x35E160U, false, "" },
    SyscallReferenceEntry{ 0x12FEU, 0U, 586U, true, "NtGdiPATHOBJ_vGetBounds", "win32kfull.sys", "NtGdiPATHOBJ_vGetBounds", 0x6A150U, false, "" },
    SyscallReferenceEntry{ 0x12FFU, 0U, 588U, true, "NtGdiPathToRegion", "win32kfull.sys", "NtGdiPathToRegion", 0x1630D0U, false, "" },
    SyscallReferenceEntry{ 0x1300U, 7U, 589U, true, "NtGdiPlgBlt", "win32kfull.sys", "NtGdiPlgBlt", 0x3225B0U, false, "" },
    SyscallReferenceEntry{ 0x1301U, 0U, 590U, true, "NtGdiPolyDraw", "win32kfull.sys", "NtGdiPolyDraw", 0x193610U, false, "" },
    SyscallReferenceEntry{ 0x1302U, 0U, 593U, true, "NtGdiPolyTextOutW", "win32kfull.sys", "NtGdiPolyTextOutW", 0x3592B0U, false, "" },
    SyscallReferenceEntry{ 0x1303U, 0U, 594U, true, "NtGdiPtInRegion", "win32kfull.sys", "NtGdiPtInRegion", 0x284090U, false, "" },
    SyscallReferenceEntry{ 0x1304U, 0U, 595U, true, "NtGdiPtVisible", "win32kfull.sys", "NtGdiPtVisible", 0x1F9E80U, false, "" },
    SyscallReferenceEntry{ 0x1305U, 0U, 597U, true, "NtGdiQueryFonts", "win32kfull.sys", "NtGdiQueryFonts", 0x359740U, false, "" },
    SyscallReferenceEntry{ 0x1306U, 2U, 602U, true, "NtGdiRemoveFontResourceW", "win32kfull.sys", "NtGdiRemoveFontResourceW", 0x171830U, false, "" },
    SyscallReferenceEntry{ 0x1307U, 0U, 603U, true, "NtGdiRemoveMergeFont", "win32kfull.sys", "NtGdiRemoveMergeFont", 0x347D40U, false, "" },
    SyscallReferenceEntry{ 0x1308U, 1U, 604U, true, "NtGdiResetDC", "win32kfull.sys", "NtGdiResetDC", 0x2225B0U, false, "" },
    SyscallReferenceEntry{ 0x1309U, 0U, 605U, true, "NtGdiResizePalette", "win32kfull.sys", "NtGdiResizePalette", 0x264BE0U, false, "" },
    SyscallReferenceEntry{ 0x130AU, 3U, 607U, true, "NtGdiRoundRect", "win32kfull.sys", "NtGdiRoundRect", 0x1632A0U, false, "" },
    SyscallReferenceEntry{ 0x130BU, 0U, 608U, true, "NtGdiSTROBJ_bEnum", "win32kfull.sys", "NtGdiSTROBJ_bEnum", 0x226000U, false, "" },
    SyscallReferenceEntry{ 0x130CU, 0U, 609U, true, "NtGdiSTROBJ_bEnumPositionsOnly", "win32kfull.sys", "NtGdiSTROBJ_bEnumPositionsOnly", 0x225FE0U, false, "" },
    SyscallReferenceEntry{ 0x130DU, 0U, 610U, true, "NtGdiSTROBJ_bGetAdvanceWidths", "win32kfull.sys", "NtGdiSTROBJ_bGetAdvanceWidths", 0x1FB820U, false, "" },
    SyscallReferenceEntry{ 0x130EU, 0U, 611U, true, "NtGdiSTROBJ_dwGetCodePage", "win32kfull.sys", "NtGdiSTROBJ_dwGetCodePage", 0x35E290U, false, "" },
    SyscallReferenceEntry{ 0x130FU, 0U, 612U, true, "NtGdiSTROBJ_vEnumStart", "win32kfull.sys", "NtGdiSTROBJ_vEnumStart", 0x1FB7B0U, false, "" },
    SyscallReferenceEntry{ 0x1310U, 0U, 614U, true, "NtGdiScaleRgn", "win32kfull.sys", "NtGdiScaleRgn", 0xE0C90U, false, "" },
    SyscallReferenceEntry{ 0x1311U, 0U, 615U, true, "NtGdiScaleValues", "win32kfull.sys", "NtGdiScaleValues", 0x359890U, false, "" },
    SyscallReferenceEntry{ 0x1312U, 2U, 616U, true, "NtGdiScaleViewportExtEx", "win32kfull.sys", "NtGdiScaleViewportExtEx", 0x1CECF0U, false, "" },
    SyscallReferenceEntry{ 0x1313U, 2U, 617U, true, "NtGdiScaleWindowExtEx", "win32kfull.sys", "NtGdiScaleWindowExtEx", 0x1CE940U, false, "" },
    SyscallReferenceEntry{ 0x1314U, 0U, 619U, true, "NtGdiSelectBrush", "win32kfull.sys", "NtGdiSelectBrush", 0x359A00U, false, "" },
    SyscallReferenceEntry{ 0x1315U, 0U, 620U, true, "NtGdiSelectClipPath", "win32kfull.sys", "NtGdiSelectClipPath", 0x1619A0U, false, "" },
    SyscallReferenceEntry{ 0x1316U, 0U, 622U, true, "NtGdiSelectPen", "win32kfull.sys", "NtGdiSelectPen", 0x359A70U, false, "" },
    SyscallReferenceEntry{ 0x1317U, 0U, 623U, true, "NtGdiSetBitmapAttributes", "win32kfull.sys", "NtGdiSetBitmapAttributes", 0x1E4B30U, false, "" },
    SyscallReferenceEntry{ 0x1318U, 0U, 627U, true, "NtGdiSetBrushAttributes", "win32kfull.sys", "NtGdiSetBrushAttributes", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x1319U, 0U, 629U, true, "NtGdiSetColorAdjustment", "win32kfull.sys", "NtGdiSetColorAdjustment", 0x359AE0U, false, "" },
    SyscallReferenceEntry{ 0x131AU, 0U, 630U, true, "NtGdiSetColorSpace", "win32kfull.sys", "NtGdiSetColorSpace", 0x35F820U, false, "" },
    SyscallReferenceEntry{ 0x131BU, 0U, 633U, true, "NtGdiSetFontXform", "win32kfull.sys", "NtGdiSetFontXform", 0x1C1F50U, false, "" },
    SyscallReferenceEntry{ 0x131CU, 0U, 634U, true, "NtGdiSetIcmMode", "win32kfull.sys", "NtGdiSetIcmMode", 0x180240U, false, "" },
    SyscallReferenceEntry{ 0x131DU, 0U, 636U, true, "NtGdiSetLinkedUFIs", "win32kfull.sys", "NtGdiSetLinkedUFIs", 0x1F3830U, false, "" },
    SyscallReferenceEntry{ 0x131EU, 0U, 637U, true, "NtGdiSetMagicColors", "win32kfull.sys", "NtGdiSetMagicColors", 0x2840B0U, false, "" },
    SyscallReferenceEntry{ 0x131FU, 0U, 640U, true, "NtGdiSetOPMSigningKeyAndSequenceNumbers", "win32kbase.sys", "NtGdiSetOPMSigningKeyAndSequenceNumbers", 0x76C90U, false, "" },
    SyscallReferenceEntry{ 0x1320U, 0U, 641U, true, "NtGdiSetPUMPDOBJ", "win32kfull.sys", "NtGdiSetPUMPDOBJ", 0x1F8DF0U, false, "" },
    SyscallReferenceEntry{ 0x1321U, 0U, 643U, true, "NtGdiSetPixelFormat", "win32kfull.sys", "NtGdiSetPixelFormat", 0x35FF20U, false, "" },
    SyscallReferenceEntry{ 0x1322U, 1U, 644U, true, "NtGdiSetRectRgn", "win32kbase.sys", "NtGdiSetRectRgn", 0x1E2DF0U, false, "" },
    SyscallReferenceEntry{ 0x1323U, 0U, 645U, true, "NtGdiSetSizeDevice", "win32kfull.sys", "NtGdiSetSizeDevice", 0x1F9610U, false, "" },
    SyscallReferenceEntry{ 0x1324U, 0U, 646U, true, "NtGdiSetSystemPaletteUse", "win32kfull.sys", "NtGdiSetSystemPaletteUse", 0x359CE0U, false, "" },
    SyscallReferenceEntry{ 0x1325U, 0U, 647U, true, "NtGdiSetTextJustification", "win32kfull.sys", "NtGdiSetTextJustification", 0x32F2E0U, false, "" },
    SyscallReferenceEntry{ 0x1326U, 0U, 648U, true, "NtGdiSetUMPDSandboxState", "win32kfull.sys", "NtGdiSetUMPDSandboxState", 0x35E300U, false, "" },
    SyscallReferenceEntry{ 0x1327U, 0U, 650U, true, "NtGdiStartDoc", "win32kfull.sys", "NtGdiStartDoc", 0x347E10U, false, "" },
    SyscallReferenceEntry{ 0x1328U, 0U, 651U, true, "NtGdiStartPage", "win32kfull.sys", "NtGdiStartPage", 0x21F690U, false, "" },
    SyscallReferenceEntry{ 0x1329U, 0U, 654U, true, "NtGdiStrokeAndFillPath", "win32kfull.sys", "NtGdiStrokeAndFillPath", 0x269050U, false, "" },
    SyscallReferenceEntry{ 0x132AU, 0U, 655U, true, "NtGdiStrokePath", "win32kfull.sys", "NtGdiStrokePath", 0x162760U, false, "" },
    SyscallReferenceEntry{ 0x132BU, 0U, 656U, true, "NtGdiSwapBuffers", "win32kfull.sys", "NtGdiSwapBuffers", 0x3601B0U, false, "" },
    SyscallReferenceEntry{ 0x132CU, 7U, 658U, true, "NtGdiTransparentBlt", "win32kfull.sys", "NtGdiTransparentBlt", 0xE1BA0U, false, "" },
    SyscallReferenceEntry{ 0x132DU, 0U, 659U, true, "NtGdiUMPDEngFreeUserMem", "win32kfull.sys", "NtGdiUMPDEngFreeUserMem", 0x35E340U, false, "" },
    SyscallReferenceEntry{ 0x132EU, 0U, 660U, true, "NtGdiUnloadPrinterDriver", "win32kfull.sys", "NtGdiUnloadPrinterDriver", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x132FU, 0U, 661U, true, "NtGdiUnmapMemFont", "win32kfull.sys", "NtGdiUnmapMemFont", 0x2466E0U, false, "" },
    SyscallReferenceEntry{ 0x1330U, 0U, 663U, true, "NtGdiUpdateColors", "win32kfull.sys", "NtGdiUpdateColors", 0x32DF70U, false, "" },
    SyscallReferenceEntry{ 0x1331U, 0U, 664U, true, "NtGdiUpdateTransform", "win32kfull.sys", "NtGdiUpdateTransform", 0x35F9B0U, false, "" },
    SyscallReferenceEntry{ 0x1332U, 0U, 665U, true, "NtGdiWaitForTextReady", "win32kfull.sys", "NtGdiWaitForTextReady", 0x236990U, false, "" },
    SyscallReferenceEntry{ 0x1333U, 0U, 666U, true, "NtGdiWidenPath", "win32kfull.sys", "NtGdiWidenPath", 0x162000U, false, "" },
    SyscallReferenceEntry{ 0x1334U, 1U, 667U, true, "NtGdiXFORMOBJ_bApplyXform", "win32kfull.sys", "NtGdiXFORMOBJ_bApplyXform", 0x6CA20U, false, "" },
    SyscallReferenceEntry{ 0x1335U, 0U, 668U, true, "NtGdiXFORMOBJ_iGetXform", "win32kfull.sys", "NtGdiXFORMOBJ_iGetXform", 0x6C480U, false, "" },
    SyscallReferenceEntry{ 0x1336U, 0U, 669U, true, "NtGdiXLATEOBJ_cGetPalette", "win32kfull.sys", "NtGdiXLATEOBJ_cGetPalette", 0x26A8A0U, false, "" },
    SyscallReferenceEntry{ 0x1337U, 0U, 1064U, true, "NtUserGetOwnerTransformedMonitorRect", "win32kfull.sys", "NtUserGetOwnerTransformedMonitorRect", 0x2ACCB0U, false, "" },
    SyscallReferenceEntry{ 0x1338U, 0U, 670U, true, "NtGdiXLATEOBJ_hGetColorTransform", "win32kfull.sys", "NtGdiXLATEOBJ_hGetColorTransform", 0x35E3F0U, false, "" },
    SyscallReferenceEntry{ 0x1339U, 0U, 671U, true, "NtGdiXLATEOBJ_iXlate", "win32kfull.sys", "NtGdiXLATEOBJ_iXlate", 0x6A0D0U, false, "" },
    SyscallReferenceEntry{ 0x133AU, 0U, 672U, true, "NtHWCursorUpdatePointer", "win32kfull.sys", "NtHWCursorUpdatePointer", 0x2840D0U, false, "" },
    SyscallReferenceEntry{ 0x133BU, 1U, 673U, true, "NtInputSpaceRegionFromPoint", "win32kbase.sys", "NtInputSpaceRegionFromPoint", 0x1D3D20U, false, "" },
    SyscallReferenceEntry{ 0x133CU, 0U, 674U, true, "NtIsOneCoreTransformMode", "win32kbase.sys", "NtIsOneCoreTransformMode", 0x12F190U, false, "" },
    SyscallReferenceEntry{ 0x133DU, 0U, 675U, true, "NtKSTInitialize", "win32kbase.sys", "NtKSTInitialize", 0x1D3E80U, false, "" },
    SyscallReferenceEntry{ 0x133EU, 0U, 676U, true, "NtKSTWait", "win32kbase.sys", "NtKSTWait", 0xD50B0U, false, "" },
    SyscallReferenceEntry{ 0x133FU, 0U, 677U, true, "NtMITAccessibilityTimerNotification", "win32kbase.sys", "NtMITAccessibilityTimerNotification", 0x1D3FF0U, false, "" },
    SyscallReferenceEntry{ 0x1340U, 0U, 678U, true, "NtMITActivateInputProcessing", "win32kbase.sys", "NtMITActivateInputProcessing", 0x1D40E0U, false, "" },
    SyscallReferenceEntry{ 0x1341U, 0U, 679U, true, "NtMITConfigureVirtualTouchpad", "win32kbase.sys", "NtMITConfigureVirtualTouchpad", 0x1D4200U, false, "" },
    SyscallReferenceEntry{ 0x1342U, 0U, 680U, true, "NtMITCoreMsgKOpenConnectionTo", "win32kbase.sys", "NtMITCoreMsgKOpenConnectionTo", 0x123580U, false, "" },
    SyscallReferenceEntry{ 0x1343U, 0U, 681U, true, "NtMITDeactivateInputProcessing", "win32kbase.sys", "NtMITDeactivateInputProcessing", 0x1D4420U, false, "" },
    SyscallReferenceEntry{ 0x1344U, 0U, 682U, true, "NtMITDisableMouseIntercept", "win32kbase.sys", "NtMITDisableMouseIntercept", 0x1D4500U, false, "" },
    SyscallReferenceEntry{ 0x1345U, 0U, 683U, true, "NtMITDispatchCompletion", "win32kbase.sys", "NtMITDispatchCompletion", 0x15420U, false, "" },
    SyscallReferenceEntry{ 0x1346U, 0U, 684U, true, "NtMITEnableMouseIntercept", "win32kbase.sys", "NtMITEnableMouseIntercept", 0x1D4600U, false, "" },
    SyscallReferenceEntry{ 0x1347U, 0U, 685U, true, "NtMITGetCursorUpdateHandle", "win32kbase.sys", "NtMITGetCursorUpdateHandle", 0x182D30U, false, "" },
    SyscallReferenceEntry{ 0x1348U, 0U, 686U, true, "NtMITInitMinuserThread", "win32kbase.sys", "NtMITInitMinuserThread", 0x1D4720U, false, "" },
    SyscallReferenceEntry{ 0x1349U, 0U, 687U, true, "NtMITMinuserSetInputTransformOffset", "win32k.sys", "NtMITMinuserSetInputTransformOffset", 0x25748U, false, "" },
    SyscallReferenceEntry{ 0x134AU, 0U, 688U, true, "NtMITMinuserWindowDestroyed", "win32kbase.sys", "NtMITMinuserWindowDestroyed", 0x1D4960U, false, "" },
    SyscallReferenceEntry{ 0x134BU, 0U, 689U, true, "NtMITPostMouseInputMessage", "win32kbase.sys", "NtMITPostMouseInputMessage", 0x1D4A90U, false, "" },
    SyscallReferenceEntry{ 0x134CU, 1U, 690U, true, "NtMITPostThreadEventMessage", "win32kbase.sys", "NtMITPostThreadEventMessage", 0x1D4C10U, false, "" },
    SyscallReferenceEntry{ 0x134DU, 1U, 691U, true, "NtMITPostWindowEventMessage", "win32kbase.sys", "NtMITPostWindowEventMessage", 0x1D4D80U, false, "" },
    SyscallReferenceEntry{ 0x134EU, 2U, 692U, true, "NtMITPrepareReceiveInputMessage", "win32k.sys", "NtMITPrepareReceiveInputMessage", 0x257A0U, false, "" },
    SyscallReferenceEntry{ 0x134FU, 0U, 693U, true, "NtMITPrepareSendInputMessage", "win32k.sys", "NtMITPrepareSendInputMessage", 0x25824U, false, "" },
    SyscallReferenceEntry{ 0x1350U, 0U, 694U, true, "NtMITProcessDelegateCapturedPointers", "win32k.sys", "NtMITProcessDelegateCapturedPointers", 0x25884U, false, "" },
    SyscallReferenceEntry{ 0x1351U, 0U, 695U, true, "NtMITSetInputCallbacks", "win32kbase.sys", "NtMITSetInputCallbacks", 0x1D4F00U, false, "" },
    SyscallReferenceEntry{ 0x1352U, 0U, 696U, true, "NtMITSetInputDelegationMode", "win32kbase.sys", "NtMITSetInputDelegationMode", 0x1D5020U, false, "" },
    SyscallReferenceEntry{ 0x1353U, 0U, 697U, true, "NtMITSetInputObservationState", "win32kbase.sys", "NtMITSetInputObservationState", 0x1D5230U, false, "" },
    SyscallReferenceEntry{ 0x1354U, 0U, 698U, true, "NtMITSetKeyboardInputRoutingPolicy", "win32kbase.sys", "NtMITSetKeyboardInputRoutingPolicy", 0x17C520U, false, "" },
    SyscallReferenceEntry{ 0x1355U, 0U, 699U, true, "NtMITSetKeyboardOverriderState", "win32kbase.sys", "NtMITSetKeyboardOverriderState", 0x1D5280U, false, "" },
    SyscallReferenceEntry{ 0x1356U, 0U, 700U, true, "NtMITSetLastInputRecipient", "win32kbase.sys", "NtMITSetLastInputRecipient", 0x1D52D0U, false, "" },
    SyscallReferenceEntry{ 0x1357U, 0U, 701U, true, "NtMITSynthesizeKeyboardInput", "win32kbase.sys", "NtMITSynthesizeKeyboardInput", 0xD54D0U, false, "" },
    SyscallReferenceEntry{ 0x1358U, 0U, 702U, true, "NtMITSynthesizeMouseInput", "win32kbase.sys", "NtMITSynthesizeMouseInput", 0x1D5340U, false, "" },
    SyscallReferenceEntry{ 0x1359U, 0U, 703U, true, "NtMITSynthesizeTouchInput", "win32kbase.sys", "NtMITSynthesizeTouchInput", 0x1D5540U, false, "" },
    SyscallReferenceEntry{ 0x135AU, 0U, 704U, true, "NtMITUninitMinuserThread", "win32kbase.sys", "NtMITUninitMinuserThread", 0x1D56F0U, false, "" },
    SyscallReferenceEntry{ 0x135BU, 1U, 705U, true, "NtMITUpdateInputGlobals", "win32kbase.sys", "NtMITUpdateInputGlobals", 0xD5350U, false, "" },
    SyscallReferenceEntry{ 0x135CU, 3U, 706U, true, "NtMapVisualRelativePoints", "win32kbase.sys", "NtMapVisualRelativePoints", 0x1C21C0U, false, "" },
    SyscallReferenceEntry{ 0x135DU, 0U, 707U, true, "NtMinGetInputTransform", "win32k.sys", "NtMinGetInputTransform", 0x24420U, false, "" },
    SyscallReferenceEntry{ 0x135EU, 0U, 708U, true, "NtMinInteropCoreMessagingWithInput", "win32k.sys", "NtMinInteropCoreMessagingWithInput", 0x2447CU, false, "" },
    SyscallReferenceEntry{ 0x135FU, 5U, 709U, true, "NtMinQPeekForInput", "win32k.sys", "NtMinQPeekForInput", 0x244B8U, false, "" },
    SyscallReferenceEntry{ 0x1360U, 0U, 710U, true, "NtMinQSuspendInputProcessing", "win32k.sys", "NtMinQSuspendInputProcessing", 0x24560U, false, "" },
    SyscallReferenceEntry{ 0x1361U, 0U, 711U, true, "NtMinQUpdateWakeMask", "win32k.sys", "NtMinQUpdateWakeMask", 0x24598U, false, "" },
    SyscallReferenceEntry{ 0x1362U, 0U, 712U, true, "NtModerncoreBeginLayoutUpdate", "win32k.sys", "NtModerncoreBeginLayoutUpdate", 0x258C0U, false, "" },
    SyscallReferenceEntry{ 0x1363U, 0U, 713U, true, "NtModerncoreCreateDCompositionHwndTarget", "win32k.sys", "NtModerncoreCreateDCompositionHwndTarget", 0x25908U, false, "" },
    SyscallReferenceEntry{ 0x1364U, 0U, 714U, true, "NtModerncoreCreateGDIHwndTarget", "win32k.sys", "NtModerncoreCreateGDIHwndTarget", 0x25AC0U, false, "" },
    SyscallReferenceEntry{ 0x1365U, 0U, 715U, true, "NtModerncoreDestroyDCompositionHwndTarget", "win32k.sys", "NtModerncoreDestroyDCompositionHwndTarget", 0x25970U, false, "" },
    SyscallReferenceEntry{ 0x1366U, 0U, 716U, true, "NtModerncoreDestroyGDIHwndTarget", "win32k.sys", "NtModerncoreDestroyGDIHwndTarget", 0x25B18U, false, "" },
    SyscallReferenceEntry{ 0x1367U, 0U, 717U, true, "NtModerncoreEnableResizeLayoutSynchronization", "win32k.sys", "NtModerncoreEnableResizeLayoutSynchronization", 0x259C8U, false, "" },
    SyscallReferenceEntry{ 0x1368U, 0U, 718U, true, "NtModerncoreGetNavigationWindowVisual", "win32k.sys", "NtModerncoreGetNavigationWindowVisual", 0x25B60U, false, "" },
    SyscallReferenceEntry{ 0x1369U, 0U, 719U, true, "NtModerncoreGetResizeDCompositionSynchronizationObject", "win32k.sys", "NtModerncoreGetResizeDCompositionSynchronizationObject", 0x25A20U, false, "" },
    SyscallReferenceEntry{ 0x136AU, 0U, 720U, true, "NtModerncoreGetWindowContentVisual", "win32k.sys", "NtModerncoreGetWindowContentVisual", 0x25BB8U, false, "" },
    SyscallReferenceEntry{ 0x136BU, 0U, 721U, true, "NtModerncoreIdleTimerThread", "win32k.sys", "NtModerncoreIdleTimerThread", 0x25C20U, false, "" },
    SyscallReferenceEntry{ 0x136CU, 0U, 722U, true, "NtModerncoreIsResizeLayoutSynchronizationEnabled", "win32k.sys", "NtModerncoreIsResizeLayoutSynchronizationEnabled", 0x25A78U, false, "" },
    SyscallReferenceEntry{ 0x136DU, 0U, 723U, true, "NtModerncoreProcessConnect", "win32k.sys", "NtModerncoreProcessConnect", 0x25C54U, false, "" },
    SyscallReferenceEntry{ 0x136EU, 0U, 724U, true, "NtModerncoreRegisterEnhancedNavigationWindowHandle", "win32k.sys", "NtModerncoreRegisterEnhancedNavigationWindowHandle", 0x25CA4U, false, "" },
    SyscallReferenceEntry{ 0x136FU, 0U, 725U, true, "NtModerncoreRegisterNavigationWindowHandle", "win32k.sys", "NtModerncoreRegisterNavigationWindowHandle", 0x25CECU, false, "" },
    SyscallReferenceEntry{ 0x1370U, 0U, 726U, true, "NtModerncoreSetNavigationServiceSid", "win32k.sys", "NtModerncoreSetNavigationServiceSid", 0x25D34U, false, "" },
    SyscallReferenceEntry{ 0x1371U, 0U, 727U, true, "NtModerncoreUnregisterNavigationWindowHandle", "win32k.sys", "NtModerncoreUnregisterNavigationWindowHandle", 0x25D70U, false, "" },
    SyscallReferenceEntry{ 0x1372U, 0U, 728U, true, "NtNotifyPresentToCompositionSurface", "dxgkrnl.sys", "NtNotifyPresentToCompositionSurface", 0x19760U, false, "" },
    SyscallReferenceEntry{ 0x1373U, 0U, 729U, true, "NtOpenCompositionSurfaceDirtyRegion", "dxgkrnl.sys", "NtOpenCompositionSurfaceDirtyRegion", 0x172B0U, false, "" },
    SyscallReferenceEntry{ 0x1374U, 0U, 730U, true, "NtOpenCompositionSurfaceRealizationInfo", "dxgkrnl.sys", "NtOpenCompositionSurfaceRealizationInfo", 0x16520U, false, "" },
    SyscallReferenceEntry{ 0x1375U, 0U, 731U, true, "NtOpenCompositionSurfaceSectionInfo", "dxgkrnl.sys", "NtOpenCompositionSurfaceSectionInfo", 0xA2520U, false, "" },
    SyscallReferenceEntry{ 0x1376U, 0U, 732U, true, "NtQueryCompositionInputIsImplicit", "win32kbase.sys", "NtQueryCompositionInputIsImplicit", 0x14ED00U, false, "" },
    SyscallReferenceEntry{ 0x1377U, 0U, 733U, true, "NtQueryCompositionInputQueueAndTransform", "win32kbase.sys", "NtQueryCompositionInputQueueAndTransform", 0x35FB0U, false, "" },
    SyscallReferenceEntry{ 0x1378U, 0U, 734U, true, "NtQueryCompositionInputSink", "win32kbase.sys", "NtQueryCompositionInputSink", 0xD4E40U, false, "" },
    SyscallReferenceEntry{ 0x1379U, 0U, 735U, true, "NtQueryCompositionInputSinkLuid", "win32kbase.sys", "NtQueryCompositionInputSinkLuid", 0x36F00U, false, "" },
    SyscallReferenceEntry{ 0x137AU, 0U, 736U, true, "NtQueryCompositionInputSinkViewId", "win32kbase.sys", "NtQueryCompositionInputSinkViewId", 0x15AC30U, false, "" },
    SyscallReferenceEntry{ 0x137BU, 0U, 737U, true, "NtQueryCompositionSurfaceBinding", "dxgkrnl.sys", "NtQueryCompositionSurfaceBinding", 0x16E30U, false, "" },
    SyscallReferenceEntry{ 0x137CU, 0U, 738U, true, "NtQueryCompositionSurfaceFrameRate", "dxgkrnl.sys", "NtQueryCompositionSurfaceFrameRate", 0x3DF10U, false, "" },
    SyscallReferenceEntry{ 0x137DU, 1U, 739U, true, "NtQueryCompositionSurfaceHDRMetaData", "dxgkrnl.sys", "NtQueryCompositionSurfaceHDRMetaData", 0x15260U, false, "" },
    SyscallReferenceEntry{ 0x137EU, 0U, 740U, true, "NtQueryCompositionSurfaceRenderingRealization", "dxgkrnl.sys", "NtQueryCompositionSurfaceRenderingRealization", 0x170E0U, false, "" },
    SyscallReferenceEntry{ 0x137FU, 0U, 741U, true, "NtQueryCompositionSurfaceStatistics", "dxgkrnl.sys", "NtQueryCompositionSurfaceStatistics", 0x37AE0U, false, "" },
    SyscallReferenceEntry{ 0x1380U, 4U, 742U, true, "NtRIMAddInputObserver", "win32kbase.sys", "NtRIMAddInputObserver", 0x1F0F30U, false, "" },
    SyscallReferenceEntry{ 0x1381U, 0U, 743U, true, "NtRIMAreSiblingDevices", "win32kbase.sys", "NtRIMAreSiblingDevices", 0x1F1190U, false, "" },
    SyscallReferenceEntry{ 0x1382U, 5U, 744U, true, "NtRIMDeviceIoControl", "win32kbase.sys", "NtRIMDeviceIoControl", 0x1F11F0U, false, "" },
    SyscallReferenceEntry{ 0x1383U, 0U, 745U, true, "NtRIMEnableMonitorMappingForDevice", "win32kbase.sys", "NtRIMEnableMonitorMappingForDevice", 0x1F1470U, false, "" },
    SyscallReferenceEntry{ 0x1384U, 0U, 746U, true, "NtRIMFreeInputBuffer", "win32kbase.sys", "NtRIMFreeInputBuffer", 0x1F15B0U, false, "" },
    SyscallReferenceEntry{ 0x1385U, 0U, 747U, true, "NtRIMGetDevicePreparsedData", "win32kbase.sys", "NtRIMGetDevicePreparsedData", 0x17B630U, false, "" },
    SyscallReferenceEntry{ 0x1386U, 0U, 748U, true, "NtRIMGetDevicePreparsedDataLockfree", "win32kbase.sys", "NtRIMGetDevicePreparsedDataLockfree", 0x1F15D0U, false, "" },
    SyscallReferenceEntry{ 0x1387U, 0U, 749U, true, "NtRIMGetDeviceProperties", "win32kbase.sys", "NtRIMGetDeviceProperties", 0x16F3F0U, false, "" },
    SyscallReferenceEntry{ 0x1388U, 0U, 750U, true, "NtRIMGetDevicePropertiesLockfree", "win32kbase.sys", "NtRIMGetDevicePropertiesLockfree", 0x1F15F0U, false, "" },
    SyscallReferenceEntry{ 0x1389U, 0U, 751U, true, "NtRIMGetPhysicalDeviceRect", "win32kbase.sys", "NtRIMGetPhysicalDeviceRect", 0x1F1610U, false, "" },
    SyscallReferenceEntry{ 0x138AU, 0U, 752U, true, "NtRIMGetSourceProcessId", "win32kbase.sys", "NtRIMGetSourceProcessId", 0x16DAA0U, false, "" },
    SyscallReferenceEntry{ 0x138BU, 0U, 753U, true, "NtRIMObserveNextInput", "win32kbase.sys", "NtRIMObserveNextInput", 0x1F1660U, false, "" },
    SyscallReferenceEntry{ 0x138CU, 0U, 754U, true, "NtRIMOnAsyncPnpWorkNotification", "win32kbase.sys", "NtRIMOnAsyncPnpWorkNotification", 0x1E950U, false, "" },
    SyscallReferenceEntry{ 0x138DU, 0U, 755U, true, "NtRIMOnPnpNotification", "win32kbase.sys", "NtRIMOnPnpNotification", 0x12C440U, false, "" },
    SyscallReferenceEntry{ 0x138EU, 0U, 756U, true, "NtRIMOnTimerNotification", "win32kbase.sys", "NtRIMOnTimerNotification", 0x1F1680U, false, "" },
    SyscallReferenceEntry{ 0x138FU, 0U, 757U, true, "NtRIMQueryDevicePath", "win32kbase.sys", "NtRIMQueryDevicePath", 0x1F17B0U, false, "" },
    SyscallReferenceEntry{ 0x1390U, 3U, 758U, true, "NtRIMReadInput", "win32kbase.sys", "NtRIMReadInput", 0x152010U, false, "" },
    SyscallReferenceEntry{ 0x1391U, 6U, 760U, true, "NtRIMRegisterForInputEx", "win32kfull.sys", "NtRIMRegisterForInputEx", 0x220230U, false, "" },
    SyscallReferenceEntry{ 0x1392U, 0U, 761U, true, "NtRIMRemoveInputObserver", "win32kbase.sys", "NtRIMRemoveInputObserver", 0x1F1A90U, false, "" },
    SyscallReferenceEntry{ 0x1393U, 0U, 762U, true, "NtRIMSetDeadzoneRotation", "win32kbase.sys", "NtRIMSetDeadzoneRotation", 0x1F1AB0U, false, "" },
    SyscallReferenceEntry{ 0x1394U, 0U, 763U, true, "NtRIMSetExtendedDeviceProperty", "win32kbase.sys", "NtRIMSetExtendedDeviceProperty", 0x1F1B20U, false, "" },
    SyscallReferenceEntry{ 0x1395U, 0U, 764U, true, "NtRIMSetTestModeStatus", "win32kbase.sys", "NtRIMSetTestModeStatus", 0x1F1C10U, false, "" },
    SyscallReferenceEntry{ 0x1396U, 0U, 765U, true, "NtRIMUnregisterForInput", "win32kbase.sys", "NtRIMUnregisterForInput", 0x1F1C40U, false, "" },
    SyscallReferenceEntry{ 0x1397U, 0U, 766U, true, "NtRIMUpdateInputObserverRegistration", "win32kbase.sys", "NtRIMUpdateInputObserverRegistration", 0x1F1D70U, false, "" },
    SyscallReferenceEntry{ 0x1398U, 0U, 767U, true, "NtSetCompositionSurfaceAnalogExclusive", "dxgkrnl.sys", "NtSetCompositionSurfaceAnalogExclusive", 0xA2730U, false, "" },
    SyscallReferenceEntry{ 0x1399U, 1U, 768U, true, "NtSetCompositionSurfaceBufferUsage", "dxgkrnl.sys", "NtSetCompositionSurfaceBufferUsage", 0x4B8D0U, false, "" },
    SyscallReferenceEntry{ 0x139AU, 0U, 769U, true, "NtSetCompositionSurfaceDirectFlipState", "dxgkrnl.sys", "NtSetCompositionSurfaceDirectFlipState", 0x56D60U, false, "" },
    SyscallReferenceEntry{ 0x139BU, 1U, 770U, true, "NtSetCompositionSurfaceFlipAwayFence", "dxgkrnl.sys", "NtSetCompositionSurfaceFlipAwayFence", 0xA2840U, false, "" },
    SyscallReferenceEntry{ 0x139CU, 4U, 771U, true, "NtSetCompositionSurfaceIndependentFlipInfo", "dxgkrnl.sys", "NtSetCompositionSurfaceIndependentFlipInfo", 0x15520U, false, "" },
    SyscallReferenceEntry{ 0x139DU, 0U, 772U, true, "NtSetCompositionSurfaceStatistics", "dxgkrnl.sys", "NtSetCompositionSurfaceStatistics", 0xA2A10U, false, "" },
    SyscallReferenceEntry{ 0x139EU, 0U, 773U, true, "NtSetCursorInputSpace", "win32kbase.sys", "NtSetCursorInputSpace", 0x1D5860U, false, "" },
    SyscallReferenceEntry{ 0x139FU, 0U, 774U, true, "NtSetPointerDeviceInputSpace", "win32kbase.sys", "NtSetPointerDeviceInputSpace", 0x1D59B0U, false, "" },
    SyscallReferenceEntry{ 0x13A0U, 0U, 775U, true, "NtSetShellCursorState", "win32kbase.sys", "NtSetShellCursorState", 0xE6D80U, false, "" },
    SyscallReferenceEntry{ 0x13A1U, 0U, 776U, true, "NtTokenManagerConfirmOutstandingAnalogToken", "dxgkrnl.sys", "NtTokenManagerConfirmOutstandingAnalogToken", 0x9FA20U, false, "" },
    SyscallReferenceEntry{ 0x13A2U, 2U, 777U, true, "NtTokenManagerCreateCompositionTokenHandle", "dxgkrnl.sys", "NtTokenManagerCreateCompositionTokenHandle", 0x2BAA0U, false, "" },
    SyscallReferenceEntry{ 0x13A3U, 0U, 778U, true, "NtTokenManagerCreateFlipObjectReturnTokenHandle", "dxgkrnl.sys", "NtTokenManagerCreateFlipObjectReturnTokenHandle", 0x2BE40U, false, "" },
    SyscallReferenceEntry{ 0x13A4U, 5U, 779U, true, "NtTokenManagerCreateFlipObjectTokenHandle", "dxgkrnl.sys", "NtTokenManagerCreateFlipObjectTokenHandle", 0x2D030U, false, "" },
    SyscallReferenceEntry{ 0x13A5U, 1U, 780U, true, "NtTokenManagerGetAnalogExclusiveSurfaceUpdates", "dxgkrnl.sys", "NtTokenManagerGetAnalogExclusiveSurfaceUpdates", 0x9FAC0U, false, "" },
    SyscallReferenceEntry{ 0x13A6U, 0U, 781U, true, "NtTokenManagerGetAnalogExclusiveTokenEvent", "dxgkrnl.sys", "NtTokenManagerGetAnalogExclusiveTokenEvent", 0x9FCC0U, false, "" },
    SyscallReferenceEntry{ 0x13A7U, 0U, 782U, true, "NtTokenManagerOpenSectionAndEvents", "dxgkrnl.sys", "NtTokenManagerOpenSectionAndEvents", 0x5F6D0U, false, "" },
    SyscallReferenceEntry{ 0x13A8U, 0U, 783U, true, "NtTokenManagerThread", "dxgkrnl.sys", "NtTokenManagerThread", 0x52560U, false, "" },
    SyscallReferenceEntry{ 0x13A9U, 0U, 784U, true, "NtUnBindCompositionSurface", "dxgkrnl.sys", "NtUnBindCompositionSurface", 0x18A10U, false, "" },
    SyscallReferenceEntry{ 0x13AAU, 0U, 785U, true, "NtUpdateInputSinkTransforms", "win32kbase.sys", "NtUpdateInputSinkTransforms", 0x1110B0U, false, "" },
    SyscallReferenceEntry{ 0x13ABU, 0U, 786U, true, "NtUserAcquireIAMKey", "win32kfull.sys", "NtUserAcquireIAMKey", 0x2372A0U, false, "" },
    SyscallReferenceEntry{ 0x13ACU, 0U, 787U, true, "NtUserAcquireInteractiveControlBackgroundAccess", "win32kfull.sys", "NtUserAcquireInteractiveControlBackgroundAccess", 0x238350U, false, "" },
    SyscallReferenceEntry{ 0x13ADU, 0U, 789U, true, "NtUserAddClipboardFormatListener", "win32kfull.sys", "NtUserAddClipboardFormatListener", 0x213F10U, false, "" },
    SyscallReferenceEntry{ 0x13AEU, 0U, 790U, true, "NtUserAddVisualIdentifier", "win32kbase.sys", "NtUserAddVisualIdentifier", 0x1D5CC0U, false, "" },
    SyscallReferenceEntry{ 0x13AFU, 0U, 792U, true, "NtUserAllowSetForegroundWindow", "win32kfull.sys", "NtUserAllowSetForegroundWindow", 0x682A0U, false, "" },
    SyscallReferenceEntry{ 0x13B0U, 0U, 794U, true, "NtUserApplyWindowAction", "win32kfull.sys", "NtUserApplyWindowAction", 0x2A8340U, false, "" },
    SyscallReferenceEntry{ 0x13B1U, 0U, 795U, true, "NtUserArrangeIconicWindows", "win32kfull.sys", "NtUserArrangeIconicWindows", 0x2A87E0U, false, "" },
    SyscallReferenceEntry{ 0x13B2U, 0U, 796U, true, "NtUserAssociateInputContext", "win32kfull.sys", "NtUserAssociateInputContext", 0x1D5FF0U, false, "" },
    SyscallReferenceEntry{ 0x13B3U, 0U, 798U, true, "NtUserAutoPromoteMouseInPointer", "win32kfull.sys", "NtUserAutoPromoteMouseInPointer", 0xD9FE0U, false, "" },
    SyscallReferenceEntry{ 0x13B4U, 0U, 799U, true, "NtUserAutoRotateScreen", "win32kfull.sys", "NtUserAutoRotateScreen", 0x2A8870U, false, "" },
    SyscallReferenceEntry{ 0x13B5U, 0U, 800U, true, "NtUserBeginDeferWindowPos", "win32kfull.sys", "NtUserBeginDeferWindowPos", 0x12CB0U, false, "" },
    SyscallReferenceEntry{ 0x13B6U, 0U, 801U, true, "NtUserBeginLayoutUpdate", "win32kfull.sys", "NtUserBeginLayoutUpdate", 0x1EED00U, false, "" },
    SyscallReferenceEntry{ 0x13B7U, 0U, 804U, true, "NtUserBlockInput", "win32kfull.sys", "NtUserBlockInput", 0x216520U, false, "" },
    SyscallReferenceEntry{ 0x13B8U, 0U, 805U, true, "NtUserBroadcastImeShowStatusChange", "win32kfull.sys", "NtUserBroadcastImeShowStatusChange", 0x2A8940U, false, "" },
    SyscallReferenceEntry{ 0x13B9U, 0U, 806U, true, "NtUserBroadcastThemeChangeEvent", "win32kfull.sys", "NtUserBroadcastThemeChangeEvent", 0xD8B00U, false, "" },
    SyscallReferenceEntry{ 0x13BAU, 0U, 807U, true, "NtUserBuildHimcList", "win32kfull.sys", "NtUserBuildHimcList", 0x21DE70U, false, "" },
    SyscallReferenceEntry{ 0x13BBU, 0U, 810U, true, "NtUserBuildPropList", "win32kfull.sys", "NtUserBuildPropList", 0x12B130U, false, "" },
    SyscallReferenceEntry{ 0x13BCU, 1U, 812U, true, "NtUserCalculatePopupWindowPosition", "win32kfull.sys", "NtUserCalculatePopupWindowPosition", 0x2550E0U, false, "" },
    SyscallReferenceEntry{ 0x13BDU, 0U, 827U, true, "NtUserCanCurrentThreadChangeForeground", "win32kfull.sys", "NtUserCanCurrentThreadChangeForeground", 0x2A8A10U, false, "" },
    SyscallReferenceEntry{ 0x13BEU, 0U, 828U, true, "NtUserCancelQueueEventCompletionPacket", "win32kfull.sys", "NtUserCancelQueueEventCompletionPacket", 0x2A8A80U, false, "" },
    SyscallReferenceEntry{ 0x13BFU, 0U, 830U, true, "NtUserChangeDisplaySettings", "win32kbase.sys", "NtUserChangeDisplaySettings", 0x1D5DB0U, false, "" },
    SyscallReferenceEntry{ 0x13C0U, 0U, 831U, true, "NtUserChangeWindowMessageFilter", "win32kfull.sys", "NtUserChangeWindowMessageFilter", 0x255370U, false, "" },
    SyscallReferenceEntry{ 0x13C1U, 0U, 832U, true, "NtUserChangeWindowMessageFilterEx", "win32kfull.sys", "NtUserChangeWindowMessageFilterEx", 0x255490U, false, "" },
    SyscallReferenceEntry{ 0x13C2U, 0U, 834U, true, "NtUserCheckImeShowStatusInThread", "win32kfull.sys", "NtUserCheckImeShowStatusInThread", 0x182680U, false, "" },
    SyscallReferenceEntry{ 0x13C3U, 0U, 836U, true, "NtUserCheckProcessForClipboardAccess", "win32kfull.sys", "NtUserCheckProcessForClipboardAccess", 0x2A8AC0U, false, "" },
    SyscallReferenceEntry{ 0x13C4U, 0U, 837U, true, "NtUserCheckProcessSession", "win32kbase.sys", "NtUserCheckProcessSession", 0x1D5F60U, false, "" },
    SyscallReferenceEntry{ 0x13C5U, 0U, 838U, true, "NtUserCheckWindowThreadDesktop", "win32kfull.sys", "NtUserCheckWindowThreadDesktop", 0x2A8CB0U, false, "" },
    SyscallReferenceEntry{ 0x13C6U, 0U, 839U, true, "NtUserChildWindowFromPointEx", "win32kfull.sys", "NtUserChildWindowFromPointEx", 0xD7B90U, false, "" },
    SyscallReferenceEntry{ 0x13C7U, 0U, 840U, true, "NtUserCitSetInfo", "win32kbase.sys", "NtUserCitSetInfo", 0x27D50U, false, "" },
    SyscallReferenceEntry{ 0x13C8U, 0U, 841U, true, "NtUserClearForeground", "win32kfull.sys", "NtUserClearForeground", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x13C9U, 0U, 842U, true, "NtUserClearWakeMask", "win32kfull.sys", "NtUserClearWakeMask", 0x2A8D80U, false, "" },
    SyscallReferenceEntry{ 0x13CAU, 0U, 843U, true, "NtUserClearWindowState", "win32kfull.sys", "NtUserClearWindowState", 0x2A8DC0U, false, "" },
    SyscallReferenceEntry{ 0x13CBU, 0U, 844U, true, "NtUserClipCursor", "win32kbase.sys", "NtUserClipCursor", 0x65950U, false, "" },
    SyscallReferenceEntry{ 0x13CCU, 1U, 848U, true, "NtUserCompositionInputSinkLuidFromPoint", "win32kfull.sys", "NtUserCompositionInputSinkLuidFromPoint", 0x17C980U, false, "" },
    SyscallReferenceEntry{ 0x13CDU, 0U, 849U, true, "NtUserCompositionInputSinkViewInstanceIdFromPoint", "win32kfull.sys", "NtUserCompositionInputSinkViewInstanceIdFromPoint", 0x17C3B0U, false, "" },
    SyscallReferenceEntry{ 0x13CEU, 1U, 850U, true, "NtUserConfigureActivationObject", "win32kbase.sys", "NtUserConfigureActivationObject", 0x89390U, false, "" },
    SyscallReferenceEntry{ 0x13CFU, 0U, 851U, true, "NtUserConfirmResizeCommit", "win32kfull.sys", "NtUserConfirmResizeCommit", 0x2A8E90U, false, "" },
    SyscallReferenceEntry{ 0x13D0U, 0U, 854U, true, "NtUserConvertPrimaryPointerToMouseDrag", "win32kfull.sys", "NtUserConvertPrimaryPointerToMouseDrag", 0x2A8F50U, false, "" },
    SyscallReferenceEntry{ 0x13D1U, 0U, 855U, true, "NtUserConvertToInterceptWindow", "win32kfull.sys", "NtUserConvertToInterceptWindow", 0x2A92E0U, false, "" },
    SyscallReferenceEntry{ 0x13D2U, 0U, 859U, true, "NtUserCreateActivationObject", "win32kbase.sys", "NtUserCreateActivationObject", 0x8A5F0U, false, "" },
    SyscallReferenceEntry{ 0x13D3U, 0U, 860U, true, "NtUserCreateBaseWindow", "win32kbase.sys", "NtUserCreateBaseWindow", 0x1D5FD0U, false, "" },
    SyscallReferenceEntry{ 0x13D4U, 0U, 862U, true, "NtUserCreateDCompositionHwndTarget", "win32kfull.sys", "NtUserCreateDCompositionHwndTarget", 0xA70B0U, false, "" },
    SyscallReferenceEntry{ 0x13D5U, 2U, 863U, true, "NtUserCreateDesktopEx", "win32kbase.sys", "NtUserCreateDesktopEx", 0x17C640U, false, "" },
    SyscallReferenceEntry{ 0x13D6U, 0U, 864U, true, "NtUserCreateEmptyCursorObject", "win32kfull.sys", "NtUserCreateEmptyCursorObject", 0x130720U, false, "" },
    SyscallReferenceEntry{ 0x13D7U, 0U, 865U, true, "NtUserCreateInputContext", "win32kfull.sys", "NtUserCreateInputContext", 0x1C27C0U, false, "" },
    SyscallReferenceEntry{ 0x13D8U, 0U, 866U, true, "NtUserCreateLayoutSyncForHwnd", "win32kfull.sys", "NtUserCreateLayoutSyncForHwnd", 0x2A9650U, false, "" },
    SyscallReferenceEntry{ 0x13D9U, 0U, 868U, true, "NtUserCreateMenu", "win32kfull.sys", "NtUserCreateMenu", 0x255800U, false, "" },
    SyscallReferenceEntry{ 0x13DAU, 1U, 869U, true, "NtUserCreatePalmRejectionDelayZone", "win32kbase.sys", "NtUserCreatePalmRejectionDelayZone", 0x1D6110U, false, "" },
    SyscallReferenceEntry{ 0x13DBU, 0U, 870U, true, "NtUserCreatePopupMenu", "win32kfull.sys", "NtUserCreatePopupMenu", 0x255860U, false, "" },
    SyscallReferenceEntry{ 0x13DCU, 0U, 871U, true, "NtUserCreateSyntheticPointerDevice2", "win32kbase.sys", "NtUserCreateSyntheticPointerDevice2", 0x1D6290U, false, "" },
    SyscallReferenceEntry{ 0x13DDU, 0U, 872U, true, "NtUserCreateSystemThreads", "win32kbase.sys", "NtUserCreateSystemThreads", 0x150440U, false, "" },
    SyscallReferenceEntry{ 0x13DEU, 4U, 874U, true, "NtUserCreateWindowStation", "win32kbase.sys", "NtUserCreateWindowStation", 0x174590U, false, "" },
    SyscallReferenceEntry{ 0x13DFU, 5U, 875U, true, "NtUserCreateWindowStationEx", "win32kbase.sys", "NtUserCreateWindowStationEx", 0x1D6F70U, false, "" },
    SyscallReferenceEntry{ 0x13E0U, 0U, 876U, true, "NtUserCsDdeUninitialize", "win32kfull.sys", "NtUserCsDdeUninitialize", 0x22FEB0U, false, "" },
    SyscallReferenceEntry{ 0x13E1U, 0U, 877U, true, "NtUserCtxDisplayIOCtl", "win32kfull.sys", "NtUserCtxDisplayIOCtl", 0x2A9790U, false, "" },
    SyscallReferenceEntry{ 0x13E2U, 0U, 878U, true, "NtUserDWP_GetEnabledPopupOffset", "win32kfull.sys", "NtUserDWP_GetEnabledPopupOffset", 0x1CB530U, false, "" },
    SyscallReferenceEntry{ 0x13E3U, 0U, 881U, true, "NtUserDeferWindowDpiChanges", "win32kfull.sys", "NtUserDeferWindowDpiChanges", 0x20EC40U, false, "" },
    SyscallReferenceEntry{ 0x13E4U, 6U, 882U, true, "NtUserDeferWindowPosAndBand", "win32kfull.sys", "NtUserDeferWindowPosAndBand", 0x1CBDC0U, false, "" },
    SyscallReferenceEntry{ 0x13E5U, 0U, 884U, true, "NtUserDelegateCapturePointers", "win32kfull.sys", "NtUserDelegateCapturePointers", 0x314E0U, false, "" },
    SyscallReferenceEntry{ 0x13E6U, 2U, 885U, true, "NtUserDelegateInput", "win32kfull.sys", "NtUserDelegateInput", 0xC090U, false, "" },
    SyscallReferenceEntry{ 0x13E7U, 0U, 887U, true, "NtUserDeregisterShellHookWindow", "win32kfull.sys", "NtUserDeregisterShellHookWindow", 0x1B3870U, false, "" },
    SyscallReferenceEntry{ 0x13E8U, 0U, 889U, true, "NtUserDestroyActivationObject", "win32kbase.sys", "NtUserDestroyActivationObject", 0x898A0U, false, "" },
    SyscallReferenceEntry{ 0x13E9U, 0U, 890U, true, "NtUserDestroyCaret", "win32kfull.sys", "NtUserDestroyCaret", 0x61260U, false, "" },
    SyscallReferenceEntry{ 0x13EAU, 0U, 892U, true, "NtUserDestroyDCompositionHwndTarget", "win32kfull.sys", "NtUserDestroyDCompositionHwndTarget", 0x10860U, false, "" },
    SyscallReferenceEntry{ 0x13EBU, 0U, 893U, true, "NtUserDestroyInputContext", "win32kfull.sys", "NtUserDestroyInputContext", 0x2A9920U, false, "" },
    SyscallReferenceEntry{ 0x13ECU, 0U, 895U, true, "NtUserDestroyPalmRejectionDelayZone", "win32kbase.sys", "NtUserDestroyPalmRejectionDelayZone", 0x1D7020U, false, "" },
    SyscallReferenceEntry{ 0x13EDU, 0U, 898U, true, "NtUserDisableImmersiveOwner", "win32kfull.sys", "NtUserDisableImmersiveOwner", 0x2A99C0U, false, "" },
    SyscallReferenceEntry{ 0x13EEU, 0U, 899U, true, "NtUserDisableProcessWindowFiltering", "win32kfull.sys", "NtUserDisableProcessWindowFiltering", 0x20C5C0U, false, "" },
    SyscallReferenceEntry{ 0x13EFU, 0U, 900U, true, "NtUserDisableProcessWindowsGhosting", "win32kfull.sys", "NtUserDisableProcessWindowsGhosting", 0x229430U, false, "" },
    SyscallReferenceEntry{ 0x13F0U, 0U, 901U, true, "NtUserDisableThreadIme", "win32kfull.sys", "NtUserDisableThreadIme", 0x20F330U, false, "" },
    SyscallReferenceEntry{ 0x13F1U, 0U, 902U, true, "NtUserDiscardPointerFrameMessages", "win32kfull.sys", "NtUserDiscardPointerFrameMessages", 0x208DD0U, false, "" },
    SyscallReferenceEntry{ 0x13F2U, 0U, 904U, true, "NtUserDisplayConfigGetDeviceInfo", "win32kbase.sys", "NtUserDisplayConfigGetDeviceInfo", 0xCD3F0U, false, "" },
    SyscallReferenceEntry{ 0x13F3U, 0U, 905U, true, "NtUserDisplayConfigSetDeviceInfo", "win32kbase.sys", "NtUserDisplayConfigSetDeviceInfo", 0x1D7110U, false, "" },
    SyscallReferenceEntry{ 0x13F4U, 0U, 906U, true, "NtUserDoInitMessagePumpHook", "win32kfull.sys", "NtUserDoInitMessagePumpHook", 0x21BBC0U, false, "" },
    SyscallReferenceEntry{ 0x13F5U, 0U, 907U, true, "NtUserDoMenuOperation", "win32kfull.sys", "NtUserDoMenuOperation", 0x2A9AC0U, false, "" },
    SyscallReferenceEntry{ 0x13F6U, 0U, 908U, true, "NtUserDoSoundConnect", "win32kfull.sys", "NtUserDoSoundConnect", 0x216800U, false, "" },
    SyscallReferenceEntry{ 0x13F7U, 0U, 909U, true, "NtUserDoSoundDisconnect", "win32kfull.sys", "NtUserDoSoundDisconnect", 0x2167E0U, false, "" },
    SyscallReferenceEntry{ 0x13F8U, 0U, 910U, true, "NtUserDoUninitMessagePumpHook", "win32kfull.sys", "NtUserDoUninitMessagePumpHook", 0x234340U, false, "" },
    SyscallReferenceEntry{ 0x13F9U, 0U, 911U, true, "NtUserDownlevelTouchpad", "win32kbase.sys", "NtUserDownlevelTouchpad", 0xBBA30U, false, "" },
    SyscallReferenceEntry{ 0x13FAU, 0U, 912U, true, "NtUserDragDetect", "win32kfull.sys", "NtUserDragDetect", 0x2AA330U, false, "" },
    SyscallReferenceEntry{ 0x13FBU, 1U, 913U, true, "NtUserDragObject", "win32kfull.sys", "NtUserDragObject", 0x2AA3D0U, false, "" },
    SyscallReferenceEntry{ 0x13FCU, 0U, 914U, true, "NtUserDrainThreadCoreMessagingCompletions", "win32kfull.sys", "NtUserDrainThreadCoreMessagingCompletions", 0x2AA510U, false, "" },
    SyscallReferenceEntry{ 0x13FDU, 0U, 915U, true, "NtUserDrainThreadCoreMessagingCompletions2", "win32kfull.sys", "NtUserDrainThreadCoreMessagingCompletions2", 0x40940U, false, "" },
    SyscallReferenceEntry{ 0x13FEU, 0U, 916U, true, "NtUserDrawAnimatedRects", "win32kfull.sys", "NtUserDrawAnimatedRects", 0x2AA550U, false, "" },
    SyscallReferenceEntry{ 0x13FFU, 0U, 917U, true, "NtUserDrawCaption", "win32kfull.sys", "NtUserDrawCaption", 0x2AA650U, false, "" },
    SyscallReferenceEntry{ 0x1400U, 3U, 918U, true, "NtUserDrawCaptionTemp", "win32kfull.sys", "NtUserDrawCaptionTemp", 0x2AA750U, false, "" },
    SyscallReferenceEntry{ 0x1401U, 0U, 920U, true, "NtUserDrawMenuBar", "win32kfull.sys", "NtUserDrawMenuBar", 0x2AAA40U, false, "" },
    SyscallReferenceEntry{ 0x1402U, 1U, 921U, true, "NtUserDrawMenuBarTemp", "win32kfull.sys", "NtUserDrawMenuBarTemp", 0x2AAB30U, false, "" },
    SyscallReferenceEntry{ 0x1403U, 0U, 922U, true, "NtUserDwmGetRemoteSessionOcclusionEvent", "win32kfull.sys", "NtUserDwmGetRemoteSessionOcclusionEvent", 0x232620U, false, "" },
    SyscallReferenceEntry{ 0x1404U, 0U, 923U, true, "NtUserDwmGetRemoteSessionOcclusionState", "win32kfull.sys", "NtUserDwmGetRemoteSessionOcclusionState", 0x2AAB50U, false, "" },
    SyscallReferenceEntry{ 0x1405U, 0U, 924U, true, "NtUserDwmGetThreadDesktopID", "win32kfull.sys", "NtUserDwmGetThreadDesktopID", 0x2AAB80U, false, "" },
    SyscallReferenceEntry{ 0x1406U, 0U, 925U, true, "NtUserDwmKernelShutdown", "win32kfull.sys", "NtUserDwmKernelShutdown", 0x2AAC20U, false, "" },
    SyscallReferenceEntry{ 0x1407U, 0U, 926U, true, "NtUserDwmKernelStartup", "win32kfull.sys", "NtUserDwmKernelStartup", 0x17C4D0U, false, "" },
    SyscallReferenceEntry{ 0x1408U, 0U, 927U, true, "NtUserDwmLockScreenUpdates", "win32kfull.sys", "NtUserDwmLockScreenUpdates", 0x227270U, false, "" },
    SyscallReferenceEntry{ 0x1409U, 0U, 928U, true, "NtUserDwmValidateWindow", "win32kfull.sys", "NtUserDwmValidateWindow", 0x17C290U, false, "" },
    SyscallReferenceEntry{ 0x140AU, 0U, 929U, true, "NtUserDwmWindowNotificationsEnabled", "win32kfull.sys", "NtUserDwmWindowNotificationsEnabled", 0x2AACC0U, false, "" },
    SyscallReferenceEntry{ 0x140BU, 0U, 931U, true, "NtUserEnableChildWindowDpiMessage", "win32kfull.sys", "NtUserEnableChildWindowDpiMessage", 0x107B30U, false, "" },
    SyscallReferenceEntry{ 0x140CU, 0U, 932U, true, "NtUserEnableIAMAccess", "win32kfull.sys", "NtUserEnableIAMAccess", 0x69930U, false, "" },
    SyscallReferenceEntry{ 0x140DU, 0U, 934U, true, "NtUserEnableModernAppWindowKeyboardIntercept", "win32kfull.sys", "NtUserEnableModernAppWindowKeyboardIntercept", 0x2AAD80U, false, "" },
    SyscallReferenceEntry{ 0x140EU, 0U, 935U, true, "NtUserEnableMouseInPointer", "win32kbase.sys", "NtUserEnableMouseInPointer", 0x137B60U, false, "" },
    SyscallReferenceEntry{ 0x140FU, 0U, 936U, true, "NtUserEnableMouseInPointerForThread", "win32kfull.sys", "NtUserEnableMouseInPointerForThread", 0x223870U, false, "" },
    SyscallReferenceEntry{ 0x1410U, 0U, 937U, true, "NtUserEnableMouseInPointerForWindow", "win32kfull.sys", "NtUserEnableMouseInPointerForWindow", 0x1F2770U, false, "" },
    SyscallReferenceEntry{ 0x1411U, 0U, 938U, true, "NtUserEnableMouseInputForCursorSuppression", "win32kfull.sys", "NtUserEnableMouseInputForCursorSuppression", 0x15AE60U, false, "" },
    SyscallReferenceEntry{ 0x1412U, 0U, 939U, true, "NtUserEnableNonClientDpiScaling", "win32kfull.sys", "NtUserEnableNonClientDpiScaling", 0x1EB3A0U, false, "" },
    SyscallReferenceEntry{ 0x1413U, 0U, 941U, true, "NtUserEnableResizeLayoutSynchronization", "win32kfull.sys", "NtUserEnableResizeLayoutSynchronization", 0x20E4F0U, false, "" },
    SyscallReferenceEntry{ 0x1414U, 0U, 943U, true, "NtUserEnableSessionForMMCSS", "win32kfull.sys", "NtUserEnableSessionForMMCSS", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x1415U, 0U, 944U, true, "NtUserEnableShellWindowManagementBehavior", "win32kfull.sys", "NtUserEnableShellWindowManagementBehavior", 0x2AAE20U, false, "" },
    SyscallReferenceEntry{ 0x1416U, 0U, 945U, true, "NtUserEnableSoftwareCursorForScreenCapture", "win32kfull.sys", "NtUserEnableSoftwareCursorForScreenCapture", 0x2AAF20U, false, "" },
    SyscallReferenceEntry{ 0x1417U, 0U, 946U, true, "NtUserEnableSynchronizedLayout", "win32kfull.sys", "NtUserEnableSynchronizedLayout", 0x2AAFB0U, false, "" },
    SyscallReferenceEntry{ 0x1418U, 0U, 947U, true, "NtUserEnableTouchPad", "win32kbase.sys", "NtUserEnableTouchPad", 0x1D7470U, false, "" },
    SyscallReferenceEntry{ 0x1419U, 0U, 948U, true, "NtUserEnableWindow", "win32kfull.sys", "NtUserEnableWindow", 0x22CD30U, false, "" },
    SyscallReferenceEntry{ 0x141AU, 0U, 949U, true, "NtUserEnableWindowGDIScaledDpiMessage", "win32kfull.sys", "NtUserEnableWindowGDIScaledDpiMessage", 0x2AB080U, false, "" },
    SyscallReferenceEntry{ 0x141BU, 0U, 1425U, true, "NtUserSetSensorPresence", "win32kfull.sys", "NtUserSetSensorPresence", 0x236630U, false, "" },
    SyscallReferenceEntry{ 0x141CU, 0U, 950U, true, "NtUserEnableWindowResizeOptimization", "win32kfull.sys", "NtUserEnableWindowResizeOptimization", 0x2053D0U, false, "" },
    SyscallReferenceEntry{ 0x141DU, 0U, 951U, true, "NtUserEnableWindowShellWindowManagementBehavior", "win32kfull.sys", "NtUserEnableWindowShellWindowManagementBehavior", 0x2AB120U, false, "" },
    SyscallReferenceEntry{ 0x141EU, 0U, 953U, true, "NtUserEndMenu", "win32kfull.sys", "NtUserEndMenu", 0x2563F0U, false, "" },
    SyscallReferenceEntry{ 0x141FU, 0U, 955U, true, "NtUserEnsureDpiDepSysMetCacheForPlateau", "win32kfull.sys", "NtUserEnsureDpiDepSysMetCacheForPlateau", 0x243B70U, false, "" },
    SyscallReferenceEntry{ 0x1420U, 0U, 956U, true, "NtUserEnsureDpiMetricsForDpi", "win32kfull.sys", "NtUserEnsureDpiMetricsForDpi", 0x2AB210U, false, "" },
    SyscallReferenceEntry{ 0x1421U, 0U, 957U, true, "NtUserEnsureDpiServerInfoForDpi", "win32kfull.sys", "NtUserEnsureDpiServerInfoForDpi", 0x2AB290U, false, "" },
    SyscallReferenceEntry{ 0x1422U, 0U, 958U, true, "NtUserEnsureOemBitmapInfoForDpi", "win32kfull.sys", "NtUserEnsureOemBitmapInfoForDpi", 0x2AB310U, false, "" },
    SyscallReferenceEntry{ 0x1423U, 0U, 959U, true, "NtUserEnterMoveSizeLoop", "win32kfull.sys", "NtUserEnterMoveSizeLoop", 0x2AB390U, false, "" },
    SyscallReferenceEntry{ 0x1424U, 0U, 960U, true, "NtUserEnumClipboardFormats", "win32kfull.sys", "NtUserEnumClipboardFormats", 0x37430U, false, "" },
    SyscallReferenceEntry{ 0x1425U, 0U, 964U, true, "NtUserEvent", "win32kfull.sys", "NtUserEvent", 0x2AB870U, false, "" },
    SyscallReferenceEntry{ 0x1426U, 0U, 969U, true, "NtUserFlashWindowEx", "win32kfull.sys", "NtUserFlashWindowEx", 0x1CBFA0U, false, "" },
    SyscallReferenceEntry{ 0x1427U, 0U, 970U, true, "NtUserForceEnableNumpadTranslation", "win32kfull.sys", "NtUserForceEnableNumpadTranslation", 0x237F70U, false, "" },
    SyscallReferenceEntry{ 0x1428U, 0U, 972U, true, "NtUserForceWindowToDpiForTest", "win32kfull.sys", "NtUserForceWindowToDpiForTest", 0x2AB950U, false, "" },
    SyscallReferenceEntry{ 0x1429U, 0U, 973U, true, "NtUserFrostCrashedWindow", "win32kfull.sys", "NtUserFrostCrashedWindow", 0x2ABA40U, false, "" },
    SyscallReferenceEntry{ 0x142AU, 2U, 974U, true, "NtUserFunctionalizeDisplayConfig", "win32kbase.sys", "NtUserFunctionalizeDisplayConfig", 0x1D75B0U, false, "" },
    SyscallReferenceEntry{ 0x142BU, 0U, 975U, true, "NtUserGetActiveProcessesDpis", "win32kfull.sys", "NtUserGetActiveProcessesDpis", 0x22B920U, false, "" },
    SyscallReferenceEntry{ 0x142CU, 0U, 978U, true, "NtUserGetAppImeLevel", "win32kfull.sys", "NtUserGetAppImeLevel", 0x2ABAE0U, false, "" },
    SyscallReferenceEntry{ 0x142DU, 0U, 981U, true, "NtUserGetAutoRotationState", "win32kfull.sys", "NtUserGetAutoRotationState", 0x1E4D30U, false, "" },
    SyscallReferenceEntry{ 0x142EU, 0U, 982U, true, "NtUserGetCIMSSM", "win32kfull.sys", "NtUserGetCIMSSM", 0x2ABBA0U, false, "" },
    SyscallReferenceEntry{ 0x142FU, 0U, 985U, true, "NtUserGetCaretPos", "win32kfull.sys", "NtUserGetCaretPos", 0x1CBBF0U, false, "" },
    SyscallReferenceEntry{ 0x1430U, 0U, 986U, true, "NtUserGetClassIcoCur", "win32kfull.sys", "NtUserGetClassIcoCur", 0x225BB0U, false, "" },
    SyscallReferenceEntry{ 0x1431U, 0U, 989U, true, "NtUserGetClipCursor", "win32kbase.sys", "NtUserGetClipCursor", 0x662F0U, false, "" },
    SyscallReferenceEntry{ 0x1432U, 0U, 990U, true, "NtUserGetClipboardAccessToken", "win32kfull.sys", "NtUserGetClipboardAccessToken", 0x2ABCC0U, false, "" },
    SyscallReferenceEntry{ 0x1433U, 0U, 993U, true, "NtUserGetClipboardMetadata", "win32kfull.sys", "NtUserGetClipboardMetadata", 0x36240U, false, "" },
    SyscallReferenceEntry{ 0x1434U, 0U, 996U, true, "NtUserGetClipboardViewer", "win32kfull.sys", "NtUserGetClipboardViewer", 0x37470U, false, "" },
    SyscallReferenceEntry{ 0x1435U, 0U, 997U, true, "NtUserGetComboBoxInfo", "win32kfull.sys", "NtUserGetComboBoxInfo", 0x1CF7D0U, false, "" },
    SyscallReferenceEntry{ 0x1436U, 0U, 1000U, true, "NtUserGetCurrentDpiInfoForWindow", "win32kfull.sys", "NtUserGetCurrentDpiInfoForWindow", 0x1BF320U, false, "" },
    SyscallReferenceEntry{ 0x1437U, 0U, 1001U, true, "NtUserGetCurrentInputMessageSource", "win32kfull.sys", "NtUserGetCurrentInputMessageSource", 0x1EACB0U, false, "" },
    SyscallReferenceEntry{ 0x1438U, 0U, 1002U, true, "NtUserGetCursor", "win32kfull.sys", "NtUserGetCursor", 0x1C8BF0U, false, "" },
    SyscallReferenceEntry{ 0x1439U, 0U, 1004U, true, "NtUserGetCursorInfo", "win32kfull.sys", "NtUserGetCursorInfo", 0xD3590U, false, "" },
    SyscallReferenceEntry{ 0x143AU, 0U, 1005U, true, "NtUserGetCursorPos", "win32kfull.sys", "NtUserGetCursorPos", 0x3FAE0U, false, "" },
    SyscallReferenceEntry{ 0x143BU, 0U, 1008U, true, "NtUserGetDCompositionHwndBitmap", "win32kfull.sys", "NtUserGetDCompositionHwndBitmap", 0x234120U, false, "" },
    SyscallReferenceEntry{ 0x143CU, 0U, 1009U, true, "NtUserGetDManipHookInitFunction", "win32kfull.sys", "NtUserGetDManipHookInitFunction", 0x130450U, false, "" },
    SyscallReferenceEntry{ 0x143DU, 0U, 1010U, true, "NtUserGetDesktopID", "win32kfull.sys", "NtUserGetDesktopID", 0x17CC50U, false, "" },
    SyscallReferenceEntry{ 0x143EU, 0U, 1011U, true, "NtUserGetDesktopVisualTransform", "win32k.sys", "NtUserGetDesktopVisualTransform", 0x25DB8U, false, "" },
    SyscallReferenceEntry{ 0x143FU, 0U, 1012U, true, "NtUserGetDeviceChangeInfo", "win32kfull.sys", "NtUserGetDeviceChangeInfo", 0x2ABE30U, false, "" },
    SyscallReferenceEntry{ 0x1440U, 0U, 1013U, true, "NtUserGetDisplayAutoRotationPreferences", "win32kfull.sys", "NtUserGetDisplayAutoRotationPreferences", 0x1D72F0U, false, "" },
    SyscallReferenceEntry{ 0x1441U, 0U, 1014U, true, "NtUserGetDisplayAutoRotationPreferencesByProcessId", "win32kfull.sys", "NtUserGetDisplayAutoRotationPreferencesByProcessId", 0x2ABE70U, false, "" },
    SyscallReferenceEntry{ 0x1442U, 0U, 1015U, true, "NtUserGetDisplayConfigBufferSizes", "win32kbase.sys", "NtUserGetDisplayConfigBufferSizes", 0xCDBB0U, false, "" },
    SyscallReferenceEntry{ 0x1443U, 0U, 1017U, true, "NtUserGetDpiForCurrentProcess", "win32kfull.sys", "NtUserGetDpiForCurrentProcess", 0x1EDEE0U, false, "" },
    SyscallReferenceEntry{ 0x1444U, 0U, 1018U, true, "NtUserGetDpiForMonitor", "win32kbase.sys", "NtUserGetDpiForMonitor", 0xB7FC0U, false, "" },
    SyscallReferenceEntry{ 0x1445U, 0U, 1019U, true, "NtUserGetDwmCursorShape", "win32kfull.sys", "NtUserGetDwmCursorShape", 0x219660U, false, "" },
    SyscallReferenceEntry{ 0x1446U, 0U, 1020U, true, "NtUserGetExtendedPointerDeviceProperty", "win32kbase.sys", "NtUserGetExtendedPointerDeviceProperty", 0x1D79C0U, false, "" },
    SyscallReferenceEntry{ 0x1447U, 2U, 1023U, true, "NtUserGetGestureConfig", "win32kfull.sys", "NtUserGetGestureConfig", 0x2AC040U, false, "" },
    SyscallReferenceEntry{ 0x1448U, 0U, 1024U, true, "NtUserGetGestureExtArgs", "win32kfull.sys", "NtUserGetGestureExtArgs", 0x2AC260U, false, "" },
    SyscallReferenceEntry{ 0x1449U, 0U, 1025U, true, "NtUserGetGestureInfo", "win32kfull.sys", "NtUserGetGestureInfo", 0x21B2B0U, false, "" },
    SyscallReferenceEntry{ 0x144AU, 0U, 1026U, true, "NtUserGetGuiResources", "win32kfull.sys", "NtUserGetGuiResources", 0xB9460U, false, "" },
    SyscallReferenceEntry{ 0x144BU, 0U, 1027U, true, "NtUserGetHDevName", "win32kbase.sys", "NtUserGetHDevName", 0x50360U, false, "" },
    SyscallReferenceEntry{ 0x144CU, 1U, 1028U, true, "NtUserGetHimetricScaleFactorFromPixelLocation", "win32kfull.sys", "NtUserGetHimetricScaleFactorFromPixelLocation", 0x219A00U, false, "" },
    SyscallReferenceEntry{ 0x144DU, 0U, 1029U, true, "NtUserGetIMEShowStatus", "win32kfull.sys", "NtUserGetIMEShowStatus", 0x1D5D90U, false, "" },
    SyscallReferenceEntry{ 0x144EU, 0U, 1032U, true, "NtUserGetImeHotKey", "win32kfull.sys", "NtUserGetImeHotKey", 0x20D6A0U, false, "" },
    SyscallReferenceEntry{ 0x144FU, 0U, 1033U, true, "NtUserGetImeInfoEx", "win32kfull.sys", "NtUserGetImeInfoEx", 0x358E0U, false, "" },
    SyscallReferenceEntry{ 0x1450U, 0U, 1034U, true, "NtUserGetInputContainerId", "win32kbase.sys", "NtUserGetInputContainerId", 0x1D7AE0U, false, "" },
    SyscallReferenceEntry{ 0x1451U, 0U, 1035U, true, "NtUserGetInputDesktop", "win32kfull.sys", "NtUserGetInputDesktop", 0x2AC380U, false, "" },
    SyscallReferenceEntry{ 0x1452U, 0U, 1036U, true, "NtUserGetInputEvent", "win32kfull.sys", "NtUserGetInputEvent", 0x2AC3C0U, false, "" },
    SyscallReferenceEntry{ 0x1453U, 0U, 1037U, true, "NtUserGetInputLocaleInfo", "win32kbase.sys", "NtUserGetInputLocaleInfo", 0x1D7D90U, false, "" },
    SyscallReferenceEntry{ 0x1454U, 0U, 1038U, true, "NtUserGetInteractiveControlDeviceInfo", "win32kfull.sys", "NtUserGetInteractiveControlDeviceInfo", 0x2AC400U, false, "" },
    SyscallReferenceEntry{ 0x1455U, 0U, 1039U, true, "NtUserGetInteractiveControlInfo", "win32kfull.sys", "NtUserGetInteractiveControlInfo", 0x2AC510U, false, "" },
    SyscallReferenceEntry{ 0x1456U, 0U, 1040U, true, "NtUserGetInteractiveCtrlSupportedWaveforms", "win32kfull.sys", "NtUserGetInteractiveCtrlSupportedWaveforms", 0x2AC630U, false, "" },
    SyscallReferenceEntry{ 0x1457U, 0U, 1042U, true, "NtUserGetKeyNameText", "win32kfull.sys", "NtUserGetKeyNameText", 0x1D5750U, false, "" },
    SyscallReferenceEntry{ 0x1458U, 0U, 1044U, true, "NtUserGetKeyboardInputThreadId", "win32kbase.sys", "NtUserGetKeyboardInputThreadId", 0x1D7F00U, false, "" },
    SyscallReferenceEntry{ 0x1459U, 0U, 1045U, true, "NtUserGetKeyboardLayout", "win32kbase.sys", "NtUserGetKeyboardLayout", 0x8AD30U, false, "" },
    SyscallReferenceEntry{ 0x145AU, 0U, 1047U, true, "NtUserGetKeyboardLayoutName", "win32kfull.sys", "NtUserGetKeyboardLayoutName", 0x1F3B30U, false, "" },
    SyscallReferenceEntry{ 0x145BU, 0U, 1049U, true, "NtUserGetKeyboardType", "win32kbase.sys", "NtUserGetKeyboardType", 0x14CB30U, false, "" },
    SyscallReferenceEntry{ 0x145CU, 0U, 1050U, true, "NtUserGetLatestInputMessageData", "win32kfull.sys", "NtUserGetLatestInputMessageData", 0x2AC7E0U, false, "" },
    SyscallReferenceEntry{ 0x145DU, 0U, 1051U, true, "NtUserGetLayeredWindowAttributes", "win32kfull.sys", "NtUserGetLayeredWindowAttributes", 0x1B6290U, false, "" },
    SyscallReferenceEntry{ 0x145EU, 0U, 1052U, true, "NtUserGetListBoxInfo", "win32kfull.sys", "NtUserGetListBoxInfo", 0x2AC960U, false, "" },
    SyscallReferenceEntry{ 0x145FU, 0U, 1054U, true, "NtUserGetMenuIndex", "win32kfull.sys", "NtUserGetMenuIndex", 0x2AC9F0U, false, "" },
    SyscallReferenceEntry{ 0x1460U, 0U, 1055U, true, "NtUserGetMenuItemRect", "win32kfull.sys", "NtUserGetMenuItemRect", 0x256FD0U, false, "" },
    SyscallReferenceEntry{ 0x1461U, 0U, 1057U, true, "NtUserGetMessagePos", "win32kfull.sys", "NtUserGetMessagePos", 0x1A6A60U, false, "" },
    SyscallReferenceEntry{ 0x1462U, 0U, 1058U, true, "NtUserGetMinuserIdForBaseWindow", "win32kbase.sys", "NtUserGetMinuserIdForBaseWindow", 0x1D7F30U, false, "" },
    SyscallReferenceEntry{ 0x1463U, 0U, 1059U, true, "NtUserGetModernAppWindow", "win32kfull.sys", "NtUserGetModernAppWindow", 0x19BC40U, false, "" },
    SyscallReferenceEntry{ 0x1464U, 1U, 1060U, true, "NtUserGetMouseMovePointsEx", "win32kfull.sys", "NtUserGetMouseMovePointsEx", 0x2ACAD0U, false, "" },
    SyscallReferenceEntry{ 0x1465U, 0U, 1062U, true, "NtUserGetOemBitmapSize", "win32kfull.sys", "NtUserGetOemBitmapSize", 0x2ACC00U, false, "" },
    SyscallReferenceEntry{ 0x1466U, 0U, 1065U, true, "NtUserGetPhysicalDeviceRect", "win32kfull.sys", "NtUserGetPhysicalDeviceRect", 0x2ACDB0U, false, "" },
    SyscallReferenceEntry{ 0x1467U, 0U, 1066U, true, "NtUserGetPointerCursorId", "win32kbase.sys", "NtUserGetPointerCursorId", 0x1D7FC0U, false, "" },
    SyscallReferenceEntry{ 0x1468U, 0U, 1067U, true, "NtUserGetPointerDevice", "win32kfull.sys", "NtUserGetPointerDevice", 0x194DA0U, false, "" },
    SyscallReferenceEntry{ 0x1469U, 0U, 1068U, true, "NtUserGetPointerDeviceCursors", "win32kfull.sys", "NtUserGetPointerDeviceCursors", 0x233BA0U, false, "" },
    SyscallReferenceEntry{ 0x146AU, 0U, 1069U, true, "NtUserGetPointerDeviceInputSpace", "win32kbase.sys", "NtUserGetPointerDeviceInputSpace", 0x1D8080U, false, "" },
    SyscallReferenceEntry{ 0x146BU, 0U, 1070U, true, "NtUserGetPointerDeviceOrientation", "win32kbase.sys", "NtUserGetPointerDeviceOrientation", 0xE7650U, false, "" },
    SyscallReferenceEntry{ 0x146CU, 0U, 1071U, true, "NtUserGetPointerDeviceProperties", "win32kfull.sys", "NtUserGetPointerDeviceProperties", 0x2ACE90U, false, "" },
    SyscallReferenceEntry{ 0x146DU, 0U, 1072U, true, "NtUserGetPointerDeviceRects", "win32kfull.sys", "NtUserGetPointerDeviceRects", 0x92A90U, false, "" },
    SyscallReferenceEntry{ 0x146EU, 0U, 1073U, true, "NtUserGetPointerDevices", "win32kfull.sys", "NtUserGetPointerDevices", 0xB9DE0U, false, "" },
    SyscallReferenceEntry{ 0x146FU, 0U, 1074U, true, "NtUserGetPointerFrameTimes", "win32kbase.sys", "NtUserGetPointerFrameTimes", 0x17C2F0U, false, "" },
    SyscallReferenceEntry{ 0x1470U, 0U, 1075U, true, "NtUserGetPointerIdForPromotion", "win32kfull.sys", "NtUserGetPointerIdForPromotion", 0x2AD130U, false, "" },
    SyscallReferenceEntry{ 0x1471U, 4U, 1076U, true, "NtUserGetPointerInfoList", "win32kbase.sys", "NtUserGetPointerInfoList", 0x113190U, false, "" },
    SyscallReferenceEntry{ 0x1472U, 0U, 1077U, true, "NtUserGetPointerInputTransform", "win32kbase.sys", "NtUserGetPointerInputTransform", 0x17B990U, false, "" },
    SyscallReferenceEntry{ 0x1473U, 0U, 1078U, true, "NtUserGetPointerProprietaryId", "win32kbase.sys", "NtUserGetPointerProprietaryId", 0x1D8150U, false, "" },
    SyscallReferenceEntry{ 0x1474U, 0U, 1079U, true, "NtUserGetPointerType", "win32kbase.sys", "NtUserGetPointerType", 0x1804E0U, false, "" },
    SyscallReferenceEntry{ 0x1475U, 0U, 1081U, true, "NtUserGetPriorityClipboardFormat", "win32kfull.sys", "NtUserGetPriorityClipboardFormat", 0x232800U, false, "" },
    SyscallReferenceEntry{ 0x1476U, 0U, 1082U, true, "NtUserGetProcessDefaultLayout", "win32kfull.sys", "NtUserGetProcessDefaultLayout", 0x233F90U, false, "" },
    SyscallReferenceEntry{ 0x1477U, 0U, 1083U, true, "NtUserGetProcessDpiAwarenessContext", "win32kbase.sys", "NtUserGetProcessDpiAwarenessContext", 0x12E450U, false, "" },
    SyscallReferenceEntry{ 0x1478U, 0U, 1084U, true, "NtUserGetProcessUIContextInformation", "win32kfull.sys", "NtUserGetProcessUIContextInformation", 0x2113B0U, false, "" },
    SyscallReferenceEntry{ 0x1479U, 0U, 1087U, true, "NtUserGetProp2", "win32kfull.sys", "NtUserGetProp2", 0x257180U, false, "" },
    SyscallReferenceEntry{ 0x147AU, 0U, 1088U, true, "NtUserGetQueueIocp", "win32kfull.sys", "NtUserGetQueueIocp", 0x2AD180U, false, "" },
    SyscallReferenceEntry{ 0x147BU, 0U, 1089U, true, "NtUserGetQueueStatus", "win32kfull.sys", "NtUserGetQueueStatus", 0x3FD20U, false, "" },
    SyscallReferenceEntry{ 0x147CU, 0U, 1090U, true, "NtUserGetQueueStatusReadonly", "win32kfull.sys", "NtUserGetQueueStatusReadonly", 0x188760U, false, "" },
    SyscallReferenceEntry{ 0x147DU, 0U, 1091U, true, "NtUserGetRawInputBuffer", "win32kfull.sys", "NtUserGetRawInputBuffer", 0x1D1EE0U, false, "" },
    SyscallReferenceEntry{ 0x147EU, 1U, 1092U, true, "NtUserGetRawInputData", "win32kfull.sys", "NtUserGetRawInputData", 0x18A640U, false, "" },
    SyscallReferenceEntry{ 0x147FU, 0U, 1093U, true, "NtUserGetRawInputDeviceInfo", "win32kfull.sys", "NtUserGetRawInputDeviceInfo", 0x90E10U, false, "" },
    SyscallReferenceEntry{ 0x1480U, 0U, 1094U, true, "NtUserGetRawInputDeviceList", "win32kfull.sys", "NtUserGetRawInputDeviceList", 0xB89A0U, false, "" },
    SyscallReferenceEntry{ 0x1481U, 1U, 1095U, true, "NtUserGetRawPointerDeviceData", "win32kbase.sys", "NtUserGetRawPointerDeviceData", 0x1D8220U, false, "" },
    SyscallReferenceEntry{ 0x1482U, 0U, 1096U, true, "NtUserGetRegisteredRawInputDevices", "win32kfull.sys", "NtUserGetRegisteredRawInputDevices", 0x223ED0U, false, "" },
    SyscallReferenceEntry{ 0x1483U, 0U, 1097U, true, "NtUserGetRequiredCursorSizes", "win32kfull.sys", "NtUserGetRequiredCursorSizes", 0x1D91B0U, false, "" },
    SyscallReferenceEntry{ 0x1484U, 0U, 1098U, true, "NtUserGetResizeDCompositionSynchronizationObject", "win32kfull.sys", "NtUserGetResizeDCompositionSynchronizationObject", 0x2AD1D0U, false, "" },
    SyscallReferenceEntry{ 0x1485U, 0U, 1100U, true, "NtUserGetSendMessageReceiver", "win32kfull.sys", "NtUserGetSendMessageReceiver", 0x2AD3A0U, false, "" },
    SyscallReferenceEntry{ 0x1486U, 0U, 1101U, true, "NtUserGetSharedWindowData", "win32k.sys", "NtUserGetSharedWindowData", 0x25DF4U, false, "" },
    SyscallReferenceEntry{ 0x1487U, 0U, 1103U, true, "NtUserGetSysMenuOffset", "win32kfull.sys", "NtUserGetSysMenuOffset", 0x2AD4E0U, false, "" },
    SyscallReferenceEntry{ 0x1488U, 0U, 1104U, true, "NtUserGetSystemContentRects", "win32kbase.sys", "NtUserGetSystemContentRects", 0x1D8410U, false, "" },
    SyscallReferenceEntry{ 0x1489U, 0U, 1105U, true, "NtUserGetSystemDpiForProcess", "win32kbase.sys", "NtUserGetSystemDpiForProcess", 0x16D7C0U, false, "" },
    SyscallReferenceEntry{ 0x148AU, 0U, 1110U, true, "NtUserGetTopLevelWindow", "win32kfull.sys", "NtUserGetTopLevelWindow", 0x22C5A0U, false, "" },
    SyscallReferenceEntry{ 0x148BU, 0U, 1111U, true, "NtUserGetTouchInputInfo", "win32kfull.sys", "NtUserGetTouchInputInfo", 0x20D400U, false, "" },
    SyscallReferenceEntry{ 0x148CU, 0U, 1112U, true, "NtUserGetTouchValidationStatus", "win32kfull.sys", "NtUserGetTouchValidationStatus", 0x2AD640U, false, "" },
    SyscallReferenceEntry{ 0x148DU, 0U, 1113U, true, "NtUserGetUniformSpaceMapping", "win32kbase.sys", "NtUserGetUniformSpaceMapping", 0x106920U, false, "" },
    SyscallReferenceEntry{ 0x148EU, 0U, 1114U, true, "NtUserGetUnpredictedMessagePos", "win32kfull.sys", "NtUserGetUnpredictedMessagePos", 0x2AD6D0U, false, "" },
    SyscallReferenceEntry{ 0x148FU, 0U, 1117U, true, "NtUserGetUpdatedClipboardFormats", "win32kfull.sys", "NtUserGetUpdatedClipboardFormats", 0x2572E0U, false, "" },
    SyscallReferenceEntry{ 0x1490U, 0U, 1118U, true, "NtUserGetWOWClass", "win32kfull.sys", "NtUserGetWOWClass", 0x2AD720U, false, "" },
    SyscallReferenceEntry{ 0x1491U, 0U, 1119U, true, "NtUserGetWinStationInfo", "win32kfull.sys", "NtUserGetWinStationInfo", 0x2AD830U, false, "" },
    SyscallReferenceEntry{ 0x1492U, 0U, 1120U, true, "NtUserGetWindowBand", "win32kfull.sys", "NtUserGetWindowBand", 0x2AD870U, false, "" },
    SyscallReferenceEntry{ 0x1493U, 0U, 1121U, true, "NtUserGetWindowCompositionAttribute", "win32kfull.sys", "NtUserGetWindowCompositionAttribute", 0x1E9930U, false, "" },
    SyscallReferenceEntry{ 0x1494U, 0U, 1122U, true, "NtUserGetWindowCompositionInfo", "win32kfull.sys", "NtUserGetWindowCompositionInfo", 0x2AD920U, false, "" },
    SyscallReferenceEntry{ 0x1495U, 0U, 1123U, true, "NtUserGetWindowContextHelpId", "win32kfull.sys", "NtUserGetWindowContextHelpId", 0x2AD970U, false, "" },
    SyscallReferenceEntry{ 0x1496U, 0U, 1125U, true, "NtUserGetWindowDisplayAffinity", "win32kfull.sys", "NtUserGetWindowDisplayAffinity", 0x1CBAD0U, false, "" },
    SyscallReferenceEntry{ 0x1497U, 1U, 1126U, true, "NtUserGetWindowFeedbackSetting", "win32kfull.sys", "NtUserGetWindowFeedbackSetting", 0x1D5B80U, false, "" },
    SyscallReferenceEntry{ 0x1498U, 0U, 1127U, true, "NtUserGetWindowMinimizeRect", "win32kfull.sys", "NtUserGetWindowMinimizeRect", 0x1F2080U, false, "" },
    SyscallReferenceEntry{ 0x1499U, 0U, 1129U, true, "NtUserGetWindowProcessHandle", "win32kfull.sys", "NtUserGetWindowProcessHandle", 0x2ADA00U, false, "" },
    SyscallReferenceEntry{ 0x149AU, 0U, 1130U, true, "NtUserGetWindowRgnEx", "win32kfull.sys", "NtUserGetWindowRgnEx", 0x2ADA80U, false, "" },
    SyscallReferenceEntry{ 0x149BU, 0U, 1131U, true, "NtUserGetWindowThreadProcessId", "win32kbase.sys", "NtUserGetWindowThreadProcessId", 0x1D8740U, false, "" },
    SyscallReferenceEntry{ 0x149CU, 0U, 1132U, true, "NtUserGetWindowTrackInfoAsync", "win32kfull.sys", "NtUserGetWindowTrackInfoAsync", 0x2ADCB0U, false, "" },
    SyscallReferenceEntry{ 0x149DU, 0U, 1133U, true, "NtUserGhostWindowFromHungWindow", "win32kfull.sys", "NtUserGhostWindowFromHungWindow", 0x1BCD50U, false, "" },
    SyscallReferenceEntry{ 0x149EU, 0U, 1135U, true, "NtUserHandleDelegatedInput", "win32kfull.sys", "NtUserHandleDelegatedInput", 0x1A9BE0U, false, "" },
    SyscallReferenceEntry{ 0x149FU, 0U, 1136U, true, "NtUserHandleSystemThreadCreationFailure", "win32kfull.sys", "NtUserHandleSystemThreadCreationFailure", 0x2ADDD0U, false, "" },
    SyscallReferenceEntry{ 0x14A0U, 0U, 1137U, true, "NtUserHardErrorControl", "win32kfull.sys", "NtUserHardErrorControl", 0x22D5B0U, false, "" },
    SyscallReferenceEntry{ 0x14A1U, 0U, 1139U, true, "NtUserHideCursorNoCapture", "win32kfull.sys", "NtUserHideCursorNoCapture", 0x2ADE20U, false, "" },
    SyscallReferenceEntry{ 0x14A2U, 0U, 1140U, true, "NtUserHidePointerContactVisualization", "win32kfull.sys", "NtUserHidePointerContactVisualization", 0x201C60U, false, "" },
    SyscallReferenceEntry{ 0x14A3U, 0U, 1141U, true, "NtUserHiliteMenuItem", "win32kfull.sys", "NtUserHiliteMenuItem", 0x2ADEA0U, false, "" },
    SyscallReferenceEntry{ 0x14A4U, 0U, 1142U, true, "NtUserHungWindowFromGhostWindow", "win32kfull.sys", "NtUserHungWindowFromGhostWindow", 0xCEE50U, false, "" },
    SyscallReferenceEntry{ 0x14A5U, 0U, 1143U, true, "NtUserHwndQueryRedirectionInfo", "win32kfull.sys", "NtUserHwndQueryRedirectionInfo", 0x11420U, false, "" },
    SyscallReferenceEntry{ 0x14A6U, 0U, 1144U, true, "NtUserHwndSetRedirectionInfo", "win32kfull.sys", "NtUserHwndSetRedirectionInfo", 0x2AE000U, false, "" },
    SyscallReferenceEntry{ 0x14A7U, 0U, 1145U, true, "NtUserImpersonateDdeClientWindow", "win32kfull.sys", "NtUserImpersonateDdeClientWindow", 0x2AE150U, false, "" },
    SyscallReferenceEntry{ 0x14A8U, 0U, 1146U, true, "NtUserInheritWindowMonitor", "win32kfull.sys", "NtUserInheritWindowMonitor", 0x1F4F00U, false, "" },
    SyscallReferenceEntry{ 0x14A9U, 0U, 1147U, true, "NtUserInitAnsiOem", "win32kfull.sys", "NtUserInitAnsiOem", 0x2AE270U, false, "" },
    SyscallReferenceEntry{ 0x14AAU, 0U, 1149U, true, "NtUserInitThreadCoreMessagingIocp", "win32kfull.sys", "NtUserInitThreadCoreMessagingIocp", 0x2AE2C0U, false, "" },
    SyscallReferenceEntry{ 0x14ABU, 0U, 1150U, true, "NtUserInitThreadCoreMessagingIocp2", "win32kfull.sys", "NtUserInitThreadCoreMessagingIocp2", 0x1D2290U, false, "" },
    SyscallReferenceEntry{ 0x14ACU, 0U, 1151U, true, "NtUserInitialize", "win32k.sys", "NtUserInitialize", 0x14860U, false, "" },
    SyscallReferenceEntry{ 0x14ADU, 0U, 1152U, true, "NtUserInitializeClientPfnArrays", "win32kfull.sys", "NtUserInitializeClientPfnArrays", 0x2AE380U, false, "" },
    SyscallReferenceEntry{ 0x14AEU, 0U, 1153U, true, "NtUserInitializeGenericHidInjection", "win32kbase.sys", "NtUserInitializeGenericHidInjection", 0x1D87B0U, false, "" },
    SyscallReferenceEntry{ 0x14AFU, 3U, 1154U, true, "NtUserInitializeInputDeviceInjection", "win32kbase.sys", "NtUserInitializeInputDeviceInjection", 0x1D8C40U, false, "" },
    SyscallReferenceEntry{ 0x14B0U, 0U, 1157U, true, "NtUserInitializeTouchInjection", "win32kfull.sys", "NtUserInitializeTouchInjection", 0x2AE480U, false, "" },
    SyscallReferenceEntry{ 0x14B1U, 0U, 1158U, true, "NtUserInitializeUserModeMenus", "win32kfull.sys", "NtUserInitializeUserModeMenus", 0x2AE510U, false, "" },
    SyscallReferenceEntry{ 0x14B2U, 0U, 1159U, true, "NtUserInjectDeviceInput", "win32kbase.sys", "NtUserInjectDeviceInput", 0x1D8F60U, false, "" },
    SyscallReferenceEntry{ 0x14B3U, 0U, 1160U, true, "NtUserInjectGenericHidInput", "win32kbase.sys", "NtUserInjectGenericHidInput", 0x190F00U, false, "" },
    SyscallReferenceEntry{ 0x14B4U, 1U, 1161U, true, "NtUserInjectGesture", "win32kfull.sys", "NtUserInjectGesture", 0x2AE5A0U, false, "" },
    SyscallReferenceEntry{ 0x14B5U, 0U, 1162U, true, "NtUserInjectKeyboardInput", "win32kbase.sys", "NtUserInjectKeyboardInput", 0x17F620U, false, "" },
    SyscallReferenceEntry{ 0x14B6U, 0U, 1163U, true, "NtUserInjectMouseInput", "win32kbase.sys", "NtUserInjectMouseInput", 0x1D9890U, false, "" },
    SyscallReferenceEntry{ 0x14B7U, 0U, 1164U, true, "NtUserInjectPointerInput", "win32kbase.sys", "NtUserInjectPointerInput", 0x1DA1A0U, false, "" },
    SyscallReferenceEntry{ 0x14B8U, 0U, 1165U, true, "NtUserInjectTouchInput", "win32kfull.sys", "NtUserInjectTouchInput", 0x2AE870U, false, "" },
    SyscallReferenceEntry{ 0x14B9U, 0U, 1166U, true, "NtUserInjectTouchpadAction", "win32kfull.sys", "NtUserInjectTouchpadAction", 0x2AED00U, false, "" },
    SyscallReferenceEntry{ 0x14BAU, 1U, 1167U, true, "NtUserInteractiveControlQueryUsage", "win32kfull.sys", "NtUserInteractiveControlQueryUsage", 0x2AF190U, false, "" },
    SyscallReferenceEntry{ 0x14BBU, 0U, 1168U, true, "NtUserInternalGetWindowIcon", "win32kfull.sys", "NtUserInternalGetWindowIcon", 0x12F3D0U, false, "" },
    SyscallReferenceEntry{ 0x14BCU, 2U, 1171U, true, "NtUserInternalToUnicode", "win32k.sys", "NtUserInternalToUnicode", 0x245D0U, false, "" },
    SyscallReferenceEntry{ 0x14BDU, 0U, 1174U, true, "NtUserIsChildWindowDpiMessageEnabled", "win32kfull.sys", "NtUserIsChildWindowDpiMessageEnabled", 0x13190U, false, "" },
    SyscallReferenceEntry{ 0x14BEU, 0U, 1176U, true, "NtUserIsInterceptWindow", "win32kfull.sys", "NtUserIsInterceptWindow", 0x2AF270U, false, "" },
    SyscallReferenceEntry{ 0x14BFU, 0U, 1177U, true, "NtUserIsMouseInPointerEnabled", "win32kbase.sys", "NtUserIsMouseInPointerEnabled", 0x179400U, false, "" },
    SyscallReferenceEntry{ 0x14C0U, 0U, 1178U, true, "NtUserIsMouseInputEnabled", "win32kfull.sys", "NtUserIsMouseInputEnabled", 0x2AF330U, false, "" },
    SyscallReferenceEntry{ 0x14C1U, 0U, 1179U, true, "NtUserIsNonClientDpiScalingEnabled", "win32kfull.sys", "NtUserIsNonClientDpiScalingEnabled", 0x13230U, false, "" },
    SyscallReferenceEntry{ 0x14C2U, 0U, 1181U, true, "NtUserIsResizeLayoutSynchronizationEnabled", "win32kfull.sys", "NtUserIsResizeLayoutSynchronizationEnabled", 0x2AF3A0U, false, "" },
    SyscallReferenceEntry{ 0x14C3U, 0U, 1182U, true, "NtUserIsTopLevelWindow", "win32kfull.sys", "NtUserIsTopLevelWindow", 0x27910U, false, "" },
    SyscallReferenceEntry{ 0x14C4U, 0U, 1183U, true, "NtUserIsTouchWindow", "win32kfull.sys", "NtUserIsTouchWindow", 0x231F10U, false, "" },
    SyscallReferenceEntry{ 0x14C5U, 0U, 1184U, true, "NtUserIsUtilitySession", "win32kfull.sys", "NtUserIsUtilitySession", 0x2AF450U, false, "" },
    SyscallReferenceEntry{ 0x14C6U, 0U, 1185U, true, "NtUserIsWindowBroadcastingDpiToChildren", "win32kfull.sys", "NtUserIsWindowBroadcastingDpiToChildren", 0x10D1E0U, false, "" },
    SyscallReferenceEntry{ 0x14C7U, 0U, 1186U, true, "NtUserIsWindowDisplayChangeSuppressed", "win32kfull.sys", "NtUserIsWindowDisplayChangeSuppressed", 0x2AF4E0U, false, "" },
    SyscallReferenceEntry{ 0x14C8U, 0U, 1187U, true, "NtUserIsWindowGDIScaledDpiMessageEnabled", "win32kfull.sys", "NtUserIsWindowGDIScaledDpiMessageEnabled", 0x2AF570U, false, "" },
    SyscallReferenceEntry{ 0x14C9U, 0U, 1188U, true, "NtUserKillSystemTimer", "win32kfull.sys", "NtUserKillSystemTimer", 0x2AF650U, false, "" },
    SyscallReferenceEntry{ 0x14CAU, 0U, 1190U, true, "NtUserLW_LoadFonts", "win32kfull.sys", "NtUserLW_LoadFonts", 0x15E3D0U, false, "" },
    SyscallReferenceEntry{ 0x14CBU, 0U, 1191U, true, "NtUserLayoutCompleted", "win32kfull.sys", "NtUserLayoutCompleted", 0x2AF700U, false, "" },
    SyscallReferenceEntry{ 0x14CCU, 0U, 1192U, true, "NtUserLinkDpiCursor", "win32kfull.sys", "NtUserLinkDpiCursor", 0x1D5A40U, false, "" },
    SyscallReferenceEntry{ 0x14CDU, 0U, 1193U, true, "NtUserLoadCursorsAndIcons", "win32kfull.sys", "NtUserLoadCursorsAndIcons", 0x233EA0U, false, "" },
    SyscallReferenceEntry{ 0x14CEU, 4U, 1194U, true, "NtUserLoadKeyboardLayoutEx", "win32kbase.sys", "NtUserLoadKeyboardLayoutEx", 0x1DADE0U, false, "" },
    SyscallReferenceEntry{ 0x14CFU, 0U, 1195U, true, "NtUserLoadUserApiHook", "win32kfull.sys", "NtUserLoadUserApiHook", 0x1DC890U, false, "" },
    SyscallReferenceEntry{ 0x14D0U, 0U, 1196U, true, "NtUserLockCursor", "win32kbase.sys", "NtUserLockCursor", 0x64110U, false, "" },
    SyscallReferenceEntry{ 0x14D1U, 0U, 1197U, true, "NtUserLockSetForegroundWindow", "win32kfull.sys", "NtUserLockSetForegroundWindow", 0x347E0U, false, "" },
    SyscallReferenceEntry{ 0x14D2U, 0U, 1198U, true, "NtUserLockWindowStation", "win32kfull.sys", "NtUserLockWindowStation", 0x2127E0U, false, "" },
    SyscallReferenceEntry{ 0x14D3U, 0U, 1200U, true, "NtUserLockWorkStation", "win32kfull.sys", "NtUserLockWorkStation", 0x2AF820U, false, "" },
    SyscallReferenceEntry{ 0x14D4U, 0U, 1201U, true, "NtUserLogicalToPerMonitorDPIPhysicalPoint", "win32kfull.sys", "NtUserLogicalToPerMonitorDPIPhysicalPoint", 0x1C4440U, false, "" },
    SyscallReferenceEntry{ 0x14D5U, 0U, 1202U, true, "NtUserLogicalToPhysicalDpiPointForWindow", "win32kfull.sys", "NtUserLogicalToPhysicalDpiPointForWindow", 0x1080A0U, false, "" },
    SyscallReferenceEntry{ 0x14D6U, 0U, 1203U, true, "NtUserLogicalToPhysicalPoint", "win32kfull.sys", "NtUserLogicalToPhysicalPoint", 0x1C47C0U, false, "" },
    SyscallReferenceEntry{ 0x14D7U, 0U, 1204U, true, "NtUserMNDragLeave", "win32kfull.sys", "NtUserMNDragLeave", 0x2AF890U, false, "" },
    SyscallReferenceEntry{ 0x14D8U, 0U, 1205U, true, "NtUserMNDragOver", "win32kfull.sys", "NtUserMNDragOver", 0x2AF8E0U, false, "" },
    SyscallReferenceEntry{ 0x14D9U, 0U, 1206U, true, "NtUserMagControl", "win32kfull.sys", "NtUserMagControl", 0x1C79F0U, false, "" },
    SyscallReferenceEntry{ 0x14DAU, 0U, 1207U, true, "NtUserMagGetContextInformation", "win32kfull.sys", "NtUserMagGetContextInformation", 0x257530U, false, "" },
    SyscallReferenceEntry{ 0x14DBU, 0U, 1208U, true, "NtUserMagSetContextInformation", "win32kfull.sys", "NtUserMagSetContextInformation", 0x2AF9B0U, false, "" },
    SyscallReferenceEntry{ 0x14DCU, 0U, 1209U, true, "NtUserMapDesktopObject", "win32kfull.sys", "NtUserMapDesktopObject", 0x90930U, false, "" },
    SyscallReferenceEntry{ 0x14DDU, 1U, 1210U, true, "NtUserMapPointsByVisualIdentifier", "win32kbase.sys", "NtUserMapPointsByVisualIdentifier", 0x1DB120U, false, "" },
    SyscallReferenceEntry{ 0x14DEU, 0U, 1212U, true, "NtUserMarkWindowForRawMouse", "win32k.sys", "NtUserMarkWindowForRawMouse", 0x2464CU, false, "" },
    SyscallReferenceEntry{ 0x14DFU, 0U, 1213U, true, "NtUserMenuItemFromPoint", "win32kfull.sys", "NtUserMenuItemFromPoint", 0x257BA0U, false, "" },
    SyscallReferenceEntry{ 0x14E0U, 0U, 1214U, true, "NtUserMessageBeep", "win32kfull.sys", "NtUserMessageBeep", 0x34DC0U, false, "" },
    SyscallReferenceEntry{ 0x14E1U, 0U, 1216U, true, "NtUserMinInitialize", "win32k.sys", "NtUserMinInitialize", 0x25E5CU, false, "" },
    SyscallReferenceEntry{ 0x14E2U, 0U, 1217U, true, "NtUserMinMaximize", "win32kfull.sys", "NtUserMinMaximize", 0x2B0720U, false, "" },
    SyscallReferenceEntry{ 0x14E3U, 0U, 1219U, true, "NtUserModifyWindowTouchCapability", "win32kfull.sys", "NtUserModifyWindowTouchCapability", 0x20FB30U, false, "" },
    SyscallReferenceEntry{ 0x14E4U, 1U, 1221U, true, "NtUserMsgWaitForMultipleObjectsEx", "win32kfull.sys", "NtUserMsgWaitForMultipleObjectsEx", 0x3E550U, false, "" },
    SyscallReferenceEntry{ 0x14E5U, 0U, 1222U, true, "NtUserNavigateFocus", "win32kfull.sys", "NtUserNavigateFocus", 0x2B08B0U, false, "" },
    SyscallReferenceEntry{ 0x14E6U, 0U, 1223U, true, "NtUserNlsKbdSendIMENotification", "win32kfull.sys", "NtUserNlsKbdSendIMENotification", 0x2B0B70U, false, "" },
    SyscallReferenceEntry{ 0x14E7U, 0U, 1224U, true, "NtUserNotifyIMEStatus", "win32kfull.sys", "NtUserNotifyIMEStatus", 0x1C9F40U, false, "" },
    SyscallReferenceEntry{ 0x14E8U, 0U, 1225U, true, "NtUserNotifyOverlayWindow", "win32kfull.sys", "NtUserNotifyOverlayWindow", 0x2B0BD0U, false, "" },
    SyscallReferenceEntry{ 0x14E9U, 0U, 1230U, true, "NtUserOpenInputDesktop", "win32kbase.sys", "NtUserOpenInputDesktop", 0x145330U, false, "" },
    SyscallReferenceEntry{ 0x14EAU, 0U, 1231U, true, "NtUserOpenThreadDesktop", "win32kfull.sys", "NtUserOpenThreadDesktop", 0x217730U, false, "" },
    SyscallReferenceEntry{ 0x14EBU, 0U, 1235U, true, "NtUserPaintMonitor", "win32kfull.sys", "NtUserPaintMonitor", 0x2B0D00U, false, "" },
    SyscallReferenceEntry{ 0x14ECU, 0U, 1237U, true, "NtUserPerMonitorDPIPhysicalToLogicalPoint", "win32kfull.sys", "NtUserPerMonitorDPIPhysicalToLogicalPoint", 0x1C4270U, false, "" },
    SyscallReferenceEntry{ 0x14EDU, 0U, 1238U, true, "NtUserPhysicalToLogicalDpiPointForWindow", "win32kfull.sys", "NtUserPhysicalToLogicalDpiPointForWindow", 0x107F90U, false, "" },
    SyscallReferenceEntry{ 0x14EEU, 0U, 1239U, true, "NtUserPhysicalToLogicalPoint", "win32kfull.sys", "NtUserPhysicalToLogicalPoint", 0x1C4650U, false, "" },
    SyscallReferenceEntry{ 0x14EFU, 0U, 1240U, true, "NtUserPlayEventSound", "win32kfull.sys", "NtUserPlayEventSound", 0x2B0E10U, false, "" },
    SyscallReferenceEntry{ 0x14F0U, 0U, 1241U, true, "NtUserPostKeyboardInputMessage", "win32kbase.sys", "NtUserPostKeyboardInputMessage", 0x1DB520U, false, "" },
    SyscallReferenceEntry{ 0x14F1U, 0U, 1243U, true, "NtUserPostQuitMessage", "win32kfull.sys", "NtUserPostQuitMessage", 0xDA2E0U, false, "" },
    SyscallReferenceEntry{ 0x14F2U, 0U, 1245U, true, "NtUserPrepareForLogoff", "win32kfull.sys", "NtUserPrepareForLogoff", 0x225CA0U, false, "" },
    SyscallReferenceEntry{ 0x14F3U, 0U, 1246U, true, "NtUserPrintWindow", "win32kfull.sys", "NtUserPrintWindow", 0x2B0E50U, false, "" },
    SyscallReferenceEntry{ 0x14F4U, 0U, 1248U, true, "NtUserProcessInkFeedbackCommand", "win32kfull.sys", "NtUserProcessInkFeedbackCommand", 0x2B0F30U, false, "" },
    SyscallReferenceEntry{ 0x14F5U, 0U, 1249U, true, "NtUserPromoteMouseInPointer", "win32kfull.sys", "NtUserPromoteMouseInPointer", 0x2B1070U, false, "" },
    SyscallReferenceEntry{ 0x14F6U, 0U, 1250U, true, "NtUserPromotePointer", "win32kfull.sys", "NtUserPromotePointer", 0x31420U, false, "" },
    SyscallReferenceEntry{ 0x14F7U, 0U, 1252U, true, "NtUserQueryBSDRWindow", "win32kfull.sys", "NtUserQueryBSDRWindow", 0x2B10E0U, false, "" },
    SyscallReferenceEntry{ 0x14F8U, 1U, 1253U, true, "NtUserQueryDisplayConfig", "win32kbase.sys", "NtUserQueryDisplayConfig", 0xCDD10U, false, "" },
    SyscallReferenceEntry{ 0x14F9U, 0U, 1254U, true, "NtUserQueryInformationThread", "win32kfull.sys", "NtUserQueryInformationThread", 0x16A60U, false, "" },
    SyscallReferenceEntry{ 0x14FAU, 0U, 1255U, true, "NtUserQueryInputContext", "win32kfull.sys", "NtUserQueryInputContext", 0x1E8F50U, false, "" },
    SyscallReferenceEntry{ 0x14FBU, 0U, 1258U, true, "NtUserRaiseLowerShellWindow", "win32kfull.sys", "NtUserRaiseLowerShellWindow", 0x2B1150U, false, "" },
    SyscallReferenceEntry{ 0x14FCU, 0U, 1259U, true, "NtUserRealChildWindowFromPoint", "win32kfull.sys", "NtUserRealChildWindowFromPoint", 0xD7650U, false, "" },
    SyscallReferenceEntry{ 0x14FDU, 0U, 1261U, true, "NtUserRealWaitMessageEx", "win32kfull.sys", "NtUserRealWaitMessageEx", 0x2B12C0U, false, "" },
    SyscallReferenceEntry{ 0x14FEU, 0U, 1262U, true, "NtUserRealizePalette", "win32kfull.sys", "NtUserRealizePalette", 0x1E4AF0U, false, "" },
    SyscallReferenceEntry{ 0x14FFU, 0U, 1263U, true, "NtUserReassociateQueueEventCompletionPacket", "win32kfull.sys", "NtUserReassociateQueueEventCompletionPacket", 0x2B1340U, false, "" },
    SyscallReferenceEntry{ 0x1500U, 0U, 1264U, true, "NtUserRedrawFrame", "win32kfull.sys", "NtUserRedrawFrame", 0x2B1380U, false, "" },
    SyscallReferenceEntry{ 0x1501U, 0U, 1265U, true, "NtUserRedrawFrameAndHook", "win32kfull.sys", "NtUserRedrawFrameAndHook", 0x2B1430U, false, "" },
    SyscallReferenceEntry{ 0x1502U, 0U, 1266U, true, "NtUserRedrawTitle", "win32kfull.sys", "NtUserRedrawTitle", 0x2B1510U, false, "" },
    SyscallReferenceEntry{ 0x1503U, 0U, 1268U, true, "NtUserRegisterBSDRWindow", "win32kfull.sys", "NtUserRegisterBSDRWindow", 0x2B15B0U, false, "" },
    SyscallReferenceEntry{ 0x1504U, 0U, 1270U, true, "NtUserRegisterCloakedNotification", "win32kfull.sys", "NtUserRegisterCloakedNotification", 0x2B1720U, false, "" },
    SyscallReferenceEntry{ 0x1505U, 0U, 1271U, true, "NtUserRegisterCoreMessagingEndPoint", "win32kfull.sys", "NtUserRegisterCoreMessagingEndPoint", 0x2B1810U, false, "" },
    SyscallReferenceEntry{ 0x1506U, 0U, 1272U, true, "NtUserRegisterDManipHook", "win32kfull.sys", "NtUserRegisterDManipHook", 0x233410U, false, "" },
    SyscallReferenceEntry{ 0x1507U, 0U, 1273U, true, "NtUserRegisterEdgy", "win32kfull.sys", "NtUserRegisterEdgy", 0x5DE50U, false, "" },
    SyscallReferenceEntry{ 0x1508U, 0U, 1274U, true, "NtUserRegisterErrorReportingDialog", "win32kfull.sys", "NtUserRegisterErrorReportingDialog", 0x2B1B00U, false, "" },
    SyscallReferenceEntry{ 0x1509U, 0U, 1275U, true, "NtUserRegisterForCustomDockTargets", "win32kfull.sys", "NtUserRegisterForCustomDockTargets", 0x2B1BA0U, false, "" },
    SyscallReferenceEntry{ 0x150AU, 0U, 1276U, true, "NtUserRegisterForTooltipDismissNotification", "win32kfull.sys", "NtUserRegisterForTooltipDismissNotification", 0x2B1F30U, false, "" },
    SyscallReferenceEntry{ 0x150BU, 0U, 1277U, true, "NtUserRegisterGhostWindow", "win32kfull.sys", "NtUserRegisterGhostWindow", 0x17B380U, false, "" },
    SyscallReferenceEntry{ 0x150CU, 0U, 1278U, true, "NtUserRegisterHotKey", "win32kfull.sys", "NtUserRegisterHotKey", 0x1D7630U, false, "" },
    SyscallReferenceEntry{ 0x150DU, 0U, 1279U, true, "NtUserRegisterLPK", "win32kfull.sys", "NtUserRegisterLPK", 0x1DBC50U, false, "" },
    SyscallReferenceEntry{ 0x150EU, 0U, 1280U, true, "NtUserRegisterLogonProcess", "win32kbase.sys", "NtUserRegisterLogonProcess", 0x1704C0U, false, "" },
    SyscallReferenceEntry{ 0x150FU, 0U, 1281U, true, "NtUserRegisterManipulationThread", "win32kbase.sys", "NtUserRegisterManipulationThread", 0x1DB740U, false, "" },
    SyscallReferenceEntry{ 0x1510U, 0U, 1282U, true, "NtUserRegisterPointerDeviceNotifications", "win32kfull.sys", "NtUserRegisterPointerDeviceNotifications", 0x258B70U, false, "" },
    SyscallReferenceEntry{ 0x1511U, 0U, 1283U, true, "NtUserRegisterPointerInputTarget", "win32kfull.sys", "NtUserRegisterPointerInputTarget", 0x2B2020U, false, "" },
    SyscallReferenceEntry{ 0x1512U, 0U, 1285U, true, "NtUserRegisterRawInputDevices", "win32kfull.sys", "NtUserRegisterRawInputDevices", 0xDBF30U, false, "" },
    SyscallReferenceEntry{ 0x1513U, 0U, 1286U, true, "NtUserRegisterServicesProcess", "win32kfull.sys", "NtUserRegisterServicesProcess", 0x2B21A0U, false, "" },
    SyscallReferenceEntry{ 0x1514U, 0U, 1287U, true, "NtUserRegisterSessionPort", "win32kbase.sys", "NtUserRegisterSessionPort", 0x178780U, false, "" },
    SyscallReferenceEntry{ 0x1515U, 0U, 1288U, true, "NtUserRegisterShellHookWindow", "win32kfull.sys", "NtUserRegisterShellHookWindow", 0x1C39A0U, false, "" },
    SyscallReferenceEntry{ 0x1516U, 0U, 1290U, true, "NtUserRegisterSiblingFrostWindow", "win32kfull.sys", "NtUserRegisterSiblingFrostWindow", 0x2B2260U, false, "" },
    SyscallReferenceEntry{ 0x1517U, 0U, 1291U, true, "NtUserRegisterSystemThread", "win32kfull.sys", "NtUserRegisterSystemThread", 0x2B22B0U, false, "" },
    SyscallReferenceEntry{ 0x1518U, 0U, 1292U, true, "NtUserRegisterTasklist", "win32kfull.sys", "NtUserRegisterTasklist", 0x2B2300U, false, "" },
    SyscallReferenceEntry{ 0x1519U, 0U, 1293U, true, "NtUserRegisterTouchHitTestingWindow", "win32kfull.sys", "NtUserRegisterTouchHitTestingWindow", 0x1E5300U, false, "" },
    SyscallReferenceEntry{ 0x151AU, 0U, 1294U, true, "NtUserRegisterTouchPadCapable", "win32kbase.sys", "NtUserRegisterTouchPadCapable", 0x1834D0U, false, "" },
    SyscallReferenceEntry{ 0x151BU, 0U, 1295U, true, "NtUserRegisterTouchpadCapableWindow", "win32kfull.sys", "NtUserRegisterTouchpadCapableWindow", 0x2B2390U, false, "" },
    SyscallReferenceEntry{ 0x151CU, 0U, 1296U, true, "NtUserRegisterUserApiHook", "win32kfull.sys", "NtUserRegisterUserApiHook", 0x225490U, false, "" },
    SyscallReferenceEntry{ 0x151DU, 0U, 1298U, true, "NtUserRegisterWindowArrangementCallout", "win32kfull.sys", "NtUserRegisterWindowArrangementCallout", 0x2B2450U, false, "" },
    SyscallReferenceEntry{ 0x151EU, 0U, 1300U, true, "NtUserReleaseCapture", "win32kfull.sys", "NtUserReleaseCapture", 0xA6870U, false, "" },
    SyscallReferenceEntry{ 0x151FU, 0U, 1301U, true, "NtUserReleaseDC", "win32kbase.sys", "NtUserReleaseDC", 0x527D0U, false, "" },
    SyscallReferenceEntry{ 0x1520U, 0U, 1302U, true, "NtUserReleaseDwmHitTestWaiters", "win32kbase.sys", "NtUserReleaseDwmHitTestWaiters", 0x121590U, false, "" },
    SyscallReferenceEntry{ 0x1521U, 0U, 1303U, true, "NtUserRemoteConnect", "win32kfull.sys", "NtUserRemoteConnect", 0x205C00U, false, "" },
    SyscallReferenceEntry{ 0x1522U, 0U, 1304U, true, "NtUserRemoteConnectState", "win32kfull.sys", "NtUserRemoteConnectState", 0x1DDC90U, false, "" },
    SyscallReferenceEntry{ 0x1523U, 0U, 1305U, true, "NtUserRemoteConsoleShadowStop", "win32kfull.sys", "NtUserRemoteConsoleShadowStop", 0x2B24F0U, false, "" },
    SyscallReferenceEntry{ 0x1524U, 0U, 1306U, true, "NtUserRemoteDisconnect", "win32kfull.sys", "NtUserRemoteDisconnect", 0x1EC950U, false, "" },
    SyscallReferenceEntry{ 0x1525U, 0U, 1307U, true, "NtUserRemoteNotify", "win32kfull.sys", "NtUserRemoteNotify", 0x229E40U, false, "" },
    SyscallReferenceEntry{ 0x1526U, 0U, 1308U, true, "NtUserRemotePassthruDisable", "win32kfull.sys", "NtUserRemotePassthruDisable", 0x2B2530U, false, "" },
    SyscallReferenceEntry{ 0x1527U, 0U, 1309U, true, "NtUserRemotePassthruEnable", "win32kfull.sys", "NtUserRemotePassthruEnable", 0x2B2570U, false, "" },
    SyscallReferenceEntry{ 0x1528U, 0U, 1310U, true, "NtUserRemoteReconnect", "win32kfull.sys", "NtUserRemoteReconnect", 0x2B25B0U, false, "" },
    SyscallReferenceEntry{ 0x1529U, 0U, 1311U, true, "NtUserRemoteRedrawRectangle", "win32kfull.sys", "NtUserRemoteRedrawRectangle", 0x2B25F0U, false, "" },
    SyscallReferenceEntry{ 0x152AU, 0U, 1312U, true, "NtUserRemoteRedrawScreen", "win32kfull.sys", "NtUserRemoteRedrawScreen", 0x2B26A0U, false, "" },
    SyscallReferenceEntry{ 0x152BU, 0U, 1313U, true, "NtUserRemoteShadowCleanup", "win32kfull.sys", "NtUserRemoteShadowCleanup", 0x2B2750U, false, "" },
    SyscallReferenceEntry{ 0x152CU, 0U, 1314U, true, "NtUserRemoteShadowSetup", "win32kfull.sys", "NtUserRemoteShadowSetup", 0x2B27A0U, false, "" },
    SyscallReferenceEntry{ 0x152DU, 0U, 1315U, true, "NtUserRemoteShadowStart", "win32kfull.sys", "NtUserRemoteShadowStart", 0x2B27E0U, false, "" },
    SyscallReferenceEntry{ 0x152EU, 0U, 1316U, true, "NtUserRemoteShadowStop", "win32kfull.sys", "NtUserRemoteShadowStop", 0x2B2830U, false, "" },
    SyscallReferenceEntry{ 0x152FU, 0U, 1317U, true, "NtUserRemoteStopScreenUpdates", "win32kfull.sys", "NtUserRemoteStopScreenUpdates", 0x2B2870U, false, "" },
    SyscallReferenceEntry{ 0x1530U, 0U, 1318U, true, "NtUserRemoteThinwireStats", "win32kfull.sys", "NtUserRemoteThinwireStats", 0x2B28F0U, false, "" },
    SyscallReferenceEntry{ 0x1531U, 0U, 1319U, true, "NtUserRemoveClipboardFormatListener", "win32kfull.sys", "NtUserRemoveClipboardFormatListener", 0x36180U, false, "" },
    SyscallReferenceEntry{ 0x1532U, 0U, 1320U, true, "NtUserRemoveInjectionDevice", "win32kbase.sys", "NtUserRemoveInjectionDevice", 0x1DB860U, false, "" },
    SyscallReferenceEntry{ 0x1533U, 0U, 1323U, true, "NtUserRemoveQueueCompletion", "win32kfull.sys", "NtUserRemoveQueueCompletion", 0x2B2930U, false, "" },
    SyscallReferenceEntry{ 0x1534U, 0U, 1324U, true, "NtUserRemoveVisualIdentifier", "win32kbase.sys", "NtUserRemoveVisualIdentifier", 0x1DBA20U, false, "" },
    SyscallReferenceEntry{ 0x1535U, 0U, 1325U, true, "NtUserReplyMessage", "win32kfull.sys", "NtUserReplyMessage", 0xDA3D0U, false, "" },
    SyscallReferenceEntry{ 0x1536U, 2U, 1326U, true, "NtUserReportInertia", "win32kbase.sys", "NtUserReportInertia", 0x16C130U, false, "" },
    SyscallReferenceEntry{ 0x1537U, 0U, 1327U, true, "NtUserRequestLowLatencyProfile", "win32kfull.sys", "NtUserRequestLowLatencyProfile", 0x2B2970U, false, "" },
    SyscallReferenceEntry{ 0x1538U, 0U, 1328U, true, "NtUserResetDblClk", "win32kfull.sys", "NtUserResetDblClk", 0x2B2BC0U, false, "" },
    SyscallReferenceEntry{ 0x1539U, 0U, 1329U, true, "NtUserResolveDesktopForWOW", "win32kfull.sys", "NtUserResolveDesktopForWOW", 0x2B2C10U, false, "" },
    SyscallReferenceEntry{ 0x153AU, 0U, 1330U, true, "NtUserRestoreWindowDpiChanges", "win32kfull.sys", "NtUserRestoreWindowDpiChanges", 0x233840U, false, "" },
    SyscallReferenceEntry{ 0x153BU, 0U, 1332U, true, "NtUserScaleSystemMetricForDPIWithoutCache", "win32kfull.sys", "NtUserScaleSystemMetricForDPIWithoutCache", 0x2079C0U, false, "" },
    SyscallReferenceEntry{ 0x153CU, 0U, 1333U, true, "NtUserScheduleDispatchNotification", "win32kfull.sys", "NtUserScheduleDispatchNotification", 0x188AA0U, false, "" },
    SyscallReferenceEntry{ 0x153DU, 0U, 1337U, true, "NtUserSendEventMessage", "win32kfull.sys", "NtUserSendEventMessage", 0x258E20U, false, "" },
    SyscallReferenceEntry{ 0x153EU, 0U, 1339U, true, "NtUserSendInteractiveControlHapticsReport", "win32kfull.sys", "NtUserSendInteractiveControlHapticsReport", 0x2B2E30U, false, "" },
    SyscallReferenceEntry{ 0x153FU, 0U, 1340U, true, "NtUserSetActivationFilter", "win32kfull.sys", "NtUserSetActivationFilter", 0x210150U, false, "" },
    SyscallReferenceEntry{ 0x1540U, 0U, 1341U, true, "NtUserSetActiveProcessForMonitor", "win32kfull.sys", "NtUserSetActiveProcessForMonitor", 0x160190U, false, "" },
    SyscallReferenceEntry{ 0x1541U, 0U, 1343U, true, "NtUserSetAdditionalForegroundBoostProcesses", "win32kbase.sys", "NtUserSetAdditionalForegroundBoostProcesses", 0x1DBAB0U, false, "" },
    SyscallReferenceEntry{ 0x1542U, 0U, 1344U, true, "NtUserSetAdditionalPowerThrottlingProcess", "win32kfull.sys", "NtUserSetAdditionalPowerThrottlingProcess", 0x2B2EF0U, false, "" },
    SyscallReferenceEntry{ 0x1543U, 0U, 1345U, true, "NtUserSetAppImeLevel", "win32kfull.sys", "NtUserSetAppImeLevel", 0x2B3120U, false, "" },
    SyscallReferenceEntry{ 0x1544U, 0U, 1346U, true, "NtUserSetAutoRotation", "win32kfull.sys", "NtUserSetAutoRotation", 0x2B3200U, false, "" },
    SyscallReferenceEntry{ 0x1545U, 0U, 1347U, true, "NtUserSetBridgeWindowChild", "win32kfull.sys", "NtUserSetBridgeWindowChild", 0x2B3270U, false, "" },
    SyscallReferenceEntry{ 0x1546U, 0U, 1348U, true, "NtUserSetBrokeredForeground", "win32kfull.sys", "NtUserSetBrokeredForeground", 0x232E40U, false, "" },
    SyscallReferenceEntry{ 0x1547U, 0U, 1349U, true, "NtUserSetCalibrationData", "win32kfull.sys", "NtUserSetCalibrationData", 0x2B33B0U, false, "" },
    SyscallReferenceEntry{ 0x1548U, 0U, 1350U, true, "NtUserSetCancelRotationDelayHintWindow", "win32kfull.sys", "NtUserSetCancelRotationDelayHintWindow", 0x2B36E0U, false, "" },
    SyscallReferenceEntry{ 0x1549U, 0U, 1352U, true, "NtUserSetCaretBlinkTime", "win32kfull.sys", "NtUserSetCaretBlinkTime", 0xD4150U, false, "" },
    SyscallReferenceEntry{ 0x154AU, 0U, 1353U, true, "NtUserSetCaretPos", "win32kfull.sys", "NtUserSetCaretPos", 0x625E0U, false, "" },
    SyscallReferenceEntry{ 0x154BU, 0U, 1354U, true, "NtUserSetChildWindowNoActivate", "win32kfull.sys", "NtUserSetChildWindowNoActivate", 0x22A4F0U, false, "" },
    SyscallReferenceEntry{ 0x154CU, 0U, 1357U, true, "NtUserSetClassWord", "win32kfull.sys", "NtUserSetClassWord", 0x2B3A10U, false, "" },
    SyscallReferenceEntry{ 0x154DU, 0U, 1360U, true, "NtUserSetCoreWindow", "win32kfull.sys", "NtUserSetCoreWindow", 0x2B3A90U, false, "" },
    SyscallReferenceEntry{ 0x154EU, 0U, 1361U, true, "NtUserSetCoreWindowPartner", "win32kfull.sys", "NtUserSetCoreWindowPartner", 0x1CBC90U, false, "" },
    SyscallReferenceEntry{ 0x154FU, 0U, 1362U, true, "NtUserSetCoveredWindowStates", "win32kfull.sys", "NtUserSetCoveredWindowStates", 0x17B590U, false, "" },
    SyscallReferenceEntry{ 0x1550U, 1U, 1366U, true, "NtUserSetCursorIconDataEx", "win32kfull.sys", "NtUserSetCursorIconDataEx", 0x12F5E0U, false, "" },
    SyscallReferenceEntry{ 0x1551U, 0U, 1367U, true, "NtUserSetCursorPos", "win32kfull.sys", "NtUserSetCursorPos", 0xD4220U, false, "" },
    SyscallReferenceEntry{ 0x1552U, 0U, 1368U, true, "NtUserSetDesktopColorTransform", "win32kfull.sys", "NtUserSetDesktopColorTransform", 0x2B3B70U, false, "" },
    SyscallReferenceEntry{ 0x1553U, 0U, 1369U, true, "NtUserSetDesktopVisualInputSink", "win32kbase.sys", "NtUserSetDesktopVisualInputSink", 0x1DBDB0U, false, "" },
    SyscallReferenceEntry{ 0x1554U, 0U, 1370U, true, "NtUserSetDialogControlDpiChangeBehavior", "win32kfull.sys", "NtUserSetDialogControlDpiChangeBehavior", 0x2B3C50U, false, "" },
    SyscallReferenceEntry{ 0x1555U, 0U, 1371U, true, "NtUserSetDialogPointer", "win32kfull.sys", "NtUserSetDialogPointer", 0x2B3D50U, false, "" },
    SyscallReferenceEntry{ 0x1556U, 0U, 1372U, true, "NtUserSetDialogSystemMenu", "win32kfull.sys", "NtUserSetDialogSystemMenu", 0x2B3DF0U, false, "" },
    SyscallReferenceEntry{ 0x1557U, 0U, 1373U, true, "NtUserSetDisplayAutoRotationPreferences", "win32kfull.sys", "NtUserSetDisplayAutoRotationPreferences", 0x2437D0U, false, "" },
    SyscallReferenceEntry{ 0x1558U, 1U, 1374U, true, "NtUserSetDisplayConfig", "win32kbase.sys", "NtUserSetDisplayConfig", 0x1DBE80U, false, "" },
    SyscallReferenceEntry{ 0x1559U, 0U, 1375U, true, "NtUserSetDisplayMapping", "win32kfull.sys", "NtUserSetDisplayMapping", 0x2B3E90U, false, "" },
    SyscallReferenceEntry{ 0x155AU, 0U, 1376U, true, "NtUserSetDoubleClickTime", "win32kfull.sys", "NtUserSetDoubleClickTime", 0x2B4080U, false, "" },
    SyscallReferenceEntry{ 0x155BU, 0U, 1377U, true, "NtUserSetDpiForWindow", "win32kfull.sys", "NtUserSetDpiForWindow", 0x2B40C0U, false, "" },
    SyscallReferenceEntry{ 0x155CU, 0U, 1379U, true, "NtUserSetFeatureReportResponse", "win32kbase.sys", "NtUserSetFeatureReportResponse", 0x1DC5A0U, false, "" },
    SyscallReferenceEntry{ 0x155DU, 0U, 1381U, true, "NtUserSetForegroundRedirectionForActivationObject", "win32kbase.sys", "NtUserSetForegroundRedirectionForActivationObject", 0x1DCAB0U, false, "" },
    SyscallReferenceEntry{ 0x155EU, 0U, 1382U, true, "NtUserSetForegroundWindow", "win32kfull.sys", "NtUserSetForegroundWindow", 0x2B4160U, false, "" },
    SyscallReferenceEntry{ 0x155FU, 0U, 1383U, true, "NtUserSetForegroundWindowForApplication", "win32kfull.sys", "NtUserSetForegroundWindowForApplication", 0x2B4200U, false, "" },
    SyscallReferenceEntry{ 0x1560U, 0U, 1384U, true, "NtUserSetFullscreenMagnifierOffsetsDWMUpdated", "win32kfull.sys", "NtUserSetFullscreenMagnifierOffsetsDWMUpdated", 0x2B42C0U, false, "" },
    SyscallReferenceEntry{ 0x1561U, 0U, 1385U, true, "NtUserSetGUISystemInformation", "win32kfull.sys", "NtUserSetGUISystemInformation", 0x2B4340U, false, "" },
    SyscallReferenceEntry{ 0x1562U, 1U, 1386U, true, "NtUserSetGestureConfig", "win32kfull.sys", "NtUserSetGestureConfig", 0x2B43E0U, false, "" },
    SyscallReferenceEntry{ 0x1563U, 1U, 1387U, true, "NtUserSetImeHotKey", "win32kfull.sys", "NtUserSetImeHotKey", 0x1E54C0U, false, "" },
    SyscallReferenceEntry{ 0x1564U, 0U, 1388U, true, "NtUserSetImeInfoEx", "win32kfull.sys", "NtUserSetImeInfoEx", 0x2B4590U, false, "" },
    SyscallReferenceEntry{ 0x1565U, 0U, 1389U, true, "NtUserSetImeOwnerWindow", "win32kfull.sys", "NtUserSetImeOwnerWindow", 0x5FA90U, false, "" },
    SyscallReferenceEntry{ 0x1566U, 0U, 1391U, true, "NtUserSetInputServiceState", "win32kbase.sys", "NtUserSetInputServiceState", 0xB0070U, false, "" },
    SyscallReferenceEntry{ 0x1567U, 0U, 1392U, true, "NtUserSetInteractiveControlFocus", "win32kfull.sys", "NtUserSetInteractiveControlFocus", 0x2B46C0U, false, "" },
    SyscallReferenceEntry{ 0x1568U, 1U, 1393U, true, "NtUserSetInteractiveCtrlRotationAngle", "win32kfull.sys", "NtUserSetInteractiveCtrlRotationAngle", 0x2B47D0U, false, "" },
    SyscallReferenceEntry{ 0x1569U, 0U, 1394U, true, "NtUserSetInternalWindowPos", "win32kfull.sys", "NtUserSetInternalWindowPos", 0x2B4860U, false, "" },
    SyscallReferenceEntry{ 0x156AU, 0U, 1395U, true, "NtUserSetJobUILimits", "win32kfull.sys", "NtUserSetJobUILimits", 0x2B49A0U, false, "" },
    SyscallReferenceEntry{ 0x156BU, 0U, 1397U, true, "NtUserSetLayeredWindowAttributes", "win32kfull.sys", "NtUserSetLayeredWindowAttributes", 0x11FA0U, false, "" },
    SyscallReferenceEntry{ 0x156CU, 0U, 1398U, true, "NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated", "win32kfull.sys", "NtUserSetMagnificationDesktopMagnifierOffsetsDWMUpdated", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x156DU, 2U, 1399U, true, "NtUserSetManipulationInputTarget", "win32kbase.sys", "NtUserSetManipulationInputTarget", 0xAAC0U, false, "" },
    SyscallReferenceEntry{ 0x156EU, 0U, 1400U, true, "NtUserSetMaxTouchpadSensitivity", "win32kfull.sys", "NtUserSetMaxTouchpadSensitivity", 0x2B4AC0U, false, "" },
    SyscallReferenceEntry{ 0x156FU, 0U, 1401U, true, "NtUserSetMenu", "win32kfull.sys", "NtUserSetMenu", 0x259680U, false, "" },
    SyscallReferenceEntry{ 0x1570U, 0U, 1402U, true, "NtUserSetMenuContextHelpId", "win32kfull.sys", "NtUserSetMenuContextHelpId", 0x2B4B50U, false, "" },
    SyscallReferenceEntry{ 0x1571U, 0U, 1404U, true, "NtUserSetMenuFlagRtoL", "win32kfull.sys", "NtUserSetMenuFlagRtoL", 0x259920U, false, "" },
    SyscallReferenceEntry{ 0x1572U, 0U, 1405U, true, "NtUserSetMessageExtraInfo", "win32kfull.sys", "NtUserSetMessageExtraInfo", 0x213EA0U, false, "" },
    SyscallReferenceEntry{ 0x1573U, 0U, 1406U, true, "NtUserSetMirrorRendering", "win32kfull.sys", "NtUserSetMirrorRendering", 0x2B4C60U, false, "" },
    SyscallReferenceEntry{ 0x1574U, 0U, 1407U, true, "NtUserSetModernAppWindow", "win32kfull.sys", "NtUserSetModernAppWindow", 0x2B4D30U, false, "" },
    SyscallReferenceEntry{ 0x1575U, 0U, 1408U, true, "NtUserSetMonitorWorkArea", "win32k.sys", "NtUserSetMonitorWorkArea", 0x25E98U, false, "" },
    SyscallReferenceEntry{ 0x1576U, 0U, 1409U, true, "NtUserSetMsgBox", "win32kfull.sys", "NtUserSetMsgBox", 0x22B610U, false, "" },
    SyscallReferenceEntry{ 0x1577U, 0U, 1410U, true, "NtUserSetObjectInformation", "win32kfull.sys", "NtUserSetObjectInformation", 0x2B4DD0U, false, "" },
    SyscallReferenceEntry{ 0x1578U, 0U, 1413U, true, "NtUserSetProcessDefaultLayout", "win32kfull.sys", "NtUserSetProcessDefaultLayout", 0x22BE30U, false, "" },
    SyscallReferenceEntry{ 0x1579U, 0U, 1414U, true, "NtUserSetProcessDpiAwarenessContext", "win32kbase.sys", "NtUserSetProcessDpiAwarenessContext", 0x65B30U, false, "" },
    SyscallReferenceEntry{ 0x157AU, 0U, 1415U, true, "NtUserSetProcessInteractionFlags", "win32kfull.sys", "NtUserSetProcessInteractionFlags", 0x2767A0U, false, "" },
    SyscallReferenceEntry{ 0x157BU, 0U, 1416U, true, "NtUserSetProcessLaunchForegroundPolicy", "win32kbase.sys", "NtUserSetProcessLaunchForegroundPolicy", 0x191730U, false, "" },
    SyscallReferenceEntry{ 0x157CU, 0U, 1417U, true, "NtUserSetProcessMousewheelRoutingMode", "win32kbase.sys", "NtUserSetProcessMousewheelRoutingMode", 0x1DCC40U, false, "" },
    SyscallReferenceEntry{ 0x157DU, 0U, 1418U, true, "NtUserSetProcessRestrictionExemption", "win32kfull.sys", "NtUserSetProcessRestrictionExemption", 0x2B4F20U, false, "" },
    SyscallReferenceEntry{ 0x157EU, 0U, 1419U, true, "NtUserSetProcessUIAccessZorder", "win32kfull.sys", "NtUserSetProcessUIAccessZorder", 0x2B4FD0U, false, "" },
    SyscallReferenceEntry{ 0x157FU, 0U, 1421U, true, "NtUserSetProgmanWindow", "win32kfull.sys", "NtUserSetProgmanWindow", 0x2B5050U, false, "" },
    SyscallReferenceEntry{ 0x1580U, 0U, 1423U, true, "NtUserSetProp2", "win32kfull.sys", "NtUserSetProp2", 0x259A10U, false, "" },
    SyscallReferenceEntry{ 0x1581U, 0U, 1426U, true, "NtUserSetSharedWindowData", "win32k.sys", "NtUserSetSharedWindowData", 0x25EE4U, false, "" },
    SyscallReferenceEntry{ 0x1582U, 0U, 1427U, true, "NtUserSetShellChangeNotifyHWND", "win32kfull.sys", "NtUserSetShellChangeNotifyHWND", 0x2326C0U, false, "" },
    SyscallReferenceEntry{ 0x1583U, 0U, 1428U, true, "NtUserSetShellSpecialWindow", "win32kfull.sys", "NtUserSetShellSpecialWindow", 0x2B5130U, false, "" },
    SyscallReferenceEntry{ 0x1584U, 0U, 1429U, true, "NtUserSetShellWindowEx", "win32kfull.sys", "NtUserSetShellWindowEx", 0x2B52D0U, false, "" },
    SyscallReferenceEntry{ 0x1585U, 0U, 1430U, true, "NtUserSetSysColors", "win32kbase.sys", "NtUserSetSysColors", 0x1DCD90U, false, "" },
    SyscallReferenceEntry{ 0x1586U, 0U, 1431U, true, "NtUserSetSysMenu", "win32kfull.sys", "NtUserSetSysMenu", 0x2B54D0U, false, "" },
    SyscallReferenceEntry{ 0x1587U, 0U, 1432U, true, "NtUserSetSystemContentRects", "win32kbase.sys", "NtUserSetSystemContentRects", 0x1DD090U, false, "" },
    SyscallReferenceEntry{ 0x1588U, 0U, 1433U, true, "NtUserSetSystemCursor", "win32kfull.sys", "NtUserSetSystemCursor", 0x21D010U, false, "" },
    SyscallReferenceEntry{ 0x1589U, 0U, 1435U, true, "NtUserSetSystemTimer", "win32kfull.sys", "NtUserSetSystemTimer", 0x2B5570U, false, "" },
    SyscallReferenceEntry{ 0x158AU, 0U, 1436U, true, "NtUserSetTSFEventState", "win32kfull.sys", "NtUserSetTSFEventState", 0x2B5610U, false, "" },
    SyscallReferenceEntry{ 0x158BU, 0U, 1437U, true, "NtUserSetTargetForResourceBrokering", "win32kfull.sys", "NtUserSetTargetForResourceBrokering", 0x2466E0U, false, "" },
    SyscallReferenceEntry{ 0x158CU, 0U, 1438U, true, "NtUserSetTaskmanWindow", "win32kfull.sys", "NtUserSetTaskmanWindow", 0x238C90U, false, "" },
    SyscallReferenceEntry{ 0x158DU, 0U, 1440U, true, "NtUserSetThreadInputBlocked", "win32kfull.sys", "NtUserSetThreadInputBlocked", 0x1BAC00U, false, "" },
    SyscallReferenceEntry{ 0x158EU, 0U, 1441U, true, "NtUserSetThreadLayoutHandles", "win32kfull.sys", "NtUserSetThreadLayoutHandles", 0x245F00U, false, "" },
    SyscallReferenceEntry{ 0x158FU, 0U, 1442U, true, "NtUserSetThreadQueueMergeSetting", "win32kfull.sys", "NtUserSetThreadQueueMergeSetting", 0x2B5660U, false, "" },
    SyscallReferenceEntry{ 0x1590U, 0U, 1445U, true, "NtUserSetUserObjectCapability", "win32kfull.sys", "NtUserSetUserObjectCapability", 0x2B56B0U, false, "" },
    SyscallReferenceEntry{ 0x1591U, 0U, 1446U, true, "NtUserSetVisible", "win32kfull.sys", "NtUserSetVisible", 0x2B5830U, false, "" },
    SyscallReferenceEntry{ 0x1592U, 0U, 1447U, true, "NtUserSetWaitForQueueAttach", "win32kfull.sys", "NtUserSetWaitForQueueAttach", 0x2B58C0U, false, "" },
    SyscallReferenceEntry{ 0x1593U, 0U, 1448U, true, "NtUserSetWatermarkStrings", "win32kfull.sys", "NtUserSetWatermarkStrings", 0x2343B0U, false, "" },
    SyscallReferenceEntry{ 0x1594U, 0U, 1451U, true, "NtUserSetWindowBand", "win32kfull.sys", "NtUserSetWindowBand", 0x23DD00U, false, "" },
    SyscallReferenceEntry{ 0x1595U, 0U, 1452U, true, "NtUserSetWindowCompositionAttribute", "win32kfull.sys", "NtUserSetWindowCompositionAttribute", 0x1B1F50U, false, "" },
    SyscallReferenceEntry{ 0x1596U, 3U, 1453U, true, "NtUserSetWindowCompositionTransition", "win32kfull.sys", "NtUserSetWindowCompositionTransition", 0x1EB750U, false, "" },
    SyscallReferenceEntry{ 0x1597U, 0U, 1454U, true, "NtUserSetWindowContextHelpId", "win32kfull.sys", "NtUserSetWindowContextHelpId", 0x2B5B00U, false, "" },
    SyscallReferenceEntry{ 0x1598U, 0U, 1455U, true, "NtUserSetWindowDisplayAffinity", "win32kfull.sys", "NtUserSetWindowDisplayAffinity", 0x1CB8F0U, false, "" },
    SyscallReferenceEntry{ 0x1599U, 1U, 1457U, true, "NtUserSetWindowFeedbackSetting", "win32kfull.sys", "NtUserSetWindowFeedbackSetting", 0xA5640U, false, "" },
    SyscallReferenceEntry{ 0x159AU, 0U, 1460U, true, "NtUserSetWindowMessageCapability", "win32kfull.sys", "NtUserSetWindowMessageCapability", 0x2B5BA0U, false, "" },
    SyscallReferenceEntry{ 0x159BU, 0U, 1464U, true, "NtUserSetWindowRgnEx", "win32kfull.sys", "NtUserSetWindowRgnEx", 0x2B5CD0U, false, "" },
    SyscallReferenceEntry{ 0x159CU, 0U, 1465U, true, "NtUserSetWindowShowState", "win32kfull.sys", "NtUserSetWindowShowState", 0x2B5E60U, false, "" },
    SyscallReferenceEntry{ 0x159DU, 0U, 1466U, true, "NtUserSetWindowState", "win32kfull.sys", "NtUserSetWindowState", 0x2B60E0U, false, "" },
    SyscallReferenceEntry{ 0x159EU, 0U, 1467U, true, "NtUserSetWindowStationUser", "win32kfull.sys", "NtUserSetWindowStationUser", 0x206AC0U, false, "" },
    SyscallReferenceEntry{ 0x159FU, 0U, 1471U, true, "NtUserShellForegroundBoostProcess", "win32kfull.sys", "NtUserShellForegroundBoostProcess", 0x5ECA0U, false, "" },
    SyscallReferenceEntry{ 0x15A0U, 0U, 1472U, true, "NtUserShellHandwritingDelegateInput", "win32kfull.sys", "NtUserShellHandwritingDelegateInput", 0x2B6290U, false, "" },
    SyscallReferenceEntry{ 0x15A1U, 0U, 1473U, true, "NtUserShellHandwritingHandleDelegatedInput", "win32kfull.sys", "NtUserShellHandwritingHandleDelegatedInput", 0x1BBFA0U, false, "" },
    SyscallReferenceEntry{ 0x15A2U, 0U, 1474U, true, "NtUserShellHandwritingUndelegateInput", "win32kfull.sys", "NtUserShellHandwritingUndelegateInput", 0x1BBEC0U, false, "" },
    SyscallReferenceEntry{ 0x15A3U, 0U, 1475U, true, "NtUserShellMigrateWindow", "win32kfull.sys", "NtUserShellMigrateWindow", 0x2B63F0U, false, "" },
    SyscallReferenceEntry{ 0x15A4U, 1U, 1476U, true, "NtUserShellRegisterHotKey", "win32kfull.sys", "NtUserShellRegisterHotKey", 0x5EAB0U, false, "" },
    SyscallReferenceEntry{ 0x15A5U, 2U, 1477U, true, "NtUserShellSetWindowPos", "win32kfull.sys", "NtUserShellSetWindowPos", 0x2B68C0U, false, "" },
    SyscallReferenceEntry{ 0x15A6U, 0U, 1479U, true, "NtUserShowCursor", "win32kfull.sys", "NtUserShowCursor", 0x648A0U, false, "" },
    SyscallReferenceEntry{ 0x15A7U, 0U, 1480U, true, "NtUserShowOwnedPopups", "win32kfull.sys", "NtUserShowOwnedPopups", 0x2B7930U, false, "" },
    SyscallReferenceEntry{ 0x15A8U, 0U, 1482U, true, "NtUserShowStartGlass", "win32kfull.sys", "NtUserShowStartGlass", 0x2B79E0U, false, "" },
    SyscallReferenceEntry{ 0x15A9U, 0U, 1483U, true, "NtUserShowSystemCursor", "win32kfull.sys", "NtUserShowSystemCursor", 0x2B7A30U, false, "" },
    SyscallReferenceEntry{ 0x15AAU, 0U, 1486U, true, "NtUserShutdownBlockReasonCreate", "win32kfull.sys", "NtUserShutdownBlockReasonCreate", 0x12F9A0U, false, "" },
    SyscallReferenceEntry{ 0x15ABU, 0U, 1487U, true, "NtUserShutdownBlockReasonQuery", "win32kfull.sys", "NtUserShutdownBlockReasonQuery", 0x1CDCA0U, false, "" },
    SyscallReferenceEntry{ 0x15ACU, 0U, 1488U, true, "NtUserShutdownReasonDestroy", "win32kfull.sys", "NtUserShutdownReasonDestroy", 0x222CA0U, false, "" },
    SyscallReferenceEntry{ 0x15ADU, 0U, 1489U, true, "NtUserSignalRedirectionStartComplete", "win32kfull.sys", "NtUserSignalRedirectionStartComplete", 0x281400U, false, "" },
    SyscallReferenceEntry{ 0x15AEU, 0U, 1490U, true, "NtUserSlicerControl", "win32kfull.sys", "NtUserSlicerControl", 0x1D1E60U, false, "" },
    SyscallReferenceEntry{ 0x15AFU, 0U, 1491U, true, "NtUserSoundSentry", "win32kfull.sys", "NtUserSoundSentry", 0x34F20U, false, "" },
    SyscallReferenceEntry{ 0x15B0U, 0U, 1492U, true, "NtUserStopAndEndInertia", "win32kbase.sys", "NtUserStopAndEndInertia", 0x1DD450U, false, "" },
    SyscallReferenceEntry{ 0x15B1U, 0U, 1494U, true, "NtUserSuppressWindowDisplayChange", "win32kfull.sys", "NtUserSuppressWindowDisplayChange", 0x2B7AA0U, false, "" },
    SyscallReferenceEntry{ 0x15B2U, 0U, 1495U, true, "NtUserSwapMouseButton", "win32kfull.sys", "NtUserSwapMouseButton", 0x2103B0U, false, "" },
    SyscallReferenceEntry{ 0x15B3U, 0U, 1496U, true, "NtUserSwitchDesktop", "win32kfull.sys", "NtUserSwitchDesktop", 0x2B7C90U, false, "" },
    SyscallReferenceEntry{ 0x15B4U, 0U, 1497U, true, "NtUserSwitchToThisWindow", "win32kfull.sys", "NtUserSwitchToThisWindow", 0x2B7DD0U, false, "" },
    SyscallReferenceEntry{ 0x15B5U, 1U, 1499U, true, "NtUserSystemParametersInfoForDpi", "win32kfull.sys", "NtUserSystemParametersInfoForDpi", 0xCEA40U, false, "" },
    SyscallReferenceEntry{ 0x15B6U, 0U, 1500U, true, "NtUserTestForInteractiveUser", "win32kfull.sys", "NtUserTestForInteractiveUser", 0x2B7E80U, false, "" },
    SyscallReferenceEntry{ 0x15B7U, 0U, 1501U, true, "NtUserThreadMessageQueueAttached", "win32kfull.sys", "NtUserThreadMessageQueueAttached", 0x18C050U, false, "" },
    SyscallReferenceEntry{ 0x15B8U, 0U, 1505U, true, "NtUserTraceLoggingSendMixedModeTelemetry", "win32kfull.sys", "NtUserTraceLoggingSendMixedModeTelemetry", 0x218F80U, false, "" },
    SyscallReferenceEntry{ 0x15B9U, 2U, 1507U, true, "NtUserTrackPopupMenuEx", "win32kfull.sys", "NtUserTrackPopupMenuEx", 0x25A280U, false, "" },
    SyscallReferenceEntry{ 0x15BAU, 0U, 1508U, true, "NtUserTransformPoint", "win32kfull.sys", "NtUserTransformPoint", 0x19B830U, false, "" },
    SyscallReferenceEntry{ 0x15BBU, 0U, 1509U, true, "NtUserTransformRect", "win32kfull.sys", "NtUserTransformRect", 0x181540U, false, "" },
    SyscallReferenceEntry{ 0x15BCU, 0U, 1512U, true, "NtUserUndelegateInput", "win32kfull.sys", "NtUserUndelegateInput", 0x1A9B00U, false, "" },
    SyscallReferenceEntry{ 0x15BDU, 0U, 1514U, true, "NtUserUnhookWindowsHook", "win32kfull.sys", "NtUserUnhookWindowsHook", 0x2B7F30U, false, "" },
    SyscallReferenceEntry{ 0x15BEU, 0U, 1516U, true, "NtUserUnloadKeyboardLayout", "win32kbase.sys", "NtUserUnloadKeyboardLayout", 0x1DD550U, false, "" },
    SyscallReferenceEntry{ 0x15BFU, 0U, 1517U, true, "NtUserUnlockWindowStation", "win32kfull.sys", "NtUserUnlockWindowStation", 0x20FF60U, false, "" },
    SyscallReferenceEntry{ 0x15C0U, 0U, 1519U, true, "NtUserUnregisterHotKey", "win32kfull.sys", "NtUserUnregisterHotKey", 0x1AC0B0U, false, "" },
    SyscallReferenceEntry{ 0x15C1U, 0U, 1520U, true, "NtUserUnregisterSessionPort", "win32kbase.sys", "NtUserUnregisterSessionPort", 0x1DD650U, false, "" },
    SyscallReferenceEntry{ 0x15C2U, 0U, 1521U, true, "NtUserUnregisterUserApiHook", "win32kfull.sys", "NtUserUnregisterUserApiHook", 0x2B7F80U, false, "" },
    SyscallReferenceEntry{ 0x15C3U, 0U, 1522U, true, "NtUserUpdateClientRect", "win32kfull.sys", "NtUserUpdateClientRect", 0x2B7FE0U, false, "" },
    SyscallReferenceEntry{ 0x15C4U, 1U, 1523U, true, "NtUserUpdateDefaultDesktopThumbnail", "win32kfull.sys", "NtUserUpdateDefaultDesktopThumbnail", 0x2B8090U, false, "" },
    SyscallReferenceEntry{ 0x15C5U, 0U, 1524U, true, "NtUserUpdateInputContext", "win32kfull.sys", "NtUserUpdateInputContext", 0x1DC200U, false, "" },
    SyscallReferenceEntry{ 0x15C6U, 0U, 1525U, true, "NtUserUpdateInstance", "win32kfull.sys", "NtUserUpdateInstance", 0x2B8210U, false, "" },
    SyscallReferenceEntry{ 0x15C7U, 6U, 1526U, true, "NtUserUpdateLayeredWindow", "win32kfull.sys", "NtUserUpdateLayeredWindow", 0x20090U, false, "" },
    SyscallReferenceEntry{ 0x15C8U, 0U, 1527U, true, "NtUserUpdatePerUserImmEnabling", "win32kfull.sys", "NtUserUpdatePerUserImmEnabling", 0x2224A0U, false, "" },
    SyscallReferenceEntry{ 0x15C9U, 0U, 1528U, true, "NtUserUpdatePerUserSystemParameters", "win32kfull.sys", "NtUserUpdatePerUserSystemParameters", 0x21E040U, false, "" },
    SyscallReferenceEntry{ 0x15CAU, 0U, 1529U, true, "NtUserUpdateWindow", "win32kfull.sys", "NtUserUpdateWindow", 0x22F860U, false, "" },
    SyscallReferenceEntry{ 0x15CBU, 0U, 1530U, true, "NtUserUpdateWindowInputSinkHints", "win32kfull.sys", "NtUserUpdateWindowInputSinkHints", 0x1EBBF0U, false, "" },
    SyscallReferenceEntry{ 0x15CCU, 0U, 1531U, true, "NtUserUpdateWindowTrackingInfo", "win32kfull.sys", "NtUserUpdateWindowTrackingInfo", 0x2B82E0U, false, "" },
    SyscallReferenceEntry{ 0x15CDU, 0U, 1532U, true, "NtUserUpdateWindows", "win32kfull.sys", "NtUserUpdateWindows", 0x2B8480U, false, "" },
    SyscallReferenceEntry{ 0x15CEU, 0U, 1533U, true, "NtUserUserHandleGrantAccess", "win32kfull.sys", "NtUserUserHandleGrantAccess", 0x2B8520U, false, "" },
    SyscallReferenceEntry{ 0x15CFU, 0U, 1534U, true, "NtUserUserPowerCalloutWorker", "win32kfull.sys", "NtUserUserPowerCalloutWorker", 0x1C9450U, false, "" },
    SyscallReferenceEntry{ 0x15D0U, 0U, 1535U, true, "NtUserValidateHandleSecure", "win32kfull.sys", "NtUserValidateHandleSecure", 0x1A6260U, false, "" },
    SyscallReferenceEntry{ 0x15D1U, 0U, 1537U, true, "NtUserValidateRgn", "win32kfull.sys", "NtUserValidateRgn", 0x245D50U, false, "" },
    SyscallReferenceEntry{ 0x15D2U, 0U, 1542U, true, "NtUserWaitAvailableMessageEx", "win32kfull.sys", "NtUserWaitAvailableMessageEx", 0x2B87E0U, false, "" },
    SyscallReferenceEntry{ 0x15D3U, 0U, 1543U, true, "NtUserWaitForInputIdle", "win32kfull.sys", "NtUserWaitForInputIdle", 0x15EE70U, false, "" },
    SyscallReferenceEntry{ 0x15D4U, 0U, 1545U, true, "NtUserWaitForRedirectionStartComplete", "win32kfull.sys", "NtUserWaitForRedirectionStartComplete", 0x2B8840U, false, "" },
    SyscallReferenceEntry{ 0x15D5U, 0U, 1547U, true, "NtUserWakeRITForShutdown", "win32kfull.sys", "NtUserWakeRITForShutdown", 0x2B8900U, false, "" },
    SyscallReferenceEntry{ 0x15D6U, 0U, 1548U, true, "NtUserWindowFromDC", "win32kfull.sys", "NtUserWindowFromDC", 0x174500U, false, "" },
    SyscallReferenceEntry{ 0x15D7U, 0U, 1549U, true, "NtUserWindowFromPhysicalPoint", "win32kfull.sys", "NtUserWindowFromPhysicalPoint", 0x654A0U, false, "" },
    SyscallReferenceEntry{ 0x15D8U, 0U, 1552U, true, "NtUserZapActiveAndFocus", "win32kfull.sys", "NtUserZapActiveAndFocus", 0x233F50U, false, "" },
    SyscallReferenceEntry{ 0x15D9U, 0U, 1553U, true, "NtValidateCompositionSurfaceHandle", "dxgkrnl.sys", "NtValidateCompositionSurfaceHandle", 0x4A9E0U, false, "" },
    SyscallReferenceEntry{ 0x15DAU, 5U, 1554U, true, "NtVisualCaptureBits", "win32kbase.sys", "NtVisualCaptureBits", 0x233F10U, false, "" },
    SyscallReferenceEntry{ 0x15DBU, 0U, 1356U, true, "NtUserSetClassLongPtr", "win32kfull.sys", "NtUserSetClassLongPtr", 0x2B37B0U, false, "" },
    SyscallReferenceEntry{ 0x15DCU, 0U, 1459U, true, "NtUserSetWindowLongPtr", "win32kfull.sys", "NtUserSetWindowLongPtr", 0x197AB0U, false, "" },
}};

/// @brief Alias for the sorted KiServiceTable syscall stub descriptor array (490 entries).
inline constexpr const std::array<SyscallReferenceEntry, BuildIdentity::NtSyscallCount>& NtSyscallDescriptors = NtSyscalls;

/// @brief Alias for the sorted W32pServiceTable syscall stub descriptor array (1,501 entries).
inline constexpr const std::array<SyscallReferenceEntry, BuildIdentity::Win32kSyscallCount>& Win32kSyscallDescriptors = Win32kSyscalls;

/// @brief O(log N) compile-time/runtime binary search for an NT syscall descriptor by Build 10.0.26340.10032 SSN.
[[nodiscard]] constexpr const SyscallReferenceEntry* FindNtSyscallBySsn(const std::uint32_t ssn) noexcept
{
    std::size_t low = 0U;
    std::size_t high = NtSyscalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const std::uint32_t cur = NtSyscalls[mid].ssn;
        if (cur == ssn)
        {
            return &NtSyscalls[mid];
        }
        if (cur < ssn)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief O(log N) compile-time/runtime binary search for a Win32k/DXGK syscall descriptor by Build 10.0.26340.10032 SSN.
[[nodiscard]] constexpr const SyscallReferenceEntry* FindWin32kSyscallBySsn(const std::uint32_t ssn) noexcept
{
    std::size_t low = 0U;
    std::size_t high = Win32kSyscalls.size();
    while (low < high)
    {
        const std::size_t mid = low + ((high - low) / 2U);
        const std::uint32_t cur = Win32kSyscalls[mid].ssn;
        if (cur == ssn)
        {
            return &Win32kSyscalls[mid];
        }
        if (cur < ssn)
        {
            low = mid + 1U;
        }
        else
        {
            high = mid;
        }
    }
    return nullptr;
}

/// @brief Compile-time/runtime lookup for an NT syscall descriptor by exact `Nt*` name.
[[nodiscard]] constexpr const SyscallReferenceEntry* FindNtSyscallByName(const std::string_view name) noexcept
{
    for (const auto& entry : NtSyscalls)
    {
        if (entry.name == name)
        {
            return &entry;
        }
    }
    return nullptr;
}

/// @brief Compile-time/runtime lookup for a Win32k/DXGK syscall descriptor by exact `Nt*` name.
[[nodiscard]] constexpr const SyscallReferenceEntry* FindWin32kSyscallByName(const std::string_view name) noexcept
{
    for (const auto& entry : Win32kSyscalls)
    {
        if (entry.name == name)
        {
            return &entry;
        }
    }
    return nullptr;
}
} // namespace CbNt::Native::Builds::Win11_26340_10032
